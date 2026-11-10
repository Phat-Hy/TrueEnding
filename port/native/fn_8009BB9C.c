/* Port of atn_Model_loadTexMatrices (0x8009BB9C, game_reticle.c) - 7 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 6 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x8009BB9C  tls_native_fn_8009BB9C  pc  none  0x80695E98  0x8009BBF0
// PORT-ROW: 0x8009BD28  tls_native_fn_8009BD28  pc  none  0x8068AD58  0x8009BD34
// PORT-ROW: 0x8009BD34  tls_native_fn_8009BD34  pc  none  0x800D5C84  0x8009BD54
// PORT-ROW: 0x8009BE70  tls_native_fn_8009BE70  pc  none  0x800C0900  0x8009BE8C
// PORT-ROW: 0x8009BE8C  tls_native_fn_8009BE8C  pc  none  0x805F89F0  0x8009BEBC
// PORT-ROW: 0x8009BEBC  tls_native_fn_8009BEBC  pc  none  0x80618420  0x8009BECC
// PORT-ROW: 0x8009BF2C  tls_native_fn_8009BF2C  pc  none  ret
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

u32 tls_native_fn_8009BB9C(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-368; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -368(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)372, cpu->gpr[0]);   /* stw r0,372(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 240u;   /* addi r11,r1,240 */
    ppc_fp_available_inline(cpu, 0x8009BBAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)352, cpu->fpr[31]);   /* stfd f31,352(r1) */
    ppc_fp_available_inline(cpu, 0x8009BBB0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)360, false, 0u, false, 0x8009BBB0u);   /* psq_st f31, 360(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009BBB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)336, cpu->fpr[30]);   /* stfd f30,336(r1) */
    ppc_fp_available_inline(cpu, 0x8009BBB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)344, false, 0u, false, 0x8009BBB8u);   /* psq_st f30, 344(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009BBBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)320, cpu->fpr[29]);   /* stfd f29,320(r1) */
    ppc_fp_available_inline(cpu, 0x8009BBC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)328, false, 0u, false, 0x8009BBC0u);   /* psq_st f29, 328(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009BBC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)304, cpu->fpr[28]);   /* stfd f28,304(r1) */
    ppc_fp_available_inline(cpu, 0x8009BBC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)312, false, 0u, false, 0x8009BBC8u);   /* psq_st f28, 312(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009BBCC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)288, cpu->fpr[27]);   /* stfd f27,288(r1) */
    ppc_fp_available_inline(cpu, 0x8009BBD0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)296, false, 0u, false, 0x8009BBD0u);   /* psq_st f27, 296(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009BBD4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)272, cpu->fpr[26]);   /* stfd f26,272(r1) */
    ppc_fp_available_inline(cpu, 0x8009BBD8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)280, false, 0u, false, 0x8009BBD8u);   /* psq_st f26, 280(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009BBDC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)256, cpu->fpr[25]);   /* stfd f25,256(r1) */
    ppc_fp_available_inline(cpu, 0x8009BBE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)264, false, 0u, false, 0x8009BBE0u);   /* psq_st f25, 264(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009BBE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)240, cpu->fpr[24]);   /* stfd f24,240(r1) */
    ppc_fp_available_inline(cpu, 0x8009BBE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)248, false, 0u, false, 0x8009BBE8u);   /* psq_st f24, 248(r1), 0, 0 */
    cpu->lr = 0x8009BBF0u;
    return 0x80695E98u;
}

u32 tls_native_fn_8009BD28(CPUState* cpu) {
    ppc_frsp(cpu, 24u, 1u);   /* frsp f24, f1 */
    cpu->fpr[1] = cpu->fpr[25];   /* fmr f1, f25 */
    cpu->lr = 0x8009BD34u;
    return 0x8068AD58u;
}

u32 tls_native_fn_8009BD34(CPUState* cpu) {
    ppc_frsp(cpu, 3u, 1u);   /* frsp f3, f1 */
    cpu->gpr[3] = cpu->gpr[1] + 152u;   /* addi r3,r1,152 */
    cpu->fpr[1] = cpu->fpr[29];   /* fmr f1, f29 */
    cpu->fpr[2] = cpu->fpr[28];   /* fmr f2, f28 */
    cpu->fpr[4] = cpu->fpr[24];   /* fmr f4, f24 */
    cpu->fpr[5] = cpu->fpr[27];   /* fmr f5, f27 */
    cpu->fpr[6] = cpu->fpr[26];   /* fmr f6, f26 */
    cpu->lr = 0x8009BD54u;
    return 0x800D5C84u;
}

u32 tls_native_fn_8009BE70(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
    cpu->gpr[3] = cpu->gpr[1] + 56u;   /* addi r3,r1,56 */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)16);   /* lwz r5,16(r29) */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)20);   /* lwz r6,20(r29) */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r7,24(r29) */
    cpu->lr = 0x8009BE8Cu;
    return 0x800C0900u;
}

u32 tls_native_fn_8009BE8C(CPUState* cpu) {
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)160);   /* lfs f8,160(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 152u;   /* addi r3,r1,152 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)164);   /* lfs f7,164(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 56u;   /* addi r4,r1,56 */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)176);   /* lfs f9,176(r1) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[1] + 8u;   /* addi r5,r1,8 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)180);   /* lfs f0,180(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)160, (f32)cpu->fpr[7]);   /* stfs f7,160(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)164, (f32)cpu->fpr[8]);   /* stfs f8,164(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)176, (f32)cpu->fpr[0]);   /* stfs f0,176(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)180, (f32)cpu->fpr[9]);   /* stfs f9,180(r1) */
    cpu->lr = 0x8009BEBCu;
    return 0x805F89F0u;
}

u32 tls_native_fn_8009BEBC(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x8009BECCu;
    return 0x80618420u;
}

u32 tls_native_fn_8009BF2C(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)372);   /* lwz r0,372(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 368u;   /* addi r1,r1,368 */
    return cpu->lr;   /* blr */
}
