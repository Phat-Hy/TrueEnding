/* Port of fn_8022D478 (0x8022D478, game_res_model.c) - 9 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 0 pieces are REFUSED rather than approximated. A piece that contains a branch is emitted as a
 * REGION (5c.46 AP-DH): the whole instruction set every path reaches, rendered as C control flow,
 * with each exit the body's own hand-over - so one row covers a piece that can end at any one of
 * several calls, or at a call on one path and its own return on another.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x8022D478  tls_native_fn_8022D478  pc  none  0x80695E88	0x8022D48C   # piece 0
// PORT-ROW: 0x8022D48C  tls_native_fn_8022D48C  pc  none  yield:0x8022D328,yield:0x8022D49C,yield:0x8022D534   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x8022D5A0  tls_native_fn_8022D5A0  pc  none   # piece 2 (returns cpu->lr)
// PORT-ROW: 0x8022D5DC  tls_native_fn_8022D5DC  pc  none  0x8004FF58	0x8022D5E8   # piece 3
// PORT-ROW: 0x8022D5E8  tls_native_fn_8022D5E8  pc  none  yield:0x8022D328,yield:0x8022D534,yield:0x8022D6F4   # piece 4 (returns cpu->lr)
// PORT-ROW: 0x8022D610  tls_native_fn_8022D610  pc  none  0x805F8CA0	0x8022D664   # piece 5
// PORT-ROW: 0x8022D664  tls_native_fn_8022D664  pc  none  yield:0x8022D328,yield:0x8022D534,yield:0x8022D6F4   # piece 6 (returns cpu->lr)
// PORT-ROW: 0x8022D6CC  tls_native_fn_8022D6CC  pc  none  yield:0x8022D328,yield:0x8022D534,yield:0x8022D6F4   # piece 7 (returns cpu->lr)
// PORT-ROW: 0x8022D744  tls_native_fn_8022D744  pc  none  ret:324   # piece 8 (returns the caller's lr from r1+324 - 4 columns?)
#include <string.h>
#include <math.h>
#include "cpu/cpu.h"
/* tls_native_guest_call (recomp/tls_native_decls.h, generated from the manifest). */
#include "tls_native_decls.h"

static f32 tls_f32_of(u32 bits) { f32 v; memcpy(&v, &bits, sizeof(v)); return v; }
static u32 tls_f32_bits(f32 v) { u32 b; memcpy(&b, &v, sizeof(b)); return b; }
static f32 tls_ldf32(CPUState* cpu, u32 ea) { return tls_f32_of(mem_read32(cpu, ea)); }
static void tls_stf32(CPUState* cpu, u32 ea, f32 v) { mem_write32(cpu, ea, tls_f32_bits(v)); }
static f64 tls_ldf64(CPUState* cpu, u32 ea) { u64 b = mem_read64(cpu, ea); f64 v; memcpy(&v, &b, sizeof(v)); return v; }
static void tls_stf64(CPUState* cpu, u32 ea, f64 v) { u64 b; memcpy(&b, &v, sizeof(b)); mem_write64(cpu, ea, b); }
static u64 tls_f64_bits(f64 v) { u64 b; memcpy(&b, &v, sizeof(b)); return b; }
static f64 tls_f64_from_bits(u64 b) { f64 v; memcpy(&v, &b, sizeof(v)); return v; }
static u32 tls_rotl32(u32 x, u32 n) { n &= 31u; return n ? ((x << n) | (x >> (32u - n))) : x; }

u32 tls_native_fn_8022D478(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-320; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -320(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)324, cpu->gpr[0]);   /* stw r0,324(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 320u;   /* addi r11,r1,320 */
    cpu->lr = 0x8022D48Cu;
    return 0x80695E88u;
}

u32 tls_native_fn_8022D48C(CPUState* cpu) {
    goto label_8022D48C;   /* the region is a graph: enter at the row's pc */
label_8022D48C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r31,-26380(r13) */
label_8022D490:;
    cpu->gpr[19] = cpu->gpr[3];   /* or r19, r3, r3 */
label_8022D494:;
    cpu->gpr[22] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r22,12(r3) */
label_8022D498:;
    cpu->gpr[20] = cpu->gpr[4];   /* or r20, r4, r4 */
label_8022D49C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)116);   /* lwz r0,116(r3) */
label_8022D4A0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8022D4A4:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8022D49Cu;   /* loop yield: hand the head back */
        goto label_8022D49C;
    }   /* 4, 2, 0x8022D49C */
label_8022D4A8:;
    cpu->downcount -= 35u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8022D4AC:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)116, cpu->gpr[0]);   /* stw r0,116(r3) */
label_8022D4B0:;
    cpu->gpr[30] = cpu->gpr[1] + 216u;   /* addi r30,r1,216 */
label_8022D4B4:;
    cpu->gpr[29] = cpu->gpr[1] + 168u;   /* addi r29,r1,168 */
label_8022D4B8:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)348, false, 0u, false, 0x8022D4B8u);   /* psq_l f1, 348(r31), 0, 0 */
label_8022D4BC:;
    cpu->gpr[27] = cpu->gpr[1] + 40u;   /* addi r27,r1,40 */
label_8022D4C0:;
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[31] + (u32)(s32)356, false, 0u, false, 0x8022D4C0u);   /* psq_l f2, 356(r31), 0, 0 */
label_8022D4C4:;
    cpu->gpr[28] = cpu->gpr[1] + 24u;   /* addi r28,r1,24 */
label_8022D4C8:;
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[31] + (u32)(s32)364, false, 0u, false, 0x8022D4C8u);   /* psq_l f3, 364(r31), 0, 0 */
label_8022D4CC:;
    cpu->gpr[26] = cpu->gpr[1] + 56u;   /* addi r26,r1,56 */
label_8022D4D0:;
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[31] + (u32)(s32)372, false, 0u, false, 0x8022D4D0u);   /* psq_l f4, 372(r31), 0, 0 */
label_8022D4D4:;
    cpu->gpr[25] = cpu->gpr[1] + 120u;   /* addi r25,r1,120 */
label_8022D4D8:;
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[31] + (u32)(s32)380, false, 0u, false, 0x8022D4D8u);   /* psq_l f5, 380(r31), 0, 0 */
label_8022D4DC:;
    cpu->gpr[24] = cpu->gpr[1] + 72u;   /* addi r24,r1,72 */
label_8022D4E0:;
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[31] + (u32)(s32)388, false, 0u, false, 0x8022D4E0u);   /* psq_l f6, 388(r31), 0, 0 */
label_8022D4E4:;
    cpu->gpr[23] = cpu->gpr[1] + 8u;   /* addi r23,r1,8 */
label_8022D4E8:;
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[30] + (u32)(s32)40, false, 0u, false, 0x8022D4E8u);   /* psq_st f6, 40(r30), 0, 0 */
label_8022D4EC:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x8022D4ECu);   /* psq_st f1, 0(r30), 0, 0 */
label_8022D4F0:;
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[30] + (u32)(s32)8, false, 0u, false, 0x8022D4F0u);   /* psq_st f2, 8(r30), 0, 0 */
label_8022D4F4:;
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[30] + (u32)(s32)16, false, 0u, false, 0x8022D4F4u);   /* psq_st f3, 16(r30), 0, 0 */
label_8022D4F8:;
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[30] + (u32)(s32)24, false, 0u, false, 0x8022D4F8u);   /* psq_st f4, 24(r30), 0, 0 */
label_8022D4FC:;
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[30] + (u32)(s32)32, false, 0u, false, 0x8022D4FCu);   /* psq_st f5, 32(r30), 0, 0 */
label_8022D500:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)468, false, 0u, false, 0x8022D500u);   /* psq_l f1, 468(r31), 0, 0 */
label_8022D504:;
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[31] + (u32)(s32)476, false, 0u, false, 0x8022D504u);   /* psq_l f2, 476(r31), 0, 0 */
label_8022D508:;
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[31] + (u32)(s32)484, false, 0u, false, 0x8022D508u);   /* psq_l f3, 484(r31), 0, 0 */
label_8022D50C:;
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[31] + (u32)(s32)492, false, 0u, false, 0x8022D50Cu);   /* psq_l f4, 492(r31), 0, 0 */
label_8022D510:;
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[31] + (u32)(s32)500, false, 0u, false, 0x8022D510u);   /* psq_l f5, 500(r31), 0, 0 */
label_8022D514:;
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[31] + (u32)(s32)508, false, 0u, false, 0x8022D514u);   /* psq_l f6, 508(r31), 0, 0 */
label_8022D518:;
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[29] + (u32)(s32)40, false, 0u, false, 0x8022D518u);   /* psq_st f6, 40(r29), 0, 0 */
label_8022D51C:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)0, false, 0u, false, 0x8022D51Cu);   /* psq_st f1, 0(r29), 0, 0 */
label_8022D520:;
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[29] + (u32)(s32)8, false, 0u, false, 0x8022D520u);   /* psq_st f2, 8(r29), 0, 0 */
label_8022D524:;
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[29] + (u32)(s32)16, false, 0u, false, 0x8022D524u);   /* psq_st f3, 16(r29), 0, 0 */
label_8022D528:;
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[29] + (u32)(s32)24, false, 0u, false, 0x8022D528u);   /* psq_st f4, 24(r29), 0, 0 */
label_8022D52C:;
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[29] + (u32)(s32)32, false, 0u, false, 0x8022D52Cu);   /* psq_st f5, 32(r29), 0, 0 */
label_8022D530:;
    goto label_8022D72C;   /* b 0x8022D72C */
label_8022D534:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)196);   /* lwz r0,196(r22) */
label_8022D538:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8022D53C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022D728;   /* 12, 2, 0x8022D728 */
label_8022D540:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[22];   /* or r3, r22, r22 */
label_8022D544:;
    cpu->gpr[4] = cpu->gpr[20];   /* or r4, r20, r20 */
label_8022D548:;
    cpu->lr = 0x8022D54Cu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8022D328u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8022D328u, &tls_cyc);   /* in-block call 0x8022D328 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED: hand it over */ }
    if (tls_native_call_continuation(cpu, 0x8022D54Cu))
        return 0x8022D54Cu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8022D54C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8022D550:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022D728;   /* 12, 2, 0x8022D728 */
label_8022D554:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[22] + (u32)(s32)156, false, 0u, false, 0x8022D554u);   /* psq_l f1, 156(r22), 0, 0 */
label_8022D558:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)164);   /* lfs f2,164(r22) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8022D55C:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)64, (f32)cpu->fpr[2]);   /* stfs f2,64(r1) */
label_8022D560:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_8022D564:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)0, false, 0u, false, 0x8022D564u);   /* psq_st f1, 0(r26), 0, 0 */
label_8022D568:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)204);   /* lfs f0,204(r22) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8022D56C:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)68, (f32)cpu->fpr[0]);   /* stfs f0,68(r1) */
label_8022D570:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)760);   /* lwz r0,760(r3) */
label_8022D574:;
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)764);   /* lwz r21,764(r3) */
label_8022D578:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_8022D57C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8022D5DC;   /* 4, 2, 0x8022D5DC */
label_8022D580:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[27] + (u32)(s32)0, false, 0u, false, 0x8022D580u);   /* psq_l f1, 0(r27), 0, 0 */
label_8022D584:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_8022D588:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfs f2,48(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8022D58C:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lfs f0,52(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8022D590:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x8022D590u);   /* psq_st f1, 0(r28), 0, 0 */
label_8022D594:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[2]);   /* stfs f2,32(r1) */
label_8022D598:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[0]);   /* stfs f0,36(r1) */
label_8022D59C:;
    cpu->lr = 0x8022D5A0u;   /* continuation of the call at 8022D59C */
    return 0x800C122Cu;
label_8022D5DC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31] + 516u;   /* addi r3,r31,516 */
label_8022D5E0:;
    cpu->gpr[4] = cpu->gpr[1] + 56u;   /* addi r4,r1,56 */
label_8022D5E4:;
    cpu->lr = 0x8022D5E8u;   /* continuation of the call at 8022D5E4 */
    return 0x8004FF58u;
label_8022D728:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[22] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)4);   /* lwz r22,4(r22) */
label_8022D72C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[22]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r22, 0 */
label_8022D730:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8022D534u;   /* loop yield: hand the head back */
        goto label_8022D534;
    }   /* 4, 2, 0x8022D534 */
label_8022D734:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8022D738:;
    mem_write32(cpu, cpu->gpr[19] + (u32)(s32)116, cpu->gpr[0]);   /* stw r0,116(r19) */
label_8022D73C:;
    cpu->gpr[11] = cpu->gpr[1] + 320u;   /* addi r11,r1,320 */
label_8022D740:;
    cpu->lr = 0x8022D744u;   /* continuation of the call at 8022D740 */
    return 0x80695ED4u;
}

u32 tls_native_fn_8022D5A0(CPUState* cpu) {
    goto label_8022D5A0;   /* the region is a graph: enter at the row's pc */
label_8022D5A0:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8022D5A4:;
    cpu->gpr[21] = cpu->gpr[3];   /* or r21, r3, r3 */
label_8022D5A8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8022D5B4;   /* 4, 2, 0x8022D5B4 */
label_8022D5AC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_8022D5B0:;
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)764);   /* lwz r21,764(r3) */
label_8022D5B4:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)0, false, 0u, false, 0x8022D5B4u);   /* psq_l f1, 0(r26), 0, 0 */
label_8022D5B8:;
    cpu->gpr[4] = cpu->gpr[26];   /* or r4, r26, r26 */
label_8022D5BC:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lfs f2,64(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8022D5C0:;
    cpu->gpr[5] = cpu->gpr[26];   /* or r5, r26, r26 */
label_8022D5C4:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lfs f0,68(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8022D5C8:;
    cpu->gpr[3] = cpu->gpr[21] + 292u;   /* addi r3,r21,292 */
label_8022D5CC:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[27] + (u32)(s32)0, false, 0u, false, 0x8022D5CCu);   /* psq_st f1, 0(r27), 0, 0 */
label_8022D5D0:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[2]);   /* stfs f2,48(r1) */
label_8022D5D4:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[0]);   /* stfs f0,52(r1) */
label_8022D5D8:;
    cpu->lr = 0x8022D5DCu;   /* continuation of the call at 8022D5D8 */
    return 0x805F93C0u;
}

u32 tls_native_fn_8022D5DC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31] + 516u;   /* addi r3,r31,516 */
    cpu->gpr[4] = cpu->gpr[1] + 56u;   /* addi r4,r1,56 */
    cpu->lr = 0x8022D5E8u;
    return 0x8004FF58u;
}

u32 tls_native_fn_8022D5E8(CPUState* cpu) {
    goto label_8022D5E8;   /* the region is a graph: enter at the row's pc */
label_8022D534:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)196);   /* lwz r0,196(r22) */
label_8022D538:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8022D53C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022D728;   /* 12, 2, 0x8022D728 */
label_8022D540:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[22];   /* or r3, r22, r22 */
label_8022D544:;
    cpu->gpr[4] = cpu->gpr[20];   /* or r4, r20, r20 */
label_8022D548:;
    cpu->lr = 0x8022D54Cu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8022D328u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8022D328u, &tls_cyc);   /* in-block call 0x8022D328 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED: hand it over */ }
    if (tls_native_call_continuation(cpu, 0x8022D54Cu))
        return 0x8022D54Cu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8022D54C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8022D550:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022D728;   /* 12, 2, 0x8022D728 */
label_8022D554:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[22] + (u32)(s32)156, false, 0u, false, 0x8022D554u);   /* psq_l f1, 156(r22), 0, 0 */
label_8022D558:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)164);   /* lfs f2,164(r22) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8022D55C:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)64, (f32)cpu->fpr[2]);   /* stfs f2,64(r1) */
label_8022D560:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_8022D564:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)0, false, 0u, false, 0x8022D564u);   /* psq_st f1, 0(r26), 0, 0 */
label_8022D568:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)204);   /* lfs f0,204(r22) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8022D56C:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)68, (f32)cpu->fpr[0]);   /* stfs f0,68(r1) */
label_8022D570:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)760);   /* lwz r0,760(r3) */
label_8022D574:;
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)764);   /* lwz r21,764(r3) */
label_8022D578:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_8022D57C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8022D5DC;   /* 4, 2, 0x8022D5DC */
label_8022D580:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[27] + (u32)(s32)0, false, 0u, false, 0x8022D580u);   /* psq_l f1, 0(r27), 0, 0 */
label_8022D584:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_8022D588:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfs f2,48(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8022D58C:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lfs f0,52(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8022D590:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x8022D590u);   /* psq_st f1, 0(r28), 0, 0 */
label_8022D594:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[2]);   /* stfs f2,32(r1) */
label_8022D598:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[0]);   /* stfs f0,36(r1) */
label_8022D59C:;
    cpu->lr = 0x8022D5A0u;   /* continuation of the call at 8022D59C */
    return 0x800C122Cu;
label_8022D5DC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31] + 516u;   /* addi r3,r31,516 */
label_8022D5E0:;
    cpu->gpr[4] = cpu->gpr[1] + 56u;   /* addi r4,r1,56 */
label_8022D5E4:;
    cpu->lr = 0x8022D5E8u;   /* continuation of the call at 8022D5E4 */
    return 0x8004FF58u;
label_8022D5E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8022D5EC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022D728;   /* 12, 2, 0x8022D728 */
label_8022D5F0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_8022D5F4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)760);   /* lwz r0,760(r3) */
label_8022D5F8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_8022D5FC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8022D698;   /* 4, 2, 0x8022D698 */
label_8022D600:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31] + 348u;   /* addi r3,r31,348 */
label_8022D604:;
    cpu->gpr[4] = cpu->gpr[21] + 292u;   /* addi r4,r21,292 */
label_8022D608:;
    cpu->gpr[5] = cpu->gpr[1] + 120u;   /* addi r5,r1,120 */
label_8022D60C:;
    cpu->lr = 0x8022D610u;   /* continuation of the call at 8022D60C */
    return 0x805F89F0u;
label_8022D698:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)192);   /* lwz r4,192(r22) */
label_8022D69C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)76);   /* lwz r0,76(r4) */
label_8022D6A0:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000004u;   /* rlwinm r0,r0,0,29,29 */
label_8022D6A4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_8022D6A8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8022D6E0;   /* 4, 2, 0x8022D6E0 */
label_8022D6AC:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[27] + (u32)(s32)0, false, 0u, false, 0x8022D6ACu);   /* psq_l f1, 0(r27), 0, 0 */
label_8022D6B0:;
    cpu->gpr[4] = cpu->gpr[23];   /* or r4, r23, r23 */
label_8022D6B4:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfs f2,48(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8022D6B8:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lfs f0,52(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8022D6BC:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[23] + (u32)(s32)0, false, 0u, false, 0x8022D6BCu);   /* psq_st f1, 0(r23), 0, 0 */
label_8022D6C0:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[2]);   /* stfs f2,16(r1) */
label_8022D6C4:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)20, (f32)cpu->fpr[0]);   /* stfs f0,20(r1) */
label_8022D6C8:;
    cpu->lr = 0x8022D6CCu;   /* continuation of the call at 8022D6C8 */
    return 0x800C122Cu;
label_8022D6E0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read16(cpu, cpu->gpr[22] + (u32)(s32)24);   /* lhz r0,24(r22) */
label_8022D6E4:;
    cpu->gpr[0] = cpu->gpr[0] | 0x00004000u;   /* ori r0, r0, 0x4000 */
label_8022D6E8:;
    mem_write16(cpu, cpu->gpr[22] + (u32)(s32)24, (u16)cpu->gpr[0]);   /* sth r0,24(r22) */
label_8022D6EC:;
    cpu->gpr[18] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)196);   /* lwz r18,196(r22) */
label_8022D6F0:;
    goto label_8022D720;   /* b 0x8022D720 */
label_8022D6F4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[18] + (u32)(s32)400);   /* lwz r0,400(r18) */
label_8022D6F8:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm r0,r0,0,30,30 */
label_8022D6FC:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_8022D700:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8022D71C;   /* 4, 2, 0x8022D71C */
label_8022D704:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[22];   /* or r3, r22, r22 */
label_8022D708:;
    cpu->gpr[4] = cpu->gpr[18];   /* or r4, r18, r18 */
label_8022D70C:;
    cpu->gpr[7] = cpu->gpr[21];   /* or r7, r21, r21 */
label_8022D710:;
    cpu->gpr[5] = cpu->gpr[1] + 216u;   /* addi r5,r1,216 */
label_8022D714:;
    cpu->gpr[6] = cpu->gpr[1] + 168u;   /* addi r6,r1,168 */
label_8022D718:;
    cpu->lr = 0x8022D71Cu;   /* the chunk's bl */
    goto label_8022DD1C;   /* INLINED: the callee cannot return, so its code is in this region */
label_8022D71C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[18] = mem_read32(cpu, cpu->gpr[18] + (u32)(s32)4);   /* lwz r18,4(r18) */
label_8022D720:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[18]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r18, 0 */
label_8022D724:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8022D6F4u;   /* loop yield: hand the head back */
        goto label_8022D6F4;
    }   /* 4, 2, 0x8022D6F4 */
label_8022D728:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[22] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)4);   /* lwz r22,4(r22) */
label_8022D72C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[22]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r22, 0 */
label_8022D730:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8022D534u;   /* loop yield: hand the head back */
        goto label_8022D534;
    }   /* 4, 2, 0x8022D534 */
label_8022D734:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8022D738:;
    mem_write32(cpu, cpu->gpr[19] + (u32)(s32)116, cpu->gpr[0]);   /* stw r0,116(r19) */
label_8022D73C:;
    cpu->gpr[11] = cpu->gpr[1] + 320u;   /* addi r11,r1,320 */
label_8022D740:;
    cpu->lr = 0x8022D744u;   /* continuation of the call at 8022D740 */
    return 0x80695ED4u;
label_8022DD1C:;
    cpu->downcount -= 59u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-3920; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -3920(r1) */
label_8022DD20:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8022DD24:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)3924, cpu->gpr[0]);   /* stw r0,3924(r1) */
label_8022DD28:;
    cpu->gpr[0] = 3912u;   /* li r0,3912 */
label_8022DD2C:;
    cpu->gpr[11] = cpu->gpr[1] + 3632u;   /* addi r11,r1,3632 */
label_8022DD30:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3904, cpu->fpr[31]);   /* stfd f31,3904(r1) */
label_8022DD34:;
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD34u);   /* psq_stx f31, r1, r0, 0, 0 */
label_8022DD38:;
    cpu->gpr[0] = 3896u;   /* li r0,3896 */
label_8022DD3C:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3888, cpu->fpr[30]);   /* stfd f30,3888(r1) */
label_8022DD40:;
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD40u);   /* psq_stx f30, r1, r0, 0, 0 */
label_8022DD44:;
    cpu->gpr[0] = 3880u;   /* li r0,3880 */
label_8022DD48:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3872, cpu->fpr[29]);   /* stfd f29,3872(r1) */
label_8022DD4C:;
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD4Cu);   /* psq_stx f29, r1, r0, 0, 0 */
label_8022DD50:;
    cpu->gpr[0] = 3864u;   /* li r0,3864 */
label_8022DD54:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3856, cpu->fpr[28]);   /* stfd f28,3856(r1) */
label_8022DD58:;
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD58u);   /* psq_stx f28, r1, r0, 0, 0 */
label_8022DD5C:;
    cpu->gpr[0] = 3848u;   /* li r0,3848 */
label_8022DD60:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3840, cpu->fpr[27]);   /* stfd f27,3840(r1) */
label_8022DD64:;
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD64u);   /* psq_stx f27, r1, r0, 0, 0 */
label_8022DD68:;
    cpu->gpr[0] = 3832u;   /* li r0,3832 */
label_8022DD6C:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3824, cpu->fpr[26]);   /* stfd f26,3824(r1) */
label_8022DD70:;
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD70u);   /* psq_stx f26, r1, r0, 0, 0 */
label_8022DD74:;
    cpu->gpr[0] = 3816u;   /* li r0,3816 */
label_8022DD78:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3808, cpu->fpr[25]);   /* stfd f25,3808(r1) */
label_8022DD7C:;
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD7Cu);   /* psq_stx f25, r1, r0, 0, 0 */
label_8022DD80:;
    cpu->gpr[0] = 3800u;   /* li r0,3800 */
label_8022DD84:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3792, cpu->fpr[24]);   /* stfd f24,3792(r1) */
label_8022DD88:;
    ppc_psq_store_inline(cpu, 24u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD88u);   /* psq_stx f24, r1, r0, 0, 0 */
label_8022DD8C:;
    cpu->gpr[0] = 3784u;   /* li r0,3784 */
label_8022DD90:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3776, cpu->fpr[23]);   /* stfd f23,3776(r1) */
label_8022DD94:;
    ppc_psq_store_inline(cpu, 23u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD94u);   /* psq_stx f23, r1, r0, 0, 0 */
label_8022DD98:;
    cpu->gpr[0] = 3768u;   /* li r0,3768 */
label_8022DD9C:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3760, cpu->fpr[22]);   /* stfd f22,3760(r1) */
label_8022DDA0:;
    ppc_psq_store_inline(cpu, 22u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DDA0u);   /* psq_stx f22, r1, r0, 0, 0 */
label_8022DDA4:;
    cpu->gpr[0] = 3752u;   /* li r0,3752 */
label_8022DDA8:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3744, cpu->fpr[21]);   /* stfd f21,3744(r1) */
label_8022DDAC:;
    ppc_psq_store_inline(cpu, 21u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DDACu);   /* psq_stx f21, r1, r0, 0, 0 */
label_8022DDB0:;
    cpu->gpr[0] = 3736u;   /* li r0,3736 */
label_8022DDB4:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3728, cpu->fpr[20]);   /* stfd f20,3728(r1) */
label_8022DDB8:;
    ppc_psq_store_inline(cpu, 20u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DDB8u);   /* psq_stx f20, r1, r0, 0, 0 */
label_8022DDBC:;
    cpu->gpr[0] = 3720u;   /* li r0,3720 */
label_8022DDC0:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3712, cpu->fpr[19]);   /* stfd f19,3712(r1) */
label_8022DDC4:;
    ppc_psq_store_inline(cpu, 19u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DDC4u);   /* psq_stx f19, r1, r0, 0, 0 */
label_8022DDC8:;
    cpu->gpr[0] = 3704u;   /* li r0,3704 */
label_8022DDCC:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3696, cpu->fpr[18]);   /* stfd f18,3696(r1) */
label_8022DDD0:;
    ppc_psq_store_inline(cpu, 18u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DDD0u);   /* psq_stx f18, r1, r0, 0, 0 */
label_8022DDD4:;
    cpu->gpr[0] = 3688u;   /* li r0,3688 */
label_8022DDD8:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3680, cpu->fpr[17]);   /* stfd f17,3680(r1) */
label_8022DDDC:;
    ppc_psq_store_inline(cpu, 17u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DDDCu);   /* psq_stx f17, r1, r0, 0, 0 */
label_8022DDE0:;
    cpu->gpr[0] = 3672u;   /* li r0,3672 */
label_8022DDE4:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3664, cpu->fpr[16]);   /* stfd f16,3664(r1) */
label_8022DDE8:;
    ppc_psq_store_inline(cpu, 16u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DDE8u);   /* psq_stx f16, r1, r0, 0, 0 */
label_8022DDEC:;
    cpu->gpr[0] = 3656u;   /* li r0,3656 */
label_8022DDF0:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3648, cpu->fpr[15]);   /* stfd f15,3648(r1) */
label_8022DDF4:;
    ppc_psq_store_inline(cpu, 15u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DDF4u);   /* psq_stx f15, r1, r0, 0, 0 */
label_8022DDF8:;
    cpu->gpr[0] = 3640u;   /* li r0,3640 */
label_8022DDFC:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3632, cpu->fpr[14]);   /* stfd f14,3632(r1) */
label_8022DE00:;
    ppc_psq_store_inline(cpu, 14u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DE00u);   /* psq_stx f14, r1, r0, 0, 0 */
label_8022DE04:;
    cpu->lr = 0x8022DE08u;   /* continuation of the call at 8022DE04 */
    return 0x80695E78u;
}

u32 tls_native_fn_8022D610(CPUState* cpu) {
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[25] + (u32)(s32)0, false, 0u, false, 0x8022D610u);   /* psq_l f1, 0(r25), 0, 0 */
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[25] + (u32)(s32)8, false, 0u, false, 0x8022D618u);   /* psq_l f2, 8(r25), 0, 0 */
    cpu->gpr[4] = cpu->gpr[24];   /* or r4, r24, r24 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[25] + (u32)(s32)16, false, 0u, false, 0x8022D620u);   /* psq_l f3, 16(r25), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[25] + (u32)(s32)24, false, 0u, false, 0x8022D624u);   /* psq_l f4, 24(r25), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[25] + (u32)(s32)32, false, 0u, false, 0x8022D628u);   /* psq_l f5, 32(r25), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[25] + (u32)(s32)40, false, 0u, false, 0x8022D62Cu);   /* psq_l f6, 40(r25), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x8022D630u);   /* psq_st f1, 0(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[30] + (u32)(s32)8, false, 0u, false, 0x8022D634u);   /* psq_st f2, 8(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[30] + (u32)(s32)16, false, 0u, false, 0x8022D638u);   /* psq_st f3, 16(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[30] + (u32)(s32)24, false, 0u, false, 0x8022D63Cu);   /* psq_st f4, 24(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[30] + (u32)(s32)32, false, 0u, false, 0x8022D640u);   /* psq_st f5, 32(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[30] + (u32)(s32)40, false, 0u, false, 0x8022D644u);   /* psq_st f6, 40(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[24] + (u32)(s32)0, false, 0u, false, 0x8022D648u);   /* psq_st f1, 0(r24), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[24] + (u32)(s32)8, false, 0u, false, 0x8022D64Cu);   /* psq_st f2, 8(r24), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[24] + (u32)(s32)16, false, 0u, false, 0x8022D650u);   /* psq_st f3, 16(r24), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[24] + (u32)(s32)24, false, 0u, false, 0x8022D654u);   /* psq_st f4, 24(r24), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[24] + (u32)(s32)32, false, 0u, false, 0x8022D658u);   /* psq_st f5, 32(r24), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[24] + (u32)(s32)40, false, 0u, false, 0x8022D65Cu);   /* psq_st f6, 40(r24), 0, 0 */
    cpu->lr = 0x8022D664u;
    return 0x805F8CA0u;
}

u32 tls_native_fn_8022D664(CPUState* cpu) {
    goto label_8022D664;   /* the region is a graph: enter at the row's pc */
label_8022D534:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)196);   /* lwz r0,196(r22) */
label_8022D538:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8022D53C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022D728;   /* 12, 2, 0x8022D728 */
label_8022D540:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[22];   /* or r3, r22, r22 */
label_8022D544:;
    cpu->gpr[4] = cpu->gpr[20];   /* or r4, r20, r20 */
label_8022D548:;
    cpu->lr = 0x8022D54Cu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8022D328u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8022D328u, &tls_cyc);   /* in-block call 0x8022D328 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED: hand it over */ }
    if (tls_native_call_continuation(cpu, 0x8022D54Cu))
        return 0x8022D54Cu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8022D54C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8022D550:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022D728;   /* 12, 2, 0x8022D728 */
label_8022D554:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[22] + (u32)(s32)156, false, 0u, false, 0x8022D554u);   /* psq_l f1, 156(r22), 0, 0 */
label_8022D558:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)164);   /* lfs f2,164(r22) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8022D55C:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)64, (f32)cpu->fpr[2]);   /* stfs f2,64(r1) */
label_8022D560:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_8022D564:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)0, false, 0u, false, 0x8022D564u);   /* psq_st f1, 0(r26), 0, 0 */
label_8022D568:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)204);   /* lfs f0,204(r22) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8022D56C:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)68, (f32)cpu->fpr[0]);   /* stfs f0,68(r1) */
label_8022D570:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)760);   /* lwz r0,760(r3) */
label_8022D574:;
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)764);   /* lwz r21,764(r3) */
label_8022D578:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_8022D57C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8022D5DC;   /* 4, 2, 0x8022D5DC */
label_8022D580:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[27] + (u32)(s32)0, false, 0u, false, 0x8022D580u);   /* psq_l f1, 0(r27), 0, 0 */
label_8022D584:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_8022D588:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfs f2,48(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8022D58C:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lfs f0,52(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8022D590:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x8022D590u);   /* psq_st f1, 0(r28), 0, 0 */
label_8022D594:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[2]);   /* stfs f2,32(r1) */
label_8022D598:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[0]);   /* stfs f0,36(r1) */
label_8022D59C:;
    cpu->lr = 0x8022D5A0u;   /* continuation of the call at 8022D59C */
    return 0x800C122Cu;
label_8022D5DC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31] + 516u;   /* addi r3,r31,516 */
label_8022D5E0:;
    cpu->gpr[4] = cpu->gpr[1] + 56u;   /* addi r4,r1,56 */
label_8022D5E4:;
    cpu->lr = 0x8022D5E8u;   /* continuation of the call at 8022D5E4 */
    return 0x8004FF58u;
label_8022D664:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[24] + (u32)(s32)0, false, 0u, false, 0x8022D664u);   /* psq_l f1, 0(r24), 0, 0 */
label_8022D668:;
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[24] + (u32)(s32)8, false, 0u, false, 0x8022D668u);   /* psq_l f2, 8(r24), 0, 0 */
label_8022D66C:;
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[24] + (u32)(s32)16, false, 0u, false, 0x8022D66Cu);   /* psq_l f3, 16(r24), 0, 0 */
label_8022D670:;
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[24] + (u32)(s32)24, false, 0u, false, 0x8022D670u);   /* psq_l f4, 24(r24), 0, 0 */
label_8022D674:;
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[24] + (u32)(s32)32, false, 0u, false, 0x8022D674u);   /* psq_l f5, 32(r24), 0, 0 */
label_8022D678:;
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[24] + (u32)(s32)40, false, 0u, false, 0x8022D678u);   /* psq_l f6, 40(r24), 0, 0 */
label_8022D67C:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)0, false, 0u, false, 0x8022D67Cu);   /* psq_st f1, 0(r29), 0, 0 */
label_8022D680:;
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[29] + (u32)(s32)8, false, 0u, false, 0x8022D680u);   /* psq_st f2, 8(r29), 0, 0 */
label_8022D684:;
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[29] + (u32)(s32)16, false, 0u, false, 0x8022D684u);   /* psq_st f3, 16(r29), 0, 0 */
label_8022D688:;
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[29] + (u32)(s32)24, false, 0u, false, 0x8022D688u);   /* psq_st f4, 24(r29), 0, 0 */
label_8022D68C:;
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[29] + (u32)(s32)32, false, 0u, false, 0x8022D68Cu);   /* psq_st f5, 32(r29), 0, 0 */
label_8022D690:;
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[29] + (u32)(s32)40, false, 0u, false, 0x8022D690u);   /* psq_st f6, 40(r29), 0, 0 */
label_8022D694:;
    goto label_8022D6E0;   /* b 0x8022D6E0 */
label_8022D6E0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read16(cpu, cpu->gpr[22] + (u32)(s32)24);   /* lhz r0,24(r22) */
label_8022D6E4:;
    cpu->gpr[0] = cpu->gpr[0] | 0x00004000u;   /* ori r0, r0, 0x4000 */
label_8022D6E8:;
    mem_write16(cpu, cpu->gpr[22] + (u32)(s32)24, (u16)cpu->gpr[0]);   /* sth r0,24(r22) */
label_8022D6EC:;
    cpu->gpr[18] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)196);   /* lwz r18,196(r22) */
label_8022D6F0:;
    goto label_8022D720;   /* b 0x8022D720 */
label_8022D6F4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[18] + (u32)(s32)400);   /* lwz r0,400(r18) */
label_8022D6F8:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm r0,r0,0,30,30 */
label_8022D6FC:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_8022D700:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8022D71C;   /* 4, 2, 0x8022D71C */
label_8022D704:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[22];   /* or r3, r22, r22 */
label_8022D708:;
    cpu->gpr[4] = cpu->gpr[18];   /* or r4, r18, r18 */
label_8022D70C:;
    cpu->gpr[7] = cpu->gpr[21];   /* or r7, r21, r21 */
label_8022D710:;
    cpu->gpr[5] = cpu->gpr[1] + 216u;   /* addi r5,r1,216 */
label_8022D714:;
    cpu->gpr[6] = cpu->gpr[1] + 168u;   /* addi r6,r1,168 */
label_8022D718:;
    cpu->lr = 0x8022D71Cu;   /* the chunk's bl */
    goto label_8022DD1C;   /* INLINED: the callee cannot return, so its code is in this region */
label_8022D71C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[18] = mem_read32(cpu, cpu->gpr[18] + (u32)(s32)4);   /* lwz r18,4(r18) */
label_8022D720:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[18]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r18, 0 */
label_8022D724:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8022D6F4u;   /* loop yield: hand the head back */
        goto label_8022D6F4;
    }   /* 4, 2, 0x8022D6F4 */
label_8022D728:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[22] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)4);   /* lwz r22,4(r22) */
label_8022D72C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[22]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r22, 0 */
label_8022D730:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8022D534u;   /* loop yield: hand the head back */
        goto label_8022D534;
    }   /* 4, 2, 0x8022D534 */
label_8022D734:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8022D738:;
    mem_write32(cpu, cpu->gpr[19] + (u32)(s32)116, cpu->gpr[0]);   /* stw r0,116(r19) */
label_8022D73C:;
    cpu->gpr[11] = cpu->gpr[1] + 320u;   /* addi r11,r1,320 */
label_8022D740:;
    cpu->lr = 0x8022D744u;   /* continuation of the call at 8022D740 */
    return 0x80695ED4u;
label_8022DD1C:;
    cpu->downcount -= 59u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-3920; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -3920(r1) */
label_8022DD20:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8022DD24:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)3924, cpu->gpr[0]);   /* stw r0,3924(r1) */
label_8022DD28:;
    cpu->gpr[0] = 3912u;   /* li r0,3912 */
label_8022DD2C:;
    cpu->gpr[11] = cpu->gpr[1] + 3632u;   /* addi r11,r1,3632 */
label_8022DD30:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3904, cpu->fpr[31]);   /* stfd f31,3904(r1) */
label_8022DD34:;
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD34u);   /* psq_stx f31, r1, r0, 0, 0 */
label_8022DD38:;
    cpu->gpr[0] = 3896u;   /* li r0,3896 */
label_8022DD3C:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3888, cpu->fpr[30]);   /* stfd f30,3888(r1) */
label_8022DD40:;
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD40u);   /* psq_stx f30, r1, r0, 0, 0 */
label_8022DD44:;
    cpu->gpr[0] = 3880u;   /* li r0,3880 */
label_8022DD48:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3872, cpu->fpr[29]);   /* stfd f29,3872(r1) */
label_8022DD4C:;
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD4Cu);   /* psq_stx f29, r1, r0, 0, 0 */
label_8022DD50:;
    cpu->gpr[0] = 3864u;   /* li r0,3864 */
label_8022DD54:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3856, cpu->fpr[28]);   /* stfd f28,3856(r1) */
label_8022DD58:;
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD58u);   /* psq_stx f28, r1, r0, 0, 0 */
label_8022DD5C:;
    cpu->gpr[0] = 3848u;   /* li r0,3848 */
label_8022DD60:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3840, cpu->fpr[27]);   /* stfd f27,3840(r1) */
label_8022DD64:;
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD64u);   /* psq_stx f27, r1, r0, 0, 0 */
label_8022DD68:;
    cpu->gpr[0] = 3832u;   /* li r0,3832 */
label_8022DD6C:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3824, cpu->fpr[26]);   /* stfd f26,3824(r1) */
label_8022DD70:;
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD70u);   /* psq_stx f26, r1, r0, 0, 0 */
label_8022DD74:;
    cpu->gpr[0] = 3816u;   /* li r0,3816 */
label_8022DD78:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3808, cpu->fpr[25]);   /* stfd f25,3808(r1) */
label_8022DD7C:;
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD7Cu);   /* psq_stx f25, r1, r0, 0, 0 */
label_8022DD80:;
    cpu->gpr[0] = 3800u;   /* li r0,3800 */
label_8022DD84:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3792, cpu->fpr[24]);   /* stfd f24,3792(r1) */
label_8022DD88:;
    ppc_psq_store_inline(cpu, 24u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD88u);   /* psq_stx f24, r1, r0, 0, 0 */
label_8022DD8C:;
    cpu->gpr[0] = 3784u;   /* li r0,3784 */
label_8022DD90:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3776, cpu->fpr[23]);   /* stfd f23,3776(r1) */
label_8022DD94:;
    ppc_psq_store_inline(cpu, 23u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD94u);   /* psq_stx f23, r1, r0, 0, 0 */
label_8022DD98:;
    cpu->gpr[0] = 3768u;   /* li r0,3768 */
label_8022DD9C:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3760, cpu->fpr[22]);   /* stfd f22,3760(r1) */
label_8022DDA0:;
    ppc_psq_store_inline(cpu, 22u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DDA0u);   /* psq_stx f22, r1, r0, 0, 0 */
label_8022DDA4:;
    cpu->gpr[0] = 3752u;   /* li r0,3752 */
label_8022DDA8:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3744, cpu->fpr[21]);   /* stfd f21,3744(r1) */
label_8022DDAC:;
    ppc_psq_store_inline(cpu, 21u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DDACu);   /* psq_stx f21, r1, r0, 0, 0 */
label_8022DDB0:;
    cpu->gpr[0] = 3736u;   /* li r0,3736 */
label_8022DDB4:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3728, cpu->fpr[20]);   /* stfd f20,3728(r1) */
label_8022DDB8:;
    ppc_psq_store_inline(cpu, 20u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DDB8u);   /* psq_stx f20, r1, r0, 0, 0 */
label_8022DDBC:;
    cpu->gpr[0] = 3720u;   /* li r0,3720 */
label_8022DDC0:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3712, cpu->fpr[19]);   /* stfd f19,3712(r1) */
label_8022DDC4:;
    ppc_psq_store_inline(cpu, 19u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DDC4u);   /* psq_stx f19, r1, r0, 0, 0 */
label_8022DDC8:;
    cpu->gpr[0] = 3704u;   /* li r0,3704 */
label_8022DDCC:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3696, cpu->fpr[18]);   /* stfd f18,3696(r1) */
label_8022DDD0:;
    ppc_psq_store_inline(cpu, 18u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DDD0u);   /* psq_stx f18, r1, r0, 0, 0 */
label_8022DDD4:;
    cpu->gpr[0] = 3688u;   /* li r0,3688 */
label_8022DDD8:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3680, cpu->fpr[17]);   /* stfd f17,3680(r1) */
label_8022DDDC:;
    ppc_psq_store_inline(cpu, 17u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DDDCu);   /* psq_stx f17, r1, r0, 0, 0 */
label_8022DDE0:;
    cpu->gpr[0] = 3672u;   /* li r0,3672 */
label_8022DDE4:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3664, cpu->fpr[16]);   /* stfd f16,3664(r1) */
label_8022DDE8:;
    ppc_psq_store_inline(cpu, 16u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DDE8u);   /* psq_stx f16, r1, r0, 0, 0 */
label_8022DDEC:;
    cpu->gpr[0] = 3656u;   /* li r0,3656 */
label_8022DDF0:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3648, cpu->fpr[15]);   /* stfd f15,3648(r1) */
label_8022DDF4:;
    ppc_psq_store_inline(cpu, 15u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DDF4u);   /* psq_stx f15, r1, r0, 0, 0 */
label_8022DDF8:;
    cpu->gpr[0] = 3640u;   /* li r0,3640 */
label_8022DDFC:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3632, cpu->fpr[14]);   /* stfd f14,3632(r1) */
label_8022DE00:;
    ppc_psq_store_inline(cpu, 14u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DE00u);   /* psq_stx f14, r1, r0, 0, 0 */
label_8022DE04:;
    cpu->lr = 0x8022DE08u;   /* continuation of the call at 8022DE04 */
    return 0x80695E78u;
}

u32 tls_native_fn_8022D6CC(CPUState* cpu) {
    goto label_8022D6CC;   /* the region is a graph: enter at the row's pc */
label_8022D534:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)196);   /* lwz r0,196(r22) */
label_8022D538:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8022D53C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022D728;   /* 12, 2, 0x8022D728 */
label_8022D540:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[22];   /* or r3, r22, r22 */
label_8022D544:;
    cpu->gpr[4] = cpu->gpr[20];   /* or r4, r20, r20 */
label_8022D548:;
    cpu->lr = 0x8022D54Cu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8022D328u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8022D328u, &tls_cyc);   /* in-block call 0x8022D328 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED: hand it over */ }
    if (tls_native_call_continuation(cpu, 0x8022D54Cu))
        return 0x8022D54Cu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8022D54C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8022D550:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022D728;   /* 12, 2, 0x8022D728 */
label_8022D554:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[22] + (u32)(s32)156, false, 0u, false, 0x8022D554u);   /* psq_l f1, 156(r22), 0, 0 */
label_8022D558:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)164);   /* lfs f2,164(r22) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8022D55C:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)64, (f32)cpu->fpr[2]);   /* stfs f2,64(r1) */
label_8022D560:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_8022D564:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)0, false, 0u, false, 0x8022D564u);   /* psq_st f1, 0(r26), 0, 0 */
label_8022D568:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)204);   /* lfs f0,204(r22) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8022D56C:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)68, (f32)cpu->fpr[0]);   /* stfs f0,68(r1) */
label_8022D570:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)760);   /* lwz r0,760(r3) */
label_8022D574:;
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)764);   /* lwz r21,764(r3) */
label_8022D578:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_8022D57C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8022D5DC;   /* 4, 2, 0x8022D5DC */
label_8022D580:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[27] + (u32)(s32)0, false, 0u, false, 0x8022D580u);   /* psq_l f1, 0(r27), 0, 0 */
label_8022D584:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_8022D588:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfs f2,48(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8022D58C:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lfs f0,52(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8022D590:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x8022D590u);   /* psq_st f1, 0(r28), 0, 0 */
label_8022D594:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[2]);   /* stfs f2,32(r1) */
label_8022D598:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[0]);   /* stfs f0,36(r1) */
label_8022D59C:;
    cpu->lr = 0x8022D5A0u;   /* continuation of the call at 8022D59C */
    return 0x800C122Cu;
label_8022D5DC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31] + 516u;   /* addi r3,r31,516 */
label_8022D5E0:;
    cpu->gpr[4] = cpu->gpr[1] + 56u;   /* addi r4,r1,56 */
label_8022D5E4:;
    cpu->lr = 0x8022D5E8u;   /* continuation of the call at 8022D5E4 */
    return 0x8004FF58u;
label_8022D6CC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8022D6D0:;
    cpu->gpr[21] = cpu->gpr[3];   /* or r21, r3, r3 */
label_8022D6D4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8022D6E0;   /* 4, 2, 0x8022D6E0 */
label_8022D6D8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_8022D6DC:;
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)764);   /* lwz r21,764(r3) */
label_8022D6E0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read16(cpu, cpu->gpr[22] + (u32)(s32)24);   /* lhz r0,24(r22) */
label_8022D6E4:;
    cpu->gpr[0] = cpu->gpr[0] | 0x00004000u;   /* ori r0, r0, 0x4000 */
label_8022D6E8:;
    mem_write16(cpu, cpu->gpr[22] + (u32)(s32)24, (u16)cpu->gpr[0]);   /* sth r0,24(r22) */
label_8022D6EC:;
    cpu->gpr[18] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)196);   /* lwz r18,196(r22) */
label_8022D6F0:;
    goto label_8022D720;   /* b 0x8022D720 */
label_8022D6F4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[18] + (u32)(s32)400);   /* lwz r0,400(r18) */
label_8022D6F8:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm r0,r0,0,30,30 */
label_8022D6FC:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_8022D700:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8022D71C;   /* 4, 2, 0x8022D71C */
label_8022D704:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[22];   /* or r3, r22, r22 */
label_8022D708:;
    cpu->gpr[4] = cpu->gpr[18];   /* or r4, r18, r18 */
label_8022D70C:;
    cpu->gpr[7] = cpu->gpr[21];   /* or r7, r21, r21 */
label_8022D710:;
    cpu->gpr[5] = cpu->gpr[1] + 216u;   /* addi r5,r1,216 */
label_8022D714:;
    cpu->gpr[6] = cpu->gpr[1] + 168u;   /* addi r6,r1,168 */
label_8022D718:;
    cpu->lr = 0x8022D71Cu;   /* the chunk's bl */
    goto label_8022DD1C;   /* INLINED: the callee cannot return, so its code is in this region */
label_8022D71C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[18] = mem_read32(cpu, cpu->gpr[18] + (u32)(s32)4);   /* lwz r18,4(r18) */
label_8022D720:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[18]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r18, 0 */
label_8022D724:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8022D6F4u;   /* loop yield: hand the head back */
        goto label_8022D6F4;
    }   /* 4, 2, 0x8022D6F4 */
label_8022D728:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[22] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)4);   /* lwz r22,4(r22) */
label_8022D72C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[22]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r22, 0 */
label_8022D730:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8022D534u;   /* loop yield: hand the head back */
        goto label_8022D534;
    }   /* 4, 2, 0x8022D534 */
label_8022D734:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8022D738:;
    mem_write32(cpu, cpu->gpr[19] + (u32)(s32)116, cpu->gpr[0]);   /* stw r0,116(r19) */
label_8022D73C:;
    cpu->gpr[11] = cpu->gpr[1] + 320u;   /* addi r11,r1,320 */
label_8022D740:;
    cpu->lr = 0x8022D744u;   /* continuation of the call at 8022D740 */
    return 0x80695ED4u;
label_8022DD1C:;
    cpu->downcount -= 59u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-3920; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -3920(r1) */
label_8022DD20:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8022DD24:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)3924, cpu->gpr[0]);   /* stw r0,3924(r1) */
label_8022DD28:;
    cpu->gpr[0] = 3912u;   /* li r0,3912 */
label_8022DD2C:;
    cpu->gpr[11] = cpu->gpr[1] + 3632u;   /* addi r11,r1,3632 */
label_8022DD30:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3904, cpu->fpr[31]);   /* stfd f31,3904(r1) */
label_8022DD34:;
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD34u);   /* psq_stx f31, r1, r0, 0, 0 */
label_8022DD38:;
    cpu->gpr[0] = 3896u;   /* li r0,3896 */
label_8022DD3C:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3888, cpu->fpr[30]);   /* stfd f30,3888(r1) */
label_8022DD40:;
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD40u);   /* psq_stx f30, r1, r0, 0, 0 */
label_8022DD44:;
    cpu->gpr[0] = 3880u;   /* li r0,3880 */
label_8022DD48:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3872, cpu->fpr[29]);   /* stfd f29,3872(r1) */
label_8022DD4C:;
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD4Cu);   /* psq_stx f29, r1, r0, 0, 0 */
label_8022DD50:;
    cpu->gpr[0] = 3864u;   /* li r0,3864 */
label_8022DD54:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3856, cpu->fpr[28]);   /* stfd f28,3856(r1) */
label_8022DD58:;
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD58u);   /* psq_stx f28, r1, r0, 0, 0 */
label_8022DD5C:;
    cpu->gpr[0] = 3848u;   /* li r0,3848 */
label_8022DD60:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3840, cpu->fpr[27]);   /* stfd f27,3840(r1) */
label_8022DD64:;
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD64u);   /* psq_stx f27, r1, r0, 0, 0 */
label_8022DD68:;
    cpu->gpr[0] = 3832u;   /* li r0,3832 */
label_8022DD6C:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3824, cpu->fpr[26]);   /* stfd f26,3824(r1) */
label_8022DD70:;
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD70u);   /* psq_stx f26, r1, r0, 0, 0 */
label_8022DD74:;
    cpu->gpr[0] = 3816u;   /* li r0,3816 */
label_8022DD78:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3808, cpu->fpr[25]);   /* stfd f25,3808(r1) */
label_8022DD7C:;
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD7Cu);   /* psq_stx f25, r1, r0, 0, 0 */
label_8022DD80:;
    cpu->gpr[0] = 3800u;   /* li r0,3800 */
label_8022DD84:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3792, cpu->fpr[24]);   /* stfd f24,3792(r1) */
label_8022DD88:;
    ppc_psq_store_inline(cpu, 24u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD88u);   /* psq_stx f24, r1, r0, 0, 0 */
label_8022DD8C:;
    cpu->gpr[0] = 3784u;   /* li r0,3784 */
label_8022DD90:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3776, cpu->fpr[23]);   /* stfd f23,3776(r1) */
label_8022DD94:;
    ppc_psq_store_inline(cpu, 23u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD94u);   /* psq_stx f23, r1, r0, 0, 0 */
label_8022DD98:;
    cpu->gpr[0] = 3768u;   /* li r0,3768 */
label_8022DD9C:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3760, cpu->fpr[22]);   /* stfd f22,3760(r1) */
label_8022DDA0:;
    ppc_psq_store_inline(cpu, 22u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DDA0u);   /* psq_stx f22, r1, r0, 0, 0 */
label_8022DDA4:;
    cpu->gpr[0] = 3752u;   /* li r0,3752 */
label_8022DDA8:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3744, cpu->fpr[21]);   /* stfd f21,3744(r1) */
label_8022DDAC:;
    ppc_psq_store_inline(cpu, 21u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DDACu);   /* psq_stx f21, r1, r0, 0, 0 */
label_8022DDB0:;
    cpu->gpr[0] = 3736u;   /* li r0,3736 */
label_8022DDB4:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3728, cpu->fpr[20]);   /* stfd f20,3728(r1) */
label_8022DDB8:;
    ppc_psq_store_inline(cpu, 20u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DDB8u);   /* psq_stx f20, r1, r0, 0, 0 */
label_8022DDBC:;
    cpu->gpr[0] = 3720u;   /* li r0,3720 */
label_8022DDC0:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3712, cpu->fpr[19]);   /* stfd f19,3712(r1) */
label_8022DDC4:;
    ppc_psq_store_inline(cpu, 19u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DDC4u);   /* psq_stx f19, r1, r0, 0, 0 */
label_8022DDC8:;
    cpu->gpr[0] = 3704u;   /* li r0,3704 */
label_8022DDCC:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3696, cpu->fpr[18]);   /* stfd f18,3696(r1) */
label_8022DDD0:;
    ppc_psq_store_inline(cpu, 18u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DDD0u);   /* psq_stx f18, r1, r0, 0, 0 */
label_8022DDD4:;
    cpu->gpr[0] = 3688u;   /* li r0,3688 */
label_8022DDD8:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3680, cpu->fpr[17]);   /* stfd f17,3680(r1) */
label_8022DDDC:;
    ppc_psq_store_inline(cpu, 17u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DDDCu);   /* psq_stx f17, r1, r0, 0, 0 */
label_8022DDE0:;
    cpu->gpr[0] = 3672u;   /* li r0,3672 */
label_8022DDE4:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3664, cpu->fpr[16]);   /* stfd f16,3664(r1) */
label_8022DDE8:;
    ppc_psq_store_inline(cpu, 16u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DDE8u);   /* psq_stx f16, r1, r0, 0, 0 */
label_8022DDEC:;
    cpu->gpr[0] = 3656u;   /* li r0,3656 */
label_8022DDF0:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3648, cpu->fpr[15]);   /* stfd f15,3648(r1) */
label_8022DDF4:;
    ppc_psq_store_inline(cpu, 15u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DDF4u);   /* psq_stx f15, r1, r0, 0, 0 */
label_8022DDF8:;
    cpu->gpr[0] = 3640u;   /* li r0,3640 */
label_8022DDFC:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3632, cpu->fpr[14]);   /* stfd f14,3632(r1) */
label_8022DE00:;
    ppc_psq_store_inline(cpu, 14u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DE00u);   /* psq_stx f14, r1, r0, 0, 0 */
label_8022DE04:;
    cpu->lr = 0x8022DE08u;   /* continuation of the call at 8022DE04 */
    return 0x80695E78u;
}

u32 tls_native_fn_8022D744(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)324);   /* lwz r0,324(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 320u;   /* addi r1,r1,320 */
    return cpu->lr;   /* blr */
}
