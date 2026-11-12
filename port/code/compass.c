/* =============================================================================================
 * 5c.46 AP-FX (BATCH 22): `src/game_compass.c`'s `fn_800910D4` - 1 456 PPC bytes, 364
 * instructions, retail 0x800910D4, `src/game_compass.c:66`. The largest single leaf left in the
 * project and the LAST name in `atn_Model_updateMatrices`'s closure that is not the root itself:
 * `port_chain.py atn_Model_updateMatrices` prices **2 bodies / 2 492 B** before this batch and
 * **1 body / 1 036 B** after it.
 *
 * IT IS `fn_80090C58`'s BODY ONE TERM WIDER, with a different RECORD LAYOUT:
 *
 *     pp = the ADDRESS of the caller's destination pointer (r3 never changes)
 *     per 0x24-byte record, k = 0..count-1:
 *         dst = *(u32*)pp                                   the pointer is RELOADED, not kept
 *         A = src + rec[+0x04]*0x30   wA = rec[+0x08]
 *         B = src + rec[+0x0c]*0x30   wB = rec[+0x10]
 *         C = src + rec[+0x14]*0x30   wC = rec[+0x18]
 *         D = src + rec[+0x1c]*0x30   wD = rec[+0x20]
 *         dst[j]  = A[j]*wA                  for j = 0..11   <- OVERWRITES (stack temp + six psq_st)
 *         dst[j] += B[j]*wB                  for j = 0..11   <- accumulates on what that wrote
 *         dst[j] += C[j]*wC                  for j = 0..11
 *         dst[j] += D[j]*wD                  for j = 0..11
 *         rec    += 0x24
 *         *(u32*)pp = dst + 0x30
 *
 * FOUR TERMS, NOT THREE, AND `+0x14`/`+0x18` IS THE THIRD ONE. The decomp's own prose gives no help
 * here - the `asm` block is 364 lines of scalar `lfs`/`fmuls`/`fadds`/`stfs` and the field offsets
 * are the only thing that says how many terms there are. The tell is the record stride: `addi r5,
 * r5, 36` at 0x80091590 fixes the record at 0x24 = 36 bytes, which is FOUR index/weight pairs after
 * a spare word at +0x00 - `+0x04/+0x08`, `+0x0c/+0x10`, `+0x14/+0x18`, `+0x1c/+0x20`. Its sibling
 * `fn_80090C58` has the same shape at stride 0x1c with three. A transcription that copied the
 * sibling's `+0x14` as the LAST pair would compute three terms correctly, leave the fourth term's
 * matrices unread, and produce a destination that is wrong on every record - and a case set that
 * only ever planted three pairs would agree with it.
 *
 * THE FOUR REGIONS OF `fadds` ARE NOT FOUR PASSES OVER THE BODY. MWCC fused them: the B term's
 * twelve products are computed in the FIRST block (interleaved with A's, before A is published),
 * the C term's while B is added, and the D term's while C is added. So the three "temp" stores
 * regions are interleaved with the accumulation regions and the register assignment changes MID
 * TERM - trap (OOO)/(PPP)'s family, which is why this is one C local per REGISTER and not one per
 * slot. Five registers carry two meanings:
 *
 *     f8   wA (0x8009117C) -> B[0]*wB -> C[1]*wC -> D[1]*wD          slot 1 all the way
 *     f0   A[0] -> wC -> C[2]*wC -> wD -> D[5]*wD -> the last `fadds` scratch
 *     f28  wB (0x80091184) -> B[9]*wB (0x80091260, THE LAST READ OF wB)
 *     f15  A[1]*wA -> dst[1] -> C[6]*wC -> D[5]*wD -> dst[11] -> D[0]*wD
 *     f12  B[4]*wB -> C[4]*wC -> D[3]*wD -> D[4]*wD -> dst[11] scratch
 *
 * THE FOUR STACK TEMPS ARE THE RETAIL'S OWN FRAME and three of them are DEAD: r1+0x98 (t1) is the
 * only one ever read back (by the six `psq_l`/`psq_st` pairs that publish the A term); r1+0x68 (t2),
 * r1+0x38 (t3) and r1+0x08 (t4) are written and never loaded. They are C locals anyway - one
 * statement per instruction, and omitting a store would be an unmeasured judgement about what MWCC
 * meant.
 *
 * THE DESTINATION IS NOT AN ARGUMENT (trap (QQQ), the third body in this project with that shape).
 * r3 is the address of a 4-byte guest pointer and the body reloads it FOUR times per iteration
 * (`lwz r6, 0(r3)` at 0x80091180, 0x800912D8, 0x80091418 and 0x80091548 - the last one only to
 * compute the advance at 0x800915E4). The reloads are kept as four loads: that is what makes a case
 * whose destination ALIASES the pointer word a defined behaviour instead of an assumption.
 *
 * THE LOOP IS GUARDED AND ITS BOUND IS SIGNED. `mtctr r6` / `cmpwi r6, 0` / `bc 4,1` (`ble`, trap
 * (II)) at 0x80091164..0x8009116C, plus the `bdnz` at the bottom, so **count 0 is SAFE** and is
 * driven. `ble` is a SIGNED test, so a count with the top bit set ALSO returns without an
 * iteration - which is why this body's guard is written `(s32)count <= 0` and not `count == 0u`:
 * the two are the same function on 0..3 and different functions on 0x80000000 (see the note below).
 *
 * THE PROLOGUE (`stfd` + `psq_st` pairs for f15..f31, 0x1e0 of frame) IS THE ABI and is not
 * modelled: this layer has no guest stack (AP-FD refusal #3) and those registers are dead once the
 * body returns. Same decision as AP-FU's, one body over.
 *
 * Two readings agree instruction for instruction: this block and
 * `python tools/port_retail.py 0x800910D4 1456`. Every statement below cites the retail word it
 * transcribes, so the address set can be DIFFED against the rendering (trap (SSS)).
 * ============================================================================================= */

#include "tls_guest_api.h"
#include "tls_ps.h"
#include "tls_be.h"

/* THE SIGNATURE IS ONE LINE ON PURPOSE (AP-FO trap (CCC)): `port_chain.py`'s definition census is
 * line-confined, and a wrapped parameter list makes a landed body read "TO WRITE" for ever. */
void fn_800910D4(void* dstp_, const void* src_, const void* rec_, u32 count) {
    u32 r3 = (u32)(uintptr_t)dstp_;          /* THE ADDRESS of the caller's pointer word - fixed  */
    u32 r4 = (u32)(uintptr_t)src_;           /* the matrix array, every index scaled by 0x30      */
    const u8* r5 = (const u8*)rec_;          /* the record array, 0x24 stride                     */
    u32 ctr = count;                         /* mtctr r6                                  @0x80091164 */
    u8 t1[0x30];                             /* r1+0x98: term A's temp - the ONLY one read back   */
    u8 t2[0x30];                             /* r1+0x68: term B's temp - DEAD                     */
    u8 t3[0x30];                             /* r1+0x38: term C's temp - DEAD                     */
    u8 t4[0x30];                             /* r1+0x08: term D's temp - DEAD                     */
    f32 f0, f7, f8, f9, f10, f11, f12, f13, f15, f16, f17, f18, f19, f20, f21, f22, f23, f24, f25,
        f26, f27, f28, f29, f30, f31;
    u32 r0, r6, r7, r9;

    if ((s32)count <= 0)                     /* cmpwi r6, 0 ; bc 4,1 (ble)                @0x8009116C */
        return;
    do {
        /* ---- the A term's twelve products, interleaved with the B term's and the two adds ------
         * `r8` (the temp's address, 0x80091160) is folded into `t1`; `f8` is wA until the B term's
         * slot 0 product takes it at 0x80091244. */
        r6 = tls_be32_ld(r5 + 0x4u);                             /* lwz   r6, 4(r5)     @0x80091170 */
        r0 = tls_be32_ld(r5 + 0xcu);                             /* lwz   r0, 12(r5)    @0x80091174 */
        r6 = r6 * 0x30u;                                         /* mulli r6, r6, 48    @0x80091178 */
        f8 = tls_bef32_ld(r5 + 0x8u);                            /* lfs   f8, 8(r5)  wA @0x8009117C */
        r7 = tls_be32_ld((const void*)(uintptr_t)r3);            /* lwz   r7, 0(r3)  dst @0x80091180 */
        f28 = tls_bef32_ld(r5 + 0x10u);                          /* lfs   f28, 16(r5) wB @0x80091184 */
        r6 = r4 + r6;                                            /* add   r6, r4, r6 = A @0x80091188 */
        f7 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x4u));  /* lfs   f7, 4(r6)     @0x8009118C */
        r0 = r0 * 0x30u;                                         /* mulli r0, r0, 48    @0x80091190 */
        f0 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x0u));  /* lfs   f0, 0(r6)     @0x80091194 */
        f15 = tls_fmuls(f7, f8);                                 /* fmuls f15, f7, f8   @0x80091198 */
        f7 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0xcu));  /* lfs   f7, 12(r6)    @0x8009119C */
        f16 = tls_fmuls(f0, f8);                                 /* fmuls f16, f0, f8   @0x800911A0 */
        f0 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x8u));  /* lfs   f0, 8(r6)     @0x800911A4 */
        f24 = tls_fmuls(f7, f8);                                 /* fmuls f24, f7, f8   @0x800911A8 */
        f7 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x14u)); /* lfs   f7, 20(r6)    @0x800911AC */
        f25 = tls_fmuls(f0, f8);                                 /* fmuls f25, f0, f8   @0x800911B0 */
        f0 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x10u)); /* lfs   f0, 16(r6)    @0x800911B4 */
        f22 = tls_fmuls(f7, f8);                                 /* fmuls f22, f7, f8   @0x800911B8 */
        f7 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x1cu)); /* lfs   f7, 28(r6)    @0x800911BC */
        f23 = tls_fmuls(f0, f8);                                 /* fmuls f23, f0, f8   @0x800911C0 */
        f0 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x18u)); /* lfs   f0, 24(r6)    @0x800911C4 */
        f20 = tls_fmuls(f7, f8);                                 /* fmuls f20, f7, f8   @0x800911C8 */
        f7 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x24u)); /* lfs   f7, 36(r6)    @0x800911CC */
        r9 = r4 + r0;                                            /* add   r9, r4, r0 = B @0x800911D0 */
        f21 = tls_fmuls(f0, f8);                                 /* fmuls f21, f0, f8   @0x800911D4 */
        f18 = tls_fmuls(f7, f8);                                 /* fmuls f18, f7, f8   @0x800911D8 */
        f0 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x20u)); /* lfs   f0, 32(r6)    @0x800911DC */
        f19 = tls_fmuls(f0, f8);                                 /* fmuls f19, f0, f8   @0x800911E0 */
        f7 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x2cu)); /* lfs   f7, 44(r6)    @0x800911E4 */
        f0 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x28u)); /* lfs   f0, 40(r6)    @0x800911E8 */
        f7 = tls_fmuls(f7, f8);                                  /* fmuls f7, f7, f8 (11) @0x800911EC */

        /* ---- the B term's twelve products, in the retail's own order; `f28` carries wB until
         *      0x80091260, and the A term's temp is published by six `psq_l`/`psq_st` pairs ---- */
        f9 = tls_bef32_ld((const void*)(uintptr_t)(r9 + 0x20u));/* lfs   f9, 32(r9)    @0x800911F0 */
        f0 = tls_fmuls(f0, f8);                                 /* fmuls f0, f0, f8 (10) @0x800911F4 */
        f29 = tls_fmuls(f9, f28);                               /* fmuls f29, f9, f28  @0x800911F8 */
        f8 = tls_bef32_ld((const void*)(uintptr_t)(r9 + 0x1cu));/* lfs   f8, 28(r9)    @0x800911FC */
        f10 = tls_bef32_ld((const void*)(uintptr_t)(r9 + 0x18u));/* lfs  f10, 24(r9)   @0x80091200 */
        f30 = tls_fmuls(f8, f28);                               /* fmuls f30, f8, f28  @0x80091204 */
        f9 = tls_bef32_ld((const void*)(uintptr_t)(r9 + 0x14u));/* lfs   f9, 20(r9)    @0x80091208 */
        f31 = tls_fmuls(f10, f28);                              /* fmuls f31, f10, f28 @0x8009120C */
        f13 = tls_fmuls(f9, f28);                               /* fmuls f13, f9, f28  @0x80091210 */
        f8 = tls_bef32_ld((const void*)(uintptr_t)(r9 + 0x10u));/* lfs   f8, 16(r9)    @0x80091214 */
        f11 = tls_bef32_ld((const void*)(uintptr_t)(r9 + 0xcu));/* lfs   f11, 12(r9)   @0x80091218 */
        f12 = tls_fmuls(f8, f28);                               /* fmuls f12, f8, f28  @0x8009121C */
        f10 = tls_bef32_ld((const void*)(uintptr_t)(r9 + 0x8u));/* lfs   f10, 8(r9)    @0x80091220 */
        f9 = tls_bef32_ld((const void*)(uintptr_t)(r9 + 0x4u)); /* lfs   f9, 4(r9)     @0x80091224 */
        f8 = tls_bef32_ld((const void*)(uintptr_t)(r4 + r0));   /* lfsx  f8, r4, r0 = B[0] @0x80091228 */
        f11 = tls_fmuls(f11, f28);                              /* fmuls f11, f11, f28 @0x8009122C */
        f26 = tls_bef32_ld((const void*)(uintptr_t)(r9 + 0x2cu));/* lfs  f26, 44(r9)   @0x80091230 */
        f27 = tls_bef32_ld((const void*)(uintptr_t)(r9 + 0x28u));/* lfs  f27, 40(r9)   @0x80091234 */
        f10 = tls_fmuls(f10, f28);                              /* fmuls f10, f10, f28 @0x80091238 */
        f9 = tls_fmuls(f9, f28);                                /* fmuls f9, f9, f28   @0x8009123C */
        tls_bef32_st(t1 + 0x00u, f16);                          /* stfs  f16, 152(r1)  @0x80091240 */
        f8 = tls_fmuls(f8, f28);                                /* fmuls f8, f8, f28   @0x80091244 */
        f17 = tls_bef32_ld((const void*)(uintptr_t)(r9 + 0x24u));/* lfs  f17, 36(r9)   @0x80091248 */
        tls_bef32_st(t1 + 0x04u, f15);                          /* stfs  f15, 156(r1)  @0x8009124C */
        f26 = tls_fmuls(f26, f28);                              /* fmuls f26, f26, f28 @0x80091250 */
        f27 = tls_fmuls(f27, f28);                              /* fmuls f27, f27, f28 @0x80091258 */
        tls_bef32_st(t1 + 0x08u, f25);                          /* stfs  f25, 160(r1)  @0x8009125C */
        f28 = tls_fmuls(f17, f28);                              /* fmuls f28, f17, f28 - the LAST use of wB @0x80091260 */
        tls_bef32_st(t1 + 0x0cu, f24);                          /* stfs  f24, 164(r1)  @0x80091264 */
        tls_bef32_st(t1 + 0x10u, f23);                          /* stfs  f23, 168(r1)  @0x80091270 */
        tls_bef32_st(t1 + 0x14u, f22);                          /* stfs  f22, 172(r1)  @0x80091274 */
        tls_bef32_st(t1 + 0x18u, f21);                          /* stfs  f21, 176(r1)  @0x80091280 */
        tls_bef32_st(t1 + 0x1cu, f20);                          /* stfs  f20, 180(r1)  @0x80091284 */
        tls_bef32_st(t1 + 0x20u, f19);                          /* stfs  f19, 184(r1)  @0x80091290 */
        tls_bef32_st(t1 + 0x24u, f18);                          /* stfs  f18, 188(r1)  @0x80091294 */
        tls_bef32_st(t1 + 0x28u, f0);                           /* stfs  f0,  192(r1)  @0x800912A0 */
        tls_bef32_st(t1 + 0x2cu, f7);                           /* stfs  f7,  196(r1)  @0x800912A4 */

        /* the six `psq_l`/`psq_st` pairs that publish the A term. The retail interleaves them with
         * the twelve stores above, and their LOADS are @0x80091254, @0x8009126C, @0x8009127C,
         * @0x8009128C, @0x8009129C and @0x800912AC - each one reads a temp word that is already
         * written by then, so hoisting the six pairs below the stores is not observable: the temp is
         * a C local here and the destination is the guest's, so nothing can alias either. */
        tls_psq_store((void*)(uintptr_t)(r7 + 0x00u), tls_psq_load(t1 + 0x00u, 0, 0), 0, 0); /* @0x80091268 */
        tls_psq_store((void*)(uintptr_t)(r7 + 0x08u), tls_psq_load(t1 + 0x08u, 0, 0), 0, 0); /* @0x80091278 */
        tls_psq_store((void*)(uintptr_t)(r7 + 0x10u), tls_psq_load(t1 + 0x10u, 0, 0), 0, 0); /* @0x80091288 */
        tls_psq_store((void*)(uintptr_t)(r7 + 0x18u), tls_psq_load(t1 + 0x18u, 0, 0), 0, 0); /* @0x80091298 */
        tls_psq_store((void*)(uintptr_t)(r7 + 0x20u), tls_psq_load(t1 + 0x20u, 0, 0), 0, 0); /* @0x800912A8 */
        tls_psq_store((void*)(uintptr_t)(r7 + 0x28u), tls_psq_load(t1 + 0x28u, 0, 0), 0, 0); /* @0x800912B0 */

        /* the B term's twelve products to their DEAD temp, in slot order */
        tls_bef32_st(t2 + 0x00u, f8);                           /* stfs  f8,  104(r1)  @0x800912B4 */
        tls_bef32_st(t2 + 0x04u, f9);                           /* stfs  f9,  108(r1)  @0x800912B8 */
        tls_bef32_st(t2 + 0x08u, f10);                          /* stfs  f10, 112(r1)  @0x800912BC */
        tls_bef32_st(t2 + 0x0cu, f11);                          /* stfs  f11, 116(r1)  @0x800912C0 */
        tls_bef32_st(t2 + 0x10u, f12);                          /* stfs  f12, 120(r1)  @0x800912C4 */
        tls_bef32_st(t2 + 0x14u, f13);                          /* stfs  f13, 124(r1)  @0x800912C8 */
        tls_bef32_st(t2 + 0x18u, f31);                          /* stfs  f31, 128(r1)  @0x800912CC */
        tls_bef32_st(t2 + 0x1cu, f30);                          /* stfs  f30, 132(r1)  @0x800912D0 */
        tls_bef32_st(t2 + 0x20u, f29);                          /* stfs  f29, 136(r1)  @0x800912D4 */

        /* ---- the B term is ADDED to what the A term wrote, and the C term is computed while those
         *      twelve `fadds` run: `f0` carries wC until 0x80091384 ---------------------------- */
        r6 = tls_be32_ld((const void*)(uintptr_t)r3);           /* lwz   r6, 0(r3) = dst, reload 2 @0x800912D8 */
        r0 = tls_be32_ld(r5 + 0x14u);                           /* lwz   r0, 20(r5)    @0x800912DC */
        f7 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x0u)); /* lfs   f7, 0(r6) = dst[0] @0x800912E0 */
        r0 = r0 * 0x30u;                                        /* mulli r0, r0, 48    @0x800912E4 */
        f0 = tls_bef32_ld(r5 + 0x18u);                          /* lfs   f0, 24(r5)  wC @0x800912E8 */
        f7 = tls_fadds(f7, f8);                                 /* fadds f7, f7, f8    @0x800912EC */
        tls_bef32_st(t2 + 0x24u, f28);                          /* stfs  f28, 140(r1)  @0x800912F0 */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0x0u), f7);        /* stfs  f7, 0(r6)     @0x800912F4 */
        r7 = r4 + r0;                                           /* add   r7, r4, r0 = C @0x800912F8 */
        f7 = tls_bef32_ld((const void*)(uintptr_t)(r4 + r0));   /* lfsx  f7, r4, r0 = C[0] @0x800912FC */
        f15 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x4u));/* lfs   f15, 4(r6) = dst[1] @0x80091300 */
        f7 = tls_fmuls(f7, f0);                                 /* fmuls f7, f7, f0    @0x80091304 */
        f8 = tls_bef32_ld((const void*)(uintptr_t)(r7 + 0x4u)); /* lfs   f8, 4(r7)     @0x80091308 */
        f16 = tls_fadds(f15, f9);                               /* fadds f16, f15, f9  @0x8009130C */
        f9 = tls_bef32_ld((const void*)(uintptr_t)(r7 + 0x2cu));/* lfs   f9, 44(r7)    @0x80091310 */
        f15 = tls_bef32_ld((const void*)(uintptr_t)(r7 + 0x28u));/* lfs  f15, 40(r7)   @0x80091314 */
        f8 = tls_fmuls(f8, f0);                                 /* fmuls f8, f8, f0    @0x80091318 */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0x4u), f16);       /* stfs  f16, 4(r6)    @0x8009131C */
        f20 = tls_fmuls(f9, f0);                                /* fmuls f20, f9, f0   @0x80091320 */
        f19 = tls_fmuls(f15, f0);                               /* fmuls f19, f15, f0  @0x80091324 */
        f9 = tls_bef32_ld((const void*)(uintptr_t)(r7 + 0x24u));/* lfs   f9, 36(r7)    @0x80091328 */
        f16 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x8u));/* lfs   f16, 8(r6) = dst[2] @0x8009132C */
        f18 = tls_fmuls(f9, f0);                                /* fmuls f18, f9, f0   @0x80091330 */
        f15 = tls_bef32_ld((const void*)(uintptr_t)(r7 + 0x20u));/* lfs  f15, 32(r7)   @0x80091334 */
        f16 = tls_fadds(f16, f10);                              /* fadds f16, f16, f10 @0x80091338 */
        f17 = tls_fmuls(f15, f0);                               /* fmuls f17, f15, f0  @0x8009133C */
        f9 = tls_bef32_ld((const void*)(uintptr_t)(r7 + 0x18u));/* lfs   f9, 24(r7)    @0x80091340 */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0x8u), f16);       /* stfs  f16, 8(r6)    @0x80091344 */
        f15 = tls_fmuls(f9, f0);                                /* fmuls f15, f9, f0   @0x80091348 */
        f10 = tls_bef32_ld((const void*)(uintptr_t)(r7 + 0x1cu));/* lfs  f10, 28(r7)   @0x8009134C */
        f21 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0xcu));/* lfs   f21, 12(r6) = dst[3] @0x80091350 */
        f16 = tls_fmuls(f10, f0);                               /* fmuls f16, f10, f0  @0x80091354 */
        f10 = tls_bef32_ld((const void*)(uintptr_t)(r7 + 0x10u));/* lfs  f10, 16(r7)   @0x80091358 */
        f11 = tls_fadds(f21, f11);                              /* fadds f11, f21, f11 @0x8009135C */
        f22 = tls_bef32_ld((const void*)(uintptr_t)(r7 + 0x14u));/* lfs  f22, 20(r7)   @0x80091360 */
        f10 = tls_fmuls(f10, f0);                               /* fmuls f10, f10, f0  @0x80091364 */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0xcu), f11);       /* stfs  f11, 12(r6)   @0x80091368 */
        f11 = tls_fmuls(f22, f0);                               /* fmuls f11, f22, f0  @0x8009136C */
        f9 = tls_bef32_ld((const void*)(uintptr_t)(r7 + 0xcu)); /* lfs   f9, 12(r7)    @0x80091370 */
        f22 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x10u));/* lfs  f22, 16(r6) = dst[4] @0x80091374 */
        f9 = tls_fmuls(f9, f0);                                 /* fmuls f9, f9, f0    @0x80091378 */
        f21 = tls_bef32_ld((const void*)(uintptr_t)(r7 + 0x8u));/* lfs   f21, 8(r7)    @0x8009137C */
        f12 = tls_fadds(f22, f12);                              /* fadds f12, f22, f12 @0x80091380 */
        f0 = tls_fmuls(f21, f0);                                /* fmuls f0, f21, f0 - the LAST use of wC @0x80091384 */
        tls_bef32_st(t3 + 0x00u, f7);                           /* stfs  f7,  56(r1)   @0x80091388 */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0x10u), f12);      /* stfs  f12, 16(r6)   @0x8009138C */
        f12 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x14u));/* lfs  f12, 20(r6) = dst[5] @0x80091390 */
        tls_bef32_st(t2 + 0x28u, f27);                          /* stfs  f27, 144(r1)  @0x80091394 */
        f12 = tls_fadds(f12, f13);                              /* fadds f12, f12, f13 @0x80091398 */
        tls_bef32_st(t2 + 0x2cu, f26);                          /* stfs  f26, 148(r1)  @0x8009139C */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0x14u), f12);      /* stfs  f12, 20(r6)   @0x800913A0 */
        f12 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x18u));/* lfs  f12, 24(r6) = dst[6] @0x800913A4 */
        tls_bef32_st(t3 + 0x04u, f8);                           /* stfs  f8,  60(r1)   @0x800913A8 */
        f12 = tls_fadds(f12, f31);                              /* fadds f12, f12, f31 @0x800913AC */
        tls_bef32_st(t3 + 0x08u, f0);                           /* stfs  f0,  64(r1)   @0x800913B0 */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0x18u), f12);      /* stfs  f12, 24(r6)   @0x800913B4 */
        f12 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x1cu));/* lfs  f12, 28(r6) = dst[7] @0x800913B8 */
        tls_bef32_st(t3 + 0x0cu, f9);                           /* stfs  f9,  68(r1)   @0x800913BC */
        f12 = tls_fadds(f12, f30);                              /* fadds f12, f12, f30 @0x800913C0 */
        tls_bef32_st(t3 + 0x10u, f10);                          /* stfs  f10, 72(r1)   @0x800913C4 */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0x1cu), f12);      /* stfs  f12, 28(r6)   @0x800913C8 */
        f12 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x20u));/* lfs  f12, 32(r6) = dst[8] @0x800913CC */
        tls_bef32_st(t3 + 0x14u, f11);                          /* stfs  f11, 76(r1)   @0x800913D0 */
        f12 = tls_fadds(f12, f29);                              /* fadds f12, f12, f29 @0x800913D4 */
        tls_bef32_st(t3 + 0x18u, f15);                          /* stfs  f15, 80(r1)   @0x800913D8 */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0x20u), f12);      /* stfs  f12, 32(r6)   @0x800913DC */
        f12 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x24u));/* lfs  f12, 36(r6) = dst[9] @0x800913E0 */
        tls_bef32_st(t3 + 0x1cu, f16);                          /* stfs  f16, 84(r1)   @0x800913E4 */
        f12 = tls_fadds(f12, f28);                              /* fadds f12, f12, f28 @0x800913E8 */
        tls_bef32_st(t3 + 0x20u, f17);                          /* stfs  f17, 88(r1)   @0x800913EC */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0x24u), f12);      /* stfs  f12, 36(r6)   @0x800913F0 */
        f12 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x28u));/* lfs  f12, 40(r6) = dst[10] @0x800913F4 */
        tls_bef32_st(t3 + 0x24u, f18);                          /* stfs  f18, 92(r1)   @0x800913F8 */
        f12 = tls_fadds(f12, f27);                              /* fadds f12, f12, f27 @0x800913FC */
        tls_bef32_st(t3 + 0x28u, f19);                          /* stfs  f19, 96(r1)   @0x80091400 */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0x28u), f12);      /* stfs  f12, 40(r6)   @0x80091404 */
        f12 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x2cu));/* lfs  f12, 44(r6) = dst[11] @0x80091408 */
        tls_bef32_st(t3 + 0x2cu, f20);                          /* stfs  f20, 100(r1)  @0x8009140C */
        f12 = tls_fadds(f12, f26);                              /* fadds f12, f12, f26 @0x80091410 */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0x2cu), f12);      /* stfs  f12, 44(r6)   @0x80091414 */

        /* ---- the C term is ADDED, and the D term is computed while it runs: `f0` carries wD
         *      until 0x800914E0, then becomes the last region's scratch ---------------------- */
        r6 = tls_be32_ld((const void*)(uintptr_t)r3);           /* lwz   r6, 0(r3) = dst, reload 3 @0x80091418 */
        f12 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x0u));/* lfs   f12, 0(r6)    @0x8009141C */
        f7 = tls_fadds(f12, f7);                                /* fadds f7, f12, f7   @0x80091420 */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0x0u), f7);        /* stfs  f7, 0(r6)     @0x80091424 */
        f7 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x4u)); /* lfs   f7, 4(r6)     @0x80091428 */
        f7 = tls_fadds(f7, f8);                                 /* fadds f7, f7, f8    @0x8009142C */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0x4u), f7);        /* stfs  f7, 4(r6)     @0x80091430 */
        f7 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x8u)); /* lfs   f7, 8(r6)     @0x80091434 */
        r0 = tls_be32_ld(r5 + 0x1cu);                           /* lwz   r0, 28(r5)    @0x80091438 */
        f7 = tls_fadds(f7, f0);                                 /* fadds f7, f7, f0    @0x8009143C */
        f0 = tls_bef32_ld(r5 + 0x20u);                          /* lfs   f0, 32(r5)  wD @0x80091440 */
        r0 = r0 * 0x30u;                                        /* mulli r0, r0, 48    @0x80091444 */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0x8u), f7);        /* stfs  f7, 8(r6)     @0x80091448 */
        f8 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0xcu)); /* lfs   f8, 12(r6)    @0x8009144C */
        r7 = r4 + r0;                                           /* add   r7, r4, r0 = D @0x80091450 */
        f21 = tls_bef32_ld((const void*)(uintptr_t)(r7 + 0x2cu));/* lfs  f21, 44(r7)   @0x80091454 */
        f12 = tls_fadds(f8, f9);                                /* fadds f12, f8, f9   @0x80091458 */
        f7 = tls_bef32_ld((const void*)(uintptr_t)(r4 + r0));   /* lfsx  f7, r4, r0 = D[0] @0x8009145C */
        f24 = tls_fmuls(f21, f0);                               /* fmuls f24, f21, f0  @0x80091460 */
        f21 = tls_bef32_ld((const void*)(uintptr_t)(r7 + 0x28u));/* lfs  f21, 40(r7)   @0x80091464 */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0xcu), f12);       /* stfs  f12, 12(r6)   @0x80091468 */
        f7 = tls_fmuls(f7, f0);                                 /* fmuls f7, f7, f0    @0x8009146C */
        f13 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x10u));/* lfs  f13, 16(r6)   @0x80091470 */
        f23 = tls_fmuls(f21, f0);                               /* fmuls f23, f21, f0  @0x80091474 */
        f8 = tls_bef32_ld((const void*)(uintptr_t)(r7 + 0x4u)); /* lfs   f8, 4(r7)     @0x80091478 */
        f22 = tls_fadds(f13, f10);                              /* fadds f22, f13, f10 @0x8009147C */
        f12 = tls_bef32_ld((const void*)(uintptr_t)(r7 + 0xcu));/* lfs   f12, 12(r7)   @0x80091480 */
        f9 = tls_bef32_ld((const void*)(uintptr_t)(r7 + 0x8u)); /* lfs   f9, 8(r7)     @0x80091484 */
        f8 = tls_fmuls(f8, f0);                                 /* fmuls f8, f8, f0    @0x80091488 */
        f13 = tls_bef32_ld((const void*)(uintptr_t)(r7 + 0x10u));/* lfs  f13, 16(r7)   @0x8009148C */
        f10 = tls_fmuls(f12, f0);                               /* fmuls f10, f12, f0  @0x80091490 */
        f12 = tls_fmuls(f13, f0);                               /* fmuls f12, f13, f0  @0x80091494 */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0x10u), f22);      /* stfs  f22, 16(r6)   @0x80091498 */
        f9 = tls_fmuls(f9, f0);                                 /* fmuls f9, f9, f0    @0x8009149C */
        f13 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x14u));/* lfs  f13, 20(r6)   @0x800914A0 */
        tls_bef32_st(t4 + 0x00u, f7);                           /* stfs  f7,  8(r1)    @0x800914A4 */
        f22 = tls_fadds(f13, f11);                              /* fadds f22, f13, f11 @0x800914A8 */
        f11 = tls_bef32_ld((const void*)(uintptr_t)(r7 + 0x20u));/* lfs  f11, 32(r7)   @0x800914AC */
        f13 = tls_bef32_ld((const void*)(uintptr_t)(r7 + 0x24u));/* lfs  f13, 36(r7)   @0x800914B0 */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0x14u), f22);      /* stfs  f22, 20(r6)   @0x800914B4 */
        f21 = tls_fmuls(f11, f0);                               /* fmuls f21, f11, f0  @0x800914B8 */
        f22 = tls_fmuls(f13, f0);                               /* fmuls f22, f13, f0  @0x800914BC */
        f25 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x18u));/* lfs  f25, 24(r6)   @0x800914C0 */
        f13 = tls_bef32_ld((const void*)(uintptr_t)(r7 + 0x1cu));/* lfs  f13, 28(r7)   @0x800914C4 */
        f25 = tls_fadds(f25, f15);                              /* fadds f25, f25, f15 @0x800914C8 */
        f11 = tls_bef32_ld((const void*)(uintptr_t)(r7 + 0x18u));/* lfs  f11, 24(r7)   @0x800914CC */
        f13 = tls_fmuls(f13, f0);                               /* fmuls f13, f13, f0  @0x800914D0 */
        f15 = tls_bef32_ld((const void*)(uintptr_t)(r7 + 0x14u));/* lfs  f15, 20(r7)   @0x800914D4 */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0x18u), f25);      /* stfs  f25, 24(r6)   @0x800914D8 */
        f11 = tls_fmuls(f11, f0);                               /* fmuls f11, f11, f0  @0x800914DC */
        f0 = tls_fmuls(f15, f0);                                /* fmuls f0, f15, f0 - the LAST use of wD @0x800914E0 */
        f25 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x1cu));/* lfs  f25, 28(r6)   @0x800914E4 */
        tls_bef32_st(t4 + 0x04u, f8);                           /* stfs  f8,  12(r1)   @0x800914E8 */
        f15 = tls_fadds(f25, f16);                              /* fadds f15, f25, f16 @0x800914EC */
        tls_bef32_st(t4 + 0x08u, f9);                           /* stfs  f9,  16(r1)   @0x800914F0 */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0x1cu), f15);      /* stfs  f15, 28(r6)   @0x800914F4 */
        f15 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x20u));/* lfs  f15, 32(r6)   @0x800914F8 */
        tls_bef32_st(t4 + 0x0cu, f10);                          /* stfs  f10, 20(r1)   @0x800914FC */
        f15 = tls_fadds(f15, f17);                              /* fadds f15, f15, f17 @0x80091500 */
        tls_bef32_st(t4 + 0x10u, f12);                          /* stfs  f12, 24(r1)   @0x80091504 */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0x20u), f15);      /* stfs  f15, 32(r6)   @0x80091508 */
        f15 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x24u));/* lfs  f15, 36(r6)   @0x8009150C */
        tls_bef32_st(t4 + 0x14u, f0);                           /* stfs  f0,  28(r1)   @0x80091510 */
        f15 = tls_fadds(f15, f18);                              /* fadds f15, f15, f18 @0x80091514 */
        tls_bef32_st(t4 + 0x18u, f11);                          /* stfs  f11, 32(r1)   @0x80091518 */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0x24u), f15);      /* stfs  f15, 36(r6)   @0x8009151C */
        f15 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x28u));/* lfs  f15, 40(r6)   @0x80091520 */
        tls_bef32_st(t4 + 0x1cu, f13);                          /* stfs  f13, 36(r1)   @0x80091524 */
        f15 = tls_fadds(f15, f19);                              /* fadds f15, f15, f19 @0x80091528 */
        tls_bef32_st(t4 + 0x20u, f21);                          /* stfs  f21, 40(r1)   @0x8009152C */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0x28u), f15);      /* stfs  f15, 40(r6)   @0x80091530 */
        f15 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x2cu));/* lfs  f15, 44(r6)   @0x80091534 */
        tls_bef32_st(t4 + 0x24u, f22);                          /* stfs  f22, 44(r1)   @0x80091538 */
        f15 = tls_fadds(f15, f20);                              /* fadds f15, f15, f20 @0x8009153C */
        tls_bef32_st(t4 + 0x28u, f23);                          /* stfs  f23, 48(r1)   @0x80091540 */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0x2cu), f15);      /* stfs  f15, 44(r6)   @0x80091544 */

        /* ---- the D term is ADDED, the record advances, and the ONE store that is not a float is
         *      last: the caller's pointer word, advanced by one matrix ------------------------ */
        r6 = tls_be32_ld((const void*)(uintptr_t)r3);           /* lwz   r6, 0(r3) = dst, reload 4 @0x80091548 */
        tls_bef32_st(t4 + 0x2cu, f24);                          /* stfs  f24, 52(r1)   @0x8009154C */
        f15 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x0u));/* lfs   f15, 0(r6)    @0x80091550 */
        f7 = tls_fadds(f15, f7);                                /* fadds f7, f15, f7   @0x80091554 */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0x0u), f7);        /* stfs  f7, 0(r6)     @0x80091558 */
        f7 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x4u)); /* lfs   f7, 4(r6)     @0x8009155C */
        f7 = tls_fadds(f7, f8);                                 /* fadds f7, f7, f8    @0x80091560 */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0x4u), f7);        /* stfs  f7, 4(r6)     @0x80091564 */
        f7 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x8u)); /* lfs   f7, 8(r6)     @0x80091568 */
        f7 = tls_fadds(f7, f9);                                 /* fadds f7, f7, f9    @0x8009156C */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0x8u), f7);        /* stfs  f7, 8(r6)     @0x80091570 */
        f7 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0xcu)); /* lfs   f7, 12(r6)    @0x80091574 */
        f7 = tls_fadds(f7, f10);                                /* fadds f7, f7, f10   @0x80091578 */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0xcu), f7);        /* stfs  f7, 12(r6)    @0x8009157C */
        f7 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x10u));/* lfs   f7, 16(r6)    @0x80091580 */
        f7 = tls_fadds(f7, f12);                                /* fadds f7, f7, f12   @0x80091584 */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0x10u), f7);       /* stfs  f7, 16(r6)    @0x80091588 */
        f7 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x14u));/* lfs   f7, 20(r6)    @0x8009158C */
        r5 += 0x24u;                                            /* addi  r5, r5, 36    @0x80091590 */
        f0 = tls_fadds(f7, f0);                                 /* fadds f0, f7, f0    @0x80091594 */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0x14u), f0);       /* stfs  f0, 20(r6)    @0x80091598 */
        f0 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x18u));/* lfs   f0, 24(r6)    @0x8009159C */
        f0 = tls_fadds(f0, f11);                                /* fadds f0, f0, f11   @0x800915A0 */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0x18u), f0);       /* stfs  f0, 24(r6)    @0x800915A4 */
        f0 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x1cu));/* lfs   f0, 28(r6)    @0x800915A8 */
        f0 = tls_fadds(f0, f13);                                /* fadds f0, f0, f13   @0x800915AC */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0x1cu), f0);       /* stfs  f0, 28(r6)    @0x800915B0 */
        f0 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x20u));/* lfs   f0, 32(r6)    @0x800915B4 */
        f0 = tls_fadds(f0, f21);                                /* fadds f0, f0, f21   @0x800915B8 */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0x20u), f0);       /* stfs  f0, 32(r6)    @0x800915BC */
        f0 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x24u));/* lfs   f0, 36(r6)    @0x800915C0 */
        f0 = tls_fadds(f0, f22);                                /* fadds f0, f0, f22   @0x800915C4 */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0x24u), f0);       /* stfs  f0, 36(r6)    @0x800915C8 */
        f0 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x28u));/* lfs   f0, 40(r6)    @0x800915CC */
        f0 = tls_fadds(f0, f23);                                /* fadds f0, f0, f23   @0x800915D0 */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0x28u), f0);       /* stfs  f0, 40(r6)    @0x800915D4 */
        f0 = tls_bef32_ld((const void*)(uintptr_t)(r6 + 0x2cu));/* lfs   f0, 44(r6)    @0x800915D8 */
        f0 = tls_fadds(f0, f24);                                /* fadds f0, f0, f24   @0x800915DC */
        tls_bef32_st((void*)(uintptr_t)(r6 + 0x2cu), f0);       /* stfs  f0, 44(r6)    @0x800915E0 */

        r6 = tls_be32_ld((const void*)(uintptr_t)r3);           /* lwz   r6, 0(r3)     @0x800915E4 */
        r0 = r6 + 0x30u;                                        /* addi  r0, r6, 48    @0x800915E8 */
        tls_be32_st((void*)(uintptr_t)r3, r0);                  /* stw   r0, 0(r3)     @0x800915EC */
    } while ((ctr -= 1u) != 0u);                                /* bc 16, 0, 0x80091170 @0x800915F0 */
}
