/* Port of fn_8070A620 (0x8070A620, fn_8070A620.c) - 4 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8070A620  tls_native_fn_8070A620  pc  none  0x80695EA8	0x8070A674   # piece 0
// PORT-ROW: 0x8070A674  tls_native_fn_8070A674  pc  none   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x8070A874  tls_native_fn_8070A874  pc  none  yield:0x8070A864   # piece 2 (returns cpu->lr)
// PORT-ROW: 0x8070A9D8  tls_native_fn_8070A9D8  pc  none  ret:212   # piece 3 (returns the caller's lr from r1+212 - 4 columns?)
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

u32 tls_native_fn_8070A620(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-208; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -208(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)212, cpu->gpr[0]);   /* stw r0,212(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 80u;   /* addi r11,r1,80 */
    ppc_fp_available_inline(cpu, 0x8070A630);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)192, cpu->fpr[31]);   /* stfd f31,192(r1) */
    ppc_fp_available_inline(cpu, 0x8070A634);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)200, false, 0u, false, 0x8070A634u);   /* psq_st f31, 200(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8070A638);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)176, cpu->fpr[30]);   /* stfd f30,176(r1) */
    ppc_fp_available_inline(cpu, 0x8070A63C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)184, false, 0u, false, 0x8070A63Cu);   /* psq_st f30, 184(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8070A640);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)160, cpu->fpr[29]);   /* stfd f29,160(r1) */
    ppc_fp_available_inline(cpu, 0x8070A644);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)168, false, 0u, false, 0x8070A644u);   /* psq_st f29, 168(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8070A648);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)144, cpu->fpr[28]);   /* stfd f28,144(r1) */
    ppc_fp_available_inline(cpu, 0x8070A64C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)152, false, 0u, false, 0x8070A64Cu);   /* psq_st f28, 152(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8070A650);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)128, cpu->fpr[27]);   /* stfd f27,128(r1) */
    ppc_fp_available_inline(cpu, 0x8070A654);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x8070A654u);   /* psq_st f27, 136(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8070A658);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)112, cpu->fpr[26]);   /* stfd f26,112(r1) */
    ppc_fp_available_inline(cpu, 0x8070A65C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)120, false, 0u, false, 0x8070A65Cu);   /* psq_st f26, 120(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8070A660);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->fpr[25]);   /* stfd f25,96(r1) */
    ppc_fp_available_inline(cpu, 0x8070A664);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x8070A664u);   /* psq_st f25, 104(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8070A668);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)80, cpu->fpr[24]);   /* stfd f24,80(r1) */
    ppc_fp_available_inline(cpu, 0x8070A66C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)88, false, 0u, false, 0x8070A66Cu);   /* psq_st f24, 88(r1), 0, 0 */
    cpu->lr = 0x8070A674u;
    return 0x80695EA8u;
}

u32 tls_native_fn_8070A674(CPUState* cpu) {
    goto label_8070A674;   /* the region is a graph: enter at the row's pc */
label_8070A674:;
    ppc_fp_available_inline(cpu, 0x8070A674);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)2776);   /* lfs f31,2776(r2) */
    cpu->ps1[31] = cpu->fpr[31];   /* lfs writes the paired-single half too */
label_8070A678:;
    cpu->gpr[0] = 0x43300000u;   /* lis r0,17200 */
label_8070A67C:;
    ppc_fp_available_inline(cpu, 0x8070A67C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)176);   /* lfs f0,176(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8070A680:;
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
label_8070A684:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lwz r6,16(r3) */
label_8070A688:;
    ppc_fp_available_inline(cpu, 0x8070A688);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 31u, 31u, 0u);   /* fmuls f31, f31, f0 */
label_8070A68C:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)168);   /* lwz r5,168(r3) */
label_8070A690:;
    ppc_fp_available_inline(cpu, 0x8070A690);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)44);   /* lfs f0,44(r6) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8070A694:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)172);   /* lwz r4,172(r3) */
label_8070A698:;
    ppc_fp_available_inline(cpu, 0x8070A698);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 31u, 31u, 0u);   /* fmuls f31, f31, f0 */
label_8070A69C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)40, cpu->gpr[0]);   /* stw r0,40(r1) */
label_8070A6A0:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r5 */
label_8070A6A4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->gpr[0]);   /* stw r0,48(r1) */
label_8070A6A8:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8070A6B4;   /* 12, 0, 0x8070A6B4 */
label_8070A6AC:;
    ppc_fp_available_inline(cpu, 0x8070A6AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)164);   /* lfs f0,164(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8070A6B0:;
    goto label_8070A6F0;   /* b 0x8070A6F0 */
label_8070A6B4:;
    cpu->gpr[0] = cpu->gpr[4] ^ 0x80000000u;   /* xoris r0, r4, 0x8000 */
label_8070A6B8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)44, cpu->gpr[0]);   /* stw r0,44(r1) */
label_8070A6BC:;
    cpu->gpr[0] = cpu->gpr[5] ^ 0x80000000u;   /* xoris r0, r5, 0x8000 */
label_8070A6C0:;
    ppc_fp_available_inline(cpu, 0x8070A6C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2784);   /* lfd f4,2784(r2) */
label_8070A6C4:;
    ppc_fp_available_inline(cpu, 0x8070A6C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lfd f0,40(r1) */
label_8070A6C8:;
    ppc_fp_available_inline(cpu, 0x8070A6C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)164);   /* lfs f1,164(r3) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8070A6CC:;
    ppc_fp_available_inline(cpu, 0x8070A6CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)160);   /* lfs f2,160(r3) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8070A6D0:;
    ppc_fp_available_inline(cpu, 0x8070A6D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 3u, 0u, 4u);   /* fsubs f3, f0, f4 */
label_8070A6D4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
label_8070A6D8:;
    ppc_fp_available_inline(cpu, 0x8070A6D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 1u, 1u, 2u);   /* fsubs f1, f1, f2 */
label_8070A6DC:;
    ppc_fp_available_inline(cpu, 0x8070A6DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfd f0,48(r1) */
label_8070A6E0:;
    ppc_fp_available_inline(cpu, 0x8070A6E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 0u, 4u);   /* fsubs f0, f0, f4 */
label_8070A6E4:;
    ppc_fp_available_inline(cpu, 0x8070A6E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 3u, 1u);   /* fmuls f1, f3, f1 */
label_8070A6E8:;
    ppc_fp_available_inline(cpu, 0x8070A6E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 0u, 1u, 0u);   /* fdivs f0, f1, f0 */
label_8070A6EC:;
    ppc_fp_available_inline(cpu, 0x8070A6EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 2u, 0u);   /* fadds f0, f2, f0 */
label_8070A6F0:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)108);   /* lwz r4,108(r3) */
label_8070A6F4:;
    ppc_fp_available_inline(cpu, 0x8070A6F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 31u, 31u, 0u);   /* fmuls f31, f31, f0 */
label_8070A6F8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)112);   /* lwz r0,112(r3) */
label_8070A6FC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r4 */
label_8070A700:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8070A70C;   /* 12, 0, 0x8070A70C */
label_8070A704:;
    ppc_fp_available_inline(cpu, 0x8070A704);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)104);   /* lfs f0,104(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8070A708:;
    goto label_8070A748;   /* b 0x8070A748 */
label_8070A70C:;
    cpu->gpr[0] = cpu->gpr[0] ^ 0x80000000u;   /* xoris r0, r0, 0x8000 */
label_8070A710:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)44, cpu->gpr[0]);   /* stw r0,44(r1) */
label_8070A714:;
    cpu->gpr[0] = cpu->gpr[4] ^ 0x80000000u;   /* xoris r0, r4, 0x8000 */
label_8070A718:;
    ppc_fp_available_inline(cpu, 0x8070A718);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2784);   /* lfd f4,2784(r2) */
label_8070A71C:;
    ppc_fp_available_inline(cpu, 0x8070A71C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lfd f0,40(r1) */
label_8070A720:;
    ppc_fp_available_inline(cpu, 0x8070A720);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)104);   /* lfs f1,104(r3) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8070A724:;
    ppc_fp_available_inline(cpu, 0x8070A724);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)100);   /* lfs f2,100(r3) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8070A728:;
    ppc_fp_available_inline(cpu, 0x8070A728);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 3u, 0u, 4u);   /* fsubs f3, f0, f4 */
label_8070A72C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
label_8070A730:;
    ppc_fp_available_inline(cpu, 0x8070A730);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 1u, 1u, 2u);   /* fsubs f1, f1, f2 */
label_8070A734:;
    ppc_fp_available_inline(cpu, 0x8070A734);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfd f0,48(r1) */
label_8070A738:;
    ppc_fp_available_inline(cpu, 0x8070A738);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 0u, 4u);   /* fsubs f0, f0, f4 */
label_8070A73C:;
    ppc_fp_available_inline(cpu, 0x8070A73C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 3u, 1u);   /* fmuls f1, f3, f1 */
label_8070A740:;
    ppc_fp_available_inline(cpu, 0x8070A740);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 0u, 1u, 0u);   /* fdivs f0, f1, f0 */
label_8070A744:;
    ppc_fp_available_inline(cpu, 0x8070A744);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 2u, 0u);   /* fadds f0, f2, f0 */
label_8070A748:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)124);   /* lwz r4,124(r3) */
label_8070A74C:;
    ppc_fp_available_inline(cpu, 0x8070A74C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 31u, 31u, 0u);   /* fmuls f31, f31, f0 */
label_8070A750:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)128);   /* lwz r0,128(r3) */
label_8070A754:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r4 */
label_8070A758:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8070A764;   /* 12, 0, 0x8070A764 */
label_8070A75C:;
    ppc_fp_available_inline(cpu, 0x8070A75C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)120);   /* lfs f0,120(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8070A760:;
    goto label_8070A7A0;   /* b 0x8070A7A0 */
label_8070A764:;
    cpu->gpr[0] = cpu->gpr[0] ^ 0x80000000u;   /* xoris r0, r0, 0x8000 */
label_8070A768:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)44, cpu->gpr[0]);   /* stw r0,44(r1) */
label_8070A76C:;
    cpu->gpr[0] = cpu->gpr[4] ^ 0x80000000u;   /* xoris r0, r4, 0x8000 */
label_8070A770:;
    ppc_fp_available_inline(cpu, 0x8070A770);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2784);   /* lfd f4,2784(r2) */
label_8070A774:;
    ppc_fp_available_inline(cpu, 0x8070A774);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lfd f0,40(r1) */
label_8070A778:;
    ppc_fp_available_inline(cpu, 0x8070A778);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)120);   /* lfs f1,120(r3) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8070A77C:;
    ppc_fp_available_inline(cpu, 0x8070A77C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)116);   /* lfs f2,116(r3) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8070A780:;
    ppc_fp_available_inline(cpu, 0x8070A780);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 3u, 0u, 4u);   /* fsubs f3, f0, f4 */
label_8070A784:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
label_8070A788:;
    ppc_fp_available_inline(cpu, 0x8070A788);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 1u, 1u, 2u);   /* fsubs f1, f1, f2 */
label_8070A78C:;
    ppc_fp_available_inline(cpu, 0x8070A78C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfd f0,48(r1) */
label_8070A790:;
    ppc_fp_available_inline(cpu, 0x8070A790);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 0u, 4u);   /* fsubs f0, f0, f4 */
label_8070A794:;
    ppc_fp_available_inline(cpu, 0x8070A794);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 3u, 1u);   /* fmuls f1, f3, f1 */
label_8070A798:;
    ppc_fp_available_inline(cpu, 0x8070A798);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 0u, 1u, 0u);   /* fdivs f0, f1, f0 */
label_8070A79C:;
    ppc_fp_available_inline(cpu, 0x8070A79C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 2u, 0u);   /* fadds f0, f2, f0 */
label_8070A7A0:;
    ppc_fp_available_inline(cpu, 0x8070A7A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 31u, 31u, 0u);   /* fmuls f31, f31, f0 */
label_8070A7A4:;
    ppc_fp_available_inline(cpu, 0x8070A7A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)48);   /* lfs f2,48(r3) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8070A7A8:;
    ppc_fp_available_inline(cpu, 0x8070A7A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)2776);   /* lfs f28,2776(r2) */
    cpu->ps1[28] = cpu->fpr[28];   /* lfs writes the paired-single half too */
label_8070A7AC:;
    ppc_fp_available_inline(cpu, 0x8070A7AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)188);   /* lfs f0,188(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8070A7B0:;
    ppc_fp_available_inline(cpu, 0x8070A7B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 31u, 31u, 2u);   /* fmuls f31, f31, f2 */
label_8070A7B4:;
    ppc_fp_available_inline(cpu, 0x8070A7B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)2780);   /* lfs f30,2780(r2) */
    cpu->ps1[30] = cpu->fpr[30];   /* lfs writes the paired-single half too */
label_8070A7B8:;
    ppc_fp_available_inline(cpu, 0x8070A7B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)180);   /* lfs f1,180(r3) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8070A7BC:;
    ppc_fp_available_inline(cpu, 0x8070A7BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 28u, 28u, 0u);   /* fmuls f28, f28, f0 */
label_8070A7C0:;
    ppc_fp_available_inline(cpu, 0x8070A7C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)52);   /* lfs f0,52(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8070A7C4:;
    ppc_fp_available_inline(cpu, 0x8070A7C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)88);   /* lfs f2,88(r3) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8070A7C8:;
    ppc_fp_available_inline(cpu, 0x8070A7C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 30u, 30u, 1u);   /* fadds f30, f30, f1 */
label_8070A7CC:;
    ppc_fp_available_inline(cpu, 0x8070A7CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)56);   /* lfs f1,56(r3) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8070A7D0:;
    ppc_fp_available_inline(cpu, 0x8070A7D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 28u, 28u, 0u);   /* fmuls f28, f28, f0 */
label_8070A7D4:;
    ppc_fp_available_inline(cpu, 0x8070A7D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)2780);   /* lfs f29,2780(r2) */
    cpu->ps1[29] = cpu->fpr[29];   /* lfs writes the paired-single half too */
label_8070A7D8:;
    ppc_fp_available_inline(cpu, 0x8070A7D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 31u, 31u, 2u);   /* fmuls f31, f31, f2 */
label_8070A7DC:;
    ppc_fp_available_inline(cpu, 0x8070A7DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)184);   /* lfs f2,184(r3) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8070A7E0:;
    ppc_fp_available_inline(cpu, 0x8070A7E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 30u, 30u, 1u);   /* fadds f30, f30, f1 */
label_8070A7E4:;
    ppc_fp_available_inline(cpu, 0x8070A7E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)96);   /* lfs f3,96(r3) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8070A7E8:;
    ppc_fp_available_inline(cpu, 0x8070A7E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 29u, 29u, 2u);   /* fadds f29, f29, f2 */
label_8070A7EC:;
    cpu->gpr[28] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)154);   /* lbz r28,154(r3) */
label_8070A7F0:;
    ppc_fp_available_inline(cpu, 0x8070A7F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)92);   /* lfs f1,92(r3) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8070A7F4:;
    ppc_fp_available_inline(cpu, 0x8070A7F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)60);   /* lfs f2,60(r3) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8070A7F8:;
    ppc_fp_available_inline(cpu, 0x8070A7F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)192);   /* lfs f27,192(r3) */
    cpu->ps1[27] = cpu->fpr[27];   /* lfs writes the paired-single half too */
label_8070A7FC:;
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 0 */
label_8070A800:;
    ppc_fp_available_inline(cpu, 0x8070A800);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)68);   /* lfs f0,68(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8070A804:;
    ppc_fp_available_inline(cpu, 0x8070A804);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 30u, 30u, 3u);   /* fadds f30, f30, f3 */
label_8070A808:;
    ppc_fp_available_inline(cpu, 0x8070A808);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 28u, 28u, 1u);   /* fmuls f28, f28, f1 */
label_8070A80C:;
    ppc_fp_available_inline(cpu, 0x8070A80C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)196);   /* lfs f26,196(r3) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8070A810:;
    ppc_fp_available_inline(cpu, 0x8070A810);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 27u, 27u, 0u);   /* fadds f27, f27, f0 */
label_8070A814:;
    ppc_fp_available_inline(cpu, 0x8070A814);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)48);   /* lfs f0,48(r6) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8070A818:;
    ppc_fp_available_inline(cpu, 0x8070A818);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 29u, 29u, 2u);   /* fadds f29, f29, f2 */
label_8070A81C:;
    ppc_fp_available_inline(cpu, 0x8070A81C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 27u, 27u, 0u);   /* fadds f27, f27, f0 */
label_8070A820:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8070A83C;   /* 4, 2, 0x8070A83C */
label_8070A824:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)60);   /* lwz r28,60(r6) */
label_8070A828:;
    ppc_fp_available_inline(cpu, 0x8070A828);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)64);   /* lfs f26,64(r6) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8070A82C:;
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 0 */
label_8070A830:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8070A83C;   /* 4, 2, 0x8070A83C */
label_8070A834:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)76);   /* lwz r28,76(r3) */
label_8070A838:;
    ppc_fp_available_inline(cpu, 0x8070A838);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lfs f26,72(r3) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8070A83C:;
    ppc_fp_available_inline(cpu, 0x8070A83C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)2776);   /* lfs f25,2776(r2) */
    cpu->ps1[25] = cpu->fpr[25];   /* lfs writes the paired-single half too */
label_8070A840:;
    cpu->gpr[29] = cpu->gpr[31];   /* or r29, r31, r31 */
label_8070A844:;
    ppc_fp_available_inline(cpu, 0x8070A844);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)204);   /* lfs f0,204(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8070A848:;
    cpu->gpr[30] = cpu->gpr[1] + 24u;   /* addi r30,r1,24 */
label_8070A84C:;
    ppc_fp_available_inline(cpu, 0x8070A84C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)56);   /* lfs f1,56(r6) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8070A850:;
    cpu->gpr[26] = 0u;   /* li r26,0 */
label_8070A854:;
    ppc_fp_available_inline(cpu, 0x8070A854);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 25u, 25u, 0u);   /* fmuls f25, f25, f0 */
label_8070A858:;
    cpu->gpr[27] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)200);   /* lwz r27,200(r3) */
label_8070A85C:;
    ppc_fp_available_inline(cpu, 0x8070A85C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[24] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)2776);   /* lfs f24,2776(r2) */
    cpu->ps1[24] = cpu->fpr[24];   /* lfs writes the paired-single half too */
label_8070A860:;
    ppc_fp_available_inline(cpu, 0x8070A860);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 25u, 25u, 1u);   /* fmuls f25, f25, f1 */
label_8070A864:;
    ppc_fp_available_inline(cpu, 0x8070A864);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[30] + (u32)(s32)0, (f32)cpu->fpr[24]);   /* stfs f24,0(r30) */
label_8070A868:;
    cpu->gpr[4] = cpu->gpr[26];   /* or r4, r26, r26 */
label_8070A86C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)16);   /* lwz r3,16(r31) */
label_8070A870:;
    cpu->lr = 0x8070A874u;   /* continuation of the call at 8070A870 */
    return 0x80717C00u;
}

u32 tls_native_fn_8070A874(CPUState* cpu) {
    goto label_8070A874;   /* the region is a graph: enter at the row's pc */
label_8070A864:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8070A864);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[30] + (u32)(s32)0, (f32)cpu->fpr[24]);   /* stfs f24,0(r30) */
label_8070A868:;
    cpu->gpr[4] = cpu->gpr[26];   /* or r4, r26, r26 */
label_8070A86C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)16);   /* lwz r3,16(r31) */
label_8070A870:;
    cpu->lr = 0x8070A874u;   /* continuation of the call at 8070A870 */
    return 0x80717C00u;
label_8070A874:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8070A874);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lfs f2,0(r30) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8070A878:;
    cpu->gpr[26] = cpu->gpr[26] + 1u;   /* addi r26,r26,1 */
label_8070A87C:;
    ppc_fp_available_inline(cpu, 0x8070A87C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)224);   /* lfs f0,224(r29) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8070A880:;
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 4 */
label_8070A884:;
    ppc_fp_available_inline(cpu, 0x8070A884);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 2u, 1u);   /* fmuls f1, f2, f1 */
label_8070A888:;
    cpu->gpr[29] = cpu->gpr[29] + 4u;   /* addi r29,r29,4 */
label_8070A88C:;
    ppc_fp_available_inline(cpu, 0x8070A88C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 1u, 0u);   /* fmuls f0, f1, f0 */
label_8070A890:;
    ppc_fp_available_inline(cpu, 0x8070A890);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[30] + (u32)(s32)0, (f32)cpu->fpr[0]);   /* stfs f0,0(r30) */
label_8070A894:;
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_8070A898:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8070A864u;   /* loop yield: hand the head back */
        goto label_8070A864;
    }   /* 12, 0, 0x8070A864 */
label_8070A89C:;
    cpu->downcount -= 30u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8070A89C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)2780);   /* lfs f4,2780(r2) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_8070A8A0:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_8070A8A4:;
    ppc_fp_available_inline(cpu, 0x8070A8A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)216);   /* lfs f1,216(r31) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8070A8A8:;
    ppc_fp_available_inline(cpu, 0x8070A8A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)220);   /* lfs f0,220(r31) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8070A8AC:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)16);   /* lwz r4,16(r31) */
label_8070A8B0:;
    ppc_fp_available_inline(cpu, 0x8070A8B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 1u, 4u, 1u);   /* fadds f1, f4, f1 */
label_8070A8B4:;
    ppc_fp_available_inline(cpu, 0x8070A8B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)212);   /* lfs f2,212(r31) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8070A8B8:;
    ppc_fp_available_inline(cpu, 0x8070A8B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 4u, 0u);   /* fadds f0, f4, f0 */
label_8070A8BC:;
    ppc_fp_available_inline(cpu, 0x8070A8BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)88);   /* lfs f5,88(r4) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_8070A8C0:;
    ppc_fp_available_inline(cpu, 0x8070A8C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 3u, 4u, 2u);   /* fadds f3, f4, f2 */
label_8070A8C4:;
    ppc_fp_available_inline(cpu, 0x8070A8C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)92);   /* lfs f2,92(r4) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8070A8C8:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r12,0(r31) */
label_8070A8CC:;
    ppc_fp_available_inline(cpu, 0x8070A8CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 2u, 1u, 2u);   /* fadds f2, f1, f2 */
label_8070A8D0:;
    ppc_fp_available_inline(cpu, 0x8070A8D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)96);   /* lfs f4,96(r4) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_8070A8D4:;
    ppc_fp_available_inline(cpu, 0x8070A8D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[24] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)2780);   /* lfs f24,2780(r2) */
    cpu->ps1[24] = cpu->fpr[24];   /* lfs writes the paired-single half too */
label_8070A8D8:;
    ppc_fp_available_inline(cpu, 0x8070A8D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 1u, 0u, 4u);   /* fadds f1, f0, f4 */
label_8070A8DC:;
    ppc_fp_available_inline(cpu, 0x8070A8DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)208);   /* lfs f4,208(r31) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_8070A8E0:;
    ppc_fp_available_inline(cpu, 0x8070A8E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 3u, 3u, 5u);   /* fadds f3, f3, f5 */
label_8070A8E4:;
    ppc_fp_available_inline(cpu, 0x8070A8E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)64);   /* lfs f0,64(r31) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8070A8E8:;
    ppc_fp_available_inline(cpu, 0x8070A8E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 24u, 24u, 4u);   /* fadds f24, f24, f4 */
label_8070A8EC:;
    ppc_fp_available_inline(cpu, 0x8070A8EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)84);   /* lfs f4,84(r4) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_8070A8F0:;
    ppc_fp_available_inline(cpu, 0x8070A8F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 3u, 0u);   /* fadds f0, f3, f0 */
label_8070A8F4:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[12] + (u32)(s32)36);   /* lwz r12,36(r12) */
label_8070A8F8:;
    ppc_fp_available_inline(cpu, 0x8070A8F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 24u, 24u, 4u);   /* fadds f24, f24, f4 */
label_8070A8FC:;
    ppc_fp_available_inline(cpu, 0x8070A8FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)12, (f32)cpu->fpr[2]);   /* stfs f2,12(r1) */
label_8070A900:;
    ppc_fp_available_inline(cpu, 0x8070A900);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[1]);   /* stfs f1,16(r1) */
label_8070A904:;
    ppc_fp_available_inline(cpu, 0x8070A904);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)8, (f32)cpu->fpr[0]);   /* stfs f0,8(r1) */
label_8070A908:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_8070A90C:;
    cpu->lr = 0x8070A910u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
}

u32 tls_native_fn_8070A9D8(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)212);   /* lwz r0,212(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 208u;   /* addi r1,r1,208 */
    return cpu->lr;   /* blr */
}
