/* Port of talk_scanQuotedString (0x8005B5F8, 240 B, game_talk.c) - a leaf that walks a text cursor
 * through a dialogue string, one byte at a time, and reports a CRLF overflow.
 *   ASM: src/game_talk.c:463
 *
 * WHAT IT DOES, read off the assembly. `self` is a small cursor object in guest RAM:
 *   self+0x04 = u32 guest address of the string bytes   (only ever dereferenced, never stored)
 *   self+0x08 = u32 limit (the length the scan must stay below)
 *   self+0x0C = u32 cursor index, advanced in place
 *
 *     r6 = 0;                                   the "inside a quoted run" flag
 *     for (;;) {                                the compare is at the BOTTOM (label 0x674)
 *         r5 = self->cursor;                    lwz r5, 0xc(r3)
 *         if (!(r5 < self->limit)) return 0;    lwz r0, 0x8(r3); cmplw; blt
 *         if (r6 != 0) {                        inside quotes
 *             p = self->str + r5;               lwz r0, 0x4(r3); add r4, r0, r5
 *             c = str[r5];                      lbzx r5, r5, r0
 *             if (c == '"') {
 *                 if (p[1] == '"') { self->cursor++; goto advance; }   an escaped quote: skip both
 *                 r6 = 0; goto advance;                               the closing quote
 *             } else if (((c + 0x80) & 0xFF) <= 0x1F) {
 *                 self->cursor++; goto advance;   c in 0x80..0x9F = a sign-extended control byte
 *             }
 *         } else {                              outside quotes
 *             c = str[r5];                      lbzx r4, r4, r5
 *             s = (s8)c;                        extsb r0, r4
 *             if (s == '"') { r6 = 1; goto advance; }                 the opening quote
 *             else if (s == '\r') {
 *                 n = self->cursor + 2;         addi r0, r5, 0x2
 *                 self->cursor = n;             stw r0, 0xc(r3)
 *                 return self->limit > n;       xor/cntlzw/slw/srwi - see tls_hi_bit_of_a below
 *             } else if (((c + 0x80) & 0xFF) <= 0x1F) {
 *                 self->cursor++;
 *             }
 *         }
 *       advance:
 *         self->cursor++;                       label 0x668: reload, add 1, store
 *     }
 *
 * The two branches differ only in whether the byte is sign-extended before the 0x22 / 0x0D tests
 * (`extsb` outside quotes, plain lbzx inside) and in that the inside branch also has the `""` escape.
 * Both compare the UNSIGNED byte against 0x1F after adding 0x80 and masking to 8 bits, which is
 * "the byte is in 0x80..0x9F", i.e. a signed control character; the port keeps the mask form so the
 * shift range is identical.
 *
 * THE RETURN AT 0x8005B658 IS NOT A COMPARE INSTRUCTION. CodeWarrior emitted the branchless
 * `(u32)a > (u32)b` idiom:
 *     xor r0, r4, r0     the highest differing bit decides the comparison
 *     cntlzw r0, r0      its index n (32 when the operands are equal)
 *     slw r0, r4, r0     bit (31-n) of a lands in bit 31 (shift >= 32 gives 0, so equal -> 0)
 *     srwi r3, r0, 31
 * tls_hi_bit_of_a() below reproduces that arithmetic literally rather than assuming the C operator,
 * so the port cannot be wrong about `>` vs `>=` or about signedness. For reference it evaluates to
 * `a > b` unsigned, 0 or 1.
 *
 * Every access is a guest load/store. The cursor reloads at label 0x668 (a load even when the value
 * was just stored two instructions earlier) are kept: they are what the original's load/store
 * sequence is, and nothing in this function can observe the difference (rule 6 - do not improve).
 *
 * Class check: no calls (no bl/bctl/bctr, every branch is a lbl_* local label), no float registers,
 * no MMIO - only self+0x0C, a MEM1 object, is stored to.
 */
// PORT-ROW: 0x8005B5F8  tls_native_fn_8005B5F8  u32  u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"

/* cntlzw as the instruction defines it: count leading zeros of a 32-bit word, 32 for zero. */
static u32 tls_cntlzw32(u32 v) {
    u32 n = 0u;
    while (n < 32u && (v & 0x80000000u) == 0u) {
        v <<= 1;
        n++;
    }
    return n;
}

/* `xor / cntlzw / slw / srwi 31` - the value the original returns at label 0x64C. */
static u32 tls_hi_bit_of_a(u32 a, u32 b) {
    const u32 n = tls_cntlzw32(a ^ b);
    const u32 shifted = (n >= 32u) ? 0u : (a << n);   /* slw: a shift count above 31 yields 0 */
    return shifted >> 31;                             /* srwi r3, r0, 31 */
}

u32 tls_native_fn_8005B5F8(CPUState* cpu, u32 self) {
    u32 in_quotes = 0u;   /* r6 */

    for (;;) {
        const u32 r5 = mem_read32(cpu, self + 0x0Cu);   /* lwz r5, 0xc(r3) */
        const u32 lim = mem_read32(cpu, self + 0x08u);  /* lwz r0, 0x8(r3) */
        tls_cr0_u32(cpu, r5, lim);                     /* cmplw r5, r0; blt */
        if (!(r5 < lim))
            return 0u;                                  /* li r3, 0x0 */

        tls_cr0_s32(cpu, (s32)in_quotes, 0);           /* cmpwi r6, 0 */
        if (in_quotes != 0u) {
            const u32 str = mem_read32(cpu, self + 0x04u);
            const u32 p = str + r5;                     /* add r4, r0, r5 */
            const u32 c = mem_read8(cpu, str + r5);     /* lbzx r5, r5, r0 */
            tls_cr0_s32(cpu, (s32)c, 34);                /* cmpwi r5, 34 */
            if (c == 0x22u) {
                const u32 c2 = mem_read8(cpu, p + 1u);   /* lbz r0, 0x1(r4) */
                tls_cr0_s32(cpu, (s32)c2, 34);            /* cmpwi r0, 34 */
                if (c2 == 0x22u) {
                    const u32 cur = mem_read32(cpu, self + 0x0Cu);
                    mem_write32(cpu, self + 0x0Cu, cur + 1u);
                } else {
                    in_quotes = 0u;                     /* li r6, 0x0 */
                }
            } else if ((tls_cr0_u32(cpu, (c + 0x80u) & 0xFFu, 0x1Fu),   /* cmplwi r0, 0x1F */
                         ((c + 0x80u) & 0xFFu) <= 0x1Fu)) {
                const u32 cur = mem_read32(cpu, self + 0x0Cu);
                mem_write32(cpu, self + 0x0Cu, cur + 1u);
            }
        } else {
            const u32 str = mem_read32(cpu, self + 0x04u);
            const u32 c = mem_read8(cpu, str + r5);     /* lbzx r4, r4, r5 */
            const s32 s = (s32)(s8)c;                   /* extsb r0, r4 */
            tls_cr0_s32(cpu, s, 34);                      /* cmpwi r0, 34 */
            if (s == 0x22) {
                in_quotes = 1u;                         /* li r6, 0x1 */
            } else if ((tls_cr0_s32(cpu, s, 0x0D), (s == 0x0D))) {   /* cmpwi r0, 13 */
                const u32 r5b = mem_read32(cpu, self + 0x0Cu);
                const u32 r4b = mem_read32(cpu, self + 0x08u);
                const u32 n = r5b + 2u;                 /* addi r0, r5, 0x2 */
                mem_write32(cpu, self + 0x0Cu, n);
                return tls_hi_bit_of_a(r4b, n);
            } else if ((tls_cr0_u32(cpu, (c + 0x80u) & 0xFFu, 0x1Fu),   /* cmplwi r0, 0x1F */
                         ((c + 0x80u) & 0xFFu) <= 0x1Fu)) {
                const u32 cur = mem_read32(cpu, self + 0x0Cu);
                mem_write32(cpu, self + 0x0Cu, cur + 1u);
            }
        }

        /* label 0x668 - the shared back edge: advance the cursor once, then re-test. */
        {
            const u32 cur = mem_read32(cpu, self + 0x0Cu);
            mem_write32(cpu, self + 0x0Cu, cur + 1u);
        }
    }
}
