/* Port of __restore_gpr (0x80695EC4, runtime.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80695EC4  tls_native_fn_80695EC4  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80695EC4(CPUState* cpu) {
    cpu->gpr[14] = mem_read32(cpu, cpu->gpr[11] + (u32)(s32)-72);   /* lwz r14,-72(r11) */
    cpu->gpr[15] = mem_read32(cpu, cpu->gpr[11] + (u32)(s32)-68);   /* lwz r15,-68(r11) */
    cpu->gpr[16] = mem_read32(cpu, cpu->gpr[11] + (u32)(s32)-64);   /* lwz r16,-64(r11) */
    cpu->gpr[17] = mem_read32(cpu, cpu->gpr[11] + (u32)(s32)-60);   /* lwz r17,-60(r11) */
    cpu->gpr[18] = mem_read32(cpu, cpu->gpr[11] + (u32)(s32)-56);   /* lwz r18,-56(r11) */
    cpu->gpr[19] = mem_read32(cpu, cpu->gpr[11] + (u32)(s32)-52);   /* lwz r19,-52(r11) */
    cpu->gpr[20] = mem_read32(cpu, cpu->gpr[11] + (u32)(s32)-48);   /* lwz r20,-48(r11) */
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[11] + (u32)(s32)-44);   /* lwz r21,-44(r11) */
    cpu->gpr[22] = mem_read32(cpu, cpu->gpr[11] + (u32)(s32)-40);   /* lwz r22,-40(r11) */
    cpu->gpr[23] = mem_read32(cpu, cpu->gpr[11] + (u32)(s32)-36);   /* lwz r23,-36(r11) */
    cpu->gpr[24] = mem_read32(cpu, cpu->gpr[11] + (u32)(s32)-32);   /* lwz r24,-32(r11) */
    cpu->gpr[25] = mem_read32(cpu, cpu->gpr[11] + (u32)(s32)-28);   /* lwz r25,-28(r11) */
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[11] + (u32)(s32)-24);   /* lwz r26,-24(r11) */
    cpu->gpr[27] = mem_read32(cpu, cpu->gpr[11] + (u32)(s32)-20);   /* lwz r27,-20(r11) */
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[11] + (u32)(s32)-16);   /* lwz r28,-16(r11) */
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[11] + (u32)(s32)-12);   /* lwz r29,-12(r11) */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[11] + (u32)(s32)-8);   /* lwz r30,-8(r11) */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[11] + (u32)(s32)-4);   /* lwz r31,-4(r11) */
    return cpu->lr;   /* blr */
}
