/* Port of fn_80056EB0 (0x80056EB0, 128 B, game_path.c) - the 2D box overlap test: given a mover and
 * a target, it asks whether the mover's centre (a, c) is within a square half-extent of the
 * target's centre (x, y). 38 instructions, no loop, no calls, and no memory writes.
 *
 * WHAT IT DOES, read off the assembly (src/game_path.c:458):
 *
 *   a = *(u32*)(self + 0x10);                     lwz r8, 0x10(r3)
 *   if (a == -1) return 1;                        cmpwi r8, -1 ; beq   (self "unset" -> hit)
 *   x = *(u32*)(other + 0x0);                     lwz r7, 0x0(r4)
 *   if (x == -1) return 1;                        cmpwi r7, -1 ; bne  (other "unset" -> hit)
 *   c = *(u32*)(self + 0x14);                     lwz r3, 0x14(r3)
 *   y = *(u32*)(other + 0x4);                     lwz r4, 0x4(r4)
 *   r = max_signed(*(u32*)(self + 0x18) - 1, 0)   subi ; srawi 31 ; andc
 *     + *(u32*)(other + 0x8);                     add
 *   if (x - r > a) return 0;                      subf ; cmpw ; bgt
 *   if (a > x + r) return 0;                      add ; cmpw ; bgt
 *   if (y - r > c) return 0;
 *   if (c > y + r) return 0;
 *   return 1;
 *
 * i.e. |a - x| <= r && |c - y| <= r with SIGNED 32-bit comparisons, the interval test written as two
 * one-sided compares per axis so an int overflow saturates the way the original does. The half-extent
 * r is "radius - 1 clamped at 0, plus the other object's own bias" - the `subi`/`srawi 31`/`andc`
 * triple is exactly `(v >= 0) ? v : 0` (a clamp, NOT an absolute value: the mask is r6's sign, then
 * and-not).
 *
 * ARGS: r3 self, r4 other. r5..r8 are all written before they are read, so they are not arguments.
 * RET: u32 - 1 on overlap / "unset", 0 otherwise. No stores.
 */
// PORT-ROW: 0x80056EB0  tls_native_fn_80056EB0  u32  u32,u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"

u32 tls_native_fn_80056EB0(CPUState* cpu, u32 self, u32 other) {
    const s32 a = (s32)mem_read32(cpu, self + 0x10u); /* self centre X, -1 = unset */
    tls_cr0_s32(cpu, a, -1);                    /* cmpwi r8, -1 */
    if (a == -1)
        return 1u;

    const s32 x = (s32)mem_read32(cpu, other); /* other centre X, -1 = unset */
    tls_cr0_s32(cpu, x, -1);                    /* cmpwi r7, -1 */
    if (x == -1)
        return 1u;

    const s32 c = (s32)mem_read32(cpu, self + 0x14u); /* self centre Y */
    const s32 y = (s32)mem_read32(cpu, other + 0x4u); /* other centre Y */

    /* r = clamp(*(u32*)(self + 0x18) - 1, >= 0) + *(u32*)(other + 0x8).
     * The adds/subs below go through u32 so the 32-bit wrap is defined (the asm wraps). */
    const s32 raw = (s32)(mem_read32(cpu, self + 0x18u) - 1u);
    const u32 half = (raw >= 0 ? (u32)raw : 0u) + mem_read32(cpu, other + 0x8u);
    const u32 ax = (u32)x, ay = (u32)y, ac = (u32)c;

    tls_cr0_s32(cpu, (s32)(ax - half), a);     /* cmpw r0, r8 */
    if ((s32)(ax - half) > a)
        return 0u;
    tls_cr0_s32(cpu, a, (s32)(ax + half));     /* cmpw r8, r0 */
    if ((s32)(ax + half) < a)
        return 0u;
    tls_cr0_s32(cpu, (s32)(ay - half), (s32)ac);   /* cmpw r0, r3 */
    if ((s32)(ay - half) > ac)
        return 0u;
    tls_cr0_s32(cpu, (s32)ac, (s32)(ay + half));   /* cmpw r3, r0 */
    if ((s32)(ay + half) < ac)
        return 0u;
    return 1u;
}
