/* Port of fn_800D6BE0 (0x800D6BE0, 616 B, game_depth.c) - reorder a buffer of 8-byte records and
 * swizzle the 2-bit channel fields inside each record. Two code paths, chosen by the block width.
 *   ASM: src/game_depth.c:1510
 *
 * ARGUMENTS: r3 = destination, r4 = source, r5 and r6 = two dimensions (both used only as `/4`).
 * All four are integer and all four are read before written -> `u32,u32,u32,u32`.
 *
 *     W  = (s32)r5 / 4;                       srawi r0,r5,2 ; addze r29,r0  (signed, trunc)
 *     L  = (s32)r6 / 4;                       srawi r0,r6,2 ; addze ; stw 0xc(r1)
 *     if (W > 2) TRANSPOSE else COPY;         cmpwi r29,0x2 ; bgt
 *
 * Both paths loop L times and, per outer step, W times (with `mtctr W` + `cmpwi W,0 ; ble` guards,
 * so a non-positive W simply skips the inner loop).
 *
 * THE PER-RECORD BYTE PERMUTATION (the same in both paths), source bytes 0..7 -> destination bytes:
 *     0 -> 1,   1 -> 0,   2 -> 3,   3 -> 2,   4 -> swz(4), 5 -> swz(5), 6 -> swz(6), 7 -> swz(7)
 * i.e. bytes 0..3 swap places in pairs and bytes 4..7 each go through `swz`, the 2-bit field swizzle
 * built from four rlwinm/rlwimi steps:
 *     swz(v) = ((v>>2) & 0x0C) | ((v>>6) & 0x03) | ((v<<2) & 0x30) | ((v<<6) & 0xC0)
 * (out[7:6] = in[1:0], out[3:2] = in[3:2], out[5:4] = in[5:4], out[1:0] = in[7:6]). Only bits 1..0
 * and 7..6 move; tls_swz() is that expression with the 8-bit truncation `stb` applies.
 *
 * COPY PATH (W <= 2): record k of the source goes to record k of the destination, src and dst sharing
 * the SAME byte offset. IMPORTANT: this path is NOT alias-safe and the port keeps its exact access
 * interleaving - load src[0], store dst[1], load src[1], store dst[0], then loads src[2], src[5],
 * src[4], store dst[3], load src[3], store dst[2], loads src[6], src[7], stores dst[4..7]. If the two
 * buffers were the same range, the assembly's own store to dst[1] is what the next load of src[1]
 * reads, and reproducing the order is the only way to keep that. (The `addi r14, r14, 0x8` sits in
 * the middle of the sequence but the addresses in flight are the ones computed before it.)
 *
 * TRANSPOSE PATH (W > 2): the source is still read sequentially (record offset i*W*8, +8 per inner
 * step) but the destination record is SWIZZLED:
 *     idx = 2*(i&1) + ((2*(j & ~1)) % W) + (j&1) + ((i & ~1) + ((j / (W/2)) & 1)) * W
 * with the destination byte offset 8*idx. That is the standard 2x2-block transpose of a 4x4 block,
 * and it is reproduced instruction for instruction (including `extlwi r5,r5,30,1` = (x<<1)&~3 for
 * the even part of j and the three CodeWarrior sign-fixup pairs, which are no-ops for the
 * non-negative i and j but are kept so the arithmetic is the assembly's). Unlike the copy path, this
 * path loads ALL EIGHT source bytes before its first store, so it is alias-safe.
 *
 * `divw` HERE CANNOT DIVIDE BY ZERO: the divisor is W/2 with W > 2 (so >= 1) or W itself (>= 3). The
 * port uses plain signed division and relies on that; the emitter's divw zero/overflow escape
 * (emitter.c PPC_OP_DIVW) is therefore unreachable in this body.
 *
 * The frame slot at r1+0x8 is the outer counter and r1+0xC is L; the port uses locals. `r7` in the
 * transpose path (`i*W`, `addi r7,r7,1` per iteration) is DEAD after `slwi r27, r7, 3` - the port
 * keeps `i*W` but drops the incrementing copy, since nothing reads it.
 *
 * Class check: no calls, no floats, no MMIO; every store is inside the destination buffer (MEM1).
 * Return: void - r3 is only ever a base address (`stbx r0, r3, r14`), never written.
 */
// PORT-ROW: 0x800D6BE0  tls_native_fn_800D6BE0  void  u32,u32,u32,u32
#include "cpu/cpu.h"

/* The four rlwinm/rlwimi steps that transform one byte (see the header). */
static u32 tls_swz(u32 v) {
    return (((v >> 2) & 0x0Cu) | ((v >> 6) & 0x03u) |
            ((v << 2) & 0x30u) | ((v << 6) & 0xC0u)) & 0xFFu;
}

/* srawi rD,rS,n ; addze: signed division by 2^n rounding toward zero. */
static s32 tls_div_pow2_signed(s32 x, unsigned n) {
    const u32 ca = ((u32)x & 0x80000000u) != 0u && (((u32)x & ((1u << n) - 1u)) != 0u) ? 1u : 0u;
    return (s32)((u32)(x >> n) + ca);
}

void tls_native_fn_800D6BE0(CPUState* cpu, u32 dst, u32 src, u32 dim0, u32 dim1) {
    const s32 W = tls_div_pow2_signed((s32)dim0, 2);    /* srawi/addze: dim0 / 4 */
    const s32 L = tls_div_pow2_signed((s32)dim1, 2);    /* srawi/addze: dim1 / 4 */

    if (W <= 2) {
        /* ---- COPY PATH: same offset in both buffers, interleaved loads and stores ---- */
        u32 r12 = 0u;
        for (s32 i = 0; i < L; i++) {
            u32 r14 = r12 * 8u;                          /* slwi r14, r12, 3 */
            if (W > 0) {                                 /* cmpwi r29,0 ; ble */
                u32 ctr = (u32)W;
                do {
                    const u32 s8 = src + r14;            /* add r8, r4, r14 */
                    const u32 d15 = dst + r14;           /* add r15, r3, r14 */
                    u32 r0 = mem_read8(cpu, src + r14);  /* lbzx r0, r4, r14 */
                    mem_write8(cpu, d15 + 1u, (u8)r0);   /* stb r0, 0x1(r15) */
                    r0 = mem_read8(cpu, s8 + 1u);        /* lbz r0, 0x1(r8) */
                    mem_write8(cpu, dst + r14, (u8)r0);  /* stbx r0, r3, r14 */
                    r14 += 8u;                           /* addi r14, r14, 0x8 */
                    r0 = mem_read8(cpu, s8 + 2u);        /* lbz r0, 0x2(r8) */
                    const u32 r16 = mem_read8(cpu, s8 + 5u);   /* lbz r16, 0x5(r8) */
                    const u32 r11 = mem_read8(cpu, s8 + 4u);   /* lbz r11, 0x4(r8) */
                    mem_write8(cpu, d15 + 3u, (u8)r0);   /* stb r0, 0x3(r15) */
                    const u32 r7 = mem_read8(cpu, s8 + 3u);    /* lbz r7, 0x3(r8) */
                    mem_write8(cpu, d15 + 2u, (u8)r7);   /* stb r7, 0x2(r15) */
                    const u32 r17 = mem_read8(cpu, s8 + 6u);   /* lbz r17, 0x6(r8) */
                    const u32 r18 = mem_read8(cpu, s8 + 7u);   /* lbz r18, 0x7(r8) */
                    mem_write8(cpu, d15 + 4u, (u8)tls_swz(r11));   /* stb r11, 0x4(r15) */
                    mem_write8(cpu, d15 + 5u, (u8)tls_swz(r16));   /* stb r9,  0x5(r15) */
                    mem_write8(cpu, d15 + 6u, (u8)tls_swz(r17));   /* stb r7,  0x6(r15) */
                    mem_write8(cpu, d15 + 7u, (u8)tls_swz(r18));   /* stb r0,  0x7(r15) */
                } while (--ctr != 0u);                   /* bdnz */
            }
            r12 += (u32)W;                               /* add r12, r12, r29 */
        }
        return;
    }

    /* ---- TRANSPOSE PATH ---- */
    const u32 halfv = (u32)W + ((u32)W >> 31);           /* srwi r5,r29,31 ; add r0,r5,r29 */
    const s32 half = (s32)halfv >> 1;                    /* srawi r14, r0, 1 */

    for (s32 i = 0; i < L; i++) {                        /* lbl_...1768: cmpw/blt */
        const u32 r7 = (u32)i * (u32)W;                  /* mullw r7, r0, r29 */
        const u32 i31 = (u32)i >> 31;                    /* srwi r6, r0, 31 */
        const u32 r9v = ((u32)i + i31) & ~1u;            /* add r0,r6,r0 ; clrrwi r9,r0,1 */
        const u32 base8 = 2u * ((((u32)i & 1u) ^ i31) - i31);   /* clrlwi/xor/subf/slwi */
        u32 r27 = r7 * 8u;                               /* slwi r27, r7, 3 */
        if (W > 0) {                                     /* cmpwi r29,0 ; ble */
            for (u32 j = 0u; j < (u32)W; j++) {
                const u32 j31 = j >> 31;                 /* srwi r6, r28, 31 */
                const u32 sa = src + r27;                /* add r10, r4, r27 */
                u32 r5v = j31 + j;                       /* add r5, r6, r28 */
                const u32 r11v = mem_read8(cpu, sa + 4u);      /* lbz r11, 0x4(r10) */
                const u32 q1 = (u32)((s32)j / half);           /* divw r15, r28, r14 */
                u32 r0 = j & 1u;                         /* clrlwi r0, r28, 31 */
                r5v = (r5v << 1) & 0xFFFFFFFCu;          /* extlwi r5, r5, 30, 1 */
                const u32 r31v = mem_read8(cpu, sa + 6u);      /* lbz r31, 0x6(r10) */
                const u32 r30v = mem_read8(cpu, sa + 7u);      /* lbz r30, 0x7(r10) */
                r0 = r0 ^ j31;                           /* xor r0, r0, r6 */
                const u32 r17q = (u32)((s32)r5v / W);          /* divw r17, r5, r29 */
                const u32 q1s = q1 >> 31;                /* srwi r18, r15, 31 */
                const u32 q1b = q1 & 1u;                 /* clrlwi r15, r15, 31 */
                const u32 r16v = mem_read8(cpu, src + r27);    /* lbzx r16, r4, r27 */
                r0 = r0 - j31;                           /* subf r0, r6, r0 */
                const u32 r12v = mem_read8(cpu, sa + 5u);      /* lbz r12, 0x5(r10) */
                const u32 r21v = r17q * (u32)W;          /* mullw r21, r17, r29 */
                const u32 t15 = (q1b ^ q1s) - q1s;       /* xor/subf: j mod 2 (signed) */
                const u32 r5w = r5v - r21v;              /* subf r5, r21, r5 */
                const u32 b15 = (r9v + t15) * (u32)W;    /* add/MULLW r15, r15, r29 */
                const u32 c5 = base8 + r5w + r0;         /* add r5,r8,r5 ; add r5,r5,r0 */
                const u32 r18v = mem_read8(cpu, sa + 2u);      /* lbz r18, 0x2(r10) */
                const u32 r6v = mem_read8(cpu, sa + 3u);       /* lbz r6, 0x3(r10) */
                /* every source byte is read before the first store (alias-safe path) */
                const u32 idx = (c5 + b15) * 8u;         /* add r0,r5,r15 ; slwi r0,r0,3 */
                const u32 d = dst + idx;                 /* add r5, r3, r0 */
                mem_write8(cpu, d + 1u, (u8)r16v);              /* stb r16, 0x1(r5) */
                mem_write8(cpu, d + 0u, (u8)r17q);              /* stbx r17, r3, r0 */
                mem_write8(cpu, d + 3u, (u8)r18v);              /* stb r18, 0x3(r5) */
                mem_write8(cpu, d + 2u, (u8)r6v);               /* stb r6, 0x2(r5) */
                mem_write8(cpu, d + 4u, (u8)tls_swz(r11v));     /* stb r12, 0x4(r5) */
                mem_write8(cpu, d + 5u, (u8)tls_swz(r12v));     /* stb r11, 0x5(r5) */
                mem_write8(cpu, d + 6u, (u8)tls_swz(r31v));     /* stb r10, 0x6(r5) */
                mem_write8(cpu, d + 7u, (u8)tls_swz(r30v));     /* stb r0,  0x7(r5) */
                r27 += 8u;                               /* addi r27, r27, 0x8 */
            }
        }
    }
}
