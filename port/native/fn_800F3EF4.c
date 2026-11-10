/* Port of fn_800F3EF4 (0x800F3EF4, game_frustum.c) - 16 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 34 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x800F3EF4  tls_native_fn_800F3EF4  pc  none  0x80695E98  0x800F3F38
// PORT-ROW: 0x800F427C  tls_native_fn_800F427C  pc  none  0x80103600  0x800F4288
// PORT-ROW: 0x800F4394  tls_native_fn_800F4394  pc  none  0x800C31F4  0x800F43AC
// PORT-ROW: 0x800F43AC  tls_native_fn_800F43AC  pc  none  0x800CB3A0  0x800F43B8
// PORT-ROW: 0x800F4928  tls_native_fn_800F4928  pc  none  0x80103600  0x800F4934
// PORT-ROW: 0x800F4C38  tls_native_fn_800F4C38  pc  none  0x80154488  0x800F4C44
// PORT-ROW: 0x800F4D94  tls_native_fn_800F4D94  pc  none  0x801055A8  0x800F4DA0
// PORT-ROW: 0x800F4DA0  tls_native_fn_800F4DA0  pc  none  0x80109F7C  0x800F4DA8
// PORT-ROW: 0x800F4DA8  tls_native_fn_800F4DA8  pc  none  0x80375184  0x800F4DB0
// PORT-ROW: 0x800F4EEC  tls_native_fn_800F4EEC  pc  none  0x8010AEF4  0x800F4EF4
// PORT-ROW: 0x800F4EF4  tls_native_fn_800F4EF4  pc  none  0x8010C3E4  0x800F4EFC
// PORT-ROW: 0x800F4EFC  tls_native_fn_800F4EFC  pc  none  0x80107584  0x800F4F04
// PORT-ROW: 0x800F4F04  tls_native_fn_800F4F04  pc  none  0x8010A868  0x800F4F0C
// PORT-ROW: 0x800F51AC  tls_native_fn_800F51AC  pc  none  0x805F9940  0x800F51D0
// PORT-ROW: 0x800F51D0  tls_native_fn_800F51D0  pc  none  0x805F9940  0x800F51F4
// PORT-ROW: 0x800F52E0  tls_native_fn_800F52E0  pc  none  ret:388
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

u32 tls_native_fn_800F3EF4(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-384; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -384(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)388, cpu->gpr[0]);   /* stw r0,388(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 288u;   /* addi r11,r1,288 */
    ppc_fp_available_inline(cpu, 0x800F3F04);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)368, cpu->fpr[31]);   /* stfd f31,368(r1) */
    ppc_fp_available_inline(cpu, 0x800F3F08);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)376, false, 0u, false, 0x800F3F08u);   /* psq_st f31, 376(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800F3F0C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)352, cpu->fpr[30]);   /* stfd f30,352(r1) */
    ppc_fp_available_inline(cpu, 0x800F3F10);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)360, false, 0u, false, 0x800F3F10u);   /* psq_st f30, 360(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800F3F14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)336, cpu->fpr[29]);   /* stfd f29,336(r1) */
    ppc_fp_available_inline(cpu, 0x800F3F18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)344, false, 0u, false, 0x800F3F18u);   /* psq_st f29, 344(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800F3F1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)320, cpu->fpr[28]);   /* stfd f28,320(r1) */
    ppc_fp_available_inline(cpu, 0x800F3F20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)328, false, 0u, false, 0x800F3F20u);   /* psq_st f28, 328(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800F3F24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)304, cpu->fpr[27]);   /* stfd f27,304(r1) */
    ppc_fp_available_inline(cpu, 0x800F3F28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)312, false, 0u, false, 0x800F3F28u);   /* psq_st f27, 312(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800F3F2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)288, cpu->fpr[26]);   /* stfd f26,288(r1) */
    ppc_fp_available_inline(cpu, 0x800F3F30);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)296, false, 0u, false, 0x800F3F30u);   /* psq_st f26, 296(r1), 0, 0 */
    cpu->lr = 0x800F3F38u;
    return 0x80695E98u;
}

u32 tls_native_fn_800F427C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
    cpu->lr = 0x800F4288u;
    return 0x80103600u;
}

u32 tls_native_fn_800F4394(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-28940);   /* lfs f1,-28940(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 4294967295u;   /* li r6,-1 */
    cpu->lr = 0x800F43ACu;
    return 0x800C31F4u;
}

u32 tls_native_fn_800F43AC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
    cpu->gpr[4] = 4294967295u;   /* li r4,-1 */
    cpu->lr = 0x800F43B8u;
    return 0x800CB3A0u;
}

u32 tls_native_fn_800F4928(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = cpu->gpr[25];   /* or r4, r25, r25 */
    cpu->lr = 0x800F4934u;
    return 0x80103600u;
}

u32 tls_native_fn_800F4C38(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-24096);   /* lwz r3,-24096(r13) */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r3,72(r3) */
    cpu->lr = 0x800F4C44u;
    return 0x80154488u;
}

u32 tls_native_fn_800F4D94(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800F4DA0u;
    return 0x801055A8u;
}

u32 tls_native_fn_800F4DA0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->lr = 0x800F4DA8u;
    return 0x80109F7Cu;
}

u32 tls_native_fn_800F4DA8(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25232);   /* lwz r3,-25232(r13) */
    cpu->lr = 0x800F4DB0u;
    return 0x80375184u;
}

u32 tls_native_fn_800F4EEC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->lr = 0x800F4EF4u;
    return 0x8010AEF4u;
}

u32 tls_native_fn_800F4EF4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->lr = 0x800F4EFCu;
    return 0x8010C3E4u;
}

u32 tls_native_fn_800F4EFC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->lr = 0x800F4F04u;
    return 0x80107584u;
}

u32 tls_native_fn_800F4F04(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->lr = 0x800F4F0Cu;
    return 0x8010A868u;
}

u32 tls_native_fn_800F51AC(CPUState* cpu) {
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)220);   /* lfs f8,220(r22) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    cpu->fpr[30] = cpu->fpr[1];   /* fmr f30, f1 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)204);   /* lfs f7,204(r22) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 120u;   /* addi r3,r1,120 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)188);   /* lfs f0,188(r22) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)120, (f32)cpu->fpr[0]);   /* stfs f0,120(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)124, (f32)cpu->fpr[7]);   /* stfs f7,124(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)128, (f32)cpu->fpr[8]);   /* stfs f8,128(r1) */
    cpu->lr = 0x800F51D0u;
    return 0x805F9940u;
}

u32 tls_native_fn_800F51D0(CPUState* cpu) {
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)216);   /* lfs f8,216(r22) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    cpu->fpr[31] = cpu->fpr[1];   /* fmr f31, f1 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)200);   /* lfs f7,200(r22) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 132u;   /* addi r3,r1,132 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)184);   /* lfs f0,184(r22) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)132, (f32)cpu->fpr[0]);   /* stfs f0,132(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)136, (f32)cpu->fpr[7]);   /* stfs f7,136(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)140, (f32)cpu->fpr[8]);   /* stfs f8,140(r1) */
    cpu->lr = 0x800F51F4u;
    return 0x805F9940u;
}

u32 tls_native_fn_800F52E0(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)388);   /* lwz r0,388(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 384u;   /* addi r1,r1,384 */
    return cpu->lr;   /* blr */
}
