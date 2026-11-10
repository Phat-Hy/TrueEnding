/* Port of fn_8009ADA4 (0x8009ADA4, game_focus.c) - 35 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8009ADA4  tls_native_fn_8009ADA4  pc  none  0x80695E78	0x8009ADF0   # piece 0
// PORT-ROW: 0x8009ADF0  tls_native_fn_8009ADF0  pc  none  yield:0x8009AE88   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x8009B004  tls_native_fn_8009B004  pc  none   # piece 2 (returns cpu->lr)
// PORT-ROW: 0x8009B050  tls_native_fn_8009B050  pc  none   # piece 3 (returns cpu->lr)
// PORT-ROW: 0x8009B108  tls_native_fn_8009B108  pc  none  0x8072D210	0x8009B11C   # piece 4
// PORT-ROW: 0x8009B11C  tls_native_fn_8009B11C  pc  none  0x8072D210	0x8009B130   # piece 5
// PORT-ROW: 0x8009B130  tls_native_fn_8009B130  pc  none   # piece 6 (returns cpu->lr)
// PORT-ROW: 0x8009B1D4  tls_native_fn_8009B1D4  pc  none  0x8072D210	0x8009B1E8   # piece 7
// PORT-ROW: 0x8009B1E8  tls_native_fn_8009B1E8  pc  none  0x8072D210	0x8009B1FC   # piece 8
// PORT-ROW: 0x8009B1FC  tls_native_fn_8009B1FC  pc  none  0x805F99F0	0x8009B26C   # piece 9
// PORT-ROW: 0x8009B26C  tls_native_fn_8009B26C  pc  none   # piece 10 (returns cpu->lr)
// PORT-ROW: 0x8009B310  tls_native_fn_8009B310  pc  none  0x8072D210	0x8009B324   # piece 11
// PORT-ROW: 0x8009B324  tls_native_fn_8009B324  pc  none  0x8072D210	0x8009B338   # piece 12
// PORT-ROW: 0x8009B338  tls_native_fn_8009B338  pc  none  0x805F9190	0x8009B3B8   # piece 13
// PORT-ROW: 0x8009B3B8  tls_native_fn_8009B3B8  pc  none  0x805F89F0	0x8009B3E0   # piece 14
// PORT-ROW: 0x8009B3E0  tls_native_fn_8009B3E0  pc  none   # piece 15 (returns cpu->lr)
// PORT-ROW: 0x8009B4FC  tls_native_fn_8009B4FC  pc  none  yield:0x8009B520   # piece 16 (returns cpu->lr)
// PORT-ROW: 0x8009B564  tls_native_fn_8009B564  pc  none  0x80084A78	0x8009B574   # piece 17
// PORT-ROW: 0x8009B574  tls_native_fn_8009B574  pc  none  0x800844D8	0x8009B590   # piece 18
// PORT-ROW: 0x8009B590  tls_native_fn_8009B590  pc  none   # piece 19 (returns cpu->lr)
// PORT-ROW: 0x8009B5C8  tls_native_fn_8009B5C8  pc  none  0x806822AC	0x8009B5D8   # piece 20
// PORT-ROW: 0x8009B5D8  tls_native_fn_8009B5D8  pc  none  0x800DCA6C	0x8009B5E8   # piece 21
// PORT-ROW: 0x8009B5E8  tls_native_fn_8009B5E8  pc  none  dyn   # piece 22 (indirect exit: the body returns the target it computes)
// PORT-ROW: 0x8009B610  tls_native_fn_8009B610  pc  none  dyn   # piece 23 (indirect exit: the body returns the target it computes)
// PORT-ROW: 0x8009B684  tls_native_fn_8009B684  pc  none  0x805F89F0	0x8009B6C8   # piece 24
// PORT-ROW: 0x8009B6C8  tls_native_fn_8009B6C8  pc  none   # piece 25 (returns cpu->lr)
// PORT-ROW: 0x8009B7A8  tls_native_fn_8009B7A8  pc  none  yield:0x8009ADA4,yield:0x8009AE88   # piece 26 (returns cpu->lr)
// PORT-ROW: 0x8009B7F0  tls_native_fn_8009B7F0  pc  none  0x80084A78	0x8009B800   # piece 27
// PORT-ROW: 0x8009B800  tls_native_fn_8009B800  pc  none  0x800844D8	0x8009B81C   # piece 28
// PORT-ROW: 0x8009B81C  tls_native_fn_8009B81C  pc  none   # piece 29 (returns cpu->lr)
// PORT-ROW: 0x8009B854  tls_native_fn_8009B854  pc  none  0x806822AC	0x8009B864   # piece 30
// PORT-ROW: 0x8009B864  tls_native_fn_8009B864  pc  none  0x800DCA6C	0x8009B874   # piece 31
// PORT-ROW: 0x8009B874  tls_native_fn_8009B874  pc  none  dyn   # piece 32 (indirect exit: the body returns the target it computes)
// PORT-ROW: 0x8009B89C  tls_native_fn_8009B89C  pc  none  dyn   # piece 33 (indirect exit: the body returns the target it computes)
// PORT-ROW: 0x8009B928  tls_native_fn_8009B928  pc  none  ret:916   # piece 34 (returns the caller's lr from r1+916 - 4 columns?)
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

u32 tls_native_fn_8009ADA4(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-912; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -912(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)916, cpu->gpr[0]);   /* stw r0,916(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 800u;   /* addi r11,r1,800 */
    ppc_fp_available_inline(cpu, 0x8009ADB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)896, cpu->fpr[31]);   /* stfd f31,896(r1) */
    ppc_fp_available_inline(cpu, 0x8009ADB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)904, false, 0u, false, 0x8009ADB8u);   /* psq_st f31, 904(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009ADBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)880, cpu->fpr[30]);   /* stfd f30,880(r1) */
    ppc_fp_available_inline(cpu, 0x8009ADC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)888, false, 0u, false, 0x8009ADC0u);   /* psq_st f30, 888(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009ADC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)864, cpu->fpr[29]);   /* stfd f29,864(r1) */
    ppc_fp_available_inline(cpu, 0x8009ADC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)872, false, 0u, false, 0x8009ADC8u);   /* psq_st f29, 872(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009ADCC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)848, cpu->fpr[28]);   /* stfd f28,848(r1) */
    ppc_fp_available_inline(cpu, 0x8009ADD0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)856, false, 0u, false, 0x8009ADD0u);   /* psq_st f28, 856(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009ADD4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)832, cpu->fpr[27]);   /* stfd f27,832(r1) */
    ppc_fp_available_inline(cpu, 0x8009ADD8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)840, false, 0u, false, 0x8009ADD8u);   /* psq_st f27, 840(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009ADDC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)816, cpu->fpr[26]);   /* stfd f26,816(r1) */
    ppc_fp_available_inline(cpu, 0x8009ADE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)824, false, 0u, false, 0x8009ADE0u);   /* psq_st f26, 824(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009ADE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)800, cpu->fpr[25]);   /* stfd f25,800(r1) */
    ppc_fp_available_inline(cpu, 0x8009ADE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)808, false, 0u, false, 0x8009ADE8u);   /* psq_st f25, 808(r1), 0, 0 */
    cpu->lr = 0x8009ADF0u;
    return 0x80695E78u;
}

u32 tls_native_fn_8009ADF0(CPUState* cpu) {
    goto label_8009ADF0;   /* the region is a graph: enter at the row's pc */
label_8009ADF0:;
    cpu->downcount -= 38u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0x80770000u;   /* lis r0,-32649 */
label_8009ADF4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)704, cpu->gpr[0]);   /* stw r0,704(r1) */
label_8009ADF8:;
    cpu->gpr[0] = 0x80770000u;   /* lis r0,-32649 */
label_8009ADFC:;
    cpu->gpr[15] = cpu->gpr[3];   /* or r15, r3, r3 */
label_8009AE00:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)708, cpu->gpr[0]);   /* stw r0,708(r1) */
label_8009AE04:;
    cpu->gpr[26] = 0x807C0000u;   /* lis r26,-32644 */
label_8009AE08:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)704);   /* lwz r3,704(r1) */
label_8009AE0C:;
    cpu->gpr[29] = 0x80760000u;   /* lis r29,-32650 */
label_8009AE10:;
    cpu->gpr[30] = 0x80780000u;   /* lis r30,-32648 */
label_8009AE14:;
    cpu->gpr[31] = 0x80780000u;   /* lis r31,-32648 */
label_8009AE18:;
    cpu->gpr[3] = cpu->gpr[3] + 23392u;   /* addi r3,r3,23392 */
label_8009AE1C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)704, cpu->gpr[3]);   /* stw r3,704(r1) */
label_8009AE20:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)708);   /* lwz r3,708(r1) */
label_8009AE24:;
    cpu->gpr[0] = 0x80770000u;   /* lis r0,-32649 */
label_8009AE28:;
    ppc_fp_available_inline(cpu, 0x8009AE28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31080);   /* lfs f29,-31080(r2) */
    cpu->ps1[29] = cpu->fpr[29];   /* lfs writes the paired-single half too */
label_8009AE2C:;
    cpu->gpr[16] = cpu->gpr[6];   /* or r16, r6, r6 */
label_8009AE30:;
    cpu->gpr[3] = cpu->gpr[3] + 23448u;   /* addi r3,r3,23448 */
label_8009AE34:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)708, cpu->gpr[3]);   /* stw r3,708(r1) */
label_8009AE38:;
    cpu->gpr[3] = cpu->gpr[0];   /* or r3, r0, r0 */
label_8009AE3C:;
    ppc_fp_available_inline(cpu, 0x8009AE3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31072);   /* lfs f30,-31072(r2) */
    cpu->ps1[30] = cpu->fpr[30];   /* lfs writes the paired-single half too */
label_8009AE40:;
    cpu->gpr[3] = cpu->gpr[3] + 23344u;   /* addi r3,r3,23344 */
label_8009AE44:;
    ppc_fp_available_inline(cpu, 0x8009AE44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31076);   /* lfs f31,-31076(r2) */
    cpu->ps1[31] = cpu->fpr[31];   /* lfs writes the paired-single half too */
label_8009AE48:;
    ppc_fp_available_inline(cpu, 0x8009AE48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31068);   /* lfs f28,-31068(r2) */
    cpu->ps1[28] = cpu->fpr[28];   /* lfs writes the paired-single half too */
label_8009AE4C:;
    cpu->gpr[17] = cpu->gpr[7];   /* or r17, r7, r7 */
label_8009AE50:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[5]);   /* stw r5,8(r1) */
label_8009AE54:;
    cpu->gpr[23] = cpu->gpr[1] + 392u;   /* addi r23,r1,392 */
label_8009AE58:;
    cpu->gpr[24] = cpu->gpr[1] + 536u;   /* addi r24,r1,536 */
label_8009AE5C:;
    cpu->gpr[25] = cpu->gpr[1] + 312u;   /* addi r25,r1,312 */
label_8009AE60:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)712, cpu->gpr[3]);   /* stw r3,712(r1) */
label_8009AE64:;
    cpu->gpr[26] = cpu->gpr[26] + 28752u;   /* addi r26,r26,28752 */
label_8009AE68:;
    cpu->gpr[28] = cpu->gpr[1] + 632u;   /* addi r28,r1,632 */
label_8009AE6C:;
    cpu->gpr[14] = cpu->gpr[1] + 488u;   /* addi r14,r1,488 */
label_8009AE70:;
    cpu->gpr[30] = cpu->gpr[30] + 4294936892u;   /* addi r30,r30,-30404 */
label_8009AE74:;
    cpu->gpr[29] = cpu->gpr[29] + 26472u;   /* addi r29,r29,26472 */
label_8009AE78:;
    cpu->gpr[21] = cpu->gpr[1] + 584u;   /* addi r21,r1,584 */
label_8009AE7C:;
    cpu->gpr[22] = cpu->gpr[1] + 344u;   /* addi r22,r1,344 */
label_8009AE80:;
    cpu->gpr[31] = cpu->gpr[31] + 4294936904u;   /* addi r31,r31,-30392 */
label_8009AE84:;
    goto label_8009B8E0;   /* b 0x8009B8E0 */
label_8009AE88:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)0);   /* lwz r3,0(r15) */
label_8009AE8C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r4, 2, 0, 29 */
label_8009AE90:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)8);   /* lwz r4,8(r15) */
label_8009AE94:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r3,72(r3) */
label_8009AE98:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_8009AE9C:;
    cpu->gpr[19] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lwzx r19, r3, r0 */
label_8009AEA0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009AEB4;   /* 12, 2, 0x8009AEB4 */
label_8009AEA4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[19] + (u32)(s32)24);   /* lwz r0,24(r19) */
label_8009AEA8:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_8009AEAC:;
    cpu->gpr[20] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[0]);   /* lwzx r20, r4, r0 */
label_8009AEB0:;
    goto label_8009AEB8;   /* b 0x8009AEB8 */
label_8009AEB4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[20] = mem_read32(cpu, cpu->gpr[19] + (u32)(s32)24);   /* lwz r20,24(r19) */
label_8009AEB8:;
    cpu->downcount -= 20u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009AEB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[16] + (u32)(s32)0, false, 0u, false, 0x8009AEB8u);   /* psq_l f1, 0(r16), 0, 0 */
label_8009AEBC:;
    cpu->gpr[3] = (u32)((s32)cpu->gpr[20] * 44);   /* mulli r3, r20, 44 */
label_8009AEC0:;
    ppc_fp_available_inline(cpu, 0x8009AEC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[16] + (u32)(s32)8, false, 0u, false, 0x8009AEC0u);   /* psq_l f2, 8(r16), 0, 0 */
label_8009AEC4:;
    ppc_fp_available_inline(cpu, 0x8009AEC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[16] + (u32)(s32)16, false, 0u, false, 0x8009AEC4u);   /* psq_l f3, 16(r16), 0, 0 */
label_8009AEC8:;
    ppc_fp_available_inline(cpu, 0x8009AEC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[16] + (u32)(s32)24, false, 0u, false, 0x8009AEC8u);   /* psq_l f4, 24(r16), 0, 0 */
label_8009AECC:;
    ppc_fp_available_inline(cpu, 0x8009AECC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[16] + (u32)(s32)32, false, 0u, false, 0x8009AECCu);   /* psq_l f5, 32(r16), 0, 0 */
label_8009AED0:;
    ppc_fp_available_inline(cpu, 0x8009AED0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[16] + (u32)(s32)40, false, 0u, false, 0x8009AED0u);   /* psq_l f6, 40(r16), 0, 0 */
label_8009AED4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r0,8(r1) */
label_8009AED8:;
    ppc_fp_available_inline(cpu, 0x8009AED8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x8009AED8u);   /* psq_st f1, 0(r28), 0, 0 */
label_8009AEDC:;
    cpu->gpr[18] = cpu->gpr[0] + cpu->gpr[3];   /* add r18, r0, r3 */
label_8009AEE0:;
    ppc_fp_available_inline(cpu, 0x8009AEE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[28] + (u32)(s32)8, false, 0u, false, 0x8009AEE0u);   /* psq_st f2, 8(r28), 0, 0 */
label_8009AEE4:;
    ppc_fp_available_inline(cpu, 0x8009AEE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[28] + (u32)(s32)16, false, 0u, false, 0x8009AEE4u);   /* psq_st f3, 16(r28), 0, 0 */
label_8009AEE8:;
    ppc_fp_available_inline(cpu, 0x8009AEE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[28] + (u32)(s32)24, false, 0u, false, 0x8009AEE8u);   /* psq_st f4, 24(r28), 0, 0 */
label_8009AEEC:;
    ppc_fp_available_inline(cpu, 0x8009AEEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[28] + (u32)(s32)32, false, 0u, false, 0x8009AEECu);   /* psq_st f5, 32(r28), 0, 0 */
label_8009AEF0:;
    ppc_fp_available_inline(cpu, 0x8009AEF0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[28] + (u32)(s32)40, false, 0u, false, 0x8009AEF0u);   /* psq_st f6, 40(r28), 0, 0 */
label_8009AEF4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)20);   /* lwz r0,20(r15) */
label_8009AEF8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009AEFC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009AF24;   /* 12, 2, 0x8009AF24 */
label_8009AF00:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)12);   /* lwz r3,12(r15) */
label_8009AF04:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[20], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r20, 1, 0, 30 */
label_8009AF08:;
    cpu->gpr[0] = (u32)(s32)(s16)mem_read16(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lhax r0, r3, r0 */
label_8009AF0C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4294967295u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, -1 */
label_8009AF10:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009AF24;   /* 12, 2, 0x8009AF24 */
label_8009AF14:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 44);   /* mulli r0, r0, 44 */
label_8009AF18:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)16);   /* lwz r3,16(r15) */
label_8009AF1C:;
    cpu->gpr[27] = cpu->gpr[3] + cpu->gpr[0];   /* add r27, r3, r0 */
label_8009AF20:;
    goto label_8009AF28;   /* b 0x8009AF28 */
label_8009AF24:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[27] = 0u;   /* li r27,0 */
label_8009AF28:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[18] + (u32)(s32)0);   /* lwz r0,0(r18) */
label_8009AF2C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000001u;   /* rlwinm r0,r0,0,31,31 */
label_8009AF30:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0001 */
label_8009AF34:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009AF40;   /* 4, 2, 0x8009AF40 */
label_8009AF38:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[18] + 4u;   /* addi r3,r18,4 */
label_8009AF3C:;
    goto label_8009AF54;   /* b 0x8009AF54 */
label_8009AF40:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009AF40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[19] + (u32)(s32)76, false, 0u, false, 0x8009AF40u);   /* psq_l f1, 76(r19), 0, 0 */
label_8009AF44:;
    cpu->gpr[3] = cpu->gpr[1] + 260u;   /* addi r3,r1,260 */
label_8009AF48:;
    ppc_fp_available_inline(cpu, 0x8009AF48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[19] + (u32)(s32)84);   /* lfs f2,84(r19) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8009AF4C:;
    ppc_fp_available_inline(cpu, 0x8009AF4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)268, (f32)cpu->fpr[2]);   /* stfs f2,268(r1) */
label_8009AF50:;
    ppc_fp_available_inline(cpu, 0x8009AF50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8009AF50u);   /* psq_st f1, 0(r3), 0, 0 */
label_8009AF54:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009AF54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8009AF54u);   /* psq_l f1, 0(r3), 0, 0 */
label_8009AF58:;
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r27, 0 */
label_8009AF5C:;
    ppc_fp_available_inline(cpu, 0x8009AF5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lfs f2,8(r3) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8009AF60:;
    cpu->gpr[3] = cpu->gpr[1] + 328u;   /* addi r3,r1,328 */
label_8009AF64:;
    ppc_fp_available_inline(cpu, 0x8009AF64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)336, (f32)cpu->fpr[2]);   /* stfs f2,336(r1) */
label_8009AF68:;
    ppc_fp_available_inline(cpu, 0x8009AF68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8009AF68u);   /* psq_st f1, 0(r3), 0, 0 */
label_8009AF6C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009AFE0;   /* 12, 2, 0x8009AFE0 */
label_8009AF70:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lwz r3,4(r27) */
label_8009AF74:;
    cpu->gpr[0] = cpu->gpr[3] & 0x00000008u;   /* rlwinm r0,r3,0,28,28 */
label_8009AF78:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0008 */
label_8009AF7C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009AFA4;   /* 4, 2, 0x8009AFA4 */
label_8009AF80:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009AF80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[19] + (u32)(s32)84);   /* lfs f2,84(r19) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8009AF84:;
    cpu->gpr[3] = cpu->gpr[1] + 248u;   /* addi r3,r1,248 */
label_8009AF88:;
    ppc_fp_available_inline(cpu, 0x8009AF88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[19] + (u32)(s32)76, false, 0u, false, 0x8009AF88u);   /* psq_l f1, 76(r19), 0, 0 */
label_8009AF8C:;
    ppc_fp_available_inline(cpu, 0x8009AF8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8009AF8Cu);   /* psq_st f1, 0(r3), 0, 0 */
label_8009AF90:;
    cpu->gpr[3] = cpu->gpr[1] + 328u;   /* addi r3,r1,328 */
label_8009AF94:;
    ppc_fp_available_inline(cpu, 0x8009AF94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)256, (f32)cpu->fpr[2]);   /* stfs f2,256(r1) */
label_8009AF98:;
    ppc_fp_available_inline(cpu, 0x8009AF98);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8009AF98u);   /* psq_st f1, 0(r3), 0, 0 */
label_8009AF9C:;
    ppc_fp_available_inline(cpu, 0x8009AF9C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)336, (f32)cpu->fpr[2]);   /* stfs f2,336(r1) */
label_8009AFA0:;
    goto label_8009AFE0;   /* b 0x8009AFE0 */
label_8009AFA4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] & 0x00000001u;   /* rlwinm r0,r3,0,31,31 */
label_8009AFA8:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0001 */
label_8009AFAC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009AFE0;   /* 4, 2, 0x8009AFE0 */
label_8009AFB0:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009AFB0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)328);   /* lfs f9,328(r1) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
label_8009AFB4:;
    ppc_fp_available_inline(cpu, 0x8009AFB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 7u, 2u);   /* frsp f7, f2 */
label_8009AFB8:;
    ppc_fp_available_inline(cpu, 0x8009AFB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lfs f0,8(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009AFBC:;
    ppc_fp_available_inline(cpu, 0x8009AFBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)332);   /* lfs f8,332(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
label_8009AFC0:;
    ppc_fp_available_inline(cpu, 0x8009AFC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 9u, 0u);   /* fadds f0, f9, f0 */
label_8009AFC4:;
    ppc_fp_available_inline(cpu, 0x8009AFC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)328, (f32)cpu->fpr[0]);   /* stfs f0,328(r1) */
label_8009AFC8:;
    ppc_fp_available_inline(cpu, 0x8009AFC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)12);   /* lfs f0,12(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009AFCC:;
    ppc_fp_available_inline(cpu, 0x8009AFCC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 8u, 0u);   /* fadds f0, f8, f0 */
label_8009AFD0:;
    ppc_fp_available_inline(cpu, 0x8009AFD0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)332, (f32)cpu->fpr[0]);   /* stfs f0,332(r1) */
label_8009AFD4:;
    ppc_fp_available_inline(cpu, 0x8009AFD4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)16);   /* lfs f0,16(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009AFD8:;
    ppc_fp_available_inline(cpu, 0x8009AFD8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 7u, 0u);   /* fadds f0, f7, f0 */
label_8009AFDC:;
    ppc_fp_available_inline(cpu, 0x8009AFDC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)336, (f32)cpu->fpr[0]);   /* stfs f0,336(r1) */
label_8009AFE0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[19] + (u32)(s32)48);   /* lwz r0,48(r19) */
label_8009AFE4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009AFE8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B038;   /* 4, 2, 0x8009B038 */
label_8009AFEC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[17]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r17, 0 */
label_8009AFF0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B050;   /* 12, 2, 0x8009B050 */
label_8009AFF4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[17];   /* or r4, r17, r17 */
label_8009AFF8:;
    cpu->gpr[3] = cpu->gpr[1] + 632u;   /* addi r3,r1,632 */
label_8009AFFC:;
    cpu->gpr[5] = cpu->gpr[1] + 488u;   /* addi r5,r1,488 */
label_8009B000:;
    cpu->lr = 0x8009B004u;   /* continuation of the call at 8009B000 */
    return 0x805F89F0u;
label_8009B038:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[17]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r17, 0 */
label_8009B03C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B050;   /* 12, 2, 0x8009B050 */
label_8009B040:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[1] + 328u;   /* addi r4,r1,328 */
label_8009B044:;
    cpu->gpr[3] = cpu->gpr[17];   /* or r3, r17, r17 */
label_8009B048:;
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
label_8009B04C:;
    cpu->lr = 0x8009B050u;   /* continuation of the call at 8009B04C */
    return 0x805F93C0u;
label_8009B050:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r27, 0 */
label_8009B054:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B270;   /* 12, 2, 0x8009B270 */
label_8009B058:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[18] + (u32)(s32)0);   /* lwz r0,0(r18) */
label_8009B05C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm r0,r0,0,30,30 */
label_8009B060:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_8009B064:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B08C;   /* 4, 2, 0x8009B08C */
label_8009B068:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lwz r0,4(r27) */
label_8009B06C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000008u;   /* rlwinm r0,r0,0,28,28 */
label_8009B070:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0008 */
label_8009B074:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B08C;   /* 12, 2, 0x8009B08C */
label_8009B078:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009B078);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[18] + (u32)(s32)16, false, 0u, false, 0x8009B078u);   /* psq_l f1, 16(r18), 0, 0 */
label_8009B07C:;
    ppc_fp_available_inline(cpu, 0x8009B07C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[18] + (u32)(s32)24, false, 0u, false, 0x8009B07Cu);   /* psq_l f2, 24(r18), 0, 0 */
label_8009B080:;
    ppc_fp_available_inline(cpu, 0x8009B080);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[25] + (u32)(s32)8, false, 0u, false, 0x8009B080u);   /* psq_st f2, 8(r25), 0, 0 */
label_8009B084:;
    ppc_fp_available_inline(cpu, 0x8009B084);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[25] + (u32)(s32)0, false, 0u, false, 0x8009B084u);   /* psq_st f1, 0(r25), 0, 0 */
label_8009B088:;
    goto label_8009B1A4;   /* b 0x8009B1A4 */
label_8009B08C:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009B08C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[19] + (u32)(s32)64, false, 0u, false, 0x8009B08Cu);   /* psq_l f1, 64(r19), 0, 0 */
label_8009B090:;
    cpu->gpr[3] = cpu->gpr[1] + 296u;   /* addi r3,r1,296 */
label_8009B094:;
    ppc_fp_available_inline(cpu, 0x8009B094);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8009B094u);   /* psq_st f1, 0(r3), 0, 0 */
label_8009B098:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8009B09C:;
    ppc_fp_available_inline(cpu, 0x8009B09C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[19] + (u32)(s32)72);   /* lfs f2,72(r19) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8009B0A0:;
    ppc_fp_available_inline(cpu, 0x8009B0A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)296);   /* lfs f0,296(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009B0A4:;
    ppc_fp_available_inline(cpu, 0x8009B0A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)304, (f32)cpu->fpr[2]);   /* stfs f2,304(r1) */
label_8009B0A8:;
    ppc_fp_available_inline(cpu, 0x8009B0A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[29], cpu->fpr[0], false);   /* fcmpu cr0, f29, f0 */
label_8009B0AC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B0CC;   /* 4, 2, 0x8009B0CC */
label_8009B0B0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009B0B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)300);   /* lfs f0,300(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009B0B4:;
    ppc_fp_available_inline(cpu, 0x8009B0B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[29], cpu->fpr[0], false);   /* fcmpu cr0, f29, f0 */
label_8009B0B8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B0CC;   /* 4, 2, 0x8009B0CC */
label_8009B0BC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009B0BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 0u, 2u);   /* frsp f0, f2 */
label_8009B0C0:;
    ppc_fp_available_inline(cpu, 0x8009B0C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[29], cpu->fpr[0], false);   /* fcmpu cr0, f29, f0 */
label_8009B0C4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B0CC;   /* 4, 2, 0x8009B0CC */
label_8009B0C8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8009B0CC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009B0D0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B0E8;   /* 12, 2, 0x8009B0E8 */
label_8009B0D4:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009B0D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)0, false, 0u, false, 0x8009B0D4u);   /* psq_l f1, 0(r26), 0, 0 */
label_8009B0D8:;
    ppc_fp_available_inline(cpu, 0x8009B0D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[26] + (u32)(s32)8, false, 0u, false, 0x8009B0D8u);   /* psq_l f2, 8(r26), 0, 0 */
label_8009B0DC:;
    ppc_fp_available_inline(cpu, 0x8009B0DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[25] + (u32)(s32)0, false, 0u, false, 0x8009B0DCu);   /* psq_st f1, 0(r25), 0, 0 */
label_8009B0E0:;
    ppc_fp_available_inline(cpu, 0x8009B0E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[25] + (u32)(s32)8, false, 0u, false, 0x8009B0E0u);   /* psq_st f2, 8(r25), 0, 0 */
label_8009B0E4:;
    goto label_8009B1A4;   /* b 0x8009B1A4 */
label_8009B0E8:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009B0E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)296);   /* lfs f0,296(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009B0EC:;
    cpu->gpr[3] = cpu->gpr[1] + 80u;   /* addi r3,r1,80 */
label_8009B0F0:;
    ppc_fp_available_inline(cpu, 0x8009B0F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)300);   /* lfs f26,300(r1) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009B0F4:;
    cpu->gpr[4] = cpu->gpr[1] + 68u;   /* addi r4,r1,68 */
label_8009B0F8:;
    ppc_fp_available_inline(cpu, 0x8009B0F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 30u);   /* fmuls f0, f0, f30 */
label_8009B0FC:;
    ppc_fp_available_inline(cpu, 0x8009B0FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)304);   /* lfs f25,304(r1) */
    cpu->ps1[25] = cpu->fpr[25];   /* lfs writes the paired-single half too */
label_8009B100:;
    ppc_fp_available_inline(cpu, 0x8009B100);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 31u, 0u);   /* fmuls f1, f31, f0 */
label_8009B104:;
    cpu->lr = 0x8009B108u;   /* continuation of the call at 8009B104 */
    return 0x8072D210u;
label_8009B1A4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lwz r0,4(r27) */
label_8009B1A8:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm r0,r0,0,30,30 */
label_8009B1AC:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_8009B1B0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B3AC;   /* 4, 2, 0x8009B3AC */
label_8009B1B4:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009B1B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)20);   /* lfs f0,20(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009B1B8:;
    cpu->gpr[3] = cpu->gpr[1] + 56u;   /* addi r3,r1,56 */
label_8009B1BC:;
    ppc_fp_available_inline(cpu, 0x8009B1BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)24);   /* lfs f26,24(r27) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009B1C0:;
    cpu->gpr[4] = cpu->gpr[1] + 44u;   /* addi r4,r1,44 */
label_8009B1C4:;
    ppc_fp_available_inline(cpu, 0x8009B1C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 30u);   /* fmuls f0, f0, f30 */
label_8009B1C8:;
    ppc_fp_available_inline(cpu, 0x8009B1C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)28);   /* lfs f25,28(r27) */
    cpu->ps1[25] = cpu->fpr[25];   /* lfs writes the paired-single half too */
label_8009B1CC:;
    ppc_fp_available_inline(cpu, 0x8009B1CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 31u, 0u);   /* fmuls f1, f31, f0 */
label_8009B1D0:;
    cpu->lr = 0x8009B1D4u;   /* continuation of the call at 8009B1D0 */
    return 0x8072D210u;
label_8009B270:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[18] + (u32)(s32)0);   /* lwz r0,0(r18) */
label_8009B274:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm r0,r0,0,30,30 */
label_8009B278:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_8009B27C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B294;   /* 4, 2, 0x8009B294 */
label_8009B280:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009B280);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[18] + (u32)(s32)16, false, 0u, false, 0x8009B280u);   /* psq_l f1, 16(r18), 0, 0 */
label_8009B284:;
    ppc_fp_available_inline(cpu, 0x8009B284);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[18] + (u32)(s32)24, false, 0u, false, 0x8009B284u);   /* psq_l f2, 24(r18), 0, 0 */
label_8009B288:;
    ppc_fp_available_inline(cpu, 0x8009B288);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[25] + (u32)(s32)8, false, 0u, false, 0x8009B288u);   /* psq_st f2, 8(r25), 0, 0 */
label_8009B28C:;
    ppc_fp_available_inline(cpu, 0x8009B28C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[25] + (u32)(s32)0, false, 0u, false, 0x8009B28Cu);   /* psq_st f1, 0(r25), 0, 0 */
label_8009B290:;
    goto label_8009B3AC;   /* b 0x8009B3AC */
label_8009B294:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009B294);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[19] + (u32)(s32)64, false, 0u, false, 0x8009B294u);   /* psq_l f1, 64(r19), 0, 0 */
label_8009B298:;
    cpu->gpr[3] = cpu->gpr[1] + 284u;   /* addi r3,r1,284 */
label_8009B29C:;
    ppc_fp_available_inline(cpu, 0x8009B29C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8009B29Cu);   /* psq_st f1, 0(r3), 0, 0 */
label_8009B2A0:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8009B2A4:;
    ppc_fp_available_inline(cpu, 0x8009B2A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[19] + (u32)(s32)72);   /* lfs f2,72(r19) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8009B2A8:;
    ppc_fp_available_inline(cpu, 0x8009B2A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)284);   /* lfs f0,284(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009B2AC:;
    ppc_fp_available_inline(cpu, 0x8009B2AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)292, (f32)cpu->fpr[2]);   /* stfs f2,292(r1) */
label_8009B2B0:;
    ppc_fp_available_inline(cpu, 0x8009B2B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[29], cpu->fpr[0], false);   /* fcmpu cr0, f29, f0 */
label_8009B2B4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B2D4;   /* 4, 2, 0x8009B2D4 */
label_8009B2B8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009B2B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)288);   /* lfs f0,288(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009B2BC:;
    ppc_fp_available_inline(cpu, 0x8009B2BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[29], cpu->fpr[0], false);   /* fcmpu cr0, f29, f0 */
label_8009B2C0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B2D4;   /* 4, 2, 0x8009B2D4 */
label_8009B2C4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009B2C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 0u, 2u);   /* frsp f0, f2 */
label_8009B2C8:;
    ppc_fp_available_inline(cpu, 0x8009B2C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[29], cpu->fpr[0], false);   /* fcmpu cr0, f29, f0 */
label_8009B2CC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B2D4;   /* 4, 2, 0x8009B2D4 */
label_8009B2D0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8009B2D4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009B2D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B2F0;   /* 12, 2, 0x8009B2F0 */
label_8009B2DC:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009B2DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)0, false, 0u, false, 0x8009B2DCu);   /* psq_l f1, 0(r26), 0, 0 */
label_8009B2E0:;
    ppc_fp_available_inline(cpu, 0x8009B2E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[26] + (u32)(s32)8, false, 0u, false, 0x8009B2E0u);   /* psq_l f2, 8(r26), 0, 0 */
label_8009B2E4:;
    ppc_fp_available_inline(cpu, 0x8009B2E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[25] + (u32)(s32)0, false, 0u, false, 0x8009B2E4u);   /* psq_st f1, 0(r25), 0, 0 */
label_8009B2E8:;
    ppc_fp_available_inline(cpu, 0x8009B2E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[25] + (u32)(s32)8, false, 0u, false, 0x8009B2E8u);   /* psq_st f2, 8(r25), 0, 0 */
label_8009B2EC:;
    goto label_8009B3AC;   /* b 0x8009B3AC */
label_8009B2F0:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009B2F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)284);   /* lfs f0,284(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009B2F4:;
    cpu->gpr[3] = cpu->gpr[1] + 32u;   /* addi r3,r1,32 */
label_8009B2F8:;
    ppc_fp_available_inline(cpu, 0x8009B2F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)288);   /* lfs f26,288(r1) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009B2FC:;
    cpu->gpr[4] = cpu->gpr[1] + 20u;   /* addi r4,r1,20 */
label_8009B300:;
    ppc_fp_available_inline(cpu, 0x8009B300);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 30u);   /* fmuls f0, f0, f30 */
label_8009B304:;
    ppc_fp_available_inline(cpu, 0x8009B304);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)292);   /* lfs f25,292(r1) */
    cpu->ps1[25] = cpu->fpr[25];   /* lfs writes the paired-single half too */
label_8009B308:;
    ppc_fp_available_inline(cpu, 0x8009B308);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 31u, 0u);   /* fmuls f1, f31, f0 */
label_8009B30C:;
    cpu->lr = 0x8009B310u;   /* continuation of the call at 8009B30C */
    return 0x8072D210u;
label_8009B3AC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 440u;   /* addi r3,r1,440 */
label_8009B3B0:;
    cpu->gpr[4] = cpu->gpr[1] + 312u;   /* addi r4,r1,312 */
label_8009B3B4:;
    cpu->lr = 0x8009B3B8u;   /* continuation of the call at 8009B3B4 */
    return 0x805F9190u;
label_8009B8E0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_8009B8E4:;
    if ((cpu->cr & 0x80000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009AE88u;   /* loop yield: hand the head back */
        goto label_8009AE88;
    }   /* 4, 0, 0x8009AE88 */
label_8009B8E8:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 800u;   /* addi r11,r1,800 */
label_8009B8EC:;
    ppc_fp_available_inline(cpu, 0x8009B8EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)904, false, 0u, false, 0x8009B8ECu);   /* psq_l f31, 904(r1), 0, 0 */
label_8009B8F0:;
    ppc_fp_available_inline(cpu, 0x8009B8F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)896);   /* lfd f31,896(r1) */
label_8009B8F4:;
    ppc_fp_available_inline(cpu, 0x8009B8F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)888, false, 0u, false, 0x8009B8F4u);   /* psq_l f30, 888(r1), 0, 0 */
label_8009B8F8:;
    ppc_fp_available_inline(cpu, 0x8009B8F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)880);   /* lfd f30,880(r1) */
label_8009B8FC:;
    ppc_fp_available_inline(cpu, 0x8009B8FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)872, false, 0u, false, 0x8009B8FCu);   /* psq_l f29, 872(r1), 0, 0 */
label_8009B900:;
    ppc_fp_available_inline(cpu, 0x8009B900);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)864);   /* lfd f29,864(r1) */
label_8009B904:;
    ppc_fp_available_inline(cpu, 0x8009B904);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)856, false, 0u, false, 0x8009B904u);   /* psq_l f28, 856(r1), 0, 0 */
label_8009B908:;
    ppc_fp_available_inline(cpu, 0x8009B908);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)848);   /* lfd f28,848(r1) */
label_8009B90C:;
    ppc_fp_available_inline(cpu, 0x8009B90C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)840, false, 0u, false, 0x8009B90Cu);   /* psq_l f27, 840(r1), 0, 0 */
label_8009B910:;
    ppc_fp_available_inline(cpu, 0x8009B910);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)832);   /* lfd f27,832(r1) */
label_8009B914:;
    ppc_fp_available_inline(cpu, 0x8009B914);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)824, false, 0u, false, 0x8009B914u);   /* psq_l f26, 824(r1), 0, 0 */
label_8009B918:;
    ppc_fp_available_inline(cpu, 0x8009B918);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)816);   /* lfd f26,816(r1) */
label_8009B91C:;
    ppc_fp_available_inline(cpu, 0x8009B91C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)808, false, 0u, false, 0x8009B91Cu);   /* psq_l f25, 808(r1), 0, 0 */
label_8009B920:;
    ppc_fp_available_inline(cpu, 0x8009B920);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)800);   /* lfd f25,800(r1) */
label_8009B924:;
    cpu->lr = 0x8009B928u;   /* continuation of the call at 8009B924 */
    return 0x80695EC4u;
}

u32 tls_native_fn_8009B004(CPUState* cpu) {
    goto label_8009B004;   /* the region is a graph: enter at the row's pc */
label_8009B004:;
    ppc_fp_available_inline(cpu, 0x8009B004);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[14] + (u32)(s32)0, false, 0u, false, 0x8009B004u);   /* psq_l f1, 0(r14), 0, 0 */
label_8009B008:;
    ppc_fp_available_inline(cpu, 0x8009B008);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[14] + (u32)(s32)8, false, 0u, false, 0x8009B008u);   /* psq_l f2, 8(r14), 0, 0 */
label_8009B00C:;
    ppc_fp_available_inline(cpu, 0x8009B00C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[14] + (u32)(s32)16, false, 0u, false, 0x8009B00Cu);   /* psq_l f3, 16(r14), 0, 0 */
label_8009B010:;
    ppc_fp_available_inline(cpu, 0x8009B010);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[14] + (u32)(s32)24, false, 0u, false, 0x8009B010u);   /* psq_l f4, 24(r14), 0, 0 */
label_8009B014:;
    ppc_fp_available_inline(cpu, 0x8009B014);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[14] + (u32)(s32)32, false, 0u, false, 0x8009B014u);   /* psq_l f5, 32(r14), 0, 0 */
label_8009B018:;
    ppc_fp_available_inline(cpu, 0x8009B018);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[14] + (u32)(s32)40, false, 0u, false, 0x8009B018u);   /* psq_l f6, 40(r14), 0, 0 */
label_8009B01C:;
    ppc_fp_available_inline(cpu, 0x8009B01C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x8009B01Cu);   /* psq_st f1, 0(r28), 0, 0 */
label_8009B020:;
    ppc_fp_available_inline(cpu, 0x8009B020);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[28] + (u32)(s32)8, false, 0u, false, 0x8009B020u);   /* psq_st f2, 8(r28), 0, 0 */
label_8009B024:;
    ppc_fp_available_inline(cpu, 0x8009B024);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[28] + (u32)(s32)16, false, 0u, false, 0x8009B024u);   /* psq_st f3, 16(r28), 0, 0 */
label_8009B028:;
    ppc_fp_available_inline(cpu, 0x8009B028);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[28] + (u32)(s32)24, false, 0u, false, 0x8009B028u);   /* psq_st f4, 24(r28), 0, 0 */
label_8009B02C:;
    ppc_fp_available_inline(cpu, 0x8009B02C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[28] + (u32)(s32)32, false, 0u, false, 0x8009B02Cu);   /* psq_st f5, 32(r28), 0, 0 */
label_8009B030:;
    ppc_fp_available_inline(cpu, 0x8009B030);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[28] + (u32)(s32)40, false, 0u, false, 0x8009B030u);   /* psq_st f6, 40(r28), 0, 0 */
label_8009B034:;
    goto label_8009B050;   /* b 0x8009B050 */
label_8009B050:;
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r27, 0 */
label_8009B054:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B270;   /* 12, 2, 0x8009B270 */
label_8009B058:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[18] + (u32)(s32)0);   /* lwz r0,0(r18) */
label_8009B05C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm r0,r0,0,30,30 */
label_8009B060:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_8009B064:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B08C;   /* 4, 2, 0x8009B08C */
label_8009B068:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lwz r0,4(r27) */
label_8009B06C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000008u;   /* rlwinm r0,r0,0,28,28 */
label_8009B070:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0008 */
label_8009B074:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B08C;   /* 12, 2, 0x8009B08C */
label_8009B078:;
    ppc_fp_available_inline(cpu, 0x8009B078);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[18] + (u32)(s32)16, false, 0u, false, 0x8009B078u);   /* psq_l f1, 16(r18), 0, 0 */
label_8009B07C:;
    ppc_fp_available_inline(cpu, 0x8009B07C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[18] + (u32)(s32)24, false, 0u, false, 0x8009B07Cu);   /* psq_l f2, 24(r18), 0, 0 */
label_8009B080:;
    ppc_fp_available_inline(cpu, 0x8009B080);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[25] + (u32)(s32)8, false, 0u, false, 0x8009B080u);   /* psq_st f2, 8(r25), 0, 0 */
label_8009B084:;
    ppc_fp_available_inline(cpu, 0x8009B084);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[25] + (u32)(s32)0, false, 0u, false, 0x8009B084u);   /* psq_st f1, 0(r25), 0, 0 */
label_8009B088:;
    goto label_8009B1A4;   /* b 0x8009B1A4 */
label_8009B08C:;
    ppc_fp_available_inline(cpu, 0x8009B08C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[19] + (u32)(s32)64, false, 0u, false, 0x8009B08Cu);   /* psq_l f1, 64(r19), 0, 0 */
label_8009B090:;
    cpu->gpr[3] = cpu->gpr[1] + 296u;   /* addi r3,r1,296 */
label_8009B094:;
    ppc_fp_available_inline(cpu, 0x8009B094);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8009B094u);   /* psq_st f1, 0(r3), 0, 0 */
label_8009B098:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8009B09C:;
    ppc_fp_available_inline(cpu, 0x8009B09C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[19] + (u32)(s32)72);   /* lfs f2,72(r19) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8009B0A0:;
    ppc_fp_available_inline(cpu, 0x8009B0A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)296);   /* lfs f0,296(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009B0A4:;
    ppc_fp_available_inline(cpu, 0x8009B0A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)304, (f32)cpu->fpr[2]);   /* stfs f2,304(r1) */
label_8009B0A8:;
    ppc_fp_available_inline(cpu, 0x8009B0A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[29], cpu->fpr[0], false);   /* fcmpu cr0, f29, f0 */
label_8009B0AC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B0CC;   /* 4, 2, 0x8009B0CC */
label_8009B0B0:;
    ppc_fp_available_inline(cpu, 0x8009B0B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)300);   /* lfs f0,300(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009B0B4:;
    ppc_fp_available_inline(cpu, 0x8009B0B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[29], cpu->fpr[0], false);   /* fcmpu cr0, f29, f0 */
label_8009B0B8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B0CC;   /* 4, 2, 0x8009B0CC */
label_8009B0BC:;
    ppc_fp_available_inline(cpu, 0x8009B0BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 0u, 2u);   /* frsp f0, f2 */
label_8009B0C0:;
    ppc_fp_available_inline(cpu, 0x8009B0C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[29], cpu->fpr[0], false);   /* fcmpu cr0, f29, f0 */
label_8009B0C4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B0CC;   /* 4, 2, 0x8009B0CC */
label_8009B0C8:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8009B0CC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009B0D0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B0E8;   /* 12, 2, 0x8009B0E8 */
label_8009B0D4:;
    ppc_fp_available_inline(cpu, 0x8009B0D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)0, false, 0u, false, 0x8009B0D4u);   /* psq_l f1, 0(r26), 0, 0 */
label_8009B0D8:;
    ppc_fp_available_inline(cpu, 0x8009B0D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[26] + (u32)(s32)8, false, 0u, false, 0x8009B0D8u);   /* psq_l f2, 8(r26), 0, 0 */
label_8009B0DC:;
    ppc_fp_available_inline(cpu, 0x8009B0DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[25] + (u32)(s32)0, false, 0u, false, 0x8009B0DCu);   /* psq_st f1, 0(r25), 0, 0 */
label_8009B0E0:;
    ppc_fp_available_inline(cpu, 0x8009B0E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[25] + (u32)(s32)8, false, 0u, false, 0x8009B0E0u);   /* psq_st f2, 8(r25), 0, 0 */
label_8009B0E4:;
    goto label_8009B1A4;   /* b 0x8009B1A4 */
label_8009B0E8:;
    ppc_fp_available_inline(cpu, 0x8009B0E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)296);   /* lfs f0,296(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009B0EC:;
    cpu->gpr[3] = cpu->gpr[1] + 80u;   /* addi r3,r1,80 */
label_8009B0F0:;
    ppc_fp_available_inline(cpu, 0x8009B0F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)300);   /* lfs f26,300(r1) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009B0F4:;
    cpu->gpr[4] = cpu->gpr[1] + 68u;   /* addi r4,r1,68 */
label_8009B0F8:;
    ppc_fp_available_inline(cpu, 0x8009B0F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 30u);   /* fmuls f0, f0, f30 */
label_8009B0FC:;
    ppc_fp_available_inline(cpu, 0x8009B0FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)304);   /* lfs f25,304(r1) */
    cpu->ps1[25] = cpu->fpr[25];   /* lfs writes the paired-single half too */
label_8009B100:;
    ppc_fp_available_inline(cpu, 0x8009B100);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 31u, 0u);   /* fmuls f1, f31, f0 */
label_8009B104:;
    cpu->lr = 0x8009B108u;   /* continuation of the call at 8009B104 */
    return 0x8072D210u;
label_8009B1A4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lwz r0,4(r27) */
label_8009B1A8:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm r0,r0,0,30,30 */
label_8009B1AC:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_8009B1B0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B3AC;   /* 4, 2, 0x8009B3AC */
label_8009B1B4:;
    ppc_fp_available_inline(cpu, 0x8009B1B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)20);   /* lfs f0,20(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009B1B8:;
    cpu->gpr[3] = cpu->gpr[1] + 56u;   /* addi r3,r1,56 */
label_8009B1BC:;
    ppc_fp_available_inline(cpu, 0x8009B1BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)24);   /* lfs f26,24(r27) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009B1C0:;
    cpu->gpr[4] = cpu->gpr[1] + 44u;   /* addi r4,r1,44 */
label_8009B1C4:;
    ppc_fp_available_inline(cpu, 0x8009B1C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 30u);   /* fmuls f0, f0, f30 */
label_8009B1C8:;
    ppc_fp_available_inline(cpu, 0x8009B1C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)28);   /* lfs f25,28(r27) */
    cpu->ps1[25] = cpu->fpr[25];   /* lfs writes the paired-single half too */
label_8009B1CC:;
    ppc_fp_available_inline(cpu, 0x8009B1CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 31u, 0u);   /* fmuls f1, f31, f0 */
label_8009B1D0:;
    cpu->lr = 0x8009B1D4u;   /* continuation of the call at 8009B1D0 */
    return 0x8072D210u;
label_8009B270:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[18] + (u32)(s32)0);   /* lwz r0,0(r18) */
label_8009B274:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm r0,r0,0,30,30 */
label_8009B278:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_8009B27C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B294;   /* 4, 2, 0x8009B294 */
label_8009B280:;
    ppc_fp_available_inline(cpu, 0x8009B280);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[18] + (u32)(s32)16, false, 0u, false, 0x8009B280u);   /* psq_l f1, 16(r18), 0, 0 */
label_8009B284:;
    ppc_fp_available_inline(cpu, 0x8009B284);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[18] + (u32)(s32)24, false, 0u, false, 0x8009B284u);   /* psq_l f2, 24(r18), 0, 0 */
label_8009B288:;
    ppc_fp_available_inline(cpu, 0x8009B288);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[25] + (u32)(s32)8, false, 0u, false, 0x8009B288u);   /* psq_st f2, 8(r25), 0, 0 */
label_8009B28C:;
    ppc_fp_available_inline(cpu, 0x8009B28C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[25] + (u32)(s32)0, false, 0u, false, 0x8009B28Cu);   /* psq_st f1, 0(r25), 0, 0 */
label_8009B290:;
    goto label_8009B3AC;   /* b 0x8009B3AC */
label_8009B294:;
    ppc_fp_available_inline(cpu, 0x8009B294);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[19] + (u32)(s32)64, false, 0u, false, 0x8009B294u);   /* psq_l f1, 64(r19), 0, 0 */
label_8009B298:;
    cpu->gpr[3] = cpu->gpr[1] + 284u;   /* addi r3,r1,284 */
label_8009B29C:;
    ppc_fp_available_inline(cpu, 0x8009B29C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8009B29Cu);   /* psq_st f1, 0(r3), 0, 0 */
label_8009B2A0:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8009B2A4:;
    ppc_fp_available_inline(cpu, 0x8009B2A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[19] + (u32)(s32)72);   /* lfs f2,72(r19) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8009B2A8:;
    ppc_fp_available_inline(cpu, 0x8009B2A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)284);   /* lfs f0,284(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009B2AC:;
    ppc_fp_available_inline(cpu, 0x8009B2AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)292, (f32)cpu->fpr[2]);   /* stfs f2,292(r1) */
label_8009B2B0:;
    ppc_fp_available_inline(cpu, 0x8009B2B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[29], cpu->fpr[0], false);   /* fcmpu cr0, f29, f0 */
label_8009B2B4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B2D4;   /* 4, 2, 0x8009B2D4 */
label_8009B2B8:;
    ppc_fp_available_inline(cpu, 0x8009B2B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)288);   /* lfs f0,288(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009B2BC:;
    ppc_fp_available_inline(cpu, 0x8009B2BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[29], cpu->fpr[0], false);   /* fcmpu cr0, f29, f0 */
label_8009B2C0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B2D4;   /* 4, 2, 0x8009B2D4 */
label_8009B2C4:;
    ppc_fp_available_inline(cpu, 0x8009B2C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 0u, 2u);   /* frsp f0, f2 */
label_8009B2C8:;
    ppc_fp_available_inline(cpu, 0x8009B2C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[29], cpu->fpr[0], false);   /* fcmpu cr0, f29, f0 */
label_8009B2CC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B2D4;   /* 4, 2, 0x8009B2D4 */
label_8009B2D0:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8009B2D4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009B2D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B2F0;   /* 12, 2, 0x8009B2F0 */
label_8009B2DC:;
    ppc_fp_available_inline(cpu, 0x8009B2DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)0, false, 0u, false, 0x8009B2DCu);   /* psq_l f1, 0(r26), 0, 0 */
label_8009B2E0:;
    ppc_fp_available_inline(cpu, 0x8009B2E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[26] + (u32)(s32)8, false, 0u, false, 0x8009B2E0u);   /* psq_l f2, 8(r26), 0, 0 */
label_8009B2E4:;
    ppc_fp_available_inline(cpu, 0x8009B2E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[25] + (u32)(s32)0, false, 0u, false, 0x8009B2E4u);   /* psq_st f1, 0(r25), 0, 0 */
label_8009B2E8:;
    ppc_fp_available_inline(cpu, 0x8009B2E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[25] + (u32)(s32)8, false, 0u, false, 0x8009B2E8u);   /* psq_st f2, 8(r25), 0, 0 */
label_8009B2EC:;
    goto label_8009B3AC;   /* b 0x8009B3AC */
label_8009B2F0:;
    ppc_fp_available_inline(cpu, 0x8009B2F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)284);   /* lfs f0,284(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009B2F4:;
    cpu->gpr[3] = cpu->gpr[1] + 32u;   /* addi r3,r1,32 */
label_8009B2F8:;
    ppc_fp_available_inline(cpu, 0x8009B2F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)288);   /* lfs f26,288(r1) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009B2FC:;
    cpu->gpr[4] = cpu->gpr[1] + 20u;   /* addi r4,r1,20 */
label_8009B300:;
    ppc_fp_available_inline(cpu, 0x8009B300);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 30u);   /* fmuls f0, f0, f30 */
label_8009B304:;
    ppc_fp_available_inline(cpu, 0x8009B304);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)292);   /* lfs f25,292(r1) */
    cpu->ps1[25] = cpu->fpr[25];   /* lfs writes the paired-single half too */
label_8009B308:;
    ppc_fp_available_inline(cpu, 0x8009B308);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 31u, 0u);   /* fmuls f1, f31, f0 */
label_8009B30C:;
    cpu->lr = 0x8009B310u;   /* continuation of the call at 8009B30C */
    return 0x8072D210u;
label_8009B3AC:;
    cpu->gpr[3] = cpu->gpr[1] + 440u;   /* addi r3,r1,440 */
label_8009B3B0:;
    cpu->gpr[4] = cpu->gpr[1] + 312u;   /* addi r4,r1,312 */
label_8009B3B4:;
    cpu->lr = 0x8009B3B8u;   /* continuation of the call at 8009B3B4 */
    return 0x805F9190u;
}

u32 tls_native_fn_8009B050(CPUState* cpu) {
    goto label_8009B050;   /* the region is a graph: enter at the row's pc */
label_8009B050:;
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r27, 0 */
label_8009B054:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B270;   /* 12, 2, 0x8009B270 */
label_8009B058:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[18] + (u32)(s32)0);   /* lwz r0,0(r18) */
label_8009B05C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm r0,r0,0,30,30 */
label_8009B060:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_8009B064:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B08C;   /* 4, 2, 0x8009B08C */
label_8009B068:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lwz r0,4(r27) */
label_8009B06C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000008u;   /* rlwinm r0,r0,0,28,28 */
label_8009B070:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0008 */
label_8009B074:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B08C;   /* 12, 2, 0x8009B08C */
label_8009B078:;
    ppc_fp_available_inline(cpu, 0x8009B078);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[18] + (u32)(s32)16, false, 0u, false, 0x8009B078u);   /* psq_l f1, 16(r18), 0, 0 */
label_8009B07C:;
    ppc_fp_available_inline(cpu, 0x8009B07C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[18] + (u32)(s32)24, false, 0u, false, 0x8009B07Cu);   /* psq_l f2, 24(r18), 0, 0 */
label_8009B080:;
    ppc_fp_available_inline(cpu, 0x8009B080);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[25] + (u32)(s32)8, false, 0u, false, 0x8009B080u);   /* psq_st f2, 8(r25), 0, 0 */
label_8009B084:;
    ppc_fp_available_inline(cpu, 0x8009B084);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[25] + (u32)(s32)0, false, 0u, false, 0x8009B084u);   /* psq_st f1, 0(r25), 0, 0 */
label_8009B088:;
    goto label_8009B1A4;   /* b 0x8009B1A4 */
label_8009B08C:;
    ppc_fp_available_inline(cpu, 0x8009B08C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[19] + (u32)(s32)64, false, 0u, false, 0x8009B08Cu);   /* psq_l f1, 64(r19), 0, 0 */
label_8009B090:;
    cpu->gpr[3] = cpu->gpr[1] + 296u;   /* addi r3,r1,296 */
label_8009B094:;
    ppc_fp_available_inline(cpu, 0x8009B094);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8009B094u);   /* psq_st f1, 0(r3), 0, 0 */
label_8009B098:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8009B09C:;
    ppc_fp_available_inline(cpu, 0x8009B09C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[19] + (u32)(s32)72);   /* lfs f2,72(r19) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8009B0A0:;
    ppc_fp_available_inline(cpu, 0x8009B0A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)296);   /* lfs f0,296(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009B0A4:;
    ppc_fp_available_inline(cpu, 0x8009B0A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)304, (f32)cpu->fpr[2]);   /* stfs f2,304(r1) */
label_8009B0A8:;
    ppc_fp_available_inline(cpu, 0x8009B0A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[29], cpu->fpr[0], false);   /* fcmpu cr0, f29, f0 */
label_8009B0AC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B0CC;   /* 4, 2, 0x8009B0CC */
label_8009B0B0:;
    ppc_fp_available_inline(cpu, 0x8009B0B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)300);   /* lfs f0,300(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009B0B4:;
    ppc_fp_available_inline(cpu, 0x8009B0B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[29], cpu->fpr[0], false);   /* fcmpu cr0, f29, f0 */
label_8009B0B8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B0CC;   /* 4, 2, 0x8009B0CC */
label_8009B0BC:;
    ppc_fp_available_inline(cpu, 0x8009B0BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 0u, 2u);   /* frsp f0, f2 */
label_8009B0C0:;
    ppc_fp_available_inline(cpu, 0x8009B0C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[29], cpu->fpr[0], false);   /* fcmpu cr0, f29, f0 */
label_8009B0C4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B0CC;   /* 4, 2, 0x8009B0CC */
label_8009B0C8:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8009B0CC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009B0D0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B0E8;   /* 12, 2, 0x8009B0E8 */
label_8009B0D4:;
    ppc_fp_available_inline(cpu, 0x8009B0D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)0, false, 0u, false, 0x8009B0D4u);   /* psq_l f1, 0(r26), 0, 0 */
label_8009B0D8:;
    ppc_fp_available_inline(cpu, 0x8009B0D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[26] + (u32)(s32)8, false, 0u, false, 0x8009B0D8u);   /* psq_l f2, 8(r26), 0, 0 */
label_8009B0DC:;
    ppc_fp_available_inline(cpu, 0x8009B0DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[25] + (u32)(s32)0, false, 0u, false, 0x8009B0DCu);   /* psq_st f1, 0(r25), 0, 0 */
label_8009B0E0:;
    ppc_fp_available_inline(cpu, 0x8009B0E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[25] + (u32)(s32)8, false, 0u, false, 0x8009B0E0u);   /* psq_st f2, 8(r25), 0, 0 */
label_8009B0E4:;
    goto label_8009B1A4;   /* b 0x8009B1A4 */
label_8009B0E8:;
    ppc_fp_available_inline(cpu, 0x8009B0E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)296);   /* lfs f0,296(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009B0EC:;
    cpu->gpr[3] = cpu->gpr[1] + 80u;   /* addi r3,r1,80 */
label_8009B0F0:;
    ppc_fp_available_inline(cpu, 0x8009B0F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)300);   /* lfs f26,300(r1) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009B0F4:;
    cpu->gpr[4] = cpu->gpr[1] + 68u;   /* addi r4,r1,68 */
label_8009B0F8:;
    ppc_fp_available_inline(cpu, 0x8009B0F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 30u);   /* fmuls f0, f0, f30 */
label_8009B0FC:;
    ppc_fp_available_inline(cpu, 0x8009B0FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)304);   /* lfs f25,304(r1) */
    cpu->ps1[25] = cpu->fpr[25];   /* lfs writes the paired-single half too */
label_8009B100:;
    ppc_fp_available_inline(cpu, 0x8009B100);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 31u, 0u);   /* fmuls f1, f31, f0 */
label_8009B104:;
    cpu->lr = 0x8009B108u;   /* continuation of the call at 8009B104 */
    return 0x8072D210u;
label_8009B1A4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lwz r0,4(r27) */
label_8009B1A8:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm r0,r0,0,30,30 */
label_8009B1AC:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_8009B1B0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B3AC;   /* 4, 2, 0x8009B3AC */
label_8009B1B4:;
    ppc_fp_available_inline(cpu, 0x8009B1B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)20);   /* lfs f0,20(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009B1B8:;
    cpu->gpr[3] = cpu->gpr[1] + 56u;   /* addi r3,r1,56 */
label_8009B1BC:;
    ppc_fp_available_inline(cpu, 0x8009B1BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)24);   /* lfs f26,24(r27) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009B1C0:;
    cpu->gpr[4] = cpu->gpr[1] + 44u;   /* addi r4,r1,44 */
label_8009B1C4:;
    ppc_fp_available_inline(cpu, 0x8009B1C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 30u);   /* fmuls f0, f0, f30 */
label_8009B1C8:;
    ppc_fp_available_inline(cpu, 0x8009B1C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)28);   /* lfs f25,28(r27) */
    cpu->ps1[25] = cpu->fpr[25];   /* lfs writes the paired-single half too */
label_8009B1CC:;
    ppc_fp_available_inline(cpu, 0x8009B1CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 31u, 0u);   /* fmuls f1, f31, f0 */
label_8009B1D0:;
    cpu->lr = 0x8009B1D4u;   /* continuation of the call at 8009B1D0 */
    return 0x8072D210u;
label_8009B270:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[18] + (u32)(s32)0);   /* lwz r0,0(r18) */
label_8009B274:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm r0,r0,0,30,30 */
label_8009B278:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_8009B27C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B294;   /* 4, 2, 0x8009B294 */
label_8009B280:;
    ppc_fp_available_inline(cpu, 0x8009B280);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[18] + (u32)(s32)16, false, 0u, false, 0x8009B280u);   /* psq_l f1, 16(r18), 0, 0 */
label_8009B284:;
    ppc_fp_available_inline(cpu, 0x8009B284);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[18] + (u32)(s32)24, false, 0u, false, 0x8009B284u);   /* psq_l f2, 24(r18), 0, 0 */
label_8009B288:;
    ppc_fp_available_inline(cpu, 0x8009B288);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[25] + (u32)(s32)8, false, 0u, false, 0x8009B288u);   /* psq_st f2, 8(r25), 0, 0 */
label_8009B28C:;
    ppc_fp_available_inline(cpu, 0x8009B28C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[25] + (u32)(s32)0, false, 0u, false, 0x8009B28Cu);   /* psq_st f1, 0(r25), 0, 0 */
label_8009B290:;
    goto label_8009B3AC;   /* b 0x8009B3AC */
label_8009B294:;
    ppc_fp_available_inline(cpu, 0x8009B294);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[19] + (u32)(s32)64, false, 0u, false, 0x8009B294u);   /* psq_l f1, 64(r19), 0, 0 */
label_8009B298:;
    cpu->gpr[3] = cpu->gpr[1] + 284u;   /* addi r3,r1,284 */
label_8009B29C:;
    ppc_fp_available_inline(cpu, 0x8009B29C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8009B29Cu);   /* psq_st f1, 0(r3), 0, 0 */
label_8009B2A0:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8009B2A4:;
    ppc_fp_available_inline(cpu, 0x8009B2A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[19] + (u32)(s32)72);   /* lfs f2,72(r19) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8009B2A8:;
    ppc_fp_available_inline(cpu, 0x8009B2A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)284);   /* lfs f0,284(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009B2AC:;
    ppc_fp_available_inline(cpu, 0x8009B2AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)292, (f32)cpu->fpr[2]);   /* stfs f2,292(r1) */
label_8009B2B0:;
    ppc_fp_available_inline(cpu, 0x8009B2B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[29], cpu->fpr[0], false);   /* fcmpu cr0, f29, f0 */
label_8009B2B4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B2D4;   /* 4, 2, 0x8009B2D4 */
label_8009B2B8:;
    ppc_fp_available_inline(cpu, 0x8009B2B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)288);   /* lfs f0,288(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009B2BC:;
    ppc_fp_available_inline(cpu, 0x8009B2BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[29], cpu->fpr[0], false);   /* fcmpu cr0, f29, f0 */
label_8009B2C0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B2D4;   /* 4, 2, 0x8009B2D4 */
label_8009B2C4:;
    ppc_fp_available_inline(cpu, 0x8009B2C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 0u, 2u);   /* frsp f0, f2 */
label_8009B2C8:;
    ppc_fp_available_inline(cpu, 0x8009B2C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[29], cpu->fpr[0], false);   /* fcmpu cr0, f29, f0 */
label_8009B2CC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B2D4;   /* 4, 2, 0x8009B2D4 */
label_8009B2D0:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8009B2D4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009B2D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B2F0;   /* 12, 2, 0x8009B2F0 */
label_8009B2DC:;
    ppc_fp_available_inline(cpu, 0x8009B2DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)0, false, 0u, false, 0x8009B2DCu);   /* psq_l f1, 0(r26), 0, 0 */
label_8009B2E0:;
    ppc_fp_available_inline(cpu, 0x8009B2E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[26] + (u32)(s32)8, false, 0u, false, 0x8009B2E0u);   /* psq_l f2, 8(r26), 0, 0 */
label_8009B2E4:;
    ppc_fp_available_inline(cpu, 0x8009B2E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[25] + (u32)(s32)0, false, 0u, false, 0x8009B2E4u);   /* psq_st f1, 0(r25), 0, 0 */
label_8009B2E8:;
    ppc_fp_available_inline(cpu, 0x8009B2E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[25] + (u32)(s32)8, false, 0u, false, 0x8009B2E8u);   /* psq_st f2, 8(r25), 0, 0 */
label_8009B2EC:;
    goto label_8009B3AC;   /* b 0x8009B3AC */
label_8009B2F0:;
    ppc_fp_available_inline(cpu, 0x8009B2F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)284);   /* lfs f0,284(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009B2F4:;
    cpu->gpr[3] = cpu->gpr[1] + 32u;   /* addi r3,r1,32 */
label_8009B2F8:;
    ppc_fp_available_inline(cpu, 0x8009B2F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)288);   /* lfs f26,288(r1) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009B2FC:;
    cpu->gpr[4] = cpu->gpr[1] + 20u;   /* addi r4,r1,20 */
label_8009B300:;
    ppc_fp_available_inline(cpu, 0x8009B300);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 30u);   /* fmuls f0, f0, f30 */
label_8009B304:;
    ppc_fp_available_inline(cpu, 0x8009B304);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)292);   /* lfs f25,292(r1) */
    cpu->ps1[25] = cpu->fpr[25];   /* lfs writes the paired-single half too */
label_8009B308:;
    ppc_fp_available_inline(cpu, 0x8009B308);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 31u, 0u);   /* fmuls f1, f31, f0 */
label_8009B30C:;
    cpu->lr = 0x8009B310u;   /* continuation of the call at 8009B30C */
    return 0x8072D210u;
label_8009B3AC:;
    cpu->gpr[3] = cpu->gpr[1] + 440u;   /* addi r3,r1,440 */
label_8009B3B0:;
    cpu->gpr[4] = cpu->gpr[1] + 312u;   /* addi r4,r1,312 */
label_8009B3B4:;
    cpu->lr = 0x8009B3B8u;   /* continuation of the call at 8009B3B4 */
    return 0x805F9190u;
}

u32 tls_native_fn_8009B108(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x8009B108);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 26u, 30u);   /* fmuls f0, f26, f30 */
    cpu->gpr[3] = cpu->gpr[1] + 84u;   /* addi r3,r1,84 */
    cpu->gpr[4] = cpu->gpr[1] + 72u;   /* addi r4,r1,72 */
    ppc_fp_available_inline(cpu, 0x8009B114);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 31u, 0u);   /* fmuls f1, f31, f0 */
    cpu->lr = 0x8009B11Cu;
    return 0x8072D210u;
}

u32 tls_native_fn_8009B11C(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x8009B11C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 25u, 30u);   /* fmuls f0, f25, f30 */
    cpu->gpr[3] = cpu->gpr[1] + 88u;   /* addi r3,r1,88 */
    cpu->gpr[4] = cpu->gpr[1] + 76u;   /* addi r4,r1,76 */
    ppc_fp_available_inline(cpu, 0x8009B128);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 31u, 0u);   /* fmuls f1, f31, f0 */
    cpu->lr = 0x8009B130u;
    return 0x8072D210u;
}

u32 tls_native_fn_8009B130(CPUState* cpu) {
    goto label_8009B130;   /* the region is a graph: enter at the row's pc */
label_8009B130:;
    ppc_fp_available_inline(cpu, 0x8009B130);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lfs f27,72(r1) */
    cpu->ps1[27] = cpu->fpr[27];   /* lfs writes the paired-single half too */
label_8009B134:;
    cpu->gpr[3] = cpu->gpr[1] + 232u;   /* addi r3,r1,232 */
label_8009B138:;
    ppc_fp_available_inline(cpu, 0x8009B138);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)80);   /* lfs f12,80(r1) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
label_8009B13C:;
    ppc_fp_available_inline(cpu, 0x8009B13C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lfs f9,84(r1) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
label_8009B140:;
    ppc_fp_available_inline(cpu, 0x8009B140);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lfs f11,68(r1) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
label_8009B144:;
    ppc_fp_available_inline(cpu, 0x8009B144);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 7u, 12u, 27u);   /* fmuls f7, f12, f27 */
label_8009B148:;
    ppc_fp_available_inline(cpu, 0x8009B148);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[13] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)88);   /* lfs f13,88(r1) */
    cpu->ps1[13] = cpu->fpr[13];   /* lfs writes the paired-single half too */
label_8009B14C:;
    ppc_fp_available_inline(cpu, 0x8009B14C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 12u, 9u);   /* fmuls f0, f12, f9 */
label_8009B150:;
    ppc_fp_available_inline(cpu, 0x8009B150);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 8u, 11u, 9u);   /* fmuls f8, f11, f9 */
label_8009B154:;
    ppc_fp_available_inline(cpu, 0x8009B154);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)76);   /* lfs f26,76(r1) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009B158:;
    ppc_fp_available_inline(cpu, 0x8009B158);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 7u, 13u, 7u);   /* fmuls f7, f13, f7 */
label_8009B15C:;
    ppc_fp_available_inline(cpu, 0x8009B15C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 9u, 9u, 13u);   /* fmuls f9, f9, f13 */
label_8009B160:;
    ppc_fp_available_inline(cpu, 0x8009B160);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 25u, 27u, 26u);   /* fmuls f25, f27, f26 */
label_8009B164:;
    ppc_fp_available_inline(cpu, 0x8009B164);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[26], cpu->fpr[8], cpu->fpr[7], true, false, false, &r)) cpu->fpr[7] = cpu->ps1[7] = r; }   /* fmadds f7, f26, f8, f7 */
label_8009B168:;
    ppc_fp_available_inline(cpu, 0x8009B168);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 10u, 12u, 9u);   /* fmuls f10, f12, f9 */
label_8009B16C:;
    ppc_fp_available_inline(cpu, 0x8009B16C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 9u, 11u, 9u);   /* fmuls f9, f11, f9 */
label_8009B170:;
    ppc_fp_available_inline(cpu, 0x8009B170);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)236, (f32)cpu->fpr[7]);   /* stfs f7,236(r1) */
label_8009B174:;
    ppc_fp_available_inline(cpu, 0x8009B174);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 7u, 11u, 27u);   /* fmuls f7, f11, f27 */
label_8009B178:;
    ppc_fp_available_inline(cpu, 0x8009B178);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 26u, 0u);   /* fmuls f0, f26, f0 */
label_8009B17C:;
    ppc_fp_available_inline(cpu, 0x8009B17C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[11], cpu->fpr[25], cpu->fpr[10], true, false, false, &r)) cpu->fpr[10] = cpu->ps1[10] = r; }   /* fmadds f10, f11, f25, f10 */
label_8009B180:;
    ppc_fp_available_inline(cpu, 0x8009B180);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[12], cpu->fpr[25], cpu->fpr[9], true, true, false, &r)) cpu->fpr[8] = cpu->ps1[8] = r; }   /* fmsubs f8, f12, f25, f9 */
label_8009B184:;
    ppc_fp_available_inline(cpu, 0x8009B184);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[13], cpu->fpr[7], cpu->fpr[0], true, true, false, &r)) cpu->fpr[0] = cpu->ps1[0] = r; }   /* fmsubs f0, f13, f7, f0 */
label_8009B188:;
    ppc_fp_available_inline(cpu, 0x8009B188);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)244, (f32)cpu->fpr[10]);   /* stfs f10,244(r1) */
label_8009B18C:;
    ppc_fp_available_inline(cpu, 0x8009B18C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)232, (f32)cpu->fpr[8]);   /* stfs f8,232(r1) */
label_8009B190:;
    ppc_fp_available_inline(cpu, 0x8009B190);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)240, (f32)cpu->fpr[0]);   /* stfs f0,240(r1) */
label_8009B194:;
    ppc_fp_available_inline(cpu, 0x8009B194);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8009B194u);   /* psq_l f1, 0(r3), 0, 0 */
label_8009B198:;
    ppc_fp_available_inline(cpu, 0x8009B198);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x8009B198u);   /* psq_l f2, 8(r3), 0, 0 */
label_8009B19C:;
    ppc_fp_available_inline(cpu, 0x8009B19C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[25] + (u32)(s32)0, false, 0u, false, 0x8009B19Cu);   /* psq_st f1, 0(r25), 0, 0 */
label_8009B1A0:;
    ppc_fp_available_inline(cpu, 0x8009B1A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[25] + (u32)(s32)8, false, 0u, false, 0x8009B1A0u);   /* psq_st f2, 8(r25), 0, 0 */
label_8009B1A4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lwz r0,4(r27) */
label_8009B1A8:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm r0,r0,0,30,30 */
label_8009B1AC:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_8009B1B0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B3AC;   /* 4, 2, 0x8009B3AC */
label_8009B1B4:;
    ppc_fp_available_inline(cpu, 0x8009B1B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)20);   /* lfs f0,20(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009B1B8:;
    cpu->gpr[3] = cpu->gpr[1] + 56u;   /* addi r3,r1,56 */
label_8009B1BC:;
    ppc_fp_available_inline(cpu, 0x8009B1BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)24);   /* lfs f26,24(r27) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009B1C0:;
    cpu->gpr[4] = cpu->gpr[1] + 44u;   /* addi r4,r1,44 */
label_8009B1C4:;
    ppc_fp_available_inline(cpu, 0x8009B1C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 30u);   /* fmuls f0, f0, f30 */
label_8009B1C8:;
    ppc_fp_available_inline(cpu, 0x8009B1C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)28);   /* lfs f25,28(r27) */
    cpu->ps1[25] = cpu->fpr[25];   /* lfs writes the paired-single half too */
label_8009B1CC:;
    ppc_fp_available_inline(cpu, 0x8009B1CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 31u, 0u);   /* fmuls f1, f31, f0 */
label_8009B1D0:;
    cpu->lr = 0x8009B1D4u;   /* continuation of the call at 8009B1D0 */
    return 0x8072D210u;
label_8009B3AC:;
    cpu->gpr[3] = cpu->gpr[1] + 440u;   /* addi r3,r1,440 */
label_8009B3B0:;
    cpu->gpr[4] = cpu->gpr[1] + 312u;   /* addi r4,r1,312 */
label_8009B3B4:;
    cpu->lr = 0x8009B3B8u;   /* continuation of the call at 8009B3B4 */
    return 0x805F9190u;
}

u32 tls_native_fn_8009B1D4(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x8009B1D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 26u, 30u);   /* fmuls f0, f26, f30 */
    cpu->gpr[3] = cpu->gpr[1] + 60u;   /* addi r3,r1,60 */
    cpu->gpr[4] = cpu->gpr[1] + 48u;   /* addi r4,r1,48 */
    ppc_fp_available_inline(cpu, 0x8009B1E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 31u, 0u);   /* fmuls f1, f31, f0 */
    cpu->lr = 0x8009B1E8u;
    return 0x8072D210u;
}

u32 tls_native_fn_8009B1E8(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x8009B1E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 25u, 30u);   /* fmuls f0, f25, f30 */
    cpu->gpr[3] = cpu->gpr[1] + 64u;   /* addi r3,r1,64 */
    cpu->gpr[4] = cpu->gpr[1] + 52u;   /* addi r4,r1,52 */
    ppc_fp_available_inline(cpu, 0x8009B1F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 31u, 0u);   /* fmuls f1, f31, f0 */
    cpu->lr = 0x8009B1FCu;
    return 0x8072D210u;
}

u32 tls_native_fn_8009B1FC(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x8009B1FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfs f27,48(r1) */
    cpu->ps1[27] = cpu->fpr[27];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 312u;   /* addi r4,r1,312 */
    ppc_fp_available_inline(cpu, 0x8009B204);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)56);   /* lfs f12,56(r1) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    ppc_fp_available_inline(cpu, 0x8009B20C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)60);   /* lfs f9,60(r1) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 216u;   /* addi r3,r1,216 */
    ppc_fp_available_inline(cpu, 0x8009B214);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)44);   /* lfs f11,44(r1) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8009B218);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 7u, 12u, 27u);   /* fmuls f7, f12, f27 */
    ppc_fp_available_inline(cpu, 0x8009B21C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[13] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lfs f13,64(r1) */
    cpu->ps1[13] = cpu->fpr[13];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8009B220);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 12u, 9u);   /* fmuls f0, f12, f9 */
    ppc_fp_available_inline(cpu, 0x8009B224);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 8u, 11u, 9u);   /* fmuls f8, f11, f9 */
    ppc_fp_available_inline(cpu, 0x8009B228);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lfs f26,52(r1) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8009B22C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 7u, 13u, 7u);   /* fmuls f7, f13, f7 */
    ppc_fp_available_inline(cpu, 0x8009B230);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 9u, 9u, 13u);   /* fmuls f9, f9, f13 */
    ppc_fp_available_inline(cpu, 0x8009B234);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 25u, 27u, 26u);   /* fmuls f25, f27, f26 */
    ppc_fp_available_inline(cpu, 0x8009B238);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[26], cpu->fpr[8], cpu->fpr[7], true, false, false, &r)) cpu->fpr[7] = cpu->ps1[7] = r; }   /* fmadds f7, f26, f8, f7 */
    ppc_fp_available_inline(cpu, 0x8009B23C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 10u, 12u, 9u);   /* fmuls f10, f12, f9 */
    ppc_fp_available_inline(cpu, 0x8009B240);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 9u, 11u, 9u);   /* fmuls f9, f11, f9 */
    ppc_fp_available_inline(cpu, 0x8009B244);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)220, (f32)cpu->fpr[7]);   /* stfs f7,220(r1) */
    ppc_fp_available_inline(cpu, 0x8009B248);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 7u, 11u, 27u);   /* fmuls f7, f11, f27 */
    ppc_fp_available_inline(cpu, 0x8009B24C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 26u, 0u);   /* fmuls f0, f26, f0 */
    ppc_fp_available_inline(cpu, 0x8009B250);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[11], cpu->fpr[25], cpu->fpr[10], true, false, false, &r)) cpu->fpr[10] = cpu->ps1[10] = r; }   /* fmadds f10, f11, f25, f10 */
    ppc_fp_available_inline(cpu, 0x8009B254);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[12], cpu->fpr[25], cpu->fpr[9], true, true, false, &r)) cpu->fpr[8] = cpu->ps1[8] = r; }   /* fmsubs f8, f12, f25, f9 */
    ppc_fp_available_inline(cpu, 0x8009B258);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[13], cpu->fpr[7], cpu->fpr[0], true, true, false, &r)) cpu->fpr[0] = cpu->ps1[0] = r; }   /* fmsubs f0, f13, f7, f0 */
    ppc_fp_available_inline(cpu, 0x8009B25C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)228, (f32)cpu->fpr[10]);   /* stfs f10,228(r1) */
    ppc_fp_available_inline(cpu, 0x8009B260);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)216, (f32)cpu->fpr[8]);   /* stfs f8,216(r1) */
    ppc_fp_available_inline(cpu, 0x8009B264);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)224, (f32)cpu->fpr[0]);   /* stfs f0,224(r1) */
    cpu->lr = 0x8009B26Cu;
    return 0x805F99F0u;
}

u32 tls_native_fn_8009B26C(CPUState* cpu) {
    goto label_8009B26C;   /* the region is a graph: enter at the row's pc */
label_8009B26C:;
    goto label_8009B3AC;   /* b 0x8009B3AC */
label_8009B3AC:;
    cpu->gpr[3] = cpu->gpr[1] + 440u;   /* addi r3,r1,440 */
label_8009B3B0:;
    cpu->gpr[4] = cpu->gpr[1] + 312u;   /* addi r4,r1,312 */
label_8009B3B4:;
    cpu->lr = 0x8009B3B8u;   /* continuation of the call at 8009B3B4 */
    return 0x805F9190u;
}

u32 tls_native_fn_8009B310(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x8009B310);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 26u, 30u);   /* fmuls f0, f26, f30 */
    cpu->gpr[3] = cpu->gpr[1] + 36u;   /* addi r3,r1,36 */
    cpu->gpr[4] = cpu->gpr[1] + 24u;   /* addi r4,r1,24 */
    ppc_fp_available_inline(cpu, 0x8009B31C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 31u, 0u);   /* fmuls f1, f31, f0 */
    cpu->lr = 0x8009B324u;
    return 0x8072D210u;
}

u32 tls_native_fn_8009B324(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x8009B324);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 25u, 30u);   /* fmuls f0, f25, f30 */
    cpu->gpr[3] = cpu->gpr[1] + 40u;   /* addi r3,r1,40 */
    cpu->gpr[4] = cpu->gpr[1] + 28u;   /* addi r4,r1,28 */
    ppc_fp_available_inline(cpu, 0x8009B330);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 31u, 0u);   /* fmuls f1, f31, f0 */
    cpu->lr = 0x8009B338u;
    return 0x8072D210u;
}

u32 tls_native_fn_8009B338(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x8009B338);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lfs f26,24(r1) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 200u;   /* addi r3,r1,200 */
    ppc_fp_available_inline(cpu, 0x8009B340);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)32);   /* lfs f12,32(r1) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8009B344);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lfs f9,36(r1) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8009B348);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lfs f11,20(r1) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8009B34C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 7u, 12u, 26u);   /* fmuls f7, f12, f26 */
    ppc_fp_available_inline(cpu, 0x8009B350);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[13] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lfs f13,40(r1) */
    cpu->ps1[13] = cpu->fpr[13];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8009B354);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 12u, 9u);   /* fmuls f0, f12, f9 */
    ppc_fp_available_inline(cpu, 0x8009B358);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 8u, 11u, 9u);   /* fmuls f8, f11, f9 */
    ppc_fp_available_inline(cpu, 0x8009B35C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lfs f27,28(r1) */
    cpu->ps1[27] = cpu->fpr[27];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8009B360);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 7u, 13u, 7u);   /* fmuls f7, f13, f7 */
    ppc_fp_available_inline(cpu, 0x8009B364);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 9u, 9u, 13u);   /* fmuls f9, f9, f13 */
    ppc_fp_available_inline(cpu, 0x8009B368);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 25u, 26u, 27u);   /* fmuls f25, f26, f27 */
    ppc_fp_available_inline(cpu, 0x8009B36C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[27], cpu->fpr[8], cpu->fpr[7], true, false, false, &r)) cpu->fpr[7] = cpu->ps1[7] = r; }   /* fmadds f7, f27, f8, f7 */
    ppc_fp_available_inline(cpu, 0x8009B370);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 10u, 12u, 9u);   /* fmuls f10, f12, f9 */
    ppc_fp_available_inline(cpu, 0x8009B374);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 9u, 11u, 9u);   /* fmuls f9, f11, f9 */
    ppc_fp_available_inline(cpu, 0x8009B378);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)204, (f32)cpu->fpr[7]);   /* stfs f7,204(r1) */
    ppc_fp_available_inline(cpu, 0x8009B37C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 7u, 11u, 26u);   /* fmuls f7, f11, f26 */
    ppc_fp_available_inline(cpu, 0x8009B380);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 27u, 0u);   /* fmuls f0, f27, f0 */
    ppc_fp_available_inline(cpu, 0x8009B384);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[11], cpu->fpr[25], cpu->fpr[10], true, false, false, &r)) cpu->fpr[10] = cpu->ps1[10] = r; }   /* fmadds f10, f11, f25, f10 */
    ppc_fp_available_inline(cpu, 0x8009B388);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[12], cpu->fpr[25], cpu->fpr[9], true, true, false, &r)) cpu->fpr[8] = cpu->ps1[8] = r; }   /* fmsubs f8, f12, f25, f9 */
    ppc_fp_available_inline(cpu, 0x8009B38C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[13], cpu->fpr[7], cpu->fpr[0], true, true, false, &r)) cpu->fpr[0] = cpu->ps1[0] = r; }   /* fmsubs f0, f13, f7, f0 */
    ppc_fp_available_inline(cpu, 0x8009B390);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)212, (f32)cpu->fpr[10]);   /* stfs f10,212(r1) */
    ppc_fp_available_inline(cpu, 0x8009B394);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)200, (f32)cpu->fpr[8]);   /* stfs f8,200(r1) */
    ppc_fp_available_inline(cpu, 0x8009B398);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)208, (f32)cpu->fpr[0]);   /* stfs f0,208(r1) */
    ppc_fp_available_inline(cpu, 0x8009B39C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8009B39Cu);   /* psq_l f1, 0(r3), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009B3A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x8009B3A0u);   /* psq_l f2, 8(r3), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009B3A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[25] + (u32)(s32)0, false, 0u, false, 0x8009B3A4u);   /* psq_st f1, 0(r25), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009B3A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[25] + (u32)(s32)8, false, 0u, false, 0x8009B3A8u);   /* psq_st f2, 8(r25), 0, 0 */
    cpu->gpr[3] = cpu->gpr[1] + 440u;   /* addi r3,r1,440 */
    cpu->gpr[4] = cpu->gpr[1] + 312u;   /* addi r4,r1,312 */
    cpu->lr = 0x8009B3B8u;
    return 0x805F9190u;
}

u32 tls_native_fn_8009B3B8(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x8009B3B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)328);   /* lfs f8,328(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 632u;   /* addi r3,r1,632 */
    ppc_fp_available_inline(cpu, 0x8009B3C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)332);   /* lfs f7,332(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 440u;   /* addi r4,r1,440 */
    ppc_fp_available_inline(cpu, 0x8009B3C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)336);   /* lfs f0,336(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[1] + 584u;   /* addi r5,r1,584 */
    ppc_fp_available_inline(cpu, 0x8009B3D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)452, (f32)cpu->fpr[8]);   /* stfs f8,452(r1) */
    ppc_fp_available_inline(cpu, 0x8009B3D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)468, (f32)cpu->fpr[7]);   /* stfs f7,468(r1) */
    ppc_fp_available_inline(cpu, 0x8009B3D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)484, (f32)cpu->fpr[0]);   /* stfs f0,484(r1) */
    cpu->lr = 0x8009B3E0u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8009B3E0(CPUState* cpu) {
    goto label_8009B3E0;   /* the region is a graph: enter at the row's pc */
label_8009B3E0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[18] + (u32)(s32)0);   /* lwz r0,0(r18) */
label_8009B3E4:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000004u;   /* rlwinm r0,r0,0,29,29 */
label_8009B3E8:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_8009B3EC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B3F8;   /* 4, 2, 0x8009B3F8 */
label_8009B3F0:;
    cpu->gpr[3] = cpu->gpr[18] + 32u;   /* addi r3,r18,32 */
label_8009B3F4:;
    goto label_8009B40C;   /* b 0x8009B40C */
label_8009B3F8:;
    ppc_fp_available_inline(cpu, 0x8009B3F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[19] + (u32)(s32)52, false, 0u, false, 0x8009B3F8u);   /* psq_l f1, 52(r19), 0, 0 */
label_8009B3FC:;
    cpu->gpr[3] = cpu->gpr[1] + 188u;   /* addi r3,r1,188 */
label_8009B400:;
    ppc_fp_available_inline(cpu, 0x8009B400);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[19] + (u32)(s32)60);   /* lfs f2,60(r19) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8009B404:;
    ppc_fp_available_inline(cpu, 0x8009B404);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)196, (f32)cpu->fpr[2]);   /* stfs f2,196(r1) */
label_8009B408:;
    ppc_fp_available_inline(cpu, 0x8009B408);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8009B408u);   /* psq_st f1, 0(r3), 0, 0 */
label_8009B40C:;
    ppc_fp_available_inline(cpu, 0x8009B40C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lfs f2,8(r3) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8009B410:;
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r27, 0 */
label_8009B414:;
    ppc_fp_available_inline(cpu, 0x8009B414);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8009B414u);   /* psq_l f1, 0(r3), 0, 0 */
label_8009B418:;
    cpu->gpr[3] = cpu->gpr[1] + 272u;   /* addi r3,r1,272 */
label_8009B41C:;
    ppc_fp_available_inline(cpu, 0x8009B41C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8009B41Cu);   /* psq_st f1, 0(r3), 0, 0 */
label_8009B420:;
    ppc_fp_available_inline(cpu, 0x8009B420);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)280, (f32)cpu->fpr[2]);   /* stfs f2,280(r1) */
label_8009B424:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B498;   /* 12, 2, 0x8009B498 */
label_8009B428:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lwz r0,4(r27) */
label_8009B42C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000008u;   /* rlwinm r0,r0,0,28,28 */
label_8009B430:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0008 */
label_8009B434:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B458;   /* 4, 2, 0x8009B458 */
label_8009B438:;
    ppc_fp_available_inline(cpu, 0x8009B438);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[19] + (u32)(s32)52, false, 0u, false, 0x8009B438u);   /* psq_l f1, 52(r19), 0, 0 */
label_8009B43C:;
    cpu->gpr[3] = cpu->gpr[1] + 176u;   /* addi r3,r1,176 */
label_8009B440:;
    ppc_fp_available_inline(cpu, 0x8009B440);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[19] + (u32)(s32)60);   /* lfs f2,60(r19) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8009B444:;
    ppc_fp_available_inline(cpu, 0x8009B444);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8009B444u);   /* psq_st f1, 0(r3), 0, 0 */
label_8009B448:;
    cpu->gpr[3] = cpu->gpr[1] + 272u;   /* addi r3,r1,272 */
label_8009B44C:;
    ppc_fp_available_inline(cpu, 0x8009B44C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)184, (f32)cpu->fpr[2]);   /* stfs f2,184(r1) */
label_8009B450:;
    ppc_fp_available_inline(cpu, 0x8009B450);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8009B450u);   /* psq_st f1, 0(r3), 0, 0 */
label_8009B454:;
    ppc_fp_available_inline(cpu, 0x8009B454);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)280, (f32)cpu->fpr[2]);   /* stfs f2,280(r1) */
label_8009B458:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lwz r0,4(r27) */
label_8009B45C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000004u;   /* rlwinm r0,r0,0,29,29 */
label_8009B460:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_8009B464:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B498;   /* 4, 2, 0x8009B498 */
label_8009B468:;
    ppc_fp_available_inline(cpu, 0x8009B468);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)272);   /* lfs f7,272(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_8009B46C:;
    ppc_fp_available_inline(cpu, 0x8009B46C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)32);   /* lfs f0,32(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009B470:;
    ppc_fp_available_inline(cpu, 0x8009B470);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)276);   /* lfs f9,276(r1) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
label_8009B474:;
    ppc_fp_available_inline(cpu, 0x8009B474);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 10u, 7u, 0u);   /* fmuls f10, f7, f0 */
label_8009B478:;
    ppc_fp_available_inline(cpu, 0x8009B478);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)36);   /* lfs f8,36(r27) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
label_8009B47C:;
    ppc_fp_available_inline(cpu, 0x8009B47C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)280);   /* lfs f7,280(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_8009B480:;
    ppc_fp_available_inline(cpu, 0x8009B480);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)40);   /* lfs f0,40(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009B484:;
    ppc_fp_available_inline(cpu, 0x8009B484);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 8u, 9u, 8u);   /* fmuls f8, f9, f8 */
label_8009B488:;
    ppc_fp_available_inline(cpu, 0x8009B488);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)272, (f32)cpu->fpr[10]);   /* stfs f10,272(r1) */
label_8009B48C:;
    ppc_fp_available_inline(cpu, 0x8009B48C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 7u, 0u);   /* fmuls f0, f7, f0 */
label_8009B490:;
    ppc_fp_available_inline(cpu, 0x8009B490);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)276, (f32)cpu->fpr[8]);   /* stfs f8,276(r1) */
label_8009B494:;
    ppc_fp_available_inline(cpu, 0x8009B494);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)280, (f32)cpu->fpr[0]);   /* stfs f0,280(r1) */
label_8009B498:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)24);   /* lwz r0,24(r15) */
label_8009B49C:;
    cpu->gpr[0] = cpu->gpr[0] ? (u32)__builtin_clz(cpu->gpr[0]) : 32u;   /* cntlzw r0, r0 */
label_8009B4A0:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm. r0, r0, 27, 5, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009B4A4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B4C4;   /* 12, 2, 0x8009B4C4 */
label_8009B4A8:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r4,0(r29) */
label_8009B4AC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)4);   /* lwz r3,4(r29) */
label_8009B4B0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r0,8(r29) */
label_8009B4B4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)680, cpu->gpr[4]);   /* stw r4,680(r1) */
label_8009B4B8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)684, cpu->gpr[3]);   /* stw r3,684(r1) */
label_8009B4BC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)688, cpu->gpr[0]);   /* stw r0,688(r1) */
label_8009B4C0:;
    goto label_8009B4DC;   /* b 0x8009B4DC */
label_8009B4C4:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r4,0(r30) */
label_8009B4C8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)4);   /* lwz r3,4(r30) */
label_8009B4CC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)8);   /* lwz r0,8(r30) */
label_8009B4D0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)680, cpu->gpr[4]);   /* stw r4,680(r1) */
label_8009B4D4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)684, cpu->gpr[3]);   /* stw r3,684(r1) */
label_8009B4D8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)688, cpu->gpr[0]);   /* stw r0,688(r1) */
label_8009B4DC:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)680);   /* lwz r5,680(r1) */
label_8009B4E0:;
    cpu->gpr[3] = cpu->gpr[1] + 164u;   /* addi r3,r1,164 */
label_8009B4E4:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)684);   /* lwz r4,684(r1) */
label_8009B4E8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)688);   /* lwz r0,688(r1) */
label_8009B4EC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)164, cpu->gpr[5]);   /* stw r5,164(r1) */
label_8009B4F0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)168, cpu->gpr[4]);   /* stw r4,168(r1) */
label_8009B4F4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)172, cpu->gpr[0]);   /* stw r0,172(r1) */
label_8009B4F8:;
    cpu->lr = 0x8009B4FCu;   /* continuation of the call at 8009B4F8 */
    return 0x80695AD0u;
}

u32 tls_native_fn_8009B4FC(CPUState* cpu) {
    goto label_8009B4FC;   /* the region is a graph: enter at the row's pc */
label_8009B4FC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009B500:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B648;   /* 12, 2, 0x8009B648 */
label_8009B504:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[18] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)72);   /* lwz r18,72(r15) */
label_8009B508:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)68);   /* lwz r3,68(r15) */
label_8009B50C:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[18], 2) & 0xFFFFFFFCu;   /* rlwinm r4, r18, 2, 0, 29 */
label_8009B510:;
    cpu->gpr[0] = cpu->gpr[3] - cpu->gpr[18];   /* subf r0, r18, r3 */
label_8009B514:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_8009B518:;
    { u32 val_a = (u32)(cpu->gpr[18]); u32 val_b = (u32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r18, r3 */
label_8009B51C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8009B648;   /* 4, 0, 0x8009B648 */
label_8009B520:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)64);   /* lwz r3,64(r15) */
label_8009B524:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[4]);   /* lwzx r0, r3, r4 */
label_8009B528:;
    { u32 val_a = (u32)(cpu->gpr[20]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r20, r0 */
label_8009B52C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B63C;   /* 4, 2, 0x8009B63C */
label_8009B530:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)120, cpu->gpr[28]);   /* stw r28,120(r1) */
label_8009B534:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)124, cpu->gpr[25]);   /* stw r25,124(r1) */
label_8009B538:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)24);   /* lwz r0,24(r15) */
label_8009B53C:;
    cpu->gpr[0] = cpu->gpr[0] ? (u32)__builtin_clz(cpu->gpr[0]) : 32u;   /* cntlzw r0, r0 */
label_8009B540:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm. r0, r0, 27, 5, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009B544:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B610;   /* 12, 2, 0x8009B610 */
label_8009B548:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)704);   /* lwz r0,704(r1) */
label_8009B54C:;
    cpu->gpr[3] = 0x80770000u;   /* lis r3,-32649 */
label_8009B550:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)140, cpu->gpr[0]);   /* stw r0,140(r1) */
label_8009B554:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8009B558:;
    cpu->gpr[3] = cpu->gpr[3] + 23496u;   /* addi r3,r3,23496 */
label_8009B55C:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)16, (u8)cpu->gpr[0]);   /* stb r0,16(r1) */
label_8009B560:;
    cpu->lr = 0x8009B564u;   /* continuation of the call at 8009B560 */
    return 0x8069533Cu;
label_8009B610:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)24);   /* lwz r6,24(r15) */
label_8009B614:;
    cpu->gpr[5] = cpu->gpr[19];   /* or r5, r19, r19 */
label_8009B618:;
    cpu->gpr[3] = cpu->gpr[15] + 28u;   /* addi r3,r15,28 */
label_8009B61C:;
    cpu->gpr[4] = cpu->gpr[1] + 584u;   /* addi r4,r1,584 */
label_8009B620:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)4);   /* lwz r12,4(r6) */
label_8009B624:;
    cpu->gpr[6] = cpu->gpr[1] + 120u;   /* addi r6,r1,120 */
label_8009B628:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_8009B62C:;
    cpu->lr = 0x8009B630u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_8009B63C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 4u;   /* addi r4,r4,4 */
label_8009B640:;
    cpu->gpr[18] = cpu->gpr[18] + 1u;   /* addi r18,r18,1 */
label_8009B644:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009B520u;   /* loop yield: hand the head back */
        goto label_8009B520;
    }   /* 16, 0, 0x8009B520 */
label_8009B648:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009B648);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)272);   /* lfs f0,272(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009B64C:;
    cpu->gpr[18] = 0u;   /* li r18,0 */
label_8009B650:;
    ppc_fp_available_inline(cpu, 0x8009B650);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[28], cpu->fpr[0], false);   /* fcmpu cr0, f28, f0 */
label_8009B654:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B670;   /* 4, 2, 0x8009B670 */
label_8009B658:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009B658);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)276);   /* lfs f0,276(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009B65C:;
    ppc_fp_available_inline(cpu, 0x8009B65C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[28], cpu->fpr[0], false);   /* fcmpu cr0, f28, f0 */
label_8009B660:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B670;   /* 4, 2, 0x8009B670 */
label_8009B664:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009B664);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)280);   /* lfs f0,280(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009B668:;
    ppc_fp_available_inline(cpu, 0x8009B668);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[28], cpu->fpr[0], false);   /* fcmpu cr0, f28, f0 */
label_8009B66C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B708;   /* 12, 2, 0x8009B708 */
label_8009B670:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009B670);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)272);   /* lfs f1,272(r1) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8009B674:;
    cpu->gpr[3] = cpu->gpr[1] + 392u;   /* addi r3,r1,392 */
label_8009B678:;
    ppc_fp_available_inline(cpu, 0x8009B678);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)276);   /* lfs f2,276(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8009B67C:;
    ppc_fp_available_inline(cpu, 0x8009B67C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)280);   /* lfs f3,280(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8009B680:;
    cpu->lr = 0x8009B684u;   /* continuation of the call at 8009B680 */
    return 0x805F9160u;
label_8009B708:;
    cpu->downcount -= 17u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[20] * 48);   /* mulli r0, r20, 48 */
label_8009B70C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)4);   /* lwz r3,4(r15) */
label_8009B710:;
    ppc_fp_available_inline(cpu, 0x8009B710);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[21] + (u32)(s32)8, false, 0u, false, 0x8009B710u);   /* psq_l f2, 8(r21), 0, 0 */
label_8009B714:;
    ppc_fp_available_inline(cpu, 0x8009B714);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[21] + (u32)(s32)16, false, 0u, false, 0x8009B714u);   /* psq_l f3, 16(r21), 0, 0 */
label_8009B718:;
    ppc_fp_available_inline(cpu, 0x8009B718);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[21] + (u32)(s32)24, false, 0u, false, 0x8009B718u);   /* psq_l f4, 24(r21), 0, 0 */
label_8009B71C:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
label_8009B720:;
    ppc_fp_available_inline(cpu, 0x8009B720);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[21] + (u32)(s32)32, false, 0u, false, 0x8009B720u);   /* psq_l f5, 32(r21), 0, 0 */
label_8009B724:;
    ppc_fp_available_inline(cpu, 0x8009B724);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[21] + (u32)(s32)40, false, 0u, false, 0x8009B724u);   /* psq_l f6, 40(r21), 0, 0 */
label_8009B728:;
    ppc_fp_available_inline(cpu, 0x8009B728);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[21] + (u32)(s32)0, false, 0u, false, 0x8009B728u);   /* psq_l f1, 0(r21), 0, 0 */
label_8009B72C:;
    ppc_fp_available_inline(cpu, 0x8009B72C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8009B72Cu);   /* psq_st f1, 0(r3), 0, 0 */
label_8009B730:;
    ppc_fp_available_inline(cpu, 0x8009B730);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x8009B730u);   /* psq_st f2, 8(r3), 0, 0 */
label_8009B734:;
    ppc_fp_available_inline(cpu, 0x8009B734);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x8009B734u);   /* psq_st f3, 16(r3), 0, 0 */
label_8009B738:;
    ppc_fp_available_inline(cpu, 0x8009B738);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x8009B738u);   /* psq_st f4, 24(r3), 0, 0 */
label_8009B73C:;
    ppc_fp_available_inline(cpu, 0x8009B73C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x8009B73Cu);   /* psq_st f5, 32(r3), 0, 0 */
label_8009B740:;
    ppc_fp_available_inline(cpu, 0x8009B740);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x8009B740u);   /* psq_st f6, 40(r3), 0, 0 */
label_8009B744:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)44);   /* lwz r0,44(r15) */
label_8009B748:;
    cpu->gpr[0] = cpu->gpr[0] ? (u32)__builtin_clz(cpu->gpr[0]) : 32u;   /* cntlzw r0, r0 */
label_8009B74C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm. r0, r0, 27, 5, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009B750:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B770;   /* 12, 2, 0x8009B770 */
label_8009B754:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r4,0(r29) */
label_8009B758:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)4);   /* lwz r3,4(r29) */
label_8009B75C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r0,8(r29) */
label_8009B760:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)692, cpu->gpr[4]);   /* stw r4,692(r1) */
label_8009B764:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)696, cpu->gpr[3]);   /* stw r3,696(r1) */
label_8009B768:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)700, cpu->gpr[0]);   /* stw r0,700(r1) */
label_8009B76C:;
    goto label_8009B788;   /* b 0x8009B788 */
label_8009B770:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r4,0(r31) */
label_8009B774:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r3,4(r31) */
label_8009B778:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)8);   /* lwz r0,8(r31) */
label_8009B77C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)692, cpu->gpr[4]);   /* stw r4,692(r1) */
label_8009B780:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)696, cpu->gpr[3]);   /* stw r3,696(r1) */
label_8009B784:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)700, cpu->gpr[0]);   /* stw r0,700(r1) */
label_8009B788:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)692);   /* lwz r5,692(r1) */
label_8009B78C:;
    cpu->gpr[3] = cpu->gpr[1] + 152u;   /* addi r3,r1,152 */
label_8009B790:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)696);   /* lwz r4,696(r1) */
label_8009B794:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)700);   /* lwz r0,700(r1) */
label_8009B798:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)152, cpu->gpr[5]);   /* stw r5,152(r1) */
label_8009B79C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)156, cpu->gpr[4]);   /* stw r4,156(r1) */
label_8009B7A0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)160, cpu->gpr[0]);   /* stw r0,160(r1) */
label_8009B7A4:;
    cpu->lr = 0x8009B7A8u;   /* continuation of the call at 8009B7A4 */
    return 0x80695AD0u;
}

u32 tls_native_fn_8009B564(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[3] + 1u;   /* addi r3,r3,1 */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r3, 1, 0, 30 */
    cpu->gpr[3] = cpu->gpr[0] - cpu->gpr[3];   /* subf r3, r3, r0 */
    cpu->lr = 0x8009B574u;
    return 0x80084A78u;
}

u32 tls_native_fn_8009B574(CPUState* cpu) {
    cpu->gpr[0] = cpu->gpr[1] + 16u;   /* addi r0,r1,16 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)144, cpu->gpr[3]);   /* stw r3,144(r1) */
    cpu->gpr[27] = cpu->gpr[3];   /* or r27, r3, r3 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)104, cpu->gpr[3]);   /* stw r3,104(r1) */
    cpu->gpr[3] = 16u;   /* li r3,16 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)108, cpu->gpr[0]);   /* stw r0,108(r1) */
    cpu->lr = 0x8009B590u;
    return 0x800844D8u;
}

u32 tls_native_fn_8009B590(CPUState* cpu) {
    goto label_8009B590;   /* the region is a graph: enter at the row's pc */
label_8009B590:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009B594:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B5B4;   /* 12, 2, 0x8009B5B4 */
label_8009B598:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8009B59C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r3) */
label_8009B5A0:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8009B5A4:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r3) */
label_8009B5A8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)708);   /* lwz r0,708(r1) */
label_8009B5AC:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r3) */
label_8009B5B0:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)12, cpu->gpr[27]);   /* stw r27,12(r3) */
label_8009B5B4:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8009B5B8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)148, cpu->gpr[3]);   /* stw r3,148(r1) */
label_8009B5BC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)104, cpu->gpr[0]);   /* stw r0,104(r1) */
label_8009B5C0:;
    goto label_8009B5C8;   /* b 0x8009B5C8 */
label_8009B5C8:;
    cpu->gpr[4] = 0x80770000u;   /* lis r4,-32649 */
label_8009B5CC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lwz r3,144(r1) */
label_8009B5D0:;
    cpu->gpr[4] = cpu->gpr[4] + 23496u;   /* addi r4,r4,23496 */
label_8009B5D4:;
    cpu->lr = 0x8009B5D8u;   /* continuation of the call at 8009B5D4 */
    return 0x806822ACu;
}

u32 tls_native_fn_8009B5C8(CPUState* cpu) {
    cpu->gpr[4] = 0x80770000u;   /* lis r4,-32649 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lwz r3,144(r1) */
    cpu->gpr[4] = cpu->gpr[4] + 23496u;   /* addi r4,r4,23496 */
    cpu->lr = 0x8009B5D8u;
    return 0x806822ACu;
}

u32 tls_native_fn_8009B5D8(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)712);   /* lwz r0,712(r1) */
    cpu->gpr[3] = cpu->gpr[1] + 140u;   /* addi r3,r1,140 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)140, cpu->gpr[0]);   /* stw r0,140(r1) */
    cpu->lr = 0x8009B5E8u;
    return 0x800DCA6Cu;
}

u32 tls_native_fn_8009B5E8(CPUState* cpu) {
    goto label_8009B5E8;   /* the region is a graph: enter at the row's pc */
label_8009B5E8:;
    { u64 tls_res = (u64)cpu->gpr[1] + (u64)(u32)(s32)140u;
      cpu->gpr[0] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r0, r1, 140 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009B5EC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B610;   /* 12, 2, 0x8009B610 */
label_8009B5F0:;
    cpu->gpr[3] = cpu->gpr[0];   /* or r3, r0, r0 */
label_8009B5F4:;
    { u64 tls_res = (u64)cpu->gpr[3] + (u64)(u32)(s32)4u;
      cpu->gpr[3] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r3, r3, 4 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[3]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009B5F8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B610;   /* 12, 2, 0x8009B610 */
label_8009B5FC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B610;   /* 12, 2, 0x8009B610 */
label_8009B600:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r3,4(r3) */
label_8009B604:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009B608:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B610;   /* 12, 2, 0x8009B610 */
label_8009B60C:;
    cpu->lr = 0x8009B610u;   /* continuation of the call at 8009B60C */
    return 0x806952C4u;
label_8009B610:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)24);   /* lwz r6,24(r15) */
label_8009B614:;
    cpu->gpr[5] = cpu->gpr[19];   /* or r5, r19, r19 */
label_8009B618:;
    cpu->gpr[3] = cpu->gpr[15] + 28u;   /* addi r3,r15,28 */
label_8009B61C:;
    cpu->gpr[4] = cpu->gpr[1] + 584u;   /* addi r4,r1,584 */
label_8009B620:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)4);   /* lwz r12,4(r6) */
label_8009B624:;
    cpu->gpr[6] = cpu->gpr[1] + 120u;   /* addi r6,r1,120 */
label_8009B628:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_8009B62C:;
    cpu->lr = 0x8009B630u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
}

u32 tls_native_fn_8009B610(CPUState* cpu) {
    goto label_8009B610;   /* the region is a graph: enter at the row's pc */
label_8009B610:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)24);   /* lwz r6,24(r15) */
label_8009B614:;
    cpu->gpr[5] = cpu->gpr[19];   /* or r5, r19, r19 */
label_8009B618:;
    cpu->gpr[3] = cpu->gpr[15] + 28u;   /* addi r3,r15,28 */
label_8009B61C:;
    cpu->gpr[4] = cpu->gpr[1] + 584u;   /* addi r4,r1,584 */
label_8009B620:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)4);   /* lwz r12,4(r6) */
label_8009B624:;
    cpu->gpr[6] = cpu->gpr[1] + 120u;   /* addi r6,r1,120 */
label_8009B628:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_8009B62C:;
    cpu->lr = 0x8009B630u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
}

u32 tls_native_fn_8009B684(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x8009B684);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[23] + (u32)(s32)0, false, 0u, false, 0x8009B684u);   /* psq_l f1, 0(r23), 0, 0 */
    cpu->gpr[18] = cpu->gpr[24];   /* or r18, r24, r24 */
    ppc_fp_available_inline(cpu, 0x8009B68C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[23] + (u32)(s32)8, false, 0u, false, 0x8009B68Cu);   /* psq_l f2, 8(r23), 0, 0 */
    cpu->gpr[4] = cpu->gpr[24];   /* or r4, r24, r24 */
    ppc_fp_available_inline(cpu, 0x8009B694);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[23] + (u32)(s32)16, false, 0u, false, 0x8009B694u);   /* psq_l f3, 16(r23), 0, 0 */
    cpu->gpr[3] = cpu->gpr[1] + 584u;   /* addi r3,r1,584 */
    ppc_fp_available_inline(cpu, 0x8009B69C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[23] + (u32)(s32)24, false, 0u, false, 0x8009B69Cu);   /* psq_l f4, 24(r23), 0, 0 */
    cpu->gpr[5] = cpu->gpr[1] + 344u;   /* addi r5,r1,344 */
    ppc_fp_available_inline(cpu, 0x8009B6A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[23] + (u32)(s32)32, false, 0u, false, 0x8009B6A4u);   /* psq_l f5, 32(r23), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009B6A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[23] + (u32)(s32)40, false, 0u, false, 0x8009B6A8u);   /* psq_l f6, 40(r23), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009B6AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[24] + (u32)(s32)0, false, 0u, false, 0x8009B6ACu);   /* psq_st f1, 0(r24), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009B6B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[24] + (u32)(s32)8, false, 0u, false, 0x8009B6B0u);   /* psq_st f2, 8(r24), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009B6B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[24] + (u32)(s32)16, false, 0u, false, 0x8009B6B4u);   /* psq_st f3, 16(r24), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009B6B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[24] + (u32)(s32)24, false, 0u, false, 0x8009B6B8u);   /* psq_st f4, 24(r24), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009B6BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[24] + (u32)(s32)32, false, 0u, false, 0x8009B6BCu);   /* psq_st f5, 32(r24), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009B6C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[24] + (u32)(s32)40, false, 0u, false, 0x8009B6C0u);   /* psq_st f6, 40(r24), 0, 0 */
    cpu->lr = 0x8009B6C8u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8009B6C8(CPUState* cpu) {
    goto label_8009B6C8;   /* the region is a graph: enter at the row's pc */
label_8009B6C8:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[20] * 48);   /* mulli r0, r20, 48 */
label_8009B6CC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)4);   /* lwz r3,4(r15) */
label_8009B6D0:;
    ppc_fp_available_inline(cpu, 0x8009B6D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[22] + (u32)(s32)8, false, 0u, false, 0x8009B6D0u);   /* psq_l f2, 8(r22), 0, 0 */
label_8009B6D4:;
    ppc_fp_available_inline(cpu, 0x8009B6D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[22] + (u32)(s32)16, false, 0u, false, 0x8009B6D4u);   /* psq_l f3, 16(r22), 0, 0 */
label_8009B6D8:;
    ppc_fp_available_inline(cpu, 0x8009B6D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[22] + (u32)(s32)24, false, 0u, false, 0x8009B6D8u);   /* psq_l f4, 24(r22), 0, 0 */
label_8009B6DC:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
label_8009B6E0:;
    ppc_fp_available_inline(cpu, 0x8009B6E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[22] + (u32)(s32)32, false, 0u, false, 0x8009B6E0u);   /* psq_l f5, 32(r22), 0, 0 */
label_8009B6E4:;
    ppc_fp_available_inline(cpu, 0x8009B6E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[22] + (u32)(s32)40, false, 0u, false, 0x8009B6E4u);   /* psq_l f6, 40(r22), 0, 0 */
label_8009B6E8:;
    ppc_fp_available_inline(cpu, 0x8009B6E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[22] + (u32)(s32)0, false, 0u, false, 0x8009B6E8u);   /* psq_l f1, 0(r22), 0, 0 */
label_8009B6EC:;
    ppc_fp_available_inline(cpu, 0x8009B6EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8009B6ECu);   /* psq_st f1, 0(r3), 0, 0 */
label_8009B6F0:;
    ppc_fp_available_inline(cpu, 0x8009B6F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x8009B6F0u);   /* psq_st f2, 8(r3), 0, 0 */
label_8009B6F4:;
    ppc_fp_available_inline(cpu, 0x8009B6F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x8009B6F4u);   /* psq_st f3, 16(r3), 0, 0 */
label_8009B6F8:;
    ppc_fp_available_inline(cpu, 0x8009B6F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x8009B6F8u);   /* psq_st f4, 24(r3), 0, 0 */
label_8009B6FC:;
    ppc_fp_available_inline(cpu, 0x8009B6FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x8009B6FCu);   /* psq_st f5, 32(r3), 0, 0 */
label_8009B700:;
    ppc_fp_available_inline(cpu, 0x8009B700);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x8009B700u);   /* psq_st f6, 40(r3), 0, 0 */
label_8009B704:;
    goto label_8009B744;   /* b 0x8009B744 */
label_8009B744:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)44);   /* lwz r0,44(r15) */
label_8009B748:;
    cpu->gpr[0] = cpu->gpr[0] ? (u32)__builtin_clz(cpu->gpr[0]) : 32u;   /* cntlzw r0, r0 */
label_8009B74C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm. r0, r0, 27, 5, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009B750:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B770;   /* 12, 2, 0x8009B770 */
label_8009B754:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r4,0(r29) */
label_8009B758:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)4);   /* lwz r3,4(r29) */
label_8009B75C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r0,8(r29) */
label_8009B760:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)692, cpu->gpr[4]);   /* stw r4,692(r1) */
label_8009B764:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)696, cpu->gpr[3]);   /* stw r3,696(r1) */
label_8009B768:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)700, cpu->gpr[0]);   /* stw r0,700(r1) */
label_8009B76C:;
    goto label_8009B788;   /* b 0x8009B788 */
label_8009B770:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r4,0(r31) */
label_8009B774:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r3,4(r31) */
label_8009B778:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)8);   /* lwz r0,8(r31) */
label_8009B77C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)692, cpu->gpr[4]);   /* stw r4,692(r1) */
label_8009B780:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)696, cpu->gpr[3]);   /* stw r3,696(r1) */
label_8009B784:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)700, cpu->gpr[0]);   /* stw r0,700(r1) */
label_8009B788:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)692);   /* lwz r5,692(r1) */
label_8009B78C:;
    cpu->gpr[3] = cpu->gpr[1] + 152u;   /* addi r3,r1,152 */
label_8009B790:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)696);   /* lwz r4,696(r1) */
label_8009B794:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)700);   /* lwz r0,700(r1) */
label_8009B798:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)152, cpu->gpr[5]);   /* stw r5,152(r1) */
label_8009B79C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)156, cpu->gpr[4]);   /* stw r4,156(r1) */
label_8009B7A0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)160, cpu->gpr[0]);   /* stw r0,160(r1) */
label_8009B7A4:;
    cpu->lr = 0x8009B7A8u;   /* continuation of the call at 8009B7A4 */
    return 0x80695AD0u;
}

u32 tls_native_fn_8009B7A8(CPUState* cpu) {
    goto label_8009B7A8;   /* the region is a graph: enter at the row's pc */
label_8009ADA4:;
    cpu->downcount -= 19u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-912; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -912(r1) */
label_8009ADA8:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8009ADAC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)916, cpu->gpr[0]);   /* stw r0,916(r1) */
label_8009ADB0:;
    cpu->gpr[11] = cpu->gpr[1] + 800u;   /* addi r11,r1,800 */
label_8009ADB4:;
    ppc_fp_available_inline(cpu, 0x8009ADB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)896, cpu->fpr[31]);   /* stfd f31,896(r1) */
label_8009ADB8:;
    ppc_fp_available_inline(cpu, 0x8009ADB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)904, false, 0u, false, 0x8009ADB8u);   /* psq_st f31, 904(r1), 0, 0 */
label_8009ADBC:;
    ppc_fp_available_inline(cpu, 0x8009ADBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)880, cpu->fpr[30]);   /* stfd f30,880(r1) */
label_8009ADC0:;
    ppc_fp_available_inline(cpu, 0x8009ADC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)888, false, 0u, false, 0x8009ADC0u);   /* psq_st f30, 888(r1), 0, 0 */
label_8009ADC4:;
    ppc_fp_available_inline(cpu, 0x8009ADC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)864, cpu->fpr[29]);   /* stfd f29,864(r1) */
label_8009ADC8:;
    ppc_fp_available_inline(cpu, 0x8009ADC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)872, false, 0u, false, 0x8009ADC8u);   /* psq_st f29, 872(r1), 0, 0 */
label_8009ADCC:;
    ppc_fp_available_inline(cpu, 0x8009ADCC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)848, cpu->fpr[28]);   /* stfd f28,848(r1) */
label_8009ADD0:;
    ppc_fp_available_inline(cpu, 0x8009ADD0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)856, false, 0u, false, 0x8009ADD0u);   /* psq_st f28, 856(r1), 0, 0 */
label_8009ADD4:;
    ppc_fp_available_inline(cpu, 0x8009ADD4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)832, cpu->fpr[27]);   /* stfd f27,832(r1) */
label_8009ADD8:;
    ppc_fp_available_inline(cpu, 0x8009ADD8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)840, false, 0u, false, 0x8009ADD8u);   /* psq_st f27, 840(r1), 0, 0 */
label_8009ADDC:;
    ppc_fp_available_inline(cpu, 0x8009ADDC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)816, cpu->fpr[26]);   /* stfd f26,816(r1) */
label_8009ADE0:;
    ppc_fp_available_inline(cpu, 0x8009ADE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)824, false, 0u, false, 0x8009ADE0u);   /* psq_st f26, 824(r1), 0, 0 */
label_8009ADE4:;
    ppc_fp_available_inline(cpu, 0x8009ADE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)800, cpu->fpr[25]);   /* stfd f25,800(r1) */
label_8009ADE8:;
    ppc_fp_available_inline(cpu, 0x8009ADE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)808, false, 0u, false, 0x8009ADE8u);   /* psq_st f25, 808(r1), 0, 0 */
label_8009ADEC:;
    cpu->lr = 0x8009ADF0u;   /* continuation of the call at 8009ADEC */
    return 0x80695E78u;
label_8009AE88:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)0);   /* lwz r3,0(r15) */
label_8009AE8C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r4, 2, 0, 29 */
label_8009AE90:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)8);   /* lwz r4,8(r15) */
label_8009AE94:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r3,72(r3) */
label_8009AE98:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_8009AE9C:;
    cpu->gpr[19] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lwzx r19, r3, r0 */
label_8009AEA0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009AEB4;   /* 12, 2, 0x8009AEB4 */
label_8009AEA4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[19] + (u32)(s32)24);   /* lwz r0,24(r19) */
label_8009AEA8:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_8009AEAC:;
    cpu->gpr[20] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[0]);   /* lwzx r20, r4, r0 */
label_8009AEB0:;
    goto label_8009AEB8;   /* b 0x8009AEB8 */
label_8009AEB4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[20] = mem_read32(cpu, cpu->gpr[19] + (u32)(s32)24);   /* lwz r20,24(r19) */
label_8009AEB8:;
    cpu->downcount -= 20u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009AEB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[16] + (u32)(s32)0, false, 0u, false, 0x8009AEB8u);   /* psq_l f1, 0(r16), 0, 0 */
label_8009AEBC:;
    cpu->gpr[3] = (u32)((s32)cpu->gpr[20] * 44);   /* mulli r3, r20, 44 */
label_8009AEC0:;
    ppc_fp_available_inline(cpu, 0x8009AEC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[16] + (u32)(s32)8, false, 0u, false, 0x8009AEC0u);   /* psq_l f2, 8(r16), 0, 0 */
label_8009AEC4:;
    ppc_fp_available_inline(cpu, 0x8009AEC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[16] + (u32)(s32)16, false, 0u, false, 0x8009AEC4u);   /* psq_l f3, 16(r16), 0, 0 */
label_8009AEC8:;
    ppc_fp_available_inline(cpu, 0x8009AEC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[16] + (u32)(s32)24, false, 0u, false, 0x8009AEC8u);   /* psq_l f4, 24(r16), 0, 0 */
label_8009AECC:;
    ppc_fp_available_inline(cpu, 0x8009AECC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[16] + (u32)(s32)32, false, 0u, false, 0x8009AECCu);   /* psq_l f5, 32(r16), 0, 0 */
label_8009AED0:;
    ppc_fp_available_inline(cpu, 0x8009AED0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[16] + (u32)(s32)40, false, 0u, false, 0x8009AED0u);   /* psq_l f6, 40(r16), 0, 0 */
label_8009AED4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r0,8(r1) */
label_8009AED8:;
    ppc_fp_available_inline(cpu, 0x8009AED8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x8009AED8u);   /* psq_st f1, 0(r28), 0, 0 */
label_8009AEDC:;
    cpu->gpr[18] = cpu->gpr[0] + cpu->gpr[3];   /* add r18, r0, r3 */
label_8009AEE0:;
    ppc_fp_available_inline(cpu, 0x8009AEE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[28] + (u32)(s32)8, false, 0u, false, 0x8009AEE0u);   /* psq_st f2, 8(r28), 0, 0 */
label_8009AEE4:;
    ppc_fp_available_inline(cpu, 0x8009AEE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[28] + (u32)(s32)16, false, 0u, false, 0x8009AEE4u);   /* psq_st f3, 16(r28), 0, 0 */
label_8009AEE8:;
    ppc_fp_available_inline(cpu, 0x8009AEE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[28] + (u32)(s32)24, false, 0u, false, 0x8009AEE8u);   /* psq_st f4, 24(r28), 0, 0 */
label_8009AEEC:;
    ppc_fp_available_inline(cpu, 0x8009AEEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[28] + (u32)(s32)32, false, 0u, false, 0x8009AEECu);   /* psq_st f5, 32(r28), 0, 0 */
label_8009AEF0:;
    ppc_fp_available_inline(cpu, 0x8009AEF0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[28] + (u32)(s32)40, false, 0u, false, 0x8009AEF0u);   /* psq_st f6, 40(r28), 0, 0 */
label_8009AEF4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)20);   /* lwz r0,20(r15) */
label_8009AEF8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009AEFC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009AF24;   /* 12, 2, 0x8009AF24 */
label_8009AF00:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)12);   /* lwz r3,12(r15) */
label_8009AF04:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[20], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r20, 1, 0, 30 */
label_8009AF08:;
    cpu->gpr[0] = (u32)(s32)(s16)mem_read16(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lhax r0, r3, r0 */
label_8009AF0C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4294967295u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, -1 */
label_8009AF10:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009AF24;   /* 12, 2, 0x8009AF24 */
label_8009AF14:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 44);   /* mulli r0, r0, 44 */
label_8009AF18:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)16);   /* lwz r3,16(r15) */
label_8009AF1C:;
    cpu->gpr[27] = cpu->gpr[3] + cpu->gpr[0];   /* add r27, r3, r0 */
label_8009AF20:;
    goto label_8009AF28;   /* b 0x8009AF28 */
label_8009AF24:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[27] = 0u;   /* li r27,0 */
label_8009AF28:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[18] + (u32)(s32)0);   /* lwz r0,0(r18) */
label_8009AF2C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000001u;   /* rlwinm r0,r0,0,31,31 */
label_8009AF30:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0001 */
label_8009AF34:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009AF40;   /* 4, 2, 0x8009AF40 */
label_8009AF38:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[18] + 4u;   /* addi r3,r18,4 */
label_8009AF3C:;
    goto label_8009AF54;   /* b 0x8009AF54 */
label_8009AF40:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009AF40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[19] + (u32)(s32)76, false, 0u, false, 0x8009AF40u);   /* psq_l f1, 76(r19), 0, 0 */
label_8009AF44:;
    cpu->gpr[3] = cpu->gpr[1] + 260u;   /* addi r3,r1,260 */
label_8009AF48:;
    ppc_fp_available_inline(cpu, 0x8009AF48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[19] + (u32)(s32)84);   /* lfs f2,84(r19) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8009AF4C:;
    ppc_fp_available_inline(cpu, 0x8009AF4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)268, (f32)cpu->fpr[2]);   /* stfs f2,268(r1) */
label_8009AF50:;
    ppc_fp_available_inline(cpu, 0x8009AF50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8009AF50u);   /* psq_st f1, 0(r3), 0, 0 */
label_8009AF54:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009AF54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8009AF54u);   /* psq_l f1, 0(r3), 0, 0 */
label_8009AF58:;
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r27, 0 */
label_8009AF5C:;
    ppc_fp_available_inline(cpu, 0x8009AF5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lfs f2,8(r3) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8009AF60:;
    cpu->gpr[3] = cpu->gpr[1] + 328u;   /* addi r3,r1,328 */
label_8009AF64:;
    ppc_fp_available_inline(cpu, 0x8009AF64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)336, (f32)cpu->fpr[2]);   /* stfs f2,336(r1) */
label_8009AF68:;
    ppc_fp_available_inline(cpu, 0x8009AF68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8009AF68u);   /* psq_st f1, 0(r3), 0, 0 */
label_8009AF6C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009AFE0;   /* 12, 2, 0x8009AFE0 */
label_8009AF70:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lwz r3,4(r27) */
label_8009AF74:;
    cpu->gpr[0] = cpu->gpr[3] & 0x00000008u;   /* rlwinm r0,r3,0,28,28 */
label_8009AF78:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0008 */
label_8009AF7C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009AFA4;   /* 4, 2, 0x8009AFA4 */
label_8009AF80:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009AF80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[19] + (u32)(s32)84);   /* lfs f2,84(r19) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8009AF84:;
    cpu->gpr[3] = cpu->gpr[1] + 248u;   /* addi r3,r1,248 */
label_8009AF88:;
    ppc_fp_available_inline(cpu, 0x8009AF88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[19] + (u32)(s32)76, false, 0u, false, 0x8009AF88u);   /* psq_l f1, 76(r19), 0, 0 */
label_8009AF8C:;
    ppc_fp_available_inline(cpu, 0x8009AF8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8009AF8Cu);   /* psq_st f1, 0(r3), 0, 0 */
label_8009AF90:;
    cpu->gpr[3] = cpu->gpr[1] + 328u;   /* addi r3,r1,328 */
label_8009AF94:;
    ppc_fp_available_inline(cpu, 0x8009AF94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)256, (f32)cpu->fpr[2]);   /* stfs f2,256(r1) */
label_8009AF98:;
    ppc_fp_available_inline(cpu, 0x8009AF98);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8009AF98u);   /* psq_st f1, 0(r3), 0, 0 */
label_8009AF9C:;
    ppc_fp_available_inline(cpu, 0x8009AF9C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)336, (f32)cpu->fpr[2]);   /* stfs f2,336(r1) */
label_8009AFA0:;
    goto label_8009AFE0;   /* b 0x8009AFE0 */
label_8009AFA4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] & 0x00000001u;   /* rlwinm r0,r3,0,31,31 */
label_8009AFA8:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0001 */
label_8009AFAC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009AFE0;   /* 4, 2, 0x8009AFE0 */
label_8009AFB0:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009AFB0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)328);   /* lfs f9,328(r1) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
label_8009AFB4:;
    ppc_fp_available_inline(cpu, 0x8009AFB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 7u, 2u);   /* frsp f7, f2 */
label_8009AFB8:;
    ppc_fp_available_inline(cpu, 0x8009AFB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lfs f0,8(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009AFBC:;
    ppc_fp_available_inline(cpu, 0x8009AFBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)332);   /* lfs f8,332(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
label_8009AFC0:;
    ppc_fp_available_inline(cpu, 0x8009AFC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 9u, 0u);   /* fadds f0, f9, f0 */
label_8009AFC4:;
    ppc_fp_available_inline(cpu, 0x8009AFC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)328, (f32)cpu->fpr[0]);   /* stfs f0,328(r1) */
label_8009AFC8:;
    ppc_fp_available_inline(cpu, 0x8009AFC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)12);   /* lfs f0,12(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009AFCC:;
    ppc_fp_available_inline(cpu, 0x8009AFCC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 8u, 0u);   /* fadds f0, f8, f0 */
label_8009AFD0:;
    ppc_fp_available_inline(cpu, 0x8009AFD0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)332, (f32)cpu->fpr[0]);   /* stfs f0,332(r1) */
label_8009AFD4:;
    ppc_fp_available_inline(cpu, 0x8009AFD4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)16);   /* lfs f0,16(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009AFD8:;
    ppc_fp_available_inline(cpu, 0x8009AFD8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 7u, 0u);   /* fadds f0, f7, f0 */
label_8009AFDC:;
    ppc_fp_available_inline(cpu, 0x8009AFDC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)336, (f32)cpu->fpr[0]);   /* stfs f0,336(r1) */
label_8009AFE0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[19] + (u32)(s32)48);   /* lwz r0,48(r19) */
label_8009AFE4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009AFE8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B038;   /* 4, 2, 0x8009B038 */
label_8009AFEC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[17]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r17, 0 */
label_8009AFF0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B050;   /* 12, 2, 0x8009B050 */
label_8009AFF4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[17];   /* or r4, r17, r17 */
label_8009AFF8:;
    cpu->gpr[3] = cpu->gpr[1] + 632u;   /* addi r3,r1,632 */
label_8009AFFC:;
    cpu->gpr[5] = cpu->gpr[1] + 488u;   /* addi r5,r1,488 */
label_8009B000:;
    cpu->lr = 0x8009B004u;   /* continuation of the call at 8009B000 */
    return 0x805F89F0u;
label_8009B038:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[17]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r17, 0 */
label_8009B03C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B050;   /* 12, 2, 0x8009B050 */
label_8009B040:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[1] + 328u;   /* addi r4,r1,328 */
label_8009B044:;
    cpu->gpr[3] = cpu->gpr[17];   /* or r3, r17, r17 */
label_8009B048:;
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
label_8009B04C:;
    cpu->lr = 0x8009B050u;   /* continuation of the call at 8009B04C */
    return 0x805F93C0u;
label_8009B050:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r27, 0 */
label_8009B054:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B270;   /* 12, 2, 0x8009B270 */
label_8009B058:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[18] + (u32)(s32)0);   /* lwz r0,0(r18) */
label_8009B05C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm r0,r0,0,30,30 */
label_8009B060:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_8009B064:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B08C;   /* 4, 2, 0x8009B08C */
label_8009B068:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lwz r0,4(r27) */
label_8009B06C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000008u;   /* rlwinm r0,r0,0,28,28 */
label_8009B070:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0008 */
label_8009B074:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B08C;   /* 12, 2, 0x8009B08C */
label_8009B078:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009B078);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[18] + (u32)(s32)16, false, 0u, false, 0x8009B078u);   /* psq_l f1, 16(r18), 0, 0 */
label_8009B07C:;
    ppc_fp_available_inline(cpu, 0x8009B07C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[18] + (u32)(s32)24, false, 0u, false, 0x8009B07Cu);   /* psq_l f2, 24(r18), 0, 0 */
label_8009B080:;
    ppc_fp_available_inline(cpu, 0x8009B080);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[25] + (u32)(s32)8, false, 0u, false, 0x8009B080u);   /* psq_st f2, 8(r25), 0, 0 */
label_8009B084:;
    ppc_fp_available_inline(cpu, 0x8009B084);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[25] + (u32)(s32)0, false, 0u, false, 0x8009B084u);   /* psq_st f1, 0(r25), 0, 0 */
label_8009B088:;
    goto label_8009B1A4;   /* b 0x8009B1A4 */
label_8009B08C:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009B08C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[19] + (u32)(s32)64, false, 0u, false, 0x8009B08Cu);   /* psq_l f1, 64(r19), 0, 0 */
label_8009B090:;
    cpu->gpr[3] = cpu->gpr[1] + 296u;   /* addi r3,r1,296 */
label_8009B094:;
    ppc_fp_available_inline(cpu, 0x8009B094);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8009B094u);   /* psq_st f1, 0(r3), 0, 0 */
label_8009B098:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8009B09C:;
    ppc_fp_available_inline(cpu, 0x8009B09C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[19] + (u32)(s32)72);   /* lfs f2,72(r19) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8009B0A0:;
    ppc_fp_available_inline(cpu, 0x8009B0A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)296);   /* lfs f0,296(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009B0A4:;
    ppc_fp_available_inline(cpu, 0x8009B0A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)304, (f32)cpu->fpr[2]);   /* stfs f2,304(r1) */
label_8009B0A8:;
    ppc_fp_available_inline(cpu, 0x8009B0A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[29], cpu->fpr[0], false);   /* fcmpu cr0, f29, f0 */
label_8009B0AC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B0CC;   /* 4, 2, 0x8009B0CC */
label_8009B0B0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009B0B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)300);   /* lfs f0,300(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009B0B4:;
    ppc_fp_available_inline(cpu, 0x8009B0B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[29], cpu->fpr[0], false);   /* fcmpu cr0, f29, f0 */
label_8009B0B8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B0CC;   /* 4, 2, 0x8009B0CC */
label_8009B0BC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009B0BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 0u, 2u);   /* frsp f0, f2 */
label_8009B0C0:;
    ppc_fp_available_inline(cpu, 0x8009B0C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[29], cpu->fpr[0], false);   /* fcmpu cr0, f29, f0 */
label_8009B0C4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B0CC;   /* 4, 2, 0x8009B0CC */
label_8009B0C8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8009B0CC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009B0D0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B0E8;   /* 12, 2, 0x8009B0E8 */
label_8009B0D4:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009B0D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)0, false, 0u, false, 0x8009B0D4u);   /* psq_l f1, 0(r26), 0, 0 */
label_8009B0D8:;
    ppc_fp_available_inline(cpu, 0x8009B0D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[26] + (u32)(s32)8, false, 0u, false, 0x8009B0D8u);   /* psq_l f2, 8(r26), 0, 0 */
label_8009B0DC:;
    ppc_fp_available_inline(cpu, 0x8009B0DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[25] + (u32)(s32)0, false, 0u, false, 0x8009B0DCu);   /* psq_st f1, 0(r25), 0, 0 */
label_8009B0E0:;
    ppc_fp_available_inline(cpu, 0x8009B0E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[25] + (u32)(s32)8, false, 0u, false, 0x8009B0E0u);   /* psq_st f2, 8(r25), 0, 0 */
label_8009B0E4:;
    goto label_8009B1A4;   /* b 0x8009B1A4 */
label_8009B0E8:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009B0E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)296);   /* lfs f0,296(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009B0EC:;
    cpu->gpr[3] = cpu->gpr[1] + 80u;   /* addi r3,r1,80 */
label_8009B0F0:;
    ppc_fp_available_inline(cpu, 0x8009B0F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)300);   /* lfs f26,300(r1) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009B0F4:;
    cpu->gpr[4] = cpu->gpr[1] + 68u;   /* addi r4,r1,68 */
label_8009B0F8:;
    ppc_fp_available_inline(cpu, 0x8009B0F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 30u);   /* fmuls f0, f0, f30 */
label_8009B0FC:;
    ppc_fp_available_inline(cpu, 0x8009B0FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)304);   /* lfs f25,304(r1) */
    cpu->ps1[25] = cpu->fpr[25];   /* lfs writes the paired-single half too */
label_8009B100:;
    ppc_fp_available_inline(cpu, 0x8009B100);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 31u, 0u);   /* fmuls f1, f31, f0 */
label_8009B104:;
    cpu->lr = 0x8009B108u;   /* continuation of the call at 8009B104 */
    return 0x8072D210u;
label_8009B1A4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lwz r0,4(r27) */
label_8009B1A8:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm r0,r0,0,30,30 */
label_8009B1AC:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_8009B1B0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B3AC;   /* 4, 2, 0x8009B3AC */
label_8009B1B4:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009B1B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)20);   /* lfs f0,20(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009B1B8:;
    cpu->gpr[3] = cpu->gpr[1] + 56u;   /* addi r3,r1,56 */
label_8009B1BC:;
    ppc_fp_available_inline(cpu, 0x8009B1BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)24);   /* lfs f26,24(r27) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009B1C0:;
    cpu->gpr[4] = cpu->gpr[1] + 44u;   /* addi r4,r1,44 */
label_8009B1C4:;
    ppc_fp_available_inline(cpu, 0x8009B1C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 30u);   /* fmuls f0, f0, f30 */
label_8009B1C8:;
    ppc_fp_available_inline(cpu, 0x8009B1C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)28);   /* lfs f25,28(r27) */
    cpu->ps1[25] = cpu->fpr[25];   /* lfs writes the paired-single half too */
label_8009B1CC:;
    ppc_fp_available_inline(cpu, 0x8009B1CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 31u, 0u);   /* fmuls f1, f31, f0 */
label_8009B1D0:;
    cpu->lr = 0x8009B1D4u;   /* continuation of the call at 8009B1D0 */
    return 0x8072D210u;
label_8009B270:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[18] + (u32)(s32)0);   /* lwz r0,0(r18) */
label_8009B274:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm r0,r0,0,30,30 */
label_8009B278:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_8009B27C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B294;   /* 4, 2, 0x8009B294 */
label_8009B280:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009B280);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[18] + (u32)(s32)16, false, 0u, false, 0x8009B280u);   /* psq_l f1, 16(r18), 0, 0 */
label_8009B284:;
    ppc_fp_available_inline(cpu, 0x8009B284);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[18] + (u32)(s32)24, false, 0u, false, 0x8009B284u);   /* psq_l f2, 24(r18), 0, 0 */
label_8009B288:;
    ppc_fp_available_inline(cpu, 0x8009B288);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[25] + (u32)(s32)8, false, 0u, false, 0x8009B288u);   /* psq_st f2, 8(r25), 0, 0 */
label_8009B28C:;
    ppc_fp_available_inline(cpu, 0x8009B28C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[25] + (u32)(s32)0, false, 0u, false, 0x8009B28Cu);   /* psq_st f1, 0(r25), 0, 0 */
label_8009B290:;
    goto label_8009B3AC;   /* b 0x8009B3AC */
label_8009B294:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009B294);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[19] + (u32)(s32)64, false, 0u, false, 0x8009B294u);   /* psq_l f1, 64(r19), 0, 0 */
label_8009B298:;
    cpu->gpr[3] = cpu->gpr[1] + 284u;   /* addi r3,r1,284 */
label_8009B29C:;
    ppc_fp_available_inline(cpu, 0x8009B29C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8009B29Cu);   /* psq_st f1, 0(r3), 0, 0 */
label_8009B2A0:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8009B2A4:;
    ppc_fp_available_inline(cpu, 0x8009B2A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[19] + (u32)(s32)72);   /* lfs f2,72(r19) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8009B2A8:;
    ppc_fp_available_inline(cpu, 0x8009B2A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)284);   /* lfs f0,284(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009B2AC:;
    ppc_fp_available_inline(cpu, 0x8009B2AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)292, (f32)cpu->fpr[2]);   /* stfs f2,292(r1) */
label_8009B2B0:;
    ppc_fp_available_inline(cpu, 0x8009B2B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[29], cpu->fpr[0], false);   /* fcmpu cr0, f29, f0 */
label_8009B2B4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B2D4;   /* 4, 2, 0x8009B2D4 */
label_8009B2B8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009B2B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)288);   /* lfs f0,288(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009B2BC:;
    ppc_fp_available_inline(cpu, 0x8009B2BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[29], cpu->fpr[0], false);   /* fcmpu cr0, f29, f0 */
label_8009B2C0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B2D4;   /* 4, 2, 0x8009B2D4 */
label_8009B2C4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009B2C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 0u, 2u);   /* frsp f0, f2 */
label_8009B2C8:;
    ppc_fp_available_inline(cpu, 0x8009B2C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[29], cpu->fpr[0], false);   /* fcmpu cr0, f29, f0 */
label_8009B2CC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009B2D4;   /* 4, 2, 0x8009B2D4 */
label_8009B2D0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8009B2D4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009B2D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B2F0;   /* 12, 2, 0x8009B2F0 */
label_8009B2DC:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009B2DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)0, false, 0u, false, 0x8009B2DCu);   /* psq_l f1, 0(r26), 0, 0 */
label_8009B2E0:;
    ppc_fp_available_inline(cpu, 0x8009B2E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[26] + (u32)(s32)8, false, 0u, false, 0x8009B2E0u);   /* psq_l f2, 8(r26), 0, 0 */
label_8009B2E4:;
    ppc_fp_available_inline(cpu, 0x8009B2E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[25] + (u32)(s32)0, false, 0u, false, 0x8009B2E4u);   /* psq_st f1, 0(r25), 0, 0 */
label_8009B2E8:;
    ppc_fp_available_inline(cpu, 0x8009B2E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[25] + (u32)(s32)8, false, 0u, false, 0x8009B2E8u);   /* psq_st f2, 8(r25), 0, 0 */
label_8009B2EC:;
    goto label_8009B3AC;   /* b 0x8009B3AC */
label_8009B2F0:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009B2F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)284);   /* lfs f0,284(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009B2F4:;
    cpu->gpr[3] = cpu->gpr[1] + 32u;   /* addi r3,r1,32 */
label_8009B2F8:;
    ppc_fp_available_inline(cpu, 0x8009B2F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)288);   /* lfs f26,288(r1) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009B2FC:;
    cpu->gpr[4] = cpu->gpr[1] + 20u;   /* addi r4,r1,20 */
label_8009B300:;
    ppc_fp_available_inline(cpu, 0x8009B300);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 30u);   /* fmuls f0, f0, f30 */
label_8009B304:;
    ppc_fp_available_inline(cpu, 0x8009B304);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)292);   /* lfs f25,292(r1) */
    cpu->ps1[25] = cpu->fpr[25];   /* lfs writes the paired-single half too */
label_8009B308:;
    ppc_fp_available_inline(cpu, 0x8009B308);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 31u, 0u);   /* fmuls f1, f31, f0 */
label_8009B30C:;
    cpu->lr = 0x8009B310u;   /* continuation of the call at 8009B30C */
    return 0x8072D210u;
label_8009B3AC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 440u;   /* addi r3,r1,440 */
label_8009B3B0:;
    cpu->gpr[4] = cpu->gpr[1] + 312u;   /* addi r4,r1,312 */
label_8009B3B4:;
    cpu->lr = 0x8009B3B8u;   /* continuation of the call at 8009B3B4 */
    return 0x805F9190u;
label_8009B7A8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009B7AC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B8BC;   /* 12, 2, 0x8009B8BC */
label_8009B7B0:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)112, cpu->gpr[28]);   /* stw r28,112(r1) */
label_8009B7B4:;
    cpu->gpr[3] = (u32)((s32)cpu->gpr[20] * 48);   /* mulli r3, r20, 48 */
label_8009B7B8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)116, cpu->gpr[25]);   /* stw r25,116(r1) */
label_8009B7BC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)44);   /* lwz r0,44(r15) */
label_8009B7C0:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)4);   /* lwz r4,4(r15) */
label_8009B7C4:;
    cpu->gpr[0] = cpu->gpr[0] ? (u32)__builtin_clz(cpu->gpr[0]) : 32u;   /* cntlzw r0, r0 */
label_8009B7C8:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm. r0, r0, 27, 5, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009B7CC:;
    cpu->gpr[20] = cpu->gpr[4] + cpu->gpr[3];   /* add r20, r4, r3 */
label_8009B7D0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B89C;   /* 12, 2, 0x8009B89C */
label_8009B7D4:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)704);   /* lwz r0,704(r1) */
label_8009B7D8:;
    cpu->gpr[3] = 0x80770000u;   /* lis r3,-32649 */
label_8009B7DC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)128, cpu->gpr[0]);   /* stw r0,128(r1) */
label_8009B7E0:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8009B7E4:;
    cpu->gpr[3] = cpu->gpr[3] + 23496u;   /* addi r3,r3,23496 */
label_8009B7E8:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)12, (u8)cpu->gpr[0]);   /* stb r0,12(r1) */
label_8009B7EC:;
    cpu->lr = 0x8009B7F0u;   /* continuation of the call at 8009B7EC */
    return 0x8069533Cu;
label_8009B89C:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)44);   /* lwz r6,44(r15) */
label_8009B8A0:;
    cpu->gpr[4] = cpu->gpr[20];   /* or r4, r20, r20 */
label_8009B8A4:;
    cpu->gpr[5] = cpu->gpr[19];   /* or r5, r19, r19 */
label_8009B8A8:;
    cpu->gpr[3] = cpu->gpr[15] + 48u;   /* addi r3,r15,48 */
label_8009B8AC:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)4);   /* lwz r12,4(r6) */
label_8009B8B0:;
    cpu->gpr[6] = cpu->gpr[1] + 112u;   /* addi r6,r1,112 */
label_8009B8B4:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_8009B8B8:;
    cpu->lr = 0x8009B8BCu;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_8009B8BC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[19] + (u32)(s32)32);   /* lwz r4,32(r19) */
label_8009B8C0:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_8009B8C4:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8009B8DC;   /* 12, 0, 0x8009B8DC */
label_8009B8C8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r5,8(r1) */
label_8009B8CC:;
    cpu->gpr[3] = cpu->gpr[15];   /* or r3, r15, r15 */
label_8009B8D0:;
    cpu->gpr[7] = cpu->gpr[18];   /* or r7, r18, r18 */
label_8009B8D4:;
    cpu->gpr[6] = cpu->gpr[1] + 584u;   /* addi r6,r1,584 */
label_8009B8D8:;
    cpu->lr = 0x8009B8DCu;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8009ADA4u;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_8009ADA4;   /* INLINED: the callee cannot return, so its code is in this region */
label_8009B8DC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[19] + (u32)(s32)36);   /* lwz r4,36(r19) */
label_8009B8E0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_8009B8E4:;
    if ((cpu->cr & 0x80000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009AE88u;   /* loop yield: hand the head back */
        goto label_8009AE88;
    }   /* 4, 0, 0x8009AE88 */
label_8009B8E8:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 800u;   /* addi r11,r1,800 */
label_8009B8EC:;
    ppc_fp_available_inline(cpu, 0x8009B8EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)904, false, 0u, false, 0x8009B8ECu);   /* psq_l f31, 904(r1), 0, 0 */
label_8009B8F0:;
    ppc_fp_available_inline(cpu, 0x8009B8F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)896);   /* lfd f31,896(r1) */
label_8009B8F4:;
    ppc_fp_available_inline(cpu, 0x8009B8F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)888, false, 0u, false, 0x8009B8F4u);   /* psq_l f30, 888(r1), 0, 0 */
label_8009B8F8:;
    ppc_fp_available_inline(cpu, 0x8009B8F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)880);   /* lfd f30,880(r1) */
label_8009B8FC:;
    ppc_fp_available_inline(cpu, 0x8009B8FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)872, false, 0u, false, 0x8009B8FCu);   /* psq_l f29, 872(r1), 0, 0 */
label_8009B900:;
    ppc_fp_available_inline(cpu, 0x8009B900);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)864);   /* lfd f29,864(r1) */
label_8009B904:;
    ppc_fp_available_inline(cpu, 0x8009B904);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)856, false, 0u, false, 0x8009B904u);   /* psq_l f28, 856(r1), 0, 0 */
label_8009B908:;
    ppc_fp_available_inline(cpu, 0x8009B908);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)848);   /* lfd f28,848(r1) */
label_8009B90C:;
    ppc_fp_available_inline(cpu, 0x8009B90C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)840, false, 0u, false, 0x8009B90Cu);   /* psq_l f27, 840(r1), 0, 0 */
label_8009B910:;
    ppc_fp_available_inline(cpu, 0x8009B910);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)832);   /* lfd f27,832(r1) */
label_8009B914:;
    ppc_fp_available_inline(cpu, 0x8009B914);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)824, false, 0u, false, 0x8009B914u);   /* psq_l f26, 824(r1), 0, 0 */
label_8009B918:;
    ppc_fp_available_inline(cpu, 0x8009B918);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)816);   /* lfd f26,816(r1) */
label_8009B91C:;
    ppc_fp_available_inline(cpu, 0x8009B91C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)808, false, 0u, false, 0x8009B91Cu);   /* psq_l f25, 808(r1), 0, 0 */
label_8009B920:;
    ppc_fp_available_inline(cpu, 0x8009B920);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)800);   /* lfd f25,800(r1) */
label_8009B924:;
    cpu->lr = 0x8009B928u;   /* continuation of the call at 8009B924 */
    return 0x80695EC4u;
}

u32 tls_native_fn_8009B7F0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[3] + 1u;   /* addi r3,r3,1 */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r3, 1, 0, 30 */
    cpu->gpr[3] = cpu->gpr[0] - cpu->gpr[3];   /* subf r3, r3, r0 */
    cpu->lr = 0x8009B800u;
    return 0x80084A78u;
}

u32 tls_native_fn_8009B800(CPUState* cpu) {
    cpu->gpr[0] = cpu->gpr[1] + 12u;   /* addi r0,r1,12 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)132, cpu->gpr[3]);   /* stw r3,132(r1) */
    cpu->gpr[27] = cpu->gpr[3];   /* or r27, r3, r3 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->gpr[3]);   /* stw r3,96(r1) */
    cpu->gpr[3] = 16u;   /* li r3,16 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)100, cpu->gpr[0]);   /* stw r0,100(r1) */
    cpu->lr = 0x8009B81Cu;
    return 0x800844D8u;
}

u32 tls_native_fn_8009B81C(CPUState* cpu) {
    goto label_8009B81C;   /* the region is a graph: enter at the row's pc */
label_8009B81C:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009B820:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B840;   /* 12, 2, 0x8009B840 */
label_8009B824:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8009B828:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r3) */
label_8009B82C:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8009B830:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r3) */
label_8009B834:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)708);   /* lwz r0,708(r1) */
label_8009B838:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r3) */
label_8009B83C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)12, cpu->gpr[27]);   /* stw r27,12(r3) */
label_8009B840:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8009B844:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)136, cpu->gpr[3]);   /* stw r3,136(r1) */
label_8009B848:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->gpr[0]);   /* stw r0,96(r1) */
label_8009B84C:;
    goto label_8009B854;   /* b 0x8009B854 */
label_8009B854:;
    cpu->gpr[4] = 0x80770000u;   /* lis r4,-32649 */
label_8009B858:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lwz r3,132(r1) */
label_8009B85C:;
    cpu->gpr[4] = cpu->gpr[4] + 23496u;   /* addi r4,r4,23496 */
label_8009B860:;
    cpu->lr = 0x8009B864u;   /* continuation of the call at 8009B860 */
    return 0x806822ACu;
}

u32 tls_native_fn_8009B854(CPUState* cpu) {
    cpu->gpr[4] = 0x80770000u;   /* lis r4,-32649 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lwz r3,132(r1) */
    cpu->gpr[4] = cpu->gpr[4] + 23496u;   /* addi r4,r4,23496 */
    cpu->lr = 0x8009B864u;
    return 0x806822ACu;
}

u32 tls_native_fn_8009B864(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)712);   /* lwz r0,712(r1) */
    cpu->gpr[3] = cpu->gpr[1] + 128u;   /* addi r3,r1,128 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)128, cpu->gpr[0]);   /* stw r0,128(r1) */
    cpu->lr = 0x8009B874u;
    return 0x800DCA6Cu;
}

u32 tls_native_fn_8009B874(CPUState* cpu) {
    goto label_8009B874;   /* the region is a graph: enter at the row's pc */
label_8009B874:;
    { u64 tls_res = (u64)cpu->gpr[1] + (u64)(u32)(s32)128u;
      cpu->gpr[0] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r0, r1, 128 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009B878:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B89C;   /* 12, 2, 0x8009B89C */
label_8009B87C:;
    cpu->gpr[3] = cpu->gpr[0];   /* or r3, r0, r0 */
label_8009B880:;
    { u64 tls_res = (u64)cpu->gpr[3] + (u64)(u32)(s32)4u;
      cpu->gpr[3] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r3, r3, 4 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[3]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009B884:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B89C;   /* 12, 2, 0x8009B89C */
label_8009B888:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B89C;   /* 12, 2, 0x8009B89C */
label_8009B88C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r3,4(r3) */
label_8009B890:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009B894:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009B89C;   /* 12, 2, 0x8009B89C */
label_8009B898:;
    cpu->lr = 0x8009B89Cu;   /* continuation of the call at 8009B898 */
    return 0x806952C4u;
label_8009B89C:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)44);   /* lwz r6,44(r15) */
label_8009B8A0:;
    cpu->gpr[4] = cpu->gpr[20];   /* or r4, r20, r20 */
label_8009B8A4:;
    cpu->gpr[5] = cpu->gpr[19];   /* or r5, r19, r19 */
label_8009B8A8:;
    cpu->gpr[3] = cpu->gpr[15] + 48u;   /* addi r3,r15,48 */
label_8009B8AC:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)4);   /* lwz r12,4(r6) */
label_8009B8B0:;
    cpu->gpr[6] = cpu->gpr[1] + 112u;   /* addi r6,r1,112 */
label_8009B8B4:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_8009B8B8:;
    cpu->lr = 0x8009B8BCu;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
}

u32 tls_native_fn_8009B89C(CPUState* cpu) {
    goto label_8009B89C;   /* the region is a graph: enter at the row's pc */
label_8009B89C:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)44);   /* lwz r6,44(r15) */
label_8009B8A0:;
    cpu->gpr[4] = cpu->gpr[20];   /* or r4, r20, r20 */
label_8009B8A4:;
    cpu->gpr[5] = cpu->gpr[19];   /* or r5, r19, r19 */
label_8009B8A8:;
    cpu->gpr[3] = cpu->gpr[15] + 48u;   /* addi r3,r15,48 */
label_8009B8AC:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)4);   /* lwz r12,4(r6) */
label_8009B8B0:;
    cpu->gpr[6] = cpu->gpr[1] + 112u;   /* addi r6,r1,112 */
label_8009B8B4:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_8009B8B8:;
    cpu->lr = 0x8009B8BCu;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
}

u32 tls_native_fn_8009B928(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)916);   /* lwz r0,916(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 912u;   /* addi r1,r1,912 */
    return cpu->lr;   /* blr */
}
