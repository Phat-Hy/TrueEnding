/* Port of fn_800DEEDC (0x800DEEDC, 40 B, game_water.c)
 *   ASM: src/game_water.c:1650
 * Bit test in a per-index word array at self + idx*4 + 0x3C28: returns 1 when bit `bit` is set, 0
 * otherwise. The assembly computes `(word & mask) - mask` and tests it with cntlzw>>5, which is
 * exactly "was the masked term zero"; the port says that directly.
 *
 *   slwi r0, r4, 2 ; add r3, r3, r0 ; lwz r0, 0x3c28(r3)
 *   li r4, 1 ; slw r3, r4, r5 ; and r0, r3, r0 ; subf r0, r3, r0
 *   cntlzw r0, r0 ; srwi r3, r0, 5
 */
// PORT-ROW: 0x800DEEDC  tls_native_fn_800DEEDC  u32  u32,u32,u32
#include "cpu/cpu.h"

u32 tls_native_fn_800DEEDC(CPUState* cpu, u32 self, u32 idx, u32 bit) {
    const u32 mask = 1u << (bit & 31u);   /* the guest shifts mod 32; C must not be UB */
    const u32 word = mem_read32(cpu, self + idx * 4u + 0x3C28u);
    return ((word & mask) - mask) == 0u ? 1u : 0u;
}
