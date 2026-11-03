/* Port of fn_80084E0C (0x80084E0C, 56 B, game_field.c)
 *   ASM: src/game_field.c:982
 * Address of the last-record buffer: idx = count-1, the record is {u32 a; u32 b} at arr + idx*8, and
 * the result is the per-slot stride base at self + idx*0x10 + 0x14 plus b * (a << 5). No bounds check
 * in the assembly, so none here.
 *
 *   lwz r5,0xc(r3) ; lwz r4,8(r3) ; subi r6,r5,1
 *   slwi r0,r6,3 ; add r5,r4,r0 ; slwi r4,r6,4
 *   lwz r0,0(r5) ; add r4,r3,r4 ; lwz r3,4(r5) ; slwi r0,r0,5
 *   lwz r4,0x14(r4) ; mullw r0,r3,r0 ; add r3,r4,r0
 */
// PORT-ROW: 0x80084E0C  tls_native_fn_80084E0C  u32  u32
#include "cpu/cpu.h"

u32 tls_native_fn_80084E0C(CPUState* cpu, u32 self) {
    const u32 n = mem_read32(cpu, self + 0xCu);
    const u32 arr = mem_read32(cpu, self + 0x8u);
    const u32 idx = n - 1u;
    const u32 rec = arr + idx * 8u;

    const u32 a = mem_read32(cpu, rec);
    const u32 b = mem_read32(cpu, rec + 0x4u);
    const u32 base = mem_read32(cpu, self + idx * 0x10u + 0x14u);

    return base + b * (a << 5);
}
