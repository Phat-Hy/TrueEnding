/* Port of fn_804761CC (0x804761CC, 28 B, game_event_cutscene_mgr.c)
 *   ASM: src/game_event_cutscene_mgr.c:415
 * Cutscene-manager accessor: the word at +0x74 of the object held at self+0x4, null-checked.
 *
 *   lwz r3, 0x4(r3) ; cmpwi r3,0 ; beq -> 0
 *   lwz r3, 0x74(r3) ; blr
 */
// PORT-ROW: 0x804761CC  tls_native_fn_804761CC  u32  u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"

u32 tls_native_fn_804761CC(CPUState* cpu, u32 self) {
    const u32 h = mem_read32(cpu, self + 0x4u);
    tls_cr0_s32(cpu, (s32)h, 0);   /* cmpwi r3, 0 */
    if (h == 0u) {
        return 0u;
    }
    return mem_read32(cpu, h + 0x74u);
}
