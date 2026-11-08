/* Port of GXSetTevSwapModeTable (0x80617730, recomp/native/80617730_GXSetTevSwapModeTable.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80617730  tls_native_fn_80617730  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80617730(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
    cpu->gpr[11] = tls_rotl32(cpu->gpr[3], 3) & 0xFFFFFFF8u;   /* rlwinm r11, r3, 3, 0, 28 */
    cpu->gpr[12] = tls_rotl32(cpu->gpr[3], 1) & 0xFFFFFFFEu;   /* rlwinm r12, r3, 1, 0, 30 */
    cpu->gpr[8] = 0xCC010000u;   /* lis r8,-13311 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
    cpu->gpr[9] = 97u;   /* li r9,97 */
    cpu->gpr[3] = cpu->gpr[12] + 1u;   /* addi r3,r12,1 */
    cpu->gpr[0] = 0u;   /* li r0,0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[30]);   /* stw r30,8(r1) */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r30,376(r2) */
    cpu->gpr[31] = cpu->gpr[30] + 512u;   /* addi r31,r30,512 */
    cpu->gpr[10] = mem_read32(cpu, cpu->gpr[31] + cpu->gpr[11]);   /* lwzx r10, r31, r11 */
    { u32 rot = tls_rotl32(cpu->gpr[4], 0u);
      cpu->gpr[10] = (cpu->gpr[10] & 0xFFFFFFFCu) | (rot & 0x00000003u); }   /* rlwimi r10, r4, 0, 30, 31 */
    { u32 rot = tls_rotl32(cpu->gpr[5], 2u);
      cpu->gpr[10] = (cpu->gpr[10] & 0xFFFFFFF3u) | (rot & 0x0000000Cu); }   /* rlwimi r10, r5, 2, 28, 29 */
    mem_write32(cpu, cpu->gpr[31] + cpu->gpr[11], cpu->gpr[10]);   /* stwx r10, r31, r11 */
    cpu->gpr[4] = tls_rotl32(cpu->gpr[3], 2) & 0xFFFFFFFCu;   /* rlwinm r4, r3, 2, 0, 29 */
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)-32768, (u8)cpu->gpr[9]);   /* stb r9,-32768(r8) */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + cpu->gpr[11]);   /* lwzx r3, r31, r11 */
    mem_write32(cpu, cpu->gpr[8] + (u32)(s32)-32768, cpu->gpr[3]);   /* stw r3,-32768(r8) */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + cpu->gpr[4]);   /* lwzx r3, r31, r4 */
    { u32 rot = tls_rotl32(cpu->gpr[6], 0u);
      cpu->gpr[3] = (cpu->gpr[3] & 0xFFFFFFFCu) | (rot & 0x00000003u); }   /* rlwimi r3, r6, 0, 30, 31 */
    { u32 rot = tls_rotl32(cpu->gpr[7], 2u);
      cpu->gpr[3] = (cpu->gpr[3] & 0xFFFFFFF3u) | (rot & 0x0000000Cu); }   /* rlwimi r3, r7, 2, 28, 29 */
    mem_write32(cpu, cpu->gpr[31] + cpu->gpr[4], cpu->gpr[3]);   /* stwx r3, r31, r4 */
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)-32768, (u8)cpu->gpr[9]);   /* stb r9,-32768(r8) */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + cpu->gpr[4]);   /* lwzx r3, r31, r4 */
    mem_write32(cpu, cpu->gpr[8] + (u32)(s32)-32768, cpu->gpr[3]);   /* stw r3,-32768(r8) */
    mem_write16(cpu, cpu->gpr[30] + (u32)(s32)2, (u16)cpu->gpr[0]);   /* sth r0,2(r30) */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r30,8(r1) */
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
    return cpu->lr;   /* blr */
}
