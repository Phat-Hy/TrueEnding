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

/* 5c.46 AP-DU: THE REGISTERS THE WALK LEAVES BEHIND, and the CR0/CTR of its compares. The register
 * comparison reported this row **533 431 times, first=gpr4** - the body re-derived the table search as
 * a counted C loop with locals and wrote NONE of the architected state the original's loop leaves:
 *
 *     or r4,r31,r31     r4 = self, then `addi r4,r4,4` per FAILED pass (or `add r4,r31,r0` on insert)
 *     lwz r5,8(r31)     r5 = the entry count
 *     li r6,-1          r6 = the found index, or the signed remainder on the insert path
 *     li r7,0           r7 = the failed-pass count (`addi r7,r7,1`)
 *     mtctr r5          CTR = count, and `bdnz` decrements it: at exit CTR = count - (index found at),
 *                       or 0 when the search ran to the end
 *     cmpwi r5,0 / cmplw r3,r0 / cmpwi r6,-1 are compares, and CR0 survives them as the LAST one taken
 *
 * The last compare on every exit path is either `cmplwi r0,2` (the early-out, r30-8 > 2) or
 * `cmpwi r29,0` - `cmpwi r6,-1` is always overwritten by one of those two, which is why only those are
 * reproduced. Same encoding as the chunk (`emitter.c emit_compare_s32/_u32`: LT/GT/EQ plus SO). */
static u32 tls_cmp_bits_s32_(s32 a, s32 b) {
    u32 bits = 0u;
    if (a < b) bits |= 0x8u;
    if (a > b) bits |= 0x4u;
    if (a == b) bits |= 0x2u;
    return bits;
}
static u32 tls_cmp_bits_u32_(u32 a, u32 b) {
    u32 bits = 0u;
    if (a < b) bits |= 0x8u;
    if (a > b) bits |= 0x4u;
    if (a == b) bits |= 0x2u;
    return bits;
}
static void tls_cr0_set_(CPUState* cpu, u32 bits) {
    cpu->cr = (cpu->cr & ~0xF0000000u) | ((bits | (((u32)cpu->xer >> 31) & 1u)) << 28);
}

u32 tls_native_fn_800D68D4(CPUState* cpu) {
    const u32 frame = cpu->gpr[1];
    const u32 self = cpu->gpr[31];
    const u32 key = cpu->gpr[3];                        /* the third call's result */
    const u32 r30 = cpu->gpr[30];                       /* the first call's result */
    const u32 r29 = cpu->gpr[29];                       /* the second call's low byte */

    const u32 count = mem_read32(cpu, self + 0x8u);     /* lwz r5,8(r31) */
    cpu->gpr[5] = count;                                /* AP-DU */
    cpu->gpr[4] = self;                                 /* or r4,r31,r31 */
    cpu->gpr[7] = 0u;                                   /* li r7,0 */
    cpu->ctr = count;                                   /* mtctr r5 */
    s32 found = -1;                                     /* li r6,-1 */
    cpu->gpr[6] = (u32)found;
    tls_cr0_set_(cpu, tls_cmp_bits_s32_((s32)count, 0));   /* cmpwi r5,0 */
    if ((s32)count > 0) {                                /* bc 4,1 (ble) */
        for (u32 i = 0; i < count; i++) {                /* bc 16,0 (bdnz) */
            cpu->gpr[4] = self + i * 4u;                 /* r4 at the test */
            const u32 elem = mem_read32(cpu, self + 396u + i * 4u);   /* lwz r0,396(r4) */
            tls_cr0_set_(cpu, tls_cmp_bits_u32_(key, elem));          /* cmplw r3,r0 */
            if (elem == key) {
                found = (s32)i;                          /* or r6,r7,r7 */
                cpu->gpr[6] = (u32)found;
                cpu->gpr[7] = i;                         /* r7 = the failed-pass count */
                break;
            }
            cpu->gpr[7] = i + 1u;                        /* addi r7,r7,1 */
        }
        if (found < 0) {                                 /* bdnz ran CTR to 0 */
            cpu->gpr[4] = self + count * 4u;             /* the last addi r4,r4,4 */
            cpu->ctr = 0u;
        } else {
            cpu->ctr = count - (u32)found;
        }
    }

    s32 idx = found;
    if (idx == -1) {                                     /* cmpwi r6,-1; bc 4,2 */
        /* divw / mullw / subf is a SIGNED remainder; a `%` on u32 would differ whenever arg5 has
         * the top bit set. count == 0 would trap in the original too, so it is not invented here. */
        const u32 rem = (count != 0u)
            ? (u32)((s32)cpu->gpr[28] % (s32)count)
            : 0u;
        cpu->gpr[6] = rem;                               /* subf r6,r0,r28 */
        cpu->gpr[4] = self + rem * 4u;                   /* rlwinm r0,r6,2 / add r4,r31,r0 */
        mem_write32(cpu, self + 396u + rem * 4u, key);   /* stw r3,396(r4) */
        idx = (s32)rem;
    }

    u32 result = 0u;                                     /* li r3,0 */
    if ((u32)(r30 - 8u) > 2u) {                          /* cmplwi r0,2; bc 4,1 (ble -> 0) */
        /* THE COMPUTE PATH. Its last compare is `cmpwi r29,0` - the four result arms each test r29,
         * and `cmpwi r30,6` sits between the two tests, so r29's compare is what survives. */
        tls_cr0_set_(cpu, tls_cmp_bits_s32_((s32)r29, 0));
        const u32 off = (u32)idx << 4;                   /* rlwinm r0,r6,4,0,27 */
        if (r30 == 6u)                                   /* cmpwi r30,6; bc 4,2 */
            result = self + off + (r29 == 0u ? 12u : 268u);
        else
            result = self + off + (r29 == 0u ? 140u : 12u);
    } else {
        tls_cr0_set_(cpu, tls_cmp_bits_u32_(r30 - 8u, 2u));    /* AP-DU: the early-out's CR0 */
    }

    /* Epilogue: lmw r27,12(r1); lwz r0,36(r1); mtlr r0; addi r1,r1,32; blr. */
    for (u32 k = 0; k < 5u; k++)
        cpu->gpr[27u + k] = mem_read32(cpu, frame + 12u + k * 4u);
    cpu->lr = mem_read32(cpu, frame + 36u);
    cpu->gpr[1] = frame + 32u;
    cpu->gpr[3] = result;
    return cpu->lr;
}
