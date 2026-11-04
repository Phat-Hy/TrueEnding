/* Port of fn_800742C8 (0x800742C8, game_sequence.c) - 28 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm`: every instruction rendered through the translator's fixed
 * table, and 10 pieces REFUSED rather than approximated (the staged-int/pool pairs, the branch
 * chains and the prologue/epilogue - see the plan's refusals). Read the bodies, then the gate
 * checks every row (pc, lr, stores byte for byte).
 *
 * A continuation piece is dispatched with r1 AT the frame, so any stw/stfd/stb it makes to
 * r1-relative slots is reproduced and compared (AP-CU 3); the stores it makes through a pointer
 * (r29/r27/...) land in MEM1/MEM2 and are compared too.
 */
// PORT-ROW: 0x800744F8  tls_native_fn_800744F8  pc  none  0x80613960  0x80074514
// PORT-ROW: 0x80074670  tls_native_fn_80074670  pc  none  0x805F89F0  0x80074690
// PORT-ROW: 0x80074690  tls_native_fn_80074690  pc  none  0x805F89F0  0x800746A0
// PORT-ROW: 0x800746A0  tls_native_fn_800746A0  pc  none  0x805F89F0  0x800746B0
// PORT-ROW: 0x800746B0  tls_native_fn_800746B0  pc  none  0x805F89F0  0x800746C0
// PORT-ROW: 0x800746C0  tls_native_fn_800746C0  pc  none  0x80618420  0x800746D0
// PORT-ROW: 0x800746D0  tls_native_fn_800746D0  pc  none  0x80618420  0x800746E0
// PORT-ROW: 0x800746E0  tls_native_fn_800746E0  pc  none  0x80617880  0x800746F4
// PORT-ROW: 0x800746F4  tls_native_fn_800746F4  pc  none  0x806173E0  0x8007470C
// PORT-ROW: 0x8007470C  tls_native_fn_8007470C  pc  none  0x80617460  0x80074728
// PORT-ROW: 0x80074728  tls_native_fn_80074728  pc  none  0x806176F0  0x80074738
// PORT-ROW: 0x80074738  tls_native_fn_80074738  pc  none  0x80617220  0x80074740
// PORT-ROW: 0x80074740  tls_native_fn_80074740  pc  none  0x80617420  0x80074758
// PORT-ROW: 0x80074758  tls_native_fn_80074758  pc  none  0x806174C0  0x80074774
// PORT-ROW: 0x80074774  tls_native_fn_80074774  pc  none  0x80617880  0x80074788
// PORT-ROW: 0x80074788  tls_native_fn_80074788  pc  none  0x806173E0  0x800747A0
// PORT-ROW: 0x800747A0  tls_native_fn_800747A0  pc  none  0x80617460  0x800747BC
// PORT-ROW: 0x800747BC  tls_native_fn_800747BC  pc  none  0x806176F0  0x800747CC
// PORT-ROW: 0x800747CC  tls_native_fn_800747CC  pc  none  0x80617220  0x800747D4
// PORT-ROW: 0x800747D4  tls_native_fn_800747D4  pc  none  0x80617420  0x800747EC
// PORT-ROW: 0x800747EC  tls_native_fn_800747EC  pc  none  0x806174C0  0x80074808
// PORT-ROW: 0x80074808  tls_native_fn_80074808  pc  none  0x80617880  0x8007481C
// PORT-ROW: 0x80074858  tls_native_fn_80074858  pc  none  0x80617460  0x80074874
// PORT-ROW: 0x80074874  tls_native_fn_80074874  pc  none  0x806176F0  0x80074884
// PORT-ROW: 0x80074884  tls_native_fn_80074884  pc  none  0x80617220  0x8007488C
// PORT-ROW: 0x8007488C  tls_native_fn_8007488C  pc  none  0x80617420  0x800748A4
// PORT-ROW: 0x800748A4  tls_native_fn_800748A4  pc  none  0x806174C0  0x800748C0
// PORT-ROW: 0x800748C0  tls_native_fn_800748C0  pc  none  0x80695ED8  0x800748C8
#include <string.h>
#include "cpu/cpu.h"

static f32 tls_f32_of(u32 bits) { f32 v; memcpy(&v, &bits, sizeof(v)); return v; }
static u32 tls_f32_bits(f32 v) { u32 b; memcpy(&b, &v, sizeof(b)); return b; }
static f32 tls_ldf32(CPUState* cpu, u32 ea) { return tls_f32_of(mem_read32(cpu, ea)); }
static void tls_stf32(CPUState* cpu, u32 ea, f32 v) { mem_write32(cpu, ea, tls_f32_bits(v)); }

u32 tls_native_fn_800744F8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
    cpu->gpr[8] = cpu->gpr[23];   /* or r8, r23, r23 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 3u;   /* li r6,3 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x80074514u;
    return 0x80613960u;
}

u32 tls_native_fn_80074670(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + 4294935760u);   /* lfs f0,-31536(r2) */
    cpu->gpr[4] = cpu->gpr[20];   /* or r4, r20, r20 */
    tls_stf32(cpu, cpu->gpr[1] + 276u, (f32)cpu->fpr[0]);   /* stfs f0,276(r1) */
    cpu->gpr[3] = cpu->gpr[1] + 264u;   /* addi r3,r1,264 */
    cpu->gpr[5] = cpu->gpr[1] + 120u;   /* addi r5,r1,120 */
    tls_stf32(cpu, cpu->gpr[1] + 292u, (f32)cpu->fpr[0]);   /* stfs f0,292(r1) */
    tls_stf32(cpu, cpu->gpr[1] + 308u, (f32)cpu->fpr[0]);   /* stfs f0,308(r1) */
    cpu->lr = 0x80074690u;
    return 0x805F89F0u;
}

u32 tls_native_fn_80074690(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[21];   /* or r3, r21, r21 */
    cpu->gpr[4] = cpu->gpr[1] + 120u;   /* addi r4,r1,120 */
    cpu->gpr[5] = cpu->gpr[1] + 216u;   /* addi r5,r1,216 */
    cpu->lr = 0x800746A0u;
    return 0x805F89F0u;
}

u32 tls_native_fn_800746A0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[19] + 880u;   /* addi r3,r19,880 */
    cpu->gpr[4] = cpu->gpr[19] + 468u;   /* addi r4,r19,468 */
    cpu->gpr[5] = cpu->gpr[1] + 72u;   /* addi r5,r1,72 */
    cpu->lr = 0x800746B0u;
    return 0x805F89F0u;
}

u32 tls_native_fn_800746B0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 360u;   /* addi r3,r1,360 */
    cpu->gpr[4] = cpu->gpr[1] + 72u;   /* addi r4,r1,72 */
    cpu->gpr[5] = cpu->gpr[1] + 168u;   /* addi r5,r1,168 */
    cpu->lr = 0x800746C0u;
    return 0x805F89F0u;
}

u32 tls_native_fn_800746C0(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[24];   /* or r4, r24, r24 */
    cpu->gpr[3] = cpu->gpr[1] + 168u;   /* addi r3,r1,168 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800746D0u;
    return 0x80618420u;
}

u32 tls_native_fn_800746D0(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[23];   /* or r4, r23, r23 */
    cpu->gpr[3] = cpu->gpr[1] + 216u;   /* addi r3,r1,216 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800746E0u;
    return 0x80618420u;
}

u32 tls_native_fn_800746E0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = cpu->gpr[26];   /* or r4, r26, r26 */
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800746F4u;
    return 0x80617880u;
}

u32 tls_native_fn_800746F4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = 15u;   /* li r4,15 */
    cpu->gpr[5] = 15u;   /* li r5,15 */
    cpu->gpr[6] = 15u;   /* li r6,15 */
    cpu->gpr[7] = 8u;   /* li r7,8 */
    cpu->lr = 0x8007470Cu;
    return 0x806173E0u;
}

u32 tls_native_fn_8007470C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 1u;   /* li r8,1 */
    cpu->lr = 0x80074728u;
    return 0x80617460u;
}

u32 tls_native_fn_80074728(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80074738u;
    return 0x806176F0u;
}

u32 tls_native_fn_80074738(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->lr = 0x80074740u;
    return 0x80617220u;
}

u32 tls_native_fn_80074740(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = 7u;   /* li r4,7 */
    cpu->gpr[5] = 7u;   /* li r5,7 */
    cpu->gpr[6] = 7u;   /* li r6,7 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x80074758u;
    return 0x80617420u;
}

u32 tls_native_fn_80074758(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x80074774u;
    return 0x806174C0u;
}

u32 tls_native_fn_80074774(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->gpr[4] = cpu->gpr[25];   /* or r4, r25, r25 */
    cpu->gpr[5] = cpu->gpr[27];   /* or r5, r27, r27 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x80074788u;
    return 0x80617880u;
}

u32 tls_native_fn_80074788(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->gpr[4] = 15u;   /* li r4,15 */
    cpu->gpr[5] = 8u;   /* li r5,8 */
    cpu->gpr[6] = 2u;   /* li r6,2 */
    cpu->gpr[7] = 15u;   /* li r7,15 */
    cpu->lr = 0x800747A0u;
    return 0x806173E0u;
}

u32 tls_native_fn_800747A0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 1u;   /* li r8,1 */
    cpu->lr = 0x800747BCu;
    return 0x80617460u;
}

u32 tls_native_fn_800747BC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800747CCu;
    return 0x806176F0u;
}

u32 tls_native_fn_800747CC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->lr = 0x800747D4u;
    return 0x80617220u;
}

u32 tls_native_fn_800747D4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->gpr[4] = 7u;   /* li r4,7 */
    cpu->gpr[5] = 7u;   /* li r5,7 */
    cpu->gpr[6] = 7u;   /* li r6,7 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x800747ECu;
    return 0x80617420u;
}

u32 tls_native_fn_800747EC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x80074808u;
    return 0x806174C0u;
}

u32 tls_native_fn_80074808(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = 255u;   /* li r4,255 */
    cpu->gpr[5] = 255u;   /* li r5,255 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x8007481Cu;
    return 0x80617880u;
}

u32 tls_native_fn_80074858(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x80074874u;
    return 0x80617460u;
}

u32 tls_native_fn_80074874(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80074884u;
    return 0x806176F0u;
}

u32 tls_native_fn_80074884(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->lr = 0x8007488Cu;
    return 0x80617220u;
}

u32 tls_native_fn_8007488C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = 7u;   /* li r4,7 */
    cpu->gpr[5] = 7u;   /* li r5,7 */
    cpu->gpr[6] = 7u;   /* li r6,7 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x800748A4u;
    return 0x80617420u;
}

u32 tls_native_fn_800748A4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800748C0u;
    return 0x806174C0u;
}

u32 tls_native_fn_800748C0(CPUState* cpu) {
    cpu->gpr[11] = cpu->gpr[1] + 496u;   /* addi r11,r1,496 */
    cpu->lr = 0x800748C8u;
    return 0x80695ED8u;
}
