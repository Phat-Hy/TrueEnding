/* Port of fn_801EC158 (0x801EC158, game_net_sync.c) - 31 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 7 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x801EC158  tls_native_fn_801EC158  pc  none  0x80695EAC  0x801EC16C
// PORT-ROW: 0x801EC3E0  tls_native_fn_801EC3E0  pc  none  0x800DC6B4  0x801EC3E8
// PORT-ROW: 0x801EC3E8  tls_native_fn_801EC3E8  pc  none  0x801F04FC  0x801EC400
// PORT-ROW: 0x801EC400  tls_native_fn_801EC400  pc  none  0x801F04FC  0x801EC414
// PORT-ROW: 0x801EC414  tls_native_fn_801EC414  pc  none  0x801F04FC  0x801EC428
// PORT-ROW: 0x801EC428  tls_native_fn_801EC428  pc  none  0x801F04FC  0x801EC43C
// PORT-ROW: 0x801EC43C  tls_native_fn_801EC43C  pc  none  0x801F04FC  0x801EC450
// PORT-ROW: 0x801EC450  tls_native_fn_801EC450  pc  none  0x801F0544  0x801EC468
// PORT-ROW: 0x801EC49C  tls_native_fn_801EC49C  pc  none  0x800DC6B4  0x801EC4A4
// PORT-ROW: 0x801EC4A4  tls_native_fn_801EC4A4  pc  none  0x801F04FC  0x801EC4BC
// PORT-ROW: 0x801EC4BC  tls_native_fn_801EC4BC  pc  none  0x801F04FC  0x801EC4D0
// PORT-ROW: 0x801EC4D0  tls_native_fn_801EC4D0  pc  none  0x801F04FC  0x801EC4E4
// PORT-ROW: 0x801EC4E4  tls_native_fn_801EC4E4  pc  none  0x801F04FC  0x801EC4F8
// PORT-ROW: 0x801EC4F8  tls_native_fn_801EC4F8  pc  none  0x801F0544  0x801EC510
// PORT-ROW: 0x801EC544  tls_native_fn_801EC544  pc  none  0x800DC6B4  0x801EC54C
// PORT-ROW: 0x801EC54C  tls_native_fn_801EC54C  pc  none  0x801F04FC  0x801EC564
// PORT-ROW: 0x801EC564  tls_native_fn_801EC564  pc  none  0x801F0544  0x801EC570
// PORT-ROW: 0x801EC588  tls_native_fn_801EC588  pc  none  0x800DC6B4  0x801EC590
// PORT-ROW: 0x801EC590  tls_native_fn_801EC590  pc  none  0x801F0364  0x801EC5A8
// PORT-ROW: 0x801EC5A8  tls_native_fn_801EC5A8  pc  none  0x801F03AC  0x801EC5B4
// PORT-ROW: 0x801EC5CC  tls_native_fn_801EC5CC  pc  none  0x800DC6B4  0x801EC5D4
// PORT-ROW: 0x801EC5D4  tls_native_fn_801EC5D4  pc  none  0x801F04FC  0x801EC5EC
// PORT-ROW: 0x801EC5EC  tls_native_fn_801EC5EC  pc  none  0x801F04FC  0x801EC600
// PORT-ROW: 0x801EC600  tls_native_fn_801EC600  pc  none  0x801F04FC  0x801EC614
// PORT-ROW: 0x801EC614  tls_native_fn_801EC614  pc  none  0x801F04FC  0x801EC628
// PORT-ROW: 0x801EC628  tls_native_fn_801EC628  pc  none  0x801F0544  0x801EC640
// PORT-ROW: 0x801EC674  tls_native_fn_801EC674  pc  none  0x800DC6B4  0x801EC67C
// PORT-ROW: 0x801EC67C  tls_native_fn_801EC67C  pc  none  0x801F04FC  0x801EC694
// PORT-ROW: 0x801EC694  tls_native_fn_801EC694  pc  none  0x801F0544  0x801EC6A0
// PORT-ROW: 0x801EC6A0  tls_native_fn_801EC6A0  pc  none  0x80695EF8  0x801EC6B0
// PORT-ROW: 0x801EC6B0  tls_native_fn_801EC6B0  pc  none  ret:68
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

u32 tls_native_fn_801EC158(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-64; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -64(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 64u;   /* addi r11,r1,64 */
    cpu->lr = 0x801EC16Cu;
    return 0x80695EACu;
}

u32 tls_native_fn_801EC3E0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
    cpu->lr = 0x801EC3E8u;
    return 0x800DC6B4u;
}

u32 tls_native_fn_801EC3E8(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)28, cpu->gpr[3]);   /* stw r3,28(r30) */
    cpu->gpr[3] = cpu->gpr[30] + 32u;   /* addi r3,r30,32 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-22968);   /* lfs f1,-22968(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x801EC400u;
    return 0x801F04FCu;
}

u32 tls_native_fn_801EC400(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-22968);   /* lfs f1,-22968(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[30] + 40u;   /* addi r3,r30,40 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x801EC414u;
    return 0x801F04FCu;
}

u32 tls_native_fn_801EC414(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-22964);   /* lfs f1,-22964(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[30] + 48u;   /* addi r3,r30,48 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x801EC428u;
    return 0x801F04FCu;
}

u32 tls_native_fn_801EC428(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-22964);   /* lfs f1,-22964(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[30] + 56u;   /* addi r3,r30,56 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x801EC43Cu;
    return 0x801F04FCu;
}

u32 tls_native_fn_801EC43C(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-22976);   /* lfs f1,-22976(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[30] + 64u;   /* addi r3,r30,64 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x801EC450u;
    return 0x801F04FCu;
}

u32 tls_native_fn_801EC450(CPUState* cpu) {
    cpu->gpr[28] = cpu->gpr[30];   /* or r28, r30, r30 */
    cpu->gpr[27] = cpu->gpr[30] + 32u;   /* addi r27,r30,32 */
    cpu->gpr[29] = 0u;   /* li r29,0 */
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x801EC468u;
    return 0x801F0544u;
}

u32 tls_native_fn_801EC49C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
    cpu->lr = 0x801EC4A4u;
    return 0x800DC6B4u;
}

u32 tls_native_fn_801EC4A4(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)92, cpu->gpr[3]);   /* stw r3,92(r30) */
    cpu->gpr[3] = cpu->gpr[30] + 96u;   /* addi r3,r30,96 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-22960);   /* lfs f1,-22960(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x801EC4BCu;
    return 0x801F04FCu;
}

u32 tls_native_fn_801EC4BC(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-22960);   /* lfs f1,-22960(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[30] + 104u;   /* addi r3,r30,104 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x801EC4D0u;
    return 0x801F04FCu;
}

u32 tls_native_fn_801EC4D0(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-22960);   /* lfs f1,-22960(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[30] + 112u;   /* addi r3,r30,112 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x801EC4E4u;
    return 0x801F04FCu;
}

u32 tls_native_fn_801EC4E4(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-22960);   /* lfs f1,-22960(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[30] + 120u;   /* addi r3,r30,120 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x801EC4F8u;
    return 0x801F04FCu;
}

u32 tls_native_fn_801EC4F8(CPUState* cpu) {
    cpu->gpr[28] = cpu->gpr[30];   /* or r28, r30, r30 */
    cpu->gpr[27] = cpu->gpr[30] + 96u;   /* addi r27,r30,96 */
    cpu->gpr[29] = 0u;   /* li r29,0 */
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x801EC510u;
    return 0x801F0544u;
}

u32 tls_native_fn_801EC544(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
    cpu->lr = 0x801EC54Cu;
    return 0x800DC6B4u;
}

u32 tls_native_fn_801EC54C(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)144, cpu->gpr[3]);   /* stw r3,144(r30) */
    cpu->gpr[3] = cpu->gpr[30] + 148u;   /* addi r3,r30,148 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-22976);   /* lfs f1,-22976(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x801EC564u;
    return 0x801F04FCu;
}

u32 tls_native_fn_801EC564(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30] + 148u;   /* addi r3,r30,148 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x801EC570u;
    return 0x801F0544u;
}

u32 tls_native_fn_801EC588(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
    cpu->lr = 0x801EC590u;
    return 0x800DC6B4u;
}

u32 tls_native_fn_801EC590(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)160, cpu->gpr[3]);   /* stw r3,160(r30) */
    cpu->gpr[3] = cpu->gpr[30] + 164u;   /* addi r3,r30,164 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 1u;   /* li r6,1 */
    cpu->lr = 0x801EC5A8u;
    return 0x801F0364u;
}

u32 tls_native_fn_801EC5A8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30] + 164u;   /* addi r3,r30,164 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x801EC5B4u;
    return 0x801F03ACu;
}

u32 tls_native_fn_801EC5CC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
    cpu->lr = 0x801EC5D4u;
    return 0x800DC6B4u;
}

u32 tls_native_fn_801EC5D4(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)184, cpu->gpr[3]);   /* stw r3,184(r30) */
    cpu->gpr[3] = cpu->gpr[30] + 188u;   /* addi r3,r30,188 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-22960);   /* lfs f1,-22960(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x801EC5ECu;
    return 0x801F04FCu;
}

u32 tls_native_fn_801EC5EC(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-22960);   /* lfs f1,-22960(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[30] + 196u;   /* addi r3,r30,196 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x801EC600u;
    return 0x801F04FCu;
}

u32 tls_native_fn_801EC600(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-22960);   /* lfs f1,-22960(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[30] + 204u;   /* addi r3,r30,204 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x801EC614u;
    return 0x801F04FCu;
}

u32 tls_native_fn_801EC614(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-22960);   /* lfs f1,-22960(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[30] + 212u;   /* addi r3,r30,212 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x801EC628u;
    return 0x801F04FCu;
}

u32 tls_native_fn_801EC628(CPUState* cpu) {
    cpu->gpr[27] = cpu->gpr[30];   /* or r27, r30, r30 */
    cpu->gpr[28] = cpu->gpr[30] + 188u;   /* addi r28,r30,188 */
    cpu->gpr[29] = 0u;   /* li r29,0 */
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x801EC640u;
    return 0x801F0544u;
}

u32 tls_native_fn_801EC674(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
    cpu->lr = 0x801EC67Cu;
    return 0x800DC6B4u;
}

u32 tls_native_fn_801EC67C(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)236, cpu->gpr[3]);   /* stw r3,236(r30) */
    cpu->gpr[3] = cpu->gpr[30] + 240u;   /* addi r3,r30,240 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-22956);   /* lfs f1,-22956(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x801EC694u;
    return 0x801F04FCu;
}

u32 tls_native_fn_801EC694(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30] + 240u;   /* addi r3,r30,240 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x801EC6A0u;
    return 0x801F0544u;
}

u32 tls_native_fn_801EC6A0(CPUState* cpu) {
    tls_stf32(cpu, cpu->gpr[30] + (u32)(s32)248, (f32)cpu->fpr[1]);   /* stfs f1,248(r30) */
    cpu->gpr[11] = cpu->gpr[1] + 64u;   /* addi r11,r1,64 */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->lr = 0x801EC6B0u;
    return 0x80695EF8u;
}

u32 tls_native_fn_801EC6B0(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r0,68(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 64u;   /* addi r1,r1,64 */
    return cpu->lr;   /* blr */
}
