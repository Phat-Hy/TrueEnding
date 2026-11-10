/* Port of fn_8005AADC (0x8005AADC, game_quest.c) - 4 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8005AADC  tls_native_fn_8005AADC  pc  none  0x80695E94	0x8005AAF8   # piece 0
// PORT-ROW: 0x8005AAF8  tls_native_fn_8005AAF8  pc  none  yield:0x8005AADC,yield:0x8005ABCC,yield:0x8005ACB8   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x8005AC14  tls_native_fn_8005AC14  pc  none  yield:0x8005AADC,yield:0x8005ABCC,yield:0x8005ACB8   # piece 2 (returns cpu->lr)
// PORT-ROW: 0x8005AD64  tls_native_fn_8005AD64  pc  none  ret:84   # piece 3 (returns the caller's lr from r1+84 - 4 columns?)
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

u32 tls_native_fn_8005AADC(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-80; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -80(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[0]);   /* stw r0,84(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 64u;   /* addi r11,r1,64 */
    ppc_fp_available_inline(cpu, 0x8005AAEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->fpr[31]);   /* stfd f31,64(r1) */
    ppc_fp_available_inline(cpu, 0x8005AAF0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x8005AAF0u);   /* psq_st f31, 72(r1), 0, 0 */
    cpu->lr = 0x8005AAF8u;
    return 0x80695E94u;
}

u32 tls_native_fn_8005AAF8(CPUState* cpu) {
    goto label_8005AAF8;   /* the region is a graph: enter at the row's pc */
label_8005AADC:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-80; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -80(r1) */
label_8005AAE0:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8005AAE4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[0]);   /* stw r0,84(r1) */
label_8005AAE8:;
    cpu->gpr[11] = cpu->gpr[1] + 64u;   /* addi r11,r1,64 */
label_8005AAEC:;
    ppc_fp_available_inline(cpu, 0x8005AAEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->fpr[31]);   /* stfd f31,64(r1) */
label_8005AAF0:;
    ppc_fp_available_inline(cpu, 0x8005AAF0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x8005AAF0u);   /* psq_st f31, 72(r1), 0, 0 */
label_8005AAF4:;
    cpu->lr = 0x8005AAF8u;   /* continuation of the call at 8005AAF4 */
    return 0x80695E94u;
label_8005AAF8:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005AAF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lfs f5,0(r5) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_8005AAFC:;
    cpu->gpr[25] = cpu->gpr[3];   /* or r25, r3, r3 */
label_8005AB00:;
    ppc_fp_available_inline(cpu, 0x8005AB00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)12);   /* lfs f4,12(r5) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_8005AB04:;
    cpu->gpr[26] = cpu->gpr[4];   /* or r26, r4, r4 */
label_8005AB08:;
    ppc_fp_available_inline(cpu, 0x8005AB08);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)4);   /* lfs f1,4(r6) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8005AB0C:;
    cpu->gpr[27] = cpu->gpr[5];   /* or r27, r5, r5 */
label_8005AB10:;
    ppc_fp_available_inline(cpu, 0x8005AB10);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 5u, 4u);   /* fadds f0, f5, f4 */
label_8005AB14:;
    cpu->gpr[28] = cpu->gpr[6];   /* or r28, r6, r6 */
label_8005AB18:;
    cpu->gpr[29] = cpu->gpr[7];   /* or r29, r7, r7 */
label_8005AB1C:;
    cpu->gpr[30] = cpu->gpr[8];   /* or r30, r8, r8 */
label_8005AB20:;
    cpu->gpr[31] = 0u;   /* li r31,0 */
label_8005AB24:;
    ppc_fp_available_inline(cpu, 0x8005AB24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_8005AB28:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8005AB34;   /* 4, 1, 0x8005AB34 */
label_8005AB2C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8005AB30:;
    goto label_8005ABB8;   /* b 0x8005ABB8 */
label_8005AB34:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005AB34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)4);   /* lfs f3,4(r5) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8005AB38:;
    ppc_fp_available_inline(cpu, 0x8005AB38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)8);   /* lfs f1,8(r6) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8005AB3C:;
    ppc_fp_available_inline(cpu, 0x8005AB3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 3u, 4u);   /* fadds f0, f3, f4 */
label_8005AB40:;
    ppc_fp_available_inline(cpu, 0x8005AB40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_8005AB44:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8005AB50;   /* 4, 1, 0x8005AB50 */
label_8005AB48:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8005AB4C:;
    goto label_8005ABB8;   /* b 0x8005ABB8 */
label_8005AB50:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005AB50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)8);   /* lfs f2,8(r5) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8005AB54:;
    ppc_fp_available_inline(cpu, 0x8005AB54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)12);   /* lfs f1,12(r6) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8005AB58:;
    ppc_fp_available_inline(cpu, 0x8005AB58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 2u, 4u);   /* fadds f0, f2, f4 */
label_8005AB5C:;
    ppc_fp_available_inline(cpu, 0x8005AB5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_8005AB60:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8005AB6C;   /* 4, 1, 0x8005AB6C */
label_8005AB64:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8005AB68:;
    goto label_8005ABB8;   /* b 0x8005ABB8 */
label_8005AB6C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005AB6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 5u, 4u);   /* fsubs f0, f5, f4 */
label_8005AB70:;
    ppc_fp_available_inline(cpu, 0x8005AB70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)16);   /* lfs f1,16(r6) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8005AB74:;
    ppc_fp_available_inline(cpu, 0x8005AB74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_8005AB78:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8005AB84;   /* 4, 0, 0x8005AB84 */
label_8005AB7C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8005AB80:;
    goto label_8005ABB8;   /* b 0x8005ABB8 */
label_8005AB84:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005AB84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 3u, 4u);   /* fsubs f0, f3, f4 */
label_8005AB88:;
    ppc_fp_available_inline(cpu, 0x8005AB88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)20);   /* lfs f1,20(r6) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8005AB8C:;
    ppc_fp_available_inline(cpu, 0x8005AB8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_8005AB90:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8005AB9C;   /* 4, 0, 0x8005AB9C */
label_8005AB94:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8005AB98:;
    goto label_8005ABB8;   /* b 0x8005ABB8 */
label_8005AB9C:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005AB9C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 2u, 4u);   /* fsubs f0, f2, f4 */
label_8005ABA0:;
    ppc_fp_available_inline(cpu, 0x8005ABA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)24);   /* lfs f1,24(r6) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8005ABA4:;
    ppc_fp_available_inline(cpu, 0x8005ABA4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_8005ABA8:;
    cpu->gpr[0] = cpu->cr;   /* mfcr r0 */
label_8005ABAC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r0, r0, 1, 31, 31 */
label_8005ABB0:;
    cpu->gpr[0] = cpu->gpr[0] ? (u32)__builtin_clz(cpu->gpr[0]) : 32u;   /* cntlzw r0, r0 */
label_8005ABB4:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm r0, r0, 27, 5, 31 */
label_8005ABB8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8005ABBC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8005AD50;   /* 12, 2, 0x8005AD50 */
label_8005ABC0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[24] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)60);   /* lwz r24,60(r6) */
label_8005ABC4:;
    cpu->gpr[23] = 0u;   /* li r23,0 */
label_8005ABC8:;
    goto label_8005AC48;   /* b 0x8005AC48 */
label_8005ABCC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(cpu->gpr[26]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r31, r26 */
label_8005ABD0:;
    cpu->gpr[22] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)0);   /* lwz r22,0(r24) */
label_8005ABD4:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8005ABE0;   /* 12, 0, 0x8005ABE0 */
label_8005ABD8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_8005ABDC:;
    goto label_8005AD54;   /* b 0x8005AD54 */
label_8005ABE0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)0);   /* lwz r21,0(r22) */
label_8005ABE4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[21] + (u32)(s32)4);   /* lwz r0,4(r21) */
label_8005ABE8:;
    cpu->gpr[0] = cpu->gpr[29] & cpu->gpr[0];   /* and. r0, r29, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8005ABEC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8005AC40;   /* 4, 2, 0x8005AC40 */
label_8005ABF0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 0 */
label_8005ABF4:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8005AC04;   /* 12, 0, 0x8005AC04 */
label_8005ABF8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[21] + (u32)(s32)0);   /* lwz r0,0(r21) */
label_8005ABFC:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_8005AC00:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8005AC40;   /* 4, 2, 0x8005AC40 */
label_8005AC04:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
label_8005AC08:;
    cpu->gpr[4] = cpu->gpr[27];   /* or r4, r27, r27 */
label_8005AC0C:;
    cpu->gpr[5] = cpu->gpr[22] + 8u;   /* addi r5,r22,8 */
label_8005AC10:;
    cpu->lr = 0x8005AC14u;   /* continuation of the call at 8005AC10 */
    return 0x80053254u;
label_8005AC40:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[24] = cpu->gpr[24] + 4u;   /* addi r24,r24,4 */
label_8005AC44:;
    cpu->gpr[23] = cpu->gpr[23] + 1u;   /* addi r23,r23,1 */
label_8005AC48:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lwz r0,0(r28) */
label_8005AC4C:;
    { s32 val_a = (s32)(cpu->gpr[23]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r23, r0 */
label_8005AC50:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8005ABCCu;   /* loop yield: hand the head back */
        goto label_8005ABCC;
    }   /* 12, 0, 0x8005ABCC */
label_8005AC54:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005AC54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)12);   /* lfs f3,12(r28) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8005AC58:;
    cpu->gpr[21] = 0u;   /* li r21,0 */
label_8005AC5C:;
    ppc_fp_available_inline(cpu, 0x8005AC5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lfs f0,24(r28) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8005AC60:;
    ppc_fp_available_inline(cpu, 0x8005AC60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)12);   /* lfs f4,12(r27) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_8005AC64:;
    ppc_fp_available_inline(cpu, 0x8005AC64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lfs f5,8(r27) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_8005AC68:;
    ppc_fp_available_inline(cpu, 0x8005AC68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 2u, 3u, 0u);   /* fadds f2, f3, f0 */
label_8005AC6C:;
    ppc_fp_available_inline(cpu, 0x8005AC6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31760);   /* lfs f1,-31760(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8005AC70:;
    ppc_fp_available_inline(cpu, 0x8005AC70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 5u, 4u);   /* fadds f0, f5, f4 */
label_8005AC74:;
    ppc_fp_available_inline(cpu, 0x8005AC74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 31u, 1u, 2u);   /* fmuls f31, f1, f2 */
label_8005AC78:;
    ppc_fp_available_inline(cpu, 0x8005AC78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_8005AC7C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8005AC88;   /* 4, 1, 0x8005AC88 */
label_8005AC80:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8005AC84:;
    goto label_8005ACA0;   /* b 0x8005ACA0 */
label_8005AC88:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005AC88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 5u, 4u);   /* fsubs f0, f5, f4 */
label_8005AC8C:;
    ppc_fp_available_inline(cpu, 0x8005AC8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[31], cpu->fpr[0], true);   /* fcmpo cr0, f31, f0 */
label_8005AC90:;
    cpu->gpr[0] = cpu->cr;   /* mfcr r0 */
label_8005AC94:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r0, r0, 1, 31, 31 */
label_8005AC98:;
    cpu->gpr[0] = cpu->gpr[0] ? (u32)__builtin_clz(cpu->gpr[0]) : 32u;   /* cntlzw r0, r0 */
label_8005AC9C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm r0, r0, 27, 5, 31 */
label_8005ACA0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8005ACA4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8005ACAC;   /* 4, 2, 0x8005ACAC */
label_8005ACA8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[21] = 4u;   /* li r21,4 */
label_8005ACAC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[21], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r21, 2, 0, 29 */
label_8005ACB0:;
    cpu->gpr[24] = cpu->gpr[28] + cpu->gpr[0];   /* add r24, r28, r0 */
label_8005ACB4:;
    goto label_8005AD48;   /* b 0x8005AD48 */
label_8005ACB8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)28);   /* lwz r6,28(r24) */
label_8005ACBC:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_8005ACC0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8005ACF8;   /* 12, 2, 0x8005ACF8 */
label_8005ACC4:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
label_8005ACC8:;
    cpu->gpr[5] = cpu->gpr[27];   /* or r5, r27, r27 */
label_8005ACCC:;
    cpu->gpr[7] = cpu->gpr[29];   /* or r7, r29, r29 */
label_8005ACD0:;
    cpu->gpr[8] = cpu->gpr[30];   /* or r8, r30, r30 */
label_8005ACD4:;
    cpu->gpr[4] = cpu->gpr[26] - cpu->gpr[31];   /* subf r4, r31, r26 */
label_8005ACD8:;
    cpu->lr = 0x8005ACDCu;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8005AADCu;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_8005AADC;   /* INLINED: the callee cannot return, so its code is in this region */
label_8005ACF8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[21]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r21, 3 */
label_8005ACFC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8005AD40;   /* 4, 2, 0x8005AD40 */
label_8005AD00:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005AD00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)12);   /* lfs f2,12(r27) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8005AD04:;
    ppc_fp_available_inline(cpu, 0x8005AD04);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lfs f3,8(r27) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8005AD08:;
    ppc_fp_available_inline(cpu, 0x8005AD08);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lfs f1,24(r28) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8005AD0C:;
    ppc_fp_available_inline(cpu, 0x8005AD0C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 3u, 2u);   /* fadds f0, f3, f2 */
label_8005AD10:;
    ppc_fp_available_inline(cpu, 0x8005AD10);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[31], cpu->fpr[0], true);   /* fcmpo cr0, f31, f0 */
label_8005AD14:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8005AD20;   /* 4, 1, 0x8005AD20 */
label_8005AD18:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8005AD1C:;
    goto label_8005AD38;   /* b 0x8005AD38 */
label_8005AD20:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005AD20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 3u, 2u);   /* fsubs f0, f3, f2 */
label_8005AD24:;
    ppc_fp_available_inline(cpu, 0x8005AD24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_8005AD28:;
    cpu->gpr[0] = cpu->cr;   /* mfcr r0 */
label_8005AD2C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r0, r0, 1, 31, 31 */
label_8005AD30:;
    cpu->gpr[0] = cpu->gpr[0] ? (u32)__builtin_clz(cpu->gpr[0]) : 32u;   /* cntlzw r0, r0 */
label_8005AD34:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm r0, r0, 27, 5, 31 */
label_8005AD38:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8005AD3C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8005AD50;   /* 12, 2, 0x8005AD50 */
label_8005AD40:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[24] = cpu->gpr[24] + 4u;   /* addi r24,r24,4 */
label_8005AD44:;
    cpu->gpr[21] = cpu->gpr[21] + 1u;   /* addi r21,r21,1 */
label_8005AD48:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[21]); s32 val_b = (s32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r21, 8 */
label_8005AD4C:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8005ACB8u;   /* loop yield: hand the head back */
        goto label_8005ACB8;
    }   /* 12, 0, 0x8005ACB8 */
label_8005AD50:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_8005AD54:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 64u;   /* addi r11,r1,64 */
label_8005AD58:;
    ppc_fp_available_inline(cpu, 0x8005AD58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x8005AD58u);   /* psq_l f31, 72(r1), 0, 0 */
label_8005AD5C:;
    ppc_fp_available_inline(cpu, 0x8005AD5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lfd f31,64(r1) */
label_8005AD60:;
    cpu->lr = 0x8005AD64u;   /* continuation of the call at 8005AD60 */
    return 0x80695EE0u;
}

u32 tls_native_fn_8005AC14(CPUState* cpu) {
    goto label_8005AC14;   /* the region is a graph: enter at the row's pc */
label_8005AADC:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-80; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -80(r1) */
label_8005AAE0:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8005AAE4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[0]);   /* stw r0,84(r1) */
label_8005AAE8:;
    cpu->gpr[11] = cpu->gpr[1] + 64u;   /* addi r11,r1,64 */
label_8005AAEC:;
    ppc_fp_available_inline(cpu, 0x8005AAEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->fpr[31]);   /* stfd f31,64(r1) */
label_8005AAF0:;
    ppc_fp_available_inline(cpu, 0x8005AAF0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x8005AAF0u);   /* psq_st f31, 72(r1), 0, 0 */
label_8005AAF4:;
    cpu->lr = 0x8005AAF8u;   /* continuation of the call at 8005AAF4 */
    return 0x80695E94u;
label_8005ABCC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(cpu->gpr[26]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r31, r26 */
label_8005ABD0:;
    cpu->gpr[22] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)0);   /* lwz r22,0(r24) */
label_8005ABD4:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8005ABE0;   /* 12, 0, 0x8005ABE0 */
label_8005ABD8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_8005ABDC:;
    goto label_8005AD54;   /* b 0x8005AD54 */
label_8005ABE0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)0);   /* lwz r21,0(r22) */
label_8005ABE4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[21] + (u32)(s32)4);   /* lwz r0,4(r21) */
label_8005ABE8:;
    cpu->gpr[0] = cpu->gpr[29] & cpu->gpr[0];   /* and. r0, r29, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8005ABEC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8005AC40;   /* 4, 2, 0x8005AC40 */
label_8005ABF0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 0 */
label_8005ABF4:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8005AC04;   /* 12, 0, 0x8005AC04 */
label_8005ABF8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[21] + (u32)(s32)0);   /* lwz r0,0(r21) */
label_8005ABFC:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_8005AC00:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8005AC40;   /* 4, 2, 0x8005AC40 */
label_8005AC04:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
label_8005AC08:;
    cpu->gpr[4] = cpu->gpr[27];   /* or r4, r27, r27 */
label_8005AC0C:;
    cpu->gpr[5] = cpu->gpr[22] + 8u;   /* addi r5,r22,8 */
label_8005AC10:;
    cpu->lr = 0x8005AC14u;   /* continuation of the call at 8005AC10 */
    return 0x80053254u;
label_8005AC14:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8005AC18:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8005AC40;   /* 12, 2, 0x8005AC40 */
label_8005AC1C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] + 1u;   /* addi r31,r31,1 */
label_8005AC20:;
    mem_write32(cpu, cpu->gpr[25] + (u32)(s32)52, cpu->gpr[21]);   /* stw r21,52(r25) */
label_8005AC24:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(cpu->gpr[26]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r31, r26 */
label_8005AC28:;
    cpu->gpr[0] = cpu->gpr[22] + 8u;   /* addi r0,r22,8 */
label_8005AC2C:;
    mem_write32(cpu, cpu->gpr[25] + (u32)(s32)64, cpu->gpr[0]);   /* stw r0,64(r25) */
label_8005AC30:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8005AC3C;   /* 12, 0, 0x8005AC3C */
label_8005AC34:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_8005AC38:;
    goto label_8005AD54;   /* b 0x8005AD54 */
label_8005AC3C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[25] = cpu->gpr[25] + 80u;   /* addi r25,r25,80 */
label_8005AC40:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[24] = cpu->gpr[24] + 4u;   /* addi r24,r24,4 */
label_8005AC44:;
    cpu->gpr[23] = cpu->gpr[23] + 1u;   /* addi r23,r23,1 */
label_8005AC48:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lwz r0,0(r28) */
label_8005AC4C:;
    { s32 val_a = (s32)(cpu->gpr[23]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r23, r0 */
label_8005AC50:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8005ABCCu;   /* loop yield: hand the head back */
        goto label_8005ABCC;
    }   /* 12, 0, 0x8005ABCC */
label_8005AC54:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005AC54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)12);   /* lfs f3,12(r28) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8005AC58:;
    cpu->gpr[21] = 0u;   /* li r21,0 */
label_8005AC5C:;
    ppc_fp_available_inline(cpu, 0x8005AC5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lfs f0,24(r28) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8005AC60:;
    ppc_fp_available_inline(cpu, 0x8005AC60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)12);   /* lfs f4,12(r27) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_8005AC64:;
    ppc_fp_available_inline(cpu, 0x8005AC64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lfs f5,8(r27) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_8005AC68:;
    ppc_fp_available_inline(cpu, 0x8005AC68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 2u, 3u, 0u);   /* fadds f2, f3, f0 */
label_8005AC6C:;
    ppc_fp_available_inline(cpu, 0x8005AC6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31760);   /* lfs f1,-31760(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8005AC70:;
    ppc_fp_available_inline(cpu, 0x8005AC70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 5u, 4u);   /* fadds f0, f5, f4 */
label_8005AC74:;
    ppc_fp_available_inline(cpu, 0x8005AC74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 31u, 1u, 2u);   /* fmuls f31, f1, f2 */
label_8005AC78:;
    ppc_fp_available_inline(cpu, 0x8005AC78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_8005AC7C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8005AC88;   /* 4, 1, 0x8005AC88 */
label_8005AC80:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8005AC84:;
    goto label_8005ACA0;   /* b 0x8005ACA0 */
label_8005AC88:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005AC88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 5u, 4u);   /* fsubs f0, f5, f4 */
label_8005AC8C:;
    ppc_fp_available_inline(cpu, 0x8005AC8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[31], cpu->fpr[0], true);   /* fcmpo cr0, f31, f0 */
label_8005AC90:;
    cpu->gpr[0] = cpu->cr;   /* mfcr r0 */
label_8005AC94:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r0, r0, 1, 31, 31 */
label_8005AC98:;
    cpu->gpr[0] = cpu->gpr[0] ? (u32)__builtin_clz(cpu->gpr[0]) : 32u;   /* cntlzw r0, r0 */
label_8005AC9C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm r0, r0, 27, 5, 31 */
label_8005ACA0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8005ACA4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8005ACAC;   /* 4, 2, 0x8005ACAC */
label_8005ACA8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[21] = 4u;   /* li r21,4 */
label_8005ACAC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[21], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r21, 2, 0, 29 */
label_8005ACB0:;
    cpu->gpr[24] = cpu->gpr[28] + cpu->gpr[0];   /* add r24, r28, r0 */
label_8005ACB4:;
    goto label_8005AD48;   /* b 0x8005AD48 */
label_8005ACB8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)28);   /* lwz r6,28(r24) */
label_8005ACBC:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_8005ACC0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8005ACF8;   /* 12, 2, 0x8005ACF8 */
label_8005ACC4:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
label_8005ACC8:;
    cpu->gpr[5] = cpu->gpr[27];   /* or r5, r27, r27 */
label_8005ACCC:;
    cpu->gpr[7] = cpu->gpr[29];   /* or r7, r29, r29 */
label_8005ACD0:;
    cpu->gpr[8] = cpu->gpr[30];   /* or r8, r30, r30 */
label_8005ACD4:;
    cpu->gpr[4] = cpu->gpr[26] - cpu->gpr[31];   /* subf r4, r31, r26 */
label_8005ACD8:;
    cpu->lr = 0x8005ACDCu;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8005AADCu;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_8005AADC;   /* INLINED: the callee cannot return, so its code is in this region */
label_8005ACF8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[21]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r21, 3 */
label_8005ACFC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8005AD40;   /* 4, 2, 0x8005AD40 */
label_8005AD00:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005AD00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)12);   /* lfs f2,12(r27) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8005AD04:;
    ppc_fp_available_inline(cpu, 0x8005AD04);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lfs f3,8(r27) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8005AD08:;
    ppc_fp_available_inline(cpu, 0x8005AD08);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lfs f1,24(r28) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8005AD0C:;
    ppc_fp_available_inline(cpu, 0x8005AD0C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 3u, 2u);   /* fadds f0, f3, f2 */
label_8005AD10:;
    ppc_fp_available_inline(cpu, 0x8005AD10);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[31], cpu->fpr[0], true);   /* fcmpo cr0, f31, f0 */
label_8005AD14:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8005AD20;   /* 4, 1, 0x8005AD20 */
label_8005AD18:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8005AD1C:;
    goto label_8005AD38;   /* b 0x8005AD38 */
label_8005AD20:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005AD20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 3u, 2u);   /* fsubs f0, f3, f2 */
label_8005AD24:;
    ppc_fp_available_inline(cpu, 0x8005AD24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_8005AD28:;
    cpu->gpr[0] = cpu->cr;   /* mfcr r0 */
label_8005AD2C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r0, r0, 1, 31, 31 */
label_8005AD30:;
    cpu->gpr[0] = cpu->gpr[0] ? (u32)__builtin_clz(cpu->gpr[0]) : 32u;   /* cntlzw r0, r0 */
label_8005AD34:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm r0, r0, 27, 5, 31 */
label_8005AD38:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8005AD3C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8005AD50;   /* 12, 2, 0x8005AD50 */
label_8005AD40:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[24] = cpu->gpr[24] + 4u;   /* addi r24,r24,4 */
label_8005AD44:;
    cpu->gpr[21] = cpu->gpr[21] + 1u;   /* addi r21,r21,1 */
label_8005AD48:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[21]); s32 val_b = (s32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r21, 8 */
label_8005AD4C:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8005ACB8u;   /* loop yield: hand the head back */
        goto label_8005ACB8;
    }   /* 12, 0, 0x8005ACB8 */
label_8005AD50:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_8005AD54:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 64u;   /* addi r11,r1,64 */
label_8005AD58:;
    ppc_fp_available_inline(cpu, 0x8005AD58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x8005AD58u);   /* psq_l f31, 72(r1), 0, 0 */
label_8005AD5C:;
    ppc_fp_available_inline(cpu, 0x8005AD5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lfd f31,64(r1) */
label_8005AD60:;
    cpu->lr = 0x8005AD64u;   /* continuation of the call at 8005AD60 */
    return 0x80695EE0u;
}

u32 tls_native_fn_8005AD64(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lwz r0,84(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 80u;   /* addi r1,r1,80 */
    return cpu->lr;   /* blr */
}
