/* Port of fn_8005AD7C (0x8005AD7C, game_quest.c) - 4 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8005AD7C  tls_native_fn_8005AD7C  pc  none  0x80695E94	0x8005AD98   # piece 0
// PORT-ROW: 0x8005AD98  tls_native_fn_8005AD98  pc  none  yield:0x8005AD7C,yield:0x8005AEA4,yield:0x8005AF98   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x8005AEEC  tls_native_fn_8005AEEC  pc  none  yield:0x8005AD7C,yield:0x8005AEA4,yield:0x8005AF98   # piece 2 (returns cpu->lr)
// PORT-ROW: 0x8005B04C  tls_native_fn_8005B04C  pc  none  ret:84   # piece 3 (returns the caller's lr from r1+84 - 4 columns?)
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

u32 tls_native_fn_8005AD7C(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-80; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -80(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[0]);   /* stw r0,84(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 64u;   /* addi r11,r1,64 */
    ppc_fp_available_inline(cpu, 0x8005AD8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->fpr[31]);   /* stfd f31,64(r1) */
    ppc_fp_available_inline(cpu, 0x8005AD90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x8005AD90u);   /* psq_st f31, 72(r1), 0, 0 */
    cpu->lr = 0x8005AD98u;
    return 0x80695E94u;
}

u32 tls_native_fn_8005AD98(CPUState* cpu) {
    goto label_8005AD98;   /* the region is a graph: enter at the row's pc */
label_8005AD7C:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-80; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -80(r1) */
label_8005AD80:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8005AD84:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[0]);   /* stw r0,84(r1) */
label_8005AD88:;
    cpu->gpr[11] = cpu->gpr[1] + 64u;   /* addi r11,r1,64 */
label_8005AD8C:;
    ppc_fp_available_inline(cpu, 0x8005AD8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->fpr[31]);   /* stfd f31,64(r1) */
label_8005AD90:;
    ppc_fp_available_inline(cpu, 0x8005AD90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x8005AD90u);   /* psq_st f31, 72(r1), 0, 0 */
label_8005AD94:;
    cpu->lr = 0x8005AD98u;   /* continuation of the call at 8005AD94 */
    return 0x80695E94u;
label_8005AD98:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005AD98);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)4);   /* lfs f1,4(r6) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8005AD9C:;
    cpu->gpr[25] = cpu->gpr[3];   /* or r25, r3, r3 */
label_8005ADA0:;
    ppc_fp_available_inline(cpu, 0x8005ADA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lfs f0,0(r5) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8005ADA4:;
    cpu->gpr[26] = cpu->gpr[4];   /* or r26, r4, r4 */
label_8005ADA8:;
    cpu->gpr[27] = cpu->gpr[5];   /* or r27, r5, r5 */
label_8005ADAC:;
    cpu->gpr[28] = cpu->gpr[6];   /* or r28, r6, r6 */
label_8005ADB0:;
    ppc_fp_available_inline(cpu, 0x8005ADB0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_8005ADB4:;
    cpu->gpr[29] = cpu->gpr[7];   /* or r29, r7, r7 */
label_8005ADB8:;
    cpu->gpr[30] = cpu->gpr[8];   /* or r30, r8, r8 */
label_8005ADBC:;
    cpu->gpr[31] = 0u;   /* li r31,0 */
label_8005ADC0:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8005ADD8;   /* 4, 1, 0x8005ADD8 */
label_8005ADC4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005ADC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)12);   /* lfs f0,12(r5) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8005ADC8:;
    ppc_fp_available_inline(cpu, 0x8005ADC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_8005ADCC:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8005ADD8;   /* 4, 1, 0x8005ADD8 */
label_8005ADD0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8005ADD4:;
    goto label_8005AE90;   /* b 0x8005AE90 */
label_8005ADD8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005ADD8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)8);   /* lfs f1,8(r6) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8005ADDC:;
    ppc_fp_available_inline(cpu, 0x8005ADDC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)4);   /* lfs f0,4(r5) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8005ADE0:;
    ppc_fp_available_inline(cpu, 0x8005ADE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_8005ADE4:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8005ADFC;   /* 4, 1, 0x8005ADFC */
label_8005ADE8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005ADE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)16);   /* lfs f0,16(r5) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8005ADEC:;
    ppc_fp_available_inline(cpu, 0x8005ADEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_8005ADF0:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8005ADFC;   /* 4, 1, 0x8005ADFC */
label_8005ADF4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8005ADF8:;
    goto label_8005AE90;   /* b 0x8005AE90 */
label_8005ADFC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005ADFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)12);   /* lfs f1,12(r6) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8005AE00:;
    ppc_fp_available_inline(cpu, 0x8005AE00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)8);   /* lfs f0,8(r5) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8005AE04:;
    ppc_fp_available_inline(cpu, 0x8005AE04);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_8005AE08:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8005AE20;   /* 4, 1, 0x8005AE20 */
label_8005AE0C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005AE0C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)20);   /* lfs f0,20(r5) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8005AE10:;
    ppc_fp_available_inline(cpu, 0x8005AE10);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_8005AE14:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8005AE20;   /* 4, 1, 0x8005AE20 */
label_8005AE18:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8005AE1C:;
    goto label_8005AE90;   /* b 0x8005AE90 */
label_8005AE20:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005AE20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)16);   /* lfs f1,16(r6) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8005AE24:;
    ppc_fp_available_inline(cpu, 0x8005AE24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lfs f0,0(r5) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8005AE28:;
    ppc_fp_available_inline(cpu, 0x8005AE28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_8005AE2C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8005AE44;   /* 4, 0, 0x8005AE44 */
label_8005AE30:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005AE30);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)12);   /* lfs f0,12(r5) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8005AE34:;
    ppc_fp_available_inline(cpu, 0x8005AE34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_8005AE38:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8005AE44;   /* 4, 0, 0x8005AE44 */
label_8005AE3C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8005AE40:;
    goto label_8005AE90;   /* b 0x8005AE90 */
label_8005AE44:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005AE44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)20);   /* lfs f1,20(r6) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8005AE48:;
    ppc_fp_available_inline(cpu, 0x8005AE48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)4);   /* lfs f0,4(r5) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8005AE4C:;
    ppc_fp_available_inline(cpu, 0x8005AE4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_8005AE50:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8005AE68;   /* 4, 0, 0x8005AE68 */
label_8005AE54:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005AE54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)16);   /* lfs f0,16(r5) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8005AE58:;
    ppc_fp_available_inline(cpu, 0x8005AE58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_8005AE5C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8005AE68;   /* 4, 0, 0x8005AE68 */
label_8005AE60:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8005AE64:;
    goto label_8005AE90;   /* b 0x8005AE90 */
label_8005AE68:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005AE68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)24);   /* lfs f1,24(r6) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8005AE6C:;
    ppc_fp_available_inline(cpu, 0x8005AE6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)8);   /* lfs f0,8(r5) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8005AE70:;
    ppc_fp_available_inline(cpu, 0x8005AE70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_8005AE74:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8005AE8C;   /* 4, 0, 0x8005AE8C */
label_8005AE78:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005AE78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)20);   /* lfs f0,20(r5) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8005AE7C:;
    ppc_fp_available_inline(cpu, 0x8005AE7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_8005AE80:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8005AE8C;   /* 4, 0, 0x8005AE8C */
label_8005AE84:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8005AE88:;
    goto label_8005AE90;   /* b 0x8005AE90 */
label_8005AE8C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8005AE90:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8005AE94:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8005B038;   /* 12, 2, 0x8005B038 */
label_8005AE98:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[24] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)60);   /* lwz r24,60(r6) */
label_8005AE9C:;
    cpu->gpr[23] = 0u;   /* li r23,0 */
label_8005AEA0:;
    goto label_8005AF20;   /* b 0x8005AF20 */
label_8005AEA4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(cpu->gpr[26]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r31, r26 */
label_8005AEA8:;
    cpu->gpr[22] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)0);   /* lwz r22,0(r24) */
label_8005AEAC:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8005AEB8;   /* 12, 0, 0x8005AEB8 */
label_8005AEB0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_8005AEB4:;
    goto label_8005B03C;   /* b 0x8005B03C */
label_8005AEB8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)0);   /* lwz r21,0(r22) */
label_8005AEBC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[21] + (u32)(s32)4);   /* lwz r0,4(r21) */
label_8005AEC0:;
    cpu->gpr[0] = cpu->gpr[29] & cpu->gpr[0];   /* and. r0, r29, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8005AEC4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8005AF18;   /* 4, 2, 0x8005AF18 */
label_8005AEC8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 0 */
label_8005AECC:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8005AEDC;   /* 12, 0, 0x8005AEDC */
label_8005AED0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[21] + (u32)(s32)0);   /* lwz r0,0(r21) */
label_8005AED4:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_8005AED8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8005AF18;   /* 4, 2, 0x8005AF18 */
label_8005AEDC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
label_8005AEE0:;
    cpu->gpr[4] = cpu->gpr[27];   /* or r4, r27, r27 */
label_8005AEE4:;
    cpu->gpr[5] = cpu->gpr[22] + 8u;   /* addi r5,r22,8 */
label_8005AEE8:;
    cpu->lr = 0x8005AEECu;   /* continuation of the call at 8005AEE8 */
    return 0x80054038u;
label_8005AF18:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[24] = cpu->gpr[24] + 4u;   /* addi r24,r24,4 */
label_8005AF1C:;
    cpu->gpr[23] = cpu->gpr[23] + 1u;   /* addi r23,r23,1 */
label_8005AF20:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lwz r0,0(r28) */
label_8005AF24:;
    { s32 val_a = (s32)(cpu->gpr[23]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r23, r0 */
label_8005AF28:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8005AEA4u;   /* loop yield: hand the head back */
        goto label_8005AEA4;
    }   /* 12, 0, 0x8005AEA4 */
label_8005AF2C:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005AF2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)12);   /* lfs f2,12(r28) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8005AF30:;
    cpu->gpr[21] = 0u;   /* li r21,0 */
label_8005AF34:;
    ppc_fp_available_inline(cpu, 0x8005AF34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lfs f0,24(r28) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8005AF38:;
    ppc_fp_available_inline(cpu, 0x8005AF38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lfs f3,8(r27) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8005AF3C:;
    ppc_fp_available_inline(cpu, 0x8005AF3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 1u, 2u, 0u);   /* fadds f1, f2, f0 */
label_8005AF40:;
    ppc_fp_available_inline(cpu, 0x8005AF40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31760);   /* lfs f0,-31760(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8005AF44:;
    ppc_fp_available_inline(cpu, 0x8005AF44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[2], cpu->fpr[3], true);   /* fcmpo cr0, f2, f3 */
label_8005AF48:;
    ppc_fp_available_inline(cpu, 0x8005AF48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)20);   /* lfs f4,20(r27) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_8005AF4C:;
    ppc_fp_available_inline(cpu, 0x8005AF4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 31u, 0u, 1u);   /* fmuls f31, f0, f1 */
label_8005AF50:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8005AF64;   /* 4, 1, 0x8005AF64 */
label_8005AF54:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005AF54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[2], cpu->fpr[4], true);   /* fcmpo cr0, f2, f4 */
label_8005AF58:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8005AF64;   /* 4, 1, 0x8005AF64 */
label_8005AF5C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8005AF60:;
    goto label_8005AF80;   /* b 0x8005AF80 */
label_8005AF64:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005AF64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[31], cpu->fpr[3], true);   /* fcmpo cr0, f31, f3 */
label_8005AF68:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8005AF7C;   /* 4, 0, 0x8005AF7C */
label_8005AF6C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005AF6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[31], cpu->fpr[4], true);   /* fcmpo cr0, f31, f4 */
label_8005AF70:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8005AF7C;   /* 4, 0, 0x8005AF7C */
label_8005AF74:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8005AF78:;
    goto label_8005AF80;   /* b 0x8005AF80 */
label_8005AF7C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8005AF80:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8005AF84:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8005AF8C;   /* 4, 2, 0x8005AF8C */
label_8005AF88:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[21] = 4u;   /* li r21,4 */
label_8005AF8C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[21], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r21, 2, 0, 29 */
label_8005AF90:;
    cpu->gpr[24] = cpu->gpr[28] + cpu->gpr[0];   /* add r24, r28, r0 */
label_8005AF94:;
    goto label_8005B030;   /* b 0x8005B030 */
label_8005AF98:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)28);   /* lwz r6,28(r24) */
label_8005AF9C:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_8005AFA0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8005AFD8;   /* 12, 2, 0x8005AFD8 */
label_8005AFA4:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
label_8005AFA8:;
    cpu->gpr[5] = cpu->gpr[27];   /* or r5, r27, r27 */
label_8005AFAC:;
    cpu->gpr[7] = cpu->gpr[29];   /* or r7, r29, r29 */
label_8005AFB0:;
    cpu->gpr[8] = cpu->gpr[30];   /* or r8, r30, r30 */
label_8005AFB4:;
    cpu->gpr[4] = cpu->gpr[26] - cpu->gpr[31];   /* subf r4, r31, r26 */
label_8005AFB8:;
    cpu->lr = 0x8005AFBCu;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8005AD7Cu;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_8005AD7C;   /* INLINED: the callee cannot return, so its code is in this region */
label_8005AFD8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[21]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r21, 3 */
label_8005AFDC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8005B028;   /* 4, 2, 0x8005B028 */
label_8005AFE0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005AFE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lfs f1,8(r27) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8005AFE4:;
    ppc_fp_available_inline(cpu, 0x8005AFE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lfs f0,24(r28) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8005AFE8:;
    ppc_fp_available_inline(cpu, 0x8005AFE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[31], cpu->fpr[1], true);   /* fcmpo cr0, f31, f1 */
label_8005AFEC:;
    ppc_fp_available_inline(cpu, 0x8005AFEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)20);   /* lfs f2,20(r27) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8005AFF0:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8005B004;   /* 4, 1, 0x8005B004 */
label_8005AFF4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005AFF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[31], cpu->fpr[2], true);   /* fcmpo cr0, f31, f2 */
label_8005AFF8:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8005B004;   /* 4, 1, 0x8005B004 */
label_8005AFFC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8005B000:;
    goto label_8005B020;   /* b 0x8005B020 */
label_8005B004:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005B004);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[1], true);   /* fcmpo cr0, f0, f1 */
label_8005B008:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8005B01C;   /* 4, 0, 0x8005B01C */
label_8005B00C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005B00C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[2], true);   /* fcmpo cr0, f0, f2 */
label_8005B010:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8005B01C;   /* 4, 0, 0x8005B01C */
label_8005B014:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8005B018:;
    goto label_8005B020;   /* b 0x8005B020 */
label_8005B01C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8005B020:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8005B024:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8005B038;   /* 12, 2, 0x8005B038 */
label_8005B028:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[24] = cpu->gpr[24] + 4u;   /* addi r24,r24,4 */
label_8005B02C:;
    cpu->gpr[21] = cpu->gpr[21] + 1u;   /* addi r21,r21,1 */
label_8005B030:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[21]); s32 val_b = (s32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r21, 8 */
label_8005B034:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8005AF98u;   /* loop yield: hand the head back */
        goto label_8005AF98;
    }   /* 12, 0, 0x8005AF98 */
label_8005B038:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_8005B03C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 64u;   /* addi r11,r1,64 */
label_8005B040:;
    ppc_fp_available_inline(cpu, 0x8005B040);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x8005B040u);   /* psq_l f31, 72(r1), 0, 0 */
label_8005B044:;
    ppc_fp_available_inline(cpu, 0x8005B044);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lfd f31,64(r1) */
label_8005B048:;
    cpu->lr = 0x8005B04Cu;   /* continuation of the call at 8005B048 */
    return 0x80695EE0u;
}

u32 tls_native_fn_8005AEEC(CPUState* cpu) {
    goto label_8005AEEC;   /* the region is a graph: enter at the row's pc */
label_8005AD7C:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-80; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -80(r1) */
label_8005AD80:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8005AD84:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[0]);   /* stw r0,84(r1) */
label_8005AD88:;
    cpu->gpr[11] = cpu->gpr[1] + 64u;   /* addi r11,r1,64 */
label_8005AD8C:;
    ppc_fp_available_inline(cpu, 0x8005AD8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->fpr[31]);   /* stfd f31,64(r1) */
label_8005AD90:;
    ppc_fp_available_inline(cpu, 0x8005AD90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x8005AD90u);   /* psq_st f31, 72(r1), 0, 0 */
label_8005AD94:;
    cpu->lr = 0x8005AD98u;   /* continuation of the call at 8005AD94 */
    return 0x80695E94u;
label_8005AEA4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(cpu->gpr[26]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r31, r26 */
label_8005AEA8:;
    cpu->gpr[22] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)0);   /* lwz r22,0(r24) */
label_8005AEAC:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8005AEB8;   /* 12, 0, 0x8005AEB8 */
label_8005AEB0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_8005AEB4:;
    goto label_8005B03C;   /* b 0x8005B03C */
label_8005AEB8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)0);   /* lwz r21,0(r22) */
label_8005AEBC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[21] + (u32)(s32)4);   /* lwz r0,4(r21) */
label_8005AEC0:;
    cpu->gpr[0] = cpu->gpr[29] & cpu->gpr[0];   /* and. r0, r29, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8005AEC4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8005AF18;   /* 4, 2, 0x8005AF18 */
label_8005AEC8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 0 */
label_8005AECC:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8005AEDC;   /* 12, 0, 0x8005AEDC */
label_8005AED0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[21] + (u32)(s32)0);   /* lwz r0,0(r21) */
label_8005AED4:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_8005AED8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8005AF18;   /* 4, 2, 0x8005AF18 */
label_8005AEDC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
label_8005AEE0:;
    cpu->gpr[4] = cpu->gpr[27];   /* or r4, r27, r27 */
label_8005AEE4:;
    cpu->gpr[5] = cpu->gpr[22] + 8u;   /* addi r5,r22,8 */
label_8005AEE8:;
    cpu->lr = 0x8005AEECu;   /* continuation of the call at 8005AEE8 */
    return 0x80054038u;
label_8005AEEC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8005AEF0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8005AF18;   /* 12, 2, 0x8005AF18 */
label_8005AEF4:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] + 1u;   /* addi r31,r31,1 */
label_8005AEF8:;
    mem_write32(cpu, cpu->gpr[25] + (u32)(s32)52, cpu->gpr[21]);   /* stw r21,52(r25) */
label_8005AEFC:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(cpu->gpr[26]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r31, r26 */
label_8005AF00:;
    cpu->gpr[0] = cpu->gpr[22] + 8u;   /* addi r0,r22,8 */
label_8005AF04:;
    mem_write32(cpu, cpu->gpr[25] + (u32)(s32)64, cpu->gpr[0]);   /* stw r0,64(r25) */
label_8005AF08:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8005AF14;   /* 12, 0, 0x8005AF14 */
label_8005AF0C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_8005AF10:;
    goto label_8005B03C;   /* b 0x8005B03C */
label_8005AF14:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[25] = cpu->gpr[25] + 80u;   /* addi r25,r25,80 */
label_8005AF18:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[24] = cpu->gpr[24] + 4u;   /* addi r24,r24,4 */
label_8005AF1C:;
    cpu->gpr[23] = cpu->gpr[23] + 1u;   /* addi r23,r23,1 */
label_8005AF20:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lwz r0,0(r28) */
label_8005AF24:;
    { s32 val_a = (s32)(cpu->gpr[23]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r23, r0 */
label_8005AF28:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8005AEA4u;   /* loop yield: hand the head back */
        goto label_8005AEA4;
    }   /* 12, 0, 0x8005AEA4 */
label_8005AF2C:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005AF2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)12);   /* lfs f2,12(r28) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8005AF30:;
    cpu->gpr[21] = 0u;   /* li r21,0 */
label_8005AF34:;
    ppc_fp_available_inline(cpu, 0x8005AF34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lfs f0,24(r28) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8005AF38:;
    ppc_fp_available_inline(cpu, 0x8005AF38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lfs f3,8(r27) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8005AF3C:;
    ppc_fp_available_inline(cpu, 0x8005AF3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 1u, 2u, 0u);   /* fadds f1, f2, f0 */
label_8005AF40:;
    ppc_fp_available_inline(cpu, 0x8005AF40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31760);   /* lfs f0,-31760(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8005AF44:;
    ppc_fp_available_inline(cpu, 0x8005AF44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[2], cpu->fpr[3], true);   /* fcmpo cr0, f2, f3 */
label_8005AF48:;
    ppc_fp_available_inline(cpu, 0x8005AF48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)20);   /* lfs f4,20(r27) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_8005AF4C:;
    ppc_fp_available_inline(cpu, 0x8005AF4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 31u, 0u, 1u);   /* fmuls f31, f0, f1 */
label_8005AF50:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8005AF64;   /* 4, 1, 0x8005AF64 */
label_8005AF54:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005AF54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[2], cpu->fpr[4], true);   /* fcmpo cr0, f2, f4 */
label_8005AF58:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8005AF64;   /* 4, 1, 0x8005AF64 */
label_8005AF5C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8005AF60:;
    goto label_8005AF80;   /* b 0x8005AF80 */
label_8005AF64:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005AF64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[31], cpu->fpr[3], true);   /* fcmpo cr0, f31, f3 */
label_8005AF68:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8005AF7C;   /* 4, 0, 0x8005AF7C */
label_8005AF6C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005AF6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[31], cpu->fpr[4], true);   /* fcmpo cr0, f31, f4 */
label_8005AF70:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8005AF7C;   /* 4, 0, 0x8005AF7C */
label_8005AF74:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8005AF78:;
    goto label_8005AF80;   /* b 0x8005AF80 */
label_8005AF7C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8005AF80:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8005AF84:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8005AF8C;   /* 4, 2, 0x8005AF8C */
label_8005AF88:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[21] = 4u;   /* li r21,4 */
label_8005AF8C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[21], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r21, 2, 0, 29 */
label_8005AF90:;
    cpu->gpr[24] = cpu->gpr[28] + cpu->gpr[0];   /* add r24, r28, r0 */
label_8005AF94:;
    goto label_8005B030;   /* b 0x8005B030 */
label_8005AF98:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)28);   /* lwz r6,28(r24) */
label_8005AF9C:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_8005AFA0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8005AFD8;   /* 12, 2, 0x8005AFD8 */
label_8005AFA4:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
label_8005AFA8:;
    cpu->gpr[5] = cpu->gpr[27];   /* or r5, r27, r27 */
label_8005AFAC:;
    cpu->gpr[7] = cpu->gpr[29];   /* or r7, r29, r29 */
label_8005AFB0:;
    cpu->gpr[8] = cpu->gpr[30];   /* or r8, r30, r30 */
label_8005AFB4:;
    cpu->gpr[4] = cpu->gpr[26] - cpu->gpr[31];   /* subf r4, r31, r26 */
label_8005AFB8:;
    cpu->lr = 0x8005AFBCu;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8005AD7Cu;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_8005AD7C;   /* INLINED: the callee cannot return, so its code is in this region */
label_8005AFD8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[21]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r21, 3 */
label_8005AFDC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8005B028;   /* 4, 2, 0x8005B028 */
label_8005AFE0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005AFE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lfs f1,8(r27) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8005AFE4:;
    ppc_fp_available_inline(cpu, 0x8005AFE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lfs f0,24(r28) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8005AFE8:;
    ppc_fp_available_inline(cpu, 0x8005AFE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[31], cpu->fpr[1], true);   /* fcmpo cr0, f31, f1 */
label_8005AFEC:;
    ppc_fp_available_inline(cpu, 0x8005AFEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)20);   /* lfs f2,20(r27) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8005AFF0:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8005B004;   /* 4, 1, 0x8005B004 */
label_8005AFF4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005AFF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[31], cpu->fpr[2], true);   /* fcmpo cr0, f31, f2 */
label_8005AFF8:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8005B004;   /* 4, 1, 0x8005B004 */
label_8005AFFC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8005B000:;
    goto label_8005B020;   /* b 0x8005B020 */
label_8005B004:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005B004);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[1], true);   /* fcmpo cr0, f0, f1 */
label_8005B008:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8005B01C;   /* 4, 0, 0x8005B01C */
label_8005B00C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8005B00C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[2], true);   /* fcmpo cr0, f0, f2 */
label_8005B010:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8005B01C;   /* 4, 0, 0x8005B01C */
label_8005B014:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8005B018:;
    goto label_8005B020;   /* b 0x8005B020 */
label_8005B01C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8005B020:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8005B024:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8005B038;   /* 12, 2, 0x8005B038 */
label_8005B028:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[24] = cpu->gpr[24] + 4u;   /* addi r24,r24,4 */
label_8005B02C:;
    cpu->gpr[21] = cpu->gpr[21] + 1u;   /* addi r21,r21,1 */
label_8005B030:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[21]); s32 val_b = (s32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r21, 8 */
label_8005B034:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8005AF98u;   /* loop yield: hand the head back */
        goto label_8005AF98;
    }   /* 12, 0, 0x8005AF98 */
label_8005B038:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_8005B03C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 64u;   /* addi r11,r1,64 */
label_8005B040:;
    ppc_fp_available_inline(cpu, 0x8005B040);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x8005B040u);   /* psq_l f31, 72(r1), 0, 0 */
label_8005B044:;
    ppc_fp_available_inline(cpu, 0x8005B044);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lfd f31,64(r1) */
label_8005B048:;
    cpu->lr = 0x8005B04Cu;   /* continuation of the call at 8005B048 */
    return 0x80695EE0u;
}

u32 tls_native_fn_8005B04C(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lwz r0,84(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 80u;   /* addi r1,r1,80 */
    return cpu->lr;   /* blr */
}
