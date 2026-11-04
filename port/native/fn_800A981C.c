/* Port of layout_drawPane (0x800A981C, game_layout.c) - 34 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm`: every instruction rendered through the translator's fixed
 * table, and 17 pieces REFUSED rather than approximated (the staged-int/pool pairs, the branch
 * chains and the prologue/epilogue - see the plan's refusals). Read the bodies, then the gate
 * checks every row (pc, lr, stores byte for byte).
 *
 * A continuation piece is dispatched with r1 AT the frame, so any stw/stfd/stb it makes to
 * r1-relative slots is reproduced and compared (AP-CU 3); the stores it makes through a pointer
 * (r29/r27/...) land in MEM1/MEM2 and are compared too.
 */
// PORT-ROW: 0x800A9894  tls_native_fn_800A9894  pc  none  0x80075F58  0x800A98AC
// PORT-ROW: 0x800A99B4  tls_native_fn_800A99B4  pc  none  0x806175F0  0x800A99C4
// PORT-ROW: 0x800A99C4  tls_native_fn_800A99C4  pc  none  0x806179E0  0x800A99CC
// PORT-ROW: 0x800A99CC  tls_native_fn_800A99CC  pc  none  0x80615D20  0x800A99D4
// PORT-ROW: 0x800A99D4  tls_native_fn_800A99D4  pc  none  0x80617200  0x800A99DC
// PORT-ROW: 0x800A99DC  tls_native_fn_800A99DC  pc  none  0x80615D50  0x800A99FC
// PORT-ROW: 0x800A99FC  tls_native_fn_800A99FC  pc  none  0x80613BB0  0x800A9A04
// PORT-ROW: 0x800A9A04  tls_native_fn_800A9A04  pc  none  0x80613960  0x800A9A20
// PORT-ROW: 0x800A9A20  tls_native_fn_800A9A20  pc  none  0x80613960  0x800A9A3C
// PORT-ROW: 0x800A9A3C  tls_native_fn_800A9A3C  pc  none  0x80613960  0x800A9A58
// PORT-ROW: 0x800A9A58  tls_native_fn_800A9A58  pc  none  0x80613960  0x800A9A74
// PORT-ROW: 0x800A9A74  tls_native_fn_800A9A74  pc  none  0x80613960  0x800A9A90
// PORT-ROW: 0x800A9B94  tls_native_fn_800A9B94  pc  none  0x80618420  0x800A9BA4
// PORT-ROW: 0x800A9BA4  tls_native_fn_800A9BA4  pc  none  0x80618420  0x800A9BB4
// PORT-ROW: 0x800A9BB4  tls_native_fn_800A9BB4  pc  none  0x80618420  0x800A9BC4
// PORT-ROW: 0x800A9BC4  tls_native_fn_800A9BC4  pc  none  0x80618420  0x800A9BD4
// PORT-ROW: 0x800A9BD4  tls_native_fn_800A9BD4  pc  none  0x80618420  0x800A9BE4
// PORT-ROW: 0x800A9CAC  tls_native_fn_800A9CAC  pc  none  0x80618420  0x800A9CBC
// PORT-ROW: 0x800A9CBC  tls_native_fn_800A9CBC  pc  none  0x80618420  0x800A9CCC
// PORT-ROW: 0x800A9CCC  tls_native_fn_800A9CCC  pc  none  0x80618420  0x800A9CDC
// PORT-ROW: 0x800A9CDC  tls_native_fn_800A9CDC  pc  none  0x80618420  0x800A9CEC
// PORT-ROW: 0x800A9CEC  tls_native_fn_800A9CEC  pc  none  0x80618420  0x800A9CFC
// PORT-ROW: 0x800A9CFC  tls_native_fn_800A9CFC  pc  none  0x800763FC  0x800A9D0C
// PORT-ROW: 0x800A9D0C  tls_native_fn_800A9D0C  pc  none  0x80617730  0x800A9D24
// PORT-ROW: 0x800A9D68  tls_native_fn_800A9D68  pc  none  0x80617650  0x800A9D74
// PORT-ROW: 0x800A9D98  tls_native_fn_800A9D98  pc  none  0x806176F0  0x800A9DA8
// PORT-ROW: 0x800A9DA8  tls_native_fn_800A9DA8  pc  none  0x80617880  0x800A9DBC
// PORT-ROW: 0x800A9DBC  tls_native_fn_800A9DBC  pc  none  0x80617220  0x800A9DC4
// PORT-ROW: 0x800A9DE8  tls_native_fn_800A9DE8  pc  none  0x800BFB70  0x800A9DF0
// PORT-ROW: 0x800A9DF0  tls_native_fn_800A9DF0  pc  none  0x80614CC0  0x800A9E04
// PORT-ROW: 0x800A9E04  tls_native_fn_800A9E04  pc  none  0x80614D30  0x800A9E18
// PORT-ROW: 0x800A9E18  tls_native_fn_800A9E18  pc  none  0x80615560  0x800A9E24
// PORT-ROW: 0x800A9E24  tls_native_fn_800A9E24  pc  none  0x80614190  0x800A9E28
// PORT-ROW: 0x800A9E28  tls_native_fn_800A9E28  pc  none  0x806167B0  0x800A9E2C
#include <string.h>
#include "cpu/cpu.h"

static f32 tls_f32_of(u32 bits) { f32 v; memcpy(&v, &bits, sizeof(v)); return v; }
static u32 tls_f32_bits(f32 v) { u32 b; memcpy(&b, &v, sizeof(b)); return b; }
static f32 tls_ldf32(CPUState* cpu, u32 ea) { return tls_f32_of(mem_read32(cpu, ea)); }
static void tls_stf32(CPUState* cpu, u32 ea, f32 v) { mem_write32(cpu, ea, tls_f32_bits(v)); }

u32 tls_native_fn_800A9894(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + 4294940704u);   /* lwz r3,-26592(r13) */
    cpu->gpr[6] = cpu->gpr[28];   /* or r6, r28, r28 */
    cpu->gpr[7] = cpu->gpr[29];   /* or r7, r29, r29 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800A98ACu;
    return 0x80075F58u;
}

u32 tls_native_fn_800A99B4(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[1] + 8u, cpu->gpr[25]);   /* stw r25,8(r1) */
    cpu->gpr[4] = cpu->gpr[1] + 8u;   /* addi r4,r1,8 */
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800A99C4u;
    return 0x806175F0u;
}

u32 tls_native_fn_800A99C4(CPUState* cpu) {
    cpu->gpr[3] = 5u;   /* li r3,5 */
    cpu->lr = 0x800A99CCu;
    return 0x806179E0u;
}

u32 tls_native_fn_800A99CC(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800A99D4u;
    return 0x80615D20u;
}

u32 tls_native_fn_800A99D4(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x800A99DCu;
    return 0x80617200u;
}

u32 tls_native_fn_800A99DC(CPUState* cpu) {
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 1u;   /* li r6,1 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[9] = 2u;   /* li r9,2 */
    cpu->lr = 0x800A99FCu;
    return 0x80615D50u;
}

u32 tls_native_fn_800A99FC(CPUState* cpu) {
    cpu->gpr[3] = 5u;   /* li r3,5 */
    cpu->lr = 0x800A9A04u;
    return 0x80613BB0u;
}

u32 tls_native_fn_800A9A04(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 30u;   /* li r6,30 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800A9A20u;
    return 0x80613960u;
}

u32 tls_native_fn_800A9A20(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 33u;   /* li r6,33 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800A9A3Cu;
    return 0x80613960u;
}

u32 tls_native_fn_800A9A3C(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 36u;   /* li r6,36 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800A9A58u;
    return 0x80613960u;
}

u32 tls_native_fn_800A9A58(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 39u;   /* li r6,39 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800A9A74u;
    return 0x80613960u;
}

u32 tls_native_fn_800A9A74(CPUState* cpu) {
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 42u;   /* li r6,42 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800A9A90u;
    return 0x80613960u;
}

u32 tls_native_fn_800A9B94(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 592u;   /* addi r3,r1,592 */
    cpu->gpr[4] = 30u;   /* li r4,30 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800A9BA4u;
    return 0x80618420u;
}

u32 tls_native_fn_800A9BA4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 544u;   /* addi r3,r1,544 */
    cpu->gpr[4] = 33u;   /* li r4,33 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800A9BB4u;
    return 0x80618420u;
}

u32 tls_native_fn_800A9BB4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 496u;   /* addi r3,r1,496 */
    cpu->gpr[4] = 36u;   /* li r4,36 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800A9BC4u;
    return 0x80618420u;
}

u32 tls_native_fn_800A9BC4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 448u;   /* addi r3,r1,448 */
    cpu->gpr[4] = 39u;   /* li r4,39 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800A9BD4u;
    return 0x80618420u;
}

u32 tls_native_fn_800A9BD4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 400u;   /* addi r3,r1,400 */
    cpu->gpr[4] = 42u;   /* li r4,42 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800A9BE4u;
    return 0x80618420u;
}

u32 tls_native_fn_800A9CAC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 352u;   /* addi r3,r1,352 */
    cpu->gpr[4] = 30u;   /* li r4,30 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800A9CBCu;
    return 0x80618420u;
}

u32 tls_native_fn_800A9CBC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 304u;   /* addi r3,r1,304 */
    cpu->gpr[4] = 33u;   /* li r4,33 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800A9CCCu;
    return 0x80618420u;
}

u32 tls_native_fn_800A9CCC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 256u;   /* addi r3,r1,256 */
    cpu->gpr[4] = 36u;   /* li r4,36 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800A9CDCu;
    return 0x80618420u;
}

u32 tls_native_fn_800A9CDC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 208u;   /* addi r3,r1,208 */
    cpu->gpr[4] = 39u;   /* li r4,39 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800A9CECu;
    return 0x80618420u;
}

u32 tls_native_fn_800A9CEC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 160u;   /* addi r3,r1,160 */
    cpu->gpr[4] = 42u;   /* li r4,42 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800A9CFCu;
    return 0x80618420u;
}

u32 tls_native_fn_800A9CFC(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + 4294940704u);   /* lwz r3,-26592(r13) */
    cpu->gpr[4] = cpu->gpr[26];   /* or r4, r26, r26 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800A9D0Cu;
    return 0x800763FCu;
}

u32 tls_native_fn_800A9D0C(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 2u;   /* li r6,2 */
    cpu->gpr[7] = 3u;   /* li r7,3 */
    cpu->lr = 0x800A9D24u;
    return 0x80617730u;
}

u32 tls_native_fn_800A9D68(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[25] + 0u);   /* lwz r4,0(r25) */
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->lr = 0x800A9D74u;
    return 0x80617650u;
}

u32 tls_native_fn_800A9D98(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800A9DA8u;
    return 0x806176F0u;
}

u32 tls_native_fn_800A9DA8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[4] = cpu->gpr[26];   /* or r4, r26, r26 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800A9DBCu;
    return 0x80617880u;
}

u32 tls_native_fn_800A9DBC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->lr = 0x800A9DC4u;
    return 0x80617220u;
}

u32 tls_native_fn_800A9DE8(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + 4294940916u);   /* lwz r3,-26380(r13) */
    cpu->lr = 0x800A9DF0u;
    return 0x800BFB70u;
}

u32 tls_native_fn_800A9DF0(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[28] & 0x0000FFFFu;   /* rlwinm r5,r28,0,16,31 */
    cpu->gpr[6] = cpu->gpr[29] & 0x0000FFFFu;   /* rlwinm r6,r29,0,16,31 */
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800A9E04u;
    return 0x80614CC0u;
}

u32 tls_native_fn_800A9E04(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[30];   /* or r5, r30, r30 */
    cpu->gpr[3] = cpu->gpr[28] & 0x0000FFFFu;   /* rlwinm r3,r28,0,16,31 */
    cpu->gpr[4] = cpu->gpr[29] & 0x0000FFFFu;   /* rlwinm r4,r29,0,16,31 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->lr = 0x800A9E18u;
    return 0x80614D30u;
}

u32 tls_native_fn_800A9E18(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800A9E24u;
    return 0x80615560u;
}

u32 tls_native_fn_800A9E24(CPUState* cpu) {
    cpu->lr = 0x800A9E28u;
    return 0x80614190u;
}

u32 tls_native_fn_800A9E28(CPUState* cpu) {
    cpu->lr = 0x800A9E2Cu;
    return 0x806167B0u;
}
