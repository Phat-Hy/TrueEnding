/* Port of PSMTX44Identity (0x805F9750, recomp/native/805F9750_PSMTX44Identity.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x805F9750  tls_native_fn_805F9750  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_805F9750(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x805F9750);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x805F9750u);   /* psq_l f0, 0(r4), 0, 0 */
    ppc_fp_available_inline(cpu, 0x805F9754);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)48, false, 0u, false, 0x805F9754u);   /* psq_l f2, 48(r3), 0, 0 */
    ppc_fp_available_inline(cpu, 0x805F9758);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)8, true, 0u, false, 0x805F9758u);   /* psq_l f1, 8(r4), 1, 0 */
    ppc_fp_available_inline(cpu, 0x805F975C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 4u, 0u, 2u);   /* ps_mul f4, f0, f2 */
    ppc_fp_available_inline(cpu, 0x805F9760);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)56, false, 0u, false, 0x805F9760u);   /* psq_l f3, 56(r3), 0, 0 */
    ppc_fp_available_inline(cpu, 0x805F9764);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 5u, 1u, 3u, 4u, false, false);   /* ps_madd f5, f1, f3, f4 */
    ppc_fp_available_inline(cpu, 0x805F9768);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 ps0 = cpu->ps1[1]; f64 ps1 = cpu->ps1[1]; cpu->fpr[12] = ps0; cpu->ps1[12] = ps1; }   /* ps_merge11 f12, f1, f1 */
    ppc_fp_available_inline(cpu, 0x805F976C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_sum0(cpu, 13u, 5u, 5u, 5u);   /* ps_sum0 f13, f5, f5, f5 */
    ppc_fp_available_inline(cpu, 0x805F9770);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x805F9770u);   /* psq_l f4, 0(r3), 0, 0 */
    ppc_fp_available_inline(cpu, 0x805F9774);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 ps0 = cpu->fpr[13]; f64 ps1 = cpu->fpr[13]; cpu->fpr[13] = ps0; cpu->ps1[13] = ps1; }   /* ps_merge00 f13, f13, f13 */
    ppc_fp_available_inline(cpu, 0x805F9778);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x805F9778u);   /* psq_l f5, 8(r3), 0, 0 */
    ppc_fp_available_inline(cpu, 0x805F977C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_div_op(cpu, 13u, 12u, 13u);   /* ps_div f13, f12, f13 */
    ppc_fp_available_inline(cpu, 0x805F9780);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x805F9780u);   /* psq_l f6, 16(r3), 0, 0 */
    ppc_fp_available_inline(cpu, 0x805F9784);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 7u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x805F9784u);   /* psq_l f7, 24(r3), 0, 0 */
    ppc_fp_available_inline(cpu, 0x805F9788);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 8u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x805F9788u);   /* psq_l f8, 32(r3), 0, 0 */
    ppc_fp_available_inline(cpu, 0x805F978C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 9u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x805F978Cu);   /* psq_l f9, 40(r3), 0, 0 */
    ppc_fp_available_inline(cpu, 0x805F9790);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 4u, 0u, 4u);   /* ps_mul f4, f0, f4 */
    ppc_fp_available_inline(cpu, 0x805F9794);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 2u, 1u, 5u, 4u, false, false);   /* ps_madd f2, f1, f5, f4 */
    ppc_fp_available_inline(cpu, 0x805F9798);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 6u, 0u, 6u);   /* ps_mul f6, f0, f6 */
    ppc_fp_available_inline(cpu, 0x805F979C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 3u, 1u, 7u, 6u, false, false);   /* ps_madd f3, f1, f7, f6 */
    ppc_fp_available_inline(cpu, 0x805F97A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 8u, 0u, 8u);   /* ps_mul f8, f0, f8 */
    ppc_fp_available_inline(cpu, 0x805F97A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_sum0(cpu, 2u, 2u, 2u, 2u);   /* ps_sum0 f2, f2, f2, f2 */
    ppc_fp_available_inline(cpu, 0x805F97A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 9u, 1u, 9u, 8u, false, false);   /* ps_madd f9, f1, f9, f8 */
    ppc_fp_available_inline(cpu, 0x805F97AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_sum1(cpu, 2u, 3u, 2u, 3u);   /* ps_sum1 f2, f3, f2, f3 */
    ppc_fp_available_inline(cpu, 0x805F97B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_sum0(cpu, 3u, 9u, 9u, 9u);   /* ps_sum0 f3, f9, f9, f9 */
    ppc_fp_available_inline(cpu, 0x805F97B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 2u, 2u, 13u);   /* ps_mul f2, f2, f13 */
    ppc_fp_available_inline(cpu, 0x805F97B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x805F97B8u);   /* psq_st f2, 0(r5), 0, 0 */
    ppc_fp_available_inline(cpu, 0x805F97BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 3u, 3u, 13u);   /* ps_mul f3, f3, f13 */
    ppc_fp_available_inline(cpu, 0x805F97C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[5] + (u32)(s32)8, true, 0u, false, 0x805F97C0u);   /* psq_st f3, 8(r5), 1, 0 */
    return cpu->lr;   /* blr */
}
