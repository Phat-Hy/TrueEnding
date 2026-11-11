/* Port of fn_8020F71C (0x8020F71C, 64 B, game_system_timer.c) - the flat-array id lookup: scan a
 * count/base pair for the first 0x60-byte entry whose first word equals the id, and return its
 * address. 20 instructions, one loop, no calls, no stores.
 *
 * WHAT IT DOES, read off the assembly (src/game_system_timer.c:624):
 *
 *   n = *(u32*)(self + 0x0);                       lwz r0, 0(r3)
 *   if ((s32)n <= 0) return 0;                     mtctr r0 ; cmpwi r0, 0 ; ble
 *   for (i = 0; i < n; i++) {                      r5 = i*0x60
 *       base = *(u32*)(self + 0x4);                RELOADED every pass (lwz inside the loop)
 *       if ((s32)*(u32*)(base + i*0x60) == (s32)r4)   lwzx r0, r5, r0 ; cmpw (SIGNED)
 *           return base + i*0x60;                  mr r3, r6
 *   }
 *   return 0;
 *
 * Entries are 0x60 bytes, the key is the first word, the comparison is signed, and the base pointer
 * is re-read from the header on every iteration rather than hoisted - the port keeps that so a
 * header/base that aliases the array behaves identically.
 *
 * ARGS: r3 header {u32 count; u32 base;}, r4 id. RET: u32 - entry address or 0.
 */
// PORT-ROW: 0x8020F71C  tls_native_fn_8020F71C  u32  u32,u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"

u32 tls_native_fn_8020F71C(CPUState* cpu, u32 self, u32 id) {
    const s32 n = (s32)mem_read32(cpu, self); /* lwz r0, 0(r3) */
    tls_cr0_s32(cpu, n, 0);                   /* cmpwi r0, 0 ; ble */
    if (n <= 0)
        return 0u;

    u32 off = 0u; /* li r5, 0 ; addi r5, r5, 0x60 */
    s32 left = n;
    do {
        const u32 base = mem_read32(cpu, self + 0x4u); /* reloaded every pass */
        const u32 kv = mem_read32(cpu, base + off);
        tls_cr0_s32(cpu, (s32)id, (s32)kv);   /* cmpw r4, r0 */
        if ((s32)kv == (s32)id)
            return base + off;
        off += 0x60u;
    } while (--left != 0);
    return 0u;
}
