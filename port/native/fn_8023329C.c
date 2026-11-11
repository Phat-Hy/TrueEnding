/* Port of effect_evalKeyframeCurve (0x8023329C, 172 B, game_res_effect.c) - evaluate a piecewise
 * linear keyframe curve at t = f1, scale it by f2, and return the result.
 *   ASM: src/game_res_effect.c:367
 *
 * MIXED ARGUMENTS: r3, r4, r5, r6 are integers and f1, f2 are floats. The row declares
 * `u32,u32,u32,u32,f32,f32`, which the generator maps to gpr[3], gpr[4], gpr[5], gpr[6] and fpr[1],
 * fpr[2] (integer and float positions are independent in the PowerPC ABI). f1 is read as the sample
 * point and f2 as the tail operator; f1 is later overwritten with a keyframe value, which is why the
 * body returns f1.
 *
 * WHAT IT DOES:
 *
 *     rec = *(u32*)(r5 + 0x1C) + r4*0xB0;          lwz r5,0x1c(r5); mulli r0,r4,0xb0; add
 *     p   = rec + r3*8;                            slwi r4,r3,3; add r3,r0,r4
 *     n   = *(u32*)(p);                            lwzx r5, r4, r0
 *     kf  = *(u32*)(p + 4);                        lwz r4, 0x4(r3)   -> guest address of 8-byte
 *     f0  = *(f32*)0x808830D0;                                        keyframes {f32 t, f32 v}
 *     if (n - 1 != 0) {                            subi r0,r5,1; mtctr; cmplwi r0,0; ble
 *         for (i = 0; i < n-1; i++, kf += 8) {
 *             if (f1 >= kf[i].t) {                 fcmpo + cror eq,gt,eq = f1 >= t  (ordered)
 *                 if (f1 <= kf[i+1].t) {           fcmpo + cror eq,lt,eq = f1 <= t' (ordered)
 *                     f0 = (f1 - kf[i].t) / (kf[i+1].t - kf[i].t) * (kf[i+1].v - kf[i].v)
 *                          + kf[i].v;              fsubs/fdivs/fmadds
 *                     goto done;
 *                 }
 *             }
 *         }
 *     }
 *   done:
 *     return (r6 != 0) ? f0 * f2 : f0 + f2;        fmuls + f2  /  fadds + f2
 *
 * THE SEGMENT TEST IS INCLUSIVE AT BOTH ENDS (>= on the near key, <= on the far key), and both use
 * the `cror eq,gt,eq` / `cror eq,lt,eq` merge of the fcmpo result, so an UNORDERED compare falls
 * through to the next segment (the merged EQ bit stays clear). The port writes `f1 >= t` and
 * `f1 <= t2` in C, which are false for NaN for the same reason.
 *
 * THE GLOBAL CONSTANT IS GUEST MEMORY AND IS READ AT RUNTIME. `lfs f0, lbl_808830D0` loads an f32
 * from .sdata2 at 0x808830D0 (config/symbols.txt: `lbl_808830D0 = .sdata2:0x808830D0 ... data:float`).
 * Rule 7 forbids HOST state, not guest state, so the port reads the four bytes through mem_read32 and
 * reinterprets them - it does not bake in a constant. This matters: when no segment matches, f0 is
 * still that global and the function returns `g * f2` or `g + f2`.
 *
 * FLOAT PRECISION, MATCHED TO THE REFERENCE BUILD rather than to the C operators. Every single-
 * precision op in the recompiled original goes through cpu.c's binary_single(), which computes the
 * operation in DOUBLE and then rounds to f32 (`force_single`); fmadds goes through ppc_fma() ->
 * single_fma_value() -> fma() with a double-rounding tie fix, which is a correctly-rounded single
 * FMA. The helpers below reproduce exactly that:
 *     tls_fsubs/tls_fadds/tls_fmuls/tls_fdivs = (f32)(op in f64)   - binary_single's pipeline
 *     tls_fmadds = fmaf()                                          - correctly rounded, one rounding
 * The division one is not cosmetic: computing it in f32 instead of f64-then-round can differ by one
 * ulp on a double-rounding boundary, and this value lands in rendered positions.
 * NOT MODELLED, and a reviewer must know it: force_single() also applies the FPSCR NI denormal flush
 * and fma's Gekko tie quirk. The game leaves NI clear (no denormal flush), and a denormal or an
 * exact-tie result would be the only places this body could disagree with the oracle.
 *
 * WRITTEN FOR `-ffp-contract=off` (the native build now passes it). Each non-fused step is its own
 * helper call that rounds once in double and once to f32, and the one FUSED step -
 * `fmadds f0, f3, f0, f1` - is the explicit fmaf() in tls_fmadds(). No expression here depends on
 * the compiler contracting an `a*b+c`, so the flag cannot change this body's results.
 *
 * THE LOOP COUNT IS `n - 1` TAKEN AS `mtctr` AFTER AN UNSIGNED `cmplwi r0,0 ; ble`. So n == 1 skips
 * the loop (ctr 0) and n == 0 enters it with ctr = 0xFFFFFFFF - a 4-billion-iteration runaway that
 * the original would also have. The port keeps the same test (`ctr != 0`), so it inherits the same
 * behaviour rather than silently "fixing" it.
 *
 * Class check: no calls (the only guest access is reads plus the .sdata2 constant), no stores at all,
 * no MMIO. Return: f32 from fpr1 (`fmr f1, f0`).
 */
// PORT-ROW: 0x8023329C  tls_native_fn_8023329C  f32  u32,u32,u32,u32,f32,f32
#include "cpu/cpu.h"
#include "tls_native_cr.h"
#include <math.h>

/* fpr <-> bits, by value. */
static f32 tls_f32_from_bits(u32 bits) {
    union { u32 u; f32 f; } x;
    x.u = bits;
    return x.f;
}

/* cpu.c binary_single(): the operation is done in double and then rounded to f32. */
static f32 tls_fsubs(f32 a, f32 b) { return (f32)((f64)a - (f64)b); }
static f32 tls_fadds(f32 a, f32 b) { return (f32)((f64)a + (f64)b); }
static f32 tls_fmuls(f32 a, f32 b) { return (f32)((f64)a * (f64)b); }
static f32 tls_fdivs(f32 a, f32 b) { return (f32)((f64)a / (f64)b); }
/* cpu.c ppc_fma(): one rounding for the product-sum (plus the single-precision tie fix). */
static f32 tls_fmadds(f32 a, f32 b, f32 c) { return fmaf(a, b, c); }

f32 tls_native_fn_8023329C(CPUState* cpu, u32 r3arg, u32 r4arg, u32 r5arg, u32 r6arg,
                          f32 f1, f32 f2) {
    const u32 base = mem_read32(cpu, r5arg + 0x1Cu);        /* lwz r5, 0x1c(r5) */
    const u32 rec = base + r4arg * 0xB0u;                   /* mulli r0, r4, 0xb0 ; add r0, r5, r0 */
    const u32 p = rec + r3arg * 8u;                         /* slwi r4, r3, 3 ; add r3, r0, r4 */
    const u32 n = mem_read32(cpu, p);                       /* lwzx r5, r4, r0 */
    const u32 kfbase = mem_read32(cpu, p + 4u);             /* lwz r4, 0x4(r3) ; mr r3, r4 */
    ppc_fp_available_inline(cpu, 0x802332A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    f32 f0 = tls_f32_from_bits(mem_read32(cpu, 0x808830D0u));  /* lfs f0, lbl_808830D0 */
    u32 kf = kfbase;                                        /* r3 */
    u32 r7 = 0u;                                            /* li r7, 0x0 */
    u32 ctr = n - 1u;                                       /* subi r0, r5, 0x1 */
    int done = 0;

    tls_cr0_u32(cpu, ctr, 0u);                             /* cmplwi r0, 0x0 ; ble */
    if (ctr != 0u) {
        do {
    ppc_fp_available_inline(cpu, 0x802332D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
            const f32 f5 = tls_f32_from_bits(mem_read32(cpu, kf));       /* lfs f5, 0x0(r3) */
            const u32 nxt = kfbase + (r7 + 1u) * 8u;        /* addi/slwi/add r5, r4, r0 */
    ppc_fp_available_inline(cpu, 0x802332E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
            if (f1 >= f5) {                                 /* fcmpo + cror eq,gt,eq */
    ppc_fp_available_inline(cpu, 0x802332F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
                const f32 f3v = tls_f32_from_bits(mem_read32(cpu, nxt)); /* lfs f3, 0x0(r5) */
    ppc_fp_available_inline(cpu, 0x802332F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
                if (f1 <= f3v) {                            /* fcmpo + cror eq,lt,eq */
    ppc_fp_available_inline(cpu, 0x80233300);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
                    const f32 f4 = tls_fsubs(f1, f5);                        /* fsubs f4, f1, f5 */
    ppc_fp_available_inline(cpu, 0x80233304);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
                    const f32 f0b = tls_f32_from_bits(mem_read32(cpu, nxt + 4u)); /* lfs f0,0x4(r5) */
    ppc_fp_available_inline(cpu, 0x80233308);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
                    const f32 f3d = tls_fsubs(f3v, f5);                      /* fsubs f3, f3, f5 */
    ppc_fp_available_inline(cpu, 0x8023330C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
                    const f32 f1b = tls_f32_from_bits(mem_read32(cpu, kf + 4u)); /* lfs f1,0x4(r3) */
    ppc_fp_available_inline(cpu, 0x80233310);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
                    const f32 f0c = tls_fsubs(f0b, f1b);                     /* fsubs f0, f0, f1 */
    ppc_fp_available_inline(cpu, 0x80233314);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
                    const f32 q = tls_fdivs(f4, f3d);                        /* fdivs f3, f4, f3 */
    ppc_fp_available_inline(cpu, 0x80233318);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
                    f0 = tls_fmadds(q, f0c, f1b);                            /* fmadds f0,f3,f0,f1 */
                    done = 1;
                    break;
                }
            }
            kf += 8u;                                   /* addi r3, r3, 0x8 */
            r7 += 1u;                                   /* addi r7, r7, 0x1 */
        } while (--ctr != 0u);                          /* bdnz */
    }
    (void)done;

    /* lbl_...458: the tail operator selected by r6. */
    ppc_fp_available_inline(cpu, 0x80233334);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_cr0_s32(cpu, (s32)r6arg, 0);                   /* cmpwi r6, 0x0 ; beq */
    if (r6arg != 0u)
        f0 = tls_fmuls(f0, f2);                         /* fmuls f0, f0, f2 */
    else
        f0 = tls_fadds(f0, f2);                         /* fadds f0, f0, f2 */
    ppc_fp_available_inline(cpu, 0x80233340);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    return f0;                                          /* fmr f1, f0 */
}
