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
#include "tls_native_cr.h"

u32 tls_native_fn_80695AD0(CPUState* cpu, u32 v) {
    const u32 x = mem_read32(cpu, v);
    const u32 y = mem_read32(cpu, v + 0x4u);
    const u32 z = mem_read32(cpu, v + 0x8u);

    /* The guest writes ALL THREE fields before any test (three cmps, then three
     * `bclr` EQ tests) - a placement before each `if` leaves CR6/CR7 stale on an
     * early return, which the leaf-CR instrument measured (AP-ET). */
    tls_cr0_s32(cpu, (s32)x, 0);      /* cmpwi r5, 0 */
    tls_crn_s32(cpu, 6, (s32)y, 0);   /* cmpwi cr6, r6, 0 */
    tls_crn_s32(cpu, 7, (s32)z, 0);   /* cmpwi cr7, r7, 0 */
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
