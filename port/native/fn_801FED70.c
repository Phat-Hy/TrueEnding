/* Port of fn_801FED70 (0x801FED70, 76 B, game_system_thread.c) - the same linear search as its
 * neighbours `thread_findAndNotify` (0x801FECE0) and `thread_findTaskById` (0x801FEDBC), with the
 * count and array at different offsets and an index*8 stride added to the match address before the
 * TAIL CALL.
 *
 *     n   = *(u32*)(self + 0x18);     lwz r0,24(r3)
 *     p   = *(u32*)(self + 0x20);     lwz r7,32(r3)
 *     end = p + (n << 2);             rlwinm r0,r0,2,0,29 / add r3,r7,r0
 *     while (p != end) {              b test ; cmplw r7,r3 / bc 4,2,loop
 *         q = *(u32*)p;               lwz r6,0(r7)
 *         if (*(u32*)q == key) {      lwz r0,0(r6) / cmplw r4,r0 / bc 4,2,skip
 *             r4 = 0;                 li r4,0
 *             r3 = q + (index << 3) + 4;  rlwinm r0,r5,3,0,28 / add r3,r6,r0 / addi r3,r3,4
 *             r5 = 1;                 li r5,1
 *             b 0x801F04FC;           the TAIL call - returns to OUR caller
 *         }
 *         p += 4;
 *     }
 *     return;                         blr
 *
 * `index` (r5) is read for the address BEFORE r5 is overwritten with 1, which is why the body keeps it
 * in a parameter rather than re-reading cpu->gpr[5] after the store.
 */
// PORT-ROW: 0x801FED70  tls_native_fn_801FED70  pc  u32,u32,u32  0x801F04FC
#include "cpu/cpu.h"

u32 tls_native_fn_801FED70(CPUState* cpu, u32 self, u32 key, u32 index) {
    const u32 count = mem_read32(cpu, self + 0x18u);     /* lwz r0,24(r3) */
    u32 p = mem_read32(cpu, self + 0x20u);               /* lwz r7,32(r3) */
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
