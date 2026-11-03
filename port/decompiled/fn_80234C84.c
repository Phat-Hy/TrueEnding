/* Port of fn_80234C84 (0x80234C84, 84 B, game_res_font.c) - the font ring cursor: it advances two
 * running counters by r3, wraps one of them when it passes a limit, and returns the address of the
 * 0x14-byte slot the cursor pointed at (or 0 when it wrapped). 24 instructions, no loop, no calls.
 *
 * WHAT IT DOES, read off the assembly (src/game_res_font.c:399):
 *
 *   cur = lbl_8087F3AC;  lim = lbl_8087F378;      lwz r0 ; lwz r4      (.sbss globals)
 *   if (cur + r3 >= lim)                          add ; cmpw ; blt (signed!)
 *       lbl_8087F3AC = 0;
 *   end = lbl_8087F3B0;                           the second counter, independent of the first
 *   if (end + r3 >= lim)                          cmpw ; blt
 *       return 0;                                 li r3, 0 ; blr  (no slot, no stores)
 *   slot = lbl_8087F3A8 + cur * 0x14;             lwz r5 ; mulli 0x14
 *   lbl_8087F3AC = cur + r3;                      the stores happen AFTER the slot base is loaded
 *   lbl_8087F3B0 = end + r3;
 *   return slot;
 *
 * So it is a two-phase cursor: the reset of lbl_8087F3AC is a store that can still be reached when
 * the second test bails out (that path returns before re-setting it), the two comparisons are
 * SIGNED (`cmpw`/`blt`, not `cmplw`), and the "+0x14 stride" table is at lbl_8087F3A8.
 *
 * THE GLOBALS ARE GUEST MEMORY (.sbss:0x8087F378/0x8087F3A8/0x8087F3AC/0x8087F3B0), so they are read
 * and written through mem_read32/mem_write32 at those addresses - no host globals, and the addresses
 * are not guessed: they are the ones the instructions carry.
 *
 * ARGS: r3 only. RET: u32 - the slot address, or 0.
 */
// PORT-ROW: 0x80234C84  tls_native_fn_80234C84  u32  u32
#include "cpu/cpu.h"

/* .sbss state: two counters, a limit, and the 0x14-byte-stride table base. */
#define TLS_FONT_LIMIT 0x8087F378u  /* lbl_8087F378 */
#define TLS_FONT_TABLE 0x8087F3A8u  /* lbl_8087F3A8 */
#define TLS_FONT_CUR 0x8087F3ACu    /* lbl_8087F3AC */
#define TLS_FONT_END 0x8087F3B0u    /* lbl_8087F3B0 */

u32 tls_native_fn_80234C84(CPUState* cpu, u32 step) {
    const u32 cur = mem_read32(cpu, TLS_FONT_CUR);
    const u32 limit = mem_read32(cpu, TLS_FONT_LIMIT);

    if (!((s32)(cur + step) < (s32)limit)) /* add ; cmpw ; blt */
        mem_write32(cpu, TLS_FONT_CUR, 0u);

    const u32 end = mem_read32(cpu, TLS_FONT_END);
    const u32 next_end = end + step;
    if (!((s32)next_end < (s32)limit)) /* the second counter is only READ on the bail-out path */
        return 0u;

    const u32 table = mem_read32(cpu, TLS_FONT_TABLE);
    const u32 slot = table + cur * 0x14u; /* mulli 0x14 */
    mem_write32(cpu, TLS_FONT_CUR, cur + step);
    mem_write32(cpu, TLS_FONT_END, next_end);
    return slot;
}
