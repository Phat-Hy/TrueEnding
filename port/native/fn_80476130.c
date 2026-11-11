/* Port of fn_80476130 (0x80476130, 28 B, game_event_cutscene_mgr.c)
 *   ASM: src/game_event_cutscene_mgr.c:347
 * Cutscene-manager accessor: the pointer at self+0x4 is null-checked, then the word at +0x6C of
 * that object is returned (0 when the manager is not attached). Same shape as the +0x5C / +0x60 /
 * +0x70 / +0x74 accessors fn_80475DF8 / fn_80477FDC / fn_804761E8 / fn_804761CC.
 *
 *   lwz r3, 0x4(r3) ; cmpwi r3,0 ; beq -> 0
 *   lwz r3, 0x6c(r3) ; blr
 */
// PORT-ROW: 0x80476130  tls_native_fn_80476130  u32  u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"

u32 tls_native_fn_80476130(CPUState* cpu, u32 self) {
    const u32 h = mem_read32(cpu, self + 0x4u);
    tls_cr0_s32(cpu, (s32)h, 0);   /* cmpwi r3, 0 */
    if (h == 0u) {
        return 0u;
    }
    return mem_read32(cpu, h + 0x6Cu);
}
