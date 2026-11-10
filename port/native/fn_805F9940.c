/* Port of PSVECMag (0x805F9940, vec.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x805F9940  tls_native_fn_805F9940  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_805F9940(CPUState* cpu) {
    goto label_805F9940;   /* the region is a graph: enter at the row's pc */
label_805F9940:;
    ppc_fp_available_inline(cpu, 0x805F9940);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x805F9940u);   /* psq_l f0, 0(r3), 0, 0 */
label_805F9944:;
    ppc_fp_available_inline(cpu, 0x805F9944);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-40);   /* lfs f4,-40(r2) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_805F9948:;
    ppc_fp_available_inline(cpu, 0x805F9948);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 0u, 0u, 0u);   /* ps_mul f0, f0, f0 */
label_805F994C:;
    ppc_fp_available_inline(cpu, 0x805F994C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lfs f1,8(r3) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_805F9950:;
    ppc_fp_available_inline(cpu, 0x805F9950);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 2u, 4u, 4u);   /* fsubs f2, f4, f4 */
label_805F9954:;
    ppc_fp_available_inline(cpu, 0x805F9954);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 1u, 1u, 1u, 0u, false, false);   /* ps_madd f1, f1, f1, f0 */
label_805F9958:;
    ppc_fp_available_inline(cpu, 0x805F9958);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_sum0(cpu, 1u, 1u, 0u, 0u);   /* ps_sum0 f1, f1, f0, f0 */
label_805F995C:;
    ppc_fp_available_inline(cpu, 0x805F995C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[2], false);   /* fcmpu cr0, f1, f2 */
label_805F9960:;
    if ((cpu->cr & 0x20000000u) != 0u) return cpu->lr;   /* 12, 2 */
label_805F9964:;
    ppc_fp_available_inline(cpu, 0x805F9964);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_frsqrte(cpu, cpu->fpr[1], &r)) cpu->fpr[0] = r; }   /* frsqrte f0, f1 */
label_805F9968:;
    ppc_fp_available_inline(cpu, 0x805F9968);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-36);   /* lfs f3,-36(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_805F996C:;
    ppc_fp_available_inline(cpu, 0x805F996C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 2u, 0u, 0u);   /* fmuls f2, f0, f0 */
label_805F9970:;
    ppc_fp_available_inline(cpu, 0x805F9970);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 4u);   /* fmuls f0, f0, f4 */
label_805F9974:;
    ppc_fp_available_inline(cpu, 0x805F9974);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[2], cpu->fpr[1], cpu->fpr[3], true, true, true, &r)) cpu->fpr[2] = cpu->ps1[2] = r; }   /* fnmsubs f2, f2, f1, f3 */
label_805F9978:;
    ppc_fp_available_inline(cpu, 0x805F9978);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 2u, 0u);   /* fmuls f0, f2, f0 */
label_805F997C:;
    ppc_fp_available_inline(cpu, 0x805F997C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 1u, 0u);   /* fmuls f1, f1, f0 */
label_805F9980:;
    return cpu->lr;   /* blr */
}
