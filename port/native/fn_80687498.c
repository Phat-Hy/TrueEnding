/* Port of fn_80687498 (0x80687498, fn_80687498.c) - 3 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80687498  tls_native_fn_80687498  pc  none   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x80687514  tls_native_fn_80687514  pc  none  ret:52   # piece 1 (returns the caller's lr from r1+52 - 4 columns?)
// PORT-ROW: 0x80687680  tls_native_fn_80687680  pc  none  ret:52   # piece 2 (returns the caller's lr from r1+52 - 4 columns?)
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

u32 tls_native_fn_80687498(CPUState* cpu) {
    goto label_80687498;   /* the region is a graph: enter at the row's pc */
label_80687498:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-48; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -48(r1) */
label_8068749C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_806874A0:;
    cpu->gpr[3] = 0x7FF00000u;   /* lis r3,32752 */
label_806874A4:;
    ppc_fp_available_inline(cpu, 0x806874A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->fpr[2]);   /* stfd f2,16(r1) */
label_806874A8:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r8,20(r1) */
label_806874AC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
label_806874B0:;
    cpu->gpr[0] = 0u - cpu->gpr[8];   /* neg r0, r8 */
label_806874B4:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r4,16(r1) */
label_806874B8:;
    cpu->gpr[0] = cpu->gpr[8] | cpu->gpr[0];   /* or r0, r8, r0 */
label_806874BC:;
    ppc_fp_available_inline(cpu, 0x806874BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->fpr[1]);   /* stfd f1,8(r1) */
label_806874C0:;
    cpu->gpr[6] = cpu->gpr[4] & 0x7FFFFFFFu;   /* rlwinm r6,r4,0,1,31 */
label_806874C4:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r0, r0, 1, 31, 31 */
label_806874C8:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r5,8(r1) */
label_806874CC:;
    cpu->gpr[0] = cpu->gpr[6] | cpu->gpr[0];   /* or r0, r6, r0 */
label_806874D0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)44, cpu->gpr[31]);   /* stw r31,44(r1) */
label_806874D4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r3 */
label_806874D8:;
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r9,12(r1) */
label_806874DC:;
    cpu->gpr[7] = cpu->gpr[5] & 0x7FFFFFFFu;   /* rlwinm r7,r5,0,1,31 */
label_806874E0:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_806874FC;   /* 12, 1, 0x806874FC */
label_806874E4:;
    cpu->gpr[0] = 0u - cpu->gpr[9];   /* neg r0, r9 */
label_806874E8:;
    cpu->gpr[0] = cpu->gpr[9] | cpu->gpr[0];   /* or r0, r9, r0 */
label_806874EC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r0, r0, 1, 31, 31 */
label_806874F0:;
    cpu->gpr[0] = cpu->gpr[7] | cpu->gpr[0];   /* or r0, r7, r0 */
label_806874F4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r3 */
label_806874F8:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80687504;   /* 4, 1, 0x80687504 */
label_806874FC:;
    ppc_fp_available_inline(cpu, 0x806874FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 1u, 2u, 1u);   /* fadd f1, f2, f1 */
label_80687500:;
    goto label_806876DC;   /* b 0x806876DC */
label_80687504:;
    cpu->gpr[0] = cpu->gpr[4] + 0xC0100000u;   /* addis r0,r4,-16368 */
label_80687508:;
    cpu->gpr[0] = cpu->gpr[0] | cpu->gpr[8];   /* or. r0, r0, r8 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8068750C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80687518;   /* 4, 2, 0x80687518 */
label_80687510:;
    cpu->lr = 0x80687514u;   /* continuation of the call at 80687510 */
    return 0x8068A4A8u;
label_80687518:;
    cpu->gpr[0] = cpu->gpr[7] | cpu->gpr[9];   /* or. r0, r7, r9 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8068751C:;
    cpu->gpr[31] = tls_rotl32(cpu->gpr[4], 2) & 0x00000002u;   /* rlwinm r31, r4, 2, 30, 30 */
label_80687520:;
    { u32 rot = tls_rotl32(cpu->gpr[5], 1u);
      cpu->gpr[31] = (cpu->gpr[31] & 0xFFFFFFFEu) | (rot & 0x00000001u); }   /* rlwimi r31, r5, 1, 31, 31 */
label_80687524:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80687558;   /* 4, 2, 0x80687558 */
label_80687528:;
    { u32 val_a = (u32)(cpu->gpr[31]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r31, 0x0001 */
label_8068752C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_806876DC;   /* 4, 1, 0x806876DC */
label_80687530:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 2 */
label_80687534:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80687548;   /* 12, 2, 0x80687548 */
label_80687538:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 3 */
label_8068753C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80687550;   /* 12, 2, 0x80687550 */
label_80687540:;
    goto label_80687558;   /* b 0x80687558 */
label_80687548:;
    ppc_fp_available_inline(cpu, 0x80687548);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)1632);   /* lfd f1,1632(r2) */
label_8068754C:;
    goto label_806876DC;   /* b 0x806876DC */
label_80687550:;
    ppc_fp_available_inline(cpu, 0x80687550);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)1640);   /* lfd f1,1640(r2) */
label_80687554:;
    goto label_806876DC;   /* b 0x806876DC */
label_80687558:;
    cpu->gpr[0] = cpu->gpr[6] | cpu->gpr[8];   /* or. r0, r6, r8 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8068755C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80687578;   /* 4, 2, 0x80687578 */
label_80687560:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_80687564:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80687570;   /* 4, 0, 0x80687570 */
label_80687568:;
    ppc_fp_available_inline(cpu, 0x80687568);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)1648);   /* lfd f1,1648(r2) */
label_8068756C:;
    goto label_806876DC;   /* b 0x806876DC */
label_80687570:;
    ppc_fp_available_inline(cpu, 0x80687570);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)1656);   /* lfd f1,1656(r2) */
label_80687574:;
    goto label_806876DC;   /* b 0x806876DC */
label_80687578:;
    cpu->gpr[0] = cpu->gpr[6] + 0x80100000u;   /* addis r0,r6,-32752 */
label_8068757C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_80687580:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80687618;   /* 4, 2, 0x80687618 */
label_80687584:;
    cpu->gpr[0] = cpu->gpr[7] + 0x80100000u;   /* addis r0,r7,-32752 */
label_80687588:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_8068758C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806875D4;   /* 4, 2, 0x806875D4 */
label_80687590:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 0 */
label_80687594:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806875B4;   /* 12, 2, 0x806875B4 */
label_80687598:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 1 */
label_8068759C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806875BC;   /* 12, 2, 0x806875BC */
label_806875A0:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 2 */
label_806875A4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806875C4;   /* 12, 2, 0x806875C4 */
label_806875A8:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 3 */
label_806875AC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806875CC;   /* 12, 2, 0x806875CC */
label_806875B0:;
    goto label_80687618;   /* b 0x80687618 */
label_806875B4:;
    ppc_fp_available_inline(cpu, 0x806875B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)1664);   /* lfd f1,1664(r2) */
label_806875B8:;
    goto label_806876DC;   /* b 0x806876DC */
label_806875BC:;
    ppc_fp_available_inline(cpu, 0x806875BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)1672);   /* lfd f1,1672(r2) */
label_806875C0:;
    goto label_806876DC;   /* b 0x806876DC */
label_806875C4:;
    ppc_fp_available_inline(cpu, 0x806875C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)1680);   /* lfd f1,1680(r2) */
label_806875C8:;
    goto label_806876DC;   /* b 0x806876DC */
label_806875CC:;
    ppc_fp_available_inline(cpu, 0x806875CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)1688);   /* lfd f1,1688(r2) */
label_806875D0:;
    goto label_806876DC;   /* b 0x806876DC */
label_806875D4:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 0 */
label_806875D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806875F8;   /* 12, 2, 0x806875F8 */
label_806875DC:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 1 */
label_806875E0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80687600;   /* 12, 2, 0x80687600 */
label_806875E4:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 2 */
label_806875E8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80687608;   /* 12, 2, 0x80687608 */
label_806875EC:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 3 */
label_806875F0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80687610;   /* 12, 2, 0x80687610 */
label_806875F4:;
    goto label_80687618;   /* b 0x80687618 */
label_806875F8:;
    ppc_fp_available_inline(cpu, 0x806875F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)1696);   /* lfd f1,1696(r2) */
label_806875FC:;
    goto label_806876DC;   /* b 0x806876DC */
label_80687600:;
    ppc_fp_available_inline(cpu, 0x80687600);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)1704);   /* lfd f1,1704(r2) */
label_80687604:;
    goto label_806876DC;   /* b 0x806876DC */
label_80687608:;
    ppc_fp_available_inline(cpu, 0x80687608);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)1632);   /* lfd f1,1632(r2) */
label_8068760C:;
    goto label_806876DC;   /* b 0x806876DC */
label_80687610:;
    ppc_fp_available_inline(cpu, 0x80687610);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)1640);   /* lfd f1,1640(r2) */
label_80687614:;
    goto label_806876DC;   /* b 0x806876DC */
label_80687618:;
    cpu->gpr[0] = cpu->gpr[7] + 0x80100000u;   /* addis r0,r7,-32752 */
label_8068761C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_80687620:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8068763C;   /* 4, 2, 0x8068763C */
label_80687624:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_80687628:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80687634;   /* 4, 0, 0x80687634 */
label_8068762C:;
    ppc_fp_available_inline(cpu, 0x8068762C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)1648);   /* lfd f1,1648(r2) */
label_80687630:;
    goto label_806876DC;   /* b 0x806876DC */
label_80687634:;
    ppc_fp_available_inline(cpu, 0x80687634);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)1656);   /* lfd f1,1656(r2) */
label_80687638:;
    goto label_806876DC;   /* b 0x806876DC */
label_8068763C:;
    cpu->gpr[0] = cpu->gpr[7] - cpu->gpr[6];   /* subf r0, r6, r7 */
label_80687640:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[0] = (u32)((s32)value >> 20u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 20u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r0, 20 */
label_80687644:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(60u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 60 */
label_80687648:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80687658;   /* 4, 1, 0x80687658 */
label_8068764C:;
    ppc_fp_available_inline(cpu, 0x8068764C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)1656);   /* lfd f1,1656(r2) */
label_80687650:;
    ppc_fp_available_inline(cpu, 0x80687650);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->fpr[1]);   /* stfd f1,24(r1) */
label_80687654:;
    goto label_80687684;   /* b 0x80687684 */
label_80687658:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_8068765C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80687674;   /* 4, 0, 0x80687674 */
label_80687660:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4294967236u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, -60 */
label_80687664:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80687674;   /* 4, 0, 0x80687674 */
label_80687668:;
    ppc_fp_available_inline(cpu, 0x80687668);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)1696);   /* lfd f1,1696(r2) */
label_8068766C:;
    ppc_fp_available_inline(cpu, 0x8068766C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->fpr[1]);   /* stfd f1,24(r1) */
label_80687670:;
    goto label_80687684;   /* b 0x80687684 */
label_80687674:;
    ppc_fp_available_inline(cpu, 0x80687674);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdiv(cpu, 0u, 1u, 2u);   /* fdiv f0, f1, f2 */
label_80687678:;
    ppc_fp_available_inline(cpu, 0x80687678);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[0]) & 0x7FFFFFFFFFFFFFFFull);   /* fabs f1, f0 */
label_8068767C:;
    cpu->lr = 0x80687680u;   /* continuation of the call at 8068767C */
    return 0x8068A4A8u;
label_80687684:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 0 */
label_80687688:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806876DC;   /* 12, 2, 0x806876DC */
label_8068768C:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 1 */
label_80687690:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806876A4;   /* 12, 2, 0x806876A4 */
label_80687694:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 2 */
label_80687698:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806876B8;   /* 12, 2, 0x806876B8 */
label_8068769C:;
    goto label_806876CC;   /* b 0x806876CC */
label_806876A4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r0,24(r1) */
label_806876A8:;
    cpu->gpr[0] = cpu->gpr[0] ^ 0x80000000u;   /* xoris r0, r0, 0x8000 */
label_806876AC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[0]);   /* stw r0,24(r1) */
label_806876B0:;
    ppc_fp_available_inline(cpu, 0x806876B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lfd f1,24(r1) */
label_806876B4:;
    goto label_806876DC;   /* b 0x806876DC */
label_806876B8:;
    ppc_fp_available_inline(cpu, 0x806876B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)1712);   /* lfd f2,1712(r2) */
label_806876BC:;
    ppc_fp_available_inline(cpu, 0x806876BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)1632);   /* lfd f0,1632(r2) */
label_806876C0:;
    ppc_fp_available_inline(cpu, 0x806876C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsub(cpu, 1u, 1u, 2u);   /* fsub f1, f1, f2 */
label_806876C4:;
    ppc_fp_available_inline(cpu, 0x806876C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsub(cpu, 1u, 0u, 1u);   /* fsub f1, f0, f1 */
label_806876C8:;
    goto label_806876DC;   /* b 0x806876DC */
label_806876CC:;
    ppc_fp_available_inline(cpu, 0x806876CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)1712);   /* lfd f2,1712(r2) */
label_806876D0:;
    ppc_fp_available_inline(cpu, 0x806876D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)1632);   /* lfd f0,1632(r2) */
label_806876D4:;
    ppc_fp_available_inline(cpu, 0x806876D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsub(cpu, 1u, 1u, 2u);   /* fsub f1, f1, f2 */
label_806876D8:;
    ppc_fp_available_inline(cpu, 0x806876D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsub(cpu, 1u, 1u, 0u);   /* fsub f1, f1, f0 */
label_806876DC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_806876E0:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)44);   /* lwz r31,44(r1) */
label_806876E4:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_806876E8:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_806876EC:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80687514(CPUState* cpu) {
    goto label_80687514;   /* the region is a graph: enter at the row's pc */
label_80687514:;
    goto label_806876DC;   /* b 0x806876DC */
label_806876DC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_806876E0:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)44);   /* lwz r31,44(r1) */
label_806876E4:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_806876E8:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_806876EC:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80687680(CPUState* cpu) {
    goto label_80687680;   /* the region is a graph: enter at the row's pc */
label_80687680:;
    ppc_fp_available_inline(cpu, 0x80687680);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->fpr[1]);   /* stfd f1,24(r1) */
label_80687684:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 0 */
label_80687688:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806876DC;   /* 12, 2, 0x806876DC */
label_8068768C:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 1 */
label_80687690:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806876A4;   /* 12, 2, 0x806876A4 */
label_80687694:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 2 */
label_80687698:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806876B8;   /* 12, 2, 0x806876B8 */
label_8068769C:;
    goto label_806876CC;   /* b 0x806876CC */
label_806876A4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r0,24(r1) */
label_806876A8:;
    cpu->gpr[0] = cpu->gpr[0] ^ 0x80000000u;   /* xoris r0, r0, 0x8000 */
label_806876AC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[0]);   /* stw r0,24(r1) */
label_806876B0:;
    ppc_fp_available_inline(cpu, 0x806876B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lfd f1,24(r1) */
label_806876B4:;
    goto label_806876DC;   /* b 0x806876DC */
label_806876B8:;
    ppc_fp_available_inline(cpu, 0x806876B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)1712);   /* lfd f2,1712(r2) */
label_806876BC:;
    ppc_fp_available_inline(cpu, 0x806876BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)1632);   /* lfd f0,1632(r2) */
label_806876C0:;
    ppc_fp_available_inline(cpu, 0x806876C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsub(cpu, 1u, 1u, 2u);   /* fsub f1, f1, f2 */
label_806876C4:;
    ppc_fp_available_inline(cpu, 0x806876C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsub(cpu, 1u, 0u, 1u);   /* fsub f1, f0, f1 */
label_806876C8:;
    goto label_806876DC;   /* b 0x806876DC */
label_806876CC:;
    ppc_fp_available_inline(cpu, 0x806876CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)1712);   /* lfd f2,1712(r2) */
label_806876D0:;
    ppc_fp_available_inline(cpu, 0x806876D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)1632);   /* lfd f0,1632(r2) */
label_806876D4:;
    ppc_fp_available_inline(cpu, 0x806876D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsub(cpu, 1u, 1u, 2u);   /* fsub f1, f1, f2 */
label_806876D8:;
    ppc_fp_available_inline(cpu, 0x806876D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsub(cpu, 1u, 1u, 0u);   /* fsub f1, f1, f0 */
label_806876DC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_806876E0:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)44);   /* lwz r31,44(r1) */
label_806876E4:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_806876E8:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_806876EC:;
    return cpu->lr;   /* blr */
}
