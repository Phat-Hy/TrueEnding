/* Port of fn_800C8278 (0x800C8278, 40 B, game_ik.c)
 *   ASM: src/game_ik.c:1736
 * True only when the counter at +0xA4 is not positive (SIGNED compare) AND the pointer at +0x4 is
 * null. Both tests short-circuit in the assembly in that order, and the port keeps it.
 *
 *   li r4,0 ; lwz r0,0xa4(r3) ; cmpwi r0,0 ; bgt done
 *   lwz r0,0x4(r3) ; cmpwi r0,0 ; bne done ; li r4,1
 * done: mr r3, r4
 */
// PORT-ROW: 0x800C8278  tls_native_fn_800C8278  u32  u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"

u32 tls_native_fn_800C8278(CPUState* cpu, u32 self) {
    const s32 v = (s32)mem_read32(cpu, self + 0xA4u);
    tls_cr0_s32(cpu, v, 0);                     /* cmpwi r0, 0 */
    if (v > 0) {
        return 0u;
    }
    const u32 w = mem_read32(cpu, self + 0x4u);
    tls_cr0_s32(cpu, (s32)w, 0);                /* cmpwi r0, 0 */
    if (w != 0u) {
        return 0u;
    }
    return 1u;
}
