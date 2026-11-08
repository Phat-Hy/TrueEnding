/* Port of __save_gpr (0x80695E78, runtime.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80695E78  tls_native_fn_80695E78  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80695E78(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[11] + (u32)(s32)-72, cpu->gpr[14]);   /* stw r14,-72(r11) */
    mem_write32(cpu, cpu->gpr[11] + (u32)(s32)-68, cpu->gpr[15]);   /* stw r15,-68(r11) */
    mem_write32(cpu, cpu->gpr[11] + (u32)(s32)-64, cpu->gpr[16]);   /* stw r16,-64(r11) */
    mem_write32(cpu, cpu->gpr[11] + (u32)(s32)-60, cpu->gpr[17]);   /* stw r17,-60(r11) */
    mem_write32(cpu, cpu->gpr[11] + (u32)(s32)-56, cpu->gpr[18]);   /* stw r18,-56(r11) */
    mem_write32(cpu, cpu->gpr[11] + (u32)(s32)-52, cpu->gpr[19]);   /* stw r19,-52(r11) */
    mem_write32(cpu, cpu->gpr[11] + (u32)(s32)-48, cpu->gpr[20]);   /* stw r20,-48(r11) */
    mem_write32(cpu, cpu->gpr[11] + (u32)(s32)-44, cpu->gpr[21]);   /* stw r21,-44(r11) */
    mem_write32(cpu, cpu->gpr[11] + (u32)(s32)-40, cpu->gpr[22]);   /* stw r22,-40(r11) */
    mem_write32(cpu, cpu->gpr[11] + (u32)(s32)-36, cpu->gpr[23]);   /* stw r23,-36(r11) */
    mem_write32(cpu, cpu->gpr[11] + (u32)(s32)-32, cpu->gpr[24]);   /* stw r24,-32(r11) */
    mem_write32(cpu, cpu->gpr[11] + (u32)(s32)-28, cpu->gpr[25]);   /* stw r25,-28(r11) */
    mem_write32(cpu, cpu->gpr[11] + (u32)(s32)-24, cpu->gpr[26]);   /* stw r26,-24(r11) */
    mem_write32(cpu, cpu->gpr[11] + (u32)(s32)-20, cpu->gpr[27]);   /* stw r27,-20(r11) */
    mem_write32(cpu, cpu->gpr[11] + (u32)(s32)-16, cpu->gpr[28]);   /* stw r28,-16(r11) */
    mem_write32(cpu, cpu->gpr[11] + (u32)(s32)-12, cpu->gpr[29]);   /* stw r29,-12(r11) */
    mem_write32(cpu, cpu->gpr[11] + (u32)(s32)-8, cpu->gpr[30]);   /* stw r30,-8(r11) */
    mem_write32(cpu, cpu->gpr[11] + (u32)(s32)-4, cpu->gpr[31]);   /* stw r31,-4(r11) */
    return cpu->lr;   /* blr */
}
