/* Port of fn_80093158 (0x80093158, game_target.c) - 11 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 18 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x80093158  tls_native_fn_80093158  pc  none  0x80473F18  0x8009317C
// PORT-ROW: 0x8009317C  tls_native_fn_8009317C  pc  none  0x8069533C  0x80093198
// PORT-ROW: 0x80093198  tls_native_fn_80093198  pc  none  0x80013DC4  0x800931A8
// PORT-ROW: 0x800931A8  tls_native_fn_800931A8  pc  none  0x80013F78  0x800931CC
// PORT-ROW: 0x800931CC  tls_native_fn_800931CC  pc  none  0x8006B174  0x800931D8
// PORT-ROW: 0x80093358  tls_native_fn_80093358  pc  none  0x8069533C  0x80093374
// PORT-ROW: 0x80093374  tls_native_fn_80093374  pc  none  0x80013DC4  0x80093384
// PORT-ROW: 0x80093384  tls_native_fn_80093384  pc  none  0x80013F78  0x800933A8
// PORT-ROW: 0x800933A8  tls_native_fn_800933A8  pc  none  0x8006B174  0x800933B4
// PORT-ROW: 0x800936D8  tls_native_fn_800936D8  pc  none  0x800697D8  0x800936E4
// PORT-ROW: 0x80093728  tls_native_fn_80093728  pc  none  ret:452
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

u32 tls_native_fn_80093158(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-448; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -448(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)452, cpu->gpr[0]);   /* stw r0,452(r1) */
    { u32 ea = cpu->gpr[1] + (u32)(s32)396; for (u32 k = 19u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 19u), cpu->gpr[k]); }   /* stmw r19, 396(r1) */
    cpu->gpr[22] = cpu->gpr[4];   /* or r22, r4, r4 */
    cpu->gpr[21] = cpu->gpr[3];   /* or r21, r3, r3 */
    cpu->gpr[25] = cpu->gpr[3] + 356u;   /* addi r25,r3,356 */
    cpu->gpr[3] = cpu->gpr[22];   /* or r3, r22, r22 */
    cpu->lr = 0x8009317Cu;
    return 0x80473F18u;
}

u32 tls_native_fn_8009317C(CPUState* cpu) {
    cpu->gpr[0] = 0u;   /* li r0,0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)92, cpu->gpr[0]);   /* stw r0,92(r1) */
    cpu->gpr[19] = cpu->gpr[3];   /* or r19, r3, r3 */
    cpu->gpr[20] = cpu->gpr[1] + 92u;   /* addi r20,r1,92 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->gpr[0]);   /* stw r0,96(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)100, cpu->gpr[0]);   /* stw r0,100(r1) */
    cpu->lr = 0x80093198u;
    return 0x8069533Cu;
}

u32 tls_native_fn_80093198(CPUState* cpu) {
    cpu->gpr[23] = cpu->gpr[3];   /* or r23, r3, r3 */
    cpu->gpr[3] = cpu->gpr[20];   /* or r3, r20, r20 */
    cpu->gpr[4] = cpu->gpr[23];   /* or r4, r23, r23 */
    cpu->lr = 0x800931A8u;
    return 0x80013DC4u;
}

u32 tls_native_fn_800931A8(CPUState* cpu) {
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lbz r0,36(r1) */
    cpu->gpr[3] = cpu->gpr[20];   /* or r3, r20, r20 */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)32, (u8)cpu->gpr[0]);   /* stb r0,32(r1) */
    cpu->gpr[6] = cpu->gpr[19];   /* or r6, r19, r19 */
    cpu->gpr[7] = cpu->gpr[19] + cpu->gpr[23];   /* add r7, r19, r23 */
    cpu->gpr[8] = cpu->gpr[1] + 32u;   /* addi r8,r1,32 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800931CCu;
    return 0x80013F78u;
}

u32 tls_native_fn_800931CC(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[20];   /* or r4, r20, r20 */
    cpu->gpr[3] = cpu->gpr[1] + 116u;   /* addi r3,r1,116 */
    cpu->lr = 0x800931D8u;
    return 0x8006B174u;
}

u32 tls_native_fn_80093358(CPUState* cpu) {
    cpu->gpr[0] = 0u;   /* li r0,0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r1) */
    cpu->gpr[19] = cpu->gpr[3];   /* or r19, r3, r3 */
    cpu->gpr[20] = cpu->gpr[1] + 68u;   /* addi r20,r1,68 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)72, cpu->gpr[0]);   /* stw r0,72(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)76, cpu->gpr[0]);   /* stw r0,76(r1) */
    cpu->lr = 0x80093374u;
    return 0x8069533Cu;
}

u32 tls_native_fn_80093374(CPUState* cpu) {
    cpu->gpr[23] = cpu->gpr[3];   /* or r23, r3, r3 */
    cpu->gpr[3] = cpu->gpr[20];   /* or r3, r20, r20 */
    cpu->gpr[4] = cpu->gpr[23];   /* or r4, r23, r23 */
    cpu->lr = 0x80093384u;
    return 0x80013DC4u;
}

u32 tls_native_fn_80093384(CPUState* cpu) {
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lbz r0,20(r1) */
    cpu->gpr[3] = cpu->gpr[20];   /* or r3, r20, r20 */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)16, (u8)cpu->gpr[0]);   /* stb r0,16(r1) */
    cpu->gpr[6] = cpu->gpr[19];   /* or r6, r19, r19 */
    cpu->gpr[7] = cpu->gpr[19] + cpu->gpr[23];   /* add r7, r19, r23 */
    cpu->gpr[8] = cpu->gpr[1] + 16u;   /* addi r8,r1,16 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800933A8u;
    return 0x80013F78u;
}

u32 tls_native_fn_800933A8(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[20];   /* or r4, r20, r20 */
    cpu->gpr[3] = cpu->gpr[1] + 104u;   /* addi r3,r1,104 */
    cpu->lr = 0x800933B4u;
    return 0x8006B174u;
}

u32 tls_native_fn_800936D8(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26632);   /* lwz r3,-26632(r13) */
    cpu->gpr[4] = cpu->gpr[1] + 128u;   /* addi r4,r1,128 */
    cpu->lr = 0x800936E4u;
    return 0x800697D8u;
}

u32 tls_native_fn_80093728(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)396; for (u32 k = 19u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 19u)); }   /* lmw r19, 396(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)452);   /* lwz r0,452(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 448u;   /* addi r1,r1,448 */
    return cpu->lr;   /* blr */
}
