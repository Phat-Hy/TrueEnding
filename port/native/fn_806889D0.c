/* Port of fn_806889D0 (0x806889D0, recomp/native/806889D0_fn_806889D0.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x806889D0  tls_native_fn_806889D0  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_806889D0(CPUState* cpu) {
    goto label_806889D0;   /* the region is a graph: enter at the row's pc */
label_806889D0:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
label_806889D4:;
    cpu->gpr[0] = 0x3E400000u;   /* lis r0,15936 */
label_806889D8:;
    ppc_fp_available_inline(cpu, 0x806889D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->fpr[1]);   /* stfd f1,8(r1) */
label_806889DC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r3,8(r1) */
label_806889E0:;
    cpu->gpr[4] = cpu->gpr[3] & 0x7FFFFFFFu;   /* rlwinm r4,r3,0,1,31 */
label_806889E4:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r0 */
label_806889E8:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80688A08;   /* 4, 0, 0x80688A08 */
label_806889EC:;
    ppc_fp_available_inline(cpu, 0x806889EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[1], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f1 */
label_806889F0:;
    ppc_fp_available_inline(cpu, 0x806889F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->fpr[0]);   /* stfd f0,24(r1) */
label_806889F4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r0,28(r1) */
label_806889F8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_806889FC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80688A08;   /* 4, 2, 0x80688A08 */
label_80688A00:;
    ppc_fp_available_inline(cpu, 0x80688A00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2256);   /* lfd f1,2256(r2) */
label_80688A04:;
    goto label_80688AD8;   /* b 0x80688AD8 */
label_80688A08:;
    ppc_fp_available_inline(cpu, 0x80688A08);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 8u, 1u, 1u);   /* fmul f8, f1, f1 */
label_80688A0C:;
    ppc_fp_available_inline(cpu, 0x80688A0C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2304);   /* lfd f0,2304(r2) */
label_80688A10:;
    cpu->gpr[3] = 0x3FD30000u;   /* lis r3,16339 */
label_80688A14:;
    ppc_fp_available_inline(cpu, 0x80688A14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2296);   /* lfd f6,2296(r2) */
label_80688A18:;
    cpu->gpr[0] = cpu->gpr[3] + 13107u;   /* addi r0,r3,13107 */
label_80688A1C:;
    ppc_fp_available_inline(cpu, 0x80688A1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2288);   /* lfd f5,2288(r2) */
label_80688A20:;
    ppc_fp_available_inline(cpu, 0x80688A20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 7u, 0u, 8u);   /* fmul f7, f0, f8 */
label_80688A24:;
    ppc_fp_available_inline(cpu, 0x80688A24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2280);   /* lfd f4,2280(r2) */
label_80688A28:;
    ppc_fp_available_inline(cpu, 0x80688A28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2272);   /* lfd f3,2272(r2) */
label_80688A2C:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r0 */
label_80688A30:;
    ppc_fp_available_inline(cpu, 0x80688A30);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2264);   /* lfd f0,2264(r2) */
label_80688A34:;
    ppc_fp_available_inline(cpu, 0x80688A34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 6u, 6u, 7u);   /* fadd f6, f6, f7 */
label_80688A38:;
    ppc_fp_available_inline(cpu, 0x80688A38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 6u, 8u, 6u);   /* fmul f6, f8, f6 */
label_80688A3C:;
    ppc_fp_available_inline(cpu, 0x80688A3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 5u, 5u, 6u);   /* fadd f5, f5, f6 */
label_80688A40:;
    ppc_fp_available_inline(cpu, 0x80688A40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 5u, 8u, 5u);   /* fmul f5, f8, f5 */
label_80688A44:;
    ppc_fp_available_inline(cpu, 0x80688A44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 4u, 4u, 5u);   /* fadd f4, f4, f5 */
label_80688A48:;
    ppc_fp_available_inline(cpu, 0x80688A48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 4u, 8u, 4u);   /* fmul f4, f8, f4 */
label_80688A4C:;
    ppc_fp_available_inline(cpu, 0x80688A4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 3u, 3u, 4u);   /* fadd f3, f3, f4 */
label_80688A50:;
    ppc_fp_available_inline(cpu, 0x80688A50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 3u, 8u, 3u);   /* fmul f3, f8, f3 */
label_80688A54:;
    ppc_fp_available_inline(cpu, 0x80688A54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 0u, 0u, 3u);   /* fadd f0, f0, f3 */
label_80688A58:;
    ppc_fp_available_inline(cpu, 0x80688A58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 3u, 8u, 0u);   /* fmul f3, f8, f0 */
label_80688A5C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80688A84;   /* 4, 0, 0x80688A84 */
label_80688A60:;
    ppc_fp_available_inline(cpu, 0x80688A60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 3u, 8u, 3u);   /* fmul f3, f8, f3 */
label_80688A64:;
    ppc_fp_available_inline(cpu, 0x80688A64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2312);   /* lfd f4,2312(r2) */
label_80688A68:;
    ppc_fp_available_inline(cpu, 0x80688A68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2256);   /* lfd f0,2256(r2) */
label_80688A6C:;
    ppc_fp_available_inline(cpu, 0x80688A6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 1u, 1u, 2u);   /* fmul f1, f1, f2 */
label_80688A70:;
    ppc_fp_available_inline(cpu, 0x80688A70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 2u, 4u, 8u);   /* fmul f2, f4, f8 */
label_80688A74:;
    ppc_fp_available_inline(cpu, 0x80688A74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsub(cpu, 1u, 3u, 1u);   /* fsub f1, f3, f1 */
label_80688A78:;
    ppc_fp_available_inline(cpu, 0x80688A78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsub(cpu, 1u, 2u, 1u);   /* fsub f1, f2, f1 */
label_80688A7C:;
    ppc_fp_available_inline(cpu, 0x80688A7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsub(cpu, 1u, 0u, 1u);   /* fsub f1, f0, f1 */
label_80688A80:;
    goto label_80688AD8;   /* b 0x80688AD8 */
label_80688A84:;
    cpu->gpr[0] = 0x3FE90000u;   /* lis r0,16361 */
label_80688A88:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r0 */
label_80688A8C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80688A9C;   /* 4, 1, 0x80688A9C */
label_80688A90:;
    ppc_fp_available_inline(cpu, 0x80688A90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2320);   /* lfd f0,2320(r2) */
label_80688A94:;
    ppc_fp_available_inline(cpu, 0x80688A94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->fpr[0]);   /* stfd f0,16(r1) */
label_80688A98:;
    goto label_80688AAC;   /* b 0x80688AAC */
label_80688A9C:;
    cpu->gpr[3] = cpu->gpr[4] + 0xFFE00000u;   /* addis r3,r4,-32 */
label_80688AA0:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80688AA4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[3]);   /* stw r3,16(r1) */
label_80688AA8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
label_80688AAC:;
    ppc_fp_available_inline(cpu, 0x80688AAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2312);   /* lfd f0,2312(r2) */
label_80688AB0:;
    ppc_fp_available_inline(cpu, 0x80688AB0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 3u, 8u, 3u);   /* fmul f3, f8, f3 */
label_80688AB4:;
    ppc_fp_available_inline(cpu, 0x80688AB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lfd f5,16(r1) */
label_80688AB8:;
    ppc_fp_available_inline(cpu, 0x80688AB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 6u, 0u, 8u);   /* fmul f6, f0, f8 */
label_80688ABC:;
    ppc_fp_available_inline(cpu, 0x80688ABC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2256);   /* lfd f4,2256(r2) */
label_80688AC0:;
    ppc_fp_available_inline(cpu, 0x80688AC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 0u, 1u, 2u);   /* fmul f0, f1, f2 */
label_80688AC4:;
    ppc_fp_available_inline(cpu, 0x80688AC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsub(cpu, 2u, 6u, 5u);   /* fsub f2, f6, f5 */
label_80688AC8:;
    ppc_fp_available_inline(cpu, 0x80688AC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsub(cpu, 1u, 4u, 5u);   /* fsub f1, f4, f5 */
label_80688ACC:;
    ppc_fp_available_inline(cpu, 0x80688ACC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsub(cpu, 0u, 3u, 0u);   /* fsub f0, f3, f0 */
label_80688AD0:;
    ppc_fp_available_inline(cpu, 0x80688AD0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsub(cpu, 0u, 2u, 0u);   /* fsub f0, f2, f0 */
label_80688AD4:;
    ppc_fp_available_inline(cpu, 0x80688AD4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsub(cpu, 1u, 1u, 0u);   /* fsub f1, f1, f0 */
label_80688AD8:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_80688ADC:;
    return cpu->lr;   /* blr */
}
