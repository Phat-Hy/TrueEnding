/* Port of fn_800B4390 (0x800B4390, 252 B, game_sprite.c) - a marching segment walk: it evaluates a
 * plane/parameter at successive points and emits the points where the sign of that parameter changes,
 * interpolating the crossing. r3 out-params: r6 = output point buffer, r7 = out count.
 *   ASM: src/game_sprite.c:317
 *
 * WHAT IT DOES, read off the assembly (r3 = A plane, r4 = B first point, r5 = N, r6 = out, r7 = &count):
 *
 *   f8  = psq_l(0x807790A8)                       the constant the sign test is against (lane 0)
 *   f0  = -psq_l(A), f1 = -psq_l(A+8)             negate both lanes (ps_neg = sign-bit xor)
 *   f2  = psq_l(B),  f3 = psq_l(B+8), W=1         lane 1 of f3 becomes 1.0 (ppc_psq_load w)
 *   r3  = B + 0xC
 *   f9  = f2*f0; f10 = f3*f1 + f9; f6 = ps_sum0(f10)        scalar for B, in CR0
 *   repeat N times:
 *       f4 = psq_l(r3), f5 = psq_l(r3+8), W=1
 *       f9 = f4*f0; f10 = f5*f1 + f9; f7 = ps_sum0(f10)     scalar for this point, in CR1
 *       r3 += 0xC
 *       prev<0 && cur<0   -> emit this point as is
 *       exactly one < 0   -> emit the interpolated crossing, and if cur<0 also the point
 *       neither < 0       -> emit nothing
 *       tail: f2,f3,f6 = f4,f5,f7; CR0 = CR1; r5--; if (r5 == 0) r3 = B   (rewind)
 *   *r7 = number of points emitted; r3 is left at the pointer the walk finished on.
 *
 * THE HARD PART, and why this is PARTIAL rather than DONE. The body does not compute in f32: the
 * runner models each paired-single register as TWO f64 lanes (fpr[] = lane 0, ps1[] = lane 1), every PS
 * result is written back as (f64)(f32)result (cpu.c: write_paired_result), ps_mul pushes its multiplier
 * through force_25_bit, ps_madd/ps_madds0 go through single_fma_value (fma + a tie correction), and
 * `fres` is Dolphin's 32-entry estimate table. A body that just wrote `a*b+c` in float would differ
 * from the oracle in the last bits, so the helpers below are deliberately verbatim copies of
 * tools/DolRecomp/src/cpu/cpu.c. What is NOT reproduced: the CR/FPSCR side effects (irrelevant - the
 * gate compares memory and r3) and the exact NaN payload routing through (f64)(f32) for a payload that
 * only survives at 29 bits. Inputs here are geometry, so NaN never occurs in practice; a NaN input
 * would be a reported difference, not a silent one.
 *
 * Other faithful details: psq_st lane stores flush a denormal to +0 (psq_store_value) while stfs does
 * NOT (emit_fstore writes the f32 bits as they are) - both are reproduced; the `W=1` psq_l leaves lane
 * 1 as 1.0; ps_neg is a sign-bit xor on the f32 pattern, so -0.0 stays -0.0; the 0xC stride means
 * psq_l(f1/f0, W=0) reads 4 bytes past a 3-float point (the next point's x, or past the end on the
 * last one) - that over-read is part of the behaviour and is kept.
 *
 * NO CALLS into guest code. The only host dependencies are <math.h> for fma() (the runner already
 * links -lm) and the two copies of f64/f32 bit punning, which avoid a pointer cast.
 */
// PORT-ROW: 0x800B4390  tls_native_fn_800B4390  u32  u32,u32,u32,u32,u32
#include "cpu/cpu.h"
#include <math.h>
#include <string.h>

/* ---- the runner's paired-single model, copied from tools/DolRecomp/src/cpu/cpu.c ---------------- */

static f64 tls_f64_u64(u64 b) { f64 v; memcpy(&v, &b, 8); return v; }
static u64 tls_u64_f64(f64 v) { u64 b; memcpy(&b, &v, 8); return b; }
static f32 tls_f32_u32(u32 b) { f32 v; memcpy(&v, &b, 4); return v; }
static u32 tls_u32_f32(f32 v) { u32 b; memcpy(&b, &v, 4); return b; }

static int tls_nan(f64 v) { return v != v; }
static f64 tls_qnan(f64 v) { return tls_f64_u64(tls_u64_f64(v) | 0x0008000000000000ull); }

/* cpu.c: extend_f32_bits == the exact value of the f32 pattern (denormals included). */
static f64 tls_ext(u32 bits) { return (f64)tls_f32_u32(bits); }

/* cpu.c: write_paired_result stores (f64)(f32)result in the lane. */
static f64 tls_lane(f64 v) { return (f64)(f32)v; }

/* ps_neg / ps_abs / ps_merge are sign-bit operations on the f32 pattern (emitter.c). */
static f64 tls_ps_neg(f64 v) {
    return tls_f64_u64(tls_u64_f64((f64)tls_f32_u32(tls_u32_f32((f32)v) ^ 0x80000000u)));
}

static f64 tls_bin_nan(f64 a, f64 b, f64 r) {
    if (tls_nan(a)) return tls_qnan(a);
    if (tls_nan(b)) return tls_qnan(b);
    if (tls_nan(r)) return tls_f64_u64(0x7FF8000000000000ull);
    return r;
}

static f64 tls_fma_nan(f64 a, f64 b, f64 c, f64 r) {
    if (tls_nan(a)) return tls_qnan(a);
    if (tls_nan(b)) return tls_qnan(b);
    if (tls_nan(c)) return tls_qnan(c);
    if (tls_nan(r)) return tls_f64_u64(0x7FF8000000000000ull);
    return r;
}

static u32 tls_lz_u64(u64 value) {
    u32 count = 0;
    if (value == 0u) return 64u;
    while ((value & 0x8000000000000000ull) == 0) { value <<= 1; count++; }
    return count;
}

/* cpu.c: force_25_bit - the Gekko multiplier keeps 25 fraction bits. */
static f64 tls_force25(f64 value) {
    u64 bits = tls_u64_f64(value);
    u64 fraction = bits & 0x000FFFFFFFFFFFFFull;
    u64 keep_mask = 0xFFFFFFFFF8000000ull;
    u64 round = 0x0000000008000000ull;

    if ((bits & 0x7FF0000000000000ull) == 0 && fraction != 0) {
        unsigned shift = tls_lz_u64(fraction) - 11u;
        if (shift < 28u) {
            keep_mask = ~((1ull << (27u - shift)) - 1ull);
            round >>= shift;
        } else {
            keep_mask = ~0ull;
            round = 0ull;
        }
    }
    bits = (bits & keep_mask) + (bits & round);
    return tls_f64_u64(bits);
}

static f64 tls_fma_tie(f64 a, f64 c, f64 addend, f64 result) {
    u64 bits = tls_u64_f64(result);
    if ((bits & 0x000000001FFFFFFFull) != 0x0000000010000000ull)
        return result;
    {
        f64 a_prime = addend - result;
        f64 b_prime = result + a_prime;
        f64 error = fma(a, c, a_prime) + (addend - b_prime);
        if (error == 0.0) return result;
        return tls_f64_u64((error > 0.0) == (result > 0.0) ? bits + 1ull : bits - 1ull);
    }
}

/* cpu.c: single_fma_value - fma in double, then the single-precision tie correction. */
static f64 tls_single_fma(u32 fpscr, f64 a, f64 c, f64 addend) {
    f64 rounded_c = tls_force25(c);
    f64 result = fma(a, rounded_c, addend);
    if ((fpscr & 3u) == 0u)
        result = tls_fma_tie(a, rounded_c, addend, result);
    return result;
}

typedef struct { s32 base; s32 dec; } tls_est;

/* cpu.c: fres_table, adapted from Dolphin (Common/FloatUtils.cpp), GPL-2.0-or-later. */
static const tls_est tls_fres_table[32] = {
    {0x7ff800, 0x3e1}, {0x783800, 0x3a7}, {0x70ea00, 0x371}, {0x6a0800, 0x340},
    {0x638800, 0x313}, {0x5d6200, 0x2ea}, {0x579000, 0x2c4}, {0x520800, 0x2a0},
    {0x4cc800, 0x27f}, {0x47ca00, 0x261}, {0x430800, 0x245}, {0x3e8000, 0x22a},
    {0x3a2c00, 0x212}, {0x360800, 0x1fb}, {0x321400, 0x1e5}, {0x2e4a00, 0x1d1},
    {0x2aa800, 0x1be}, {0x272c00, 0x1ac}, {0x23d600, 0x19b}, {0x209e00, 0x18b},
    {0x1d8800, 0x17c}, {0x1a9000, 0x16e}, {0x17ae00, 0x15b}, {0x14f800, 0x15b},
    {0x124400, 0x143}, {0x0fbe00, 0x143}, {0x0d3800, 0x12d}, {0x0ade00, 0x12d},
    {0x088400, 0x11a}, {0x065000, 0x11a}, {0x041c00, 0x108}, {0x020c00, 0x106},
};

/* cpu.c: ppc_approx_reciprocal - what ppc_fres computes. */
static f64 tls_reciprocal(f64 value) {
    u64 bits = tls_u64_f64(value);
    u64 mantissa = bits & 0x000FFFFFFFFFFFFFull;
    u64 sign = bits & 0x8000000000000000ull;
    u64 exponent = bits & 0x7FF0000000000000ull;

    if (mantissa == 0 && exponent == 0)
        return tls_f64_u64(sign | 0x7FF0000000000000ull);
    if (exponent == 0x7FF0000000000000ull) {
        if (mantissa == 0)
            return tls_f64_u64(sign);
        return tls_f64_u64(bits | 0x0008000000000000ull);
    }
    if (exponent < (895ull << 52))
        return tls_f64_u64(sign | 0x47EFFFFFE0000000ull);
    if (exponent >= (1149ull << 52))
        return tls_f64_u64(sign);

    exponent = 0x7FD0000000000000ull - exponent;
    {
        u32 i = (u32)(mantissa >> 37);
        const tls_est* entry = &tls_fres_table[i / 1024u];
        bits = sign | exponent |
               ((u64)(entry->base - (entry->dec * (s32)(i % 1024u) + 1) / 2) << 29);
    }
    return tls_f64_u64(bits);
}

/* cpu.c: ppc_fcmp with ordered=true - LT is set only when both operands are ordered and a < b. */
static int tls_lt(f64 a, f64 b) {
    if (tls_nan(a) || tls_nan(b))
        return 0;
    return a < b;
}

/* psq_store_value, type float: a denormal result is written as +0. */
static u32 tls_st_f32(u32 word) {
    if ((word & 0x7F800000u) == 0u && (word & 0x007FFFFFu) != 0u)
        return 0u;
    return word;
}

/* One paired-single store of both lanes, as psq_st ... 0, 0 writes them. */
static void tls_psq_store2(CPUState* cpu, u32 ea, f64 hi, f64 lo) {
    mem_write32(cpu, ea,      tls_st_f32(tls_u32_f32((f32)hi)));
    mem_write32(cpu, ea + 4u, tls_st_f32(tls_u32_f32((f32)lo)));
}

/* stfs: plain f32 store, NO denormal flush (emitter.c: emit_fstore). */
static void tls_stfs(CPUState* cpu, u32 ea, f64 hi) {
    mem_write32(cpu, ea, tls_u32_f32((f32)hi));
}

u32 tls_native_fn_800B4390(CPUState* cpu, u32 plane, u32 first, u32 count,
                           u32 out, u32 out_count) {
    const u32 fpscr = cpu->fpscr;
    const f64 cst = tls_ext(mem_read32(cpu, 0x807790A8u));       /* f8 lane 0 */

    /* f0 = -psq_l(A); f1 = -psq_l(A+8)  (both lanes; lanes are f32-exact f64s) */
    f64 f0h = tls_ps_neg(tls_ext(mem_read32(cpu, plane + 0u)));
    f64 f0l = tls_ps_neg(tls_ext(mem_read32(cpu, plane + 4u)));
    f64 f1h = tls_ps_neg(tls_ext(mem_read32(cpu, plane + 8u)));
    f64 f1l = tls_ps_neg(tls_ext(mem_read32(cpu, plane + 12u)));

    /* f2 = psq_l(B); f3 = psq_l(B+8), W=1 -> lane 1 is 1.0 */
    f64 f2h = tls_ext(mem_read32(cpu, first + 0u));
    f64 f2l = tls_ext(mem_read32(cpu, first + 4u));
    f64 f3h = tls_ext(mem_read32(cpu, first + 8u));
    f64 f3l = 1.0;

    u32 walk = first + 0xCu;          /* r3 */
    u32 emitted = 0u;                 /* r9 */
    u32 left = count - 1u;            /* r5 */
    u32 k = 0u;

    /* f9 = f2*f0; f10 = f3*f1 + f9; f6 = ps_sum0(f10,f10,f10) = lane0 + lane1 */
    f64 f9h = tls_lane(tls_bin_nan(f2h, f0h, f2h * tls_force25(f0h)));
    f64 f9l = tls_lane(tls_bin_nan(f2l, f0l, f2l * tls_force25(f0l)));
    f64 f10h = tls_lane(tls_fma_nan(f3h, f9h, f1h, tls_single_fma(fpscr, f3h, f1h, f9h)));
    f64 f10l = tls_lane(tls_fma_nan(f3l, f9l, f1l, tls_single_fma(fpscr, f3l, f1l, f9l)));
    f64 f6h = tls_lane(tls_bin_nan(f10h, f10l, f10h + f10l));
    f64 f6l = tls_lane(f10l);

    int lt0 = tls_lt(cst, f6h);       /* ps_cmpo0 cr0, f8, f6 */

    while (k != count) {              /* mtctr count ... bdnz */
        k++;
        {
            /* psq_l f4, 0(r3); psq_l f5, 8(r3), W=1 */
            f64 f4h = tls_ext(mem_read32(cpu, walk + 0u));
            f64 f4l = tls_ext(mem_read32(cpu, walk + 4u));
            f64 f5h = tls_ext(mem_read32(cpu, walk + 8u));
            f64 f5l = 1.0;
            int lt1;

            f64 l9h = tls_lane(tls_bin_nan(f4h, f0h, f4h * tls_force25(f0h)));
            f64 l9l = tls_lane(tls_bin_nan(f4l, f0l, f4l * tls_force25(f0l)));
            f64 l10h = tls_lane(tls_fma_nan(f5h, l9h, f1h, tls_single_fma(fpscr, f5h, f1h, l9h)));
            f64 l10l = tls_lane(tls_fma_nan(f5l, l9l, f1l, tls_single_fma(fpscr, f5l, f1l, l9l)));
            f64 f7h = tls_lane(tls_bin_nan(l10h, l10l, l10h + l10l));
            f64 f7l = tls_lane(l10l);

            lt1 = tls_lt(cst, f7h);   /* ps_cmpo0 cr1, f8, f7 */
            walk += 0xCu;

            if (lt0 && lt1) {
                /* 0x3D8 -> 0x410: both below, emit the point untouched */
                emitted++;
                tls_psq_store2(cpu, out, f4h, f4l);
                tls_stfs(cpu, out + 8u, f5h);
                out += 0xCu;
            } else if (lt0 || lt1) {
                /* 0x3DC: the sign changed between the previous point and this one */
                const f64 denom = f6h - f7h;              /* fsub f10, f6, f7   (double) */
                const f64 recip = tls_reciprocal(denom);  /* fres f9, f10       */
                const f64 t     = recip * f6h;            /* fmul f6, f9, f6    (double) */

                /* ps_sub f9, f4, f2 ; ps_sub f10, f5, f3 */
                const f64 dh = tls_lane(tls_bin_nan(f4h, f2h, f4h - f2h));
                const f64 dl = tls_lane(tls_bin_nan(f4l, f2l, f4l - f2l));
                const f64 eh = tls_lane(tls_bin_nan(f5h, f3h, f5h - f3h));
                const f64 el = tls_lane(tls_bin_nan(f5l, f3l, f5l - f3l));

                /* ps_madds0 f9, f9, f6, f2 / f10, f10, f6, f3 : scalar t times both lanes */
                const f64 oh = tls_lane(tls_fma_nan(dh, f2h, t, tls_single_fma(fpscr, dh, t, f2h)));
                const f64 ol = tls_lane(tls_fma_nan(dl, f2l, t, tls_single_fma(fpscr, dl, t, f2l)));
                const f64 ph = tls_lane(tls_fma_nan(eh, f3h, t, tls_single_fma(fpscr, eh, t, f3h)));
                const f64 pl = tls_lane(tls_fma_nan(el, f3l, t, tls_single_fma(fpscr, el, t, f3l)));

                emitted++;
                tls_psq_store2(cpu, out, oh, ol);
                tls_stfs(cpu, out + 8u, ph);
                out += 0xCu;

                if (lt1) {
                    /* 0x410: the current point is below too, emit it as well */
                    emitted++;
                    tls_psq_store2(cpu, out, f4h, f4l);
                    tls_stfs(cpu, out + 8u, f5h);
                    out += 0xCu;
                }
            }

            /* 0x3B0 tail */
            f2h = f4h; f2l = f4l;
            f3h = f5h; f3l = f5l;
            f6h = f7h; f6l = f7l;
            lt0 = lt1;
            left -= 1u;
            if (left == 0u)
                walk = first;         /* mr r3, r4 - rewind to the first point */
        }
    }

    mem_write32(cpu, out_count, emitted);   /* stw r9, 0x0(r7) */
    return walk;                           /* r3 as the walk leaves it */
}
