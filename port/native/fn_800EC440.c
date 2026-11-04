/* Port of cam_initTrajectoryParams (0x800EC440, game_cam_controller.c) - 5 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 1 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x800EC440  tls_native_fn_800EC440  pc  none  0x8069533C  0x800EC484
// PORT-ROW: 0x800EC484  tls_native_fn_800EC484  pc  none  0x80013DC4  0x800EC494
// PORT-ROW: 0x800EC494  tls_native_fn_800EC494  pc  none  0x80013F78  0x800EC4B8
// PORT-ROW: 0x800EC4FC  tls_native_fn_800EC4FC  pc  none  0x80013F78  0x800EC51C
// PORT-ROW: 0x800EC51C  tls_native_fn_800EC51C  pc  none  ret:52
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

u32 tls_native_fn_800EC440(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-48; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -48(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
    { u32 ea = cpu->gpr[1] + (u32)(s32)24; for (u32 k = 26u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 26u), cpu->gpr[k]); }   /* stmw r26, 24(r1) */
    cpu->gpr[31] = 0u;   /* li r31,0 */
    cpu->gpr[27] = cpu->gpr[4];   /* or r27, r4, r4 */
    cpu->gpr[26] = cpu->gpr[3];   /* or r26, r3, r3 */
    cpu->gpr[28] = cpu->gpr[5];   /* or r28, r5, r5 */
    cpu->gpr[29] = cpu->gpr[6];   /* or r29, r6, r6 */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[31]);   /* stw r31,0(r3) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[31]);   /* stw r31,4(r3) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)8, cpu->gpr[31]);   /* stw r31,8(r3) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r3) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)16, cpu->gpr[31]);   /* stw r31,16(r3) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)20, cpu->gpr[31]);   /* stw r31,20(r3) */
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
    cpu->lr = 0x800EC484u;
    return 0x8069533Cu;
}

u32 tls_native_fn_800EC484(CPUState* cpu) {
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
    cpu->gpr[3] = cpu->gpr[26] + 12u;   /* addi r3,r26,12 */
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
    cpu->lr = 0x800EC494u;
    return 0x80013DC4u;
}

u32 tls_native_fn_800EC494(CPUState* cpu) {
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lbz r0,20(r1) */
    cpu->gpr[6] = cpu->gpr[27];   /* or r6, r27, r27 */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)16, (u8)cpu->gpr[0]);   /* stb r0,16(r1) */
    cpu->gpr[3] = cpu->gpr[26] + 12u;   /* addi r3,r26,12 */
    cpu->gpr[7] = cpu->gpr[27] + cpu->gpr[30];   /* add r7, r27, r30 */
    cpu->gpr[8] = cpu->gpr[1] + 16u;   /* addi r8,r1,16 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800EC4B8u;
    return 0x80013F78u;
}

u32 tls_native_fn_800EC4FC(CPUState* cpu) {
    cpu->gpr[0] = cpu->gpr[3];   /* or r0, r3, r3 */
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[5] = cpu->gpr[30];   /* or r5, r30, r30 */
    cpu->gpr[6] = cpu->gpr[28];   /* or r6, r28, r28 */
    cpu->gpr[7] = cpu->gpr[28] + cpu->gpr[0];   /* add r7, r28, r0 */
    cpu->gpr[8] = cpu->gpr[1] + 8u;   /* addi r8,r1,8 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800EC51Cu;
    return 0x80013F78u;
}

u32 tls_native_fn_800EC51C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    { u32 ea = cpu->gpr[1] + (u32)(s32)24; for (u32 k = 26u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 26u)); }   /* lmw r26, 24(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
    return cpu->lr;   /* blr */
}
