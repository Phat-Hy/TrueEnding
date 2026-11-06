/* Port of fn_800A73A4 (0x800A73A4, game_window.c) - 11 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800A7430  tls_native_fn_800A7430  pc  none  0x805F8E70  0x800A744C
// PORT-ROW: 0x800A744C  tls_native_fn_800A744C  pc  none  0x805F93C0  0x800A746C
// PORT-ROW: 0x800A74C4  tls_native_fn_800A74C4  pc  none  0x805F8E70  0x800A74E0
// PORT-ROW: 0x800A74E0  tls_native_fn_800A74E0  pc  none  0x805F9750  0x800A75A8
// PORT-ROW: 0x800A75F0  tls_native_fn_800A75F0  pc  none  0x8068AEA4  0x800A762C
// PORT-ROW: 0x800A7640  tls_native_fn_800A7640  pc  none  0x805F8E70  0x800A7660
// PORT-ROW: 0x800A7660  tls_native_fn_800A7660  pc  none  0x805F93C0  0x800A7680
// PORT-ROW: 0x800A76D8  tls_native_fn_800A76D8  pc  none  0x805F8E70  0x800A76F4
// PORT-ROW: 0x800A76F4  tls_native_fn_800A76F4  pc  none  0x805F9750  0x800A77BC
// PORT-ROW: 0x800A7804  tls_native_fn_800A7804  pc  none  0x8068AEA4  0x800A7840
// PORT-ROW: 0x800A7840  tls_native_fn_800A7840  pc  none  ret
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

u32 tls_native_fn_800A7430(CPUState* cpu) {
    ppc_frsp(cpu, 0u, 1u);   /* frsp f0, f1 */
    cpu->gpr[3] = cpu->gpr[1] + 472u;   /* addi r3,r1,472 */
    cpu->gpr[4] = 121u;   /* li r4,121 */
    cpu->fpr[0] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[0]) ^ 0x8000000000000000ull);   /* fneg f0, f0 */
    tls_stf32(cpu, cpu->gpr[29] + (u32)(s32)4, (f32)cpu->fpr[0]);   /* stfs f0,4(r29) */
    ppc_frsp(cpu, 1u, 0u);   /* frsp f1, f0 */
    cpu->lr = 0x800A744Cu;
    return 0x805F8E70u;
}

u32 tls_native_fn_800A744C(CPUState* cpu) {
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x800A744Cu);   /* psq_l f1, 0(r30), 0, 0 */
    cpu->gpr[4] = cpu->gpr[1] + 188u;   /* addi r4,r1,188 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)8);   /* lfs f2,8(r30) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)196, (f32)cpu->fpr[2]);   /* stfs f2,196(r1) */
    cpu->gpr[3] = cpu->gpr[1] + 472u;   /* addi r3,r1,472 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x800A7464u);   /* psq_st f1, 0(r4), 0, 0 */
    cpu->lr = 0x800A746Cu;
    return 0x805F93C0u;
}

u32 tls_native_fn_800A74C4(CPUState* cpu) {
    ppc_frsp(cpu, 0u, 1u);   /* frsp f0, f1 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)144, (f32)cpu->fpr[0]);   /* stfs f0,144(r1) */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lfs f0,144(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 312u;   /* addi r3,r1,312 */
    cpu->gpr[4] = 121u;   /* li r4,121 */
    cpu->fpr[1] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[0]) ^ 0x8000000000000000ull);   /* fneg f1, f0 */
    cpu->lr = 0x800A74E0u;
    return 0x805F8E70u;
}

u32 tls_native_fn_800A74E0(CPUState* cpu) {
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30924);   /* lfs f3,-30924(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 128u;   /* addi r4,r1,128 */
    cpu->fpr[30] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)320);   /* lfs f30,320(r1) */
    cpu->ps1[30] = cpu->fpr[30];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    cpu->fpr[31] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)316);   /* lfs f31,316(r1) */
    cpu->ps1[31] = cpu->fpr[31];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 360u;   /* addi r3,r1,360 */
    cpu->fpr[13] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)312);   /* lfs f13,312(r1) */
    cpu->ps1[13] = cpu->fpr[13];   /* lfs writes the paired-single half too */
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)336);   /* lfs f12,336(r1) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)332);   /* lfs f11,332(r1) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)328);   /* lfs f10,328(r1) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)352);   /* lfs f9,352(r1) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)348);   /* lfs f8,348(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)344);   /* lfs f7,344(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)356);   /* lfs f6,356(r1) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)340);   /* lfs f5,340(r1) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)324);   /* lfs f4,324(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30920);   /* lfs f0,-30920(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)0, false, 0u, false, 0x800A7524u);   /* psq_l f1, 0(r31), 0, 0 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)184);   /* lfs f2,184(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)408, (f32)cpu->fpr[3]);   /* stfs f3,408(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)412, (f32)cpu->fpr[3]);   /* stfs f3,412(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)416, (f32)cpu->fpr[3]);   /* stfs f3,416(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)420, (f32)cpu->fpr[0]);   /* stfs f0,420(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)80, (f32)cpu->fpr[13]);   /* stfs f13,80(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)84, (f32)cpu->fpr[31]);   /* stfs f31,84(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)88, (f32)cpu->fpr[30]);   /* stfs f30,88(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)360, (f32)cpu->fpr[13]);   /* stfs f13,360(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)364, (f32)cpu->fpr[31]);   /* stfs f31,364(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)368, (f32)cpu->fpr[30]);   /* stfs f30,368(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)92, (f32)cpu->fpr[10]);   /* stfs f10,92(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)96, (f32)cpu->fpr[11]);   /* stfs f11,96(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)100, (f32)cpu->fpr[12]);   /* stfs f12,100(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)376, (f32)cpu->fpr[10]);   /* stfs f10,376(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)380, (f32)cpu->fpr[11]);   /* stfs f11,380(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)384, (f32)cpu->fpr[12]);   /* stfs f12,384(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)104, (f32)cpu->fpr[7]);   /* stfs f7,104(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)108, (f32)cpu->fpr[8]);   /* stfs f8,108(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)112, (f32)cpu->fpr[9]);   /* stfs f9,112(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)392, (f32)cpu->fpr[7]);   /* stfs f7,392(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)396, (f32)cpu->fpr[8]);   /* stfs f8,396(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)400, (f32)cpu->fpr[9]);   /* stfs f9,400(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)116, (f32)cpu->fpr[4]);   /* stfs f4,116(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)120, (f32)cpu->fpr[5]);   /* stfs f5,120(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)124, (f32)cpu->fpr[6]);   /* stfs f6,124(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)372, (f32)cpu->fpr[4]);   /* stfs f4,372(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)388, (f32)cpu->fpr[5]);   /* stfs f5,388(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)404, (f32)cpu->fpr[6]);   /* stfs f6,404(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x800A759Cu);   /* psq_st f1, 0(r4), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)136, (f32)cpu->fpr[2]);   /* stfs f2,136(r1) */
    cpu->lr = 0x800A75A8u;
    return 0x805F9750u;
}

u32 tls_native_fn_800A75F0(CPUState* cpu) {
    ppc_frsp(cpu, 0u, 1u);   /* frsp f0, f1 */
    cpu->fpr[0] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[0]) ^ 0x8000000000000000ull);   /* fneg f0, f0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)140, (f32)cpu->fpr[0]);   /* stfs f0,140(r1) */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30924);   /* lfs f0,-30924(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 140u;   /* addi r3,r1,140 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800A7604u);   /* psq_l f1, 0(r3), 0, 0 */
    cpu->fpr[2] = cpu->fpr[0];   /* fmr f2, f0 */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)188);   /* lfs f4,188(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)192);   /* lfs f3,192(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)0, false, 0u, false, 0x800A7614u);   /* psq_st f1, 0(r31), 0, 0 */
    cpu->fpr[1] = cpu->fpr[3];   /* fmr f1, f3 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)184, (f32)cpu->fpr[2]);   /* stfs f2,184(r1) */
    cpu->fpr[2] = cpu->fpr[4];   /* fmr f2, f4 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)148, (f32)cpu->fpr[0]);   /* stfs f0,148(r1) */
    cpu->lr = 0x800A762Cu;
    return 0x8068AEA4u;
}

u32 tls_native_fn_800A7640(CPUState* cpu) {
    ppc_frsp(cpu, 0u, 1u);   /* frsp f0, f1 */
    cpu->gpr[3] = cpu->gpr[1] + 424u;   /* addi r3,r1,424 */
    cpu->gpr[4] = 121u;   /* li r4,121 */
    cpu->fpr[0] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[0]) ^ 0x8000000000000000ull);   /* fneg f0, f0 */
    tls_stf32(cpu, cpu->gpr[29] + (u32)(s32)4, (f32)cpu->fpr[0]);   /* stfs f0,4(r29) */
    ppc_frsp(cpu, 0u, 0u);   /* frsp f0, f0 */
    cpu->fpr[1] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[0]) ^ 0x8000000000000000ull);   /* fneg f1, f0 */
    cpu->lr = 0x800A7660u;
    return 0x805F8E70u;
}

u32 tls_native_fn_800A7660(CPUState* cpu) {
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x800A7660u);   /* psq_l f1, 0(r30), 0, 0 */
    cpu->gpr[4] = cpu->gpr[1] + 164u;   /* addi r4,r1,164 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)8);   /* lfs f2,8(r30) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)172, (f32)cpu->fpr[2]);   /* stfs f2,172(r1) */
    cpu->gpr[3] = cpu->gpr[1] + 424u;   /* addi r3,r1,424 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x800A7678u);   /* psq_st f1, 0(r4), 0, 0 */
    cpu->lr = 0x800A7680u;
    return 0x805F93C0u;
}

u32 tls_native_fn_800A76D8(CPUState* cpu) {
    ppc_frsp(cpu, 0u, 1u);   /* frsp f0, f1 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)72, (f32)cpu->fpr[0]);   /* stfs f0,72(r1) */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lfs f0,72(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 200u;   /* addi r3,r1,200 */
    cpu->gpr[4] = 121u;   /* li r4,121 */
    cpu->fpr[1] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[0]) ^ 0x8000000000000000ull);   /* fneg f1, f0 */
    cpu->lr = 0x800A76F4u;
    return 0x805F8E70u;
}

u32 tls_native_fn_800A76F4(CPUState* cpu) {
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30924);   /* lfs f3,-30924(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 56u;   /* addi r4,r1,56 */
    cpu->fpr[31] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)208);   /* lfs f31,208(r1) */
    cpu->ps1[31] = cpu->fpr[31];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    cpu->fpr[30] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)204);   /* lfs f30,204(r1) */
    cpu->ps1[30] = cpu->fpr[30];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 248u;   /* addi r3,r1,248 */
    cpu->fpr[13] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)200);   /* lfs f13,200(r1) */
    cpu->ps1[13] = cpu->fpr[13];   /* lfs writes the paired-single half too */
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)224);   /* lfs f12,224(r1) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)220);   /* lfs f11,220(r1) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)216);   /* lfs f10,216(r1) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)240);   /* lfs f9,240(r1) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)236);   /* lfs f8,236(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)232);   /* lfs f7,232(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)244);   /* lfs f6,244(r1) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)228);   /* lfs f5,228(r1) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)212);   /* lfs f4,212(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30920);   /* lfs f0,-30920(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)0, false, 0u, false, 0x800A7738u);   /* psq_l f1, 0(r31), 0, 0 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)160);   /* lfs f2,160(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)296, (f32)cpu->fpr[3]);   /* stfs f3,296(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)300, (f32)cpu->fpr[3]);   /* stfs f3,300(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)304, (f32)cpu->fpr[3]);   /* stfs f3,304(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)308, (f32)cpu->fpr[0]);   /* stfs f0,308(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)8, (f32)cpu->fpr[13]);   /* stfs f13,8(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)12, (f32)cpu->fpr[30]);   /* stfs f30,12(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[31]);   /* stfs f31,16(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)248, (f32)cpu->fpr[13]);   /* stfs f13,248(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)252, (f32)cpu->fpr[30]);   /* stfs f30,252(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)256, (f32)cpu->fpr[31]);   /* stfs f31,256(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)20, (f32)cpu->fpr[10]);   /* stfs f10,20(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)24, (f32)cpu->fpr[11]);   /* stfs f11,24(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[12]);   /* stfs f12,28(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)264, (f32)cpu->fpr[10]);   /* stfs f10,264(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)268, (f32)cpu->fpr[11]);   /* stfs f11,268(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)272, (f32)cpu->fpr[12]);   /* stfs f12,272(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[7]);   /* stfs f7,32(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[8]);   /* stfs f8,36(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[9]);   /* stfs f9,40(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)280, (f32)cpu->fpr[7]);   /* stfs f7,280(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)284, (f32)cpu->fpr[8]);   /* stfs f8,284(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)288, (f32)cpu->fpr[9]);   /* stfs f9,288(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[4]);   /* stfs f4,44(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[5]);   /* stfs f5,48(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[6]);   /* stfs f6,52(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)260, (f32)cpu->fpr[4]);   /* stfs f4,260(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)276, (f32)cpu->fpr[5]);   /* stfs f5,276(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)292, (f32)cpu->fpr[6]);   /* stfs f6,292(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x800A77B0u);   /* psq_st f1, 0(r4), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)64, (f32)cpu->fpr[2]);   /* stfs f2,64(r1) */
    cpu->lr = 0x800A77BCu;
    return 0x805F9750u;
}

u32 tls_native_fn_800A7804(CPUState* cpu) {
    ppc_frsp(cpu, 0u, 1u);   /* frsp f0, f1 */
    cpu->fpr[0] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[0]) ^ 0x8000000000000000ull);   /* fneg f0, f0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)68, (f32)cpu->fpr[0]);   /* stfs f0,68(r1) */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30924);   /* lfs f0,-30924(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 68u;   /* addi r3,r1,68 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800A7818u);   /* psq_l f1, 0(r3), 0, 0 */
    cpu->fpr[2] = cpu->fpr[0];   /* fmr f2, f0 */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)164);   /* lfs f4,164(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)168);   /* lfs f3,168(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)0, false, 0u, false, 0x800A7828u);   /* psq_st f1, 0(r31), 0, 0 */
    cpu->fpr[1] = cpu->fpr[3];   /* fmr f1, f3 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)160, (f32)cpu->fpr[2]);   /* stfs f2,160(r1) */
    cpu->fpr[2] = cpu->fpr[4];   /* fmr f2, f4 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)76, (f32)cpu->fpr[0]);   /* stfs f0,76(r1) */
    cpu->lr = 0x800A7840u;
    return 0x8068AEA4u;
}

u32 tls_native_fn_800A7840(CPUState* cpu) {
    ppc_frsp(cpu, 0u, 1u);   /* frsp f0, f1 */
    tls_stf32(cpu, cpu->gpr[29] + (u32)(s32)8, (f32)cpu->fpr[0]);   /* stfs f0,8(r29) */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30924);   /* lfs f0,-30924(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[29] + (u32)(s32)0, (f32)cpu->fpr[0]);   /* stfs f0,0(r29) */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)568, false, 0u, false, 0x800A7850u);   /* psq_l f31, 568(r1), 0, 0 */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)560);   /* lfd f31,560(r1) */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)552, false, 0u, false, 0x800A7858u);   /* psq_l f30, 552(r1), 0, 0 */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)544);   /* lfd f30,544(r1) */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)540);   /* lwz r31,540(r1) */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)536);   /* lwz r30,536(r1) */
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)532);   /* lwz r29,532(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)580);   /* lwz r0,580(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 576u;   /* addi r1,r1,576 */
    return cpu->lr;   /* blr */
}
