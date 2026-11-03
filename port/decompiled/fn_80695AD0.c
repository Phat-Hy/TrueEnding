/* Port of fn_80695AD0 (0x80695AD0, 48 B, runtime.c)
 *   ASM: src/runtime.c:627
 * vec3_isNonZero - true when any of the three 32-bit words of the vector at `v` is non-zero. All
 * three loads happen before the tests in the assembly (three separate CR fields), so the port reads
 * all three first; nothing is stored, so aliasing cannot matter.
 *
 *   lwz r5,0(r3) ; lwz r6,4(r3) ; lwz r7,8(r3) ; li r3,1
 *   cmpwi r5,0 / cmpwi cr6,r6,0 / cmpwi cr7,r7,0
 *   bnelr / bnelr cr6 / bnelr cr7 ; li r3,0
 */
// PORT-ROW: 0x80695AD0  tls_native_fn_80695AD0  u32  u32
#include "cpu/cpu.h"

u32 tls_native_fn_80695AD0(CPUState* cpu, u32 v) {
    const u32 x = mem_read32(cpu, v);
    const u32 y = mem_read32(cpu, v + 0x4u);
    const u32 z = mem_read32(cpu, v + 0x8u);

    if (x != 0u) {
        return 1u;
    }
    if (y != 0u) {
        return 1u;
    }
    if (z != 0u) {
        return 1u;
    }
    return 0u;
}
