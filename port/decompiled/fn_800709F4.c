/* Port of fn_800709F4 (0x800709F4, 124 B, game_script.c) - axis-aligned box containment test:
 * 1 when the point at r4 is inside the box at r3, else 0.   ASM: src/game_script.c:2015
 *
 * ARGUMENTS: r3 = box, r4 = point. Both are read-only pointers into guest RAM, and no float register
 * is read before it is written, so the row is `u32,u32` with a u32 result.
 *
 *     box = { min.x, min.y, min.z } at +0x00, +0x04, +0x08
 *           { max.x, max.y, max.z } at +0x0C, +0x10, +0x14     (all f32)
 *     p   = { x, y, z }         at +0x00, +0x04, +0x08
 *
 *     for each axis i:   if (!(box.min[i] <= p[i])) return 0;
 *                        if (!(box.max[i] >= p[i])) return 0;
 *     return 1;
 *
 * The assembly unrolls the three axes and, per axis, loads the point's component ONCE and reuses it
 * for both halves (`lfs f1, 0x0(r4)` before the min test, then only `lfs f0, 0xc(r3)` for the max
 * test). The port does the same - it reads p[i] once per axis, in the assembly's load order:
 *     r3+0, r4+0, r3+0xC, r3+4, r4+4, r3+0x10, r3+8, r4+8, r3+0x14
 *
 * EACH TEST IS AN ORDERED COMPARISON. `fcmpo` + `cror eq,lt,eq` yields `min <= p`; `fcmpo` +
 * `cror eq,gt,eq` yields `max >= p`. Because an UNORDERED compare leaves LT, GT and EQ all clear, a
 * NaN anywhere (box or point) fails the test and the function returns 0. Writing `<=` and `>=` in C
 * reproduces exactly that, which is the reason the port does not use the sign of the difference.
 *
 * Class check: no calls, no floats in the argument registers, no stores at all, no MMIO.
 * Return: u32, `mr r3, r0` with r0 = 0 or 1 ("li r0, 0x0" at entry, "li r0, 0x1" on the success path).
 */
// PORT-ROW: 0x800709F4  tls_native_fn_800709F4  u32  u32,u32
#include "cpu/cpu.h"

static f32 tls_f32_from_bits(u32 bits) {
    union { u32 u; f32 f; } x;
    x.u = bits;
    return x.f;
}

u32 tls_native_fn_800709F4(CPUState* cpu, u32 box, u32 point) {
    /* axis x */
    const f32 minx = tls_f32_from_bits(mem_read32(cpu, box + 0x00u));   /* lfs f0, 0x0(r3) */
    const f32 px = tls_f32_from_bits(mem_read32(cpu, point + 0x00u));   /* lfs f1, 0x0(r4) */
    if (!(minx <= px))                                                  /* cror eq,lt,eq ; bne */
        return 0u;
    const f32 maxx = tls_f32_from_bits(mem_read32(cpu, box + 0x0Cu));   /* lfs f0, 0xc(r3) */
    if (!(maxx >= px))                                                  /* cror eq,gt,eq ; bne */
        return 0u;

    /* axis y */
    const f32 miny = tls_f32_from_bits(mem_read32(cpu, box + 0x04u));   /* lfs f0, 0x4(r3) */
    const f32 py = tls_f32_from_bits(mem_read32(cpu, point + 0x04u));   /* lfs f1, 0x4(r4) */
    if (!(miny <= py))
        return 0u;
    const f32 maxy = tls_f32_from_bits(mem_read32(cpu, box + 0x10u));   /* lfs f0, 0x10(r3) */
    if (!(maxy >= py))
        return 0u;

    /* axis z */
    const f32 minz = tls_f32_from_bits(mem_read32(cpu, box + 0x08u));   /* lfs f0, 0x8(r3) */
    const f32 pz = tls_f32_from_bits(mem_read32(cpu, point + 0x08u));   /* lfs f1, 0x8(r4) */
    if (!(minz <= pz))
        return 0u;
    const f32 maxz = tls_f32_from_bits(mem_read32(cpu, box + 0x14u));   /* lfs f0, 0x14(r3) */
    if (!(maxz >= pz))
        return 0u;

    return 1u;                                                          /* li r0, 0x1 ; mr r3, r0 */
}
