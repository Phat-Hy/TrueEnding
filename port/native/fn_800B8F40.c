/* Port of fn_800B8F40 (0x800B8F40, game_material.c) - 18 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 4 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x800B8F40  tls_native_fn_800B8F40  pc  none  0x80695EAC  0x800B8F6C
// PORT-ROW: 0x800B8FB0  tls_native_fn_800B8FB0  pc  none  0x80614D30  0x800B8FC4
// PORT-ROW: 0x800B8FC4  tls_native_fn_800B8FC4  pc  none  0x80615560  0x800B8FD0
// PORT-ROW: 0x800B8FD0  tls_native_fn_800B8FD0  pc  none  0x80615FF0  0x800B8FF4
// PORT-ROW: 0x800B8FF4  tls_native_fn_800B8FF4  pc  none  0x80614CC0  0x800B9008
// PORT-ROW: 0x800B9008  tls_native_fn_800B9008  pc  none  0x80614D30  0x800B901C
// PORT-ROW: 0x800B901C  tls_native_fn_800B901C  pc  none  0x80615560  0x800B9028
// PORT-ROW: 0x800B9028  tls_native_fn_800B9028  pc  none  0x80615FF0  0x800B905C
// PORT-ROW: 0x800B905C  tls_native_fn_800B905C  pc  none  0x80614190  0x800B9060
// PORT-ROW: 0x800B9060  tls_native_fn_800B9060  pc  none  0x80075DEC  0x800B9070
// PORT-ROW: 0x800B9070  tls_native_fn_800B9070  pc  none  0x80617DA0  0x800B9078
// PORT-ROW: 0x800B93D4  tls_native_fn_800B93D4  pc  none  0x800D5E18  0x800B9434
// PORT-ROW: 0x800B9434  tls_native_fn_800B9434  pc  none  0x80006648  0x800B9454
// PORT-ROW: 0x800B9454  tls_native_fn_800B9454  pc  none  0x805F89F0  0x800B9494
// PORT-ROW: 0x800B9494  tls_native_fn_800B9494  pc  none  0x805F89F0  0x800B94A4
// PORT-ROW: 0x800B94A4  tls_native_fn_800B94A4  pc  none  0x805F89F0  0x800B94E8
// PORT-ROW: 0x800B94E8  tls_native_fn_800B94E8  pc  none  0x805F89F0  0x800B94F8
// PORT-ROW: 0x800B94F8  tls_native_fn_800B94F8  pc  none  0x80695EF8  0x800B954C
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

u32 tls_native_fn_800B8F40(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-384; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -384(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)388, cpu->gpr[0]);   /* stw r0,388(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 336u;   /* addi r11,r1,336 */
    ppc_fp_available_inline(cpu, 0x800B8F50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)368, cpu->fpr[31]);   /* stfd f31,368(r1) */
    ppc_fp_available_inline(cpu, 0x800B8F54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)376, false, 0u, false, 0x800B8F54u);   /* psq_st f31, 376(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800B8F58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)352, cpu->fpr[30]);   /* stfd f30,352(r1) */
    ppc_fp_available_inline(cpu, 0x800B8F5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)360, false, 0u, false, 0x800B8F5Cu);   /* psq_st f30, 360(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800B8F60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)336, cpu->fpr[29]);   /* stfd f29,336(r1) */
    ppc_fp_available_inline(cpu, 0x800B8F64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)344, false, 0u, false, 0x800B8F64u);   /* psq_st f29, 344(r1), 0, 0 */
    cpu->lr = 0x800B8F6Cu;
    return 0x80695EACu;
}

u32 tls_native_fn_800B8FB0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30] & 0x0000FFFFu;   /* rlwinm r3,r30,0,16,31 */
    cpu->gpr[4] = cpu->gpr[29] & 0x0000FFFFu;   /* rlwinm r4,r29,0,16,31 */
    cpu->gpr[5] = 19u;   /* li r5,19 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->lr = 0x800B8FC4u;
    return 0x80614D30u;
}

u32 tls_native_fn_800B8FC4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800B8FD0u;
    return 0x80615560u;
}

u32 tls_native_fn_800B8FD0(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[27];   /* or r4, r27, r27 */
    cpu->gpr[3] = cpu->gpr[31] + 1152u;   /* addi r3,r31,1152 */
    cpu->gpr[5] = cpu->gpr[30] & 0x0000FFFFu;   /* rlwinm r5,r30,0,16,31 */
    cpu->gpr[6] = cpu->gpr[29] & 0x0000FFFFu;   /* rlwinm r6,r29,0,16,31 */
    cpu->gpr[7] = 3u;   /* li r7,3 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[9] = 0u;   /* li r9,0 */
    cpu->gpr[10] = 0u;   /* li r10,0 */
    cpu->lr = 0x800B8FF4u;
    return 0x80615FF0u;
}

u32 tls_native_fn_800B8FF4(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[30] & 0x0000FFFFu;   /* rlwinm r5,r30,0,16,31 */
    cpu->gpr[6] = cpu->gpr[29] & 0x0000FFFFu;   /* rlwinm r6,r29,0,16,31 */
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800B9008u;
    return 0x80614CC0u;
}

u32 tls_native_fn_800B9008(CPUState* cpu) {
    cpu->gpr[3] = tls_rotl32(cpu->gpr[30], 31) & 0x00007FFFu;   /* rlwinm r3, r30, 31, 17, 31 */
    cpu->gpr[4] = tls_rotl32(cpu->gpr[29], 31) & 0x00007FFFu;   /* rlwinm r4, r29, 31, 17, 31 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 1u;   /* li r6,1 */
    cpu->lr = 0x800B901Cu;
    return 0x80614D30u;
}

u32 tls_native_fn_800B901C(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)1116);   /* lwz r3,1116(r31) */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->lr = 0x800B9028u;
    return 0x80615560u;
}

u32 tls_native_fn_800B9028(CPUState* cpu) {
    cpu->gpr[3] = tls_rotl32(cpu->gpr[30], 1) & 0x00000001u;   /* rlwinm r3, r30, 1, 31, 31 */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[29], 1) & 0x00000001u;   /* rlwinm r0, r29, 1, 31, 31 */
    cpu->gpr[5] = cpu->gpr[3] + cpu->gpr[30];   /* add r5, r3, r30 */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)1116);   /* lwz r4,1116(r31) */
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[29];   /* add r0, r0, r29 */
    cpu->gpr[3] = cpu->gpr[31] + 1120u;   /* addi r3,r31,1120 */
    cpu->gpr[5] = tls_rotl32(cpu->gpr[5], 31) & 0x0000FFFFu;   /* rlwinm r5, r5, 31, 16, 31 */
    cpu->gpr[7] = 4u;   /* li r7,4 */
    cpu->gpr[6] = tls_rotl32(cpu->gpr[0], 31) & 0x0000FFFFu;   /* rlwinm r6, r0, 31, 16, 31 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[9] = 0u;   /* li r9,0 */
    cpu->gpr[10] = 0u;   /* li r10,0 */
    cpu->lr = 0x800B905Cu;
    return 0x80615FF0u;
}

u32 tls_native_fn_800B905C(CPUState* cpu) {
    cpu->lr = 0x800B9060u;
    return 0x80614190u;
}

u32 tls_native_fn_800B9060(CPUState* cpu) {
    cpu->gpr[0] = 0u;   /* li r0,0 */
    mem_write8(cpu, cpu->gpr[13] + (u32)(s32)-26384, (u8)cpu->gpr[0]);   /* stb r0,-26384(r13) */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->lr = 0x800B9070u;
    return 0x80075DECu;
}

u32 tls_native_fn_800B9070(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800B9078u;
    return 0x80617DA0u;
}

u32 tls_native_fn_800B93D4(CPUState* cpu) {
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30244);   /* lfs f9,-30244(r2) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 248u;   /* addi r3,r1,248 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30236);   /* lfs f0,-30236(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30248);   /* lfs f5,-30248(r2) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)292, (f32)cpu->fpr[9]);   /* stfs f9,292(r1) */
    cpu->fpr[7] = cpu->fpr[5];   /* fmr f7, f5 */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30196);   /* lfs f6,-30196(r2) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)284, (f32)cpu->fpr[9]);   /* stfs f9,284(r1) */
    cpu->fpr[8] = cpu->fpr[5];   /* fmr f8, f5 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)280, (f32)cpu->fpr[9]);   /* stfs f9,280(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)276, (f32)cpu->fpr[9]);   /* stfs f9,276(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)272, (f32)cpu->fpr[9]);   /* stfs f9,272(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)264, (f32)cpu->fpr[9]);   /* stfs f9,264(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)260, (f32)cpu->fpr[9]);   /* stfs f9,260(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)256, (f32)cpu->fpr[9]);   /* stfs f9,256(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)252, (f32)cpu->fpr[9]);   /* stfs f9,252(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)288, (f32)cpu->fpr[0]);   /* stfs f0,288(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)268, (f32)cpu->fpr[0]);   /* stfs f0,268(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)248, (f32)cpu->fpr[0]);   /* stfs f0,248(r1) */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)688);   /* lfs f4,688(r31) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)684);   /* lfs f3,684(r31) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)680);   /* lfs f2,680(r31) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)676);   /* lfs f1,676(r31) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->lr = 0x800B9434u;
    return 0x800D5E18u;
}

u32 tls_native_fn_800B9434(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)820);   /* lfs f0,820(r31) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 200u;   /* addi r3,r1,200 */
    cpu->fpr[31] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)816);   /* lfs f31,816(r31) */
    cpu->ps1[31] = cpu->fpr[31];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->fpr[29] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30192);   /* lfs f29,-30192(r2) */
    cpu->ps1[29] = cpu->fpr[29];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = 48u;   /* li r5,48 */
    ppc_fsubs(cpu, 30u, 0u, 31u);   /* fsubs f30, f0, f31 */
    cpu->lr = 0x800B9454u;
    return 0x80006648u;
}

u32 tls_native_fn_800B9454(CPUState* cpu) {
    cpu->fpr[9] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[31]) ^ 0x8000000000000000ull);   /* fneg f9, f31 */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30228);   /* lfs f10,-30228(r2) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30236);   /* lfs f0,-30236(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[31] + 704u;   /* addi r3,r31,704 */
    ppc_fdivs(cpu, 10u, 10u, 30u);   /* fdivs f10, f10, f30 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)244, (f32)cpu->fpr[0]);   /* stfs f0,244(r1) */
    cpu->gpr[4] = cpu->gpr[31] + 324u;   /* addi r4,r31,324 */
    cpu->gpr[5] = cpu->gpr[1] + 104u;   /* addi r5,r1,104 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)208, (f32)cpu->fpr[10]);   /* stfs f10,208(r1) */
    ppc_fdivs(cpu, 0u, 9u, 30u);   /* fdivs f0, f9, f30 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)212, (f32)cpu->fpr[0]);   /* stfs f0,212(r1) */
    ppc_fmuls(cpu, 9u, 10u, 29u);   /* fmuls f9, f10, f29 */
    ppc_fmuls(cpu, 0u, 0u, 29u);   /* fmuls f0, f0, f29 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)224, (f32)cpu->fpr[9]);   /* stfs f9,224(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)228, (f32)cpu->fpr[0]);   /* stfs f0,228(r1) */
    cpu->lr = 0x800B9494u;
    return 0x805F89F0u;
}

u32 tls_native_fn_800B9494(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 200u;   /* addi r3,r1,200 */
    cpu->gpr[4] = cpu->gpr[1] + 104u;   /* addi r4,r1,104 */
    cpu->gpr[5] = cpu->gpr[1] + 152u;   /* addi r5,r1,152 */
    cpu->lr = 0x800B94A4u;
    return 0x805F89F0u;
}

u32 tls_native_fn_800B94A4(CPUState* cpu) {
    cpu->gpr[6] = cpu->gpr[1] + 152u;   /* addi r6,r1,152 */
    cpu->gpr[3] = cpu->gpr[31] + 704u;   /* addi r3,r31,704 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x800B94ACu);   /* psq_l f1, 0(r6), 0, 0 */
    cpu->gpr[4] = cpu->gpr[31] + 324u;   /* addi r4,r31,324 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[6] + (u32)(s32)8, false, 0u, false, 0x800B94B4u);   /* psq_l f2, 8(r6), 0, 0 */
    cpu->gpr[5] = cpu->gpr[1] + 8u;   /* addi r5,r1,8 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[6] + (u32)(s32)16, false, 0u, false, 0x800B94BCu);   /* psq_l f3, 16(r6), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[6] + (u32)(s32)24, false, 0u, false, 0x800B94C0u);   /* psq_l f4, 24(r6), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[6] + (u32)(s32)32, false, 0u, false, 0x800B94C4u);   /* psq_l f5, 32(r6), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[6] + (u32)(s32)40, false, 0u, false, 0x800B94C8u);   /* psq_l f6, 40(r6), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[31] + (u32)(s32)1224, false, 0u, false, 0x800B94CCu);   /* psq_st f6, 1224(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)1184, false, 0u, false, 0x800B94D0u);   /* psq_st f1, 1184(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[31] + (u32)(s32)1192, false, 0u, false, 0x800B94D4u);   /* psq_st f2, 1192(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[31] + (u32)(s32)1200, false, 0u, false, 0x800B94D8u);   /* psq_st f3, 1200(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[31] + (u32)(s32)1208, false, 0u, false, 0x800B94DCu);   /* psq_st f4, 1208(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[31] + (u32)(s32)1216, false, 0u, false, 0x800B94E0u);   /* psq_st f5, 1216(r31), 0, 0 */
    cpu->lr = 0x800B94E8u;
    return 0x805F89F0u;
}

u32 tls_native_fn_800B94E8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 248u;   /* addi r3,r1,248 */
    cpu->gpr[4] = cpu->gpr[1] + 8u;   /* addi r4,r1,8 */
    cpu->gpr[5] = cpu->gpr[1] + 56u;   /* addi r5,r1,56 */
    cpu->lr = 0x800B94F8u;
    return 0x805F89F0u;
}

u32 tls_native_fn_800B94F8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 56u;   /* addi r3,r1,56 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800B94FCu);   /* psq_l f1, 0(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x800B9500u);   /* psq_l f2, 8(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x800B9504u);   /* psq_l f3, 16(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x800B9508u);   /* psq_l f4, 24(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x800B950Cu);   /* psq_l f5, 32(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x800B9510u);   /* psq_l f6, 40(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[31] + (u32)(s32)1272, false, 0u, false, 0x800B9514u);   /* psq_st f6, 1272(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)1232, false, 0u, false, 0x800B9518u);   /* psq_st f1, 1232(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[31] + (u32)(s32)1240, false, 0u, false, 0x800B951Cu);   /* psq_st f2, 1240(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[31] + (u32)(s32)1248, false, 0u, false, 0x800B9520u);   /* psq_st f3, 1248(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[31] + (u32)(s32)1256, false, 0u, false, 0x800B9524u);   /* psq_st f4, 1256(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[31] + (u32)(s32)1264, false, 0u, false, 0x800B9528u);   /* psq_st f5, 1264(r31), 0, 0 */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)376, false, 0u, false, 0x800B952Cu);   /* psq_l f31, 376(r1), 0, 0 */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)368);   /* lfd f31,368(r1) */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)360, false, 0u, false, 0x800B9534u);   /* psq_l f30, 360(r1), 0, 0 */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)352);   /* lfd f30,352(r1) */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)344, false, 0u, false, 0x800B953Cu);   /* psq_l f29, 344(r1), 0, 0 */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)336);   /* lfd f29,336(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 336u;   /* addi r11,r1,336 */
    cpu->lr = 0x800B954Cu;
    return 0x80695EF8u;
}
