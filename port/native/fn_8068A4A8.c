/* Port of fn_8068A4A8 (0x8068A4A8, recomp/native/8068A4A8_fn_8068A4A8.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8068A4A8  tls_native_fn_8068A4A8  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_8068A4A8(CPUState* cpu) {
    goto label_8068A4A8;   /* the region is a graph: enter at the row's pc */
label_8068A4A8:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
label_8068A4AC:;
    cpu->gpr[5] = 0x80760000u;   /* lis r5,-32650 */
label_8068A4B0:;
    cpu->gpr[0] = 0x44100000u;   /* lis r0,17424 */
label_8068A4B4:;
    ppc_fp_available_inline(cpu, 0x8068A4B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->fpr[1]);   /* stfd f1,8(r1) */
label_8068A4B8:;
    cpu->gpr[5] = cpu->gpr[5] + 24872u;   /* addi r5,r5,24872 */
label_8068A4BC:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r6,8(r1) */
label_8068A4C0:;
    cpu->gpr[4] = cpu->gpr[6] & 0x7FFFFFFFu;   /* rlwinm r4,r6,0,1,31 */
label_8068A4C4:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r0 */
label_8068A4C8:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8068A4E8;   /* 4, 0, 0x8068A4E8 */
label_8068A4CC:;
    cpu->gpr[0] = 0x3FDC0000u;   /* lis r0,16348 */
label_8068A4D0:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r0 */
label_8068A4D4:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8068A56C;   /* 4, 0, 0x8068A56C */
label_8068A4D8:;
    cpu->gpr[0] = 0x3E200000u;   /* lis r0,15904 */
label_8068A4DC:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r0 */
label_8068A4E0:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8068A564;   /* 4, 0, 0x8068A564 */
label_8068A4E4:;
    goto label_8068A54C;   /* b 0x8068A54C */
label_8068A4E8:;
    cpu->gpr[0] = 0x7FF00000u;   /* lis r0,32752 */
label_8068A4EC:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r0 */
label_8068A4F0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8068A4FC;   /* 12, 2, 0x8068A4FC */
label_8068A4F4:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8068A508;   /* 4, 0, 0x8068A508 */
label_8068A4F8:;
    goto label_8068A510;   /* b 0x8068A510 */
label_8068A4FC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r0,12(r1) */
label_8068A500:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8068A504:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8068A510;   /* 12, 2, 0x8068A510 */
label_8068A508:;
    ppc_fp_available_inline(cpu, 0x8068A508);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 1u, 1u, 1u);   /* fadd f1, f1, f1 */
label_8068A50C:;
    goto label_8068A6D0;   /* b 0x8068A6D0 */
label_8068A510:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_8068A514:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8068A530;   /* 4, 1, 0x8068A530 */
label_8068A518:;
    cpu->gpr[4] = cpu->gpr[5] + 0u;   /* addi r4,r5,0 */
label_8068A51C:;
    cpu->gpr[3] = cpu->gpr[5] + 32u;   /* addi r3,r5,32 */
label_8068A520:;
    ppc_fp_available_inline(cpu, 0x8068A520);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[4] + (u32)(s32)24);   /* lfd f1,24(r4) */
label_8068A524:;
    ppc_fp_available_inline(cpu, 0x8068A524);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[3] + (u32)(s32)24);   /* lfd f0,24(r3) */
label_8068A528:;
    ppc_fp_available_inline(cpu, 0x8068A528);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 1u, 1u, 0u);   /* fadd f1, f1, f0 */
label_8068A52C:;
    goto label_8068A6D0;   /* b 0x8068A6D0 */
label_8068A530:;
    cpu->gpr[4] = cpu->gpr[5] + 0u;   /* addi r4,r5,0 */
label_8068A534:;
    cpu->gpr[3] = cpu->gpr[5] + 32u;   /* addi r3,r5,32 */
label_8068A538:;
    ppc_fp_available_inline(cpu, 0x8068A538);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[4] + (u32)(s32)24);   /* lfd f1,24(r4) */
label_8068A53C:;
    ppc_fp_available_inline(cpu, 0x8068A53C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[3] + (u32)(s32)24);   /* lfd f0,24(r3) */
label_8068A540:;
    ppc_fp_available_inline(cpu, 0x8068A540);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[1]) ^ 0x8000000000000000ull);   /* fneg f1, f1 */
label_8068A544:;
    ppc_fp_available_inline(cpu, 0x8068A544);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsub(cpu, 1u, 1u, 0u);   /* fsub f1, f1, f0 */
label_8068A548:;
    goto label_8068A6D0;   /* b 0x8068A6D0 */
label_8068A54C:;
    ppc_fp_available_inline(cpu, 0x8068A54C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2504);   /* lfd f2,2504(r2) */
label_8068A550:;
    ppc_fp_available_inline(cpu, 0x8068A550);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2512);   /* lfd f0,2512(r2) */
label_8068A554:;
    ppc_fp_available_inline(cpu, 0x8068A554);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 2u, 2u, 1u);   /* fadd f2, f2, f1 */
label_8068A558:;
    ppc_fp_available_inline(cpu, 0x8068A558);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[2], cpu->fpr[0], true);   /* fcmpo cr0, f2, f0 */
label_8068A55C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8068A564;   /* 4, 1, 0x8068A564 */
label_8068A560:;
    goto label_8068A6D0;   /* b 0x8068A6D0 */
label_8068A564:;
    cpu->gpr[0] = 4294967295u;   /* li r0,-1 */
label_8068A568:;
    goto label_8068A5FC;   /* b 0x8068A5FC */
label_8068A56C:;
    cpu->gpr[0] = 0x3FF30000u;   /* lis r0,16371 */
label_8068A570:;
    ppc_fp_available_inline(cpu, 0x8068A570);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[1]) & 0x7FFFFFFFFFFFFFFFull);   /* fabs f3, f1 */
label_8068A574:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r0 */
label_8068A578:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8068A5C0;   /* 4, 0, 0x8068A5C0 */
label_8068A57C:;
    cpu->gpr[0] = 0x3FE60000u;   /* lis r0,16358 */
label_8068A580:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r0 */
label_8068A584:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8068A5A8;   /* 4, 0, 0x8068A5A8 */
label_8068A588:;
    ppc_fp_available_inline(cpu, 0x8068A588);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2520);   /* lfd f0,2520(r2) */
label_8068A58C:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8068A590:;
    ppc_fp_available_inline(cpu, 0x8068A590);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2512);   /* lfd f1,2512(r2) */
label_8068A594:;
    ppc_fp_available_inline(cpu, 0x8068A594);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 2u, 0u, 3u);   /* fmul f2, f0, f3 */
label_8068A598:;
    ppc_fp_available_inline(cpu, 0x8068A598);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 0u, 0u, 3u);   /* fadd f0, f0, f3 */
label_8068A59C:;
    ppc_fp_available_inline(cpu, 0x8068A59C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsub(cpu, 1u, 2u, 1u);   /* fsub f1, f2, f1 */
label_8068A5A0:;
    ppc_fp_available_inline(cpu, 0x8068A5A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdiv(cpu, 1u, 1u, 0u);   /* fdiv f1, f1, f0 */
label_8068A5A4:;
    goto label_8068A5FC;   /* b 0x8068A5FC */
label_8068A5A8:;
    ppc_fp_available_inline(cpu, 0x8068A5A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2512);   /* lfd f0,2512(r2) */
label_8068A5AC:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8068A5B0:;
    ppc_fp_available_inline(cpu, 0x8068A5B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsub(cpu, 1u, 3u, 0u);   /* fsub f1, f3, f0 */
label_8068A5B4:;
    ppc_fp_available_inline(cpu, 0x8068A5B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 0u, 0u, 3u);   /* fadd f0, f0, f3 */
label_8068A5B8:;
    ppc_fp_available_inline(cpu, 0x8068A5B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdiv(cpu, 1u, 1u, 0u);   /* fdiv f1, f1, f0 */
label_8068A5BC:;
    goto label_8068A5FC;   /* b 0x8068A5FC */
label_8068A5C0:;
    cpu->gpr[3] = 0x40040000u;   /* lis r3,16388 */
label_8068A5C4:;
    cpu->gpr[0] = cpu->gpr[3] + 4294934528u;   /* addi r0,r3,-32768 */
label_8068A5C8:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r0 */
label_8068A5CC:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8068A5F0;   /* 4, 0, 0x8068A5F0 */
label_8068A5D0:;
    ppc_fp_available_inline(cpu, 0x8068A5D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2528);   /* lfd f2,2528(r2) */
label_8068A5D4:;
    cpu->gpr[0] = 2u;   /* li r0,2 */
label_8068A5D8:;
    ppc_fp_available_inline(cpu, 0x8068A5D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2512);   /* lfd f0,2512(r2) */
label_8068A5DC:;
    ppc_fp_available_inline(cpu, 0x8068A5DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 1u, 2u, 3u);   /* fmul f1, f2, f3 */
label_8068A5E0:;
    ppc_fp_available_inline(cpu, 0x8068A5E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsub(cpu, 2u, 3u, 2u);   /* fsub f2, f3, f2 */
label_8068A5E4:;
    ppc_fp_available_inline(cpu, 0x8068A5E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 0u, 0u, 1u);   /* fadd f0, f0, f1 */
label_8068A5E8:;
    ppc_fp_available_inline(cpu, 0x8068A5E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdiv(cpu, 1u, 2u, 0u);   /* fdiv f1, f2, f0 */
label_8068A5EC:;
    goto label_8068A5FC;   /* b 0x8068A5FC */
label_8068A5F0:;
    ppc_fp_available_inline(cpu, 0x8068A5F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2536);   /* lfd f0,2536(r2) */
label_8068A5F4:;
    cpu->gpr[0] = 3u;   /* li r0,3 */
label_8068A5F8:;
    ppc_fp_available_inline(cpu, 0x8068A5F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdiv(cpu, 1u, 0u, 3u);   /* fdiv f1, f0, f3 */
label_8068A5FC:;
    ppc_fp_available_inline(cpu, 0x8068A5FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 0u, 1u, 1u);   /* fmul f0, f1, f1 */
label_8068A600:;
    cpu->gpr[3] = cpu->gpr[5] + 64u;   /* addi r3,r5,64 */
label_8068A604:;
    ppc_fp_available_inline(cpu, 0x8068A604);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = tls_ldf64(cpu, cpu->gpr[3] + (u32)(s32)80);   /* lfd f3,80(r3) */
label_8068A608:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8068A60C:;
    ppc_fp_available_inline(cpu, 0x8068A60C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lfd f2,72(r3) */
label_8068A610:;
    ppc_fp_available_inline(cpu, 0x8068A610);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[11] = tls_ldf64(cpu, cpu->gpr[3] + (u32)(s32)64);   /* lfd f11,64(r3) */
label_8068A614:;
    ppc_fp_available_inline(cpu, 0x8068A614);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 13u, 0u, 0u);   /* fmul f13, f0, f0 */
label_8068A618:;
    ppc_fp_available_inline(cpu, 0x8068A618);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = tls_ldf64(cpu, cpu->gpr[3] + (u32)(s32)56);   /* lfd f5,56(r3) */
label_8068A61C:;
    ppc_fp_available_inline(cpu, 0x8068A61C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[10] = tls_ldf64(cpu, cpu->gpr[3] + (u32)(s32)48);   /* lfd f10,48(r3) */
label_8068A620:;
    ppc_fp_available_inline(cpu, 0x8068A620);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = tls_ldf64(cpu, cpu->gpr[3] + (u32)(s32)40);   /* lfd f4,40(r3) */
label_8068A624:;
    ppc_fp_available_inline(cpu, 0x8068A624);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[9] = tls_ldf64(cpu, cpu->gpr[3] + (u32)(s32)32);   /* lfd f9,32(r3) */
label_8068A628:;
    ppc_fp_available_inline(cpu, 0x8068A628);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 12u, 13u, 3u);   /* fmul f12, f13, f3 */
label_8068A62C:;
    ppc_fp_available_inline(cpu, 0x8068A62C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = tls_ldf64(cpu, cpu->gpr[3] + (u32)(s32)24);   /* lfd f3,24(r3) */
label_8068A630:;
    ppc_fp_available_inline(cpu, 0x8068A630);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 6u, 13u, 2u);   /* fmul f6, f13, f2 */
label_8068A634:;
    ppc_fp_available_inline(cpu, 0x8068A634);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = tls_ldf64(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lfd f8,16(r3) */
label_8068A638:;
    ppc_fp_available_inline(cpu, 0x8068A638);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lfd f2,8(r3) */
label_8068A63C:;
    ppc_fp_available_inline(cpu, 0x8068A63C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 11u, 11u, 12u);   /* fadd f11, f11, f12 */
label_8068A640:;
    ppc_fp_available_inline(cpu, 0x8068A640);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = tls_ldf64(cpu, cpu->gpr[5] + (u32)(s32)64);   /* lfd f7,64(r5) */
label_8068A644:;
    ppc_fp_available_inline(cpu, 0x8068A644);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 5u, 5u, 6u);   /* fadd f5, f5, f6 */
label_8068A648:;
    ppc_fp_available_inline(cpu, 0x8068A648);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 6u, 13u, 11u);   /* fmul f6, f13, f11 */
label_8068A64C:;
    ppc_fp_available_inline(cpu, 0x8068A64C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 5u, 13u, 5u);   /* fmul f5, f13, f5 */
label_8068A650:;
    ppc_fp_available_inline(cpu, 0x8068A650);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 6u, 10u, 6u);   /* fadd f6, f10, f6 */
label_8068A654:;
    ppc_fp_available_inline(cpu, 0x8068A654);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 4u, 4u, 5u);   /* fadd f4, f4, f5 */
label_8068A658:;
    ppc_fp_available_inline(cpu, 0x8068A658);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 5u, 13u, 6u);   /* fmul f5, f13, f6 */
label_8068A65C:;
    ppc_fp_available_inline(cpu, 0x8068A65C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 4u, 13u, 4u);   /* fmul f4, f13, f4 */
label_8068A660:;
    ppc_fp_available_inline(cpu, 0x8068A660);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 5u, 9u, 5u);   /* fadd f5, f9, f5 */
label_8068A664:;
    ppc_fp_available_inline(cpu, 0x8068A664);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 3u, 3u, 4u);   /* fadd f3, f3, f4 */
label_8068A668:;
    ppc_fp_available_inline(cpu, 0x8068A668);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 4u, 13u, 5u);   /* fmul f4, f13, f5 */
label_8068A66C:;
    ppc_fp_available_inline(cpu, 0x8068A66C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 3u, 13u, 3u);   /* fmul f3, f13, f3 */
label_8068A670:;
    ppc_fp_available_inline(cpu, 0x8068A670);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 4u, 8u, 4u);   /* fadd f4, f8, f4 */
label_8068A674:;
    ppc_fp_available_inline(cpu, 0x8068A674);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 2u, 2u, 3u);   /* fadd f2, f2, f3 */
label_8068A678:;
    ppc_fp_available_inline(cpu, 0x8068A678);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 3u, 13u, 4u);   /* fmul f3, f13, f4 */
label_8068A67C:;
    ppc_fp_available_inline(cpu, 0x8068A67C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 4u, 13u, 2u);   /* fmul f4, f13, f2 */
label_8068A680:;
    ppc_fp_available_inline(cpu, 0x8068A680);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 2u, 7u, 3u);   /* fadd f2, f7, f3 */
label_8068A684:;
    ppc_fp_available_inline(cpu, 0x8068A684);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 0u, 0u, 2u);   /* fmul f0, f0, f2 */
label_8068A688:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8068A69C;   /* 4, 0, 0x8068A69C */
label_8068A68C:;
    ppc_fp_available_inline(cpu, 0x8068A68C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 0u, 0u, 4u);   /* fadd f0, f0, f4 */
label_8068A690:;
    ppc_fp_available_inline(cpu, 0x8068A690);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 0u, 1u, 0u);   /* fmul f0, f1, f0 */
label_8068A694:;
    ppc_fp_available_inline(cpu, 0x8068A694);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsub(cpu, 1u, 1u, 0u);   /* fsub f1, f1, f0 */
label_8068A698:;
    goto label_8068A6D0;   /* b 0x8068A6D0 */
label_8068A69C:;
    ppc_fp_available_inline(cpu, 0x8068A69C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 0u, 0u, 4u);   /* fadd f0, f0, f4 */
label_8068A6A0:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 3) & 0xFFFFFFF8u;   /* rlwinm r0, r0, 3, 0, 28 */
label_8068A6A4:;
    cpu->gpr[3] = cpu->gpr[5] + 32u;   /* addi r3,r5,32 */
label_8068A6A8:;
    cpu->gpr[4] = cpu->gpr[5] + 0u;   /* addi r4,r5,0 */
label_8068A6AC:;
    ppc_fp_available_inline(cpu, 0x8068A6AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lfdx f2, r3, r0 */
label_8068A6B0:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_8068A6B4:;
    ppc_fp_available_inline(cpu, 0x8068A6B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 3u, 1u, 0u);   /* fmul f3, f1, f0 */
label_8068A6B8:;
    ppc_fp_available_inline(cpu, 0x8068A6B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[4] + cpu->gpr[0]);   /* lfdx f0, r4, r0 */
label_8068A6BC:;
    ppc_fp_available_inline(cpu, 0x8068A6BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsub(cpu, 2u, 3u, 2u);   /* fsub f2, f3, f2 */
label_8068A6C0:;
    ppc_fp_available_inline(cpu, 0x8068A6C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsub(cpu, 1u, 2u, 1u);   /* fsub f1, f2, f1 */
label_8068A6C4:;
    ppc_fp_available_inline(cpu, 0x8068A6C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsub(cpu, 1u, 0u, 1u);   /* fsub f1, f0, f1 */
label_8068A6C8:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8068A6D0;   /* 4, 0, 0x8068A6D0 */
label_8068A6CC:;
    ppc_fp_available_inline(cpu, 0x8068A6CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[1]) ^ 0x8000000000000000ull);   /* fneg f1, f1 */
label_8068A6D0:;
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
label_8068A6D4:;
    return cpu->lr;   /* blr */
}
