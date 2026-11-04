/* Port of fn_800AAE2C (0x800AAE2C, game_layout.c) - 43 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm`: every instruction rendered through the translator's fixed
 * table, and 6 pieces REFUSED rather than approximated (the staged-int/pool pairs, the branch
 * chains and the prologue/epilogue - see the plan's refusals). Read the bodies, then the gate
 * checks every row (pc, lr, stores byte for byte).
 *
 * A continuation piece is dispatched with r1 AT the frame, so any stw/stfd/stb it makes to
 * r1-relative slots is reproduced and compared (AP-CU 3); the stores it makes through a pointer
 * (r29/r27/...) land in MEM1/MEM2 and are compared too.
 */
// PORT-ROW: 0x800AAE64  tls_native_fn_800AAE64  pc  none  0x806167B0  0x800AAE68
// PORT-ROW: 0x800AAE68  tls_native_fn_800AAE68  pc  none  0x80613BB0  0x800AAE70
// PORT-ROW: 0x800AAE70  tls_native_fn_800AAE70  pc  none  0x80615D20  0x800AAE78
// PORT-ROW: 0x800AAE78  tls_native_fn_800AAE78  pc  none  0x806179E0  0x800AAE80
// PORT-ROW: 0x800AAE80  tls_native_fn_800AAE80  pc  none  0x80617200  0x800AAE88
// PORT-ROW: 0x800AAE88  tls_native_fn_800AAE88  pc  none  0x800763FC  0x800AAE9C
// PORT-ROW: 0x800AAE9C  tls_native_fn_800AAE9C  pc  none  0x80613960  0x800AAEB8
// PORT-ROW: 0x800AB4B0  tls_native_fn_800AB4B0  pc  none  0x80617730  0x800AB4C8
// PORT-ROW: 0x800AB4C8  tls_native_fn_800AB4C8  pc  none  0x80617730  0x800AB4E0
// PORT-ROW: 0x800AB4E0  tls_native_fn_800AB4E0  pc  none  0x80617730  0x800AB4F8
// PORT-ROW: 0x800AB4F8  tls_native_fn_800AB4F8  pc  none  0x806176F0  0x800AB508
// PORT-ROW: 0x800AB508  tls_native_fn_800AB508  pc  none  0x80617650  0x800AB514
// PORT-ROW: 0x800AB514  tls_native_fn_800AB514  pc  none  0x806173E0  0x800AB52C
// PORT-ROW: 0x800AB52C  tls_native_fn_800AB52C  pc  none  0x80617460  0x800AB548
// PORT-ROW: 0x800AB548  tls_native_fn_800AB548  pc  none  0x80617880  0x800AB55C
// PORT-ROW: 0x800AB55C  tls_native_fn_800AB55C  pc  none  0x80617220  0x800AB564
// PORT-ROW: 0x800AB564  tls_native_fn_800AB564  pc  none  0x806176F0  0x800AB574
// PORT-ROW: 0x800AB574  tls_native_fn_800AB574  pc  none  0x80617650  0x800AB580
// PORT-ROW: 0x800AB580  tls_native_fn_800AB580  pc  none  0x806173E0  0x800AB598
// PORT-ROW: 0x800AB598  tls_native_fn_800AB598  pc  none  0x80617460  0x800AB5B4
// PORT-ROW: 0x800AB5B4  tls_native_fn_800AB5B4  pc  none  0x80617880  0x800AB5C8
// PORT-ROW: 0x800AB5C8  tls_native_fn_800AB5C8  pc  none  0x80617220  0x800AB5D0
// PORT-ROW: 0x800AB5D0  tls_native_fn_800AB5D0  pc  none  0x806176F0  0x800AB5E0
// PORT-ROW: 0x800AB5E0  tls_native_fn_800AB5E0  pc  none  0x80617650  0x800AB5EC
// PORT-ROW: 0x800AB5EC  tls_native_fn_800AB5EC  pc  none  0x806173E0  0x800AB604
// PORT-ROW: 0x800AB604  tls_native_fn_800AB604  pc  none  0x80617460  0x800AB620
// PORT-ROW: 0x800AB620  tls_native_fn_800AB620  pc  none  0x80617880  0x800AB634
// PORT-ROW: 0x800AB634  tls_native_fn_800AB634  pc  none  0x80617220  0x800AB63C
// PORT-ROW: 0x800AB63C  tls_native_fn_800AB63C  pc  none  0x80617650  0x800AB648
// PORT-ROW: 0x800AB648  tls_native_fn_800AB648  pc  none  0x806173E0  0x800AB660
// PORT-ROW: 0x800AB660  tls_native_fn_800AB660  pc  none  0x80617460  0x800AB67C
// PORT-ROW: 0x800AB67C  tls_native_fn_800AB67C  pc  none  0x80617880  0x800AB690
// PORT-ROW: 0x800AB690  tls_native_fn_800AB690  pc  none  0x80617220  0x800AB698
// PORT-ROW: 0x800AB698  tls_native_fn_800AB698  pc  none  0x80617D50  0x800AB6AC
// PORT-ROW: 0x800AB6AC  tls_native_fn_800AB6AC  pc  none  0x800BFB70  0x800AB6B4
// PORT-ROW: 0x800AB6B4  tls_native_fn_800AB6B4  pc  none  0x80617730  0x800AB6CC
// PORT-ROW: 0x800AB6CC  tls_native_fn_800AB6CC  pc  none  0x80617730  0x800AB6E4
// PORT-ROW: 0x800AB6E4  tls_native_fn_800AB6E4  pc  none  0x80617730  0x800AB6FC
// PORT-ROW: 0x800AB6FC  tls_native_fn_800AB6FC  pc  none  0x80617730  0x800AB714
// PORT-ROW: 0x800AB714  tls_native_fn_800AB714  pc  none  0x806176F0  0x800AB724
// PORT-ROW: 0x800AB724  tls_native_fn_800AB724  pc  none  0x806176F0  0x800AB734
// PORT-ROW: 0x800AB734  tls_native_fn_800AB734  pc  none  0x806176F0  0x800AB744
// PORT-ROW: 0x800AB744  tls_native_fn_800AB744  pc  none  0x806176F0  0x800AB754
#include <string.h>
#include "cpu/cpu.h"

static f32 tls_f32_of(u32 bits) { f32 v; memcpy(&v, &bits, sizeof(v)); return v; }
static u32 tls_f32_bits(f32 v) { u32 b; memcpy(&b, &v, sizeof(b)); return b; }
static f32 tls_ldf32(CPUState* cpu, u32 ea) { return tls_f32_of(mem_read32(cpu, ea)); }
static void tls_stf32(CPUState* cpu, u32 ea, f32 v) { mem_write32(cpu, ea, tls_f32_bits(v)); }

u32 tls_native_fn_800AAE64(CPUState* cpu) {
    cpu->lr = 0x800AAE68u;
    return 0x806167B0u;
}

u32 tls_native_fn_800AAE68(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800AAE70u;
    return 0x80613BB0u;
}

u32 tls_native_fn_800AAE70(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x800AAE78u;
    return 0x80615D20u;
}

u32 tls_native_fn_800AAE78(CPUState* cpu) {
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->lr = 0x800AAE80u;
    return 0x806179E0u;
}

u32 tls_native_fn_800AAE80(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x800AAE88u;
    return 0x80617200u;
}

u32 tls_native_fn_800AAE88(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + 4294940916u);   /* lwz r4,-26380(r13) */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + 4294940704u);   /* lwz r3,-26592(r13) */
    cpu->gpr[4] = cpu->gpr[4] + 1868u;   /* addi r4,r4,1868 */
    cpu->lr = 0x800AAE9Cu;
    return 0x800763FCu;
}

u32 tls_native_fn_800AAE9C(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800AAEB8u;
    return 0x80613960u;
}

u32 tls_native_fn_800AB4B0(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x800AB4C8u;
    return 0x80617730u;
}

u32 tls_native_fn_800AB4C8(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 1u;   /* li r6,1 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->lr = 0x800AB4E0u;
    return 0x80617730u;
}

u32 tls_native_fn_800AB4E0(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 2u;   /* li r4,2 */
    cpu->gpr[5] = 2u;   /* li r5,2 */
    cpu->gpr[6] = 2u;   /* li r6,2 */
    cpu->gpr[7] = 2u;   /* li r7,2 */
    cpu->lr = 0x800AB4F8u;
    return 0x80617730u;
}

u32 tls_native_fn_800AB4F8(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800AB508u;
    return 0x806176F0u;
}

u32 tls_native_fn_800AB508(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 12u;   /* li r4,12 */
    cpu->lr = 0x800AB514u;
    return 0x80617650u;
}

u32 tls_native_fn_800AB514(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 15u;   /* li r4,15 */
    cpu->gpr[5] = 14u;   /* li r5,14 */
    cpu->gpr[6] = 8u;   /* li r6,8 */
    cpu->gpr[7] = 15u;   /* li r7,15 */
    cpu->lr = 0x800AB52Cu;
    return 0x806173E0u;
}

u32 tls_native_fn_800AB52C(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800AB548u;
    return 0x80617460u;
}

u32 tls_native_fn_800AB548(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800AB55Cu;
    return 0x80617880u;
}

u32 tls_native_fn_800AB55C(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x800AB564u;
    return 0x80617220u;
}

u32 tls_native_fn_800AB564(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800AB574u;
    return 0x806176F0u;
}

u32 tls_native_fn_800AB574(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 13u;   /* li r4,13 */
    cpu->lr = 0x800AB580u;
    return 0x80617650u;
}

u32 tls_native_fn_800AB580(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 15u;   /* li r4,15 */
    cpu->gpr[5] = 14u;   /* li r5,14 */
    cpu->gpr[6] = 8u;   /* li r6,8 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x800AB598u;
    return 0x806173E0u;
}

u32 tls_native_fn_800AB598(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800AB5B4u;
    return 0x80617460u;
}

u32 tls_native_fn_800AB5B4(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800AB5C8u;
    return 0x80617880u;
}

u32 tls_native_fn_800AB5C8(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800AB5D0u;
    return 0x80617220u;
}

u32 tls_native_fn_800AB5D0(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 2u;   /* li r4,2 */
    cpu->gpr[5] = 2u;   /* li r5,2 */
    cpu->lr = 0x800AB5E0u;
    return 0x806176F0u;
}

u32 tls_native_fn_800AB5E0(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 14u;   /* li r4,14 */
    cpu->lr = 0x800AB5ECu;
    return 0x80617650u;
}

u32 tls_native_fn_800AB5EC(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 15u;   /* li r4,15 */
    cpu->gpr[5] = 14u;   /* li r5,14 */
    cpu->gpr[6] = 8u;   /* li r6,8 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x800AB604u;
    return 0x806173E0u;
}

u32 tls_native_fn_800AB604(CPUState* cpu) {
    cpu->gpr[6] = cpu->gpr[31];   /* or r6, r31, r31 */
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800AB620u;
    return 0x80617460u;
}

u32 tls_native_fn_800AB620(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800AB634u;
    return 0x80617880u;
}

u32 tls_native_fn_800AB634(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->lr = 0x800AB63Cu;
    return 0x80617220u;
}

u32 tls_native_fn_800AB63C(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->gpr[4] = 15u;   /* li r4,15 */
    cpu->lr = 0x800AB648u;
    return 0x80617650u;
}

u32 tls_native_fn_800AB648(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->gpr[4] = 14u;   /* li r4,14 */
    cpu->gpr[5] = 15u;   /* li r5,15 */
    cpu->gpr[6] = 15u;   /* li r6,15 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x800AB660u;
    return 0x806173E0u;
}

u32 tls_native_fn_800AB660(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 2u;   /* li r5,2 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800AB67Cu;
    return 0x80617460u;
}

u32 tls_native_fn_800AB67C(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->gpr[4] = 255u;   /* li r4,255 */
    cpu->gpr[5] = 255u;   /* li r5,255 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800AB690u;
    return 0x80617880u;
}

u32 tls_native_fn_800AB690(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->lr = 0x800AB698u;
    return 0x80617220u;
}

u32 tls_native_fn_800AB698(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 4u;   /* li r4,4 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 3u;   /* li r6,3 */
    cpu->lr = 0x800AB6ACu;
    return 0x80617D50u;
}

u32 tls_native_fn_800AB6AC(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + 4294940916u);   /* lwz r3,-26380(r13) */
    cpu->lr = 0x800AB6B4u;
    return 0x800BFB70u;
}

u32 tls_native_fn_800AB6B4(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 2u;   /* li r6,2 */
    cpu->gpr[7] = 3u;   /* li r7,3 */
    cpu->lr = 0x800AB6CCu;
    return 0x80617730u;
}

u32 tls_native_fn_800AB6CC(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 2u;   /* li r6,2 */
    cpu->gpr[7] = 3u;   /* li r7,3 */
    cpu->lr = 0x800AB6E4u;
    return 0x80617730u;
}

u32 tls_native_fn_800AB6E4(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 2u;   /* li r6,2 */
    cpu->gpr[7] = 3u;   /* li r7,3 */
    cpu->lr = 0x800AB6FCu;
    return 0x80617730u;
}

u32 tls_native_fn_800AB6FC(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 2u;   /* li r6,2 */
    cpu->gpr[7] = 3u;   /* li r7,3 */
    cpu->lr = 0x800AB714u;
    return 0x80617730u;
}

u32 tls_native_fn_800AB714(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800AB724u;
    return 0x806176F0u;
}

u32 tls_native_fn_800AB724(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800AB734u;
    return 0x806176F0u;
}

u32 tls_native_fn_800AB734(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800AB744u;
    return 0x806176F0u;
}

u32 tls_native_fn_800AB744(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800AB754u;
    return 0x806176F0u;
}
