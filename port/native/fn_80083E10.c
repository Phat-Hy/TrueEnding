/* Port of fn_80083E10 (0x80083E10, 160 B, game_town.c) - find the last record whose key field is
 * <= an index, clear one bit of that record's bitmap, and decrement the record's counter.
 *   ASM: src/game_town.c:873
 *
 * LAYOUT, read off the assembly. `self` is a header followed by 16-byte records:
 *   self+0x08 = u32 guest address of a table with an 8-byte stride; the word at +0 of each entry is
 *               the DIVISOR for that record            (lwz r6,0x8(r3); slwi r0,r7,3; lwzx)
 *   self+0x0C = u32 record count
 *   record i (i = 0..count-1) is at    self + i*16 + 0x10, so the fields the body touches are
 *       rec+0x04   the record's key (compared against the argument)
 *       rec+0x00   guest address of the record's u32 bitmap
 *       rec+0x08   the record's element counter, decremented once on a match
 *   (the assembly indexes the record base as `self + i*16` and then uses +0x10/+0x14/+0x18 off that
 *   pointer, which is the same address - the records are 16 bytes and start at 0x10.)
 *
 * WHAT IT DOES:
 *
 *     n = self->count;
 *     if ((s32)(n - 1) < 0) return;                  subic. r7,r5,1; bltlr (SIGNED record form)
 *     ctr = n;
 *     do {
 *         if (rec->key <= key) {                     cmplw r0,r4; bgt = next record
 *             q = (key - rec->key) / self->table[i].divisor;    divwu, and divwu by 0 yields 0
 *                                                    (emitter.c PPC_OP_DIVWU: `divisor==0 ? 0u : ...`)
 *             bits = rec->bitmap;
 *             word = q / 32;       bit = q % 32;     SIGNED /32 idiom: srawi + addze, and the
 *                                                    xor/rotl remainder - see below
 *             bits[word] &= ~(1u << bit);            lwzx / andc / stwx
 *             return;                                (r3 is left holding the OLD counter value)
 *         }
 *         rec -= 1;                                  subi r5,r5,0x10; subi r7,r7,1
 *     } while (--ctr);
 *
 * THE SCAN IS BACKWARDS from the last record and stops at the FIRST record (in that direction) whose
 * key is <= the argument - `cmplw` is unsigned, and `bgt` sends the strictly-greater ones on.
 *
 * THE /32 AND %32 ARE SIGNED, and they are the interesting part of this body. q comes from `divwu`
 * (unsigned), yet CodeWarrior decomposed it with the signed-division-by-32 idiom:
 *     srawi r0, q, 5 ; addze r0      quotient rounded toward zero = (s32)q / 32
 *     (q<<27) - (q>>31), rotl 5, + (q>>31)      remainder with the dividend's sign
 * For q >= 0 that is exactly q/32 and q&31. For q with bit 31 set the remainder is NEGATIVE, and the
 * `slw` that turns it into the mask only looks at the low six bits of the shift count: every negative
 * remainder lands on a count >= 32, where slw yields 0, so the mask is 0 and `andc` leaves the word
 * unchanged. The port reproduces the arithmetic literally (`tls_srawi_ca` and `tls_slw`) instead of
 * writing `q/32` and `q%32`, because the C operators would be a guess about which of the two the
 * compiler meant. If q were negative the byte offset (q/32)*4 would also wrap to a huge address and
 * the guest would fault - so in practice the caller keeps key >= rec->key.
 *
 * RETURN. The `src/` declaration is `asm void` and the body leaves r3 alone on both early exits, but
 * on the match path it happens to hold the OLD rec->0x08 counter. The row is therefore declared
 * `void`: the acceptance compares this function on its stores, not on r3. A reviewer should not turn
 * this into a u32 row without a decision about which of the two r3 meanings the oracle should see.
 *
 * Class check: no calls, no float, no MMIO; the two stores are the bitmap word and the counter, both
 * MEM1. Arguments: r3 (self) and r4 (key), both read before written; r5/r6/r7/r8 are locals.
 */
// PORT-ROW: 0x80083E10  tls_native_fn_80083E10  void  u32,u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"

/* srawi rD, rS, 5 followed by addze: (s32)x / 32 rounded toward zero. CA from srawi is 1 exactly
 * when the value is negative and any 1-bit is shifted out (ISA: "negative and any 1-bits shifted
 * out"), which is the +1 that turns floor division into truncation. */
static u32 tls_div32_signed(u32 x) {
    const u32 ca = ((x & 0x80000000u) != 0u && (x & 0x1Fu) != 0u) ? 1u : 0u;
    return (u32)((s32)x >> 5) + ca;
}

/* The remainder half: ((x<<27) - (x>>31)) rotated left 5, then + (x>>31). Equals x & 31 for x >= 0. */
static u32 tls_mod32_signed(u32 x) {
    const u32 s = x >> 31;
    const u32 t = (x << 27) - s;
    const u32 rot = (t << 5) | (t >> 27);   /* rotlwi r0, r0, 5 */
    return rot + s;                         /* add r0, r0, r3 */
}

/* `slw rD, 1, rS`: shift count is the low six bits of the register, and 32..63 shifts the 1 out. */
static u32 tls_slw_one(u32 count) {
    const u32 n = count & 0x3Fu;
    return (n < 32u) ? (1u << n) : 0u;
}

void tls_native_fn_80083E10(CPUState* cpu, u32 self, u32 key) {
    const u32 count = mem_read32(cpu, self + 0x0Cu);   /* lwz r5, 0xc(r3) */
    s32 idx = (s32)count - 1;                          /* subic. r7, r5, 0x1 */
    tls_cr0_s32(cpu, idx, 0);                          /* addic. r7, r5, -1 */
    if (idx < 0)
        return;

    u32 rec = self + (u32)idx * 16u;                   /* slwi r5,r7,4 ; add r5,r3,r5 */
    u32 ctr = count;                                   /* mtctr r0 (r0 = r7+1) */

    do {
        const u32 f14 = mem_read32(cpu, rec + 0x14u);  /* lwz r0, 0x14(r5) */
        tls_cr0_u32(cpu, f14, key);                    /* cmplw r0,r4 ; bgt -> next record */
        if (f14 <= key) {
            const u32 tbl = mem_read32(cpu, self + 0x08u);   /* lwz r6, 0x8(r3) */
            const u32 k2 = mem_read32(cpu, rec + 0x14u);     /* lwz r3, 0x14(r8) - reloaded */
            const u32 divisor = mem_read32(cpu, tbl + (u32)idx * 8u);  /* lwzx r0, r6, r0 */
            const u32 bits = mem_read32(cpu, rec + 0x10u);   /* lwz r7, 0x10(r8) */
            const u32 q = (divisor == 0u) ? 0u : ((key - k2) / divisor);   /* divwu */
            const u32 widx = tls_div32_signed(q);                     /* srawi + addze */
            const u32 off = widx * 4u;                                /* slwi r6, r4, 2 */
            const u32 bit = tls_mod32_signed(q);                      /* <<27/srwi/subf/rotl/+ */
            const u32 w = mem_read32(cpu, bits + off);                /* lwzx r4, r7, r6 */
            const u32 mask = tls_slw_one(bit);                        /* add r0,r0,r3 ; slw */
            mem_write32(cpu, bits + off, w & ~mask);                  /* andc + stwx */
            const u32 c = mem_read32(cpu, rec + 0x18u);               /* lwz r3, 0x18(r8) */
            mem_write32(cpu, rec + 0x18u, c - 1u);                    /* subi ; stw */
            return;
        }
        rec -= 16u;                                    /* subi r5, r5, 0x10 */
        idx -= 1;                                      /* subi r7, r7, 0x1 */
    } while (--ctr != 0u);                             /* bdnz */
}
