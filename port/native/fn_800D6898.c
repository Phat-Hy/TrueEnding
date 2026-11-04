/* Port of fn_800D6898 (0x800D6898, 272 B, game_depth.c) - a FOUR-PIECE split with a very high dispatch
 * weight (406 865 samples in the gate's 3 520 frames). Three calls in a row, then a table search whose
 * result selects one of four in-object arrays.
 *
 *   PIECE 0  0x800D6898  frame + stmw r27..r31; r27=arg4, r31=arg3, r28=arg5; bl 0x80616400
 *   PIECE 1  0x800D68BC  r30 = r3;                       bl 0x80616430
 *   PIECE 2  0x800D68C8  r29 = r3 & 0xFF;                bl 0x806163B0
 *   PIECE 3  0x800D68D4  look r3 up in the 396(r31)-indexed array of r31->count entries;
 *                        if absent, insert it at [self + 396 + 4*(arg5 % count)];
 *                        then return one of four arrays chosen by r30 (the first call's result)
 *                        and r29==0, or 0 when r30-8 <= 2:
 *                            r30 == 6 : r29==0 ? self+idx*16+12   : self+idx*16+268
 *                            otherwise: r29==0 ? self+idx*16+140  : self+idx*16+12
 *
 * The three calls are consecutive (nothing between them), so the pieces are tiny and the split is a
 * clean example of "each piece charges its own guard and nothing else". `divw` by the entry count is
 * the reference's own arithmetic: with r31->count == 0 the ORIGINAL would raise a divide-by-zero, so
 * the body does not invent a guard (the gate never reaches it).
 */
// PORT-ROW: 0x800D6898  tls_native_fn_800D6898  pc  u32,u32,u32  0x80616400  0x800D68BC
// PORT-ROW: 0x800D68BC  tls_native_fn_800D68BC  pc  none  0x80616430  0x800D68C8
// PORT-ROW: 0x800D68C8  tls_native_fn_800D68C8  pc  none  0x806163B0  0x800D68D4
// PORT-ROW: 0x800D68D4  tls_native_fn_800D68D4  pc  none
#include "cpu/cpu.h"

u32 tls_native_fn_800D6898(CPUState* cpu, u32 self, u32 arg4, u32 arg5) {
    const u32 entry_sp = cpu->gpr[1];
    const u32 frame = entry_sp - 32u;
    mem_write32(cpu, frame, entry_sp);                  /* stwu r1,-32(r1) */
    cpu->gpr[1] = frame;
    mem_write32(cpu, frame + 36u, cpu->lr);             /* stw r0,36(r1) */
    for (u32 k = 0; k < 5u; k++)                        /* stmw r27,12(r1) */
        mem_write32(cpu, frame + 12u + k * 4u, cpu->gpr[27u + k]);
    cpu->gpr[27] = arg4;                                /* or r27,r4,r4 */
    cpu->gpr[31] = self;                                /* or r31,r3,r3 */
    cpu->gpr[28] = arg5;                                /* or r28,r5,r5 */
    cpu->gpr[3] = arg4;                                 /* or r3,r27,r27 */
    cpu->lr = 0x800D68BCu;
    return 0x80616400u;
}

u32 tls_native_fn_800D68BC(CPUState* cpu) {
    cpu->gpr[30] = cpu->gpr[3];                         /* or r30,r3,r3 */
    cpu->gpr[3] = cpu->gpr[27];                         /* or r3,r27,r27 */
    cpu->lr = 0x800D68C8u;
    return 0x80616430u;
}

u32 tls_native_fn_800D68C8(CPUState* cpu) {
    cpu->gpr[29] = cpu->gpr[3] & 0xFFu;                 /* rlwinm r29,r3,0,24,31 */
    cpu->gpr[3] = cpu->gpr[27];                         /* or r3,r27,r27 */
    cpu->lr = 0x800D68D4u;
    return 0x806163B0u;
}

u32 tls_native_fn_800D68D4(CPUState* cpu) {
    const u32 frame = cpu->gpr[1];
    const u32 self = cpu->gpr[31];
    const u32 key = cpu->gpr[3];                        /* the third call's result */
    const u32 r30 = cpu->gpr[30];                       /* the first call's result */
    const u32 r29 = cpu->gpr[29];                       /* the second call's low byte */

    const u32 count = mem_read32(cpu, self + 0x8u);     /* lwz r5,8(r31) */
    s32 idx = -1;                                        /* li r6,-1 */
    if ((s32)count > 0) {                                /* cmpwi r5,0; bc 4,1 (ble) */
        for (u32 i = 0; i < count; i++) {                /* mtctr r5 ... bc 16,0 (bdnz) */
            if (mem_read32(cpu, self + 396u + i * 4u) == key) {
                idx = (s32)i;                            /* or r6,r7,r7 */
                break;
            }
        }
    }

    if (idx == -1) {                                     /* cmpwi r6,-1; bc 4,2 */
        /* divw / mullw / subf is a SIGNED remainder; a `%` on u32 would differ whenever arg5 has
         * the top bit set. count == 0 would trap in the original too, so it is not invented here. */
        const u32 rem = (count != 0u)
            ? (u32)((s32)cpu->gpr[28] % (s32)count)
            : 0u;
        mem_write32(cpu, self + 396u + rem * 4u, key);   /* stw r3,396(r4) */
        idx = (s32)rem;
    }

    u32 result = 0u;                                     /* li r3,0 */
    if ((u32)(r30 - 8u) > 2u) {                          /* cmplwi r0,2; bc 4,1 (ble -> 0) */
        const u32 off = (u32)idx << 4;                   /* rlwinm r0,r6,4,0,27 */
        if (r30 == 6u)                                   /* cmpwi r30,6; bc 4,2 */
            result = self + off + (r29 == 0u ? 12u : 268u);
        else
            result = self + off + (r29 == 0u ? 140u : 12u);
    }

    /* Epilogue: lmw r27,12(r1); lwz r0,36(r1); mtlr r0; addi r1,r1,32; blr. */
    for (u32 k = 0; k < 5u; k++)
        cpu->gpr[27u + k] = mem_read32(cpu, frame + 12u + k * 4u);
    cpu->lr = mem_read32(cpu, frame + 36u);
    cpu->gpr[1] = frame + 32u;
    cpu->gpr[3] = result;
    return cpu->lr;
}
