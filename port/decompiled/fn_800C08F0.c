/* Port of fn_800C08F0 (0x800C08F0, 16 B, game_motion.c) - THE CONTINUATION PIECE of the first `bl`
 * caller split. 0x800C08F0 is not a function: it is the pc the CALLEE (0x80617A10) returns to, and
 * the pc the entry piece's `beq` jumps to. The chassis dispatches it exactly as the original chunk
 * did, because the callee's `blr` targets another chunk and `return_dispatch_` has no case for it.
 *
 * WHAT IT DOES, read off the assembly (src/game_motion.c:1846):
 *
 *     lwz r0, 0x14(r1)     ; the lr the entry piece saved (entry_sp + 4)
 *     mtlr r0
 *     addi r1, r1, 0x10    ; drop the frame
 *     blr                  ; return to OUR caller, not to the callee's
 *
 * The two instructions that matter are the load and the return: `cpu->lr` at the moment the chassis
 * dispatches this piece is the CALLEE's return address (0x800C08F0 itself), not the function's, so
 * the body reads the caller's lr out of the frame - exactly where the original put it - and hands it
 * back. That is also why the row is a 4-column `pc` row and not a 6-column one: it ends at a return,
 * so `tls_native_verify_piece` compares the pc it hands back against the pc the ORIGINAL's block
 * ended at (the caller's continuation), with the sentinel mapped to "it returned".
 *
 * CHARGING NOTHING IS EXACT HERE TOO: the original's block at 0x800C08F0 (dispatched after the
 * callee returned) charged 5 cycles at this label and 0 further blocks; the native dispatch replaces
 * that one-for-one, and its own 5 cycles are measured by the oracle and charged back.
 *
 * NOT MODELLED: `mtlr`, i.e. the guest's LR register is set to the value that is returned instead of
 * being left as the callee's. Setting it is what makes the state identical to the original's at the
 * caller's next block, so the body does it.
 */
// PORT-ROW: 0x800C08F0  tls_native_fn_800C08F0  pc  none
#include "cpu/cpu.h"

u32 tls_native_fn_800C08F0(CPUState* cpu) {
    const u32 frame = cpu->gpr[1];
    const u32 ret = mem_read32(cpu, frame + 20u);   /* lwz r0, 0x14(r1) */
    cpu->gpr[1] = frame + 16u;                      /* addi r1, r1, 0x10 */
    cpu->lr = ret;                                  /* mtlr r0 */
    return ret;                                     /* blr */
}
