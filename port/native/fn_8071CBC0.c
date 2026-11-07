/* Port of fn_8071CBC0 (0x8071CBC0, 128 B, game_net_sdk_060.c) - a MIXED row set: one cross-chunk call
 * (the continuation split) and an in-block call inside piece 1 (tls_native_guest_call).
 *
 *   PIECE 0  0x8071CBC0  frame, save r29..r31, r29 = self, then `bl 0x8070A5E0` (another chunk)
 *   PIECE 1  0x8071CBE0  r31 = r29; for (r30 = 0; r30 < 8; r30++, r31 += 16) {
 *                            r3 = r29 + 272; r4 = r30;
 *                            if (fn_8071C4B0(r3, r4) == 0) continue;    <-- IN THE SAME CHUNK
 *                            if (*(s32*)(r31 + 3644) < *(s32*)(r31 + 3640))
 *                                *(u32*)(r31 + 3644) = *(u32*)(r31 + 3644) + 1;
 *                        }  then restore r29..r31 + lr from the frame and return
 *
 * The in-block callee is `fn_8071C4B0` (0x8071C4B0) - already an accepted native row, but the ORIGINAL
 * code is what runs here, because the reference chunk's `bl` was an in-chunk goto: see
 * port/native/manifest.tsv's "THE IN-BLOCK CALL" rule. The call's return value in r3 decides the
 * `continue`, and the two counter words at +3640/+3644 are signed-compared (`cmpw`).
 */
// PORT-ROW: 0x8071CBC0  tls_native_fn_8071CBC0  pc  u32,u32  0x8070A5E0  0x8071CBE0
// PORT-ROW: 0x8071CBE0  tls_native_fn_8071CBE0  pc  none
#include "cpu/cpu.h"
#include "tls_native_decls.h"    /* tls_native_guest_call */

/* `cmpwi`/`cmpw`'s CR0, exactly as emitter.c inlines it (signed LT/GT/EQ plus SO from XER bit 0). */
static void tls_cr0_cmpi(CPUState* cpu, s32 a, s32 b) {
    u32 bits = 0;
    if (a < b) bits |= 0x8u;
    if (a > b) bits |= 0x4u;
    if (a == b) bits |= 0x2u;
    bits |= (cpu->xer >> 31) & 1u;
    cpu->cr = (cpu->cr & ~(0xFu << 28)) | (bits << 28);
}

u32 tls_native_fn_8071CBC0(CPUState* cpu, u32 self, u32 arg4) {
    const u32 entry_sp = cpu->gpr[1];
    const u32 frame = entry_sp - 32u;
    mem_write32(cpu, frame, entry_sp);                  /* stwu r1,-32(r1) */
    cpu->gpr[1] = frame;
    mem_write32(cpu, frame + 36u, cpu->lr);             /* stw r0,36(r1) */
    mem_write32(cpu, frame + 28u, cpu->gpr[31]);        /* stw r31,28(r1) */
    mem_write32(cpu, frame + 24u, cpu->gpr[30]);        /* stw r30,24(r1) */
    mem_write32(cpu, frame + 20u, cpu->gpr[29]);        /* stw r29,20(r1) */
    cpu->gpr[29] = self;                                /* or r29,r3,r3 */

    /* r3 (= self) and r4 pass through untouched: the callee reads them, exactly as the original. */
    cpu->lr = 0x8071CBE0u;
    return 0x8070A5E0u;                                 /* bl 0x8070A5E0 */
}

/* 5c.46 AP-DV: THE LOOP'S ARCHITECTED STATE NOW REACHES THE GUEST. `r31` was a C local and `r30` a
 * C loop counter, and the two `lwz` results plus every compare's CR0 lived in locals - the register
 * comparison reported first=gpr3 (the `addi r3,r29,272` / `lwz r3,3644(r31)` pair) on every call.
 * The exit CR0 is the LAST compare on the path taken, which here is the loop's own `cmpwi r30,8`
 * (equal at the exit), NOT the `cmpw r3,r0` that decides the increment - AP-DU section 3's rule.
 * The loop, its in-block call and the epilogue are unchanged. */
u32 tls_native_fn_8071CBE0(CPUState* cpu) {
    const u32 frame = cpu->gpr[1];                      /* the frame piece 0 built */
    cpu->gpr[31] = cpu->gpr[29];                        /* or r31,r29,r29 */
    cpu->gpr[30] = 0u;                                  /* li r30,0 */
    for (;;) {
        cpu->gpr[4] = cpu->gpr[30];                     /* or r4,r30,r30 */
        cpu->gpr[3] = cpu->gpr[29] + 272u;              /* addi r3,r29,272 */
        tls_native_guest_call(cpu, 0x8071C4B0u);        /* bl 0x8071C4B0 - IN THIS BLOCK */
        tls_cr0_cmpi(cpu, (s32)cpu->gpr[3], 0);         /* cmpwi r3,0 */
        if ((s32)cpu->gpr[3] != 0) {                    /* bc 12,2 (beq) -> skip */
            cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + 3644u); /* lwz r3,3644(r31) */
            cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + 3640u); /* lwz r0,3640(r31) */
            tls_cr0_cmpi(cpu, (s32)cpu->gpr[3], (s32)cpu->gpr[0]);   /* cmpw r3,r0 */
            if ((s32)cpu->gpr[3] < (s32)cpu->gpr[0]) {  /* bc 4,0 (bge) -> skip */
                cpu->gpr[0] = cpu->gpr[3] + 1u;         /* addi r0,r3,1 */
                mem_write32(cpu, cpu->gpr[31] + 3644u, cpu->gpr[0]); /* stw r0,3644(r31) */
            }
        }
        cpu->gpr[30] += 1u;                             /* addi r30,r30,1 */
        cpu->gpr[31] += 16u;                            /* addi r31,r31,16 */
        tls_cr0_cmpi(cpu, (s32)cpu->gpr[30], 8);        /* cmpwi r30,8 */
        if ((s32)cpu->gpr[30] >= 8) break;              /* blt loop */
    }

    /* Epilogue: r31, r30, r29, lr from the frame, then drop it. */
    cpu->gpr[31] = mem_read32(cpu, frame + 28u);
    cpu->gpr[30] = mem_read32(cpu, frame + 24u);
    cpu->gpr[29] = mem_read32(cpu, frame + 20u);
    cpu->lr = mem_read32(cpu, frame + 36u);
    cpu->gpr[1] = frame + 32u;
    return cpu->lr;
}
