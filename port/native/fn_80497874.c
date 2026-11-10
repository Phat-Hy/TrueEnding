/* Port of fn_80497874 (0x80497874, game_coliseum_ranking.c) - 24 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 20 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x80497874  tls_native_fn_80497874  pc  none  0x80695E78  0x804978B8
// PORT-ROW: 0x804979D0  tls_native_fn_804979D0  pc  none  0x805F89F0  0x804979E0
// PORT-ROW: 0x80497A28  tls_native_fn_80497A28  pc  none  0x805F89F0  0x80497A38
// PORT-ROW: 0x80497A80  tls_native_fn_80497A80  pc  none  0x805F89F0  0x80497A90
// PORT-ROW: 0x80497A90  tls_native_fn_80497A90  pc  none  0x805F89F0  0x80497AD0
// PORT-ROW: 0x80497AD0  tls_native_fn_80497AD0  pc  none  0x8069533C  0x80497B1C
// PORT-ROW: 0x80497B90  tls_native_fn_80497B90  pc  none  0x80680CF8  0x80497BA4
// PORT-ROW: 0x80497BA4  tls_native_fn_80497BA4  pc  none  0x8023A680  0x80497C24
// PORT-ROW: 0x80497C4C  tls_native_fn_80497C4C  pc  none  0x8023A02C  0x80497C64
// PORT-ROW: 0x80497CCC  tls_native_fn_80497CCC  pc  none  0x8069533C  0x80497CE8
// PORT-ROW: 0x80497E74  tls_native_fn_80497E74  pc  none  0x805F89F0  0x80497E84
// PORT-ROW: 0x80497ECC  tls_native_fn_80497ECC  pc  none  0x805F89F0  0x80497EDC
// PORT-ROW: 0x80497F24  tls_native_fn_80497F24  pc  none  0x805F89F0  0x80497F34
// PORT-ROW: 0x80497F34  tls_native_fn_80497F34  pc  none  0x805F89F0  0x80497F78
// PORT-ROW: 0x80497F78  tls_native_fn_80497F78  pc  none  0x80232B7C  0x80497FC4
// PORT-ROW: 0x80497FC4  tls_native_fn_80497FC4  pc  none  0x80680CF8  0x80497FD8
// PORT-ROW: 0x80497FD8  tls_native_fn_80497FD8  pc  none  0x8023A680  0x80498064
// PORT-ROW: 0x80498094  tls_native_fn_80498094  pc  none  0x8023A02C  0x804980AC
// PORT-ROW: 0x8049819C  tls_native_fn_8049819C  pc  none  0x805F89F0  0x804981AC
// PORT-ROW: 0x804981AC  tls_native_fn_804981AC  pc  none   # -> 0x804981C0 (chunk exit)
// PORT-ROW: 0x804981F4  tls_native_fn_804981F4  pc  none  0x805F89F0  0x80498204
// PORT-ROW: 0x8049824C  tls_native_fn_8049824C  pc  none  0x805F89F0  0x8049825C
// PORT-ROW: 0x8049825C  tls_native_fn_8049825C  pc  none  0x805F89F0  0x8049829C
// PORT-ROW: 0x80498344  tls_native_fn_80498344  pc  none  ret:1508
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

u32 tls_native_fn_80497874(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-1504; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -1504(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)1508, cpu->gpr[0]);   /* stw r0,1508(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 1408u;   /* addi r11,r1,1408 */
    ppc_fp_available_inline(cpu, 0x80497884);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1488, cpu->fpr[31]);   /* stfd f31,1488(r1) */
    ppc_fp_available_inline(cpu, 0x80497888);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)1496, false, 0u, false, 0x80497888u);   /* psq_st f31, 1496(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8049788C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1472, cpu->fpr[30]);   /* stfd f30,1472(r1) */
    ppc_fp_available_inline(cpu, 0x80497890);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)1480, false, 0u, false, 0x80497890u);   /* psq_st f30, 1480(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80497894);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1456, cpu->fpr[29]);   /* stfd f29,1456(r1) */
    ppc_fp_available_inline(cpu, 0x80497898);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)1464, false, 0u, false, 0x80497898u);   /* psq_st f29, 1464(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8049789C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1440, cpu->fpr[28]);   /* stfd f28,1440(r1) */
    ppc_fp_available_inline(cpu, 0x804978A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)1448, false, 0u, false, 0x804978A0u);   /* psq_st f28, 1448(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x804978A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1424, cpu->fpr[27]);   /* stfd f27,1424(r1) */
    ppc_fp_available_inline(cpu, 0x804978A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)1432, false, 0u, false, 0x804978A8u);   /* psq_st f27, 1432(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x804978AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1408, cpu->fpr[26]);   /* stfd f26,1408(r1) */
    ppc_fp_available_inline(cpu, 0x804978B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)1416, false, 0u, false, 0x804978B0u);   /* psq_st f26, 1416(r1), 0, 0 */
    cpu->lr = 0x804978B8u;
    return 0x80695E78u;
}

u32 tls_native_fn_804979D0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[23];   /* or r3, r23, r23 */
    cpu->gpr[4] = cpu->gpr[1] + 984u;   /* addi r4,r1,984 */
    cpu->gpr[5] = cpu->gpr[1] + 936u;   /* addi r5,r1,936 */
    cpu->lr = 0x804979E0u;
    return 0x805F89F0u;
}

u32 tls_native_fn_80497A28(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[23];   /* or r3, r23, r23 */
    cpu->gpr[4] = cpu->gpr[1] + 1080u;   /* addi r4,r1,1080 */
    cpu->gpr[5] = cpu->gpr[1] + 1032u;   /* addi r5,r1,1032 */
    cpu->lr = 0x80497A38u;
    return 0x805F89F0u;
}

u32 tls_native_fn_80497A80(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[23];   /* or r3, r23, r23 */
    cpu->gpr[4] = cpu->gpr[1] + 1176u;   /* addi r4,r1,1176 */
    cpu->gpr[5] = cpu->gpr[1] + 1128u;   /* addi r5,r1,1128 */
    cpu->lr = 0x80497A90u;
    return 0x805F89F0u;
}

u32 tls_native_fn_80497A90(CPUState* cpu) {
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[24] + (u32)(s32)0, false, 0u, false, 0x80497A90u);   /* psq_l f1, 0(r24), 0, 0 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[24] + (u32)(s32)8, false, 0u, false, 0x80497A94u);   /* psq_l f2, 8(r24), 0, 0 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[24] + (u32)(s32)16, false, 0u, false, 0x80497A98u);   /* psq_l f3, 16(r24), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[24] + (u32)(s32)24, false, 0u, false, 0x80497A9Cu);   /* psq_l f4, 24(r24), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[24] + (u32)(s32)32, false, 0u, false, 0x80497AA0u);   /* psq_l f5, 32(r24), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[24] + (u32)(s32)40, false, 0u, false, 0x80497AA4u);   /* psq_l f6, 40(r24), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[23] + (u32)(s32)0, false, 0u, false, 0x80497AA8u);   /* psq_st f1, 0(r23), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[23] + (u32)(s32)8, false, 0u, false, 0x80497AACu);   /* psq_st f2, 8(r23), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[23] + (u32)(s32)16, false, 0u, false, 0x80497AB0u);   /* psq_st f3, 16(r23), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[23] + (u32)(s32)24, false, 0u, false, 0x80497AB4u);   /* psq_st f4, 24(r23), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[23] + (u32)(s32)32, false, 0u, false, 0x80497AB8u);   /* psq_st f5, 32(r23), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[23] + (u32)(s32)40, false, 0u, false, 0x80497ABCu);   /* psq_st f6, 40(r23), 0, 0 */
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = cpu->gpr[23];   /* or r4, r23, r23 */
    cpu->gpr[5] = cpu->gpr[1] + 1272u;   /* addi r5,r1,1272 */
    cpu->lr = 0x80497AD0u;
    return 0x805F89F0u;
}

u32 tls_native_fn_80497AD0(CPUState* cpu) {
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[27] + (u32)(s32)8, false, 0u, false, 0x80497AD0u);   /* psq_l f2, 8(r27), 0, 0 */
    cpu->gpr[30] = cpu->gpr[21] + 51u;   /* addi r30,r21,51 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[27] + (u32)(s32)16, false, 0u, false, 0x80497AD8u);   /* psq_l f3, 16(r27), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[27] + (u32)(s32)24, false, 0u, false, 0x80497ADCu);   /* psq_l f4, 24(r27), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[27] + (u32)(s32)32, false, 0u, false, 0x80497AE0u);   /* psq_l f5, 32(r27), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[27] + (u32)(s32)40, false, 0u, false, 0x80497AE4u);   /* psq_l f6, 40(r27), 0, 0 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[27] + (u32)(s32)0, false, 0u, false, 0x80497AE8u);   /* psq_l f1, 0(r27), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)0, false, 0u, false, 0x80497AECu);   /* psq_st f1, 0(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[29] + (u32)(s32)8, false, 0u, false, 0x80497AF0u);   /* psq_st f2, 8(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[29] + (u32)(s32)16, false, 0u, false, 0x80497AF4u);   /* psq_st f3, 16(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[29] + (u32)(s32)24, false, 0u, false, 0x80497AF8u);   /* psq_st f4, 24(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[29] + (u32)(s32)32, false, 0u, false, 0x80497AFCu);   /* psq_st f5, 32(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[29] + (u32)(s32)40, false, 0u, false, 0x80497B00u);   /* psq_st f6, 40(r29), 0, 0 */
    mem_write32(cpu, cpu->gpr[17] + (u32)(s32)184, cpu->gpr[22]);   /* stw r22,184(r17) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)100);   /* lwz r0,100(r15) */
    cpu->gpr[29] = cpu->gpr[0] + cpu->gpr[16];   /* add r29, r0, r16 */
    cpu->gpr[29] = cpu->gpr[29] + 12u;   /* addi r29,r29,12 */
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->lr = 0x80497B1Cu;
    return 0x8069533Cu;
}

u32 tls_native_fn_80497B90(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)100);   /* lwz r0,100(r15) */
    cpu->gpr[29] = cpu->gpr[0] + cpu->gpr[16];   /* add r29, r0, r16 */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)148);   /* lfs f26,148(r29) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
    cpu->fpr[27] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[26]) ^ 0x8000000000000000ull);   /* fneg f27, f26 */
    cpu->lr = 0x80497BA4u;
    return 0x80680CF8u;
}

u32 tls_native_fn_80497BA4(CPUState* cpu) {
    cpu->gpr[0] = cpu->gpr[31] + 29855u;   /* addi r0,r31,29855 */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)100);   /* lwz r4,100(r15) */
    cpu->gpr[5] = (u32)(((s64)(s32)cpu->gpr[0] * (s64)(s32)cpu->gpr[3]) >> 32);   /* mulhw r5, r0, r3 */
    ppc_fsubs(cpu, 7u, 26u, 27u);   /* fsubs f7, f26, f27 */
    cpu->gpr[0] = 0x43300000u;   /* lis r0,17200 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)1320, cpu->gpr[0]);   /* stw r0,1320(r1) */
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[16];   /* add r4, r4, r16 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[20]);   /* stw r20,8(r1) */
    cpu->gpr[0] = 4294967295u;   /* li r0,-1 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r1) */
    { u32 value = cpu->gpr[5];
      cpu->gpr[5] = (u32)((s32)value >> 8u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 8)) != 0)) ? 0x20000000u : 0u); }   /* srawi r5, r5, 8 */
    cpu->gpr[10] = cpu->gpr[29] + 120u;   /* addi r10,r29,120 */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[5], 1) & 0x00000001u;   /* rlwinm r0, r5, 1, 31, 31 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[22]);   /* stw r22,16(r1) */
    cpu->gpr[0] = cpu->gpr[5] + cpu->gpr[0];   /* add r0, r5, r0 */
    cpu->gpr[7] = cpu->gpr[4] + 72u;   /* addi r7,r4,72 */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 1001);   /* mulli r0, r0, 1001 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)68);   /* lfs f0,68(r4) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = 4294967295u;   /* li r5,-1 */
    cpu->gpr[6] = 5u;   /* li r6,5 */
    cpu->gpr[0] = cpu->gpr[3] - cpu->gpr[0];   /* subf r0, r0, r3 */
    cpu->gpr[3] = cpu->gpr[17];   /* or r3, r17, r17 */
    cpu->gpr[0] = cpu->gpr[0] ^ 0x80000000u;   /* xoris r0, r0, 0x8000 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)1324, cpu->gpr[0]);   /* stw r0,1324(r1) */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[9] = 0u;   /* li r9,0 */
    cpu->fpr[8] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)1320);   /* lfd f8,1320(r1) */
    ppc_fsubs(cpu, 8u, 8u, 29u);   /* fsubs f8, f8, f29 */
    ppc_fdivs(cpu, 8u, 8u, 28u);   /* fdivs f8, f8, f28 */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[7], cpu->fpr[8], cpu->fpr[27], true, false, false, &r)) cpu->fpr[7] = cpu->ps1[7] = r; }   /* fmadds f7, f7, f8, f27 */
    ppc_fadds(cpu, 1u, 0u, 7u);   /* fadds f1, f0, f7 */
    cpu->lr = 0x80497C24u;
    return 0x8023A680u;
}

u32 tls_native_fn_80497C4C(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)100);   /* lwz r0,100(r15) */
    cpu->gpr[3] = cpu->gpr[17];   /* or r3, r17, r17 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 64u;   /* li r6,64 */
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[16];   /* add r4, r0, r16 */
    cpu->lr = 0x80497C64u;
    return 0x8023A02Cu;
}

u32 tls_native_fn_80497CCC(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[17] + (u32)(s32)184, cpu->gpr[19]);   /* stw r19,184(r17) */
    cpu->gpr[29] = cpu->gpr[21] + 51u;   /* addi r29,r21,51 */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)100);   /* lwz r0,100(r15) */
    cpu->gpr[30] = cpu->gpr[0] + cpu->gpr[16];   /* add r30, r0, r16 */
    cpu->gpr[30] = cpu->gpr[30] + 12u;   /* addi r30,r30,12 */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->lr = 0x80497CE8u;
    return 0x8069533Cu;
}

u32 tls_native_fn_80497E74(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->gpr[4] = cpu->gpr[1] + 552u;   /* addi r4,r1,552 */
    cpu->gpr[5] = cpu->gpr[1] + 504u;   /* addi r5,r1,504 */
    cpu->lr = 0x80497E84u;
    return 0x805F89F0u;
}

u32 tls_native_fn_80497ECC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->gpr[4] = cpu->gpr[1] + 648u;   /* addi r4,r1,648 */
    cpu->gpr[5] = cpu->gpr[1] + 600u;   /* addi r5,r1,600 */
    cpu->lr = 0x80497EDCu;
    return 0x805F89F0u;
}

u32 tls_native_fn_80497F24(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->gpr[4] = cpu->gpr[1] + 744u;   /* addi r4,r1,744 */
    cpu->gpr[5] = cpu->gpr[1] + 696u;   /* addi r5,r1,696 */
    cpu->lr = 0x80497F34u;
    return 0x805F89F0u;
}

u32 tls_native_fn_80497F34(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 696u;   /* addi r3,r1,696 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x80497F38u);   /* psq_l f1, 0(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x80497F3Cu);   /* psq_l f2, 8(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x80497F40u);   /* psq_l f3, 16(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x80497F44u);   /* psq_l f4, 24(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x80497F48u);   /* psq_l f5, 32(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x80497F4Cu);   /* psq_l f6, 40(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x80497F50u);   /* psq_st f1, 0(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[30] + (u32)(s32)8, false, 0u, false, 0x80497F54u);   /* psq_st f2, 8(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[30] + (u32)(s32)16, false, 0u, false, 0x80497F58u);   /* psq_st f3, 16(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[30] + (u32)(s32)24, false, 0u, false, 0x80497F5Cu);   /* psq_st f4, 24(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[30] + (u32)(s32)32, false, 0u, false, 0x80497F60u);   /* psq_st f5, 32(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[30] + (u32)(s32)40, false, 0u, false, 0x80497F64u);   /* psq_st f6, 40(r30), 0, 0 */
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
    cpu->gpr[5] = cpu->gpr[1] + 840u;   /* addi r5,r1,840 */
    cpu->lr = 0x80497F78u;
    return 0x805F89F0u;
}

u32 tls_native_fn_80497F78(CPUState* cpu) {
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[28] + (u32)(s32)8, false, 0u, false, 0x80497F78u);   /* psq_l f2, 8(r28), 0, 0 */
    cpu->gpr[0] = 1u;   /* li r0,1 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[28] + (u32)(s32)16, false, 0u, false, 0x80497F80u);   /* psq_l f3, 16(r28), 0, 0 */
    cpu->gpr[19] = cpu->gpr[31];   /* or r19, r31, r31 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[28] + (u32)(s32)24, false, 0u, false, 0x80497F88u);   /* psq_l f4, 24(r28), 0, 0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[28] + (u32)(s32)32, false, 0u, false, 0x80497F90u);   /* psq_l f5, 32(r28), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[28] + (u32)(s32)40, false, 0u, false, 0x80497F94u);   /* psq_l f6, 40(r28), 0, 0 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x80497F98u);   /* psq_l f1, 0(r28), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)0, false, 0u, false, 0x80497F9Cu);   /* psq_st f1, 0(r26), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[26] + (u32)(s32)8, false, 0u, false, 0x80497FA0u);   /* psq_st f2, 8(r26), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[26] + (u32)(s32)16, false, 0u, false, 0x80497FA4u);   /* psq_st f3, 16(r26), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[26] + (u32)(s32)24, false, 0u, false, 0x80497FA8u);   /* psq_st f4, 24(r26), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[26] + (u32)(s32)32, false, 0u, false, 0x80497FACu);   /* psq_st f5, 32(r26), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[26] + (u32)(s32)40, false, 0u, false, 0x80497FB0u);   /* psq_st f6, 40(r26), 0, 0 */
    mem_write32(cpu, cpu->gpr[17] + (u32)(s32)184, cpu->gpr[0]);   /* stw r0,184(r17) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)100);   /* lwz r0,100(r15) */
    cpu->gpr[3] = cpu->gpr[0] + cpu->gpr[31];   /* add r3, r0, r31 */
    cpu->lr = 0x80497FC4u;
    return 0x80232B7Cu;
}

u32 tls_native_fn_80497FC4(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)100);   /* lwz r0,100(r15) */
    cpu->gpr[18] = cpu->gpr[0] + cpu->gpr[31];   /* add r18, r0, r31 */
    cpu->fpr[27] = (f64)tls_ldf32(cpu, cpu->gpr[18] + (u32)(s32)148);   /* lfs f27,148(r18) */
    cpu->ps1[27] = cpu->fpr[27];   /* lfs writes the paired-single half too */
    cpu->fpr[26] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[27]) ^ 0x8000000000000000ull);   /* fneg f26, f27 */
    cpu->lr = 0x80497FD8u;
    return 0x80680CF8u;
}

u32 tls_native_fn_80497FD8(CPUState* cpu) {
    cpu->gpr[4] = 0x41780000u;   /* lis r4,16760 */
    ppc_fsubs(cpu, 7u, 27u, 26u);   /* fsubs f7, f27, f26 */
    cpu->gpr[0] = cpu->gpr[4] + 29855u;   /* addi r0,r4,29855 */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)100);   /* lwz r4,100(r15) */
    cpu->gpr[5] = (u32)(((s64)(s32)cpu->gpr[0] * (s64)(s32)cpu->gpr[3]) >> 32);   /* mulhw r5, r0, r3 */
    cpu->gpr[10] = cpu->gpr[18] + 120u;   /* addi r10,r18,120 */
    cpu->gpr[0] = 0x43300000u;   /* lis r0,17200 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)1320, cpu->gpr[0]);   /* stw r0,1320(r1) */
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[31];   /* add r4, r4, r31 */
    cpu->gpr[0] = 0u;   /* li r0,0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
    cpu->gpr[0] = 4294967295u;   /* li r0,-1 */
    { u32 value = cpu->gpr[5];
      cpu->gpr[5] = (u32)((s32)value >> 8u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 8)) != 0)) ? 0x20000000u : 0u); }   /* srawi r5, r5, 8 */
    cpu->gpr[7] = cpu->gpr[4] + 72u;   /* addi r7,r4,72 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r1) */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[5], 1) & 0x00000001u;   /* rlwinm r0, r5, 1, 31, 31 */
    cpu->gpr[5] = cpu->gpr[5] + cpu->gpr[0];   /* add r5, r5, r0 */
    cpu->gpr[6] = 5u;   /* li r6,5 */
    cpu->gpr[0] = 1u;   /* li r0,1 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[0]);   /* stw r0,16(r1) */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[5] * 1001);   /* mulli r0, r5, 1001 */
    cpu->gpr[5] = 4294967295u;   /* li r5,-1 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)68);   /* lfs f0,68(r4) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[9] = 0u;   /* li r9,0 */
    cpu->gpr[0] = cpu->gpr[3] - cpu->gpr[0];   /* subf r0, r0, r3 */
    cpu->gpr[0] = cpu->gpr[0] ^ 0x80000000u;   /* xoris r0, r0, 0x8000 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)1324, cpu->gpr[0]);   /* stw r0,1324(r1) */
    cpu->gpr[3] = cpu->gpr[17];   /* or r3, r17, r17 */
    cpu->fpr[8] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)1320);   /* lfd f8,1320(r1) */
    ppc_fsubs(cpu, 8u, 8u, 30u);   /* fsubs f8, f8, f30 */
    ppc_fdivs(cpu, 8u, 8u, 31u);   /* fdivs f8, f8, f31 */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[7], cpu->fpr[8], cpu->fpr[26], true, false, false, &r)) cpu->fpr[7] = cpu->ps1[7] = r; }   /* fmadds f7, f7, f8, f26 */
    ppc_fadds(cpu, 1u, 0u, 7u);   /* fadds f1, f0, f7 */
    cpu->lr = 0x80498064u;
    return 0x8023A680u;
}

u32 tls_native_fn_80498094(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)100);   /* lwz r0,100(r15) */
    cpu->gpr[3] = cpu->gpr[17];   /* or r3, r17, r17 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 64u;   /* li r6,64 */
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[31];   /* add r4, r0, r31 */
    cpu->lr = 0x804980ACu;
    return 0x8023A02Cu;
}

u32 tls_native_fn_8049819C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
    cpu->gpr[4] = cpu->gpr[1] + 120u;   /* addi r4,r1,120 */
    cpu->gpr[5] = cpu->gpr[1] + 72u;   /* addi r5,r1,72 */
    cpu->lr = 0x804981ACu;
    return 0x805F89F0u;
}

u32 tls_native_fn_804981AC(CPUState* cpu) {
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[22] + (u32)(s32)0, false, 0u, false, 0x804981ACu);   /* psq_l f1, 0(r22), 0, 0 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[22] + (u32)(s32)8, false, 0u, false, 0x804981B0u);   /* psq_l f2, 8(r22), 0, 0 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[22] + (u32)(s32)16, false, 0u, false, 0x804981B4u);   /* psq_l f3, 16(r22), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[22] + (u32)(s32)24, false, 0u, false, 0x804981B8u);   /* psq_l f4, 24(r22), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[22] + (u32)(s32)32, false, 0u, false, 0x804981BCu);   /* psq_l f5, 32(r22), 0, 0 */
    return 0x804981C0u;   /* runs off the 16 KiB chunk boundary */
}

u32 tls_native_fn_804981F4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
    cpu->gpr[4] = cpu->gpr[1] + 216u;   /* addi r4,r1,216 */
    cpu->gpr[5] = cpu->gpr[1] + 168u;   /* addi r5,r1,168 */
    cpu->lr = 0x80498204u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8049824C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
    cpu->gpr[4] = cpu->gpr[1] + 312u;   /* addi r4,r1,312 */
    cpu->gpr[5] = cpu->gpr[1] + 264u;   /* addi r5,r1,264 */
    cpu->lr = 0x8049825Cu;
    return 0x805F89F0u;
}

u32 tls_native_fn_8049825C(CPUState* cpu) {
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[24] + (u32)(s32)0, false, 0u, false, 0x8049825Cu);   /* psq_l f1, 0(r24), 0, 0 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[24] + (u32)(s32)8, false, 0u, false, 0x80498260u);   /* psq_l f2, 8(r24), 0, 0 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[24] + (u32)(s32)16, false, 0u, false, 0x80498264u);   /* psq_l f3, 16(r24), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[24] + (u32)(s32)24, false, 0u, false, 0x80498268u);   /* psq_l f4, 24(r24), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[24] + (u32)(s32)32, false, 0u, false, 0x8049826Cu);   /* psq_l f5, 32(r24), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[24] + (u32)(s32)40, false, 0u, false, 0x80498270u);   /* psq_l f6, 40(r24), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[25] + (u32)(s32)0, false, 0u, false, 0x80498274u);   /* psq_st f1, 0(r25), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[25] + (u32)(s32)8, false, 0u, false, 0x80498278u);   /* psq_st f2, 8(r25), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[25] + (u32)(s32)16, false, 0u, false, 0x8049827Cu);   /* psq_st f3, 16(r25), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[25] + (u32)(s32)24, false, 0u, false, 0x80498280u);   /* psq_st f4, 24(r25), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[25] + (u32)(s32)32, false, 0u, false, 0x80498284u);   /* psq_st f5, 32(r25), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[25] + (u32)(s32)40, false, 0u, false, 0x80498288u);   /* psq_st f6, 40(r25), 0, 0 */
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
    cpu->gpr[4] = cpu->gpr[25];   /* or r4, r25, r25 */
    cpu->gpr[5] = cpu->gpr[1] + 408u;   /* addi r5,r1,408 */
    cpu->lr = 0x8049829Cu;
    return 0x805F89F0u;
}

u32 tls_native_fn_80498344(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)1508);   /* lwz r0,1508(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 1504u;   /* addi r1,r1,1504 */
    return cpu->lr;   /* blr */
}
