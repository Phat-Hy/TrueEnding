/* Port of PSMTXMultVecArraySR (0x805F95A0, recomp/native/805F95A0_PSMTXMultVecArraySR.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x805F95A0  tls_native_fn_805F95A0  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_805F95A0(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x805F95A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 11u, 4u, 3u);   /* fsubs f11, f4, f3 */
    ppc_fp_available_inline(cpu, 0x805F95A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-56);   /* lfs f8,-56(r2) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x805F95A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-64);   /* lfs f10,-64(r2) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x805F95AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 7u, 1u, 2u);   /* fsubs f7, f1, f2 */
    ppc_fp_available_inline(cpu, 0x805F95B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 6u, 5u);   /* fsubs f0, f6, f5 */
    ppc_fp_available_inline(cpu, 0x805F95B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-60);   /* lfs f9,-60(r2) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x805F95B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 12u, 10u, 11u);   /* fdivs f12, f10, f11 */
    ppc_fp_available_inline(cpu, 0x805F95BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-52);   /* lfs f5,-52(r2) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x805F95C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)4, (f32)cpu->fpr[8]);   /* stfs f8,4(r3) */
    ppc_fp_available_inline(cpu, 0x805F95C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)8, (f32)cpu->fpr[8]);   /* stfs f8,8(r3) */
    ppc_fp_available_inline(cpu, 0x805F95C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)16, (f32)cpu->fpr[8]);   /* stfs f8,16(r3) */
    ppc_fp_available_inline(cpu, 0x805F95CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)24, (f32)cpu->fpr[8]);   /* stfs f8,24(r3) */
    ppc_fp_available_inline(cpu, 0x805F95D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 11u, 10u, 7u);   /* fdivs f11, f10, f7 */
    ppc_fp_available_inline(cpu, 0x805F95D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)32, (f32)cpu->fpr[8]);   /* stfs f8,32(r3) */
    ppc_fp_available_inline(cpu, 0x805F95D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)36, (f32)cpu->fpr[8]);   /* stfs f8,36(r3) */
    ppc_fp_available_inline(cpu, 0x805F95DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)48, (f32)cpu->fpr[8]);   /* stfs f8,48(r3) */
    ppc_fp_available_inline(cpu, 0x805F95E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)52, (f32)cpu->fpr[8]);   /* stfs f8,52(r3) */
    ppc_fp_available_inline(cpu, 0x805F95E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)56, (f32)cpu->fpr[8]);   /* stfs f8,56(r3) */
    ppc_fp_available_inline(cpu, 0x805F95E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 7u, 10u, 0u);   /* fdivs f7, f10, f0 */
    ppc_fp_available_inline(cpu, 0x805F95EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)60, (f32)cpu->fpr[10]);   /* stfs f10,60(r3) */
    ppc_fp_available_inline(cpu, 0x805F95F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[6]) ^ 0x8000000000000000ull);   /* fneg f0, f6 */
    ppc_fp_available_inline(cpu, 0x805F95F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 1u, 1u, 2u);   /* fadds f1, f1, f2 */
    ppc_fp_available_inline(cpu, 0x805F95F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 3u, 4u, 3u);   /* fadds f3, f4, f3 */
    ppc_fp_available_inline(cpu, 0x805F95FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 6u, 9u, 12u);   /* fmuls f6, f9, f12 */
    ppc_fp_available_inline(cpu, 0x805F9600);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 7u);   /* fmuls f0, f0, f7 */
    ppc_fp_available_inline(cpu, 0x805F9604);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[3]) ^ 0x8000000000000000ull);   /* fneg f2, f3 */
    ppc_fp_available_inline(cpu, 0x805F9608);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)0, (f32)cpu->fpr[6]);   /* stfs f6,0(r3) */
    ppc_fp_available_inline(cpu, 0x805F960C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 9u, 11u);   /* fmuls f3, f9, f11 */
    ppc_fp_available_inline(cpu, 0x805F9610);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[1]) ^ 0x8000000000000000ull);   /* fneg f1, f1 */
    ppc_fp_available_inline(cpu, 0x805F9614);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)44, (f32)cpu->fpr[0]);   /* stfs f0,44(r3) */
    ppc_fp_available_inline(cpu, 0x805F9618);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 4u, 12u, 2u);   /* fmuls f4, f12, f2 */
    ppc_fp_available_inline(cpu, 0x805F961C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)20, (f32)cpu->fpr[3]);   /* stfs f3,20(r3) */
    ppc_fp_available_inline(cpu, 0x805F9620);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 2u, 11u, 1u);   /* fmuls f2, f11, f1 */
    ppc_fp_available_inline(cpu, 0x805F9624);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 5u, 7u);   /* fmuls f1, f5, f7 */
    ppc_fp_available_inline(cpu, 0x805F9628);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)12, (f32)cpu->fpr[4]);   /* stfs f4,12(r3) */
    ppc_fp_available_inline(cpu, 0x805F962C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)28, (f32)cpu->fpr[2]);   /* stfs f2,28(r3) */
    ppc_fp_available_inline(cpu, 0x805F9630);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)40, (f32)cpu->fpr[1]);   /* stfs f1,40(r3) */
    return cpu->lr;   /* blr */
}
