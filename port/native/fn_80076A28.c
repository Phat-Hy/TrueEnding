/* Port of fn_80076A28 (0x80076A28, 444 B, game_sequence.c) - compares two 32-bit state words field by
 * field and publishes a 12-bit "which fields differ" mask, plus the new word, into the object at r3.
 *   ASM: src/game_sequence.c:5440
 *
 * WHAT IT DOES. Two words are compared: `new` = *(u32*)r4 (stored to r3+0xD0) and `old` = *(u32*)(r3+0xD4).
 * Both are split into the SAME twelve fields, walking from bit 0 (MSB): widths 1,3,8,1,3,3,1,1,1,3,1,2
 * - i.e. fields [0], [1..3], [4..11], [12], [13..15], [16..18], [19], [20], [21], [22..24], [25],
 * [26..27], covering bits 0..27. **Bits 28..31 of both words are NOT compared.** Each field produces
 * one difference bit, accumulated into the top 12 bits of the word stored at r3+0xD8. Every field uses
 * the same branchless idiom, which is why the assembly is 100 lines of `subf`/`or`/`rlwinm`/`rlwimi`
 * and has no branch:
 *
 *     subf a, hi, lo   ;  a = lo - hi
 *     subf b, lo, hi   ;  b = hi - lo
 *     or   t, a, b     ;  t != 0 exactly when the two fields differ (no borrow either way)
 *     rlwinm t, t, N   ;  move one bit of t to its slot in the mask
 *     rlwimi acc, t, 20, 0, 11   ;  accumulate that slot into the top 12 bits of the accumulator
 *
 * The accumulated mask is written to r3+0xD8. THIS BODY IS A MECHANICAL TRANSCRIPTION, opcode for
 * opcode, through small models of `rlwinm`/`rlwimi`/`extrwi`/`clrlwi`/`srwi`/`subf` (emitter.c's
 * semantics: MSB=0 bit numbering, ROTL then mask). It is written this way on purpose: the function is
 * a pure bit-permutation web, and re-deriving it as C expressions would have been a guess, while a
 * transcription can be checked line against line with the listing. No arithmetic, no FP, no calls.
 *
 * TWO NON-OBVIOUS THINGS A REVIEWER MUST CHECK:
 *
 * 1. `lwz r4, 0x8(r1)` at 0x80076A4C READS UNINITIALISED STACK of the original's own 0x10-byte frame
 *    (r1 = entry_sp - 0x10, so 0x8(r1) = entry_sp - 8, four bytes below the caller's SP and never
 *    written by this function). It is not dead: `clrlwi r4, r4, 12` keeps the low 20 bits of that
 *    garbage and only the TOP 12 bits of r4 are ever overwritten by the `rlwimi ... , 20, 0, 11`
 *    chain, so the word stored at r3+0xD8 carries 20 bits of whatever was on the stack. The body
 *    therefore reads the same word the original reads - `mem_read32(cpu, cpu->gpr[1] - 8u)` - rather
 *    than inventing zeros. cpu->gpr[1] at entry is exactly the entry_sp the oracle recorded
 *    (recomp/host_runner.c: sp_entry = ctx->gpr[1]), and the probe rolls the frame back before the
 *    native body runs, so both sides read the same bytes. If the harness ever stops calling the body
 *    with the entry SP, this store becomes the one byte-level difference in the function.
 * 2. The stores are r3+0xD0 (the new word) and r3+0xD8 (mask | stack garbage) - both MEM1 object
 *    fields, no MMIO, r3 is never written, so the row is `void`.
 */
// PORT-ROW: 0x80076A28  tls_native_fn_80076A28  void  u32,u32
#include "cpu/cpu.h"

/* PPC bit numbering: bit 0 is the MSB. mask(mb, me) = bits mb..me inclusive (emitter.c rlwinm). */
static u32 tls_mask(u32 mb, u32 me) {
    const u32 hi = 0xFFFFFFFFu >> mb;
    const u32 lo = (me >= 31u) ? 0xFFFFFFFFu : ~(0xFFFFFFFFu >> (me + 1u));
    return hi & lo;
}

static u32 tls_rotl(u32 v, u32 sh) {
    sh &= 31u;
    return sh ? ((v << sh) | (v >> (32u - sh))) : v;
}

static u32 tls_rlwinm(u32 v, u32 sh, u32 mb, u32 me) {
    return tls_rotl(v, sh) & tls_mask(mb, me);
}

static u32 tls_rlwimi(u32 a, u32 s, u32 sh, u32 mb, u32 me) {
    const u32 m = tls_mask(mb, me);
    return (a & ~m) | (tls_rotl(s, sh) & m);
}

static u32 tls_extrwi(u32 v, u32 n, u32 b) { return tls_rotl(v, b) >> (32u - n); }
static u32 tls_clrlwi(u32 v, u32 n)        { return tls_rlwinm(v, 0u, n, 31u); }

void tls_native_fn_80076A28(CPUState* cpu, u32 r3, u32 r4) {
    u32 r0, r5, r6, r7, r8, r9, r10, r11, r12;

    r5  = mem_read32(cpu, r4 + 0u);                  /* lwz   r5, 0x0(r4)        */
    r0  = mem_read32(cpu, r3 + 0xD4u);               /* lwz   r0, 0xd4(r3)       */
    r4  = mem_read32(cpu, cpu->gpr[1] - 8u);         /* lwz   r4, 0x8(r1)        */
    r8  = r5 >> 31;                                  /* srwi  r8, r5, 31         */
    r10 = r0 >> 31;                                  /* srwi  r10, r0, 31        */
    r7  = tls_extrwi(r0, 3u, 1u);                    /* extrwi r7, r0, 3, 1      */
    r9  = r8 - r10;                                  /* subf  r9, r10, r8        */
    r4  = tls_clrlwi(r4, 12u);                       /* clrlwi r4, r4, 12        */
    r8  = r10 - r8;                                  /* subf  r8, r8, r10        */
    r6  = tls_extrwi(r5, 3u, 1u);                    /* extrwi r6, r5, 3, 1      */
    r8  = r9 | r8;                                   /* or    r8, r9, r8         */
    r10 = r4 >> 20;                                  /* srwi  r10, r4, 20        */
    r9  = r8 >> 31;                                  /* srwi  r9, r8, 31         */
    mem_write32(cpu, r3 + 0xD0u, r5);                /* stw   r5, 0xd0(r3)       */
    r11 = r10 | r9;                                  /* or    r11, r10, r9       */
    r8  = r6 - r7;                                   /* subf  r8, r7, r6         */
    r6  = r7 - r6;                                   /* subf  r6, r6, r7         */
    r9  = tls_extrwi(r0, 8u, 4u);                    /* extrwi r9, r0, 8, 4      */
    r10 = r8 | r6;                                   /* or    r10, r8, r6        */
    r4  = tls_rlwimi(r4, r11, 20u, 0u, 11u);         /* rlwimi r4, r11, 20, 0, 11 */
    r10 = tls_rlwinm(r10, 2u, 30u, 30u);             /* rlwinm r10, r10, 2, 30, 30 */
    r7  = tls_extrwi(r5, 8u, 4u);                    /* extrwi r7, r5, 8, 4      */
    r10 = tls_rlwimi(r10, r4, 12u, 31u, 31u);        /* rlwimi r10, r4, 12, 31, 31 */
    r8  = tls_extrwi(r0, 1u, 12u);                   /* extrwi r8, r0, 1, 12     */
    r4  = tls_rlwimi(r4, r10, 20u, 0u, 11u);         /* rlwimi r4, r10, 20, 0, 11 */
    r6  = tls_extrwi(r5, 1u, 12u);                   /* extrwi r6, r5, 1, 12     */
    r10 = r7 - r9;                                   /* subf  r10, r9, r7        */
    r9  = r9 - r7;                                   /* subf  r9, r7, r9         */
    r9  = r10 | r9;                                  /* or    r9, r10, r9        */
    r7  = r6 - r8;                                   /* subf  r7, r8, r6         */
    r6  = r8 - r6;                                   /* subf  r6, r6, r8         */
    r8  = r7 | r6;                                   /* or    r8, r7, r6         */
    r9  = tls_rlwinm(r9, 3u, 29u, 29u);              /* rlwinm r9, r9, 3, 29, 29 */
    r9  = tls_rlwimi(r9, r4, 12u, 30u, 31u);         /* rlwimi r9, r4, 12, 30, 31 */
    r7  = tls_extrwi(r0, 3u, 13u);                   /* extrwi r7, r0, 3, 13     */
    r4  = tls_rlwimi(r4, r9, 20u, 0u, 11u);          /* rlwimi r4, r9, 20, 0, 11 */
    r8  = tls_rlwinm(r8, 4u, 28u, 28u);              /* rlwinm r8, r8, 4, 28, 28 */
    r8  = tls_rlwimi(r8, r4, 12u, 29u, 31u);         /* rlwimi r8, r4, 12, 29, 31 */
    r6  = tls_extrwi(r5, 3u, 13u);                   /* extrwi r6, r5, 3, 13     */
    r4  = tls_rlwimi(r4, r8, 20u, 0u, 11u);          /* rlwimi r4, r8, 20, 0, 11 */
    r9  = tls_extrwi(r0, 3u, 16u);                   /* extrwi r9, r0, 3, 16     */
    r8  = r6 - r7;                                   /* subf  r8, r7, r6         */
    r6  = r7 - r6;                                   /* subf  r6, r6, r7         */
    r11 = r8 | r6;                                   /* or    r11, r8, r6        */
    r7  = tls_extrwi(r5, 3u, 16u);                   /* extrwi r7, r5, 3, 16     */
    r10 = r7 - r9;                                   /* subf  r10, r9, r7        */
    r8  = tls_extrwi(r0, 1u, 19u);                   /* extrwi r8, r0, 1, 19     */
    r11 = tls_rlwinm(r11, 5u, 27u, 27u);             /* rlwinm r11, r11, 5, 27, 27 */
    r9  = r9 - r7;                                   /* subf  r9, r7, r9         */
    r11 = tls_rlwimi(r11, r4, 12u, 28u, 31u);        /* rlwimi r11, r4, 12, 28, 31 */
    r6  = tls_extrwi(r5, 1u, 19u);                   /* extrwi r6, r5, 1, 19     */
    r9  = r10 | r9;                                  /* or    r9, r10, r9        */
    r7  = r6 - r8;                                   /* subf  r7, r8, r6         */
    r6  = r8 - r6;                                   /* subf  r6, r6, r8         */
    r6  = r7 | r6;                                   /* or    r6, r7, r6         */
    r4  = tls_rlwimi(r4, r11, 20u, 0u, 11u);         /* rlwimi r4, r11, 20, 0, 11 */
    r9  = tls_rlwinm(r9, 6u, 26u, 26u);              /* rlwinm r9, r9, 6, 26, 26 */
    r9  = tls_rlwimi(r9, r4, 12u, 27u, 31u);         /* rlwimi r9, r4, 12, 27, 31 */
    r6  = tls_rlwinm(r6, 7u, 25u, 25u);              /* rlwinm r6, r6, 7, 25, 25 */
    r4  = tls_rlwimi(r4, r9, 20u, 0u, 11u);          /* rlwimi r4, r9, 20, 0, 11 */
    r6  = tls_rlwimi(r6, r4, 12u, 26u, 31u);         /* rlwimi r6, r4, 12, 26, 31 */
    r4  = tls_rlwimi(r4, r6, 20u, 0u, 11u);          /* rlwimi r4, r6, 20, 0, 11 */
    r7  = tls_extrwi(r0, 1u, 20u);                   /* extrwi r7, r0, 1, 20     */
    r6  = tls_extrwi(r5, 1u, 20u);                   /* extrwi r6, r5, 1, 20     */
    r9  = r6 - r7;                                   /* subf  r9, r7, r6         */
    r12 = r4 >> 20;                                  /* srwi  r12, r4, 20        */
    r7  = r7 - r6;                                   /* subf  r7, r6, r7         */
    r8  = tls_extrwi(r0, 1u, 21u);                   /* extrwi r8, r0, 1, 21     */
    r7  = r9 | r7;                                   /* or    r7, r9, r7         */
    r6  = tls_extrwi(r5, 1u, 21u);                   /* extrwi r6, r5, 1, 21     */
    r11 = tls_rlwinm(r7, 8u, 24u, 24u);              /* rlwinm r11, r7, 8, 24, 24 */
    r10 = tls_extrwi(r0, 3u, 22u);                   /* extrwi r10, r0, 3, 22    */
    r9  = r6 - r8;                                   /* subf  r9, r8, r6         */
    r6  = r8 - r6;                                   /* subf  r6, r6, r8         */
    r11 = r12 | r11;                                 /* or    r11, r12, r11      */
    r7  = tls_extrwi(r5, 3u, 22u);                   /* extrwi r7, r5, 3, 22     */
    r4  = tls_rlwimi(r4, r11, 20u, 0u, 11u);         /* rlwimi r4, r11, 20, 0, 11 */
    r8  = tls_extrwi(r0, 1u, 25u);                   /* extrwi r8, r0, 1, 25     */
    r11 = r9 | r6;                                   /* or    r11, r9, r6        */
    r9  = r7 - r10;                                  /* subf  r9, r10, r7        */
    r7  = r10 - r7;                                  /* subf  r7, r7, r10        */
    r12 = r4 >> 20;                                  /* srwi  r12, r4, 20        */
    r10 = tls_rlwinm(r11, 9u, 23u, 23u);             /* rlwinm r10, r11, 9, 23, 23 */
    r6  = tls_extrwi(r5, 1u, 25u);                   /* extrwi r6, r5, 1, 25     */
    r10 = r12 | r10;                                 /* or    r10, r12, r10      */
    r9  = r9 | r7;                                   /* or    r9, r9, r7         */
    r7  = r6 - r8;                                   /* subf  r7, r8, r6         */
    r6  = r8 - r6;                                   /* subf  r6, r6, r8         */
    r7  = r7 | r6;                                   /* or    r7, r7, r6         */
    r4  = tls_rlwimi(r4, r10, 20u, 0u, 11u);         /* rlwimi r4, r10, 20, 0, 11 */
    r8  = tls_rlwinm(r9, 10u, 22u, 22u);             /* rlwinm r8, r9, 10, 22, 22 */
    r6  = tls_extrwi(r0, 2u, 26u);                   /* extrwi r6, r0, 2, 26     */
    r9  = r4 >> 20;                                  /* srwi  r9, r4, 20         */
    r0  = tls_extrwi(r5, 2u, 26u);                   /* extrwi r0, r5, 2, 26     */
    r8  = r9 | r8;                                   /* or    r8, r9, r8         */
    r5  = tls_rlwinm(r7, 11u, 21u, 21u);             /* rlwinm r5, r7, 11, 21, 21 */
    r4  = tls_rlwimi(r4, r8, 20u, 0u, 11u);          /* rlwimi r4, r8, 20, 0, 11 */
    r7  = r4 >> 20;                                  /* srwi  r7, r4, 20         */
    r7  = r7 | r5;                                   /* or    r7, r7, r5         */
    r5  = r0 - r6;                                   /* subf  r5, r6, r0         */
    r0  = r6 - r0;                                   /* subf  r0, r0, r6         */
    r0  = r5 | r0;                                   /* or    r0, r5, r0         */
    r4  = tls_rlwimi(r4, r7, 20u, 0u, 11u);          /* rlwimi r4, r7, 20, 0, 11 */
    r5  = r4 >> 20;                                  /* srwi  r5, r4, 20         */
    r0  = tls_rlwinm(r0, 12u, 20u, 20u);             /* rlwinm r0, r0, 12, 20, 20 */
    r0  = r0 | r5;                                   /* or    r0, r0, r5         */
    r4  = tls_rlwimi(r4, r0, 20u, 0u, 11u);          /* rlwimi r4, r0, 20, 0, 11 */
    mem_write32(cpu, r3 + 0xD8u, r4);                /* stw   r4, 0xd8(r3)       */
}
