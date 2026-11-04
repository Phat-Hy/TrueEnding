/* Port of 0x800BFB54 (game_motion.c) - THE LAST PIECE of motion_updateFogAdj's split: the epilogue,
 * dispatched after 0x806180B0 returns.
 *
 *     lwz r0, 0x54(r1)     ; the lr PIECE 0 saved (entry_sp + 4)
 *     lwz r31, 0x4C(r1)
 *     lwz r30, 0x48(r1)
 *     lwz r29, 0x44(r1)
 *     mtlr r0
 *     addi r1, r1, 0x50    ; drop the 80-byte frame
 *     blr                  ; return to motion_updateFogAdj's caller
 *
 * r3 is `void` in the original and is left alone, so this row is a 4-column `pc` row: it ends at a
 * return, and `tls_native_verify_piece` checks the pc it hands back against the pc the original's
 * block ended at. `cpu->lr` here is the CALLEE's return address (0x800BFB54), so the caller's return
 * address has to come out of the frame - exactly where PIECE 0 put it.
 */
// PORT-ROW: 0x800BFB54  tls_native_fn_800BFB54  pc  none
#include "cpu/cpu.h"

u32 tls_native_fn_800BFB54(CPUState* cpu) {
    const u32 frame = cpu->gpr[1];
    const u32 ret = mem_read32(cpu, frame + 84u);   /* lwz r0, 0x54(r1) */
    cpu->gpr[31] = mem_read32(cpu, frame + 76u);
    cpu->gpr[30] = mem_read32(cpu, frame + 72u);
    cpu->gpr[29] = mem_read32(cpu, frame + 68u);
    cpu->gpr[0] = ret;
    cpu->gpr[1] = frame + 80u;                      /* addi r1, r1, 0x50 */
    cpu->lr = ret;                                  /* mtlr r0 */
    return ret;                                     /* blr */
}
