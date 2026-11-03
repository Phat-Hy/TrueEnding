/* Port of compass_findWaypointIndex (0x800928B0, 92 B, game_compass.c)
 *   ASM: src/game_compass.c:1753
 * Linear search of a waypoint node's child array for a u32 key at element +0x14, returning the
 * element index or -1. The node is self + slot*0x18 + 0x16C; a null node yields -1 immediately and a
 * non-positive count (signed `ble`) yields -1 after the loop. Same shape as the accepted
 * fn_800A05AC, different fields.
 *
 *   mulli r0,r5,0x18 ; add r3,r3,r0 ; lwz r6,0x16c(r3) ; cmpwi r6,0 ; bne go ; li r3,-1 ; blr
 * go: lwz r0,0x44(r6) ; li r3,0 ; li r7,0 ; mtctr r0 ; cmpwi r0,0 ; ble -> -1
 * loop: lwz r5,0x48(r6) ; lwzx r5,r5,r7 ; lwz r0,0x14(r5) ; cmplw r4,r0 ; beqlr
 *       addi r7,r7,4 ; addi r3,r3,1 ; bdnz loop
 *       li r3,-1
 */
// PORT-ROW: 0x800928B0  tls_native_fn_800928B0  s32  u32,u32,u32
#include "cpu/cpu.h"

s32 tls_native_fn_800928B0(CPUState* cpu, u32 self, u32 key, u32 slot) {
    const u32 node = mem_read32(cpu, self + slot * 0x18u + 0x16Cu);
    if (node == 0u) {
        return -1;
    }
    const s32 count = (s32)mem_read32(cpu, node + 0x44u);
    if (count <= 0) {
        return -1;
    }
    for (s32 i = 0; i < count; i++) {
        const u32 arr = mem_read32(cpu, node + 0x48u);
        const u32 elem = mem_read32(cpu, arr + (u32)i * 4u);
        if (key == mem_read32(cpu, elem + 0x14u)) {
            return i;
        }
    }
    return -1;
}
