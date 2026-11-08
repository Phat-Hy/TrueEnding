/* Port of PSMTXConcat (0x805F89F0, PSMTX.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x805F89F0  tls_native_fn_805F89F0  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_805F89F0(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-64; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -64(r1) */
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x805F89F4u);   /* psq_l f0, 0(r3), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->fpr[14]);   /* stfd f14,8(r1) */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x805F89FCu);   /* psq_l f6, 0(r4), 0, 0 */
    cpu->gpr[6] = 0x80880000u;   /* lis r6,-32632 */
    ppc_psq_load_inline(cpu, 7u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x805F8A04u);   /* psq_l f7, 8(r4), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->fpr[15]);   /* stfd f15,16(r1) */
    cpu->gpr[6] = cpu->gpr[6] + 4294961080u;   /* addi r6,r6,-6216 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)40, cpu->fpr[31]);   /* stfd f31,40(r1) */
    ppc_psq_load_inline(cpu, 8u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x805F8A14u);   /* psq_l f8, 16(r4), 0, 0 */
    ppc_ps_muls0(cpu, 12u, 6u, 0u);   /* ps_muls0 f12, f6, f0 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x805F8A1Cu);   /* psq_l f2, 16(r3), 0, 0 */
    ppc_ps_muls0(cpu, 13u, 7u, 0u);   /* ps_muls0 f13, f7, f0 */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x805F8A24u);   /* psq_l f31, 0(r6), 0, 0 */
    ppc_ps_muls0(cpu, 14u, 6u, 2u);   /* ps_muls0 f14, f6, f2 */
    ppc_psq_load_inline(cpu, 9u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x805F8A2Cu);   /* psq_l f9, 24(r4), 0, 0 */
    ppc_ps_muls0(cpu, 15u, 7u, 2u);   /* ps_muls0 f15, f7, f2 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x805F8A34u);   /* psq_l f1, 8(r3), 0, 0 */
    ppc_ps_madds1(cpu, 12u, 8u, 0u, 12u);   /* ps_madds1 f12, f8, f0, f12 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x805F8A3Cu);   /* psq_l f3, 24(r3), 0, 0 */
    ppc_ps_madds1(cpu, 14u, 8u, 2u, 14u);   /* ps_madds1 f14, f8, f2, f14 */
    ppc_psq_load_inline(cpu, 10u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x805F8A44u);   /* psq_l f10, 32(r4), 0, 0 */
    ppc_ps_madds1(cpu, 13u, 9u, 0u, 13u);   /* ps_madds1 f13, f9, f0, f13 */
    ppc_psq_load_inline(cpu, 11u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x805F8A4Cu);   /* psq_l f11, 40(r4), 0, 0 */
    ppc_ps_madds1(cpu, 15u, 9u, 2u, 15u);   /* ps_madds1 f15, f9, f2, f15 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x805F8A54u);   /* psq_l f4, 32(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x805F8A58u);   /* psq_l f5, 40(r3), 0, 0 */
    ppc_ps_madds0(cpu, 12u, 10u, 1u, 12u);   /* ps_madds0 f12, f10, f1, f12 */
    ppc_ps_madds0(cpu, 13u, 11u, 1u, 13u);   /* ps_madds0 f13, f11, f1, f13 */
    ppc_ps_madds0(cpu, 14u, 10u, 3u, 14u);   /* ps_madds0 f14, f10, f3, f14 */
    ppc_ps_madds0(cpu, 15u, 11u, 3u, 15u);   /* ps_madds0 f15, f11, f3, f15 */
    ppc_psq_store_inline(cpu, 12u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x805F8A6Cu);   /* psq_st f12, 0(r5), 0, 0 */
    ppc_ps_muls0(cpu, 2u, 6u, 4u);   /* ps_muls0 f2, f6, f4 */
    ppc_ps_madds1(cpu, 13u, 31u, 1u, 13u);   /* ps_madds1 f13, f31, f1, f13 */
    ppc_ps_muls0(cpu, 0u, 7u, 4u);   /* ps_muls0 f0, f7, f4 */
    ppc_psq_store_inline(cpu, 14u, cpu->gpr[5] + (u32)(s32)16, false, 0u, false, 0x805F8A7Cu);   /* psq_st f14, 16(r5), 0, 0 */
    ppc_ps_madds1(cpu, 15u, 31u, 3u, 15u);   /* ps_madds1 f15, f31, f3, f15 */
    ppc_psq_store_inline(cpu, 13u, cpu->gpr[5] + (u32)(s32)8, false, 0u, false, 0x805F8A84u);   /* psq_st f13, 8(r5), 0, 0 */
    ppc_ps_madds1(cpu, 2u, 8u, 4u, 2u);   /* ps_madds1 f2, f8, f4, f2 */
    ppc_ps_madds1(cpu, 0u, 9u, 4u, 0u);   /* ps_madds1 f0, f9, f4, f0 */
    ppc_ps_madds0(cpu, 2u, 10u, 5u, 2u);   /* ps_madds0 f2, f10, f5, f2 */
    cpu->fpr[14] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lfd f14,8(r1) */
    ppc_psq_store_inline(cpu, 15u, cpu->gpr[5] + (u32)(s32)24, false, 0u, false, 0x805F8A98u);   /* psq_st f15, 24(r5), 0, 0 */
    ppc_ps_madds0(cpu, 0u, 11u, 5u, 0u);   /* ps_madds0 f0, f11, f5, f0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[5] + (u32)(s32)32, false, 0u, false, 0x805F8AA0u);   /* psq_st f2, 32(r5), 0, 0 */
    ppc_ps_madds1(cpu, 0u, 31u, 5u, 0u);   /* ps_madds1 f0, f31, f5, f0 */
    cpu->fpr[15] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lfd f15,16(r1) */
    ppc_psq_store_inline(cpu, 0u, cpu->gpr[5] + (u32)(s32)40, false, 0u, false, 0x805F8AACu);   /* psq_st f0, 40(r5), 0, 0 */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lfd f31,40(r1) */
    cpu->gpr[1] = cpu->gpr[1] + 64u;   /* addi r1,r1,64 */
    return cpu->lr;   /* blr */
}
