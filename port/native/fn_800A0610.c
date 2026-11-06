/* Port of atn_Anim_evalNodeTransform (0x800A0610, game_gauge.c) - 12 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800A0610  tls_native_fn_800A0610  pc  none  0x80695EAC  0x800A063C
// PORT-ROW: 0x800A0678  tls_native_fn_800A0678  pc  none  0x8047202C  0x800A0698
// PORT-ROW: 0x800A0698  tls_native_fn_800A0698  pc  none  0x8047202C  0x800A06BC
// PORT-ROW: 0x800A06F0  tls_native_fn_800A06F0  pc  none  0x8047202C  0x800A0718
// PORT-ROW: 0x800A0718  tls_native_fn_800A0718  pc  none  0x8047202C  0x800A0740
// PORT-ROW: 0x800A0740  tls_native_fn_800A0740  pc  none  0x8072D210  0x800A076C
// PORT-ROW: 0x800A076C  tls_native_fn_800A076C  pc  none  0x8072D210  0x800A0788
// PORT-ROW: 0x800A0788  tls_native_fn_800A0788  pc  none  0x8072D210  0x800A07A4
// PORT-ROW: 0x800A0848  tls_native_fn_800A0848  pc  none  0x8047202C  0x800A0870
// PORT-ROW: 0x800A0870  tls_native_fn_800A0870  pc  none  0x8047202C  0x800A0890
// PORT-ROW: 0x800A0890  tls_native_fn_800A0890  pc  none  0x80695EF8  0x800A08C4
// PORT-ROW: 0x800A08C4  tls_native_fn_800A08C4  pc  none  ret:148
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

u32 tls_native_fn_800A0610(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-144; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -144(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)148, cpu->gpr[0]);   /* stw r0,148(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 96u;   /* addi r11,r1,96 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)128, cpu->fpr[31]);   /* stfd f31,128(r1) */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x800A0624u);   /* psq_st f31, 136(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)112, cpu->fpr[30]);   /* stfd f30,112(r1) */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)120, false, 0u, false, 0x800A062Cu);   /* psq_st f30, 120(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->fpr[29]);   /* stfd f29,96(r1) */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x800A0634u);   /* psq_st f29, 104(r1), 0, 0 */
    cpu->lr = 0x800A063Cu;
    return 0x80695EACu;
}

u32 tls_native_fn_800A0678(CPUState* cpu) {
    cpu->gpr[0] = (u32)((s32)cpu->gpr[31] * 12);   /* mulli r0, r31, 12 */
    tls_stf32(cpu, cpu->gpr[27] + (u32)(s32)32, (f32)cpu->fpr[1]);   /* stfs f1,32(r27) */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)28);   /* lwz r3,28(r28) */
    cpu->fpr[1] = cpu->fpr[31];   /* fmr f1, f31 */
    cpu->gpr[4] = cpu->gpr[29] + 2u;   /* addi r4,r29,2 */
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
    cpu->gpr[31] = 2u;   /* li r31,2 */
    cpu->lr = 0x800A0698u;
    return 0x8047202Cu;
}

u32 tls_native_fn_800A0698(CPUState* cpu) {
    cpu->gpr[0] = (u32)((s32)cpu->gpr[31] * 12);   /* mulli r0, r31, 12 */
    tls_stf32(cpu, cpu->gpr[27] + (u32)(s32)36, (f32)cpu->fpr[1]);   /* stfs f1,36(r27) */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)28);   /* lwz r3,28(r28) */
    cpu->fpr[1] = cpu->fpr[31];   /* fmr f1, f31 */
    cpu->gpr[4] = cpu->gpr[29] + 4u;   /* addi r4,r29,4 */
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
    cpu->gpr[31] = 3u;   /* li r31,3 */
    cpu->gpr[30] = 3u;   /* li r30,3 */
    cpu->lr = 0x800A06BCu;
    return 0x8047202Cu;
}

u32 tls_native_fn_800A06F0(CPUState* cpu) {
    cpu->gpr[3] = (u32)((s32)cpu->gpr[31] * 12);   /* mulli r3, r31, 12 */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[30], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r30, 1, 0, 30 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[1]);   /* stfs f1,48(r1) */
    cpu->fpr[1] = cpu->fpr[31];   /* fmr f1, f31 */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)28);   /* lwz r5,28(r28) */
    cpu->gpr[4] = cpu->gpr[29] + cpu->gpr[0];   /* add r4, r29, r0 */
    cpu->gpr[3] = cpu->gpr[5] + cpu->gpr[3];   /* add r3, r5, r3 */
    cpu->gpr[31] = cpu->gpr[31] + 1u;   /* addi r31,r31,1 */
    cpu->gpr[30] = cpu->gpr[30] + 1u;   /* addi r30,r30,1 */
    cpu->lr = 0x800A0718u;
    return 0x8047202Cu;
}

u32 tls_native_fn_800A0718(CPUState* cpu) {
    cpu->gpr[3] = (u32)((s32)cpu->gpr[31] * 12);   /* mulli r3, r31, 12 */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[30], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r30, 1, 0, 30 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[1]);   /* stfs f1,52(r1) */
    cpu->fpr[1] = cpu->fpr[31];   /* fmr f1, f31 */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)28);   /* lwz r5,28(r28) */
    cpu->gpr[4] = cpu->gpr[29] + cpu->gpr[0];   /* add r4, r29, r0 */
    cpu->gpr[3] = cpu->gpr[5] + cpu->gpr[3];   /* add r3, r5, r3 */
    cpu->gpr[31] = cpu->gpr[31] + 1u;   /* addi r31,r31,1 */
    cpu->gpr[30] = cpu->gpr[30] + 1u;   /* addi r30,r30,1 */
    cpu->lr = 0x800A0740u;
    return 0x8047202Cu;
}

u32 tls_native_fn_800A0740(CPUState* cpu) {
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfs f4,48(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    ppc_frsp(cpu, 30u, 1u);   /* frsp f30, f1 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30988);   /* lfs f3,-30988(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 20u;   /* addi r3,r1,20 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30992);   /* lfs f0,-30992(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 8u;   /* addi r4,r1,8 */
    ppc_fmuls(cpu, 3u, 4u, 3u);   /* fmuls f3, f4, f3 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)56, (f32)cpu->fpr[1]);   /* stfs f1,56(r1) */
    cpu->fpr[29] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lfs f29,52(r1) */
    cpu->ps1[29] = cpu->fpr[29];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 1u, 0u, 3u);   /* fmuls f1, f0, f3 */
    cpu->lr = 0x800A076Cu;
    return 0x8072D210u;
}

u32 tls_native_fn_800A076C(CPUState* cpu) {
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30988);   /* lfs f3,-30988(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 24u;   /* addi r3,r1,24 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30992);   /* lfs f0,-30992(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 12u;   /* addi r4,r1,12 */
    ppc_fmuls(cpu, 3u, 29u, 3u);   /* fmuls f3, f29, f3 */
    ppc_fmuls(cpu, 1u, 0u, 3u);   /* fmuls f1, f0, f3 */
    cpu->lr = 0x800A0788u;
    return 0x8072D210u;
}

u32 tls_native_fn_800A0788(CPUState* cpu) {
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30988);   /* lfs f3,-30988(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 28u;   /* addi r3,r1,28 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30992);   /* lfs f0,-30992(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 16u;   /* addi r4,r1,16 */
    ppc_fmuls(cpu, 3u, 30u, 3u);   /* fmuls f3, f30, f3 */
    ppc_fmuls(cpu, 1u, 0u, 3u);   /* fmuls f1, f0, f3 */
    cpu->lr = 0x800A07A4u;
    return 0x8072D210u;
}

u32 tls_native_fn_800A0848(CPUState* cpu) {
    cpu->gpr[3] = (u32)((s32)cpu->gpr[31] * 12);   /* mulli r3, r31, 12 */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[30], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r30, 1, 0, 30 */
    tls_stf32(cpu, cpu->gpr[27] + (u32)(s32)4, (f32)cpu->fpr[1]);   /* stfs f1,4(r27) */
    cpu->fpr[1] = cpu->fpr[31];   /* fmr f1, f31 */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)28);   /* lwz r5,28(r28) */
    cpu->gpr[4] = cpu->gpr[29] + cpu->gpr[0];   /* add r4, r29, r0 */
    cpu->gpr[3] = cpu->gpr[5] + cpu->gpr[3];   /* add r3, r5, r3 */
    cpu->gpr[31] = cpu->gpr[31] + 1u;   /* addi r31,r31,1 */
    cpu->gpr[30] = cpu->gpr[30] + 1u;   /* addi r30,r30,1 */
    cpu->lr = 0x800A0870u;
    return 0x8047202Cu;
}

u32 tls_native_fn_800A0870(CPUState* cpu) {
    cpu->gpr[3] = (u32)((s32)cpu->gpr[31] * 12);   /* mulli r3, r31, 12 */
    tls_stf32(cpu, cpu->gpr[27] + (u32)(s32)8, (f32)cpu->fpr[1]);   /* stfs f1,8(r27) */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)28);   /* lwz r4,28(r28) */
    cpu->fpr[1] = cpu->fpr[31];   /* fmr f1, f31 */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[30], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r30, 1, 0, 30 */
    cpu->gpr[3] = cpu->gpr[4] + cpu->gpr[3];   /* add r3, r4, r3 */
    cpu->gpr[4] = cpu->gpr[29] + cpu->gpr[0];   /* add r4, r29, r0 */
    cpu->lr = 0x800A0890u;
    return 0x8047202Cu;
}

u32 tls_native_fn_800A0890(CPUState* cpu) {
    tls_stf32(cpu, cpu->gpr[27] + (u32)(s32)12, (f32)cpu->fpr[1]);   /* stfs f1,12(r27) */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)0);   /* lwz r3,0(r27) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lwz r0,24(r28) */
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r27) */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x800A08A4u);   /* psq_l f31, 136(r1), 0, 0 */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lfd f31,128(r1) */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)120, false, 0u, false, 0x800A08ACu);   /* psq_l f30, 120(r1), 0, 0 */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfd f30,112(r1) */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x800A08B4u);   /* psq_l f29, 104(r1), 0, 0 */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfd f29,96(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 96u;   /* addi r11,r1,96 */
    cpu->lr = 0x800A08C4u;
    return 0x80695EF8u;
}

u32 tls_native_fn_800A08C4(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)148);   /* lwz r0,148(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 144u;   /* addi r1,r1,144 */
    return cpu->lr;   /* blr */
}
