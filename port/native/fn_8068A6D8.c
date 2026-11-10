/* Port of fn_8068A6D8 (0x8068A6D8, recomp/native/8068A6D8_fn_8068A6D8.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8068A6D8  tls_native_fn_8068A6D8  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_8068A6D8(CPUState* cpu) {
    goto label_8068A6D8;   /* the region is a graph: enter at the row's pc */
label_8068A6D8:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
label_8068A6DC:;
    ppc_fp_available_inline(cpu, 0x8068A6DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->fpr[1]);   /* stfd f1,8(r1) */
label_8068A6E0:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r5,8(r1) */
label_8068A6E4:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r6,12(r1) */
label_8068A6E8:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[5], 12) & 0x000007FFu;   /* rlwinm r3, r5, 12, 21, 31 */
label_8068A6EC:;
    cpu->gpr[7] = cpu->gpr[3] + 4294966273u;   /* addi r7,r3,-1023 */
label_8068A6F0:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(52u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 52 */
label_8068A6F4:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8068A70C;   /* 4, 0, 0x8068A70C */
label_8068A6F8:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(20u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0xF0FFFFFFu) | (cr_bits << 24u); }   /* cmpwi cr1, r7, 20 */
label_8068A6FC:;
    if ((cpu->cr & 0x08000000u) == 0u) goto label_8068A7AC;   /* 4, 4, 0x8068A7AC */
label_8068A700:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_8068A704:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8068A754;   /* 4, 0, 0x8068A754 */
label_8068A708:;
    goto label_8068A718;   /* b 0x8068A718 */
label_8068A70C:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(1024u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 1024 */
label_8068A710:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8068A7A0;   /* 12, 2, 0x8068A7A0 */
label_8068A714:;
    goto label_8068A81C;   /* b 0x8068A81C */
label_8068A718:;
    ppc_fp_available_inline(cpu, 0x8068A718);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2544);   /* lfd f2,2544(r2) */
label_8068A71C:;
    ppc_fp_available_inline(cpu, 0x8068A71C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2552);   /* lfd f0,2552(r2) */
label_8068A720:;
    ppc_fp_available_inline(cpu, 0x8068A720);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 1u, 2u, 1u);   /* fadd f1, f2, f1 */
label_8068A724:;
    ppc_fp_available_inline(cpu, 0x8068A724);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_8068A728:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8068A810;   /* 4, 1, 0x8068A810 */
label_8068A72C:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_8068A730:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8068A740;   /* 4, 0, 0x8068A740 */
label_8068A734:;
    cpu->gpr[5] = 0x80000000u;   /* lis r5,-32768 */
label_8068A738:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_8068A73C:;
    goto label_8068A810;   /* b 0x8068A810 */
label_8068A740:;
    cpu->gpr[0] = cpu->gpr[5] | cpu->gpr[6];   /* or. r0, r5, r6 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8068A744:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8068A810;   /* 12, 2, 0x8068A810 */
label_8068A748:;
    cpu->gpr[5] = 0x3FF00000u;   /* lis r5,16368 */
label_8068A74C:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_8068A750:;
    goto label_8068A810;   /* b 0x8068A810 */
label_8068A754:;
    cpu->gpr[3] = 0x00100000u;   /* lis r3,16 */
label_8068A758:;
    cpu->gpr[0] = cpu->gpr[3] + 4294967295u;   /* addi r0,r3,-1 */
label_8068A75C:;
    { u32 sh = cpu->gpr[7] & 63u; u32 value = cpu->gpr[0]; bool ca = false;
      if (sh > 31u) { cpu->gpr[4] = (value & 0x80000000u) ? 0xFFFFFFFFu : 0u; ca = (value & 0x80000000u) != 0; }
      else { cpu->gpr[4] = (u32)((s32)value >> sh); ca = sh == 0u ? false : ((value & 0x80000000u) && ((value << (32u - sh)) != 0)); }
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }   /* sraw r4, r0, r7 */
label_8068A760:;
    cpu->gpr[0] = cpu->gpr[5] & cpu->gpr[4];   /* and r0, r5, r4 */
label_8068A764:;
    cpu->gpr[0] = cpu->gpr[6] | cpu->gpr[0];   /* or. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8068A768:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8068A770;   /* 4, 2, 0x8068A770 */
label_8068A76C:;
    goto label_8068A81C;   /* b 0x8068A81C */
label_8068A770:;
    ppc_fp_available_inline(cpu, 0x8068A770);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2544);   /* lfd f2,2544(r2) */
label_8068A774:;
    ppc_fp_available_inline(cpu, 0x8068A774);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2552);   /* lfd f0,2552(r2) */
label_8068A778:;
    ppc_fp_available_inline(cpu, 0x8068A778);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 1u, 2u, 1u);   /* fadd f1, f2, f1 */
label_8068A77C:;
    ppc_fp_available_inline(cpu, 0x8068A77C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_8068A780:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8068A810;   /* 4, 1, 0x8068A810 */
label_8068A784:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_8068A788:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8068A794;   /* 4, 1, 0x8068A794 */
label_8068A78C:;
    { u32 sh = cpu->gpr[7] & 63u; u32 value = cpu->gpr[3]; bool ca = false;
      if (sh > 31u) { cpu->gpr[0] = (value & 0x80000000u) ? 0xFFFFFFFFu : 0u; ca = (value & 0x80000000u) != 0; }
      else { cpu->gpr[0] = (u32)((s32)value >> sh); ca = sh == 0u ? false : ((value & 0x80000000u) && ((value << (32u - sh)) != 0)); }
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }   /* sraw r0, r3, r7 */
label_8068A790:;
    cpu->gpr[5] = cpu->gpr[5] + cpu->gpr[0];   /* add r5, r5, r0 */
label_8068A794:;
    cpu->gpr[5] = cpu->gpr[5] & ~cpu->gpr[4];   /* andc r5, r5, r4 */
label_8068A798:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_8068A79C:;
    goto label_8068A810;   /* b 0x8068A810 */
label_8068A7A0:;
    ppc_fp_available_inline(cpu, 0x8068A7A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 1u, 1u, 1u);   /* fadd f1, f1, f1 */
label_8068A7A4:;
    goto label_8068A81C;   /* b 0x8068A81C */
label_8068A7AC:;
    cpu->gpr[0] = cpu->gpr[7] + 4294967276u;   /* addi r0,r7,-20 */
label_8068A7B0:;
    cpu->gpr[3] = 4294967295u;   /* li r3,-1 */
label_8068A7B4:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[4] = (sh > 31u) ? 0u : (cpu->gpr[3] >> sh); }   /* srw r4, r3, r0 */
label_8068A7B8:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[4];   /* and. r0, r6, r4 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8068A7BC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8068A7C4;   /* 4, 2, 0x8068A7C4 */
label_8068A7C0:;
    goto label_8068A81C;   /* b 0x8068A81C */
label_8068A7C4:;
    ppc_fp_available_inline(cpu, 0x8068A7C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2544);   /* lfd f2,2544(r2) */
label_8068A7C8:;
    ppc_fp_available_inline(cpu, 0x8068A7C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2552);   /* lfd f0,2552(r2) */
label_8068A7CC:;
    ppc_fp_available_inline(cpu, 0x8068A7CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 1u, 2u, 1u);   /* fadd f1, f2, f1 */
label_8068A7D0:;
    ppc_fp_available_inline(cpu, 0x8068A7D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_8068A7D4:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8068A810;   /* 4, 1, 0x8068A810 */
label_8068A7D8:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_8068A7DC:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8068A80C;   /* 4, 1, 0x8068A80C */
label_8068A7E0:;
    if ((cpu->cr & 0x02000000u) == 0u) goto label_8068A7EC;   /* 4, 6, 0x8068A7EC */
label_8068A7E4:;
    cpu->gpr[5] = cpu->gpr[5] + 1u;   /* addi r5,r5,1 */
label_8068A7E8:;
    goto label_8068A80C;   /* b 0x8068A80C */
label_8068A7EC:;
    { u64 res = (u64)(u32)52u + (u64)(~cpu->gpr[7]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r7, 52 */
label_8068A7F0:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_8068A7F4:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_8068A7F8:;
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[0];   /* add r0, r6, r0 */
label_8068A7FC:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r6 */
label_8068A800:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8068A808;   /* 4, 0, 0x8068A808 */
label_8068A804:;
    cpu->gpr[5] = cpu->gpr[5] + 1u;   /* addi r5,r5,1 */
label_8068A808:;
    cpu->gpr[6] = cpu->gpr[0];   /* or r6, r0, r0 */
label_8068A80C:;
    cpu->gpr[6] = cpu->gpr[6] & ~cpu->gpr[4];   /* andc r6, r6, r4 */
label_8068A810:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[5]);   /* stw r5,8(r1) */
label_8068A814:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[6]);   /* stw r6,12(r1) */
label_8068A818:;
    ppc_fp_available_inline(cpu, 0x8068A818);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lfd f1,8(r1) */
label_8068A81C:;
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
label_8068A820:;
    return cpu->lr;   /* blr */
}
