/* Port of fn_8023193C (0x8023193C, game_effect.c) - 10 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8023193C  tls_native_fn_8023193C  pc  none  0x80695E9C	0x80231968   # piece 0
// PORT-ROW: 0x80231968  tls_native_fn_80231968  pc  none  yield:0x80231508,selfdc   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x80231A3C  tls_native_fn_80231A3C  pc  none  yield:0x80231508,selfdc   # piece 2 (returns cpu->lr)
// PORT-ROW: 0x80231C04  tls_native_fn_80231C04  pc  none  yield:0x80231508,selfdc   # piece 3 (returns cpu->lr)
// PORT-ROW: 0x80232188  tls_native_fn_80232188  pc  none   # piece 4 (returns cpu->lr)
// PORT-ROW: 0x802322F4  tls_native_fn_802322F4  pc  none  0x805F99B0	0x80232334   # piece 5
// PORT-ROW: 0x80232334  tls_native_fn_80232334  pc  none  0x805F98D0	0x80232354   # piece 6
// PORT-ROW: 0x80232354  tls_native_fn_80232354  pc  none   # piece 7 (returns cpu->lr)
// PORT-ROW: 0x802328A8  tls_native_fn_802328A8  pc  none  0x80695EE8	0x802328CC   # piece 8
// PORT-ROW: 0x802328CC  tls_native_fn_802328CC  pc  none  ret:260   # piece 9 (returns the caller's lr from r1+260 - 4 columns?)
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

u32 tls_native_fn_8023193C(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-256; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -256(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)260, cpu->gpr[0]);   /* stw r0,260(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 208u;   /* addi r11,r1,208 */
    ppc_fp_available_inline(cpu, 0x8023194C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)240, cpu->fpr[31]);   /* stfd f31,240(r1) */
    ppc_fp_available_inline(cpu, 0x80231950);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)248, false, 0u, false, 0x80231950u);   /* psq_st f31, 248(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80231954);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)224, cpu->fpr[30]);   /* stfd f30,224(r1) */
    ppc_fp_available_inline(cpu, 0x80231958);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)232, false, 0u, false, 0x80231958u);   /* psq_st f30, 232(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8023195C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)208, cpu->fpr[29]);   /* stfd f29,208(r1) */
    ppc_fp_available_inline(cpu, 0x80231960);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)216, false, 0u, false, 0x80231960u);   /* psq_st f29, 216(r1), 0, 0 */
    cpu->lr = 0x80231968u;
    return 0x80695E9Cu;
}

u32 tls_native_fn_80231968(CPUState* cpu) {
    goto label_80231968;   /* the region is a graph: enter at the row's pc */
label_80231968:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231968);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)20);   /* lfs f3,20(r5) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023196C:;
    cpu->gpr[24] = cpu->gpr[3];   /* or r24, r3, r3 */
label_80231970:;
    ppc_fp_available_inline(cpu, 0x80231970);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231974:;
    cpu->gpr[25] = cpu->gpr[4];   /* or r25, r4, r4 */
label_80231978:;
    cpu->gpr[26] = cpu->gpr[5];   /* or r26, r5, r5 */
label_8023197C:;
    cpu->gpr[27] = cpu->gpr[6];   /* or r27, r6, r6 */
label_80231980:;
    ppc_fp_available_inline(cpu, 0x80231980);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_80231984:;
    cpu->gpr[28] = cpu->gpr[7];   /* or r28, r7, r7 */
label_80231988:;
    cpu->gpr[23] = cpu->gpr[8];   /* or r23, r8, r8 */
label_8023198C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_802319B4;   /* 4, 1, 0x802319B4 */
label_80231990:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231990);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)24);   /* lfs f0,24(r5) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231994:;
    ppc_fp_available_inline(cpu, 0x80231994);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_80231998:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_8023199C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_802319B4;   /* 4, 2, 0x802319B4 */
label_802319A0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)80);   /* lwz r0,80(r4) */
label_802319A4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_802319A8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802319B4;   /* 12, 2, 0x802319B4 */
label_802319AC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_802319B0:;
    goto label_802328AC;   /* b 0x802328AC */
label_802319B4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802319B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)200);   /* lfs f0,200(r5) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802319B8:;
    ppc_fp_available_inline(cpu, 0x802319B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21660);   /* lfs f3,-21660(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802319BC:;
    ppc_fp_available_inline(cpu, 0x802319BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_802319C0:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_802319E8;   /* 12, 0, 0x802319E8 */
label_802319C4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802319C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)188);   /* lfs f0,188(r5) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802319C8:;
    ppc_fp_available_inline(cpu, 0x802319C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_802319CC:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_802319F0;   /* 4, 0, 0x802319F0 */
label_802319D0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802319D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)192);   /* lfs f0,192(r5) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802319D4:;
    ppc_fp_available_inline(cpu, 0x802319D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_802319D8:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_802319F0;   /* 4, 0, 0x802319F0 */
label_802319DC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802319DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)196);   /* lfs f0,196(r5) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802319E0:;
    ppc_fp_available_inline(cpu, 0x802319E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_802319E4:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_802319F0;   /* 4, 0, 0x802319F0 */
label_802319E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_802319EC:;
    goto label_802328AC;   /* b 0x802328AC */
label_802319F0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)28);   /* lwz r3,28(r5) */
label_802319F4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)260);   /* lwz r0,260(r3) */
label_802319F8:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0001 */
label_802319FC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231A40;   /* 12, 2, 0x80231A40 */
label_80231A00:;
    cpu->downcount -= 15u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231A00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)572);   /* lfs f3,572(r4) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231A04:;
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
label_80231A08:;
    ppc_fp_available_inline(cpu, 0x80231A08);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)24);   /* lfs f4,24(r5) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231A0C:;
    cpu->gpr[3] = cpu->gpr[26] + 40u;   /* addi r3,r26,40 */
label_80231A10:;
    ppc_fp_available_inline(cpu, 0x80231A10);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)20);   /* lfs f0,20(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231A14:;
    cpu->gpr[7] = cpu->gpr[26] + 32u;   /* addi r7,r26,32 */
label_80231A18:;
    ppc_fp_available_inline(cpu, 0x80231A18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 4u, 3u);   /* fmuls f3, f4, f3 */
label_80231A1C:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)36);   /* lwz r8,36(r26) */
label_80231A20:;
    ppc_fp_available_inline(cpu, 0x80231A20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[0], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f0 */
label_80231A24:;
    ppc_fp_available_inline(cpu, 0x80231A24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[3], true, &r)) cpu->fpr[3] = tls_f64_from_bits(r); }   /* fctiwz f3, f3 */
label_80231A28:;
    ppc_fp_available_inline(cpu, 0x80231A28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)152, cpu->fpr[0]);   /* stfd f0,152(r1) */
label_80231A2C:;
    ppc_fp_available_inline(cpu, 0x80231A2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)144, cpu->fpr[3]);   /* stfd f3,144(r1) */
label_80231A30:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)156);   /* lwz r6,156(r1) */
label_80231A34:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)148);   /* lwz r5,148(r1) */
label_80231A38:;
    cpu->lr = 0x80231A3Cu;   /* continuation of the call at 80231A38 */
    return 0x8022D790u;
label_80231A40:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[23]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r23, 0 */
label_80231A44:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231A50;   /* 12, 2, 0x80231A50 */
label_80231A48:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80231A4C:;
    goto label_802328AC;   /* b 0x802328AC */
label_80231A50:;
    cpu->downcount -= 35u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231A50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)24);   /* lfs f3,24(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231A54:;
    cpu->gpr[3] = 0x1A6D0000u;   /* lis r3,6765 */
label_80231A58:;
    ppc_fp_available_inline(cpu, 0x80231A58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)20);   /* lfs f0,20(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231A5C:;
    cpu->gpr[3] = cpu->gpr[3] + 423u;   /* addi r3,r3,423 */
label_80231A60:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)188);   /* lwz r29,188(r24) */
label_80231A64:;
    ppc_fp_available_inline(cpu, 0x80231A64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 30u, 3u, 0u);   /* fdivs f30, f3, f0 */
label_80231A68:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)4);   /* lwz r0,4(r29) */
label_80231A6C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)48);   /* lwz r4,48(r29) */
label_80231A70:;
    cpu->gpr[0] = cpu->gpr[25] - cpu->gpr[0];   /* subf r0, r0, r25 */
label_80231A74:;
    cpu->gpr[0] = (u32)(((s64)(s32)cpu->gpr[3] * (s64)(s32)cpu->gpr[0]) >> 32);   /* mulhw r0, r3, r0 */
label_80231A78:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80231A7C:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[0] = (u32)((s32)value >> 6u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 6u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r0, 6 */
label_80231A80:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r3, r0, 1, 31, 31 */
label_80231A84:;
    cpu->gpr[30] = cpu->gpr[0] + cpu->gpr[3];   /* add r30, r0, r3 */
label_80231A88:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231AA0;   /* 12, 2, 0x80231AA0 */
label_80231A8C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r30, 2, 0, 29 */
label_80231A90:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[0]);   /* lwzx r0, r4, r0 */
label_80231A94:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm r0,r0,0,30,30 */
label_80231A98:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_80231A9C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231BB8;   /* 12, 2, 0x80231BB8 */
label_80231AA0:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r3,24(r29) */
label_80231AA4:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r30, 2, 0, 29 */
label_80231AA8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lwzx r0, r3, r0 */
label_80231AAC:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm r0,r0,0,30,30 */
label_80231AB0:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_80231AB4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80231B24;   /* 4, 2, 0x80231B24 */
label_80231AB8:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)116);   /* lwz r0,116(r25) */
label_80231ABC:;
    ppc_fp_available_inline(cpu, 0x80231ABC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80231AC0:;
    ppc_fp_available_inline(cpu, 0x80231AC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)288);   /* lfs f2,288(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80231AC4:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80231AC8:;
    cpu->gpr[31] = cpu->gpr[0] & 0x00000001u;   /* rlwinm r31,r0,0,31,31 */
label_80231ACC:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80231AD0:;
    cpu->gpr[6] = cpu->gpr[31];   /* or r6, r31, r31 */
label_80231AD4:;
    cpu->gpr[3] = 15u;   /* li r3,15 */
label_80231AD8:;
    cpu->lr = 0x80231ADCu;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80231ADCu))
        return 0x80231ADCu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80231ADC:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231ADC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)164, (f32)cpu->fpr[1]);   /* stfs f1,164(r26) */
label_80231AE0:;
    ppc_fp_available_inline(cpu, 0x80231AE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80231AE4:;
    ppc_fp_available_inline(cpu, 0x80231AE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)292);   /* lfs f2,292(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80231AE8:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80231AEC:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80231AF0:;
    cpu->gpr[6] = cpu->gpr[31];   /* or r6, r31, r31 */
label_80231AF4:;
    cpu->gpr[3] = 16u;   /* li r3,16 */
label_80231AF8:;
    cpu->lr = 0x80231AFCu;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80231AFCu))
        return 0x80231AFCu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80231AFC:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231AFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)168, (f32)cpu->fpr[1]);   /* stfs f1,168(r26) */
label_80231B00:;
    ppc_fp_available_inline(cpu, 0x80231B00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80231B04:;
    ppc_fp_available_inline(cpu, 0x80231B04);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)296);   /* lfs f2,296(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80231B08:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80231B0C:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80231B10:;
    cpu->gpr[6] = cpu->gpr[31];   /* or r6, r31, r31 */
label_80231B14:;
    cpu->gpr[3] = 17u;   /* li r3,17 */
label_80231B18:;
    cpu->lr = 0x80231B1Cu;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80231B1Cu))
        return 0x80231B1Cu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80231B1C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231B1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)172, (f32)cpu->fpr[1]);   /* stfs f1,172(r26) */
label_80231B20:;
    goto label_80231B84;   /* b 0x80231B84 */
label_80231B24:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)76);   /* lwz r0,76(r25) */
label_80231B28:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000001u;   /* rlwinm. r0,r0,0,31,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80231B2C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80231B48;   /* 4, 2, 0x80231B48 */
label_80231B30:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231B30);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231B34:;
    ppc_fp_available_inline(cpu, 0x80231B34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)256);   /* lfs f3,256(r25) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231B38:;
    ppc_fp_available_inline(cpu, 0x80231B38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)172);   /* lfs f0,172(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231B3C:;
    ppc_fp_available_inline(cpu, 0x80231B3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[3], cpu->fpr[0], true, false, false, &r)) cpu->fpr[0] = cpu->ps1[0] = r; }   /* fmadds f0, f4, f3, f0 */
label_80231B40:;
    ppc_fp_available_inline(cpu, 0x80231B40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)172, (f32)cpu->fpr[0]);   /* stfs f0,172(r26) */
label_80231B44:;
    goto label_80231B84;   /* b 0x80231B84 */
label_80231B48:;
    cpu->downcount -= 15u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231B48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80231B4C:;
    ppc_fp_available_inline(cpu, 0x80231B4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)248);   /* lfs f4,248(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231B50:;
    ppc_fp_available_inline(cpu, 0x80231B50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)164);   /* lfs f0,164(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231B54:;
    ppc_fp_available_inline(cpu, 0x80231B54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)168);   /* lfs f3,168(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231B58:;
    ppc_fp_available_inline(cpu, 0x80231B58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[4], cpu->fpr[0], true, false, false, &r)) cpu->fpr[4] = cpu->ps1[4] = r; }   /* fmadds f4, f5, f4, f0 */
label_80231B5C:;
    ppc_fp_available_inline(cpu, 0x80231B5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)172);   /* lfs f0,172(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231B60:;
    ppc_fp_available_inline(cpu, 0x80231B60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)164, (f32)cpu->fpr[4]);   /* stfs f4,164(r26) */
label_80231B64:;
    ppc_fp_available_inline(cpu, 0x80231B64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80231B68:;
    ppc_fp_available_inline(cpu, 0x80231B68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)252);   /* lfs f4,252(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231B6C:;
    ppc_fp_available_inline(cpu, 0x80231B6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[4], cpu->fpr[3], true, false, false, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fmadds f3, f5, f4, f3 */
label_80231B70:;
    ppc_fp_available_inline(cpu, 0x80231B70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)168, (f32)cpu->fpr[3]);   /* stfs f3,168(r26) */
label_80231B74:;
    ppc_fp_available_inline(cpu, 0x80231B74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231B78:;
    ppc_fp_available_inline(cpu, 0x80231B78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)256);   /* lfs f3,256(r25) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231B7C:;
    ppc_fp_available_inline(cpu, 0x80231B7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[3], cpu->fpr[0], true, false, false, &r)) cpu->fpr[0] = cpu->ps1[0] = r; }   /* fmadds f0, f4, f3, f0 */
label_80231B80:;
    ppc_fp_available_inline(cpu, 0x80231B80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)172, (f32)cpu->fpr[0]);   /* stfs f0,172(r26) */
label_80231B84:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)76);   /* lwz r0,76(r25) */
label_80231B88:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000001u;   /* rlwinm. r0,r0,0,31,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80231B8C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231BB8;   /* 12, 2, 0x80231BB8 */
label_80231B90:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)120);   /* lwz r0,120(r25) */
label_80231B94:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80231B98:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231BB8;   /* 12, 2, 0x80231BB8 */
label_80231B9C:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231B9C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)324);   /* lfs f3,324(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231BA0:;
    ppc_fp_available_inline(cpu, 0x80231BA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)164);   /* lfs f4,164(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231BA4:;
    ppc_fp_available_inline(cpu, 0x80231BA4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)328);   /* lfs f0,328(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231BA8:;
    ppc_fp_available_inline(cpu, 0x80231BA8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 3u, 4u);   /* fmuls f3, f3, f4 */
label_80231BAC:;
    ppc_fp_available_inline(cpu, 0x80231BAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 4u);   /* fmuls f0, f0, f4 */
label_80231BB0:;
    ppc_fp_available_inline(cpu, 0x80231BB0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)168, (f32)cpu->fpr[3]);   /* stfs f3,168(r26) */
label_80231BB4:;
    ppc_fp_available_inline(cpu, 0x80231BB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)172, (f32)cpu->fpr[0]);   /* stfs f0,172(r26) */
label_80231BB8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231BB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f3,-21712(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231BBC:;
    ppc_fp_available_inline(cpu, 0x80231BBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f0,152(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231BC0:;
    ppc_fp_available_inline(cpu, 0x80231BC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], false);   /* fcmpu cr0, f3, f0 */
label_80231BC4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80231BE0;   /* 4, 2, 0x80231BE0 */
label_80231BC8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231BC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)156);   /* lfs f0,156(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231BCC:;
    ppc_fp_available_inline(cpu, 0x80231BCC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], false);   /* fcmpu cr0, f3, f0 */
label_80231BD0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80231BE0;   /* 4, 2, 0x80231BE0 */
label_80231BD4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231BD4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)160);   /* lfs f0,160(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231BD8:;
    ppc_fp_available_inline(cpu, 0x80231BD8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], false);   /* fcmpu cr0, f3, f0 */
label_80231BDC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231C1C;   /* 12, 2, 0x80231C1C */
label_80231BE0:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231BE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)152, false, 0u, false, 0x80231BE0u);   /* psq_l f1, 152(r26), 0, 0 */
label_80231BE4:;
    cpu->gpr[31] = cpu->gpr[1] + 80u;   /* addi r31,r1,80 */
label_80231BE8:;
    ppc_fp_available_inline(cpu, 0x80231BE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)160);   /* lfs f2,160(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80231BEC:;
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
label_80231BF0:;
    ppc_fp_available_inline(cpu, 0x80231BF0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)88, (f32)cpu->fpr[2]);   /* stfs f2,88(r1) */
label_80231BF4:;
    cpu->gpr[5] = cpu->gpr[31];   /* or r5, r31, r31 */
label_80231BF8:;
    cpu->gpr[3] = cpu->gpr[26] + 56u;   /* addi r3,r26,56 */
label_80231BFC:;
    ppc_fp_available_inline(cpu, 0x80231BFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)0, false, 0u, false, 0x80231BFCu);   /* psq_st f1, 0(r31), 0, 0 */
label_80231C00:;
    cpu->lr = 0x80231C04u;   /* continuation of the call at 80231C00 */
    return 0x805F93C0u;
label_80231C1C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231C1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)136, (f32)cpu->fpr[3]);   /* stfs f3,136(r1) */
label_80231C20:;
    ppc_fp_available_inline(cpu, 0x80231C20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)132, (f32)cpu->fpr[3]);   /* stfs f3,132(r1) */
label_80231C24:;
    ppc_fp_available_inline(cpu, 0x80231C24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)128, (f32)cpu->fpr[3]);   /* stfs f3,128(r1) */
label_80231C28:;
    cpu->downcount -= 41u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231C28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lfs f5,128(r1) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80231C2C:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_80231C30:;
    ppc_fp_available_inline(cpu, 0x80231C30);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)208);   /* lfs f4,208(r24) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231C34:;
    ppc_fp_available_inline(cpu, 0x80231C34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lfs f3,132(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231C38:;
    ppc_fp_available_inline(cpu, 0x80231C38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 10u, 5u, 4u);   /* fadds f10, f5, f4 */
label_80231C3C:;
    ppc_fp_available_inline(cpu, 0x80231C3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)212);   /* lfs f0,212(r24) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231C40:;
    ppc_fp_available_inline(cpu, 0x80231C40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80231C44:;
    ppc_fp_available_inline(cpu, 0x80231C44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 9u, 3u, 0u);   /* fadds f9, f3, f0 */
label_80231C48:;
    ppc_fp_available_inline(cpu, 0x80231C48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)136);   /* lfs f4,136(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231C4C:;
    ppc_fp_available_inline(cpu, 0x80231C4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)216);   /* lfs f3,216(r24) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231C50:;
    ppc_fp_available_inline(cpu, 0x80231C50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 11u, 10u, 5u);   /* fmuls f11, f10, f5 */
label_80231C54:;
    ppc_fp_available_inline(cpu, 0x80231C54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)140);   /* lfs f0,140(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231C58:;
    ppc_fp_available_inline(cpu, 0x80231C58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 8u, 4u, 3u);   /* fadds f8, f4, f3 */
label_80231C5C:;
    ppc_fp_available_inline(cpu, 0x80231C5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 12u, 9u, 5u);   /* fmuls f12, f9, f5 */
label_80231C60:;
    ppc_fp_available_inline(cpu, 0x80231C60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)144);   /* lfs f3,144(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231C64:;
    ppc_fp_available_inline(cpu, 0x80231C64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 7u, 0u, 11u);   /* fadds f7, f0, f11 */
label_80231C68:;
    ppc_fp_available_inline(cpu, 0x80231C68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 13u, 8u, 5u);   /* fmuls f13, f8, f5 */
label_80231C6C:;
    ppc_fp_available_inline(cpu, 0x80231C6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)116, false, 0u, false, 0x80231C6Cu);   /* psq_l f1, 116(r26), 0, 0 */
label_80231C70:;
    ppc_fp_available_inline(cpu, 0x80231C70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)148);   /* lfs f0,148(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231C74:;
    ppc_fp_available_inline(cpu, 0x80231C74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 6u, 3u, 12u);   /* fadds f6, f3, f12 */
label_80231C78:;
    ppc_fp_available_inline(cpu, 0x80231C78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)128, false, 0u, false, 0x80231C78u);   /* psq_st f1, 128(r26), 0, 0 */
label_80231C7C:;
    ppc_fp_available_inline(cpu, 0x80231C7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 5u, 0u, 13u);   /* fadds f5, f0, f13 */
label_80231C80:;
    ppc_fp_available_inline(cpu, 0x80231C80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)128);   /* lfs f3,128(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231C84:;
    ppc_fp_available_inline(cpu, 0x80231C84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)124);   /* lfs f2,124(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80231C88:;
    ppc_fp_available_inline(cpu, 0x80231C88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 4u, 3u, 7u);   /* fadds f4, f3, f7 */
label_80231C8C:;
    ppc_fp_available_inline(cpu, 0x80231C8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)132);   /* lfs f0,132(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231C90:;
    ppc_fp_available_inline(cpu, 0x80231C90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)128, (f32)cpu->fpr[10]);   /* stfs f10,128(r1) */
label_80231C94:;
    ppc_fp_available_inline(cpu, 0x80231C94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 3u, 0u, 6u);   /* fadds f3, f0, f6 */
label_80231C98:;
    ppc_fp_available_inline(cpu, 0x80231C98);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 2u, 5u);   /* fadds f0, f2, f5 */
label_80231C9C:;
    ppc_fp_available_inline(cpu, 0x80231C9C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)132, (f32)cpu->fpr[9]);   /* stfs f9,132(r1) */
label_80231CA0:;
    ppc_fp_available_inline(cpu, 0x80231CA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)136, (f32)cpu->fpr[8]);   /* stfs f8,136(r1) */
label_80231CA4:;
    ppc_fp_available_inline(cpu, 0x80231CA4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)68, (f32)cpu->fpr[11]);   /* stfs f11,68(r1) */
label_80231CA8:;
    ppc_fp_available_inline(cpu, 0x80231CA8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)72, (f32)cpu->fpr[12]);   /* stfs f12,72(r1) */
label_80231CAC:;
    ppc_fp_available_inline(cpu, 0x80231CAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)76, (f32)cpu->fpr[13]);   /* stfs f13,76(r1) */
label_80231CB0:;
    ppc_fp_available_inline(cpu, 0x80231CB0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)140, (f32)cpu->fpr[7]);   /* stfs f7,140(r26) */
label_80231CB4:;
    ppc_fp_available_inline(cpu, 0x80231CB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)144, (f32)cpu->fpr[6]);   /* stfs f6,144(r26) */
label_80231CB8:;
    ppc_fp_available_inline(cpu, 0x80231CB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)148, (f32)cpu->fpr[5]);   /* stfs f5,148(r26) */
label_80231CBC:;
    ppc_fp_available_inline(cpu, 0x80231CBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)128, (f32)cpu->fpr[4]);   /* stfs f4,128(r26) */
label_80231CC0:;
    ppc_fp_available_inline(cpu, 0x80231CC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)132, (f32)cpu->fpr[3]);   /* stfs f3,132(r26) */
label_80231CC4:;
    ppc_fp_available_inline(cpu, 0x80231CC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)136, (f32)cpu->fpr[0]);   /* stfs f0,136(r26) */
label_80231CC8:;
    cpu->lr = 0x80231CCCu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x80231508u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x80231508u, &tls_cyc);   /* in-block call 0x80231508 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80231CCCu))
        return 0x80231CCCu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80231CCC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)48);   /* lwz r3,48(r29) */
label_80231CD0:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80231CD4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231CEC;   /* 12, 2, 0x80231CEC */
label_80231CD8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[31] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r31, r30, 2, 0, 29 */
label_80231CDC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[31]);   /* lwzx r0, r3, r31 */
label_80231CE0:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000020u;   /* rlwinm r0,r0,0,26,26 */
label_80231CE4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(32u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0020 */
label_80231CE8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231D68;   /* 12, 2, 0x80231D68 */
label_80231CEC:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r3,24(r29) */
label_80231CF0:;
    cpu->gpr[31] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r31, r30, 2, 0, 29 */
label_80231CF4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[31]);   /* lwzx r0, r3, r31 */
label_80231CF8:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000040u;   /* rlwinm r0,r0,0,25,25 */
label_80231CFC:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(64u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0040 */
label_80231D00:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80231D34;   /* 4, 2, 0x80231D34 */
label_80231D04:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231D04);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80231D08:;
    ppc_fp_available_inline(cpu, 0x80231D08);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)300);   /* lfs f2,300(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80231D0C:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80231D10:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80231D14:;
    cpu->gpr[3] = 18u;   /* li r3,18 */
label_80231D18:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_80231D1C:;
    cpu->lr = 0x80231D20u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80231D20u))
        return 0x80231D20u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80231D20:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231D20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 3u, 1u);   /* frsp f3, f1 */
label_80231D24:;
    ppc_fp_available_inline(cpu, 0x80231D24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)168);   /* lfs f0,168(r24) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231D28:;
    ppc_fp_available_inline(cpu, 0x80231D28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 3u, 0u);   /* fmuls f0, f3, f0 */
label_80231D2C:;
    ppc_fp_available_inline(cpu, 0x80231D2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)204, (f32)cpu->fpr[0]);   /* stfs f0,204(r26) */
label_80231D30:;
    goto label_80231D68;   /* b 0x80231D68 */
label_80231D34:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231D34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)492);   /* lfs f4,492(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231D38:;
    ppc_fp_available_inline(cpu, 0x80231D38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)168);   /* lfs f0,168(r24) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231D3C:;
    ppc_fp_available_inline(cpu, 0x80231D3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f3,-31456(r13) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231D40:;
    ppc_fp_available_inline(cpu, 0x80231D40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 4u, 4u, 0u);   /* fmuls f4, f4, f0 */
label_80231D44:;
    ppc_fp_available_inline(cpu, 0x80231D44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)204);   /* lfs f0,204(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231D48:;
    ppc_fp_available_inline(cpu, 0x80231D48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[3], cpu->fpr[4], cpu->fpr[0], true, false, false, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fmadds f3, f3, f4, f0 */
label_80231D4C:;
    ppc_fp_available_inline(cpu, 0x80231D4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)204, (f32)cpu->fpr[3]);   /* stfs f3,204(r26) */
label_80231D50:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-31452);   /* lwz r0,-31452(r13) */
label_80231D54:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80231D58:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231D68;   /* 12, 2, 0x80231D68 */
label_80231D5C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231D5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)496);   /* lfs f0,496(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231D60:;
    ppc_fp_available_inline(cpu, 0x80231D60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 3u, 0u);   /* fmuls f0, f3, f0 */
label_80231D64:;
    ppc_fp_available_inline(cpu, 0x80231D64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)204, (f32)cpu->fpr[0]);   /* stfs f0,204(r26) */
label_80231D68:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)48);   /* lwz r3,48(r29) */
label_80231D6C:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80231D70:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231D84;   /* 12, 2, 0x80231D84 */
label_80231D74:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[31]);   /* lwzx r0, r3, r31 */
label_80231D78:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000040u;   /* rlwinm r0,r0,0,25,25 */
label_80231D7C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(64u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0040 */
label_80231D80:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231E9C;   /* 12, 2, 0x80231E9C */
label_80231D84:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r3,24(r29) */
label_80231D88:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r30, 2, 0, 29 */
label_80231D8C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lwzx r0, r3, r0 */
label_80231D90:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000080u;   /* rlwinm r0,r0,0,24,24 */
label_80231D94:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(128u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0080 */
label_80231D98:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80231E08;   /* 4, 2, 0x80231E08 */
label_80231D9C:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)156);   /* lwz r0,156(r25) */
label_80231DA0:;
    ppc_fp_available_inline(cpu, 0x80231DA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80231DA4:;
    ppc_fp_available_inline(cpu, 0x80231DA4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)304);   /* lfs f2,304(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80231DA8:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80231DAC:;
    cpu->gpr[23] = cpu->gpr[0] & 0x00000001u;   /* rlwinm r23,r0,0,31,31 */
label_80231DB0:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80231DB4:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80231DB8:;
    cpu->gpr[3] = 19u;   /* li r3,19 */
label_80231DBC:;
    cpu->lr = 0x80231DC0u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80231DC0u))
        return 0x80231DC0u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80231DC0:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231DC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)208, (f32)cpu->fpr[1]);   /* stfs f1,208(r26) */
label_80231DC4:;
    ppc_fp_available_inline(cpu, 0x80231DC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80231DC8:;
    ppc_fp_available_inline(cpu, 0x80231DC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)308);   /* lfs f2,308(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80231DCC:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80231DD0:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80231DD4:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80231DD8:;
    cpu->gpr[3] = 20u;   /* li r3,20 */
label_80231DDC:;
    cpu->lr = 0x80231DE0u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80231DE0u))
        return 0x80231DE0u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80231DE0:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231DE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)212, (f32)cpu->fpr[1]);   /* stfs f1,212(r26) */
label_80231DE4:;
    ppc_fp_available_inline(cpu, 0x80231DE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80231DE8:;
    ppc_fp_available_inline(cpu, 0x80231DE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)312);   /* lfs f2,312(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80231DEC:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80231DF0:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80231DF4:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80231DF8:;
    cpu->gpr[3] = 21u;   /* li r3,21 */
label_80231DFC:;
    cpu->lr = 0x80231E00u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80231E00u))
        return 0x80231E00u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80231E00:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231E00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)216, (f32)cpu->fpr[1]);   /* stfs f1,216(r26) */
label_80231E04:;
    goto label_80231E74;   /* b 0x80231E74 */
label_80231E08:;
    cpu->downcount -= 18u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231E08);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80231E0C:;
    ppc_fp_available_inline(cpu, 0x80231E0C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)528);   /* lfs f4,528(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231E10:;
    ppc_fp_available_inline(cpu, 0x80231E10);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)208);   /* lfs f0,208(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231E14:;
    ppc_fp_available_inline(cpu, 0x80231E14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)212);   /* lfs f3,212(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231E18:;
    ppc_fp_available_inline(cpu, 0x80231E18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[4], cpu->fpr[0], true, false, false, &r)) cpu->fpr[6] = cpu->ps1[6] = r; }   /* fmadds f6, f5, f4, f0 */
label_80231E1C:;
    ppc_fp_available_inline(cpu, 0x80231E1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)216);   /* lfs f0,216(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231E20:;
    ppc_fp_available_inline(cpu, 0x80231E20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)208, (f32)cpu->fpr[6]);   /* stfs f6,208(r26) */
label_80231E24:;
    ppc_fp_available_inline(cpu, 0x80231E24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80231E28:;
    ppc_fp_available_inline(cpu, 0x80231E28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)532);   /* lfs f4,532(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231E2C:;
    ppc_fp_available_inline(cpu, 0x80231E2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[4], cpu->fpr[3], true, false, false, &r)) cpu->fpr[5] = cpu->ps1[5] = r; }   /* fmadds f5, f5, f4, f3 */
label_80231E30:;
    ppc_fp_available_inline(cpu, 0x80231E30);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)212, (f32)cpu->fpr[5]);   /* stfs f5,212(r26) */
label_80231E34:;
    ppc_fp_available_inline(cpu, 0x80231E34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231E38:;
    ppc_fp_available_inline(cpu, 0x80231E38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)536);   /* lfs f3,536(r25) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231E3C:;
    ppc_fp_available_inline(cpu, 0x80231E3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[3], cpu->fpr[0], true, false, false, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fmadds f3, f4, f3, f0 */
label_80231E40:;
    ppc_fp_available_inline(cpu, 0x80231E40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)216, (f32)cpu->fpr[3]);   /* stfs f3,216(r26) */
label_80231E44:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-31452);   /* lwz r0,-31452(r13) */
label_80231E48:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80231E4C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231E74;   /* 12, 2, 0x80231E74 */
label_80231E50:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231E50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)540);   /* lfs f0,540(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231E54:;
    ppc_fp_available_inline(cpu, 0x80231E54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 6u, 0u);   /* fmuls f0, f6, f0 */
label_80231E58:;
    ppc_fp_available_inline(cpu, 0x80231E58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)208, (f32)cpu->fpr[0]);   /* stfs f0,208(r26) */
label_80231E5C:;
    ppc_fp_available_inline(cpu, 0x80231E5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)544);   /* lfs f0,544(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231E60:;
    ppc_fp_available_inline(cpu, 0x80231E60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 5u, 0u);   /* fmuls f0, f5, f0 */
label_80231E64:;
    ppc_fp_available_inline(cpu, 0x80231E64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)212, (f32)cpu->fpr[0]);   /* stfs f0,212(r26) */
label_80231E68:;
    ppc_fp_available_inline(cpu, 0x80231E68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)548);   /* lfs f0,548(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231E6C:;
    ppc_fp_available_inline(cpu, 0x80231E6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 3u, 0u);   /* fmuls f0, f3, f0 */
label_80231E70:;
    ppc_fp_available_inline(cpu, 0x80231E70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)216, (f32)cpu->fpr[0]);   /* stfs f0,216(r26) */
label_80231E74:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)160);   /* lwz r0,160(r25) */
label_80231E78:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80231E7C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231E9C;   /* 12, 2, 0x80231E9C */
label_80231E80:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231E80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)364);   /* lfs f3,364(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231E84:;
    ppc_fp_available_inline(cpu, 0x80231E84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)208);   /* lfs f4,208(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231E88:;
    ppc_fp_available_inline(cpu, 0x80231E88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)368);   /* lfs f0,368(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231E8C:;
    ppc_fp_available_inline(cpu, 0x80231E8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 3u, 4u);   /* fmuls f3, f3, f4 */
label_80231E90:;
    ppc_fp_available_inline(cpu, 0x80231E90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 4u);   /* fmuls f0, f0, f4 */
label_80231E94:;
    ppc_fp_available_inline(cpu, 0x80231E94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)212, (f32)cpu->fpr[3]);   /* stfs f3,212(r26) */
label_80231E98:;
    ppc_fp_available_inline(cpu, 0x80231E98);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)216, (f32)cpu->fpr[0]);   /* stfs f0,216(r26) */
label_80231E9C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)48);   /* lwz r3,48(r29) */
label_80231EA0:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80231EA4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231EB8;   /* 12, 2, 0x80231EB8 */
label_80231EA8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[31]);   /* lwzx r0, r3, r31 */
label_80231EAC:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000008u;   /* rlwinm r0,r0,0,28,28 */
label_80231EB0:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0008 */
label_80231EB4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232354;   /* 12, 2, 0x80232354 */
label_80231EB8:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r3,24(r29) */
label_80231EBC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r30, 2, 0, 29 */
label_80231EC0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lwzx r0, r3, r0 */
label_80231EC4:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000008u;   /* rlwinm r0,r0,0,28,28 */
label_80231EC8:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0008 */
label_80231ECC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80231F60;   /* 4, 2, 0x80231F60 */
label_80231ED0:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)132);   /* lwz r0,132(r25) */
label_80231ED4:;
    ppc_fp_available_inline(cpu, 0x80231ED4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80231ED8:;
    ppc_fp_available_inline(cpu, 0x80231ED8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)256);   /* lfs f2,256(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80231EDC:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80231EE0:;
    cpu->gpr[23] = cpu->gpr[0] & 0x00000001u;   /* rlwinm r23,r0,0,31,31 */
label_80231EE4:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80231EE8:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80231EEC:;
    cpu->gpr[3] = 7u;   /* li r3,7 */
label_80231EF0:;
    cpu->lr = 0x80231EF4u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80231EF4u))
        return 0x80231EF4u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80231EF4:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231EF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)152, (f32)cpu->fpr[1]);   /* stfs f1,152(r26) */
label_80231EF8:;
    ppc_fp_available_inline(cpu, 0x80231EF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80231EFC:;
    ppc_fp_available_inline(cpu, 0x80231EFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)260);   /* lfs f2,260(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80231F00:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80231F04:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80231F08:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80231F0C:;
    cpu->gpr[3] = 8u;   /* li r3,8 */
label_80231F10:;
    cpu->lr = 0x80231F14u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80231F14u))
        return 0x80231F14u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80231F14:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231F14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)156, (f32)cpu->fpr[1]);   /* stfs f1,156(r26) */
label_80231F18:;
    ppc_fp_available_inline(cpu, 0x80231F18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80231F1C:;
    ppc_fp_available_inline(cpu, 0x80231F1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)264);   /* lfs f2,264(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80231F20:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80231F24:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80231F28:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80231F2C:;
    cpu->gpr[3] = 9u;   /* li r3,9 */
label_80231F30:;
    cpu->lr = 0x80231F34u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80231F34u))
        return 0x80231F34u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80231F34:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231F34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 0u, 1u);   /* frsp f0, f1 */
label_80231F38:;
    ppc_fp_available_inline(cpu, 0x80231F38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)168);   /* lfs f5,168(r24) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80231F3C:;
    ppc_fp_available_inline(cpu, 0x80231F3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f4,152(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231F40:;
    ppc_fp_available_inline(cpu, 0x80231F40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)156);   /* lfs f3,156(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231F44:;
    ppc_fp_available_inline(cpu, 0x80231F44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 4u, 4u, 5u);   /* fmuls f4, f4, f5 */
label_80231F48:;
    ppc_fp_available_inline(cpu, 0x80231F48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 3u, 5u);   /* fmuls f3, f3, f5 */
label_80231F4C:;
    ppc_fp_available_inline(cpu, 0x80231F4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 5u);   /* fmuls f0, f0, f5 */
label_80231F50:;
    ppc_fp_available_inline(cpu, 0x80231F50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)152, (f32)cpu->fpr[4]);   /* stfs f4,152(r26) */
label_80231F54:;
    ppc_fp_available_inline(cpu, 0x80231F54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)156, (f32)cpu->fpr[3]);   /* stfs f3,156(r26) */
label_80231F58:;
    ppc_fp_available_inline(cpu, 0x80231F58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)160, (f32)cpu->fpr[0]);   /* stfs f0,160(r26) */
label_80231F5C:;
    goto label_80231FDC;   /* b 0x80231FDC */
label_80231F60:;
    cpu->downcount -= 22u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231F60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)368);   /* lfs f0,368(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231F64:;
    ppc_fp_available_inline(cpu, 0x80231F64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)168);   /* lfs f7,168(r24) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_80231F68:;
    ppc_fp_available_inline(cpu, 0x80231F68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80231F6C:;
    ppc_fp_available_inline(cpu, 0x80231F6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 6u, 0u, 7u);   /* fmuls f6, f0, f7 */
label_80231F70:;
    ppc_fp_available_inline(cpu, 0x80231F70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f4,152(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231F74:;
    ppc_fp_available_inline(cpu, 0x80231F74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)156);   /* lfs f3,156(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231F78:;
    ppc_fp_available_inline(cpu, 0x80231F78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)160);   /* lfs f0,160(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231F7C:;
    ppc_fp_available_inline(cpu, 0x80231F7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[6], cpu->fpr[4], true, false, false, &r)) cpu->fpr[6] = cpu->ps1[6] = r; }   /* fmadds f6, f5, f6, f4 */
label_80231F80:;
    ppc_fp_available_inline(cpu, 0x80231F80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)152, (f32)cpu->fpr[6]);   /* stfs f6,152(r26) */
label_80231F84:;
    ppc_fp_available_inline(cpu, 0x80231F84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)372);   /* lfs f5,372(r25) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80231F88:;
    ppc_fp_available_inline(cpu, 0x80231F88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231F8C:;
    ppc_fp_available_inline(cpu, 0x80231F8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 5u, 5u, 7u);   /* fmuls f5, f5, f7 */
label_80231F90:;
    ppc_fp_available_inline(cpu, 0x80231F90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[5], cpu->fpr[3], true, false, false, &r)) cpu->fpr[5] = cpu->ps1[5] = r; }   /* fmadds f5, f4, f5, f3 */
label_80231F94:;
    ppc_fp_available_inline(cpu, 0x80231F94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)156, (f32)cpu->fpr[5]);   /* stfs f5,156(r26) */
label_80231F98:;
    ppc_fp_available_inline(cpu, 0x80231F98);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)376);   /* lfs f4,376(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231F9C:;
    ppc_fp_available_inline(cpu, 0x80231F9C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f3,-31456(r13) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231FA0:;
    ppc_fp_available_inline(cpu, 0x80231FA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 4u, 4u, 7u);   /* fmuls f4, f4, f7 */
label_80231FA4:;
    ppc_fp_available_inline(cpu, 0x80231FA4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[3], cpu->fpr[4], cpu->fpr[0], true, false, false, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fmadds f3, f3, f4, f0 */
label_80231FA8:;
    ppc_fp_available_inline(cpu, 0x80231FA8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)160, (f32)cpu->fpr[3]);   /* stfs f3,160(r26) */
label_80231FAC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-31452);   /* lwz r0,-31452(r13) */
label_80231FB0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80231FB4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231FDC;   /* 12, 2, 0x80231FDC */
label_80231FB8:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231FB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)380);   /* lfs f0,380(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231FBC:;
    ppc_fp_available_inline(cpu, 0x80231FBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 6u, 0u);   /* fmuls f0, f6, f0 */
label_80231FC0:;
    ppc_fp_available_inline(cpu, 0x80231FC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)152, (f32)cpu->fpr[0]);   /* stfs f0,152(r26) */
label_80231FC4:;
    ppc_fp_available_inline(cpu, 0x80231FC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)384);   /* lfs f0,384(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231FC8:;
    ppc_fp_available_inline(cpu, 0x80231FC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 5u, 0u);   /* fmuls f0, f5, f0 */
label_80231FCC:;
    ppc_fp_available_inline(cpu, 0x80231FCC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)156, (f32)cpu->fpr[0]);   /* stfs f0,156(r26) */
label_80231FD0:;
    ppc_fp_available_inline(cpu, 0x80231FD0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)388);   /* lfs f0,388(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231FD4:;
    ppc_fp_available_inline(cpu, 0x80231FD4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 3u, 0u);   /* fmuls f0, f3, f0 */
label_80231FD8:;
    ppc_fp_available_inline(cpu, 0x80231FD8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)160, (f32)cpu->fpr[0]);   /* stfs f0,160(r26) */
label_80231FDC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)136);   /* lwz r0,136(r25) */
label_80231FE0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80231FE4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232004;   /* 12, 2, 0x80232004 */
label_80231FE8:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231FE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)340);   /* lfs f3,340(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231FEC:;
    ppc_fp_available_inline(cpu, 0x80231FEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f4,152(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231FF0:;
    ppc_fp_available_inline(cpu, 0x80231FF0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)344);   /* lfs f0,344(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231FF4:;
    ppc_fp_available_inline(cpu, 0x80231FF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 3u, 4u);   /* fmuls f3, f3, f4 */
label_80231FF8:;
    ppc_fp_available_inline(cpu, 0x80231FF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 4u);   /* fmuls f0, f0, f4 */
label_80231FFC:;
    ppc_fp_available_inline(cpu, 0x80231FFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)156, (f32)cpu->fpr[3]);   /* stfs f3,156(r26) */
label_80232000:;
    ppc_fp_available_inline(cpu, 0x80232000);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)160, (f32)cpu->fpr[0]);   /* stfs f0,160(r26) */
label_80232004:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)576);   /* lwz r0,576(r25) */
label_80232008:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8023200C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232354;   /* 12, 2, 0x80232354 */
label_80232010:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r3,24(r29) */
label_80232014:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r30, 2, 0, 29 */
label_80232018:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lwzx r0, r3, r0 */
label_8023201C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000008u;   /* rlwinm r0,r0,0,28,28 */
label_80232020:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0008 */
label_80232024:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232354;   /* 12, 2, 0x80232354 */
label_80232028:;
    cpu->downcount -= 15u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232028);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)584);   /* lfs f3,584(r25) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023202C:;
    ppc_fp_available_inline(cpu, 0x8023202C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)168);   /* lfs f6,168(r24) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
label_80232030:;
    ppc_fp_available_inline(cpu, 0x80232030);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80232034:;
    ppc_fp_available_inline(cpu, 0x80232034);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 29u, 3u, 6u);   /* fmuls f29, f3, f6 */
label_80232038:;
    ppc_fp_available_inline(cpu, 0x80232038);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)156);   /* lfs f4,156(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_8023203C:;
    ppc_fp_available_inline(cpu, 0x8023203C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)132);   /* lfs f3,132(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232040:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)16);   /* lwz r0,16(r24) */
label_80232044:;
    ppc_fp_available_inline(cpu, 0x80232044);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[4], cpu->fpr[3], true, false, false, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fmadds f3, f5, f4, f3 */
label_80232048:;
    ppc_fp_available_inline(cpu, 0x80232048);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)580);   /* lfs f0,580(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023204C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm r0,r0,0,30,30 */
label_80232050:;
    ppc_fp_available_inline(cpu, 0x80232050);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 6u, 0u, 6u);   /* fmuls f6, f0, f6 */
label_80232054:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_80232058:;
    ppc_fp_available_inline(cpu, 0x80232058);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 7u, 3u, 29u);   /* fsubs f7, f3, f29 */
label_8023205C:;
    ppc_fp_available_inline(cpu, 0x8023205C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)600);   /* lfs f0,600(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232060:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80232080;   /* 4, 2, 0x80232080 */
label_80232064:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232064);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)28);   /* lfs f4,28(r28) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80232068:;
    ppc_fp_available_inline(cpu, 0x80232068);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)44);   /* lfs f3,44(r28) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023206C:;
    ppc_fp_available_inline(cpu, 0x8023206C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)12);   /* lfs f5,12(r28) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80232070:;
    ppc_fp_available_inline(cpu, 0x80232070);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 0u, 4u);   /* fadds f0, f0, f4 */
label_80232074:;
    ppc_fp_available_inline(cpu, 0x80232074);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)56, (f32)cpu->fpr[5]);   /* stfs f5,56(r1) */
label_80232078:;
    ppc_fp_available_inline(cpu, 0x80232078);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)60, (f32)cpu->fpr[4]);   /* stfs f4,60(r1) */
label_8023207C:;
    ppc_fp_available_inline(cpu, 0x8023207C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)64, (f32)cpu->fpr[3]);   /* stfs f3,64(r1) */
label_80232080:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232080);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[7], cpu->fpr[0], true);   /* fcmpo cr0, f7, f0 */
label_80232084:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_80232088:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8023227C;   /* 4, 2, 0x8023227C */
label_8023208C:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023208C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)588);   /* lfs f4,588(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80232090:;
    ppc_fp_available_inline(cpu, 0x80232090);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)156);   /* lfs f3,156(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232094:;
    ppc_fp_available_inline(cpu, 0x80232094);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[4]) ^ 0x8000000000000000ull);   /* fneg f4, f4 */
label_80232098:;
    ppc_fp_available_inline(cpu, 0x80232098);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 5u, 3u, 4u);   /* fmuls f5, f3, f4 */
label_8023209C:;
    ppc_fp_available_inline(cpu, 0x8023209C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)156, (f32)cpu->fpr[5]);   /* stfs f5,156(r26) */
label_802320A0:;
    ppc_fp_available_inline(cpu, 0x802320A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802320A4:;
    ppc_fp_available_inline(cpu, 0x802320A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 4u, 6u);   /* fmuls f3, f4, f6 */
label_802320A8:;
    ppc_fp_available_inline(cpu, 0x802320A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[5], cpu->fpr[3], true);   /* fcmpo cr0, f5, f3 */
label_802320AC:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80232128;   /* 4, 0, 0x80232128 */
label_802320B0:;
    cpu->downcount -= 30u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802320B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)120);   /* lfs f4,120(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802320B4:;
    ppc_fp_available_inline(cpu, 0x802320B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)144);   /* lfs f3,144(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802320B8:;
    ppc_fp_available_inline(cpu, 0x802320B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f31,-21712(r2) */
    cpu->ps1[31] = cpu->fpr[31];   /* lfs writes the paired-single half too */
label_802320BC:;
    ppc_fp_available_inline(cpu, 0x802320BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 8u, 4u, 3u);   /* fadds f8, f4, f3 */
label_802320C0:;
    ppc_fp_available_inline(cpu, 0x802320C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)132);   /* lfs f3,132(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802320C4:;
    ppc_fp_available_inline(cpu, 0x802320C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)124);   /* lfs f6,124(r26) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
label_802320C8:;
    ppc_fp_available_inline(cpu, 0x802320C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 4u, 29u, 31u);   /* fadds f4, f29, f31 */
label_802320CC:;
    ppc_fp_available_inline(cpu, 0x802320CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)148);   /* lfs f5,148(r26) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_802320D0:;
    ppc_fp_available_inline(cpu, 0x802320D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 10u, 3u, 8u);   /* fsubs f10, f3, f8 */
label_802320D4:;
    ppc_fp_available_inline(cpu, 0x802320D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 7u, 6u, 5u);   /* fadds f7, f6, f5 */
label_802320D8:;
    ppc_fp_available_inline(cpu, 0x802320D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)120);   /* lfs f3,120(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802320DC:;
    ppc_fp_available_inline(cpu, 0x802320DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)116);   /* lfs f6,116(r26) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
label_802320E0:;
    ppc_fp_available_inline(cpu, 0x802320E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 4u, 0u, 4u);   /* fadds f4, f0, f4 */
label_802320E4:;
    ppc_fp_available_inline(cpu, 0x802320E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)140);   /* lfs f5,140(r26) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_802320E8:;
    ppc_fp_available_inline(cpu, 0x802320E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 3u, 3u, 10u);   /* fadds f3, f3, f10 */
label_802320EC:;
    ppc_fp_available_inline(cpu, 0x802320EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 9u, 6u, 5u);   /* fadds f9, f6, f5 */
label_802320F0:;
    ppc_fp_available_inline(cpu, 0x802320F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)136);   /* lfs f6,136(r26) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
label_802320F4:;
    ppc_fp_available_inline(cpu, 0x802320F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)128);   /* lfs f5,128(r26) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_802320F8:;
    ppc_fp_available_inline(cpu, 0x802320F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 6u, 6u, 7u);   /* fsubs f6, f6, f7 */
label_802320FC:;
    ppc_fp_available_inline(cpu, 0x802320FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)156, (f32)cpu->fpr[31]);   /* stfs f31,156(r26) */
label_80232100:;
    ppc_fp_available_inline(cpu, 0x80232100);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 5u, 5u, 9u);   /* fsubs f5, f5, f9 */
label_80232104:;
    ppc_fp_available_inline(cpu, 0x80232104);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 3u, 4u, 3u);   /* fsubs f3, f4, f3 */
label_80232108:;
    ppc_fp_available_inline(cpu, 0x80232108);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[9]);   /* stfs f9,44(r1) */
label_8023210C:;
    ppc_fp_available_inline(cpu, 0x8023210C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[8]);   /* stfs f8,48(r1) */
label_80232110:;
    ppc_fp_available_inline(cpu, 0x80232110);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[7]);   /* stfs f7,52(r1) */
label_80232114:;
    ppc_fp_available_inline(cpu, 0x80232114);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)116, (f32)cpu->fpr[5]);   /* stfs f5,116(r1) */
label_80232118:;
    ppc_fp_available_inline(cpu, 0x80232118);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)120, (f32)cpu->fpr[10]);   /* stfs f10,120(r1) */
label_8023211C:;
    ppc_fp_available_inline(cpu, 0x8023211C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)124, (f32)cpu->fpr[6]);   /* stfs f6,124(r1) */
label_80232120:;
    ppc_fp_available_inline(cpu, 0x80232120);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)144, (f32)cpu->fpr[3]);   /* stfs f3,144(r26) */
label_80232124:;
    goto label_80232140;   /* b 0x80232140 */
label_80232128:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232128);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[6], cpu->fpr[5], true, true, true, &r)) cpu->fpr[4] = cpu->ps1[4] = r; }   /* fnmsubs f4, f4, f6, f5 */
label_8023212C:;
    ppc_fp_available_inline(cpu, 0x8023212C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 3u, 7u, 0u);   /* fsubs f3, f7, f0 */
label_80232130:;
    ppc_fp_available_inline(cpu, 0x80232130);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)156, (f32)cpu->fpr[4]);   /* stfs f4,156(r26) */
label_80232134:;
    ppc_fp_available_inline(cpu, 0x80232134);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)588);   /* lfs f4,588(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80232138:;
    ppc_fp_available_inline(cpu, 0x80232138);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[4]) ^ 0x8000000000000000ull);   /* fneg f4, f4 */
label_8023213C:;
    ppc_fp_available_inline(cpu, 0x8023213C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 31u, 4u, 3u);   /* fmuls f31, f4, f3 */
label_80232140:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232140);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 4u, 29u, 31u);   /* fadds f4, f29, f31 */
label_80232144:;
    ppc_fp_available_inline(cpu, 0x80232144);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f5,152(r26) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80232148:;
    ppc_fp_available_inline(cpu, 0x80232148);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f3,-21712(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023214C:;
    ppc_fp_available_inline(cpu, 0x8023214C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)160);   /* lfs f6,160(r26) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
label_80232150:;
    ppc_fp_available_inline(cpu, 0x80232150);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 0u, 4u);   /* fadds f0, f0, f4 */
label_80232154:;
    ppc_fp_available_inline(cpu, 0x80232154);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[5], false);   /* fcmpu cr0, f3, f5 */
label_80232158:;
    ppc_fp_available_inline(cpu, 0x80232158);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)132, (f32)cpu->fpr[0]);   /* stfs f0,132(r26) */
label_8023215C:;
    ppc_fp_available_inline(cpu, 0x8023215C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)104, (f32)cpu->fpr[5]);   /* stfs f5,104(r1) */
label_80232160:;
    ppc_fp_available_inline(cpu, 0x80232160);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)108, (f32)cpu->fpr[3]);   /* stfs f3,108(r1) */
label_80232164:;
    ppc_fp_available_inline(cpu, 0x80232164);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)112, (f32)cpu->fpr[6]);   /* stfs f6,112(r1) */
label_80232168:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232188;   /* 12, 2, 0x80232188 */
label_8023216C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023216C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[3], false);   /* fcmpu cr0, f3, f3 */
label_80232170:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232188;   /* 12, 2, 0x80232188 */
label_80232174:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232174);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[6], false);   /* fcmpu cr0, f3, f6 */
label_80232178:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232188;   /* 12, 2, 0x80232188 */
label_8023217C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 104u;   /* addi r3,r1,104 */
label_80232180:;
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
label_80232184:;
    cpu->lr = 0x80232188u;   /* continuation of the call at 80232184 */
    return 0x805F98D0u;
label_80232188:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232188);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023218C:;
    ppc_fp_available_inline(cpu, 0x8023218C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], false);   /* fcmpu cr0, f0, f31 */
label_80232190:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_802321D0;   /* 4, 2, 0x802321D0 */
label_80232194:;
    cpu->downcount -= 15u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232194);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lfs f3,104(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232198:;
    ppc_fp_available_inline(cpu, 0x80232198);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)592);   /* lfs f0,592(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023219C:;
    ppc_fp_available_inline(cpu, 0x8023219C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802321A0:;
    ppc_fp_available_inline(cpu, 0x802321A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 5u, 3u, 0u);   /* fmuls f5, f3, f0 */
label_802321A4:;
    ppc_fp_available_inline(cpu, 0x802321A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f3,152(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802321A8:;
    ppc_fp_available_inline(cpu, 0x802321A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)160);   /* lfs f0,160(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802321AC:;
    ppc_fp_available_inline(cpu, 0x802321AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[5], cpu->fpr[3], true, true, true, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fnmsubs f3, f4, f5, f3 */
label_802321B0:;
    ppc_fp_available_inline(cpu, 0x802321B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)152, (f32)cpu->fpr[3]);   /* stfs f3,152(r26) */
label_802321B4:;
    ppc_fp_available_inline(cpu, 0x802321B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfs f5,112(r1) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_802321B8:;
    ppc_fp_available_inline(cpu, 0x802321B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)592);   /* lfs f4,592(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802321BC:;
    ppc_fp_available_inline(cpu, 0x802321BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f3,-31456(r13) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802321C0:;
    ppc_fp_available_inline(cpu, 0x802321C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 4u, 5u, 4u);   /* fmuls f4, f5, f4 */
label_802321C4:;
    ppc_fp_available_inline(cpu, 0x802321C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[3], cpu->fpr[4], cpu->fpr[0], true, true, true, &r)) cpu->fpr[0] = cpu->ps1[0] = r; }   /* fnmsubs f0, f3, f4, f0 */
label_802321C8:;
    ppc_fp_available_inline(cpu, 0x802321C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)160, (f32)cpu->fpr[0]);   /* stfs f0,160(r26) */
label_802321CC:;
    goto label_802321F8;   /* b 0x802321F8 */
label_802321D0:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802321D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lfs f5,104(r1) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_802321D4:;
    ppc_fp_available_inline(cpu, 0x802321D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)592);   /* lfs f4,592(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802321D8:;
    ppc_fp_available_inline(cpu, 0x802321D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f3,152(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802321DC:;
    ppc_fp_available_inline(cpu, 0x802321DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)160);   /* lfs f0,160(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802321E0:;
    ppc_fp_available_inline(cpu, 0x802321E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[4], cpu->fpr[3], true, true, true, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fnmsubs f3, f5, f4, f3 */
label_802321E4:;
    ppc_fp_available_inline(cpu, 0x802321E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)152, (f32)cpu->fpr[3]);   /* stfs f3,152(r26) */
label_802321E8:;
    ppc_fp_available_inline(cpu, 0x802321E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfs f4,112(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802321EC:;
    ppc_fp_available_inline(cpu, 0x802321EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)592);   /* lfs f3,592(r25) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802321F0:;
    ppc_fp_available_inline(cpu, 0x802321F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[3], cpu->fpr[0], true, true, true, &r)) cpu->fpr[0] = cpu->ps1[0] = r; }   /* fnmsubs f0, f4, f3, f0 */
label_802321F4:;
    ppc_fp_available_inline(cpu, 0x802321F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)160, (f32)cpu->fpr[0]);   /* stfs f0,160(r26) */
label_802321F8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802321F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f0,152(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802321FC:;
    ppc_fp_available_inline(cpu, 0x802321FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f3,-21712(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232200:;
    ppc_fp_available_inline(cpu, 0x80232200);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_80232204:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80232214;   /* 4, 1, 0x80232214 */
label_80232208:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232208);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lfs f0,104(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023220C:;
    ppc_fp_available_inline(cpu, 0x8023220C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_80232210:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_80232230;   /* 12, 0, 0x80232230 */
label_80232214:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232214);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f0,152(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232218:;
    ppc_fp_available_inline(cpu, 0x80232218);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f3,-21712(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023221C:;
    ppc_fp_available_inline(cpu, 0x8023221C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_80232220:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80232238;   /* 4, 0, 0x80232238 */
label_80232224:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232224);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lfs f0,104(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232228:;
    ppc_fp_available_inline(cpu, 0x80232228);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_8023222C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80232238;   /* 4, 1, 0x80232238 */
label_80232230:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232230);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232234:;
    ppc_fp_available_inline(cpu, 0x80232234);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)152, (f32)cpu->fpr[0]);   /* stfs f0,152(r26) */
label_80232238:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232238);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)160);   /* lfs f0,160(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023223C:;
    ppc_fp_available_inline(cpu, 0x8023223C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f3,-21712(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232240:;
    ppc_fp_available_inline(cpu, 0x80232240);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_80232244:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80232254;   /* 4, 1, 0x80232254 */
label_80232248:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232248);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfs f0,112(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023224C:;
    ppc_fp_available_inline(cpu, 0x8023224C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_80232250:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_80232270;   /* 12, 0, 0x80232270 */
label_80232254:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232254);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)160);   /* lfs f0,160(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232258:;
    ppc_fp_available_inline(cpu, 0x80232258);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f3,-21712(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023225C:;
    ppc_fp_available_inline(cpu, 0x8023225C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_80232260:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8023228C;   /* 4, 0, 0x8023228C */
label_80232264:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232264);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfs f0,112(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232268:;
    ppc_fp_available_inline(cpu, 0x80232268);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_8023226C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8023228C;   /* 4, 1, 0x8023228C */
label_80232270:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232270);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232274:;
    ppc_fp_available_inline(cpu, 0x80232274);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)160, (f32)cpu->fpr[0]);   /* stfs f0,160(r26) */
label_80232278:;
    goto label_8023228C;   /* b 0x8023228C */
label_8023227C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023227C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f3,-31456(r13) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232280:;
    ppc_fp_available_inline(cpu, 0x80232280);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)156);   /* lfs f0,156(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232284:;
    ppc_fp_available_inline(cpu, 0x80232284);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[3], cpu->fpr[6], cpu->fpr[0], true, true, true, &r)) cpu->fpr[0] = cpu->ps1[0] = r; }   /* fnmsubs f0, f3, f6, f0 */
label_80232288:;
    ppc_fp_available_inline(cpu, 0x80232288);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)156, (f32)cpu->fpr[0]);   /* stfs f0,156(r26) */
label_8023228C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023228C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f3,-21712(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232290:;
    ppc_fp_available_inline(cpu, 0x80232290);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f0,152(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232294:;
    ppc_fp_available_inline(cpu, 0x80232294);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], false);   /* fcmpu cr0, f3, f0 */
label_80232298:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_802322A8;   /* 4, 2, 0x802322A8 */
label_8023229C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023229C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)160);   /* lfs f0,160(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802322A0:;
    ppc_fp_available_inline(cpu, 0x802322A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], false);   /* fcmpu cr0, f3, f0 */
label_802322A4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232354;   /* 12, 2, 0x80232354 */
label_802322A8:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802322A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802322AC:;
    ppc_fp_available_inline(cpu, 0x802322AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f0,152(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802322B0:;
    ppc_fp_available_inline(cpu, 0x802322B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)160);   /* lfs f3,160(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802322B4:;
    ppc_fp_available_inline(cpu, 0x802322B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 5u, 4u, 0u);   /* fmuls f5, f4, f0 */
label_802322B8:;
    ppc_fp_available_inline(cpu, 0x802322B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802322BC:;
    ppc_fp_available_inline(cpu, 0x802322BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 4u, 3u);   /* fmuls f3, f4, f3 */
label_802322C0:;
    ppc_fp_available_inline(cpu, 0x802322C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)96, (f32)cpu->fpr[0]);   /* stfs f0,96(r1) */
label_802322C4:;
    ppc_fp_available_inline(cpu, 0x802322C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[5], false);   /* fcmpu cr0, f0, f5 */
label_802322C8:;
    ppc_fp_available_inline(cpu, 0x802322C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)92, (f32)cpu->fpr[5]);   /* stfs f5,92(r1) */
label_802322CC:;
    ppc_fp_available_inline(cpu, 0x802322CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)100, (f32)cpu->fpr[3]);   /* stfs f3,100(r1) */
label_802322D0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_802322DC;   /* 4, 2, 0x802322DC */
label_802322D4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802322D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], false);   /* fcmpu cr0, f0, f3 */
label_802322D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232354;   /* 12, 2, 0x80232354 */
label_802322DC:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802322DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21704);   /* lfs f3,-21704(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802322E0:;
    cpu->gpr[3] = cpu->gpr[1] + 92u;   /* addi r3,r1,92 */
label_802322E4:;
    ppc_fp_available_inline(cpu, 0x802322E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21700);   /* lfs f0,-21700(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802322E8:;
    ppc_fp_available_inline(cpu, 0x802322E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 3u, 29u);   /* fmuls f3, f3, f29 */
label_802322EC:;
    ppc_fp_available_inline(cpu, 0x802322EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 29u, 0u, 3u);   /* fmuls f29, f0, f3 */
label_802322F0:;
    cpu->lr = 0x802322F4u;   /* continuation of the call at 802322F0 */
    return 0x805F9940u;
label_80232354:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)48);   /* lwz r3,48(r29) */
label_80232358:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8023235C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232374;   /* 12, 2, 0x80232374 */
label_80232360:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[28] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r28, r30, 2, 0, 29 */
label_80232364:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[28]);   /* lwzx r0, r3, r28 */
label_80232368:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000004u;   /* rlwinm r0,r0,0,29,29 */
label_8023236C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_80232370:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802324C0;   /* 12, 2, 0x802324C0 */
label_80232374:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r3,24(r29) */
label_80232378:;
    cpu->gpr[28] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r28, r30, 2, 0, 29 */
label_8023237C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[28]);   /* lwzx r0, r3, r28 */
label_80232380:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000004u;   /* rlwinm r0,r0,0,29,29 */
label_80232384:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_80232388:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8023241C;   /* 4, 2, 0x8023241C */
label_8023238C:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)124);   /* lwz r0,124(r25) */
label_80232390:;
    ppc_fp_available_inline(cpu, 0x80232390);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80232394:;
    ppc_fp_available_inline(cpu, 0x80232394);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)228);   /* lfs f2,228(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80232398:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_8023239C:;
    cpu->gpr[23] = cpu->gpr[0] & 0x00000001u;   /* rlwinm r23,r0,0,31,31 */
label_802323A0:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_802323A4:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_802323A8:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_802323AC:;
    cpu->lr = 0x802323B0u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x802323B0u))
        return 0x802323B0u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_802323B0:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802323B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)176, (f32)cpu->fpr[1]);   /* stfs f1,176(r26) */
label_802323B4:;
    ppc_fp_available_inline(cpu, 0x802323B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_802323B8:;
    ppc_fp_available_inline(cpu, 0x802323B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)232);   /* lfs f2,232(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_802323BC:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_802323C0:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_802323C4:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_802323C8:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_802323CC:;
    cpu->lr = 0x802323D0u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x802323D0u))
        return 0x802323D0u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_802323D0:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802323D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)180, (f32)cpu->fpr[1]);   /* stfs f1,180(r26) */
label_802323D4:;
    ppc_fp_available_inline(cpu, 0x802323D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_802323D8:;
    ppc_fp_available_inline(cpu, 0x802323D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)236);   /* lfs f2,236(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_802323DC:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_802323E0:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_802323E4:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_802323E8:;
    cpu->gpr[3] = 2u;   /* li r3,2 */
label_802323EC:;
    cpu->lr = 0x802323F0u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x802323F0u))
        return 0x802323F0u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_802323F0:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802323F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 0u, 1u);   /* frsp f0, f1 */
label_802323F4:;
    ppc_fp_available_inline(cpu, 0x802323F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)168);   /* lfs f5,168(r24) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_802323F8:;
    ppc_fp_available_inline(cpu, 0x802323F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)176);   /* lfs f4,176(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802323FC:;
    ppc_fp_available_inline(cpu, 0x802323FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)180);   /* lfs f3,180(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232400:;
    ppc_fp_available_inline(cpu, 0x80232400);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 4u, 4u, 5u);   /* fmuls f4, f4, f5 */
label_80232404:;
    ppc_fp_available_inline(cpu, 0x80232404);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 3u, 5u);   /* fmuls f3, f3, f5 */
label_80232408:;
    ppc_fp_available_inline(cpu, 0x80232408);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 5u);   /* fmuls f0, f0, f5 */
label_8023240C:;
    ppc_fp_available_inline(cpu, 0x8023240C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)176, (f32)cpu->fpr[4]);   /* stfs f4,176(r26) */
label_80232410:;
    ppc_fp_available_inline(cpu, 0x80232410);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)180, (f32)cpu->fpr[3]);   /* stfs f3,180(r26) */
label_80232414:;
    ppc_fp_available_inline(cpu, 0x80232414);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)184, (f32)cpu->fpr[0]);   /* stfs f0,184(r26) */
label_80232418:;
    goto label_80232498;   /* b 0x80232498 */
label_8023241C:;
    cpu->downcount -= 22u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023241C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)308);   /* lfs f0,308(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232420:;
    ppc_fp_available_inline(cpu, 0x80232420);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)168);   /* lfs f7,168(r24) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_80232424:;
    ppc_fp_available_inline(cpu, 0x80232424);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80232428:;
    ppc_fp_available_inline(cpu, 0x80232428);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 6u, 0u, 7u);   /* fmuls f6, f0, f7 */
label_8023242C:;
    ppc_fp_available_inline(cpu, 0x8023242C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)176);   /* lfs f4,176(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80232430:;
    ppc_fp_available_inline(cpu, 0x80232430);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)180);   /* lfs f3,180(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232434:;
    ppc_fp_available_inline(cpu, 0x80232434);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)184);   /* lfs f0,184(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232438:;
    ppc_fp_available_inline(cpu, 0x80232438);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[6], cpu->fpr[4], true, false, false, &r)) cpu->fpr[6] = cpu->ps1[6] = r; }   /* fmadds f6, f5, f6, f4 */
label_8023243C:;
    ppc_fp_available_inline(cpu, 0x8023243C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)176, (f32)cpu->fpr[6]);   /* stfs f6,176(r26) */
label_80232440:;
    ppc_fp_available_inline(cpu, 0x80232440);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)312);   /* lfs f5,312(r25) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80232444:;
    ppc_fp_available_inline(cpu, 0x80232444);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80232448:;
    ppc_fp_available_inline(cpu, 0x80232448);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 5u, 5u, 7u);   /* fmuls f5, f5, f7 */
label_8023244C:;
    ppc_fp_available_inline(cpu, 0x8023244C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[5], cpu->fpr[3], true, false, false, &r)) cpu->fpr[5] = cpu->ps1[5] = r; }   /* fmadds f5, f4, f5, f3 */
label_80232450:;
    ppc_fp_available_inline(cpu, 0x80232450);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)180, (f32)cpu->fpr[5]);   /* stfs f5,180(r26) */
label_80232454:;
    ppc_fp_available_inline(cpu, 0x80232454);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)316);   /* lfs f4,316(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80232458:;
    ppc_fp_available_inline(cpu, 0x80232458);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f3,-31456(r13) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023245C:;
    ppc_fp_available_inline(cpu, 0x8023245C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 4u, 4u, 7u);   /* fmuls f4, f4, f7 */
label_80232460:;
    ppc_fp_available_inline(cpu, 0x80232460);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[3], cpu->fpr[4], cpu->fpr[0], true, false, false, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fmadds f3, f3, f4, f0 */
label_80232464:;
    ppc_fp_available_inline(cpu, 0x80232464);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)184, (f32)cpu->fpr[3]);   /* stfs f3,184(r26) */
label_80232468:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-31452);   /* lwz r0,-31452(r13) */
label_8023246C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80232470:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232498;   /* 12, 2, 0x80232498 */
label_80232474:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232474);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)320);   /* lfs f0,320(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232478:;
    ppc_fp_available_inline(cpu, 0x80232478);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 6u, 0u);   /* fmuls f0, f6, f0 */
label_8023247C:;
    ppc_fp_available_inline(cpu, 0x8023247C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)176, (f32)cpu->fpr[0]);   /* stfs f0,176(r26) */
label_80232480:;
    ppc_fp_available_inline(cpu, 0x80232480);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)324);   /* lfs f0,324(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232484:;
    ppc_fp_available_inline(cpu, 0x80232484);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 5u, 0u);   /* fmuls f0, f5, f0 */
label_80232488:;
    ppc_fp_available_inline(cpu, 0x80232488);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)180, (f32)cpu->fpr[0]);   /* stfs f0,180(r26) */
label_8023248C:;
    ppc_fp_available_inline(cpu, 0x8023248C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)328);   /* lfs f0,328(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232490:;
    ppc_fp_available_inline(cpu, 0x80232490);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 3u, 0u);   /* fmuls f0, f3, f0 */
label_80232494:;
    ppc_fp_available_inline(cpu, 0x80232494);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)184, (f32)cpu->fpr[0]);   /* stfs f0,184(r26) */
label_80232498:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)128);   /* lwz r0,128(r25) */
label_8023249C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_802324A0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802324C0;   /* 12, 2, 0x802324C0 */
label_802324A4:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802324A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)332);   /* lfs f3,332(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802324A8:;
    ppc_fp_available_inline(cpu, 0x802324A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)176);   /* lfs f4,176(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802324AC:;
    ppc_fp_available_inline(cpu, 0x802324AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)336);   /* lfs f0,336(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802324B0:;
    ppc_fp_available_inline(cpu, 0x802324B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 3u, 4u);   /* fmuls f3, f3, f4 */
label_802324B4:;
    ppc_fp_available_inline(cpu, 0x802324B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 4u);   /* fmuls f0, f0, f4 */
label_802324B8:;
    ppc_fp_available_inline(cpu, 0x802324B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)180, (f32)cpu->fpr[3]);   /* stfs f3,180(r26) */
label_802324BC:;
    ppc_fp_available_inline(cpu, 0x802324BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)184, (f32)cpu->fpr[0]);   /* stfs f0,184(r26) */
label_802324C0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)48);   /* lwz r3,48(r29) */
label_802324C4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_802324C8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802324DC;   /* 12, 2, 0x802324DC */
label_802324CC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[28]);   /* lwzx r0, r3, r28 */
label_802324D0:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000010u;   /* rlwinm r0,r0,0,27,27 */
label_802324D4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0010 */
label_802324D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232788;   /* 12, 2, 0x80232788 */
label_802324DC:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r4,24(r29) */
label_802324E0:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r3, r30, 2, 0, 29 */
label_802324E4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)140);   /* lwz r0,140(r25) */
label_802324E8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[3]);   /* lwzx r3, r4, r3 */
label_802324EC:;
    cpu->gpr[23] = cpu->gpr[0] & 0x00000001u;   /* rlwinm r23,r0,0,31,31 */
label_802324F0:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 28) & 0x00000001u;   /* rlwinm r0, r3, 28, 31, 31 */
label_802324F4:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 27) & 0x00000001u;   /* rlwinm r3, r3, 27, 31, 31 */
label_802324F8:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[3];   /* add. r0, r0, r3 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_802324FC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232514;   /* 12, 2, 0x80232514 */
label_80232500:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_80232504:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802325A4;   /* 12, 2, 0x802325A4 */
label_80232508:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_8023250C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232634;   /* 12, 2, 0x80232634 */
label_80232510:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_802326B4;   /* b 0x802326B4 */
label_80232514:;
    cpu->downcount -= 23u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232514);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80232518:;
    ppc_fp_available_inline(cpu, 0x80232518);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)436);   /* lfs f3,436(r25) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023251C:;
    ppc_fp_available_inline(cpu, 0x8023251C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)188);   /* lfs f0,188(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232520:;
    ppc_fp_available_inline(cpu, 0x80232520);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)192);   /* lfs f4,192(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80232524:;
    ppc_fp_available_inline(cpu, 0x80232524);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[3], cpu->fpr[0], true, false, false, &r)) cpu->fpr[7] = cpu->ps1[7] = r; }   /* fmadds f7, f5, f3, f0 */
label_80232528:;
    ppc_fp_available_inline(cpu, 0x80232528);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)196);   /* lfs f3,196(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023252C:;
    ppc_fp_available_inline(cpu, 0x8023252C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)200);   /* lfs f0,200(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232530:;
    ppc_fp_available_inline(cpu, 0x80232530);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[7]);   /* stfs f7,188(r26) */
label_80232534:;
    ppc_fp_available_inline(cpu, 0x80232534);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f6,-31456(r13) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
label_80232538:;
    ppc_fp_available_inline(cpu, 0x80232538);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)440);   /* lfs f5,440(r25) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_8023253C:;
    ppc_fp_available_inline(cpu, 0x8023253C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[6], cpu->fpr[5], cpu->fpr[4], true, false, false, &r)) cpu->fpr[6] = cpu->ps1[6] = r; }   /* fmadds f6, f6, f5, f4 */
label_80232540:;
    ppc_fp_available_inline(cpu, 0x80232540);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[6]);   /* stfs f6,192(r26) */
label_80232544:;
    ppc_fp_available_inline(cpu, 0x80232544);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80232548:;
    ppc_fp_available_inline(cpu, 0x80232548);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)444);   /* lfs f4,444(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_8023254C:;
    ppc_fp_available_inline(cpu, 0x8023254C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[4], cpu->fpr[3], true, false, false, &r)) cpu->fpr[5] = cpu->ps1[5] = r; }   /* fmadds f5, f5, f4, f3 */
label_80232550:;
    ppc_fp_available_inline(cpu, 0x80232550);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[5]);   /* stfs f5,196(r26) */
label_80232554:;
    ppc_fp_available_inline(cpu, 0x80232554);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80232558:;
    ppc_fp_available_inline(cpu, 0x80232558);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)448);   /* lfs f3,448(r25) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023255C:;
    ppc_fp_available_inline(cpu, 0x8023255C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[3], cpu->fpr[0], true, false, false, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fmadds f3, f4, f3, f0 */
label_80232560:;
    ppc_fp_available_inline(cpu, 0x80232560);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)200, (f32)cpu->fpr[3]);   /* stfs f3,200(r26) */
label_80232564:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-31452);   /* lwz r0,-31452(r13) */
label_80232568:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8023256C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802326B4;   /* 12, 2, 0x802326B4 */
label_80232570:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232570);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)452);   /* lfs f0,452(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232574:;
    ppc_fp_available_inline(cpu, 0x80232574);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 7u, 0u);   /* fmuls f0, f7, f0 */
label_80232578:;
    ppc_fp_available_inline(cpu, 0x80232578);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[0]);   /* stfs f0,188(r26) */
label_8023257C:;
    ppc_fp_available_inline(cpu, 0x8023257C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)456);   /* lfs f0,456(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232580:;
    ppc_fp_available_inline(cpu, 0x80232580);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 6u, 0u);   /* fmuls f0, f6, f0 */
label_80232584:;
    ppc_fp_available_inline(cpu, 0x80232584);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[0]);   /* stfs f0,192(r26) */
label_80232588:;
    ppc_fp_available_inline(cpu, 0x80232588);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)460);   /* lfs f0,460(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023258C:;
    ppc_fp_available_inline(cpu, 0x8023258C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 5u, 0u);   /* fmuls f0, f5, f0 */
label_80232590:;
    ppc_fp_available_inline(cpu, 0x80232590);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[0]);   /* stfs f0,196(r26) */
label_80232594:;
    ppc_fp_available_inline(cpu, 0x80232594);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)464);   /* lfs f0,464(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232598:;
    ppc_fp_available_inline(cpu, 0x80232598);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 3u, 0u);   /* fmuls f0, f3, f0 */
label_8023259C:;
    ppc_fp_available_inline(cpu, 0x8023259C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)200, (f32)cpu->fpr[0]);   /* stfs f0,200(r26) */
label_802325A0:;
    goto label_802326B4;   /* b 0x802326B4 */
label_802325A4:;
    cpu->downcount -= 18u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802325A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_802325A8:;
    ppc_fp_available_inline(cpu, 0x802325A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)436);   /* lfs f4,436(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802325AC:;
    ppc_fp_available_inline(cpu, 0x802325AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)188);   /* lfs f0,188(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802325B0:;
    ppc_fp_available_inline(cpu, 0x802325B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)192);   /* lfs f3,192(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802325B4:;
    ppc_fp_available_inline(cpu, 0x802325B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[4], cpu->fpr[0], true, false, false, &r)) cpu->fpr[6] = cpu->ps1[6] = r; }   /* fmadds f6, f5, f4, f0 */
label_802325B8:;
    ppc_fp_available_inline(cpu, 0x802325B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)196);   /* lfs f0,196(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802325BC:;
    ppc_fp_available_inline(cpu, 0x802325BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[6]);   /* stfs f6,188(r26) */
label_802325C0:;
    ppc_fp_available_inline(cpu, 0x802325C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_802325C4:;
    ppc_fp_available_inline(cpu, 0x802325C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)440);   /* lfs f4,440(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802325C8:;
    ppc_fp_available_inline(cpu, 0x802325C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[4], cpu->fpr[3], true, false, false, &r)) cpu->fpr[5] = cpu->ps1[5] = r; }   /* fmadds f5, f5, f4, f3 */
label_802325CC:;
    ppc_fp_available_inline(cpu, 0x802325CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[5]);   /* stfs f5,192(r26) */
label_802325D0:;
    ppc_fp_available_inline(cpu, 0x802325D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802325D4:;
    ppc_fp_available_inline(cpu, 0x802325D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)444);   /* lfs f3,444(r25) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802325D8:;
    ppc_fp_available_inline(cpu, 0x802325D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[3], cpu->fpr[0], true, false, false, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fmadds f3, f4, f3, f0 */
label_802325DC:;
    ppc_fp_available_inline(cpu, 0x802325DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[3]);   /* stfs f3,196(r26) */
label_802325E0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-31452);   /* lwz r0,-31452(r13) */
label_802325E4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_802325E8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232610;   /* 12, 2, 0x80232610 */
label_802325EC:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802325EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)452);   /* lfs f0,452(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802325F0:;
    ppc_fp_available_inline(cpu, 0x802325F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 6u, 0u);   /* fmuls f0, f6, f0 */
label_802325F4:;
    ppc_fp_available_inline(cpu, 0x802325F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[0]);   /* stfs f0,188(r26) */
label_802325F8:;
    ppc_fp_available_inline(cpu, 0x802325F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)456);   /* lfs f0,456(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802325FC:;
    ppc_fp_available_inline(cpu, 0x802325FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 5u, 0u);   /* fmuls f0, f5, f0 */
label_80232600:;
    ppc_fp_available_inline(cpu, 0x80232600);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[0]);   /* stfs f0,192(r26) */
label_80232604:;
    ppc_fp_available_inline(cpu, 0x80232604);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)460);   /* lfs f0,460(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232608:;
    ppc_fp_available_inline(cpu, 0x80232608);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 3u, 0u);   /* fmuls f0, f3, f0 */
label_8023260C:;
    ppc_fp_available_inline(cpu, 0x8023260C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[0]);   /* stfs f0,196(r26) */
label_80232610:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232610);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80232614:;
    ppc_fp_available_inline(cpu, 0x80232614);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)252);   /* lfs f2,252(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80232618:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_8023261C:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80232620:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80232624:;
    cpu->gpr[3] = 6u;   /* li r3,6 */
label_80232628:;
    cpu->lr = 0x8023262Cu;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8023262Cu))
        return 0x8023262Cu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8023262C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023262C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)200, (f32)cpu->fpr[1]);   /* stfs f1,200(r26) */
label_80232630:;
    goto label_802326B4;   /* b 0x802326B4 */
label_80232634:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232634);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80232638:;
    ppc_fp_available_inline(cpu, 0x80232638);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)252);   /* lfs f2,252(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8023263C:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80232640:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80232644:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80232648:;
    cpu->gpr[3] = 6u;   /* li r3,6 */
label_8023264C:;
    cpu->lr = 0x80232650u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80232650u))
        return 0x80232650u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80232650:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232650);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)200, (f32)cpu->fpr[1]);   /* stfs f1,200(r26) */
label_80232654:;
    ppc_fp_available_inline(cpu, 0x80232654);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80232658:;
    ppc_fp_available_inline(cpu, 0x80232658);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)240);   /* lfs f2,240(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8023265C:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80232660:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80232664:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80232668:;
    cpu->gpr[3] = 3u;   /* li r3,3 */
label_8023266C:;
    cpu->lr = 0x80232670u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80232670u))
        return 0x80232670u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80232670:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232670);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[1]);   /* stfs f1,188(r26) */
label_80232674:;
    ppc_fp_available_inline(cpu, 0x80232674);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80232678:;
    ppc_fp_available_inline(cpu, 0x80232678);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)244);   /* lfs f2,244(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8023267C:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80232680:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80232684:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80232688:;
    cpu->gpr[3] = 4u;   /* li r3,4 */
label_8023268C:;
    cpu->lr = 0x80232690u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80232690u))
        return 0x80232690u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80232690:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232690);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[1]);   /* stfs f1,192(r26) */
label_80232694:;
    ppc_fp_available_inline(cpu, 0x80232694);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80232698:;
    ppc_fp_available_inline(cpu, 0x80232698);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)248);   /* lfs f2,248(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8023269C:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_802326A0:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_802326A4:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_802326A8:;
    cpu->gpr[3] = 5u;   /* li r3,5 */
label_802326AC:;
    cpu->lr = 0x802326B0u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x802326B0u))
        return 0x802326B0u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_802326B0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802326B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[1]);   /* stfs f1,196(r26) */
label_802326B4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)144);   /* lwz r0,144(r25) */
label_802326B8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_802326BC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802326DC;   /* 12, 2, 0x802326DC */
label_802326C0:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802326C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)348);   /* lfs f3,348(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802326C4:;
    ppc_fp_available_inline(cpu, 0x802326C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)188);   /* lfs f4,188(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802326C8:;
    ppc_fp_available_inline(cpu, 0x802326C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)352);   /* lfs f0,352(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802326CC:;
    ppc_fp_available_inline(cpu, 0x802326CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 3u, 4u);   /* fmuls f3, f3, f4 */
label_802326D0:;
    ppc_fp_available_inline(cpu, 0x802326D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 4u);   /* fmuls f0, f0, f4 */
label_802326D4:;
    ppc_fp_available_inline(cpu, 0x802326D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[3]);   /* stfs f3,192(r26) */
label_802326D8:;
    ppc_fp_available_inline(cpu, 0x802326D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[0]);   /* stfs f0,196(r26) */
label_802326DC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)76);   /* lwz r0,76(r25) */
label_802326E0:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm. r0,r0,0,30,30 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_802326E4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80232788;   /* 4, 2, 0x80232788 */
label_802326E8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802326E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)188);   /* lfs f3,188(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802326EC:;
    ppc_fp_available_inline(cpu, 0x802326EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802326F0:;
    ppc_fp_available_inline(cpu, 0x802326F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_802326F4:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80232700;   /* 4, 0, 0x80232700 */
label_802326F8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802326F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[0]);   /* stfs f0,188(r26) */
label_802326FC:;
    goto label_80232710;   /* b 0x80232710 */
label_80232700:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232700);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21708);   /* lfs f0,-21708(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232704:;
    ppc_fp_available_inline(cpu, 0x80232704);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_80232708:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80232710;   /* 4, 1, 0x80232710 */
label_8023270C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023270C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[0]);   /* stfs f0,188(r26) */
label_80232710:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232710);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)192);   /* lfs f3,192(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232714:;
    ppc_fp_available_inline(cpu, 0x80232714);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232718:;
    ppc_fp_available_inline(cpu, 0x80232718);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_8023271C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80232728;   /* 4, 0, 0x80232728 */
label_80232720:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232720);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[0]);   /* stfs f0,192(r26) */
label_80232724:;
    goto label_80232738;   /* b 0x80232738 */
label_80232728:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232728);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21708);   /* lfs f0,-21708(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023272C:;
    ppc_fp_available_inline(cpu, 0x8023272C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_80232730:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80232738;   /* 4, 1, 0x80232738 */
label_80232734:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232734);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[0]);   /* stfs f0,192(r26) */
label_80232738:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232738);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)196);   /* lfs f3,196(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023273C:;
    ppc_fp_available_inline(cpu, 0x8023273C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232740:;
    ppc_fp_available_inline(cpu, 0x80232740);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_80232744:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80232750;   /* 4, 0, 0x80232750 */
label_80232748:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232748);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[0]);   /* stfs f0,196(r26) */
label_8023274C:;
    goto label_80232760;   /* b 0x80232760 */
label_80232750:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232750);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21708);   /* lfs f0,-21708(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232754:;
    ppc_fp_available_inline(cpu, 0x80232754);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_80232758:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80232760;   /* 4, 1, 0x80232760 */
label_8023275C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023275C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[0]);   /* stfs f0,196(r26) */
label_80232760:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232760);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)200);   /* lfs f3,200(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232764:;
    ppc_fp_available_inline(cpu, 0x80232764);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232768:;
    ppc_fp_available_inline(cpu, 0x80232768);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_8023276C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80232778;   /* 4, 0, 0x80232778 */
label_80232770:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232770);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)200, (f32)cpu->fpr[0]);   /* stfs f0,200(r26) */
label_80232774:;
    goto label_80232788;   /* b 0x80232788 */
label_80232778:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232778);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21708);   /* lfs f0,-21708(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023277C:;
    ppc_fp_available_inline(cpu, 0x8023277C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_80232780:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80232788;   /* 4, 1, 0x80232788 */
label_80232784:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232784);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)200, (f32)cpu->fpr[0]);   /* stfs f0,200(r26) */
label_80232788:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r3,24(r29) */
label_8023278C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r30, 2, 0, 29 */
label_80232790:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lwzx r0, r3, r0 */
label_80232794:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000100u;   /* rlwinm r0,r0,0,23,23 */
label_80232798:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(256u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0100 */
label_8023279C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_802327E0;   /* 4, 2, 0x802327E0 */
label_802327A0:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802327A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_802327A4:;
    ppc_fp_available_inline(cpu, 0x802327A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f2,-21712(r2) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_802327A8:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_802327AC:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_802327B0:;
    cpu->gpr[3] = 10u;   /* li r3,10 */
label_802327B4:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_802327B8:;
    cpu->lr = 0x802327BCu;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x802327BCu))
        return 0x802327BCu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_802327BC:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802327BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)220, (f32)cpu->fpr[1]);   /* stfs f1,220(r26) */
label_802327C0:;
    ppc_fp_available_inline(cpu, 0x802327C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_802327C4:;
    ppc_fp_available_inline(cpu, 0x802327C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f2,-21712(r2) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_802327C8:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_802327CC:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_802327D0:;
    cpu->gpr[3] = 11u;   /* li r3,11 */
label_802327D4:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_802327D8:;
    cpu->lr = 0x802327DCu;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x802327DCu))
        return 0x802327DCu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_802327DC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802327DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)224, (f32)cpu->fpr[1]);   /* stfs f1,224(r26) */
label_802327E0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)76);   /* lwz r0,76(r25) */
label_802327E4:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00020000u;   /* rlwinm. r0,r0,0,14,14 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_802327E8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8023280C;   /* 12, 2, 0x8023280C */
label_802327EC:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802327EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)176);   /* lfs f3,176(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802327F0:;
    ppc_fp_available_inline(cpu, 0x802327F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)164);   /* lfs f0,164(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802327F4:;
    ppc_fp_available_inline(cpu, 0x802327F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)128, false, 0u, false, 0x802327F4u);   /* psq_l f1, 128(r26), 0, 0 */
label_802327F8:;
    ppc_fp_available_inline(cpu, 0x802327F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)136);   /* lfs f2,136(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_802327FC:;
    ppc_fp_available_inline(cpu, 0x802327FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)404, false, 0u, false, 0x802327FCu);   /* psq_st f1, 404(r26), 0, 0 */
label_80232800:;
    ppc_fp_available_inline(cpu, 0x80232800);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)412, (f32)cpu->fpr[2]);   /* stfs f2,412(r26) */
label_80232804:;
    ppc_fp_available_inline(cpu, 0x80232804);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)416, (f32)cpu->fpr[0]);   /* stfs f0,416(r26) */
label_80232808:;
    ppc_fp_available_inline(cpu, 0x80232808);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)420, (f32)cpu->fpr[3]);   /* stfs f3,420(r26) */
label_8023280C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)76);   /* lwz r0,76(r25) */
label_80232810:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000800u;   /* rlwinm. r0,r0,0,20,20 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80232814:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802328A8;   /* 12, 2, 0x802328A8 */
label_80232818:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232818);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)128);   /* lfs f3,128(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023281C:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80232820:;
    ppc_fp_available_inline(cpu, 0x80232820);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)0);   /* lfs f0,0(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232824:;
    ppc_fp_available_inline(cpu, 0x80232824);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], false);   /* fcmpu cr0, f3, f0 */
label_80232828:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80232850;   /* 4, 2, 0x80232850 */
label_8023282C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023282C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)132);   /* lfs f3,132(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232830:;
    ppc_fp_available_inline(cpu, 0x80232830);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lfs f0,4(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232834:;
    ppc_fp_available_inline(cpu, 0x80232834);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], false);   /* fcmpu cr0, f3, f0 */
label_80232838:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80232850;   /* 4, 2, 0x80232850 */
label_8023283C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023283C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)136);   /* lfs f3,136(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232840:;
    ppc_fp_available_inline(cpu, 0x80232840);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lfs f0,8(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232844:;
    ppc_fp_available_inline(cpu, 0x80232844);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], false);   /* fcmpu cr0, f3, f0 */
label_80232848:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80232850;   /* 4, 2, 0x80232850 */
label_8023284C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_80232850:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[0] ? (u32)__builtin_clz(cpu->gpr[0]) : 32u;   /* cntlzw r0, r0 */
label_80232854:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm. r0, r0, 27, 5, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80232858:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802328A8;   /* 12, 2, 0x802328A8 */
label_8023285C:;
    cpu->downcount -= 19u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023285C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)136);   /* lfs f3,136(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232860:;
    cpu->gpr[3] = cpu->gpr[26] + 372u;   /* addi r3,r26,372 */
label_80232864:;
    ppc_fp_available_inline(cpu, 0x80232864);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lfs f0,8(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232868:;
    cpu->gpr[5] = cpu->gpr[1] + 8u;   /* addi r5,r1,8 */
label_8023286C:;
    ppc_fp_available_inline(cpu, 0x8023286C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)132);   /* lfs f5,132(r26) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80232870:;
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
label_80232874:;
    ppc_fp_available_inline(cpu, 0x80232874);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 2u, 3u, 0u);   /* fsubs f2, f3, f0 */
label_80232878:;
    ppc_fp_available_inline(cpu, 0x80232878);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lfs f4,4(r27) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_8023287C:;
    ppc_fp_available_inline(cpu, 0x8023287C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)128);   /* lfs f3,128(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232880:;
    ppc_fp_available_inline(cpu, 0x80232880);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)0);   /* lfs f0,0(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232884:;
    ppc_fp_available_inline(cpu, 0x80232884);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 4u, 5u, 4u);   /* fsubs f4, f5, f4 */
label_80232888:;
    ppc_fp_available_inline(cpu, 0x80232888);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[2]);   /* stfs f2,16(r1) */
label_8023288C:;
    ppc_fp_available_inline(cpu, 0x8023288C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 3u, 0u);   /* fsubs f0, f3, f0 */
label_80232890:;
    ppc_fp_available_inline(cpu, 0x80232890);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)12, (f32)cpu->fpr[4]);   /* stfs f4,12(r1) */
label_80232894:;
    ppc_fp_available_inline(cpu, 0x80232894);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)8, (f32)cpu->fpr[0]);   /* stfs f0,8(r1) */
label_80232898:;
    ppc_fp_available_inline(cpu, 0x80232898);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x80232898u);   /* psq_l f1, 0(r5), 0, 0 */
label_8023289C:;
    ppc_fp_available_inline(cpu, 0x8023289C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8023289Cu);   /* psq_st f1, 0(r3), 0, 0 */
label_802328A0:;
    ppc_fp_available_inline(cpu, 0x802328A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)380, (f32)cpu->fpr[2]);   /* stfs f2,380(r26) */
label_802328A4:;
    cpu->lr = 0x802328A8u;   /* continuation of the call at 802328A4 */
    return 0x805F98D0u;
label_802328A8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_802328AC:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 208u;   /* addi r11,r1,208 */
label_802328B0:;
    ppc_fp_available_inline(cpu, 0x802328B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)248, false, 0u, false, 0x802328B0u);   /* psq_l f31, 248(r1), 0, 0 */
label_802328B4:;
    ppc_fp_available_inline(cpu, 0x802328B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)240);   /* lfd f31,240(r1) */
label_802328B8:;
    ppc_fp_available_inline(cpu, 0x802328B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)232, false, 0u, false, 0x802328B8u);   /* psq_l f30, 232(r1), 0, 0 */
label_802328BC:;
    ppc_fp_available_inline(cpu, 0x802328BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)224);   /* lfd f30,224(r1) */
label_802328C0:;
    ppc_fp_available_inline(cpu, 0x802328C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)216, false, 0u, false, 0x802328C0u);   /* psq_l f29, 216(r1), 0, 0 */
label_802328C4:;
    ppc_fp_available_inline(cpu, 0x802328C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)208);   /* lfd f29,208(r1) */
label_802328C8:;
    cpu->lr = 0x802328CCu;   /* continuation of the call at 802328C8 */
    return 0x80695EE8u;
}

u32 tls_native_fn_80231A3C(CPUState* cpu) {
    goto label_80231A3C;   /* the region is a graph: enter at the row's pc */
label_80231A3C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[26] + (u32)(s32)36, cpu->gpr[3]);   /* stw r3,36(r26) */
label_80231A40:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[23]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r23, 0 */
label_80231A44:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231A50;   /* 12, 2, 0x80231A50 */
label_80231A48:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80231A4C:;
    goto label_802328AC;   /* b 0x802328AC */
label_80231A50:;
    cpu->downcount -= 35u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231A50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)24);   /* lfs f3,24(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231A54:;
    cpu->gpr[3] = 0x1A6D0000u;   /* lis r3,6765 */
label_80231A58:;
    ppc_fp_available_inline(cpu, 0x80231A58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)20);   /* lfs f0,20(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231A5C:;
    cpu->gpr[3] = cpu->gpr[3] + 423u;   /* addi r3,r3,423 */
label_80231A60:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)188);   /* lwz r29,188(r24) */
label_80231A64:;
    ppc_fp_available_inline(cpu, 0x80231A64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 30u, 3u, 0u);   /* fdivs f30, f3, f0 */
label_80231A68:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)4);   /* lwz r0,4(r29) */
label_80231A6C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)48);   /* lwz r4,48(r29) */
label_80231A70:;
    cpu->gpr[0] = cpu->gpr[25] - cpu->gpr[0];   /* subf r0, r0, r25 */
label_80231A74:;
    cpu->gpr[0] = (u32)(((s64)(s32)cpu->gpr[3] * (s64)(s32)cpu->gpr[0]) >> 32);   /* mulhw r0, r3, r0 */
label_80231A78:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80231A7C:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[0] = (u32)((s32)value >> 6u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 6u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r0, 6 */
label_80231A80:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r3, r0, 1, 31, 31 */
label_80231A84:;
    cpu->gpr[30] = cpu->gpr[0] + cpu->gpr[3];   /* add r30, r0, r3 */
label_80231A88:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231AA0;   /* 12, 2, 0x80231AA0 */
label_80231A8C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r30, 2, 0, 29 */
label_80231A90:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[0]);   /* lwzx r0, r4, r0 */
label_80231A94:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm r0,r0,0,30,30 */
label_80231A98:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_80231A9C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231BB8;   /* 12, 2, 0x80231BB8 */
label_80231AA0:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r3,24(r29) */
label_80231AA4:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r30, 2, 0, 29 */
label_80231AA8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lwzx r0, r3, r0 */
label_80231AAC:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm r0,r0,0,30,30 */
label_80231AB0:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_80231AB4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80231B24;   /* 4, 2, 0x80231B24 */
label_80231AB8:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)116);   /* lwz r0,116(r25) */
label_80231ABC:;
    ppc_fp_available_inline(cpu, 0x80231ABC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80231AC0:;
    ppc_fp_available_inline(cpu, 0x80231AC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)288);   /* lfs f2,288(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80231AC4:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80231AC8:;
    cpu->gpr[31] = cpu->gpr[0] & 0x00000001u;   /* rlwinm r31,r0,0,31,31 */
label_80231ACC:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80231AD0:;
    cpu->gpr[6] = cpu->gpr[31];   /* or r6, r31, r31 */
label_80231AD4:;
    cpu->gpr[3] = 15u;   /* li r3,15 */
label_80231AD8:;
    cpu->lr = 0x80231ADCu;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80231ADCu))
        return 0x80231ADCu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80231ADC:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231ADC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)164, (f32)cpu->fpr[1]);   /* stfs f1,164(r26) */
label_80231AE0:;
    ppc_fp_available_inline(cpu, 0x80231AE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80231AE4:;
    ppc_fp_available_inline(cpu, 0x80231AE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)292);   /* lfs f2,292(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80231AE8:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80231AEC:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80231AF0:;
    cpu->gpr[6] = cpu->gpr[31];   /* or r6, r31, r31 */
label_80231AF4:;
    cpu->gpr[3] = 16u;   /* li r3,16 */
label_80231AF8:;
    cpu->lr = 0x80231AFCu;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80231AFCu))
        return 0x80231AFCu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80231AFC:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231AFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)168, (f32)cpu->fpr[1]);   /* stfs f1,168(r26) */
label_80231B00:;
    ppc_fp_available_inline(cpu, 0x80231B00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80231B04:;
    ppc_fp_available_inline(cpu, 0x80231B04);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)296);   /* lfs f2,296(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80231B08:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80231B0C:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80231B10:;
    cpu->gpr[6] = cpu->gpr[31];   /* or r6, r31, r31 */
label_80231B14:;
    cpu->gpr[3] = 17u;   /* li r3,17 */
label_80231B18:;
    cpu->lr = 0x80231B1Cu;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80231B1Cu))
        return 0x80231B1Cu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80231B1C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231B1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)172, (f32)cpu->fpr[1]);   /* stfs f1,172(r26) */
label_80231B20:;
    goto label_80231B84;   /* b 0x80231B84 */
label_80231B24:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)76);   /* lwz r0,76(r25) */
label_80231B28:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000001u;   /* rlwinm. r0,r0,0,31,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80231B2C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80231B48;   /* 4, 2, 0x80231B48 */
label_80231B30:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231B30);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231B34:;
    ppc_fp_available_inline(cpu, 0x80231B34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)256);   /* lfs f3,256(r25) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231B38:;
    ppc_fp_available_inline(cpu, 0x80231B38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)172);   /* lfs f0,172(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231B3C:;
    ppc_fp_available_inline(cpu, 0x80231B3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[3], cpu->fpr[0], true, false, false, &r)) cpu->fpr[0] = cpu->ps1[0] = r; }   /* fmadds f0, f4, f3, f0 */
label_80231B40:;
    ppc_fp_available_inline(cpu, 0x80231B40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)172, (f32)cpu->fpr[0]);   /* stfs f0,172(r26) */
label_80231B44:;
    goto label_80231B84;   /* b 0x80231B84 */
label_80231B48:;
    cpu->downcount -= 15u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231B48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80231B4C:;
    ppc_fp_available_inline(cpu, 0x80231B4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)248);   /* lfs f4,248(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231B50:;
    ppc_fp_available_inline(cpu, 0x80231B50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)164);   /* lfs f0,164(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231B54:;
    ppc_fp_available_inline(cpu, 0x80231B54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)168);   /* lfs f3,168(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231B58:;
    ppc_fp_available_inline(cpu, 0x80231B58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[4], cpu->fpr[0], true, false, false, &r)) cpu->fpr[4] = cpu->ps1[4] = r; }   /* fmadds f4, f5, f4, f0 */
label_80231B5C:;
    ppc_fp_available_inline(cpu, 0x80231B5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)172);   /* lfs f0,172(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231B60:;
    ppc_fp_available_inline(cpu, 0x80231B60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)164, (f32)cpu->fpr[4]);   /* stfs f4,164(r26) */
label_80231B64:;
    ppc_fp_available_inline(cpu, 0x80231B64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80231B68:;
    ppc_fp_available_inline(cpu, 0x80231B68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)252);   /* lfs f4,252(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231B6C:;
    ppc_fp_available_inline(cpu, 0x80231B6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[4], cpu->fpr[3], true, false, false, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fmadds f3, f5, f4, f3 */
label_80231B70:;
    ppc_fp_available_inline(cpu, 0x80231B70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)168, (f32)cpu->fpr[3]);   /* stfs f3,168(r26) */
label_80231B74:;
    ppc_fp_available_inline(cpu, 0x80231B74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231B78:;
    ppc_fp_available_inline(cpu, 0x80231B78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)256);   /* lfs f3,256(r25) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231B7C:;
    ppc_fp_available_inline(cpu, 0x80231B7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[3], cpu->fpr[0], true, false, false, &r)) cpu->fpr[0] = cpu->ps1[0] = r; }   /* fmadds f0, f4, f3, f0 */
label_80231B80:;
    ppc_fp_available_inline(cpu, 0x80231B80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)172, (f32)cpu->fpr[0]);   /* stfs f0,172(r26) */
label_80231B84:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)76);   /* lwz r0,76(r25) */
label_80231B88:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000001u;   /* rlwinm. r0,r0,0,31,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80231B8C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231BB8;   /* 12, 2, 0x80231BB8 */
label_80231B90:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)120);   /* lwz r0,120(r25) */
label_80231B94:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80231B98:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231BB8;   /* 12, 2, 0x80231BB8 */
label_80231B9C:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231B9C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)324);   /* lfs f3,324(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231BA0:;
    ppc_fp_available_inline(cpu, 0x80231BA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)164);   /* lfs f4,164(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231BA4:;
    ppc_fp_available_inline(cpu, 0x80231BA4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)328);   /* lfs f0,328(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231BA8:;
    ppc_fp_available_inline(cpu, 0x80231BA8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 3u, 4u);   /* fmuls f3, f3, f4 */
label_80231BAC:;
    ppc_fp_available_inline(cpu, 0x80231BAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 4u);   /* fmuls f0, f0, f4 */
label_80231BB0:;
    ppc_fp_available_inline(cpu, 0x80231BB0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)168, (f32)cpu->fpr[3]);   /* stfs f3,168(r26) */
label_80231BB4:;
    ppc_fp_available_inline(cpu, 0x80231BB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)172, (f32)cpu->fpr[0]);   /* stfs f0,172(r26) */
label_80231BB8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231BB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f3,-21712(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231BBC:;
    ppc_fp_available_inline(cpu, 0x80231BBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f0,152(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231BC0:;
    ppc_fp_available_inline(cpu, 0x80231BC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], false);   /* fcmpu cr0, f3, f0 */
label_80231BC4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80231BE0;   /* 4, 2, 0x80231BE0 */
label_80231BC8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231BC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)156);   /* lfs f0,156(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231BCC:;
    ppc_fp_available_inline(cpu, 0x80231BCC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], false);   /* fcmpu cr0, f3, f0 */
label_80231BD0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80231BE0;   /* 4, 2, 0x80231BE0 */
label_80231BD4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231BD4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)160);   /* lfs f0,160(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231BD8:;
    ppc_fp_available_inline(cpu, 0x80231BD8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], false);   /* fcmpu cr0, f3, f0 */
label_80231BDC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231C1C;   /* 12, 2, 0x80231C1C */
label_80231BE0:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231BE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)152, false, 0u, false, 0x80231BE0u);   /* psq_l f1, 152(r26), 0, 0 */
label_80231BE4:;
    cpu->gpr[31] = cpu->gpr[1] + 80u;   /* addi r31,r1,80 */
label_80231BE8:;
    ppc_fp_available_inline(cpu, 0x80231BE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)160);   /* lfs f2,160(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80231BEC:;
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
label_80231BF0:;
    ppc_fp_available_inline(cpu, 0x80231BF0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)88, (f32)cpu->fpr[2]);   /* stfs f2,88(r1) */
label_80231BF4:;
    cpu->gpr[5] = cpu->gpr[31];   /* or r5, r31, r31 */
label_80231BF8:;
    cpu->gpr[3] = cpu->gpr[26] + 56u;   /* addi r3,r26,56 */
label_80231BFC:;
    ppc_fp_available_inline(cpu, 0x80231BFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)0, false, 0u, false, 0x80231BFCu);   /* psq_st f1, 0(r31), 0, 0 */
label_80231C00:;
    cpu->lr = 0x80231C04u;   /* continuation of the call at 80231C00 */
    return 0x805F93C0u;
label_80231C1C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231C1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)136, (f32)cpu->fpr[3]);   /* stfs f3,136(r1) */
label_80231C20:;
    ppc_fp_available_inline(cpu, 0x80231C20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)132, (f32)cpu->fpr[3]);   /* stfs f3,132(r1) */
label_80231C24:;
    ppc_fp_available_inline(cpu, 0x80231C24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)128, (f32)cpu->fpr[3]);   /* stfs f3,128(r1) */
label_80231C28:;
    cpu->downcount -= 41u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231C28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lfs f5,128(r1) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80231C2C:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_80231C30:;
    ppc_fp_available_inline(cpu, 0x80231C30);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)208);   /* lfs f4,208(r24) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231C34:;
    ppc_fp_available_inline(cpu, 0x80231C34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lfs f3,132(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231C38:;
    ppc_fp_available_inline(cpu, 0x80231C38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 10u, 5u, 4u);   /* fadds f10, f5, f4 */
label_80231C3C:;
    ppc_fp_available_inline(cpu, 0x80231C3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)212);   /* lfs f0,212(r24) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231C40:;
    ppc_fp_available_inline(cpu, 0x80231C40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80231C44:;
    ppc_fp_available_inline(cpu, 0x80231C44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 9u, 3u, 0u);   /* fadds f9, f3, f0 */
label_80231C48:;
    ppc_fp_available_inline(cpu, 0x80231C48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)136);   /* lfs f4,136(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231C4C:;
    ppc_fp_available_inline(cpu, 0x80231C4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)216);   /* lfs f3,216(r24) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231C50:;
    ppc_fp_available_inline(cpu, 0x80231C50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 11u, 10u, 5u);   /* fmuls f11, f10, f5 */
label_80231C54:;
    ppc_fp_available_inline(cpu, 0x80231C54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)140);   /* lfs f0,140(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231C58:;
    ppc_fp_available_inline(cpu, 0x80231C58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 8u, 4u, 3u);   /* fadds f8, f4, f3 */
label_80231C5C:;
    ppc_fp_available_inline(cpu, 0x80231C5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 12u, 9u, 5u);   /* fmuls f12, f9, f5 */
label_80231C60:;
    ppc_fp_available_inline(cpu, 0x80231C60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)144);   /* lfs f3,144(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231C64:;
    ppc_fp_available_inline(cpu, 0x80231C64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 7u, 0u, 11u);   /* fadds f7, f0, f11 */
label_80231C68:;
    ppc_fp_available_inline(cpu, 0x80231C68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 13u, 8u, 5u);   /* fmuls f13, f8, f5 */
label_80231C6C:;
    ppc_fp_available_inline(cpu, 0x80231C6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)116, false, 0u, false, 0x80231C6Cu);   /* psq_l f1, 116(r26), 0, 0 */
label_80231C70:;
    ppc_fp_available_inline(cpu, 0x80231C70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)148);   /* lfs f0,148(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231C74:;
    ppc_fp_available_inline(cpu, 0x80231C74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 6u, 3u, 12u);   /* fadds f6, f3, f12 */
label_80231C78:;
    ppc_fp_available_inline(cpu, 0x80231C78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)128, false, 0u, false, 0x80231C78u);   /* psq_st f1, 128(r26), 0, 0 */
label_80231C7C:;
    ppc_fp_available_inline(cpu, 0x80231C7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 5u, 0u, 13u);   /* fadds f5, f0, f13 */
label_80231C80:;
    ppc_fp_available_inline(cpu, 0x80231C80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)128);   /* lfs f3,128(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231C84:;
    ppc_fp_available_inline(cpu, 0x80231C84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)124);   /* lfs f2,124(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80231C88:;
    ppc_fp_available_inline(cpu, 0x80231C88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 4u, 3u, 7u);   /* fadds f4, f3, f7 */
label_80231C8C:;
    ppc_fp_available_inline(cpu, 0x80231C8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)132);   /* lfs f0,132(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231C90:;
    ppc_fp_available_inline(cpu, 0x80231C90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)128, (f32)cpu->fpr[10]);   /* stfs f10,128(r1) */
label_80231C94:;
    ppc_fp_available_inline(cpu, 0x80231C94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 3u, 0u, 6u);   /* fadds f3, f0, f6 */
label_80231C98:;
    ppc_fp_available_inline(cpu, 0x80231C98);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 2u, 5u);   /* fadds f0, f2, f5 */
label_80231C9C:;
    ppc_fp_available_inline(cpu, 0x80231C9C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)132, (f32)cpu->fpr[9]);   /* stfs f9,132(r1) */
label_80231CA0:;
    ppc_fp_available_inline(cpu, 0x80231CA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)136, (f32)cpu->fpr[8]);   /* stfs f8,136(r1) */
label_80231CA4:;
    ppc_fp_available_inline(cpu, 0x80231CA4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)68, (f32)cpu->fpr[11]);   /* stfs f11,68(r1) */
label_80231CA8:;
    ppc_fp_available_inline(cpu, 0x80231CA8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)72, (f32)cpu->fpr[12]);   /* stfs f12,72(r1) */
label_80231CAC:;
    ppc_fp_available_inline(cpu, 0x80231CAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)76, (f32)cpu->fpr[13]);   /* stfs f13,76(r1) */
label_80231CB0:;
    ppc_fp_available_inline(cpu, 0x80231CB0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)140, (f32)cpu->fpr[7]);   /* stfs f7,140(r26) */
label_80231CB4:;
    ppc_fp_available_inline(cpu, 0x80231CB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)144, (f32)cpu->fpr[6]);   /* stfs f6,144(r26) */
label_80231CB8:;
    ppc_fp_available_inline(cpu, 0x80231CB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)148, (f32)cpu->fpr[5]);   /* stfs f5,148(r26) */
label_80231CBC:;
    ppc_fp_available_inline(cpu, 0x80231CBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)128, (f32)cpu->fpr[4]);   /* stfs f4,128(r26) */
label_80231CC0:;
    ppc_fp_available_inline(cpu, 0x80231CC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)132, (f32)cpu->fpr[3]);   /* stfs f3,132(r26) */
label_80231CC4:;
    ppc_fp_available_inline(cpu, 0x80231CC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)136, (f32)cpu->fpr[0]);   /* stfs f0,136(r26) */
label_80231CC8:;
    cpu->lr = 0x80231CCCu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x80231508u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x80231508u, &tls_cyc);   /* in-block call 0x80231508 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80231CCCu))
        return 0x80231CCCu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80231CCC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)48);   /* lwz r3,48(r29) */
label_80231CD0:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80231CD4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231CEC;   /* 12, 2, 0x80231CEC */
label_80231CD8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[31] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r31, r30, 2, 0, 29 */
label_80231CDC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[31]);   /* lwzx r0, r3, r31 */
label_80231CE0:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000020u;   /* rlwinm r0,r0,0,26,26 */
label_80231CE4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(32u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0020 */
label_80231CE8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231D68;   /* 12, 2, 0x80231D68 */
label_80231CEC:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r3,24(r29) */
label_80231CF0:;
    cpu->gpr[31] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r31, r30, 2, 0, 29 */
label_80231CF4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[31]);   /* lwzx r0, r3, r31 */
label_80231CF8:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000040u;   /* rlwinm r0,r0,0,25,25 */
label_80231CFC:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(64u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0040 */
label_80231D00:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80231D34;   /* 4, 2, 0x80231D34 */
label_80231D04:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231D04);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80231D08:;
    ppc_fp_available_inline(cpu, 0x80231D08);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)300);   /* lfs f2,300(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80231D0C:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80231D10:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80231D14:;
    cpu->gpr[3] = 18u;   /* li r3,18 */
label_80231D18:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_80231D1C:;
    cpu->lr = 0x80231D20u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80231D20u))
        return 0x80231D20u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80231D20:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231D20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 3u, 1u);   /* frsp f3, f1 */
label_80231D24:;
    ppc_fp_available_inline(cpu, 0x80231D24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)168);   /* lfs f0,168(r24) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231D28:;
    ppc_fp_available_inline(cpu, 0x80231D28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 3u, 0u);   /* fmuls f0, f3, f0 */
label_80231D2C:;
    ppc_fp_available_inline(cpu, 0x80231D2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)204, (f32)cpu->fpr[0]);   /* stfs f0,204(r26) */
label_80231D30:;
    goto label_80231D68;   /* b 0x80231D68 */
label_80231D34:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231D34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)492);   /* lfs f4,492(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231D38:;
    ppc_fp_available_inline(cpu, 0x80231D38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)168);   /* lfs f0,168(r24) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231D3C:;
    ppc_fp_available_inline(cpu, 0x80231D3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f3,-31456(r13) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231D40:;
    ppc_fp_available_inline(cpu, 0x80231D40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 4u, 4u, 0u);   /* fmuls f4, f4, f0 */
label_80231D44:;
    ppc_fp_available_inline(cpu, 0x80231D44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)204);   /* lfs f0,204(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231D48:;
    ppc_fp_available_inline(cpu, 0x80231D48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[3], cpu->fpr[4], cpu->fpr[0], true, false, false, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fmadds f3, f3, f4, f0 */
label_80231D4C:;
    ppc_fp_available_inline(cpu, 0x80231D4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)204, (f32)cpu->fpr[3]);   /* stfs f3,204(r26) */
label_80231D50:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-31452);   /* lwz r0,-31452(r13) */
label_80231D54:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80231D58:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231D68;   /* 12, 2, 0x80231D68 */
label_80231D5C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231D5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)496);   /* lfs f0,496(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231D60:;
    ppc_fp_available_inline(cpu, 0x80231D60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 3u, 0u);   /* fmuls f0, f3, f0 */
label_80231D64:;
    ppc_fp_available_inline(cpu, 0x80231D64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)204, (f32)cpu->fpr[0]);   /* stfs f0,204(r26) */
label_80231D68:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)48);   /* lwz r3,48(r29) */
label_80231D6C:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80231D70:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231D84;   /* 12, 2, 0x80231D84 */
label_80231D74:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[31]);   /* lwzx r0, r3, r31 */
label_80231D78:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000040u;   /* rlwinm r0,r0,0,25,25 */
label_80231D7C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(64u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0040 */
label_80231D80:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231E9C;   /* 12, 2, 0x80231E9C */
label_80231D84:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r3,24(r29) */
label_80231D88:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r30, 2, 0, 29 */
label_80231D8C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lwzx r0, r3, r0 */
label_80231D90:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000080u;   /* rlwinm r0,r0,0,24,24 */
label_80231D94:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(128u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0080 */
label_80231D98:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80231E08;   /* 4, 2, 0x80231E08 */
label_80231D9C:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)156);   /* lwz r0,156(r25) */
label_80231DA0:;
    ppc_fp_available_inline(cpu, 0x80231DA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80231DA4:;
    ppc_fp_available_inline(cpu, 0x80231DA4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)304);   /* lfs f2,304(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80231DA8:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80231DAC:;
    cpu->gpr[23] = cpu->gpr[0] & 0x00000001u;   /* rlwinm r23,r0,0,31,31 */
label_80231DB0:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80231DB4:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80231DB8:;
    cpu->gpr[3] = 19u;   /* li r3,19 */
label_80231DBC:;
    cpu->lr = 0x80231DC0u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80231DC0u))
        return 0x80231DC0u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80231DC0:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231DC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)208, (f32)cpu->fpr[1]);   /* stfs f1,208(r26) */
label_80231DC4:;
    ppc_fp_available_inline(cpu, 0x80231DC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80231DC8:;
    ppc_fp_available_inline(cpu, 0x80231DC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)308);   /* lfs f2,308(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80231DCC:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80231DD0:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80231DD4:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80231DD8:;
    cpu->gpr[3] = 20u;   /* li r3,20 */
label_80231DDC:;
    cpu->lr = 0x80231DE0u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80231DE0u))
        return 0x80231DE0u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80231DE0:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231DE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)212, (f32)cpu->fpr[1]);   /* stfs f1,212(r26) */
label_80231DE4:;
    ppc_fp_available_inline(cpu, 0x80231DE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80231DE8:;
    ppc_fp_available_inline(cpu, 0x80231DE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)312);   /* lfs f2,312(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80231DEC:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80231DF0:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80231DF4:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80231DF8:;
    cpu->gpr[3] = 21u;   /* li r3,21 */
label_80231DFC:;
    cpu->lr = 0x80231E00u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80231E00u))
        return 0x80231E00u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80231E00:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231E00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)216, (f32)cpu->fpr[1]);   /* stfs f1,216(r26) */
label_80231E04:;
    goto label_80231E74;   /* b 0x80231E74 */
label_80231E08:;
    cpu->downcount -= 18u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231E08);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80231E0C:;
    ppc_fp_available_inline(cpu, 0x80231E0C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)528);   /* lfs f4,528(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231E10:;
    ppc_fp_available_inline(cpu, 0x80231E10);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)208);   /* lfs f0,208(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231E14:;
    ppc_fp_available_inline(cpu, 0x80231E14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)212);   /* lfs f3,212(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231E18:;
    ppc_fp_available_inline(cpu, 0x80231E18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[4], cpu->fpr[0], true, false, false, &r)) cpu->fpr[6] = cpu->ps1[6] = r; }   /* fmadds f6, f5, f4, f0 */
label_80231E1C:;
    ppc_fp_available_inline(cpu, 0x80231E1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)216);   /* lfs f0,216(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231E20:;
    ppc_fp_available_inline(cpu, 0x80231E20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)208, (f32)cpu->fpr[6]);   /* stfs f6,208(r26) */
label_80231E24:;
    ppc_fp_available_inline(cpu, 0x80231E24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80231E28:;
    ppc_fp_available_inline(cpu, 0x80231E28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)532);   /* lfs f4,532(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231E2C:;
    ppc_fp_available_inline(cpu, 0x80231E2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[4], cpu->fpr[3], true, false, false, &r)) cpu->fpr[5] = cpu->ps1[5] = r; }   /* fmadds f5, f5, f4, f3 */
label_80231E30:;
    ppc_fp_available_inline(cpu, 0x80231E30);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)212, (f32)cpu->fpr[5]);   /* stfs f5,212(r26) */
label_80231E34:;
    ppc_fp_available_inline(cpu, 0x80231E34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231E38:;
    ppc_fp_available_inline(cpu, 0x80231E38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)536);   /* lfs f3,536(r25) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231E3C:;
    ppc_fp_available_inline(cpu, 0x80231E3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[3], cpu->fpr[0], true, false, false, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fmadds f3, f4, f3, f0 */
label_80231E40:;
    ppc_fp_available_inline(cpu, 0x80231E40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)216, (f32)cpu->fpr[3]);   /* stfs f3,216(r26) */
label_80231E44:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-31452);   /* lwz r0,-31452(r13) */
label_80231E48:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80231E4C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231E74;   /* 12, 2, 0x80231E74 */
label_80231E50:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231E50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)540);   /* lfs f0,540(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231E54:;
    ppc_fp_available_inline(cpu, 0x80231E54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 6u, 0u);   /* fmuls f0, f6, f0 */
label_80231E58:;
    ppc_fp_available_inline(cpu, 0x80231E58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)208, (f32)cpu->fpr[0]);   /* stfs f0,208(r26) */
label_80231E5C:;
    ppc_fp_available_inline(cpu, 0x80231E5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)544);   /* lfs f0,544(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231E60:;
    ppc_fp_available_inline(cpu, 0x80231E60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 5u, 0u);   /* fmuls f0, f5, f0 */
label_80231E64:;
    ppc_fp_available_inline(cpu, 0x80231E64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)212, (f32)cpu->fpr[0]);   /* stfs f0,212(r26) */
label_80231E68:;
    ppc_fp_available_inline(cpu, 0x80231E68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)548);   /* lfs f0,548(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231E6C:;
    ppc_fp_available_inline(cpu, 0x80231E6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 3u, 0u);   /* fmuls f0, f3, f0 */
label_80231E70:;
    ppc_fp_available_inline(cpu, 0x80231E70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)216, (f32)cpu->fpr[0]);   /* stfs f0,216(r26) */
label_80231E74:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)160);   /* lwz r0,160(r25) */
label_80231E78:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80231E7C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231E9C;   /* 12, 2, 0x80231E9C */
label_80231E80:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231E80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)364);   /* lfs f3,364(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231E84:;
    ppc_fp_available_inline(cpu, 0x80231E84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)208);   /* lfs f4,208(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231E88:;
    ppc_fp_available_inline(cpu, 0x80231E88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)368);   /* lfs f0,368(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231E8C:;
    ppc_fp_available_inline(cpu, 0x80231E8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 3u, 4u);   /* fmuls f3, f3, f4 */
label_80231E90:;
    ppc_fp_available_inline(cpu, 0x80231E90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 4u);   /* fmuls f0, f0, f4 */
label_80231E94:;
    ppc_fp_available_inline(cpu, 0x80231E94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)212, (f32)cpu->fpr[3]);   /* stfs f3,212(r26) */
label_80231E98:;
    ppc_fp_available_inline(cpu, 0x80231E98);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)216, (f32)cpu->fpr[0]);   /* stfs f0,216(r26) */
label_80231E9C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)48);   /* lwz r3,48(r29) */
label_80231EA0:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80231EA4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231EB8;   /* 12, 2, 0x80231EB8 */
label_80231EA8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[31]);   /* lwzx r0, r3, r31 */
label_80231EAC:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000008u;   /* rlwinm r0,r0,0,28,28 */
label_80231EB0:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0008 */
label_80231EB4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232354;   /* 12, 2, 0x80232354 */
label_80231EB8:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r3,24(r29) */
label_80231EBC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r30, 2, 0, 29 */
label_80231EC0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lwzx r0, r3, r0 */
label_80231EC4:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000008u;   /* rlwinm r0,r0,0,28,28 */
label_80231EC8:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0008 */
label_80231ECC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80231F60;   /* 4, 2, 0x80231F60 */
label_80231ED0:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)132);   /* lwz r0,132(r25) */
label_80231ED4:;
    ppc_fp_available_inline(cpu, 0x80231ED4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80231ED8:;
    ppc_fp_available_inline(cpu, 0x80231ED8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)256);   /* lfs f2,256(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80231EDC:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80231EE0:;
    cpu->gpr[23] = cpu->gpr[0] & 0x00000001u;   /* rlwinm r23,r0,0,31,31 */
label_80231EE4:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80231EE8:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80231EEC:;
    cpu->gpr[3] = 7u;   /* li r3,7 */
label_80231EF0:;
    cpu->lr = 0x80231EF4u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80231EF4u))
        return 0x80231EF4u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80231EF4:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231EF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)152, (f32)cpu->fpr[1]);   /* stfs f1,152(r26) */
label_80231EF8:;
    ppc_fp_available_inline(cpu, 0x80231EF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80231EFC:;
    ppc_fp_available_inline(cpu, 0x80231EFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)260);   /* lfs f2,260(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80231F00:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80231F04:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80231F08:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80231F0C:;
    cpu->gpr[3] = 8u;   /* li r3,8 */
label_80231F10:;
    cpu->lr = 0x80231F14u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80231F14u))
        return 0x80231F14u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80231F14:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231F14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)156, (f32)cpu->fpr[1]);   /* stfs f1,156(r26) */
label_80231F18:;
    ppc_fp_available_inline(cpu, 0x80231F18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80231F1C:;
    ppc_fp_available_inline(cpu, 0x80231F1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)264);   /* lfs f2,264(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80231F20:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80231F24:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80231F28:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80231F2C:;
    cpu->gpr[3] = 9u;   /* li r3,9 */
label_80231F30:;
    cpu->lr = 0x80231F34u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80231F34u))
        return 0x80231F34u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80231F34:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231F34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 0u, 1u);   /* frsp f0, f1 */
label_80231F38:;
    ppc_fp_available_inline(cpu, 0x80231F38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)168);   /* lfs f5,168(r24) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80231F3C:;
    ppc_fp_available_inline(cpu, 0x80231F3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f4,152(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231F40:;
    ppc_fp_available_inline(cpu, 0x80231F40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)156);   /* lfs f3,156(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231F44:;
    ppc_fp_available_inline(cpu, 0x80231F44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 4u, 4u, 5u);   /* fmuls f4, f4, f5 */
label_80231F48:;
    ppc_fp_available_inline(cpu, 0x80231F48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 3u, 5u);   /* fmuls f3, f3, f5 */
label_80231F4C:;
    ppc_fp_available_inline(cpu, 0x80231F4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 5u);   /* fmuls f0, f0, f5 */
label_80231F50:;
    ppc_fp_available_inline(cpu, 0x80231F50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)152, (f32)cpu->fpr[4]);   /* stfs f4,152(r26) */
label_80231F54:;
    ppc_fp_available_inline(cpu, 0x80231F54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)156, (f32)cpu->fpr[3]);   /* stfs f3,156(r26) */
label_80231F58:;
    ppc_fp_available_inline(cpu, 0x80231F58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)160, (f32)cpu->fpr[0]);   /* stfs f0,160(r26) */
label_80231F5C:;
    goto label_80231FDC;   /* b 0x80231FDC */
label_80231F60:;
    cpu->downcount -= 22u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231F60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)368);   /* lfs f0,368(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231F64:;
    ppc_fp_available_inline(cpu, 0x80231F64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)168);   /* lfs f7,168(r24) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_80231F68:;
    ppc_fp_available_inline(cpu, 0x80231F68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80231F6C:;
    ppc_fp_available_inline(cpu, 0x80231F6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 6u, 0u, 7u);   /* fmuls f6, f0, f7 */
label_80231F70:;
    ppc_fp_available_inline(cpu, 0x80231F70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f4,152(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231F74:;
    ppc_fp_available_inline(cpu, 0x80231F74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)156);   /* lfs f3,156(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231F78:;
    ppc_fp_available_inline(cpu, 0x80231F78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)160);   /* lfs f0,160(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231F7C:;
    ppc_fp_available_inline(cpu, 0x80231F7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[6], cpu->fpr[4], true, false, false, &r)) cpu->fpr[6] = cpu->ps1[6] = r; }   /* fmadds f6, f5, f6, f4 */
label_80231F80:;
    ppc_fp_available_inline(cpu, 0x80231F80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)152, (f32)cpu->fpr[6]);   /* stfs f6,152(r26) */
label_80231F84:;
    ppc_fp_available_inline(cpu, 0x80231F84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)372);   /* lfs f5,372(r25) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80231F88:;
    ppc_fp_available_inline(cpu, 0x80231F88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231F8C:;
    ppc_fp_available_inline(cpu, 0x80231F8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 5u, 5u, 7u);   /* fmuls f5, f5, f7 */
label_80231F90:;
    ppc_fp_available_inline(cpu, 0x80231F90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[5], cpu->fpr[3], true, false, false, &r)) cpu->fpr[5] = cpu->ps1[5] = r; }   /* fmadds f5, f4, f5, f3 */
label_80231F94:;
    ppc_fp_available_inline(cpu, 0x80231F94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)156, (f32)cpu->fpr[5]);   /* stfs f5,156(r26) */
label_80231F98:;
    ppc_fp_available_inline(cpu, 0x80231F98);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)376);   /* lfs f4,376(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231F9C:;
    ppc_fp_available_inline(cpu, 0x80231F9C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f3,-31456(r13) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231FA0:;
    ppc_fp_available_inline(cpu, 0x80231FA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 4u, 4u, 7u);   /* fmuls f4, f4, f7 */
label_80231FA4:;
    ppc_fp_available_inline(cpu, 0x80231FA4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[3], cpu->fpr[4], cpu->fpr[0], true, false, false, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fmadds f3, f3, f4, f0 */
label_80231FA8:;
    ppc_fp_available_inline(cpu, 0x80231FA8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)160, (f32)cpu->fpr[3]);   /* stfs f3,160(r26) */
label_80231FAC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-31452);   /* lwz r0,-31452(r13) */
label_80231FB0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80231FB4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231FDC;   /* 12, 2, 0x80231FDC */
label_80231FB8:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231FB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)380);   /* lfs f0,380(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231FBC:;
    ppc_fp_available_inline(cpu, 0x80231FBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 6u, 0u);   /* fmuls f0, f6, f0 */
label_80231FC0:;
    ppc_fp_available_inline(cpu, 0x80231FC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)152, (f32)cpu->fpr[0]);   /* stfs f0,152(r26) */
label_80231FC4:;
    ppc_fp_available_inline(cpu, 0x80231FC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)384);   /* lfs f0,384(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231FC8:;
    ppc_fp_available_inline(cpu, 0x80231FC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 5u, 0u);   /* fmuls f0, f5, f0 */
label_80231FCC:;
    ppc_fp_available_inline(cpu, 0x80231FCC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)156, (f32)cpu->fpr[0]);   /* stfs f0,156(r26) */
label_80231FD0:;
    ppc_fp_available_inline(cpu, 0x80231FD0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)388);   /* lfs f0,388(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231FD4:;
    ppc_fp_available_inline(cpu, 0x80231FD4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 3u, 0u);   /* fmuls f0, f3, f0 */
label_80231FD8:;
    ppc_fp_available_inline(cpu, 0x80231FD8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)160, (f32)cpu->fpr[0]);   /* stfs f0,160(r26) */
label_80231FDC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)136);   /* lwz r0,136(r25) */
label_80231FE0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80231FE4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232004;   /* 12, 2, 0x80232004 */
label_80231FE8:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231FE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)340);   /* lfs f3,340(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231FEC:;
    ppc_fp_available_inline(cpu, 0x80231FEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f4,152(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231FF0:;
    ppc_fp_available_inline(cpu, 0x80231FF0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)344);   /* lfs f0,344(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231FF4:;
    ppc_fp_available_inline(cpu, 0x80231FF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 3u, 4u);   /* fmuls f3, f3, f4 */
label_80231FF8:;
    ppc_fp_available_inline(cpu, 0x80231FF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 4u);   /* fmuls f0, f0, f4 */
label_80231FFC:;
    ppc_fp_available_inline(cpu, 0x80231FFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)156, (f32)cpu->fpr[3]);   /* stfs f3,156(r26) */
label_80232000:;
    ppc_fp_available_inline(cpu, 0x80232000);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)160, (f32)cpu->fpr[0]);   /* stfs f0,160(r26) */
label_80232004:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)576);   /* lwz r0,576(r25) */
label_80232008:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8023200C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232354;   /* 12, 2, 0x80232354 */
label_80232010:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r3,24(r29) */
label_80232014:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r30, 2, 0, 29 */
label_80232018:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lwzx r0, r3, r0 */
label_8023201C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000008u;   /* rlwinm r0,r0,0,28,28 */
label_80232020:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0008 */
label_80232024:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232354;   /* 12, 2, 0x80232354 */
label_80232028:;
    cpu->downcount -= 15u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232028);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)584);   /* lfs f3,584(r25) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023202C:;
    ppc_fp_available_inline(cpu, 0x8023202C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)168);   /* lfs f6,168(r24) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
label_80232030:;
    ppc_fp_available_inline(cpu, 0x80232030);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80232034:;
    ppc_fp_available_inline(cpu, 0x80232034);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 29u, 3u, 6u);   /* fmuls f29, f3, f6 */
label_80232038:;
    ppc_fp_available_inline(cpu, 0x80232038);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)156);   /* lfs f4,156(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_8023203C:;
    ppc_fp_available_inline(cpu, 0x8023203C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)132);   /* lfs f3,132(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232040:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)16);   /* lwz r0,16(r24) */
label_80232044:;
    ppc_fp_available_inline(cpu, 0x80232044);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[4], cpu->fpr[3], true, false, false, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fmadds f3, f5, f4, f3 */
label_80232048:;
    ppc_fp_available_inline(cpu, 0x80232048);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)580);   /* lfs f0,580(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023204C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm r0,r0,0,30,30 */
label_80232050:;
    ppc_fp_available_inline(cpu, 0x80232050);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 6u, 0u, 6u);   /* fmuls f6, f0, f6 */
label_80232054:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_80232058:;
    ppc_fp_available_inline(cpu, 0x80232058);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 7u, 3u, 29u);   /* fsubs f7, f3, f29 */
label_8023205C:;
    ppc_fp_available_inline(cpu, 0x8023205C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)600);   /* lfs f0,600(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232060:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80232080;   /* 4, 2, 0x80232080 */
label_80232064:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232064);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)28);   /* lfs f4,28(r28) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80232068:;
    ppc_fp_available_inline(cpu, 0x80232068);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)44);   /* lfs f3,44(r28) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023206C:;
    ppc_fp_available_inline(cpu, 0x8023206C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)12);   /* lfs f5,12(r28) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80232070:;
    ppc_fp_available_inline(cpu, 0x80232070);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 0u, 4u);   /* fadds f0, f0, f4 */
label_80232074:;
    ppc_fp_available_inline(cpu, 0x80232074);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)56, (f32)cpu->fpr[5]);   /* stfs f5,56(r1) */
label_80232078:;
    ppc_fp_available_inline(cpu, 0x80232078);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)60, (f32)cpu->fpr[4]);   /* stfs f4,60(r1) */
label_8023207C:;
    ppc_fp_available_inline(cpu, 0x8023207C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)64, (f32)cpu->fpr[3]);   /* stfs f3,64(r1) */
label_80232080:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232080);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[7], cpu->fpr[0], true);   /* fcmpo cr0, f7, f0 */
label_80232084:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_80232088:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8023227C;   /* 4, 2, 0x8023227C */
label_8023208C:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023208C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)588);   /* lfs f4,588(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80232090:;
    ppc_fp_available_inline(cpu, 0x80232090);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)156);   /* lfs f3,156(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232094:;
    ppc_fp_available_inline(cpu, 0x80232094);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[4]) ^ 0x8000000000000000ull);   /* fneg f4, f4 */
label_80232098:;
    ppc_fp_available_inline(cpu, 0x80232098);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 5u, 3u, 4u);   /* fmuls f5, f3, f4 */
label_8023209C:;
    ppc_fp_available_inline(cpu, 0x8023209C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)156, (f32)cpu->fpr[5]);   /* stfs f5,156(r26) */
label_802320A0:;
    ppc_fp_available_inline(cpu, 0x802320A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802320A4:;
    ppc_fp_available_inline(cpu, 0x802320A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 4u, 6u);   /* fmuls f3, f4, f6 */
label_802320A8:;
    ppc_fp_available_inline(cpu, 0x802320A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[5], cpu->fpr[3], true);   /* fcmpo cr0, f5, f3 */
label_802320AC:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80232128;   /* 4, 0, 0x80232128 */
label_802320B0:;
    cpu->downcount -= 30u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802320B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)120);   /* lfs f4,120(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802320B4:;
    ppc_fp_available_inline(cpu, 0x802320B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)144);   /* lfs f3,144(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802320B8:;
    ppc_fp_available_inline(cpu, 0x802320B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f31,-21712(r2) */
    cpu->ps1[31] = cpu->fpr[31];   /* lfs writes the paired-single half too */
label_802320BC:;
    ppc_fp_available_inline(cpu, 0x802320BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 8u, 4u, 3u);   /* fadds f8, f4, f3 */
label_802320C0:;
    ppc_fp_available_inline(cpu, 0x802320C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)132);   /* lfs f3,132(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802320C4:;
    ppc_fp_available_inline(cpu, 0x802320C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)124);   /* lfs f6,124(r26) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
label_802320C8:;
    ppc_fp_available_inline(cpu, 0x802320C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 4u, 29u, 31u);   /* fadds f4, f29, f31 */
label_802320CC:;
    ppc_fp_available_inline(cpu, 0x802320CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)148);   /* lfs f5,148(r26) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_802320D0:;
    ppc_fp_available_inline(cpu, 0x802320D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 10u, 3u, 8u);   /* fsubs f10, f3, f8 */
label_802320D4:;
    ppc_fp_available_inline(cpu, 0x802320D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 7u, 6u, 5u);   /* fadds f7, f6, f5 */
label_802320D8:;
    ppc_fp_available_inline(cpu, 0x802320D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)120);   /* lfs f3,120(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802320DC:;
    ppc_fp_available_inline(cpu, 0x802320DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)116);   /* lfs f6,116(r26) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
label_802320E0:;
    ppc_fp_available_inline(cpu, 0x802320E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 4u, 0u, 4u);   /* fadds f4, f0, f4 */
label_802320E4:;
    ppc_fp_available_inline(cpu, 0x802320E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)140);   /* lfs f5,140(r26) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_802320E8:;
    ppc_fp_available_inline(cpu, 0x802320E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 3u, 3u, 10u);   /* fadds f3, f3, f10 */
label_802320EC:;
    ppc_fp_available_inline(cpu, 0x802320EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 9u, 6u, 5u);   /* fadds f9, f6, f5 */
label_802320F0:;
    ppc_fp_available_inline(cpu, 0x802320F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)136);   /* lfs f6,136(r26) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
label_802320F4:;
    ppc_fp_available_inline(cpu, 0x802320F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)128);   /* lfs f5,128(r26) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_802320F8:;
    ppc_fp_available_inline(cpu, 0x802320F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 6u, 6u, 7u);   /* fsubs f6, f6, f7 */
label_802320FC:;
    ppc_fp_available_inline(cpu, 0x802320FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)156, (f32)cpu->fpr[31]);   /* stfs f31,156(r26) */
label_80232100:;
    ppc_fp_available_inline(cpu, 0x80232100);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 5u, 5u, 9u);   /* fsubs f5, f5, f9 */
label_80232104:;
    ppc_fp_available_inline(cpu, 0x80232104);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 3u, 4u, 3u);   /* fsubs f3, f4, f3 */
label_80232108:;
    ppc_fp_available_inline(cpu, 0x80232108);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[9]);   /* stfs f9,44(r1) */
label_8023210C:;
    ppc_fp_available_inline(cpu, 0x8023210C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[8]);   /* stfs f8,48(r1) */
label_80232110:;
    ppc_fp_available_inline(cpu, 0x80232110);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[7]);   /* stfs f7,52(r1) */
label_80232114:;
    ppc_fp_available_inline(cpu, 0x80232114);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)116, (f32)cpu->fpr[5]);   /* stfs f5,116(r1) */
label_80232118:;
    ppc_fp_available_inline(cpu, 0x80232118);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)120, (f32)cpu->fpr[10]);   /* stfs f10,120(r1) */
label_8023211C:;
    ppc_fp_available_inline(cpu, 0x8023211C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)124, (f32)cpu->fpr[6]);   /* stfs f6,124(r1) */
label_80232120:;
    ppc_fp_available_inline(cpu, 0x80232120);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)144, (f32)cpu->fpr[3]);   /* stfs f3,144(r26) */
label_80232124:;
    goto label_80232140;   /* b 0x80232140 */
label_80232128:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232128);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[6], cpu->fpr[5], true, true, true, &r)) cpu->fpr[4] = cpu->ps1[4] = r; }   /* fnmsubs f4, f4, f6, f5 */
label_8023212C:;
    ppc_fp_available_inline(cpu, 0x8023212C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 3u, 7u, 0u);   /* fsubs f3, f7, f0 */
label_80232130:;
    ppc_fp_available_inline(cpu, 0x80232130);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)156, (f32)cpu->fpr[4]);   /* stfs f4,156(r26) */
label_80232134:;
    ppc_fp_available_inline(cpu, 0x80232134);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)588);   /* lfs f4,588(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80232138:;
    ppc_fp_available_inline(cpu, 0x80232138);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[4]) ^ 0x8000000000000000ull);   /* fneg f4, f4 */
label_8023213C:;
    ppc_fp_available_inline(cpu, 0x8023213C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 31u, 4u, 3u);   /* fmuls f31, f4, f3 */
label_80232140:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232140);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 4u, 29u, 31u);   /* fadds f4, f29, f31 */
label_80232144:;
    ppc_fp_available_inline(cpu, 0x80232144);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f5,152(r26) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80232148:;
    ppc_fp_available_inline(cpu, 0x80232148);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f3,-21712(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023214C:;
    ppc_fp_available_inline(cpu, 0x8023214C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)160);   /* lfs f6,160(r26) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
label_80232150:;
    ppc_fp_available_inline(cpu, 0x80232150);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 0u, 4u);   /* fadds f0, f0, f4 */
label_80232154:;
    ppc_fp_available_inline(cpu, 0x80232154);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[5], false);   /* fcmpu cr0, f3, f5 */
label_80232158:;
    ppc_fp_available_inline(cpu, 0x80232158);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)132, (f32)cpu->fpr[0]);   /* stfs f0,132(r26) */
label_8023215C:;
    ppc_fp_available_inline(cpu, 0x8023215C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)104, (f32)cpu->fpr[5]);   /* stfs f5,104(r1) */
label_80232160:;
    ppc_fp_available_inline(cpu, 0x80232160);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)108, (f32)cpu->fpr[3]);   /* stfs f3,108(r1) */
label_80232164:;
    ppc_fp_available_inline(cpu, 0x80232164);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)112, (f32)cpu->fpr[6]);   /* stfs f6,112(r1) */
label_80232168:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232188;   /* 12, 2, 0x80232188 */
label_8023216C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023216C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[3], false);   /* fcmpu cr0, f3, f3 */
label_80232170:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232188;   /* 12, 2, 0x80232188 */
label_80232174:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232174);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[6], false);   /* fcmpu cr0, f3, f6 */
label_80232178:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232188;   /* 12, 2, 0x80232188 */
label_8023217C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 104u;   /* addi r3,r1,104 */
label_80232180:;
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
label_80232184:;
    cpu->lr = 0x80232188u;   /* continuation of the call at 80232184 */
    return 0x805F98D0u;
label_80232188:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232188);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023218C:;
    ppc_fp_available_inline(cpu, 0x8023218C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], false);   /* fcmpu cr0, f0, f31 */
label_80232190:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_802321D0;   /* 4, 2, 0x802321D0 */
label_80232194:;
    cpu->downcount -= 15u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232194);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lfs f3,104(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232198:;
    ppc_fp_available_inline(cpu, 0x80232198);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)592);   /* lfs f0,592(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023219C:;
    ppc_fp_available_inline(cpu, 0x8023219C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802321A0:;
    ppc_fp_available_inline(cpu, 0x802321A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 5u, 3u, 0u);   /* fmuls f5, f3, f0 */
label_802321A4:;
    ppc_fp_available_inline(cpu, 0x802321A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f3,152(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802321A8:;
    ppc_fp_available_inline(cpu, 0x802321A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)160);   /* lfs f0,160(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802321AC:;
    ppc_fp_available_inline(cpu, 0x802321AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[5], cpu->fpr[3], true, true, true, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fnmsubs f3, f4, f5, f3 */
label_802321B0:;
    ppc_fp_available_inline(cpu, 0x802321B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)152, (f32)cpu->fpr[3]);   /* stfs f3,152(r26) */
label_802321B4:;
    ppc_fp_available_inline(cpu, 0x802321B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfs f5,112(r1) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_802321B8:;
    ppc_fp_available_inline(cpu, 0x802321B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)592);   /* lfs f4,592(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802321BC:;
    ppc_fp_available_inline(cpu, 0x802321BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f3,-31456(r13) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802321C0:;
    ppc_fp_available_inline(cpu, 0x802321C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 4u, 5u, 4u);   /* fmuls f4, f5, f4 */
label_802321C4:;
    ppc_fp_available_inline(cpu, 0x802321C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[3], cpu->fpr[4], cpu->fpr[0], true, true, true, &r)) cpu->fpr[0] = cpu->ps1[0] = r; }   /* fnmsubs f0, f3, f4, f0 */
label_802321C8:;
    ppc_fp_available_inline(cpu, 0x802321C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)160, (f32)cpu->fpr[0]);   /* stfs f0,160(r26) */
label_802321CC:;
    goto label_802321F8;   /* b 0x802321F8 */
label_802321D0:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802321D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lfs f5,104(r1) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_802321D4:;
    ppc_fp_available_inline(cpu, 0x802321D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)592);   /* lfs f4,592(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802321D8:;
    ppc_fp_available_inline(cpu, 0x802321D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f3,152(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802321DC:;
    ppc_fp_available_inline(cpu, 0x802321DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)160);   /* lfs f0,160(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802321E0:;
    ppc_fp_available_inline(cpu, 0x802321E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[4], cpu->fpr[3], true, true, true, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fnmsubs f3, f5, f4, f3 */
label_802321E4:;
    ppc_fp_available_inline(cpu, 0x802321E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)152, (f32)cpu->fpr[3]);   /* stfs f3,152(r26) */
label_802321E8:;
    ppc_fp_available_inline(cpu, 0x802321E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfs f4,112(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802321EC:;
    ppc_fp_available_inline(cpu, 0x802321EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)592);   /* lfs f3,592(r25) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802321F0:;
    ppc_fp_available_inline(cpu, 0x802321F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[3], cpu->fpr[0], true, true, true, &r)) cpu->fpr[0] = cpu->ps1[0] = r; }   /* fnmsubs f0, f4, f3, f0 */
label_802321F4:;
    ppc_fp_available_inline(cpu, 0x802321F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)160, (f32)cpu->fpr[0]);   /* stfs f0,160(r26) */
label_802321F8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802321F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f0,152(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802321FC:;
    ppc_fp_available_inline(cpu, 0x802321FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f3,-21712(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232200:;
    ppc_fp_available_inline(cpu, 0x80232200);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_80232204:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80232214;   /* 4, 1, 0x80232214 */
label_80232208:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232208);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lfs f0,104(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023220C:;
    ppc_fp_available_inline(cpu, 0x8023220C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_80232210:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_80232230;   /* 12, 0, 0x80232230 */
label_80232214:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232214);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f0,152(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232218:;
    ppc_fp_available_inline(cpu, 0x80232218);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f3,-21712(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023221C:;
    ppc_fp_available_inline(cpu, 0x8023221C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_80232220:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80232238;   /* 4, 0, 0x80232238 */
label_80232224:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232224);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lfs f0,104(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232228:;
    ppc_fp_available_inline(cpu, 0x80232228);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_8023222C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80232238;   /* 4, 1, 0x80232238 */
label_80232230:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232230);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232234:;
    ppc_fp_available_inline(cpu, 0x80232234);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)152, (f32)cpu->fpr[0]);   /* stfs f0,152(r26) */
label_80232238:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232238);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)160);   /* lfs f0,160(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023223C:;
    ppc_fp_available_inline(cpu, 0x8023223C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f3,-21712(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232240:;
    ppc_fp_available_inline(cpu, 0x80232240);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_80232244:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80232254;   /* 4, 1, 0x80232254 */
label_80232248:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232248);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfs f0,112(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023224C:;
    ppc_fp_available_inline(cpu, 0x8023224C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_80232250:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_80232270;   /* 12, 0, 0x80232270 */
label_80232254:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232254);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)160);   /* lfs f0,160(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232258:;
    ppc_fp_available_inline(cpu, 0x80232258);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f3,-21712(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023225C:;
    ppc_fp_available_inline(cpu, 0x8023225C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_80232260:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8023228C;   /* 4, 0, 0x8023228C */
label_80232264:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232264);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfs f0,112(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232268:;
    ppc_fp_available_inline(cpu, 0x80232268);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_8023226C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8023228C;   /* 4, 1, 0x8023228C */
label_80232270:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232270);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232274:;
    ppc_fp_available_inline(cpu, 0x80232274);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)160, (f32)cpu->fpr[0]);   /* stfs f0,160(r26) */
label_80232278:;
    goto label_8023228C;   /* b 0x8023228C */
label_8023227C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023227C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f3,-31456(r13) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232280:;
    ppc_fp_available_inline(cpu, 0x80232280);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)156);   /* lfs f0,156(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232284:;
    ppc_fp_available_inline(cpu, 0x80232284);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[3], cpu->fpr[6], cpu->fpr[0], true, true, true, &r)) cpu->fpr[0] = cpu->ps1[0] = r; }   /* fnmsubs f0, f3, f6, f0 */
label_80232288:;
    ppc_fp_available_inline(cpu, 0x80232288);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)156, (f32)cpu->fpr[0]);   /* stfs f0,156(r26) */
label_8023228C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023228C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f3,-21712(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232290:;
    ppc_fp_available_inline(cpu, 0x80232290);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f0,152(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232294:;
    ppc_fp_available_inline(cpu, 0x80232294);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], false);   /* fcmpu cr0, f3, f0 */
label_80232298:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_802322A8;   /* 4, 2, 0x802322A8 */
label_8023229C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023229C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)160);   /* lfs f0,160(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802322A0:;
    ppc_fp_available_inline(cpu, 0x802322A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], false);   /* fcmpu cr0, f3, f0 */
label_802322A4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232354;   /* 12, 2, 0x80232354 */
label_802322A8:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802322A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802322AC:;
    ppc_fp_available_inline(cpu, 0x802322AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f0,152(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802322B0:;
    ppc_fp_available_inline(cpu, 0x802322B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)160);   /* lfs f3,160(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802322B4:;
    ppc_fp_available_inline(cpu, 0x802322B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 5u, 4u, 0u);   /* fmuls f5, f4, f0 */
label_802322B8:;
    ppc_fp_available_inline(cpu, 0x802322B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802322BC:;
    ppc_fp_available_inline(cpu, 0x802322BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 4u, 3u);   /* fmuls f3, f4, f3 */
label_802322C0:;
    ppc_fp_available_inline(cpu, 0x802322C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)96, (f32)cpu->fpr[0]);   /* stfs f0,96(r1) */
label_802322C4:;
    ppc_fp_available_inline(cpu, 0x802322C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[5], false);   /* fcmpu cr0, f0, f5 */
label_802322C8:;
    ppc_fp_available_inline(cpu, 0x802322C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)92, (f32)cpu->fpr[5]);   /* stfs f5,92(r1) */
label_802322CC:;
    ppc_fp_available_inline(cpu, 0x802322CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)100, (f32)cpu->fpr[3]);   /* stfs f3,100(r1) */
label_802322D0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_802322DC;   /* 4, 2, 0x802322DC */
label_802322D4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802322D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], false);   /* fcmpu cr0, f0, f3 */
label_802322D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232354;   /* 12, 2, 0x80232354 */
label_802322DC:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802322DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21704);   /* lfs f3,-21704(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802322E0:;
    cpu->gpr[3] = cpu->gpr[1] + 92u;   /* addi r3,r1,92 */
label_802322E4:;
    ppc_fp_available_inline(cpu, 0x802322E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21700);   /* lfs f0,-21700(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802322E8:;
    ppc_fp_available_inline(cpu, 0x802322E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 3u, 29u);   /* fmuls f3, f3, f29 */
label_802322EC:;
    ppc_fp_available_inline(cpu, 0x802322EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 29u, 0u, 3u);   /* fmuls f29, f0, f3 */
label_802322F0:;
    cpu->lr = 0x802322F4u;   /* continuation of the call at 802322F0 */
    return 0x805F9940u;
label_80232354:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)48);   /* lwz r3,48(r29) */
label_80232358:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8023235C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232374;   /* 12, 2, 0x80232374 */
label_80232360:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[28] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r28, r30, 2, 0, 29 */
label_80232364:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[28]);   /* lwzx r0, r3, r28 */
label_80232368:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000004u;   /* rlwinm r0,r0,0,29,29 */
label_8023236C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_80232370:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802324C0;   /* 12, 2, 0x802324C0 */
label_80232374:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r3,24(r29) */
label_80232378:;
    cpu->gpr[28] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r28, r30, 2, 0, 29 */
label_8023237C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[28]);   /* lwzx r0, r3, r28 */
label_80232380:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000004u;   /* rlwinm r0,r0,0,29,29 */
label_80232384:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_80232388:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8023241C;   /* 4, 2, 0x8023241C */
label_8023238C:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)124);   /* lwz r0,124(r25) */
label_80232390:;
    ppc_fp_available_inline(cpu, 0x80232390);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80232394:;
    ppc_fp_available_inline(cpu, 0x80232394);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)228);   /* lfs f2,228(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80232398:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_8023239C:;
    cpu->gpr[23] = cpu->gpr[0] & 0x00000001u;   /* rlwinm r23,r0,0,31,31 */
label_802323A0:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_802323A4:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_802323A8:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_802323AC:;
    cpu->lr = 0x802323B0u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x802323B0u))
        return 0x802323B0u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_802323B0:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802323B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)176, (f32)cpu->fpr[1]);   /* stfs f1,176(r26) */
label_802323B4:;
    ppc_fp_available_inline(cpu, 0x802323B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_802323B8:;
    ppc_fp_available_inline(cpu, 0x802323B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)232);   /* lfs f2,232(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_802323BC:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_802323C0:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_802323C4:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_802323C8:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_802323CC:;
    cpu->lr = 0x802323D0u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x802323D0u))
        return 0x802323D0u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_802323D0:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802323D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)180, (f32)cpu->fpr[1]);   /* stfs f1,180(r26) */
label_802323D4:;
    ppc_fp_available_inline(cpu, 0x802323D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_802323D8:;
    ppc_fp_available_inline(cpu, 0x802323D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)236);   /* lfs f2,236(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_802323DC:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_802323E0:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_802323E4:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_802323E8:;
    cpu->gpr[3] = 2u;   /* li r3,2 */
label_802323EC:;
    cpu->lr = 0x802323F0u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x802323F0u))
        return 0x802323F0u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_802323F0:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802323F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 0u, 1u);   /* frsp f0, f1 */
label_802323F4:;
    ppc_fp_available_inline(cpu, 0x802323F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)168);   /* lfs f5,168(r24) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_802323F8:;
    ppc_fp_available_inline(cpu, 0x802323F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)176);   /* lfs f4,176(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802323FC:;
    ppc_fp_available_inline(cpu, 0x802323FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)180);   /* lfs f3,180(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232400:;
    ppc_fp_available_inline(cpu, 0x80232400);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 4u, 4u, 5u);   /* fmuls f4, f4, f5 */
label_80232404:;
    ppc_fp_available_inline(cpu, 0x80232404);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 3u, 5u);   /* fmuls f3, f3, f5 */
label_80232408:;
    ppc_fp_available_inline(cpu, 0x80232408);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 5u);   /* fmuls f0, f0, f5 */
label_8023240C:;
    ppc_fp_available_inline(cpu, 0x8023240C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)176, (f32)cpu->fpr[4]);   /* stfs f4,176(r26) */
label_80232410:;
    ppc_fp_available_inline(cpu, 0x80232410);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)180, (f32)cpu->fpr[3]);   /* stfs f3,180(r26) */
label_80232414:;
    ppc_fp_available_inline(cpu, 0x80232414);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)184, (f32)cpu->fpr[0]);   /* stfs f0,184(r26) */
label_80232418:;
    goto label_80232498;   /* b 0x80232498 */
label_8023241C:;
    cpu->downcount -= 22u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023241C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)308);   /* lfs f0,308(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232420:;
    ppc_fp_available_inline(cpu, 0x80232420);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)168);   /* lfs f7,168(r24) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_80232424:;
    ppc_fp_available_inline(cpu, 0x80232424);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80232428:;
    ppc_fp_available_inline(cpu, 0x80232428);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 6u, 0u, 7u);   /* fmuls f6, f0, f7 */
label_8023242C:;
    ppc_fp_available_inline(cpu, 0x8023242C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)176);   /* lfs f4,176(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80232430:;
    ppc_fp_available_inline(cpu, 0x80232430);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)180);   /* lfs f3,180(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232434:;
    ppc_fp_available_inline(cpu, 0x80232434);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)184);   /* lfs f0,184(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232438:;
    ppc_fp_available_inline(cpu, 0x80232438);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[6], cpu->fpr[4], true, false, false, &r)) cpu->fpr[6] = cpu->ps1[6] = r; }   /* fmadds f6, f5, f6, f4 */
label_8023243C:;
    ppc_fp_available_inline(cpu, 0x8023243C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)176, (f32)cpu->fpr[6]);   /* stfs f6,176(r26) */
label_80232440:;
    ppc_fp_available_inline(cpu, 0x80232440);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)312);   /* lfs f5,312(r25) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80232444:;
    ppc_fp_available_inline(cpu, 0x80232444);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80232448:;
    ppc_fp_available_inline(cpu, 0x80232448);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 5u, 5u, 7u);   /* fmuls f5, f5, f7 */
label_8023244C:;
    ppc_fp_available_inline(cpu, 0x8023244C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[5], cpu->fpr[3], true, false, false, &r)) cpu->fpr[5] = cpu->ps1[5] = r; }   /* fmadds f5, f4, f5, f3 */
label_80232450:;
    ppc_fp_available_inline(cpu, 0x80232450);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)180, (f32)cpu->fpr[5]);   /* stfs f5,180(r26) */
label_80232454:;
    ppc_fp_available_inline(cpu, 0x80232454);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)316);   /* lfs f4,316(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80232458:;
    ppc_fp_available_inline(cpu, 0x80232458);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f3,-31456(r13) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023245C:;
    ppc_fp_available_inline(cpu, 0x8023245C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 4u, 4u, 7u);   /* fmuls f4, f4, f7 */
label_80232460:;
    ppc_fp_available_inline(cpu, 0x80232460);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[3], cpu->fpr[4], cpu->fpr[0], true, false, false, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fmadds f3, f3, f4, f0 */
label_80232464:;
    ppc_fp_available_inline(cpu, 0x80232464);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)184, (f32)cpu->fpr[3]);   /* stfs f3,184(r26) */
label_80232468:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-31452);   /* lwz r0,-31452(r13) */
label_8023246C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80232470:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232498;   /* 12, 2, 0x80232498 */
label_80232474:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232474);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)320);   /* lfs f0,320(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232478:;
    ppc_fp_available_inline(cpu, 0x80232478);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 6u, 0u);   /* fmuls f0, f6, f0 */
label_8023247C:;
    ppc_fp_available_inline(cpu, 0x8023247C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)176, (f32)cpu->fpr[0]);   /* stfs f0,176(r26) */
label_80232480:;
    ppc_fp_available_inline(cpu, 0x80232480);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)324);   /* lfs f0,324(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232484:;
    ppc_fp_available_inline(cpu, 0x80232484);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 5u, 0u);   /* fmuls f0, f5, f0 */
label_80232488:;
    ppc_fp_available_inline(cpu, 0x80232488);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)180, (f32)cpu->fpr[0]);   /* stfs f0,180(r26) */
label_8023248C:;
    ppc_fp_available_inline(cpu, 0x8023248C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)328);   /* lfs f0,328(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232490:;
    ppc_fp_available_inline(cpu, 0x80232490);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 3u, 0u);   /* fmuls f0, f3, f0 */
label_80232494:;
    ppc_fp_available_inline(cpu, 0x80232494);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)184, (f32)cpu->fpr[0]);   /* stfs f0,184(r26) */
label_80232498:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)128);   /* lwz r0,128(r25) */
label_8023249C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_802324A0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802324C0;   /* 12, 2, 0x802324C0 */
label_802324A4:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802324A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)332);   /* lfs f3,332(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802324A8:;
    ppc_fp_available_inline(cpu, 0x802324A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)176);   /* lfs f4,176(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802324AC:;
    ppc_fp_available_inline(cpu, 0x802324AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)336);   /* lfs f0,336(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802324B0:;
    ppc_fp_available_inline(cpu, 0x802324B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 3u, 4u);   /* fmuls f3, f3, f4 */
label_802324B4:;
    ppc_fp_available_inline(cpu, 0x802324B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 4u);   /* fmuls f0, f0, f4 */
label_802324B8:;
    ppc_fp_available_inline(cpu, 0x802324B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)180, (f32)cpu->fpr[3]);   /* stfs f3,180(r26) */
label_802324BC:;
    ppc_fp_available_inline(cpu, 0x802324BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)184, (f32)cpu->fpr[0]);   /* stfs f0,184(r26) */
label_802324C0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)48);   /* lwz r3,48(r29) */
label_802324C4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_802324C8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802324DC;   /* 12, 2, 0x802324DC */
label_802324CC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[28]);   /* lwzx r0, r3, r28 */
label_802324D0:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000010u;   /* rlwinm r0,r0,0,27,27 */
label_802324D4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0010 */
label_802324D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232788;   /* 12, 2, 0x80232788 */
label_802324DC:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r4,24(r29) */
label_802324E0:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r3, r30, 2, 0, 29 */
label_802324E4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)140);   /* lwz r0,140(r25) */
label_802324E8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[3]);   /* lwzx r3, r4, r3 */
label_802324EC:;
    cpu->gpr[23] = cpu->gpr[0] & 0x00000001u;   /* rlwinm r23,r0,0,31,31 */
label_802324F0:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 28) & 0x00000001u;   /* rlwinm r0, r3, 28, 31, 31 */
label_802324F4:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 27) & 0x00000001u;   /* rlwinm r3, r3, 27, 31, 31 */
label_802324F8:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[3];   /* add. r0, r0, r3 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_802324FC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232514;   /* 12, 2, 0x80232514 */
label_80232500:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_80232504:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802325A4;   /* 12, 2, 0x802325A4 */
label_80232508:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_8023250C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232634;   /* 12, 2, 0x80232634 */
label_80232510:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_802326B4;   /* b 0x802326B4 */
label_80232514:;
    cpu->downcount -= 23u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232514);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80232518:;
    ppc_fp_available_inline(cpu, 0x80232518);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)436);   /* lfs f3,436(r25) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023251C:;
    ppc_fp_available_inline(cpu, 0x8023251C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)188);   /* lfs f0,188(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232520:;
    ppc_fp_available_inline(cpu, 0x80232520);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)192);   /* lfs f4,192(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80232524:;
    ppc_fp_available_inline(cpu, 0x80232524);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[3], cpu->fpr[0], true, false, false, &r)) cpu->fpr[7] = cpu->ps1[7] = r; }   /* fmadds f7, f5, f3, f0 */
label_80232528:;
    ppc_fp_available_inline(cpu, 0x80232528);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)196);   /* lfs f3,196(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023252C:;
    ppc_fp_available_inline(cpu, 0x8023252C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)200);   /* lfs f0,200(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232530:;
    ppc_fp_available_inline(cpu, 0x80232530);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[7]);   /* stfs f7,188(r26) */
label_80232534:;
    ppc_fp_available_inline(cpu, 0x80232534);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f6,-31456(r13) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
label_80232538:;
    ppc_fp_available_inline(cpu, 0x80232538);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)440);   /* lfs f5,440(r25) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_8023253C:;
    ppc_fp_available_inline(cpu, 0x8023253C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[6], cpu->fpr[5], cpu->fpr[4], true, false, false, &r)) cpu->fpr[6] = cpu->ps1[6] = r; }   /* fmadds f6, f6, f5, f4 */
label_80232540:;
    ppc_fp_available_inline(cpu, 0x80232540);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[6]);   /* stfs f6,192(r26) */
label_80232544:;
    ppc_fp_available_inline(cpu, 0x80232544);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80232548:;
    ppc_fp_available_inline(cpu, 0x80232548);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)444);   /* lfs f4,444(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_8023254C:;
    ppc_fp_available_inline(cpu, 0x8023254C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[4], cpu->fpr[3], true, false, false, &r)) cpu->fpr[5] = cpu->ps1[5] = r; }   /* fmadds f5, f5, f4, f3 */
label_80232550:;
    ppc_fp_available_inline(cpu, 0x80232550);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[5]);   /* stfs f5,196(r26) */
label_80232554:;
    ppc_fp_available_inline(cpu, 0x80232554);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80232558:;
    ppc_fp_available_inline(cpu, 0x80232558);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)448);   /* lfs f3,448(r25) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023255C:;
    ppc_fp_available_inline(cpu, 0x8023255C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[3], cpu->fpr[0], true, false, false, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fmadds f3, f4, f3, f0 */
label_80232560:;
    ppc_fp_available_inline(cpu, 0x80232560);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)200, (f32)cpu->fpr[3]);   /* stfs f3,200(r26) */
label_80232564:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-31452);   /* lwz r0,-31452(r13) */
label_80232568:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8023256C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802326B4;   /* 12, 2, 0x802326B4 */
label_80232570:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232570);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)452);   /* lfs f0,452(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232574:;
    ppc_fp_available_inline(cpu, 0x80232574);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 7u, 0u);   /* fmuls f0, f7, f0 */
label_80232578:;
    ppc_fp_available_inline(cpu, 0x80232578);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[0]);   /* stfs f0,188(r26) */
label_8023257C:;
    ppc_fp_available_inline(cpu, 0x8023257C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)456);   /* lfs f0,456(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232580:;
    ppc_fp_available_inline(cpu, 0x80232580);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 6u, 0u);   /* fmuls f0, f6, f0 */
label_80232584:;
    ppc_fp_available_inline(cpu, 0x80232584);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[0]);   /* stfs f0,192(r26) */
label_80232588:;
    ppc_fp_available_inline(cpu, 0x80232588);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)460);   /* lfs f0,460(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023258C:;
    ppc_fp_available_inline(cpu, 0x8023258C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 5u, 0u);   /* fmuls f0, f5, f0 */
label_80232590:;
    ppc_fp_available_inline(cpu, 0x80232590);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[0]);   /* stfs f0,196(r26) */
label_80232594:;
    ppc_fp_available_inline(cpu, 0x80232594);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)464);   /* lfs f0,464(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232598:;
    ppc_fp_available_inline(cpu, 0x80232598);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 3u, 0u);   /* fmuls f0, f3, f0 */
label_8023259C:;
    ppc_fp_available_inline(cpu, 0x8023259C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)200, (f32)cpu->fpr[0]);   /* stfs f0,200(r26) */
label_802325A0:;
    goto label_802326B4;   /* b 0x802326B4 */
label_802325A4:;
    cpu->downcount -= 18u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802325A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_802325A8:;
    ppc_fp_available_inline(cpu, 0x802325A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)436);   /* lfs f4,436(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802325AC:;
    ppc_fp_available_inline(cpu, 0x802325AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)188);   /* lfs f0,188(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802325B0:;
    ppc_fp_available_inline(cpu, 0x802325B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)192);   /* lfs f3,192(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802325B4:;
    ppc_fp_available_inline(cpu, 0x802325B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[4], cpu->fpr[0], true, false, false, &r)) cpu->fpr[6] = cpu->ps1[6] = r; }   /* fmadds f6, f5, f4, f0 */
label_802325B8:;
    ppc_fp_available_inline(cpu, 0x802325B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)196);   /* lfs f0,196(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802325BC:;
    ppc_fp_available_inline(cpu, 0x802325BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[6]);   /* stfs f6,188(r26) */
label_802325C0:;
    ppc_fp_available_inline(cpu, 0x802325C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_802325C4:;
    ppc_fp_available_inline(cpu, 0x802325C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)440);   /* lfs f4,440(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802325C8:;
    ppc_fp_available_inline(cpu, 0x802325C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[4], cpu->fpr[3], true, false, false, &r)) cpu->fpr[5] = cpu->ps1[5] = r; }   /* fmadds f5, f5, f4, f3 */
label_802325CC:;
    ppc_fp_available_inline(cpu, 0x802325CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[5]);   /* stfs f5,192(r26) */
label_802325D0:;
    ppc_fp_available_inline(cpu, 0x802325D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802325D4:;
    ppc_fp_available_inline(cpu, 0x802325D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)444);   /* lfs f3,444(r25) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802325D8:;
    ppc_fp_available_inline(cpu, 0x802325D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[3], cpu->fpr[0], true, false, false, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fmadds f3, f4, f3, f0 */
label_802325DC:;
    ppc_fp_available_inline(cpu, 0x802325DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[3]);   /* stfs f3,196(r26) */
label_802325E0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-31452);   /* lwz r0,-31452(r13) */
label_802325E4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_802325E8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232610;   /* 12, 2, 0x80232610 */
label_802325EC:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802325EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)452);   /* lfs f0,452(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802325F0:;
    ppc_fp_available_inline(cpu, 0x802325F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 6u, 0u);   /* fmuls f0, f6, f0 */
label_802325F4:;
    ppc_fp_available_inline(cpu, 0x802325F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[0]);   /* stfs f0,188(r26) */
label_802325F8:;
    ppc_fp_available_inline(cpu, 0x802325F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)456);   /* lfs f0,456(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802325FC:;
    ppc_fp_available_inline(cpu, 0x802325FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 5u, 0u);   /* fmuls f0, f5, f0 */
label_80232600:;
    ppc_fp_available_inline(cpu, 0x80232600);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[0]);   /* stfs f0,192(r26) */
label_80232604:;
    ppc_fp_available_inline(cpu, 0x80232604);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)460);   /* lfs f0,460(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232608:;
    ppc_fp_available_inline(cpu, 0x80232608);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 3u, 0u);   /* fmuls f0, f3, f0 */
label_8023260C:;
    ppc_fp_available_inline(cpu, 0x8023260C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[0]);   /* stfs f0,196(r26) */
label_80232610:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232610);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80232614:;
    ppc_fp_available_inline(cpu, 0x80232614);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)252);   /* lfs f2,252(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80232618:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_8023261C:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80232620:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80232624:;
    cpu->gpr[3] = 6u;   /* li r3,6 */
label_80232628:;
    cpu->lr = 0x8023262Cu;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8023262Cu))
        return 0x8023262Cu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8023262C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023262C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)200, (f32)cpu->fpr[1]);   /* stfs f1,200(r26) */
label_80232630:;
    goto label_802326B4;   /* b 0x802326B4 */
label_80232634:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232634);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80232638:;
    ppc_fp_available_inline(cpu, 0x80232638);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)252);   /* lfs f2,252(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8023263C:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80232640:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80232644:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80232648:;
    cpu->gpr[3] = 6u;   /* li r3,6 */
label_8023264C:;
    cpu->lr = 0x80232650u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80232650u))
        return 0x80232650u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80232650:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232650);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)200, (f32)cpu->fpr[1]);   /* stfs f1,200(r26) */
label_80232654:;
    ppc_fp_available_inline(cpu, 0x80232654);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80232658:;
    ppc_fp_available_inline(cpu, 0x80232658);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)240);   /* lfs f2,240(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8023265C:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80232660:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80232664:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80232668:;
    cpu->gpr[3] = 3u;   /* li r3,3 */
label_8023266C:;
    cpu->lr = 0x80232670u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80232670u))
        return 0x80232670u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80232670:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232670);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[1]);   /* stfs f1,188(r26) */
label_80232674:;
    ppc_fp_available_inline(cpu, 0x80232674);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80232678:;
    ppc_fp_available_inline(cpu, 0x80232678);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)244);   /* lfs f2,244(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8023267C:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80232680:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80232684:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80232688:;
    cpu->gpr[3] = 4u;   /* li r3,4 */
label_8023268C:;
    cpu->lr = 0x80232690u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80232690u))
        return 0x80232690u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80232690:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232690);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[1]);   /* stfs f1,192(r26) */
label_80232694:;
    ppc_fp_available_inline(cpu, 0x80232694);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80232698:;
    ppc_fp_available_inline(cpu, 0x80232698);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)248);   /* lfs f2,248(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8023269C:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_802326A0:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_802326A4:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_802326A8:;
    cpu->gpr[3] = 5u;   /* li r3,5 */
label_802326AC:;
    cpu->lr = 0x802326B0u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x802326B0u))
        return 0x802326B0u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_802326B0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802326B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[1]);   /* stfs f1,196(r26) */
label_802326B4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)144);   /* lwz r0,144(r25) */
label_802326B8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_802326BC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802326DC;   /* 12, 2, 0x802326DC */
label_802326C0:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802326C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)348);   /* lfs f3,348(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802326C4:;
    ppc_fp_available_inline(cpu, 0x802326C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)188);   /* lfs f4,188(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802326C8:;
    ppc_fp_available_inline(cpu, 0x802326C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)352);   /* lfs f0,352(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802326CC:;
    ppc_fp_available_inline(cpu, 0x802326CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 3u, 4u);   /* fmuls f3, f3, f4 */
label_802326D0:;
    ppc_fp_available_inline(cpu, 0x802326D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 4u);   /* fmuls f0, f0, f4 */
label_802326D4:;
    ppc_fp_available_inline(cpu, 0x802326D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[3]);   /* stfs f3,192(r26) */
label_802326D8:;
    ppc_fp_available_inline(cpu, 0x802326D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[0]);   /* stfs f0,196(r26) */
label_802326DC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)76);   /* lwz r0,76(r25) */
label_802326E0:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm. r0,r0,0,30,30 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_802326E4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80232788;   /* 4, 2, 0x80232788 */
label_802326E8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802326E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)188);   /* lfs f3,188(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802326EC:;
    ppc_fp_available_inline(cpu, 0x802326EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802326F0:;
    ppc_fp_available_inline(cpu, 0x802326F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_802326F4:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80232700;   /* 4, 0, 0x80232700 */
label_802326F8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802326F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[0]);   /* stfs f0,188(r26) */
label_802326FC:;
    goto label_80232710;   /* b 0x80232710 */
label_80232700:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232700);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21708);   /* lfs f0,-21708(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232704:;
    ppc_fp_available_inline(cpu, 0x80232704);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_80232708:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80232710;   /* 4, 1, 0x80232710 */
label_8023270C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023270C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[0]);   /* stfs f0,188(r26) */
label_80232710:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232710);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)192);   /* lfs f3,192(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232714:;
    ppc_fp_available_inline(cpu, 0x80232714);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232718:;
    ppc_fp_available_inline(cpu, 0x80232718);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_8023271C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80232728;   /* 4, 0, 0x80232728 */
label_80232720:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232720);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[0]);   /* stfs f0,192(r26) */
label_80232724:;
    goto label_80232738;   /* b 0x80232738 */
label_80232728:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232728);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21708);   /* lfs f0,-21708(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023272C:;
    ppc_fp_available_inline(cpu, 0x8023272C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_80232730:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80232738;   /* 4, 1, 0x80232738 */
label_80232734:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232734);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[0]);   /* stfs f0,192(r26) */
label_80232738:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232738);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)196);   /* lfs f3,196(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023273C:;
    ppc_fp_available_inline(cpu, 0x8023273C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232740:;
    ppc_fp_available_inline(cpu, 0x80232740);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_80232744:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80232750;   /* 4, 0, 0x80232750 */
label_80232748:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232748);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[0]);   /* stfs f0,196(r26) */
label_8023274C:;
    goto label_80232760;   /* b 0x80232760 */
label_80232750:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232750);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21708);   /* lfs f0,-21708(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232754:;
    ppc_fp_available_inline(cpu, 0x80232754);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_80232758:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80232760;   /* 4, 1, 0x80232760 */
label_8023275C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023275C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[0]);   /* stfs f0,196(r26) */
label_80232760:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232760);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)200);   /* lfs f3,200(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232764:;
    ppc_fp_available_inline(cpu, 0x80232764);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232768:;
    ppc_fp_available_inline(cpu, 0x80232768);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_8023276C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80232778;   /* 4, 0, 0x80232778 */
label_80232770:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232770);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)200, (f32)cpu->fpr[0]);   /* stfs f0,200(r26) */
label_80232774:;
    goto label_80232788;   /* b 0x80232788 */
label_80232778:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232778);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21708);   /* lfs f0,-21708(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023277C:;
    ppc_fp_available_inline(cpu, 0x8023277C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_80232780:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80232788;   /* 4, 1, 0x80232788 */
label_80232784:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232784);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)200, (f32)cpu->fpr[0]);   /* stfs f0,200(r26) */
label_80232788:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r3,24(r29) */
label_8023278C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r30, 2, 0, 29 */
label_80232790:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lwzx r0, r3, r0 */
label_80232794:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000100u;   /* rlwinm r0,r0,0,23,23 */
label_80232798:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(256u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0100 */
label_8023279C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_802327E0;   /* 4, 2, 0x802327E0 */
label_802327A0:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802327A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_802327A4:;
    ppc_fp_available_inline(cpu, 0x802327A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f2,-21712(r2) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_802327A8:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_802327AC:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_802327B0:;
    cpu->gpr[3] = 10u;   /* li r3,10 */
label_802327B4:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_802327B8:;
    cpu->lr = 0x802327BCu;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x802327BCu))
        return 0x802327BCu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_802327BC:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802327BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)220, (f32)cpu->fpr[1]);   /* stfs f1,220(r26) */
label_802327C0:;
    ppc_fp_available_inline(cpu, 0x802327C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_802327C4:;
    ppc_fp_available_inline(cpu, 0x802327C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f2,-21712(r2) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_802327C8:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_802327CC:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_802327D0:;
    cpu->gpr[3] = 11u;   /* li r3,11 */
label_802327D4:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_802327D8:;
    cpu->lr = 0x802327DCu;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x802327DCu))
        return 0x802327DCu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_802327DC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802327DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)224, (f32)cpu->fpr[1]);   /* stfs f1,224(r26) */
label_802327E0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)76);   /* lwz r0,76(r25) */
label_802327E4:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00020000u;   /* rlwinm. r0,r0,0,14,14 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_802327E8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8023280C;   /* 12, 2, 0x8023280C */
label_802327EC:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802327EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)176);   /* lfs f3,176(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802327F0:;
    ppc_fp_available_inline(cpu, 0x802327F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)164);   /* lfs f0,164(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802327F4:;
    ppc_fp_available_inline(cpu, 0x802327F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)128, false, 0u, false, 0x802327F4u);   /* psq_l f1, 128(r26), 0, 0 */
label_802327F8:;
    ppc_fp_available_inline(cpu, 0x802327F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)136);   /* lfs f2,136(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_802327FC:;
    ppc_fp_available_inline(cpu, 0x802327FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)404, false, 0u, false, 0x802327FCu);   /* psq_st f1, 404(r26), 0, 0 */
label_80232800:;
    ppc_fp_available_inline(cpu, 0x80232800);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)412, (f32)cpu->fpr[2]);   /* stfs f2,412(r26) */
label_80232804:;
    ppc_fp_available_inline(cpu, 0x80232804);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)416, (f32)cpu->fpr[0]);   /* stfs f0,416(r26) */
label_80232808:;
    ppc_fp_available_inline(cpu, 0x80232808);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)420, (f32)cpu->fpr[3]);   /* stfs f3,420(r26) */
label_8023280C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)76);   /* lwz r0,76(r25) */
label_80232810:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000800u;   /* rlwinm. r0,r0,0,20,20 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80232814:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802328A8;   /* 12, 2, 0x802328A8 */
label_80232818:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232818);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)128);   /* lfs f3,128(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023281C:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80232820:;
    ppc_fp_available_inline(cpu, 0x80232820);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)0);   /* lfs f0,0(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232824:;
    ppc_fp_available_inline(cpu, 0x80232824);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], false);   /* fcmpu cr0, f3, f0 */
label_80232828:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80232850;   /* 4, 2, 0x80232850 */
label_8023282C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023282C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)132);   /* lfs f3,132(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232830:;
    ppc_fp_available_inline(cpu, 0x80232830);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lfs f0,4(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232834:;
    ppc_fp_available_inline(cpu, 0x80232834);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], false);   /* fcmpu cr0, f3, f0 */
label_80232838:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80232850;   /* 4, 2, 0x80232850 */
label_8023283C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023283C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)136);   /* lfs f3,136(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232840:;
    ppc_fp_available_inline(cpu, 0x80232840);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lfs f0,8(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232844:;
    ppc_fp_available_inline(cpu, 0x80232844);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], false);   /* fcmpu cr0, f3, f0 */
label_80232848:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80232850;   /* 4, 2, 0x80232850 */
label_8023284C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_80232850:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[0] ? (u32)__builtin_clz(cpu->gpr[0]) : 32u;   /* cntlzw r0, r0 */
label_80232854:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm. r0, r0, 27, 5, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80232858:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802328A8;   /* 12, 2, 0x802328A8 */
label_8023285C:;
    cpu->downcount -= 19u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023285C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)136);   /* lfs f3,136(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232860:;
    cpu->gpr[3] = cpu->gpr[26] + 372u;   /* addi r3,r26,372 */
label_80232864:;
    ppc_fp_available_inline(cpu, 0x80232864);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lfs f0,8(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232868:;
    cpu->gpr[5] = cpu->gpr[1] + 8u;   /* addi r5,r1,8 */
label_8023286C:;
    ppc_fp_available_inline(cpu, 0x8023286C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)132);   /* lfs f5,132(r26) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80232870:;
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
label_80232874:;
    ppc_fp_available_inline(cpu, 0x80232874);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 2u, 3u, 0u);   /* fsubs f2, f3, f0 */
label_80232878:;
    ppc_fp_available_inline(cpu, 0x80232878);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lfs f4,4(r27) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_8023287C:;
    ppc_fp_available_inline(cpu, 0x8023287C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)128);   /* lfs f3,128(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232880:;
    ppc_fp_available_inline(cpu, 0x80232880);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)0);   /* lfs f0,0(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232884:;
    ppc_fp_available_inline(cpu, 0x80232884);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 4u, 5u, 4u);   /* fsubs f4, f5, f4 */
label_80232888:;
    ppc_fp_available_inline(cpu, 0x80232888);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[2]);   /* stfs f2,16(r1) */
label_8023288C:;
    ppc_fp_available_inline(cpu, 0x8023288C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 3u, 0u);   /* fsubs f0, f3, f0 */
label_80232890:;
    ppc_fp_available_inline(cpu, 0x80232890);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)12, (f32)cpu->fpr[4]);   /* stfs f4,12(r1) */
label_80232894:;
    ppc_fp_available_inline(cpu, 0x80232894);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)8, (f32)cpu->fpr[0]);   /* stfs f0,8(r1) */
label_80232898:;
    ppc_fp_available_inline(cpu, 0x80232898);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x80232898u);   /* psq_l f1, 0(r5), 0, 0 */
label_8023289C:;
    ppc_fp_available_inline(cpu, 0x8023289C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8023289Cu);   /* psq_st f1, 0(r3), 0, 0 */
label_802328A0:;
    ppc_fp_available_inline(cpu, 0x802328A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)380, (f32)cpu->fpr[2]);   /* stfs f2,380(r26) */
label_802328A4:;
    cpu->lr = 0x802328A8u;   /* continuation of the call at 802328A4 */
    return 0x805F98D0u;
label_802328A8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_802328AC:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 208u;   /* addi r11,r1,208 */
label_802328B0:;
    ppc_fp_available_inline(cpu, 0x802328B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)248, false, 0u, false, 0x802328B0u);   /* psq_l f31, 248(r1), 0, 0 */
label_802328B4:;
    ppc_fp_available_inline(cpu, 0x802328B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)240);   /* lfd f31,240(r1) */
label_802328B8:;
    ppc_fp_available_inline(cpu, 0x802328B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)232, false, 0u, false, 0x802328B8u);   /* psq_l f30, 232(r1), 0, 0 */
label_802328BC:;
    ppc_fp_available_inline(cpu, 0x802328BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)224);   /* lfd f30,224(r1) */
label_802328C0:;
    ppc_fp_available_inline(cpu, 0x802328C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)216, false, 0u, false, 0x802328C0u);   /* psq_l f29, 216(r1), 0, 0 */
label_802328C4:;
    ppc_fp_available_inline(cpu, 0x802328C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)208);   /* lfd f29,208(r1) */
label_802328C8:;
    cpu->lr = 0x802328CCu;   /* continuation of the call at 802328C8 */
    return 0x80695EE8u;
}

u32 tls_native_fn_80231C04(CPUState* cpu) {
    goto label_80231C04;   /* the region is a graph: enter at the row's pc */
label_80231C04:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231C04);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)88);   /* lfs f2,88(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80231C08:;
    cpu->gpr[3] = cpu->gpr[1] + 128u;   /* addi r3,r1,128 */
label_80231C0C:;
    ppc_fp_available_inline(cpu, 0x80231C0C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)0, false, 0u, false, 0x80231C0Cu);   /* psq_l f1, 0(r31), 0, 0 */
label_80231C10:;
    ppc_fp_available_inline(cpu, 0x80231C10);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x80231C10u);   /* psq_st f1, 0(r3), 0, 0 */
label_80231C14:;
    ppc_fp_available_inline(cpu, 0x80231C14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)136, (f32)cpu->fpr[2]);   /* stfs f2,136(r1) */
label_80231C18:;
    goto label_80231C28;   /* b 0x80231C28 */
label_80231C28:;
    cpu->downcount -= 41u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231C28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lfs f5,128(r1) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80231C2C:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_80231C30:;
    ppc_fp_available_inline(cpu, 0x80231C30);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)208);   /* lfs f4,208(r24) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231C34:;
    ppc_fp_available_inline(cpu, 0x80231C34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lfs f3,132(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231C38:;
    ppc_fp_available_inline(cpu, 0x80231C38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 10u, 5u, 4u);   /* fadds f10, f5, f4 */
label_80231C3C:;
    ppc_fp_available_inline(cpu, 0x80231C3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)212);   /* lfs f0,212(r24) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231C40:;
    ppc_fp_available_inline(cpu, 0x80231C40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80231C44:;
    ppc_fp_available_inline(cpu, 0x80231C44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 9u, 3u, 0u);   /* fadds f9, f3, f0 */
label_80231C48:;
    ppc_fp_available_inline(cpu, 0x80231C48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)136);   /* lfs f4,136(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231C4C:;
    ppc_fp_available_inline(cpu, 0x80231C4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)216);   /* lfs f3,216(r24) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231C50:;
    ppc_fp_available_inline(cpu, 0x80231C50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 11u, 10u, 5u);   /* fmuls f11, f10, f5 */
label_80231C54:;
    ppc_fp_available_inline(cpu, 0x80231C54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)140);   /* lfs f0,140(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231C58:;
    ppc_fp_available_inline(cpu, 0x80231C58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 8u, 4u, 3u);   /* fadds f8, f4, f3 */
label_80231C5C:;
    ppc_fp_available_inline(cpu, 0x80231C5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 12u, 9u, 5u);   /* fmuls f12, f9, f5 */
label_80231C60:;
    ppc_fp_available_inline(cpu, 0x80231C60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)144);   /* lfs f3,144(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231C64:;
    ppc_fp_available_inline(cpu, 0x80231C64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 7u, 0u, 11u);   /* fadds f7, f0, f11 */
label_80231C68:;
    ppc_fp_available_inline(cpu, 0x80231C68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 13u, 8u, 5u);   /* fmuls f13, f8, f5 */
label_80231C6C:;
    ppc_fp_available_inline(cpu, 0x80231C6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)116, false, 0u, false, 0x80231C6Cu);   /* psq_l f1, 116(r26), 0, 0 */
label_80231C70:;
    ppc_fp_available_inline(cpu, 0x80231C70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)148);   /* lfs f0,148(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231C74:;
    ppc_fp_available_inline(cpu, 0x80231C74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 6u, 3u, 12u);   /* fadds f6, f3, f12 */
label_80231C78:;
    ppc_fp_available_inline(cpu, 0x80231C78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)128, false, 0u, false, 0x80231C78u);   /* psq_st f1, 128(r26), 0, 0 */
label_80231C7C:;
    ppc_fp_available_inline(cpu, 0x80231C7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 5u, 0u, 13u);   /* fadds f5, f0, f13 */
label_80231C80:;
    ppc_fp_available_inline(cpu, 0x80231C80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)128);   /* lfs f3,128(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231C84:;
    ppc_fp_available_inline(cpu, 0x80231C84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)124);   /* lfs f2,124(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80231C88:;
    ppc_fp_available_inline(cpu, 0x80231C88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 4u, 3u, 7u);   /* fadds f4, f3, f7 */
label_80231C8C:;
    ppc_fp_available_inline(cpu, 0x80231C8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)132);   /* lfs f0,132(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231C90:;
    ppc_fp_available_inline(cpu, 0x80231C90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)128, (f32)cpu->fpr[10]);   /* stfs f10,128(r1) */
label_80231C94:;
    ppc_fp_available_inline(cpu, 0x80231C94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 3u, 0u, 6u);   /* fadds f3, f0, f6 */
label_80231C98:;
    ppc_fp_available_inline(cpu, 0x80231C98);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 2u, 5u);   /* fadds f0, f2, f5 */
label_80231C9C:;
    ppc_fp_available_inline(cpu, 0x80231C9C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)132, (f32)cpu->fpr[9]);   /* stfs f9,132(r1) */
label_80231CA0:;
    ppc_fp_available_inline(cpu, 0x80231CA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)136, (f32)cpu->fpr[8]);   /* stfs f8,136(r1) */
label_80231CA4:;
    ppc_fp_available_inline(cpu, 0x80231CA4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)68, (f32)cpu->fpr[11]);   /* stfs f11,68(r1) */
label_80231CA8:;
    ppc_fp_available_inline(cpu, 0x80231CA8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)72, (f32)cpu->fpr[12]);   /* stfs f12,72(r1) */
label_80231CAC:;
    ppc_fp_available_inline(cpu, 0x80231CAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)76, (f32)cpu->fpr[13]);   /* stfs f13,76(r1) */
label_80231CB0:;
    ppc_fp_available_inline(cpu, 0x80231CB0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)140, (f32)cpu->fpr[7]);   /* stfs f7,140(r26) */
label_80231CB4:;
    ppc_fp_available_inline(cpu, 0x80231CB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)144, (f32)cpu->fpr[6]);   /* stfs f6,144(r26) */
label_80231CB8:;
    ppc_fp_available_inline(cpu, 0x80231CB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)148, (f32)cpu->fpr[5]);   /* stfs f5,148(r26) */
label_80231CBC:;
    ppc_fp_available_inline(cpu, 0x80231CBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)128, (f32)cpu->fpr[4]);   /* stfs f4,128(r26) */
label_80231CC0:;
    ppc_fp_available_inline(cpu, 0x80231CC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)132, (f32)cpu->fpr[3]);   /* stfs f3,132(r26) */
label_80231CC4:;
    ppc_fp_available_inline(cpu, 0x80231CC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)136, (f32)cpu->fpr[0]);   /* stfs f0,136(r26) */
label_80231CC8:;
    cpu->lr = 0x80231CCCu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x80231508u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x80231508u, &tls_cyc);   /* in-block call 0x80231508 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80231CCCu))
        return 0x80231CCCu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80231CCC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)48);   /* lwz r3,48(r29) */
label_80231CD0:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80231CD4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231CEC;   /* 12, 2, 0x80231CEC */
label_80231CD8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[31] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r31, r30, 2, 0, 29 */
label_80231CDC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[31]);   /* lwzx r0, r3, r31 */
label_80231CE0:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000020u;   /* rlwinm r0,r0,0,26,26 */
label_80231CE4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(32u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0020 */
label_80231CE8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231D68;   /* 12, 2, 0x80231D68 */
label_80231CEC:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r3,24(r29) */
label_80231CF0:;
    cpu->gpr[31] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r31, r30, 2, 0, 29 */
label_80231CF4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[31]);   /* lwzx r0, r3, r31 */
label_80231CF8:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000040u;   /* rlwinm r0,r0,0,25,25 */
label_80231CFC:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(64u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0040 */
label_80231D00:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80231D34;   /* 4, 2, 0x80231D34 */
label_80231D04:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231D04);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80231D08:;
    ppc_fp_available_inline(cpu, 0x80231D08);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)300);   /* lfs f2,300(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80231D0C:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80231D10:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80231D14:;
    cpu->gpr[3] = 18u;   /* li r3,18 */
label_80231D18:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_80231D1C:;
    cpu->lr = 0x80231D20u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80231D20u))
        return 0x80231D20u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80231D20:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231D20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 3u, 1u);   /* frsp f3, f1 */
label_80231D24:;
    ppc_fp_available_inline(cpu, 0x80231D24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)168);   /* lfs f0,168(r24) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231D28:;
    ppc_fp_available_inline(cpu, 0x80231D28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 3u, 0u);   /* fmuls f0, f3, f0 */
label_80231D2C:;
    ppc_fp_available_inline(cpu, 0x80231D2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)204, (f32)cpu->fpr[0]);   /* stfs f0,204(r26) */
label_80231D30:;
    goto label_80231D68;   /* b 0x80231D68 */
label_80231D34:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231D34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)492);   /* lfs f4,492(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231D38:;
    ppc_fp_available_inline(cpu, 0x80231D38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)168);   /* lfs f0,168(r24) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231D3C:;
    ppc_fp_available_inline(cpu, 0x80231D3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f3,-31456(r13) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231D40:;
    ppc_fp_available_inline(cpu, 0x80231D40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 4u, 4u, 0u);   /* fmuls f4, f4, f0 */
label_80231D44:;
    ppc_fp_available_inline(cpu, 0x80231D44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)204);   /* lfs f0,204(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231D48:;
    ppc_fp_available_inline(cpu, 0x80231D48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[3], cpu->fpr[4], cpu->fpr[0], true, false, false, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fmadds f3, f3, f4, f0 */
label_80231D4C:;
    ppc_fp_available_inline(cpu, 0x80231D4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)204, (f32)cpu->fpr[3]);   /* stfs f3,204(r26) */
label_80231D50:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-31452);   /* lwz r0,-31452(r13) */
label_80231D54:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80231D58:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231D68;   /* 12, 2, 0x80231D68 */
label_80231D5C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231D5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)496);   /* lfs f0,496(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231D60:;
    ppc_fp_available_inline(cpu, 0x80231D60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 3u, 0u);   /* fmuls f0, f3, f0 */
label_80231D64:;
    ppc_fp_available_inline(cpu, 0x80231D64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)204, (f32)cpu->fpr[0]);   /* stfs f0,204(r26) */
label_80231D68:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)48);   /* lwz r3,48(r29) */
label_80231D6C:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80231D70:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231D84;   /* 12, 2, 0x80231D84 */
label_80231D74:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[31]);   /* lwzx r0, r3, r31 */
label_80231D78:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000040u;   /* rlwinm r0,r0,0,25,25 */
label_80231D7C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(64u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0040 */
label_80231D80:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231E9C;   /* 12, 2, 0x80231E9C */
label_80231D84:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r3,24(r29) */
label_80231D88:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r30, 2, 0, 29 */
label_80231D8C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lwzx r0, r3, r0 */
label_80231D90:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000080u;   /* rlwinm r0,r0,0,24,24 */
label_80231D94:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(128u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0080 */
label_80231D98:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80231E08;   /* 4, 2, 0x80231E08 */
label_80231D9C:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)156);   /* lwz r0,156(r25) */
label_80231DA0:;
    ppc_fp_available_inline(cpu, 0x80231DA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80231DA4:;
    ppc_fp_available_inline(cpu, 0x80231DA4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)304);   /* lfs f2,304(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80231DA8:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80231DAC:;
    cpu->gpr[23] = cpu->gpr[0] & 0x00000001u;   /* rlwinm r23,r0,0,31,31 */
label_80231DB0:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80231DB4:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80231DB8:;
    cpu->gpr[3] = 19u;   /* li r3,19 */
label_80231DBC:;
    cpu->lr = 0x80231DC0u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80231DC0u))
        return 0x80231DC0u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80231DC0:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231DC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)208, (f32)cpu->fpr[1]);   /* stfs f1,208(r26) */
label_80231DC4:;
    ppc_fp_available_inline(cpu, 0x80231DC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80231DC8:;
    ppc_fp_available_inline(cpu, 0x80231DC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)308);   /* lfs f2,308(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80231DCC:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80231DD0:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80231DD4:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80231DD8:;
    cpu->gpr[3] = 20u;   /* li r3,20 */
label_80231DDC:;
    cpu->lr = 0x80231DE0u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80231DE0u))
        return 0x80231DE0u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80231DE0:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231DE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)212, (f32)cpu->fpr[1]);   /* stfs f1,212(r26) */
label_80231DE4:;
    ppc_fp_available_inline(cpu, 0x80231DE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80231DE8:;
    ppc_fp_available_inline(cpu, 0x80231DE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)312);   /* lfs f2,312(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80231DEC:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80231DF0:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80231DF4:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80231DF8:;
    cpu->gpr[3] = 21u;   /* li r3,21 */
label_80231DFC:;
    cpu->lr = 0x80231E00u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80231E00u))
        return 0x80231E00u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80231E00:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231E00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)216, (f32)cpu->fpr[1]);   /* stfs f1,216(r26) */
label_80231E04:;
    goto label_80231E74;   /* b 0x80231E74 */
label_80231E08:;
    cpu->downcount -= 18u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231E08);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80231E0C:;
    ppc_fp_available_inline(cpu, 0x80231E0C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)528);   /* lfs f4,528(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231E10:;
    ppc_fp_available_inline(cpu, 0x80231E10);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)208);   /* lfs f0,208(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231E14:;
    ppc_fp_available_inline(cpu, 0x80231E14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)212);   /* lfs f3,212(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231E18:;
    ppc_fp_available_inline(cpu, 0x80231E18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[4], cpu->fpr[0], true, false, false, &r)) cpu->fpr[6] = cpu->ps1[6] = r; }   /* fmadds f6, f5, f4, f0 */
label_80231E1C:;
    ppc_fp_available_inline(cpu, 0x80231E1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)216);   /* lfs f0,216(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231E20:;
    ppc_fp_available_inline(cpu, 0x80231E20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)208, (f32)cpu->fpr[6]);   /* stfs f6,208(r26) */
label_80231E24:;
    ppc_fp_available_inline(cpu, 0x80231E24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80231E28:;
    ppc_fp_available_inline(cpu, 0x80231E28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)532);   /* lfs f4,532(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231E2C:;
    ppc_fp_available_inline(cpu, 0x80231E2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[4], cpu->fpr[3], true, false, false, &r)) cpu->fpr[5] = cpu->ps1[5] = r; }   /* fmadds f5, f5, f4, f3 */
label_80231E30:;
    ppc_fp_available_inline(cpu, 0x80231E30);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)212, (f32)cpu->fpr[5]);   /* stfs f5,212(r26) */
label_80231E34:;
    ppc_fp_available_inline(cpu, 0x80231E34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231E38:;
    ppc_fp_available_inline(cpu, 0x80231E38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)536);   /* lfs f3,536(r25) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231E3C:;
    ppc_fp_available_inline(cpu, 0x80231E3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[3], cpu->fpr[0], true, false, false, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fmadds f3, f4, f3, f0 */
label_80231E40:;
    ppc_fp_available_inline(cpu, 0x80231E40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)216, (f32)cpu->fpr[3]);   /* stfs f3,216(r26) */
label_80231E44:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-31452);   /* lwz r0,-31452(r13) */
label_80231E48:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80231E4C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231E74;   /* 12, 2, 0x80231E74 */
label_80231E50:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231E50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)540);   /* lfs f0,540(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231E54:;
    ppc_fp_available_inline(cpu, 0x80231E54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 6u, 0u);   /* fmuls f0, f6, f0 */
label_80231E58:;
    ppc_fp_available_inline(cpu, 0x80231E58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)208, (f32)cpu->fpr[0]);   /* stfs f0,208(r26) */
label_80231E5C:;
    ppc_fp_available_inline(cpu, 0x80231E5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)544);   /* lfs f0,544(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231E60:;
    ppc_fp_available_inline(cpu, 0x80231E60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 5u, 0u);   /* fmuls f0, f5, f0 */
label_80231E64:;
    ppc_fp_available_inline(cpu, 0x80231E64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)212, (f32)cpu->fpr[0]);   /* stfs f0,212(r26) */
label_80231E68:;
    ppc_fp_available_inline(cpu, 0x80231E68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)548);   /* lfs f0,548(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231E6C:;
    ppc_fp_available_inline(cpu, 0x80231E6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 3u, 0u);   /* fmuls f0, f3, f0 */
label_80231E70:;
    ppc_fp_available_inline(cpu, 0x80231E70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)216, (f32)cpu->fpr[0]);   /* stfs f0,216(r26) */
label_80231E74:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)160);   /* lwz r0,160(r25) */
label_80231E78:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80231E7C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231E9C;   /* 12, 2, 0x80231E9C */
label_80231E80:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231E80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)364);   /* lfs f3,364(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231E84:;
    ppc_fp_available_inline(cpu, 0x80231E84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)208);   /* lfs f4,208(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231E88:;
    ppc_fp_available_inline(cpu, 0x80231E88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)368);   /* lfs f0,368(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231E8C:;
    ppc_fp_available_inline(cpu, 0x80231E8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 3u, 4u);   /* fmuls f3, f3, f4 */
label_80231E90:;
    ppc_fp_available_inline(cpu, 0x80231E90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 4u);   /* fmuls f0, f0, f4 */
label_80231E94:;
    ppc_fp_available_inline(cpu, 0x80231E94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)212, (f32)cpu->fpr[3]);   /* stfs f3,212(r26) */
label_80231E98:;
    ppc_fp_available_inline(cpu, 0x80231E98);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)216, (f32)cpu->fpr[0]);   /* stfs f0,216(r26) */
label_80231E9C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)48);   /* lwz r3,48(r29) */
label_80231EA0:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80231EA4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231EB8;   /* 12, 2, 0x80231EB8 */
label_80231EA8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[31]);   /* lwzx r0, r3, r31 */
label_80231EAC:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000008u;   /* rlwinm r0,r0,0,28,28 */
label_80231EB0:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0008 */
label_80231EB4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232354;   /* 12, 2, 0x80232354 */
label_80231EB8:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r3,24(r29) */
label_80231EBC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r30, 2, 0, 29 */
label_80231EC0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lwzx r0, r3, r0 */
label_80231EC4:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000008u;   /* rlwinm r0,r0,0,28,28 */
label_80231EC8:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0008 */
label_80231ECC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80231F60;   /* 4, 2, 0x80231F60 */
label_80231ED0:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)132);   /* lwz r0,132(r25) */
label_80231ED4:;
    ppc_fp_available_inline(cpu, 0x80231ED4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80231ED8:;
    ppc_fp_available_inline(cpu, 0x80231ED8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)256);   /* lfs f2,256(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80231EDC:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80231EE0:;
    cpu->gpr[23] = cpu->gpr[0] & 0x00000001u;   /* rlwinm r23,r0,0,31,31 */
label_80231EE4:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80231EE8:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80231EEC:;
    cpu->gpr[3] = 7u;   /* li r3,7 */
label_80231EF0:;
    cpu->lr = 0x80231EF4u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80231EF4u))
        return 0x80231EF4u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80231EF4:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231EF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)152, (f32)cpu->fpr[1]);   /* stfs f1,152(r26) */
label_80231EF8:;
    ppc_fp_available_inline(cpu, 0x80231EF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80231EFC:;
    ppc_fp_available_inline(cpu, 0x80231EFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)260);   /* lfs f2,260(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80231F00:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80231F04:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80231F08:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80231F0C:;
    cpu->gpr[3] = 8u;   /* li r3,8 */
label_80231F10:;
    cpu->lr = 0x80231F14u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80231F14u))
        return 0x80231F14u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80231F14:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231F14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)156, (f32)cpu->fpr[1]);   /* stfs f1,156(r26) */
label_80231F18:;
    ppc_fp_available_inline(cpu, 0x80231F18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80231F1C:;
    ppc_fp_available_inline(cpu, 0x80231F1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)264);   /* lfs f2,264(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80231F20:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80231F24:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80231F28:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80231F2C:;
    cpu->gpr[3] = 9u;   /* li r3,9 */
label_80231F30:;
    cpu->lr = 0x80231F34u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80231F34u))
        return 0x80231F34u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80231F34:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231F34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 0u, 1u);   /* frsp f0, f1 */
label_80231F38:;
    ppc_fp_available_inline(cpu, 0x80231F38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)168);   /* lfs f5,168(r24) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80231F3C:;
    ppc_fp_available_inline(cpu, 0x80231F3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f4,152(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231F40:;
    ppc_fp_available_inline(cpu, 0x80231F40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)156);   /* lfs f3,156(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231F44:;
    ppc_fp_available_inline(cpu, 0x80231F44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 4u, 4u, 5u);   /* fmuls f4, f4, f5 */
label_80231F48:;
    ppc_fp_available_inline(cpu, 0x80231F48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 3u, 5u);   /* fmuls f3, f3, f5 */
label_80231F4C:;
    ppc_fp_available_inline(cpu, 0x80231F4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 5u);   /* fmuls f0, f0, f5 */
label_80231F50:;
    ppc_fp_available_inline(cpu, 0x80231F50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)152, (f32)cpu->fpr[4]);   /* stfs f4,152(r26) */
label_80231F54:;
    ppc_fp_available_inline(cpu, 0x80231F54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)156, (f32)cpu->fpr[3]);   /* stfs f3,156(r26) */
label_80231F58:;
    ppc_fp_available_inline(cpu, 0x80231F58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)160, (f32)cpu->fpr[0]);   /* stfs f0,160(r26) */
label_80231F5C:;
    goto label_80231FDC;   /* b 0x80231FDC */
label_80231F60:;
    cpu->downcount -= 22u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231F60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)368);   /* lfs f0,368(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231F64:;
    ppc_fp_available_inline(cpu, 0x80231F64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)168);   /* lfs f7,168(r24) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_80231F68:;
    ppc_fp_available_inline(cpu, 0x80231F68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80231F6C:;
    ppc_fp_available_inline(cpu, 0x80231F6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 6u, 0u, 7u);   /* fmuls f6, f0, f7 */
label_80231F70:;
    ppc_fp_available_inline(cpu, 0x80231F70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f4,152(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231F74:;
    ppc_fp_available_inline(cpu, 0x80231F74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)156);   /* lfs f3,156(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231F78:;
    ppc_fp_available_inline(cpu, 0x80231F78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)160);   /* lfs f0,160(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231F7C:;
    ppc_fp_available_inline(cpu, 0x80231F7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[6], cpu->fpr[4], true, false, false, &r)) cpu->fpr[6] = cpu->ps1[6] = r; }   /* fmadds f6, f5, f6, f4 */
label_80231F80:;
    ppc_fp_available_inline(cpu, 0x80231F80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)152, (f32)cpu->fpr[6]);   /* stfs f6,152(r26) */
label_80231F84:;
    ppc_fp_available_inline(cpu, 0x80231F84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)372);   /* lfs f5,372(r25) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80231F88:;
    ppc_fp_available_inline(cpu, 0x80231F88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231F8C:;
    ppc_fp_available_inline(cpu, 0x80231F8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 5u, 5u, 7u);   /* fmuls f5, f5, f7 */
label_80231F90:;
    ppc_fp_available_inline(cpu, 0x80231F90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[5], cpu->fpr[3], true, false, false, &r)) cpu->fpr[5] = cpu->ps1[5] = r; }   /* fmadds f5, f4, f5, f3 */
label_80231F94:;
    ppc_fp_available_inline(cpu, 0x80231F94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)156, (f32)cpu->fpr[5]);   /* stfs f5,156(r26) */
label_80231F98:;
    ppc_fp_available_inline(cpu, 0x80231F98);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)376);   /* lfs f4,376(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231F9C:;
    ppc_fp_available_inline(cpu, 0x80231F9C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f3,-31456(r13) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231FA0:;
    ppc_fp_available_inline(cpu, 0x80231FA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 4u, 4u, 7u);   /* fmuls f4, f4, f7 */
label_80231FA4:;
    ppc_fp_available_inline(cpu, 0x80231FA4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[3], cpu->fpr[4], cpu->fpr[0], true, false, false, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fmadds f3, f3, f4, f0 */
label_80231FA8:;
    ppc_fp_available_inline(cpu, 0x80231FA8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)160, (f32)cpu->fpr[3]);   /* stfs f3,160(r26) */
label_80231FAC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-31452);   /* lwz r0,-31452(r13) */
label_80231FB0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80231FB4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80231FDC;   /* 12, 2, 0x80231FDC */
label_80231FB8:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231FB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)380);   /* lfs f0,380(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231FBC:;
    ppc_fp_available_inline(cpu, 0x80231FBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 6u, 0u);   /* fmuls f0, f6, f0 */
label_80231FC0:;
    ppc_fp_available_inline(cpu, 0x80231FC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)152, (f32)cpu->fpr[0]);   /* stfs f0,152(r26) */
label_80231FC4:;
    ppc_fp_available_inline(cpu, 0x80231FC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)384);   /* lfs f0,384(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231FC8:;
    ppc_fp_available_inline(cpu, 0x80231FC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 5u, 0u);   /* fmuls f0, f5, f0 */
label_80231FCC:;
    ppc_fp_available_inline(cpu, 0x80231FCC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)156, (f32)cpu->fpr[0]);   /* stfs f0,156(r26) */
label_80231FD0:;
    ppc_fp_available_inline(cpu, 0x80231FD0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)388);   /* lfs f0,388(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231FD4:;
    ppc_fp_available_inline(cpu, 0x80231FD4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 3u, 0u);   /* fmuls f0, f3, f0 */
label_80231FD8:;
    ppc_fp_available_inline(cpu, 0x80231FD8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)160, (f32)cpu->fpr[0]);   /* stfs f0,160(r26) */
label_80231FDC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)136);   /* lwz r0,136(r25) */
label_80231FE0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80231FE4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232004;   /* 12, 2, 0x80232004 */
label_80231FE8:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80231FE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)340);   /* lfs f3,340(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80231FEC:;
    ppc_fp_available_inline(cpu, 0x80231FEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f4,152(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80231FF0:;
    ppc_fp_available_inline(cpu, 0x80231FF0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)344);   /* lfs f0,344(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80231FF4:;
    ppc_fp_available_inline(cpu, 0x80231FF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 3u, 4u);   /* fmuls f3, f3, f4 */
label_80231FF8:;
    ppc_fp_available_inline(cpu, 0x80231FF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 4u);   /* fmuls f0, f0, f4 */
label_80231FFC:;
    ppc_fp_available_inline(cpu, 0x80231FFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)156, (f32)cpu->fpr[3]);   /* stfs f3,156(r26) */
label_80232000:;
    ppc_fp_available_inline(cpu, 0x80232000);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)160, (f32)cpu->fpr[0]);   /* stfs f0,160(r26) */
label_80232004:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)576);   /* lwz r0,576(r25) */
label_80232008:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8023200C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232354;   /* 12, 2, 0x80232354 */
label_80232010:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r3,24(r29) */
label_80232014:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r30, 2, 0, 29 */
label_80232018:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lwzx r0, r3, r0 */
label_8023201C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000008u;   /* rlwinm r0,r0,0,28,28 */
label_80232020:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0008 */
label_80232024:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232354;   /* 12, 2, 0x80232354 */
label_80232028:;
    cpu->downcount -= 15u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232028);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)584);   /* lfs f3,584(r25) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023202C:;
    ppc_fp_available_inline(cpu, 0x8023202C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)168);   /* lfs f6,168(r24) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
label_80232030:;
    ppc_fp_available_inline(cpu, 0x80232030);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80232034:;
    ppc_fp_available_inline(cpu, 0x80232034);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 29u, 3u, 6u);   /* fmuls f29, f3, f6 */
label_80232038:;
    ppc_fp_available_inline(cpu, 0x80232038);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)156);   /* lfs f4,156(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_8023203C:;
    ppc_fp_available_inline(cpu, 0x8023203C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)132);   /* lfs f3,132(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232040:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)16);   /* lwz r0,16(r24) */
label_80232044:;
    ppc_fp_available_inline(cpu, 0x80232044);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[4], cpu->fpr[3], true, false, false, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fmadds f3, f5, f4, f3 */
label_80232048:;
    ppc_fp_available_inline(cpu, 0x80232048);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)580);   /* lfs f0,580(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023204C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm r0,r0,0,30,30 */
label_80232050:;
    ppc_fp_available_inline(cpu, 0x80232050);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 6u, 0u, 6u);   /* fmuls f6, f0, f6 */
label_80232054:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_80232058:;
    ppc_fp_available_inline(cpu, 0x80232058);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 7u, 3u, 29u);   /* fsubs f7, f3, f29 */
label_8023205C:;
    ppc_fp_available_inline(cpu, 0x8023205C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)600);   /* lfs f0,600(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232060:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80232080;   /* 4, 2, 0x80232080 */
label_80232064:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232064);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)28);   /* lfs f4,28(r28) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80232068:;
    ppc_fp_available_inline(cpu, 0x80232068);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)44);   /* lfs f3,44(r28) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023206C:;
    ppc_fp_available_inline(cpu, 0x8023206C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)12);   /* lfs f5,12(r28) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80232070:;
    ppc_fp_available_inline(cpu, 0x80232070);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 0u, 4u);   /* fadds f0, f0, f4 */
label_80232074:;
    ppc_fp_available_inline(cpu, 0x80232074);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)56, (f32)cpu->fpr[5]);   /* stfs f5,56(r1) */
label_80232078:;
    ppc_fp_available_inline(cpu, 0x80232078);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)60, (f32)cpu->fpr[4]);   /* stfs f4,60(r1) */
label_8023207C:;
    ppc_fp_available_inline(cpu, 0x8023207C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)64, (f32)cpu->fpr[3]);   /* stfs f3,64(r1) */
label_80232080:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232080);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[7], cpu->fpr[0], true);   /* fcmpo cr0, f7, f0 */
label_80232084:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_80232088:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8023227C;   /* 4, 2, 0x8023227C */
label_8023208C:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023208C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)588);   /* lfs f4,588(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80232090:;
    ppc_fp_available_inline(cpu, 0x80232090);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)156);   /* lfs f3,156(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232094:;
    ppc_fp_available_inline(cpu, 0x80232094);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[4]) ^ 0x8000000000000000ull);   /* fneg f4, f4 */
label_80232098:;
    ppc_fp_available_inline(cpu, 0x80232098);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 5u, 3u, 4u);   /* fmuls f5, f3, f4 */
label_8023209C:;
    ppc_fp_available_inline(cpu, 0x8023209C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)156, (f32)cpu->fpr[5]);   /* stfs f5,156(r26) */
label_802320A0:;
    ppc_fp_available_inline(cpu, 0x802320A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802320A4:;
    ppc_fp_available_inline(cpu, 0x802320A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 4u, 6u);   /* fmuls f3, f4, f6 */
label_802320A8:;
    ppc_fp_available_inline(cpu, 0x802320A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[5], cpu->fpr[3], true);   /* fcmpo cr0, f5, f3 */
label_802320AC:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80232128;   /* 4, 0, 0x80232128 */
label_802320B0:;
    cpu->downcount -= 30u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802320B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)120);   /* lfs f4,120(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802320B4:;
    ppc_fp_available_inline(cpu, 0x802320B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)144);   /* lfs f3,144(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802320B8:;
    ppc_fp_available_inline(cpu, 0x802320B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f31,-21712(r2) */
    cpu->ps1[31] = cpu->fpr[31];   /* lfs writes the paired-single half too */
label_802320BC:;
    ppc_fp_available_inline(cpu, 0x802320BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 8u, 4u, 3u);   /* fadds f8, f4, f3 */
label_802320C0:;
    ppc_fp_available_inline(cpu, 0x802320C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)132);   /* lfs f3,132(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802320C4:;
    ppc_fp_available_inline(cpu, 0x802320C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)124);   /* lfs f6,124(r26) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
label_802320C8:;
    ppc_fp_available_inline(cpu, 0x802320C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 4u, 29u, 31u);   /* fadds f4, f29, f31 */
label_802320CC:;
    ppc_fp_available_inline(cpu, 0x802320CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)148);   /* lfs f5,148(r26) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_802320D0:;
    ppc_fp_available_inline(cpu, 0x802320D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 10u, 3u, 8u);   /* fsubs f10, f3, f8 */
label_802320D4:;
    ppc_fp_available_inline(cpu, 0x802320D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 7u, 6u, 5u);   /* fadds f7, f6, f5 */
label_802320D8:;
    ppc_fp_available_inline(cpu, 0x802320D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)120);   /* lfs f3,120(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802320DC:;
    ppc_fp_available_inline(cpu, 0x802320DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)116);   /* lfs f6,116(r26) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
label_802320E0:;
    ppc_fp_available_inline(cpu, 0x802320E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 4u, 0u, 4u);   /* fadds f4, f0, f4 */
label_802320E4:;
    ppc_fp_available_inline(cpu, 0x802320E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)140);   /* lfs f5,140(r26) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_802320E8:;
    ppc_fp_available_inline(cpu, 0x802320E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 3u, 3u, 10u);   /* fadds f3, f3, f10 */
label_802320EC:;
    ppc_fp_available_inline(cpu, 0x802320EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 9u, 6u, 5u);   /* fadds f9, f6, f5 */
label_802320F0:;
    ppc_fp_available_inline(cpu, 0x802320F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)136);   /* lfs f6,136(r26) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
label_802320F4:;
    ppc_fp_available_inline(cpu, 0x802320F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)128);   /* lfs f5,128(r26) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_802320F8:;
    ppc_fp_available_inline(cpu, 0x802320F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 6u, 6u, 7u);   /* fsubs f6, f6, f7 */
label_802320FC:;
    ppc_fp_available_inline(cpu, 0x802320FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)156, (f32)cpu->fpr[31]);   /* stfs f31,156(r26) */
label_80232100:;
    ppc_fp_available_inline(cpu, 0x80232100);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 5u, 5u, 9u);   /* fsubs f5, f5, f9 */
label_80232104:;
    ppc_fp_available_inline(cpu, 0x80232104);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 3u, 4u, 3u);   /* fsubs f3, f4, f3 */
label_80232108:;
    ppc_fp_available_inline(cpu, 0x80232108);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[9]);   /* stfs f9,44(r1) */
label_8023210C:;
    ppc_fp_available_inline(cpu, 0x8023210C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[8]);   /* stfs f8,48(r1) */
label_80232110:;
    ppc_fp_available_inline(cpu, 0x80232110);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[7]);   /* stfs f7,52(r1) */
label_80232114:;
    ppc_fp_available_inline(cpu, 0x80232114);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)116, (f32)cpu->fpr[5]);   /* stfs f5,116(r1) */
label_80232118:;
    ppc_fp_available_inline(cpu, 0x80232118);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)120, (f32)cpu->fpr[10]);   /* stfs f10,120(r1) */
label_8023211C:;
    ppc_fp_available_inline(cpu, 0x8023211C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)124, (f32)cpu->fpr[6]);   /* stfs f6,124(r1) */
label_80232120:;
    ppc_fp_available_inline(cpu, 0x80232120);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)144, (f32)cpu->fpr[3]);   /* stfs f3,144(r26) */
label_80232124:;
    goto label_80232140;   /* b 0x80232140 */
label_80232128:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232128);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[6], cpu->fpr[5], true, true, true, &r)) cpu->fpr[4] = cpu->ps1[4] = r; }   /* fnmsubs f4, f4, f6, f5 */
label_8023212C:;
    ppc_fp_available_inline(cpu, 0x8023212C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 3u, 7u, 0u);   /* fsubs f3, f7, f0 */
label_80232130:;
    ppc_fp_available_inline(cpu, 0x80232130);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)156, (f32)cpu->fpr[4]);   /* stfs f4,156(r26) */
label_80232134:;
    ppc_fp_available_inline(cpu, 0x80232134);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)588);   /* lfs f4,588(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80232138:;
    ppc_fp_available_inline(cpu, 0x80232138);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[4]) ^ 0x8000000000000000ull);   /* fneg f4, f4 */
label_8023213C:;
    ppc_fp_available_inline(cpu, 0x8023213C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 31u, 4u, 3u);   /* fmuls f31, f4, f3 */
label_80232140:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232140);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 4u, 29u, 31u);   /* fadds f4, f29, f31 */
label_80232144:;
    ppc_fp_available_inline(cpu, 0x80232144);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f5,152(r26) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80232148:;
    ppc_fp_available_inline(cpu, 0x80232148);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f3,-21712(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023214C:;
    ppc_fp_available_inline(cpu, 0x8023214C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)160);   /* lfs f6,160(r26) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
label_80232150:;
    ppc_fp_available_inline(cpu, 0x80232150);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 0u, 4u);   /* fadds f0, f0, f4 */
label_80232154:;
    ppc_fp_available_inline(cpu, 0x80232154);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[5], false);   /* fcmpu cr0, f3, f5 */
label_80232158:;
    ppc_fp_available_inline(cpu, 0x80232158);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)132, (f32)cpu->fpr[0]);   /* stfs f0,132(r26) */
label_8023215C:;
    ppc_fp_available_inline(cpu, 0x8023215C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)104, (f32)cpu->fpr[5]);   /* stfs f5,104(r1) */
label_80232160:;
    ppc_fp_available_inline(cpu, 0x80232160);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)108, (f32)cpu->fpr[3]);   /* stfs f3,108(r1) */
label_80232164:;
    ppc_fp_available_inline(cpu, 0x80232164);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)112, (f32)cpu->fpr[6]);   /* stfs f6,112(r1) */
label_80232168:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232188;   /* 12, 2, 0x80232188 */
label_8023216C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023216C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[3], false);   /* fcmpu cr0, f3, f3 */
label_80232170:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232188;   /* 12, 2, 0x80232188 */
label_80232174:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232174);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[6], false);   /* fcmpu cr0, f3, f6 */
label_80232178:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232188;   /* 12, 2, 0x80232188 */
label_8023217C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 104u;   /* addi r3,r1,104 */
label_80232180:;
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
label_80232184:;
    cpu->lr = 0x80232188u;   /* continuation of the call at 80232184 */
    return 0x805F98D0u;
label_80232188:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232188);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023218C:;
    ppc_fp_available_inline(cpu, 0x8023218C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], false);   /* fcmpu cr0, f0, f31 */
label_80232190:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_802321D0;   /* 4, 2, 0x802321D0 */
label_80232194:;
    cpu->downcount -= 15u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232194);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lfs f3,104(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232198:;
    ppc_fp_available_inline(cpu, 0x80232198);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)592);   /* lfs f0,592(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023219C:;
    ppc_fp_available_inline(cpu, 0x8023219C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802321A0:;
    ppc_fp_available_inline(cpu, 0x802321A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 5u, 3u, 0u);   /* fmuls f5, f3, f0 */
label_802321A4:;
    ppc_fp_available_inline(cpu, 0x802321A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f3,152(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802321A8:;
    ppc_fp_available_inline(cpu, 0x802321A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)160);   /* lfs f0,160(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802321AC:;
    ppc_fp_available_inline(cpu, 0x802321AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[5], cpu->fpr[3], true, true, true, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fnmsubs f3, f4, f5, f3 */
label_802321B0:;
    ppc_fp_available_inline(cpu, 0x802321B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)152, (f32)cpu->fpr[3]);   /* stfs f3,152(r26) */
label_802321B4:;
    ppc_fp_available_inline(cpu, 0x802321B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfs f5,112(r1) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_802321B8:;
    ppc_fp_available_inline(cpu, 0x802321B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)592);   /* lfs f4,592(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802321BC:;
    ppc_fp_available_inline(cpu, 0x802321BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f3,-31456(r13) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802321C0:;
    ppc_fp_available_inline(cpu, 0x802321C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 4u, 5u, 4u);   /* fmuls f4, f5, f4 */
label_802321C4:;
    ppc_fp_available_inline(cpu, 0x802321C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[3], cpu->fpr[4], cpu->fpr[0], true, true, true, &r)) cpu->fpr[0] = cpu->ps1[0] = r; }   /* fnmsubs f0, f3, f4, f0 */
label_802321C8:;
    ppc_fp_available_inline(cpu, 0x802321C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)160, (f32)cpu->fpr[0]);   /* stfs f0,160(r26) */
label_802321CC:;
    goto label_802321F8;   /* b 0x802321F8 */
label_802321D0:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802321D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lfs f5,104(r1) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_802321D4:;
    ppc_fp_available_inline(cpu, 0x802321D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)592);   /* lfs f4,592(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802321D8:;
    ppc_fp_available_inline(cpu, 0x802321D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f3,152(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802321DC:;
    ppc_fp_available_inline(cpu, 0x802321DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)160);   /* lfs f0,160(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802321E0:;
    ppc_fp_available_inline(cpu, 0x802321E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[4], cpu->fpr[3], true, true, true, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fnmsubs f3, f5, f4, f3 */
label_802321E4:;
    ppc_fp_available_inline(cpu, 0x802321E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)152, (f32)cpu->fpr[3]);   /* stfs f3,152(r26) */
label_802321E8:;
    ppc_fp_available_inline(cpu, 0x802321E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfs f4,112(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802321EC:;
    ppc_fp_available_inline(cpu, 0x802321EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)592);   /* lfs f3,592(r25) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802321F0:;
    ppc_fp_available_inline(cpu, 0x802321F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[3], cpu->fpr[0], true, true, true, &r)) cpu->fpr[0] = cpu->ps1[0] = r; }   /* fnmsubs f0, f4, f3, f0 */
label_802321F4:;
    ppc_fp_available_inline(cpu, 0x802321F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)160, (f32)cpu->fpr[0]);   /* stfs f0,160(r26) */
label_802321F8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802321F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f0,152(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802321FC:;
    ppc_fp_available_inline(cpu, 0x802321FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f3,-21712(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232200:;
    ppc_fp_available_inline(cpu, 0x80232200);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_80232204:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80232214;   /* 4, 1, 0x80232214 */
label_80232208:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232208);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lfs f0,104(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023220C:;
    ppc_fp_available_inline(cpu, 0x8023220C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_80232210:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_80232230;   /* 12, 0, 0x80232230 */
label_80232214:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232214);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f0,152(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232218:;
    ppc_fp_available_inline(cpu, 0x80232218);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f3,-21712(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023221C:;
    ppc_fp_available_inline(cpu, 0x8023221C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_80232220:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80232238;   /* 4, 0, 0x80232238 */
label_80232224:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232224);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lfs f0,104(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232228:;
    ppc_fp_available_inline(cpu, 0x80232228);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_8023222C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80232238;   /* 4, 1, 0x80232238 */
label_80232230:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232230);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232234:;
    ppc_fp_available_inline(cpu, 0x80232234);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)152, (f32)cpu->fpr[0]);   /* stfs f0,152(r26) */
label_80232238:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232238);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)160);   /* lfs f0,160(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023223C:;
    ppc_fp_available_inline(cpu, 0x8023223C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f3,-21712(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232240:;
    ppc_fp_available_inline(cpu, 0x80232240);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_80232244:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80232254;   /* 4, 1, 0x80232254 */
label_80232248:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232248);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfs f0,112(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023224C:;
    ppc_fp_available_inline(cpu, 0x8023224C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_80232250:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_80232270;   /* 12, 0, 0x80232270 */
label_80232254:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232254);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)160);   /* lfs f0,160(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232258:;
    ppc_fp_available_inline(cpu, 0x80232258);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f3,-21712(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023225C:;
    ppc_fp_available_inline(cpu, 0x8023225C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_80232260:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8023228C;   /* 4, 0, 0x8023228C */
label_80232264:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232264);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfs f0,112(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232268:;
    ppc_fp_available_inline(cpu, 0x80232268);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_8023226C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8023228C;   /* 4, 1, 0x8023228C */
label_80232270:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232270);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232274:;
    ppc_fp_available_inline(cpu, 0x80232274);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)160, (f32)cpu->fpr[0]);   /* stfs f0,160(r26) */
label_80232278:;
    goto label_8023228C;   /* b 0x8023228C */
label_8023227C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023227C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f3,-31456(r13) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232280:;
    ppc_fp_available_inline(cpu, 0x80232280);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)156);   /* lfs f0,156(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232284:;
    ppc_fp_available_inline(cpu, 0x80232284);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[3], cpu->fpr[6], cpu->fpr[0], true, true, true, &r)) cpu->fpr[0] = cpu->ps1[0] = r; }   /* fnmsubs f0, f3, f6, f0 */
label_80232288:;
    ppc_fp_available_inline(cpu, 0x80232288);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)156, (f32)cpu->fpr[0]);   /* stfs f0,156(r26) */
label_8023228C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023228C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f3,-21712(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232290:;
    ppc_fp_available_inline(cpu, 0x80232290);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f0,152(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232294:;
    ppc_fp_available_inline(cpu, 0x80232294);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], false);   /* fcmpu cr0, f3, f0 */
label_80232298:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_802322A8;   /* 4, 2, 0x802322A8 */
label_8023229C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023229C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)160);   /* lfs f0,160(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802322A0:;
    ppc_fp_available_inline(cpu, 0x802322A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], false);   /* fcmpu cr0, f3, f0 */
label_802322A4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232354;   /* 12, 2, 0x80232354 */
label_802322A8:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802322A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802322AC:;
    ppc_fp_available_inline(cpu, 0x802322AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f0,152(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802322B0:;
    ppc_fp_available_inline(cpu, 0x802322B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)160);   /* lfs f3,160(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802322B4:;
    ppc_fp_available_inline(cpu, 0x802322B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 5u, 4u, 0u);   /* fmuls f5, f4, f0 */
label_802322B8:;
    ppc_fp_available_inline(cpu, 0x802322B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802322BC:;
    ppc_fp_available_inline(cpu, 0x802322BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 4u, 3u);   /* fmuls f3, f4, f3 */
label_802322C0:;
    ppc_fp_available_inline(cpu, 0x802322C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)96, (f32)cpu->fpr[0]);   /* stfs f0,96(r1) */
label_802322C4:;
    ppc_fp_available_inline(cpu, 0x802322C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[5], false);   /* fcmpu cr0, f0, f5 */
label_802322C8:;
    ppc_fp_available_inline(cpu, 0x802322C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)92, (f32)cpu->fpr[5]);   /* stfs f5,92(r1) */
label_802322CC:;
    ppc_fp_available_inline(cpu, 0x802322CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)100, (f32)cpu->fpr[3]);   /* stfs f3,100(r1) */
label_802322D0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_802322DC;   /* 4, 2, 0x802322DC */
label_802322D4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802322D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], false);   /* fcmpu cr0, f0, f3 */
label_802322D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232354;   /* 12, 2, 0x80232354 */
label_802322DC:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802322DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21704);   /* lfs f3,-21704(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802322E0:;
    cpu->gpr[3] = cpu->gpr[1] + 92u;   /* addi r3,r1,92 */
label_802322E4:;
    ppc_fp_available_inline(cpu, 0x802322E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21700);   /* lfs f0,-21700(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802322E8:;
    ppc_fp_available_inline(cpu, 0x802322E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 3u, 29u);   /* fmuls f3, f3, f29 */
label_802322EC:;
    ppc_fp_available_inline(cpu, 0x802322EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 29u, 0u, 3u);   /* fmuls f29, f0, f3 */
label_802322F0:;
    cpu->lr = 0x802322F4u;   /* continuation of the call at 802322F0 */
    return 0x805F9940u;
label_80232354:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)48);   /* lwz r3,48(r29) */
label_80232358:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8023235C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232374;   /* 12, 2, 0x80232374 */
label_80232360:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[28] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r28, r30, 2, 0, 29 */
label_80232364:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[28]);   /* lwzx r0, r3, r28 */
label_80232368:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000004u;   /* rlwinm r0,r0,0,29,29 */
label_8023236C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_80232370:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802324C0;   /* 12, 2, 0x802324C0 */
label_80232374:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r3,24(r29) */
label_80232378:;
    cpu->gpr[28] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r28, r30, 2, 0, 29 */
label_8023237C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[28]);   /* lwzx r0, r3, r28 */
label_80232380:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000004u;   /* rlwinm r0,r0,0,29,29 */
label_80232384:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_80232388:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8023241C;   /* 4, 2, 0x8023241C */
label_8023238C:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)124);   /* lwz r0,124(r25) */
label_80232390:;
    ppc_fp_available_inline(cpu, 0x80232390);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80232394:;
    ppc_fp_available_inline(cpu, 0x80232394);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)228);   /* lfs f2,228(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80232398:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_8023239C:;
    cpu->gpr[23] = cpu->gpr[0] & 0x00000001u;   /* rlwinm r23,r0,0,31,31 */
label_802323A0:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_802323A4:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_802323A8:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_802323AC:;
    cpu->lr = 0x802323B0u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x802323B0u))
        return 0x802323B0u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_802323B0:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802323B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)176, (f32)cpu->fpr[1]);   /* stfs f1,176(r26) */
label_802323B4:;
    ppc_fp_available_inline(cpu, 0x802323B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_802323B8:;
    ppc_fp_available_inline(cpu, 0x802323B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)232);   /* lfs f2,232(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_802323BC:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_802323C0:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_802323C4:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_802323C8:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_802323CC:;
    cpu->lr = 0x802323D0u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x802323D0u))
        return 0x802323D0u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_802323D0:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802323D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)180, (f32)cpu->fpr[1]);   /* stfs f1,180(r26) */
label_802323D4:;
    ppc_fp_available_inline(cpu, 0x802323D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_802323D8:;
    ppc_fp_available_inline(cpu, 0x802323D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)236);   /* lfs f2,236(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_802323DC:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_802323E0:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_802323E4:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_802323E8:;
    cpu->gpr[3] = 2u;   /* li r3,2 */
label_802323EC:;
    cpu->lr = 0x802323F0u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x802323F0u))
        return 0x802323F0u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_802323F0:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802323F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 0u, 1u);   /* frsp f0, f1 */
label_802323F4:;
    ppc_fp_available_inline(cpu, 0x802323F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)168);   /* lfs f5,168(r24) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_802323F8:;
    ppc_fp_available_inline(cpu, 0x802323F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)176);   /* lfs f4,176(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802323FC:;
    ppc_fp_available_inline(cpu, 0x802323FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)180);   /* lfs f3,180(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232400:;
    ppc_fp_available_inline(cpu, 0x80232400);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 4u, 4u, 5u);   /* fmuls f4, f4, f5 */
label_80232404:;
    ppc_fp_available_inline(cpu, 0x80232404);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 3u, 5u);   /* fmuls f3, f3, f5 */
label_80232408:;
    ppc_fp_available_inline(cpu, 0x80232408);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 5u);   /* fmuls f0, f0, f5 */
label_8023240C:;
    ppc_fp_available_inline(cpu, 0x8023240C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)176, (f32)cpu->fpr[4]);   /* stfs f4,176(r26) */
label_80232410:;
    ppc_fp_available_inline(cpu, 0x80232410);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)180, (f32)cpu->fpr[3]);   /* stfs f3,180(r26) */
label_80232414:;
    ppc_fp_available_inline(cpu, 0x80232414);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)184, (f32)cpu->fpr[0]);   /* stfs f0,184(r26) */
label_80232418:;
    goto label_80232498;   /* b 0x80232498 */
label_8023241C:;
    cpu->downcount -= 22u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023241C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)308);   /* lfs f0,308(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232420:;
    ppc_fp_available_inline(cpu, 0x80232420);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)168);   /* lfs f7,168(r24) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_80232424:;
    ppc_fp_available_inline(cpu, 0x80232424);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80232428:;
    ppc_fp_available_inline(cpu, 0x80232428);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 6u, 0u, 7u);   /* fmuls f6, f0, f7 */
label_8023242C:;
    ppc_fp_available_inline(cpu, 0x8023242C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)176);   /* lfs f4,176(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80232430:;
    ppc_fp_available_inline(cpu, 0x80232430);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)180);   /* lfs f3,180(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232434:;
    ppc_fp_available_inline(cpu, 0x80232434);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)184);   /* lfs f0,184(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232438:;
    ppc_fp_available_inline(cpu, 0x80232438);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[6], cpu->fpr[4], true, false, false, &r)) cpu->fpr[6] = cpu->ps1[6] = r; }   /* fmadds f6, f5, f6, f4 */
label_8023243C:;
    ppc_fp_available_inline(cpu, 0x8023243C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)176, (f32)cpu->fpr[6]);   /* stfs f6,176(r26) */
label_80232440:;
    ppc_fp_available_inline(cpu, 0x80232440);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)312);   /* lfs f5,312(r25) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80232444:;
    ppc_fp_available_inline(cpu, 0x80232444);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80232448:;
    ppc_fp_available_inline(cpu, 0x80232448);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 5u, 5u, 7u);   /* fmuls f5, f5, f7 */
label_8023244C:;
    ppc_fp_available_inline(cpu, 0x8023244C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[5], cpu->fpr[3], true, false, false, &r)) cpu->fpr[5] = cpu->ps1[5] = r; }   /* fmadds f5, f4, f5, f3 */
label_80232450:;
    ppc_fp_available_inline(cpu, 0x80232450);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)180, (f32)cpu->fpr[5]);   /* stfs f5,180(r26) */
label_80232454:;
    ppc_fp_available_inline(cpu, 0x80232454);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)316);   /* lfs f4,316(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80232458:;
    ppc_fp_available_inline(cpu, 0x80232458);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f3,-31456(r13) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023245C:;
    ppc_fp_available_inline(cpu, 0x8023245C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 4u, 4u, 7u);   /* fmuls f4, f4, f7 */
label_80232460:;
    ppc_fp_available_inline(cpu, 0x80232460);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[3], cpu->fpr[4], cpu->fpr[0], true, false, false, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fmadds f3, f3, f4, f0 */
label_80232464:;
    ppc_fp_available_inline(cpu, 0x80232464);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)184, (f32)cpu->fpr[3]);   /* stfs f3,184(r26) */
label_80232468:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-31452);   /* lwz r0,-31452(r13) */
label_8023246C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80232470:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232498;   /* 12, 2, 0x80232498 */
label_80232474:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232474);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)320);   /* lfs f0,320(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232478:;
    ppc_fp_available_inline(cpu, 0x80232478);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 6u, 0u);   /* fmuls f0, f6, f0 */
label_8023247C:;
    ppc_fp_available_inline(cpu, 0x8023247C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)176, (f32)cpu->fpr[0]);   /* stfs f0,176(r26) */
label_80232480:;
    ppc_fp_available_inline(cpu, 0x80232480);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)324);   /* lfs f0,324(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232484:;
    ppc_fp_available_inline(cpu, 0x80232484);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 5u, 0u);   /* fmuls f0, f5, f0 */
label_80232488:;
    ppc_fp_available_inline(cpu, 0x80232488);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)180, (f32)cpu->fpr[0]);   /* stfs f0,180(r26) */
label_8023248C:;
    ppc_fp_available_inline(cpu, 0x8023248C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)328);   /* lfs f0,328(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232490:;
    ppc_fp_available_inline(cpu, 0x80232490);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 3u, 0u);   /* fmuls f0, f3, f0 */
label_80232494:;
    ppc_fp_available_inline(cpu, 0x80232494);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)184, (f32)cpu->fpr[0]);   /* stfs f0,184(r26) */
label_80232498:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)128);   /* lwz r0,128(r25) */
label_8023249C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_802324A0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802324C0;   /* 12, 2, 0x802324C0 */
label_802324A4:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802324A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)332);   /* lfs f3,332(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802324A8:;
    ppc_fp_available_inline(cpu, 0x802324A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)176);   /* lfs f4,176(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802324AC:;
    ppc_fp_available_inline(cpu, 0x802324AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)336);   /* lfs f0,336(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802324B0:;
    ppc_fp_available_inline(cpu, 0x802324B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 3u, 4u);   /* fmuls f3, f3, f4 */
label_802324B4:;
    ppc_fp_available_inline(cpu, 0x802324B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 4u);   /* fmuls f0, f0, f4 */
label_802324B8:;
    ppc_fp_available_inline(cpu, 0x802324B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)180, (f32)cpu->fpr[3]);   /* stfs f3,180(r26) */
label_802324BC:;
    ppc_fp_available_inline(cpu, 0x802324BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)184, (f32)cpu->fpr[0]);   /* stfs f0,184(r26) */
label_802324C0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)48);   /* lwz r3,48(r29) */
label_802324C4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_802324C8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802324DC;   /* 12, 2, 0x802324DC */
label_802324CC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[28]);   /* lwzx r0, r3, r28 */
label_802324D0:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000010u;   /* rlwinm r0,r0,0,27,27 */
label_802324D4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0010 */
label_802324D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232788;   /* 12, 2, 0x80232788 */
label_802324DC:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r4,24(r29) */
label_802324E0:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r3, r30, 2, 0, 29 */
label_802324E4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)140);   /* lwz r0,140(r25) */
label_802324E8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[3]);   /* lwzx r3, r4, r3 */
label_802324EC:;
    cpu->gpr[23] = cpu->gpr[0] & 0x00000001u;   /* rlwinm r23,r0,0,31,31 */
label_802324F0:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 28) & 0x00000001u;   /* rlwinm r0, r3, 28, 31, 31 */
label_802324F4:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 27) & 0x00000001u;   /* rlwinm r3, r3, 27, 31, 31 */
label_802324F8:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[3];   /* add. r0, r0, r3 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_802324FC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232514;   /* 12, 2, 0x80232514 */
label_80232500:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_80232504:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802325A4;   /* 12, 2, 0x802325A4 */
label_80232508:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_8023250C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232634;   /* 12, 2, 0x80232634 */
label_80232510:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_802326B4;   /* b 0x802326B4 */
label_80232514:;
    cpu->downcount -= 23u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232514);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80232518:;
    ppc_fp_available_inline(cpu, 0x80232518);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)436);   /* lfs f3,436(r25) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023251C:;
    ppc_fp_available_inline(cpu, 0x8023251C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)188);   /* lfs f0,188(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232520:;
    ppc_fp_available_inline(cpu, 0x80232520);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)192);   /* lfs f4,192(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80232524:;
    ppc_fp_available_inline(cpu, 0x80232524);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[3], cpu->fpr[0], true, false, false, &r)) cpu->fpr[7] = cpu->ps1[7] = r; }   /* fmadds f7, f5, f3, f0 */
label_80232528:;
    ppc_fp_available_inline(cpu, 0x80232528);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)196);   /* lfs f3,196(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023252C:;
    ppc_fp_available_inline(cpu, 0x8023252C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)200);   /* lfs f0,200(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232530:;
    ppc_fp_available_inline(cpu, 0x80232530);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[7]);   /* stfs f7,188(r26) */
label_80232534:;
    ppc_fp_available_inline(cpu, 0x80232534);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f6,-31456(r13) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
label_80232538:;
    ppc_fp_available_inline(cpu, 0x80232538);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)440);   /* lfs f5,440(r25) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_8023253C:;
    ppc_fp_available_inline(cpu, 0x8023253C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[6], cpu->fpr[5], cpu->fpr[4], true, false, false, &r)) cpu->fpr[6] = cpu->ps1[6] = r; }   /* fmadds f6, f6, f5, f4 */
label_80232540:;
    ppc_fp_available_inline(cpu, 0x80232540);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[6]);   /* stfs f6,192(r26) */
label_80232544:;
    ppc_fp_available_inline(cpu, 0x80232544);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80232548:;
    ppc_fp_available_inline(cpu, 0x80232548);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)444);   /* lfs f4,444(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_8023254C:;
    ppc_fp_available_inline(cpu, 0x8023254C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[4], cpu->fpr[3], true, false, false, &r)) cpu->fpr[5] = cpu->ps1[5] = r; }   /* fmadds f5, f5, f4, f3 */
label_80232550:;
    ppc_fp_available_inline(cpu, 0x80232550);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[5]);   /* stfs f5,196(r26) */
label_80232554:;
    ppc_fp_available_inline(cpu, 0x80232554);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80232558:;
    ppc_fp_available_inline(cpu, 0x80232558);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)448);   /* lfs f3,448(r25) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023255C:;
    ppc_fp_available_inline(cpu, 0x8023255C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[3], cpu->fpr[0], true, false, false, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fmadds f3, f4, f3, f0 */
label_80232560:;
    ppc_fp_available_inline(cpu, 0x80232560);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)200, (f32)cpu->fpr[3]);   /* stfs f3,200(r26) */
label_80232564:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-31452);   /* lwz r0,-31452(r13) */
label_80232568:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8023256C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802326B4;   /* 12, 2, 0x802326B4 */
label_80232570:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232570);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)452);   /* lfs f0,452(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232574:;
    ppc_fp_available_inline(cpu, 0x80232574);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 7u, 0u);   /* fmuls f0, f7, f0 */
label_80232578:;
    ppc_fp_available_inline(cpu, 0x80232578);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[0]);   /* stfs f0,188(r26) */
label_8023257C:;
    ppc_fp_available_inline(cpu, 0x8023257C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)456);   /* lfs f0,456(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232580:;
    ppc_fp_available_inline(cpu, 0x80232580);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 6u, 0u);   /* fmuls f0, f6, f0 */
label_80232584:;
    ppc_fp_available_inline(cpu, 0x80232584);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[0]);   /* stfs f0,192(r26) */
label_80232588:;
    ppc_fp_available_inline(cpu, 0x80232588);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)460);   /* lfs f0,460(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023258C:;
    ppc_fp_available_inline(cpu, 0x8023258C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 5u, 0u);   /* fmuls f0, f5, f0 */
label_80232590:;
    ppc_fp_available_inline(cpu, 0x80232590);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[0]);   /* stfs f0,196(r26) */
label_80232594:;
    ppc_fp_available_inline(cpu, 0x80232594);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)464);   /* lfs f0,464(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232598:;
    ppc_fp_available_inline(cpu, 0x80232598);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 3u, 0u);   /* fmuls f0, f3, f0 */
label_8023259C:;
    ppc_fp_available_inline(cpu, 0x8023259C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)200, (f32)cpu->fpr[0]);   /* stfs f0,200(r26) */
label_802325A0:;
    goto label_802326B4;   /* b 0x802326B4 */
label_802325A4:;
    cpu->downcount -= 18u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802325A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_802325A8:;
    ppc_fp_available_inline(cpu, 0x802325A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)436);   /* lfs f4,436(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802325AC:;
    ppc_fp_available_inline(cpu, 0x802325AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)188);   /* lfs f0,188(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802325B0:;
    ppc_fp_available_inline(cpu, 0x802325B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)192);   /* lfs f3,192(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802325B4:;
    ppc_fp_available_inline(cpu, 0x802325B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[4], cpu->fpr[0], true, false, false, &r)) cpu->fpr[6] = cpu->ps1[6] = r; }   /* fmadds f6, f5, f4, f0 */
label_802325B8:;
    ppc_fp_available_inline(cpu, 0x802325B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)196);   /* lfs f0,196(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802325BC:;
    ppc_fp_available_inline(cpu, 0x802325BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[6]);   /* stfs f6,188(r26) */
label_802325C0:;
    ppc_fp_available_inline(cpu, 0x802325C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_802325C4:;
    ppc_fp_available_inline(cpu, 0x802325C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)440);   /* lfs f4,440(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802325C8:;
    ppc_fp_available_inline(cpu, 0x802325C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[4], cpu->fpr[3], true, false, false, &r)) cpu->fpr[5] = cpu->ps1[5] = r; }   /* fmadds f5, f5, f4, f3 */
label_802325CC:;
    ppc_fp_available_inline(cpu, 0x802325CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[5]);   /* stfs f5,192(r26) */
label_802325D0:;
    ppc_fp_available_inline(cpu, 0x802325D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802325D4:;
    ppc_fp_available_inline(cpu, 0x802325D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)444);   /* lfs f3,444(r25) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802325D8:;
    ppc_fp_available_inline(cpu, 0x802325D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[3], cpu->fpr[0], true, false, false, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fmadds f3, f4, f3, f0 */
label_802325DC:;
    ppc_fp_available_inline(cpu, 0x802325DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[3]);   /* stfs f3,196(r26) */
label_802325E0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-31452);   /* lwz r0,-31452(r13) */
label_802325E4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_802325E8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232610;   /* 12, 2, 0x80232610 */
label_802325EC:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802325EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)452);   /* lfs f0,452(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802325F0:;
    ppc_fp_available_inline(cpu, 0x802325F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 6u, 0u);   /* fmuls f0, f6, f0 */
label_802325F4:;
    ppc_fp_available_inline(cpu, 0x802325F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[0]);   /* stfs f0,188(r26) */
label_802325F8:;
    ppc_fp_available_inline(cpu, 0x802325F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)456);   /* lfs f0,456(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802325FC:;
    ppc_fp_available_inline(cpu, 0x802325FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 5u, 0u);   /* fmuls f0, f5, f0 */
label_80232600:;
    ppc_fp_available_inline(cpu, 0x80232600);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[0]);   /* stfs f0,192(r26) */
label_80232604:;
    ppc_fp_available_inline(cpu, 0x80232604);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)460);   /* lfs f0,460(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232608:;
    ppc_fp_available_inline(cpu, 0x80232608);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 3u, 0u);   /* fmuls f0, f3, f0 */
label_8023260C:;
    ppc_fp_available_inline(cpu, 0x8023260C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[0]);   /* stfs f0,196(r26) */
label_80232610:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232610);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80232614:;
    ppc_fp_available_inline(cpu, 0x80232614);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)252);   /* lfs f2,252(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80232618:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_8023261C:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80232620:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80232624:;
    cpu->gpr[3] = 6u;   /* li r3,6 */
label_80232628:;
    cpu->lr = 0x8023262Cu;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8023262Cu))
        return 0x8023262Cu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8023262C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023262C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)200, (f32)cpu->fpr[1]);   /* stfs f1,200(r26) */
label_80232630:;
    goto label_802326B4;   /* b 0x802326B4 */
label_80232634:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232634);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80232638:;
    ppc_fp_available_inline(cpu, 0x80232638);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)252);   /* lfs f2,252(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8023263C:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80232640:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80232644:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80232648:;
    cpu->gpr[3] = 6u;   /* li r3,6 */
label_8023264C:;
    cpu->lr = 0x80232650u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80232650u))
        return 0x80232650u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80232650:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232650);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)200, (f32)cpu->fpr[1]);   /* stfs f1,200(r26) */
label_80232654:;
    ppc_fp_available_inline(cpu, 0x80232654);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80232658:;
    ppc_fp_available_inline(cpu, 0x80232658);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)240);   /* lfs f2,240(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8023265C:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80232660:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80232664:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80232668:;
    cpu->gpr[3] = 3u;   /* li r3,3 */
label_8023266C:;
    cpu->lr = 0x80232670u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80232670u))
        return 0x80232670u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80232670:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232670);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[1]);   /* stfs f1,188(r26) */
label_80232674:;
    ppc_fp_available_inline(cpu, 0x80232674);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80232678:;
    ppc_fp_available_inline(cpu, 0x80232678);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)244);   /* lfs f2,244(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8023267C:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80232680:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80232684:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80232688:;
    cpu->gpr[3] = 4u;   /* li r3,4 */
label_8023268C:;
    cpu->lr = 0x80232690u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80232690u))
        return 0x80232690u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80232690:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232690);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[1]);   /* stfs f1,192(r26) */
label_80232694:;
    ppc_fp_available_inline(cpu, 0x80232694);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80232698:;
    ppc_fp_available_inline(cpu, 0x80232698);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)248);   /* lfs f2,248(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8023269C:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_802326A0:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_802326A4:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_802326A8:;
    cpu->gpr[3] = 5u;   /* li r3,5 */
label_802326AC:;
    cpu->lr = 0x802326B0u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x802326B0u))
        return 0x802326B0u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_802326B0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802326B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[1]);   /* stfs f1,196(r26) */
label_802326B4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)144);   /* lwz r0,144(r25) */
label_802326B8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_802326BC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802326DC;   /* 12, 2, 0x802326DC */
label_802326C0:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802326C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)348);   /* lfs f3,348(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802326C4:;
    ppc_fp_available_inline(cpu, 0x802326C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)188);   /* lfs f4,188(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802326C8:;
    ppc_fp_available_inline(cpu, 0x802326C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)352);   /* lfs f0,352(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802326CC:;
    ppc_fp_available_inline(cpu, 0x802326CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 3u, 4u);   /* fmuls f3, f3, f4 */
label_802326D0:;
    ppc_fp_available_inline(cpu, 0x802326D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 4u);   /* fmuls f0, f0, f4 */
label_802326D4:;
    ppc_fp_available_inline(cpu, 0x802326D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[3]);   /* stfs f3,192(r26) */
label_802326D8:;
    ppc_fp_available_inline(cpu, 0x802326D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[0]);   /* stfs f0,196(r26) */
label_802326DC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)76);   /* lwz r0,76(r25) */
label_802326E0:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm. r0,r0,0,30,30 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_802326E4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80232788;   /* 4, 2, 0x80232788 */
label_802326E8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802326E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)188);   /* lfs f3,188(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802326EC:;
    ppc_fp_available_inline(cpu, 0x802326EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802326F0:;
    ppc_fp_available_inline(cpu, 0x802326F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_802326F4:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80232700;   /* 4, 0, 0x80232700 */
label_802326F8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802326F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[0]);   /* stfs f0,188(r26) */
label_802326FC:;
    goto label_80232710;   /* b 0x80232710 */
label_80232700:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232700);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21708);   /* lfs f0,-21708(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232704:;
    ppc_fp_available_inline(cpu, 0x80232704);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_80232708:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80232710;   /* 4, 1, 0x80232710 */
label_8023270C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023270C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[0]);   /* stfs f0,188(r26) */
label_80232710:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232710);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)192);   /* lfs f3,192(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232714:;
    ppc_fp_available_inline(cpu, 0x80232714);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232718:;
    ppc_fp_available_inline(cpu, 0x80232718);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_8023271C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80232728;   /* 4, 0, 0x80232728 */
label_80232720:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232720);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[0]);   /* stfs f0,192(r26) */
label_80232724:;
    goto label_80232738;   /* b 0x80232738 */
label_80232728:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232728);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21708);   /* lfs f0,-21708(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023272C:;
    ppc_fp_available_inline(cpu, 0x8023272C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_80232730:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80232738;   /* 4, 1, 0x80232738 */
label_80232734:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232734);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[0]);   /* stfs f0,192(r26) */
label_80232738:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232738);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)196);   /* lfs f3,196(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023273C:;
    ppc_fp_available_inline(cpu, 0x8023273C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232740:;
    ppc_fp_available_inline(cpu, 0x80232740);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_80232744:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80232750;   /* 4, 0, 0x80232750 */
label_80232748:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232748);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[0]);   /* stfs f0,196(r26) */
label_8023274C:;
    goto label_80232760;   /* b 0x80232760 */
label_80232750:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232750);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21708);   /* lfs f0,-21708(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232754:;
    ppc_fp_available_inline(cpu, 0x80232754);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_80232758:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80232760;   /* 4, 1, 0x80232760 */
label_8023275C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023275C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[0]);   /* stfs f0,196(r26) */
label_80232760:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232760);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)200);   /* lfs f3,200(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232764:;
    ppc_fp_available_inline(cpu, 0x80232764);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232768:;
    ppc_fp_available_inline(cpu, 0x80232768);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_8023276C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80232778;   /* 4, 0, 0x80232778 */
label_80232770:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232770);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)200, (f32)cpu->fpr[0]);   /* stfs f0,200(r26) */
label_80232774:;
    goto label_80232788;   /* b 0x80232788 */
label_80232778:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232778);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21708);   /* lfs f0,-21708(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023277C:;
    ppc_fp_available_inline(cpu, 0x8023277C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_80232780:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80232788;   /* 4, 1, 0x80232788 */
label_80232784:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232784);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)200, (f32)cpu->fpr[0]);   /* stfs f0,200(r26) */
label_80232788:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r3,24(r29) */
label_8023278C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r30, 2, 0, 29 */
label_80232790:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lwzx r0, r3, r0 */
label_80232794:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000100u;   /* rlwinm r0,r0,0,23,23 */
label_80232798:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(256u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0100 */
label_8023279C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_802327E0;   /* 4, 2, 0x802327E0 */
label_802327A0:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802327A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_802327A4:;
    ppc_fp_available_inline(cpu, 0x802327A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f2,-21712(r2) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_802327A8:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_802327AC:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_802327B0:;
    cpu->gpr[3] = 10u;   /* li r3,10 */
label_802327B4:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_802327B8:;
    cpu->lr = 0x802327BCu;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x802327BCu))
        return 0x802327BCu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_802327BC:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802327BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)220, (f32)cpu->fpr[1]);   /* stfs f1,220(r26) */
label_802327C0:;
    ppc_fp_available_inline(cpu, 0x802327C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_802327C4:;
    ppc_fp_available_inline(cpu, 0x802327C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f2,-21712(r2) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_802327C8:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_802327CC:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_802327D0:;
    cpu->gpr[3] = 11u;   /* li r3,11 */
label_802327D4:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_802327D8:;
    cpu->lr = 0x802327DCu;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8023329Cu, &tls_cyc);   /* in-block call 0x8023329C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x802327DCu))
        return 0x802327DCu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_802327DC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802327DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)224, (f32)cpu->fpr[1]);   /* stfs f1,224(r26) */
label_802327E0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)76);   /* lwz r0,76(r25) */
label_802327E4:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00020000u;   /* rlwinm. r0,r0,0,14,14 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_802327E8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8023280C;   /* 12, 2, 0x8023280C */
label_802327EC:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x802327EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)176);   /* lfs f3,176(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802327F0:;
    ppc_fp_available_inline(cpu, 0x802327F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)164);   /* lfs f0,164(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802327F4:;
    ppc_fp_available_inline(cpu, 0x802327F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)128, false, 0u, false, 0x802327F4u);   /* psq_l f1, 128(r26), 0, 0 */
label_802327F8:;
    ppc_fp_available_inline(cpu, 0x802327F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)136);   /* lfs f2,136(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_802327FC:;
    ppc_fp_available_inline(cpu, 0x802327FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)404, false, 0u, false, 0x802327FCu);   /* psq_st f1, 404(r26), 0, 0 */
label_80232800:;
    ppc_fp_available_inline(cpu, 0x80232800);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)412, (f32)cpu->fpr[2]);   /* stfs f2,412(r26) */
label_80232804:;
    ppc_fp_available_inline(cpu, 0x80232804);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)416, (f32)cpu->fpr[0]);   /* stfs f0,416(r26) */
label_80232808:;
    ppc_fp_available_inline(cpu, 0x80232808);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)420, (f32)cpu->fpr[3]);   /* stfs f3,420(r26) */
label_8023280C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)76);   /* lwz r0,76(r25) */
label_80232810:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000800u;   /* rlwinm. r0,r0,0,20,20 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80232814:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802328A8;   /* 12, 2, 0x802328A8 */
label_80232818:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80232818);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)128);   /* lfs f3,128(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023281C:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80232820:;
    ppc_fp_available_inline(cpu, 0x80232820);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)0);   /* lfs f0,0(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232824:;
    ppc_fp_available_inline(cpu, 0x80232824);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], false);   /* fcmpu cr0, f3, f0 */
label_80232828:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80232850;   /* 4, 2, 0x80232850 */
label_8023282C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023282C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)132);   /* lfs f3,132(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232830:;
    ppc_fp_available_inline(cpu, 0x80232830);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lfs f0,4(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232834:;
    ppc_fp_available_inline(cpu, 0x80232834);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], false);   /* fcmpu cr0, f3, f0 */
label_80232838:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80232850;   /* 4, 2, 0x80232850 */
label_8023283C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023283C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)136);   /* lfs f3,136(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232840:;
    ppc_fp_available_inline(cpu, 0x80232840);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lfs f0,8(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232844:;
    ppc_fp_available_inline(cpu, 0x80232844);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], false);   /* fcmpu cr0, f3, f0 */
label_80232848:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80232850;   /* 4, 2, 0x80232850 */
label_8023284C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_80232850:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[0] ? (u32)__builtin_clz(cpu->gpr[0]) : 32u;   /* cntlzw r0, r0 */
label_80232854:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm. r0, r0, 27, 5, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80232858:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802328A8;   /* 12, 2, 0x802328A8 */
label_8023285C:;
    cpu->downcount -= 19u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8023285C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)136);   /* lfs f3,136(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232860:;
    cpu->gpr[3] = cpu->gpr[26] + 372u;   /* addi r3,r26,372 */
label_80232864:;
    ppc_fp_available_inline(cpu, 0x80232864);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lfs f0,8(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232868:;
    cpu->gpr[5] = cpu->gpr[1] + 8u;   /* addi r5,r1,8 */
label_8023286C:;
    ppc_fp_available_inline(cpu, 0x8023286C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)132);   /* lfs f5,132(r26) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80232870:;
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
label_80232874:;
    ppc_fp_available_inline(cpu, 0x80232874);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 2u, 3u, 0u);   /* fsubs f2, f3, f0 */
label_80232878:;
    ppc_fp_available_inline(cpu, 0x80232878);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lfs f4,4(r27) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_8023287C:;
    ppc_fp_available_inline(cpu, 0x8023287C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)128);   /* lfs f3,128(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232880:;
    ppc_fp_available_inline(cpu, 0x80232880);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)0);   /* lfs f0,0(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232884:;
    ppc_fp_available_inline(cpu, 0x80232884);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 4u, 5u, 4u);   /* fsubs f4, f5, f4 */
label_80232888:;
    ppc_fp_available_inline(cpu, 0x80232888);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[2]);   /* stfs f2,16(r1) */
label_8023288C:;
    ppc_fp_available_inline(cpu, 0x8023288C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 3u, 0u);   /* fsubs f0, f3, f0 */
label_80232890:;
    ppc_fp_available_inline(cpu, 0x80232890);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)12, (f32)cpu->fpr[4]);   /* stfs f4,12(r1) */
label_80232894:;
    ppc_fp_available_inline(cpu, 0x80232894);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)8, (f32)cpu->fpr[0]);   /* stfs f0,8(r1) */
label_80232898:;
    ppc_fp_available_inline(cpu, 0x80232898);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x80232898u);   /* psq_l f1, 0(r5), 0, 0 */
label_8023289C:;
    ppc_fp_available_inline(cpu, 0x8023289C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8023289Cu);   /* psq_st f1, 0(r3), 0, 0 */
label_802328A0:;
    ppc_fp_available_inline(cpu, 0x802328A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)380, (f32)cpu->fpr[2]);   /* stfs f2,380(r26) */
label_802328A4:;
    cpu->lr = 0x802328A8u;   /* continuation of the call at 802328A4 */
    return 0x805F98D0u;
label_802328A8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_802328AC:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 208u;   /* addi r11,r1,208 */
label_802328B0:;
    ppc_fp_available_inline(cpu, 0x802328B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)248, false, 0u, false, 0x802328B0u);   /* psq_l f31, 248(r1), 0, 0 */
label_802328B4:;
    ppc_fp_available_inline(cpu, 0x802328B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)240);   /* lfd f31,240(r1) */
label_802328B8:;
    ppc_fp_available_inline(cpu, 0x802328B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)232, false, 0u, false, 0x802328B8u);   /* psq_l f30, 232(r1), 0, 0 */
label_802328BC:;
    ppc_fp_available_inline(cpu, 0x802328BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)224);   /* lfd f30,224(r1) */
label_802328C0:;
    ppc_fp_available_inline(cpu, 0x802328C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)216, false, 0u, false, 0x802328C0u);   /* psq_l f29, 216(r1), 0, 0 */
label_802328C4:;
    ppc_fp_available_inline(cpu, 0x802328C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)208);   /* lfd f29,208(r1) */
label_802328C8:;
    cpu->lr = 0x802328CCu;   /* continuation of the call at 802328C8 */
    return 0x80695EE8u;
}

u32 tls_native_fn_80232188(CPUState* cpu) {
    goto label_80232188;   /* the region is a graph: enter at the row's pc */
label_80232188:;
    ppc_fp_available_inline(cpu, 0x80232188);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023218C:;
    ppc_fp_available_inline(cpu, 0x8023218C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], false);   /* fcmpu cr0, f0, f31 */
label_80232190:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_802321D0;   /* 4, 2, 0x802321D0 */
label_80232194:;
    ppc_fp_available_inline(cpu, 0x80232194);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lfs f3,104(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232198:;
    ppc_fp_available_inline(cpu, 0x80232198);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)592);   /* lfs f0,592(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023219C:;
    ppc_fp_available_inline(cpu, 0x8023219C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802321A0:;
    ppc_fp_available_inline(cpu, 0x802321A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 5u, 3u, 0u);   /* fmuls f5, f3, f0 */
label_802321A4:;
    ppc_fp_available_inline(cpu, 0x802321A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f3,152(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802321A8:;
    ppc_fp_available_inline(cpu, 0x802321A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)160);   /* lfs f0,160(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802321AC:;
    ppc_fp_available_inline(cpu, 0x802321AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[5], cpu->fpr[3], true, true, true, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fnmsubs f3, f4, f5, f3 */
label_802321B0:;
    ppc_fp_available_inline(cpu, 0x802321B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)152, (f32)cpu->fpr[3]);   /* stfs f3,152(r26) */
label_802321B4:;
    ppc_fp_available_inline(cpu, 0x802321B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfs f5,112(r1) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_802321B8:;
    ppc_fp_available_inline(cpu, 0x802321B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)592);   /* lfs f4,592(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802321BC:;
    ppc_fp_available_inline(cpu, 0x802321BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f3,-31456(r13) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802321C0:;
    ppc_fp_available_inline(cpu, 0x802321C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 4u, 5u, 4u);   /* fmuls f4, f5, f4 */
label_802321C4:;
    ppc_fp_available_inline(cpu, 0x802321C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[3], cpu->fpr[4], cpu->fpr[0], true, true, true, &r)) cpu->fpr[0] = cpu->ps1[0] = r; }   /* fnmsubs f0, f3, f4, f0 */
label_802321C8:;
    ppc_fp_available_inline(cpu, 0x802321C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)160, (f32)cpu->fpr[0]);   /* stfs f0,160(r26) */
label_802321CC:;
    goto label_802321F8;   /* b 0x802321F8 */
label_802321D0:;
    ppc_fp_available_inline(cpu, 0x802321D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lfs f5,104(r1) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_802321D4:;
    ppc_fp_available_inline(cpu, 0x802321D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)592);   /* lfs f4,592(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802321D8:;
    ppc_fp_available_inline(cpu, 0x802321D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f3,152(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802321DC:;
    ppc_fp_available_inline(cpu, 0x802321DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)160);   /* lfs f0,160(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802321E0:;
    ppc_fp_available_inline(cpu, 0x802321E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[4], cpu->fpr[3], true, true, true, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fnmsubs f3, f5, f4, f3 */
label_802321E4:;
    ppc_fp_available_inline(cpu, 0x802321E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)152, (f32)cpu->fpr[3]);   /* stfs f3,152(r26) */
label_802321E8:;
    ppc_fp_available_inline(cpu, 0x802321E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfs f4,112(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802321EC:;
    ppc_fp_available_inline(cpu, 0x802321EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)592);   /* lfs f3,592(r25) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802321F0:;
    ppc_fp_available_inline(cpu, 0x802321F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[3], cpu->fpr[0], true, true, true, &r)) cpu->fpr[0] = cpu->ps1[0] = r; }   /* fnmsubs f0, f4, f3, f0 */
label_802321F4:;
    ppc_fp_available_inline(cpu, 0x802321F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)160, (f32)cpu->fpr[0]);   /* stfs f0,160(r26) */
label_802321F8:;
    ppc_fp_available_inline(cpu, 0x802321F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f0,152(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802321FC:;
    ppc_fp_available_inline(cpu, 0x802321FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f3,-21712(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232200:;
    ppc_fp_available_inline(cpu, 0x80232200);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_80232204:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80232214;   /* 4, 1, 0x80232214 */
label_80232208:;
    ppc_fp_available_inline(cpu, 0x80232208);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lfs f0,104(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023220C:;
    ppc_fp_available_inline(cpu, 0x8023220C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_80232210:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_80232230;   /* 12, 0, 0x80232230 */
label_80232214:;
    ppc_fp_available_inline(cpu, 0x80232214);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f0,152(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232218:;
    ppc_fp_available_inline(cpu, 0x80232218);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f3,-21712(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023221C:;
    ppc_fp_available_inline(cpu, 0x8023221C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_80232220:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80232238;   /* 4, 0, 0x80232238 */
label_80232224:;
    ppc_fp_available_inline(cpu, 0x80232224);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lfs f0,104(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232228:;
    ppc_fp_available_inline(cpu, 0x80232228);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_8023222C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80232238;   /* 4, 1, 0x80232238 */
label_80232230:;
    ppc_fp_available_inline(cpu, 0x80232230);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232234:;
    ppc_fp_available_inline(cpu, 0x80232234);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)152, (f32)cpu->fpr[0]);   /* stfs f0,152(r26) */
label_80232238:;
    ppc_fp_available_inline(cpu, 0x80232238);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)160);   /* lfs f0,160(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023223C:;
    ppc_fp_available_inline(cpu, 0x8023223C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f3,-21712(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232240:;
    ppc_fp_available_inline(cpu, 0x80232240);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_80232244:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80232254;   /* 4, 1, 0x80232254 */
label_80232248:;
    ppc_fp_available_inline(cpu, 0x80232248);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfs f0,112(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023224C:;
    ppc_fp_available_inline(cpu, 0x8023224C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_80232250:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_80232270;   /* 12, 0, 0x80232270 */
label_80232254:;
    ppc_fp_available_inline(cpu, 0x80232254);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)160);   /* lfs f0,160(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232258:;
    ppc_fp_available_inline(cpu, 0x80232258);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f3,-21712(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023225C:;
    ppc_fp_available_inline(cpu, 0x8023225C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_80232260:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8023228C;   /* 4, 0, 0x8023228C */
label_80232264:;
    ppc_fp_available_inline(cpu, 0x80232264);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfs f0,112(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232268:;
    ppc_fp_available_inline(cpu, 0x80232268);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_8023226C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8023228C;   /* 4, 1, 0x8023228C */
label_80232270:;
    ppc_fp_available_inline(cpu, 0x80232270);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232274:;
    ppc_fp_available_inline(cpu, 0x80232274);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)160, (f32)cpu->fpr[0]);   /* stfs f0,160(r26) */
label_80232278:;
    goto label_8023228C;   /* b 0x8023228C */
label_8023228C:;
    ppc_fp_available_inline(cpu, 0x8023228C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f3,-21712(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232290:;
    ppc_fp_available_inline(cpu, 0x80232290);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f0,152(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232294:;
    ppc_fp_available_inline(cpu, 0x80232294);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], false);   /* fcmpu cr0, f3, f0 */
label_80232298:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_802322A8;   /* 4, 2, 0x802322A8 */
label_8023229C:;
    ppc_fp_available_inline(cpu, 0x8023229C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)160);   /* lfs f0,160(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802322A0:;
    ppc_fp_available_inline(cpu, 0x802322A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], false);   /* fcmpu cr0, f3, f0 */
label_802322A4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232354;   /* 12, 2, 0x80232354 */
label_802322A8:;
    ppc_fp_available_inline(cpu, 0x802322A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802322AC:;
    ppc_fp_available_inline(cpu, 0x802322AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)152);   /* lfs f0,152(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802322B0:;
    ppc_fp_available_inline(cpu, 0x802322B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)160);   /* lfs f3,160(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802322B4:;
    ppc_fp_available_inline(cpu, 0x802322B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 5u, 4u, 0u);   /* fmuls f5, f4, f0 */
label_802322B8:;
    ppc_fp_available_inline(cpu, 0x802322B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802322BC:;
    ppc_fp_available_inline(cpu, 0x802322BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 4u, 3u);   /* fmuls f3, f4, f3 */
label_802322C0:;
    ppc_fp_available_inline(cpu, 0x802322C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)96, (f32)cpu->fpr[0]);   /* stfs f0,96(r1) */
label_802322C4:;
    ppc_fp_available_inline(cpu, 0x802322C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[5], false);   /* fcmpu cr0, f0, f5 */
label_802322C8:;
    ppc_fp_available_inline(cpu, 0x802322C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)92, (f32)cpu->fpr[5]);   /* stfs f5,92(r1) */
label_802322CC:;
    ppc_fp_available_inline(cpu, 0x802322CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)100, (f32)cpu->fpr[3]);   /* stfs f3,100(r1) */
label_802322D0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_802322DC;   /* 4, 2, 0x802322DC */
label_802322D4:;
    ppc_fp_available_inline(cpu, 0x802322D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], false);   /* fcmpu cr0, f0, f3 */
label_802322D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232354;   /* 12, 2, 0x80232354 */
label_802322DC:;
    ppc_fp_available_inline(cpu, 0x802322DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21704);   /* lfs f3,-21704(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802322E0:;
    cpu->gpr[3] = cpu->gpr[1] + 92u;   /* addi r3,r1,92 */
label_802322E4:;
    ppc_fp_available_inline(cpu, 0x802322E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21700);   /* lfs f0,-21700(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802322E8:;
    ppc_fp_available_inline(cpu, 0x802322E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 3u, 29u);   /* fmuls f3, f3, f29 */
label_802322EC:;
    ppc_fp_available_inline(cpu, 0x802322EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 29u, 0u, 3u);   /* fmuls f29, f0, f3 */
label_802322F0:;
    cpu->lr = 0x802322F4u;   /* continuation of the call at 802322F0 */
    return 0x805F9940u;
label_80232354:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)48);   /* lwz r3,48(r29) */
label_80232358:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8023235C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232374;   /* 12, 2, 0x80232374 */
label_80232360:;
    cpu->gpr[28] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r28, r30, 2, 0, 29 */
label_80232364:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[28]);   /* lwzx r0, r3, r28 */
label_80232368:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000004u;   /* rlwinm r0,r0,0,29,29 */
label_8023236C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_80232370:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802324C0;   /* 12, 2, 0x802324C0 */
label_80232374:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r3,24(r29) */
label_80232378:;
    cpu->gpr[28] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r28, r30, 2, 0, 29 */
label_8023237C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[28]);   /* lwzx r0, r3, r28 */
label_80232380:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000004u;   /* rlwinm r0,r0,0,29,29 */
label_80232384:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_80232388:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8023241C;   /* 4, 2, 0x8023241C */
label_8023238C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)124);   /* lwz r0,124(r25) */
label_80232390:;
    ppc_fp_available_inline(cpu, 0x80232390);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80232394:;
    ppc_fp_available_inline(cpu, 0x80232394);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)228);   /* lfs f2,228(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80232398:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_8023239C:;
    cpu->gpr[23] = cpu->gpr[0] & 0x00000001u;   /* rlwinm r23,r0,0,31,31 */
label_802323A0:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_802323A4:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_802323A8:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_802323AC:;
    tls_native_guest_call(cpu, 0x8023329Cu);   /* in-block call 0x8023329C */
label_802323B0:;
    ppc_fp_available_inline(cpu, 0x802323B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)176, (f32)cpu->fpr[1]);   /* stfs f1,176(r26) */
label_802323B4:;
    ppc_fp_available_inline(cpu, 0x802323B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_802323B8:;
    ppc_fp_available_inline(cpu, 0x802323B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)232);   /* lfs f2,232(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_802323BC:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_802323C0:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_802323C4:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_802323C8:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_802323CC:;
    tls_native_guest_call(cpu, 0x8023329Cu);   /* in-block call 0x8023329C */
label_802323D0:;
    ppc_fp_available_inline(cpu, 0x802323D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)180, (f32)cpu->fpr[1]);   /* stfs f1,180(r26) */
label_802323D4:;
    ppc_fp_available_inline(cpu, 0x802323D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_802323D8:;
    ppc_fp_available_inline(cpu, 0x802323D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)236);   /* lfs f2,236(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_802323DC:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_802323E0:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_802323E4:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_802323E8:;
    cpu->gpr[3] = 2u;   /* li r3,2 */
label_802323EC:;
    tls_native_guest_call(cpu, 0x8023329Cu);   /* in-block call 0x8023329C */
label_802323F0:;
    ppc_fp_available_inline(cpu, 0x802323F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 0u, 1u);   /* frsp f0, f1 */
label_802323F4:;
    ppc_fp_available_inline(cpu, 0x802323F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)168);   /* lfs f5,168(r24) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_802323F8:;
    ppc_fp_available_inline(cpu, 0x802323F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)176);   /* lfs f4,176(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802323FC:;
    ppc_fp_available_inline(cpu, 0x802323FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)180);   /* lfs f3,180(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232400:;
    ppc_fp_available_inline(cpu, 0x80232400);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 4u, 4u, 5u);   /* fmuls f4, f4, f5 */
label_80232404:;
    ppc_fp_available_inline(cpu, 0x80232404);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 3u, 5u);   /* fmuls f3, f3, f5 */
label_80232408:;
    ppc_fp_available_inline(cpu, 0x80232408);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 5u);   /* fmuls f0, f0, f5 */
label_8023240C:;
    ppc_fp_available_inline(cpu, 0x8023240C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)176, (f32)cpu->fpr[4]);   /* stfs f4,176(r26) */
label_80232410:;
    ppc_fp_available_inline(cpu, 0x80232410);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)180, (f32)cpu->fpr[3]);   /* stfs f3,180(r26) */
label_80232414:;
    ppc_fp_available_inline(cpu, 0x80232414);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)184, (f32)cpu->fpr[0]);   /* stfs f0,184(r26) */
label_80232418:;
    goto label_80232498;   /* b 0x80232498 */
label_8023241C:;
    ppc_fp_available_inline(cpu, 0x8023241C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)308);   /* lfs f0,308(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232420:;
    ppc_fp_available_inline(cpu, 0x80232420);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)168);   /* lfs f7,168(r24) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_80232424:;
    ppc_fp_available_inline(cpu, 0x80232424);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80232428:;
    ppc_fp_available_inline(cpu, 0x80232428);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 6u, 0u, 7u);   /* fmuls f6, f0, f7 */
label_8023242C:;
    ppc_fp_available_inline(cpu, 0x8023242C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)176);   /* lfs f4,176(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80232430:;
    ppc_fp_available_inline(cpu, 0x80232430);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)180);   /* lfs f3,180(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232434:;
    ppc_fp_available_inline(cpu, 0x80232434);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)184);   /* lfs f0,184(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232438:;
    ppc_fp_available_inline(cpu, 0x80232438);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[6], cpu->fpr[4], true, false, false, &r)) cpu->fpr[6] = cpu->ps1[6] = r; }   /* fmadds f6, f5, f6, f4 */
label_8023243C:;
    ppc_fp_available_inline(cpu, 0x8023243C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)176, (f32)cpu->fpr[6]);   /* stfs f6,176(r26) */
label_80232440:;
    ppc_fp_available_inline(cpu, 0x80232440);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)312);   /* lfs f5,312(r25) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80232444:;
    ppc_fp_available_inline(cpu, 0x80232444);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80232448:;
    ppc_fp_available_inline(cpu, 0x80232448);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 5u, 5u, 7u);   /* fmuls f5, f5, f7 */
label_8023244C:;
    ppc_fp_available_inline(cpu, 0x8023244C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[5], cpu->fpr[3], true, false, false, &r)) cpu->fpr[5] = cpu->ps1[5] = r; }   /* fmadds f5, f4, f5, f3 */
label_80232450:;
    ppc_fp_available_inline(cpu, 0x80232450);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)180, (f32)cpu->fpr[5]);   /* stfs f5,180(r26) */
label_80232454:;
    ppc_fp_available_inline(cpu, 0x80232454);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)316);   /* lfs f4,316(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80232458:;
    ppc_fp_available_inline(cpu, 0x80232458);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f3,-31456(r13) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023245C:;
    ppc_fp_available_inline(cpu, 0x8023245C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 4u, 4u, 7u);   /* fmuls f4, f4, f7 */
label_80232460:;
    ppc_fp_available_inline(cpu, 0x80232460);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[3], cpu->fpr[4], cpu->fpr[0], true, false, false, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fmadds f3, f3, f4, f0 */
label_80232464:;
    ppc_fp_available_inline(cpu, 0x80232464);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)184, (f32)cpu->fpr[3]);   /* stfs f3,184(r26) */
label_80232468:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-31452);   /* lwz r0,-31452(r13) */
label_8023246C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80232470:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232498;   /* 12, 2, 0x80232498 */
label_80232474:;
    ppc_fp_available_inline(cpu, 0x80232474);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)320);   /* lfs f0,320(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232478:;
    ppc_fp_available_inline(cpu, 0x80232478);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 6u, 0u);   /* fmuls f0, f6, f0 */
label_8023247C:;
    ppc_fp_available_inline(cpu, 0x8023247C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)176, (f32)cpu->fpr[0]);   /* stfs f0,176(r26) */
label_80232480:;
    ppc_fp_available_inline(cpu, 0x80232480);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)324);   /* lfs f0,324(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232484:;
    ppc_fp_available_inline(cpu, 0x80232484);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 5u, 0u);   /* fmuls f0, f5, f0 */
label_80232488:;
    ppc_fp_available_inline(cpu, 0x80232488);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)180, (f32)cpu->fpr[0]);   /* stfs f0,180(r26) */
label_8023248C:;
    ppc_fp_available_inline(cpu, 0x8023248C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)328);   /* lfs f0,328(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232490:;
    ppc_fp_available_inline(cpu, 0x80232490);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 3u, 0u);   /* fmuls f0, f3, f0 */
label_80232494:;
    ppc_fp_available_inline(cpu, 0x80232494);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)184, (f32)cpu->fpr[0]);   /* stfs f0,184(r26) */
label_80232498:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)128);   /* lwz r0,128(r25) */
label_8023249C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_802324A0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802324C0;   /* 12, 2, 0x802324C0 */
label_802324A4:;
    ppc_fp_available_inline(cpu, 0x802324A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)332);   /* lfs f3,332(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802324A8:;
    ppc_fp_available_inline(cpu, 0x802324A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)176);   /* lfs f4,176(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802324AC:;
    ppc_fp_available_inline(cpu, 0x802324AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)336);   /* lfs f0,336(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802324B0:;
    ppc_fp_available_inline(cpu, 0x802324B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 3u, 4u);   /* fmuls f3, f3, f4 */
label_802324B4:;
    ppc_fp_available_inline(cpu, 0x802324B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 4u);   /* fmuls f0, f0, f4 */
label_802324B8:;
    ppc_fp_available_inline(cpu, 0x802324B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)180, (f32)cpu->fpr[3]);   /* stfs f3,180(r26) */
label_802324BC:;
    ppc_fp_available_inline(cpu, 0x802324BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)184, (f32)cpu->fpr[0]);   /* stfs f0,184(r26) */
label_802324C0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)48);   /* lwz r3,48(r29) */
label_802324C4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_802324C8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802324DC;   /* 12, 2, 0x802324DC */
label_802324CC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[28]);   /* lwzx r0, r3, r28 */
label_802324D0:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000010u;   /* rlwinm r0,r0,0,27,27 */
label_802324D4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0010 */
label_802324D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232788;   /* 12, 2, 0x80232788 */
label_802324DC:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r4,24(r29) */
label_802324E0:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r3, r30, 2, 0, 29 */
label_802324E4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)140);   /* lwz r0,140(r25) */
label_802324E8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[3]);   /* lwzx r3, r4, r3 */
label_802324EC:;
    cpu->gpr[23] = cpu->gpr[0] & 0x00000001u;   /* rlwinm r23,r0,0,31,31 */
label_802324F0:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 28) & 0x00000001u;   /* rlwinm r0, r3, 28, 31, 31 */
label_802324F4:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 27) & 0x00000001u;   /* rlwinm r3, r3, 27, 31, 31 */
label_802324F8:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[3];   /* add. r0, r0, r3 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_802324FC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232514;   /* 12, 2, 0x80232514 */
label_80232500:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_80232504:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802325A4;   /* 12, 2, 0x802325A4 */
label_80232508:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_8023250C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232634;   /* 12, 2, 0x80232634 */
label_80232510:;
    goto label_802326B4;   /* b 0x802326B4 */
label_80232514:;
    ppc_fp_available_inline(cpu, 0x80232514);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80232518:;
    ppc_fp_available_inline(cpu, 0x80232518);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)436);   /* lfs f3,436(r25) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023251C:;
    ppc_fp_available_inline(cpu, 0x8023251C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)188);   /* lfs f0,188(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232520:;
    ppc_fp_available_inline(cpu, 0x80232520);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)192);   /* lfs f4,192(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80232524:;
    ppc_fp_available_inline(cpu, 0x80232524);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[3], cpu->fpr[0], true, false, false, &r)) cpu->fpr[7] = cpu->ps1[7] = r; }   /* fmadds f7, f5, f3, f0 */
label_80232528:;
    ppc_fp_available_inline(cpu, 0x80232528);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)196);   /* lfs f3,196(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023252C:;
    ppc_fp_available_inline(cpu, 0x8023252C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)200);   /* lfs f0,200(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232530:;
    ppc_fp_available_inline(cpu, 0x80232530);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[7]);   /* stfs f7,188(r26) */
label_80232534:;
    ppc_fp_available_inline(cpu, 0x80232534);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f6,-31456(r13) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
label_80232538:;
    ppc_fp_available_inline(cpu, 0x80232538);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)440);   /* lfs f5,440(r25) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_8023253C:;
    ppc_fp_available_inline(cpu, 0x8023253C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[6], cpu->fpr[5], cpu->fpr[4], true, false, false, &r)) cpu->fpr[6] = cpu->ps1[6] = r; }   /* fmadds f6, f6, f5, f4 */
label_80232540:;
    ppc_fp_available_inline(cpu, 0x80232540);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[6]);   /* stfs f6,192(r26) */
label_80232544:;
    ppc_fp_available_inline(cpu, 0x80232544);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80232548:;
    ppc_fp_available_inline(cpu, 0x80232548);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)444);   /* lfs f4,444(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_8023254C:;
    ppc_fp_available_inline(cpu, 0x8023254C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[4], cpu->fpr[3], true, false, false, &r)) cpu->fpr[5] = cpu->ps1[5] = r; }   /* fmadds f5, f5, f4, f3 */
label_80232550:;
    ppc_fp_available_inline(cpu, 0x80232550);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[5]);   /* stfs f5,196(r26) */
label_80232554:;
    ppc_fp_available_inline(cpu, 0x80232554);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80232558:;
    ppc_fp_available_inline(cpu, 0x80232558);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)448);   /* lfs f3,448(r25) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023255C:;
    ppc_fp_available_inline(cpu, 0x8023255C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[3], cpu->fpr[0], true, false, false, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fmadds f3, f4, f3, f0 */
label_80232560:;
    ppc_fp_available_inline(cpu, 0x80232560);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)200, (f32)cpu->fpr[3]);   /* stfs f3,200(r26) */
label_80232564:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-31452);   /* lwz r0,-31452(r13) */
label_80232568:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8023256C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802326B4;   /* 12, 2, 0x802326B4 */
label_80232570:;
    ppc_fp_available_inline(cpu, 0x80232570);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)452);   /* lfs f0,452(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232574:;
    ppc_fp_available_inline(cpu, 0x80232574);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 7u, 0u);   /* fmuls f0, f7, f0 */
label_80232578:;
    ppc_fp_available_inline(cpu, 0x80232578);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[0]);   /* stfs f0,188(r26) */
label_8023257C:;
    ppc_fp_available_inline(cpu, 0x8023257C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)456);   /* lfs f0,456(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232580:;
    ppc_fp_available_inline(cpu, 0x80232580);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 6u, 0u);   /* fmuls f0, f6, f0 */
label_80232584:;
    ppc_fp_available_inline(cpu, 0x80232584);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[0]);   /* stfs f0,192(r26) */
label_80232588:;
    ppc_fp_available_inline(cpu, 0x80232588);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)460);   /* lfs f0,460(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023258C:;
    ppc_fp_available_inline(cpu, 0x8023258C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 5u, 0u);   /* fmuls f0, f5, f0 */
label_80232590:;
    ppc_fp_available_inline(cpu, 0x80232590);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[0]);   /* stfs f0,196(r26) */
label_80232594:;
    ppc_fp_available_inline(cpu, 0x80232594);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)464);   /* lfs f0,464(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232598:;
    ppc_fp_available_inline(cpu, 0x80232598);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 3u, 0u);   /* fmuls f0, f3, f0 */
label_8023259C:;
    ppc_fp_available_inline(cpu, 0x8023259C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)200, (f32)cpu->fpr[0]);   /* stfs f0,200(r26) */
label_802325A0:;
    goto label_802326B4;   /* b 0x802326B4 */
label_802325A4:;
    ppc_fp_available_inline(cpu, 0x802325A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_802325A8:;
    ppc_fp_available_inline(cpu, 0x802325A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)436);   /* lfs f4,436(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802325AC:;
    ppc_fp_available_inline(cpu, 0x802325AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)188);   /* lfs f0,188(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802325B0:;
    ppc_fp_available_inline(cpu, 0x802325B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)192);   /* lfs f3,192(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802325B4:;
    ppc_fp_available_inline(cpu, 0x802325B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[4], cpu->fpr[0], true, false, false, &r)) cpu->fpr[6] = cpu->ps1[6] = r; }   /* fmadds f6, f5, f4, f0 */
label_802325B8:;
    ppc_fp_available_inline(cpu, 0x802325B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)196);   /* lfs f0,196(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802325BC:;
    ppc_fp_available_inline(cpu, 0x802325BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[6]);   /* stfs f6,188(r26) */
label_802325C0:;
    ppc_fp_available_inline(cpu, 0x802325C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_802325C4:;
    ppc_fp_available_inline(cpu, 0x802325C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)440);   /* lfs f4,440(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802325C8:;
    ppc_fp_available_inline(cpu, 0x802325C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[4], cpu->fpr[3], true, false, false, &r)) cpu->fpr[5] = cpu->ps1[5] = r; }   /* fmadds f5, f5, f4, f3 */
label_802325CC:;
    ppc_fp_available_inline(cpu, 0x802325CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[5]);   /* stfs f5,192(r26) */
label_802325D0:;
    ppc_fp_available_inline(cpu, 0x802325D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802325D4:;
    ppc_fp_available_inline(cpu, 0x802325D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)444);   /* lfs f3,444(r25) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802325D8:;
    ppc_fp_available_inline(cpu, 0x802325D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[3], cpu->fpr[0], true, false, false, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fmadds f3, f4, f3, f0 */
label_802325DC:;
    ppc_fp_available_inline(cpu, 0x802325DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[3]);   /* stfs f3,196(r26) */
label_802325E0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-31452);   /* lwz r0,-31452(r13) */
label_802325E4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_802325E8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232610;   /* 12, 2, 0x80232610 */
label_802325EC:;
    ppc_fp_available_inline(cpu, 0x802325EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)452);   /* lfs f0,452(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802325F0:;
    ppc_fp_available_inline(cpu, 0x802325F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 6u, 0u);   /* fmuls f0, f6, f0 */
label_802325F4:;
    ppc_fp_available_inline(cpu, 0x802325F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[0]);   /* stfs f0,188(r26) */
label_802325F8:;
    ppc_fp_available_inline(cpu, 0x802325F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)456);   /* lfs f0,456(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802325FC:;
    ppc_fp_available_inline(cpu, 0x802325FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 5u, 0u);   /* fmuls f0, f5, f0 */
label_80232600:;
    ppc_fp_available_inline(cpu, 0x80232600);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[0]);   /* stfs f0,192(r26) */
label_80232604:;
    ppc_fp_available_inline(cpu, 0x80232604);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)460);   /* lfs f0,460(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232608:;
    ppc_fp_available_inline(cpu, 0x80232608);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 3u, 0u);   /* fmuls f0, f3, f0 */
label_8023260C:;
    ppc_fp_available_inline(cpu, 0x8023260C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[0]);   /* stfs f0,196(r26) */
label_80232610:;
    ppc_fp_available_inline(cpu, 0x80232610);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80232614:;
    ppc_fp_available_inline(cpu, 0x80232614);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)252);   /* lfs f2,252(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80232618:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_8023261C:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80232620:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80232624:;
    cpu->gpr[3] = 6u;   /* li r3,6 */
label_80232628:;
    tls_native_guest_call(cpu, 0x8023329Cu);   /* in-block call 0x8023329C */
label_8023262C:;
    ppc_fp_available_inline(cpu, 0x8023262C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)200, (f32)cpu->fpr[1]);   /* stfs f1,200(r26) */
label_80232630:;
    goto label_802326B4;   /* b 0x802326B4 */
label_80232634:;
    ppc_fp_available_inline(cpu, 0x80232634);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80232638:;
    ppc_fp_available_inline(cpu, 0x80232638);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)252);   /* lfs f2,252(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8023263C:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80232640:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80232644:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80232648:;
    cpu->gpr[3] = 6u;   /* li r3,6 */
label_8023264C:;
    tls_native_guest_call(cpu, 0x8023329Cu);   /* in-block call 0x8023329C */
label_80232650:;
    ppc_fp_available_inline(cpu, 0x80232650);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)200, (f32)cpu->fpr[1]);   /* stfs f1,200(r26) */
label_80232654:;
    ppc_fp_available_inline(cpu, 0x80232654);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80232658:;
    ppc_fp_available_inline(cpu, 0x80232658);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)240);   /* lfs f2,240(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8023265C:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80232660:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80232664:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80232668:;
    cpu->gpr[3] = 3u;   /* li r3,3 */
label_8023266C:;
    tls_native_guest_call(cpu, 0x8023329Cu);   /* in-block call 0x8023329C */
label_80232670:;
    ppc_fp_available_inline(cpu, 0x80232670);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[1]);   /* stfs f1,188(r26) */
label_80232674:;
    ppc_fp_available_inline(cpu, 0x80232674);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80232678:;
    ppc_fp_available_inline(cpu, 0x80232678);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)244);   /* lfs f2,244(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8023267C:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80232680:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80232684:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80232688:;
    cpu->gpr[3] = 4u;   /* li r3,4 */
label_8023268C:;
    tls_native_guest_call(cpu, 0x8023329Cu);   /* in-block call 0x8023329C */
label_80232690:;
    ppc_fp_available_inline(cpu, 0x80232690);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[1]);   /* stfs f1,192(r26) */
label_80232694:;
    ppc_fp_available_inline(cpu, 0x80232694);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80232698:;
    ppc_fp_available_inline(cpu, 0x80232698);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)248);   /* lfs f2,248(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8023269C:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_802326A0:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_802326A4:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_802326A8:;
    cpu->gpr[3] = 5u;   /* li r3,5 */
label_802326AC:;
    tls_native_guest_call(cpu, 0x8023329Cu);   /* in-block call 0x8023329C */
label_802326B0:;
    ppc_fp_available_inline(cpu, 0x802326B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[1]);   /* stfs f1,196(r26) */
label_802326B4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)144);   /* lwz r0,144(r25) */
label_802326B8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_802326BC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802326DC;   /* 12, 2, 0x802326DC */
label_802326C0:;
    ppc_fp_available_inline(cpu, 0x802326C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)348);   /* lfs f3,348(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802326C4:;
    ppc_fp_available_inline(cpu, 0x802326C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)188);   /* lfs f4,188(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802326C8:;
    ppc_fp_available_inline(cpu, 0x802326C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)352);   /* lfs f0,352(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802326CC:;
    ppc_fp_available_inline(cpu, 0x802326CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 3u, 4u);   /* fmuls f3, f3, f4 */
label_802326D0:;
    ppc_fp_available_inline(cpu, 0x802326D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 4u);   /* fmuls f0, f0, f4 */
label_802326D4:;
    ppc_fp_available_inline(cpu, 0x802326D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[3]);   /* stfs f3,192(r26) */
label_802326D8:;
    ppc_fp_available_inline(cpu, 0x802326D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[0]);   /* stfs f0,196(r26) */
label_802326DC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)76);   /* lwz r0,76(r25) */
label_802326E0:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm. r0,r0,0,30,30 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_802326E4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80232788;   /* 4, 2, 0x80232788 */
label_802326E8:;
    ppc_fp_available_inline(cpu, 0x802326E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)188);   /* lfs f3,188(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802326EC:;
    ppc_fp_available_inline(cpu, 0x802326EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802326F0:;
    ppc_fp_available_inline(cpu, 0x802326F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_802326F4:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80232700;   /* 4, 0, 0x80232700 */
label_802326F8:;
    ppc_fp_available_inline(cpu, 0x802326F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[0]);   /* stfs f0,188(r26) */
label_802326FC:;
    goto label_80232710;   /* b 0x80232710 */
label_80232700:;
    ppc_fp_available_inline(cpu, 0x80232700);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21708);   /* lfs f0,-21708(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232704:;
    ppc_fp_available_inline(cpu, 0x80232704);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_80232708:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80232710;   /* 4, 1, 0x80232710 */
label_8023270C:;
    ppc_fp_available_inline(cpu, 0x8023270C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[0]);   /* stfs f0,188(r26) */
label_80232710:;
    ppc_fp_available_inline(cpu, 0x80232710);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)192);   /* lfs f3,192(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232714:;
    ppc_fp_available_inline(cpu, 0x80232714);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232718:;
    ppc_fp_available_inline(cpu, 0x80232718);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_8023271C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80232728;   /* 4, 0, 0x80232728 */
label_80232720:;
    ppc_fp_available_inline(cpu, 0x80232720);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[0]);   /* stfs f0,192(r26) */
label_80232724:;
    goto label_80232738;   /* b 0x80232738 */
label_80232728:;
    ppc_fp_available_inline(cpu, 0x80232728);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21708);   /* lfs f0,-21708(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023272C:;
    ppc_fp_available_inline(cpu, 0x8023272C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_80232730:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80232738;   /* 4, 1, 0x80232738 */
label_80232734:;
    ppc_fp_available_inline(cpu, 0x80232734);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[0]);   /* stfs f0,192(r26) */
label_80232738:;
    ppc_fp_available_inline(cpu, 0x80232738);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)196);   /* lfs f3,196(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023273C:;
    ppc_fp_available_inline(cpu, 0x8023273C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232740:;
    ppc_fp_available_inline(cpu, 0x80232740);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_80232744:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80232750;   /* 4, 0, 0x80232750 */
label_80232748:;
    ppc_fp_available_inline(cpu, 0x80232748);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[0]);   /* stfs f0,196(r26) */
label_8023274C:;
    goto label_80232760;   /* b 0x80232760 */
label_80232750:;
    ppc_fp_available_inline(cpu, 0x80232750);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21708);   /* lfs f0,-21708(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232754:;
    ppc_fp_available_inline(cpu, 0x80232754);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_80232758:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80232760;   /* 4, 1, 0x80232760 */
label_8023275C:;
    ppc_fp_available_inline(cpu, 0x8023275C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[0]);   /* stfs f0,196(r26) */
label_80232760:;
    ppc_fp_available_inline(cpu, 0x80232760);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)200);   /* lfs f3,200(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232764:;
    ppc_fp_available_inline(cpu, 0x80232764);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232768:;
    ppc_fp_available_inline(cpu, 0x80232768);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_8023276C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80232778;   /* 4, 0, 0x80232778 */
label_80232770:;
    ppc_fp_available_inline(cpu, 0x80232770);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)200, (f32)cpu->fpr[0]);   /* stfs f0,200(r26) */
label_80232774:;
    goto label_80232788;   /* b 0x80232788 */
label_80232778:;
    ppc_fp_available_inline(cpu, 0x80232778);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21708);   /* lfs f0,-21708(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023277C:;
    ppc_fp_available_inline(cpu, 0x8023277C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_80232780:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80232788;   /* 4, 1, 0x80232788 */
label_80232784:;
    ppc_fp_available_inline(cpu, 0x80232784);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)200, (f32)cpu->fpr[0]);   /* stfs f0,200(r26) */
label_80232788:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r3,24(r29) */
label_8023278C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r30, 2, 0, 29 */
label_80232790:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lwzx r0, r3, r0 */
label_80232794:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000100u;   /* rlwinm r0,r0,0,23,23 */
label_80232798:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(256u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0100 */
label_8023279C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_802327E0;   /* 4, 2, 0x802327E0 */
label_802327A0:;
    ppc_fp_available_inline(cpu, 0x802327A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_802327A4:;
    ppc_fp_available_inline(cpu, 0x802327A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f2,-21712(r2) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_802327A8:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_802327AC:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_802327B0:;
    cpu->gpr[3] = 10u;   /* li r3,10 */
label_802327B4:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_802327B8:;
    tls_native_guest_call(cpu, 0x8023329Cu);   /* in-block call 0x8023329C */
label_802327BC:;
    ppc_fp_available_inline(cpu, 0x802327BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)220, (f32)cpu->fpr[1]);   /* stfs f1,220(r26) */
label_802327C0:;
    ppc_fp_available_inline(cpu, 0x802327C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_802327C4:;
    ppc_fp_available_inline(cpu, 0x802327C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f2,-21712(r2) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_802327C8:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_802327CC:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_802327D0:;
    cpu->gpr[3] = 11u;   /* li r3,11 */
label_802327D4:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_802327D8:;
    tls_native_guest_call(cpu, 0x8023329Cu);   /* in-block call 0x8023329C */
label_802327DC:;
    ppc_fp_available_inline(cpu, 0x802327DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)224, (f32)cpu->fpr[1]);   /* stfs f1,224(r26) */
label_802327E0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)76);   /* lwz r0,76(r25) */
label_802327E4:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00020000u;   /* rlwinm. r0,r0,0,14,14 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_802327E8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8023280C;   /* 12, 2, 0x8023280C */
label_802327EC:;
    ppc_fp_available_inline(cpu, 0x802327EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)176);   /* lfs f3,176(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802327F0:;
    ppc_fp_available_inline(cpu, 0x802327F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)164);   /* lfs f0,164(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802327F4:;
    ppc_fp_available_inline(cpu, 0x802327F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)128, false, 0u, false, 0x802327F4u);   /* psq_l f1, 128(r26), 0, 0 */
label_802327F8:;
    ppc_fp_available_inline(cpu, 0x802327F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)136);   /* lfs f2,136(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_802327FC:;
    ppc_fp_available_inline(cpu, 0x802327FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)404, false, 0u, false, 0x802327FCu);   /* psq_st f1, 404(r26), 0, 0 */
label_80232800:;
    ppc_fp_available_inline(cpu, 0x80232800);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)412, (f32)cpu->fpr[2]);   /* stfs f2,412(r26) */
label_80232804:;
    ppc_fp_available_inline(cpu, 0x80232804);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)416, (f32)cpu->fpr[0]);   /* stfs f0,416(r26) */
label_80232808:;
    ppc_fp_available_inline(cpu, 0x80232808);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)420, (f32)cpu->fpr[3]);   /* stfs f3,420(r26) */
label_8023280C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)76);   /* lwz r0,76(r25) */
label_80232810:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000800u;   /* rlwinm. r0,r0,0,20,20 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80232814:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802328A8;   /* 12, 2, 0x802328A8 */
label_80232818:;
    ppc_fp_available_inline(cpu, 0x80232818);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)128);   /* lfs f3,128(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023281C:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80232820:;
    ppc_fp_available_inline(cpu, 0x80232820);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)0);   /* lfs f0,0(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232824:;
    ppc_fp_available_inline(cpu, 0x80232824);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], false);   /* fcmpu cr0, f3, f0 */
label_80232828:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80232850;   /* 4, 2, 0x80232850 */
label_8023282C:;
    ppc_fp_available_inline(cpu, 0x8023282C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)132);   /* lfs f3,132(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232830:;
    ppc_fp_available_inline(cpu, 0x80232830);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lfs f0,4(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232834:;
    ppc_fp_available_inline(cpu, 0x80232834);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], false);   /* fcmpu cr0, f3, f0 */
label_80232838:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80232850;   /* 4, 2, 0x80232850 */
label_8023283C:;
    ppc_fp_available_inline(cpu, 0x8023283C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)136);   /* lfs f3,136(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232840:;
    ppc_fp_available_inline(cpu, 0x80232840);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lfs f0,8(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232844:;
    ppc_fp_available_inline(cpu, 0x80232844);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], false);   /* fcmpu cr0, f3, f0 */
label_80232848:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80232850;   /* 4, 2, 0x80232850 */
label_8023284C:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_80232850:;
    cpu->gpr[0] = cpu->gpr[0] ? (u32)__builtin_clz(cpu->gpr[0]) : 32u;   /* cntlzw r0, r0 */
label_80232854:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm. r0, r0, 27, 5, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80232858:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802328A8;   /* 12, 2, 0x802328A8 */
label_8023285C:;
    ppc_fp_available_inline(cpu, 0x8023285C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)136);   /* lfs f3,136(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232860:;
    cpu->gpr[3] = cpu->gpr[26] + 372u;   /* addi r3,r26,372 */
label_80232864:;
    ppc_fp_available_inline(cpu, 0x80232864);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lfs f0,8(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232868:;
    cpu->gpr[5] = cpu->gpr[1] + 8u;   /* addi r5,r1,8 */
label_8023286C:;
    ppc_fp_available_inline(cpu, 0x8023286C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)132);   /* lfs f5,132(r26) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80232870:;
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
label_80232874:;
    ppc_fp_available_inline(cpu, 0x80232874);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 2u, 3u, 0u);   /* fsubs f2, f3, f0 */
label_80232878:;
    ppc_fp_available_inline(cpu, 0x80232878);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lfs f4,4(r27) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_8023287C:;
    ppc_fp_available_inline(cpu, 0x8023287C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)128);   /* lfs f3,128(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232880:;
    ppc_fp_available_inline(cpu, 0x80232880);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)0);   /* lfs f0,0(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232884:;
    ppc_fp_available_inline(cpu, 0x80232884);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 4u, 5u, 4u);   /* fsubs f4, f5, f4 */
label_80232888:;
    ppc_fp_available_inline(cpu, 0x80232888);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[2]);   /* stfs f2,16(r1) */
label_8023288C:;
    ppc_fp_available_inline(cpu, 0x8023288C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 3u, 0u);   /* fsubs f0, f3, f0 */
label_80232890:;
    ppc_fp_available_inline(cpu, 0x80232890);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)12, (f32)cpu->fpr[4]);   /* stfs f4,12(r1) */
label_80232894:;
    ppc_fp_available_inline(cpu, 0x80232894);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)8, (f32)cpu->fpr[0]);   /* stfs f0,8(r1) */
label_80232898:;
    ppc_fp_available_inline(cpu, 0x80232898);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x80232898u);   /* psq_l f1, 0(r5), 0, 0 */
label_8023289C:;
    ppc_fp_available_inline(cpu, 0x8023289C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8023289Cu);   /* psq_st f1, 0(r3), 0, 0 */
label_802328A0:;
    ppc_fp_available_inline(cpu, 0x802328A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)380, (f32)cpu->fpr[2]);   /* stfs f2,380(r26) */
label_802328A4:;
    cpu->lr = 0x802328A8u;   /* continuation of the call at 802328A4 */
    return 0x805F98D0u;
label_802328A8:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_802328AC:;
    cpu->gpr[11] = cpu->gpr[1] + 208u;   /* addi r11,r1,208 */
label_802328B0:;
    ppc_fp_available_inline(cpu, 0x802328B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)248, false, 0u, false, 0x802328B0u);   /* psq_l f31, 248(r1), 0, 0 */
label_802328B4:;
    ppc_fp_available_inline(cpu, 0x802328B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)240);   /* lfd f31,240(r1) */
label_802328B8:;
    ppc_fp_available_inline(cpu, 0x802328B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)232, false, 0u, false, 0x802328B8u);   /* psq_l f30, 232(r1), 0, 0 */
label_802328BC:;
    ppc_fp_available_inline(cpu, 0x802328BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)224);   /* lfd f30,224(r1) */
label_802328C0:;
    ppc_fp_available_inline(cpu, 0x802328C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)216, false, 0u, false, 0x802328C0u);   /* psq_l f29, 216(r1), 0, 0 */
label_802328C4:;
    ppc_fp_available_inline(cpu, 0x802328C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)208);   /* lfd f29,208(r1) */
label_802328C8:;
    cpu->lr = 0x802328CCu;   /* continuation of the call at 802328C8 */
    return 0x80695EE8u;
}

u32 tls_native_fn_802322F4(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x802322F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 3u, 1u, 29u);   /* fdivs f3, f1, f29 */
    ppc_fp_available_inline(cpu, 0x802322F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21656);   /* lfs f0,-21656(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x802322FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)596);   /* lfs f5,596(r25) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 92u;   /* addi r3,r1,92 */
    ppc_fp_available_inline(cpu, 0x80232304);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)384);   /* lfs f4,384(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 20u;   /* addi r4,r1,20 */
    ppc_fp_available_inline(cpu, 0x8023230C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 6u, 0u, 3u);   /* fmuls f6, f0, f3 */
    ppc_fp_available_inline(cpu, 0x80232310);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f3,-21712(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x80232314);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21652);   /* lfs f0,-21652(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[1] + 32u;   /* addi r5,r1,32 */
    ppc_fp_available_inline(cpu, 0x8023231C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[6], cpu->fpr[4], true, false, false, &r)) cpu->fpr[4] = cpu->ps1[4] = r; }   /* fmadds f4, f5, f6, f4 */
    ppc_fp_available_inline(cpu, 0x80232320);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)384, (f32)cpu->fpr[4]);   /* stfs f4,384(r26) */
    ppc_fp_available_inline(cpu, 0x80232324);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)20, (f32)cpu->fpr[3]);   /* stfs f3,20(r1) */
    ppc_fp_available_inline(cpu, 0x80232328);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)24, (f32)cpu->fpr[0]);   /* stfs f0,24(r1) */
    ppc_fp_available_inline(cpu, 0x8023232C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[3]);   /* stfs f3,28(r1) */
    cpu->lr = 0x80232334u;
    return 0x805F99B0u;
}

u32 tls_native_fn_80232334(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[1] + 32u;   /* addi r4,r1,32 */
    ppc_fp_available_inline(cpu, 0x80232338);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lfs f2,40(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8023233C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x8023233Cu);   /* psq_l f1, 0(r4), 0, 0 */
    cpu->gpr[3] = cpu->gpr[26] + 388u;   /* addi r3,r26,388 */
    ppc_fp_available_inline(cpu, 0x80232344);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x80232344u);   /* psq_st f1, 0(r3), 0, 0 */
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
    ppc_fp_available_inline(cpu, 0x8023234C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)396, (f32)cpu->fpr[2]);   /* stfs f2,396(r26) */
    cpu->lr = 0x80232354u;
    return 0x805F98D0u;
}

u32 tls_native_fn_80232354(CPUState* cpu) {
    goto label_80232354;   /* the region is a graph: enter at the row's pc */
label_80232354:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)48);   /* lwz r3,48(r29) */
label_80232358:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8023235C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232374;   /* 12, 2, 0x80232374 */
label_80232360:;
    cpu->gpr[28] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r28, r30, 2, 0, 29 */
label_80232364:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[28]);   /* lwzx r0, r3, r28 */
label_80232368:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000004u;   /* rlwinm r0,r0,0,29,29 */
label_8023236C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_80232370:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802324C0;   /* 12, 2, 0x802324C0 */
label_80232374:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r3,24(r29) */
label_80232378:;
    cpu->gpr[28] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r28, r30, 2, 0, 29 */
label_8023237C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[28]);   /* lwzx r0, r3, r28 */
label_80232380:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000004u;   /* rlwinm r0,r0,0,29,29 */
label_80232384:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_80232388:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8023241C;   /* 4, 2, 0x8023241C */
label_8023238C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)124);   /* lwz r0,124(r25) */
label_80232390:;
    ppc_fp_available_inline(cpu, 0x80232390);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80232394:;
    ppc_fp_available_inline(cpu, 0x80232394);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)228);   /* lfs f2,228(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80232398:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_8023239C:;
    cpu->gpr[23] = cpu->gpr[0] & 0x00000001u;   /* rlwinm r23,r0,0,31,31 */
label_802323A0:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_802323A4:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_802323A8:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_802323AC:;
    tls_native_guest_call(cpu, 0x8023329Cu);   /* in-block call 0x8023329C */
label_802323B0:;
    ppc_fp_available_inline(cpu, 0x802323B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)176, (f32)cpu->fpr[1]);   /* stfs f1,176(r26) */
label_802323B4:;
    ppc_fp_available_inline(cpu, 0x802323B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_802323B8:;
    ppc_fp_available_inline(cpu, 0x802323B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)232);   /* lfs f2,232(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_802323BC:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_802323C0:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_802323C4:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_802323C8:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_802323CC:;
    tls_native_guest_call(cpu, 0x8023329Cu);   /* in-block call 0x8023329C */
label_802323D0:;
    ppc_fp_available_inline(cpu, 0x802323D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)180, (f32)cpu->fpr[1]);   /* stfs f1,180(r26) */
label_802323D4:;
    ppc_fp_available_inline(cpu, 0x802323D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_802323D8:;
    ppc_fp_available_inline(cpu, 0x802323D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)236);   /* lfs f2,236(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_802323DC:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_802323E0:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_802323E4:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_802323E8:;
    cpu->gpr[3] = 2u;   /* li r3,2 */
label_802323EC:;
    tls_native_guest_call(cpu, 0x8023329Cu);   /* in-block call 0x8023329C */
label_802323F0:;
    ppc_fp_available_inline(cpu, 0x802323F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 0u, 1u);   /* frsp f0, f1 */
label_802323F4:;
    ppc_fp_available_inline(cpu, 0x802323F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)168);   /* lfs f5,168(r24) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_802323F8:;
    ppc_fp_available_inline(cpu, 0x802323F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)176);   /* lfs f4,176(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802323FC:;
    ppc_fp_available_inline(cpu, 0x802323FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)180);   /* lfs f3,180(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232400:;
    ppc_fp_available_inline(cpu, 0x80232400);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 4u, 4u, 5u);   /* fmuls f4, f4, f5 */
label_80232404:;
    ppc_fp_available_inline(cpu, 0x80232404);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 3u, 5u);   /* fmuls f3, f3, f5 */
label_80232408:;
    ppc_fp_available_inline(cpu, 0x80232408);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 5u);   /* fmuls f0, f0, f5 */
label_8023240C:;
    ppc_fp_available_inline(cpu, 0x8023240C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)176, (f32)cpu->fpr[4]);   /* stfs f4,176(r26) */
label_80232410:;
    ppc_fp_available_inline(cpu, 0x80232410);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)180, (f32)cpu->fpr[3]);   /* stfs f3,180(r26) */
label_80232414:;
    ppc_fp_available_inline(cpu, 0x80232414);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)184, (f32)cpu->fpr[0]);   /* stfs f0,184(r26) */
label_80232418:;
    goto label_80232498;   /* b 0x80232498 */
label_8023241C:;
    ppc_fp_available_inline(cpu, 0x8023241C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)308);   /* lfs f0,308(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232420:;
    ppc_fp_available_inline(cpu, 0x80232420);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)168);   /* lfs f7,168(r24) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_80232424:;
    ppc_fp_available_inline(cpu, 0x80232424);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80232428:;
    ppc_fp_available_inline(cpu, 0x80232428);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 6u, 0u, 7u);   /* fmuls f6, f0, f7 */
label_8023242C:;
    ppc_fp_available_inline(cpu, 0x8023242C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)176);   /* lfs f4,176(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80232430:;
    ppc_fp_available_inline(cpu, 0x80232430);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)180);   /* lfs f3,180(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232434:;
    ppc_fp_available_inline(cpu, 0x80232434);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)184);   /* lfs f0,184(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232438:;
    ppc_fp_available_inline(cpu, 0x80232438);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[6], cpu->fpr[4], true, false, false, &r)) cpu->fpr[6] = cpu->ps1[6] = r; }   /* fmadds f6, f5, f6, f4 */
label_8023243C:;
    ppc_fp_available_inline(cpu, 0x8023243C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)176, (f32)cpu->fpr[6]);   /* stfs f6,176(r26) */
label_80232440:;
    ppc_fp_available_inline(cpu, 0x80232440);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)312);   /* lfs f5,312(r25) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80232444:;
    ppc_fp_available_inline(cpu, 0x80232444);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80232448:;
    ppc_fp_available_inline(cpu, 0x80232448);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 5u, 5u, 7u);   /* fmuls f5, f5, f7 */
label_8023244C:;
    ppc_fp_available_inline(cpu, 0x8023244C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[5], cpu->fpr[3], true, false, false, &r)) cpu->fpr[5] = cpu->ps1[5] = r; }   /* fmadds f5, f4, f5, f3 */
label_80232450:;
    ppc_fp_available_inline(cpu, 0x80232450);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)180, (f32)cpu->fpr[5]);   /* stfs f5,180(r26) */
label_80232454:;
    ppc_fp_available_inline(cpu, 0x80232454);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)316);   /* lfs f4,316(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80232458:;
    ppc_fp_available_inline(cpu, 0x80232458);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f3,-31456(r13) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023245C:;
    ppc_fp_available_inline(cpu, 0x8023245C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 4u, 4u, 7u);   /* fmuls f4, f4, f7 */
label_80232460:;
    ppc_fp_available_inline(cpu, 0x80232460);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[3], cpu->fpr[4], cpu->fpr[0], true, false, false, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fmadds f3, f3, f4, f0 */
label_80232464:;
    ppc_fp_available_inline(cpu, 0x80232464);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)184, (f32)cpu->fpr[3]);   /* stfs f3,184(r26) */
label_80232468:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-31452);   /* lwz r0,-31452(r13) */
label_8023246C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80232470:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232498;   /* 12, 2, 0x80232498 */
label_80232474:;
    ppc_fp_available_inline(cpu, 0x80232474);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)320);   /* lfs f0,320(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232478:;
    ppc_fp_available_inline(cpu, 0x80232478);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 6u, 0u);   /* fmuls f0, f6, f0 */
label_8023247C:;
    ppc_fp_available_inline(cpu, 0x8023247C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)176, (f32)cpu->fpr[0]);   /* stfs f0,176(r26) */
label_80232480:;
    ppc_fp_available_inline(cpu, 0x80232480);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)324);   /* lfs f0,324(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232484:;
    ppc_fp_available_inline(cpu, 0x80232484);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 5u, 0u);   /* fmuls f0, f5, f0 */
label_80232488:;
    ppc_fp_available_inline(cpu, 0x80232488);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)180, (f32)cpu->fpr[0]);   /* stfs f0,180(r26) */
label_8023248C:;
    ppc_fp_available_inline(cpu, 0x8023248C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)328);   /* lfs f0,328(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232490:;
    ppc_fp_available_inline(cpu, 0x80232490);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 3u, 0u);   /* fmuls f0, f3, f0 */
label_80232494:;
    ppc_fp_available_inline(cpu, 0x80232494);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)184, (f32)cpu->fpr[0]);   /* stfs f0,184(r26) */
label_80232498:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)128);   /* lwz r0,128(r25) */
label_8023249C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_802324A0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802324C0;   /* 12, 2, 0x802324C0 */
label_802324A4:;
    ppc_fp_available_inline(cpu, 0x802324A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)332);   /* lfs f3,332(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802324A8:;
    ppc_fp_available_inline(cpu, 0x802324A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)176);   /* lfs f4,176(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802324AC:;
    ppc_fp_available_inline(cpu, 0x802324AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)336);   /* lfs f0,336(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802324B0:;
    ppc_fp_available_inline(cpu, 0x802324B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 3u, 4u);   /* fmuls f3, f3, f4 */
label_802324B4:;
    ppc_fp_available_inline(cpu, 0x802324B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 4u);   /* fmuls f0, f0, f4 */
label_802324B8:;
    ppc_fp_available_inline(cpu, 0x802324B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)180, (f32)cpu->fpr[3]);   /* stfs f3,180(r26) */
label_802324BC:;
    ppc_fp_available_inline(cpu, 0x802324BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)184, (f32)cpu->fpr[0]);   /* stfs f0,184(r26) */
label_802324C0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)48);   /* lwz r3,48(r29) */
label_802324C4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_802324C8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802324DC;   /* 12, 2, 0x802324DC */
label_802324CC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[28]);   /* lwzx r0, r3, r28 */
label_802324D0:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000010u;   /* rlwinm r0,r0,0,27,27 */
label_802324D4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0010 */
label_802324D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232788;   /* 12, 2, 0x80232788 */
label_802324DC:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r4,24(r29) */
label_802324E0:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r3, r30, 2, 0, 29 */
label_802324E4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)140);   /* lwz r0,140(r25) */
label_802324E8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[3]);   /* lwzx r3, r4, r3 */
label_802324EC:;
    cpu->gpr[23] = cpu->gpr[0] & 0x00000001u;   /* rlwinm r23,r0,0,31,31 */
label_802324F0:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 28) & 0x00000001u;   /* rlwinm r0, r3, 28, 31, 31 */
label_802324F4:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 27) & 0x00000001u;   /* rlwinm r3, r3, 27, 31, 31 */
label_802324F8:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[3];   /* add. r0, r0, r3 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_802324FC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232514;   /* 12, 2, 0x80232514 */
label_80232500:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_80232504:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802325A4;   /* 12, 2, 0x802325A4 */
label_80232508:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_8023250C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232634;   /* 12, 2, 0x80232634 */
label_80232510:;
    goto label_802326B4;   /* b 0x802326B4 */
label_80232514:;
    ppc_fp_available_inline(cpu, 0x80232514);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80232518:;
    ppc_fp_available_inline(cpu, 0x80232518);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)436);   /* lfs f3,436(r25) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023251C:;
    ppc_fp_available_inline(cpu, 0x8023251C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)188);   /* lfs f0,188(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232520:;
    ppc_fp_available_inline(cpu, 0x80232520);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)192);   /* lfs f4,192(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80232524:;
    ppc_fp_available_inline(cpu, 0x80232524);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[3], cpu->fpr[0], true, false, false, &r)) cpu->fpr[7] = cpu->ps1[7] = r; }   /* fmadds f7, f5, f3, f0 */
label_80232528:;
    ppc_fp_available_inline(cpu, 0x80232528);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)196);   /* lfs f3,196(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023252C:;
    ppc_fp_available_inline(cpu, 0x8023252C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)200);   /* lfs f0,200(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232530:;
    ppc_fp_available_inline(cpu, 0x80232530);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[7]);   /* stfs f7,188(r26) */
label_80232534:;
    ppc_fp_available_inline(cpu, 0x80232534);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f6,-31456(r13) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
label_80232538:;
    ppc_fp_available_inline(cpu, 0x80232538);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)440);   /* lfs f5,440(r25) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_8023253C:;
    ppc_fp_available_inline(cpu, 0x8023253C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[6], cpu->fpr[5], cpu->fpr[4], true, false, false, &r)) cpu->fpr[6] = cpu->ps1[6] = r; }   /* fmadds f6, f6, f5, f4 */
label_80232540:;
    ppc_fp_available_inline(cpu, 0x80232540);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[6]);   /* stfs f6,192(r26) */
label_80232544:;
    ppc_fp_available_inline(cpu, 0x80232544);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80232548:;
    ppc_fp_available_inline(cpu, 0x80232548);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)444);   /* lfs f4,444(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_8023254C:;
    ppc_fp_available_inline(cpu, 0x8023254C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[4], cpu->fpr[3], true, false, false, &r)) cpu->fpr[5] = cpu->ps1[5] = r; }   /* fmadds f5, f5, f4, f3 */
label_80232550:;
    ppc_fp_available_inline(cpu, 0x80232550);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[5]);   /* stfs f5,196(r26) */
label_80232554:;
    ppc_fp_available_inline(cpu, 0x80232554);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80232558:;
    ppc_fp_available_inline(cpu, 0x80232558);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)448);   /* lfs f3,448(r25) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023255C:;
    ppc_fp_available_inline(cpu, 0x8023255C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[3], cpu->fpr[0], true, false, false, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fmadds f3, f4, f3, f0 */
label_80232560:;
    ppc_fp_available_inline(cpu, 0x80232560);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)200, (f32)cpu->fpr[3]);   /* stfs f3,200(r26) */
label_80232564:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-31452);   /* lwz r0,-31452(r13) */
label_80232568:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8023256C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802326B4;   /* 12, 2, 0x802326B4 */
label_80232570:;
    ppc_fp_available_inline(cpu, 0x80232570);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)452);   /* lfs f0,452(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232574:;
    ppc_fp_available_inline(cpu, 0x80232574);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 7u, 0u);   /* fmuls f0, f7, f0 */
label_80232578:;
    ppc_fp_available_inline(cpu, 0x80232578);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[0]);   /* stfs f0,188(r26) */
label_8023257C:;
    ppc_fp_available_inline(cpu, 0x8023257C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)456);   /* lfs f0,456(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232580:;
    ppc_fp_available_inline(cpu, 0x80232580);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 6u, 0u);   /* fmuls f0, f6, f0 */
label_80232584:;
    ppc_fp_available_inline(cpu, 0x80232584);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[0]);   /* stfs f0,192(r26) */
label_80232588:;
    ppc_fp_available_inline(cpu, 0x80232588);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)460);   /* lfs f0,460(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023258C:;
    ppc_fp_available_inline(cpu, 0x8023258C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 5u, 0u);   /* fmuls f0, f5, f0 */
label_80232590:;
    ppc_fp_available_inline(cpu, 0x80232590);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[0]);   /* stfs f0,196(r26) */
label_80232594:;
    ppc_fp_available_inline(cpu, 0x80232594);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)464);   /* lfs f0,464(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232598:;
    ppc_fp_available_inline(cpu, 0x80232598);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 3u, 0u);   /* fmuls f0, f3, f0 */
label_8023259C:;
    ppc_fp_available_inline(cpu, 0x8023259C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)200, (f32)cpu->fpr[0]);   /* stfs f0,200(r26) */
label_802325A0:;
    goto label_802326B4;   /* b 0x802326B4 */
label_802325A4:;
    ppc_fp_available_inline(cpu, 0x802325A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_802325A8:;
    ppc_fp_available_inline(cpu, 0x802325A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)436);   /* lfs f4,436(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802325AC:;
    ppc_fp_available_inline(cpu, 0x802325AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)188);   /* lfs f0,188(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802325B0:;
    ppc_fp_available_inline(cpu, 0x802325B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)192);   /* lfs f3,192(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802325B4:;
    ppc_fp_available_inline(cpu, 0x802325B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[4], cpu->fpr[0], true, false, false, &r)) cpu->fpr[6] = cpu->ps1[6] = r; }   /* fmadds f6, f5, f4, f0 */
label_802325B8:;
    ppc_fp_available_inline(cpu, 0x802325B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)196);   /* lfs f0,196(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802325BC:;
    ppc_fp_available_inline(cpu, 0x802325BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[6]);   /* stfs f6,188(r26) */
label_802325C0:;
    ppc_fp_available_inline(cpu, 0x802325C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f5,-31456(r13) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_802325C4:;
    ppc_fp_available_inline(cpu, 0x802325C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)440);   /* lfs f4,440(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802325C8:;
    ppc_fp_available_inline(cpu, 0x802325C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[4], cpu->fpr[3], true, false, false, &r)) cpu->fpr[5] = cpu->ps1[5] = r; }   /* fmadds f5, f5, f4, f3 */
label_802325CC:;
    ppc_fp_available_inline(cpu, 0x802325CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[5]);   /* stfs f5,192(r26) */
label_802325D0:;
    ppc_fp_available_inline(cpu, 0x802325D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f4,-31456(r13) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802325D4:;
    ppc_fp_available_inline(cpu, 0x802325D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)444);   /* lfs f3,444(r25) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802325D8:;
    ppc_fp_available_inline(cpu, 0x802325D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[3], cpu->fpr[0], true, false, false, &r)) cpu->fpr[3] = cpu->ps1[3] = r; }   /* fmadds f3, f4, f3, f0 */
label_802325DC:;
    ppc_fp_available_inline(cpu, 0x802325DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[3]);   /* stfs f3,196(r26) */
label_802325E0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-31452);   /* lwz r0,-31452(r13) */
label_802325E4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_802325E8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80232610;   /* 12, 2, 0x80232610 */
label_802325EC:;
    ppc_fp_available_inline(cpu, 0x802325EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)452);   /* lfs f0,452(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802325F0:;
    ppc_fp_available_inline(cpu, 0x802325F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 6u, 0u);   /* fmuls f0, f6, f0 */
label_802325F4:;
    ppc_fp_available_inline(cpu, 0x802325F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[0]);   /* stfs f0,188(r26) */
label_802325F8:;
    ppc_fp_available_inline(cpu, 0x802325F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)456);   /* lfs f0,456(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802325FC:;
    ppc_fp_available_inline(cpu, 0x802325FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 5u, 0u);   /* fmuls f0, f5, f0 */
label_80232600:;
    ppc_fp_available_inline(cpu, 0x80232600);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[0]);   /* stfs f0,192(r26) */
label_80232604:;
    ppc_fp_available_inline(cpu, 0x80232604);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)460);   /* lfs f0,460(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232608:;
    ppc_fp_available_inline(cpu, 0x80232608);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 3u, 0u);   /* fmuls f0, f3, f0 */
label_8023260C:;
    ppc_fp_available_inline(cpu, 0x8023260C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[0]);   /* stfs f0,196(r26) */
label_80232610:;
    ppc_fp_available_inline(cpu, 0x80232610);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80232614:;
    ppc_fp_available_inline(cpu, 0x80232614);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)252);   /* lfs f2,252(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80232618:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_8023261C:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80232620:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80232624:;
    cpu->gpr[3] = 6u;   /* li r3,6 */
label_80232628:;
    tls_native_guest_call(cpu, 0x8023329Cu);   /* in-block call 0x8023329C */
label_8023262C:;
    ppc_fp_available_inline(cpu, 0x8023262C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)200, (f32)cpu->fpr[1]);   /* stfs f1,200(r26) */
label_80232630:;
    goto label_802326B4;   /* b 0x802326B4 */
label_80232634:;
    ppc_fp_available_inline(cpu, 0x80232634);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80232638:;
    ppc_fp_available_inline(cpu, 0x80232638);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)252);   /* lfs f2,252(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8023263C:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80232640:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80232644:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80232648:;
    cpu->gpr[3] = 6u;   /* li r3,6 */
label_8023264C:;
    tls_native_guest_call(cpu, 0x8023329Cu);   /* in-block call 0x8023329C */
label_80232650:;
    ppc_fp_available_inline(cpu, 0x80232650);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)200, (f32)cpu->fpr[1]);   /* stfs f1,200(r26) */
label_80232654:;
    ppc_fp_available_inline(cpu, 0x80232654);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80232658:;
    ppc_fp_available_inline(cpu, 0x80232658);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)240);   /* lfs f2,240(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8023265C:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80232660:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80232664:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80232668:;
    cpu->gpr[3] = 3u;   /* li r3,3 */
label_8023266C:;
    tls_native_guest_call(cpu, 0x8023329Cu);   /* in-block call 0x8023329C */
label_80232670:;
    ppc_fp_available_inline(cpu, 0x80232670);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[1]);   /* stfs f1,188(r26) */
label_80232674:;
    ppc_fp_available_inline(cpu, 0x80232674);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80232678:;
    ppc_fp_available_inline(cpu, 0x80232678);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)244);   /* lfs f2,244(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8023267C:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80232680:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80232684:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_80232688:;
    cpu->gpr[3] = 4u;   /* li r3,4 */
label_8023268C:;
    tls_native_guest_call(cpu, 0x8023329Cu);   /* in-block call 0x8023329C */
label_80232690:;
    ppc_fp_available_inline(cpu, 0x80232690);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[1]);   /* stfs f1,192(r26) */
label_80232694:;
    ppc_fp_available_inline(cpu, 0x80232694);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80232698:;
    ppc_fp_available_inline(cpu, 0x80232698);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)248);   /* lfs f2,248(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8023269C:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_802326A0:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_802326A4:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_802326A8:;
    cpu->gpr[3] = 5u;   /* li r3,5 */
label_802326AC:;
    tls_native_guest_call(cpu, 0x8023329Cu);   /* in-block call 0x8023329C */
label_802326B0:;
    ppc_fp_available_inline(cpu, 0x802326B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[1]);   /* stfs f1,196(r26) */
label_802326B4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)144);   /* lwz r0,144(r25) */
label_802326B8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_802326BC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802326DC;   /* 12, 2, 0x802326DC */
label_802326C0:;
    ppc_fp_available_inline(cpu, 0x802326C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)348);   /* lfs f3,348(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802326C4:;
    ppc_fp_available_inline(cpu, 0x802326C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)188);   /* lfs f4,188(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_802326C8:;
    ppc_fp_available_inline(cpu, 0x802326C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)352);   /* lfs f0,352(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802326CC:;
    ppc_fp_available_inline(cpu, 0x802326CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 3u, 4u);   /* fmuls f3, f3, f4 */
label_802326D0:;
    ppc_fp_available_inline(cpu, 0x802326D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 4u);   /* fmuls f0, f0, f4 */
label_802326D4:;
    ppc_fp_available_inline(cpu, 0x802326D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[3]);   /* stfs f3,192(r26) */
label_802326D8:;
    ppc_fp_available_inline(cpu, 0x802326D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[0]);   /* stfs f0,196(r26) */
label_802326DC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)76);   /* lwz r0,76(r25) */
label_802326E0:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm. r0,r0,0,30,30 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_802326E4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80232788;   /* 4, 2, 0x80232788 */
label_802326E8:;
    ppc_fp_available_inline(cpu, 0x802326E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)188);   /* lfs f3,188(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802326EC:;
    ppc_fp_available_inline(cpu, 0x802326EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802326F0:;
    ppc_fp_available_inline(cpu, 0x802326F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_802326F4:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80232700;   /* 4, 0, 0x80232700 */
label_802326F8:;
    ppc_fp_available_inline(cpu, 0x802326F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[0]);   /* stfs f0,188(r26) */
label_802326FC:;
    goto label_80232710;   /* b 0x80232710 */
label_80232700:;
    ppc_fp_available_inline(cpu, 0x80232700);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21708);   /* lfs f0,-21708(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232704:;
    ppc_fp_available_inline(cpu, 0x80232704);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_80232708:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80232710;   /* 4, 1, 0x80232710 */
label_8023270C:;
    ppc_fp_available_inline(cpu, 0x8023270C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)188, (f32)cpu->fpr[0]);   /* stfs f0,188(r26) */
label_80232710:;
    ppc_fp_available_inline(cpu, 0x80232710);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)192);   /* lfs f3,192(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232714:;
    ppc_fp_available_inline(cpu, 0x80232714);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232718:;
    ppc_fp_available_inline(cpu, 0x80232718);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_8023271C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80232728;   /* 4, 0, 0x80232728 */
label_80232720:;
    ppc_fp_available_inline(cpu, 0x80232720);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[0]);   /* stfs f0,192(r26) */
label_80232724:;
    goto label_80232738;   /* b 0x80232738 */
label_80232728:;
    ppc_fp_available_inline(cpu, 0x80232728);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21708);   /* lfs f0,-21708(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023272C:;
    ppc_fp_available_inline(cpu, 0x8023272C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_80232730:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80232738;   /* 4, 1, 0x80232738 */
label_80232734:;
    ppc_fp_available_inline(cpu, 0x80232734);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)192, (f32)cpu->fpr[0]);   /* stfs f0,192(r26) */
label_80232738:;
    ppc_fp_available_inline(cpu, 0x80232738);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)196);   /* lfs f3,196(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023273C:;
    ppc_fp_available_inline(cpu, 0x8023273C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232740:;
    ppc_fp_available_inline(cpu, 0x80232740);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_80232744:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80232750;   /* 4, 0, 0x80232750 */
label_80232748:;
    ppc_fp_available_inline(cpu, 0x80232748);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[0]);   /* stfs f0,196(r26) */
label_8023274C:;
    goto label_80232760;   /* b 0x80232760 */
label_80232750:;
    ppc_fp_available_inline(cpu, 0x80232750);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21708);   /* lfs f0,-21708(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232754:;
    ppc_fp_available_inline(cpu, 0x80232754);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_80232758:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80232760;   /* 4, 1, 0x80232760 */
label_8023275C:;
    ppc_fp_available_inline(cpu, 0x8023275C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)196, (f32)cpu->fpr[0]);   /* stfs f0,196(r26) */
label_80232760:;
    ppc_fp_available_inline(cpu, 0x80232760);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)200);   /* lfs f3,200(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232764:;
    ppc_fp_available_inline(cpu, 0x80232764);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232768:;
    ppc_fp_available_inline(cpu, 0x80232768);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_8023276C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80232778;   /* 4, 0, 0x80232778 */
label_80232770:;
    ppc_fp_available_inline(cpu, 0x80232770);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)200, (f32)cpu->fpr[0]);   /* stfs f0,200(r26) */
label_80232774:;
    goto label_80232788;   /* b 0x80232788 */
label_80232778:;
    ppc_fp_available_inline(cpu, 0x80232778);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21708);   /* lfs f0,-21708(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023277C:;
    ppc_fp_available_inline(cpu, 0x8023277C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_80232780:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80232788;   /* 4, 1, 0x80232788 */
label_80232784:;
    ppc_fp_available_inline(cpu, 0x80232784);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)200, (f32)cpu->fpr[0]);   /* stfs f0,200(r26) */
label_80232788:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r3,24(r29) */
label_8023278C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[30], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r30, 2, 0, 29 */
label_80232790:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lwzx r0, r3, r0 */
label_80232794:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000100u;   /* rlwinm r0,r0,0,23,23 */
label_80232798:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(256u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0100 */
label_8023279C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_802327E0;   /* 4, 2, 0x802327E0 */
label_802327A0:;
    ppc_fp_available_inline(cpu, 0x802327A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_802327A4:;
    ppc_fp_available_inline(cpu, 0x802327A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f2,-21712(r2) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_802327A8:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_802327AC:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_802327B0:;
    cpu->gpr[3] = 10u;   /* li r3,10 */
label_802327B4:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_802327B8:;
    tls_native_guest_call(cpu, 0x8023329Cu);   /* in-block call 0x8023329C */
label_802327BC:;
    ppc_fp_available_inline(cpu, 0x802327BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)220, (f32)cpu->fpr[1]);   /* stfs f1,220(r26) */
label_802327C0:;
    ppc_fp_available_inline(cpu, 0x802327C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_802327C4:;
    ppc_fp_available_inline(cpu, 0x802327C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f2,-21712(r2) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_802327C8:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_802327CC:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_802327D0:;
    cpu->gpr[3] = 11u;   /* li r3,11 */
label_802327D4:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_802327D8:;
    tls_native_guest_call(cpu, 0x8023329Cu);   /* in-block call 0x8023329C */
label_802327DC:;
    ppc_fp_available_inline(cpu, 0x802327DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)224, (f32)cpu->fpr[1]);   /* stfs f1,224(r26) */
label_802327E0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)76);   /* lwz r0,76(r25) */
label_802327E4:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00020000u;   /* rlwinm. r0,r0,0,14,14 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_802327E8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8023280C;   /* 12, 2, 0x8023280C */
label_802327EC:;
    ppc_fp_available_inline(cpu, 0x802327EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)176);   /* lfs f3,176(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802327F0:;
    ppc_fp_available_inline(cpu, 0x802327F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)164);   /* lfs f0,164(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802327F4:;
    ppc_fp_available_inline(cpu, 0x802327F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)128, false, 0u, false, 0x802327F4u);   /* psq_l f1, 128(r26), 0, 0 */
label_802327F8:;
    ppc_fp_available_inline(cpu, 0x802327F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)136);   /* lfs f2,136(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_802327FC:;
    ppc_fp_available_inline(cpu, 0x802327FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)404, false, 0u, false, 0x802327FCu);   /* psq_st f1, 404(r26), 0, 0 */
label_80232800:;
    ppc_fp_available_inline(cpu, 0x80232800);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)412, (f32)cpu->fpr[2]);   /* stfs f2,412(r26) */
label_80232804:;
    ppc_fp_available_inline(cpu, 0x80232804);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)416, (f32)cpu->fpr[0]);   /* stfs f0,416(r26) */
label_80232808:;
    ppc_fp_available_inline(cpu, 0x80232808);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)420, (f32)cpu->fpr[3]);   /* stfs f3,420(r26) */
label_8023280C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)76);   /* lwz r0,76(r25) */
label_80232810:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000800u;   /* rlwinm. r0,r0,0,20,20 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80232814:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802328A8;   /* 12, 2, 0x802328A8 */
label_80232818:;
    ppc_fp_available_inline(cpu, 0x80232818);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)128);   /* lfs f3,128(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8023281C:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80232820:;
    ppc_fp_available_inline(cpu, 0x80232820);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)0);   /* lfs f0,0(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232824:;
    ppc_fp_available_inline(cpu, 0x80232824);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], false);   /* fcmpu cr0, f3, f0 */
label_80232828:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80232850;   /* 4, 2, 0x80232850 */
label_8023282C:;
    ppc_fp_available_inline(cpu, 0x8023282C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)132);   /* lfs f3,132(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232830:;
    ppc_fp_available_inline(cpu, 0x80232830);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lfs f0,4(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232834:;
    ppc_fp_available_inline(cpu, 0x80232834);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], false);   /* fcmpu cr0, f3, f0 */
label_80232838:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80232850;   /* 4, 2, 0x80232850 */
label_8023283C:;
    ppc_fp_available_inline(cpu, 0x8023283C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)136);   /* lfs f3,136(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232840:;
    ppc_fp_available_inline(cpu, 0x80232840);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lfs f0,8(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232844:;
    ppc_fp_available_inline(cpu, 0x80232844);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], false);   /* fcmpu cr0, f3, f0 */
label_80232848:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80232850;   /* 4, 2, 0x80232850 */
label_8023284C:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_80232850:;
    cpu->gpr[0] = cpu->gpr[0] ? (u32)__builtin_clz(cpu->gpr[0]) : 32u;   /* cntlzw r0, r0 */
label_80232854:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm. r0, r0, 27, 5, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80232858:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802328A8;   /* 12, 2, 0x802328A8 */
label_8023285C:;
    ppc_fp_available_inline(cpu, 0x8023285C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)136);   /* lfs f3,136(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232860:;
    cpu->gpr[3] = cpu->gpr[26] + 372u;   /* addi r3,r26,372 */
label_80232864:;
    ppc_fp_available_inline(cpu, 0x80232864);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lfs f0,8(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232868:;
    cpu->gpr[5] = cpu->gpr[1] + 8u;   /* addi r5,r1,8 */
label_8023286C:;
    ppc_fp_available_inline(cpu, 0x8023286C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)132);   /* lfs f5,132(r26) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80232870:;
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
label_80232874:;
    ppc_fp_available_inline(cpu, 0x80232874);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 2u, 3u, 0u);   /* fsubs f2, f3, f0 */
label_80232878:;
    ppc_fp_available_inline(cpu, 0x80232878);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lfs f4,4(r27) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_8023287C:;
    ppc_fp_available_inline(cpu, 0x8023287C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)128);   /* lfs f3,128(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80232880:;
    ppc_fp_available_inline(cpu, 0x80232880);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)0);   /* lfs f0,0(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80232884:;
    ppc_fp_available_inline(cpu, 0x80232884);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 4u, 5u, 4u);   /* fsubs f4, f5, f4 */
label_80232888:;
    ppc_fp_available_inline(cpu, 0x80232888);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[2]);   /* stfs f2,16(r1) */
label_8023288C:;
    ppc_fp_available_inline(cpu, 0x8023288C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 3u, 0u);   /* fsubs f0, f3, f0 */
label_80232890:;
    ppc_fp_available_inline(cpu, 0x80232890);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)12, (f32)cpu->fpr[4]);   /* stfs f4,12(r1) */
label_80232894:;
    ppc_fp_available_inline(cpu, 0x80232894);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)8, (f32)cpu->fpr[0]);   /* stfs f0,8(r1) */
label_80232898:;
    ppc_fp_available_inline(cpu, 0x80232898);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x80232898u);   /* psq_l f1, 0(r5), 0, 0 */
label_8023289C:;
    ppc_fp_available_inline(cpu, 0x8023289C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8023289Cu);   /* psq_st f1, 0(r3), 0, 0 */
label_802328A0:;
    ppc_fp_available_inline(cpu, 0x802328A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)380, (f32)cpu->fpr[2]);   /* stfs f2,380(r26) */
label_802328A4:;
    cpu->lr = 0x802328A8u;   /* continuation of the call at 802328A4 */
    return 0x805F98D0u;
label_802328A8:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_802328AC:;
    cpu->gpr[11] = cpu->gpr[1] + 208u;   /* addi r11,r1,208 */
label_802328B0:;
    ppc_fp_available_inline(cpu, 0x802328B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)248, false, 0u, false, 0x802328B0u);   /* psq_l f31, 248(r1), 0, 0 */
label_802328B4:;
    ppc_fp_available_inline(cpu, 0x802328B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)240);   /* lfd f31,240(r1) */
label_802328B8:;
    ppc_fp_available_inline(cpu, 0x802328B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)232, false, 0u, false, 0x802328B8u);   /* psq_l f30, 232(r1), 0, 0 */
label_802328BC:;
    ppc_fp_available_inline(cpu, 0x802328BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)224);   /* lfd f30,224(r1) */
label_802328C0:;
    ppc_fp_available_inline(cpu, 0x802328C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)216, false, 0u, false, 0x802328C0u);   /* psq_l f29, 216(r1), 0, 0 */
label_802328C4:;
    ppc_fp_available_inline(cpu, 0x802328C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)208);   /* lfd f29,208(r1) */
label_802328C8:;
    cpu->lr = 0x802328CCu;   /* continuation of the call at 802328C8 */
    return 0x80695EE8u;
}

u32 tls_native_fn_802328A8(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[11] = cpu->gpr[1] + 208u;   /* addi r11,r1,208 */
    ppc_fp_available_inline(cpu, 0x802328B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)248, false, 0u, false, 0x802328B0u);   /* psq_l f31, 248(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x802328B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)240);   /* lfd f31,240(r1) */
    ppc_fp_available_inline(cpu, 0x802328B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)232, false, 0u, false, 0x802328B8u);   /* psq_l f30, 232(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x802328BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)224);   /* lfd f30,224(r1) */
    ppc_fp_available_inline(cpu, 0x802328C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)216, false, 0u, false, 0x802328C0u);   /* psq_l f29, 216(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x802328C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)208);   /* lfd f29,208(r1) */
    cpu->lr = 0x802328CCu;
    return 0x80695EE8u;
}

u32 tls_native_fn_802328CC(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)260);   /* lwz r0,260(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 256u;   /* addi r1,r1,256 */
    return cpu->lr;   /* blr */
}
