/* Port of fn_80617A10 (0x80617A10, fn_80617A10.c) - 2 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80617A10  tls_native_fn_80617A10  pc  none  yield:0x80617AD8,yield:0x80617AF8   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x80617B54  tls_native_fn_80617B54  pc  none  ret:68   # piece 1 (returns the caller's lr from r1+68 - 4 columns?)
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

u32 tls_native_fn_80617A10(CPUState* cpu) {
    goto label_80617A10;   /* the region is a graph: enter at the row's pc */
label_80617A10:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-64; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -64(r1) */
label_80617A14:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80617A18:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r1) */
label_80617A1C:;
    ppc_fp_available_inline(cpu, 0x80617A1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->fpr[31]);   /* stfd f31,48(r1) */
label_80617A20:;
    ppc_fp_available_inline(cpu, 0x80617A20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)56, false, 0u, false, 0x80617A20u);   /* psq_st f31, 56(r1), 0, 0 */
label_80617A24:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)44, cpu->gpr[31]);   /* stw r31,44(r1) */
label_80617A28:;
    cpu->gpr[31] = cpu->gpr[3] & 0x00000007u;   /* rlwinm r31,r3,0,29,31 */
label_80617A2C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)40, cpu->gpr[30]);   /* stw r30,40(r1) */
label_80617A30:;
    cpu->gpr[30] = tls_rotl32(cpu->gpr[3], 29) & 0x00000001u;   /* rlwinm. r30, r3, 29, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[30]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80617A34:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[29]);   /* stw r29,36(r1) */
label_80617A38:;
    cpu->gpr[29] = cpu->gpr[4];   /* or r29, r4, r4 */
label_80617A3C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->gpr[28]);   /* stw r28,32(r1) */
label_80617A40:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80617A8C;   /* 12, 2, 0x80617A8C */
label_80617A44:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80617A44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[4], cpu->fpr[3], false);   /* fcmpu cr0, f4, f3 */
label_80617A48:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80617A54;   /* 12, 2, 0x80617A54 */
label_80617A4C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80617A4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[2], cpu->fpr[1], false);   /* fcmpu cr0, f2, f1 */
label_80617A50:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80617A64;   /* 4, 2, 0x80617A64 */
label_80617A54:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80617A54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)536);   /* lfs f0,536(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80617A58:;
    ppc_fp_available_inline(cpu, 0x80617A58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)12, (f32)cpu->fpr[0]);   /* stfs f0,12(r1) */
label_80617A5C:;
    ppc_fp_available_inline(cpu, 0x80617A5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)8, (f32)cpu->fpr[0]);   /* stfs f0,8(r1) */
label_80617A60:;
    goto label_80617B94;   /* b 0x80617B94 */
label_80617A64:;
    cpu->downcount -= 26u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80617A64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 6u, 2u, 1u);   /* fsubs f6, f2, f1 */
label_80617A68:;
    ppc_fp_available_inline(cpu, 0x80617A68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)540);   /* lfs f5,540(r2) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80617A6C:;
    ppc_fp_available_inline(cpu, 0x80617A6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 2u, 4u, 3u);   /* fsubs f2, f4, f3 */
label_80617A70:;
    ppc_fp_available_inline(cpu, 0x80617A70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 1u, 3u);   /* fsubs f0, f1, f3 */
label_80617A74:;
    ppc_fp_available_inline(cpu, 0x80617A74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 3u, 5u, 6u);   /* fdivs f3, f5, f6 */
label_80617A78:;
    ppc_fp_available_inline(cpu, 0x80617A78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 3u, 2u);   /* fmuls f1, f3, f2 */
label_80617A7C:;
    ppc_fp_available_inline(cpu, 0x80617A7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 3u, 0u);   /* fmuls f0, f3, f0 */
label_80617A80:;
    ppc_fp_available_inline(cpu, 0x80617A80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)12, (f32)cpu->fpr[1]);   /* stfs f1,12(r1) */
label_80617A84:;
    ppc_fp_available_inline(cpu, 0x80617A84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)8, (f32)cpu->fpr[0]);   /* stfs f0,8(r1) */
label_80617A88:;
    goto label_80617B94;   /* b 0x80617B94 */
label_80617A8C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80617A8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[4], cpu->fpr[3], false);   /* fcmpu cr0, f4, f3 */
label_80617A90:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80617A9C;   /* 12, 2, 0x80617A9C */
label_80617A94:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80617A94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[2], cpu->fpr[1], false);   /* fcmpu cr0, f2, f1 */
label_80617A98:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80617AAC;   /* 4, 2, 0x80617AAC */
label_80617A9C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80617A9C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)536);   /* lfs f3,536(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80617AA0:;
    ppc_fp_available_inline(cpu, 0x80617AA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)544);   /* lfs f4,544(r2) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80617AA4:;
    ppc_fp_available_inline(cpu, 0x80617AA4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = cpu->fpr[3];   /* fmr f31, f3 */
label_80617AA8:;
    goto label_80617AC8;   /* b 0x80617AC8 */
label_80617AAC:;
    cpu->downcount -= 55u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80617AAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 4u, 3u);   /* fsubs f0, f4, f3 */
label_80617AB0:;
    ppc_fp_available_inline(cpu, 0x80617AB0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 2u, 2u, 1u);   /* fsubs f2, f2, f1 */
label_80617AB4:;
    ppc_fp_available_inline(cpu, 0x80617AB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 4u, 3u);   /* fmuls f3, f4, f3 */
label_80617AB8:;
    ppc_fp_available_inline(cpu, 0x80617AB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 4u, 4u, 0u);   /* fdivs f4, f4, f0 */
label_80617ABC:;
    ppc_fp_available_inline(cpu, 0x80617ABC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 2u);   /* fmuls f0, f0, f2 */
label_80617AC0:;
    ppc_fp_available_inline(cpu, 0x80617AC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 31u, 1u, 2u);   /* fdivs f31, f1, f2 */
label_80617AC4:;
    ppc_fp_available_inline(cpu, 0x80617AC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 3u, 3u, 0u);   /* fdivs f3, f3, f0 */
label_80617AC8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80617AC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)544);   /* lfs f1,544(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_80617ACC:;
    cpu->gpr[28] = 0u;   /* li r28,0 */
label_80617AD0:;
    ppc_fp_available_inline(cpu, 0x80617AD0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)552);   /* lfd f0,552(r2) */
label_80617AD4:;
    goto label_80617AE0;   /* b 0x80617AE0 */
label_80617AD8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80617AD8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 4u, 4u, 1u);   /* fmuls f4, f4, f1 */
label_80617ADC:;
    cpu->gpr[28] = cpu->gpr[28] + 1u;   /* addi r28,r28,1 */
label_80617AE0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80617AE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[4], cpu->fpr[0], true);   /* fcmpo cr0, f4, f0 */
label_80617AE4:;
    if ((cpu->cr & 0x40000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80617AD8u;   /* loop yield: hand the head back */
        goto label_80617AD8;
    }   /* 12, 1, 0x80617AD8 */
label_80617AE8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80617AE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)568);   /* lfd f0,568(r2) */
label_80617AEC:;
    ppc_fp_available_inline(cpu, 0x80617AEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)560);   /* lfs f2,560(r2) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80617AF0:;
    ppc_fp_available_inline(cpu, 0x80617AF0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)536);   /* lfs f1,536(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_80617AF4:;
    goto label_80617B00;   /* b 0x80617B00 */
label_80617AF8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80617AF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 4u, 4u, 2u);   /* fmuls f4, f4, f2 */
label_80617AFC:;
    cpu->gpr[28] = cpu->gpr[28] + 4294967295u;   /* addi r28,r28,-1 */
label_80617B00:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80617B00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[4], cpu->fpr[1], true);   /* fcmpo cr0, f4, f1 */
label_80617B04:;
    cpu->gpr[0] = cpu->cr;   /* mfcr r0 */
label_80617B08:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0x00000001u;   /* rlwinm. r0, r0, 2, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80617B0C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80617B18;   /* 12, 2, 0x80617B18 */
label_80617B10:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80617B10);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[4], cpu->fpr[0], true);   /* fcmpo cr0, f4, f0 */
label_80617B14:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80617AF8u;   /* loop yield: hand the head back */
        goto label_80617AF8;
    }   /* 12, 0, 0x80617AF8 */
label_80617B18:;
    cpu->downcount -= 31u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[28] + 1u;   /* addi r0,r28,1 */
label_80617B1C:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_80617B20:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[3] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r3, r3, r0 */
label_80617B24:;
    ppc_fp_available_inline(cpu, 0x80617B24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)576);   /* lfs f0,576(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80617B28:;
    cpu->gpr[0] = 0x43300000u;   /* lis r0,17200 */
label_80617B2C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[0]);   /* stw r0,16(r1) */
label_80617B30:;
    cpu->gpr[3] = cpu->gpr[3] ^ 0x80000000u;   /* xoris r3, r3, 0x8000 */
label_80617B34:;
    ppc_fp_available_inline(cpu, 0x80617B34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)584);   /* lfd f2,584(r2) */
label_80617B38:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[3]);   /* stw r3,20(r1) */
label_80617B3C:;
    ppc_fp_available_inline(cpu, 0x80617B3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 0u, 4u);   /* fmuls f1, f0, f4 */
label_80617B40:;
    ppc_fp_available_inline(cpu, 0x80617B40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lfd f0,16(r1) */
label_80617B44:;
    ppc_fp_available_inline(cpu, 0x80617B44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 0u, 2u);   /* fsubs f0, f0, f2 */
label_80617B48:;
    ppc_fp_available_inline(cpu, 0x80617B48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 0u, 3u, 0u);   /* fdivs f0, f3, f0 */
label_80617B4C:;
    ppc_fp_available_inline(cpu, 0x80617B4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)12, (f32)cpu->fpr[0]);   /* stfs f0,12(r1) */
label_80617B50:;
    cpu->lr = 0x80617B54u;   /* continuation of the call at 80617B50 */
    return 0x80695D84u;
label_80617B94:;
    cpu->downcount -= 43u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r0,0(r29) */
label_80617B98:;
    cpu->gpr[4] = 0xCC010000u;   /* lis r4,-13311 */
label_80617B9C:;
    cpu->gpr[5] = 97u;   /* li r5,97 */
label_80617BA0:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r6,12(r1) */
label_80617BA4:;
    mem_write8(cpu, cpu->gpr[4] + (u32)(s32)-32768, (u8)cpu->gpr[5]);   /* stb r5,-32768(r4) */
label_80617BA8:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80617BAC:;
    cpu->gpr[3] = 238u;   /* li r3,238 */
label_80617BB0:;
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r9,8(r1) */
label_80617BB4:;
    { u32 rot = tls_rotl32(cpu->gpr[6], 20u);
      cpu->gpr[7] = (cpu->gpr[7] & 0xFFFFF800u) | (rot & 0x000007FFu); }   /* rlwimi r7, r6, 20, 21, 31 */
label_80617BB8:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_80617BBC:;
    { u32 rot = tls_rotl32(cpu->gpr[6], 20u);
      cpu->gpr[7] = (cpu->gpr[7] & 0xFFF807FFu) | (rot & 0x0007F800u); }   /* rlwimi r7, r6, 20, 13, 20 */
label_80617BC0:;
    { u32 rot = tls_rotl32(cpu->gpr[6], 20u);
      cpu->gpr[7] = (cpu->gpr[7] & 0xFFF7FFFFu) | (rot & 0x00080000u); }   /* rlwimi r7, r6, 20, 12, 12 */
label_80617BC4:;
    { u32 rot = tls_rotl32(cpu->gpr[9], 20u);
      cpu->gpr[8] = (cpu->gpr[8] & 0xFFFFF800u) | (rot & 0x000007FFu); }   /* rlwimi r8, r9, 20, 21, 31 */
label_80617BC8:;
    { u32 rot = tls_rotl32(cpu->gpr[3], 24u);
      cpu->gpr[7] = (cpu->gpr[7] & 0x00FFFFFFu) | (rot & 0xFF000000u); }   /* rlwimi r7, r3, 24, 0, 7 */
label_80617BCC:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)-32768, cpu->gpr[7]);   /* stw r7,-32768(r4) */
label_80617BD0:;
    { u32 rot = tls_rotl32(cpu->gpr[9], 20u);
      cpu->gpr[8] = (cpu->gpr[8] & 0xFFF807FFu) | (rot & 0x0007F800u); }   /* rlwimi r8, r9, 20, 13, 20 */
label_80617BD4:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_80617BD8:;
    { u32 rot = tls_rotl32(cpu->gpr[9], 20u);
      cpu->gpr[8] = (cpu->gpr[8] & 0xFFF7FFFFu) | (rot & 0x00080000u); }   /* rlwimi r8, r9, 20, 12, 12 */
label_80617BDC:;
    mem_write8(cpu, cpu->gpr[4] + (u32)(s32)-32768, (u8)cpu->gpr[5]);   /* stb r5,-32768(r4) */
label_80617BE0:;
    { u32 rot = tls_rotl32(cpu->gpr[30], 20u);
      cpu->gpr[8] = (cpu->gpr[8] & 0xFFEFFFFFu) | (rot & 0x00100000u); }   /* rlwimi r8, r30, 20, 11, 11 */
label_80617BE4:;
    cpu->gpr[7] = 241u;   /* li r7,241 */
label_80617BE8:;
    { u32 rot = tls_rotl32(cpu->gpr[31], 21u);
      cpu->gpr[8] = (cpu->gpr[8] & 0xFF1FFFFFu) | (rot & 0x00E00000u); }   /* rlwimi r8, r31, 21, 8, 10 */
label_80617BEC:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 24u);
      cpu->gpr[6] = (cpu->gpr[6] & 0xFF000000u) | (rot & 0x00FFFFFFu); }   /* rlwimi r6, r0, 24, 8, 31 */
label_80617BF0:;
    { u32 rot = tls_rotl32(cpu->gpr[7], 24u);
      cpu->gpr[8] = (cpu->gpr[8] & 0x00FFFFFFu) | (rot & 0xFF000000u); }   /* rlwimi r8, r7, 24, 0, 7 */
label_80617BF4:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)-32768, cpu->gpr[8]);   /* stw r8,-32768(r4) */
label_80617BF8:;
    cpu->gpr[0] = 242u;   /* li r0,242 */
label_80617BFC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r3,376(r2) */
label_80617C00:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 24u);
      cpu->gpr[6] = (cpu->gpr[6] & 0x00FFFFFFu) | (rot & 0xFF000000u); }   /* rlwimi r6, r0, 24, 0, 7 */
label_80617C04:;
    mem_write8(cpu, cpu->gpr[4] + (u32)(s32)-32768, (u8)cpu->gpr[5]);   /* stb r5,-32768(r4) */
label_80617C08:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80617C0C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)-32768, cpu->gpr[6]);   /* stw r6,-32768(r4) */
label_80617C10:;
    mem_write16(cpu, cpu->gpr[3] + (u32)(s32)2, (u16)cpu->gpr[0]);   /* sth r0,2(r3) */
label_80617C14:;
    ppc_fp_available_inline(cpu, 0x80617C14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)56, false, 0u, false, 0x80617C14u);   /* psq_l f31, 56(r1), 0, 0 */
label_80617C18:;
    ppc_fp_available_inline(cpu, 0x80617C18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfd f31,48(r1) */
label_80617C1C:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)44);   /* lwz r31,44(r1) */
label_80617C20:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lwz r30,40(r1) */
label_80617C24:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r29,36(r1) */
label_80617C28:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)32);   /* lwz r28,32(r1) */
label_80617C2C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r0,68(r1) */
label_80617C30:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80617C34:;
    cpu->gpr[1] = cpu->gpr[1] + 64u;   /* addi r1,r1,64 */
label_80617C38:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80617B54(CPUState* cpu) {
    cpu->gpr[4] = 0xCC010000u;   /* lis r4,-13311 */
    cpu->gpr[0] = 97u;   /* li r0,97 */
    mem_write8(cpu, cpu->gpr[4] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r4) */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    { u32 rot = tls_rotl32(cpu->gpr[3], 0u);
      cpu->gpr[6] = (cpu->gpr[6] & 0xFF000000u) | (rot & 0x00FFFFFFu); }   /* rlwimi r6, r3, 0, 8, 31 */
    cpu->gpr[3] = 239u;   /* li r3,239 */
    { u32 rot = tls_rotl32(cpu->gpr[3], 24u);
      cpu->gpr[6] = (cpu->gpr[6] & 0x00FFFFFFu) | (rot & 0xFF000000u); }   /* rlwimi r6, r3, 24, 0, 7 */
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)-32768, cpu->gpr[6]);   /* stw r6,-32768(r4) */
    cpu->gpr[5] = cpu->gpr[28] + 1u;   /* addi r5,r28,1 */
    cpu->gpr[3] = 240u;   /* li r3,240 */
    mem_write8(cpu, cpu->gpr[4] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r4) */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    { u32 rot = tls_rotl32(cpu->gpr[5], 0u);
      cpu->gpr[6] = (cpu->gpr[6] & 0xFFFFFFE0u) | (rot & 0x0000001Fu); }   /* rlwimi r6, r5, 0, 27, 31 */
    { u32 rot = tls_rotl32(cpu->gpr[3], 24u);
      cpu->gpr[6] = (cpu->gpr[6] & 0x00FFFFFFu) | (rot & 0xFF000000u); }   /* rlwimi r6, r3, 24, 0, 7 */
    ppc_fp_available_inline(cpu, 0x80617B8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)8, (f32)cpu->fpr[31]);   /* stfs f31,8(r1) */
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)-32768, cpu->gpr[6]);   /* stw r6,-32768(r4) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r0,0(r29) */
    cpu->gpr[4] = 0xCC010000u;   /* lis r4,-13311 */
    cpu->gpr[5] = 97u;   /* li r5,97 */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r6,12(r1) */
    mem_write8(cpu, cpu->gpr[4] + (u32)(s32)-32768, (u8)cpu->gpr[5]);   /* stb r5,-32768(r4) */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[3] = 238u;   /* li r3,238 */
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r9,8(r1) */
    { u32 rot = tls_rotl32(cpu->gpr[6], 20u);
      cpu->gpr[7] = (cpu->gpr[7] & 0xFFFFF800u) | (rot & 0x000007FFu); }   /* rlwimi r7, r6, 20, 21, 31 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    { u32 rot = tls_rotl32(cpu->gpr[6], 20u);
      cpu->gpr[7] = (cpu->gpr[7] & 0xFFF807FFu) | (rot & 0x0007F800u); }   /* rlwimi r7, r6, 20, 13, 20 */
    { u32 rot = tls_rotl32(cpu->gpr[6], 20u);
      cpu->gpr[7] = (cpu->gpr[7] & 0xFFF7FFFFu) | (rot & 0x00080000u); }   /* rlwimi r7, r6, 20, 12, 12 */
    { u32 rot = tls_rotl32(cpu->gpr[9], 20u);
      cpu->gpr[8] = (cpu->gpr[8] & 0xFFFFF800u) | (rot & 0x000007FFu); }   /* rlwimi r8, r9, 20, 21, 31 */
    { u32 rot = tls_rotl32(cpu->gpr[3], 24u);
      cpu->gpr[7] = (cpu->gpr[7] & 0x00FFFFFFu) | (rot & 0xFF000000u); }   /* rlwimi r7, r3, 24, 0, 7 */
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)-32768, cpu->gpr[7]);   /* stw r7,-32768(r4) */
    { u32 rot = tls_rotl32(cpu->gpr[9], 20u);
      cpu->gpr[8] = (cpu->gpr[8] & 0xFFF807FFu) | (rot & 0x0007F800u); }   /* rlwimi r8, r9, 20, 13, 20 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    { u32 rot = tls_rotl32(cpu->gpr[9], 20u);
      cpu->gpr[8] = (cpu->gpr[8] & 0xFFF7FFFFu) | (rot & 0x00080000u); }   /* rlwimi r8, r9, 20, 12, 12 */
    mem_write8(cpu, cpu->gpr[4] + (u32)(s32)-32768, (u8)cpu->gpr[5]);   /* stb r5,-32768(r4) */
    { u32 rot = tls_rotl32(cpu->gpr[30], 20u);
      cpu->gpr[8] = (cpu->gpr[8] & 0xFFEFFFFFu) | (rot & 0x00100000u); }   /* rlwimi r8, r30, 20, 11, 11 */
    cpu->gpr[7] = 241u;   /* li r7,241 */
    { u32 rot = tls_rotl32(cpu->gpr[31], 21u);
      cpu->gpr[8] = (cpu->gpr[8] & 0xFF1FFFFFu) | (rot & 0x00E00000u); }   /* rlwimi r8, r31, 21, 8, 10 */
    { u32 rot = tls_rotl32(cpu->gpr[0], 24u);
      cpu->gpr[6] = (cpu->gpr[6] & 0xFF000000u) | (rot & 0x00FFFFFFu); }   /* rlwimi r6, r0, 24, 8, 31 */
    { u32 rot = tls_rotl32(cpu->gpr[7], 24u);
      cpu->gpr[8] = (cpu->gpr[8] & 0x00FFFFFFu) | (rot & 0xFF000000u); }   /* rlwimi r8, r7, 24, 0, 7 */
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)-32768, cpu->gpr[8]);   /* stw r8,-32768(r4) */
    cpu->gpr[0] = 242u;   /* li r0,242 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r3,376(r2) */
    { u32 rot = tls_rotl32(cpu->gpr[0], 24u);
      cpu->gpr[6] = (cpu->gpr[6] & 0x00FFFFFFu) | (rot & 0xFF000000u); }   /* rlwimi r6, r0, 24, 0, 7 */
    mem_write8(cpu, cpu->gpr[4] + (u32)(s32)-32768, (u8)cpu->gpr[5]);   /* stb r5,-32768(r4) */
    cpu->gpr[0] = 0u;   /* li r0,0 */
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)-32768, cpu->gpr[6]);   /* stw r6,-32768(r4) */
    mem_write16(cpu, cpu->gpr[3] + (u32)(s32)2, (u16)cpu->gpr[0]);   /* sth r0,2(r3) */
    ppc_fp_available_inline(cpu, 0x80617C14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)56, false, 0u, false, 0x80617C14u);   /* psq_l f31, 56(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80617C18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfd f31,48(r1) */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)44);   /* lwz r31,44(r1) */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lwz r30,40(r1) */
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r29,36(r1) */
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)32);   /* lwz r28,32(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r0,68(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 64u;   /* addi r1,r1,64 */
    return cpu->lr;   /* blr */
}
