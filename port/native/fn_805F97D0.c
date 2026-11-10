/* Port of PSMTX44Copy (0x805F97D0, recomp/native/805F97D0_PSMTX44Copy.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x805F97D0  tls_native_fn_805F97D0  pc  none  yield:0x805F982C   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_805F97D0(CPUState* cpu) {
    goto label_805F97D0;   /* the region is a graph: enter at the row's pc */
label_805F97D0:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-24; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -24(r1) */
label_805F97D4:;
    cpu->gpr[6] = cpu->gpr[6] + 4294967295u;   /* addi r6,r6,-1 */
label_805F97D8:;
    ppc_fp_available_inline(cpu, 0x805F97D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)48, false, 0u, false, 0x805F97D8u);   /* psq_l f6, 48(r3), 0, 0 */
label_805F97DC:;
    cpu->ctr = cpu->gpr[6];   /* mtctr r6 */
label_805F97E0:;
    ppc_fp_available_inline(cpu, 0x805F97E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 8u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x805F97E0u);   /* psq_l f8, 0(r4), 0, 0 */
label_805F97E4:;
    cpu->gpr[5] = cpu->gpr[5] + 4294967292u;   /* addi r5,r5,-4 */
label_805F97E8:;
    ppc_fp_available_inline(cpu, 0x805F97E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->fpr[14]);   /* stfd f14,8(r1) */
label_805F97EC:;
    ppc_fp_available_inline(cpu, 0x805F97EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 7u, cpu->gpr[3] + (u32)(s32)56, false, 0u, false, 0x805F97ECu);   /* psq_l f7, 56(r3), 0, 0 */
label_805F97F0:;
    ppc_fp_available_inline(cpu, 0x805F97F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[4] + (u32)(s32)8; bool ok = ppc_psq_load_inline(cpu, 9u, ea, true, 0u, false, 0x805F97F0u);
      if (ok) cpu->gpr[4] = ea; }   /* psq_lu f9, 8(r4), 1, 0 */
label_805F97F4:;
    ppc_fp_available_inline(cpu, 0x805F97F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 13u, 6u, 8u);   /* ps_mul f13, f6, f8 */
label_805F97F8:;
    ppc_fp_available_inline(cpu, 0x805F97F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x805F97F8u);   /* psq_l f0, 0(r3), 0, 0 */
label_805F97FC:;
    ppc_fp_available_inline(cpu, 0x805F97FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 14u, cpu->gpr[1] + (u32)(s32)16, false, 0u, false, 0x805F97FCu);   /* psq_st f14, 16(r1), 0, 0 */
label_805F9800:;
    ppc_fp_available_inline(cpu, 0x805F9800);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 13u, 7u, 9u, 13u, false, false);   /* ps_madd f13, f7, f9, f13 */
label_805F9804:;
    ppc_fp_available_inline(cpu, 0x805F9804);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x805F9804u);   /* psq_l f2, 16(r3), 0, 0 */
label_805F9808:;
    ppc_fp_available_inline(cpu, 0x805F9808);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 ps0 = cpu->ps1[9]; f64 ps1 = cpu->ps1[9]; cpu->fpr[14] = ps0; cpu->ps1[14] = ps1; }   /* ps_merge11 f14, f9, f9 */
label_805F980C:;
    ppc_fp_available_inline(cpu, 0x805F980C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 10u, 0u, 8u);   /* ps_mul f10, f0, f8 */
label_805F9810:;
    ppc_fp_available_inline(cpu, 0x805F9810);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x805F9810u);   /* psq_l f4, 32(r3), 0, 0 */
label_805F9814:;
    ppc_fp_available_inline(cpu, 0x805F9814);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 11u, 2u, 8u);   /* ps_mul f11, f2, f8 */
label_805F9818:;
    ppc_fp_available_inline(cpu, 0x805F9818);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x805F9818u);   /* psq_l f1, 8(r3), 0, 0 */
label_805F981C:;
    ppc_fp_available_inline(cpu, 0x805F981C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 12u, 4u, 8u);   /* ps_mul f12, f4, f8 */
label_805F9820:;
    ppc_fp_available_inline(cpu, 0x805F9820);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x805F9820u);   /* psq_l f3, 24(r3), 0, 0 */
label_805F9824:;
    ppc_fp_available_inline(cpu, 0x805F9824);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_sum0(cpu, 13u, 13u, 13u, 13u);   /* ps_sum0 f13, f13, f13, f13 */
label_805F9828:;
    ppc_fp_available_inline(cpu, 0x805F9828);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x805F9828u);   /* psq_l f5, 40(r3), 0, 0 */
label_805F982C:;
    cpu->downcount -= 38u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x805F982C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 10u, 1u, 9u, 10u, false, false);   /* ps_madd f10, f1, f9, f10 */
label_805F9830:;
    ppc_fp_available_inline(cpu, 0x805F9830);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 11u, 3u, 9u, 11u, false, false);   /* ps_madd f11, f3, f9, f11 */
label_805F9834:;
    ppc_fp_available_inline(cpu, 0x805F9834);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 12u, 5u, 9u, 12u, false, false);   /* ps_madd f12, f5, f9, f12 */
label_805F9838:;
    ppc_fp_available_inline(cpu, 0x805F9838);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_sum0(cpu, 10u, 10u, 10u, 10u);   /* ps_sum0 f10, f10, f10, f10 */
label_805F983C:;
    ppc_fp_available_inline(cpu, 0x805F983C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_sum0(cpu, 11u, 11u, 11u, 11u);   /* ps_sum0 f11, f11, f11, f11 */
label_805F9840:;
    ppc_fp_available_inline(cpu, 0x805F9840);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_sum0(cpu, 12u, 12u, 12u, 12u);   /* ps_sum0 f12, f12, f12, f12 */
label_805F9844:;
    ppc_fp_available_inline(cpu, 0x805F9844);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_div_op(cpu, 13u, 14u, 13u);   /* ps_div f13, f14, f13 */
label_805F9848:;
    ppc_fp_available_inline(cpu, 0x805F9848);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[4] + (u32)(s32)4; bool ok = ppc_psq_load_inline(cpu, 8u, ea, false, 0u, false, 0x805F9848u);
      if (ok) cpu->gpr[4] = ea; }   /* psq_lu f8, 4(r4), 0, 0 */
label_805F984C:;
    ppc_fp_available_inline(cpu, 0x805F984C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[4] + (u32)(s32)8; bool ok = ppc_psq_load_inline(cpu, 9u, ea, true, 0u, false, 0x805F984Cu);
      if (ok) cpu->gpr[4] = ea; }   /* psq_lu f9, 8(r4), 1, 0 */
label_805F9850:;
    ppc_fp_available_inline(cpu, 0x805F9850);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 10u, 10u, 13u);   /* ps_mul f10, f10, f13 */
label_805F9854:;
    ppc_fp_available_inline(cpu, 0x805F9854);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[5] + (u32)(s32)4; bool ok = ppc_psq_store_inline(cpu, 10u, ea, true, 0u, false, 0x805F9854u);
      if (ok) cpu->gpr[5] = ea; }   /* psq_stu f10, 4(r5), 1, 0 */
label_805F9858:;
    ppc_fp_available_inline(cpu, 0x805F9858);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 11u, 11u, 13u);   /* ps_mul f11, f11, f13 */
label_805F985C:;
    ppc_fp_available_inline(cpu, 0x805F985C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[5] + (u32)(s32)4; bool ok = ppc_psq_store_inline(cpu, 11u, ea, true, 0u, false, 0x805F985Cu);
      if (ok) cpu->gpr[5] = ea; }   /* psq_stu f11, 4(r5), 1, 0 */
label_805F9860:;
    ppc_fp_available_inline(cpu, 0x805F9860);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 12u, 12u, 13u);   /* ps_mul f12, f12, f13 */
label_805F9864:;
    ppc_fp_available_inline(cpu, 0x805F9864);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[5] + (u32)(s32)4; bool ok = ppc_psq_store_inline(cpu, 12u, ea, true, 0u, false, 0x805F9864u);
      if (ok) cpu->gpr[5] = ea; }   /* psq_stu f12, 4(r5), 1, 0 */
label_805F9868:;
    ppc_fp_available_inline(cpu, 0x805F9868);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 13u, 6u, 8u);   /* ps_mul f13, f6, f8 */
label_805F986C:;
    ppc_fp_available_inline(cpu, 0x805F986C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 10u, 0u, 8u);   /* ps_mul f10, f0, f8 */
label_805F9870:;
    ppc_fp_available_inline(cpu, 0x805F9870);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 11u, 2u, 8u);   /* ps_mul f11, f2, f8 */
label_805F9874:;
    ppc_fp_available_inline(cpu, 0x805F9874);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 13u, 7u, 9u, 13u, false, false);   /* ps_madd f13, f7, f9, f13 */
label_805F9878:;
    ppc_fp_available_inline(cpu, 0x805F9878);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 12u, 4u, 8u);   /* ps_mul f12, f4, f8 */
label_805F987C:;
    ppc_fp_available_inline(cpu, 0x805F987C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_sum0(cpu, 13u, 13u, 13u, 13u);   /* ps_sum0 f13, f13, f13, f13 */
label_805F9880:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x805F982Cu;   /* loop yield: hand the head back */
        goto label_805F982C;
    }   /* 16, 0, 0x805F982C */
label_805F9884:;
    cpu->downcount -= 33u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x805F9884);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 10u, 1u, 9u, 10u, false, false);   /* ps_madd f10, f1, f9, f10 */
label_805F9888:;
    ppc_fp_available_inline(cpu, 0x805F9888);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 11u, 3u, 9u, 11u, false, false);   /* ps_madd f11, f3, f9, f11 */
label_805F988C:;
    ppc_fp_available_inline(cpu, 0x805F988C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 12u, 5u, 9u, 12u, false, false);   /* ps_madd f12, f5, f9, f12 */
label_805F9890:;
    ppc_fp_available_inline(cpu, 0x805F9890);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_sum0(cpu, 10u, 10u, 10u, 10u);   /* ps_sum0 f10, f10, f10, f10 */
label_805F9894:;
    ppc_fp_available_inline(cpu, 0x805F9894);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_sum0(cpu, 11u, 11u, 11u, 11u);   /* ps_sum0 f11, f11, f11, f11 */
label_805F9898:;
    ppc_fp_available_inline(cpu, 0x805F9898);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_sum0(cpu, 12u, 12u, 12u, 12u);   /* ps_sum0 f12, f12, f12, f12 */
label_805F989C:;
    ppc_fp_available_inline(cpu, 0x805F989C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_div_op(cpu, 13u, 14u, 13u);   /* ps_div f13, f14, f13 */
label_805F98A0:;
    ppc_fp_available_inline(cpu, 0x805F98A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 10u, 10u, 13u);   /* ps_mul f10, f10, f13 */
label_805F98A4:;
    ppc_fp_available_inline(cpu, 0x805F98A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 10u, cpu->gpr[5] + (u32)(s32)4, true, 0u, false, 0x805F98A4u);   /* psq_st f10, 4(r5), 1, 0 */
label_805F98A8:;
    ppc_fp_available_inline(cpu, 0x805F98A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 11u, 11u, 13u);   /* ps_mul f11, f11, f13 */
label_805F98AC:;
    ppc_fp_available_inline(cpu, 0x805F98AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 11u, cpu->gpr[5] + (u32)(s32)8, true, 0u, false, 0x805F98ACu);   /* psq_st f11, 8(r5), 1, 0 */
label_805F98B0:;
    ppc_fp_available_inline(cpu, 0x805F98B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 12u, 12u, 13u);   /* ps_mul f12, f12, f13 */
label_805F98B4:;
    ppc_fp_available_inline(cpu, 0x805F98B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 12u, cpu->gpr[5] + (u32)(s32)12, true, 0u, false, 0x805F98B4u);   /* psq_st f12, 12(r5), 1, 0 */
label_805F98B8:;
    ppc_fp_available_inline(cpu, 0x805F98B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 14u, cpu->gpr[1] + (u32)(s32)16, false, 0u, false, 0x805F98B8u);   /* psq_l f14, 16(r1), 0, 0 */
label_805F98BC:;
    ppc_fp_available_inline(cpu, 0x805F98BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[14] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lfd f14,8(r1) */
label_805F98C0:;
    cpu->gpr[1] = cpu->gpr[1] + 24u;   /* addi r1,r1,24 */
label_805F98C4:;
    return cpu->lr;   /* blr */
}
