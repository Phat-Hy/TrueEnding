/* Port of fn_801370E0 (0x801370E0, 16 B, game_boss_phase.c) - THE CONTINUATION PIECE of
 * fn_801370C8: the pc __ptmf_scall (0x80695B00) returns to. Not a function - the epilogue of one.
 *
 *     nop                    ; the call site's padding slot
 *     lwz r0, 0x14(r1)       ; the lr PIECE 0 saved at entry_sp + 4
 *     mtlr r0
 *     addi r1, r1, 0x10      ; drop the frame
 *     blr                    ; return to fn_801370C8's caller, r3 untouched (the callee's result)
 *
 * `cpu->lr` when the chassis dispatches this pc is the CALLEE's return address (0x801370E0 itself),
 * so the caller's return address has to come from the frame - which is also why this row is a
 * 4-column `pc` row: it ends at a return, so the check maps the oracle's sentinel to "it returned"
 * and compares the pc the body hands back.
 *
 * r3 IS NOT TOUCHED, and that is the function's result: fn_801370C8 returns __ptmf_scall's r3, so a
 * body that wrote r3 here would silently change the result. The store comparison is memory-only for
 * this row (ret_kind 2) because a `pc` row has no result register of its own.
 */
// PORT-ROW: 0x801370E0  tls_native_fn_801370E0  pc  none
#include "cpu/cpu.h"

u32 tls_native_fn_801370E0(CPUState* cpu) {
    const u32 frame = cpu->gpr[1];
    const u32 ret = mem_read32(cpu, frame + 20u);   /* lwz r0, 0x14(r1) */
    cpu->gpr[1] = frame + 16u;                      /* addi r1, r1, 0x10 */
    cpu->lr = ret;                                  /* mtlr r0 */
    return ret;                                     /* blr */
}
