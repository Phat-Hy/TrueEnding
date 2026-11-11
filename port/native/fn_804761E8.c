/* Port of fn_804761E8 (0x804761E8, 28 B, game_event_cutscene_mgr.c)
 *   ASM: src/game_event_cutscene_mgr.c:428
 * Cutscene-manager accessor: the word at +0x70 of the object held at self+0x4, null-checked.
 *
 *   lwz r3, 0x4(r3) ; cmpwi r3,0 ; beq -> 0
 *   lwz r3, 0x70(r3) ; blr
 */
// PORT-ROW: 0x804761E8  tls_native_fn_804761E8  u32  u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"

u32 tls_native_fn_804761E8(CPUState* cpu, u32 self) {
    const u32 h = mem_read32(cpu, self + 0x4u);
    tls_cr0_s32(cpu, (s32)h, 0);   /* cmpwi r3, 0 */
    if (h == 0u) {
        return 0u;
    }
    return mem_read32(cpu, h + 0x70u);
}
