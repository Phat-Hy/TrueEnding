/* Port of mission_updateObjectiveTarge (0x800588FC, game_mission.c) - 5 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 2 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x800588FC  tls_native_fn_800588FC  pc  none  0x80472C90  0x80058928
// PORT-ROW: 0x80058958  tls_native_fn_80058958  pc  none  0x805F9940  0x80058978
// PORT-ROW: 0x80058978  tls_native_fn_80058978  pc  none  0x805F9940  0x8005899C
// PORT-ROW: 0x8005899C  tls_native_fn_8005899C  pc  none  0x805F9940  0x800589C0
// PORT-ROW: 0x800589C0  tls_native_fn_800589C0  pc  none  0x805F9940  0x800589D4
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

u32 tls_native_fn_800588FC(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-96; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -96(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)100, cpu->gpr[0]);   /* stw r0,100(r1) */
    ppc_fp_available_inline(cpu, 0x80058908);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)80, cpu->fpr[31]);   /* stfd f31,80(r1) */
    ppc_fp_available_inline(cpu, 0x8005890C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)88, false, 0u, false, 0x8005890Cu);   /* psq_st f31, 88(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80058910);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->fpr[30]);   /* stfd f30,64(r1) */
    ppc_fp_available_inline(cpu, 0x80058914);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x80058914u);   /* psq_st f30, 72(r1), 0, 0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)60, cpu->gpr[31]);   /* stw r31,60(r1) */
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
    cpu->gpr[3] = cpu->gpr[3] + 60u;   /* addi r3,r3,60 */
    cpu->lr = 0x80058928u;
    return 0x80472C90u;
}

u32 tls_native_fn_80058958(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)112);   /* lfs f0,112(r31) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 32u;   /* addi r3,r1,32 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)96);   /* lfs f3,96(r31) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)80);   /* lfs f4,80(r31) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[4]);   /* stfs f4,32(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[3]);   /* stfs f3,36(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[0]);   /* stfs f0,40(r1) */
    cpu->lr = 0x80058978u;
    return 0x805F9940u;
}

u32 tls_native_fn_80058978(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)108);   /* lfs f0,108(r31) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[30] = cpu->fpr[1];   /* fmr f30, f1 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)92);   /* lfs f3,92(r31) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 20u;   /* addi r3,r1,20 */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)76);   /* lfs f4,76(r31) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)20, (f32)cpu->fpr[4]);   /* stfs f4,20(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)24, (f32)cpu->fpr[3]);   /* stfs f3,24(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[0]);   /* stfs f0,28(r1) */
    cpu->lr = 0x8005899Cu;
    return 0x805F9940u;
}

u32 tls_native_fn_8005899C(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)104);   /* lfs f0,104(r31) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[31] = cpu->fpr[1];   /* fmr f31, f1 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)88);   /* lfs f3,88(r31) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)72);   /* lfs f4,72(r31) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)8, (f32)cpu->fpr[4]);   /* stfs f4,8(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)12, (f32)cpu->fpr[3]);   /* stfs f3,12(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[0]);   /* stfs f0,16(r1) */
    cpu->lr = 0x800589C0u;
    return 0x805F9940u;
}

u32 tls_native_fn_800589C0(CPUState* cpu) {
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[31]);   /* stfs f31,48(r1) */
    cpu->gpr[3] = cpu->gpr[1] + 44u;   /* addi r3,r1,44 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[1]);   /* stfs f1,44(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[30]);   /* stfs f30,52(r1) */
    cpu->lr = 0x800589D4u;
    return 0x805F9940u;
}
