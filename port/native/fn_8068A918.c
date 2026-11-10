/* Port of fn_8068A918 (0x8068A918, recomp/native/8068A918_fn_8068A918.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8068A918  tls_native_fn_8068A918  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_8068A918(CPUState* cpu) {
    goto label_8068A918;   /* the region is a graph: enter at the row's pc */
label_8068A918:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
label_8068A91C:;
    ppc_fp_available_inline(cpu, 0x8068A91C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->fpr[1]);   /* stfd f1,8(r1) */
label_8068A920:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r5,8(r1) */
label_8068A924:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r6,12(r1) */
label_8068A928:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[5], 12) & 0x000007FFu;   /* rlwinm r3, r5, 12, 21, 31 */
label_8068A92C:;
    cpu->gpr[7] = cpu->gpr[3] + 4294966273u;   /* addi r7,r3,-1023 */
label_8068A930:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(52u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 52 */
label_8068A934:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8068A94C;   /* 4, 0, 0x8068A94C */
label_8068A938:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(20u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0xF0FFFFFFu) | (cr_bits << 24u); }   /* cmpwi cr1, r7, 20 */
label_8068A93C:;
    if ((cpu->cr & 0x08000000u) == 0u) goto label_8068A9F0;   /* 4, 4, 0x8068A9F0 */
label_8068A940:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_8068A944:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8068A998;   /* 4, 0, 0x8068A998 */
label_8068A948:;
    goto label_8068A958;   /* b 0x8068A958 */
label_8068A94C:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(1024u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 1024 */
label_8068A950:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8068A9E4;   /* 12, 2, 0x8068A9E4 */
label_8068A954:;
    goto label_8068AA60;   /* b 0x8068AA60 */
label_8068A958:;
    ppc_fp_available_inline(cpu, 0x8068A958);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2568);   /* lfd f2,2568(r2) */
label_8068A95C:;
    ppc_fp_available_inline(cpu, 0x8068A95C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2576);   /* lfd f0,2576(r2) */
label_8068A960:;
    ppc_fp_available_inline(cpu, 0x8068A960);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 1u, 2u, 1u);   /* fadd f1, f2, f1 */
label_8068A964:;
    ppc_fp_available_inline(cpu, 0x8068A964);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_8068A968:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8068AA54;   /* 4, 1, 0x8068AA54 */
label_8068A96C:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_8068A970:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8068A980;   /* 12, 0, 0x8068A980 */
label_8068A974:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_8068A978:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8068A97C:;
    goto label_8068AA54;   /* b 0x8068AA54 */
label_8068A980:;
    cpu->gpr[0] = cpu->gpr[5] & 0x7FFFFFFFu;   /* rlwinm r0,r5,0,1,31 */
label_8068A984:;
    cpu->gpr[0] = cpu->gpr[0] | cpu->gpr[6];   /* or. r0, r0, r6 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8068A988:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8068AA54;   /* 12, 2, 0x8068AA54 */
label_8068A98C:;
    cpu->gpr[5] = 0xBFF00000u;   /* lis r5,-16400 */
label_8068A990:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_8068A994:;
    goto label_8068AA54;   /* b 0x8068AA54 */
label_8068A998:;
    cpu->gpr[3] = 0x00100000u;   /* lis r3,16 */
label_8068A99C:;
    cpu->gpr[0] = cpu->gpr[3] + 4294967295u;   /* addi r0,r3,-1 */
label_8068A9A0:;
    { u32 sh = cpu->gpr[7] & 63u; u32 value = cpu->gpr[0]; bool ca = false;
      if (sh > 31u) { cpu->gpr[4] = (value & 0x80000000u) ? 0xFFFFFFFFu : 0u; ca = (value & 0x80000000u) != 0; }
      else { cpu->gpr[4] = (u32)((s32)value >> sh); ca = sh == 0u ? false : ((value & 0x80000000u) && ((value << (32u - sh)) != 0)); }
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }   /* sraw r4, r0, r7 */
label_8068A9A4:;
    cpu->gpr[0] = cpu->gpr[5] & cpu->gpr[4];   /* and r0, r5, r4 */
label_8068A9A8:;
    cpu->gpr[0] = cpu->gpr[6] | cpu->gpr[0];   /* or. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8068A9AC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8068A9B4;   /* 4, 2, 0x8068A9B4 */
label_8068A9B0:;
    goto label_8068AA60;   /* b 0x8068AA60 */
label_8068A9B4:;
    ppc_fp_available_inline(cpu, 0x8068A9B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2568);   /* lfd f2,2568(r2) */
label_8068A9B8:;
    ppc_fp_available_inline(cpu, 0x8068A9B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2576);   /* lfd f0,2576(r2) */
label_8068A9BC:;
    ppc_fp_available_inline(cpu, 0x8068A9BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 1u, 2u, 1u);   /* fadd f1, f2, f1 */
label_8068A9C0:;
    ppc_fp_available_inline(cpu, 0x8068A9C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_8068A9C4:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8068AA54;   /* 4, 1, 0x8068AA54 */
label_8068A9C8:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_8068A9CC:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8068A9D8;   /* 4, 0, 0x8068A9D8 */
label_8068A9D0:;
    { u32 sh = cpu->gpr[7] & 63u; u32 value = cpu->gpr[3]; bool ca = false;
      if (sh > 31u) { cpu->gpr[0] = (value & 0x80000000u) ? 0xFFFFFFFFu : 0u; ca = (value & 0x80000000u) != 0; }
      else { cpu->gpr[0] = (u32)((s32)value >> sh); ca = sh == 0u ? false : ((value & 0x80000000u) && ((value << (32u - sh)) != 0)); }
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }   /* sraw r0, r3, r7 */
label_8068A9D4:;
    cpu->gpr[5] = cpu->gpr[5] + cpu->gpr[0];   /* add r5, r5, r0 */
label_8068A9D8:;
    cpu->gpr[5] = cpu->gpr[5] & ~cpu->gpr[4];   /* andc r5, r5, r4 */
label_8068A9DC:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_8068A9E0:;
    goto label_8068AA54;   /* b 0x8068AA54 */
label_8068A9E4:;
    ppc_fp_available_inline(cpu, 0x8068A9E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 1u, 1u, 1u);   /* fadd f1, f1, f1 */
label_8068A9E8:;
    goto label_8068AA60;   /* b 0x8068AA60 */
label_8068A9F0:;
    cpu->gpr[0] = cpu->gpr[7] + 4294967276u;   /* addi r0,r7,-20 */
label_8068A9F4:;
    cpu->gpr[3] = 4294967295u;   /* li r3,-1 */
label_8068A9F8:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[4] = (sh > 31u) ? 0u : (cpu->gpr[3] >> sh); }   /* srw r4, r3, r0 */
label_8068A9FC:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[4];   /* and. r0, r6, r4 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8068AA00:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8068AA08;   /* 4, 2, 0x8068AA08 */
label_8068AA04:;
    goto label_8068AA60;   /* b 0x8068AA60 */
label_8068AA08:;
    ppc_fp_available_inline(cpu, 0x8068AA08);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2568);   /* lfd f2,2568(r2) */
label_8068AA0C:;
    ppc_fp_available_inline(cpu, 0x8068AA0C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2576);   /* lfd f0,2576(r2) */
label_8068AA10:;
    ppc_fp_available_inline(cpu, 0x8068AA10);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 1u, 2u, 1u);   /* fadd f1, f2, f1 */
label_8068AA14:;
    ppc_fp_available_inline(cpu, 0x8068AA14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_8068AA18:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8068AA54;   /* 4, 1, 0x8068AA54 */
label_8068AA1C:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_8068AA20:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8068AA50;   /* 4, 0, 0x8068AA50 */
label_8068AA24:;
    if ((cpu->cr & 0x02000000u) == 0u) goto label_8068AA30;   /* 4, 6, 0x8068AA30 */
label_8068AA28:;
    cpu->gpr[5] = cpu->gpr[5] + 1u;   /* addi r5,r5,1 */
label_8068AA2C:;
    goto label_8068AA50;   /* b 0x8068AA50 */
label_8068AA30:;
    { u64 res = (u64)(u32)52u + (u64)(~cpu->gpr[7]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r7, 52 */
label_8068AA34:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_8068AA38:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_8068AA3C:;
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[0];   /* add r0, r6, r0 */
label_8068AA40:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r6 */
label_8068AA44:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8068AA4C;   /* 4, 0, 0x8068AA4C */
label_8068AA48:;
    cpu->gpr[5] = cpu->gpr[5] + 1u;   /* addi r5,r5,1 */
label_8068AA4C:;
    cpu->gpr[6] = cpu->gpr[0];   /* or r6, r0, r0 */
label_8068AA50:;
    cpu->gpr[6] = cpu->gpr[6] & ~cpu->gpr[4];   /* andc r6, r6, r4 */
label_8068AA54:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[5]);   /* stw r5,8(r1) */
label_8068AA58:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[6]);   /* stw r6,12(r1) */
label_8068AA5C:;
    ppc_fp_available_inline(cpu, 0x8068AA5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lfd f1,8(r1) */
label_8068AA60:;
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
label_8068AA64:;
    return cpu->lr;   /* blr */
}
