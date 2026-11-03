/* Port of atn_Anim_evalNode (0x800A05FC, 20 B, game_gauge.c) - a two-level index followed by a TAIL
 * CALL. The callee's argument is computed here and passed in r5; r3 passes through unchanged.
 *
 *   ASM: src/game_gauge.c:511
 *       lwz r7,0x8(r3)      ; r7 = *(node + 8)
 *       slwi r0,r5,2        ; index * 4
 *       lwz r5,0x18(r7)     ; r5 = *(r7 + 0x18)      <- the child array
 *       lwzx r5,r5,r0       ; r5 = array[index]
 *       b atn_Anim_evalNodeTransform
 *
 * Row args are `u32,u32,u32`: the ABI maps them to r3, r4, r5, so r4 is declared as an unused
 * placeholder - an argument list cannot skip a register. r3 is not written (the callee receives the
 * node unchanged) and lr is untouched, so the callee returns to our caller.
 */
// PORT-ROW: 0x800A05FC  tls_native_fn_800A05FC  pc  u32,u32,u32
#include "cpu/cpu.h"

u32 tls_native_fn_800A05FC(CPUState* cpu, u32 node, u32 r4_unused, u32 index) {
    (void)r4_unused;
    const u32 child_array = mem_read32(cpu, mem_read32(cpu, node + 8u) + 0x18u);
    cpu->gpr[5] = mem_read32(cpu, child_array + index * 4u);
    return 0x800A0610u;                              /* b atn_Anim_evalNodeTransform */
}
