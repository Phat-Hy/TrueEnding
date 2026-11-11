/* Port of fn_800BC438 (0x800BC438, 48 B, game_mesh.c)
 *   ASM: src/game_mesh.c:1187
 * Repacks the word at self+0 into a display-list-style header: six low bits survive from the
 * current word at self+4, then 23 bits of the handle at self+8 are inserted at bit 6. When the
 * handle is non-zero a second store adds its +0x44 field (low 4 bits) at bit 28. Two stores, the
 * first of which lands even when the handle is null.
 *
 *   lwz r5, 0x8(r3)              ; h
 *   lwz r0, 0x4(r3)              ; v
 *   clrlwi r4, r0, 26            ; v & 0x3F
 *   rlwimi r4, r5, 2, 3, 25      ; bits 6..28 <- h bits 4..26
 *   stw r4, 0x0(r3)
 *   beqlr                        ; h == 0 -> done
 *   lwz r0, 0x44(r5) ; slwi r0,r0,28 ; or r0,r4,r0 ; stw r0, 0x0(r3)
 */
// PORT-ROW: 0x800BC438  tls_native_fn_800BC438  void  u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"

void tls_native_fn_800BC438(CPUState* cpu, u32 self) {
    const u32 h = mem_read32(cpu, self + 0x8u);
    const u32 v = mem_read32(cpu, self + 0x4u);

    u32 word = (v & 0x3Fu) | (((h >> 4) & 0x7FFFFFu) << 6);
    mem_write32(cpu, self, word);
    tls_cr0_s32(cpu, (s32)h, 0);   /* cmpwi r5, 0 */
    if (h == 0u) {
        return;
    }
    word |= (mem_read32(cpu, h + 0x44u) & 0xFu) << 28;
    mem_write32(cpu, self, word);
}
