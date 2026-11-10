/* Port of atn_Lockon_updateTargetText (0x800954DC, game_talk.c) - 8 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800954DC  tls_native_fn_800954DC  pc  none  0x80695EA0	0x80095528   # piece 0
// PORT-ROW: 0x80095528  tls_native_fn_80095528  pc  none  yield:0x80095568   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x800955B0  tls_native_fn_800955B0  pc  none  yield:0x80095568   # piece 2 (returns cpu->lr)
// PORT-ROW: 0x800955FC  tls_native_fn_800955FC  pc  none  yield:0x80095568   # piece 3 (returns cpu->lr)
// PORT-ROW: 0x8009564C  tls_native_fn_8009564C  pc  none  yield:0x80095568   # piece 4 (returns cpu->lr)
// PORT-ROW: 0x8009569C  tls_native_fn_8009569C  pc  none  yield:0x80095568   # piece 5 (returns cpu->lr)
// PORT-ROW: 0x800956E4  tls_native_fn_800956E4  pc  none  yield:0x80095568   # piece 6 (returns cpu->lr)
// PORT-ROW: 0x80095740  tls_native_fn_80095740  pc  none  ret:164   # piece 7 (returns the caller's lr from r1+164 - 4 columns?)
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

u32 tls_native_fn_800954DC(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-160; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -160(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)164, cpu->gpr[0]);   /* stw r0,164(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 48u;   /* addi r11,r1,48 */
    ppc_fp_available_inline(cpu, 0x800954EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)144, cpu->fpr[31]);   /* stfd f31,144(r1) */
    ppc_fp_available_inline(cpu, 0x800954F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)152, false, 0u, false, 0x800954F0u);   /* psq_st f31, 152(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800954F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)128, cpu->fpr[30]);   /* stfd f30,128(r1) */
    ppc_fp_available_inline(cpu, 0x800954F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x800954F8u);   /* psq_st f30, 136(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800954FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)112, cpu->fpr[29]);   /* stfd f29,112(r1) */
    ppc_fp_available_inline(cpu, 0x80095500);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)120, false, 0u, false, 0x80095500u);   /* psq_st f29, 120(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80095504);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->fpr[28]);   /* stfd f28,96(r1) */
    ppc_fp_available_inline(cpu, 0x80095508);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x80095508u);   /* psq_st f28, 104(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009550C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)80, cpu->fpr[27]);   /* stfd f27,80(r1) */
    ppc_fp_available_inline(cpu, 0x80095510);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)88, false, 0u, false, 0x80095510u);   /* psq_st f27, 88(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80095514);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->fpr[26]);   /* stfd f26,64(r1) */
    ppc_fp_available_inline(cpu, 0x80095518);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x80095518u);   /* psq_st f26, 72(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009551C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->fpr[25]);   /* stfd f25,48(r1) */
    ppc_fp_available_inline(cpu, 0x80095520);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)56, false, 0u, false, 0x80095520u);   /* psq_st f25, 56(r1), 0, 0 */
    cpu->lr = 0x80095528u;
    return 0x80695EA0u;
}

u32 tls_native_fn_80095528(CPUState* cpu) {
    goto label_80095528;   /* the region is a graph: enter at the row's pc */
label_80095528:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80095528);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = cpu->fpr[1];   /* fmr f25, f1 */
label_8009552C:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80095530:;
    cpu->gpr[26] = cpu->gpr[3];   /* or r26, r3, r3 */
label_80095534:;
    cpu->gpr[27] = cpu->gpr[4];   /* or r27, r4, r4 */
label_80095538:;
    cpu->gpr[28] = cpu->gpr[5];   /* or r28, r5, r5 */
label_8009553C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80095700;   /* 12, 2, 0x80095700 */
label_80095540:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)260);   /* lwz r30,260(r3) */
label_80095544:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_80095548:;
    ppc_fp_available_inline(cpu, 0x80095548);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31256);   /* lfs f27,-31256(r2) */
    cpu->ps1[27] = cpu->fpr[27];   /* lfs writes the paired-single half too */
label_8009554C:;
    cpu->gpr[31] = 0u;   /* li r31,0 */
label_80095550:;
    ppc_fp_available_inline(cpu, 0x80095550);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31252);   /* lfs f28,-31252(r2) */
    cpu->ps1[28] = cpu->fpr[28];   /* lfs writes the paired-single half too */
label_80095554:;
    cpu->gpr[25] = 0u;   /* li r25,0 */
label_80095558:;
    ppc_fp_available_inline(cpu, 0x80095558);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31248);   /* lfs f29,-31248(r2) */
    cpu->ps1[29] = cpu->fpr[29];   /* lfs writes the paired-single half too */
label_8009555C:;
    ppc_fp_available_inline(cpu, 0x8009555C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31244);   /* lfs f30,-31244(r2) */
    cpu->ps1[30] = cpu->fpr[30];   /* lfs writes the paired-single half too */
label_80095560:;
    ppc_fp_available_inline(cpu, 0x80095560);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31240);   /* lfs f31,-31240(r2) */
    cpu->ps1[31] = cpu->fpr[31];   /* lfs writes the paired-single half too */
label_80095564:;
    goto label_800956F8;   /* b 0x800956F8 */
label_80095568:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)304);   /* lwz r3,304(r26) */
label_8009556C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)264);   /* lwz r4,264(r26) */
label_80095570:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[31]);   /* lwzx r0, r3, r31 */
label_80095574:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[31]);   /* lwzx r3, r4, r31 */
label_80095578:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4294967295u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, -1 */
label_8009557C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800956F0;   /* 4, 1, 0x800956F0 */
label_80095580:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 24);   /* mulli r0, r0, 24 */
label_80095584:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r3,12(r3) */
label_80095588:;
    cpu->gpr[24] = cpu->gpr[3] + cpu->gpr[0];   /* add r24, r3, r0 */
label_8009558C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r0,8(r24) */
label_80095590:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80095594:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800955D0;   /* 4, 2, 0x800955D0 */
label_80095598:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 20u;   /* li r3,20 */
label_8009559C:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_800955A0:;
    cpu->gpr[5] = cpu->gpr[13] + 4294934720u;   /* addi r5,r13,-32576 */
label_800955A4:;
    cpu->gpr[6] = cpu->gpr[13] + 4294934716u;   /* addi r6,r13,-32580 */
label_800955A8:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800955AC:;
    cpu->lr = 0x800955B0u;   /* continuation of the call at 800955AC */
    return 0x80084320u;
label_800955D0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r3,8(r24) */
label_800955D4:;
    ppc_fp_available_inline(cpu, 0x800955D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)0, (f32)cpu->fpr[25]);   /* stfs f25,0(r3) */
label_800955D8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r0,8(r24) */
label_800955DC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800955E0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009561C;   /* 4, 2, 0x8009561C */
label_800955E4:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 20u;   /* li r3,20 */
label_800955E8:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_800955EC:;
    cpu->gpr[5] = cpu->gpr[13] + 4294934720u;   /* addi r5,r13,-32576 */
label_800955F0:;
    cpu->gpr[6] = cpu->gpr[13] + 4294934716u;   /* addi r6,r13,-32580 */
label_800955F4:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800955F8:;
    cpu->lr = 0x800955FCu;   /* continuation of the call at 800955F8 */
    return 0x80084320u;
label_8009561C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r3,8(r24) */
label_80095620:;
    ppc_fp_available_inline(cpu, 0x80095620);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)4, (f32)cpu->fpr[25]);   /* stfs f25,4(r3) */
label_80095624:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r0,8(r24) */
label_80095628:;
    ppc_fp_available_inline(cpu, 0x80095628);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lfs f26,0(r28) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009562C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80095630:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009566C;   /* 4, 2, 0x8009566C */
label_80095634:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 20u;   /* li r3,20 */
label_80095638:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_8009563C:;
    cpu->gpr[5] = cpu->gpr[13] + 4294934720u;   /* addi r5,r13,-32576 */
label_80095640:;
    cpu->gpr[6] = cpu->gpr[13] + 4294934716u;   /* addi r6,r13,-32580 */
label_80095644:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80095648:;
    cpu->lr = 0x8009564Cu;   /* continuation of the call at 80095648 */
    return 0x80084320u;
label_8009566C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r3,8(r24) */
label_80095670:;
    ppc_fp_available_inline(cpu, 0x80095670);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)12, (f32)cpu->fpr[26]);   /* stfs f26,12(r3) */
label_80095674:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r0,8(r24) */
label_80095678:;
    ppc_fp_available_inline(cpu, 0x80095678);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)4);   /* lfs f26,4(r28) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009567C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80095680:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800956BC;   /* 4, 2, 0x800956BC */
label_80095684:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 20u;   /* li r3,20 */
label_80095688:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_8009568C:;
    cpu->gpr[5] = cpu->gpr[13] + 4294934720u;   /* addi r5,r13,-32576 */
label_80095690:;
    cpu->gpr[6] = cpu->gpr[13] + 4294934716u;   /* addi r6,r13,-32580 */
label_80095694:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80095698:;
    cpu->lr = 0x8009569Cu;   /* continuation of the call at 80095698 */
    return 0x80084320u;
label_800956BC:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r3,8(r24) */
label_800956C0:;
    ppc_fp_available_inline(cpu, 0x800956C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)16, (f32)cpu->fpr[26]);   /* stfs f26,16(r3) */
label_800956C4:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[24] + (u32)(s32)17);   /* lbz r0,17(r24) */
label_800956C8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800956CC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800956EC;   /* 12, 2, 0x800956EC */
label_800956D0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)4);   /* lwz r3,4(r24) */
label_800956D4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800956D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800956EC;   /* 12, 2, 0x800956EC */
label_800956DC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_800956E0:;
    cpu->lr = 0x800956E4u;   /* continuation of the call at 800956E0 */
    return 0x800D5808u;
label_800956EC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)4, cpu->gpr[27]);   /* stw r27,4(r24) */
label_800956F0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] + 4u;   /* addi r31,r31,4 */
label_800956F4:;
    cpu->gpr[29] = cpu->gpr[29] + 1u;   /* addi r29,r29,1 */
label_800956F8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[29]); u32 val_b = (u32)(cpu->gpr[30]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r29, r30 */
label_800956FC:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80095568u;   /* loop yield: hand the head back */
        goto label_80095568;
    }   /* 12, 0, 0x80095568 */
label_80095700:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 48u;   /* addi r11,r1,48 */
label_80095704:;
    ppc_fp_available_inline(cpu, 0x80095704);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)152, false, 0u, false, 0x80095704u);   /* psq_l f31, 152(r1), 0, 0 */
label_80095708:;
    ppc_fp_available_inline(cpu, 0x80095708);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lfd f31,144(r1) */
label_8009570C:;
    ppc_fp_available_inline(cpu, 0x8009570C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x8009570Cu);   /* psq_l f30, 136(r1), 0, 0 */
label_80095710:;
    ppc_fp_available_inline(cpu, 0x80095710);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lfd f30,128(r1) */
label_80095714:;
    ppc_fp_available_inline(cpu, 0x80095714);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)120, false, 0u, false, 0x80095714u);   /* psq_l f29, 120(r1), 0, 0 */
label_80095718:;
    ppc_fp_available_inline(cpu, 0x80095718);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfd f29,112(r1) */
label_8009571C:;
    ppc_fp_available_inline(cpu, 0x8009571C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x8009571Cu);   /* psq_l f28, 104(r1), 0, 0 */
label_80095720:;
    ppc_fp_available_inline(cpu, 0x80095720);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfd f28,96(r1) */
label_80095724:;
    ppc_fp_available_inline(cpu, 0x80095724);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)88, false, 0u, false, 0x80095724u);   /* psq_l f27, 88(r1), 0, 0 */
label_80095728:;
    ppc_fp_available_inline(cpu, 0x80095728);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)80);   /* lfd f27,80(r1) */
label_8009572C:;
    ppc_fp_available_inline(cpu, 0x8009572C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x8009572Cu);   /* psq_l f26, 72(r1), 0, 0 */
label_80095730:;
    ppc_fp_available_inline(cpu, 0x80095730);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lfd f26,64(r1) */
label_80095734:;
    ppc_fp_available_inline(cpu, 0x80095734);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)56, false, 0u, false, 0x80095734u);   /* psq_l f25, 56(r1), 0, 0 */
label_80095738:;
    ppc_fp_available_inline(cpu, 0x80095738);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfd f25,48(r1) */
label_8009573C:;
    cpu->lr = 0x80095740u;   /* continuation of the call at 8009573C */
    return 0x80695EECu;
}

u32 tls_native_fn_800955B0(CPUState* cpu) {
    goto label_800955B0;   /* the region is a graph: enter at the row's pc */
label_80095568:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)304);   /* lwz r3,304(r26) */
label_8009556C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)264);   /* lwz r4,264(r26) */
label_80095570:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[31]);   /* lwzx r0, r3, r31 */
label_80095574:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[31]);   /* lwzx r3, r4, r31 */
label_80095578:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4294967295u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, -1 */
label_8009557C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800956F0;   /* 4, 1, 0x800956F0 */
label_80095580:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 24);   /* mulli r0, r0, 24 */
label_80095584:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r3,12(r3) */
label_80095588:;
    cpu->gpr[24] = cpu->gpr[3] + cpu->gpr[0];   /* add r24, r3, r0 */
label_8009558C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r0,8(r24) */
label_80095590:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80095594:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800955D0;   /* 4, 2, 0x800955D0 */
label_80095598:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 20u;   /* li r3,20 */
label_8009559C:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_800955A0:;
    cpu->gpr[5] = cpu->gpr[13] + 4294934720u;   /* addi r5,r13,-32576 */
label_800955A4:;
    cpu->gpr[6] = cpu->gpr[13] + 4294934716u;   /* addi r6,r13,-32580 */
label_800955A8:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800955AC:;
    cpu->lr = 0x800955B0u;   /* continuation of the call at 800955AC */
    return 0x80084320u;
label_800955B0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800955B4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800955CC;   /* 12, 2, 0x800955CC */
label_800955B8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x800955B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)0, (f32)cpu->fpr[27]);   /* stfs f27,0(r3) */
label_800955BC:;
    ppc_fp_available_inline(cpu, 0x800955BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)4, (f32)cpu->fpr[28]);   /* stfs f28,4(r3) */
label_800955C0:;
    ppc_fp_available_inline(cpu, 0x800955C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)8, (f32)cpu->fpr[29]);   /* stfs f29,8(r3) */
label_800955C4:;
    ppc_fp_available_inline(cpu, 0x800955C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)12, (f32)cpu->fpr[30]);   /* stfs f30,12(r3) */
label_800955C8:;
    ppc_fp_available_inline(cpu, 0x800955C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)16, (f32)cpu->fpr[31]);   /* stfs f31,16(r3) */
label_800955CC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)8, cpu->gpr[3]);   /* stw r3,8(r24) */
label_800955D0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r3,8(r24) */
label_800955D4:;
    ppc_fp_available_inline(cpu, 0x800955D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)0, (f32)cpu->fpr[25]);   /* stfs f25,0(r3) */
label_800955D8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r0,8(r24) */
label_800955DC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800955E0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009561C;   /* 4, 2, 0x8009561C */
label_800955E4:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 20u;   /* li r3,20 */
label_800955E8:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_800955EC:;
    cpu->gpr[5] = cpu->gpr[13] + 4294934720u;   /* addi r5,r13,-32576 */
label_800955F0:;
    cpu->gpr[6] = cpu->gpr[13] + 4294934716u;   /* addi r6,r13,-32580 */
label_800955F4:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800955F8:;
    cpu->lr = 0x800955FCu;   /* continuation of the call at 800955F8 */
    return 0x80084320u;
label_8009561C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r3,8(r24) */
label_80095620:;
    ppc_fp_available_inline(cpu, 0x80095620);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)4, (f32)cpu->fpr[25]);   /* stfs f25,4(r3) */
label_80095624:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r0,8(r24) */
label_80095628:;
    ppc_fp_available_inline(cpu, 0x80095628);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lfs f26,0(r28) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009562C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80095630:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009566C;   /* 4, 2, 0x8009566C */
label_80095634:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 20u;   /* li r3,20 */
label_80095638:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_8009563C:;
    cpu->gpr[5] = cpu->gpr[13] + 4294934720u;   /* addi r5,r13,-32576 */
label_80095640:;
    cpu->gpr[6] = cpu->gpr[13] + 4294934716u;   /* addi r6,r13,-32580 */
label_80095644:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80095648:;
    cpu->lr = 0x8009564Cu;   /* continuation of the call at 80095648 */
    return 0x80084320u;
label_8009566C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r3,8(r24) */
label_80095670:;
    ppc_fp_available_inline(cpu, 0x80095670);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)12, (f32)cpu->fpr[26]);   /* stfs f26,12(r3) */
label_80095674:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r0,8(r24) */
label_80095678:;
    ppc_fp_available_inline(cpu, 0x80095678);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)4);   /* lfs f26,4(r28) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009567C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80095680:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800956BC;   /* 4, 2, 0x800956BC */
label_80095684:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 20u;   /* li r3,20 */
label_80095688:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_8009568C:;
    cpu->gpr[5] = cpu->gpr[13] + 4294934720u;   /* addi r5,r13,-32576 */
label_80095690:;
    cpu->gpr[6] = cpu->gpr[13] + 4294934716u;   /* addi r6,r13,-32580 */
label_80095694:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80095698:;
    cpu->lr = 0x8009569Cu;   /* continuation of the call at 80095698 */
    return 0x80084320u;
label_800956BC:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r3,8(r24) */
label_800956C0:;
    ppc_fp_available_inline(cpu, 0x800956C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)16, (f32)cpu->fpr[26]);   /* stfs f26,16(r3) */
label_800956C4:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[24] + (u32)(s32)17);   /* lbz r0,17(r24) */
label_800956C8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800956CC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800956EC;   /* 12, 2, 0x800956EC */
label_800956D0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)4);   /* lwz r3,4(r24) */
label_800956D4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800956D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800956EC;   /* 12, 2, 0x800956EC */
label_800956DC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_800956E0:;
    cpu->lr = 0x800956E4u;   /* continuation of the call at 800956E0 */
    return 0x800D5808u;
label_800956EC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)4, cpu->gpr[27]);   /* stw r27,4(r24) */
label_800956F0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] + 4u;   /* addi r31,r31,4 */
label_800956F4:;
    cpu->gpr[29] = cpu->gpr[29] + 1u;   /* addi r29,r29,1 */
label_800956F8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[29]); u32 val_b = (u32)(cpu->gpr[30]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r29, r30 */
label_800956FC:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80095568u;   /* loop yield: hand the head back */
        goto label_80095568;
    }   /* 12, 0, 0x80095568 */
label_80095700:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 48u;   /* addi r11,r1,48 */
label_80095704:;
    ppc_fp_available_inline(cpu, 0x80095704);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)152, false, 0u, false, 0x80095704u);   /* psq_l f31, 152(r1), 0, 0 */
label_80095708:;
    ppc_fp_available_inline(cpu, 0x80095708);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lfd f31,144(r1) */
label_8009570C:;
    ppc_fp_available_inline(cpu, 0x8009570C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x8009570Cu);   /* psq_l f30, 136(r1), 0, 0 */
label_80095710:;
    ppc_fp_available_inline(cpu, 0x80095710);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lfd f30,128(r1) */
label_80095714:;
    ppc_fp_available_inline(cpu, 0x80095714);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)120, false, 0u, false, 0x80095714u);   /* psq_l f29, 120(r1), 0, 0 */
label_80095718:;
    ppc_fp_available_inline(cpu, 0x80095718);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfd f29,112(r1) */
label_8009571C:;
    ppc_fp_available_inline(cpu, 0x8009571C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x8009571Cu);   /* psq_l f28, 104(r1), 0, 0 */
label_80095720:;
    ppc_fp_available_inline(cpu, 0x80095720);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfd f28,96(r1) */
label_80095724:;
    ppc_fp_available_inline(cpu, 0x80095724);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)88, false, 0u, false, 0x80095724u);   /* psq_l f27, 88(r1), 0, 0 */
label_80095728:;
    ppc_fp_available_inline(cpu, 0x80095728);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)80);   /* lfd f27,80(r1) */
label_8009572C:;
    ppc_fp_available_inline(cpu, 0x8009572C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x8009572Cu);   /* psq_l f26, 72(r1), 0, 0 */
label_80095730:;
    ppc_fp_available_inline(cpu, 0x80095730);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lfd f26,64(r1) */
label_80095734:;
    ppc_fp_available_inline(cpu, 0x80095734);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)56, false, 0u, false, 0x80095734u);   /* psq_l f25, 56(r1), 0, 0 */
label_80095738:;
    ppc_fp_available_inline(cpu, 0x80095738);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfd f25,48(r1) */
label_8009573C:;
    cpu->lr = 0x80095740u;   /* continuation of the call at 8009573C */
    return 0x80695EECu;
}

u32 tls_native_fn_800955FC(CPUState* cpu) {
    goto label_800955FC;   /* the region is a graph: enter at the row's pc */
label_80095568:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)304);   /* lwz r3,304(r26) */
label_8009556C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)264);   /* lwz r4,264(r26) */
label_80095570:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[31]);   /* lwzx r0, r3, r31 */
label_80095574:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[31]);   /* lwzx r3, r4, r31 */
label_80095578:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4294967295u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, -1 */
label_8009557C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800956F0;   /* 4, 1, 0x800956F0 */
label_80095580:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 24);   /* mulli r0, r0, 24 */
label_80095584:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r3,12(r3) */
label_80095588:;
    cpu->gpr[24] = cpu->gpr[3] + cpu->gpr[0];   /* add r24, r3, r0 */
label_8009558C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r0,8(r24) */
label_80095590:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80095594:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800955D0;   /* 4, 2, 0x800955D0 */
label_80095598:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 20u;   /* li r3,20 */
label_8009559C:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_800955A0:;
    cpu->gpr[5] = cpu->gpr[13] + 4294934720u;   /* addi r5,r13,-32576 */
label_800955A4:;
    cpu->gpr[6] = cpu->gpr[13] + 4294934716u;   /* addi r6,r13,-32580 */
label_800955A8:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800955AC:;
    cpu->lr = 0x800955B0u;   /* continuation of the call at 800955AC */
    return 0x80084320u;
label_800955D0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r3,8(r24) */
label_800955D4:;
    ppc_fp_available_inline(cpu, 0x800955D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)0, (f32)cpu->fpr[25]);   /* stfs f25,0(r3) */
label_800955D8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r0,8(r24) */
label_800955DC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800955E0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009561C;   /* 4, 2, 0x8009561C */
label_800955E4:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 20u;   /* li r3,20 */
label_800955E8:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_800955EC:;
    cpu->gpr[5] = cpu->gpr[13] + 4294934720u;   /* addi r5,r13,-32576 */
label_800955F0:;
    cpu->gpr[6] = cpu->gpr[13] + 4294934716u;   /* addi r6,r13,-32580 */
label_800955F4:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800955F8:;
    cpu->lr = 0x800955FCu;   /* continuation of the call at 800955F8 */
    return 0x80084320u;
label_800955FC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80095600:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80095618;   /* 12, 2, 0x80095618 */
label_80095604:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80095604);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)0, (f32)cpu->fpr[27]);   /* stfs f27,0(r3) */
label_80095608:;
    ppc_fp_available_inline(cpu, 0x80095608);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)4, (f32)cpu->fpr[28]);   /* stfs f28,4(r3) */
label_8009560C:;
    ppc_fp_available_inline(cpu, 0x8009560C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)8, (f32)cpu->fpr[29]);   /* stfs f29,8(r3) */
label_80095610:;
    ppc_fp_available_inline(cpu, 0x80095610);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)12, (f32)cpu->fpr[30]);   /* stfs f30,12(r3) */
label_80095614:;
    ppc_fp_available_inline(cpu, 0x80095614);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)16, (f32)cpu->fpr[31]);   /* stfs f31,16(r3) */
label_80095618:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)8, cpu->gpr[3]);   /* stw r3,8(r24) */
label_8009561C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r3,8(r24) */
label_80095620:;
    ppc_fp_available_inline(cpu, 0x80095620);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)4, (f32)cpu->fpr[25]);   /* stfs f25,4(r3) */
label_80095624:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r0,8(r24) */
label_80095628:;
    ppc_fp_available_inline(cpu, 0x80095628);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lfs f26,0(r28) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009562C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80095630:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009566C;   /* 4, 2, 0x8009566C */
label_80095634:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 20u;   /* li r3,20 */
label_80095638:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_8009563C:;
    cpu->gpr[5] = cpu->gpr[13] + 4294934720u;   /* addi r5,r13,-32576 */
label_80095640:;
    cpu->gpr[6] = cpu->gpr[13] + 4294934716u;   /* addi r6,r13,-32580 */
label_80095644:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80095648:;
    cpu->lr = 0x8009564Cu;   /* continuation of the call at 80095648 */
    return 0x80084320u;
label_8009566C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r3,8(r24) */
label_80095670:;
    ppc_fp_available_inline(cpu, 0x80095670);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)12, (f32)cpu->fpr[26]);   /* stfs f26,12(r3) */
label_80095674:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r0,8(r24) */
label_80095678:;
    ppc_fp_available_inline(cpu, 0x80095678);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)4);   /* lfs f26,4(r28) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009567C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80095680:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800956BC;   /* 4, 2, 0x800956BC */
label_80095684:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 20u;   /* li r3,20 */
label_80095688:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_8009568C:;
    cpu->gpr[5] = cpu->gpr[13] + 4294934720u;   /* addi r5,r13,-32576 */
label_80095690:;
    cpu->gpr[6] = cpu->gpr[13] + 4294934716u;   /* addi r6,r13,-32580 */
label_80095694:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80095698:;
    cpu->lr = 0x8009569Cu;   /* continuation of the call at 80095698 */
    return 0x80084320u;
label_800956BC:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r3,8(r24) */
label_800956C0:;
    ppc_fp_available_inline(cpu, 0x800956C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)16, (f32)cpu->fpr[26]);   /* stfs f26,16(r3) */
label_800956C4:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[24] + (u32)(s32)17);   /* lbz r0,17(r24) */
label_800956C8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800956CC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800956EC;   /* 12, 2, 0x800956EC */
label_800956D0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)4);   /* lwz r3,4(r24) */
label_800956D4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800956D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800956EC;   /* 12, 2, 0x800956EC */
label_800956DC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_800956E0:;
    cpu->lr = 0x800956E4u;   /* continuation of the call at 800956E0 */
    return 0x800D5808u;
label_800956EC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)4, cpu->gpr[27]);   /* stw r27,4(r24) */
label_800956F0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] + 4u;   /* addi r31,r31,4 */
label_800956F4:;
    cpu->gpr[29] = cpu->gpr[29] + 1u;   /* addi r29,r29,1 */
label_800956F8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[29]); u32 val_b = (u32)(cpu->gpr[30]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r29, r30 */
label_800956FC:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80095568u;   /* loop yield: hand the head back */
        goto label_80095568;
    }   /* 12, 0, 0x80095568 */
label_80095700:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 48u;   /* addi r11,r1,48 */
label_80095704:;
    ppc_fp_available_inline(cpu, 0x80095704);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)152, false, 0u, false, 0x80095704u);   /* psq_l f31, 152(r1), 0, 0 */
label_80095708:;
    ppc_fp_available_inline(cpu, 0x80095708);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lfd f31,144(r1) */
label_8009570C:;
    ppc_fp_available_inline(cpu, 0x8009570C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x8009570Cu);   /* psq_l f30, 136(r1), 0, 0 */
label_80095710:;
    ppc_fp_available_inline(cpu, 0x80095710);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lfd f30,128(r1) */
label_80095714:;
    ppc_fp_available_inline(cpu, 0x80095714);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)120, false, 0u, false, 0x80095714u);   /* psq_l f29, 120(r1), 0, 0 */
label_80095718:;
    ppc_fp_available_inline(cpu, 0x80095718);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfd f29,112(r1) */
label_8009571C:;
    ppc_fp_available_inline(cpu, 0x8009571C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x8009571Cu);   /* psq_l f28, 104(r1), 0, 0 */
label_80095720:;
    ppc_fp_available_inline(cpu, 0x80095720);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfd f28,96(r1) */
label_80095724:;
    ppc_fp_available_inline(cpu, 0x80095724);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)88, false, 0u, false, 0x80095724u);   /* psq_l f27, 88(r1), 0, 0 */
label_80095728:;
    ppc_fp_available_inline(cpu, 0x80095728);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)80);   /* lfd f27,80(r1) */
label_8009572C:;
    ppc_fp_available_inline(cpu, 0x8009572C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x8009572Cu);   /* psq_l f26, 72(r1), 0, 0 */
label_80095730:;
    ppc_fp_available_inline(cpu, 0x80095730);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lfd f26,64(r1) */
label_80095734:;
    ppc_fp_available_inline(cpu, 0x80095734);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)56, false, 0u, false, 0x80095734u);   /* psq_l f25, 56(r1), 0, 0 */
label_80095738:;
    ppc_fp_available_inline(cpu, 0x80095738);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfd f25,48(r1) */
label_8009573C:;
    cpu->lr = 0x80095740u;   /* continuation of the call at 8009573C */
    return 0x80695EECu;
}

u32 tls_native_fn_8009564C(CPUState* cpu) {
    goto label_8009564C;   /* the region is a graph: enter at the row's pc */
label_80095568:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)304);   /* lwz r3,304(r26) */
label_8009556C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)264);   /* lwz r4,264(r26) */
label_80095570:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[31]);   /* lwzx r0, r3, r31 */
label_80095574:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[31]);   /* lwzx r3, r4, r31 */
label_80095578:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4294967295u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, -1 */
label_8009557C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800956F0;   /* 4, 1, 0x800956F0 */
label_80095580:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 24);   /* mulli r0, r0, 24 */
label_80095584:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r3,12(r3) */
label_80095588:;
    cpu->gpr[24] = cpu->gpr[3] + cpu->gpr[0];   /* add r24, r3, r0 */
label_8009558C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r0,8(r24) */
label_80095590:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80095594:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800955D0;   /* 4, 2, 0x800955D0 */
label_80095598:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 20u;   /* li r3,20 */
label_8009559C:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_800955A0:;
    cpu->gpr[5] = cpu->gpr[13] + 4294934720u;   /* addi r5,r13,-32576 */
label_800955A4:;
    cpu->gpr[6] = cpu->gpr[13] + 4294934716u;   /* addi r6,r13,-32580 */
label_800955A8:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800955AC:;
    cpu->lr = 0x800955B0u;   /* continuation of the call at 800955AC */
    return 0x80084320u;
label_800955D0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r3,8(r24) */
label_800955D4:;
    ppc_fp_available_inline(cpu, 0x800955D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)0, (f32)cpu->fpr[25]);   /* stfs f25,0(r3) */
label_800955D8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r0,8(r24) */
label_800955DC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800955E0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009561C;   /* 4, 2, 0x8009561C */
label_800955E4:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 20u;   /* li r3,20 */
label_800955E8:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_800955EC:;
    cpu->gpr[5] = cpu->gpr[13] + 4294934720u;   /* addi r5,r13,-32576 */
label_800955F0:;
    cpu->gpr[6] = cpu->gpr[13] + 4294934716u;   /* addi r6,r13,-32580 */
label_800955F4:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800955F8:;
    cpu->lr = 0x800955FCu;   /* continuation of the call at 800955F8 */
    return 0x80084320u;
label_8009561C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r3,8(r24) */
label_80095620:;
    ppc_fp_available_inline(cpu, 0x80095620);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)4, (f32)cpu->fpr[25]);   /* stfs f25,4(r3) */
label_80095624:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r0,8(r24) */
label_80095628:;
    ppc_fp_available_inline(cpu, 0x80095628);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lfs f26,0(r28) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009562C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80095630:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009566C;   /* 4, 2, 0x8009566C */
label_80095634:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 20u;   /* li r3,20 */
label_80095638:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_8009563C:;
    cpu->gpr[5] = cpu->gpr[13] + 4294934720u;   /* addi r5,r13,-32576 */
label_80095640:;
    cpu->gpr[6] = cpu->gpr[13] + 4294934716u;   /* addi r6,r13,-32580 */
label_80095644:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80095648:;
    cpu->lr = 0x8009564Cu;   /* continuation of the call at 80095648 */
    return 0x80084320u;
label_8009564C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80095650:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80095668;   /* 12, 2, 0x80095668 */
label_80095654:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80095654);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)0, (f32)cpu->fpr[27]);   /* stfs f27,0(r3) */
label_80095658:;
    ppc_fp_available_inline(cpu, 0x80095658);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)4, (f32)cpu->fpr[28]);   /* stfs f28,4(r3) */
label_8009565C:;
    ppc_fp_available_inline(cpu, 0x8009565C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)8, (f32)cpu->fpr[29]);   /* stfs f29,8(r3) */
label_80095660:;
    ppc_fp_available_inline(cpu, 0x80095660);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)12, (f32)cpu->fpr[30]);   /* stfs f30,12(r3) */
label_80095664:;
    ppc_fp_available_inline(cpu, 0x80095664);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)16, (f32)cpu->fpr[31]);   /* stfs f31,16(r3) */
label_80095668:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)8, cpu->gpr[3]);   /* stw r3,8(r24) */
label_8009566C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r3,8(r24) */
label_80095670:;
    ppc_fp_available_inline(cpu, 0x80095670);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)12, (f32)cpu->fpr[26]);   /* stfs f26,12(r3) */
label_80095674:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r0,8(r24) */
label_80095678:;
    ppc_fp_available_inline(cpu, 0x80095678);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)4);   /* lfs f26,4(r28) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009567C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80095680:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800956BC;   /* 4, 2, 0x800956BC */
label_80095684:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 20u;   /* li r3,20 */
label_80095688:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_8009568C:;
    cpu->gpr[5] = cpu->gpr[13] + 4294934720u;   /* addi r5,r13,-32576 */
label_80095690:;
    cpu->gpr[6] = cpu->gpr[13] + 4294934716u;   /* addi r6,r13,-32580 */
label_80095694:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80095698:;
    cpu->lr = 0x8009569Cu;   /* continuation of the call at 80095698 */
    return 0x80084320u;
label_800956BC:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r3,8(r24) */
label_800956C0:;
    ppc_fp_available_inline(cpu, 0x800956C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)16, (f32)cpu->fpr[26]);   /* stfs f26,16(r3) */
label_800956C4:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[24] + (u32)(s32)17);   /* lbz r0,17(r24) */
label_800956C8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800956CC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800956EC;   /* 12, 2, 0x800956EC */
label_800956D0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)4);   /* lwz r3,4(r24) */
label_800956D4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800956D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800956EC;   /* 12, 2, 0x800956EC */
label_800956DC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_800956E0:;
    cpu->lr = 0x800956E4u;   /* continuation of the call at 800956E0 */
    return 0x800D5808u;
label_800956EC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)4, cpu->gpr[27]);   /* stw r27,4(r24) */
label_800956F0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] + 4u;   /* addi r31,r31,4 */
label_800956F4:;
    cpu->gpr[29] = cpu->gpr[29] + 1u;   /* addi r29,r29,1 */
label_800956F8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[29]); u32 val_b = (u32)(cpu->gpr[30]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r29, r30 */
label_800956FC:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80095568u;   /* loop yield: hand the head back */
        goto label_80095568;
    }   /* 12, 0, 0x80095568 */
label_80095700:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 48u;   /* addi r11,r1,48 */
label_80095704:;
    ppc_fp_available_inline(cpu, 0x80095704);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)152, false, 0u, false, 0x80095704u);   /* psq_l f31, 152(r1), 0, 0 */
label_80095708:;
    ppc_fp_available_inline(cpu, 0x80095708);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lfd f31,144(r1) */
label_8009570C:;
    ppc_fp_available_inline(cpu, 0x8009570C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x8009570Cu);   /* psq_l f30, 136(r1), 0, 0 */
label_80095710:;
    ppc_fp_available_inline(cpu, 0x80095710);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lfd f30,128(r1) */
label_80095714:;
    ppc_fp_available_inline(cpu, 0x80095714);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)120, false, 0u, false, 0x80095714u);   /* psq_l f29, 120(r1), 0, 0 */
label_80095718:;
    ppc_fp_available_inline(cpu, 0x80095718);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfd f29,112(r1) */
label_8009571C:;
    ppc_fp_available_inline(cpu, 0x8009571C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x8009571Cu);   /* psq_l f28, 104(r1), 0, 0 */
label_80095720:;
    ppc_fp_available_inline(cpu, 0x80095720);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfd f28,96(r1) */
label_80095724:;
    ppc_fp_available_inline(cpu, 0x80095724);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)88, false, 0u, false, 0x80095724u);   /* psq_l f27, 88(r1), 0, 0 */
label_80095728:;
    ppc_fp_available_inline(cpu, 0x80095728);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)80);   /* lfd f27,80(r1) */
label_8009572C:;
    ppc_fp_available_inline(cpu, 0x8009572C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x8009572Cu);   /* psq_l f26, 72(r1), 0, 0 */
label_80095730:;
    ppc_fp_available_inline(cpu, 0x80095730);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lfd f26,64(r1) */
label_80095734:;
    ppc_fp_available_inline(cpu, 0x80095734);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)56, false, 0u, false, 0x80095734u);   /* psq_l f25, 56(r1), 0, 0 */
label_80095738:;
    ppc_fp_available_inline(cpu, 0x80095738);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfd f25,48(r1) */
label_8009573C:;
    cpu->lr = 0x80095740u;   /* continuation of the call at 8009573C */
    return 0x80695EECu;
}

u32 tls_native_fn_8009569C(CPUState* cpu) {
    goto label_8009569C;   /* the region is a graph: enter at the row's pc */
label_80095568:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)304);   /* lwz r3,304(r26) */
label_8009556C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)264);   /* lwz r4,264(r26) */
label_80095570:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[31]);   /* lwzx r0, r3, r31 */
label_80095574:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[31]);   /* lwzx r3, r4, r31 */
label_80095578:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4294967295u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, -1 */
label_8009557C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800956F0;   /* 4, 1, 0x800956F0 */
label_80095580:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 24);   /* mulli r0, r0, 24 */
label_80095584:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r3,12(r3) */
label_80095588:;
    cpu->gpr[24] = cpu->gpr[3] + cpu->gpr[0];   /* add r24, r3, r0 */
label_8009558C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r0,8(r24) */
label_80095590:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80095594:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800955D0;   /* 4, 2, 0x800955D0 */
label_80095598:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 20u;   /* li r3,20 */
label_8009559C:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_800955A0:;
    cpu->gpr[5] = cpu->gpr[13] + 4294934720u;   /* addi r5,r13,-32576 */
label_800955A4:;
    cpu->gpr[6] = cpu->gpr[13] + 4294934716u;   /* addi r6,r13,-32580 */
label_800955A8:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800955AC:;
    cpu->lr = 0x800955B0u;   /* continuation of the call at 800955AC */
    return 0x80084320u;
label_800955D0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r3,8(r24) */
label_800955D4:;
    ppc_fp_available_inline(cpu, 0x800955D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)0, (f32)cpu->fpr[25]);   /* stfs f25,0(r3) */
label_800955D8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r0,8(r24) */
label_800955DC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800955E0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009561C;   /* 4, 2, 0x8009561C */
label_800955E4:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 20u;   /* li r3,20 */
label_800955E8:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_800955EC:;
    cpu->gpr[5] = cpu->gpr[13] + 4294934720u;   /* addi r5,r13,-32576 */
label_800955F0:;
    cpu->gpr[6] = cpu->gpr[13] + 4294934716u;   /* addi r6,r13,-32580 */
label_800955F4:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800955F8:;
    cpu->lr = 0x800955FCu;   /* continuation of the call at 800955F8 */
    return 0x80084320u;
label_8009561C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r3,8(r24) */
label_80095620:;
    ppc_fp_available_inline(cpu, 0x80095620);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)4, (f32)cpu->fpr[25]);   /* stfs f25,4(r3) */
label_80095624:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r0,8(r24) */
label_80095628:;
    ppc_fp_available_inline(cpu, 0x80095628);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lfs f26,0(r28) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009562C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80095630:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009566C;   /* 4, 2, 0x8009566C */
label_80095634:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 20u;   /* li r3,20 */
label_80095638:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_8009563C:;
    cpu->gpr[5] = cpu->gpr[13] + 4294934720u;   /* addi r5,r13,-32576 */
label_80095640:;
    cpu->gpr[6] = cpu->gpr[13] + 4294934716u;   /* addi r6,r13,-32580 */
label_80095644:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80095648:;
    cpu->lr = 0x8009564Cu;   /* continuation of the call at 80095648 */
    return 0x80084320u;
label_8009566C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r3,8(r24) */
label_80095670:;
    ppc_fp_available_inline(cpu, 0x80095670);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)12, (f32)cpu->fpr[26]);   /* stfs f26,12(r3) */
label_80095674:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r0,8(r24) */
label_80095678:;
    ppc_fp_available_inline(cpu, 0x80095678);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)4);   /* lfs f26,4(r28) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009567C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80095680:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800956BC;   /* 4, 2, 0x800956BC */
label_80095684:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 20u;   /* li r3,20 */
label_80095688:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_8009568C:;
    cpu->gpr[5] = cpu->gpr[13] + 4294934720u;   /* addi r5,r13,-32576 */
label_80095690:;
    cpu->gpr[6] = cpu->gpr[13] + 4294934716u;   /* addi r6,r13,-32580 */
label_80095694:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80095698:;
    cpu->lr = 0x8009569Cu;   /* continuation of the call at 80095698 */
    return 0x80084320u;
label_8009569C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800956A0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800956B8;   /* 12, 2, 0x800956B8 */
label_800956A4:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x800956A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)0, (f32)cpu->fpr[27]);   /* stfs f27,0(r3) */
label_800956A8:;
    ppc_fp_available_inline(cpu, 0x800956A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)4, (f32)cpu->fpr[28]);   /* stfs f28,4(r3) */
label_800956AC:;
    ppc_fp_available_inline(cpu, 0x800956AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)8, (f32)cpu->fpr[29]);   /* stfs f29,8(r3) */
label_800956B0:;
    ppc_fp_available_inline(cpu, 0x800956B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)12, (f32)cpu->fpr[30]);   /* stfs f30,12(r3) */
label_800956B4:;
    ppc_fp_available_inline(cpu, 0x800956B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)16, (f32)cpu->fpr[31]);   /* stfs f31,16(r3) */
label_800956B8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)8, cpu->gpr[3]);   /* stw r3,8(r24) */
label_800956BC:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r3,8(r24) */
label_800956C0:;
    ppc_fp_available_inline(cpu, 0x800956C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)16, (f32)cpu->fpr[26]);   /* stfs f26,16(r3) */
label_800956C4:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[24] + (u32)(s32)17);   /* lbz r0,17(r24) */
label_800956C8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800956CC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800956EC;   /* 12, 2, 0x800956EC */
label_800956D0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)4);   /* lwz r3,4(r24) */
label_800956D4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800956D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800956EC;   /* 12, 2, 0x800956EC */
label_800956DC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_800956E0:;
    cpu->lr = 0x800956E4u;   /* continuation of the call at 800956E0 */
    return 0x800D5808u;
label_800956EC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)4, cpu->gpr[27]);   /* stw r27,4(r24) */
label_800956F0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] + 4u;   /* addi r31,r31,4 */
label_800956F4:;
    cpu->gpr[29] = cpu->gpr[29] + 1u;   /* addi r29,r29,1 */
label_800956F8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[29]); u32 val_b = (u32)(cpu->gpr[30]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r29, r30 */
label_800956FC:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80095568u;   /* loop yield: hand the head back */
        goto label_80095568;
    }   /* 12, 0, 0x80095568 */
label_80095700:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 48u;   /* addi r11,r1,48 */
label_80095704:;
    ppc_fp_available_inline(cpu, 0x80095704);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)152, false, 0u, false, 0x80095704u);   /* psq_l f31, 152(r1), 0, 0 */
label_80095708:;
    ppc_fp_available_inline(cpu, 0x80095708);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lfd f31,144(r1) */
label_8009570C:;
    ppc_fp_available_inline(cpu, 0x8009570C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x8009570Cu);   /* psq_l f30, 136(r1), 0, 0 */
label_80095710:;
    ppc_fp_available_inline(cpu, 0x80095710);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lfd f30,128(r1) */
label_80095714:;
    ppc_fp_available_inline(cpu, 0x80095714);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)120, false, 0u, false, 0x80095714u);   /* psq_l f29, 120(r1), 0, 0 */
label_80095718:;
    ppc_fp_available_inline(cpu, 0x80095718);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfd f29,112(r1) */
label_8009571C:;
    ppc_fp_available_inline(cpu, 0x8009571C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x8009571Cu);   /* psq_l f28, 104(r1), 0, 0 */
label_80095720:;
    ppc_fp_available_inline(cpu, 0x80095720);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfd f28,96(r1) */
label_80095724:;
    ppc_fp_available_inline(cpu, 0x80095724);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)88, false, 0u, false, 0x80095724u);   /* psq_l f27, 88(r1), 0, 0 */
label_80095728:;
    ppc_fp_available_inline(cpu, 0x80095728);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)80);   /* lfd f27,80(r1) */
label_8009572C:;
    ppc_fp_available_inline(cpu, 0x8009572C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x8009572Cu);   /* psq_l f26, 72(r1), 0, 0 */
label_80095730:;
    ppc_fp_available_inline(cpu, 0x80095730);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lfd f26,64(r1) */
label_80095734:;
    ppc_fp_available_inline(cpu, 0x80095734);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)56, false, 0u, false, 0x80095734u);   /* psq_l f25, 56(r1), 0, 0 */
label_80095738:;
    ppc_fp_available_inline(cpu, 0x80095738);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfd f25,48(r1) */
label_8009573C:;
    cpu->lr = 0x80095740u;   /* continuation of the call at 8009573C */
    return 0x80695EECu;
}

u32 tls_native_fn_800956E4(CPUState* cpu) {
    goto label_800956E4;   /* the region is a graph: enter at the row's pc */
label_80095568:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)304);   /* lwz r3,304(r26) */
label_8009556C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)264);   /* lwz r4,264(r26) */
label_80095570:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[31]);   /* lwzx r0, r3, r31 */
label_80095574:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[31]);   /* lwzx r3, r4, r31 */
label_80095578:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4294967295u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, -1 */
label_8009557C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800956F0;   /* 4, 1, 0x800956F0 */
label_80095580:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 24);   /* mulli r0, r0, 24 */
label_80095584:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r3,12(r3) */
label_80095588:;
    cpu->gpr[24] = cpu->gpr[3] + cpu->gpr[0];   /* add r24, r3, r0 */
label_8009558C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r0,8(r24) */
label_80095590:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80095594:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800955D0;   /* 4, 2, 0x800955D0 */
label_80095598:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 20u;   /* li r3,20 */
label_8009559C:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_800955A0:;
    cpu->gpr[5] = cpu->gpr[13] + 4294934720u;   /* addi r5,r13,-32576 */
label_800955A4:;
    cpu->gpr[6] = cpu->gpr[13] + 4294934716u;   /* addi r6,r13,-32580 */
label_800955A8:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800955AC:;
    cpu->lr = 0x800955B0u;   /* continuation of the call at 800955AC */
    return 0x80084320u;
label_800955D0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r3,8(r24) */
label_800955D4:;
    ppc_fp_available_inline(cpu, 0x800955D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)0, (f32)cpu->fpr[25]);   /* stfs f25,0(r3) */
label_800955D8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r0,8(r24) */
label_800955DC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800955E0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009561C;   /* 4, 2, 0x8009561C */
label_800955E4:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 20u;   /* li r3,20 */
label_800955E8:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_800955EC:;
    cpu->gpr[5] = cpu->gpr[13] + 4294934720u;   /* addi r5,r13,-32576 */
label_800955F0:;
    cpu->gpr[6] = cpu->gpr[13] + 4294934716u;   /* addi r6,r13,-32580 */
label_800955F4:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800955F8:;
    cpu->lr = 0x800955FCu;   /* continuation of the call at 800955F8 */
    return 0x80084320u;
label_8009561C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r3,8(r24) */
label_80095620:;
    ppc_fp_available_inline(cpu, 0x80095620);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)4, (f32)cpu->fpr[25]);   /* stfs f25,4(r3) */
label_80095624:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r0,8(r24) */
label_80095628:;
    ppc_fp_available_inline(cpu, 0x80095628);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lfs f26,0(r28) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009562C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80095630:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009566C;   /* 4, 2, 0x8009566C */
label_80095634:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 20u;   /* li r3,20 */
label_80095638:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_8009563C:;
    cpu->gpr[5] = cpu->gpr[13] + 4294934720u;   /* addi r5,r13,-32576 */
label_80095640:;
    cpu->gpr[6] = cpu->gpr[13] + 4294934716u;   /* addi r6,r13,-32580 */
label_80095644:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80095648:;
    cpu->lr = 0x8009564Cu;   /* continuation of the call at 80095648 */
    return 0x80084320u;
label_8009566C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r3,8(r24) */
label_80095670:;
    ppc_fp_available_inline(cpu, 0x80095670);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)12, (f32)cpu->fpr[26]);   /* stfs f26,12(r3) */
label_80095674:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r0,8(r24) */
label_80095678:;
    ppc_fp_available_inline(cpu, 0x80095678);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)4);   /* lfs f26,4(r28) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009567C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80095680:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800956BC;   /* 4, 2, 0x800956BC */
label_80095684:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 20u;   /* li r3,20 */
label_80095688:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_8009568C:;
    cpu->gpr[5] = cpu->gpr[13] + 4294934720u;   /* addi r5,r13,-32576 */
label_80095690:;
    cpu->gpr[6] = cpu->gpr[13] + 4294934716u;   /* addi r6,r13,-32580 */
label_80095694:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80095698:;
    cpu->lr = 0x8009569Cu;   /* continuation of the call at 80095698 */
    return 0x80084320u;
label_800956BC:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r3,8(r24) */
label_800956C0:;
    ppc_fp_available_inline(cpu, 0x800956C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)16, (f32)cpu->fpr[26]);   /* stfs f26,16(r3) */
label_800956C4:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[24] + (u32)(s32)17);   /* lbz r0,17(r24) */
label_800956C8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800956CC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800956EC;   /* 12, 2, 0x800956EC */
label_800956D0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)4);   /* lwz r3,4(r24) */
label_800956D4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800956D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800956EC;   /* 12, 2, 0x800956EC */
label_800956DC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_800956E0:;
    cpu->lr = 0x800956E4u;   /* continuation of the call at 800956E0 */
    return 0x800D5808u;
label_800956E4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write8(cpu, cpu->gpr[24] + (u32)(s32)17, (u8)cpu->gpr[25]);   /* stb r25,17(r24) */
label_800956E8:;
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)4, cpu->gpr[25]);   /* stw r25,4(r24) */
label_800956EC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)4, cpu->gpr[27]);   /* stw r27,4(r24) */
label_800956F0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] + 4u;   /* addi r31,r31,4 */
label_800956F4:;
    cpu->gpr[29] = cpu->gpr[29] + 1u;   /* addi r29,r29,1 */
label_800956F8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[29]); u32 val_b = (u32)(cpu->gpr[30]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r29, r30 */
label_800956FC:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80095568u;   /* loop yield: hand the head back */
        goto label_80095568;
    }   /* 12, 0, 0x80095568 */
label_80095700:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 48u;   /* addi r11,r1,48 */
label_80095704:;
    ppc_fp_available_inline(cpu, 0x80095704);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)152, false, 0u, false, 0x80095704u);   /* psq_l f31, 152(r1), 0, 0 */
label_80095708:;
    ppc_fp_available_inline(cpu, 0x80095708);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lfd f31,144(r1) */
label_8009570C:;
    ppc_fp_available_inline(cpu, 0x8009570C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x8009570Cu);   /* psq_l f30, 136(r1), 0, 0 */
label_80095710:;
    ppc_fp_available_inline(cpu, 0x80095710);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lfd f30,128(r1) */
label_80095714:;
    ppc_fp_available_inline(cpu, 0x80095714);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)120, false, 0u, false, 0x80095714u);   /* psq_l f29, 120(r1), 0, 0 */
label_80095718:;
    ppc_fp_available_inline(cpu, 0x80095718);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfd f29,112(r1) */
label_8009571C:;
    ppc_fp_available_inline(cpu, 0x8009571C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x8009571Cu);   /* psq_l f28, 104(r1), 0, 0 */
label_80095720:;
    ppc_fp_available_inline(cpu, 0x80095720);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfd f28,96(r1) */
label_80095724:;
    ppc_fp_available_inline(cpu, 0x80095724);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)88, false, 0u, false, 0x80095724u);   /* psq_l f27, 88(r1), 0, 0 */
label_80095728:;
    ppc_fp_available_inline(cpu, 0x80095728);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)80);   /* lfd f27,80(r1) */
label_8009572C:;
    ppc_fp_available_inline(cpu, 0x8009572C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x8009572Cu);   /* psq_l f26, 72(r1), 0, 0 */
label_80095730:;
    ppc_fp_available_inline(cpu, 0x80095730);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lfd f26,64(r1) */
label_80095734:;
    ppc_fp_available_inline(cpu, 0x80095734);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)56, false, 0u, false, 0x80095734u);   /* psq_l f25, 56(r1), 0, 0 */
label_80095738:;
    ppc_fp_available_inline(cpu, 0x80095738);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfd f25,48(r1) */
label_8009573C:;
    cpu->lr = 0x80095740u;   /* continuation of the call at 8009573C */
    return 0x80695EECu;
}

u32 tls_native_fn_80095740(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)164);   /* lwz r0,164(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 160u;   /* addi r1,r1,160 */
    return cpu->lr;   /* blr */
}
