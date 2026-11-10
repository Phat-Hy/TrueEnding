/* Port of atn_Anim_evalNodeTransform (0x800A0610, game_gauge.c) - 15 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800A0610  tls_native_fn_800A0610  pc  none  0x80695EAC	0x800A063C   # piece 0
// PORT-ROW: 0x800A063C  tls_native_fn_800A063C  pc  none   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x800A0678  tls_native_fn_800A0678  pc  none  0x8047202C	0x800A0698   # piece 2
// PORT-ROW: 0x800A0698  tls_native_fn_800A0698  pc  none  0x8047202C	0x800A06BC   # piece 3
// PORT-ROW: 0x800A06BC  tls_native_fn_800A06BC  pc  none   # piece 4 (returns cpu->lr)
// PORT-ROW: 0x800A06F0  tls_native_fn_800A06F0  pc  none  0x8047202C	0x800A0718   # piece 5
// PORT-ROW: 0x800A0718  tls_native_fn_800A0718  pc  none  0x8047202C	0x800A0740   # piece 6
// PORT-ROW: 0x800A0740  tls_native_fn_800A0740  pc  none  0x8072D210	0x800A076C   # piece 7
// PORT-ROW: 0x800A076C  tls_native_fn_800A076C  pc  none  0x8072D210	0x800A0788   # piece 8
// PORT-ROW: 0x800A0788  tls_native_fn_800A0788  pc  none  0x8072D210	0x800A07A4   # piece 9
// PORT-ROW: 0x800A07A4  tls_native_fn_800A07A4  pc  none   # piece 10 (returns cpu->lr)
// PORT-ROW: 0x800A0848  tls_native_fn_800A0848  pc  none  0x8047202C	0x800A0870   # piece 11
// PORT-ROW: 0x800A0870  tls_native_fn_800A0870  pc  none  0x8047202C	0x800A0890   # piece 12
// PORT-ROW: 0x800A0890  tls_native_fn_800A0890  pc  none  0x80695EF8	0x800A08C4   # piece 13
// PORT-ROW: 0x800A08C4  tls_native_fn_800A08C4  pc  none  ret:148   # piece 14 (returns the caller's lr from r1+148 - 4 columns?)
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

u32 tls_native_fn_800A0610(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-144; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -144(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)148, cpu->gpr[0]);   /* stw r0,148(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 96u;   /* addi r11,r1,96 */
    ppc_fp_available_inline(cpu, 0x800A0620);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)128, cpu->fpr[31]);   /* stfd f31,128(r1) */
    ppc_fp_available_inline(cpu, 0x800A0624);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x800A0624u);   /* psq_st f31, 136(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A0628);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)112, cpu->fpr[30]);   /* stfd f30,112(r1) */
    ppc_fp_available_inline(cpu, 0x800A062C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)120, false, 0u, false, 0x800A062Cu);   /* psq_st f30, 120(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A0630);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->fpr[29]);   /* stfd f29,96(r1) */
    ppc_fp_available_inline(cpu, 0x800A0634);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x800A0634u);   /* psq_st f29, 104(r1), 0, 0 */
    cpu->lr = 0x800A063Cu;
    return 0x80695EACu;
}

u32 tls_native_fn_800A063C(CPUState* cpu) {
    goto label_800A063C;   /* the region is a graph: enter at the row's pc */
label_800A063C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)24);   /* lwz r0,24(r5) */
label_800A0640:;
    ppc_fp_available_inline(cpu, 0x800A0640);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = cpu->fpr[1];   /* fmr f31, f1 */
label_800A0644:;
    cpu->gpr[27] = cpu->gpr[4];   /* or r27, r4, r4 */
label_800A0648:;
    cpu->gpr[28] = cpu->gpr[5];   /* or r28, r5, r5 */
label_800A064C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000004u;   /* rlwinm. r0,r0,0,29,29 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A0650:;
    cpu->gpr[29] = cpu->gpr[6];   /* or r29, r6, r6 */
label_800A0654:;
    cpu->gpr[31] = 0u;   /* li r31,0 */
label_800A0658:;
    cpu->gpr[30] = 0u;   /* li r30,0 */
label_800A065C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A06C0;   /* 12, 2, 0x800A06C0 */
label_800A0660:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[31] * 12);   /* mulli r0, r31, 12 */
label_800A0664:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)28);   /* lwz r3,28(r5) */
label_800A0668:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_800A066C:;
    cpu->gpr[31] = 1u;   /* li r31,1 */
label_800A0670:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
label_800A0674:;
    cpu->lr = 0x800A0678u;   /* continuation of the call at 800A0674 */
    return 0x8047202Cu;
label_800A06C0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lwz r0,24(r28) */
label_800A06C4:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm. r0,r0,0,30,30 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A06C8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A0818;   /* 12, 2, 0x800A0818 */
label_800A06CC:;
    cpu->gpr[3] = (u32)((s32)cpu->gpr[31] * 12);   /* mulli r3, r31, 12 */
label_800A06D0:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[30], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r30, 1, 0, 30 */
label_800A06D4:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)28);   /* lwz r5,28(r28) */
label_800A06D8:;
    ppc_fp_available_inline(cpu, 0x800A06D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[31];   /* fmr f1, f31 */
label_800A06DC:;
    cpu->gpr[4] = cpu->gpr[29] + cpu->gpr[0];   /* add r4, r29, r0 */
label_800A06E0:;
    cpu->gpr[3] = cpu->gpr[5] + cpu->gpr[3];   /* add r3, r5, r3 */
label_800A06E4:;
    cpu->gpr[31] = cpu->gpr[31] + 1u;   /* addi r31,r31,1 */
label_800A06E8:;
    cpu->gpr[30] = cpu->gpr[30] + 1u;   /* addi r30,r30,1 */
label_800A06EC:;
    cpu->lr = 0x800A06F0u;   /* continuation of the call at 800A06EC */
    return 0x8047202Cu;
label_800A0818:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lwz r0,24(r28) */
label_800A081C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000001u;   /* rlwinm. r0,r0,0,31,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A0820:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A0894;   /* 12, 2, 0x800A0894 */
label_800A0824:;
    cpu->gpr[3] = (u32)((s32)cpu->gpr[31] * 12);   /* mulli r3, r31, 12 */
label_800A0828:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[30], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r30, 1, 0, 30 */
label_800A082C:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)28);   /* lwz r5,28(r28) */
label_800A0830:;
    ppc_fp_available_inline(cpu, 0x800A0830);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[31];   /* fmr f1, f31 */
label_800A0834:;
    cpu->gpr[4] = cpu->gpr[29] + cpu->gpr[0];   /* add r4, r29, r0 */
label_800A0838:;
    cpu->gpr[3] = cpu->gpr[5] + cpu->gpr[3];   /* add r3, r5, r3 */
label_800A083C:;
    cpu->gpr[31] = cpu->gpr[31] + 1u;   /* addi r31,r31,1 */
label_800A0840:;
    cpu->gpr[30] = cpu->gpr[30] + 1u;   /* addi r30,r30,1 */
label_800A0844:;
    cpu->lr = 0x800A0848u;   /* continuation of the call at 800A0844 */
    return 0x8047202Cu;
label_800A0894:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)0);   /* lwz r3,0(r27) */
label_800A0898:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lwz r0,24(r28) */
label_800A089C:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800A08A0:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r27) */
label_800A08A4:;
    ppc_fp_available_inline(cpu, 0x800A08A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x800A08A4u);   /* psq_l f31, 136(r1), 0, 0 */
label_800A08A8:;
    ppc_fp_available_inline(cpu, 0x800A08A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lfd f31,128(r1) */
label_800A08AC:;
    ppc_fp_available_inline(cpu, 0x800A08AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)120, false, 0u, false, 0x800A08ACu);   /* psq_l f30, 120(r1), 0, 0 */
label_800A08B0:;
    ppc_fp_available_inline(cpu, 0x800A08B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfd f30,112(r1) */
label_800A08B4:;
    ppc_fp_available_inline(cpu, 0x800A08B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x800A08B4u);   /* psq_l f29, 104(r1), 0, 0 */
label_800A08B8:;
    ppc_fp_available_inline(cpu, 0x800A08B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfd f29,96(r1) */
label_800A08BC:;
    cpu->gpr[11] = cpu->gpr[1] + 96u;   /* addi r11,r1,96 */
label_800A08C0:;
    cpu->lr = 0x800A08C4u;   /* continuation of the call at 800A08C0 */
    return 0x80695EF8u;
}

u32 tls_native_fn_800A0678(CPUState* cpu) {
    cpu->gpr[0] = (u32)((s32)cpu->gpr[31] * 12);   /* mulli r0, r31, 12 */
    ppc_fp_available_inline(cpu, 0x800A067C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[27] + (u32)(s32)32, (f32)cpu->fpr[1]);   /* stfs f1,32(r27) */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)28);   /* lwz r3,28(r28) */
    ppc_fp_available_inline(cpu, 0x800A0684);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[31];   /* fmr f1, f31 */
    cpu->gpr[4] = cpu->gpr[29] + 2u;   /* addi r4,r29,2 */
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
    cpu->gpr[31] = 2u;   /* li r31,2 */
    cpu->lr = 0x800A0698u;
    return 0x8047202Cu;
}

u32 tls_native_fn_800A0698(CPUState* cpu) {
    cpu->gpr[0] = (u32)((s32)cpu->gpr[31] * 12);   /* mulli r0, r31, 12 */
    ppc_fp_available_inline(cpu, 0x800A069C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[27] + (u32)(s32)36, (f32)cpu->fpr[1]);   /* stfs f1,36(r27) */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)28);   /* lwz r3,28(r28) */
    ppc_fp_available_inline(cpu, 0x800A06A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[31];   /* fmr f1, f31 */
    cpu->gpr[4] = cpu->gpr[29] + 4u;   /* addi r4,r29,4 */
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
    cpu->gpr[31] = 3u;   /* li r31,3 */
    cpu->gpr[30] = 3u;   /* li r30,3 */
    cpu->lr = 0x800A06BCu;
    return 0x8047202Cu;
}

u32 tls_native_fn_800A06BC(CPUState* cpu) {
    goto label_800A06BC;   /* the region is a graph: enter at the row's pc */
label_800A06BC:;
    ppc_fp_available_inline(cpu, 0x800A06BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[27] + (u32)(s32)40, (f32)cpu->fpr[1]);   /* stfs f1,40(r27) */
label_800A06C0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lwz r0,24(r28) */
label_800A06C4:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm. r0,r0,0,30,30 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A06C8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A0818;   /* 12, 2, 0x800A0818 */
label_800A06CC:;
    cpu->gpr[3] = (u32)((s32)cpu->gpr[31] * 12);   /* mulli r3, r31, 12 */
label_800A06D0:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[30], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r30, 1, 0, 30 */
label_800A06D4:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)28);   /* lwz r5,28(r28) */
label_800A06D8:;
    ppc_fp_available_inline(cpu, 0x800A06D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[31];   /* fmr f1, f31 */
label_800A06DC:;
    cpu->gpr[4] = cpu->gpr[29] + cpu->gpr[0];   /* add r4, r29, r0 */
label_800A06E0:;
    cpu->gpr[3] = cpu->gpr[5] + cpu->gpr[3];   /* add r3, r5, r3 */
label_800A06E4:;
    cpu->gpr[31] = cpu->gpr[31] + 1u;   /* addi r31,r31,1 */
label_800A06E8:;
    cpu->gpr[30] = cpu->gpr[30] + 1u;   /* addi r30,r30,1 */
label_800A06EC:;
    cpu->lr = 0x800A06F0u;   /* continuation of the call at 800A06EC */
    return 0x8047202Cu;
label_800A0818:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lwz r0,24(r28) */
label_800A081C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000001u;   /* rlwinm. r0,r0,0,31,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A0820:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A0894;   /* 12, 2, 0x800A0894 */
label_800A0824:;
    cpu->gpr[3] = (u32)((s32)cpu->gpr[31] * 12);   /* mulli r3, r31, 12 */
label_800A0828:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[30], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r30, 1, 0, 30 */
label_800A082C:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)28);   /* lwz r5,28(r28) */
label_800A0830:;
    ppc_fp_available_inline(cpu, 0x800A0830);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[31];   /* fmr f1, f31 */
label_800A0834:;
    cpu->gpr[4] = cpu->gpr[29] + cpu->gpr[0];   /* add r4, r29, r0 */
label_800A0838:;
    cpu->gpr[3] = cpu->gpr[5] + cpu->gpr[3];   /* add r3, r5, r3 */
label_800A083C:;
    cpu->gpr[31] = cpu->gpr[31] + 1u;   /* addi r31,r31,1 */
label_800A0840:;
    cpu->gpr[30] = cpu->gpr[30] + 1u;   /* addi r30,r30,1 */
label_800A0844:;
    cpu->lr = 0x800A0848u;   /* continuation of the call at 800A0844 */
    return 0x8047202Cu;
label_800A0894:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)0);   /* lwz r3,0(r27) */
label_800A0898:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lwz r0,24(r28) */
label_800A089C:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800A08A0:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r27) */
label_800A08A4:;
    ppc_fp_available_inline(cpu, 0x800A08A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x800A08A4u);   /* psq_l f31, 136(r1), 0, 0 */
label_800A08A8:;
    ppc_fp_available_inline(cpu, 0x800A08A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lfd f31,128(r1) */
label_800A08AC:;
    ppc_fp_available_inline(cpu, 0x800A08AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)120, false, 0u, false, 0x800A08ACu);   /* psq_l f30, 120(r1), 0, 0 */
label_800A08B0:;
    ppc_fp_available_inline(cpu, 0x800A08B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfd f30,112(r1) */
label_800A08B4:;
    ppc_fp_available_inline(cpu, 0x800A08B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x800A08B4u);   /* psq_l f29, 104(r1), 0, 0 */
label_800A08B8:;
    ppc_fp_available_inline(cpu, 0x800A08B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfd f29,96(r1) */
label_800A08BC:;
    cpu->gpr[11] = cpu->gpr[1] + 96u;   /* addi r11,r1,96 */
label_800A08C0:;
    cpu->lr = 0x800A08C4u;   /* continuation of the call at 800A08C0 */
    return 0x80695EF8u;
}

u32 tls_native_fn_800A06F0(CPUState* cpu) {
    cpu->gpr[3] = (u32)((s32)cpu->gpr[31] * 12);   /* mulli r3, r31, 12 */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[30], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r30, 1, 0, 30 */
    ppc_fp_available_inline(cpu, 0x800A06F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[1]);   /* stfs f1,48(r1) */
    ppc_fp_available_inline(cpu, 0x800A06FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[31];   /* fmr f1, f31 */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)28);   /* lwz r5,28(r28) */
    cpu->gpr[4] = cpu->gpr[29] + cpu->gpr[0];   /* add r4, r29, r0 */
    cpu->gpr[3] = cpu->gpr[5] + cpu->gpr[3];   /* add r3, r5, r3 */
    cpu->gpr[31] = cpu->gpr[31] + 1u;   /* addi r31,r31,1 */
    cpu->gpr[30] = cpu->gpr[30] + 1u;   /* addi r30,r30,1 */
    cpu->lr = 0x800A0718u;
    return 0x8047202Cu;
}

u32 tls_native_fn_800A0718(CPUState* cpu) {
    cpu->gpr[3] = (u32)((s32)cpu->gpr[31] * 12);   /* mulli r3, r31, 12 */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[30], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r30, 1, 0, 30 */
    ppc_fp_available_inline(cpu, 0x800A0720);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[1]);   /* stfs f1,52(r1) */
    ppc_fp_available_inline(cpu, 0x800A0724);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[31];   /* fmr f1, f31 */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)28);   /* lwz r5,28(r28) */
    cpu->gpr[4] = cpu->gpr[29] + cpu->gpr[0];   /* add r4, r29, r0 */
    cpu->gpr[3] = cpu->gpr[5] + cpu->gpr[3];   /* add r3, r5, r3 */
    cpu->gpr[31] = cpu->gpr[31] + 1u;   /* addi r31,r31,1 */
    cpu->gpr[30] = cpu->gpr[30] + 1u;   /* addi r30,r30,1 */
    cpu->lr = 0x800A0740u;
    return 0x8047202Cu;
}

u32 tls_native_fn_800A0740(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x800A0740);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfs f4,48(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x800A0744);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 30u, 1u);   /* frsp f30, f1 */
    ppc_fp_available_inline(cpu, 0x800A0748);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30988);   /* lfs f3,-30988(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 20u;   /* addi r3,r1,20 */
    ppc_fp_available_inline(cpu, 0x800A0750);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30992);   /* lfs f0,-30992(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 8u;   /* addi r4,r1,8 */
    ppc_fp_available_inline(cpu, 0x800A0758);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 4u, 3u);   /* fmuls f3, f4, f3 */
    ppc_fp_available_inline(cpu, 0x800A075C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)56, (f32)cpu->fpr[1]);   /* stfs f1,56(r1) */
    ppc_fp_available_inline(cpu, 0x800A0760);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lfs f29,52(r1) */
    cpu->ps1[29] = cpu->fpr[29];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x800A0764);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 0u, 3u);   /* fmuls f1, f0, f3 */
    cpu->lr = 0x800A076Cu;
    return 0x8072D210u;
}

u32 tls_native_fn_800A076C(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x800A076C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30988);   /* lfs f3,-30988(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 24u;   /* addi r3,r1,24 */
    ppc_fp_available_inline(cpu, 0x800A0774);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30992);   /* lfs f0,-30992(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 12u;   /* addi r4,r1,12 */
    ppc_fp_available_inline(cpu, 0x800A077C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 29u, 3u);   /* fmuls f3, f29, f3 */
    ppc_fp_available_inline(cpu, 0x800A0780);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 0u, 3u);   /* fmuls f1, f0, f3 */
    cpu->lr = 0x800A0788u;
    return 0x8072D210u;
}

u32 tls_native_fn_800A0788(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x800A0788);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30988);   /* lfs f3,-30988(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 28u;   /* addi r3,r1,28 */
    ppc_fp_available_inline(cpu, 0x800A0790);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30992);   /* lfs f0,-30992(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 16u;   /* addi r4,r1,16 */
    ppc_fp_available_inline(cpu, 0x800A0798);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 30u, 3u);   /* fmuls f3, f30, f3 */
    ppc_fp_available_inline(cpu, 0x800A079C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 0u, 3u);   /* fmuls f1, f0, f3 */
    cpu->lr = 0x800A07A4u;
    return 0x8072D210u;
}

u32 tls_native_fn_800A07A4(CPUState* cpu) {
    goto label_800A07A4;   /* the region is a graph: enter at the row's pc */
label_800A07A4:;
    ppc_fp_available_inline(cpu, 0x800A07A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lfs f11,12(r1) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
label_800A07A8:;
    cpu->gpr[3] = cpu->gpr[1] + 32u;   /* addi r3,r1,32 */
label_800A07AC:;
    ppc_fp_available_inline(cpu, 0x800A07AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lfs f8,20(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
label_800A07B0:;
    ppc_fp_available_inline(cpu, 0x800A07B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lfs f5,24(r1) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_800A07B4:;
    ppc_fp_available_inline(cpu, 0x800A07B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lfs f7,8(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_800A07B8:;
    ppc_fp_available_inline(cpu, 0x800A07B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 8u, 11u);   /* fmuls f3, f8, f11 */
label_800A07BC:;
    ppc_fp_available_inline(cpu, 0x800A07BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lfs f9,28(r1) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
label_800A07C0:;
    ppc_fp_available_inline(cpu, 0x800A07C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 8u, 5u);   /* fmuls f0, f8, f5 */
label_800A07C4:;
    ppc_fp_available_inline(cpu, 0x800A07C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 4u, 7u, 5u);   /* fmuls f4, f7, f5 */
label_800A07C8:;
    ppc_fp_available_inline(cpu, 0x800A07C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lfs f10,16(r1) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
label_800A07CC:;
    ppc_fp_available_inline(cpu, 0x800A07CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 9u, 3u);   /* fmuls f3, f9, f3 */
label_800A07D0:;
    ppc_fp_available_inline(cpu, 0x800A07D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 5u, 5u, 9u);   /* fmuls f5, f5, f9 */
label_800A07D4:;
    ppc_fp_available_inline(cpu, 0x800A07D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 12u, 11u, 10u);   /* fmuls f12, f11, f10 */
label_800A07D8:;
    ppc_fp_available_inline(cpu, 0x800A07D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[10], cpu->fpr[4], cpu->fpr[3], true, false, false, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fmadds f3, f10, f4, f3 */
label_800A07DC:;
    ppc_fp_available_inline(cpu, 0x800A07DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 6u, 8u, 5u);   /* fmuls f6, f8, f5 */
label_800A07E0:;
    ppc_fp_available_inline(cpu, 0x800A07E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 5u, 7u, 5u);   /* fmuls f5, f7, f5 */
label_800A07E4:;
    ppc_fp_available_inline(cpu, 0x800A07E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[3]);   /* stfs f3,36(r1) */
label_800A07E8:;
    ppc_fp_available_inline(cpu, 0x800A07E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 7u, 11u);   /* fmuls f3, f7, f11 */
label_800A07EC:;
    ppc_fp_available_inline(cpu, 0x800A07EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 10u, 0u);   /* fmuls f0, f10, f0 */
label_800A07F0:;
    ppc_fp_available_inline(cpu, 0x800A07F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[7], cpu->fpr[12], cpu->fpr[6], true, false, false, &r)) cpu->fpr[6] = cpu->ps1[6] = r; }   /* fmadds f6, f7, f12, f6 */
label_800A07F4:;
    ppc_fp_available_inline(cpu, 0x800A07F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[8], cpu->fpr[12], cpu->fpr[5], true, true, false, &r)) cpu->fpr[4] = cpu->ps1[4] = r; }   /* fmsubs f4, f8, f12, f5 */
label_800A07F8:;
    ppc_fp_available_inline(cpu, 0x800A07F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[9], cpu->fpr[3], cpu->fpr[0], true, true, false, &r)) cpu->fpr[0] = cpu->ps1[0] = r; }   /* fmsubs f0, f9, f3, f0 */
label_800A07FC:;
    ppc_fp_available_inline(cpu, 0x800A07FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[6]);   /* stfs f6,44(r1) */
label_800A0800:;
    ppc_fp_available_inline(cpu, 0x800A0800);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[4]);   /* stfs f4,32(r1) */
label_800A0804:;
    ppc_fp_available_inline(cpu, 0x800A0804);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[0]);   /* stfs f0,40(r1) */
label_800A0808:;
    ppc_fp_available_inline(cpu, 0x800A0808);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800A0808u);   /* psq_l f1, 0(r3), 0, 0 */
label_800A080C:;
    ppc_fp_available_inline(cpu, 0x800A080C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x800A080Cu);   /* psq_l f2, 8(r3), 0, 0 */
label_800A0810:;
    ppc_fp_available_inline(cpu, 0x800A0810);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[27] + (u32)(s32)16, false, 0u, false, 0x800A0810u);   /* psq_st f1, 16(r27), 0, 0 */
label_800A0814:;
    ppc_fp_available_inline(cpu, 0x800A0814);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[27] + (u32)(s32)24, false, 0u, false, 0x800A0814u);   /* psq_st f2, 24(r27), 0, 0 */
label_800A0818:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lwz r0,24(r28) */
label_800A081C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000001u;   /* rlwinm. r0,r0,0,31,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A0820:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A0894;   /* 12, 2, 0x800A0894 */
label_800A0824:;
    cpu->gpr[3] = (u32)((s32)cpu->gpr[31] * 12);   /* mulli r3, r31, 12 */
label_800A0828:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[30], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r30, 1, 0, 30 */
label_800A082C:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)28);   /* lwz r5,28(r28) */
label_800A0830:;
    ppc_fp_available_inline(cpu, 0x800A0830);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[31];   /* fmr f1, f31 */
label_800A0834:;
    cpu->gpr[4] = cpu->gpr[29] + cpu->gpr[0];   /* add r4, r29, r0 */
label_800A0838:;
    cpu->gpr[3] = cpu->gpr[5] + cpu->gpr[3];   /* add r3, r5, r3 */
label_800A083C:;
    cpu->gpr[31] = cpu->gpr[31] + 1u;   /* addi r31,r31,1 */
label_800A0840:;
    cpu->gpr[30] = cpu->gpr[30] + 1u;   /* addi r30,r30,1 */
label_800A0844:;
    cpu->lr = 0x800A0848u;   /* continuation of the call at 800A0844 */
    return 0x8047202Cu;
label_800A0894:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)0);   /* lwz r3,0(r27) */
label_800A0898:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lwz r0,24(r28) */
label_800A089C:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800A08A0:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r27) */
label_800A08A4:;
    ppc_fp_available_inline(cpu, 0x800A08A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x800A08A4u);   /* psq_l f31, 136(r1), 0, 0 */
label_800A08A8:;
    ppc_fp_available_inline(cpu, 0x800A08A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lfd f31,128(r1) */
label_800A08AC:;
    ppc_fp_available_inline(cpu, 0x800A08AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)120, false, 0u, false, 0x800A08ACu);   /* psq_l f30, 120(r1), 0, 0 */
label_800A08B0:;
    ppc_fp_available_inline(cpu, 0x800A08B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfd f30,112(r1) */
label_800A08B4:;
    ppc_fp_available_inline(cpu, 0x800A08B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x800A08B4u);   /* psq_l f29, 104(r1), 0, 0 */
label_800A08B8:;
    ppc_fp_available_inline(cpu, 0x800A08B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfd f29,96(r1) */
label_800A08BC:;
    cpu->gpr[11] = cpu->gpr[1] + 96u;   /* addi r11,r1,96 */
label_800A08C0:;
    cpu->lr = 0x800A08C4u;   /* continuation of the call at 800A08C0 */
    return 0x80695EF8u;
}

u32 tls_native_fn_800A0848(CPUState* cpu) {
    cpu->gpr[3] = (u32)((s32)cpu->gpr[31] * 12);   /* mulli r3, r31, 12 */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[30], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r30, 1, 0, 30 */
    ppc_fp_available_inline(cpu, 0x800A0850);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[27] + (u32)(s32)4, (f32)cpu->fpr[1]);   /* stfs f1,4(r27) */
    ppc_fp_available_inline(cpu, 0x800A0854);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[31];   /* fmr f1, f31 */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)28);   /* lwz r5,28(r28) */
    cpu->gpr[4] = cpu->gpr[29] + cpu->gpr[0];   /* add r4, r29, r0 */
    cpu->gpr[3] = cpu->gpr[5] + cpu->gpr[3];   /* add r3, r5, r3 */
    cpu->gpr[31] = cpu->gpr[31] + 1u;   /* addi r31,r31,1 */
    cpu->gpr[30] = cpu->gpr[30] + 1u;   /* addi r30,r30,1 */
    cpu->lr = 0x800A0870u;
    return 0x8047202Cu;
}

u32 tls_native_fn_800A0870(CPUState* cpu) {
    cpu->gpr[3] = (u32)((s32)cpu->gpr[31] * 12);   /* mulli r3, r31, 12 */
    ppc_fp_available_inline(cpu, 0x800A0874);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[27] + (u32)(s32)8, (f32)cpu->fpr[1]);   /* stfs f1,8(r27) */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)28);   /* lwz r4,28(r28) */
    ppc_fp_available_inline(cpu, 0x800A087C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[31];   /* fmr f1, f31 */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[30], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r30, 1, 0, 30 */
    cpu->gpr[3] = cpu->gpr[4] + cpu->gpr[3];   /* add r3, r4, r3 */
    cpu->gpr[4] = cpu->gpr[29] + cpu->gpr[0];   /* add r4, r29, r0 */
    cpu->lr = 0x800A0890u;
    return 0x8047202Cu;
}

u32 tls_native_fn_800A0890(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x800A0890);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[27] + (u32)(s32)12, (f32)cpu->fpr[1]);   /* stfs f1,12(r27) */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)0);   /* lwz r3,0(r27) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lwz r0,24(r28) */
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r27) */
    ppc_fp_available_inline(cpu, 0x800A08A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x800A08A4u);   /* psq_l f31, 136(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A08A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lfd f31,128(r1) */
    ppc_fp_available_inline(cpu, 0x800A08AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)120, false, 0u, false, 0x800A08ACu);   /* psq_l f30, 120(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A08B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfd f30,112(r1) */
    ppc_fp_available_inline(cpu, 0x800A08B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x800A08B4u);   /* psq_l f29, 104(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A08B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfd f29,96(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 96u;   /* addi r11,r1,96 */
    cpu->lr = 0x800A08C4u;
    return 0x80695EF8u;
}

u32 tls_native_fn_800A08C4(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)148);   /* lwz r0,148(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 144u;   /* addi r1,r1,144 */
    return cpu->lr;   /* blr */
}
