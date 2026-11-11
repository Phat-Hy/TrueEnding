/* Port of fn_80232B98 (0x80232B98, 84 B, game_res_sound.c) - walks a singly linked list looking for a
 * node with a matching (u32 key at +0x24, s32 id at +0x28) pair, with -2 acting as "any id".
 *   ASM: src/game_res_sound.c:1635
 *
 * WHAT IT DOES, read off the assembly (r3 = owner, r4 = key, r5 = id):
 *
 *     if (id == -1) return 0;                        cmpwi r5, -0x1; bne
 *     node = *(u32*)(r3 + 0x0C);                     lwz r3, 0xc(r3)
 *     while (node != 0) {                            cmpwi r3, 0x0; bne
 *         if (*(u32*)(node + 0x24) == key) {         lwz r0,0x24(r3); cmplw (UNSIGNED)
 *             if (*(u32*)(node + 0x28) == id) return 1;    cmpw (signed)
 *             if (id == -2) return 1;                cmpwi r5, -0x2
 *         }
 *         node = *(u32*)(node + 4);                  lwz r3, 0x4(r3)
 *     }
 *     return 0;                                      li r3, 0x0
 *
 * The key at +0x24 is compared with `cmplw` (unsigned) and the id at +0x28 with `cmpw` (signed); both
 * are equality tests, so the signedness cannot change the answer - it is noted only so a reviewer does
 * not read the difference as a modelling decision. The id sentinels are -1 ("no search", tested on the
 * queried id before the walk) and -2 ("match any id", tested on the queried id after the exact match
 * fails); the node's own id is never compared against -2.
 *
 * r3 is both an input (the owner) and the result (0/1) - the manifest row returns u32 and the gate
 * compares r3. All three arguments are read before any of them is written.
 */
// PORT-ROW: 0x80232B98  tls_native_fn_80232B98  u32  u32,u32,u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"

u32 tls_native_fn_80232B98(CPUState* cpu, u32 owner, u32 key, u32 id) {
    tls_cr0_s32(cpu, (s32)id, -1);               /* cmpwi r5, -0x1 */
    if (id == 0xFFFFFFFFu)
        return 0u;

    u32 node = mem_read32(cpu, owner + 0x0Cu);   /* lwz r3, 0xc(r3) */
    for (;;) {                                   /* cmpwi r3, 0x0; bne */
        tls_cr0_s32(cpu, (s32)node, 0);
        if (node == 0u)
            break;
        const u32 k2 = mem_read32(cpu, node + 0x24u);
        tls_cr0_u32(cpu, k2, key);                       /* cmplw r0, r4  */
        if (k2 == key) {
            const u32 i2 = mem_read32(cpu, node + 0x28u);
            tls_cr0_s32(cpu, (s32)i2, (s32)id);          /* cmpw  r0, r5  */
            if (i2 == id)
                return 1u;
            tls_cr0_s32(cpu, (s32)id, -2);                   /* cmpwi r5, -0x2 */
            if (id == 0xFFFFFFFEu)
                return 1u;
        }
        node = mem_read32(cpu, node + 0x04u);                /* lwz r3, 0x4(r3) */
    }
    return 0u;                                   /* li r3, 0x0 */
}
