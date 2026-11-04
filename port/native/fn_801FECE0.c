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
 */
// PORT-ROW: 0x801FECE0  tls_native_fn_801FECE0  pc  u32,u32  0x801F04FC
#include "cpu/cpu.h"

u32 tls_native_fn_801FECE0(CPUState* cpu, u32 self, u32 key) {
    const u32 count = mem_read32(cpu, self);            /* lwz r0,0(r3) */
    u32 p = mem_read32(cpu, self + 0x8u);               /* lwz r6,8(r3) */
    const u32 end = p + (count << 2);                   /* r3 = r6 + (r0 << 2) */

    while (p != end) {                                  /* cmplw r6,r3; bc 4,2,loop */
        const u32 q = mem_read32(cpu, p);               /* lwz r5,0(r6) */
        if (mem_read32(cpu, q) == key) {                /* lwz r0,0(r5); cmplw r4,r0 */
            cpu->gpr[3] = q + 4u;                       /* addi r3,r5,4 */
            cpu->gpr[4] = 0u;                           /* li r4,0 */
            cpu->gpr[5] = 1u;                           /* li r5,1 */
            return 0x801F04FCu;                         /* b 0x801F04FC */
        }
        p += 4u;                                        /* addi r6,r6,4 */
    }
    return cpu->lr;                                     /* blr */
}
