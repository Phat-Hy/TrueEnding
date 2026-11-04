/* Port of fn_80475F20 (0x80475F20, game_event_cutscene_mgr.c) - 8 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 8 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x80475F20  tls_native_fn_80475F20  pc  none  0x8046D1EC  0x80475F4C
// PORT-ROW: 0x80475F4C  tls_native_fn_80475F4C  pc  none  0x8006A950  0x80475F54
// PORT-ROW: 0x80475F54  tls_native_fn_80475F54  pc  none  0x8006B404  0x80475F5C
// PORT-ROW: 0x80475F5C  tls_native_fn_80475F5C  pc  none  0x800DC6B4  0x80475F64
// PORT-ROW: 0x80476008  tls_native_fn_80476008  pc  none  0x8046C3FC  0x80476054
// PORT-ROW: 0x80476090  tls_native_fn_80476090  pc  none  0x80686EA4  0x80476094
// PORT-ROW: 0x804760F4  tls_native_fn_804760F4  pc  none  0x8046F5CC  0x80476100
// PORT-ROW: 0x8047610C  tls_native_fn_8047610C  pc  none  ret:292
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

u32 tls_native_fn_80475F20(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-288; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -288(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)292, cpu->gpr[0]);   /* stw r0,292(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)284, cpu->gpr[31]);   /* stw r31,284(r1) */
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
    cpu->gpr[3] = cpu->gpr[1] + 16u;   /* addi r3,r1,16 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)280, cpu->gpr[30]);   /* stw r30,280(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)276, cpu->gpr[29]);   /* stw r29,276(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)272, cpu->gpr[28]);   /* stw r28,272(r1) */
    cpu->gpr[28] = cpu->gpr[5];   /* or r28, r5, r5 */
    cpu->lr = 0x80475F4Cu;
    return 0x8046D1ECu;
}

u32 tls_native_fn_80475F4C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 16u;   /* addi r3,r1,16 */
    cpu->lr = 0x80475F54u;
    return 0x8006A950u;
}

u32 tls_native_fn_80475F54(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 16u;   /* addi r3,r1,16 */
    cpu->lr = 0x80475F5Cu;
    return 0x8006B404u;
}

u32 tls_native_fn_80475F5C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 16u;   /* addi r3,r1,16 */
    cpu->lr = 0x80475F64u;
    return 0x800DC6B4u;
}

u32 tls_native_fn_80476008(CPUState* cpu) {
    cpu->gpr[3] = 0x80790000u;   /* lis r3,-32647 */
    cpu->gpr[0] = 0u;   /* li r0,0 */
    cpu->gpr[3] = cpu->gpr[3] + 4294966744u;   /* addi r3,r3,-552 */
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r30) */
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)92, cpu->gpr[0]);   /* stw r0,92(r30) */
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)96, cpu->gpr[0]);   /* stw r0,96(r30) */
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)100, cpu->gpr[0]);   /* stw r0,100(r30) */
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)104, cpu->gpr[0]);   /* stw r0,104(r30) */
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)108, cpu->gpr[0]);   /* stw r0,108(r30) */
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)112, cpu->gpr[0]);   /* stw r0,112(r30) */
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)116, cpu->gpr[0]);   /* stw r0,116(r30) */
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)120, cpu->gpr[0]);   /* stw r0,120(r30) */
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)124, cpu->gpr[0]);   /* stw r0,124(r30) */
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)128, cpu->gpr[0]);   /* stw r0,128(r30) */
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)132, cpu->gpr[0]);   /* stw r0,132(r30) */
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)136, cpu->gpr[0]);   /* stw r0,136(r30) */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
    cpu->lr = 0x80476054u;
    return 0x8046C3FCu;
}

u32 tls_native_fn_80476090(CPUState* cpu) {
    cpu->lr = 0x80476094u;
    return 0x80686EA4u;
}

u32 tls_native_fn_804760F4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
    cpu->lr = 0x80476100u;
    return 0x8046F5CCu;
}

u32 tls_native_fn_8047610C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)284);   /* lwz r31,284(r1) */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)280);   /* lwz r30,280(r1) */
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)276);   /* lwz r29,276(r1) */
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)272);   /* lwz r28,272(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)292);   /* lwz r0,292(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 288u;   /* addi r1,r1,288 */
    return cpu->lr;   /* blr */
}
