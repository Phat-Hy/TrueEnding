/* Port of thread_findAndNotify (0x801FECE0, 68 B, game_system_thread.c) - a linear search over a
 * pointer array that TAIL CALLS a notifier on the first match, and otherwise just returns.
 *
 * WHAT IT DOES, read off the assembly:
 *
 *     n   = *(u32*)(self);            lwz r0,0(r3)
 *     p   = *(u32*)(self + 8);        lwz r6,8(r3)
 *     end = p + (n << 2);             rlwinm r0,r0,2,0,29 / add r3,r6,r0
 *     while (p != end) {              b test ; cmplw r6,r3 / bc 4,2,loop
 *         q = *(u32*)p;               lwz r5,0(r6)
 *         if (*(u32*)q == key) {      lwz r0,0(r5) / cmplw r4,r0 / bc 4,2,skip
 *             r3 = q + 4; r4 = 0; r5 = 1;
 *             b 0x801F04FC;           the TAIL call - returns to OUR caller
 *         }
 *         p += 4;
 *     }
 *     return;                         blr (r3 is stale here - a `pc` row returns cpu->lr instead)
 *
 * The end pointer is computed once from the count, and the loop tests BEFORE the first iteration (the
 * `b` at 0x801FECF0), so an empty list returns immediately. `cmplw` is UNSIGNED - keep u32 compares.
 *
 * 5c.46 AP-DV: THE SEARCH IS NOW RUN IN THE GUEST'S OWN REGISTERS, NOT IN LOCALS. The body used to
 * keep `p`, `end` and `q` in C locals, so the register comparison reported this row on EVERY call
 * with first=gpr6: r6 is the induction pointer (the original's `lwz r6,8(r3)` / `addi r6,r6,4`),
 * r3 is `end` on the miss exit and `q+4` on the tail path, r5 is the matched element pointer and
 * then 1, r4 is 0 on the tail path, and **CR0** is the LAST compare on the path taken - which is
 * `cmplw r6,r3` (equal) on the miss exit and `cmplw r4,r0` (equal) on the tail path, so it is the
 * EQ bit plus XER's SO in both cases. The loop, its test-first order and the tail call are
 * unchanged, so the guest's path and the charge cannot move.
 */
// PORT-ROW: 0x801FECE0  tls_native_fn_801FECE0  pc  u32,u32  0x801F04FC
#include "cpu/cpu.h"

/* `cmplw`'s CR0, exactly as emitter.c inlines it: LT/GT/EQ from an unsigned compare plus SO from
 * XER bit 0 (the same form AP-DT verified on three rows). */
static void tls_cr0_cmpu(CPUState* cpu, u32 a, u32 b) {
    u32 bits = 0;
    if (a < b) bits |= 0x8u;
    if (a > b) bits |= 0x4u;
    if (a == b) bits |= 0x2u;
    bits |= (cpu->xer >> 31) & 1u;
    cpu->cr = (cpu->cr & ~(0xFu << 28)) | (bits << 28);
}

u32 tls_native_fn_801FECE0(CPUState* cpu, u32 self, u32 key) {
    cpu->gpr[0] = mem_read32(cpu, self);                 /* lwz r0,0(r3) */
    cpu->gpr[6] = mem_read32(cpu, self + 0x8u);          /* lwz r6,8(r3) */
    cpu->gpr[0] = (cpu->gpr[0] << 2) & 0x3FFFFFFFu;      /* rlwinm r0,r0,2,0,29 */
    cpu->gpr[3] = cpu->gpr[6] + cpu->gpr[0];             /* add r3,r6,r0 */
    const u32 end = cpu->gpr[3];

    for (;;) {
        tls_cr0_cmpu(cpu, cpu->gpr[6], end);             /* cmplw r6,r3 (the test) */
        if (cpu->gpr[6] == end) break;                   /* bc 4,2 -> blr */
        cpu->gpr[5] = mem_read32(cpu, cpu->gpr[6]);      /* lwz r5,0(r6) */
        cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5]);      /* lwz r0,0(r5) */
        tls_cr0_cmpu(cpu, key, cpu->gpr[0]);             /* cmplw r4,r0 */
        if (key == cpu->gpr[0]) {                       /* bc 4,2 -> addi r6,r6,4 */
            cpu->gpr[3] = cpu->gpr[5] + 4u;              /* addi r3,r5,4 */
            cpu->gpr[4] = 0u;                            /* li r4,0 */
            cpu->gpr[5] = 1u;                            /* li r5,1 */
            return 0x801F04FCu;                          /* b 0x801F04FC */
        }
        cpu->gpr[6] += 4u;                               /* addi r6,r6,4 */
    }
    return cpu->lr;                                      /* blr */
}
