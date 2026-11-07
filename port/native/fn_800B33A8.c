/* Port of fn_800B33A8 (0x800B33A8, 172 B, game_draw_2d.c) - EIGHT PIECES, seven cross-chunk calls in a
 * row and a 14-instruction epilogue: the best rows-per-body ratio in the queue (43 instructions of
 * code produce 8 manifest rows, because every call is a separate dispatch in the original too).
 *
 *   PIECE 0  0x800B33A8  frame (16 B), save r31/r30; r30 = arg3; r31 = *(u32*)(r13 - 26592);
 *                        r3 = r31;                                  bl 0x80071E04
 *   PIECE 1  0x800B33CC  r4 = *(u32*)(r13 - 26380) + 396; r3 = r31; bl 0x80071D68
 *   PIECE 2  0x800B33DC  r3 = r31; r4 = 6;  r5 = 0;               bl 0x80076760
 *   PIECE 3  0x800B33EC  r3 = r31; r4 = 8;  r5 = 1;               bl 0x80076760
 *   PIECE 4  0x800B33FC  r3 = r31; r4 = 9;  r5 = 2;               bl 0x80076760
 *   PIECE 5  0x800B340C  r3 = r31; r4 = 10; r5 = 1;               bl 0x80076760
 *   PIECE 6  0x800B341C  r3 = r31;                                bl 0x800761A8
 *   PIECE 7  0x800B3424  *(u32*)(*(u32*)(r13-26380) + 2388) = *(u32*)(r30+20) & 1;
 *                        *(u32*)(r30 + 24) = 0;  restore r31/r30/lr, drop the frame, blr
 *
 * r13 is the small-data base (like r2 in other units), so it is read through cpu->gpr[13] - the body
 * never assumes a host-side address. Each piece runs ONE call and hands the callee over, so every
 * piece charges 0 blocks and the chassis dispatches exactly what the original chunk did: this is the
 * plainest possible demonstration of AP-CQ's split, at eight rows for one afternoon of reading.
 */
// PORT-ROW: 0x800B33A8  tls_native_fn_800B33A8  pc  u32  0x80071E04  0x800B33CC
// PORT-ROW: 0x800B33CC  tls_native_fn_800B33CC  pc  none  0x80071D68  0x800B33DC
// PORT-ROW: 0x800B33DC  tls_native_fn_800B33DC  pc  none  0x80076760  0x800B33EC
// PORT-ROW: 0x800B33EC  tls_native_fn_800B33EC  pc  none  0x80076760  0x800B33FC
// PORT-ROW: 0x800B33FC  tls_native_fn_800B33FC  pc  none  0x80076760  0x800B340C
// PORT-ROW: 0x800B340C  tls_native_fn_800B340C  pc  none  0x80076760  0x800B341C
// PORT-ROW: 0x800B341C  tls_native_fn_800B341C  pc  none  0x800761A8  0x800B3424
// PORT-ROW: 0x800B3424  tls_native_fn_800B3424  pc  none
#include "cpu/cpu.h"

u32 tls_native_fn_800B33A8(CPUState* cpu, u32 self) {
    const u32 entry_sp = cpu->gpr[1];
    const u32 frame = entry_sp - 16u;
    mem_write32(cpu, frame, entry_sp);                  /* stwu r1,-16(r1) */
    cpu->gpr[1] = frame;
    mem_write32(cpu, frame + 20u, cpu->lr);             /* mflr r0; stw r0,20(r1) */
    mem_write32(cpu, frame + 12u, cpu->gpr[31]);        /* stw r31,12(r1) */
    mem_write32(cpu, frame + 8u, cpu->gpr[30]);         /* stw r30,8(r1) */
    cpu->gpr[30] = self;                                /* or r30,r3,r3 */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[13] - 26592u);   /* lwz r31,-26592(r13) */
    cpu->gpr[3] = cpu->gpr[31];                         /* or r3,r31,r31 */
    cpu->lr = 0x800B33CCu;
    return 0x80071E04u;
}

u32 tls_native_fn_800B33CC(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] - 26380u) + 396u;   /* lwz r4,-26380(r13) ; addi */
    cpu->gpr[3] = cpu->gpr[31];
    cpu->lr = 0x800B33DCu;
    return 0x80071D68u;
}

u32 tls_native_fn_800B33DC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];
    cpu->gpr[4] = 6u;
    cpu->gpr[5] = 0u;
    cpu->lr = 0x800B33ECu;
    return 0x80076760u;
}

u32 tls_native_fn_800B33EC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];
    cpu->gpr[4] = 8u;
    cpu->gpr[5] = 1u;
    cpu->lr = 0x800B33FCu;
    return 0x80076760u;
}

u32 tls_native_fn_800B33FC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];
    cpu->gpr[4] = 9u;
    cpu->gpr[5] = 2u;
    cpu->lr = 0x800B340Cu;
    return 0x80076760u;
}

u32 tls_native_fn_800B340C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];
    cpu->gpr[4] = 10u;
    cpu->gpr[5] = 1u;
    cpu->lr = 0x800B341Cu;
    return 0x80076760u;
}

u32 tls_native_fn_800B341C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];
    cpu->lr = 0x800B3424u;
    return 0x800761A8u;
}

/* 5c.46 AP-DV: THE THREE REGISTERS THE FOLD DROPPED. `lwz r3,-26380(r13)` and
 * `rlwinm r4,r4,0,31,31` were C locals (`table`, `flags`), so r3 and r4 never reached the guest -
 * the register comparison reported first=gpr3 (r3 = the table pointer) with gpr4 behind it. The
 * rlwinm has no record bit, so CR0 is not written here. */
u32 tls_native_fn_800B3424(CPUState* cpu) {
    const u32 frame = cpu->gpr[1];
    const u32 self = cpu->gpr[30];                      /* r30, set by piece 0 */

    cpu->gpr[4] = mem_read32(cpu, self + 20u);           /* lwz r4,20(r30) */
    cpu->gpr[0] = 0u;                                    /* li r0,0 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] - 26380u);/* lwz r3,-26380(r13) */
    cpu->gpr[4] &= 1u;                                   /* rlwinm r4,r4,0,31,31 */
    mem_write32(cpu, cpu->gpr[3] + 2388u, cpu->gpr[4]);  /* stw r4,2388(r3) */
    mem_write32(cpu, self + 24u, cpu->gpr[0]);           /* stw r0,24(r30) */

    cpu->gpr[31] = mem_read32(cpu, frame + 12u);         /* lwz r31,12(r1) */
    cpu->gpr[30] = mem_read32(cpu, frame + 8u);          /* lwz r30,8(r1) */
    cpu->lr = mem_read32(cpu, frame + 20u);              /* lwz r0,20(r1); mtlr r0 */
    cpu->gpr[1] = frame + 16u;                           /* addi r1,r1,16 */
    return cpu->lr;                                      /* blr */
}
