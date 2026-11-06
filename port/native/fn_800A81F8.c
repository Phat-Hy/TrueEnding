/* Port of fn_800A81F8 (0x800A81F8, game_cursor_ui.c) - 5 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800A8338  tls_native_fn_800A8338  pc  none  0x805F99B0  0x800A835C
// PORT-ROW: 0x800A835C  tls_native_fn_800A835C  pc  none  0x805F9920  0x800A8364
// PORT-ROW: 0x800A8380  tls_native_fn_800A8380  pc  none  0x805F98D0  0x800A83A4
// PORT-ROW: 0x800A83A4  tls_native_fn_800A83A4  pc  none  0x805F9990  0x800A83C4
// PORT-ROW: 0x800A83C4  tls_native_fn_800A83C4  pc  none  ret:196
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

u32 tls_native_fn_800A8338(CPUState* cpu) {
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30924);   /* lfs f3,-30924(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 104u;   /* addi r3,r1,104 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30900);   /* lfs f0,-30900(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 20u;   /* addi r4,r1,20 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)20, (f32)cpu->fpr[3]);   /* stfs f3,20(r1) */
    cpu->gpr[5] = cpu->gpr[1] + 92u;   /* addi r5,r1,92 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)24, (f32)cpu->fpr[0]);   /* stfs f0,24(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[3]);   /* stfs f3,28(r1) */
    cpu->lr = 0x800A835Cu;
    return 0x805F99B0u;
}

u32 tls_native_fn_800A835C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 92u;   /* addi r3,r1,92 */
    cpu->lr = 0x800A8364u;
    return 0x805F9920u;
}

u32 tls_native_fn_800A8380(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 80u;   /* addi r3,r1,80 */
    cpu->gpr[31] = cpu->gpr[1] + 68u;   /* addi r31,r1,68 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800A8388u);   /* psq_l f1, 0(r3), 0, 0 */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)88);   /* lfs f2,88(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)0, false, 0u, false, 0x800A8398u);   /* psq_st f1, 0(r31), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)76, (f32)cpu->fpr[2]);   /* stfs f2,76(r1) */
    cpu->lr = 0x800A83A4u;
    return 0x805F98D0u;
}

u32 tls_native_fn_800A83A4(CPUState* cpu) {
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30924);   /* lfs f3,-30924(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30900);   /* lfs f0,-30900(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)8, (f32)cpu->fpr[3]);   /* stfs f3,8(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)12, (f32)cpu->fpr[0]);   /* stfs f0,12(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[3]);   /* stfs f3,16(r1) */
    cpu->lr = 0x800A83C4u;
    return 0x805F9990u;
}

u32 tls_native_fn_800A83C4(CPUState* cpu) {
    ppc_fmuls(cpu, 5u, 31u, 1u);   /* fmuls f5, f31, f1 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)76);   /* lfs f0,76(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lfs f3,72(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lfs f4,68(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 6u, 0u, 5u);   /* fmuls f6, f0, f5 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)40);   /* lfs f0,40(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 7u, 3u, 5u);   /* fmuls f7, f3, f5 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)36);   /* lfs f3,36(r30) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 5u, 4u, 5u);   /* fmuls f5, f4, f5 */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)32);   /* lfs f4,32(r30) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    ppc_fadds(cpu, 3u, 3u, 7u);   /* fadds f3, f3, f7 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)56, (f32)cpu->fpr[5]);   /* stfs f5,56(r1) */
    ppc_fadds(cpu, 4u, 4u, 5u);   /* fadds f4, f4, f5 */
    ppc_fadds(cpu, 0u, 0u, 6u);   /* fadds f0, f0, f6 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)60, (f32)cpu->fpr[7]);   /* stfs f7,60(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)64, (f32)cpu->fpr[6]);   /* stfs f6,64(r1) */
    tls_stf32(cpu, cpu->gpr[30] + (u32)(s32)32, (f32)cpu->fpr[4]);   /* stfs f4,32(r30) */
    tls_stf32(cpu, cpu->gpr[30] + (u32)(s32)36, (f32)cpu->fpr[3]);   /* stfs f3,36(r30) */
    tls_stf32(cpu, cpu->gpr[30] + (u32)(s32)40, (f32)cpu->fpr[0]);   /* stfs f0,40(r30) */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)32);   /* lfs f4,32(r30) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30892);   /* lfs f5,-30892(r2) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)36);   /* lfs f3,36(r30) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)40);   /* lfs f0,40(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 4u, 4u, 5u);   /* fmuls f4, f4, f5 */
    ppc_fmuls(cpu, 3u, 3u, 5u);   /* fmuls f3, f3, f5 */
    ppc_fmuls(cpu, 0u, 0u, 5u);   /* fmuls f0, f0, f5 */
    tls_stf32(cpu, cpu->gpr[30] + (u32)(s32)32, (f32)cpu->fpr[4]);   /* stfs f4,32(r30) */
    tls_stf32(cpu, cpu->gpr[30] + (u32)(s32)36, (f32)cpu->fpr[3]);   /* stfs f3,36(r30) */
    tls_stf32(cpu, cpu->gpr[30] + (u32)(s32)40, (f32)cpu->fpr[0]);   /* stfs f0,40(r30) */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)184, false, 0u, false, 0x800A8438u);   /* psq_l f31, 184(r1), 0, 0 */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)176);   /* lfd f31,176(r1) */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)168, false, 0u, false, 0x800A8440u);   /* psq_l f30, 168(r1), 0, 0 */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)160);   /* lfd f30,160(r1) */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)152, false, 0u, false, 0x800A8448u);   /* psq_l f29, 152(r1), 0, 0 */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lfd f29,144(r1) */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lwz r31,140(r1) */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)136);   /* lwz r30,136(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)196);   /* lwz r0,196(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 192u;   /* addi r1,r1,192 */
    return cpu->lr;   /* blr */
}
