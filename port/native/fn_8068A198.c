/* Port of fn_8068A198 (0x8068A198, recomp/native/8068A198_fn_8068A198.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8068A198  tls_native_fn_8068A198  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_8068A198(CPUState* cpu) {
    goto label_8068A198;   /* the region is a graph: enter at the row's pc */
label_8068A198:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
label_8068A19C:;
    cpu->gpr[0] = 0x3E400000u;   /* lis r0,15936 */
label_8068A1A0:;
    ppc_fp_available_inline(cpu, 0x8068A1A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->fpr[1]);   /* stfd f1,8(r1) */
label_8068A1A4:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r4,8(r1) */
label_8068A1A8:;
    cpu->gpr[4] = cpu->gpr[4] & 0x7FFFFFFFu;   /* rlwinm r4,r4,0,1,31 */
label_8068A1AC:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r0 */
label_8068A1B0:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8068A1CC;   /* 4, 0, 0x8068A1CC */
label_8068A1B4:;
    ppc_fp_available_inline(cpu, 0x8068A1B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[1], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f1 */
label_8068A1B8:;
    ppc_fp_available_inline(cpu, 0x8068A1B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->fpr[0]);   /* stfd f0,16(r1) */
label_8068A1BC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
label_8068A1C0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8068A1C4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8068A1CC;   /* 4, 2, 0x8068A1CC */
label_8068A1C8:;
    goto label_8068A250;   /* b 0x8068A250 */
label_8068A1CC:;
    ppc_fp_available_inline(cpu, 0x8068A1CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 7u, 1u, 1u);   /* fmul f7, f1, f1 */
label_8068A1D0:;
    ppc_fp_available_inline(cpu, 0x8068A1D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2424);   /* lfd f0,2424(r2) */
label_8068A1D4:;
    ppc_fp_available_inline(cpu, 0x8068A1D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2416);   /* lfd f5,2416(r2) */
label_8068A1D8:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8068A1DC:;
    ppc_fp_available_inline(cpu, 0x8068A1DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2408);   /* lfd f4,2408(r2) */
label_8068A1E0:;
    ppc_fp_available_inline(cpu, 0x8068A1E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2400);   /* lfd f3,2400(r2) */
label_8068A1E4:;
    ppc_fp_available_inline(cpu, 0x8068A1E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 6u, 0u, 7u);   /* fmul f6, f0, f7 */
label_8068A1E8:;
    ppc_fp_available_inline(cpu, 0x8068A1E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2392);   /* lfd f0,2392(r2) */
label_8068A1EC:;
    ppc_fp_available_inline(cpu, 0x8068A1EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 8u, 7u, 1u);   /* fmul f8, f7, f1 */
label_8068A1F0:;
    ppc_fp_available_inline(cpu, 0x8068A1F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 5u, 5u, 6u);   /* fadd f5, f5, f6 */
label_8068A1F4:;
    ppc_fp_available_inline(cpu, 0x8068A1F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 5u, 7u, 5u);   /* fmul f5, f7, f5 */
label_8068A1F8:;
    ppc_fp_available_inline(cpu, 0x8068A1F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 4u, 4u, 5u);   /* fadd f4, f4, f5 */
label_8068A1FC:;
    ppc_fp_available_inline(cpu, 0x8068A1FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 4u, 7u, 4u);   /* fmul f4, f7, f4 */
label_8068A200:;
    ppc_fp_available_inline(cpu, 0x8068A200);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 3u, 3u, 4u);   /* fadd f3, f3, f4 */
label_8068A204:;
    ppc_fp_available_inline(cpu, 0x8068A204);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 3u, 7u, 3u);   /* fmul f3, f7, f3 */
label_8068A208:;
    ppc_fp_available_inline(cpu, 0x8068A208);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 0u, 0u, 3u);   /* fadd f0, f0, f3 */
label_8068A20C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8068A228;   /* 4, 2, 0x8068A228 */
label_8068A210:;
    ppc_fp_available_inline(cpu, 0x8068A210);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 2u, 7u, 0u);   /* fmul f2, f7, f0 */
label_8068A214:;
    ppc_fp_available_inline(cpu, 0x8068A214);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2432);   /* lfd f0,2432(r2) */
label_8068A218:;
    ppc_fp_available_inline(cpu, 0x8068A218);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 0u, 0u, 2u);   /* fadd f0, f0, f2 */
label_8068A21C:;
    ppc_fp_available_inline(cpu, 0x8068A21C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 0u, 8u, 0u);   /* fmul f0, f8, f0 */
label_8068A220:;
    ppc_fp_available_inline(cpu, 0x8068A220);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 1u, 1u, 0u);   /* fadd f1, f1, f0 */
label_8068A224:;
    goto label_8068A250;   /* b 0x8068A250 */
label_8068A228:;
    ppc_fp_available_inline(cpu, 0x8068A228);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2440);   /* lfd f4,2440(r2) */
label_8068A22C:;
    ppc_fp_available_inline(cpu, 0x8068A22C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 3u, 8u, 0u);   /* fmul f3, f8, f0 */
label_8068A230:;
    ppc_fp_available_inline(cpu, 0x8068A230);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2432);   /* lfd f0,2432(r2) */
label_8068A234:;
    ppc_fp_available_inline(cpu, 0x8068A234);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 4u, 4u, 2u);   /* fmul f4, f4, f2 */
label_8068A238:;
    ppc_fp_available_inline(cpu, 0x8068A238);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 0u, 0u, 8u);   /* fmul f0, f0, f8 */
label_8068A23C:;
    ppc_fp_available_inline(cpu, 0x8068A23C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsub(cpu, 3u, 4u, 3u);   /* fsub f3, f4, f3 */
label_8068A240:;
    ppc_fp_available_inline(cpu, 0x8068A240);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 3u, 7u, 3u);   /* fmul f3, f7, f3 */
label_8068A244:;
    ppc_fp_available_inline(cpu, 0x8068A244);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsub(cpu, 2u, 3u, 2u);   /* fsub f2, f3, f2 */
label_8068A248:;
    ppc_fp_available_inline(cpu, 0x8068A248);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsub(cpu, 0u, 2u, 0u);   /* fsub f0, f2, f0 */
label_8068A24C:;
    ppc_fp_available_inline(cpu, 0x8068A24C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsub(cpu, 1u, 1u, 0u);   /* fsub f1, f1, f0 */
label_8068A250:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_8068A254:;
    return cpu->lr;   /* blr */
}
