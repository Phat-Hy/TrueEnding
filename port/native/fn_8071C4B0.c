/* Port of fn_8071C4B0 (0x8071C4B0, 32 B, game_net_sdk_060.c)
 *   ASM: src/game_net_sdk_060.c:525
 * Row accessor for a fixed-size 8-entry table: index above 7 (SIGNED - `bgt` after `cmpwi`) returns
 * the null pointer, otherwise self + idx*0x38 + 0xB58.
 *
 *   cmpwi r4, 7 ; ble ok ; li r3,0 ; blr
 * ok: mulli r0, r4, 0x38 ; add r3, r3, r0 ; addi r3, r3, 0xb58
 */
// PORT-ROW: 0x8071C4B0  tls_native_fn_8071C4B0  u32  u32,s32
#include "cpu/cpu.h"
#include "tls_native_cr.h"

u32 tls_native_fn_8071C4B0(CPUState* cpu, u32 self, s32 idx) {
    tls_cr0_s32(cpu, idx, 7);   /* cmpwi r4, 7 */
    if ((s32)idx > 7) {
        return 0u;
    }
    return self + idx * 0x38u + 0xB58u;
}
