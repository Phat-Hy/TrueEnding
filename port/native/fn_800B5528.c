/* Port of fn_800B5528 (0x800B5528, game_battle.c) - 3 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800B5528  tls_native_fn_800B5528  pc  none  0x80695E9C	0x800B5544   # piece 0
// PORT-ROW: 0x800B5544  tls_native_fn_800B5544  pc  none  yield:0x800B543C,yield:0x800B55AC,yield:0x800B5674,yield:0x800B56B8,yield:0x800B5830,yield:0x800B588C,yield:0x800B590C,yield:0x800B5930   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x800B5984  tls_native_fn_800B5984  pc  none  ret:228   # piece 2 (returns the caller's lr from r1+228 - 4 columns?)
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

u32 tls_native_fn_800B5528(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-224; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -224(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)228, cpu->gpr[0]);   /* stw r0,228(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 208u;   /* addi r11,r1,208 */
    ppc_fp_available_inline(cpu, 0x800B5538);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)208, cpu->fpr[31]);   /* stfd f31,208(r1) */
    ppc_fp_available_inline(cpu, 0x800B553C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)216, false, 0u, false, 0x800B553Cu);   /* psq_st f31, 216(r1), 0, 0 */
    cpu->lr = 0x800B5544u;
    return 0x80695E9Cu;
}

u32 tls_native_fn_800B5544(CPUState* cpu) {
    goto label_800B5544;   /* the region is a graph: enter at the row's pc */
label_800B5544:;
    cpu->downcount -= 27u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x800B5544);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lfs f1,0(r4) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800B5548:;
    cpu->gpr[0] = cpu->gpr[5] + 4294967295u;   /* addi r0,r5,-1 */
label_800B554C:;
    ppc_fp_available_inline(cpu, 0x800B554C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lfs f0,4(r4) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B5550:;
    cpu->gpr[23] = cpu->gpr[3];   /* or r23, r3, r3 */
label_800B5554:;
    ppc_fp_available_inline(cpu, 0x800B5554);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[1], true, &r)) cpu->fpr[1] = tls_f64_from_bits(r); }   /* fctiwz f1, f1 */
label_800B5558:;
    cpu->gpr[24] = cpu->gpr[5];   /* or r24, r5, r5 */
label_800B555C:;
    ppc_fp_available_inline(cpu, 0x800B555C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[0], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f0 */
label_800B5560:;
    cpu->gpr[8] = cpu->gpr[4] + 12u;   /* addi r8,r4,12 */
label_800B5564:;
    ppc_fp_available_inline(cpu, 0x800B5564);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)144, cpu->fpr[1]);   /* stfd f1,144(r1) */
label_800B5568:;
    cpu->gpr[9] = cpu->gpr[1] + 24u;   /* addi r9,r1,24 */
label_800B556C:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)148);   /* lwz r7,148(r1) */
label_800B5570:;
    cpu->gpr[11] = 0u;   /* li r11,0 */
label_800B5574:;
    ppc_fp_available_inline(cpu, 0x800B5574);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)152, cpu->fpr[0]);   /* stfd f0,152(r1) */
label_800B5578:;
    cpu->gpr[30] = 0u;   /* li r30,0 */
label_800B557C:;
    cpu->gpr[3] = cpu->gpr[7];   /* or r3, r7, r7 */
label_800B5580:;
    cpu->gpr[10] = 1u;   /* li r10,1 */
label_800B5584:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)156);   /* lwz r6,156(r1) */
label_800B5588:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[7]);   /* stw r7,16(r1) */
label_800B558C:;
    cpu->gpr[29] = cpu->gpr[6];   /* or r29, r6, r6 */
label_800B5590:;
    ppc_fp_available_inline(cpu, 0x800B5590);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lfs f31,8(r4) */
    cpu->ps1[31] = cpu->fpr[31];   /* lfs writes the paired-single half too */
label_800B5594:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[6]);   /* stw r6,20(r1) */
label_800B5598:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[7]);   /* stw r7,12(r1) */
label_800B559C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[7]);   /* stw r7,8(r1) */
label_800B55A0:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_800B55A4:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 1 */
label_800B55A8:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800B5654;   /* 4, 1, 0x800B5654 */
label_800B55AC:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x800B55AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[8] + (u32)(s32)0);   /* lfs f1,0(r8) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800B55B0:;
    ppc_fp_available_inline(cpu, 0x800B55B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[8] + (u32)(s32)4);   /* lfs f0,4(r8) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B55B4:;
    ppc_fp_available_inline(cpu, 0x800B55B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[1], true, &r)) cpu->fpr[1] = tls_f64_from_bits(r); }   /* fctiwz f1, f1 */
label_800B55B8:;
    ppc_fp_available_inline(cpu, 0x800B55B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[8] + (u32)(s32)8);   /* lfs f2,8(r8) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B55BC:;
    ppc_fp_available_inline(cpu, 0x800B55BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[0], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f0 */
label_800B55C0:;
    ppc_fp_available_inline(cpu, 0x800B55C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)152, cpu->fpr[1]);   /* stfd f1,152(r1) */
label_800B55C4:;
    ppc_fp_available_inline(cpu, 0x800B55C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 1u, 31u, 2u);   /* fsubs f1, f31, f2 */
label_800B55C8:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)156);   /* lwz r4,156(r1) */
label_800B55CC:;
    ppc_fp_available_inline(cpu, 0x800B55CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (cpu->fpr[1] >= 0.0) ? cpu->fpr[31] : cpu->fpr[2];   /* fsel f1, f1, f31, f2 */
label_800B55D0:;
    ppc_fp_available_inline(cpu, 0x800B55D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)144, cpu->fpr[0]);   /* stfd f0,144(r1) */
label_800B55D4:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r3 */
label_800B55D8:;
    mem_write32(cpu, cpu->gpr[9] + (u32)(s32)0, cpu->gpr[4]);   /* stw r4,0(r9) */
label_800B55DC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)148);   /* lwz r0,148(r1) */
label_800B55E0:;
    ppc_fp_available_inline(cpu, 0x800B55E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = cpu->fpr[1];   /* fmr f31, f1 */
label_800B55E4:;
    mem_write32(cpu, cpu->gpr[9] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r9) */
label_800B55E8:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800B55F4;   /* 4, 0, 0x800B55F4 */
label_800B55EC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[9];   /* or r3, r9, r9 */
label_800B55F0:;
    goto label_800B55F8;   /* b 0x800B55F8 */
label_800B55F4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800B55F8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[9] + (u32)(s32)0);   /* lwz r0,0(r9) */
label_800B55FC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r3,0(r3) */
label_800B5600:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r7, r0 */
label_800B5604:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[3]);   /* stw r3,8(r1) */
label_800B5608:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800B5614;   /* 4, 0, 0x800B5614 */
label_800B560C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[9];   /* or r4, r9, r9 */
label_800B5610:;
    goto label_800B5618;   /* b 0x800B5618 */
label_800B5614:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[1] + 12u;   /* addi r4,r1,12 */
label_800B5618:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[9] + (u32)(s32)4);   /* lwz r0,4(r9) */
label_800B561C:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r7,0(r4) */
label_800B5620:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[29]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r29 */
label_800B5624:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[7]);   /* stw r7,12(r1) */
label_800B5628:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800B5634;   /* 4, 0, 0x800B5634 */
label_800B562C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[0];   /* or r29, r0, r0 */
label_800B5630:;
    cpu->gpr[11] = cpu->gpr[10];   /* or r11, r10, r10 */
label_800B5634:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r6 */
label_800B5638:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800B5644;   /* 4, 1, 0x800B5644 */
label_800B563C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[0];   /* or r6, r0, r0 */
label_800B5640:;
    cpu->gpr[30] = cpu->gpr[10];   /* or r30, r10, r10 */
label_800B5644:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[8] = cpu->gpr[8] + 12u;   /* addi r8,r8,12 */
label_800B5648:;
    cpu->gpr[9] = cpu->gpr[9] + 8u;   /* addi r9,r9,8 */
label_800B564C:;
    cpu->gpr[10] = cpu->gpr[10] + 1u;   /* addi r10,r10,1 */
label_800B5650:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800B55ACu;   /* loop yield: hand the head back */
        goto label_800B55AC;
    }   /* 16, 0, 0x800B55AC */
label_800B5654:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r29, r6 */
label_800B5658:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800B5974;   /* 12, 2, 0x800B5974 */
label_800B565C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(cpu->gpr[7]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r3, r7 */
label_800B5660:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B5668;   /* 4, 2, 0x800B5668 */
label_800B5664:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_800B5974;   /* b 0x800B5974 */
label_800B5668:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[11];   /* or r7, r11, r11 */
label_800B566C:;
    cpu->gpr[4] = cpu->gpr[1] + 16u;   /* addi r4,r1,16 */
label_800B5670:;
    cpu->downcount -= 5u; goto label_800B5688;   /* b 0x800B5688 */
label_800B5674:;
    cpu->downcount -= 48u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[11] + cpu->gpr[5];   /* add r3, r11, r5 */
label_800B5678:;
    cpu->gpr[3] = cpu->gpr[3] + 1u;   /* addi r3,r3,1 */
label_800B567C:;
    { s32 dividend = (s32)cpu->gpr[3]; s32 divisor = (s32)cpu->gpr[5];
      bool ov = divisor == 0 || ((u32)dividend == 0x80000000u && divisor == -1);
      cpu->gpr[0] = ov ? ((dividend < 0) ? 0xFFFFFFFFu : 0u) : (u32)(dividend / divisor); }   /* divw r0, r3, r5 */
label_800B5680:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * (s32)cpu->gpr[5]);   /* mullw r0, r0, r5 */
label_800B5684:;
    cpu->gpr[11] = cpu->gpr[3] - cpu->gpr[0];   /* subf r11, r0, r3 */
label_800B5688:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[11], 3) & 0xFFFFFFF8u;   /* rlwinm r0, r11, 3, 0, 28 */
label_800B568C:;
    cpu->gpr[3] = cpu->gpr[4] + cpu->gpr[0];   /* add r3, r4, r0 */
label_800B5690:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r0,4(r3) */
label_800B5694:;
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r29, r0 */
label_800B5698:;
    if ((cpu->cr & 0x20000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800B5674u;   /* loop yield: hand the head back */
        goto label_800B5674;
    }   /* 12, 2, 0x800B5674 */
label_800B569C:;
    cpu->downcount -= 50u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[11] + cpu->gpr[5];   /* add r4, r11, r5 */
label_800B56A0:;
    cpu->gpr[3] = cpu->gpr[1] + 16u;   /* addi r3,r1,16 */
label_800B56A4:;
    cpu->gpr[4] = cpu->gpr[4] + 4294967295u;   /* addi r4,r4,-1 */
label_800B56A8:;
    { s32 dividend = (s32)cpu->gpr[4]; s32 divisor = (s32)cpu->gpr[5];
      bool ov = divisor == 0 || ((u32)dividend == 0x80000000u && divisor == -1);
      cpu->gpr[0] = ov ? ((dividend < 0) ? 0xFFFFFFFFu : 0u) : (u32)(dividend / divisor); }   /* divw r0, r4, r5 */
label_800B56AC:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * (s32)cpu->gpr[5]);   /* mullw r0, r0, r5 */
label_800B56B0:;
    cpu->gpr[25] = cpu->gpr[4] - cpu->gpr[0];   /* subf r25, r0, r4 */
label_800B56B4:;
    cpu->downcount -= 5u; goto label_800B56CC;   /* b 0x800B56CC */
label_800B56B8:;
    cpu->downcount -= 48u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[7] + cpu->gpr[5];   /* add r4, r7, r5 */
label_800B56BC:;
    cpu->gpr[4] = cpu->gpr[4] + 4294967295u;   /* addi r4,r4,-1 */
label_800B56C0:;
    { s32 dividend = (s32)cpu->gpr[4]; s32 divisor = (s32)cpu->gpr[5];
      bool ov = divisor == 0 || ((u32)dividend == 0x80000000u && divisor == -1);
      cpu->gpr[0] = ov ? ((dividend < 0) ? 0xFFFFFFFFu : 0u) : (u32)(dividend / divisor); }   /* divw r0, r4, r5 */
label_800B56C4:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * (s32)cpu->gpr[5]);   /* mullw r0, r0, r5 */
label_800B56C8:;
    cpu->gpr[7] = cpu->gpr[4] - cpu->gpr[0];   /* subf r7, r0, r4 */
label_800B56CC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[7], 3) & 0xFFFFFFF8u;   /* rlwinm r0, r7, 3, 0, 28 */
label_800B56D0:;
    cpu->gpr[4] = cpu->gpr[3] + cpu->gpr[0];   /* add r4, r3, r0 */
label_800B56D4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r0,4(r4) */
label_800B56D8:;
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r29, r0 */
label_800B56DC:;
    if ((cpu->cr & 0x20000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800B56B8u;   /* loop yield: hand the head back */
        goto label_800B56B8;
    }   /* 12, 2, 0x800B56B8 */
label_800B56E0:;
    cpu->downcount -= 54u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[7] + cpu->gpr[5];   /* add r4, r7, r5 */
label_800B56E4:;
    cpu->gpr[28] = 4294967295u;   /* li r28,-1 */
label_800B56E8:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_800B56EC:;
    { s32 dividend = (s32)cpu->gpr[4]; s32 divisor = (s32)cpu->gpr[5];
      bool ov = divisor == 0 || ((u32)dividend == 0x80000000u && divisor == -1);
      cpu->gpr[0] = ov ? ((dividend < 0) ? 0xFFFFFFFFu : 0u) : (u32)(dividend / divisor); }   /* divw r0, r4, r5 */
label_800B56F0:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * (s32)cpu->gpr[5]);   /* mullw r0, r0, r5 */
label_800B56F4:;
    cpu->gpr[26] = cpu->gpr[4] - cpu->gpr[0];   /* subf r26, r0, r4 */
label_800B56F8:;
    cpu->gpr[4] = cpu->gpr[26] - cpu->gpr[25];   /* subf r4, r25, r26 */
label_800B56FC:;
    cpu->gpr[0] = cpu->gpr[25] - cpu->gpr[26];   /* subf r0, r26, r25 */
label_800B5700:;
    cpu->gpr[0] = cpu->gpr[4] | cpu->gpr[0];   /* or r0, r4, r0 */
label_800B5704:;
    cpu->gpr[31] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm. r31, r0, 1, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[31]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800B5708:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800B5738;   /* 12, 2, 0x800B5738 */
label_800B570C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[4] = tls_rotl32(cpu->gpr[26], 3) & 0xFFFFFFF8u;   /* rlwinm r4, r26, 3, 0, 28 */
label_800B5710:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[25], 3) & 0xFFFFFFF8u;   /* rlwinm r0, r25, 3, 0, 28 */
label_800B5714:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[4]);   /* lwzx r4, r3, r4 */
label_800B5718:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lwzx r0, r3, r0 */
label_800B571C:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r0 */
label_800B5720:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800B57B4;   /* 4, 1, 0x800B57B4 */
label_800B5724:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[26];   /* or r0, r26, r26 */
label_800B5728:;
    cpu->gpr[26] = cpu->gpr[25];   /* or r26, r25, r25 */
label_800B572C:;
    cpu->gpr[25] = cpu->gpr[0];   /* or r25, r0, r0 */
label_800B5730:;
    cpu->gpr[28] = 1u;   /* li r28,1 */
label_800B5734:;
    goto label_800B57B4;   /* b 0x800B57B4 */
label_800B5738:;
    cpu->downcount -= 121u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[26] + cpu->gpr[5];   /* add r4, r26, r5 */
label_800B573C:;
    cpu->gpr[7] = cpu->gpr[25] + 1u;   /* addi r7,r25,1 */
label_800B5740:;
    cpu->gpr[10] = cpu->gpr[4] + 4294967295u;   /* addi r10,r4,-1 */
label_800B5744:;
    cpu->gpr[8] = cpu->gpr[1] + 20u;   /* addi r8,r1,20 */
label_800B5748:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[26], 3) & 0xFFFFFFF8u;   /* rlwinm r4, r26, 3, 0, 28 */
label_800B574C:;
    { s32 dividend = (s32)cpu->gpr[10]; s32 divisor = (s32)cpu->gpr[5];
      bool ov = divisor == 0 || ((u32)dividend == 0x80000000u && divisor == -1);
      cpu->gpr[9] = ov ? ((dividend < 0) ? 0xFFFFFFFFu : 0u) : (u32)(dividend / divisor); }   /* divw r9, r10, r5 */
label_800B5750:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[4]);   /* lwzx r0, r3, r4 */
label_800B5754:;
    cpu->gpr[11] = mem_read32(cpu, cpu->gpr[8] + cpu->gpr[4]);   /* lwzx r11, r8, r4 */
label_800B5758:;
    { s32 dividend = (s32)cpu->gpr[7]; s32 divisor = (s32)cpu->gpr[5];
      bool ov = divisor == 0 || ((u32)dividend == 0x80000000u && divisor == -1);
      cpu->gpr[4] = ov ? ((dividend < 0) ? 0xFFFFFFFFu : 0u) : (u32)(dividend / divisor); }   /* divw r4, r7, r5 */
label_800B575C:;
    cpu->gpr[4] = (u32)((s32)cpu->gpr[4] * (s32)cpu->gpr[5]);   /* mullw r4, r4, r5 */
label_800B5760:;
    cpu->gpr[9] = (u32)((s32)cpu->gpr[9] * (s32)cpu->gpr[5]);   /* mullw r9, r9, r5 */
label_800B5764:;
    cpu->gpr[7] = cpu->gpr[7] - cpu->gpr[4];   /* subf r7, r4, r7 */
label_800B5768:;
    cpu->gpr[5] = cpu->gpr[10] - cpu->gpr[9];   /* subf r5, r9, r10 */
label_800B576C:;
    cpu->gpr[9] = tls_rotl32(cpu->gpr[5], 3) & 0xFFFFFFF8u;   /* rlwinm r9, r5, 3, 0, 28 */
label_800B5770:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[9]);   /* lwzx r5, r3, r9 */
label_800B5774:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[8] + cpu->gpr[9]);   /* lwzx r4, r8, r9 */
label_800B5778:;
    cpu->gpr[9] = tls_rotl32(cpu->gpr[7], 3) & 0xFFFFFFF8u;   /* rlwinm r9, r7, 3, 0, 28 */
label_800B577C:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[8] + cpu->gpr[9]);   /* lwzx r7, r8, r9 */
label_800B5780:;
    cpu->gpr[5] = cpu->gpr[5] - cpu->gpr[0];   /* subf r5, r0, r5 */
label_800B5784:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[9]);   /* lwzx r3, r3, r9 */
label_800B5788:;
    cpu->gpr[4] = cpu->gpr[4] - cpu->gpr[11];   /* subf r4, r11, r4 */
label_800B578C:;
    cpu->gpr[7] = cpu->gpr[7] - cpu->gpr[11];   /* subf r7, r11, r7 */
label_800B5790:;
    cpu->gpr[0] = cpu->gpr[3] - cpu->gpr[0];   /* subf r0, r0, r3 */
label_800B5794:;
    cpu->gpr[3] = (u32)((s32)cpu->gpr[7] * (s32)cpu->gpr[5]);   /* mullw r3, r7, r5 */
label_800B5798:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * (s32)cpu->gpr[4]);   /* mullw r0, r0, r4 */
label_800B579C:;
    cpu->gpr[0] = cpu->gpr[0] - cpu->gpr[3];   /* subf. r0, r3, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800B57A0:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800B57B4;   /* 4, 0, 0x800B57B4 */
label_800B57A4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[26];   /* or r0, r26, r26 */
label_800B57A8:;
    cpu->gpr[26] = cpu->gpr[25];   /* or r26, r25, r25 */
label_800B57AC:;
    cpu->gpr[25] = cpu->gpr[0];   /* or r25, r0, r0 */
label_800B57B0:;
    cpu->gpr[28] = 1u;   /* li r28,1 */
label_800B57B4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-32312);   /* lwz r0,-32312(r13) */
label_800B57B8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-32312);   /* lwz r3,-32312(r13) */
label_800B57BC:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r6, r0 */
label_800B57C0:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800B57C8;   /* 4, 0, 0x800B57C8 */
label_800B57C4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_800B57E0;   /* b 0x800B57E0 */
label_800B57C8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-32308);   /* lwz r0,-32308(r13) */
label_800B57CC:;
    cpu->gpr[3] = cpu->gpr[6];   /* or r3, r6, r6 */
label_800B57D0:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-32308);   /* lwz r4,-32308(r13) */
label_800B57D4:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r6, r0 */
label_800B57D8:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800B57E0;   /* 4, 1, 0x800B57E0 */
label_800B57DC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[4];   /* or r3, r4, r4 */
label_800B57E0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-32304);   /* lwz r0,-32304(r13) */
label_800B57E4:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-32304);   /* lwz r4,-32304(r13) */
label_800B57E8:;
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r29, r0 */
label_800B57EC:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800B57F4;   /* 4, 0, 0x800B57F4 */
label_800B57F0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_800B580C;   /* b 0x800B580C */
label_800B57F4:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-32300);   /* lwz r0,-32300(r13) */
label_800B57F8:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_800B57FC:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-32300);   /* lwz r5,-32300(r13) */
label_800B5800:;
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r29, r0 */
label_800B5804:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800B580C;   /* 4, 1, 0x800B580C */
label_800B5808:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[5];   /* or r4, r5, r5 */
label_800B580C:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] - cpu->gpr[4];   /* subf r0, r4, r3 */
label_800B5810:;
    cpu->gpr[4] = cpu->gpr[6] - cpu->gpr[29];   /* subf r4, r29, r6 */
label_800B5814:;
    cpu->gpr[3] = cpu->gpr[31] + cpu->gpr[0];   /* add r3, r31, r0 */
label_800B5818:;
    { u64 tls_res = (u64)cpu->gpr[3] + (u64)(u32)(s32)-1u;
      cpu->gpr[0] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r0, r3, -1 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800B581C:;
    cpu->gpr[27] = cpu->gpr[31] + cpu->gpr[4];   /* add r27, r31, r4 */
label_800B5820:;
    cpu->gpr[27] = cpu->gpr[27] + 4294967295u;   /* addi r27,r27,-1 */
label_800B5824:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800B5974;   /* 4, 1, 0x800B5974 */
label_800B5828:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[31] ? (u32)__builtin_clz(cpu->gpr[31]) : 32u;   /* cntlzw r0, r31 */
label_800B582C:;
    cpu->gpr[9] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm r9, r0, 27, 5, 31 */
label_800B5830:;
    cpu->downcount -= 60u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[24] + cpu->gpr[26];   /* add r0, r24, r26 */
label_800B5834:;
    cpu->gpr[7] = cpu->gpr[1] + 16u;   /* addi r7,r1,16 */
label_800B5838:;
    cpu->gpr[6] = cpu->gpr[28] + cpu->gpr[0];   /* add r6, r28, r0 */
label_800B583C:;
    cpu->gpr[3] = cpu->gpr[23];   /* or r3, r23, r23 */
label_800B5840:;
    { s32 dividend = (s32)cpu->gpr[6]; s32 divisor = (s32)cpu->gpr[24];
      bool ov = divisor == 0 || ((u32)dividend == 0x80000000u && divisor == -1);
      cpu->gpr[5] = ov ? ((dividend < 0) ? 0xFFFFFFFFu : 0u) : (u32)(dividend / divisor); }   /* divw r5, r6, r24 */
label_800B5844:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[26], 3) & 0xFFFFFFF8u;   /* rlwinm r0, r26, 3, 0, 28 */
label_800B5848:;
    cpu->gpr[8] = cpu->gpr[7];   /* or r8, r7, r7 */
label_800B584C:;
    { u32 ea = cpu->gpr[8] + cpu->gpr[0]; cpu->gpr[4] = mem_read32(cpu, ea); cpu->gpr[8] = ea; }   /* lwzux r4, r8, r0 */
label_800B5850:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[5] * (s32)cpu->gpr[24]);   /* mullw r0, r5, r24 */
label_800B5854:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)4);   /* lwz r5,4(r8) */
label_800B5858:;
    cpu->gpr[8] = 1u;   /* li r8,1 */
label_800B585C:;
    cpu->gpr[26] = cpu->gpr[6] - cpu->gpr[0];   /* subf r26, r0, r6 */
label_800B5860:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[26], 3) & 0xFFFFFFF8u;   /* rlwinm r0, r26, 3, 0, 28 */
label_800B5864:;
    cpu->gpr[7] = cpu->gpr[7] + cpu->gpr[0];   /* add r7, r7, r0 */
label_800B5868:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)0);   /* lwz r6,0(r7) */
label_800B586C:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)4);   /* lwz r7,4(r7) */
label_800B5870:;
    cpu->lr = 0x800B5874u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800B543Cu;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x800B543Cu, &tls_cyc);   /* in-block call 0x800B543C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x800B5874u))
        return 0x800B5874u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_800B5874:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(cpu->gpr[30]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r26, r30 */
label_800B5878:;
    cpu->gpr[9] = 0u;   /* li r9,0 */
label_800B587C:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800B5830u;   /* loop yield: hand the head back */
        goto label_800B5830;
    }   /* 4, 2, 0x800B5830 */
label_800B5880:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[31] ? (u32)__builtin_clz(cpu->gpr[31]) : 32u;   /* cntlzw r0, r31 */
label_800B5884:;
    cpu->gpr[26] = 0u - cpu->gpr[28];   /* neg r26, r28 */
label_800B5888:;
    cpu->gpr[9] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm r9, r0, 27, 5, 31 */
label_800B588C:;
    cpu->downcount -= 62u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[24] + cpu->gpr[25];   /* add r0, r24, r25 */
label_800B5890:;
    cpu->gpr[7] = cpu->gpr[1] + 16u;   /* addi r7,r1,16 */
label_800B5894:;
    cpu->gpr[6] = cpu->gpr[26] + cpu->gpr[0];   /* add r6, r26, r0 */
label_800B5898:;
    cpu->gpr[3] = cpu->gpr[23];   /* or r3, r23, r23 */
label_800B589C:;
    { s32 dividend = (s32)cpu->gpr[6]; s32 divisor = (s32)cpu->gpr[24];
      bool ov = divisor == 0 || ((u32)dividend == 0x80000000u && divisor == -1);
      cpu->gpr[5] = ov ? ((dividend < 0) ? 0xFFFFFFFFu : 0u) : (u32)(dividend / divisor); }   /* divw r5, r6, r24 */
label_800B58A0:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[25], 3) & 0xFFFFFFF8u;   /* rlwinm r0, r25, 3, 0, 28 */
label_800B58A4:;
    cpu->gpr[8] = cpu->gpr[7];   /* or r8, r7, r7 */
label_800B58A8:;
    { u32 ea = cpu->gpr[8] + cpu->gpr[0]; cpu->gpr[4] = mem_read32(cpu, ea); cpu->gpr[8] = ea; }   /* lwzux r4, r8, r0 */
label_800B58AC:;
    cpu->gpr[4] = cpu->gpr[4] + 4294967295u;   /* addi r4,r4,-1 */
label_800B58B0:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[5] * (s32)cpu->gpr[24]);   /* mullw r0, r5, r24 */
label_800B58B4:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)4);   /* lwz r5,4(r8) */
label_800B58B8:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_800B58BC:;
    cpu->gpr[25] = cpu->gpr[6] - cpu->gpr[0];   /* subf r25, r0, r6 */
label_800B58C0:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[25], 3) & 0xFFFFFFF8u;   /* rlwinm r0, r25, 3, 0, 28 */
label_800B58C4:;
    cpu->gpr[7] = cpu->gpr[7] + cpu->gpr[0];   /* add r7, r7, r0 */
label_800B58C8:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)0);   /* lwz r6,0(r7) */
label_800B58CC:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)4);   /* lwz r7,4(r7) */
label_800B58D0:;
    cpu->gpr[6] = cpu->gpr[6] + 4294967295u;   /* addi r6,r6,-1 */
label_800B58D4:;
    cpu->lr = 0x800B58D8u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800B543Cu;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x800B543Cu, &tls_cyc);   /* in-block call 0x800B543C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x800B58D8u))
        return 0x800B58D8u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_800B58D8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[25]); s32 val_b = (s32)(cpu->gpr[30]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r25, r30 */
label_800B58DC:;
    cpu->gpr[9] = 0u;   /* li r9,0 */
label_800B58E0:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800B588Cu;   /* loop yield: hand the head back */
        goto label_800B588C;
    }   /* 4, 2, 0x800B588C */
label_800B58E4:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[29] + 1u;   /* addi r0,r29,1 */
label_800B58E8:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[23] + (u32)(s32)20);   /* lwz r5,20(r23) */
label_800B58EC:;
    cpu->gpr[7] = cpu->gpr[0] - cpu->gpr[31];   /* subf r7, r31, r0 */
label_800B58F0:;
    cpu->gpr[4] = cpu->gpr[7] + cpu->gpr[27];   /* add r4, r7, r27 */
label_800B58F4:;
    cpu->gpr[0] = cpu->gpr[4] - cpu->gpr[7];   /* subf r0, r7, r4 */
label_800B58F8:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[7], 3) & 0xFFFFFFF8u;   /* rlwinm r6, r7, 3, 0, 28 */
label_800B58FC:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[7], 7) & 0xFFFFFF80u;   /* rlwinm r3, r7, 7, 0, 24 */
label_800B5900:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_800B5904:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r7, r4 */
label_800B5908:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800B5974;   /* 4, 0, 0x800B5974 */
label_800B590C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[7]); u32 val_b = (u32)(31u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r7, 0x001F */
label_800B5910:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800B5964;   /* 12, 1, 0x800B5964 */
label_800B5914:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[23] + (u32)(s32)40);   /* lwz r4,40(r23) */
label_800B5918:;
    cpu->gpr[0] = cpu->gpr[5] + cpu->gpr[3];   /* add r0, r5, r3 */
label_800B591C:;
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[6]);   /* lwzx r9, r4, r6 */
label_800B5920:;
    cpu->gpr[8] = cpu->gpr[4] + cpu->gpr[6];   /* add r8, r4, r6 */
label_800B5924:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[9], 2) & 0xFFFFFFFCu;   /* rlwinm r4, r9, 2, 0, 29 */
label_800B5928:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
label_800B592C:;
    goto label_800B5950;   /* b 0x800B5950 */
label_800B5930:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[9]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r9, 0 */
label_800B5934:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_800B5948;   /* 12, 0, 0x800B5948 */
label_800B5938:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x800B5938);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lfs f0,0(r4) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B593C:;
    ppc_fp_available_inline(cpu, 0x800B593C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B5940:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800B5948;   /* 4, 1, 0x800B5948 */
label_800B5944:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x800B5944);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)0, (f32)cpu->fpr[31]);   /* stfs f31,0(r4) */
label_800B5948:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 4u;   /* addi r4,r4,4 */
label_800B594C:;
    cpu->gpr[9] = cpu->gpr[9] + 1u;   /* addi r9,r9,1 */
label_800B5950:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)4);   /* lwz r0,4(r8) */
label_800B5954:;
    { s32 val_a = (s32)(cpu->gpr[9]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r9, r0 */
label_800B5958:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800B5964;   /* 12, 1, 0x800B5964 */
label_800B595C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[9]); s32 val_b = (s32)(32u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r9, 32 */
label_800B5960:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800B5930u;   /* loop yield: hand the head back */
        goto label_800B5930;
    }   /* 12, 0, 0x800B5930 */
label_800B5964:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[6] + 8u;   /* addi r6,r6,8 */
label_800B5968:;
    cpu->gpr[3] = cpu->gpr[3] + 128u;   /* addi r3,r3,128 */
label_800B596C:;
    cpu->gpr[7] = cpu->gpr[7] + 1u;   /* addi r7,r7,1 */
label_800B5970:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800B590Cu;   /* loop yield: hand the head back */
        goto label_800B590C;
    }   /* 16, 0, 0x800B590C */
label_800B5974:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 208u;   /* addi r11,r1,208 */
label_800B5978:;
    ppc_fp_available_inline(cpu, 0x800B5978);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)216, false, 0u, false, 0x800B5978u);   /* psq_l f31, 216(r1), 0, 0 */
label_800B597C:;
    ppc_fp_available_inline(cpu, 0x800B597C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)208);   /* lfd f31,208(r1) */
label_800B5980:;
    cpu->lr = 0x800B5984u;   /* continuation of the call at 800B5980 */
    return 0x80695EE8u;
}

u32 tls_native_fn_800B5984(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)228);   /* lwz r0,228(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 224u;   /* addi r1,r1,224 */
    return cpu->lr;   /* blr */
}
