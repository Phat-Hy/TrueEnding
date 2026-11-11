/* Port of fn_80473F50 (0x80473F50, 56 B, game_boss_cocoon_shockwave.c)
 *   ASM: src/game_boss_cocoon_shockwave.c:452
 * atn_LoadHandle_isLoading - true when the load handle at self+0x4 exists and its state byte is
 * 1 or 2. The byte is read twice in the assembly (once per comparison) and the port keeps both
 * reads: a store through an alias would change the second one. Returns 1/0 in r3 either way.
 *
 *   lwz r4, 0x4(r3) ; cmpwi r4,0 ; beq -> 0
 *   lbz r0,0x4(r4) ; li r3,1 ; cmpwi r0,1 ; beqlr
 *   lbz r0,0x4(r4) ; cmpwi r0,2 ; beqlr ; li r3,0
 */
// PORT-ROW: 0x80473F50  tls_native_fn_80473F50  u32  u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"

u32 tls_native_fn_80473F50(CPUState* cpu, u32 self) {
    const u32 h = mem_read32(cpu, self + 0x4u);
    tls_cr0_s32(cpu, (s32)h, 0);               /* cmpwi r4, 0 */
    if (h == 0u) {
        return 0u;
    }
    const u32 st = mem_read8(cpu, h + 0x4u);   /* lbz r0, 0x4(r4) */
    tls_cr0_s32(cpu, (s32)st, 1);              /* cmpwi r0, 1 */
    if (st == 1u) {
        return 1u;
    }
    tls_cr0_s32(cpu, (s32)st, 2);              /* cmpwi r0, 2 */
    if (st == 2u) {
        return 1u;
    }
    return 0u;
}
