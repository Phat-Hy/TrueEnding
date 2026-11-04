/* Port of atn_ComDrawTextureMask_execute (0x80065B34, game_enemy.c) - 40 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 12 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x80065B34  tls_native_fn_80065B34  pc  none  0x800761A8  0x80065B60
// PORT-ROW: 0x80065B60  tls_native_fn_80065B60  pc  none  0x80615D20  0x80065B68
// PORT-ROW: 0x80065B68  tls_native_fn_80065B68  pc  none  0x80613BB0  0x80065B70
// PORT-ROW: 0x80065B70  tls_native_fn_80065B70  pc  none  0x806179E0  0x80065B78
// PORT-ROW: 0x80065B78  tls_native_fn_80065B78  pc  none  0x80617730  0x80065B90
// PORT-ROW: 0x80065B90  tls_native_fn_80065B90  pc  none  0x806176F0  0x80065BA0
// PORT-ROW: 0x80065BA0  tls_native_fn_80065BA0  pc  none  0x80617880  0x80065BB4
// PORT-ROW: 0x80065BB4  tls_native_fn_80065BB4  pc  none  0x80617880  0x80065BC8
// PORT-ROW: 0x80065BC8  tls_native_fn_80065BC8  pc  none  0x806173E0  0x80065BE0
// PORT-ROW: 0x80065BE0  tls_native_fn_80065BE0  pc  none  0x80617420  0x80065BF8
// PORT-ROW: 0x80065BF8  tls_native_fn_80065BF8  pc  none  0x80617460  0x80065C14
// PORT-ROW: 0x80065C14  tls_native_fn_80065C14  pc  none  0x806174C0  0x80065C30
// PORT-ROW: 0x80065C30  tls_native_fn_80065C30  pc  none  0x806173E0  0x80065C48
// PORT-ROW: 0x80065C48  tls_native_fn_80065C48  pc  none  0x80617420  0x80065C60
// PORT-ROW: 0x80065C60  tls_native_fn_80065C60  pc  none  0x80617460  0x80065C7C
// PORT-ROW: 0x80065C7C  tls_native_fn_80065C7C  pc  none  0x806174C0  0x80065C98
// PORT-ROW: 0x80065C98  tls_native_fn_80065C98  pc  none  0x80615D50  0x80065CB8
// PORT-ROW: 0x80065CB8  tls_native_fn_80065CB8  pc  none  0x80613960  0x80065CD4
// PORT-ROW: 0x80065CD4  tls_native_fn_80065CD4  pc  none  0x80613960  0x80065CF0
// PORT-ROW: 0x80065D40  tls_native_fn_80065D40  pc  none  0x80618400  0x80065D48
// PORT-ROW: 0x80065D5C  tls_native_fn_80065D5C  pc  none  0x80076760  0x80065D74
// PORT-ROW: 0x80065D74  tls_native_fn_80065D74  pc  none  0x80076760  0x80065D84
// PORT-ROW: 0x80065D84  tls_native_fn_80065D84  pc  none  0x80076760  0x80065D94
// PORT-ROW: 0x80065D94  tls_native_fn_80065D94  pc  none  0x80618350  0x80065DA0
// PORT-ROW: 0x80065DA0  tls_native_fn_80065DA0  pc  none  0x80618400  0x80065DA8
// PORT-ROW: 0x80065E94  tls_native_fn_80065E94  pc  none  0x806134E0  0x80065E98
// PORT-ROW: 0x80065E98  tls_native_fn_80065E98  pc  none  0x80612E80  0x80065EA4
// PORT-ROW: 0x80065EA4  tls_native_fn_80065EA4  pc  none  0x80612E80  0x80065EB0
// PORT-ROW: 0x80065EB0  tls_native_fn_80065EB0  pc  none  0x80612E80  0x80065EBC
// PORT-ROW: 0x80065EBC  tls_native_fn_80065EBC  pc  none  0x80612E80  0x80065EC8
// PORT-ROW: 0x80065EEC  tls_native_fn_80065EEC  pc  none  0x80613520  0x80065F04
// PORT-ROW: 0x80065F04  tls_native_fn_80065F04  pc  none  0x80613520  0x80065F1C
// PORT-ROW: 0x80065F1C  tls_native_fn_80065F1C  pc  none  0x80613520  0x80065F34
// PORT-ROW: 0x80065F50  tls_native_fn_80065F50  pc  none  0x80613520  0x80065F68
// PORT-ROW: 0x80065F68  tls_native_fn_80065F68  pc  none  0x80613520  0x80065F80
// PORT-ROW: 0x80065F80  tls_native_fn_80065F80  pc  none  0x80613520  0x80065F98
// PORT-ROW: 0x80065F98  tls_native_fn_80065F98  pc  none  0x800761A8  0x80065FA0
// PORT-ROW: 0x80065FA0  tls_native_fn_80065FA0  pc  none  0x80614790  0x80065FB0
// PORT-ROW: 0x80066064  tls_native_fn_80066064  pc  none  0x80617D50  0x80066078
// PORT-ROW: 0x80066078  tls_native_fn_80066078  pc  none  ret:84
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

u32 tls_native_fn_80065B34(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-80; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -80(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[0]);   /* stw r0,84(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)76, cpu->gpr[31]);   /* stw r31,76(r1) */
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)72, cpu->gpr[30]);   /* stw r30,72(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[29]);   /* stw r29,68(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->gpr[28]);   /* stw r28,64(r1) */
    cpu->gpr[28] = cpu->gpr[4];   /* or r28, r4, r4 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->lr = 0x80065B60u;
    return 0x800761A8u;
}

u32 tls_native_fn_80065B60(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x80065B68u;
    return 0x80615D20u;
}

u32 tls_native_fn_80065B68(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->lr = 0x80065B70u;
    return 0x80613BB0u;
}

u32 tls_native_fn_80065B70(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->lr = 0x80065B78u;
    return 0x806179E0u;
}

u32 tls_native_fn_80065B78(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x80065B90u;
    return 0x80617730u;
}

u32 tls_native_fn_80065B90(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x80065BA0u;
    return 0x806176F0u;
}

u32 tls_native_fn_80065BA0(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->lr = 0x80065BB4u;
    return 0x80617880u;
}

u32 tls_native_fn_80065BB4(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x80065BC8u;
    return 0x80617880u;
}

u32 tls_native_fn_80065BC8(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 15u;   /* li r4,15 */
    cpu->gpr[5] = 8u;   /* li r5,8 */
    cpu->gpr[6] = 10u;   /* li r6,10 */
    cpu->gpr[7] = 15u;   /* li r7,15 */
    cpu->lr = 0x80065BE0u;
    return 0x806173E0u;
}

u32 tls_native_fn_80065BE0(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 7u;   /* li r4,7 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 5u;   /* li r6,5 */
    cpu->gpr[7] = 7u;   /* li r7,7 */
    cpu->lr = 0x80065BF8u;
    return 0x80617420u;
}

u32 tls_native_fn_80065BF8(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x80065C14u;
    return 0x80617460u;
}

u32 tls_native_fn_80065C14(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x80065C30u;
    return 0x806174C0u;
}

u32 tls_native_fn_80065C30(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 15u;   /* li r4,15 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 12u;   /* li r6,12 */
    cpu->gpr[7] = 15u;   /* li r7,15 */
    cpu->lr = 0x80065C48u;
    return 0x806173E0u;
}

u32 tls_native_fn_80065C48(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 7u;   /* li r4,7 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->gpr[7] = 7u;   /* li r7,7 */
    cpu->lr = 0x80065C60u;
    return 0x80617420u;
}

u32 tls_native_fn_80065C60(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x80065C7Cu;
    return 0x80617460u;
}

u32 tls_native_fn_80065C7C(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x80065C98u;
    return 0x806174C0u;
}

u32 tls_native_fn_80065C98(CPUState* cpu) {
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 1u;   /* li r6,1 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[9] = 2u;   /* li r9,2 */
    cpu->lr = 0x80065CB8u;
    return 0x80615D50u;
}

u32 tls_native_fn_80065CB8(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x80065CD4u;
    return 0x80613960u;
}

u32 tls_native_fn_80065CD4(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 5u;   /* li r5,5 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x80065CF0u;
    return 0x80613960u;
}

u32 tls_native_fn_80065D40(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x80065D48u;
    return 0x80618400u;
}

u32 tls_native_fn_80065D5C(CPUState* cpu) {
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r29,-26592(r13) */
    cpu->gpr[4] = 8u;   /* li r4,8 */
    cpu->gpr[30] = mem_read8(cpu, cpu->gpr[31] + (u32)(s32)20);   /* lbz r30,20(r31) */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->lr = 0x80065D74u;
    return 0x80076760u;
}

u32 tls_native_fn_80065D74(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = 9u;   /* li r4,9 */
    cpu->gpr[5] = 2u;   /* li r5,2 */
    cpu->lr = 0x80065D84u;
    return 0x80076760u;
}

u32 tls_native_fn_80065D84(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[5] = cpu->gpr[30];   /* or r5, r30, r30 */
    cpu->gpr[4] = 10u;   /* li r4,10 */
    cpu->lr = 0x80065D94u;
    return 0x80076760u;
}

u32 tls_native_fn_80065D94(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28] + 348u;   /* addi r3,r28,348 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x80065DA0u;
    return 0x80618350u;
}

u32 tls_native_fn_80065DA0(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x80065DA8u;
    return 0x80618400u;
}

u32 tls_native_fn_80065E94(CPUState* cpu) {
    cpu->lr = 0x80065E98u;
    return 0x806134E0u;
}

u32 tls_native_fn_80065E98(CPUState* cpu) {
    cpu->gpr[3] = 9u;   /* li r3,9 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->lr = 0x80065EA4u;
    return 0x80612E80u;
}

u32 tls_native_fn_80065EA4(CPUState* cpu) {
    cpu->gpr[3] = 11u;   /* li r3,11 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->lr = 0x80065EB0u;
    return 0x80612E80u;
}

u32 tls_native_fn_80065EB0(CPUState* cpu) {
    cpu->gpr[3] = 13u;   /* li r3,13 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->lr = 0x80065EBCu;
    return 0x80612E80u;
}

u32 tls_native_fn_80065EBC(CPUState* cpu) {
    cpu->gpr[3] = 14u;   /* li r3,14 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->lr = 0x80065EC8u;
    return 0x80612E80u;
}

u32 tls_native_fn_80065EEC(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 11u;   /* li r4,11 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 5u;   /* li r6,5 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x80065F04u;
    return 0x80613520u;
}

u32 tls_native_fn_80065F04(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 13u;   /* li r4,13 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x80065F1Cu;
    return 0x80613520u;
}

u32 tls_native_fn_80065F1C(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 14u;   /* li r4,14 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x80065F34u;
    return 0x80613520u;
}

u32 tls_native_fn_80065F50(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 11u;   /* li r4,11 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 5u;   /* li r6,5 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x80065F68u;
    return 0x80613520u;
}

u32 tls_native_fn_80065F68(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 13u;   /* li r4,13 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x80065F80u;
    return 0x80613520u;
}

u32 tls_native_fn_80065F80(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 14u;   /* li r4,14 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x80065F98u;
    return 0x80613520u;
}

u32 tls_native_fn_80065F98(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->lr = 0x80065FA0u;
    return 0x800761A8u;
}

u32 tls_native_fn_80065FA0(CPUState* cpu) {
    cpu->gpr[3] = 128u;   /* li r3,128 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->lr = 0x80065FB0u;
    return 0x80614790u;
}

u32 tls_native_fn_80066064(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 4u;   /* li r4,4 */
    cpu->gpr[5] = 5u;   /* li r5,5 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->lr = 0x80066078u;
    return 0x80617D50u;
}

u32 tls_native_fn_80066078(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lwz r0,84(r1) */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)76);   /* lwz r31,76(r1) */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lwz r30,72(r1) */
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r29,68(r1) */
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lwz r28,64(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 80u;   /* addi r1,r1,80 */
    return cpu->lr;   /* blr */
}
