/* Port of fn_80477FDC (0x80477FDC, 28 B, game_event_cutscene_cam.c)
 *   ASM: src/game_event_cutscene_cam.c:692
 * Cutscene-camera accessor: the word at +0x60 of the object held at self+0x4, null-checked.
 *
 *   lwz r3, 0x4(r3) ; cmpwi r3,0 ; beq -> 0
 *   lwz r3, 0x60(r3) ; blr
 */
// PORT-ROW: 0x80477FDC  tls_native_fn_80477FDC  u32  u32
#include "cpu/cpu.h"

u32 tls_native_fn_80477FDC(CPUState* cpu, u32 self) {
    const u32 h = mem_read32(cpu, self + 0x4u);
    if (h == 0u) {
        return 0u;
    }
    return mem_read32(cpu, h + 0x60u);
}
