/* Port of fn_8046F834 (0x8046F834, 132 B, game_boss_cocoon_laser_aim.c) - binary search of a u32 array
 * for the entry whose field at +0x48 equals the key, with one extra "usable" test on the hit.
 *   ASM: src/game_boss_cocoon_laser_aim.c:1014
 *
 * WHAT IT DOES, read off the assembly (r4 = the table, r5 = the key):
 *
 *     count = tab[0];                          lwz r3, 0x0(r4)
 *     lo = 0;                                  li r7, 0
 *     hi = count - 1;                          subi r8, r3, 0x1
 *     while (lo <= hi) {                       cmpw r7, r8; ble   (SIGNED)
 *         mid = (lo + hi) / 2;                 add r3,r7,r8; srwi r0,r3,31; add r3,r0,r3; srawi r9,r3,1
 *         node = tab[mid + 1];                 extlwi r0,r3,30,1; add r6,r4,r0; lwz r3,0x4(r6)
 *         if (key >  node->0x48) lo = mid + 1;         cmplw r5,r0; ble ...; addi r7,r9,1
 *         else if (key < node->0x48) hi = mid - 1;     bge; subi r8,r9,1
 *         else {
 *             if (node->0x58 != 0 && node->0x4C == 0) return 0;   cmpwi 0/0
 *             return tab[mid + 1];
 *         }
 *     }
 *     return 0;
 *
 * THE MIDPOINT IS COMPUTED WITH THE SIGN-ROUNDED IDIOM, not a shift: `lo + hi` is corrected by its own
 * sign bit (`srwi r0,r3,31; add r3,r0,r3`) so that the later `srawi r9,r3,1` truncates toward zero, and
 * the byte offset comes from `extlwi r0,r3,30,1`. That instruction is `rlwinm r0,r3,1,0,29` - verified
 * against the lifted chunk (build/recomp/generated/chunks/chunk_0282_text1_8046C1C0.c, comment
 * "rlwinm r0, r3, 1, 0, 29") - i.e. (lo+hi+signbit) * 4 with the low two bits cleared, which is the
 * 4-byte array stride: the element searched is tab[mid + 1], so the table is [count][node...] laid out
 * as consecutive u32s. Both the offset arithmetic and the `+0x4` in the load are kept, so the body is
 * exact even if a caller passes a misaligned table.
 *
 * The key comparisons are UNSIGNED (`cmplw`, and the `bge` that follows it), the loop bound comparison is
 * SIGNED (`cmpw`), and the two tests on the hit are signed compares against 0. All three forms are kept.
 *
 * r3 is written (`lwz r3, 0x0(r4)`) before it is ever read, so it is not an input, but the vehicle's
 * cases pass gpr[3+i]: the row takes three arguments and ignores the first. Pure: no stores, no calls,
 * no FP, no MMIO.
 */
// PORT-ROW: 0x8046F834  tls_native_fn_8046F834  u32  u32,u32,u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"

u32 tls_native_fn_8046F834(CPUState* cpu, u32 r3_in, u32 tab, u32 key) {
    const u32 count = mem_read32(cpu, tab + 0u);      /* lwz r3, 0x0(r4)   */
    s32 lo = 0;                                        /* li r7, 0x0        */
    s32 hi = (s32)count - 1;                           /* subi r8, r3, 0x1  */

    (void)r3_in;                                       /* r3 is written first */

    for (;;) {                                         /* cmpw r7, r8; ble */
        tls_cr0_s32(cpu, lo, hi);
        if (!(lo <= hi))
            break;
        const u32 sum     = (u32)lo + (u32)hi;         /* add r3, r7, r8    */
        const u32 rounded = sum + (sum >> 31);          /* srwi r0,r3,31; add r3,r0,r3 */
        const u32 off     = (rounded << 1) & 0xFFFFFFFCu;  /* extlwi r0, r3, 30, 1 */
        const s32 mid     = (s32)rounded >> 1;          /* srawi r9, r3, 1   */
        const u32 slot    = tab + off + 4u;             /* add r6,r4,r0; the load is 0x4(r6) */
        const u32 node    = mem_read32(cpu, slot);      /* lwz r3, 0x4(r6)   */
        const u32 v       = mem_read32(cpu, node + 0x48u);   /* lwz r0, 0x48(r3) */

        tls_cr0_u32(cpu, key, v);                       /* cmplw r5, r0; ble */
        if (key > v) {
            lo = mid + 1;                               /* addi r7, r9, 0x1 */
        } else if (key < v) {                           /* bge lbl_CBC      */
            hi = mid - 1;                               /* subi r8, r9, 0x1 */
        } else {
            const u32 q1 = mem_read32(cpu, node + 0x58u);
            tls_cr0_s32(cpu, (s32)q1, 0);               /* cmpwi r0, 0 */
            if (q1 != 0u) {
                const u32 q2 = mem_read32(cpu, node + 0x4Cu);
                tls_cr0_s32(cpu, (s32)q2, 0);           /* cmpwi r0, 0 */
                if (q2 == 0u)
                    return 0u;
            }
            /* lwz r0,0x4c; cmpwi 0 falls inside the `if (q1 != 0)` above */
            /* li r3, 0x0 was the `return 0u` above */
            return mem_read32(cpu, slot);               /* lwz r3, 0x4(r6)  */
        }
    }

    return 0u;                                          /* li r3, 0x0 */
}
