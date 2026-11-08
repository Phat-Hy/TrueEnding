/* Port of PSMTXIdentity (0x805F8980, recomp/native/805F8980_PSMTXIdentity.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x805F8980  tls_native_fn_805F8980  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_805F8980(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-76);   /* lfs f0,-76(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-80);   /* lfs f1,-80(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    ppc_psq_store_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x805F8988u);   /* psq_st f0, 8(r3), 0, 0 */
    { f64 ps0 = cpu->ps1[1]; f64 ps1 = cpu->fpr[0]; cpu->fpr[2] = ps0; cpu->ps1[2] = ps1; }   /* ps_merge10 f2, f1, f0 */
    { f64 ps0 = cpu->fpr[0]; f64 ps1 = cpu->ps1[1]; cpu->fpr[1] = ps0; cpu->ps1[1] = ps1; }   /* ps_merge01 f1, f0, f1 */
    ppc_psq_store_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x805F8994u);   /* psq_st f0, 24(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x805F8998u);   /* psq_st f0, 32(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x805F899Cu);   /* psq_st f1, 16(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x805F89A0u);   /* psq_st f2, 0(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x805F89A4u);   /* psq_st f2, 40(r3), 0, 0 */
    return cpu->lr;   /* blr */
}
