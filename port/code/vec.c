/* =============================================================================================
 * 5c.46 AP-FA: THE FIRST TRANSLITERATIONS - `src/vec.c`'s three GEKKO vector functions.
 *
 * Each function below is a LINE-BY-LINE transliteration of the PowerPC `asm` body that
 * `tools/port_split.py` removed from `src/vec.c`, in the body's own program order, because the
 * order IS the specification (AP-ET (ooo): a decompiled body's asymmetry is part of it - and here
 * the asymmetry is the grouping of the dot product: `ps_madd` fuses the FIRST pair and `ps_sum0`
 * adds the SECOND product to it, so `(a0*b0 + a1*b1) + a2*b2`, not `a0*b0 + (a1*b1 + a2*b2)`).
 *
 * The arithmetic goes through `port/include/tls_ps.h` (the register) and `tls_ppc_fp.c` (the
 * model), which are transcriptions of the RUNNER's own `ppc_ps_*` / `ppc_f*` models - the
 * reference the accepted timeline was measured against. `tools/port_code_check.py` proves the
 * whole function bit-for-bit against that reference over random inputs, so "it is the same
 * algorithm" is a measurement here, not a reading.
 *
 * GUEST MEMORY. The arguments are guest addresses (a `vec` is three big-endian f32 in MEM1), so a
 * load goes through `tls_be32_ld`/`tls_bef32_ld` and a store through the `psq_st` accessor.
 * `psq_l fN, D(rA), W, I` with W=0 loads a PAIR of f32; with W=1 it loads one f32 and sets the odd
 * half to 1.0; `psq_st` with W=1 stores only the even half - that is what makes PSMTXMultVec's
 * three single results possible.
 * ============================================================================================= */

#include "tls_guest_api.h"
#include "tls_ps.h"
#include "tls_be.h"

/* `lfs fN, D(rA)`: a single-precision load writes BOTH halves of the register (fpr and ps1), which
 * is why the bodies below can hand an `lfs` result straight to a `ps_*` form. */
static tls_ps tls_lfs(const void* ea) {
    f32 v = tls_bef32_ld(ea);
    return tls_ps_make(v, v);
}

/* ---------------------------------------------------------------------------------------------
 * f32 PSVECDotProduct(const Vec* a, const Vec* b)
 *
 *   psq_l   f2, 0x4(r3), 0, 0      f2 = {a1, a2}
 *   psq_l   f3, 0x4(r4), 0, 0      f3 = {b1, b2}
 *   ps_mul  f2, f2, f3             f2 = {a1*b1, a2*b2}
 *   psq_l   f5, 0x0(r3), 0, 0      f5 = {a0, a1}
 *   psq_l   f4, 0x0(r4), 0, 0      f4 = {b0, b1}
 *   ps_madd f3, f5, f4, f2         f3 = {a0*b0 + a1*b1 (fused), a1*b1 + a2*b2}
 *   ps_sum0 f1, f3, f2, f2         f1 = {f3.ps0 + f2.ps1, f2.ps1}
 *   blr                            -> f1
 * ------------------------------------------------------------------------------------------- */
f32 PSVECDotProduct(const void* a_, const void* b_) {
    const u8* a = (const u8*)a_;
    const u8* b = (const u8*)b_;
    tls_ps f2, f3, f4, f5, f1;

    f2 = tls_psq_load(a + 0x4, 0, 0);
    f3 = tls_psq_load(b + 0x4, 0, 0);
    f2 = tls_ps_mul(f2, f3);
    f5 = tls_psq_load(a + 0x0, 0, 0);
    f4 = tls_psq_load(b + 0x0, 0, 0);
    f3 = tls_ps_madd(f5, f4, f2);
    f1 = tls_ps_sum0(f3, f2, f2);
    return tls_ps_f32(f1);
}

/* ---------------------------------------------------------------------------------------------
 * f32 PSVECSquareMag(const Vec* v)
 *
 *   psq_l   f0, 0x0(r3), 0, 0      f0 = {v0, v1}
 *   lfs     f1, 0x8(r3)            f1 = {v2, v2}
 *   ps_mul  f0, f0, f0             f0 = {v0*v0, v1*v1}
 *   ps_madd f1, f1, f1, f0         f1 = {v2*v2 + v0*v0, ...}
 *   ps_sum0 f1, f1, f0, f0         f1 = {f1.ps0 + f0.ps1, f0.ps1}
 *   blr                            -> f1  = (v2^2 + v0^2) + v1^2
 * ------------------------------------------------------------------------------------------- */
f32 PSVECSquareMag(const void* v_) {
    const u8* v = (const u8*)v_;
    tls_ps f0, f1;

    f0 = tls_psq_load(v + 0x0, 0, 0);
    f1 = tls_lfs(v + 0x8);
    f0 = tls_ps_mul(f0, f0);
    f1 = tls_ps_madd(f1, f1, f0);
    f1 = tls_ps_sum0(f1, f0, f0);
    return tls_ps_f32(f1);
}

/* ---------------------------------------------------------------------------------------------
 * f32 PSVECMag(const Vec* v)
 *
 *   psq_l   f0, 0x0(r3), 0, 0      f0 = {v0, v1}
 *   lfs     f4, lbl_80888578       f4 = 0.5      (the Newton constants live in .sdata2)
 *   ps_mul  f0, f0, f0
 *   lfs     f1, 0x8(r3)            f1 = {v2, v2}
 *   fsubs   f2, f4, f4             f2 = 0.0      - computed, not assumed: it is the compare's
 *                                                  right operand and an sNaN would show
 *   ps_madd f1, f1, f1, f0
 *   ps_sum0 f1, f1, f0, f0         f1 = mag^2
 *   fcmpu   cr0, f1, f2            compare mag^2 with 0
 *   beqlr                          a ZERO magnitude returns early. (An unordered compare in the
 *                                  reference model writes compare=1, which has EQ CLEAR, so a NaN
 *                                  does NOT take this branch - it goes through the estimate and
 *                                  comes out NaN.)
 *   frsqrte f0, f1                 THE ESTIMATE (decision (a): the project's model, not 1/sqrt)
 *   lfs     f3, lbl_8088857C       f3 = 3.0
 *   fmuls   f2, f0, f0             y*y
 *   fmuls   f0, f0, f4             0.5*y
 *   fnmsubs f2, f2, f1, f3         3 - y*y*x
 *   fmuls   f0, f2, f0             0.5*y*(3 - y*y*x)      = the refined 1/sqrt
 *   fmuls   f1, f1, f0             x * that               = sqrt(x)
 *   blr                            -> f1
 * ------------------------------------------------------------------------------------------- */
f32 PSVECMag(const void* v_) {
    const u8* v = (const u8*)v_;
    tls_ps f0, f1;
    f64 f0s, f1s, f2, f3, f4;

    f0 = tls_psq_load(v + 0x0, 0, 0);
    f4 = (f64)tls_bef32_ld(&lbl_80888578);
    f0 = tls_ps_mul(f0, f0);
    f1 = tls_lfs(v + 0x8);
    f2 = (f64)tls_fsubs(f4, f4);
    f1 = tls_ps_madd(f1, f1, f0);
    f1 = tls_ps_sum0(f1, f0, f0);
    f1s = f1.ps0;                                /* f1 is a scalar from here on */
    if (tls_fcmpu(f1s, f2) & 2)                  /* fcmpu cr0, f1, f2 ; beqlr */
        return (f32)f1s;
    f0s = tls_frsqrte(f1s);                      /* frsqrte f0, f1 - an f64 ESTIMATE */
    f3 = (f64)tls_bef32_ld(&lbl_8088857C);
    f2 = (f64)tls_fmuls(f0s, f0s);
    f0s = (f64)tls_fmuls(f0s, f4);
    f2 = (f64)tls_fnmsubs(f2, f1s, f3);
    f0s = (f64)tls_fmuls(f2, f0s);
    f1s = (f64)tls_fmuls(f1s, f0s);
    return (f32)f1s;
}
