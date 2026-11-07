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
 *
 * 5c.46 AP-DV: the third of the three, repaired the same way - `lwz r6` / `addi r7` / `add r3` /
 * `li r4` / `li r5` and the last compare's CR0 were C locals, and the register comparison reported
 * first=gpr6 on every call. Only the register writes changed; the loop and the tail call did not.
 */
// PORT-ROW: 0x801FEDBC  tls_native_fn_801FEDBC  pc  u32,u32,u32  0x801F04FC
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

u32 tls_native_fn_801FEDBC(CPUState* cpu, u32 self, u32 key, u32 index) {
    cpu->gpr[0] = mem_read32(cpu, self + 0x24u);         /* lwz r0,36(r3) */
    cpu->gpr[7] = mem_read32(cpu, self + 0x2Cu);         /* lwz r7,44(r3) */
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
