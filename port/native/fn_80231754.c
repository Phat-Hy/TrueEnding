/* Port of fn_80231754 (0x80231754, game_?.c) - 5 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80231754  tls_native_fn_80231754  pc  none  0x80695E9C	0x80231778   # piece 0
// PORT-ROW: 0x80231778  tls_native_fn_80231778  pc  none  yield:0x802317AC   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x80231800  tls_native_fn_80231800  pc  none  0x805F93C0	0x8023182C   # piece 2
// PORT-ROW: 0x8023182C  tls_native_fn_8023182C  pc  none  yield:0x80231508,yield:0x802317AC,selfdc   # piece 3 (returns cpu->lr)
// PORT-ROW: 0x8023192C  tls_native_fn_8023192C  pc  none  ret:132   # piece 4 (returns the caller's lr from r1+132 - 4 columns?)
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
static f64 tls_ps_from_bits(u32 bits) { u64 x = bits; u64 exp = (x >> 23) & 0xFFu; u64 frac = x & 0x007FFFFFu; u64 result; if (exp > 0 && exp < 255) {  u64 y = !(exp >> 7); u64 z = (y << 61) | (y << 60) | (y << 59);  result = ((x & 0xC0000000u) << 32) | z | ((x & 0x3FFFFFFFu) << 29); } else if (exp == 0 && frac != 0) {  exp = 1023 - 126;  do { frac <<= 1; exp -= 1; } while ((frac & 0x00800000u) == 0);  result = ((x & 0x80000000u) << 32) | (exp << 52) | ((frac & 0x007FFFFFu) << 29); } else {  u64 y = exp >> 7; u64 z = (y << 61) | (y << 60) | (y << 59);  result = ((x & 0xC0000000u) << 32) | z | ((x & 0x3FFFFFFFu) << 29); } f64 value; memcpy(&value, &result, sizeof(value)); return value; }
static u32 tls_ps_to_bits(f64 value) { u64 bits; memcpy(&bits, &value, sizeof(bits)); u32 exp = (u32)((bits >> 52) & 0x7FFu); if (exp > 896 || (bits & 0x7FFFFFFFFFFFFFFFull) == 0)  return (u32)(((bits >> 32) & 0xC0000000u) | ((bits >> 29) & 0x3FFFFFFFu)); if (exp >= 874) {  u32 result = (u32)(0x80000000u | ((bits & 0x000FFFFFFFFFFFFFull) >> 21));  result >>= 905 - exp; result |= (u32)((bits >> 32) & 0x80000000u); return result; } return (u32)(((bits >> 32) & 0xC0000000u) | ((bits >> 29) & 0x3FFFFFFFu)); }

u32 tls_native_fn_80231754(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-128; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -128(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)132, cpu->gpr[0]);   /* stw r0,132(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 96u;   /* addi r11,r1,96 */
    ppc_fp_available_inline(cpu, 0x80231764);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)112, cpu->fpr[31]);   /* stfd f31,112(r1) */
    ppc_fp_available_inline(cpu, 0x80231768);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)120, false, 0u, false, 0x80231768u);   /* psq_st f31, 120(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8023176C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->fpr[30]);   /* stfd f30,96(r1) */
    ppc_fp_available_inline(cpu, 0x80231770);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x80231770u);   /* psq_st f30, 104(r1), 0, 0 */
    cpu->lr = 0x80231778u;
    return 0x80695E9Cu;
}

u32 tls_native_fn_80231778(CPUState* cpu) {
    goto label_80231778;   /* the region is a graph: enter at the row's pc */
label_80231778:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 0x80740000u;   /* lis r6,-32652 */
label_8023177C:;
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)192);   /* lwz r26,192(r3) */
label_80231780:;
    ppc_fp_available_inline(cpu, 0x80231780);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f31,-21712(r2) */
    cpu->ps1[31] = cpu->fpr[31];   /* lfs writes the paired-single half too */
label_80231784:;
    cpu->gpr[23] = cpu->gpr[3];   /* or r23, r3, r3 */
label_80231788:;
    ppc_fp_available_inline(cpu, 0x80231788);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[6] + (u32)(s32)12152);   /* lfd f30,12152(r6) */
label_8023178C:;
    cpu->gpr[24] = cpu->gpr[4];   /* or r24, r4, r4 */
label_80231790:;
    cpu->gpr[25] = cpu->gpr[5];   /* or r25, r5, r5 */
label_80231794:;
    cpu->gpr[29] = cpu->gpr[1] + 32u;   /* addi r29,r1,32 */
label_80231798:;
    cpu->gpr[28] = cpu->gpr[1] + 20u;   /* addi r28,r1,20 */
label_8023179C:;
    cpu->gpr[27] = cpu->gpr[1] + 8u;   /* addi r27,r1,8 */
label_802317A0:;
    cpu->gpr[31] = 0x807D0000u;   /* lis r31,-32643 */
label_802317A4:;
    cpu->gpr[30] = 0x43300000u;   /* lis r30,17200 */
label_802317A8:;
    goto label_8023190C;   /* b 0x8023190C */
label_802317AC:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802317AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[24] + (u32)(s32)128, false, 0u, false, 0x802317ACu);   /* psq_l f1, 128(r24), 0, 0 */
label_802317B0:;
    ppc_fp_available_inline(cpu, 0x802317B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)136);   /* lfs f2,136(r24) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_802317B4:;
    ppc_fp_available_inline(cpu, 0x802317B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[2]);   /* stfs f2,40(r1) */
label_802317B8:;
    ppc_fp_available_inline(cpu, 0x802317B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)0, false, 0u, false, 0x802317B8u);   /* psq_st f1, 0(r29), 0, 0 */
label_802317BC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)568);   /* lwz r0,568(r26) */
label_802317C0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_802317C4:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_802317E8;   /* 12, 0, 0x802317E8 */
label_802317C8:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[0] ^ 0x80000000u;   /* xoris r0, r0, 0x8000 */
label_802317CC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
label_802317D0:;
    ppc_fp_available_inline(cpu, 0x802317D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)24);   /* lfs f3,24(r24) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802317D4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->gpr[30]);   /* stw r30,48(r1) */
label_802317D8:;
    ppc_fp_available_inline(cpu, 0x802317D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfd f0,48(r1) */
label_802317DC:;
    ppc_fp_available_inline(cpu, 0x802317DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 0u, 30u);   /* fsubs f0, f0, f30 */
label_802317E0:;
    ppc_fp_available_inline(cpu, 0x802317E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_802317E4:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80231894;   /* 4, 0, 0x80231894 */
label_802317E8:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)76);   /* lwz r7,76(r26) */
label_802317EC:;
    cpu->gpr[3] = cpu->gpr[31] + 4294935232u;   /* addi r3,r31,-32064 */
label_802317F0:;
    cpu->gpr[5] = cpu->gpr[24] + 56u;   /* addi r5,r24,56 */
label_802317F4:;
    cpu->gpr[6] = cpu->gpr[24] + 116u;   /* addi r6,r24,116 */
label_802317F8:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_802317FC:;
    cpu->lr = 0x80231800u;   /* continuation of the call at 802317FC */
    return 0x8022C9C8u;
label_80231894:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)400);   /* lwz r3,400(r24) */
label_80231898:;
    cpu->gpr[0] = cpu->gpr[3] & 0x00000004u;   /* rlwinm r0,r3,0,29,29 */
label_8023189C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_802318A0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231908;   /* 12, 2, 0x80231908 */
label_802318A4:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] | 0x00000008u;   /* ori r0, r3, 0x0008 */
label_802318A8:;
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)400, cpu->gpr[0]);   /* stw r0,400(r24) */
label_802318AC:;
    cpu->gpr[3] = cpu->gpr[23];   /* or r3, r23, r23 */
label_802318B0:;
    cpu->gpr[4] = cpu->gpr[26];   /* or r4, r26, r26 */
label_802318B4:;
    ppc_fp_available_inline(cpu, 0x802318B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)24);   /* lfs f0,24(r24) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802318B8:;
    cpu->gpr[5] = cpu->gpr[24];   /* or r5, r24, r24 */
label_802318BC:;
    cpu->gpr[7] = cpu->gpr[25];   /* or r7, r25, r25 */
label_802318C0:;
    cpu->gpr[6] = cpu->gpr[1] + 32u;   /* addi r6,r1,32 */
label_802318C4:;
    ppc_fp_available_inline(cpu, 0x802318C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[31], cpu->fpr[0], false);   /* fcmpu cr0, f31, f0 */
label_802318C8:;
    cpu->gpr[8] = cpu->cr;   /* mfcr r8 */
label_802318CC:;
    cpu->gpr[8] = tls_rotl32(cpu->gpr[8], 3) & 0x00000001u;   /* rlwinm r8, r8, 3, 31, 31 */
label_802318D0:;
    cpu->lr = 0x802318D4u;   /* the chunk's bl */
    goto label_8023193C;   /* INLINED: the callee cannot return, so its code is in this region */
label_80231908:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[24] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)4);   /* lwz r24,4(r24) */
label_8023190C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r24, 0 */
label_80231910:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x802317ACu;   /* loop yield: hand the head back */
        goto label_802317AC;
    }   /* 4, 2, 0x802317AC */
label_80231914:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 96u;   /* addi r11,r1,96 */
label_80231918:;
    ppc_fp_available_inline(cpu, 0x80231918);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)120, false, 0u, false, 0x80231918u);   /* psq_l f31, 120(r1), 0, 0 */
label_8023191C:;
    ppc_fp_available_inline(cpu, 0x8023191C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfd f31,112(r1) */
label_80231920:;
    ppc_fp_available_inline(cpu, 0x80231920);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x80231920u);   /* psq_l f30, 104(r1), 0, 0 */
label_80231924:;
    ppc_fp_available_inline(cpu, 0x80231924);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfd f30,96(r1) */
label_80231928:;
    cpu->lr = 0x8023192Cu;   /* continuation of the call at 80231928 */
    return 0x80695EE8u;
label_8023193C:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-256; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -256(r1) */
label_80231940:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80231944:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)260, cpu->gpr[0]);   /* stw r0,260(r1) */
label_80231948:;
    cpu->gpr[11] = cpu->gpr[1] + 208u;   /* addi r11,r1,208 */
label_8023194C:;
    ppc_fp_available_inline(cpu, 0x8023194C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)240, cpu->fpr[31]);   /* stfd f31,240(r1) */
label_80231950:;
    ppc_fp_available_inline(cpu, 0x80231950);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)248, false, 0u, false, 0x80231950u);   /* psq_st f31, 248(r1), 0, 0 */
label_80231954:;
    ppc_fp_available_inline(cpu, 0x80231954);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)224, cpu->fpr[30]);   /* stfd f30,224(r1) */
label_80231958:;
    ppc_fp_available_inline(cpu, 0x80231958);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)232, false, 0u, false, 0x80231958u);   /* psq_st f30, 232(r1), 0, 0 */
label_8023195C:;
    ppc_fp_available_inline(cpu, 0x8023195C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)208, cpu->fpr[29]);   /* stfd f29,208(r1) */
label_80231960:;
    ppc_fp_available_inline(cpu, 0x80231960);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)216, false, 0u, false, 0x80231960u);   /* psq_st f29, 216(r1), 0, 0 */
label_80231964:;
    cpu->lr = 0x80231968u;   /* continuation of the call at 80231964 */
    return 0x80695E9Cu;
}

u32 tls_native_fn_80231800(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x80231800);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[24] + (u32)(s32)68, (f32)cpu->fpr[31]);   /* stfs f31,68(r24) */
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
    cpu->gpr[3] = cpu->gpr[24] + 56u;   /* addi r3,r24,56 */
    ppc_fp_available_inline(cpu, 0x80231810);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[24] + (u32)(s32)84, (f32)cpu->fpr[31]);   /* stfs f31,84(r24) */
    ppc_fp_available_inline(cpu, 0x80231814);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[24] + (u32)(s32)100, (f32)cpu->fpr[31]);   /* stfs f31,100(r24) */
    ppc_fp_available_inline(cpu, 0x80231818);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[24] + (u32)(s32)104, false, 0u, false, 0x80231818u);   /* psq_l f1, 104(r24), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8023181C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)112);   /* lfs f2,112(r24) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x80231820);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[2]);   /* stfs f2,28(r1) */
    ppc_fp_available_inline(cpu, 0x80231824);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x80231824u);   /* psq_st f1, 0(r28), 0, 0 */
    cpu->lr = 0x8023182Cu;
    return 0x805F93C0u;
}

u32 tls_native_fn_8023182C(CPUState* cpu) {
    goto label_8023182C;   /* the region is a graph: enter at the row's pc */
label_802317AC:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802317AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[24] + (u32)(s32)128, false, 0u, false, 0x802317ACu);   /* psq_l f1, 128(r24), 0, 0 */
label_802317B0:;
    ppc_fp_available_inline(cpu, 0x802317B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)136);   /* lfs f2,136(r24) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_802317B4:;
    ppc_fp_available_inline(cpu, 0x802317B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[2]);   /* stfs f2,40(r1) */
label_802317B8:;
    ppc_fp_available_inline(cpu, 0x802317B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)0, false, 0u, false, 0x802317B8u);   /* psq_st f1, 0(r29), 0, 0 */
label_802317BC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)568);   /* lwz r0,568(r26) */
label_802317C0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_802317C4:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_802317E8;   /* 12, 0, 0x802317E8 */
label_802317C8:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[0] ^ 0x80000000u;   /* xoris r0, r0, 0x8000 */
label_802317CC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
label_802317D0:;
    ppc_fp_available_inline(cpu, 0x802317D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)24);   /* lfs f3,24(r24) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802317D4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->gpr[30]);   /* stw r30,48(r1) */
label_802317D8:;
    ppc_fp_available_inline(cpu, 0x802317D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfd f0,48(r1) */
label_802317DC:;
    ppc_fp_available_inline(cpu, 0x802317DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 0u, 30u);   /* fsubs f0, f0, f30 */
label_802317E0:;
    ppc_fp_available_inline(cpu, 0x802317E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_802317E4:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80231894;   /* 4, 0, 0x80231894 */
label_802317E8:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)76);   /* lwz r7,76(r26) */
label_802317EC:;
    cpu->gpr[3] = cpu->gpr[31] + 4294935232u;   /* addi r3,r31,-32064 */
label_802317F0:;
    cpu->gpr[5] = cpu->gpr[24] + 56u;   /* addi r5,r24,56 */
label_802317F4:;
    cpu->gpr[6] = cpu->gpr[24] + 116u;   /* addi r6,r24,116 */
label_802317F8:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_802317FC:;
    cpu->lr = 0x80231800u;   /* continuation of the call at 802317FC */
    return 0x8022C9C8u;
label_8023182C:;
    cpu->downcount -= 26u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023182C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)116);   /* lfs f3,116(r24) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231830:;
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
label_80231834:;
    ppc_fp_available_inline(cpu, 0x80231834);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lfs f0,20(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231838:;
    ppc_fp_available_inline(cpu, 0x80231838);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 6u, 3u, 0u);   /* fadds f6, f3, f0 */
label_8023183C:;
    ppc_fp_available_inline(cpu, 0x8023183C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[24] + (u32)(s32)116, (f32)cpu->fpr[6]);   /* stfs f6,116(r24) */
label_80231840:;
    ppc_fp_available_inline(cpu, 0x80231840);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)120);   /* lfs f3,120(r24) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231844:;
    ppc_fp_available_inline(cpu, 0x80231844);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lfs f0,24(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231848:;
    ppc_fp_available_inline(cpu, 0x80231848);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 5u, 3u, 0u);   /* fadds f5, f3, f0 */
label_8023184C:;
    ppc_fp_available_inline(cpu, 0x8023184C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[24] + (u32)(s32)120, (f32)cpu->fpr[5]);   /* stfs f5,120(r24) */
label_80231850:;
    ppc_fp_available_inline(cpu, 0x80231850);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)124);   /* lfs f3,124(r24) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231854:;
    ppc_fp_available_inline(cpu, 0x80231854);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lfs f0,28(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231858:;
    ppc_fp_available_inline(cpu, 0x80231858);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 4u, 3u, 0u);   /* fadds f4, f3, f0 */
label_8023185C:;
    ppc_fp_available_inline(cpu, 0x8023185C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[24] + (u32)(s32)124, (f32)cpu->fpr[4]);   /* stfs f4,124(r24) */
label_80231860:;
    ppc_fp_available_inline(cpu, 0x80231860);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)144);   /* lfs f3,144(r24) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231864:;
    ppc_fp_available_inline(cpu, 0x80231864);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)140);   /* lfs f0,140(r24) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231868:;
    ppc_fp_available_inline(cpu, 0x80231868);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 5u, 5u, 3u);   /* fadds f5, f5, f3 */
label_8023186C:;
    ppc_fp_available_inline(cpu, 0x8023186C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)148);   /* lfs f3,148(r24) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231870:;
    ppc_fp_available_inline(cpu, 0x80231870);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 6u, 0u);   /* fadds f0, f6, f0 */
label_80231874:;
    ppc_fp_available_inline(cpu, 0x80231874);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 2u, 4u, 3u);   /* fadds f2, f4, f3 */
label_80231878:;
    ppc_fp_available_inline(cpu, 0x80231878);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)12, (f32)cpu->fpr[5]);   /* stfs f5,12(r1) */
label_8023187C:;
    ppc_fp_available_inline(cpu, 0x8023187C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)8, (f32)cpu->fpr[0]);   /* stfs f0,8(r1) */
label_80231880:;
    ppc_fp_available_inline(cpu, 0x80231880);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[27] + (u32)(s32)0, false, 0u, false, 0x80231880u);   /* psq_l f1, 0(r27), 0, 0 */
label_80231884:;
    ppc_fp_available_inline(cpu, 0x80231884);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[24] + (u32)(s32)128, false, 0u, false, 0x80231884u);   /* psq_st f1, 128(r24), 0, 0 */
label_80231888:;
    ppc_fp_available_inline(cpu, 0x80231888);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[2]);   /* stfs f2,16(r1) */
label_8023188C:;
    ppc_fp_available_inline(cpu, 0x8023188C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[24] + (u32)(s32)136, (f32)cpu->fpr[2]);   /* stfs f2,136(r24) */
label_80231890:;
    cpu->lr = 0x80231894u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x80231508u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x80231508u, &tls_cyc);   /* in-block call 0x80231508 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80231894u))
        return 0x80231894u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80231894:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)400);   /* lwz r3,400(r24) */
label_80231898:;
    cpu->gpr[0] = cpu->gpr[3] & 0x00000004u;   /* rlwinm r0,r3,0,29,29 */
label_8023189C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_802318A0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231908;   /* 12, 2, 0x80231908 */
label_802318A4:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] | 0x00000008u;   /* ori r0, r3, 0x0008 */
label_802318A8:;
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)400, cpu->gpr[0]);   /* stw r0,400(r24) */
label_802318AC:;
    cpu->gpr[3] = cpu->gpr[23];   /* or r3, r23, r23 */
label_802318B0:;
    cpu->gpr[4] = cpu->gpr[26];   /* or r4, r26, r26 */
label_802318B4:;
    ppc_fp_available_inline(cpu, 0x802318B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)24);   /* lfs f0,24(r24) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802318B8:;
    cpu->gpr[5] = cpu->gpr[24];   /* or r5, r24, r24 */
label_802318BC:;
    cpu->gpr[7] = cpu->gpr[25];   /* or r7, r25, r25 */
label_802318C0:;
    cpu->gpr[6] = cpu->gpr[1] + 32u;   /* addi r6,r1,32 */
label_802318C4:;
    ppc_fp_available_inline(cpu, 0x802318C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[31], cpu->fpr[0], false);   /* fcmpu cr0, f31, f0 */
label_802318C8:;
    cpu->gpr[8] = cpu->cr;   /* mfcr r8 */
label_802318CC:;
    cpu->gpr[8] = tls_rotl32(cpu->gpr[8], 3) & 0x00000001u;   /* rlwinm r8, r8, 3, 31, 31 */
label_802318D0:;
    cpu->lr = 0x802318D4u;   /* the chunk's bl */
    goto label_8023193C;   /* INLINED: the callee cannot return, so its code is in this region */
label_80231908:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[24] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)4);   /* lwz r24,4(r24) */
label_8023190C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r24, 0 */
label_80231910:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x802317ACu;   /* loop yield: hand the head back */
        goto label_802317AC;
    }   /* 4, 2, 0x802317AC */
label_80231914:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 96u;   /* addi r11,r1,96 */
label_80231918:;
    ppc_fp_available_inline(cpu, 0x80231918);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)120, false, 0u, false, 0x80231918u);   /* psq_l f31, 120(r1), 0, 0 */
label_8023191C:;
    ppc_fp_available_inline(cpu, 0x8023191C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfd f31,112(r1) */
label_80231920:;
    ppc_fp_available_inline(cpu, 0x80231920);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x80231920u);   /* psq_l f30, 104(r1), 0, 0 */
label_80231924:;
    ppc_fp_available_inline(cpu, 0x80231924);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfd f30,96(r1) */
label_80231928:;
    cpu->lr = 0x8023192Cu;   /* continuation of the call at 80231928 */
    return 0x80695EE8u;
label_8023193C:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-256; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -256(r1) */
label_80231940:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80231944:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)260, cpu->gpr[0]);   /* stw r0,260(r1) */
label_80231948:;
    cpu->gpr[11] = cpu->gpr[1] + 208u;   /* addi r11,r1,208 */
label_8023194C:;
    ppc_fp_available_inline(cpu, 0x8023194C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)240, cpu->fpr[31]);   /* stfd f31,240(r1) */
label_80231950:;
    ppc_fp_available_inline(cpu, 0x80231950);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)248, false, 0u, false, 0x80231950u);   /* psq_st f31, 248(r1), 0, 0 */
label_80231954:;
    ppc_fp_available_inline(cpu, 0x80231954);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)224, cpu->fpr[30]);   /* stfd f30,224(r1) */
label_80231958:;
    ppc_fp_available_inline(cpu, 0x80231958);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)232, false, 0u, false, 0x80231958u);   /* psq_st f30, 232(r1), 0, 0 */
label_8023195C:;
    ppc_fp_available_inline(cpu, 0x8023195C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)208, cpu->fpr[29]);   /* stfd f29,208(r1) */
label_80231960:;
    ppc_fp_available_inline(cpu, 0x80231960);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)216, false, 0u, false, 0x80231960u);   /* psq_st f29, 216(r1), 0, 0 */
label_80231964:;
    cpu->lr = 0x80231968u;   /* continuation of the call at 80231964 */
    return 0x80695E9Cu;
}

u32 tls_native_fn_8023192C(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lwz r0,132(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 128u;   /* addi r1,r1,128 */
    return cpu->lr;   /* blr */
}
