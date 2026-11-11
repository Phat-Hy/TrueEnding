#ifndef TLS_PS_H
#define TLS_PS_H

/* =============================================================================================
 * 5c.46 AP-FA: DECISION (a) - THE PAIRED-SINGLE REGISTER MODEL, AND THE `frsqrte` ANSWER.
 *
 * Phase 1's code layer has to transliterate 188 functions whose PowerPC bodies are `asm` blocks in
 * `src/`. The first of them are GEKKO PAIRED-SINGLE math (`vec.c`, `mtx.c`), and the queue's first
 * function that matters (`PSVECMag`) uses `frsqrte` - a hardware approximation with NO host
 * equivalent. `docs/PHASE1_PLATFORM_MODEL.md` section 12.8 named the choice before the session
 * started: reuse the project's one model, or reimplement.
 *
 * THE DECISION: **REUSE THE MODEL**, not an exact 1/sqrt. `tools/DolRecomp/src/cpu/cpu.c` is the
 * reference the runner's 2 259-row timeline was accepted against, and its `frsqrte` is the
 * Dolphin-derived 32-entry estimate table (`frsqrte_table`, cpu.c:1128) walked by
 * `ppc_approx_rsqrt` (cpu.c:1162). A reimplementation over an exact reciprocal square root would
 * be a DIFFERENT FUNCTION: the estimate is only ~5 bits accurate and the caller (`PSVECMag`)
 * refines it with two Newton steps, so the last bits of the result depend on the estimate's value,
 * not only on its accuracy. MEASURED (`python tools/port_code_check.py`): of 4 096 sampled positive
 * inputs the project's model and an exact 1/sqrt differ in the ESTIMATE for 1 794, and differ in
 * the REFINED result - i.e. in what PSVECMag actually returns - for 177. A "just use 1/sqrtf"
 * shortcut would therefore have changed 4.3 % of one function's outputs, silently.
 *
 * WHAT IS COPIED, AND FROM WHERE. Every algorithm below is a TRANSCRIPTION of a cpu.c function,
 * named in its comment, and `tools/port_code_check.py` proves the copy BIT-EXACT against the
 * reference itself (it compiles cpu.c -ffunction-sections and cross-checks 4 248 `frsqrte`
 * outputs plus every primitive over 2 048 random operand pairs). What is NOT copied is the
 * `CPUState*` plumbing: the port has no guest register file, so the register is a `tls_ps` VALUE
 * and the FPU state the models read is the platform layer's modelled FPSCR
 * (`tls_platform_fpscr()`), which is where `mf/mtfs` already lives.
 *
 * WHAT A `tls_ps` IS, EXACTLY. `f64` per lane holding an f32-extended value, because that is what
 * the reference keeps in `fpr[]`/`ps1[]` (`write_paired_result` stores `(f64)(f32)v`, and a
 * `psq_l` of type 0 stores `extend_f32_bits(word)`). Keeping the same representation is what makes
 * the bit-for-bit comparison possible at all; a `float` pair would already be a different model
 * for NaN payloads and denormals.
 *
 * THE TWO DELIBERATE ABSENCES, stated so they are not discovered later:
 *   - NO CR MODEL. `fcmpu` returns its 4-bit compare so a caller can branch on it, but the port
 *     writes no guest CR: CR is volatile across a call in the PPC ABI and every one of these
 *     bodies is a leaf, so nothing can observe the difference. A body that must leave CR0 for its
 *     CONTINUATION needs the chassis's compare shape (`recomp/tls_native_cr.h`), not this.
 *   - NO EXCEPTION DELIVERY. An FP exception the guest has ENABLED is a NAMED FATAL through
 *     `tls_platform_halt()` (the same decision as the platform layer's `rfi`): the port has no PPC
 *     exception model, so trapping is not available and silently ignoring it would be worse.
 *
 * USE: transliterate the `asm` body line by line with these names, in PROGRAM ORDER, because the
 * order IS the specification (AP-ET's lesson (ooo): a decompiled body's asymmetry is part of it).
 * ============================================================================================= */

#include "tls_port_types.h"

typedef struct tls_ps {
    f64 ps0;    /* the even half  - `fpr[]`  in the reference */
    f64 ps1;    /* the odd half   - `ps1[]`  in the reference */
} tls_ps;

/* ---- the register, as data ------------------------------------------------------------------ */
u32   tls_ps_to_bits(f64 half);            /* the chunk's dolrecomp_ps_to_bits (f32 bits of a half) */
f64   tls_ps_from_bits(u32 bits);          /* the chunk's dolrecomp_ps_from_bits (= extend_f32_bits) */
tls_ps tls_ps_make(f32 ps0, f32 ps1);      /* a fresh register from two single-precision values    */
f32   tls_ps_f32(tls_ps v);                /* what `fmr f1, fN` + a single-precision return reads   */

/* ---- the paired-single arithmetic (cpu.c ppc_ps_*_op) --------------------------------------- */
tls_ps tls_ps_add(tls_ps a, tls_ps b);          /* ps_add   fD, fA, fB */
tls_ps tls_ps_sub(tls_ps a, tls_ps b);          /* ps_sub   fD, fA, fB */
tls_ps tls_ps_mul(tls_ps a, tls_ps c);          /* ps_mul   fD, fA, fC */
tls_ps tls_ps_div(tls_ps a, tls_ps b);          /* ps_div   fD, fA, fB */
tls_ps tls_ps_madd(tls_ps a, tls_ps c, tls_ps b);   /* ps_madd   fD, fA, fC, fB */
tls_ps tls_ps_msub(tls_ps a, tls_ps c, tls_ps b);   /* ps_msub   fD, fA, fC, fB */
tls_ps tls_ps_nmadd(tls_ps a, tls_ps c, tls_ps b);  /* ps_nmadd  fD, fA, fC, fB */
tls_ps tls_ps_nmsub(tls_ps a, tls_ps c, tls_ps b);  /* ps_nmsub  fD, fA, fC, fB */
tls_ps tls_ps_muls0(tls_ps a, tls_ps c);        /* ps_muls0 fD, fA, fC  (c.ps0 broadcast)  */
tls_ps tls_ps_muls1(tls_ps a, tls_ps c);        /* ps_muls1 fD, fA, fC  (c.ps1 broadcast)  */
tls_ps tls_ps_madds0(tls_ps a, tls_ps c, tls_ps b); /* ps_madds0 fD, fA, fC, fB */
tls_ps tls_ps_madds1(tls_ps a, tls_ps c, tls_ps b); /* ps_madds1 fD, fA, fC, fB */
tls_ps tls_ps_sum0(tls_ps a, tls_ps c, tls_ps b);   /* ps_sum0  fD, fA, fC, fB */
tls_ps tls_ps_sum1(tls_ps a, tls_ps c, tls_ps b);   /* ps_sum1  fD, fA, fC, fB */
tls_ps tls_ps_merge00(tls_ps a, tls_ps b);      /* ps_merge00 fD, fA, fB */
tls_ps tls_ps_merge01(tls_ps a, tls_ps b);
tls_ps tls_ps_merge10(tls_ps a, tls_ps b);
tls_ps tls_ps_merge11(tls_ps a, tls_ps b);
tls_ps tls_ps_mr(tls_ps a);                     /* ps_mr     fD, fA */
tls_ps tls_ps_neg(tls_ps a);                    /* ps_neg    fD, fA (a BIT operation, both halves) */
tls_ps tls_ps_abs(tls_ps a);                    /* ps_abs    fD, fA */
tls_ps tls_ps_nabs(tls_ps a);                   /* ps_nabs   fD, fA */
tls_ps tls_ps_res(tls_ps b);                    /* ps_res    fD, fB */
tls_ps tls_ps_rsqrte(tls_ps b);                 /* ps_rsqrte fD, fB */

/* ---- the scalar forms the same bodies use --------------------------------------------------- */
f32 tls_frsp(f64 b);                            /* frsp   fD, fB  */
f32 tls_fadds(f64 a, f64 b);                    /* fadds  fD, fA, fB */
f32 tls_fsubs(f64 a, f64 b);                    /* fsubs  fD, fA, fB */
f32 tls_fmuls(f64 a, f64 c);                    /* fmuls  fD, fA, fC - c is 25-bit forced */
f32 tls_fdivs(f64 a, f64 b);                    /* fdivs  fD, fA, fB */
f32 tls_fmadds(f64 a, f64 c, f64 b);            /* fmadds fD, fA, fC, fB */
f32 tls_fmsubs(f64 a, f64 c, f64 b);            /* fmsubs fD, fA, fC, fB */
f32 tls_fnmadds(f64 a, f64 c, f64 b);           /* fnmadds fD, fA, fC, fB */
f32 tls_fnmsubs(f64 a, f64 c, f64 b);           /* fnmsubs fD, fA, fC, fB */
/* `fres` writes BOTH halves of the register (the chunk: `fpr[d] = ps1[d] = result`), so the
 * caller supplies the pair: the value is the f64 estimate, not a single-precision result. */
f64 tls_fres(f64 b);                            /* fres   fD, fB  */
f64 tls_frsqrte(f64 b);                         /* frsqrte fD, fB - THE DECISION, section (a).
                                                 * f64: the estimate is NOT a single-precision
                                                 * result (cpu.c:1346 stores it unrounded). */
int tls_fcmpu(f64 a, f64 b);                    /* fcmpu  crN, fA, fB -> 4-bit compare (1/8/4/2) */

/* ---- the paired-single loads and stores ----------------------------------------------------- */
/* `psq_l fD, D(rA), W, I` / `psq_st fD, D(rA), W, I`: W=1 loads ps1 = 1.0 and stores ps0 only; I
 * selects the GQR (the platform layer models GQR0..7, all zero = raw f32 until the guest writes
 * them). `ea` is the effective address, already added. */
tls_ps tls_psq_load(const void* ea, int w, unsigned gqr_index);
void   tls_psq_store(void* ea, tls_ps value, int w, unsigned gqr_index);

/* The GQR file. It belongs to the platform's SPR state (a `mtspr 912+i`), but the accessors are
 * here because the psq forms are the only reader. Default 0 = float type, scale 0. */
u32  tls_gqr_get(unsigned index);
void tls_gqr_set(unsigned index, u32 value);
void tls_gqr_reset(void);

#endif /* TLS_PS_H */
