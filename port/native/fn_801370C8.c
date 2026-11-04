/* Port of fn_801370C8 (0x801370C8, 44 B, game_boss_phase.c) - THE ENTRY PIECE of a `bl` caller with
 * a continuation, and the first split whose CALL PATH IS UNCONDITIONAL (so the continuation row is
 * dispatched on every call, not only on a branch the content happens to take).
 *
 *   PIECE 0  0x801370C8 (this file)  frame + argument setup for __ptmf_scall, then the call
 *   PIECE 1  0x801370E0              nop; restore lr; drop the frame; return
 *
 * WHAT IT DOES, read off the assembly:
 *
 *     stwu r1, -0x10(r1)                 ; frame; the caller's linkage area is at entry_sp + 4
 *     mflr r0 / stw r0, 0x14(r1)         ; save lr for PIECE 1
 *     or   r12, r3, r3                   ; THE "this" POINTER of the pointer-to-member-function
 *                                        ; calling convention: __ptmf_scall (0x80695B00) is entered
 *                                        ; with r12 = this and r3 = the member-function pointer.
 *                                        ; This is why the copy is NOT dead code.
 *     lwz  r3, 0xC(r3)                   ; r3 = self->field_0xC, the PMF word
 *     bl   0x80695B00                    ; __ptmf_scall: calls through the PMF, returns r3
 *     (PIECE 1) nop / lwz r0,0x14(r1) / mtlr r0 / addi r1,r1,0x10 / blr
 *
 * The function's value is whatever __ptmf_scall returns in r3, and PIECE 1 does not touch r3 - so
 * the two pieces together are the original: the callee's r3 survives the epilogue untouched.
 *
 * WHY r12 IS SET IN THE BODY AND NOT ONLY PASSED AS AN ARGUMENT: the vehicle's argument list is a
 * prefix of r3.., and r12 is not part of it. The callee reads r12 (it is the PMF ABI's this), so the
 * body writes cpu->gpr[12] directly - the same way the generated chunk does for `or r12, r3, r3`.
 *
 * CHARGING. Nothing: the entry block was one dispatch (this piece replaces it 1:1 and the oracle
 * charges back its 6 cycles), the callee's dispatches are the chassis's, and the continuation's own
 * block (0x801370E0, 6 cycles) is replaced by PIECE 1's dispatch. The run's [NativeCharge] total is
 * therefore unchanged by these two rows - which is the acceptance criterion AP-CQ states.
 */
// PORT-ROW: 0x801370C8  tls_native_fn_801370C8  pc  u32  0x80695B00  0x801370E0
#include "cpu/cpu.h"

u32 tls_native_fn_801370C8(CPUState* cpu, u32 self) {
    /* stwu r1, -0x10(r1): store the OLD r1 at the new frame, then move r1. */
    const u32 caller_sp = cpu->gpr[1];
    const u32 frame = caller_sp - 16u;
    mem_write32(cpu, frame, caller_sp);
    cpu->gpr[1] = frame;

    /* mflr r0; stw r0, 0x14(r1) -> entry_sp + 4, where PIECE 1 looks for it. */
    mem_write32(cpu, frame + 20u, cpu->lr);

    /* or r12, r3, r3 - the PMF ABI's `this`, then lwz r3, 0xC(r3) - the PMF word. */
    cpu->gpr[12] = self;
    cpu->gpr[3] = mem_read32(cpu, self + 12u);

    /* bl 0x80695B00 - the callee returns through the continuation, and the chassis dispatches it. */
    cpu->lr = 0x801370E0u;
    return 0x80695B00u;
}
