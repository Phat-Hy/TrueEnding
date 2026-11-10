/* Port of math_evaluateCurve1D (0x801F0544, recomp/native/801F0544_math_evaluateCurve1D.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x801F0544  tls_native_fn_801F0544  pc  none  yield:0x801F0598   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_801F0544(CPUState* cpu) {
    goto label_801F0544;   /* the region is a graph: enter at the row's pc */
label_801F0544:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
label_801F0548:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r5,4(r3) */
label_801F054C:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0xF0FFFFFFu) | (cr_bits << 24u); }   /* cmpwi cr1, r5, 0 */
label_801F0550:;
    if ((cpu->cr & 0x02000000u) == 0u) goto label_801F055C;   /* 4, 6, 0x801F055C */
label_801F0554:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x801F0554);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-22904);   /* lfs f1,-22904(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_801F0558:;
    goto label_801F0668;   /* b 0x801F0668 */
label_801F055C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 1 */
label_801F0560:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_801F0574;   /* 4, 1, 0x801F0574 */
label_801F0564:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r6,0(r3) */
label_801F0568:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)0);   /* lwz r0,0(r6) */
label_801F056C:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r0 */
label_801F0570:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_801F0580;   /* 12, 1, 0x801F0580 */
label_801F0574:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r3,0(r3) */
label_801F0578:;
    ppc_fp_available_inline(cpu, 0x801F0578);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lfs f1,4(r3) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_801F057C:;
    goto label_801F0668;   /* b 0x801F0668 */
label_801F0580:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[8] = cpu->gpr[6];   /* or r8, r6, r6 */
label_801F0584:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_801F0588:;
    cpu->gpr[9] = 0u;   /* li r9,0 */
label_801F058C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_801F0590:;
    cpu->ctr = cpu->gpr[5];   /* mtctr r5 */
label_801F0594:;
    if ((cpu->cr & 0x04000000u) == 0u) goto label_801F05BC;   /* 4, 5, 0x801F05BC */
label_801F0598:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[6] + cpu->gpr[3]);   /* lwzx r0, r6, r3 */
label_801F059C:;
    cpu->gpr[7] = cpu->gpr[8];   /* or r7, r8, r8 */
label_801F05A0:;
    cpu->gpr[8] = cpu->gpr[6] + cpu->gpr[3];   /* add r8, r6, r3 */
label_801F05A4:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r0 */
label_801F05A8:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_801F05B4;   /* 12, 1, 0x801F05B4 */
label_801F05AC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[9] = 1u;   /* li r9,1 */
label_801F05B0:;
    goto label_801F05BC;   /* b 0x801F05BC */
label_801F05B4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[3] + 8u;   /* addi r3,r3,8 */
label_801F05B8:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801F0598u;   /* loop yield: hand the head back */
        goto label_801F0598;
    }   /* 16, 0, 0x801F0598 */
label_801F05BC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[9]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r9, 0 */
label_801F05C0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_801F05CC;   /* 4, 2, 0x801F05CC */
label_801F05C4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x801F05C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[8] + (u32)(s32)4);   /* lfs f1,4(r8) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_801F05C8:;
    goto label_801F0668;   /* b 0x801F0668 */
label_801F05CC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_801F05D0:;
    ppc_fp_available_inline(cpu, 0x801F05D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-22904);   /* lfs f1,-22904(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_801F05D4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_801F05E8;   /* 12, 2, 0x801F05E8 */
label_801F05D8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r8, 0 */
label_801F05DC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_801F05E8;   /* 4, 2, 0x801F05E8 */
label_801F05E0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x801F05E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)4);   /* lfs f1,4(r7) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_801F05E4:;
    goto label_801F0668;   /* b 0x801F0668 */
label_801F05E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_801F05EC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_801F0600;   /* 4, 2, 0x801F0600 */
label_801F05F0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r8, 0 */
label_801F05F4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_801F0600;   /* 12, 2, 0x801F0600 */
label_801F05F8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x801F05F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[8] + (u32)(s32)4);   /* lfs f1,4(r8) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_801F05FC:;
    goto label_801F0668;   /* b 0x801F0668 */
label_801F0600:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_801F0604:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_801F0668;   /* 12, 2, 0x801F0668 */
label_801F0608:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r8, 0 */
label_801F060C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_801F0668;   /* 12, 2, 0x801F0668 */
label_801F0610:;
    cpu->downcount -= 38u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)0);   /* lwz r6,0(r7) */
label_801F0614:;
    cpu->gpr[3] = 0x43300000u;   /* lis r3,17200 */
label_801F0618:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)0);   /* lwz r0,0(r8) */
label_801F061C:;
    cpu->gpr[5] = 0x80740000u;   /* lis r5,-32652 */
label_801F0620:;
    cpu->gpr[4] = cpu->gpr[4] - cpu->gpr[6];   /* subf r4, r6, r4 */
label_801F0624:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[3]);   /* stw r3,8(r1) */
label_801F0628:;
    cpu->gpr[0] = cpu->gpr[0] - cpu->gpr[6];   /* subf r0, r6, r0 */
label_801F062C:;
    ppc_fp_available_inline(cpu, 0x801F062C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = tls_ldf64(cpu, cpu->gpr[5] + (u32)(s32)-12856);   /* lfd f4,-12856(r5) */
label_801F0630:;
    cpu->gpr[4] = cpu->gpr[4] ^ 0x80000000u;   /* xoris r4, r4, 0x8000 */
label_801F0634:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[4]);   /* stw r4,12(r1) */
label_801F0638:;
    cpu->gpr[0] = cpu->gpr[0] ^ 0x80000000u;   /* xoris r0, r0, 0x8000 */
label_801F063C:;
    ppc_fp_available_inline(cpu, 0x801F063C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[8] + (u32)(s32)4);   /* lfs f0,4(r8) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_801F0640:;
    ppc_fp_available_inline(cpu, 0x801F0640);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lfd f1,8(r1) */
label_801F0644:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
label_801F0648:;
    ppc_fp_available_inline(cpu, 0x801F0648);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 3u, 1u, 4u);   /* fsubs f3, f1, f4 */
label_801F064C:;
    ppc_fp_available_inline(cpu, 0x801F064C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)4);   /* lfs f1,4(r7) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_801F0650:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[3]);   /* stw r3,16(r1) */
label_801F0654:;
    ppc_fp_available_inline(cpu, 0x801F0654);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 0u, 1u);   /* fsubs f0, f0, f1 */
label_801F0658:;
    ppc_fp_available_inline(cpu, 0x801F0658);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lfd f2,16(r1) */
label_801F065C:;
    ppc_fp_available_inline(cpu, 0x801F065C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 2u, 2u, 4u);   /* fsubs f2, f2, f4 */
label_801F0660:;
    ppc_fp_available_inline(cpu, 0x801F0660);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 2u, 3u, 2u);   /* fdivs f2, f3, f2 */
label_801F0664:;
    ppc_fp_available_inline(cpu, 0x801F0664);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[2], cpu->fpr[0], cpu->fpr[1], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f2, f0, f1 */
label_801F0668:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_801F066C:;
    return cpu->lr;   /* blr */
}
