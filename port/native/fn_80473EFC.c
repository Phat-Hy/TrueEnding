/* Port of fn_80473EFC (0x80473EFC, 28 B, game_boss_cocoon_shockwave.c)
 *   ASM: src/game_boss_cocoon_shockwave.c:413
 * atn_LoadHandle_getStatus - the load handle's state byte. Dereferences the handle at self+0x4
 * (which is a guest pointer, null-checked) and returns its byte at +0x4 zero-extended; returns 0
 * when the handle is not attached.
 *
 *   lwz r3, 0x4(r3) ; cmpwi r3,0 ; beq -> 0
 *   lbz r3, 0x4(r3) ; blr
 */
// PORT-ROW: 0x80473EFC  tls_native_fn_80473EFC  u32  u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"

u32 tls_native_fn_80473EFC(CPUState* cpu, u32 self) {
    const u32 h = mem_read32(cpu, self + 0x4u);
    tls_cr0_s32(cpu, (s32)h, 0);   /* cmpwi r3, 0 */
    if (h == 0u) {
        return 0u;
    }
    return mem_read8(cpu, h + 0x4u);
}
