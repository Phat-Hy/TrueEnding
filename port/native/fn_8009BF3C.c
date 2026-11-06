/* Port of atn_Model_setupMeshMaterial (0x8009BF3C, game_reticle.c) - 14 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 14 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x8009C108  tls_native_fn_8009C108  pc  none  0x806175F0  0x8009C180
// PORT-ROW: 0x8009C180  tls_native_fn_8009C180  pc  none  0x80615B60  0x8009C194
// PORT-ROW: 0x8009C1B0  tls_native_fn_8009C1B0  pc  none  0x8007642C  0x8009C1C0
// PORT-ROW: 0x8009C1E4  tls_native_fn_8009C1E4  pc  none  0x80615B60  0x8009C1F8
// PORT-ROW: 0x8009C1F8  tls_native_fn_8009C1F8  pc  none  0x806175F0  0x8009C22C
// PORT-ROW: 0x8009C22C  tls_native_fn_8009C22C  pc  none  0x80617520  0x8009C240
// PORT-ROW: 0x8009C240  tls_native_fn_8009C240  pc  none  0x80617520  0x8009C254
// PORT-ROW: 0x8009C254  tls_native_fn_8009C254  pc  none  0x80617520  0x8009C268
// PORT-ROW: 0x8009C3A4  tls_native_fn_8009C3A4  pc  none  0x806175F0  0x8009C41C
// PORT-ROW: 0x8009C41C  tls_native_fn_8009C41C  pc  none  0x80615B60  0x8009C430
// PORT-ROW: 0x8009C44C  tls_native_fn_8009C44C  pc  none  0x8007642C  0x8009C45C
// PORT-ROW: 0x8009C484  tls_native_fn_8009C484  pc  none  0x80617730  0x8009C4B0
// PORT-ROW: 0x8009C4E0  tls_native_fn_8009C4E0  pc  none  0x800761A8  0x8009C4E8
// PORT-ROW: 0x8009C4E8  tls_native_fn_8009C4E8  pc  none  ret:228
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

u32 tls_native_fn_8009C108(CPUState* cpu) {
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31048);   /* lfs f12,-31048(r2) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 96u;   /* addi r4,r1,96 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)28);   /* lfs f0,28(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)32);   /* lfs f10,32(r30) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 11u, 12u, 0u);   /* fmuls f11, f12, f0 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)36);   /* lfs f1,36(r30) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)40);   /* lfs f0,40(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 10u, 12u, 10u);   /* fmuls f10, f12, f10 */
    ppc_fmuls(cpu, 1u, 12u, 1u);   /* fmuls f1, f12, f1 */
    ppc_fmuls(cpu, 0u, 12u, 0u);   /* fmuls f0, f12, f0 */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[11], true, &r)) cpu->fpr[11] = tls_f64_from_bits(r); }   /* fctiwz f11, f11 */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[10], true, &r)) cpu->fpr[10] = tls_f64_from_bits(r); }   /* fctiwz f10, f10 */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[1], true, &r)) cpu->fpr[1] = tls_f64_from_bits(r); }   /* fctiwz f1, f1 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)176, cpu->fpr[11]);   /* stfd f11,176(r1) */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[0], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)184, cpu->fpr[10]);   /* stfd f10,184(r1) */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)180);   /* lwz r7,180(r1) */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)192, cpu->fpr[1]);   /* stfd f1,192(r1) */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)188);   /* lwz r6,188(r1) */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)200, cpu->fpr[0]);   /* stfd f0,200(r1) */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)196);   /* lwz r5,196(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)204);   /* lwz r0,204(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)104, (u8)cpu->gpr[7]);   /* stb r7,104(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)105, (u8)cpu->gpr[6]);   /* stb r6,105(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)106, (u8)cpu->gpr[5]);   /* stb r5,106(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)107, (u8)cpu->gpr[0]);   /* stb r0,107(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lwz r0,104(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->gpr[0]);   /* stw r0,96(r1) */
    cpu->lr = 0x8009C180u;
    return 0x806175F0u;
}

u32 tls_native_fn_8009C180(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)76);   /* lwz r0,76(r1) */
    cpu->gpr[4] = cpu->gpr[1] + 100u;   /* addi r4,r1,100 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)100, cpu->gpr[0]);   /* stw r0,100(r1) */
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->lr = 0x8009C194u;
    return 0x80615B60u;
}

u32 tls_native_fn_8009C1B0(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[3];   /* or r5, r3, r3 */
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x8009C1C0u;
    return 0x8007642Cu;
}

u32 tls_native_fn_8009C1E4(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)32);   /* lwz r0,32(r28) */
    cpu->gpr[4] = cpu->gpr[1] + 52u;   /* addi r4,r1,52 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
    cpu->gpr[3] = 5u;   /* li r3,5 */
    cpu->lr = 0x8009C1F8u;
    return 0x80615B60u;
}

u32 tls_native_fn_8009C1F8(CPUState* cpu) {
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r5,8(r29) */
    cpu->gpr[4] = cpu->gpr[1] + 56u;   /* addi r4,r1,56 */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)60);   /* lwz r6,60(r29) */
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)16);   /* lwz r5,16(r5) */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)64);   /* lwz r7,64(r29) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)84);   /* lwz r0,84(r5) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)44, cpu->gpr[0]);   /* stw r0,44(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)44, (u8)cpu->gpr[6]);   /* stb r6,44(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)45, (u8)cpu->gpr[7]);   /* stb r7,45(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)44);   /* lwz r0,44(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)56, cpu->gpr[0]);   /* stw r0,56(r1) */
    cpu->lr = 0x8009C22Cu;
    return 0x806175F0u;
}

u32 tls_native_fn_8009C22C(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)36);   /* lwz r0,36(r29) */
    cpu->gpr[4] = cpu->gpr[1] + 60u;   /* addi r4,r1,60 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)60, cpu->gpr[0]);   /* stw r0,60(r1) */
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x8009C240u;
    return 0x80617520u;
}

u32 tls_native_fn_8009C240(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)40);   /* lwz r0,40(r29) */
    cpu->gpr[4] = cpu->gpr[1] + 64u;   /* addi r4,r1,64 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->gpr[0]);   /* stw r0,64(r1) */
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->lr = 0x8009C254u;
    return 0x80617520u;
}

u32 tls_native_fn_8009C254(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)44);   /* lwz r0,44(r29) */
    cpu->gpr[4] = cpu->gpr[1] + 68u;   /* addi r4,r1,68 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r1) */
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->lr = 0x8009C268u;
    return 0x80617520u;
}

u32 tls_native_fn_8009C3A4(CPUState* cpu) {
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31048);   /* lfs f12,-31048(r2) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 32u;   /* addi r4,r1,32 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)28);   /* lfs f0,28(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)32);   /* lfs f10,32(r30) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 11u, 12u, 0u);   /* fmuls f11, f12, f0 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)36);   /* lfs f1,36(r30) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)40);   /* lfs f0,40(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 10u, 12u, 10u);   /* fmuls f10, f12, f10 */
    ppc_fmuls(cpu, 1u, 12u, 1u);   /* fmuls f1, f12, f1 */
    ppc_fmuls(cpu, 0u, 12u, 0u);   /* fmuls f0, f12, f0 */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[11], true, &r)) cpu->fpr[11] = tls_f64_from_bits(r); }   /* fctiwz f11, f11 */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[10], true, &r)) cpu->fpr[10] = tls_f64_from_bits(r); }   /* fctiwz f10, f10 */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[1], true, &r)) cpu->fpr[1] = tls_f64_from_bits(r); }   /* fctiwz f1, f1 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)200, cpu->fpr[11]);   /* stfd f11,200(r1) */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[0], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)192, cpu->fpr[10]);   /* stfd f10,192(r1) */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)204);   /* lwz r7,204(r1) */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)184, cpu->fpr[1]);   /* stfd f1,184(r1) */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)196);   /* lwz r6,196(r1) */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)176, cpu->fpr[0]);   /* stfd f0,176(r1) */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)188);   /* lwz r5,188(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)180);   /* lwz r0,180(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)40, (u8)cpu->gpr[7]);   /* stb r7,40(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)41, (u8)cpu->gpr[6]);   /* stb r6,41(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)42, (u8)cpu->gpr[5]);   /* stb r5,42(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)43, (u8)cpu->gpr[0]);   /* stb r0,43(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lwz r0,40(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->gpr[0]);   /* stw r0,32(r1) */
    cpu->lr = 0x8009C41Cu;
    return 0x806175F0u;
}

u32 tls_native_fn_8009C41C(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r0,12(r1) */
    cpu->gpr[4] = cpu->gpr[1] + 36u;   /* addi r4,r1,36 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->lr = 0x8009C430u;
    return 0x80615B60u;
}

u32 tls_native_fn_8009C44C(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[3];   /* or r5, r3, r3 */
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x8009C45Cu;
    return 0x8007642Cu;
}

u32 tls_native_fn_8009C484(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)56);   /* lwz r0,56(r29) */
    cpu->gpr[3] = 3u;   /* li r3,3 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)108, cpu->gpr[0]);   /* stw r0,108(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)112, cpu->gpr[0]);   /* stw r0,112(r1) */
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)111);   /* lbz r7,111(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)116, cpu->gpr[0]);   /* stw r0,116(r1) */
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)114);   /* lbz r6,114(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)120, cpu->gpr[0]);   /* stw r0,120(r1) */
    cpu->gpr[5] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)117);   /* lbz r5,117(r1) */
    cpu->gpr[4] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lbz r4,120(r1) */
    cpu->lr = 0x8009C4B0u;
    return 0x80617730u;
}

u32 tls_native_fn_8009C4E0(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->lr = 0x8009C4E8u;
    return 0x800761A8u;
}

u32 tls_native_fn_8009C4E8(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)228);   /* lwz r0,228(r1) */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)220);   /* lwz r31,220(r1) */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)216);   /* lwz r30,216(r1) */
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)212);   /* lwz r29,212(r1) */
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)208);   /* lwz r28,208(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 224u;   /* addi r1,r1,224 */
    return cpu->lr;   /* blr */
}
