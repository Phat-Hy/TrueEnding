/* Port of cmpr_encodeBlock (0x80069060, 552 B, game_boss.c) - the CMPR (GCN DXT1) block encoder: it
 * picks the two extreme colours of a 4x4 texel block out of the arguments, adds their midpoint as a
 * third palette entry and (0,0,0) as the fourth, then chooses a nearest palette entry per texel and
 * packs the sixteen 2-bit indices into the block's last four bytes.
 *   ASM: src/game_boss.c:318
 *
 * THE SIGNATURE IS SIX INTEGER ARGUMENTS, in the order the assembly reads them:
 *   r3 = colour0, a 16-bit value   -> block bytes 0,1 as (r3 & 0xFF), ((r3 >> 8) & 0xFF)
 *   r4 = colour1, a 16-bit value   -> block bytes 2,3 the same way
 *   r5 = ptr to the first colour's 3 source bytes   lbz r25/r9/r0, 0x0/0x1/0x2(r5)
 *   r6 = ptr to the second colour's 3 source bytes  lbz r31/r30/r29, 0x0/0x1/0x2(r6)
 *   r7 = ptr to 16 texels, 4 bytes each            lbz r6/r30/r29/r25, 0x3/0x2/0x0/0x1(r7)
 *   r8 = ptr to the 8-byte destination block       stb ..., 0x0..0x7(r8)
 * r3 and r4 are read (extrwi/stb) before r3 is reused as the packed last byte, so both are real
 * arguments; r8 is only ever a store address, which still makes it an argument (rule 2).
 *
 * THE 0x50-BYTE FRAME IS ALL LOCALS, NOT GUEST MEMORY. This is the one structural decision in the
 * port: r1-relative output is the function's own stack frame, so
 *     r1+0x08 .. r1+0x17   16 index bytes, one per texel (written by stb in the loop, read back after)
 *     r1+0x18 .. r1+0x1D   the two colours' r/g/b bytes (c0,c1,c2,d0,d1,d2)
 *     r1+0x1E .. r1+0x20   their midpoint (c0>>1)+(d0>>1), same per channel
 *     r1+0x21 .. r1+0x23   the zeroed fourth palette entry, (0,0,0)
 * is a local byte array here. That array is what makes the assembly's reloads meaningful: d1 lives in
 * r30 at entry and the loop overwrites r30 with the texel's byte 2, so the midpoint and the distance
 * terms RELOAD the palette from the frame instead of keeping it in registers. Named variables would
 * have the same result, but the frame array keeps the load/store order literally the original's.
 * stmw/lmw r24..r31 is the ABI's callee-saved spill to that same frame and is not modelled - r24..r31
 * are locals in the port and the host compiler owns them.
 *
 * THE LOOP (16 iterations, `mtctr 0x10` / `bdnz`, so the test is at the bottom):
 *
 *     for each texel p (4 bytes, stride 4):
 *         if (p[3] < 0x7F) { index = 3; continue; }        the transparent fast path: ONE byte read,
 *                                                          nothing else is even loaded
 *         d_c   = (p2-c2)^2 + (p0-c0)^2 + (p1-c1)^2        mullw = wrapping 32-bit products
 *         d_d   = (p2-d2)^2 + (p0-d0)^2 + (p1-d1)^2
 *         best = 0; min = d_c;
 *         if (d_d < d_c) { best = 1; min = d_d; }          cmpw/bge -> SIGNED compare
 *         d_e   = (p2-e2)^2 + (p0-e0)^2 + (p1-e1)^2
 *         if (d_e < min) best = 2;
 *         index = best;
 *
 * Two details that are easy to "improve" and must not be: the threshold is `cmplwi r6,0x7f; bge`,
 * i.e. UNSIGNED `p[3] >= 0x7F`, so bytes 0x00..0x7E all become index 3; and the three distance
 * comparisons are `cmpw`, SIGNED, over values that are sums of wrapping squares. The port computes the
 * squares as `u32` multiplies and compares through `(s32)` exactly as cmpw reads them.
 *
 * STORE ORDER (rule 6): every texel read happens in the loop, all eight destination bytes are written
 * after it, in ascending order 0..7. The port keeps that, so a destination block that overlapped the
 * texel array would still encode the pixels read before the first store.
 *
 * Class check: no calls, no float registers, no MMIO - the only guest stores are the eight bytes at
 * r8. Argument count: six, all u32 (one integer class, no mixing).
 */
// PORT-ROW: 0x80069060  tls_native_fn_80069060  void  u32,u32,u32,u32,u32,u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"

void tls_native_fn_80069060(CPUState* cpu, u32 colour0, u32 colour1,
                           u32 cptr, u32 dptr, u32 texels, u32 dst) {
    u8 stk[0x50];   /* the original's frame; only 0x08..0x23 are ever touched */

    /* stb r11(0), 0x21/0x22/0x23 - the fourth palette entry is black, written before anything else. */
    stk[0x21] = 0u;
    stk[0x22] = 0u;
    stk[0x23] = 0u;

    /* lbz r25/r9/r0, 0x0/0x1/0x2(r5) then lbz r31/r29/r30, 0x0/0x2/0x1(r6) - the two palette colours. */
    const u32 c0 = mem_read8(cpu, cptr + 0u);
    const u32 c1 = mem_read8(cpu, cptr + 1u);
    const u32 c2 = mem_read8(cpu, cptr + 2u);
    const u32 d0 = mem_read8(cpu, dptr + 0u);
    const u32 d2 = mem_read8(cpu, dptr + 2u);
    const u32 d1 = mem_read8(cpu, dptr + 1u);

    /* srwi/srwi/add per channel: the midpoint is the sum of the halves, NOT (a+b)/2. */
    const u32 e0 = (c0 >> 1) + (d0 >> 1);
    const u32 e1 = (c1 >> 1) + (d1 >> 1);
    const u32 e2 = (c2 >> 1) + (d2 >> 1);

    /* stb r25/9/0/31/30/29/27/26/6 -> frame 0x18..0x20, in that order. */
    stk[0x18] = (u8)c0;
    stk[0x19] = (u8)c1;
    stk[0x1A] = (u8)c2;
    stk[0x1B] = (u8)d0;
    stk[0x1C] = (u8)d1;
    stk[0x1D] = (u8)d2;
    stk[0x1E] = (u8)e0;
    stk[0x1F] = (u8)e1;
    stk[0x20] = (u8)e2;

    /* mtctr 0x10 / lbl_...338 loop. */
    for (u32 i = 0u; i < 16u; i++) {
        const u32 pbase = texels + i * 4u;
        /* lbz r6, 0x3(r7); cmplwi r6,0x7f; bge (UNSIGNED). */
        const u32 a3 = mem_read8(cpu, pbase + 3u);   /* lbz r6, 0x3(r7) */
        tls_cr0_u32(cpu, a3, 0x7Fu);                 /* cmplwi r6, 0x7F */
        if (a3 < 0x7Fu) {
            stk[0x08 + i] = 3u;   /* stb r28(3), 0x0(r5) */
            continue;             /* b lbl_...3F8: the texel's other three bytes are never read */
        }

        const u32 p2 = mem_read8(cpu, pbase + 2u);   /* lbz r30, 0x2(r7) */
        const u32 p0 = mem_read8(cpu, pbase + 0u);   /* lbz r29, 0x0(r7) */
        const u32 p1 = mem_read8(cpu, pbase + 1u);   /* lbz r25, 0x1(r7) */

        /* d_c = (p2-c2)^2 + (p0-c0)^2 + (p1-c1)^2, each term a wrapping mullw. */
        const u32 dc = (u32)((s32)(p2 - c2) * (s32)(p2 - c2)) +
                       (u32)((s32)(p0 - c0) * (s32)(p0 - c0)) +
                       (u32)((s32)(p1 - c1) * (s32)(p1 - c1));
        /* d_d likewise, with the palette reloaded from the frame (lbz 0x1b/0x1c/0x1d(r1)). */
        const u32 dd = (u32)((s32)(p2 - (u32)stk[0x1D]) * (s32)(p2 - (u32)stk[0x1D])) +
                       (u32)((s32)(p0 - (u32)stk[0x1B]) * (s32)(p0 - (u32)stk[0x1B])) +
                       (u32)((s32)(p1 - (u32)stk[0x1C]) * (s32)(p1 - (u32)stk[0x1C]));

        u32 best = 0u;      /* li r6, 0x0 */
        u32 min = dc;       /* r26 holds d_c until a better one wins */
        tls_cr0_s32(cpu, (s32)dd, (s32)dc);   /* cmpw r10, r26 */
        if ((s32)dd < (s32)dc) {
            best = 1u;                    /* li r6, 0x1 */
            min = dd;                     /* mr r26, r10 */
        }

        /* d_e against the midpoint, reloaded from 0x1e..0x20(r1). */
        const u32 de = (u32)((s32)(p2 - (u32)stk[0x20]) * (s32)(p2 - (u32)stk[0x20])) +
                       (u32)((s32)(p0 - (u32)stk[0x1E]) * (s32)(p0 - (u32)stk[0x1E])) +
                       (u32)((s32)(p1 - (u32)stk[0x1F]) * (s32)(p1 - (u32)stk[0x1F]));
        tls_cr0_s32(cpu, (s32)de, (s32)min);   /* cmpw r10, r26 */
        if ((s32)de < (s32)min)
            best = 2u;                    /* li r6, 0x2 */

        stk[0x08 + i] = (u8)best;         /* stb r6, 0x0(r5) */
    }

    /* The pack: bytes 4..7 hold the sixteen 2-bit indices, texel 0 in the LOW two bits of byte 4.
     * slwi/or chains off the frame bytes above; the four `or` results are what stb writes. */
    const u32 b4 = (u32)stk[0x08] | ((u32)stk[0x09] << 2) | ((u32)stk[0x0A] << 4) | ((u32)stk[0x0B] << 6);
    const u32 b5 = (u32)stk[0x0C] | ((u32)stk[0x0D] << 2) | ((u32)stk[0x0E] << 4) | ((u32)stk[0x0F] << 6);
    const u32 b6 = (u32)stk[0x10] | ((u32)stk[0x11] << 2) | ((u32)stk[0x12] << 4) | ((u32)stk[0x13] << 6);
    const u32 b7 = (u32)stk[0x14] | ((u32)stk[0x15] << 2) | ((u32)stk[0x16] << 4) | ((u32)stk[0x17] << 6);

    /* extrwi r5, r3, 8, 16 and extrwi r0, r4, 8, 16 - the high halves, right-aligned. */
    const u32 hi0 = (colour0 >> 8) & 0xFFu;
    const u32 hi1 = (colour1 >> 8) & 0xFFu;

    /* The eight destination stores, in the assembly's order 0..7. */
    mem_write8(cpu, dst + 0u, (u8)(colour0 & 0xFFu));   /* stb r3, 0x0(r8) */
    mem_write8(cpu, dst + 1u, (u8)hi0);                 /* stb r5, 0x1(r8) */
    mem_write8(cpu, dst + 2u, (u8)(colour1 & 0xFFu));   /* stb r4, 0x2(r8) */
    mem_write8(cpu, dst + 3u, (u8)hi1);                 /* stb r0, 0x3(r8) */
    mem_write8(cpu, dst + 4u, (u8)b4);                  /* stb r28, 0x4(r8) */
    mem_write8(cpu, dst + 5u, (u8)b5);                  /* stb r12, 0x5(r8) */
    mem_write8(cpu, dst + 6u, (u8)b6);                  /* stb r9,  0x6(r8) */
    mem_write8(cpu, dst + 7u, (u8)b7);                  /* stb r3,  0x7(r8) - r3 reused as the pack */
}
