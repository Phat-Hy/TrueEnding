/* Port of fn_8007642C (0x8007642C, game_sequence.c) - 18 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 3 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x8007642C  tls_native_fn_8007642C  pc  none  0x80695EAC  0x80076440
// PORT-ROW: 0x800764A4  tls_native_fn_800764A4  pc  none  0x805F93C0  0x80076528
// PORT-ROW: 0x80076528  tls_native_fn_80076528  pc  none  0x805F98D0  0x80076584
// PORT-ROW: 0x80076584  tls_native_fn_80076584  pc  none  0x80615AD0  0x800765FC
// PORT-ROW: 0x800765FC  tls_native_fn_800765FC  pc  none  0x80615990  0x80076610
// PORT-ROW: 0x80076610  tls_native_fn_80076610  pc  none  0x80615700  0x80076630
// PORT-ROW: 0x80076630  tls_native_fn_80076630  pc  none  0x806158C0  0x80076644
// PORT-ROW: 0x80076644  tls_native_fn_80076644  pc  none  0x80615AE0  0x80076650
// PORT-ROW: 0x80076650  tls_native_fn_80076650  pc  none  0x805F8CA0  0x800766A0
// PORT-ROW: 0x800766A0  tls_native_fn_800766A0  pc  none  0x805F8C50  0x800766AC
// PORT-ROW: 0x800766AC  tls_native_fn_800766AC  pc  none  0x805F93C0  0x800766BC
// PORT-ROW: 0x800766BC  tls_native_fn_800766BC  pc  none  0x805F98D0  0x800766C8
// PORT-ROW: 0x800766C8  tls_native_fn_800766C8  pc  none  0x80615AD0  0x800766D8
// PORT-ROW: 0x800766D8  tls_native_fn_800766D8  pc  none  0x806159C0  0x800766F8
// PORT-ROW: 0x800766F8  tls_native_fn_800766F8  pc  none  0x80615700  0x80076718
// PORT-ROW: 0x80076718  tls_native_fn_80076718  pc  none  0x80615AE0  0x80076724
// PORT-ROW: 0x80076738  tls_native_fn_80076738  pc  none  0x80615AE0  0x80076748
// PORT-ROW: 0x80076748  tls_native_fn_80076748  pc  none  0x80695EF8  0x80076750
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

u32 tls_native_fn_8007642C(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-400; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -400(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)404, cpu->gpr[0]);   /* stw r0,404(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 400u;   /* addi r11,r1,400 */
    cpu->lr = 0x80076440u;
    return 0x80695EACu;
}

u32 tls_native_fn_800764A4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 68u;   /* addi r3,r1,68 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[27] + (u32)(s32)20, false, 0u, false, 0x800764A8u);   /* psq_l f1, 20(r27), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800764ACu);   /* psq_st f1, 0(r3), 0, 0 */
    cpu->gpr[30] = cpu->gpr[1] + 32u;   /* addi r30,r1,32 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)28);   /* lfs f2,28(r27) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[6] = cpu->gpr[1] + 56u;   /* addi r6,r1,56 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lfs f7,72(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lfs f0,68(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[10] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[2]) ^ 0x8000000000000000ull);   /* fneg f10, f2 */
    cpu->fpr[11] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[7]) ^ 0x8000000000000000ull);   /* fneg f11, f7 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31468);   /* lfs f8,-31468(r2) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    cpu->fpr[12] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[0]) ^ 0x8000000000000000ull);   /* fneg f12, f0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)76, (f32)cpu->fpr[2]);   /* stfs f2,76(r1) */
    ppc_frsp(cpu, 9u, 10u);   /* frsp f9, f10 */
    ppc_frsp(cpu, 7u, 11u);   /* frsp f7, f11 */
    ppc_frsp(cpu, 0u, 12u);   /* frsp f0, f12 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[12]);   /* stfs f12,44(r1) */
    ppc_fmuls(cpu, 2u, 9u, 8u);   /* fmuls f2, f9, f8 */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)-31476);   /* lwz r31,-31476(r2) */
    ppc_fmuls(cpu, 7u, 7u, 8u);   /* fmuls f7, f7, f8 */
    ppc_fmuls(cpu, 0u, 0u, 8u);   /* fmuls f0, f0, f8 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)60, (f32)cpu->fpr[7]);   /* stfs f7,60(r1) */
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
    cpu->gpr[5] = cpu->gpr[30];   /* or r5, r30, r30 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)56, (f32)cpu->fpr[0]);   /* stfs f0,56(r1) */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x8007650Cu);   /* psq_l f1, 0(r6), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[11]);   /* stfs f11,48(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[10]);   /* stfs f10,52(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)64, (f32)cpu->fpr[2]);   /* stfs f2,64(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x8007651Cu);   /* psq_st f1, 0(r30), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[2]);   /* stfs f2,40(r1) */
    cpu->lr = 0x80076528u;
    return 0x805F93C0u;
}

u32 tls_native_fn_80076528(CPUState* cpu) {
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)76);   /* lfs f8,76(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    cpu->gpr[29] = cpu->gpr[1] + 80u;   /* addi r29,r1,80 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lfs f7,72(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[1] + 92u;   /* addi r5,r1,92 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lfs f0,68(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[8] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[8]) ^ 0x8000000000000000ull);   /* fneg f8, f8 */
    cpu->fpr[7] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[7]) ^ 0x8000000000000000ull);   /* fneg f7, f7 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lfs f2,40(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[0]) ^ 0x8000000000000000ull);   /* fneg f0, f0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)100, (f32)cpu->fpr[2]);   /* stfs f2,100(r1) */
    ppc_frsp(cpu, 2u, 8u);   /* frsp f2, f8 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x80076554u);   /* psq_l f1, 0(r30), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)20, (f32)cpu->fpr[0]);   /* stfs f0,20(r1) */
    cpu->gpr[6] = cpu->gpr[1] + 20u;   /* addi r6,r1,20 */
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)24, (f32)cpu->fpr[7]);   /* stfs f7,24(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x8007656Cu);   /* psq_st f1, 0(r5), 0, 0 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x80076570u);   /* psq_l f1, 0(r6), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[8]);   /* stfs f8,28(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)0, false, 0u, false, 0x80076578u);   /* psq_st f1, 0(r29), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)88, (f32)cpu->fpr[2]);   /* stfs f2,88(r1) */
    cpu->lr = 0x80076584u;
    return 0x805F98D0u;
}

u32 tls_native_fn_80076584(CPUState* cpu) {
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31484);   /* lfs f10,-31484(r2) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 280u;   /* addi r3,r1,280 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)52);   /* lfs f0,52(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 16u;   /* addi r4,r1,16 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)56);   /* lfs f8,56(r27) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 9u, 10u, 0u);   /* fmuls f9, f10, f0 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)60);   /* lfs f7,60(r27) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)64);   /* lfs f0,64(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 8u, 10u, 8u);   /* fmuls f8, f10, f8 */
    ppc_fmuls(cpu, 7u, 10u, 7u);   /* fmuls f7, f10, f7 */
    ppc_fmuls(cpu, 0u, 10u, 0u);   /* fmuls f0, f10, f0 */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[9], true, &r)) cpu->fpr[9] = tls_f64_from_bits(r); }   /* fctiwz f9, f9 */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[8], true, &r)) cpu->fpr[8] = tls_f64_from_bits(r); }   /* fctiwz f8, f8 */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[7], true, &r)) cpu->fpr[7] = tls_f64_from_bits(r); }   /* fctiwz f7, f7 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)344, cpu->fpr[9]);   /* stfd f9,344(r1) */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[0], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)352, cpu->fpr[8]);   /* stfd f8,352(r1) */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)348);   /* lwz r7,348(r1) */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)360, cpu->fpr[7]);   /* stfd f7,360(r1) */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)356);   /* lwz r6,356(r1) */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)368, cpu->fpr[0]);   /* stfd f0,368(r1) */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)364);   /* lwz r5,364(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)372);   /* lwz r0,372(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)8, (u8)cpu->gpr[7]);   /* stb r7,8(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)9, (u8)cpu->gpr[6]);   /* stb r6,9(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)10, (u8)cpu->gpr[5]);   /* stb r5,10(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)11, (u8)cpu->gpr[0]);   /* stb r0,11(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r0,8(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[0]);   /* stw r0,16(r1) */
    cpu->lr = 0x800765FCu;
    return 0x80615AD0u;
}

u32 tls_native_fn_800765FC(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)92);   /* lfs f1,92(r1) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 280u;   /* addi r3,r1,280 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfs f2,96(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)100);   /* lfs f3,100(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->lr = 0x80076610u;
    return 0x80615990u;
}

u32 tls_native_fn_80076610(CPUState* cpu) {
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31536);   /* lfs f2,-31536(r2) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 280u;   /* addi r3,r1,280 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31532);   /* lfs f1,-31532(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->fpr[3] = cpu->fpr[2];   /* fmr f3, f2 */
    cpu->fpr[4] = cpu->fpr[2];   /* fmr f4, f2 */
    cpu->fpr[5] = cpu->fpr[2];   /* fmr f5, f2 */
    cpu->fpr[6] = cpu->fpr[2];   /* fmr f6, f2 */
    cpu->lr = 0x80076630u;
    return 0x80615700u;
}

u32 tls_native_fn_80076630(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31532);   /* lfs f1,-31532(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 280u;   /* addi r3,r1,280 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31464);   /* lfs f2,-31464(r2) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x80076644u;
    return 0x806158C0u;
}

u32 tls_native_fn_80076644(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 280u;   /* addi r3,r1,280 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->lr = 0x80076650u;
    return 0x80615AE0u;
}

u32 tls_native_fn_80076650(CPUState* cpu) {
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x80076650u);   /* psq_l f1, 0(r28), 0, 0 */
    cpu->gpr[30] = cpu->gpr[1] + 168u;   /* addi r30,r1,168 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[28] + (u32)(s32)8, false, 0u, false, 0x80076658u);   /* psq_l f2, 8(r28), 0, 0 */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[28] + (u32)(s32)16, false, 0u, false, 0x80076660u);   /* psq_l f3, 16(r28), 0, 0 */
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[28] + (u32)(s32)24, false, 0u, false, 0x80076668u);   /* psq_l f4, 24(r28), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[28] + (u32)(s32)32, false, 0u, false, 0x8007666Cu);   /* psq_l f5, 32(r28), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[28] + (u32)(s32)40, false, 0u, false, 0x80076670u);   /* psq_l f6, 40(r28), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[30] + (u32)(s32)40, false, 0u, false, 0x80076674u);   /* psq_st f6, 40(r30), 0, 0 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31536);   /* lfs f0,-31536(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[30] + (u32)(s32)8, false, 0u, false, 0x8007667Cu);   /* psq_st f2, 8(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[30] + (u32)(s32)24, false, 0u, false, 0x80076680u);   /* psq_st f4, 24(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x80076684u);   /* psq_st f1, 0(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[30] + (u32)(s32)16, false, 0u, false, 0x80076688u);   /* psq_st f3, 16(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[30] + (u32)(s32)32, false, 0u, false, 0x8007668Cu);   /* psq_st f5, 32(r30), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)180, (f32)cpu->fpr[0]);   /* stfs f0,180(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)196, (f32)cpu->fpr[0]);   /* stfs f0,196(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)212, (f32)cpu->fpr[0]);   /* stfs f0,212(r1) */
    cpu->lr = 0x800766A0u;
    return 0x805F8CA0u;
}

u32 tls_native_fn_800766A0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
    cpu->lr = 0x800766ACu;
    return 0x805F8C50u;
}

u32 tls_native_fn_800766AC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
    cpu->lr = 0x800766BCu;
    return 0x805F93C0u;
}

u32 tls_native_fn_800766BC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
    cpu->lr = 0x800766C8u;
    return 0x805F98D0u;
}

u32 tls_native_fn_800766C8(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
    cpu->gpr[3] = cpu->gpr[1] + 216u;   /* addi r3,r1,216 */
    cpu->gpr[4] = cpu->gpr[1] + 12u;   /* addi r4,r1,12 */
    cpu->lr = 0x800766D8u;
    return 0x80615AD0u;
}

u32 tls_native_fn_800766D8(CPUState* cpu) {
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)80);   /* lfs f8,80(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 216u;   /* addi r3,r1,216 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lfs f7,84(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)88);   /* lfs f0,88(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[1] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[8]) ^ 0x8000000000000000ull);   /* fneg f1, f8 */
    cpu->fpr[2] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[7]) ^ 0x8000000000000000ull);   /* fneg f2, f7 */
    cpu->fpr[3] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[0]) ^ 0x8000000000000000ull);   /* fneg f3, f0 */
    cpu->lr = 0x800766F8u;
    return 0x806159C0u;
}

u32 tls_native_fn_800766F8(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31536);   /* lfs f1,-31536(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 216u;   /* addi r3,r1,216 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31532);   /* lfs f3,-31532(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->fpr[2] = cpu->fpr[1];   /* fmr f2, f1 */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31460);   /* lfs f4,-31460(r2) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->fpr[5] = cpu->fpr[1];   /* fmr f5, f1 */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31456);   /* lfs f6,-31456(r2) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
    cpu->lr = 0x80076718u;
    return 0x80615700u;
}

u32 tls_native_fn_80076718(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 216u;   /* addi r3,r1,216 */
    cpu->gpr[4] = 2u;   /* li r4,2 */
    cpu->lr = 0x80076724u;
    return 0x80615AE0u;
}

u32 tls_native_fn_80076738(CPUState* cpu) {
    cpu->gpr[0] = 1u;   /* li r0,1 */
    cpu->gpr[3] = cpu->gpr[1] + 104u;   /* addi r3,r1,104 */
    { u32 sh = cpu->gpr[29] & 63u; cpu->gpr[4] = (sh > 31u) ? 0u : (cpu->gpr[0] << sh); }   /* slw r4, r0, r29 */
    cpu->lr = 0x80076748u;
    return 0x80615AE0u;
}

u32 tls_native_fn_80076748(CPUState* cpu) {
    cpu->gpr[11] = cpu->gpr[1] + 400u;   /* addi r11,r1,400 */
    cpu->lr = 0x80076750u;
    return 0x80695EF8u;
}
