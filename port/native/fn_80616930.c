/* Port of fn_80616930 (0x80616930, recomp/native/80616930_fn_80616930.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80616930  tls_native_fn_80616930  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80616930(CPUState* cpu) {
    cpu->gpr[11] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r11,376(r2) */
    cpu->gpr[6] = tls_rotl32(cpu->gpr[4], 2) & 0xFFFFFFFCu;   /* rlwinm r6, r4, 2, 0, 29 */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r3, 2, 0, 29 */
    cpu->gpr[5] = 0xCC010000u;   /* lis r5,-13311 */
    cpu->gpr[10] = cpu->gpr[11] + cpu->gpr[0];   /* add r10, r11, r0 */
    cpu->gpr[9] = cpu->gpr[11] + cpu->gpr[6];   /* add r9, r11, r6 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[10] + (u32)(s32)1380);   /* lwz r3,1380(r10) */
    cpu->gpr[4] = 97u;   /* li r4,97 */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[9] + (u32)(s32)264);   /* lwz r8,264(r9) */
    cpu->gpr[0] = 0u;   /* li r0,0 */
    cpu->gpr[6] = cpu->gpr[3] & 0x000003FFu;   /* rlwinm r6,r3,0,22,31 */
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 22) & 0x000003FFu;   /* rlwinm r3, r3, 22, 22, 31 */
    { u32 rot = tls_rotl32(cpu->gpr[6], 0u);
      cpu->gpr[8] = (cpu->gpr[8] & 0xFFFF0000u) | (rot & 0x0000FFFFu); }   /* rlwimi r8, r6, 0, 16, 31 */
    mem_write32(cpu, cpu->gpr[9] + (u32)(s32)264, cpu->gpr[8]);   /* stw r8,264(r9) */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[9] + (u32)(s32)296);   /* lwz r7,296(r9) */
    { u32 rot = tls_rotl32(cpu->gpr[3], 0u);
      cpu->gpr[7] = (cpu->gpr[7] & 0xFFFF0000u) | (rot & 0x0000FFFFu); }   /* rlwimi r7, r3, 0, 16, 31 */
    mem_write32(cpu, cpu->gpr[9] + (u32)(s32)296, cpu->gpr[7]);   /* stw r7,296(r9) */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[10] + (u32)(s32)1412);   /* lwz r3,1412(r10) */
    cpu->gpr[6] = cpu->gpr[3] & 0x00000003u;   /* rlwinm r6,r3,0,30,31 */
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 30) & 0x00000003u;   /* rlwinm r3, r3, 30, 30, 31 */
    cpu->gpr[6] = cpu->gpr[6] + 4294967295u;   /* addi r6,r6,-1 */
    cpu->gpr[6] = cpu->gpr[6] ? (u32)__builtin_clz(cpu->gpr[6]) : 32u;   /* cntlzw r6, r6 */
    cpu->gpr[3] = cpu->gpr[3] + 4294967295u;   /* addi r3,r3,-1 */
    { u32 rot = tls_rotl32(cpu->gpr[6], 11u);
      cpu->gpr[8] = (cpu->gpr[8] & 0xFFFEFFFFu) | (rot & 0x00010000u); }   /* rlwimi r8, r6, 11, 15, 15 */
    mem_write32(cpu, cpu->gpr[9] + (u32)(s32)264, cpu->gpr[8]);   /* stw r8,264(r9) */
    cpu->gpr[3] = cpu->gpr[3] ? (u32)__builtin_clz(cpu->gpr[3]) : 32u;   /* cntlzw r3, r3 */
    { u32 rot = tls_rotl32(cpu->gpr[3], 11u);
      cpu->gpr[7] = (cpu->gpr[7] & 0xFFFEFFFFu) | (rot & 0x00010000u); }   /* rlwimi r7, r3, 11, 15, 15 */
    mem_write32(cpu, cpu->gpr[9] + (u32)(s32)296, cpu->gpr[7]);   /* stw r7,296(r9) */
    mem_write8(cpu, cpu->gpr[5] + (u32)(s32)-32768, (u8)cpu->gpr[4]);   /* stb r4,-32768(r5) */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[9] + (u32)(s32)264);   /* lwz r3,264(r9) */
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)-32768, cpu->gpr[3]);   /* stw r3,-32768(r5) */
    mem_write8(cpu, cpu->gpr[5] + (u32)(s32)-32768, (u8)cpu->gpr[4]);   /* stb r4,-32768(r5) */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[9] + (u32)(s32)296);   /* lwz r3,296(r9) */
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)-32768, cpu->gpr[3]);   /* stw r3,-32768(r5) */
    mem_write16(cpu, cpu->gpr[11] + (u32)(s32)2, (u16)cpu->gpr[0]);   /* sth r0,2(r11) */
    return cpu->lr;   /* blr */
}
