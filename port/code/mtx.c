/* =============================================================================================
 * 5c.46 AP-FA: `src/mtx.c`'s first two transliterations - PSMTXMultVec and PSMTXQuat.
 * 5c.46 AP-FL: the third, PSMTXConcat (204 PPC bytes, 0.729 % of the timeline - the largest single
 * leaf of `atn_HUD_projectWorldPoints`'s 22-body closure and worth more than the whole remaining
 * 166-symbol queue put together).
 *
 * Same discipline as `vec.c`: one C statement per PowerPC instruction, in program order, with the
 * register file as C locals, and the arithmetic from `tls_ps.h` / `tls_ppc_fp.c` (transcriptions of
 * the runner's own models). `tools/port_code_check.py` compares both functions bit-for-bit against
 * the reference model.
 *
 * THE MATRIX LAYOUT is MWCC's `Mtx` type: `f32 m[3][4]`, row-major, with the fourth column a
 * constant that `PSMTXMultVec` reads as `{m[0][3], m[1][3], m[2][3]}` and the vector as a fourth
 * component of 1.0 - which is exactly what the `psq_l ..., 1, 0` (W=1) form supplies.
 * ============================================================================================= */

#include "tls_guest_api.h"
#include "tls_ps.h"
#include "tls_be.h"

/* ---------------------------------------------------------------------------------------------
 * void PSMTXMultVec(const Mtx m, const Vec* src, Vec* dst)
 *
 *   psq_l   f0, 0x0(r4), 0, 0      f0 = {s0, s1}
 *   psq_l   f2, 0x0(r3), 0, 0      f2 = {m00, m01}
 *   psq_l   f1, 0x8(r4), 1, 0      f1 = {s2, 1.0}
 *   ps_mul  f4, f2, f0             {m00*s0, m01*s1}
 *   psq_l   f3, 0x8(r3), 0, 0      f3 = {m02, m03}
 *   ps_madd f5, f3, f1, f4         {m02*s2 + m00*s0, m03*1 + m01*s1}
 *   psq_l   f8, 0x10(r3), 0, 0     f8 = {m10, m11}
 *   ps_sum0 f6, f5, f6, f5         f6.ps0 = f5.ps0 + f5.ps1     <- dst[0]
 *   psq_l   f9, 0x18(r3), 0, 0     f9 = {m12, m13}
 *   ps_mul  f10, f8, f0            {m10*s0, m11*s1}
 *   psq_st  f6, 0x0(r5), 1, 0      dst[0]
 *   ps_madd f11, f9, f1, f10       {m12*s2 + m10*s0, m13 + m11*s1}
 *   psq_l   f2, 0x20(r3), 0, 0     f2 = {m20, m21}
 *   ps_sum0 f12, f11, f12, f11     f12.ps0 = f11.ps0 + f11.ps1   <- dst[1]
 *   psq_l   f3, 0x28(r3), 0, 0     f3 = {m22, m23}
 *   ps_mul  f4, f2, f0             {m20*s0, m21*s1}
 *   psq_st  f12, 0x4(r5), 1, 0     dst[1]
 *   ps_madd f5, f3, f1, f4         {m22*s2 + m20*s0, m23 + m21*s1}
 *   ps_sum0 f6, f5, f6, f5         f6.ps0 = f5.ps0 + f5.ps1     <- dst[2]
 *   psq_st  f6, 0x8(r5), 1, 0      dst[2]
 *   blr
 *
 * NOTE THE THIRD `ps_sum0` READS f6, which still holds dst[0] - only its odd half is read, and the
 * store ignores it. Transcribed as written rather than "simplified", because a simplification is
 * how a body stops being the specification.
 * ------------------------------------------------------------------------------------------- */
void PSMTXMultVec(const void* m_, const void* src_, void* dst_) {
    const u8* m = (const u8*)m_;
    const u8* src = (const u8*)src_;
    u8* dst = (u8*)dst_;
    tls_ps f0, f1, f2, f3, f4, f5, f6, f8, f9, f10, f11, f12;

    f0 = tls_psq_load(src + 0x0, 0, 0);
    f2 = tls_psq_load(m + 0x0, 0, 0);
    f1 = tls_psq_load(src + 0x8, 1, 0);
    f4 = tls_ps_mul(f2, f0);
    f3 = tls_psq_load(m + 0x8, 0, 0);
    f5 = tls_ps_madd(f3, f1, f4);
    f8 = tls_psq_load(m + 0x10, 0, 0);
    f6 = tls_ps_sum0(f5, f6, f5);
    f9 = tls_psq_load(m + 0x18, 0, 0);
    f10 = tls_ps_mul(f8, f0);
    tls_psq_store(dst + 0x0, f6, 1, 0);
    f11 = tls_ps_madd(f9, f1, f10);
    f2 = tls_psq_load(m + 0x20, 0, 0);
    f12 = tls_ps_sum0(f11, f12, f11);
    f3 = tls_psq_load(m + 0x28, 0, 0);
    f4 = tls_ps_mul(f2, f0);
    tls_psq_store(dst + 0x4, f12, 1, 0);
    f5 = tls_ps_madd(f3, f1, f4);
    f6 = tls_ps_sum0(f5, f6, f5);
    tls_psq_store(dst + 0x8, f6, 1, 0);
}

/* ---------------------------------------------------------------------------------------------
 * void PSMTXQuat(Mtx m, const Quaternion* q)
 *
 * The quaternion-to-matrix build, transcribed instruction for instruction. Two shapes worth
 * knowing before reading it:
 *   - the reciprocal-square-magnitude is a SCALAR `fres` fed to a PAIRED-SINGLE Newton step, and
 *     `fres` writes BOTH halves of f13 while `frsqrte` writes only the even one (the chunk's own
 *     rendering: `ctx->fpr[9] = ctx->ps1[9] = result;` vs `ctx->fpr[7] = result;`);
 *   - the odd halves are NOT dead: `ps_merge10 f7, f11, f0` stores f11's ODD half at m[7], so the
 *     lanes that flow through ps_nmsub/ps_mul must be the reference's lanes, not a broadcast.
 * A second independent reading of every line is the chunk's rendering at 0x805F9190 in
 * `build/recomp/generated/chunks/chunk_0381_text1_805F81C0.c`; the operand order below is that
 * reading's, not a re-derivation.
 * ------------------------------------------------------------------------------------------- */
static tls_ps tls_bc(f32 v) { return tls_ps_make(v, v); }   /* a single-precision result: both halves */

/* ---------------------------------------------------------------------------------------------
 * void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab)      retail 0x805F89F0, 51 instructions
 *
 * THE AFFINE PRODUCT, written as MWCC wrote it: `ab = a * b` in the Mtx layout
 * (`f32 m[3][4]`, row-major, whose fourth column is the translation). Every one of the 24
 * arithmetic instructions is a `ps_muls0`/`ps_madds0`/`ps_madds1`/`ps_madd` over PAIRS, so the
 * pair boundaries - not a scalar loop - are what the numbers depend on.
 *
 * Two readings agree instruction for instruction, register for register:
 *   - `src/PSMTX.c` line 43's `asm` block;
 *   - `python tools/port_retail.py 0x805F89F0 204 --follow` (chunk_0381_text1_805F81C0.c), which
 *     also settles the two things a re-derivation guesses wrong:
 *     `lis r6,-32632` + `addi r6,r6,-6216` is 0x8087E7B8 (NOT 0x8078E7B8: the high half is 0x8088,
 *     because -32632 as u16 is 32904) and the pair there is {0.0, 1.0} - the affine "1" that the
 *     three `ps_madds1 fN, f31, fM, ...` steps multiply the translation column by.
 *
 * The prologue's `stwu`/`stfd`/`lfd`/`addi r1` are the ABI, not the arithmetic: this layer has no
 * guest stack (AP-FD refusal #3), and the three saved registers are dead outside the body.
 *
 * THE THIRD COLUMN IS NOT A PRODUCT OF FOUR TERMS: `ps_madds1 f13, f31, f1, f13` adds
 * `f31.ps1 * a03` to the ODD half only, because `ps_madds1` broadcasts f31's odd element = 1.0 and
 * f31's even element is 0.0 - which is why `f31` is a PAIR and not a broadcast.
 * ------------------------------------------------------------------------------------------- */
void PSMTXConcat(const void* a_, const void* b_, void* ab_) {
    const u8* a = (const u8*)a_;
    const u8* b = (const u8*)b_;
    u8* ab = (u8*)ab_;
    tls_ps f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10, f11, f12, f13, f14, f15, f31;

    f0 = tls_psq_load(a + 0x0, 0, 0);            /* psq_l   f0, 0(r3)     a00,a01 */
    f6 = tls_psq_load(b + 0x0, 0, 0);            /* psq_l   f6, 0(r4)     b00,b01 */
    f7 = tls_psq_load(b + 0x8, 0, 0);            /* psq_l   f7, 8(r4)     b02,b03 */
    f8 = tls_psq_load(b + 0x10, 0, 0);           /* psq_l   f8, 16(r4)    b10,b11 */
    f12 = tls_ps_muls0(f6, f0);                  /* ps_muls0 f12, f6, f0  {b00*a00, b01*a00} */
    f2 = tls_psq_load(a + 0x10, 0, 0);           /* psq_l   f2, 16(r3)    a10,a11 */
    f13 = tls_ps_muls0(f7, f0);                  /* ps_muls0 f13, f7, f0  {b02*a00, b03*a00} */
    f31 = tls_psq_load(&lbl_8087E7B8, 0, 0);     /* psq_l   f31, 0(r6)    {0.0, 1.0} */
    f14 = tls_ps_muls0(f6, f2);                  /* ps_muls0 f14, f6, f2  {b00*a10, b01*a10} */
    f9 = tls_psq_load(b + 0x18, 0, 0);           /* psq_l   f9, 24(r4)    b12,b13 */
    f15 = tls_ps_muls0(f7, f2);                  /* ps_muls0 f15, f7, f2  {b02*a10, b03*a10} */
    f1 = tls_psq_load(a + 0x8, 0, 0);            /* psq_l   f1, 8(r3)     a02,a03 */
    f12 = tls_ps_madds1(f8, f0, f12);            /* ps_madds1 f12, f8, f0, f12 */
    f3 = tls_psq_load(a + 0x18, 0, 0);           /* psq_l   f3, 24(r3)    a12,a13 */
    f14 = tls_ps_madds1(f8, f2, f14);            /* ps_madds1 f14, f8, f2, f14 */
    f10 = tls_psq_load(b + 0x20, 0, 0);          /* psq_l   f10, 32(r4)   b20,b21 */
    f13 = tls_ps_madds1(f9, f0, f13);            /* ps_madds1 f13, f9, f0, f13 */
    f11 = tls_psq_load(b + 0x28, 0, 0);          /* psq_l   f11, 40(r4)   b22,b23 */
    f15 = tls_ps_madds1(f9, f2, f15);            /* ps_madds1 f15, f9, f2, f15 */
    f4 = tls_psq_load(a + 0x20, 0, 0);           /* psq_l   f4, 32(r3)    a20,a21 */
    f5 = tls_psq_load(a + 0x28, 0, 0);           /* psq_l   f5, 40(r3)    a22,a23 */
    f12 = tls_ps_madds0(f10, f1, f12);           /* ps_madds0 f12, f10, f1, f12 */
    f13 = tls_ps_madds0(f11, f1, f13);           /* ps_madds0 f13, f11, f1, f13 */
    f14 = tls_ps_madds0(f10, f3, f14);           /* ps_madds0 f14, f10, f3, f14 */
    f15 = tls_ps_madds0(f11, f3, f15);           /* ps_madds0 f15, f11, f3, f15 */
    tls_psq_store(ab + 0x0, f12, 0, 0);          /* psq_st  f12, 0(r5)    ab[0], ab[1] */
    f2 = tls_ps_muls0(f6, f4);                   /* ps_muls0 f2, f6, f4 */
    f13 = tls_ps_madds1(f31, f1, f13);           /* ps_madds1 f13, f31, f1, f13 */
    f0 = tls_ps_muls0(f7, f4);                   /* ps_muls0 f0, f7, f4 */
    tls_psq_store(ab + 0x10, f14, 0, 0);         /* psq_st  f14, 16(r5)   ab[4], ab[5] */
    f15 = tls_ps_madds1(f31, f3, f15);           /* ps_madds1 f15, f31, f3, f15 */
    tls_psq_store(ab + 0x8, f13, 0, 0);          /* psq_st  f13, 8(r5)    ab[2], ab[3] */
    f2 = tls_ps_madds1(f8, f4, f2);              /* ps_madds1 f2, f8, f4, f2 */
    f0 = tls_ps_madds1(f9, f4, f0);              /* ps_madds1 f0, f9, f4, f0 */
    f2 = tls_ps_madds0(f10, f5, f2);             /* ps_madds0 f2, f10, f5, f2 */
    tls_psq_store(ab + 0x18, f15, 0, 0);         /* psq_st  f15, 24(r5)   ab[6], ab[7] */
    f0 = tls_ps_madds0(f11, f5, f0);             /* ps_madds0 f0, f11, f5, f0 */
    tls_psq_store(ab + 0x20, f2, 0, 0);          /* psq_st  f2, 32(r5)    ab[8], ab[9] */
    f0 = tls_ps_madds1(f31, f5, f0);             /* ps_madds1 f0, f31, f5, f0 */
    tls_psq_store(ab + 0x28, f0, 0, 0);          /* psq_st  f0, 40(r5)    ab[10], ab[11] */
}

void PSMTXQuat(void* m_, const void* q_) {
    u8* m = (u8*)m_;
    const u8* q = (const u8*)q_;
    tls_ps f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10, f11, f12, f13;

    f4 = tls_psq_load(q + 0x0, 0, 0);            /* psq_l  f4, 0(r4), 0, 0    f4 = {q0, q1} */
    f5 = tls_psq_load(q + 0x8, 0, 0);            /* psq_l  f5, 8(r4), 0, 0    f5 = {q2, q3} */
    f6 = tls_ps_mul(f4, f4);                     /* ps_mul f6, f4, f4   {q0^2, q1^2} */
    f1 = tls_bc(tls_bef32_ld(&lbl_80888550));    /* lfs    f1, -80(r2)  = 1.0 (the SDA2 read) */
    f9 = tls_ps_merge10(f4, f4);                 /* ps_merge10 f9, f4, f4   {q1, q0} */
    f0 = tls_bc(tls_fsubs(f1.ps0, f1.ps0));      /* fsubs  f0, f1, f1   = 0 */
    f8 = tls_ps_madd(f5, f5, f6);                /* ps_madd f8, f5, f5, f6   {q2^2+q0^2, q3^2+q1^2} */
    f10 = tls_ps_muls1(f5, f5);                  /* ps_muls1 f10, f5, f5  {q2*q3, q3*q3} */
    tls_psq_store(m + 0xc, f0, 1, 0);            /* psq_st f0, 12(r3), 1, 0   m[3] = 0 */
    f2 = tls_bc(tls_fadds(f1.ps0, f1.ps0));      /* fadds  f2, f1, f1   = 2 */
    f3 = tls_ps_sum0(f8, f8, f8);                /* ps_sum0 f3, f8, f8, f8  {norm^2, f8.ps1} */
    tls_psq_store(m + 0x2c, f0, 1, 0);           /* psq_st f0, 44(r3), 1, 0   m[11] = 0 */
    f7 = tls_ps_mul(f5, f5);                     /* ps_mul f7, f5, f5   {q2^2, q3^2} */
    f12 = tls_ps_madd(f4, f9, f10);              /* ps_madd f12, f4, f9, f10 */
    f13 = tls_bc(tls_fres(f3.ps0));              /* fres   f13, f3   - 1/norm^2, BOTH halves */
    f3 = tls_ps_nmsub(f3, f13, f2);              /* ps_nmsub f3, f3, f13, f2 */
    f11 = tls_ps_muls1(f9, f5);                  /* ps_muls1 f11, f9, f5 */
    f10 = tls_ps_msub(f4, f9, f10);              /* ps_msub f10, f4, f9, f10 */
    f3 = tls_ps_mul(f13, f3);                    /* ps_mul  f3, f13, f3 */
    f9 = tls_ps_madds0(f4, f5, f11);             /* ps_madds0 f9, f4, f5, f11 */
    f8 = tls_ps_sum1(f7, f8, f6);                /* ps_sum1 f8, f7, f8, f6 */
    f3 = tls_bc(tls_fmuls(f3.ps0, f2.ps0));      /* fmuls  f3, f3, f2  - SCALAR: both halves */
    f11 = tls_ps_nmsub(f11, f2, f9);             /* ps_nmsub f11, f11, f2, f9 */
    f6 = tls_ps_sum0(f6, f6, f6);                /* ps_sum0 f6, f6, f6, f6 */
    f9 = tls_ps_mul(f9, f3);                     /* ps_mul  f9, f9, f3 */
    f11 = tls_ps_mul(f11, f3);                   /* ps_mul  f11, f11, f3 */
    f8 = tls_ps_nmsub(f8, f3, f1);               /* ps_nmsub f8, f8, f3, f1 */
    tls_psq_store(m + 0x8, f9, 1, 0);            /* psq_st f9, 8(r3), 1, 0    m[2] */
    f12 = tls_ps_mul(f12, f3);                   /* ps_mul  f12, f12, f3 */
    f10 = tls_ps_mul(f10, f3);                   /* ps_mul  f10, f10, f3 */
    f7 = tls_ps_merge10(f11, f0);                /* ps_merge10 f7, f11, f0 */
    f5 = tls_ps_merge00(f12, f8);                /* ps_merge00 f5, f12, f8 */
    f4 = tls_ps_merge10(f8, f10);                /* ps_merge10 f4, f8, f10 */
    tls_psq_store(m + 0x18, f7, 0, 0);           /* psq_st f7, 24(r3), 0, 0   m[6], m[7] */
    f13 = tls_ps_merge01(f11, f9);               /* ps_merge01 f13, f11, f9 */
    f6 = tls_ps_nmsub(f6, f3, f1);               /* ps_nmsub f6, f6, f3, f1 */
    tls_psq_store(m + 0x10, f5, 0, 0);           /* psq_st f5, 16(r3), 0, 0   m[4], m[5] */
    tls_psq_store(m + 0x28, f6, 1, 0);           /* psq_st f6, 40(r3), 1, 0   m[10] */
    tls_psq_store(m + 0x0, f4, 0, 0);            /* psq_st f4, 0(r3), 0, 0    m[0], m[1] */
    tls_psq_store(m + 0x20, f13, 0, 0);          /* psq_st f13, 32(r3), 0, 0  m[8], m[9] */
}
