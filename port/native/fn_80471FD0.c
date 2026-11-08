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

u32 tls_native_fn_80471FD0(CPUState* cpu) {
    { f64 r; if (ppc_fres(cpu, cpu->fpr[2], &r)) cpu->fpr[11] = cpu->ps1[11] = r; }   /* fres f11, f2 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x80471FD4u);   /* psq_l f4, 0(r5), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[5] + (u32)(s32)8, false, 0u, false, 0x80471FD8u);   /* psq_l f5, 8(r5), 0, 0 */
    ppc_fmul(cpu, 12u, 1u, 11u);   /* fmul f12, f1, f11 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[5] + (u32)(s32)16, false, 0u, false, 0x80471FE0u);   /* psq_l f6, 16(r5), 0, 0 */
    ppc_psq_load_inline(cpu, 7u, cpu->gpr[5] + (u32)(s32)24, false, 0u, false, 0x80471FE4u);   /* psq_l f7, 24(r5), 0, 0 */
    ppc_fmul(cpu, 11u, 12u, 12u);   /* fmul f11, f12, f12 */
    { f64 ps0 = cpu->ps1[4]; f64 ps1 = cpu->fpr[12]; cpu->fpr[8] = ps0; cpu->ps1[8] = ps1; }   /* ps_merge10 f8, f4, f12 */
    { f64 ps0 = cpu->ps1[4]; f64 ps1 = cpu->fpr[2]; cpu->fpr[10] = ps0; cpu->ps1[10] = ps1; }   /* ps_merge10 f10, f4, f2 */
    { f64 ps0 = cpu->fpr[11]; f64 ps1 = cpu->fpr[11]; cpu->fpr[9] = ps0; cpu->ps1[9] = ps1; }   /* ps_merge00 f9, f11, f11 */
    ppc_ps_mul_op(cpu, 9u, 9u, 8u);   /* ps_mul f9, f9, f8 */
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)0, false, 6u, false, 0x80471FFCu);   /* psq_l f0, 0(r3), 0, 6 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)0, false, 6u, false, 0x80472000u);   /* psq_l f3, 0(r4), 0, 6 */
    ppc_ps_madds1(cpu, 11u, 4u, 9u, 8u);   /* ps_madds1 f11, f4, f9, f8 */
    ppc_ps_muls1(cpu, 12u, 6u, 9u);   /* ps_muls1 f12, f6, f9 */
    ppc_ps_madds0(cpu, 11u, 5u, 9u, 11u);   /* ps_madds0 f11, f5, f9, f11 */
    ppc_ps_madds0(cpu, 12u, 7u, 9u, 12u);   /* ps_madds0 f12, f7, f9, f12 */
    ppc_ps_mul_op(cpu, 11u, 0u, 11u);   /* ps_mul f11, f0, f11 */
    ppc_ps_mul_op(cpu, 12u, 3u, 12u);   /* ps_mul f12, f3, f12 */
    ppc_ps_add_op(cpu, 11u, 12u, 11u);   /* ps_add f11, f12, f11 */
    ppc_ps_mul_op(cpu, 11u, 11u, 10u);   /* ps_mul f11, f11, f10 */
    ppc_ps_sum0(cpu, 1u, 11u, 11u, 11u);   /* ps_sum0 f1, f11, f11, f11 */
    return cpu->lr;   /* blr */
}
