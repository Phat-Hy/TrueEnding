/* Port of fn_80235968 (0x80235968, game_res_font.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 1 pieces are REFUSED rather than approximated. A piece that contains a branch is emitted as a
 * REGION (5c.46 AP-DH): the whole instruction set every path reaches, rendered as C control flow,
 * with each exit the body's own hand-over - so one row covers a piece that can end at any one of
 * several calls, or at a call on one path and its own return on another.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x80235968  tls_native_fn_80235968  pc  none  0x80006648  0x802359B8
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

u32 tls_native_fn_80235968(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-80; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -80(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[0]);   /* stw r0,84(r1) */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->fpr[31]);   /* stfd f31,64(r1) */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x80235978u);   /* psq_st f31, 72(r1), 0, 0 */
    cpu->fpr[31] = cpu->fpr[2];   /* fmr f31, f2 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->fpr[30]);   /* stfd f30,48(r1) */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)56, false, 0u, false, 0x80235984u);   /* psq_st f30, 56(r1), 0, 0 */
    cpu->fpr[30] = cpu->fpr[1];   /* fmr f30, f1 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)44, cpu->gpr[31]);   /* stw r31,44(r1) */
    cpu->gpr[31] = cpu->gpr[6];   /* or r31, r6, r6 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)40, cpu->gpr[30]);   /* stw r30,40(r1) */
    cpu->gpr[30] = cpu->gpr[5];   /* or r30, r5, r5 */
    cpu->gpr[5] = tls_rotl32(cpu->gpr[6], 2) & 0xFFFFFFFCu;   /* rlwinm r5, r6, 2, 0, 29 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[29]);   /* stw r29,36(r1) */
    cpu->gpr[29] = cpu->gpr[4];   /* or r29, r4, r4 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->gpr[28]);   /* stw r28,32(r1) */
    cpu->gpr[28] = cpu->gpr[3];   /* or r28, r3, r3 */
    cpu->lr = 0x802359B8u;
    return 0x80006648u;
}
