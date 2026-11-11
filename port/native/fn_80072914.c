/* Port of fn_80072914 (0x80072914, 712 B, game_sequence.c) - a six-way selector that rewrites three
 * bitfields of two state words from the current state, and records whether each 3-bit field changed.
 *   ASM: src/game_sequence.c:924
 *
 * THE SIGNATURE IS TWO INTEGERS: r3 = self, r4 = selector (0..5). Anything else falls straight out of
 * the dispatch chain (`cmpwi r4,0..5; beq; blr`), and r3 is never written, so the row is `void`.
 *
 *     self+0xD0   the word whose two 3-bit fields are being programmed
 *     self+0xD4   the "current" word those fields are compared against
 *     self+0xD8   a packed word: bits 0..11 (MSB) is an 8-bit command/type in the low half, and the
 *                 body maintains two 1-bit "this field changed" flags inside it
 *
 * Each of the six cases is the same body with different constants - which is why the port factors the
 * shared tail into tls_tail() and keeps only the field programming per case:
 *
 *     r10 = self->w0;  r7 = self->w1;  r9 = self->w2;
 *     [case 2,4,5 only]  rlwinm r10,r10,0,16,12       CLEAR the 3-bit field at LSB bits 16..18
 *     [case 0,1,3 only]  rlwimi r10,<const>,16,13,15  SET   that same field from the constant
 *     rlwimi r10,<const>,13,16,18                     SET the 3-bit field at LSB bits 13..15
 *     ...  compare old (r7) against new (r10) per field, fold "changed" into r9, store r10 and r9
 *
 * Two things about the constants: the insert is a THREE-BIT field, so the literal `li r0, 0x9` in
 * case 3 stores 1, not 9 - the port keeps the `rlwimi` mask helper rather than writing
 * `w0 = (w0 & ~field) | (9 << 16)`, which would be a different value. And the "changed" test is not a
 * compare: `subf` both ways, `or` them, and shift the sign bit out with `rlwinm x,5,27,27`. Because
 * `x | -x` has bit 31 set for every non-zero x, that single bit is `old != new`; it lands in bit 4 for
 * the first field and bit 5 for the second, which is where r9's two flags live.
 *
 * BIT NUMBERING. The helpers below are the PPC instructions, not C bitfields: MB/ME are MSB-numbered
 * positions (MB=13,ME=15 is LSB bits 18..16) and the mask wraps when MB > ME, which is exactly what
 * `rlwinm r10,r10,0,16,12` relies on to clear LSB bits 16..18. Writing these as C shifts by hand is
 * where a port of this function goes wrong; the helpers are literal.
 *
 * LOAD/STORE ORDER (rule 6). Each case loads all three words before its two stores, and the first
 * store (self+0xD0) sits in the middle of the tail computation - before the r9 flags are folded in.
 * The port keeps that: tls_tail() writes +0xD0 at the same point in the sequence. The three word
 * LOADS are scheduled slightly differently per case (case 0 reads +0xD4 first, cases 2/4/5 read +0xD0
 * first); they are three independent reads with no store between them, so the order cannot be
 * observed - noted rather than reproduced.
 *
 * Class check: no calls, no float, no MMIO; the only guest stores are self+0xD0 and self+0xD8, both
 * MEM1. Arguments: r3 and r4, both read before written.
 */
// PORT-ROW: 0x80072914  tls_native_fn_80072914  void  u32,u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"

/* rotlwi */
static u32 tls_rotl32(u32 v, unsigned sh) {
    sh &= 31u;
    return sh ? ((v << sh) | (v >> (32u - sh))) : v;
}

/* MASK(MB, ME): ones from MSB bit MB through MSB bit ME, wrapping when MB > ME. */
static u32 tls_mask_bits(unsigned mb, unsigned me) {
    u32 mask = 0u;
    unsigned b = mb & 31u;
    for (;;) {
        mask |= 1u << (31u - b);
        if (b == (me & 31u))
            break;
        b = (b + 1u) & 31u;
    }
    return mask;
}

/* rlwinm rA,rS,SH,MB,ME */
static u32 tls_rlwinm(u32 s, unsigned sh, unsigned mb, unsigned me) {
    return tls_rotl32(s, sh) & tls_mask_bits(mb, me);
}

/* rlwimi rA,rS,SH,MB,ME */
static u32 tls_rlwimi(u32 a, u32 s, unsigned sh, unsigned mb, unsigned me) {
    const u32 mask = tls_mask_bits(mb, me);
    return (a & ~mask) | (tls_rotl32(s, sh) & mask);
}

/* extrwi rA,rS,n,b */
static u32 tls_extrwi(u32 s, unsigned n, unsigned b) {
    return (s >> (32u - b - n)) & ((1u << n) - 1u);
}

/* From `srwi r8, r9, 20` to the closing `stw r9, 0xd8(r3)` - identical in all six cases. */
static void tls_tail(CPUState* cpu, u32 self, u32 r10, u32 r7, u32 r9) {
    const u32 r8 = r9 >> 20;                  /* srwi r8, r9, 20 */
    const u32 r5 = tls_extrwi(r7, 3, 13);     /* old field 1 (LSB bits 16..18) */
    const u32 r4a = tls_extrwi(r10, 3, 13);   /* new field 1 */
    u32 r6 = r4a - r5;                        /* subf r6, r5, r4  -> r4 - r5 */
    u32 r4 = r5 - r4a;                        /* subf r4, r4, r5  -> r5 - r4 */
    r4 = r6 | r4;                             /* or r4, r6, r4 - non-zero iff the field changed */
    const u32 r5b = tls_extrwi(r7, 3, 16);    /* old field 2 (LSB bits 13..15) */
    r6 = tls_rlwinm(r4, 5, 27, 27);           /* sign bit of the OR, moved to LSB bit 4 */
    const u32 r0b = tls_extrwi(r10, 3, 16);   /* new field 2 */
    r4 = r0b - r5b;                           /* subf r4, r5, r0 */
    mem_write32(cpu, self + 0xD0u, r10);      /* stw r10, 0xd0(r3) - mid-sequence, as in the asm */
    r6 |= r8;                                 /* or r6, r8, r6 */
    u32 r0 = r5b - r0b;                       /* subf r0, r0, r5 */
    r0 |= r4;                                 /* or r0, r4, r0 */
    r9 = tls_rlwimi(r9, r6, 20, 0, 11);       /* rlwimi r9, r6, 20, 0, 11 */
    r4 = r9 >> 20;                            /* srwi r4, r9, 20 - reads the just-inserted field */
    r0 = tls_rlwinm(r0, 6, 26, 26);           /* sign bit of this OR, moved to LSB bit 5 */
    r0 |= r4;                                 /* or r0, r4, r0 */
    r9 = tls_rlwimi(r9, r0, 20, 0, 11);       /* rlwimi r9, r0, 20, 0, 11 */
    mem_write32(cpu, self + 0xD8u, r9);       /* stw r9, 0xd8(r3) */
}

void tls_native_fn_80072914(CPUState* cpu, u32 self, u32 selector) {
    /* The selector LADDER (cmpwi r4,0 .. cmpwi r4,5, each failing test falling to
     * the next). The switch below dispatches; these lines reproduce the compares it
     * replaced, so the CR handed over is the last one the guest evaluated. */
    tls_cr0_s32(cpu, (s32)selector, 0);
    for (u32 k = 1u; k <= 5u; k++) {
        if (selector == k - 1u)
            break;                    /* the previous compare matched: the ladder stops */
        tls_cr0_s32(cpu, (s32)selector, (s32)k); }

    switch (selector) {
    case 0u: {   /* lbl_...0B44: field1 = 4, field2 = 5 */
        u32 r10 = mem_read32(cpu, self + 0xD0u);
        const u32 r7 = mem_read32(cpu, self + 0xD4u);
        const u32 r9 = mem_read32(cpu, self + 0xD8u);
        r10 = tls_rlwimi(r10, 4u, 16, 13, 15);   /* rlwimi r10, r0(4), 16, 13, 15 */
        r10 = tls_rlwimi(r10, 5u, 13, 16, 18);   /* rlwimi r10, r0(5), 13, 16, 18 */
        tls_tail(cpu, self, r10, r7, r9);
        return;
    }
    case 1u: {   /* lbl_...0BB4: field1 = 4, field2 = 1 */
        u32 r10 = mem_read32(cpu, self + 0xD0u);
        const u32 r7 = mem_read32(cpu, self + 0xD4u);
        const u32 r9 = mem_read32(cpu, self + 0xD8u);
        r10 = tls_rlwimi(r10, 4u, 16, 13, 15);
        r10 = tls_rlwimi(r10, 1u, 13, 16, 18);
        tls_tail(cpu, self, r10, r7, r9);
        return;
    }
    case 2u: {   /* lbl_...0C24: field1 CLEARED, field2 = 2 */
        u32 r10 = mem_read32(cpu, self + 0xD0u);
        const u32 r7 = mem_read32(cpu, self + 0xD4u);
        const u32 r9 = mem_read32(cpu, self + 0xD8u);
        r10 = tls_rlwinm(r10, 0, 16, 12);        /* rlwinm r10, r10, 0, 16, 12 */
        r10 = tls_rlwimi(r10, 2u, 13, 16, 18);
        tls_tail(cpu, self, r10, r7, r9);
        return;
    }
    case 3u: {   /* lbl_...0C90: field1 = 9 (truncated to 1 by the 3-bit field), field2 = 1 */
        u32 r10 = mem_read32(cpu, self + 0xD0u);
        const u32 r7 = mem_read32(cpu, self + 0xD4u);
        const u32 r9 = mem_read32(cpu, self + 0xD8u);
        r10 = tls_rlwimi(r10, 9u, 16, 13, 15);
        r10 = tls_rlwimi(r10, 1u, 13, 16, 18);
        tls_tail(cpu, self, r10, r7, r9);
        return;
    }
    case 4u: {   /* lbl_...0D00: field1 CLEARED, field2 = 5 */
        u32 r10 = mem_read32(cpu, self + 0xD0u);
        const u32 r7 = mem_read32(cpu, self + 0xD4u);
        const u32 r9 = mem_read32(cpu, self + 0xD8u);
        r10 = tls_rlwinm(r10, 0, 16, 12);
        r10 = tls_rlwimi(r10, 5u, 13, 16, 18);
        tls_tail(cpu, self, r10, r7, r9);
        return;
    }
    case 5u: {   /* lbl_...0D6C: field1 CLEARED, field2 = 3 */
        u32 r10 = mem_read32(cpu, self + 0xD0u);
        const u32 r7 = mem_read32(cpu, self + 0xD4u);
        const u32 r9 = mem_read32(cpu, self + 0xD8u);
        r10 = tls_rlwinm(r10, 0, 16, 12);
        r10 = tls_rlwimi(r10, 3u, 13, 16, 18);
        tls_tail(cpu, self, r10, r7, r9);
        return;
    }
    default:     /* the `blr` after the sixth cmpwi: no store at all */
        return;
    }
}
