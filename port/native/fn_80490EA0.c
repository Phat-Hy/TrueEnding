/* Port of fn_80490EA0 (0x80490EA0, 24 B, game_coliseum_enemy.c) - one bit test, then a TAIL CALL.
 *
 *   ASM: src/game_coliseum_enemy.c:516
 *       lwz r0,0x88(r3) ; srwi r0,r0,31 ; cmplwi r0,1 ; beqlr   ; bit 31 set -> return
 *       b hud_updateTargetReticle                                ; else tail call, r3 unchanged
 *
 * `srwi r0,r0,31` is the sign bit as an unsigned value, so the test is "the word is negative".
 * r3 is not touched on either path and lr is untouched on the call path.
 *
 * 5c.46 AP-ES: `cmplwi` WRITES CR0 and this body used to omit it - a real defect, not a cosmetic
 * one. It read 0 register disagreements in the accepted gate only because the ambient CR0 happened
 * to equal the computed field on every call there (the caller's previous compare was the same test),
 * and the moment a timeline shift changed that ambient value the row reported 10 966-18 841
 * disagreements with `first=cr` (gate_b88_aq4_2208.log, gate_b89_apes_2218.log.a2) on the same runs
 * whose guest then reached `Seq: Game` at 540/1080. THE ZERO WAS A COINCIDENCE, NOT A MEASUREMENT.
 * The write below is the emitter's own CR0 shape for a compare (tools/port_emit_pieces.py, CMP_MNEMS).
 */
// PORT-ROW: 0x80490EA0  tls_native_fn_80490EA0  pc  u32
#include "cpu/cpu.h"

u32 tls_native_fn_80490EA0(CPUState* cpu, u32 self) {
    const u32 sign_bit = mem_read32(cpu, self + 0x88u) >> 31;
    {   /* cmplwi r0, 1 - CR0 = {LT,GT,EQ,SO}; bits 28..31 of cpu->cr */
        u32 val_a = (u32)(sign_bit);
        u32 val_b = (u32)(1u);
        u32 cr_bits = 0;
        if (val_a < val_b)  cr_bits |= 0x8u;
        if (val_a > val_b)  cr_bits |= 0x4u;
        if (val_a == val_b) cr_bits |= 0x2u;
        cr_bits |= (cpu->xer >> 31) & 1u;
        cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u);
    }
    if (sign_bit == 1u)
        return cpu->lr;                              /* beqlr */
    return 0x8009E6ECu;                              /* b hud_updateTargetReticle */
}
