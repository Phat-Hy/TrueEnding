/* Port of fn_80490EA0 (0x80490EA0, 24 B, game_coliseum_enemy.c) - one bit test, then a TAIL CALL.
 *
 *   ASM: src/game_coliseum_enemy.c:516
 *       lwz r0,0x88(r3) ; srwi r0,r0,31 ; cmplwi r0,1 ; beqlr   ; bit 31 set -> return
 *       b hud_updateTargetReticle                                ; else tail call, r3 unchanged
 *
 * `srwi r0,r0,31` is the sign bit as an unsigned value, so the test is "the word is negative".
 * r3 is not touched on either path and lr is untouched on the call path.
 */
// PORT-ROW: 0x80490EA0  tls_native_fn_80490EA0  pc  u32
#include "cpu/cpu.h"

u32 tls_native_fn_80490EA0(CPUState* cpu, u32 self) {
    const u32 sign_bit = mem_read32(cpu, self + 0x88u) >> 31;
    if (sign_bit == 1u)
        return cpu->lr;                              /* beqlr */
    return 0x8009E6ECu;                              /* b hud_updateTargetReticle */
}
