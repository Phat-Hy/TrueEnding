/* Port of thread_findTaskById (0x801FEDBC, 76 B, game_system_thread.c) - the third of the three
 * thread-list searches (with 0x801FECE0 and 0x801FED70): a count, a pointer array, a key compare on
 * each element's first word, and a TAIL CALL to the notifier on a match.
 *
 *     n   = *(u32*)(self + 0x24);     lwz r0,36(r3)
 *     p   = *(u32*)(self + 0x2C);     lwz r7,44(r3)
 *     end = p + (n << 2);             rlwinm r0,r0,2,0,29 / add r3,r7,r0
 *     while (p != end) {              b test ; cmplw r7,r3 / bc 4,2,loop
 *         q = *(u32*)p;               lwz r6,0(r7)
 *         if (*(u32*)q == key) {      lwz r0,0(r6) / cmplw r4,r0 / bc 4,2,skip
 *             r4 = 0;
 *             r3 = q + (index << 3) + 4;  rlwinm r0,r5,3,0,28 / add r3,r6,r0 / addi r3,r3,4
 *             r5 = 1;
 *             b 0x801F04FC;           the TAIL call - returns to OUR caller
 *         }
 *         p += 4;
 *     }
 *     return;                         blr
 */
// PORT-ROW: 0x801FEDBC  tls_native_fn_801FEDBC  pc  u32,u32,u32  0x801F04FC
#include "cpu/cpu.h"

u32 tls_native_fn_801FEDBC(CPUState* cpu, u32 self, u32 key, u32 index) {
    const u32 count = mem_read32(cpu, self + 0x24u);     /* lwz r0,36(r3) */
    u32 p = mem_read32(cpu, self + 0x2Cu);               /* lwz r7,44(r3) */
    const u32 end = p + (count << 2);                    /* r3 = r7 + (r0 << 2) */

    while (p != end) {                                   /* cmplw r7,r3; bc 4,2,loop */
        const u32 q = mem_read32(cpu, p);                /* lwz r6,0(r7) */
        if (mem_read32(cpu, q) == key) {                 /* lwz r0,0(r6); cmplw r4,r0 */
            cpu->gpr[4] = 0u;                            /* li r4,0 */
            cpu->gpr[3] = q + (index << 3) + 4u;         /* rlwinm + add + addi */
            cpu->gpr[5] = 1u;                            /* li r5,1 */
            return 0x801F04FCu;                          /* b 0x801F04FC */
        }
        p += 4u;                                         /* addi r7,r7,4 */
    }
    return cpu->lr;                                      /* blr */
}
