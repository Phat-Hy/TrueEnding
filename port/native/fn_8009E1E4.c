/* Port of fn_8009E1E4 (0x8009E1E4, game_hud.c) - 8 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8009E1E4  tls_native_fn_8009E1E4  pc  none  0x80695EAC  0x8009E208
// PORT-ROW: 0x8009E208  tls_native_fn_8009E208  pc  none  0x80079ECC  0x8009E294
// PORT-ROW: 0x8009E294  tls_native_fn_8009E294  pc  none  0x80475DF8  0x8009E2C4
// PORT-ROW: 0x8009E2C4  tls_native_fn_8009E2C4  pc  none  0x805F9940  0x8009E2EC
// PORT-ROW: 0x8009E2EC  tls_native_fn_8009E2EC  pc  none  0x805F9940  0x8009E310
// PORT-ROW: 0x8009E310  tls_native_fn_8009E310  pc  none  0x805F9940  0x8009E334
// PORT-ROW: 0x8009E3D4  tls_native_fn_8009E3D4  pc  none  0x80695EF8  0x8009E438
// PORT-ROW: 0x8009E438  tls_native_fn_8009E438  pc  none  ret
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

u32 tls_native_fn_8009E1E4(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-160; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -160(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)164, cpu->gpr[0]);   /* stw r0,164(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 128u;   /* addi r11,r1,128 */
    ppc_fp_available_inline(cpu, 0x8009E1F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)144, cpu->fpr[31]);   /* stfd f31,144(r1) */
    ppc_fp_available_inline(cpu, 0x8009E1F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)152, false, 0u, false, 0x8009E1F8u);   /* psq_st f31, 152(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009E1FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)128, cpu->fpr[30]);   /* stfd f30,128(r1) */
    ppc_fp_available_inline(cpu, 0x8009E200);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x8009E200u);   /* psq_st f30, 136(r1), 0, 0 */
    cpu->lr = 0x8009E208u;
    return 0x80695EACu;
}

u32 tls_native_fn_8009E208(CPUState* cpu) {
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)176);   /* lwz r12,176(r1) */
    cpu->gpr[11] = 4294967295u;   /* li r11,-1 */
    cpu->gpr[0] = 0u;   /* li r0,0 */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[11]);   /* stw r11,0(r3) */
    cpu->gpr[27] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)168);   /* lwz r27,168(r1) */
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[12]);   /* stw r12,4(r3) */
    cpu->gpr[11] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)172);   /* lwz r11,172(r1) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)8, cpu->gpr[4]);   /* stw r4,8(r3) */
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)180);   /* lwz r28,180(r1) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)16, cpu->gpr[5]);   /* stw r5,16(r3) */
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)184);   /* lwz r29,184(r1) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)20, cpu->gpr[6]);   /* stw r6,20(r3) */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)188);   /* lwz r30,188(r1) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)24, cpu->gpr[7]);   /* stw r7,24(r3) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)28, cpu->gpr[8]);   /* stw r8,28(r3) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)32, cpu->gpr[9]);   /* stw r9,32(r3) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)36, cpu->gpr[10]);   /* stw r10,36(r3) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)40, cpu->gpr[0]);   /* stw r0,40(r3) */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[27] + (u32)(s32)0, false, 0u, false, 0x8009E254u);   /* psq_l f1, 0(r27), 0, 0 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lfs f2,8(r27) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)56, (f32)cpu->fpr[2]);   /* stfs f2,56(r3) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)48, false, 0u, false, 0x8009E260u);   /* psq_st f1, 48(r3), 0, 0 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)12);   /* lfs f0,12(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)60, (f32)cpu->fpr[0]);   /* stfs f0,60(r3) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)64, cpu->gpr[11]);   /* stw r11,64(r3) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r3) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)72, cpu->gpr[0]);   /* stw r0,72(r3) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)76, cpu->gpr[0]);   /* stw r0,76(r3) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)80, cpu->gpr[0]);   /* stw r0,80(r3) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)84, cpu->gpr[0]);   /* stw r0,84(r3) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)88, cpu->gpr[0]);   /* stw r0,88(r3) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)92, cpu->gpr[0]);   /* stw r0,92(r3) */
    cpu->gpr[3] = cpu->gpr[3] + 96u;   /* addi r3,r3,96 */
    cpu->lr = 0x8009E294u;
    return 0x80079ECCu;
}

u32 tls_native_fn_8009E294(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)132, cpu->gpr[28]);   /* stw r28,132(r31) */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)8);   /* lwz r3,8(r31) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r0,0(r30) */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)136, cpu->gpr[0]);   /* stw r0,136(r31) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)4);   /* lwz r0,4(r30) */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)140, cpu->gpr[0]);   /* stw r0,140(r31) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)8);   /* lwz r0,8(r30) */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)144, cpu->gpr[0]);   /* stw r0,144(r31) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)12);   /* lwz r0,12(r30) */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)148, cpu->gpr[0]);   /* stw r0,148(r31) */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)152, cpu->gpr[29]);   /* stw r29,152(r31) */
    cpu->lr = 0x8009E2C4u;
    return 0x80475DF8u;
}

u32 tls_native_fn_8009E2C4(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)12, cpu->gpr[3]);   /* stw r3,12(r31) */
    cpu->gpr[3] = cpu->gpr[1] + 32u;   /* addi r3,r1,32 */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)16);   /* lwz r30,16(r31) */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)40);   /* lfs f0,40(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)24);   /* lfs f3,24(r30) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)8);   /* lfs f4,8(r30) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[4]);   /* stfs f4,32(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[3]);   /* stfs f3,36(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[0]);   /* stfs f0,40(r1) */
    cpu->lr = 0x8009E2ECu;
    return 0x805F9940u;
}

u32 tls_native_fn_8009E2EC(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)36);   /* lfs f0,36(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[30] = cpu->fpr[1];   /* fmr f30, f1 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)20);   /* lfs f3,20(r30) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 20u;   /* addi r3,r1,20 */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)4);   /* lfs f4,4(r30) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)20, (f32)cpu->fpr[4]);   /* stfs f4,20(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)24, (f32)cpu->fpr[3]);   /* stfs f3,24(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[0]);   /* stfs f0,28(r1) */
    cpu->lr = 0x8009E310u;
    return 0x805F9940u;
}

u32 tls_native_fn_8009E310(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)32);   /* lfs f0,32(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[31] = cpu->fpr[1];   /* fmr f31, f1 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)16);   /* lfs f3,16(r30) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lfs f4,0(r30) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)8, (f32)cpu->fpr[4]);   /* stfs f4,8(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)12, (f32)cpu->fpr[3]);   /* stfs f3,12(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[0]);   /* stfs f0,16(r1) */
    cpu->lr = 0x8009E334u;
    return 0x805F9940u;
}

u32 tls_native_fn_8009E3D4(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r0,68(r1) */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)96, cpu->gpr[0]);   /* stw r0,96(r31) */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lwz r4,72(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)76);   /* lwz r0,76(r1) */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)104, cpu->gpr[0]);   /* stw r0,104(r31) */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)100, cpu->gpr[4]);   /* stw r4,100(r31) */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)80);   /* lwz r4,80(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lwz r0,84(r1) */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)112, cpu->gpr[0]);   /* stw r0,112(r31) */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)108, cpu->gpr[4]);   /* stw r4,108(r31) */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)88);   /* lwz r4,88(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)92);   /* lwz r0,92(r1) */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)120, cpu->gpr[0]);   /* stw r0,120(r31) */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)116, cpu->gpr[4]);   /* stw r4,116(r31) */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lwz r4,96(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)100);   /* lwz r0,100(r1) */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)128, cpu->gpr[0]);   /* stw r0,128(r31) */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)124, cpu->gpr[4]);   /* stw r4,124(r31) */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)152, false, 0u, false, 0x8009E420u);   /* psq_l f31, 152(r1), 0, 0 */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lfd f31,144(r1) */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x8009E428u);   /* psq_l f30, 136(r1), 0, 0 */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lfd f30,128(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 128u;   /* addi r11,r1,128 */
    cpu->lr = 0x8009E438u;
    return 0x80695EF8u;
}

u32 tls_native_fn_8009E438(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)164);   /* lwz r0,164(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 160u;   /* addi r1,r1,160 */
    return cpu->lr;   /* blr */
}
