/* =============================================================================================
 * 5c.46 AP-FS (BATCH 17): `src/game_radar.c`'s two MATRIX-SLICE loops - `fn_80090834` (200 PPC
 * bytes, 0.000 % - never dispatched in the measured timeline) and `fn_800908FC` (180 B, 0.000 %).
 *
 * They are d1 leaves of `atn_Model_updateMatrices`'s closure, and they are worth landing for a
 * reason the share ranking cannot express: the closure is what gates the ROOT (1 036 B, 0.784 %),
 * and every name in it has to be native before the root can be written. `port_chain.py` prices each
 * of them as a ONE-BODY closure - the only callee is `PSMTXConcat`, native since AP-FL - which is
 * why this tier is taken before the two `game_focus.c` callers (0.014 % and 0.005 %) whose
 * `fn_805ED460` drags `fn_805ED400`, an ASM body that IS in the 166.
 *
 * THE TWO BODIES ARE THE SAME LOOP WITH ONE OPERAND DIFFERENT:
 *
 *     fn_80090834  dst[i] = parent * ( src[ idx[i] ] * a[i] )     6 slots, the source INDEXED
 *     fn_800908FC  dst[i] = parent * (      b[i]     * a[i] )     5 slots, both sources advancing
 *
 * and the register order inside each `PSMTXConcat` is the specification, not a style: the FIRST
 * argument is the left factor. `fn_80090834` passes `(src + idx*0x30, a + i*0x30, tmp)` so the
 * product is `src[idx] * a[i]`, and `fn_800908FC` passes `(b + i*0x30, a + i*0x30, tmp)` so it is
 * `b[i] * a[i]` - two DIFFERENT matrices first, which a refactor into one shared helper would have
 * to get right twice. Then both pass `(parent, tmp, tmp2)`, so the parent multiplies ON THE LEFT.
 *
 * THE LOOP IS TEST-FIRST AND THE COMPARE IS UNSIGNED (`cmplw`), which is the opposite of the two
 * blend loops AP-FR landed three functions away: `fn_80099F74` is `mtctr` + `bdnz` and needs an
 * external guard against count 0, while these two test `i < count` before the body, so **count 0
 * writes nothing** and count 0 is a normal case, not a hazard. `cmplw` also means a count with the
 * top bit set is a HUGE unsigned bound (not "negative, so zero iterations"), so it is derived and
 * not driven - the same rule as AP-FM's unclamped count.
 *
 * THE COPY OUT IS SIX PAIRED-SINGLE PAIRS THROUGH A STACK TEMP (`psq_l`/`psq_st` at +0, +8, ...,
 * +0x28 = the twelve floats of a Mtx). The asm interleaves the loads and the stores; that order is
 * NOT observable here because the temp is on the stack frame and the destination is the caller's
 * array, so the two never alias - stated rather than left as an unexplained difference from the
 * source block.
 *
 * THE PROLOGUE IS THE ABI, NOT THE BODY (`stwu` / `mflr` / `_savegpr_22` / `_restgpr_22`): this
 * layer has no guest stack (AP-FD refusal #3) and r22..r31 are dead once the body returns, so the
 * port uses C locals. The ORACLE models the save/restore, because it works in `c->gpr[]` and a
 * modelled callee must preserve the callee-saved set (AP-FH trap (a)).
 *
 * Two readings agree instruction for instruction: these blocks and
 * `python tools/port_retail.py 0x80090834 200 --follow` / `0x800908FC 180 --follow`.
 * ============================================================================================= */

#include "tls_guest_api.h"
#include "tls_ps.h"
#include "tls_be.h"

/* THE SIGNATURES ARE ONE LINE ON PURPOSE (AP-FO trap (CCC)): `port_chain.py`'s definition census
 * is line-confined, and a wrapped parameter list makes a landed body read "TO WRITE" for ever. */
void fn_80090834(void* dst_, const void* a_, const void* src_, const u32* idx_, u32 count, const void* parent_) {
    u8* r22 = (u8*)dst_;                     /* mr r22, r3    - advances by 0x30 */
    const u8* r23 = (const u8*)a_;           /* mr r23, r4    - advances by 0x30 */
    const u8* r24 = (const u8*)src_;         /* mr r24, r5    - the INDEXED array */
    const u32* r25 = idx_;                   /* mr r25, r6    - one index WORD per matrix */
    u32 r28 = 0u;                            /* li r28, 0     - i */
    u32 r31 = 0u;                            /* li r31, 0     - i * 0x30 */
    u32 r30 = 0u;                            /* li r30, 0     - i * 4 */
    tls_ps f1, f2, f3, f4, f5, f6;

    while (r28 < count) {                    /* cmplw r28, r26 ; blt (UNSIGNED, test-first) */
        u32 r0 = tls_be32_ld((const u8*)r25 + r30);          /* lwzx r0, r25, r30 */
        u8 tmp[0x30];
        r0 *= 0x30u;                                         /* mulli r0, r0, 0x30 */
        PSMTXConcat(r24 + r0, r23 + r31, tmp);               /* bl PSMTXConcat: src[idx] * a */
        PSMTXConcat(parent_, tmp, tmp);                      /* bl PSMTXConcat: parent * that */

        /* the temp, copied out through the paired-single file (the stack slot the retail uses) */
        f1 = tls_psq_load(tmp + 0x00u, 0, 0);                /* psq_l f1, 0x0(r29), 0, 0 */
        f2 = tls_psq_load(tmp + 0x08u, 0, 0);                /* psq_l f2, 0x8(r29), 0, 0 */
        f3 = tls_psq_load(tmp + 0x10u, 0, 0);                /* psq_l f3, 0x10(r29) */
        f4 = tls_psq_load(tmp + 0x18u, 0, 0);                /* psq_l f4, 0x18(r29) */
        f5 = tls_psq_load(tmp + 0x20u, 0, 0);                /* psq_l f5, 0x20(r29) */
        f6 = tls_psq_load(tmp + 0x28u, 0, 0);                /* psq_l f6, 0x28(r29) */
        tls_psq_store(r22 + r31 + 0x00u, f1, 0, 0);          /* psq_st f1, 0x0(r3)  */
        tls_psq_store(r22 + r31 + 0x08u, f2, 0, 0);          /* psq_st f2, 0x8(r3)  */
        tls_psq_store(r22 + r31 + 0x10u, f3, 0, 0);          /* psq_st f3, 0x10(r3) */
        tls_psq_store(r22 + r31 + 0x18u, f4, 0, 0);          /* psq_st f4, 0x18(r3) */
        tls_psq_store(r22 + r31 + 0x20u, f5, 0, 0);          /* psq_st f5, 0x20(r3) */
        tls_psq_store(r22 + r31 + 0x28u, f6, 0, 0);          /* psq_st f6, 0x28(r3) */
        r28 += 1u;                                           /* addi r28, r28, 0x1  */
        r31 += 0x30u;                                        /* addi r31, r31, 0x30 */
        r30 += 4u;                                           /* addi r30, r30, 0x4  */
    }
}

void fn_800908FC(void* dst_, const void* a_, const void* b_, u32 count, const void* parent_) {
    u8* r24 = (u8*)dst_;                     /* mr r24, r3    - advances by 0x30 */
    const u8* r25 = (const u8*)a_;           /* mr r25, r4    - advances by 0x30 */
    const u8* r26 = (const u8*)b_;           /* mr r26, r5    - advances by 0x30 */
    u32 r29 = 0u;                            /* li r29, 0     - i */
    u32 r31 = 0u;                            /* li r31, 0     - i * 0x30 */
    tls_ps f1, f2, f3, f4, f5, f6;

    while (r29 < count) {                    /* cmplw r29, r27 ; blt (UNSIGNED, test-first) */
        u8 tmp[0x30];

        /* THE FIRST FACTOR IS b, NOT a - `add r3, r26, r31` / `add r4, r25, r31` */
        PSMTXConcat(r26 + r31, r25 + r31, tmp);               /* bl PSMTXConcat: b[i] * a[i] */
        PSMTXConcat(parent_, tmp, tmp);                      /* bl PSMTXConcat: parent * that */

        f1 = tls_psq_load(tmp + 0x00u, 0, 0);                /* psq_l f1, 0x0(r30), 0, 0 */
        f2 = tls_psq_load(tmp + 0x08u, 0, 0);                /* psq_l f2, 0x8(r30) */
        f3 = tls_psq_load(tmp + 0x10u, 0, 0);                /* psq_l f3, 0x10(r30) */
        f4 = tls_psq_load(tmp + 0x18u, 0, 0);                /* psq_l f4, 0x18(r30) */
        f5 = tls_psq_load(tmp + 0x20u, 0, 0);                /* psq_l f5, 0x20(r30) */
        f6 = tls_psq_load(tmp + 0x28u, 0, 0);                /* psq_l f6, 0x28(r30) */
        tls_psq_store(r24 + r31 + 0x00u, f1, 0, 0);          /* psq_st f1, 0x0(r3)  */
        tls_psq_store(r24 + r31 + 0x08u, f2, 0, 0);          /* psq_st f2, 0x8(r3)  */
        tls_psq_store(r24 + r31 + 0x10u, f3, 0, 0);          /* psq_st f3, 0x10(r3) */
        tls_psq_store(r24 + r31 + 0x18u, f4, 0, 0);          /* psq_st f4, 0x18(r3) */
        tls_psq_store(r24 + r31 + 0x20u, f5, 0, 0);          /* psq_st f5, 0x20(r3) */
        tls_psq_store(r24 + r31 + 0x28u, f6, 0, 0);          /* psq_st f6, 0x28(r3) */
        r29 += 1u;                                           /* addi r29, r29, 0x1  */
        r31 += 0x30u;                                        /* addi r31, r31, 0x30 */
    }
}

/* =============================================================================================
 * 5c.46 AP-FT (BATCH 18): `fn_800909B0` - 680 PPC bytes, 170 instructions, retail 0x800909B0,
 * `src/game_radar.c:541`. The third radar leaf and the only one that does NOT use `PSMTXConcat`:
 * it is pure SCALAR single-precision arithmetic on a per-record basis.
 *
 *   for (each of `count` records, stride 0x14):
 *       m1 = src[ rec[+0x04] * 0x30 ]  *  rec[+0x08]      -> OVERWRITES the destination matrix
 *       m2 = src[ rec[+0x0c] * 0x30 ]  *  rec[+0x10]      -> ACCUMULATED into it
 *
 * so `dst[i] = m1*w1 + m2*w2`, and both halves are twelve `lfs`/`fmuls` triples followed by twelve
 * `stfs` (or twelve `lfs`/`fadds`/`stfs`) - 24 multiplications and 12 additions per record.
 *
 * THREE THINGS A REWRITE GETS WRONG:
 *
 *   1. THE SECOND PRODUCT IS **ADDED** TO WHAT THE FIRST HALF WROTE, not to what the destination held
 *      on entry. The first half writes through a stack temp with six `psq_st` pairs (so the caller's
 *      twelve floats are OVERWRITTEN), and the second half's twelve `lfs 0(r3)` / `fadds` /
 *      `stfs 0(r3)` read back exactly those values. A body that accumulated BOTH halves onto the
 *      entry contents would differ, and a body that overwrote with the second half would differ.
 *   2. THE PRODUCTS ARE ALL COMPUTED BEFORE ANY `fadds` RUNS - the eleven `fmuls` and the one
 *      `fmuls f7, f7, f8` are complete by the time the store sequence starts, which is why the
 *      second half's `fmuls` can reuse f0/f7/f11/f12/f13 as accumulators. The retail's register
 *      juggling is therefore NOT load-bearing (see the oracle's note).
 *   3. `fmuls` IS 25-BIT FORCED and `fadds`/`stfs` ROUND TO SINGLE at every step: `dst` is
 *      `round(round(m1*w1) + round(m2*w2))`, not a fused `m1*w1 + m2*w2`. The port takes every value
 *      through `tls_fmuls` / `tls_fadds` / `tls_bef32_st`, which are the model's transcriptions.
 *
 * THE LOOP IS GUARDED (`mtctr r6` / `cmpwi r6, 0` / `ble` at 0x800909B4-0x800909B8) **and**
 * bottom-tested (`bdnz` at 0x80090950), so **count 0 is SAFE here** - the opposite of AP-FR's two
 * blend loops, and the same safe shape AP-FS found in its two siblings. A negative count is caught by
 * the SIGNED `ble`; an unsigned-huge count is not reachable through either caller.
 *
 * The f24..f31 save/restore (`stfd`+`psq_st` pairs) is the ABI and is not modelled: no guest stack
 * (AP-FD refusal #3), and those registers are dead once the body returns.
 *
 * Two readings agree instruction for instruction: this block and
 * `python tools/port_retail.py 0x800909B0 680 --follow`.
 * ============================================================================================= */
void fn_800909B0(void* dst_, const void* src_, const void* rec_, u32 count) {
    u8* r3 = (u8*)dst_;                      /* r3 advances by 0x30 per record */
    u32 r4 = (u32)(uintptr_t)src_;           /* the matrix array, indexed by 0x30 */
    const u8* r5 = (const u8*)rec_;          /* the record array, 0x14 stride */
    u32 ctr = count;                         /* mtctr r6                    @0x800909B0+0x10 */
    f32 f0, f7, f8, f9, f10, f11, f12, f13, f24, f25, f26, f27, f28, f29, f30, f31;
    f32 tmp[12];                             /* the body's OWN stack temp - r1+0x38 in the retail,
                                              * which is 0x38..0x64 = exactly these twelve words.
                                              * A C local, because this layer has no guest stack; the
                                              * retail's interleaving of its twelve `stfs` with the
                                              * six `psq_l`/`psq_st` pairs is NOT observable (the temp
                                              * and the destination never alias), so the copies are
                                              * emitted after all twelve stores. */
    u32 r0, r6;

    if (count == 0u)                         /* cmpwi r6, 0 ; ble          @0x800909B8 */
        return;
    do {
        /* ---- the FIRST matrix: overwrite the destination ------------------------------- */
        r0 = tls_be32_ld(r5 + 0x4u) * 0x30u;      /* lwz r0, 4(r5) ; mulli      @0x800909BC */
        f8 = tls_bef32_ld(r5 + 0x8u);             /* lfs f8, 8(r5)   = w1       @0x800909C4 */
        r6 = r4 + r0;                             /* add r6, r4, r0             @0x800909C8 */
        f0 = tls_bef32_ld((const void*)(uintptr_t)(r4 + r0));  /* lfsx f0, r4, r0  = m[0] */
        f7 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x4u)); /* lfs f7, 4(r6)   = m[1] */
        f9 = tls_fmuls(f0, f8);                   /* fmuls f9, f0, f8           @0x800909D0 */
        f0 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x8u));  /* lfs f0, 8(r6)   = m[2] */
        f10 = tls_fmuls(f7, f8);                  /* fmuls f10, f7, f8 */
        f7 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0xcu));  /* lfs f7, 12(r6)  = m[3] */
        f11 = tls_fmuls(f0, f8);                  /* fmuls f11, f0, f8 */
        f0 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x10u)); /* lfs f0, 16(r6)  = m[4] */
        f12 = tls_fmuls(f7, f8);                  /* fmuls f12, f7, f8 */
        f7 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x14u)); /* lfs f7, 20(r6)  = m[5] */
        f13 = tls_fmuls(f0, f8);                  /* fmuls f13, f0, f8 */
        f0 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x18u)); /* lfs f0, 24(r6)  = m[6] */
        f29 = tls_fmuls(f7, f8);                  /* fmuls f29, f7, f8 */
        f7 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x1cu)); /* lfs f7, 28(r6)  = m[7] */
        f31 = tls_fmuls(f7, f8);                  /* fmuls f31, f7, f8 */
        f7 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x24u)); /* lfs f7, 36(r6)  = m[9] */
        f30 = tls_fmuls(f0, f8);                  /* fmuls f30, f0, f8  (m[6]) */
        f0 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x20u)); /* lfs f0, 32(r6)  = m[8] */
        f27 = tls_fmuls(f7, f8);                  /* fmuls f27, f7, f8  (m[9]) */
        f7 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x2cu)); /* lfs f7, 44(r6)  = m[11] */
        f28 = tls_fmuls(f0, f8);                  /* fmuls f28, f0, f8  (m[8]) */
        f0 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x28u)); /* lfs f0, 40(r6)  = m[10] */

        /* the twelve stores into the stack temp, IN THE RETAIL'S ORDER (0x38 + 4k) */
        tls_bef32_st((u8*)tmp + 0x00u, f9);      /* stfs f9, 56(r1)  = slot 0  @0x80090A70 */
        f7 = tls_fmuls(f7, f8);                   /* fmuls f7, f7, f8  (m[11])  @0x80090A74 */
        tls_bef32_st((u8*)tmp + 0x04u, f10);     /* stfs f10, 60(r1) = slot 1  @0x80090A78 */
        f0 = tls_fmuls(f0, f8);                   /* fmuls f0, f0, f8  (m[10])  */
        tls_bef32_st((u8*)tmp + 0x08u, f11);     /* stfs f11, 64(r1) = slot 2  @0x80090A80 */
        tls_bef32_st((u8*)tmp + 0x0cu, f12);     /* stfs f12, 68(r1) = slot 3  @0x80090A84 */
        tls_bef32_st((u8*)tmp + 0x10u, f13);     /* stfs f13, 72(r1) = slot 4  @0x80090A90 */
        tls_bef32_st((u8*)tmp + 0x14u, f29);     /* stfs f29, 76(r1) = slot 5  @0x80090A94 */
        tls_bef32_st((u8*)tmp + 0x18u, f30);     /* stfs f30, 80(r1) = slot 6  @0x80090AA0 */
        tls_bef32_st((u8*)tmp + 0x1cu, f31);     /* stfs f31, 84(r1) = slot 7  @0x80090AA4 */
        tls_bef32_st((u8*)tmp + 0x20u, f28);     /* stfs f28, 88(r1) = slot 8  @0x80090AB0 */
        tls_bef32_st((u8*)tmp + 0x24u, f27);     /* stfs f27, 92(r1) = slot 9  @0x80090AB4 */
        tls_bef32_st((u8*)tmp + 0x28u, f0);      /* stfs f0,  96(r1) = slot 10 @0x80090AC0 */
        tls_bef32_st((u8*)tmp + 0x2cu, f7);      /* stfs f7, 100(r1) = slot 11 @0x80090AC4 */

        /* the six `psq_l` / `psq_st` pairs that publish the temp to the destination */
        tls_psq_store(r3 + 0x00u, tls_psq_load((const u8*)tmp + 0x00u, 0, 0), 0, 0);
        tls_psq_store(r3 + 0x08u, tls_psq_load((const u8*)tmp + 0x08u, 0, 0), 0, 0);
        tls_psq_store(r3 + 0x10u, tls_psq_load((const u8*)tmp + 0x10u, 0, 0), 0, 0);
        tls_psq_store(r3 + 0x18u, tls_psq_load((const u8*)tmp + 0x18u, 0, 0), 0, 0);
        tls_psq_store(r3 + 0x20u, tls_psq_load((const u8*)tmp + 0x20u, 0, 0), 0, 0);
        tls_psq_store(r3 + 0x28u, tls_psq_load((const u8*)tmp + 0x28u, 0, 0), 0, 0);

        /* ---- the SECOND matrix: accumulated onto what the first half just wrote --------- */
        r0 = tls_be32_ld(r5 + 0xcu) * 0x30u;      /* lwz r0, 12(r5) ; mulli     @0x80090AD4 */
        f27 = tls_bef32_ld(r5 + 0x10u);           /* lfs f27, 16(r5)  = w2      @0x80090AD8 */
        r6 = r4 + r0;                             /* add r6, r4, r0             @0x80090AE0 */
        f11 = tls_bef32_ld((const void*)(uintptr_t)(r4 + r0));   /* lfsx f11, r4, r0 = m[0] */
        f7 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x20u)); /* lfs f7, 32(r6)  = m[8] */
        f0 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x1cu)); /* lfs f0, 28(r6)  = m[7] */
        f28 = tls_fmuls(f11, f27);                /* fmuls f28, f11, f27  = slot 0 */
        f10 = tls_fmuls(f7, f27);                 /* fmuls f10, f7, f27   = slot 8 */
        f31 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0xcu)); /* lfs f31, 12(r6) = m[3] */
        f9 = tls_fmuls(f0, f27);                  /* fmuls f9, f0, f27    = slot 7 */
        f8 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x18u)); /* lfs f8, 24(r6)  = m[6] */
        f24 = tls_fmuls(f31, f27);                /* fmuls f24, f31, f27  = slot 3 */
        f7 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x14u)); /* lfs f7, 20(r6)  = m[5] */
        f0 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x10u)); /* lfs f0, 16(r6)  = m[4] */
        f8 = tls_fmuls(f8, f27);                  /* fmuls f8, f8, f27    = slot 6 */
        f13 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x8u)); /* lfs f13, 8(r6)  = m[2] */
        f7 = tls_fmuls(f7, f27);                  /* fmuls f7, f7, f27    = slot 5 */
        f12 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x4u)); /* lfs f12, 4(r6)  = m[1] */
        f0 = tls_fmuls(f0, f27);                  /* fmuls f0, f0, f27    = slot 4 */
        f31 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x24u)); /* lfs f31, 36(r6) = m[9] */
        f25 = tls_fmuls(f13, f27);                /* fmuls f25, f13, f27  = slot 2 */
        f29 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x2cu)); /* lfs f29, 44(r6) = m[11] */
        f26 = tls_fmuls(f12, f27);                /* fmuls f26, f12, f27  = slot 1 */
        f30 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x28u)); /* lfs f30, 40(r6) = m[10] */
        f13 = tls_fmuls(f29, f27);                /* fmuls f13, f29, f27  = slot 11 */
        f12 = tls_fmuls(f30, f27);                /* fmuls f12, f30, f27  = slot 10 */
        f11 = tls_fmuls(f31, f27);                /* fmuls f11, f31, f27  = slot 9 */

        r5 += 0x14u;                              /* addi r5, r5, 0x14   @0x80090B40 */

        /* the twelve `lfs dst / fadds / stfs dst` triples, in order 0..11 */
        f31 = tls_bef32_ld(r3 + 0x00u);  tls_bef32_st(r3 + 0x00u, tls_fadds(f31, f28));   /* slot 0  */
        f31 = tls_bef32_ld(r3 + 0x04u);  tls_bef32_st(r3 + 0x04u, tls_fadds(f31, f26));   /* slot 1  */
        f31 = tls_bef32_ld(r3 + 0x08u);  tls_bef32_st(r3 + 0x08u, tls_fadds(f31, f25));   /* slot 2  */
        f31 = tls_bef32_ld(r3 + 0x0cu);  tls_bef32_st(r3 + 0x0cu, tls_fadds(f31, f24));   /* slot 3  */
        f31 = tls_bef32_ld(r3 + 0x10u);  f0 = tls_fadds(f31, f0); tls_bef32_st(r3 + 0x10u, f0);  /* 4  */
        f0  = tls_bef32_ld(r3 + 0x14u);  f0 = tls_fadds(f0, f7);  tls_bef32_st(r3 + 0x14u, f0);  /* 5  */
        f0  = tls_bef32_ld(r3 + 0x18u);  f0 = tls_fadds(f0, f8);  tls_bef32_st(r3 + 0x18u, f0);  /* 6  */
        f0  = tls_bef32_ld(r3 + 0x1cu);  f0 = tls_fadds(f0, f9);  tls_bef32_st(r3 + 0x1cu, f0);  /* 7  */
        f0  = tls_bef32_ld(r3 + 0x20u);  f0 = tls_fadds(f0, f10); tls_bef32_st(r3 + 0x20u, f0);  /* 8  */
        f0  = tls_bef32_ld(r3 + 0x24u);  f0 = tls_fadds(f0, f11); tls_bef32_st(r3 + 0x24u, f0);  /* 9  */
        f0  = tls_bef32_ld(r3 + 0x28u);  f0 = tls_fadds(f0, f12); tls_bef32_st(r3 + 0x28u, f0);  /* 10 */
        f0  = tls_bef32_ld(r3 + 0x2cu);  f0 = tls_fadds(f0, f13); tls_bef32_st(r3 + 0x2cu, f0);  /* 11 */

        r3 += 0x30u;                              /* addi r3, r3, 0x30   @0x80090B4C */
    } while ((ctr -= 1u) != 0u);                  /* bc 16, 0, 0x80090A00 @0x80090B50 */
}
