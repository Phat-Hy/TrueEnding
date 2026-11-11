/* Port of fn_800BDB40 (0x800BDB40, 24 B, game_model.c)
 *   ASM: src/game_model.c:217
 * Stores the incoming id at self+0x2FC and, only when that id is zero, replaces it with the
 * 32-bit value held at the .sbss global 0x8087EFB8 (a default/fallback id). The store happens
 * BEFORE the test, so an aliased id argument is already visible when the fallback is chosen.
 *
 *   stw r4, 0x2fc(r3)        ; unconditional store first
 *   bnelr                    ; id != 0 -> done
 *   lwz r0, lbl_8087EFB8     ; the default, read from guest .sbss
 *   stw r0, 0x2fc(r3)
 */
// PORT-ROW: 0x800BDB40  tls_native_fn_800BDB40  void  u32,u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"

void tls_native_fn_800BDB40(CPUState* cpu, u32 self, u32 id) {
    mem_write32(cpu, self + 0x2FCu, id);
    tls_cr0_s32(cpu, (s32)id, 0);   /* cmpwi r4, 0 */
    if (id != 0u) {
        return;
    }
    mem_write32(cpu, self + 0x2FCu, mem_read32(cpu, 0x8087EFB8u));
}
