/* Port of fn_80616E80 (0x80616E80, recomp/native/80616E80_fn_80616E80.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80616E80  tls_native_fn_80616E80  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80616E80(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
    cpu->gpr[12] = 0u;   /* li r12,0 */
    { u32 rot = tls_rotl32(cpu->gpr[4], 0u);
      cpu->gpr[12] = (cpu->gpr[12] & 0xFFFFFFFCu) | (rot & 0x00000003u); }   /* rlwimi r12, r4, 0, 30, 31 */
    cpu->gpr[4] = cpu->gpr[3] + 16u;   /* addi r4,r3,16 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
    { u32 rot = tls_rotl32(cpu->gpr[5], 2u);
      cpu->gpr[12] = (cpu->gpr[12] & 0xFFFFFFF3u) | (rot & 0x0000000Cu); }   /* rlwimi r12, r5, 2, 28, 29 */
    cpu->gpr[11] = 0xCC010000u;   /* lis r11,-13311 */
    cpu->gpr[0] = 97u;   /* li r0,97 */
    mem_write8(cpu, cpu->gpr[11] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r11) */
    { u32 rot = tls_rotl32(cpu->gpr[6], 4u);
      cpu->gpr[12] = (cpu->gpr[12] & 0xFFFFFF8Fu) | (rot & 0x00000070u); }   /* rlwimi r12, r6, 4, 25, 27 */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
    cpu->gpr[0] = 0u;   /* li r0,0 */
    cpu->gpr[5] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)27);   /* lbz r5,27(r1) */
    { u32 rot = tls_rotl32(cpu->gpr[31], 7u);
      cpu->gpr[12] = (cpu->gpr[12] & 0xFFFFFE7Fu) | (rot & 0x00000180u); }   /* rlwimi r12, r31, 7, 23, 24 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r3,376(r2) */
    { u32 rot = tls_rotl32(cpu->gpr[7], 9u);
      cpu->gpr[12] = (cpu->gpr[12] & 0xFFFFE1FFu) | (rot & 0x00001E00u); }   /* rlwimi r12, r7, 9, 19, 22 */
    { u32 rot = tls_rotl32(cpu->gpr[8], 13u);
      cpu->gpr[12] = (cpu->gpr[12] & 0xFFFF1FFFu) | (rot & 0x0000E000u); }   /* rlwimi r12, r8, 13, 16, 18 */
    { u32 rot = tls_rotl32(cpu->gpr[9], 16u);
      cpu->gpr[12] = (cpu->gpr[12] & 0xFFF8FFFFu) | (rot & 0x00070000u); }   /* rlwimi r12, r9, 16, 13, 15 */
    { u32 rot = tls_rotl32(cpu->gpr[5], 19u);
      cpu->gpr[12] = (cpu->gpr[12] & 0xFFF7FFFFu) | (rot & 0x00080000u); }   /* rlwimi r12, r5, 19, 12, 12 */
    { u32 rot = tls_rotl32(cpu->gpr[10], 20u);
      cpu->gpr[12] = (cpu->gpr[12] & 0xFFEFFFFFu) | (rot & 0x00100000u); }   /* rlwimi r12, r10, 20, 11, 11 */
    { u32 rot = tls_rotl32(cpu->gpr[4], 24u);
      cpu->gpr[12] = (cpu->gpr[12] & 0x00FFFFFFu) | (rot & 0xFF000000u); }   /* rlwimi r12, r4, 24, 0, 7 */
    mem_write32(cpu, cpu->gpr[11] + (u32)(s32)-32768, cpu->gpr[12]);   /* stw r12,-32768(r11) */
    mem_write16(cpu, cpu->gpr[3] + (u32)(s32)2, (u16)cpu->gpr[0]);   /* sth r0,2(r3) */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
    return cpu->lr;   /* blr */
}
