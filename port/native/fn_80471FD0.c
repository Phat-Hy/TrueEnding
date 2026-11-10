/* Port of atn_Curve_evalHermite (0x80471FD0, recomp/native/80471FD0_atn_Curve_evalHermite.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80471FD0  tls_native_fn_80471FD0  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80471FD0(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x80471FD0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fres(cpu, cpu->fpr[2], &r)) cpu->fpr[11] = cpu->ps1[11] = r; }   /* fres f11, f2 */
    ppc_fp_available_inline(cpu, 0x80471FD4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x80471FD4u);   /* psq_l f4, 0(r5), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80471FD8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[5] + (u32)(s32)8, false, 0u, false, 0x80471FD8u);   /* psq_l f5, 8(r5), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80471FDC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 12u, 1u, 11u);   /* fmul f12, f1, f11 */
    ppc_fp_available_inline(cpu, 0x80471FE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[5] + (u32)(s32)16, false, 0u, false, 0x80471FE0u);   /* psq_l f6, 16(r5), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80471FE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 7u, cpu->gpr[5] + (u32)(s32)24, false, 0u, false, 0x80471FE4u);   /* psq_l f7, 24(r5), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80471FE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 11u, 12u, 12u);   /* fmul f11, f12, f12 */
    ppc_fp_available_inline(cpu, 0x80471FEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 ps0 = cpu->ps1[4]; f64 ps1 = cpu->fpr[12]; cpu->fpr[8] = ps0; cpu->ps1[8] = ps1; }   /* ps_merge10 f8, f4, f12 */
    ppc_fp_available_inline(cpu, 0x80471FF0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 ps0 = cpu->ps1[4]; f64 ps1 = cpu->fpr[2]; cpu->fpr[10] = ps0; cpu->ps1[10] = ps1; }   /* ps_merge10 f10, f4, f2 */
    ppc_fp_available_inline(cpu, 0x80471FF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 ps0 = cpu->fpr[11]; f64 ps1 = cpu->fpr[11]; cpu->fpr[9] = ps0; cpu->ps1[9] = ps1; }   /* ps_merge00 f9, f11, f11 */
    ppc_fp_available_inline(cpu, 0x80471FF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 9u, 9u, 8u);   /* ps_mul f9, f9, f8 */
    ppc_fp_available_inline(cpu, 0x80471FFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)0, false, 6u, false, 0x80471FFCu);   /* psq_l f0, 0(r3), 0, 6 */
    ppc_fp_available_inline(cpu, 0x80472000);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)0, false, 6u, false, 0x80472000u);   /* psq_l f3, 0(r4), 0, 6 */
    ppc_fp_available_inline(cpu, 0x80472004);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madds1(cpu, 11u, 4u, 9u, 8u);   /* ps_madds1 f11, f4, f9, f8 */
    ppc_fp_available_inline(cpu, 0x80472008);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_muls1(cpu, 12u, 6u, 9u);   /* ps_muls1 f12, f6, f9 */
    ppc_fp_available_inline(cpu, 0x8047200C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madds0(cpu, 11u, 5u, 9u, 11u);   /* ps_madds0 f11, f5, f9, f11 */
    ppc_fp_available_inline(cpu, 0x80472010);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madds0(cpu, 12u, 7u, 9u, 12u);   /* ps_madds0 f12, f7, f9, f12 */
    ppc_fp_available_inline(cpu, 0x80472014);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 11u, 0u, 11u);   /* ps_mul f11, f0, f11 */
    ppc_fp_available_inline(cpu, 0x80472018);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 12u, 3u, 12u);   /* ps_mul f12, f3, f12 */
    ppc_fp_available_inline(cpu, 0x8047201C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_add_op(cpu, 11u, 12u, 11u);   /* ps_add f11, f12, f11 */
    ppc_fp_available_inline(cpu, 0x80472020);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 11u, 11u, 10u);   /* ps_mul f11, f11, f10 */
    ppc_fp_available_inline(cpu, 0x80472024);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_sum0(cpu, 1u, 11u, 11u, 11u);   /* ps_sum0 f1, f11, f11, f11 */
    return cpu->lr;   /* blr */
}
