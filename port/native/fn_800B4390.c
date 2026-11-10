/* Port of fn_800B4390 (0x800B4390, 252 B, game_sprite.c) - a marching segment walk: it evaluates a
 * plane/parameter at successive points of a polyline and emits the points where the sign of that
 * parameter changes, interpolating the crossing. r6 = output point buffer, r7 = &count.
 *
 * REVIVED FROM port/decompiled/HOLD.txt (5c.46 AP-DE). The hold's reason was "PARTIAL: duplicates
 * ~150 lines of cpu.c's PSQ model (needs the exported layer)", and that was exact: the first body
 * re-implemented force_25_bit, the fma tie correction, the sign-bit ps_neg, Dolphin's 32-entry fres
 * table and the psq_st denormal flush. Every one of those is exported now (ppc_ps_mul_op /
 * ppc_ps_madd_op / ppc_ps_sum0 / ppc_ps_madds0 / ppc_ps_sub_op / ppc_fres / ppc_fma / ppc_fcmp /
 * ppc_psq_load / ppc_psq_store), so this body calls THE SAME HELPERS THE RECOMPILED CHUNK CALLS and
 * cannot disagree with the reference about a semantics. Nothing here is re-derived; the only local
 * helpers are the three the chunk INLINES (ps_neg's sign-bit xor, ps_mr, mcrf) and stfs, each copied
 * from emitter.c's own emission for that opcode and labelled with it.
 *
 * It is a LEAF with one self-contained loop, so it is a WHOLE-FUNCTION body: no pieces, no 5th/6th
 * column, and no in-block call. The loop's yields are the oracle's guard, so the charge is exact
 * without credit arithmetic.
 *
 * Read off the assembly (r3 = plane, r4 = first point, r5 = N, r6 = out, r7 = &count):
 *   f8 = psq_l(0x807790A8)                  the constant the sign test is against (lane 0)
 *   f0 = -psq_l(plane), f1 = -psq_l(plane+8) negate both lanes (ps_neg = sign-bit xor)
 *   f2 = psq_l(first), f3 = psq_l(first+8), W=1   lane 1 of f3 becomes 1.0
 *   r3 = first + 0xC ; f9 = f2*f0 ; f10 = f3*f1 + f9 ; f6 = ps_sum0(f10) ; CR0 = f8 < f6
 *   repeat N times (mtctr N / bdnz):
 *       f4 = psq_l(r3), f5 = psq_l(r3+8), W=1 ; same product -> f7 ; CR1 = f8 < f7 ; r3 += 0xC
 *       CR0.LT && CR1.LT   -> emit THIS point as it is                    (0x42C -> 0x464)
 *       CR0.LT only        -> emit the interpolated crossing              (0x430 ... 0x460)
 *       CR1.LT only        -> emit the crossing, then this point          (0x430, 0x45C -> 0x464)
 *       neither            -> emit nothing
 *       tail (0x404): f2,f3,f6 = f4,f5,f7 ; CR0 = CR1 ; r5-- ;
 *                     if (r5 == 0) r3 = first (rewind) ; bdnz
 *   *r7 = number of points emitted ; r3 is left at the pointer the walk finished on.
 *
 * Two faithful details a "cleaner" body would lose:
 *   * the rewind fires on the iteration where r5 reaches 0, i.e. the SECOND-TO-LAST one for N >= 2
 *     and never for N == 1, so the last iteration re-walks the first segment. That is the original's
 *     behaviour (bc 4,10 SKIPS the rewind when r5 == 0) and it is what r3 returns.
 *   * psq_l(f5, +8, W=1) leaves lane 1 at 1.0 and the +0xC stride means the W=0 loads read 4 bytes
 *     past a 3-float point (the next point's x, or past the end on the last one); the over-read is
 *     part of the behaviour and ppc_psq_load reproduces it.
 * PSQ stores flush a denormal to +0 (ppc_psq_store, type 0) while stfs does NOT (emit_fstore) - the
 * pair appears at every emit site, in that order.
 *
 * Not reproduced, deliberately: count == 0. The original's bdnz would decrement 0 to 0xFFFFFFFF and
 * spin; a body that returns is not a divergence any input the game produces can see.
 */
// PORT-ROW: 0x800B4390  tls_native_fn_800B4390  u32  u32,u32,u32,u32,u32
#include <string.h>
#include "cpu/cpu.h"

/* --- the forms the chunk INLINES (tools/DolRecomp/src/backend/emitter.c), copied opcode for opcode - */

/* PPC_OP_PS_NEG: a sign-bit xor on each lane's f32 pattern, so -0.0 stays -0.0 and a NaN's sign
 * flips. A C unary minus would round-trip through f64 and is not the same operation. */
static void tls_ps_neg_pair(CPUState* cpu, u8 d, u8 b) {
    f32 f;
    u32 bits;
    f = (f32)cpu->fpr[b]; memcpy(&bits, &f, 4); bits ^= 0x80000000u; memcpy(&f, &bits, 4);
    cpu->fpr[d] = (f64)f;
    f = (f32)cpu->ps1[b]; memcpy(&bits, &f, 4); bits ^= 0x80000000u; memcpy(&f, &bits, 4);
    cpu->ps1[d] = (f64)f;
}

/* PPC_OP_PS_MR: both lanes. */
static void tls_ps_mr(CPUState* cpu, u8 d, u8 b) {
    cpu->fpr[d] = cpu->fpr[b];
    cpu->ps1[d] = cpu->ps1[b];
}

/* PPC_OP_MCRF: copy one 4-bit CR field. cr_field_shift(f) = 4 * (7 - f), CR0 at bits 28..31. */
static void tls_mcrf(CPUState* cpu, u8 d, u8 s) {
    const u32 dst = 4u * (7u - (u32)d);
    const u32 src = 4u * (7u - (u32)s);
    const u32 bits = (cpu->cr >> src) & 0xFu;
    cpu->cr = (cpu->cr & ~(0xFu << dst)) | (bits << dst);
}

/* A bc's BI, packed the way ppc_fcmp packs a field: LT is 0x8 of the field. BI=0 -> CR0.LT,
 * BI=4 -> CR1.LT. */
static int tls_cr_lt(u32 cr, u32 field) {
    return (cr & (0x8u << (4u * (7u - field)))) != 0u;
}

/* stfs: the SINGLE of lane 0 and NO denormal flush (emitter.c emit_fstore) - unlike psq_st. */
static void tls_stf32(CPUState* cpu, u32 ea, u8 s) {
    f32 value = (f32)cpu->fpr[s];
    u32 bits;
    memcpy(&bits, &value, 4);
    mem_write32(cpu, ea, bits);
}

/* 0x464: r9++, psq_st f4,0(r6),0,0 ; stfs f5,8(r6) ; r6 += 12 - the current point as it stands. */
static void tls_emit_point(CPUState* cpu, u32* r6, u32* r9) {
    *r9 += 1u;
    ppc_psq_store(cpu, 4u, *r6, false, 0u, false, 0x800B4468u);
    tls_stf32(cpu, *r6 + 8u, 5u);
    *r6 += 12u;
}

/* 0x430..0x458: the interpolated crossing. f6 holds the previous scalar and f7 the current one; the
 * parameter t = f6 / (f6 - f7) (a DOUBLE fsub, a fres and a DOUBLE fmul), then the point is
 * previous + t * (current - previous) in paired single, with t as the s0 scalar. */
static void tls_emit_cross(CPUState* cpu, u32* r6, u32* r9) {
    ppc_fsub(cpu, 10u, 6u, 7u);                    /* fsub  f10, f6, f7 */
    {                                               /* fres  f9, f10: the pair rule, both halves */
        f64 result;
        if (ppc_fres(cpu, cpu->fpr[10], &result)) { cpu->fpr[9] = cpu->ps1[9] = result; }
    }
    ppc_fmul(cpu, 6u, 9u, 6u);                     /* fmul  f6, f9, f6 */
    ppc_ps_sub_op(cpu, 9u, 4u, 2u);                /* ps_sub f9, f4, f2 */
    ppc_ps_sub_op(cpu, 10u, 5u, 3u);               /* ps_sub f10, f5, f3 */
    ppc_ps_madds0(cpu, 9u, 9u, 6u, 2u);            /* ps_madds0 f9, f9, f6, f2 */
    ppc_ps_madds0(cpu, 10u, 10u, 6u, 3u);          /* ps_madds0 f10, f10, f6, f3 */
    ppc_psq_store(cpu, 9u, *r6, false, 0u, false, 0x800B444Cu);   /* psq_st f9, 0(r6), 0, 0 */
    tls_stf32(cpu, *r6 + 8u, 10u);                 /* stfs  f10, 8(r6) */
    *r6 += 12u;                                    /* addi  r6, r6, 12 */
    *r9 += 1u;                                     /* addi  r9, r9, 1 */
}

u32 tls_native_fn_800B4390(CPUState* cpu, u32 plane, u32 first, u32 count, u32 out, u32 out_count) {
    u32 r3, r5, r6, r8, r9;
    u32 ctr = count;

    /* 800B4390 stwu r1,-16(r1) ; 800B4394 mfcr r0 ; 800B439C stw r0,12(r1). The frame lies BELOW
     * entry_sp, so it is excluded from the store comparison - and written anyway, because the
     * epilogue reloads it (AP-CX 4). */
    { u32 sp = cpu->gpr[1] - 16u; mem_write32(cpu, sp, cpu->gpr[1]); cpu->gpr[1] = sp; }
    cpu->gpr[0] = cpu->cr;
    mem_write32(cpu, cpu->gpr[1] + 12u, cpu->gpr[0]);

    r8 = 0x807790A8u;              /* 800B4398 lis r8,-32648 ; 800B43A0 addi r8,r8,-28504 */
    r9 = 0u;                       /* 800B43A4 li r9,0 */
    r5 = count - 1u;               /* 800B43A8 mtctr r5 ; 800B43AC addi r5,r5,-1 */
    r3 = plane;                    /* r3 = the plane argument */
    r6 = out;                      /* r6 = the output cursor */

    ppc_fp_available_inline(cpu, 0x800B43B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load(cpu, 8u, r8, false, 0u, false, 0x800B43B0u);          /* psq_l f8, 0(r8), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800B43B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load(cpu, 0u, r3, false, 0u, false, 0x800B43B4u);          /* psq_l f0, 0(r3), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800B43B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load(cpu, 1u, r3 + 8u, false, 0u, false, 0x800B43B8u);     /* psq_l f1, 8(r3), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800B43BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_ps_neg_pair(cpu, 0u, 0u);                                     /* ps_neg f0, f0 */
    ppc_fp_available_inline(cpu, 0x800B43C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_ps_neg_pair(cpu, 1u, 1u);                                     /* ps_neg f1, f1 */
    ppc_fp_available_inline(cpu, 0x800B43C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load(cpu, 2u, first, false, 0u, false, 0x800B43C4u);       /* psq_l f2, 0(r4), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800B43C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load(cpu, 3u, first + 8u, true, 0u, false, 0x800B43C8u);   /* psq_l f3, 8(r4), 1, 0 */
    r3 = first + 12u;                                                 /* addi r3, r4, 12 */
    ppc_fp_available_inline(cpu, 0x800B43D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 9u, 2u, 0u);                                   /* ps_mul f9, f2, f0 */
    ppc_fp_available_inline(cpu, 0x800B43D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 10u, 3u, 1u, 9u, false, false);               /* ps_madd f10, f3, f1, f9 */
    ppc_fp_available_inline(cpu, 0x800B43D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_sum0(cpu, 6u, 10u, 10u, 10u);                              /* ps_sum0 f6, f10, f10, f10 */
    ppc_fp_available_inline(cpu, 0x800B43DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[8], cpu->fpr[6], true);                /* ps_cmpo0 cr0, f8, f6 */

    while (ctr != 0u) {
        ctr -= 1u;                                   /* 800B4424 bc 16,0 (bdnz) */

    ppc_fp_available_inline(cpu, 0x800B43E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        ppc_psq_load(cpu, 4u, r3, false, 0u, false, 0x800B43E0u);        /* psq_l f4, 0(r3), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800B43E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        ppc_psq_load(cpu, 5u, r3 + 8u, true, 0u, false, 0x800B43E4u);    /* psq_l f5, 8(r3), 1, 0 */
    ppc_fp_available_inline(cpu, 0x800B43E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        ppc_ps_mul_op(cpu, 9u, 4u, 0u);                                  /* ps_mul f9, f4, f0 */
    ppc_fp_available_inline(cpu, 0x800B43EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        ppc_ps_madd_op(cpu, 10u, 5u, 1u, 9u, false, false);              /* ps_madd f10, f5, f1, f9 */
    ppc_fp_available_inline(cpu, 0x800B43F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        ppc_ps_sum0(cpu, 7u, 10u, 10u, 10u);                             /* ps_sum0 f7, f10, f10, f10 */
    ppc_fp_available_inline(cpu, 0x800B43F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        ppc_fcmp(cpu, 1u, cpu->fpr[8], cpu->fpr[7], true);               /* ps_cmpo0 cr1, f8, f7 */
        r3 += 12u;                                                       /* addi r3, r3, 12 */

        {
            const int lt0 = tls_cr_lt(cpu->cr, 0u);
            const int lt1 = tls_cr_lt(cpu->cr, 1u);

            if (lt0 && lt1) {
    ppc_fp_available_inline(cpu, 0x800B4468);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
                tls_emit_point(cpu, &r6, &r9);       /* 800B43FC taken, 800B442C taken */
            } else if (lt0) {
    ppc_fp_available_inline(cpu, 0x800B4430);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
                tls_emit_cross(cpu, &r6, &r9);       /* 800B442C clear -> 800B4430 */
            } else if (lt1) {
    ppc_fp_available_inline(cpu, 0x800B4430);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
                tls_emit_cross(cpu, &r6, &r9);       /* 800B43FC clear, 800B4400 taken */
    ppc_fp_available_inline(cpu, 0x800B4468);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
                tls_emit_point(cpu, &r6, &r9);       /* 800B445C taken -> 800B4464 */
            }
        }

        /* 800B4404 tail */
    ppc_fp_available_inline(cpu, 0x800B4404);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        tls_ps_mr(cpu, 2u, 4u);                      /* ps_mr f2, f4 */
    ppc_fp_available_inline(cpu, 0x800B4408);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        tls_ps_mr(cpu, 3u, 5u);                      /* ps_mr f3, f5 */
    ppc_fp_available_inline(cpu, 0x800B440C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        tls_ps_mr(cpu, 6u, 7u);                      /* ps_mr f6, f7 */
        tls_mcrf(cpu, 0u, 1u);                       /* mcrf cr0, cr1 */
        r5 -= 1u;                                    /* addi r5, r5, -1 */
        if (r5 == 0u) { r3 = first; }                /* 800B441C bc 4,10 skips 800B4420 */
    }

    /* 800B4478 epilogue */
    mem_write32(cpu, out_count, r9);                 /* stw  r9, 0(r7) */
    cpu->gpr[3] = r3;
    cpu->gpr[5] = r5;
    cpu->gpr[6] = r6;
    cpu->gpr[8] = r8;
    cpu->gpr[9] = r9;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[1] + 12u);   /* lwz  r12, 12(r1) */
    cpu->cr = cpu->gpr[12];                              /* mtcr r12 */
    cpu->gpr[1] += 16u;                                  /* addi r1, r1, 16 */
    cpu->ctr = 0u;                                       /* the last bdnz left CTR at 0 */
    return r3;
}
