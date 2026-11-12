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

#include "tls_platform.h"     /* AP-FY: TLS_GUEST_CODE_FRAME (part 7) - the modelled r1 */
#include "tls_guest_api.h"
#include "tls_ps.h"
#include "tls_be.h"

/* AP-FY: the ROOT passes its own frame's addresses to four callees that dereference them as GUEST
 * addresses, so this body needs a modelled `r1` (port/platform/tls_platform.h part 7). The other
 * body in this unit does not, and uses none of it. */
#define R1_FRAME  TLS_GUEST_CODE_FRAME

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

/* =============================================================================================
 * 5c.46 AP-FY (BATCH 23): `atn_Model_updateMatrices` - 1 036 PPC bytes, 259 instructions, retail
 * 0x80091684, `src/game_compass.c:437`. THE ROOT: the last body of weight in the project
 * (0.784 %, 1.6x the entire remaining 164), the only remaining user of `DCZeroRange` and
 * `atn_Matrix_concat`, and the body whose payment makes `atn_HUD_projectWorldPoints` read ZERO
 * bodies.
 *
 * IT IS A DISPATCHER, NOT ARITHMETIC. Three arguments, and every one of them is a POINTER:
 *
 *     self  (r3)  the model object: +0x58 = THE DESTINATION POINTER WORD (trap (QQQ)),
 *                 +0x5c = a word it writes, +0x60..+0x8f = the caller's matrix copied in,
 *                 +0x20c = the flag word, +0x164+0x18k / +0x1c4 = the sub-context
 *     a     (r4)  the caller's Mtx - copied to self+0x60 and handed on as the pipeline's `a`
 *     idx   (r5)  the index array: f1/f3 index it, and f2/f4 do NOT (that pair of pairs is the
 *                 whole difference between the two halves)
 *
 * and it does, in order:
 *
 *   1. `r31 = fn_8008D784(self)` - THE MODEL CONTEXT, and every later branch reads its fields;
 *   2. `atn_Matrix_copy(self+0x60, a)`; `self->0x5c = ctx->0x48`;
 *   3. a THREE-WAY test of `self->0x20c`'s bits 4 and 5 and of `fn_8008E2D4(sys_getMainManager())
 *      == 3`, which selects the sub-context (`self+0x164+0x18*ctx->0x48` or `self+0x1c4`) and
 *      writes `-1` into `self->0x5c` on the third path;
 *   4. `area_getAreaId(ctx+0x30)` -> a FIVE-INSTRUCTION UNSIGNED RANGE TEST (`subfic`, `orc`,
 *      `srwi`, `subf`, `srwi`) whose answer `r25` picks the TWO HALVES OF THE WHOLE FUNCTION;
 *   5. `DCZeroRange(self->0x58, def->0x10*0x30)` - the destination is ZEROED first;
 *   6. ONE loop of `def->0x14` iterations that concatenates and copies matrices, in each half;
 *   7. and then, if any of `def->0x1c / 0x24 / 0x2c` is non-zero, THE FOCUS PIPELINE ITSELF:
 *      `fn_8009A0F8`, `fn_8009A2C0` and `fn_800910D4` (one half) or `fn_800909B0`, `fn_80090C58`
 *      and `fn_800910D4` (the other), each handed `r1+0x8` - THE ADDRESS OF ITS OWN STACK WORD -
 *      as the destination, with `0xE0000000` (the locked cache) as the SOURCE.
 *
 * FIVE BORROWED CALLEES. `fn_8008D784`, `fn_8008E2D4`, `fn_8008EECC`, `area_getAreaId` and
 * `sys_getMainManager` are COMPILED bodies in the 990 tree (`game_minimap.c:1156`,
 * `game_marker.c:61`, `game_marker.c:880`, `game_area.c:708`, `game_map.c:692`), so the real port
 * links the tree's own copies and only DECLARES them (the AP-FQ rule). The two code harnesses have
 * no 990 objects: `code_cases.h` supplies the five RECORDERS they link, and those must not call
 * this layer (trap (YYY)).
 *
 * THE DESTINATION IS A POINTER WORD, AND IT IS ON THE FRAME. `lwz r0, 0x58(r26)` at 0x80091744 is
 * the only read of it; the body then keeps the ADVANCED pointer in its own stack slot `r1+0x8` and
 * re-reads it for every copy (0x800917C4, :D0, 0x80091840, :4C, 0x80091950, :5C, 0x800919CC, :D8).
 * `r1+0x8` is not guest memory, so what the caller observes is the SEED WORD at `self+0x58` and the
 * MEMORY WRITTEN THROUGH IT - which is why the case poisons that memory and digests it (trap (QQQ):
 * seed it, print it, assert it; and a scratch slot is part of the model, not an implementation
 * detail, because the pipeline calls receive its ADDRESS).
 *
 * THE THREE GUARDS CONVERGE ON ONE LABEL (0x80091704) and the `beq`s at 0x800916D8/0x800916E4 go
 * there too - NOT to 0x8009170C. So `area_getAreaId` is called on EVERY path, and the register the
 * range test consumes is its answer in all three cases. (An earlier reading of the rendering put the
 * two `beq`s at 0x8009170C, i.e. one call later, which would have made `r5` the flag word; the
 * mechanical two-readings diff is what settled it - `build/asm_diff.py` reads 259 = 259 /
 * DIFFERENCES: 0.)
 *
 * Two readings agree instruction for instruction: this block and
 * `python tools/port_retail.py 0x80091684 1036 --follow`. Every statement below cites its word.
 * ============================================================================================= */

/* ---- the five borrowed callees, declared in the body's own unit with the TREE's types --------- */
extern void* fn_8008D784(void* p);          /* src/game_minimap.c:1156 - the model context        */
extern void* fn_8008E2D4(void* p);          /* src/game_marker.c:61   - compared with 3           */
extern void* fn_8008EECC(void* p);          /* src/game_marker.c:880  - the matrix array          */
extern u32   area_getAreaId(const u32* p);  /* src/game_area.c:708    - the range test's input    */
extern u32   sys_getMainManager(void);      /* src/game_map.c:692     - handed to fn_8008E2D4     */

/* `rlwinm`'s rotate is a LEFT rotate (trap (TTT)); `extlwi rA,rS,n,b` is `rlwinm rA,rS,b,0,n-1`,
 * so the two guards below are "extract r3's bit 4" and "extract r3's bit 5" into bit 31 and then
 * sign-extend - which is why the `srawi.` that follows each of them is a BIT TEST and not a shift. */
static u32 tls_rotl32(u32 value, u32 sh) {
    sh &= 31u;
    return sh ? ((value << sh) | (value >> (32u - sh))) : value;
}

/* THE SIGNATURE IS ONE LINE ON PURPOSE (AP-FO trap (CCC)): `port_chain.py`'s definition census is
 * line-confined, and a wrapped parameter list makes a landed body read "TO WRITE" for ever. */
void atn_Model_updateMatrices(void* self_, const void* a_, const u32* idx_) {
    u32 r26 = (u32)(uintptr_t)self_;
    u32 r24 = (u32)(uintptr_t)a_;
    u32 r27 = (u32)(uintptr_t)idx_;
    u32 r31, r30, r29, r28, r25;
    u32 r0, r3, r4, r5, r6, r7, r8;

    /* the prologue (`stwu r1,-0xf0` / `mflr` / `stw` / `stmw r24,0xd0`) and the epilogue
     * (`lmw r24,0xd0` / `lwz` / `mtlr` / `addi` / `blr`) are the ABI, not the body: this layer has
     * no guest stack (AP-FD refusal #3). The three `or`s below ARE the argument moves. */
    r26 = r26 | r26;                                  /* or r26, r3, r3        @0x80091694 */
    r24 = r24 | r24;                                  /* or r24, r4, r4        @0x80091698 */
    r27 = r27 | r27;                                  /* or r27, r5, r5        @0x8009169C */
    r31 = (u32)(uintptr_t)fn_8008D784((void*)(uintptr_t)r26);  /* bl fn_8008D784 @0x800916A0 */
    r31 = r31 | r31;                                  /* or r31, r3, r3        @0x800916A4 */
    r4 = r24 | r24;                                   /* or r4, r24, r24       @0x800916A8 */
    r3 = r26 + 0x60u;                                 /* addi r3, r26, 96      @0x800916AC */
    atn_Matrix_copy((void*)(uintptr_t)r3, (const void*)(uintptr_t)r4);   /* @0x800916B0 */
    r0 = tls_be32_ld((const void*)(uintptr_t)(r31 + 0x48u));            /* lwz r0, 72(r31) @0x800916B4 */
    tls_be32_st((void*)(uintptr_t)(r26 + 0x5cu), r0);                   /* stw r0, 92(r26) @0x800916B8 */
    r3 = tls_be32_ld((const void*)(uintptr_t)(r26 + 0x20cu));           /* lwz r3, 524(r26) @0x800916BC */
    r4 = tls_be32_ld((const void*)(uintptr_t)(r31 + 0x48u));            /* lwz r4, 72(r31) @0x800916C0 */
    r0 = tls_rotl32(r3, 27u) & 0xC0000000u;           /* extlwi r0,r3,2,27 = rlwinm r0,r3,27,0,1 @0x800916C4 */
    r4 = r4 * 0x18u;                                  /* mulli r4, r4, 24      @0x800916C8 */
    r0 = (u32)((s32)r0 >> 31);                        /* srawi. r0, r0, 31     @0x800916CC */
    r4 = r26 + r4;                                    /* add r4, r26, r4       @0x800916D0 */
    r30 = r4 + 0x164u;                                /* addi r30, r4, 356     @0x800916D4 */
    if (r0 == 0u) goto l_704;                          /* bc 12,2 (beq)         @0x800916D8 */
    r0 = tls_rotl32(r3, 26u) & 0xC0000000u;           /* extlwi r0,r3,2,26 = rlwinm r0,r3,26,0,1 @0x800916DC */
    r0 = (u32)((s32)r0 >> 31);                        /* srawi. r0, r0, 31     @0x800916E0 */
    if (r0 == 0u) goto l_704;                          /* bc 12,2 (beq)         @0x800916E4 */
    r3 = sys_getMainManager();                        /* bl fn_8008B964        @0x800916E8 */
    r3 = (u32)(uintptr_t)fn_8008E2D4((void*)(uintptr_t)r3);  /* bl fn_8008E2D4 @0x800916EC */
    if ((s32)r3 != 3) goto l_704;                     /* cmp*  @0x800916F0 ; cmpwi r3, 3 ; bc 4,2 (bne) @0x800916F4 */
    r0 = 0xFFFFFFFFu;                                 /* li r0, -1             @0x800916F8 */
    tls_be32_st((void*)(uintptr_t)(r26 + 0x5cu), r0); /* stw r0, 92(r26)       @0x800916FC */
    r30 = r26 + 0x1c4u;                               /* addi r30, r26, 452    @0x80091700 */
l_704:
    r3 = r31 + 0x30u;                                 /* addi r3, r31, 48      @0x80091704 */
    r3 = area_getAreaId((const u32*)(uintptr_t)r3);   /* bl fn_80089ACC        @0x80091708 */
    r5 = r3 * 0x30u;                                  /* mulli r5, r3, 48      @0x8009170C */
    r3 = tls_be32_ld((const void*)(uintptr_t)(r30 + 0x8u));             /* lwz r3, 8(r30)  @0x80091710 */
    r4 = 0x1800u;                                     /* li r4, 6144           @0x80091714 */
    r29 = tls_be32_ld((const void*)(uintptr_t)(r3 + 0x38u));            /* lwz r29, 56(r3) @0x80091718 */
    r3 = r31 + 0x30u;                                 /* addi r3, r31, 48      @0x8009171C */
    r0 = 0x1800u - r5;                                /* subfic r0, r5, 6144   @0x80091720 */
    r4 = r4 | ~r5;                                    /* orc r4, r4, r5        @0x80091724 */
    r0 = r0 >> 1;                                     /* srwi r0, r0, 1        @0x80091728 */
    r0 = r4 - r0;                                     /* subf r0, r0, r4       @0x8009172C */
    r25 = r0 >> 31;                                   /* srwi r25, r0, 31      @0x80091730 */
    r3 = (u32)(uintptr_t)fn_8008EECC((void*)(uintptr_t)r3);  /* bl fn_8008EECC @0x80091734 */
    r28 = r3 | r3;                                    /* or r28, r3, r3        @0x80091738 */
    r3 = r30 | r30;                                   /* or r3, r30, r30       @0x8009173C */
    r3 = fn_80476130((const void*)(uintptr_t)r3);     /* bl fn_80476130        @0x80091740 */
    r0 = tls_be32_ld((const void*)(uintptr_t)(r26 + 0x58u));            /* lwz r0, 88(r26) @0x80091744 */
    r24 = r3 | r3;                                    /* or r24, r3, r3        @0x80091748 */
    tls_be32_st((void*)(uintptr_t)(R1_FRAME + 0x8u), r0);   /* stw r0, 8(r1)         @0x8009174C */
    r3 = r0 | r0;                                     /* or r3, r0, r0         @0x80091750 */
    r0 = tls_be32_ld((const void*)(uintptr_t)(r29 + 0x10u));            /* lwz r0, 16(r29) @0x80091754 */
    r4 = r0 * 0x30u;                                  /* mulli r4, r0, 48      @0x80091758 */
    DCZeroRange((void*)(uintptr_t)r3, r4);            /* bl DCZeroRange        @0x8009175C */
    if (r25 == 0u) goto l_918F4;                       /* cmp*  @0x80091760 ; cmpwi r25,0 ; bc 12,2 @0x80091764 */
    if (r27 == 0u) goto l_917F4;                       /* cmp*  @0x80091768 ; cmpwi r27,0 ; bc 12,2 @0x8009176C */
    /* ---- HALF ONE, indexed: fn_8009A504 fills the destination, then the loop --------------- */
    r3 = tls_be32_ld((const void*)(uintptr_t)(r30 + 0x8u));             /* lwz r3, 8(r30)  @0x80091770 */
    r4 = r24 | r24;                                   /* or r4, r24, r24       @0x80091774 */
    r5 = r28 | r28;                                   /* or r5, r28, r28       @0x80091778 */
    r6 = r27 | r27;                                   /* or r6, r27, r27       @0x8009177C */
    r7 = tls_be32_ld((const void*)(uintptr_t)(r3 + 0x44u));             /* lwz r7, 68(r3)  @0x80091780 */
    r8 = r26 + 0x60u;                                 /* addi r8, r26, 96      @0x80091784 */
    r3 = 0xE0000000u;                                 /* lis r3, -8192         @0x80091788 */
    fn_8009A504((void*)(uintptr_t)r3, (const void*)(uintptr_t)r4, (const void*)(uintptr_t)r5,
                (const u32*)(uintptr_t)r6, r7, (const void*)(uintptr_t)r8);   /* @0x8009178C */
    r24 = 0u;                                         /* li r24, 0             @0x80091790 */
    r30 = 0u;                                         /* li r30, 0             @0x80091794 */
    goto l_917E4;                                     /* b 0x800917E4          @0x80091798 */
l_9179C:
    r0 = tls_be32_ld((const void*)(uintptr_t)(r29 + 0x18u));            /* lwz r0, 24(r29) @0x8009179C */
    r3 = R1_FRAME + 0xa0u;                         /* addi r3, r1, 160      @0x800917A0 */
    r5 = r26 + 0x60u;                                 /* addi r5, r26, 96      @0x800917A4 */
    r4 = r0 + r30;                                    /* add r4, r0, r30       @0x800917A8 */
    r0 = tls_be32_ld((const void*)(uintptr_t)(r4 + 0x4u));              /* lwz r0, 4(r4)   @0x800917AC */
    r0 = r0 << 2;                                     /* slwi r0, r0, 2        @0x800917B0 */
    r0 = tls_be32_ld((const void*)(uintptr_t)(r27 + r0));               /* lwzx r0, r27, r0 @0x800917B4 */
    r0 = r0 * 0x30u;                                  /* mulli r0, r0, 48      @0x800917B8 */
    r4 = r28 + r0;                                    /* add r4, r28, r0       @0x800917BC */
    atn_Matrix_concat((void*)(uintptr_t)r3, (const void*)(uintptr_t)r4,
                      (const void*)(uintptr_t)r5);    /* bl atn_Matrix_concat  @0x800917C0 */
    r3 = tls_be32_ld((const void*)(uintptr_t)(R1_FRAME + 0x8u));                   /* lwz r3, 8(r1)   @0x800917C4 */
    r4 = R1_FRAME + 0xa0u;                         /* addi r4, r1, 160      @0x800917C8 */
    atn_Matrix_copy((void*)(uintptr_t)r3, (const void*)(uintptr_t)r4);  /* bl atn_Matrix_copy @0x800917CC */
    r3 = tls_be32_ld((const void*)(uintptr_t)(R1_FRAME + 0x8u));                   /* lwz r3, 8(r1)   @0x800917D0 */
    r30 = r30 + 8u;                                   /* addi r30, r30, 8      @0x800917D4 */
    r24 = r24 + 1u;                                   /* addi r24, r24, 1      @0x800917D8 */
    r0 = r3 + 0x30u;                                  /* addi r0, r3, 48       @0x800917DC */
    tls_be32_st((void*)(uintptr_t)(R1_FRAME + 0x8u), r0);   /* stw r0, 8(r1)         @0x800917E0 */
l_917E4:
    r0 = tls_be32_ld((const void*)(uintptr_t)(r29 + 0x14u));            /* lwz r0, 20(r29) @0x800917E4 */
    if ((s32)r24 < (s32)r0) goto l_9179C;              /* cmp*  @0x800917E8 ; cmpw r24,r0 ; bc 12,0 (blt) @0x800917EC */
    goto l_9186C;                                     /* b 0x8009186C          @0x800917F0 */
l_917F4:
    /* ---- HALF ONE, not indexed: fn_8009A490, then the loop --------------------------------- */
    r3 = r31 + 0x30u;                                 /* addi r3, r31, 48      @0x800917F4 */
    r3 = area_getAreaId((const u32*)(uintptr_t)r3);   /* bl fn_80089ACC        @0x800917F8 */
    r6 = r3 | r3;                                     /* or r6, r3, r3         @0x800917FC */
    r4 = r24 | r24;                                   /* or r4, r24, r24       @0x80091800 */
    r5 = r28 | r28;                                   /* or r5, r28, r28       @0x80091804 */
    r7 = r26 + 0x60u;                                 /* addi r7, r26, 96      @0x80091808 */
    r3 = 0xE0000000u;                                 /* lis r3, -8192         @0x8009180C */
    fn_8009A490((void*)(uintptr_t)r3, (const void*)(uintptr_t)r4, (const void*)(uintptr_t)r5,
                r6, (const void*)(uintptr_t)r7);      /* bl fn_8009A490        @0x80091810 */
    r24 = 0u;                                         /* li r24, 0             @0x80091814 */
    r27 = 0u;                                         /* li r27, 0             @0x80091818 */
    goto l_91860;                                     /* b 0x80091860          @0x8009181C */
l_91820:
    r0 = tls_be32_ld((const void*)(uintptr_t)(r29 + 0x18u));            /* lwz r0, 24(r29) @0x80091820 */
    r3 = R1_FRAME + 0x70u;                         /* addi r3, r1, 112      @0x80091824 */
    r5 = r26 + 0x60u;                                 /* addi r5, r26, 96      @0x80091828 */
    r4 = r0 + r27;                                    /* add r4, r0, r27       @0x8009182C */
    r0 = tls_be32_ld((const void*)(uintptr_t)(r4 + 0x4u));              /* lwz r0, 4(r4)   @0x80091830 */
    r0 = r0 * 0x30u;                                  /* mulli r0, r0, 48      @0x80091834 */
    r4 = r28 + r0;                                    /* add r4, r28, r0       @0x80091838 */
    atn_Matrix_concat((void*)(uintptr_t)r3, (const void*)(uintptr_t)r4,
                      (const void*)(uintptr_t)r5);    /* bl atn_Matrix_concat  @0x8009183C */
    r3 = tls_be32_ld((const void*)(uintptr_t)(R1_FRAME + 0x8u));                   /* lwz r3, 8(r1)   @0x80091840 */
    r4 = R1_FRAME + 0x70u;                         /* addi r4, r1, 112      @0x80091844 */
    atn_Matrix_copy((void*)(uintptr_t)r3, (const void*)(uintptr_t)r4);  /* bl atn_Matrix_copy @0x80091848 */
    r3 = tls_be32_ld((const void*)(uintptr_t)(R1_FRAME + 0x8u));                   /* lwz r3, 8(r1)   @0x8009184C */
    r27 = r27 + 8u;                                   /* addi r27, r27, 8      @0x80091850 */
    r24 = r24 + 1u;                                   /* addi r24, r24, 1      @0x80091854 */
    r0 = r3 + 0x30u;                                  /* addi r0, r3, 48       @0x80091858 */
    tls_be32_st((void*)(uintptr_t)(R1_FRAME + 0x8u), r0);   /* stw r0, 8(r1)         @0x8009185C */
l_91860:
    r0 = tls_be32_ld((const void*)(uintptr_t)(r29 + 0x14u));            /* lwz r0, 20(r29) @0x80091860 */
    if ((s32)r24 < (s32)r0) goto l_91820;              /* cmp*  @0x80091864 ; cmpw r24,r0 ; blt     @0x80091868 */
l_9186C:
    /* ---- the pipeline's three-way gate, then the three FOCUS calls -------------------------- */
    r6 = tls_be32_ld((const void*)(uintptr_t)(r29 + 0x1cu));            /* lwz r6, 28(r29) @0x8009186C */
    if ((s32)r6 != 0) goto l_91890;                    /* cmp*  @0x80091870 ; cmpwi r6,0 ; bc 4,2 (bne) @0x80091874 */
    r0 = tls_be32_ld((const void*)(uintptr_t)(r29 + 0x24u));            /* lwz r0, 36(r29) @0x80091878 */
    if ((s32)r0 != 0) goto l_91890;                    /* cmp*  @0x8009187C ; cmpwi r0,0 ; bne      @0x80091880 */
    r0 = tls_be32_ld((const void*)(uintptr_t)(r29 + 0x2cu));            /* lwz r0, 44(r29) @0x80091884 */
    if ((s32)r0 == 0) goto l_91A7C;                    /* cmp*  @0x80091888 ; cmpwi r0,0 ; beq      @0x8009188C */
l_91890:
    r3 = tls_be32_ld((const void*)(uintptr_t)(R1_FRAME + 0x8u));                   /* lwz r3, 8(r1)   @0x80091890 */
    r4 = 0xE0000000u;                                 /* lis r4, -8192         @0x80091894 */
    r5 = tls_be32_ld((const void*)(uintptr_t)(r29 + 0x20u));            /* lwz r5, 32(r29) @0x80091898 */
    fn_8009A0F8((void*)(uintptr_t)r3, (const void*)(uintptr_t)r4, r5, r6);   /* @0x8009189C */
    r0 = tls_be32_ld((const void*)(uintptr_t)(r29 + 0x1cu));            /* lwz r0, 28(r29) @0x800918A0 */
    r3 = R1_FRAME + 0x8u;                      /* addi r3, r1, 8        @0x800918A4 */
    r5 = tls_be32_ld((const void*)(uintptr_t)(R1_FRAME + 0x8u));                   /* lwz r5, 8(r1)   @0x800918A8 */
    r4 = 0xE0000000u;                                 /* lis r4, -8192         @0x800918AC */
    r0 = r0 * 0x30u;                                  /* mulli r0, r0, 48      @0x800918B0 */
    r0 = r5 + r0;                                     /* add r0, r5, r0        @0x800918B4 */
    tls_be32_st((void*)(uintptr_t)(R1_FRAME + 0x8u), r0);   /* stw r0, 8(r1)         @0x800918B8 */
    r5 = tls_be32_ld((const void*)(uintptr_t)(r29 + 0x28u));            /* lwz r5, 40(r29) @0x800918BC */
    r6 = tls_be32_ld((const void*)(uintptr_t)(r29 + 0x24u));            /* lwz r6, 36(r29) @0x800918C0 */
    fn_8009A2C0((void*)(uintptr_t)r3, (const void*)(uintptr_t)r4, r5, r6);   /* @0x800918C4 */
    r0 = tls_be32_ld((const void*)(uintptr_t)(r29 + 0x24u));            /* lwz r0, 36(r29) @0x800918C8 */
    r3 = R1_FRAME + 0x8u;                      /* addi r3, r1, 8        @0x800918CC */
    r5 = tls_be32_ld((const void*)(uintptr_t)(R1_FRAME + 0x8u));                   /* lwz r5, 8(r1)   @0x800918D0 */
    r4 = 0xE0000000u;                                 /* lis r4, -8192         @0x800918D4 */
    r0 = r0 * 0x30u;                                  /* mulli r0, r0, 48      @0x800918D8 */
    r0 = r5 + r0;                                     /* add r0, r5, r0        @0x800918DC */
    tls_be32_st((void*)(uintptr_t)(R1_FRAME + 0x8u), r0);   /* stw r0, 8(r1)         @0x800918E0 */
    r5 = tls_be32_ld((const void*)(uintptr_t)(r29 + 0x30u));            /* lwz r5, 48(r29) @0x800918E4 */
    r6 = tls_be32_ld((const void*)(uintptr_t)(r29 + 0x2cu));            /* lwz r6, 44(r29) @0x800918E8 */
    fn_800910D4((void*)(uintptr_t)r3, (const void*)(uintptr_t)r4, (const void*)(uintptr_t)r5, r6); /* @0x800918EC */
    goto l_91A7C;                                     /* b 0x80091A7C          @0x800918F0 */
l_918F4:
    /* ---- HALF TWO, indexed: fn_80090834, then the loop ------------------------------------- */
    if (r27 == 0u) goto l_91980;                       /* cmp*  @0x800918F4 ; cmpwi r27,0 ; bc 12,2 @0x800918F8 */
    r3 = tls_be32_ld((const void*)(uintptr_t)(r30 + 0x8u));             /* lwz r3, 8(r30)  @0x800918FC */
    r4 = r24 | r24;                                   /* or r4, r24, r24       @0x80091900 */
    r5 = r28 | r28;                                   /* or r5, r28, r28       @0x80091904 */
    r6 = r27 | r27;                                   /* or r6, r27, r27       @0x80091908 */
    r7 = tls_be32_ld((const void*)(uintptr_t)(r3 + 0x44u));             /* lwz r7, 68(r3)  @0x8009190C */
    r8 = r26 + 0x60u;                                 /* addi r8, r26, 96      @0x80091910 */
    r3 = 0xE0000000u;                                 /* lis r3, -8192         @0x80091914 */
    fn_80090834((void*)(uintptr_t)r3, (const void*)(uintptr_t)r4, (const void*)(uintptr_t)r5,
                (const u32*)(uintptr_t)r6, r7, (const void*)(uintptr_t)r8);   /* @0x80091918 */
    r24 = 0u;                                         /* li r24, 0             @0x8009191C */
    r30 = 0u;                                         /* li r30, 0             @0x80091920 */
    goto l_91970;                                     /* b 0x80091970          @0x80091924 */
l_91928:
    r0 = tls_be32_ld((const void*)(uintptr_t)(r29 + 0x18u));            /* lwz r0, 24(r29) @0x80091928 */
    r3 = R1_FRAME + 0x40u;                         /* addi r3, r1, 64       @0x8009192C */
    r5 = r26 + 0x60u;                                 /* addi r5, r26, 96      @0x80091930 */
    r4 = r0 + r30;                                    /* add r4, r0, r30       @0x80091934 */
    r0 = tls_be32_ld((const void*)(uintptr_t)(r4 + 0x4u));              /* lwz r0, 4(r4)   @0x80091938 */
    r0 = r0 << 2;                                     /* slwi r0, r0, 2        @0x8009193C */
    r0 = tls_be32_ld((const void*)(uintptr_t)(r27 + r0));               /* lwzx r0, r27, r0 @0x80091940 */
    r0 = r0 * 0x30u;                                  /* mulli r0, r0, 48      @0x80091944 */
    r4 = r28 + r0;                                    /* add r4, r28, r0       @0x80091948 */
    atn_Matrix_concat((void*)(uintptr_t)r3, (const void*)(uintptr_t)r4,
                      (const void*)(uintptr_t)r5);    /* bl atn_Matrix_concat  @0x8009194C */
    r3 = tls_be32_ld((const void*)(uintptr_t)(R1_FRAME + 0x8u));                   /* lwz r3, 8(r1)   @0x80091950 */
    r4 = R1_FRAME + 0x40u;                         /* addi r4, r1, 64       @0x80091954 */
    atn_Matrix_copy((void*)(uintptr_t)r3, (const void*)(uintptr_t)r4);  /* bl atn_Matrix_copy @0x80091958 */
    r3 = tls_be32_ld((const void*)(uintptr_t)(R1_FRAME + 0x8u));                   /* lwz r3, 8(r1)   @0x8009195C */
    r30 = r30 + 8u;                                   /* addi r30, r30, 8      @0x80091960 */
    r24 = r24 + 1u;                                   /* addi r24, r24, 1      @0x80091964 */
    r0 = r3 + 0x30u;                                  /* addi r0, r3, 48       @0x80091968 */
    tls_be32_st((void*)(uintptr_t)(R1_FRAME + 0x8u), r0);   /* stw r0, 8(r1)         @0x8009196C */
l_91970:
    r0 = tls_be32_ld((const void*)(uintptr_t)(r29 + 0x14u));            /* lwz r0, 20(r29) @0x80091970 */
    if ((s32)r24 < (s32)r0) goto l_91928;              /* cmp*  @0x80091974 ; cmpw r24,r0 ; blt     @0x80091978 */
    goto l_919F8;                                     /* b 0x800919F8          @0x8009197C */
l_91980:
    /* ---- HALF TWO, not indexed: fn_800908FC, then the loop --------------------------------- */
    r3 = r31 + 0x30u;                                 /* addi r3, r31, 48      @0x80091980 */
    r3 = area_getAreaId((const u32*)(uintptr_t)r3);   /* bl fn_80089ACC        @0x80091984 */
    r6 = r3 | r3;                                     /* or r6, r3, r3         @0x80091988 */
    r4 = r24 | r24;                                   /* or r4, r24, r24       @0x8009198C */
    r5 = r28 | r28;                                   /* or r5, r28, r28       @0x80091990 */
    r7 = r26 + 0x60u;                                 /* addi r7, r26, 96      @0x80091994 */
    r3 = 0xE0000000u;                                 /* lis r3, -8192         @0x80091998 */
    fn_800908FC((void*)(uintptr_t)r3, (const void*)(uintptr_t)r4, (const void*)(uintptr_t)r5,
                r6, (const void*)(uintptr_t)r7);      /* bl fn_800908FC        @0x8009199C */
    r24 = 0u;                                         /* li r24, 0             @0x800919A0 */
    r27 = 0u;                                         /* li r27, 0             @0x800919A4 */
    goto l_919EC;                                     /* b 0x800919EC          @0x800919A8 */
l_919AC:
    r0 = tls_be32_ld((const void*)(uintptr_t)(r29 + 0x18u));            /* lwz r0, 24(r29) @0x800919AC */
    r3 = R1_FRAME + 0x10u;                         /* addi r3, r1, 16       @0x800919B0 */
    r5 = r26 + 0x60u;                                 /* addi r5, r26, 96      @0x800919B4 */
    r4 = r0 + r27;                                    /* add r4, r0, r27       @0x800919B8 */
    r0 = tls_be32_ld((const void*)(uintptr_t)(r4 + 0x4u));              /* lwz r0, 4(r4)   @0x800919BC */
    r0 = r0 * 0x30u;                                  /* mulli r0, r0, 48      @0x800919C0 */
    r4 = r28 + r0;                                    /* add r4, r28, r0       @0x800919C4 */
    atn_Matrix_concat((void*)(uintptr_t)r3, (const void*)(uintptr_t)r4,
                      (const void*)(uintptr_t)r5);    /* bl atn_Matrix_concat  @0x800919C8 */
    r3 = tls_be32_ld((const void*)(uintptr_t)(R1_FRAME + 0x8u));                   /* lwz r3, 8(r1)   @0x800919CC */
    r4 = R1_FRAME + 0x10u;                         /* addi r4, r1, 16       @0x800919D0 */
    atn_Matrix_copy((void*)(uintptr_t)r3, (const void*)(uintptr_t)r4);  /* bl atn_Matrix_copy @0x800919D4 */
    r3 = tls_be32_ld((const void*)(uintptr_t)(R1_FRAME + 0x8u));                   /* lwz r3, 8(r1)   @0x800919D8 */
    r27 = r27 + 8u;                                   /* addi r27, r27, 8      @0x800919DC */
    r24 = r24 + 1u;                                   /* addi r24, r24, 1      @0x800919E0 */
    r0 = r3 + 0x30u;                                  /* addi r0, r3, 48       @0x800919E4 */
    tls_be32_st((void*)(uintptr_t)(R1_FRAME + 0x8u), r0);   /* stw r0, 8(r1)         @0x800919E8 */
l_919EC:
    r0 = tls_be32_ld((const void*)(uintptr_t)(r29 + 0x14u));            /* lwz r0, 20(r29) @0x800919EC */
    if ((s32)r24 < (s32)r0) goto l_919AC;              /* cmp*  @0x800919F0 ; cmpw r24,r0 ; blt     @0x800919F4 */
l_919F8:
    r6 = tls_be32_ld((const void*)(uintptr_t)(r29 + 0x1cu));            /* lwz r6, 28(r29) @0x800919F8 */
    if ((s32)r6 != 0) goto l_91A1C;                    /* cmp*  @0x800919FC ; cmpwi r6,0 ; bne      @0x80091A00 */
    r0 = tls_be32_ld((const void*)(uintptr_t)(r29 + 0x24u));            /* lwz r0, 36(r29) @0x80091A04 */
    if ((s32)r0 != 0) goto l_91A1C;                    /* cmp*  @0x80091A08 ; cmpwi r0,0 ; bne      @0x80091A0C */
    r0 = tls_be32_ld((const void*)(uintptr_t)(r29 + 0x2cu));            /* lwz r0, 44(r29) @0x80091A10 */
    if ((s32)r0 == 0) goto l_91A7C;                    /* cmp*  @0x80091A14 ; cmpwi r0,0 ; beq      @0x80091A18 */
l_91A1C:
    r3 = tls_be32_ld((const void*)(uintptr_t)(R1_FRAME + 0x8u));                   /* lwz r3, 8(r1)   @0x80091A1C */
    r4 = 0xE0000000u;                                 /* lis r4, -8192         @0x80091A20 */
    r5 = tls_be32_ld((const void*)(uintptr_t)(r29 + 0x20u));            /* lwz r5, 32(r29) @0x80091A24 */
    fn_800909B0((void*)(uintptr_t)r3, (const void*)(uintptr_t)r4, (const void*)(uintptr_t)r5, r6); /* @0x80091A28 */
    r0 = tls_be32_ld((const void*)(uintptr_t)(r29 + 0x1cu));            /* lwz r0, 28(r29) @0x80091A2C */
    r3 = R1_FRAME + 0x8u;                      /* addi r3, r1, 8        @0x80091A30 */
    r5 = tls_be32_ld((const void*)(uintptr_t)(R1_FRAME + 0x8u));                   /* lwz r5, 8(r1)   @0x80091A34 */
    r4 = 0xE0000000u;                                 /* lis r4, -8192         @0x80091A38 */
    r0 = r0 * 0x30u;                                  /* mulli r0, r0, 48      @0x80091A3C */
    r0 = r5 + r0;                                     /* add r0, r5, r0        @0x80091A40 */
    tls_be32_st((void*)(uintptr_t)(R1_FRAME + 0x8u), r0);   /* stw r0, 8(r1)         @0x80091A44 */
    r5 = tls_be32_ld((const void*)(uintptr_t)(r29 + 0x28u));            /* lwz r5, 40(r29) @0x80091A48 */
    r6 = tls_be32_ld((const void*)(uintptr_t)(r29 + 0x24u));            /* lwz r6, 36(r29) @0x80091A4C */
    fn_80090C58((void*)(uintptr_t)r3, (const void*)(uintptr_t)r4, (const void*)(uintptr_t)r5, r6); /* @0x80091A50 */
    r0 = tls_be32_ld((const void*)(uintptr_t)(r29 + 0x24u));            /* lwz r0, 36(r29) @0x80091A54 */
    r3 = R1_FRAME + 0x8u;                      /* addi r3, r1, 8        @0x80091A58 */
    r5 = tls_be32_ld((const void*)(uintptr_t)(R1_FRAME + 0x8u));                   /* lwz r5, 8(r1)   @0x80091A5C */
    r4 = 0xE0000000u;                                 /* lis r4, -8192         @0x80091A60 */
    r0 = r0 * 0x30u;                                  /* mulli r0, r0, 48      @0x80091A64 */
    r0 = r5 + r0;                                     /* add r0, r5, r0        @0x80091A68 */
    tls_be32_st((void*)(uintptr_t)(R1_FRAME + 0x8u), r0);   /* stw r0, 8(r1)         @0x80091A6C */
    r5 = tls_be32_ld((const void*)(uintptr_t)(r29 + 0x30u));            /* lwz r5, 48(r29) @0x80091A70 */
    r6 = tls_be32_ld((const void*)(uintptr_t)(r29 + 0x2cu));            /* lwz r6, 44(r29) @0x80091A74 */
    fn_800910D4((void*)(uintptr_t)r3, (const void*)(uintptr_t)r4, (const void*)(uintptr_t)r5, r6); /* @0x80091A78 */
l_91A7C:
    return;
}
