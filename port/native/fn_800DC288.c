/* Port of str_skipWhitespace (0x800DC288, recomp/native/800DC288_str_skipWhitespace.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800DC288  tls_native_fn_800DC288  pc  none  yield:0x800DC29C,yield:0x800DC318,yield:0x800DC324   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_800DC288(CPUState* cpu) {
    goto label_800DC288;   /* the region is a graph: enter at the row's pc */
label_800DC288:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_800DC28C;   /* b 0x800DC28C */
label_800DC28C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[5] = 0x80730000u;   /* lis r5,-32653 */
label_800DC290:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
label_800DC294:;
    cpu->gpr[5] = cpu->gpr[5] + 18544u;   /* addi r5,r5,18544 */
label_800DC298:;
    cpu->downcount -= 4u; goto label_800DC2A0;   /* b 0x800DC2A0 */
label_800DC29C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[3] + 1u;   /* addi r3,r3,1 */
label_800DC2A0:;
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lbz r6,0(r3) */
label_800DC2A4:;
    cpu->gpr[4] = (u32)(s32)(s8)cpu->gpr[6];   /* extsb r4, r6 */
label_800DC2A8:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(32u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 32 */
label_800DC2AC:;
    if ((cpu->cr & 0x20000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800DC29Cu;   /* loop yield: hand the head back */
        goto label_800DC29C;
    }   /* 12, 2, 0x800DC29C */
label_800DC2B0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[6] + 4294967248u;   /* addi r0,r6,-48 */
label_800DC2B4:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800DC2B8:;
    cpu->gpr[0] = cpu->gpr[0] & 0x000000FFu;   /* rlwinm r0,r0,0,24,31 */
label_800DC2BC:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(9u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0009 */
label_800DC2C0:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800DC2DC;   /* 4, 1, 0x800DC2DC */
label_800DC2C4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(45u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 45 */
label_800DC2C8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800DC2DC;   /* 12, 2, 0x800DC2DC */
label_800DC2CC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(46u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 46 */
label_800DC2D0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800DC2DC;   /* 12, 2, 0x800DC2DC */
label_800DC2D4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x800DC2D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29512);   /* lfs f1,-29512(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800DC2D8:;
    goto label_800DC3C0;   /* b 0x800DC3C0 */
label_800DC2DC:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x800DC2DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = tls_ldf64(cpu, cpu->gpr[5] + (u32)(s32)8);   /* lfd f5,8(r5) */
label_800DC2E0:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[6];   /* extsb r0, r6 */
label_800DC2E4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(45u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 45 */
label_800DC2E8:;
    ppc_fp_available_inline(cpu, 0x800DC2E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = tls_ldf64(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lfd f4,0(r5) */
label_800DC2EC:;
    ppc_fp_available_inline(cpu, 0x800DC2EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = cpu->fpr[5];   /* fmr f6, f5 */
label_800DC2F0:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_800DC2F4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800DC300;   /* 4, 2, 0x800DC300 */
label_800DC2F8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x800DC2F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = tls_ldf64(cpu, cpu->gpr[5] + (u32)(s32)16);   /* lfd f5,16(r5) */
label_800DC2FC:;
    cpu->gpr[7] = 1u;   /* li r7,1 */
label_800DC300:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x800DC300);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[5] + (u32)(s32)32);   /* lfd f2,32(r5) */
label_800DC304:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[7];   /* add r3, r3, r7 */
label_800DC308:;
    ppc_fp_available_inline(cpu, 0x800DC308);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[5] + (u32)(s32)40);   /* lfd f1,40(r5) */
label_800DC30C:;
    cpu->gpr[4] = 0x43300000u;   /* lis r4,17200 */
label_800DC310:;
    ppc_fp_available_inline(cpu, 0x800DC310);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = tls_ldf64(cpu, cpu->gpr[5] + (u32)(s32)24);   /* lfd f3,24(r5) */
label_800DC314:;
    goto label_800DC388;   /* b 0x800DC388 */
label_800DC318:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 1u;   /* li r6,1 */
label_800DC31C:;
    cpu->gpr[3] = cpu->gpr[3] + 1u;   /* addi r3,r3,1 */
label_800DC320:;
    goto label_800DC388;   /* b 0x800DC388 */
label_800DC324:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_800DC328:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800DC35C;   /* 4, 2, 0x800DC35C */
label_800DC32C:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lbz r0,0(r3) */
label_800DC330:;
    ppc_fp_available_inline(cpu, 0x800DC330);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 4u, 4u, 3u);   /* fmul f4, f4, f3 */
label_800DC334:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[4]);   /* stw r4,8(r1) */
label_800DC338:;
    cpu->gpr[3] = cpu->gpr[3] + 1u;   /* addi r3,r3,1 */
label_800DC33C:;
    cpu->gpr[5] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r5, r0 */
label_800DC340:;
    cpu->gpr[0] = cpu->gpr[5] + 4294967248u;   /* addi r0,r5,-48 */
label_800DC344:;
    cpu->gpr[0] = cpu->gpr[0] ^ 0x80000000u;   /* xoris r0, r0, 0x8000 */
label_800DC348:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r1) */
label_800DC34C:;
    ppc_fp_available_inline(cpu, 0x800DC34C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lfd f0,8(r1) */
label_800DC350:;
    ppc_fp_available_inline(cpu, 0x800DC350);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 0u, 1u);   /* fsubs f0, f0, f1 */
label_800DC354:;
    ppc_fp_available_inline(cpu, 0x800DC354);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 4u, 4u, 0u);   /* fadd f4, f4, f0 */
label_800DC358:;
    goto label_800DC388;   /* b 0x800DC388 */
label_800DC35C:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lbz r0,0(r3) */
label_800DC360:;
    ppc_fp_available_inline(cpu, 0x800DC360);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 6u, 6u, 2u);   /* fmul f6, f6, f2 */
label_800DC364:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[4]);   /* stw r4,8(r1) */
label_800DC368:;
    cpu->gpr[3] = cpu->gpr[3] + 1u;   /* addi r3,r3,1 */
label_800DC36C:;
    cpu->gpr[5] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r5, r0 */
label_800DC370:;
    cpu->gpr[0] = cpu->gpr[5] + 4294967248u;   /* addi r0,r5,-48 */
label_800DC374:;
    cpu->gpr[0] = cpu->gpr[0] ^ 0x80000000u;   /* xoris r0, r0, 0x8000 */
label_800DC378:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r1) */
label_800DC37C:;
    ppc_fp_available_inline(cpu, 0x800DC37C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lfd f0,8(r1) */
label_800DC380:;
    ppc_fp_available_inline(cpu, 0x800DC380);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 0u, 1u);   /* fsubs f0, f0, f1 */
label_800DC384:;
    ppc_fp_available_inline(cpu, 0x800DC384);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[6], cpu->fpr[0], cpu->fpr[4], false, false, false, &r)) cpu->fpr[4] = r; }   /* fmadd f4, f6, f0, f4 */
label_800DC388:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lbz r5,0(r3) */
label_800DC38C:;
    cpu->gpr[0] = cpu->gpr[5] + 4294967248u;   /* addi r0,r5,-48 */
label_800DC390:;
    cpu->gpr[0] = cpu->gpr[0] & 0x000000FFu;   /* rlwinm r0,r0,0,24,31 */
label_800DC394:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(9u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0009 */
label_800DC398:;
    if ((cpu->cr & 0x40000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800DC324u;   /* loop yield: hand the head back */
        goto label_800DC324;
    }   /* 4, 1, 0x800DC324 */
label_800DC39C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[5];   /* extsb r0, r5 */
label_800DC3A0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(46u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 46 */
label_800DC3A4:;
    if ((cpu->cr & 0x20000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800DC318u;   /* loop yield: hand the head back */
        goto label_800DC318;
    }   /* 12, 2, 0x800DC318 */
label_800DC3A8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x800DC3A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 1u, 4u, 5u);   /* fmul f1, f4, f5 */
label_800DC3AC:;
    ppc_fp_available_inline(cpu, 0x800DC3AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29508);   /* lfs f0,-29508(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800DC3B0:;
    ppc_fp_available_inline(cpu, 0x800DC3B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 1u, 1u);   /* frsp f1, f1 */
label_800DC3B4:;
    ppc_fp_available_inline(cpu, 0x800DC3B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[1], false);   /* fcmpu cr0, f0, f1 */
label_800DC3B8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800DC3C0;   /* 4, 2, 0x800DC3C0 */
label_800DC3BC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x800DC3BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29512);   /* lfs f1,-29512(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800DC3C0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
label_800DC3C4:;
    return cpu->lr;   /* blr */
}
