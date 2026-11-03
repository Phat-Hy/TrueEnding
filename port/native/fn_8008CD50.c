/* Port of atn_Matrix_concat (0x8008CD50, 16 B, game_minimap.c) - the first CALL of the port: a TAIL
 * CALL, and the cheapest possible shape for one.
 *
 *   ASM: src/game_minimap.c:454
 *       mr r0, r3            ; r0 = dst
 *       mr r3, r5            ; r3 = b
 *       mr r5, r0            ; r5 = dst
 *       b  PSMTXConcat       ; tail call, lr untouched
 *
 * So the call is `PSMTXConcat(b, a, dst)` - the two matrix arguments are SWAPPED relative to
 * atn_Matrix_concat's own signature, i.e. dst = b x a, not a x b. That swap is the whole function.
 *
 * WHY IT NEEDS NO CONTINUATION. A tail call is the one call shape that needs no piece boundary: the
 * callee's result is the caller's result and the caller has no code after the call, so the native
 * body just sets the callee's argument registers and hands over the callee's pc. The manifest row's
 * return kind is `pc`, and the generated case does exactly what the original chunk's cross-chunk `b`
 * does:
 *
 *     ctx->gpr[3] = b; ctx->gpr[4] = a; ctx->gpr[5] = dst;
 *     return 0x805F89F0u;      ->  case: ctx->pc = 0x805F89F0; return 1;
 *
 * lr is NOT touched, so when PSMTXConcat returns it returns to whatever called
 * atn_Matrix_concat - identical to the original, and the chassis counts the callee's blocks and
 * cycles itself (nothing is charged for them).
 *
 * The oracle (tls_native_probe) stops at the function's chunk boundary, which is where this `b`
 * leaves the chunk, so the charge measured here is only the four `mr`s - the callee is dispatched
 * and counted by the chassis in both paths. Verified by the batch gate: references unchanged, zero
 * [NativeCheck].
 */
// PORT-ROW: 0x8008CD50  tls_native_fn_8008CD50  pc  u32,u32,u32
#include "cpu/cpu.h"

u32 tls_native_fn_8008CD50(CPUState* cpu, u32 dst, u32 a, u32 b) {
    /* The three `mr`s, in the assembly's order (r0 is the only scratch register it uses). */
    cpu->gpr[3] = b;
    cpu->gpr[4] = a;
    cpu->gpr[5] = dst;
    return 0x805F89F0u;   /* PSMTXConcat */
}
