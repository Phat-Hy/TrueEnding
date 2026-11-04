/* Port of seq_bindSlotResource (0x800763FC, 48 B, game_sequence.c) - a SLOT SETTER with a TAIL CALL
 * on one path only (the same shape as the accepted 0x800763C0), so the body returns `cpu->lr` on its
 * two `beqlr` paths and the callee's pc on the third.
 *
 * WHAT IT DOES, read off the assembly:
 *
 *     r0 = *(u32*)(r3 + (r5 << 2) + 0x80)         rlwinm r0,r5,2,0,29 / add r3,r3,r0 / lwz
 *     if (r0 == r4) return;                       cmplw r0,r4 / bclr 12,2   -- and NO STORE
 *     zero = (r4 == 0);                           cmpwi r4,0
 *     *(u32*)(r3 + 0x80) = r4;                    stw r4,0x80(r3)         -- BEFORE the second beqlr
 *     if (zero) return;                           bclr 12,2
 *     r3 = r4; r4 = r5; b 0x806165B0              the tail call (lr untouched, so it returns to OUR
 *                                                 caller - the chassis dispatches it as its own block)
 *
 * TWO ORDER DETAILS THAT A C TRANSLATION MUST KEEP: the "already equal" test happens BEFORE the store
 * (so an equal slot is not rewritten), and the `zero` test is EVALUATED before the store but its
 * BRANCH is taken after it (the store happens either way). Folding those into one `if` changes the
 * store count on the equal path, which the journal would report.
 *
 * This is one of the four tail-only rows AP-CQ left as free wins: one `pc` row, 5th column = the tail
 * target, and the chassis' dispatch of the callee is exactly what the original chunk's cross-chunk
 * `b` did, so the charge is unchanged.
 */
// PORT-ROW: 0x800763FC  tls_native_fn_800763FC  pc  u32,u32,u32  0x806165B0
#include "cpu/cpu.h"

u32 tls_native_fn_800763FC(CPUState* cpu, u32 self, u32 value, u32 slot) {
    const u32 ea = self + (slot << 2);                  /* rlwinm r0,r5,2,0,29; add r3,r3,r0 */

    if (mem_read32(cpu, ea + 0x80u) == value)           /* cmplw r0,r4; bclr 12,2 */
        return cpu->lr;

    const int is_zero = (value == 0u);                  /* cmpwi r4,0 */
    mem_write32(cpu, ea + 0x80u, value);                /* stw r4,0x80(r3) */
    if (is_zero)                                        /* bclr 12,2 */
        return cpu->lr;

    cpu->gpr[3] = value;                                /* or r3,r4,r4 */
    cpu->gpr[4] = slot;                                 /* or r4,r5,r5 */
    return 0x806165B0u;                                 /* b 0x806165B0 */
}
