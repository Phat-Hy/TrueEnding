/* Port of entry_callCtors (0x800081C0, 80 B, entry.c)
 *   ASM: src/entry.c:16
 * Finds the 0x28-byte descriptor whose first word equals `id` in the .data table at 0x80775208,
 * whose live entry count is the .sdata word at 0x8087D6C0; returns a pointer to the descriptor, or 0.
 * The count is signed and `ble` guards the loop; the table base is materialised twice in the
 * assembly (once per address) and both reads are of the same constant, so the port uses one.
 *
 *   lwz r0, lbl_8087D6C0 ; lis/addi r4, lbl_80775208@ha/@l ; li r5,0 ; mtctr r0
 *   cmpwi r0,0 ; ble -> 0
 * loop: lwz r0,0(r4) ; cmpw r3,r0 ; bne next
 *       mulli r0,r5,0x28 ; lis/addi r3, lbl_80775208 ; add r3,r3,r0 ; blr
 * next: addi r4,r4,0x28 ; addi r5,r5,1 ; bdnz loop
 */
// PORT-ROW: 0x800081C0  tls_native_fn_800081C0  u32  u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"

u32 tls_native_fn_800081C0(CPUState* cpu, u32 id) {
    const s32 count = (s32)mem_read32(cpu, 0x8087D6C0u);
    tls_cr0_s32(cpu, count, 0);   /* cmpwi r0, 0 */
    if (count <= 0) {
        return 0u;
    }
    for (s32 i = 0; i < count; i++) {
        const u32 entry = 0x80775208u + (u32)i * 0x28u;
        const u32 v = mem_read32(cpu, entry);
        tls_cr0_s32(cpu, (s32)id, (s32)v);   /* cmpw r3, r0 */
        if (v == id) {
            return entry;
        }
    }
    return 0u;
}
