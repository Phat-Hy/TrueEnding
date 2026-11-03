/* Port of fn_8009A018 (0x8009A018, 224 B, game_focus.c) - blend three 3x4 matrices by three scalar
 * weights and write the 48-byte result, once per 0x1C-byte descriptor, for `count` descriptors.
 *   ASM: src/game_focus.c:1050
 *
 * ARGUMENTS: r3 = descriptor cursor, r4 = matrix base pointer, r5 = destination pointer,
 * r6 = iteration count (loaded straight into CTR). All four are integer -> `u32,u32,u32,u32`.
 *
 * PER ITERATION (the loop is `mtctr r6` + `bdnz`, so the BODY RUNS AT LEAST ONCE - count 0 wraps the
 * counter and runs 2^32 times, exactly as the original would):
 *
 *     i0 = *(u32*)(r3 + 0x04);  w0 = *(f32*)(r3 + 0x08)
 *     i1 = *(u32*)(r3 + 0x0C);  w1 = *(f32*)(r3 + 0x10)
 *     i2 = *(u32*)(r3 + 0x14);  w2 = *(f32*)(r3 + 0x18)      (loaded AFTER the first two multiplies)
 *     out[k] = ps_madds0(m3[k], w2, ps_madds0(m2[k], w1, ps_muls0(m1[k], w0)))   for k = 0..11
 *     store out[0..11] to r5+0x00..0x28;  r5 += 0x30;  r3 += 0x1C
 *
 * Each matrix is 0x30 bytes = twelve f32, i.e. a GX 3x4 matrix, and every element is reached by one
 * psq_lu of a pair, eight bytes apart.
 *
 * THE ADDRESS ARITHMETIC IS THE UPDATE FORM'S, and it is easy to get wrong. r7/r8 start as
 * `index * 0x30` OFFSETS, and `psq_lux f2, r7, r4` computes EA = r4 + r7 and then sets r7 = EA - the
 * full ADDRESS, not the offset plus eight. So the six loads of a matrix are consecutive 8-byte pairs
 * at base+0x00..0x28 and NOT at 0x00, 0x10, 0x18, ... The port reproduces that by turning the offset
 * into an address once and then adding eight per pair.
 * The same trap applies on the store side: `subi r5, r5, 0x8` happens ONCE, BEFORE the loop, and
 * `psq_stu f2, 0x8(r5)` does EA = r5 + 8 and r5 = EA, so the twelve stores walk 8 bytes at a time and
 * the walk CONTINUES ACROSS ITERATIONS (the next descriptor's first store is the previous one's
 * +0x30). The port keeps one loop-carried r5, initialised to dst - 8.
 *
 * PAIRED-SINGLE SEMANTICS, reproduced from cpu.c rather than from the C operators:
 *   psq_l type 0          extend_f32_bits(mem_read32) - exact, denormals included
 *   ps_muls0 f,a,c        (f32)(fpr[a] * force_25_bit(fpr[c]))  - write_paired_result rounds to f32;
 *                         force_25_bit is the identity for an f32 operand, so it is a single-rounded
 *                         multiply here.
 *   ps_madds0 f,a,c,b     single_fma_value(a, c, b) then rounded to f32 = a CORRECTLY ROUNDED SINGLE
 *                         FMA, i.e. fmaf() on the host (double-rounding tie fix included).
 *   psq_st type 0         (f32) then `f32_is_denormal(v) ? 0u : f32_bits(v)` - A DENORMAL RESULT IS
 *                         STORED AS +0, which is why each store goes through tls_psq_st_bits() as a
 *                         bit test. This is the same rule fn_8008CD1C.c documents.
 * WRITTEN FOR `-ffp-contract=off` (the native build now passes it): ps_muls0 is its own
 * `(f32)((f64)a * (f64)b)` helper, which rounds once in double and once to f32, and both ps_madds0
 * steps are the explicit fmaf() in tls_ps_madds0(). Nothing here relies on the compiler contracting
 * a multiply with an add.
 *
 * GQR0 IS ASSUMED TYPE FLOAT (W=0, I=0 in every psq_* here, so all of them use GQR0). That is the
 * same assumption the accepted fn_8008CD1C row makes; if the game ever programmed GQR0 to a quantised
 * type this body would be wrong, and the fix is `BLOCKED gqr-type`, not a guess.
 *
 * ALIASING: all eighteen pair-loads of an iteration happen before any of its stores (the m3 loads sit
 * between the two multiply groups but still before the stores), so a destination that overlapped a
 * source matrix would still blend the pre-store contents. The port loads all 36 floats first, then
 * computes, then stores.
 *
 * Class check: no calls, no MMIO; every store goes through the destination pointer (MEM1).
 * Return: void - r3 is only the advancing descriptor cursor, and `src/` declares the function void.
 */
// PORT-ROW: 0x8009A018  tls_native_fn_8009A018  void  u32,u32,u32,u32
#include "cpu/cpu.h"
#include <math.h>

static f32 tls_f32_from_bits(u32 bits) {
    union { u32 u; f32 f; } x;
    x.u = bits;
    return x.f;
}

static u32 tls_f32_to_bits(f32 v) {
    union { f32 f; u32 u; } x;
    x.f = v;
    return x.u;
}

/* ps_muls0: f64 multiply, then write_paired_result's rounding to f32. */
static f32 tls_ps_muls0(f32 a, f32 scalar) { return (f32)((f64)a * (f64)scalar); }

/* ps_madds0: cpu.c single_fma_value() = a correctly rounded single-precision fused multiply-add. */
static f32 tls_ps_madds0(f32 a, f32 scalar, f32 accum) { return fmaf(a, scalar, accum); }

/* psq_st type 0: a denormal result is written as +0 (cpu.c psq_store_value), as a bit test. */
static u32 tls_psq_st_bits(f32 v) {
    const u32 bits = tls_f32_to_bits(v);
    if ((bits & 0x7F800000u) == 0u && (bits & 0x007FFFFFu) != 0u)
        return 0u;
    return bits;
}

void tls_native_fn_8009A018(CPUState* cpu, u32 self, u32 mats, u32 dst, u32 count) {
    u32 ctr = count;             /* mtctr r6 */
    u32 desc = self;             /* r3 */
    u32 r5 = dst - 8u;           /* subi r5, r5, 0x8 - once, before the loop */

    do {
        const u32 i0 = mem_read32(cpu, desc + 0x04u);          /* lwz r7, 0x4(r3) */
        const u32 i1 = mem_read32(cpu, desc + 0x0Cu);          /* lwz r8, 0xc(r3) */
        const f32 w0 = tls_f32_from_bits(mem_read32(cpu, desc + 0x08u));   /* lfs f0, 0x8(r3) */
        const f32 w1 = tls_f32_from_bits(mem_read32(cpu, desc + 0x10u));   /* lfs f1, 0x10(r3) */

        /* psq_lux turns the offset into an address; the five psq_lu then add 8 each. */
        const u32 a1 = mats + i0 * 0x30u;
        const u32 a2 = mats + i1 * 0x30u;

        f32 m1[12];
        f32 m2[12];
        f32 m3[12];
        for (u32 k = 0u; k < 12u; k++)
            m1[k] = tls_f32_from_bits(mem_read32(cpu, a1 + k * 4u));
        for (u32 k = 0u; k < 12u; k++)
            m2[k] = tls_f32_from_bits(mem_read32(cpu, a2 + k * 4u));

        /* The third matrix and its weight are loaded only after the first two multiplies. */
        const u32 i2 = mem_read32(cpu, desc + 0x14u);          /* lwz r8, 0x14(r3) */
        const f32 w2 = tls_f32_from_bits(mem_read32(cpu, desc + 0x18u));   /* lfs f1, 0x18(r3) */
        const u32 a3 = mats + i2 * 0x30u;
        for (u32 k = 0u; k < 12u; k++)
            m3[k] = tls_f32_from_bits(mem_read32(cpu, a3 + k * 4u));

        f32 out[12];
        for (u32 k = 0u; k < 12u; k++) {
            f32 acc = tls_ps_muls0(m1[k], w0);                 /* ps_muls0 fN, fN, f0 */
            acc = tls_ps_madds0(m2[k], w1, acc);               /* ps_madds0 fN, fN, f1, fN */
            out[k] = tls_ps_madds0(m3[k], w2, acc);            /* ps_madds0 after the m3 load */
        }

        /* six psq_stu of two lanes each: EA = r5 + 8, then r5 = EA. */
        for (u32 k = 0u; k < 12u; k += 2u) {
            r5 += 8u;
            mem_write32(cpu, r5 + 0u, tls_psq_st_bits(out[k + 0u]));
            mem_write32(cpu, r5 + 4u, tls_psq_st_bits(out[k + 1u]));
        }

        desc += 0x1Cu;                                          /* addi r3, r3, 0x1c */
    } while (--ctr != 0u);                                      /* bdnz */
}
