/* Port of fn_800EC7F0 (0x800EC7F0, game_cam_controller.c) - 4 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 3 pieces are REFUSED rather than approximated. A piece that contains a branch is emitted as a
 * REGION (5c.46 AP-DH): the whole instruction set every path reaches, rendered as C control flow,
 * with each exit the body's own hand-over - so one row covers a piece that can end at any one of
 * several calls, or at a call on one path and its own return on another.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x800EC858  tls_native_fn_800EC858  pc  none  0x80013F78  0x800EC880
// PORT-ROW: 0x800EC8C0  tls_native_fn_800EC8C0  pc  none  0x80013F78  0x800EC8E8
// PORT-ROW: 0x800ECE1C  tls_native_fn_800ECE1C  pc  none  ret:68
// PORT-ROW: 0x800ED3F8  tls_native_fn_800ED3F8  pc  none  ret:68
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

u32 tls_native_fn_800EC858(CPUState* cpu) {
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lbz r0,24(r1) */
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)28, (u8)cpu->gpr[0]);   /* stb r0,28(r1) */
    cpu->gpr[8] = cpu->gpr[1] + 28u;   /* addi r8,r1,28 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r6,8(r29) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)4);   /* lwz r0,4(r29) */
    cpu->gpr[7] = cpu->gpr[6] + cpu->gpr[0];   /* add r7, r6, r0 */
    cpu->lr = 0x800EC880u;
    return 0x80013F78u;
}

u32 tls_native_fn_800EC8C0(CPUState* cpu) {
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)32);   /* lbz r0,32(r1) */
    cpu->gpr[3] = cpu->gpr[28] + 12u;   /* addi r3,r28,12 */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)36, (u8)cpu->gpr[0]);   /* stb r0,36(r1) */
    cpu->gpr[8] = cpu->gpr[1] + 36u;   /* addi r8,r1,36 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)20);   /* lwz r6,20(r29) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)16);   /* lwz r0,16(r29) */
    cpu->gpr[7] = cpu->gpr[6] + cpu->gpr[0];   /* add r7, r6, r0 */
    cpu->lr = 0x800EC8E8u;
    return 0x80013F78u;
}

u32 tls_native_fn_800ECE1C(CPUState* cpu) {
label_800ECE1C:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800ECE20:;
    goto label_800ED404;   /* b 0x800ED404 */
label_800ED404:;
    mem_write8(cpu, cpu->gpr[28] + (u32)(s32)44, (u8)cpu->gpr[0]);   /* stb r0,44(r28) */
label_800ED408:;
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
label_800ED40C:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)60);   /* lwz r31,60(r1) */
label_800ED410:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)56);   /* lwz r30,56(r1) */
label_800ED414:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r29,52(r1) */
label_800ED418:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lwz r28,48(r1) */
label_800ED41C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r0,68(r1) */
label_800ED420:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800ED424:;
    cpu->gpr[1] = cpu->gpr[1] + 64u;   /* addi r1,r1,64 */
label_800ED428:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_800ED3F8(CPUState* cpu) {
label_800ED3F8:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800ED3FC:;
    goto label_800ED404;   /* b 0x800ED404 */
label_800ED404:;
    mem_write8(cpu, cpu->gpr[28] + (u32)(s32)44, (u8)cpu->gpr[0]);   /* stb r0,44(r28) */
label_800ED408:;
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
label_800ED40C:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)60);   /* lwz r31,60(r1) */
label_800ED410:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)56);   /* lwz r30,56(r1) */
label_800ED414:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r29,52(r1) */
label_800ED418:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lwz r28,48(r1) */
label_800ED41C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r0,68(r1) */
label_800ED420:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800ED424:;
    cpu->gpr[1] = cpu->gpr[1] + 64u;   /* addi r1,r1,64 */
label_800ED428:;
    return cpu->lr;   /* blr */
}
