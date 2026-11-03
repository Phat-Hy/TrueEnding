/* Port of fn_80476170 (0x80476170, 36 B, game_event_cutscene_mgr.c)
 *   ASM: src/game_event_cutscene_mgr.c:375
 * Two-level table lookup through the .sbss global 0x8087EEE0: the object at self+0x4 (NOT
 * null-checked here) holds an index array at +0x80; the entry for `idx` is used as a byte-scaled
 * *8 index into the global table, and the word at +0xE0 of that row is returned.
 *
 *   lwz r3, 0x4(r3)          ; p            (no null check)
 *   slwi r0, r4, 2           ; idx * 4
 *   lwz r4, lbl_8087EEE0     ; table base, read from guest .sbss
 *   lwz r3, 0x80(r3)         ; index array
 *   lwzx r0, r3, r0          ; e = array[idx]
 *   slwi r0, r0, 3           ; e * 8
 *   add r3, r4, r0
 *   lwz r3, 0xe0(r3)         ; row + 0xE0
 */
// PORT-ROW: 0x80476170  tls_native_fn_80476170  u32  u32,u32
#include "cpu/cpu.h"

u32 tls_native_fn_80476170(CPUState* cpu, u32 self, u32 idx) {
    const u32 p = mem_read32(cpu, self + 0x4u);
    const u32 table = mem_read32(cpu, 0x8087EEE0u);
    const u32 arr = mem_read32(cpu, p + 0x80u);
    const u32 e = mem_read32(cpu, arr + idx * 4u);
    return mem_read32(cpu, table + e * 8u + 0xE0u);
}
