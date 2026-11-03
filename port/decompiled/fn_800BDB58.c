/* Port of fn_800BDB58 (0x800BDB58, 112 B, game_model.c)
 *   ASM: src/game_model.c:228
 * model_updateBoneTransforms - pushes a record onto the per-bone free list. It only acts when the
 * bone slot word at self + slot*4 is non-zero, then takes the next record from the +0xF8 / +0xF0
 * ring (+0xF8 advances by 0x10 and wraps to 0 through +0xF0 when it would pass +0xF4), writes
 * {id, f32 value, link} into it, links it at the slot's +0x50 list head and bumps the +0xA0 counter.
 *
 *   slwi r7,r5,2 ; lwzx r0,r3,r7 ; cmpwi r0,0 ; beqlr
 *   lwz r6,0xf8(r3) ; lwz r0,0xf4(r3) ; addi r5,r6,0x10 ; cmpw r5,r0 ; ble take
 *   li r5,0 ; b test ; take: lwz r0,0xf0(r3) ; stw r5,0xf8(r3) ; add r5,r0,r6
 * test: cmpwi r5,0 ; beqlr
 *   stw r4,0(r5) ; li r0,0 ; add r4,r3,r7 ; stfs f1,4(r5) ; stw r0,8(r5)
 *   lwz r0,0x50(r4) ; stw r0,8(r5) ; stw r5,0x50(r4)
 *   lwz r3,0xa0(r4) ; addi r0,r3,1 ; stw r0,0xa0(r4)
 *
 * The float is stored as its raw 32-bit pattern through mem_write32 (host-side union, not a cast of
 * a guest address).
 */
// PORT-ROW: 0x800BDB58  tls_native_fn_800BDB58  void  u32,u32,u32,f32
#include "cpu/cpu.h"

void tls_native_fn_800BDB58(CPUState* cpu, u32 self, u32 id, u32 slot, f32 value) {
    const u32 slot_ea = self + slot * 4u;
    if (mem_read32(cpu, slot_ea) == 0u) {
        return;
    }

    const u32 next = mem_read32(cpu, self + 0xF8u);
    u32 rec;
    if ((s32)(next + 0x10u) <= (s32)mem_read32(cpu, self + 0xF4u)) {
        rec = mem_read32(cpu, self + 0xF0u) + next;   /* +0xF0 read before the +0xF8 store */
        mem_write32(cpu, self + 0xF8u, next + 0x10u);
    } else {
        rec = 0u;
    }
    if (rec == 0u) {
        return;
    }

    union { f32 f; u32 u; } bits;
    bits.f = value;

    mem_write32(cpu, rec + 0x0u, id);
    mem_write32(cpu, rec + 0x4u, bits.u);
    mem_write32(cpu, rec + 0x8u, 0u);
    mem_write32(cpu, rec + 0x8u, mem_read32(cpu, slot_ea + 0x50u));
    mem_write32(cpu, slot_ea + 0x50u, rec);
    mem_write32(cpu, slot_ea + 0xA0u, mem_read32(cpu, slot_ea + 0xA0u) + 1u);
}
