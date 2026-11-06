/* Port of atn_ComDrawFont_execute (0x80067480, game_enemy.c) - 33 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80067480  tls_native_fn_80067480  pc  none  0x80695EAC  0x80067494
// PORT-ROW: 0x80067494  tls_native_fn_80067494  pc  none  0x80615D20  0x800674A8
// PORT-ROW: 0x800674A8  tls_native_fn_800674A8  pc  none  0x80613BB0  0x800674B0
// PORT-ROW: 0x800674B0  tls_native_fn_800674B0  pc  none  0x806179E0  0x800674B8
// PORT-ROW: 0x800674B8  tls_native_fn_800674B8  pc  none  0x80617730  0x800674D0
// PORT-ROW: 0x800674D0  tls_native_fn_800674D0  pc  none  0x806176F0  0x800674E0
// PORT-ROW: 0x800674E0  tls_native_fn_800674E0  pc  none  0x80617880  0x800674F4
// PORT-ROW: 0x800674F4  tls_native_fn_800674F4  pc  none  0x806173E0  0x8006750C
// PORT-ROW: 0x8006750C  tls_native_fn_8006750C  pc  none  0x80617420  0x80067524
// PORT-ROW: 0x80067524  tls_native_fn_80067524  pc  none  0x80617460  0x80067540
// PORT-ROW: 0x80067540  tls_native_fn_80067540  pc  none  0x806174C0  0x8006755C
// PORT-ROW: 0x8006755C  tls_native_fn_8006755C  pc  none  0x80615D50  0x8006757C
// PORT-ROW: 0x8006757C  tls_native_fn_8006757C  pc  none  0x80613960  0x80067598
// PORT-ROW: 0x800675E8  tls_native_fn_800675E8  pc  none  0x80618400  0x800675F0
// PORT-ROW: 0x80067604  tls_native_fn_80067604  pc  none  0x80076760  0x8006761C
// PORT-ROW: 0x8006761C  tls_native_fn_8006761C  pc  none  0x80076760  0x8006762C
// PORT-ROW: 0x8006762C  tls_native_fn_8006762C  pc  none  0x80076760  0x8006763C
// PORT-ROW: 0x8006763C  tls_native_fn_8006763C  pc  none  0x80618350  0x80067648
// PORT-ROW: 0x80067648  tls_native_fn_80067648  pc  none  0x80618400  0x80067650
// PORT-ROW: 0x80067668  tls_native_fn_80067668  pc  none  0x80617D50  0x8006767C
// PORT-ROW: 0x8006768C  tls_native_fn_8006768C  pc  none  0x80617D50  0x800676A0
// PORT-ROW: 0x800676A0  tls_native_fn_800676A0  pc  none  0x806134E0  0x800676A4
// PORT-ROW: 0x800676A4  tls_native_fn_800676A4  pc  none  0x80612E80  0x800676B0
// PORT-ROW: 0x800676B0  tls_native_fn_800676B0  pc  none  0x80612E80  0x800676BC
// PORT-ROW: 0x800676BC  tls_native_fn_800676BC  pc  none  0x80612E80  0x800676C8
// PORT-ROW: 0x800676EC  tls_native_fn_800676EC  pc  none  0x80613520  0x80067704
// PORT-ROW: 0x80067704  tls_native_fn_80067704  pc  none  0x80613520  0x8006771C
// PORT-ROW: 0x80067738  tls_native_fn_80067738  pc  none  0x80613520  0x80067750
// PORT-ROW: 0x80067750  tls_native_fn_80067750  pc  none  0x80613520  0x80067768
// PORT-ROW: 0x80067828  tls_native_fn_80067828  pc  none  0x806176F0  0x80067878
// PORT-ROW: 0x80067890  tls_native_fn_80067890  pc  none  0x80617D50  0x800678A4
// PORT-ROW: 0x800678A4  tls_native_fn_800678A4  pc  none  0x80695EF8  0x800678AC
// PORT-ROW: 0x800678AC  tls_native_fn_800678AC  pc  none  ret:84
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

u32 tls_native_fn_80067480(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-80; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -80(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[0]);   /* stw r0,84(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 80u;   /* addi r11,r1,80 */
    cpu->lr = 0x80067494u;
    return 0x80695EACu;
}

u32 tls_native_fn_80067494(CPUState* cpu) {
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r31,-26592(r13) */
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
    cpu->gpr[27] = cpu->gpr[4];   /* or r27, r4, r4 */
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800674A8u;
    return 0x80615D20u;
}

u32 tls_native_fn_800674A8(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800674B0u;
    return 0x80613BB0u;
}

u32 tls_native_fn_800674B0(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800674B8u;
    return 0x806179E0u;
}

u32 tls_native_fn_800674B8(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x800674D0u;
    return 0x80617730u;
}

u32 tls_native_fn_800674D0(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800674E0u;
    return 0x806176F0u;
}

u32 tls_native_fn_800674E0(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->lr = 0x800674F4u;
    return 0x80617880u;
}

u32 tls_native_fn_800674F4(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 15u;   /* li r4,15 */
    cpu->gpr[5] = 12u;   /* li r5,12 */
    cpu->gpr[6] = 10u;   /* li r6,10 */
    cpu->gpr[7] = 15u;   /* li r7,15 */
    cpu->lr = 0x8006750Cu;
    return 0x806173E0u;
}

u32 tls_native_fn_8006750C(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 7u;   /* li r4,7 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 5u;   /* li r6,5 */
    cpu->gpr[7] = 7u;   /* li r7,7 */
    cpu->lr = 0x80067524u;
    return 0x80617420u;
}

u32 tls_native_fn_80067524(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x80067540u;
    return 0x80617460u;
}

u32 tls_native_fn_80067540(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x8006755Cu;
    return 0x806174C0u;
}

u32 tls_native_fn_8006755C(CPUState* cpu) {
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 1u;   /* li r6,1 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[9] = 2u;   /* li r9,2 */
    cpu->lr = 0x8006757Cu;
    return 0x80615D50u;
}

u32 tls_native_fn_8006757C(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x80067598u;
    return 0x80613960u;
}

u32 tls_native_fn_800675E8(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x800675F0u;
    return 0x80618400u;
}

u32 tls_native_fn_80067604(CPUState* cpu) {
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r28,-26592(r13) */
    cpu->gpr[4] = 8u;   /* li r4,8 */
    cpu->gpr[29] = mem_read8(cpu, cpu->gpr[30] + (u32)(s32)44);   /* lbz r29,44(r30) */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->lr = 0x8006761Cu;
    return 0x80076760u;
}

u32 tls_native_fn_8006761C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->gpr[4] = 9u;   /* li r4,9 */
    cpu->gpr[5] = 2u;   /* li r5,2 */
    cpu->lr = 0x8006762Cu;
    return 0x80076760u;
}

u32 tls_native_fn_8006762C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
    cpu->gpr[4] = 10u;   /* li r4,10 */
    cpu->lr = 0x8006763Cu;
    return 0x80076760u;
}

u32 tls_native_fn_8006763C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[27] + 348u;   /* addi r3,r27,348 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x80067648u;
    return 0x80618350u;
}

u32 tls_native_fn_80067648(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x80067650u;
    return 0x80618400u;
}

u32 tls_native_fn_80067668(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 4u;   /* li r4,4 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->lr = 0x8006767Cu;
    return 0x80617D50u;
}

u32 tls_native_fn_8006768C(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 4u;   /* li r4,4 */
    cpu->gpr[5] = 5u;   /* li r5,5 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->lr = 0x800676A0u;
    return 0x80617D50u;
}

u32 tls_native_fn_800676A0(CPUState* cpu) {
    cpu->lr = 0x800676A4u;
    return 0x806134E0u;
}

u32 tls_native_fn_800676A4(CPUState* cpu) {
    cpu->gpr[3] = 9u;   /* li r3,9 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->lr = 0x800676B0u;
    return 0x80612E80u;
}

u32 tls_native_fn_800676B0(CPUState* cpu) {
    cpu->gpr[3] = 11u;   /* li r3,11 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->lr = 0x800676BCu;
    return 0x80612E80u;
}

u32 tls_native_fn_800676BC(CPUState* cpu) {
    cpu->gpr[3] = 13u;   /* li r3,13 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->lr = 0x800676C8u;
    return 0x80612E80u;
}

u32 tls_native_fn_800676EC(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 11u;   /* li r4,11 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 5u;   /* li r6,5 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x80067704u;
    return 0x80613520u;
}

u32 tls_native_fn_80067704(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 13u;   /* li r4,13 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x8006771Cu;
    return 0x80613520u;
}

u32 tls_native_fn_80067738(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 11u;   /* li r4,11 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 5u;   /* li r6,5 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x80067750u;
    return 0x80613520u;
}

u32 tls_native_fn_80067750(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 13u;   /* li r4,13 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x80067768u;
    return 0x80613520u;
}

u32 tls_native_fn_80067828(CPUState* cpu) {
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26616);   /* lwz r5,-26616(r13) */
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31744);   /* lfs f7,-31744(r2) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[6] = cpu->gpr[5] + 0x00030000u;   /* addis r6,r5,3 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31740);   /* lfs f0,-31740(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[6] + (u32)(s32)12948, (f32)cpu->fpr[7]);   /* stfs f7,12948(r6) */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    tls_stf32(cpu, cpu->gpr[6] + (u32)(s32)12940, (f32)cpu->fpr[7]);   /* stfs f7,12940(r6) */
    tls_stf32(cpu, cpu->gpr[6] + (u32)(s32)12936, (f32)cpu->fpr[7]);   /* stfs f7,12936(r6) */
    tls_stf32(cpu, cpu->gpr[6] + (u32)(s32)12932, (f32)cpu->fpr[7]);   /* stfs f7,12932(r6) */
    tls_stf32(cpu, cpu->gpr[6] + (u32)(s32)12928, (f32)cpu->fpr[7]);   /* stfs f7,12928(r6) */
    tls_stf32(cpu, cpu->gpr[6] + (u32)(s32)12920, (f32)cpu->fpr[7]);   /* stfs f7,12920(r6) */
    tls_stf32(cpu, cpu->gpr[6] + (u32)(s32)12916, (f32)cpu->fpr[7]);   /* stfs f7,12916(r6) */
    tls_stf32(cpu, cpu->gpr[6] + (u32)(s32)12912, (f32)cpu->fpr[7]);   /* stfs f7,12912(r6) */
    tls_stf32(cpu, cpu->gpr[6] + (u32)(s32)12908, (f32)cpu->fpr[7]);   /* stfs f7,12908(r6) */
    tls_stf32(cpu, cpu->gpr[6] + (u32)(s32)12944, (f32)cpu->fpr[0]);   /* stfs f0,12944(r6) */
    tls_stf32(cpu, cpu->gpr[6] + (u32)(s32)12924, (f32)cpu->fpr[0]);   /* stfs f0,12924(r6) */
    tls_stf32(cpu, cpu->gpr[6] + (u32)(s32)12904, (f32)cpu->fpr[0]);   /* stfs f0,12904(r6) */
    cpu->lr = 0x80067878u;
    return 0x806176F0u;
}

u32 tls_native_fn_80067890(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 4u;   /* li r4,4 */
    cpu->gpr[5] = 5u;   /* li r5,5 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->lr = 0x800678A4u;
    return 0x80617D50u;
}

u32 tls_native_fn_800678A4(CPUState* cpu) {
    cpu->gpr[11] = cpu->gpr[1] + 80u;   /* addi r11,r1,80 */
    cpu->lr = 0x800678ACu;
    return 0x80695EF8u;
}

u32 tls_native_fn_800678AC(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lwz r0,84(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 80u;   /* addi r1,r1,80 */
    return cpu->lr;   /* blr */
}
