/* Port of fn_80070B60 (0x80070B60, recomp/native/80070B60_fn_80070B60.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80070B60  tls_native_fn_80070B60  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80070B60(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-96; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -96(r1) */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)80, cpu->fpr[31]);   /* stfd f31,80(r1) */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)88, false, 0u, false, 0x80070B68u);   /* psq_st f31, 88(r1), 0, 0 */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lfs f10,8(r4) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[1] + 44u;   /* addi r5,r1,44 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)20);   /* lfs f3,20(r4) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->fpr[5] = cpu->fpr[1];   /* fmr f5, f1 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lfs f8,4(r4) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    cpu->gpr[6] = cpu->gpr[1] + 32u;   /* addi r6,r1,32 */
    ppc_fsubs(cpu, 12u, 3u, 10u);   /* fsubs f12, f3, f10 */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)16);   /* lfs f9,16(r4) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31544);   /* lfs f4,-31544(r2) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 13u, 9u, 8u);   /* fsubs f13, f9, f8 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)12);   /* lfs f7,12(r4) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 11u, 12u, 4u);   /* fmuls f11, f12, f4 */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lfs f6,0(r4) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[12]);   /* stfs f12,28(r1) */
    ppc_fmuls(cpu, 31u, 13u, 4u);   /* fmuls f31, f13, f4 */
    ppc_fadds(cpu, 0u, 11u, 10u);   /* fadds f0, f11, f10 */
    ppc_fsubs(cpu, 12u, 7u, 6u);   /* fsubs f12, f7, f6 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[11]);   /* stfs f11,16(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)24, (f32)cpu->fpr[13]);   /* stfs f13,24(r1) */
    ppc_fadds(cpu, 13u, 31u, 8u);   /* fadds f13, f31, f8 */
    ppc_fmuls(cpu, 11u, 12u, 4u);   /* fmuls f11, f12, f4 */
    ppc_fsubs(cpu, 3u, 3u, 0u);   /* fsubs f3, f3, f0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)20, (f32)cpu->fpr[12]);   /* stfs f12,20(r1) */
    ppc_fsubs(cpu, 9u, 9u, 13u);   /* fsubs f9, f9, f13 */
    ppc_fadds(cpu, 12u, 11u, 6u);   /* fadds f12, f11, f6 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)8, (f32)cpu->fpr[11]);   /* stfs f11,8(r1) */
    cpu->fpr[2] = cpu->fpr[3];   /* fmr f2, f3 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[9]);   /* stfs f9,48(r1) */
    ppc_fsubs(cpu, 4u, 10u, 0u);   /* fsubs f4, f10, f0 */
    ppc_fsubs(cpu, 7u, 7u, 12u);   /* fsubs f7, f7, f12 */
    ppc_fsubs(cpu, 10u, 8u, 13u);   /* fsubs f10, f8, f13 */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)20, (f32)cpu->fpr[2]);   /* stfs f2,20(r3) */
    ppc_fsubs(cpu, 11u, 6u, 12u);   /* fsubs f11, f6, f12 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[7]);   /* stfs f7,44(r1) */
    cpu->fpr[2] = cpu->fpr[4];   /* fmr f2, f4 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)20);   /* lfs f7,20(r3) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x80070BFCu);   /* psq_l f1, 0(r5), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)12, false, 0u, false, 0x80070C00u);   /* psq_st f1, 12(r3), 0, 0 */
    ppc_frsp(cpu, 6u, 2u);   /* frsp f6, f2 */
    ppc_fmuls(cpu, 7u, 7u, 5u);   /* fmuls f7, f7, f5 */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lfs f9,12(r3) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lfs f8,16(r3) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 6u, 6u, 5u);   /* fmuls f6, f6, f5 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[11]);   /* stfs f11,32(r1) */
    ppc_fmuls(cpu, 9u, 9u, 5u);   /* fmuls f9, f9, f5 */
    ppc_fmuls(cpu, 8u, 8u, 5u);   /* fmuls f8, f8, f5 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[10]);   /* stfs f10,36(r1) */
    ppc_fadds(cpu, 6u, 6u, 0u);   /* fadds f6, f6, f0 */
    ppc_fadds(cpu, 10u, 9u, 12u);   /* fadds f10, f9, f12 */
    ppc_fadds(cpu, 9u, 8u, 13u);   /* fadds f9, f8, f13 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x80070C34u);   /* psq_l f1, 0(r6), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x80070C38u);   /* psq_st f1, 0(r3), 0, 0 */
    ppc_fadds(cpu, 8u, 7u, 0u);   /* fadds f8, f7, f0 */
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lfs f11,0(r3) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lfs f7,4(r3) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 11u, 11u, 5u);   /* fmuls f11, f11, f5 */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)12, (f32)cpu->fpr[10]);   /* stfs f10,12(r3) */
    ppc_fmuls(cpu, 5u, 7u, 5u);   /* fmuls f5, f7, f5 */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)16, (f32)cpu->fpr[9]);   /* stfs f9,16(r3) */
    ppc_fadds(cpu, 7u, 11u, 12u);   /* fadds f7, f11, f12 */
    ppc_fadds(cpu, 5u, 5u, 13u);   /* fadds f5, f5, f13 */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)20, (f32)cpu->fpr[8]);   /* stfs f8,20(r3) */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)0, (f32)cpu->fpr[7]);   /* stfs f7,0(r3) */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)4, (f32)cpu->fpr[5]);   /* stfs f5,4(r3) */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)8, (f32)cpu->fpr[6]);   /* stfs f6,8(r3) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)12, (f32)cpu->fpr[31]);   /* stfs f31,12(r1) */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)88, false, 0u, false, 0x80070C74u);   /* psq_l f31, 88(r1), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)56, (f32)cpu->fpr[12]);   /* stfs f12,56(r1) */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)80);   /* lfd f31,80(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)60, (f32)cpu->fpr[13]);   /* stfs f13,60(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)64, (f32)cpu->fpr[0]);   /* stfs f0,64(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[3]);   /* stfs f3,52(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[4]);   /* stfs f4,40(r1) */
    cpu->gpr[1] = cpu->gpr[1] + 96u;   /* addi r1,r1,96 */
    return cpu->lr;   /* blr */
}
