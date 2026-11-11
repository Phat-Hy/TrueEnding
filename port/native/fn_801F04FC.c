/* Port of curve_setKeyframeValue (0x801F04FC, 72 B, game_net_match.c) - linear scan for a key and
 * store an f32 value beside it.   ASM: src/game_net_match.c:1360
 *
 * MIXED ARGUMENTS: r3 = self, r4 = the key to find, f1 = the value to store. The row declares
 * `u32,u32,f32`, which the generator maps to gpr[3], gpr[4], fpr[1].
 *
 *     n = *(u32*)(self + 4);                    lwz r0, 0x4(r3)
 *     if ((s32)n <= 0) return;                  mtctr r0 ; cmpwi r0,0 ; blelr - SIGNED
 *     for (i = 0; i < n; i++) {
 *         base = *(u32*)(self + 0);             lwz r6, 0x0(r3)    (re-read every iteration)
 *         if (*(u32*)(base + i*8) == key) {     lwzx r0, r6, r5 ; cmpw r4, r0 ; bne
 *             *(f32*)(base + i*8 + 4) = f1;     slwi/add ; stfs f1, 0x4(r3)
 *             return;
 *         }
 *     }
 *
 * The array is 8-byte records: a u32 key at +0 and an f32 value at +4. The body re-reads self+0 on
 * every pass (it is the only pointer load inside the loop) and the port keeps that. The element
 * address in the store path is rebuilt as base + i*8 and the value goes to +4, i.e. exactly the
 * record the key was read from in the same iteration.
 *
 * `stfs` IS A BIT COPY of the f32 argument: the reference stores
 * `dolrecomp_f32_to_bits(cpu->fpr[s])` (emitter.c:209, the manual conversion at emitter.c:558),
 * which truncates rather than rounds, but an f32-representable value has zero low mantissa bits, so
 * both agree; no paired-single denormal flush is involved.
 *
 * Class check: no calls, no MMIO; the single store is inside the caller's array (MEM1).
 * Return: void - `src/` declares it void, and the found path only clobbers r3 with the record address.
 */
// PORT-ROW: 0x801F04FC  tls_native_fn_801F04FC  void  u32,u32,f32
#include "cpu/cpu.h"
#include "tls_native_cr.h"

static u32 tls_f32_to_bits(f32 v) {
    union { f32 f; u32 u; } x;
    x.f = v;
    return x.u;
}

void tls_native_fn_801F04FC(CPUState* cpu, u32 self, u32 key, f32 arg1) {
    const s32 n = (s32)mem_read32(cpu, self + 0x04u);   /* lwz r0, 0x4(r3) */
    tls_cr0_s32(cpu, n, 0);                             /* cmpwi r0, 0x0 ; blelr */
    if (n <= 0)
        return;

    u32 ctr = (u32)n;                                   /* mtctr r0 */
    u32 r5 = 0u;                                        /* li r5, 0x0 - byte offset */
    u32 r7 = 0u;                                        /* li r7, 0x0 - element index */
    do {
        const u32 base = mem_read32(cpu, self + 0x00u); /* lwz r6, 0x0(r3) */
        const u32 kv = mem_read32(cpu, base + r5);
        tls_cr0_s32(cpu, (s32)key, (s32)kv);            /* cmpw r4, r0 */
        if (kv == key) {
            const u32 elem = base + r7 * 8u;            /* slwi r0, r7, 3 ; add r3, r6, r0 */
    ppc_fp_available_inline(cpu, 0x801F052C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
            mem_write32(cpu, elem + 0x04u, tls_f32_to_bits(arg1));   /* stfs f1, 0x4(r3) */
            return;
        }
        r5 += 8u;                                       /* addi r5, r5, 0x8 */
        r7 += 1u;                                       /* addi r7, r7, 0x1 */
    } while (--ctr != 0u);                              /* bdnz */
}
