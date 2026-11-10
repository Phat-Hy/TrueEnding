/* Port of PSMTXQuat (0x805F9190, recomp/native/805F9190_PSMTXQuat.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x805F9190  tls_native_fn_805F9190  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_805F9190(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x805F9190);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x805F9190u);   /* psq_l f4, 0(r4), 0, 0 */
    ppc_fp_available_inline(cpu, 0x805F9194);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x805F9194u);   /* psq_l f5, 8(r4), 0, 0 */
    ppc_fp_available_inline(cpu, 0x805F9198);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 6u, 4u, 4u);   /* ps_mul f6, f4, f4 */
    ppc_fp_available_inline(cpu, 0x805F919C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-80);   /* lfs f1,-80(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x805F91A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 ps0 = cpu->ps1[4]; f64 ps1 = cpu->fpr[4]; cpu->fpr[9] = ps0; cpu->ps1[9] = ps1; }   /* ps_merge10 f9, f4, f4 */
    ppc_fp_available_inline(cpu, 0x805F91A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 1u, 1u);   /* fsubs f0, f1, f1 */
    ppc_fp_available_inline(cpu, 0x805F91A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 8u, 5u, 5u, 6u, false, false);   /* ps_madd f8, f5, f5, f6 */
    ppc_fp_available_inline(cpu, 0x805F91AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_muls1(cpu, 10u, 5u, 5u);   /* ps_muls1 f10, f5, f5 */
    ppc_fp_available_inline(cpu, 0x805F91B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)12, true, 0u, false, 0x805F91B0u);   /* psq_st f0, 12(r3), 1, 0 */
    ppc_fp_available_inline(cpu, 0x805F91B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 2u, 1u, 1u);   /* fadds f2, f1, f1 */
    ppc_fp_available_inline(cpu, 0x805F91B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_sum0(cpu, 3u, 8u, 8u, 8u);   /* ps_sum0 f3, f8, f8, f8 */
    ppc_fp_available_inline(cpu, 0x805F91BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)44, true, 0u, false, 0x805F91BCu);   /* psq_st f0, 44(r3), 1, 0 */
    ppc_fp_available_inline(cpu, 0x805F91C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 7u, 5u, 5u);   /* ps_mul f7, f5, f5 */
    ppc_fp_available_inline(cpu, 0x805F91C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 12u, 4u, 9u, 10u, false, false);   /* ps_madd f12, f4, f9, f10 */
    ppc_fp_available_inline(cpu, 0x805F91C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fres(cpu, cpu->fpr[3], &r)) cpu->fpr[13] = cpu->ps1[13] = r; }   /* fres f13, f3 */
    ppc_fp_available_inline(cpu, 0x805F91CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 3u, 3u, 13u, 2u, true, true);   /* ps_nmsub f3, f3, f13, f2 */
    ppc_fp_available_inline(cpu, 0x805F91D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_muls1(cpu, 11u, 9u, 5u);   /* ps_muls1 f11, f9, f5 */
    ppc_fp_available_inline(cpu, 0x805F91D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 10u, 4u, 9u, 10u, true, false);   /* ps_msub f10, f4, f9, f10 */
    ppc_fp_available_inline(cpu, 0x805F91D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 3u, 13u, 3u);   /* ps_mul f3, f13, f3 */
    ppc_fp_available_inline(cpu, 0x805F91DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madds0(cpu, 9u, 4u, 5u, 11u);   /* ps_madds0 f9, f4, f5, f11 */
    ppc_fp_available_inline(cpu, 0x805F91E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_sum1(cpu, 8u, 7u, 8u, 6u);   /* ps_sum1 f8, f7, f8, f6 */
    ppc_fp_available_inline(cpu, 0x805F91E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 3u, 2u);   /* fmuls f3, f3, f2 */
    ppc_fp_available_inline(cpu, 0x805F91E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 11u, 11u, 2u, 9u, true, true);   /* ps_nmsub f11, f11, f2, f9 */
    ppc_fp_available_inline(cpu, 0x805F91EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_sum0(cpu, 6u, 6u, 6u, 6u);   /* ps_sum0 f6, f6, f6, f6 */
    ppc_fp_available_inline(cpu, 0x805F91F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 9u, 9u, 3u);   /* ps_mul f9, f9, f3 */
    ppc_fp_available_inline(cpu, 0x805F91F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 11u, 11u, 3u);   /* ps_mul f11, f11, f3 */
    ppc_fp_available_inline(cpu, 0x805F91F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 8u, 8u, 3u, 1u, true, true);   /* ps_nmsub f8, f8, f3, f1 */
    ppc_fp_available_inline(cpu, 0x805F91FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 9u, cpu->gpr[3] + (u32)(s32)8, true, 0u, false, 0x805F91FCu);   /* psq_st f9, 8(r3), 1, 0 */
    ppc_fp_available_inline(cpu, 0x805F9200);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 12u, 12u, 3u);   /* ps_mul f12, f12, f3 */
    ppc_fp_available_inline(cpu, 0x805F9204);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 10u, 10u, 3u);   /* ps_mul f10, f10, f3 */
    ppc_fp_available_inline(cpu, 0x805F9208);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 ps0 = cpu->ps1[11]; f64 ps1 = cpu->fpr[0]; cpu->fpr[7] = ps0; cpu->ps1[7] = ps1; }   /* ps_merge10 f7, f11, f0 */
    ppc_fp_available_inline(cpu, 0x805F920C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 ps0 = cpu->fpr[12]; f64 ps1 = cpu->fpr[8]; cpu->fpr[5] = ps0; cpu->ps1[5] = ps1; }   /* ps_merge00 f5, f12, f8 */
    ppc_fp_available_inline(cpu, 0x805F9210);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 ps0 = cpu->ps1[8]; f64 ps1 = cpu->fpr[10]; cpu->fpr[4] = ps0; cpu->ps1[4] = ps1; }   /* ps_merge10 f4, f8, f10 */
    ppc_fp_available_inline(cpu, 0x805F9214);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 7u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x805F9214u);   /* psq_st f7, 24(r3), 0, 0 */
    ppc_fp_available_inline(cpu, 0x805F9218);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 ps0 = cpu->fpr[11]; f64 ps1 = cpu->ps1[9]; cpu->fpr[13] = ps0; cpu->ps1[13] = ps1; }   /* ps_merge01 f13, f11, f9 */
    ppc_fp_available_inline(cpu, 0x805F921C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 6u, 6u, 3u, 1u, true, true);   /* ps_nmsub f6, f6, f3, f1 */
    ppc_fp_available_inline(cpu, 0x805F9220);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x805F9220u);   /* psq_st f5, 16(r3), 0, 0 */
    ppc_fp_available_inline(cpu, 0x805F9224);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, true, 0u, false, 0x805F9224u);   /* psq_st f6, 40(r3), 1, 0 */
    ppc_fp_available_inline(cpu, 0x805F9228);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x805F9228u);   /* psq_st f4, 0(r3), 0, 0 */
    ppc_fp_available_inline(cpu, 0x805F922C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 13u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x805F922Cu);   /* psq_st f13, 32(r3), 0, 0 */
    return cpu->lr;   /* blr */
}
