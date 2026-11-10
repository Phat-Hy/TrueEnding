/* Port of fn_80054038 (0x80054038, game_ai.c) - 10 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80054038  tls_native_fn_80054038  pc  none  0x80695EA4  0x80054054
// PORT-ROW: 0x800540B4  tls_native_fn_800540B4  pc  none  0x805F9990  0x800540F4
// PORT-ROW: 0x8005415C  tls_native_fn_8005415C  pc  none  0x805F9990  0x8005419C
// PORT-ROW: 0x8005419C  tls_native_fn_8005419C  pc  none   # -> 0x800541C0 (chunk exit)
// PORT-ROW: 0x800541C0  tls_native_fn_800541C0  pc  none  0x805F9920  0x800541EC
// PORT-ROW: 0x8005426C  tls_native_fn_8005426C  pc  none  0x805F9990  0x8005427C
// PORT-ROW: 0x80054458  tls_native_fn_80054458  pc  none  0x805F99B0  0x80054468
// PORT-ROW: 0x80054468  tls_native_fn_80054468  pc  none  0x805F99B0  0x80054478
// PORT-ROW: 0x80054478  tls_native_fn_80054478  pc  none  0x805F9990  0x80054484
// PORT-ROW: 0x8005453C  tls_native_fn_8005453C  pc  none  ret:308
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

u32 tls_native_fn_80054038(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-304; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -304(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)308, cpu->gpr[0]);   /* stw r0,308(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 288u;   /* addi r11,r1,288 */
    ppc_fp_available_inline(cpu, 0x80054048);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)288, cpu->fpr[31]);   /* stfd f31,288(r1) */
    ppc_fp_available_inline(cpu, 0x8005404C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)296, false, 0u, false, 0x8005404Cu);   /* psq_st f31, 296(r1), 0, 0 */
    cpu->lr = 0x80054054u;
    return 0x80695EA4u;
}

u32 tls_native_fn_800540B4(CPUState* cpu) {
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)8);   /* lfs f6,8(r26) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
    cpu->fpr[31] = cpu->fpr[1];   /* fmr f31, f1 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)56);   /* lfs f0,56(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)4);   /* lfs f5,4(r26) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 72u;   /* addi r4,r1,72 */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)52);   /* lfs f4,52(r30) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 6u, 6u, 0u);   /* fsubs f6, f6, f0 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)0);   /* lfs f3,0(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)48);   /* lfs f0,48(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 4u, 5u, 4u);   /* fsubs f4, f5, f4 */
    ppc_fsubs(cpu, 0u, 3u, 0u);   /* fsubs f0, f3, f0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)76, (f32)cpu->fpr[4]);   /* stfs f4,76(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)72, (f32)cpu->fpr[0]);   /* stfs f0,72(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)80, (f32)cpu->fpr[6]);   /* stfs f6,80(r1) */
    cpu->lr = 0x800540F4u;
    return 0x805F9990u;
}

u32 tls_native_fn_8005415C(CPUState* cpu) {
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)56);   /* lfs f3,56(r30) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)8);   /* lfs f0,8(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 212u;   /* addi r4,r1,212 */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)52);   /* lfs f5,52(r30) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 6u, 3u, 0u);   /* fsubs f6, f3, f0 */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)4);   /* lfs f4,4(r25) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)48);   /* lfs f3,48(r30) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)0);   /* lfs f0,0(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 4u, 5u, 4u);   /* fsubs f4, f5, f4 */
    cpu->fpr[31] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)60);   /* lfs f31,60(r30) */
    cpu->ps1[31] = cpu->fpr[31];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 0u, 3u, 0u);   /* fsubs f0, f3, f0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)216, (f32)cpu->fpr[4]);   /* stfs f4,216(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)212, (f32)cpu->fpr[0]);   /* stfs f0,212(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)220, (f32)cpu->fpr[6]);   /* stfs f6,220(r1) */
    cpu->lr = 0x8005419Cu;
    return 0x805F9990u;
}

u32 tls_native_fn_8005419C(CPUState* cpu) {
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)232);   /* lfs f4,232(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 200u;   /* addi r3,r1,200 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)228);   /* lfs f3,228(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 5u, 4u, 1u);   /* fmuls f5, f4, f1 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)224);   /* lfs f0,224(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 6u, 3u, 1u);   /* fmuls f6, f3, f1 */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)220);   /* lfs f4,220(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 7u, 0u, 1u);   /* fmuls f7, f0, f1 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)216);   /* lfs f3,216(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    return 0x800541C0u;   /* runs off the 16 KiB chunk boundary */
}

u32 tls_native_fn_800541C0(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)212);   /* lfs f0,212(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 4u, 4u, 5u);   /* fsubs f4, f4, f5 */
    ppc_fsubs(cpu, 3u, 3u, 6u);   /* fsubs f3, f3, f6 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)60, (f32)cpu->fpr[7]);   /* stfs f7,60(r1) */
    ppc_fsubs(cpu, 0u, 0u, 7u);   /* fsubs f0, f0, f7 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)64, (f32)cpu->fpr[6]);   /* stfs f6,64(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)68, (f32)cpu->fpr[5]);   /* stfs f5,68(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)200, (f32)cpu->fpr[0]);   /* stfs f0,200(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)204, (f32)cpu->fpr[3]);   /* stfs f3,204(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)208, (f32)cpu->fpr[4]);   /* stfs f4,208(r1) */
    cpu->lr = 0x800541ECu;
    return 0x805F9920u;
}

u32 tls_native_fn_8005426C(CPUState* cpu) {
    cpu->fpr[31] = cpu->fpr[1];   /* fmr f31, f1 */
    cpu->gpr[4] = cpu->gpr[26];   /* or r4, r26, r26 */
    cpu->gpr[3] = cpu->gpr[1] + 24u;   /* addi r3,r1,24 */
    cpu->lr = 0x8005427Cu;
    return 0x805F9990u;
}

u32 tls_native_fn_80054458(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 144u;   /* addi r3,r1,144 */
    cpu->gpr[4] = cpu->gpr[1] + 132u;   /* addi r4,r1,132 */
    cpu->gpr[5] = cpu->gpr[1] + 108u;   /* addi r5,r1,108 */
    cpu->lr = 0x80054468u;
    return 0x805F99B0u;
}

u32 tls_native_fn_80054468(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 132u;   /* addi r3,r1,132 */
    cpu->gpr[4] = cpu->gpr[1] + 156u;   /* addi r4,r1,156 */
    cpu->gpr[5] = cpu->gpr[1] + 96u;   /* addi r5,r1,96 */
    cpu->lr = 0x80054478u;
    return 0x805F99B0u;
}

u32 tls_native_fn_80054478(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = cpu->gpr[1] + 120u;   /* addi r4,r1,120 */
    cpu->lr = 0x80054484u;
    return 0x805F9990u;
}

u32 tls_native_fn_8005453C(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)308);   /* lwz r0,308(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 304u;   /* addi r1,r1,304 */
    return cpu->lr;   /* blr */
}
