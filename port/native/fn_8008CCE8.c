/* Port of atn_Matrix_copy_2 (0x8008CCE8, recomp/native/8008CCE8_atn_Matrix_copy_2.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8008CCE8  tls_native_fn_8008CCE8  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_8008CCE8(CPUState* cpu) {
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x8008CCE8u);   /* psq_l f1, 0(r4), 0, 0 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x8008CCECu);   /* psq_l f2, 8(r4), 0, 0 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x8008CCF0u);   /* psq_l f3, 16(r4), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x8008CCF4u);   /* psq_l f4, 24(r4), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x8008CCF8u);   /* psq_l f5, 32(r4), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x8008CCFCu);   /* psq_l f6, 40(r4), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8008CD00u);   /* psq_st f1, 0(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x8008CD04u);   /* psq_st f2, 8(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x8008CD08u);   /* psq_st f3, 16(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x8008CD0Cu);   /* psq_st f4, 24(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x8008CD10u);   /* psq_st f5, 32(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x8008CD14u);   /* psq_st f6, 40(r3), 0, 0 */
    return cpu->lr;   /* blr */
}
