/* Port of fn_80475DF8 (0x80475DF8, 28 B, game_event_cutscene_mgr.c)
 *   ASM: src/game_event_cutscene_mgr.c:112
 * Cutscene-manager accessor: the word at +0x5C of the object held at self+0x4, null-checked.
 *
 *   lwz r3, 0x4(r3) ; cmpwi r3,0 ; beq -> 0
 *   lwz r3, 0x5c(r3) ; blr
 */
// PORT-ROW: 0x80475DF8  tls_native_fn_80475DF8  u32  u32
#include "cpu/cpu.h"

u32 tls_native_fn_80475DF8(CPUState* cpu, u32 self) {
    const u32 h = mem_read32(cpu, self + 0x4u);
    if (h == 0u) {
        return 0u;
    }
    return mem_read32(cpu, h + 0x5Cu);
}
