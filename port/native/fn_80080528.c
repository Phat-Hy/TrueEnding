/* Port of fn_80080528 (0x80080528, 92 B, game_world.c) - the sorted-table byte-key lookup: walks a
 * count-and-pointer pair, comparing a SIGNED BYTE at entry+0x10 against the key, and returns the
 * matching 0x18-byte entry or 0. 27 instructions, one loop, no calls, no stores.
 *
 * WHAT IT DOES, read off the assembly (src/game_world.c:466):
 *
 *   n = *(u8*)(self + 0x4A);                      lbz r0, 0x4a(r3)
 *   if ((s32)n <= 0) return 0;                    mtctr r0 ; cmpwi r0, 0 ; ble
 *   for (i = 0; i < n; i++) {                     r8 counts, r7 = i*0x18
 *       base = *(u32*)(self + 0xC);               RELOADED every pass (alias-safe, as in the asm)
 *       k = (s32)(s8)*(u8*)(base + i*0x18 + 0x10); lbz ; extsb
 *       if (k == (s32)r4) return base + i*0x18;   cmpw ; bne ; mulli 0x18
 *       if (k >  (s32)r4) return 0;               cmpw ; ble  (the table is ascending)
 *   }
 *   return 0;                                     li r3, 0
 *
 * So it is a linear search of an ascending table with an early-out on "past the key", the entries are
 * 0x18 bytes, the key field is a signed byte at +0x10, and the table is { u8 count@0x4A; pad;
 * u32 base@0xC }. Both the element key (`extsb`) and the argument compare are SIGNED.
 *
 * ARGS: r3 self-shaped table header, r4 signed key (arrives as a GPR, compared with cmpw).
 * RET: u32 - entry address, or 0.
 */
// PORT-ROW: 0x80080528  tls_native_fn_80080528  u32  u32,u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"

u32 tls_native_fn_80080528(CPUState* cpu, u32 self, u32 key) {
    const s32 n = (s32)mem_read8(cpu, self + 0x4Au); /* lbz: unsigned load, sign-extended compare */
    tls_cr0_s32(cpu, n, 0);                          /* cmpwi r0, 0 ; ble */
    if (n <= 0)
        return 0u;

    for (s32 i = 0; i < n; i++) {
        const u32 base = mem_read32(cpu, self + 0xCu); /* reloaded every pass */
        const u32 entry = base + (u32)i * 0x18u;
        const s32 k = (s32)(s8)mem_read8(cpu, entry + 0x10u); /* lbz ; extsb */
        tls_cr0_s32(cpu, k, (s32)key);               /* cmpw r0, r4 */
        if (k == (s32)key)
            return entry;
        if (k > (s32)key) /* cmpw ; ble -> continue, otherwise "past the key" */
            return 0u;
    }
    return 0u;
}
