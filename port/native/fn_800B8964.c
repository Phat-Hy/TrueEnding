/* Port of fn_800B8964 (0x800B8964, game_material.c) - 16 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800B8964  tls_native_fn_800B8964  pc  none  0x800A96AC  0x800B89E8
// PORT-ROW: 0x800B89E8  tls_native_fn_800B89E8  pc  none  0x80615FF0  0x800B8A10
// PORT-ROW: 0x800B8A10  tls_native_fn_800B8A10  pc  none  0x80616250  0x800B8A38
// PORT-ROW: 0x800B8A38  tls_native_fn_800B8A38  pc  none  0x80615FF0  0x800B8A60
// PORT-ROW: 0x800B8A60  tls_native_fn_800B8A60  pc  none  0x80616250  0x800B8A88
// PORT-ROW: 0x800B8CDC  tls_native_fn_800B8CDC  pc  none  0x80076760  0x800B8CEC
// PORT-ROW: 0x800B8CEC  tls_native_fn_800B8CEC  pc  none  0x80071D74  0x800B8CF8
// PORT-ROW: 0x800B8CF8  tls_native_fn_800B8CF8  pc  none  0x80076760  0x800B8D08
// PORT-ROW: 0x800B8D08  tls_native_fn_800B8D08  pc  none  0x80076760  0x800B8D18
// PORT-ROW: 0x800B8D18  tls_native_fn_800B8D18  pc  none  0x80076760  0x800B8D28
// PORT-ROW: 0x800B8D28  tls_native_fn_800B8D28  pc  none  0x80618570  0x800B8D70
// PORT-ROW: 0x800B8D70  tls_native_fn_800B8D70  pc  none  0x80615190  0x800B8EA8
// PORT-ROW: 0x800B8EA8  tls_native_fn_800B8EA8  pc  none  0x80614CC0  0x800B8EBC
// PORT-ROW: 0x800B8EBC  tls_native_fn_800B8EBC  pc  none  0x80614D30  0x800B8ED0
// PORT-ROW: 0x800B8ED0  tls_native_fn_800B8ED0  pc  none  0x80615560  0x800B8EDC
// PORT-ROW: 0x800B8EDC  tls_native_fn_800B8EDC  pc  none  0x80615190  0x800B8EF0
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

u32 tls_native_fn_800B8964(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-256; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -256(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    cpu->gpr[4] = 0x43300000u;   /* lis r4,17200 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)260, cpu->gpr[0]);   /* stw r0,260(r1) */
    cpu->gpr[0] = 1u;   /* li r0,1 */
    ppc_fp_available_inline(cpu, 0x800B897C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)240, cpu->fpr[31]);   /* stfd f31,240(r1) */
    ppc_fp_available_inline(cpu, 0x800B8980);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)248, false, 0u, false, 0x800B8980u);   /* psq_st f31, 248(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800B8984);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)224, cpu->fpr[30]);   /* stfd f30,224(r1) */
    ppc_fp_available_inline(cpu, 0x800B8988);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)232, false, 0u, false, 0x800B8988u);   /* psq_st f30, 232(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800B898C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)208, cpu->fpr[29]);   /* stfd f29,208(r1) */
    ppc_fp_available_inline(cpu, 0x800B8990);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)216, false, 0u, false, 0x800B8990u);   /* psq_st f29, 216(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800B8994);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)192, cpu->fpr[28]);   /* stfd f28,192(r1) */
    ppc_fp_available_inline(cpu, 0x800B8998);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)200, false, 0u, false, 0x800B8998u);   /* psq_st f28, 200(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800B899C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)176, cpu->fpr[27]);   /* stfd f27,176(r1) */
    ppc_fp_available_inline(cpu, 0x800B89A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)184, false, 0u, false, 0x800B89A0u);   /* psq_st f27, 184(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800B89A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)160, cpu->fpr[26]);   /* stfd f26,160(r1) */
    ppc_fp_available_inline(cpu, 0x800B89A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)168, false, 0u, false, 0x800B89A8u);   /* psq_st f26, 168(r1), 0, 0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)156, cpu->gpr[31]);   /* stw r31,156(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)152, cpu->gpr[30]);   /* stw r30,152(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)148, cpu->gpr[29]);   /* stw r29,148(r1) */
    cpu->gpr[29] = cpu->gpr[3];   /* or r29, r3, r3 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)144, cpu->gpr[28]);   /* stw r28,144(r1) */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r5,-26392(r13) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)56, cpu->gpr[4]);   /* stw r4,56(r1) */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)344);   /* lwz r31,344(r5) */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)348);   /* lwz r30,348(r5) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->gpr[4]);   /* stw r4,64(r1) */
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26420);   /* lwz r3,-26420(r13) */
    cpu->gpr[5] = cpu->gpr[30];   /* or r5, r30, r30 */
    mem_write8(cpu, cpu->gpr[13] + (u32)(s32)-26384, (u8)cpu->gpr[0]);   /* stb r0,-26384(r13) */
    cpu->lr = 0x800B89E8u;
    return 0x800A96ACu;
}

u32 tls_native_fn_800B89E8(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)1116, cpu->gpr[3]);   /* stw r3,1116(r29) */
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
    cpu->gpr[3] = cpu->gpr[29] + 1120u;   /* addi r3,r29,1120 */
    cpu->gpr[5] = cpu->gpr[31] & 0x0000FFFFu;   /* rlwinm r5,r31,0,16,31 */
    cpu->gpr[6] = cpu->gpr[30] & 0x0000FFFFu;   /* rlwinm r6,r30,0,16,31 */
    cpu->gpr[7] = 4u;   /* li r7,4 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[9] = 0u;   /* li r9,0 */
    cpu->gpr[10] = 0u;   /* li r10,0 */
    cpu->lr = 0x800B8A10u;
    return 0x80615FF0u;
}

u32 tls_native_fn_800B8A10(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30244);   /* lfs f1,-30244(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[29] + 1120u;   /* addi r3,r29,1120 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->fpr[2] = cpu->fpr[1];   /* fmr f2, f1 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->fpr[3] = cpu->fpr[1];   /* fmr f3, f1 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800B8A38u;
    return 0x80616250u;
}

u32 tls_native_fn_800B8A38(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
    cpu->gpr[3] = cpu->gpr[29] + 1152u;   /* addi r3,r29,1152 */
    cpu->gpr[5] = cpu->gpr[31] & 0x0000FFFFu;   /* rlwinm r5,r31,0,16,31 */
    cpu->gpr[6] = cpu->gpr[30] & 0x0000FFFFu;   /* rlwinm r6,r30,0,16,31 */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)1948);   /* lwz r4,1948(r4) */
    cpu->gpr[7] = 3u;   /* li r7,3 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[9] = 0u;   /* li r9,0 */
    cpu->gpr[10] = 0u;   /* li r10,0 */
    cpu->lr = 0x800B8A60u;
    return 0x80615FF0u;
}

u32 tls_native_fn_800B8A60(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30244);   /* lfs f1,-30244(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[29] + 1152u;   /* addi r3,r29,1152 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->fpr[2] = cpu->fpr[1];   /* fmr f2, f1 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->fpr[3] = cpu->fpr[1];   /* fmr f3, f1 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800B8A88u;
    return 0x80616250u;
}

u32 tls_native_fn_800B8CDC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->gpr[4] = 6u;   /* li r4,6 */
    cpu->gpr[5] = 2u;   /* li r5,2 */
    cpu->lr = 0x800B8CECu;
    return 0x80076760u;
}

u32 tls_native_fn_800B8CEC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->gpr[4] = cpu->gpr[29] + 752u;   /* addi r4,r29,752 */
    cpu->lr = 0x800B8CF8u;
    return 0x80071D74u;
}

u32 tls_native_fn_800B8CF8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->gpr[4] = 8u;   /* li r4,8 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800B8D08u;
    return 0x80076760u;
}

u32 tls_native_fn_800B8D08(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->gpr[4] = 9u;   /* li r4,9 */
    cpu->gpr[5] = 2u;   /* li r5,2 */
    cpu->lr = 0x800B8D18u;
    return 0x80076760u;
}

u32 tls_native_fn_800B8D18(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->gpr[4] = 10u;   /* li r4,10 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800B8D28u;
    return 0x80076760u;
}

u32 tls_native_fn_800B8D28(CPUState* cpu) {
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r5,-26392(r13) */
    cpu->gpr[4] = 0x80730000u;   /* lis r4,-32653 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30244);   /* lfs f1,-30244(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)344);   /* lwz r3,344(r5) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)348);   /* lwz r0,348(r5) */
    cpu->fpr[2] = cpu->fpr[1];   /* fmr f2, f1 */
    cpu->gpr[3] = cpu->gpr[3] ^ 0x80000000u;   /* xoris r3, r3, 0x8000 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)60, cpu->gpr[3]);   /* stw r3,60(r1) */
    cpu->gpr[0] = cpu->gpr[0] ^ 0x80000000u;   /* xoris r0, r0, 0x8000 */
    cpu->fpr[10] = tls_ldf64(cpu, cpu->gpr[4] + (u32)(s32)11984);   /* lfd f10,11984(r4) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r1) */
    cpu->fpr[9] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)56);   /* lfd f9,56(r1) */
    cpu->fpr[5] = cpu->fpr[1];   /* fmr f5, f1 */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lfd f0,64(r1) */
    ppc_fsubs(cpu, 3u, 9u, 10u);   /* fsubs f3, f9, f10 */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30236);   /* lfs f6,-30236(r2) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 4u, 0u, 10u);   /* fsubs f4, f0, f10 */
    cpu->lr = 0x800B8D70u;
    return 0x80618570u;
}

u32 tls_native_fn_800B8D70(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r4,-26592(r13) */
    cpu->gpr[5] = 0x80730000u;   /* lis r5,-32653 */
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30244);   /* lfs f11,-30244(r2) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
    cpu->gpr[28] = 0x01000000u;   /* lis r28,256 */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)72);   /* lwz r6,72(r4) */
    cpu->gpr[3] = cpu->gpr[1] + 20u;   /* addi r3,r1,20 */
    cpu->fpr[30] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30208);   /* lfs f30,-30208(r2) */
    cpu->ps1[30] = cpu->fpr[30];   /* lfs writes the paired-single half too */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[6], 16) & 0x000000FFu;   /* rlwinm r0, r6, 16, 24, 31 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)60, cpu->gpr[0]);   /* stw r0,60(r1) */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[6], 24) & 0x000000FFu;   /* rlwinm r0, r6, 24, 24, 31 */
    ppc_fmuls(cpu, 0u, 30u, 11u);   /* fmuls f0, f30, f11 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r1) */
    cpu->gpr[4] = cpu->gpr[6] & 0x000000FFu;   /* rlwinm r4,r6,0,24,31 */
    cpu->fpr[12] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)56);   /* lfd f12,56(r1) */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[6], 8) & 0x000000FFu;   /* rlwinm r0, r6, 8, 24, 31 */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lfd f27,64(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)60, cpu->gpr[4]);   /* stw r4,60(r1) */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[0], true, &r)) cpu->fpr[9] = tls_f64_from_bits(r); }   /* fctiwz f9, f0 */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[5] + (u32)(s32)11992);   /* lfd f31,11992(r5) */
    cpu->gpr[4] = cpu->gpr[28] + 4294967295u;   /* addi r4,r28,-1 */
    cpu->fpr[13] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)56);   /* lfd f13,56(r1) */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30236);   /* lfs f10,-30236(r2) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 26u, 12u, 31u);   /* fsubs f26, f12, f31 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r1) */
    ppc_fsubs(cpu, 27u, 27u, 31u);   /* fsubs f27, f27, f31 */
    cpu->fpr[29] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30212);   /* lfs f29,-30212(r2) */
    cpu->ps1[29] = cpu->fpr[29];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 13u, 13u, 31u);   /* fsubs f13, f13, f31 */
    cpu->fpr[12] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lfd f12,64(r1) */
    ppc_fmuls(cpu, 26u, 29u, 26u);   /* fmuls f26, f29, f26 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)104, cpu->fpr[9]);   /* stfd f9,104(r1) */
    ppc_fsubs(cpu, 12u, 12u, 31u);   /* fsubs f12, f12, f31 */
    ppc_fmuls(cpu, 0u, 30u, 10u);   /* fmuls f0, f30, f10 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)112, cpu->fpr[9]);   /* stfd f9,112(r1) */
    ppc_fmuls(cpu, 27u, 29u, 27u);   /* fmuls f27, f29, f27 */
    ppc_fmuls(cpu, 28u, 29u, 13u);   /* fmuls f28, f29, f13 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)120, cpu->fpr[9]);   /* stfd f9,120(r1) */
    ppc_fmuls(cpu, 29u, 29u, 12u);   /* fmuls f29, f29, f12 */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[0], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f0 */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)108);   /* lwz r7,108(r1) */
    ppc_fmuls(cpu, 13u, 30u, 27u);   /* fmuls f13, f30, f27 */
    ppc_fmuls(cpu, 12u, 30u, 28u);   /* fmuls f12, f30, f28 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)128, cpu->fpr[0]);   /* stfd f0,128(r1) */
    ppc_fmuls(cpu, 31u, 30u, 26u);   /* fmuls f31, f30, f26 */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[13], true, &r)) cpu->fpr[13] = tls_f64_from_bits(r); }   /* fctiwz f13, f13 */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r6,116(r1) */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[12], true, &r)) cpu->fpr[12] = tls_f64_from_bits(r); }   /* fctiwz f12, f12 */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[31], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f31 */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r5,124(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lwz r0,132(r1) */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)72, cpu->fpr[0]);   /* stfd f0,72(r1) */
    ppc_fmuls(cpu, 9u, 30u, 29u);   /* fmuls f9, f30, f29 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)80, cpu->fpr[13]);   /* stfd f13,80(r1) */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[9], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f9 */
    cpu->gpr[11] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)76);   /* lwz r11,76(r1) */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)88, cpu->fpr[12]);   /* stfd f12,88(r1) */
    cpu->gpr[10] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lwz r10,84(r1) */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->fpr[0]);   /* stfd f0,96(r1) */
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)92);   /* lwz r9,92(r1) */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)100);   /* lwz r8,100(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)8, (u8)cpu->gpr[7]);   /* stb r7,8(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)9, (u8)cpu->gpr[6]);   /* stb r6,9(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)10, (u8)cpu->gpr[5]);   /* stb r5,10(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)11, (u8)cpu->gpr[0]);   /* stb r0,11(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r0,8(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[26]);   /* stfs f26,40(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[27]);   /* stfs f27,44(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[28]);   /* stfs f28,48(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[29]);   /* stfs f29,52(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)12, (u8)cpu->gpr[11]);   /* stb r11,12(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)13, (u8)cpu->gpr[10]);   /* stb r10,13(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)14, (u8)cpu->gpr[9]);   /* stb r9,14(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)15, (u8)cpu->gpr[8]);   /* stb r8,15(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)24, (f32)cpu->fpr[11]);   /* stfs f11,24(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[11]);   /* stfs f11,28(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[11]);   /* stfs f11,32(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[10]);   /* stfs f10,36(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
    cpu->lr = 0x800B8EA8u;
    return 0x80615190u;
}

u32 tls_native_fn_800B8EA8(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[31] & 0x0000FFFFu;   /* rlwinm r5,r31,0,16,31 */
    cpu->gpr[6] = cpu->gpr[30] & 0x0000FFFFu;   /* rlwinm r6,r30,0,16,31 */
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800B8EBCu;
    return 0x80614CC0u;
}

u32 tls_native_fn_800B8EBC(CPUState* cpu) {
    cpu->gpr[3] = tls_rotl32(cpu->gpr[31], 31) & 0x00007FFFu;   /* rlwinm r3, r31, 31, 17, 31 */
    cpu->gpr[4] = tls_rotl32(cpu->gpr[30], 31) & 0x00007FFFu;   /* rlwinm r4, r30, 31, 17, 31 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 1u;   /* li r6,1 */
    cpu->lr = 0x800B8ED0u;
    return 0x80614D30u;
}

u32 tls_native_fn_800B8ED0(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)1116);   /* lwz r3,1116(r29) */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->lr = 0x800B8EDCu;
    return 0x80615560u;
}

u32 tls_native_fn_800B8EDC(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r0,12(r1) */
    cpu->gpr[3] = cpu->gpr[1] + 16u;   /* addi r3,r1,16 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[0]);   /* stw r0,16(r1) */
    cpu->gpr[4] = cpu->gpr[28] + 4294967295u;   /* addi r4,r28,-1 */
    cpu->lr = 0x800B8EF0u;
    return 0x80615190u;
}
