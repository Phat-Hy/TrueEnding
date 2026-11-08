/* Port of __restore_fpr (0x80695E2C, runtime.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80695E2C  tls_native_fn_80695E2C  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80695E2C(CPUState* cpu) {
    cpu->fpr[14] = tls_ldf64(cpu, cpu->gpr[11] + (u32)(s32)-144);   /* lfd f14,-144(r11) */
    cpu->fpr[15] = tls_ldf64(cpu, cpu->gpr[11] + (u32)(s32)-136);   /* lfd f15,-136(r11) */
    cpu->fpr[16] = tls_ldf64(cpu, cpu->gpr[11] + (u32)(s32)-128);   /* lfd f16,-128(r11) */
    cpu->fpr[17] = tls_ldf64(cpu, cpu->gpr[11] + (u32)(s32)-120);   /* lfd f17,-120(r11) */
    cpu->fpr[18] = tls_ldf64(cpu, cpu->gpr[11] + (u32)(s32)-112);   /* lfd f18,-112(r11) */
    cpu->fpr[19] = tls_ldf64(cpu, cpu->gpr[11] + (u32)(s32)-104);   /* lfd f19,-104(r11) */
    cpu->fpr[20] = tls_ldf64(cpu, cpu->gpr[11] + (u32)(s32)-96);   /* lfd f20,-96(r11) */
    cpu->fpr[21] = tls_ldf64(cpu, cpu->gpr[11] + (u32)(s32)-88);   /* lfd f21,-88(r11) */
    cpu->fpr[22] = tls_ldf64(cpu, cpu->gpr[11] + (u32)(s32)-80);   /* lfd f22,-80(r11) */
    cpu->fpr[23] = tls_ldf64(cpu, cpu->gpr[11] + (u32)(s32)-72);   /* lfd f23,-72(r11) */
    cpu->fpr[24] = tls_ldf64(cpu, cpu->gpr[11] + (u32)(s32)-64);   /* lfd f24,-64(r11) */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[11] + (u32)(s32)-56);   /* lfd f25,-56(r11) */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[11] + (u32)(s32)-48);   /* lfd f26,-48(r11) */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[11] + (u32)(s32)-40);   /* lfd f27,-40(r11) */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[11] + (u32)(s32)-32);   /* lfd f28,-32(r11) */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[11] + (u32)(s32)-24);   /* lfd f29,-24(r11) */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[11] + (u32)(s32)-16);   /* lfd f30,-16(r11) */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[11] + (u32)(s32)-8);   /* lfd f31,-8(r11) */
    return cpu->lr;   /* blr */
}
