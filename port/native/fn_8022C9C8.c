/* Port of fn_8022C9C8 (0x8022C9C8, game_res_model.c) - 13 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 13 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x8022C9C8  tls_native_fn_8022C9C8  pc  none  0x80695EA4  0x8022C9EC
// PORT-ROW: 0x8022CB40  tls_native_fn_8022CB40  pc  none  0x805F89F0  0x8022CB50
// PORT-ROW: 0x8022CBA0  tls_native_fn_8022CBA0  pc  none  0x805F89F0  0x8022CBB0
// PORT-ROW: 0x8022CC00  tls_native_fn_8022CC00  pc  none  0x805F89F0  0x8022CC10
// PORT-ROW: 0x8022CC10  tls_native_fn_8022CC10  pc  none  0x805F90D0  0x8022CC58
// PORT-ROW: 0x8022CC58  tls_native_fn_8022CC58  pc  none  0x805F89F0  0x8022CC68
// PORT-ROW: 0x8022CC68  tls_native_fn_8022CC68  pc  none  0x805F89F0  0x8022CCAC
// PORT-ROW: 0x8022CD14  tls_native_fn_8022CD14  pc  none  0x805F89F0  0x8022CD24
// PORT-ROW: 0x8022CE04  tls_native_fn_8022CE04  pc  none  0x805F9940  0x8022CE28
// PORT-ROW: 0x8022CE28  tls_native_fn_8022CE28  pc  none  0x805F9940  0x8022CE4C
// PORT-ROW: 0x8022CEB8  tls_native_fn_8022CEB8  pc  none  0x805F89F0  0x8022CEC8
// PORT-ROW: 0x8022CEC8  tls_native_fn_8022CEC8  pc  none  0x805F89F0  0x8022CF10
// PORT-ROW: 0x8022CFA8  tls_native_fn_8022CFA8  pc  none  0x805F89F0  0x8022CFB8
#include <string.h>
#include <math.h>
#include "cpu/cpu.h"

static f32 tls_f32_of(u32 bits) { f32 v; memcpy(&v, &bits, sizeof(v)); return v; }
static u32 tls_f32_bits(f32 v) { u32 b; memcpy(&b, &v, sizeof(b)); return b; }
static f32 tls_ldf32(CPUState* cpu, u32 ea) { return tls_f32_of(mem_read32(cpu, ea)); }
static void tls_stf32(CPUState* cpu, u32 ea, f32 v) { mem_write32(cpu, ea, tls_f32_bits(v)); }
static f64 tls_ldf64(CPUState* cpu, u32 ea) { u64 b = mem_read64(cpu, ea); f64 v; memcpy(&v, &b, sizeof(v)); return v; }
static void tls_stf64(CPUState* cpu, u32 ea, f64 v) { u64 b; memcpy(&b, &v, sizeof(b)); mem_write64(cpu, ea, b); }
static u64 tls_f64_bits(f64 v) { u64 b; memcpy(&b, &v, sizeof(b)); return b; }
static f64 tls_f64_from_bits(u64 b) { f64 v; memcpy(&v, &b, sizeof(v)); return v; }
static u32 tls_rotl32(u32 x, u32 n) { n &= 31u; return n ? ((x << n) | (x >> (32u - n))) : x; }

u32 tls_native_fn_8022C9C8(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-1328; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -1328(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)1332, cpu->gpr[0]);   /* stw r0,1332(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 1296u;   /* addi r11,r1,1296 */
    ppc_fp_available_inline(cpu, 0x8022C9D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1312, cpu->fpr[31]);   /* stfd f31,1312(r1) */
    ppc_fp_available_inline(cpu, 0x8022C9DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)1320, false, 0u, false, 0x8022C9DCu);   /* psq_st f31, 1320(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8022C9E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1296, cpu->fpr[30]);   /* stfd f30,1296(r1) */
    ppc_fp_available_inline(cpu, 0x8022C9E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)1304, false, 0u, false, 0x8022C9E4u);   /* psq_st f30, 1304(r1), 0, 0 */
    cpu->lr = 0x8022C9ECu;
    return 0x80695EA4u;
}

u32 tls_native_fn_8022CB40(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[4] = cpu->gpr[1] + 536u;   /* addi r4,r1,536 */
    cpu->gpr[5] = cpu->gpr[1] + 584u;   /* addi r5,r1,584 */
    cpu->lr = 0x8022CB50u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8022CBA0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[4] = cpu->gpr[1] + 440u;   /* addi r4,r1,440 */
    cpu->gpr[5] = cpu->gpr[1] + 488u;   /* addi r5,r1,488 */
    cpu->lr = 0x8022CBB0u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8022CC00(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[4] = cpu->gpr[1] + 344u;   /* addi r4,r1,344 */
    cpu->gpr[5] = cpu->gpr[1] + 392u;   /* addi r5,r1,392 */
    cpu->lr = 0x8022CC10u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8022CC10(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 392u;   /* addi r3,r1,392 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8022CC14u);   /* psq_l f1, 0(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x8022CC18u);   /* psq_l f2, 8(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x8022CC1Cu);   /* psq_l f3, 16(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x8022CC20u);   /* psq_l f4, 24(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x8022CC24u);   /* psq_l f5, 32(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x8022CC28u);   /* psq_l f6, 40(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)0, false, 0u, false, 0x8022CC2Cu);   /* psq_st f1, 0(r26), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[26] + (u32)(s32)8, false, 0u, false, 0x8022CC30u);   /* psq_st f2, 8(r26), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[26] + (u32)(s32)16, false, 0u, false, 0x8022CC34u);   /* psq_st f3, 16(r26), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[26] + (u32)(s32)24, false, 0u, false, 0x8022CC38u);   /* psq_st f4, 24(r26), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[26] + (u32)(s32)32, false, 0u, false, 0x8022CC3Cu);   /* psq_st f5, 32(r26), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[26] + (u32)(s32)40, false, 0u, false, 0x8022CC40u);   /* psq_st f6, 40(r26), 0, 0 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)0);   /* lfs f1,0(r27) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 296u;   /* addi r3,r1,296 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lfs f2,4(r27) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lfs f3,8(r27) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->lr = 0x8022CC58u;
    return 0x805F90D0u;
}

u32 tls_native_fn_8022CC58(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[26];   /* or r4, r26, r26 */
    cpu->gpr[3] = cpu->gpr[1] + 296u;   /* addi r3,r1,296 */
    cpu->gpr[5] = cpu->gpr[1] + 200u;   /* addi r5,r1,200 */
    cpu->lr = 0x8022CC68u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8022CC68(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 200u;   /* addi r3,r1,200 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8022CC6Cu);   /* psq_l f1, 0(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x8022CC70u);   /* psq_l f2, 8(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x8022CC74u);   /* psq_l f3, 16(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x8022CC78u);   /* psq_l f4, 24(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x8022CC7Cu);   /* psq_l f5, 32(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x8022CC80u);   /* psq_l f6, 40(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x8022CC84u);   /* psq_st f1, 0(r28), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[28] + (u32)(s32)8, false, 0u, false, 0x8022CC88u);   /* psq_st f2, 8(r28), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[28] + (u32)(s32)16, false, 0u, false, 0x8022CC8Cu);   /* psq_st f3, 16(r28), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[28] + (u32)(s32)24, false, 0u, false, 0x8022CC90u);   /* psq_st f4, 24(r28), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[28] + (u32)(s32)32, false, 0u, false, 0x8022CC94u);   /* psq_st f5, 32(r28), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[28] + (u32)(s32)40, false, 0u, false, 0x8022CC98u);   /* psq_st f6, 40(r28), 0, 0 */
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
    cpu->gpr[3] = cpu->gpr[1] + 1112u;   /* addi r3,r1,1112 */
    cpu->gpr[5] = cpu->gpr[1] + 872u;   /* addi r5,r1,872 */
    cpu->lr = 0x8022CCACu;
    return 0x805F89F0u;
}

u32 tls_native_fn_8022CD14(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
    cpu->gpr[3] = cpu->gpr[1] + 1064u;   /* addi r3,r1,1064 */
    cpu->gpr[5] = cpu->gpr[1] + 824u;   /* addi r5,r1,824 */
    cpu->lr = 0x8022CD24u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8022CE04(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)36);   /* lfs f0,36(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[30] = cpu->fpr[1];   /* fmr f30, f1 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)20);   /* lfs f7,20(r26) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 32u;   /* addi r3,r1,32 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)4);   /* lfs f8,4(r26) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[8]);   /* stfs f8,32(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[7]);   /* stfs f7,36(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[0]);   /* stfs f0,40(r1) */
    cpu->lr = 0x8022CE28u;
    return 0x805F9940u;
}

u32 tls_native_fn_8022CE28(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)32);   /* lfs f0,32(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[31] = cpu->fpr[1];   /* fmr f31, f1 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)16);   /* lfs f7,16(r26) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 20u;   /* addi r3,r1,20 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)0);   /* lfs f8,0(r26) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)20, (f32)cpu->fpr[8]);   /* stfs f8,20(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)24, (f32)cpu->fpr[7]);   /* stfs f7,24(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[0]);   /* stfs f0,28(r1) */
    cpu->lr = 0x8022CE4Cu;
    return 0x805F9940u;
}

u32 tls_native_fn_8022CEB8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 1016u;   /* addi r3,r1,1016 */
    cpu->gpr[4] = cpu->gpr[1] + 104u;   /* addi r4,r1,104 */
    cpu->gpr[5] = cpu->gpr[1] + 152u;   /* addi r5,r1,152 */
    cpu->lr = 0x8022CEC8u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8022CEC8(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[1] + 152u;   /* addi r4,r1,152 */
    cpu->gpr[3] = cpu->gpr[1] + 1016u;   /* addi r3,r1,1016 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x8022CED0u);   /* psq_l f1, 0(r4), 0, 0 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x8022CED4u);   /* psq_l f2, 8(r4), 0, 0 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x8022CED8u);   /* psq_l f3, 16(r4), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x8022CEDCu);   /* psq_l f4, 24(r4), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x8022CEE0u);   /* psq_l f5, 32(r4), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x8022CEE4u);   /* psq_l f6, 40(r4), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8022CEE8u);   /* psq_st f1, 0(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x8022CEECu);   /* psq_st f2, 8(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x8022CEF0u);   /* psq_st f3, 16(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x8022CEF4u);   /* psq_st f4, 24(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x8022CEF8u);   /* psq_st f5, 32(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x8022CEFCu);   /* psq_st f6, 40(r3), 0, 0 */
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
    cpu->gpr[3] = cpu->gpr[1] + 1016u;   /* addi r3,r1,1016 */
    cpu->gpr[5] = cpu->gpr[1] + 728u;   /* addi r5,r1,728 */
    cpu->lr = 0x8022CF10u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8022CFA8(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
    cpu->gpr[3] = cpu->gpr[1] + 968u;   /* addi r3,r1,968 */
    cpu->gpr[5] = cpu->gpr[1] + 632u;   /* addi r5,r1,632 */
    cpu->lr = 0x8022CFB8u;
    return 0x805F89F0u;
}
