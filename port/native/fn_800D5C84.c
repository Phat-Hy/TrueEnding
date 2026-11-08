/* Port of fn_800D5C84 (0x800D5C84, recomp/native/800D5C84_fn_800D5C84.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800D5C84  tls_native_fn_800D5C84  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_800D5C84(CPUState* cpu) {
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29628);   /* lfs f11,-29628(r2) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 9u, 1u, 4u);   /* fmuls f9, f1, f4 */
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29632);   /* lfs f12,-29632(r2) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
    cpu->fpr[8] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[2]) ^ 0x8000000000000000ull);   /* fneg f8, f2 */
    ppc_fmuls(cpu, 10u, 11u, 4u);   /* fmuls f10, f11, f4 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29620);   /* lfs f7,-29620(r2) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29624);   /* lfs f0,-29624(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)0, (f32)cpu->fpr[9]);   /* stfs f9,0(r3) */
    ppc_fmuls(cpu, 13u, 1u, 3u);   /* fmuls f13, f1, f3 */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[0], cpu->fpr[3], cpu->fpr[10], true, true, false, &r)) cpu->fpr[9] = cpu->ps1[9] = r; }   /* fmsubs f9, f0, f3, f10 */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[11], cpu->fpr[3], cpu->fpr[10], true, true, false, &r)) cpu->fpr[0] = cpu->ps1[0] = r; }   /* fmsubs f0, f11, f3, f10 */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)4, (f32)cpu->fpr[13]);   /* stfs f13,4(r3) */
    ppc_fmuls(cpu, 8u, 8u, 3u);   /* fmuls f8, f8, f3 */
    ppc_fadds(cpu, 9u, 11u, 9u);   /* fadds f9, f11, f9 */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)8, (f32)cpu->fpr[12]);   /* stfs f12,8(r3) */
    ppc_fsubs(cpu, 0u, 0u, 11u);   /* fsubs f0, f0, f11 */
    ppc_fmuls(cpu, 3u, 2u, 4u);   /* fmuls f3, f2, f4 */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)16, (f32)cpu->fpr[8]);   /* stfs f8,16(r3) */
    ppc_fsubs(cpu, 4u, 9u, 5u);   /* fsubs f4, f9, f5 */
    ppc_fadds(cpu, 0u, 6u, 0u);   /* fadds f0, f6, f0 */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)20, (f32)cpu->fpr[3]);   /* stfs f3,20(r3) */
    ppc_fmuls(cpu, 1u, 1u, 4u);   /* fmuls f1, f1, f4 */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)24, (f32)cpu->fpr[12]);   /* stfs f12,24(r3) */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[2], cpu->fpr[0], cpu->fpr[7], true, false, false, &r)) cpu->fpr[0] = cpu->ps1[0] = r; }   /* fmadds f0, f2, f0, f7 */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)12, (f32)cpu->fpr[1]);   /* stfs f1,12(r3) */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)28, (f32)cpu->fpr[0]);   /* stfs f0,28(r3) */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)32, (f32)cpu->fpr[12]);   /* stfs f12,32(r3) */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)36, (f32)cpu->fpr[12]);   /* stfs f12,36(r3) */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)40, (f32)cpu->fpr[7]);   /* stfs f7,40(r3) */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)44, (f32)cpu->fpr[12]);   /* stfs f12,44(r3) */
    return cpu->lr;   /* blr */
}
