/* Port of fn_800AB774 (0x800AB774, game_pane.c) - 29 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm`: every instruction rendered through the translator's fixed
 * table, and 21 pieces REFUSED rather than approximated (the staged-int/pool pairs, the branch
 * chains and the prologue/epilogue - see the plan's refusals). Read the bodies, then the gate
 * checks every row (pc, lr, stores byte for byte).
 *
 * A continuation piece is dispatched with r1 AT the frame, so any stw/stfd/stb it makes to
 * r1-relative slots is reproduced and compared (AP-CU 3); the stores it makes through a pointer
 * (r29/r27/...) land in MEM1/MEM2 and are compared too.
 */
// PORT-ROW: 0x800AB7F8  tls_native_fn_800AB7F8  pc  none  0x80075F58  0x800AB810
// PORT-ROW: 0x800AB948  tls_native_fn_800AB948  pc  none  0x806175F0  0x800AB958
// PORT-ROW: 0x800AB958  tls_native_fn_800AB958  pc  none  0x806179E0  0x800AB960
// PORT-ROW: 0x800AB960  tls_native_fn_800AB960  pc  none  0x80615D20  0x800AB968
// PORT-ROW: 0x800AB968  tls_native_fn_800AB968  pc  none  0x80617200  0x800AB970
// PORT-ROW: 0x800AB970  tls_native_fn_800AB970  pc  none  0x80615D50  0x800AB990
// PORT-ROW: 0x800AB990  tls_native_fn_800AB990  pc  none  0x80613BB0  0x800AB998
// PORT-ROW: 0x800AB998  tls_native_fn_800AB998  pc  none  0x80613960  0x800AB9B4
// PORT-ROW: 0x800AB9B4  tls_native_fn_800AB9B4  pc  none  0x80613960  0x800AB9D0
// PORT-ROW: 0x800AB9D0  tls_native_fn_800AB9D0  pc  none  0x80613960  0x800AB9EC
// PORT-ROW: 0x800AB9EC  tls_native_fn_800AB9EC  pc  none  0x80613960  0x800ABA08
// PORT-ROW: 0x800ABA08  tls_native_fn_800ABA08  pc  none  0x80613960  0x800ABA24
// PORT-ROW: 0x800ABBCC  tls_native_fn_800ABBCC  pc  none  0x80618420  0x800ABBDC
// PORT-ROW: 0x800ABBDC  tls_native_fn_800ABBDC  pc  none  0x80618420  0x800ABBEC
// PORT-ROW: 0x800ABBEC  tls_native_fn_800ABBEC  pc  none  0x80618420  0x800ABBFC
// PORT-ROW: 0x800ABBFC  tls_native_fn_800ABBFC  pc  none  0x80618420  0x800ABC0C
// PORT-ROW: 0x800ABC0C  tls_native_fn_800ABC0C  pc  none  0x80618420  0x800ABC1C
// PORT-ROW: 0x800ABC1C  tls_native_fn_800ABC1C  pc  none  0x800763FC  0x800ABC2C
// PORT-ROW: 0x800ABC2C  tls_native_fn_800ABC2C  pc  none  0x80617730  0x800ABC44
// PORT-ROW: 0x800ABC88  tls_native_fn_800ABC88  pc  none  0x80617650  0x800ABC94
// PORT-ROW: 0x800ABCB8  tls_native_fn_800ABCB8  pc  none  0x806176F0  0x800ABCC8
// PORT-ROW: 0x800ABCC8  tls_native_fn_800ABCC8  pc  none  0x80617880  0x800ABCDC
// PORT-ROW: 0x800ABCDC  tls_native_fn_800ABCDC  pc  none  0x80617220  0x800ABCE4
// PORT-ROW: 0x800ABD08  tls_native_fn_800ABD08  pc  none  0x800BFB70  0x800ABD10
// PORT-ROW: 0x800ABD10  tls_native_fn_800ABD10  pc  none  0x80614CC0  0x800ABD24
// PORT-ROW: 0x800ABD24  tls_native_fn_800ABD24  pc  none  0x80614D30  0x800ABD38
// PORT-ROW: 0x800ABD38  tls_native_fn_800ABD38  pc  none  0x80615560  0x800ABD44
// PORT-ROW: 0x800ABD44  tls_native_fn_800ABD44  pc  none  0x80614190  0x800ABD48
// PORT-ROW: 0x800ABD48  tls_native_fn_800ABD48  pc  none  0x806167B0  0x800ABD4C
#include <string.h>
#include "cpu/cpu.h"

static f32 tls_f32_of(u32 bits) { f32 v; memcpy(&v, &bits, sizeof(v)); return v; }
static u32 tls_f32_bits(f32 v) { u32 b; memcpy(&b, &v, sizeof(b)); return b; }
static f32 tls_ldf32(CPUState* cpu, u32 ea) { return tls_f32_of(mem_read32(cpu, ea)); }
static void tls_stf32(CPUState* cpu, u32 ea, f32 v) { mem_write32(cpu, ea, tls_f32_bits(v)); }

u32 tls_native_fn_800AB7F8(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + 4294940704u);   /* lwz r3,-26592(r13) */
    cpu->gpr[6] = cpu->gpr[29];   /* or r6, r29, r29 */
    cpu->gpr[7] = cpu->gpr[30];   /* or r7, r30, r30 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800AB810u;
    return 0x80075F58u;
}

u32 tls_native_fn_800AB948(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[1] + 8u, cpu->gpr[26]);   /* stw r26,8(r1) */
    cpu->gpr[4] = cpu->gpr[1] + 8u;   /* addi r4,r1,8 */
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800AB958u;
    return 0x806175F0u;
}

u32 tls_native_fn_800AB958(CPUState* cpu) {
    cpu->gpr[3] = 5u;   /* li r3,5 */
    cpu->lr = 0x800AB960u;
    return 0x806179E0u;
}

u32 tls_native_fn_800AB960(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800AB968u;
    return 0x80615D20u;
}

u32 tls_native_fn_800AB968(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x800AB970u;
    return 0x80617200u;
}

u32 tls_native_fn_800AB970(CPUState* cpu) {
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 1u;   /* li r6,1 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[9] = 2u;   /* li r9,2 */
    cpu->lr = 0x800AB990u;
    return 0x80615D50u;
}

u32 tls_native_fn_800AB990(CPUState* cpu) {
    cpu->gpr[3] = 5u;   /* li r3,5 */
    cpu->lr = 0x800AB998u;
    return 0x80613BB0u;
}

u32 tls_native_fn_800AB998(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 30u;   /* li r6,30 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800AB9B4u;
    return 0x80613960u;
}

u32 tls_native_fn_800AB9B4(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 33u;   /* li r6,33 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800AB9D0u;
    return 0x80613960u;
}

u32 tls_native_fn_800AB9D0(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 36u;   /* li r6,36 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800AB9ECu;
    return 0x80613960u;
}

u32 tls_native_fn_800AB9EC(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 39u;   /* li r6,39 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800ABA08u;
    return 0x80613960u;
}

u32 tls_native_fn_800ABA08(CPUState* cpu) {
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 42u;   /* li r6,42 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800ABA24u;
    return 0x80613960u;
}

u32 tls_native_fn_800ABBCC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 264u;   /* addi r3,r1,264 */
    cpu->gpr[4] = 30u;   /* li r4,30 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800ABBDCu;
    return 0x80618420u;
}

u32 tls_native_fn_800ABBDC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 216u;   /* addi r3,r1,216 */
    cpu->gpr[4] = 33u;   /* li r4,33 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800ABBECu;
    return 0x80618420u;
}

u32 tls_native_fn_800ABBEC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 168u;   /* addi r3,r1,168 */
    cpu->gpr[4] = 36u;   /* li r4,36 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800ABBFCu;
    return 0x80618420u;
}

u32 tls_native_fn_800ABBFC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 120u;   /* addi r3,r1,120 */
    cpu->gpr[4] = 39u;   /* li r4,39 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800ABC0Cu;
    return 0x80618420u;
}

u32 tls_native_fn_800ABC0C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 72u;   /* addi r3,r1,72 */
    cpu->gpr[4] = 42u;   /* li r4,42 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800ABC1Cu;
    return 0x80618420u;
}

u32 tls_native_fn_800ABC1C(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + 4294940704u);   /* lwz r3,-26592(r13) */
    cpu->gpr[4] = cpu->gpr[27];   /* or r4, r27, r27 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800ABC2Cu;
    return 0x800763FCu;
}

u32 tls_native_fn_800ABC2C(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 2u;   /* li r6,2 */
    cpu->gpr[7] = 3u;   /* li r7,3 */
    cpu->lr = 0x800ABC44u;
    return 0x80617730u;
}

u32 tls_native_fn_800ABC88(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[26] + 0u);   /* lwz r4,0(r26) */
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
    cpu->lr = 0x800ABC94u;
    return 0x80617650u;
}

u32 tls_native_fn_800ABCB8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800ABCC8u;
    return 0x806176F0u;
}

u32 tls_native_fn_800ABCC8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
    cpu->gpr[4] = cpu->gpr[27];   /* or r4, r27, r27 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800ABCDCu;
    return 0x80617880u;
}

u32 tls_native_fn_800ABCDC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
    cpu->lr = 0x800ABCE4u;
    return 0x80617220u;
}

u32 tls_native_fn_800ABD08(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + 4294940916u);   /* lwz r3,-26380(r13) */
    cpu->lr = 0x800ABD10u;
    return 0x800BFB70u;
}

u32 tls_native_fn_800ABD10(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[29] & 0x0000FFFFu;   /* rlwinm r5,r29,0,16,31 */
    cpu->gpr[6] = cpu->gpr[30] & 0x0000FFFFu;   /* rlwinm r6,r30,0,16,31 */
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800ABD24u;
    return 0x80614CC0u;
}

u32 tls_native_fn_800ABD24(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[31];   /* or r5, r31, r31 */
    cpu->gpr[3] = cpu->gpr[29] & 0x0000FFFFu;   /* rlwinm r3,r29,0,16,31 */
    cpu->gpr[4] = cpu->gpr[30] & 0x0000FFFFu;   /* rlwinm r4,r30,0,16,31 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->lr = 0x800ABD38u;
    return 0x80614D30u;
}

u32 tls_native_fn_800ABD38(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800ABD44u;
    return 0x80615560u;
}

u32 tls_native_fn_800ABD44(CPUState* cpu) {
    cpu->lr = 0x800ABD48u;
    return 0x80614190u;
}

u32 tls_native_fn_800ABD48(CPUState* cpu) {
    cpu->lr = 0x800ABD4Cu;
    return 0x806167B0u;
}
