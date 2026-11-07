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
 *
 * 5c.46 AP-DV: AND THE SEARCH RUNS IN THE GUEST'S OWN REGISTERS. Every `lwz r6` / `addi r7` / `add r3`
 * / `li r4` / `li r5` and the CR0 of the last compare were C locals; the register comparison reported
 * first=gpr6 on every call. r7 is the induction pointer, r6 the element pointer, r3 is `end` on the
 * miss exit and the computed address on the tail path, and CR0 is `cmplw r7,r3` (equal) or
 * `cmplw r4,r0` (equal), i.e. EQ plus XER's SO. Unchanged: the loop, its test-first order, the tail.
 */
// PORT-ROW: 0x801FED70  tls_native_fn_801FED70  pc  u32,u32,u32  0x801F04FC
#include "cpu/cpu.h"

/* `cmplw`'s CR0, exactly as emitter.c inlines it (LT/GT/EQ from an unsigned compare, SO from XER). */
static void tls_cr0_cmpu(CPUState* cpu, u32 a, u32 b) {
    u32 bits = 0;
    if (a < b) bits |= 0x8u;
    if (a > b) bits |= 0x4u;
    if (a == b) bits |= 0x2u;
    bits |= (cpu->xer >> 31) & 1u;
    cpu->cr = (cpu->cr & ~(0xFu << 28)) | (bits << 28);
}

u32 tls_native_fn_801FED70(CPUState* cpu, u32 self, u32 key, u32 index) {
    cpu->gpr[0] = mem_read32(cpu, self + 0x18u);         /* lwz r0,24(r3) */
    cpu->gpr[7] = mem_read32(cpu, self + 0x20u);         /* lwz r7,32(r3) */
    cpu->gpr[0] = (cpu->gpr[0] << 2) & 0x3FFFFFFFu;      /* rlwinm r0,r0,2,0,29 */
    cpu->gpr[3] = cpu->gpr[7] + cpu->gpr[0];             /* add r3,r7,r0 */
    const u32 end = cpu->gpr[3];

    for (;;) {
        tls_cr0_cmpu(cpu, cpu->gpr[7], end);             /* cmplw r7,r3 (the test) */
        if (cpu->gpr[7] == end) break;                   /* bc 4,2 -> blr */
        cpu->gpr[6] = mem_read32(cpu, cpu->gpr[7]);      /* lwz r6,0(r7) */
        cpu->gpr[0] = mem_read32(cpu, cpu->gpr[6]);      /* lwz r0,0(r6) */
        tls_cr0_cmpu(cpu, key, cpu->gpr[0]);             /* cmplw r4,r0 */
        if (key == cpu->gpr[0]) {                       /* bc 4,2 -> addi r7,r7,4 */
            cpu->gpr[0] = (index << 3) & 0xFFFFFFF8u;    /* rlwinm r0,r5,3,0,28 */
            cpu->gpr[4] = 0u;                            /* li r4,0 */
            cpu->gpr[3] = cpu->gpr[6] + cpu->gpr[0];     /* add r3,r6,r0 */
            cpu->gpr[5] = 1u;                            /* li r5,1 */
            cpu->gpr[3] += 4u;                           /* addi r3,r3,4 */
            return 0x801F04FCu;                          /* b 0x801F04FC */
        }
        cpu->gpr[7] += 4u;                               /* addi r7,r7,4 */
    }
    return cpu->lr;                                      /* blr */
}
