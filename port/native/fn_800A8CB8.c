/* Port of fn_800A8CB8 (0x800A8CB8, game_cursor_ui.c) - 6 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800A8DF4  tls_native_fn_800A8DF4  pc  none  0x805F98D0  0x800A8E5C
// PORT-ROW: 0x800A8E5C  tls_native_fn_800A8E5C  pc  none  0x805F98D0  0x800A8E68
// PORT-ROW: 0x800A8E68  tls_native_fn_800A8E68  pc  none  0x805F99B0  0x800A8E78
// PORT-ROW: 0x800A8E78  tls_native_fn_800A8E78  pc  none  0x805F99B0  0x800A8E88
// PORT-ROW: 0x800A8EE4  tls_native_fn_800A8EE4  pc  none  0x805F9990  0x800A8EF0
// PORT-ROW: 0x800A8EF0  tls_native_fn_800A8EF0  pc  none  ret:228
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

u32 tls_native_fn_800A8DF4(CPUState* cpu) {
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)28);   /* lfs f6,28(r30) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
    cpu->gpr[31] = cpu->gpr[1] + 80u;   /* addi r31,r1,80 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)28);   /* lfs f3,28(r29) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[1] + 44u;   /* addi r5,r1,44 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)12);   /* lfs f7,12(r30) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)12);   /* lfs f4,12(r29) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 8u, 3u, 6u);   /* fsubs f8, f3, f6 */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)44);   /* lfs f5,44(r30) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)44);   /* lfs f0,44(r29) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 9u, 4u, 7u);   /* fsubs f9, f4, f7 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[8]);   /* stfs f8,48(r1) */
    ppc_fsubs(cpu, 2u, 0u, 5u);   /* fsubs f2, f0, f5 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[9]);   /* stfs f9,44(r1) */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x800A8E30u);   /* psq_l f1, 0(r5), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)20, (f32)cpu->fpr[7]);   /* stfs f7,20(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)24, (f32)cpu->fpr[6]);   /* stfs f6,24(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[5]);   /* stfs f5,28(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[4]);   /* stfs f4,32(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[3]);   /* stfs f3,36(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[0]);   /* stfs f0,40(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[2]);   /* stfs f2,52(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)0, false, 0u, false, 0x800A8E50u);   /* psq_st f1, 0(r31), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)88, (f32)cpu->fpr[2]);   /* stfs f2,88(r1) */
    cpu->lr = 0x800A8E5Cu;
    return 0x805F98D0u;
}

u32 tls_native_fn_800A8E5C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
    cpu->lr = 0x800A8E68u;
    return 0x805F98D0u;
}

u32 tls_native_fn_800A8E68(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
    cpu->gpr[3] = cpu->gpr[1] + 92u;   /* addi r3,r1,92 */
    cpu->gpr[5] = cpu->gpr[1] + 68u;   /* addi r5,r1,68 */
    cpu->lr = 0x800A8E78u;
    return 0x805F99B0u;
}

u32 tls_native_fn_800A8E78(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 68u;   /* addi r3,r1,68 */
    cpu->gpr[4] = cpu->gpr[1] + 92u;   /* addi r4,r1,92 */
    cpu->gpr[5] = cpu->gpr[1] + 8u;   /* addi r5,r1,8 */
    cpu->lr = 0x800A8E88u;
    return 0x805F99B0u;
}

u32 tls_native_fn_800A8EE4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 80u;   /* addi r3,r1,80 */
    cpu->gpr[4] = cpu->gpr[1] + 68u;   /* addi r4,r1,68 */
    cpu->lr = 0x800A8EF0u;
    return 0x805F9990u;
}

u32 tls_native_fn_800A8EF0(CPUState* cpu) {
    ppc_fmuls(cpu, 5u, 31u, 1u);   /* fmuls f5, f31, f1 */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lfs f4,68(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lfs f3,72(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)76);   /* lfs f0,76(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 6u, 4u, 5u);   /* fmuls f6, f4, f5 */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30892);   /* lfs f4,-30892(r2) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 3u, 3u, 5u);   /* fmuls f3, f3, f5 */
    ppc_fmuls(cpu, 0u, 0u, 5u);   /* fmuls f0, f0, f5 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)68, (f32)cpu->fpr[6]);   /* stfs f6,68(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)72, (f32)cpu->fpr[3]);   /* stfs f3,72(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)76, (f32)cpu->fpr[0]);   /* stfs f0,76(r1) */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)32);   /* lfs f0,32(r28) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)36);   /* lfs f5,36(r28) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    ppc_fadds(cpu, 0u, 0u, 6u);   /* fadds f0, f0, f6 */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)40);   /* lfs f6,40(r28) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[28] + (u32)(s32)32, (f32)cpu->fpr[0]);   /* stfs f0,32(r28) */
    ppc_fmuls(cpu, 3u, 0u, 4u);   /* fmuls f3, f0, f4 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lfs f0,72(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fadds(cpu, 0u, 5u, 0u);   /* fadds f0, f5, f0 */
    tls_stf32(cpu, cpu->gpr[28] + (u32)(s32)36, (f32)cpu->fpr[0]);   /* stfs f0,36(r28) */
    ppc_fmuls(cpu, 0u, 0u, 4u);   /* fmuls f0, f0, f4 */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)76);   /* lfs f5,76(r1) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    ppc_fadds(cpu, 5u, 6u, 5u);   /* fadds f5, f6, f5 */
    tls_stf32(cpu, cpu->gpr[28] + (u32)(s32)36, (f32)cpu->fpr[0]);   /* stfs f0,36(r28) */
    tls_stf32(cpu, cpu->gpr[28] + (u32)(s32)32, (f32)cpu->fpr[3]);   /* stfs f3,32(r28) */
    ppc_fmuls(cpu, 0u, 5u, 4u);   /* fmuls f0, f5, f4 */
    tls_stf32(cpu, cpu->gpr[28] + (u32)(s32)40, (f32)cpu->fpr[0]);   /* stfs f0,40(r28) */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)216, false, 0u, false, 0x800A8F5Cu);   /* psq_l f31, 216(r1), 0, 0 */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)208);   /* lfd f31,208(r1) */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)200, false, 0u, false, 0x800A8F64u);   /* psq_l f30, 200(r1), 0, 0 */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)192);   /* lfd f30,192(r1) */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)184, false, 0u, false, 0x800A8F6Cu);   /* psq_l f29, 184(r1), 0, 0 */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)176);   /* lfd f29,176(r1) */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)168, false, 0u, false, 0x800A8F74u);   /* psq_l f28, 168(r1), 0, 0 */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)160);   /* lfd f28,160(r1) */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)152, false, 0u, false, 0x800A8F7Cu);   /* psq_l f27, 152(r1), 0, 0 */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lfd f27,144(r1) */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lwz r31,140(r1) */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)136);   /* lwz r30,136(r1) */
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lwz r29,132(r1) */
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lwz r28,128(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)228);   /* lwz r0,228(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 224u;   /* addi r1,r1,224 */
    return cpu->lr;   /* blr */
}
