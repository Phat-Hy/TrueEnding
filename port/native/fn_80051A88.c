/* Port of fn_80051A88 (0x80051A88, 140 B, game_player.c) - a 3-component distance test: subtract two
 * vectors, ask another function for the squared length, compare it with the squared z-gap. The first
 * accepted row set whose boundary value is a FLOAT (the callee's f1).
 *
 *   PIECE 0  0x80051A88
 *     frame; save r30/r31; r30 = a; r31 = b
 *     d.z = a.z - b.z    lfs f1,8(a) / lfs f0,8(b) / fsubs f4
 *     d.y = a.y - b.y    lfs f3,4(a) / lfs f2,4(b) / fsubs f2
 *     d.x = a.x - b.x    lfs f1,0(a) / lfs f0,0(b) / fsubs f0
 *     stfs f4 -> r1+16, f2 -> r1+12, f0 -> r1+8      (the vector is BUILT ON THE FRAME)
 *     r3 = r1 + 8; bl 0x805F9920                     returns the squared length in f1
 *
 *   PIECE 1  0x80051ADC
 *     f0 = (a.z + b.z) * (a.z + b.z)                 lfs/lfs/fadds/fmuls
 *     r3 = (f1 <= f0) ? 1 : 0                        fcmpo cr0,f1,f0 / cror 2,0,2 / mfcr / rlwinm
 *     restore r30/r31/lr, drop the frame, blr
 *
 * WHY THE ORDER OF THE LOADS AND STORES IS REPRODUCED. The vector is written to the frame in the
 * assembly's own order (z at +16, y at +12, x at +8) and `stfs` of a value that `lfs` loaded and no
 * arithmetic touched is the SAME WORD, so the stores go through mem_write32 with the loaded bits; only
 * the three differences go through a float register. `fsubs`/`fadds`/`fmuls` round to single, which
 * `-ffp-contract=off` plus f32 C arithmetic reproduces exactly (a double holds the exact result of a
 * single xor single, so the single rounding is the same).
 *
 * THE COMPARE IS A DOUBLE COMPARE. `fcmpo` sees the registers' f64 forms (the callee's f1 and the
 * rounded single f0), so the C compares cpu->fpr[1] as a double. `cror 2,0,2` makes the result
 * "f1 <= f0" with unordered counting as FALSE, which is what C's `<=` does - so a NaN agrees.
 */
// PORT-ROW: 0x80051A88  tls_native_fn_80051A88  pc  u32,u32  0x805F9920  0x80051ADC
// PORT-ROW: 0x80051ADC  tls_native_fn_80051ADC  pc  none
#include "cpu/cpu.h"
#include <string.h>

static f32 tls_f32_of(u32 bits) { f32 v; memcpy(&v, &bits, sizeof(v)); return v; }
static u32 tls_f32_bits(f32 v) { u32 b; memcpy(&b, &v, sizeof(b)); return b; }
static f32 tls_ldf32(CPUState* cpu, u32 ea) { return tls_f32_of(mem_read32(cpu, ea)); }   /* lfs */
static void tls_stf32(CPUState* cpu, u32 ea, f32 v) { mem_write32(cpu, ea, tls_f32_bits(v)); }

u32 tls_native_fn_80051A88(CPUState* cpu, u32 a, u32 b) {
    const u32 entry_sp = cpu->gpr[1];
    const u32 frame = entry_sp - 32u;
    mem_write32(cpu, frame, entry_sp);                  /* stwu r1,-32(r1) */
    cpu->gpr[1] = frame;

    const f32 az = tls_ldf32(cpu, a + 8u);              /* lfs f1,8(r3) */
    mem_write32(cpu, frame + 36u, cpu->lr);             /* stw r0,36(r1) */
    const f32 bz = tls_ldf32(cpu, b + 8u);              /* lfs f0,8(r4) */
    mem_write32(cpu, frame + 28u, cpu->gpr[31]);        /* stw r31,28(r1) */
    cpu->gpr[31] = b;                                   /* or r31,r4,r4 */
    const f32 dz = az - bz;                             /* fsubs f4 */
    const f32 ay = tls_ldf32(cpu, a + 4u);              /* lfs f3,4(r3) */
    mem_write32(cpu, frame + 24u, cpu->gpr[30]);        /* stw r30,24(r1) */
    cpu->gpr[30] = a;                                   /* or r30,r3,r3 */
    const f32 by = tls_ldf32(cpu, b + 4u);              /* lfs f2,4(r4) */
    const f32 ax = tls_ldf32(cpu, a);                   /* lfs f1,0(r3) */
    const f32 bx = tls_ldf32(cpu, b);                   /* lfs f0,0(r4) */
    const f32 dy = ay - by;                             /* fsubs f2 */
    tls_stf32(cpu, frame + 16u, dz);                    /* stfs f4,16(r1) */
    cpu->gpr[3] = frame + 8u;                           /* addi r3,r1,8 */
    const f32 dx = ax - bx;                             /* fsubs f0 */
    tls_stf32(cpu, frame + 12u, dy);                    /* stfs f2,12(r1) */
    tls_stf32(cpu, frame + 8u, dx);                     /* stfs f0,8(r1) */

    cpu->lr = 0x80051ADCu;
    return 0x805F9920u;                                 /* bl 0x805F9920 */
}

u32 tls_native_fn_80051ADC(CPUState* cpu) {
    const u32 frame = cpu->gpr[1];
    const u32 a = cpu->gpr[30];                         /* r30, set by piece 0 */
    const u32 b = cpu->gpr[31];                         /* r31, set by piece 0 */

    const f32 zsum = tls_ldf32(cpu, a + 12u) + tls_ldf32(cpu, b + 12u);   /* lfs/lfs/fadds f0 */
    const f32 zsq = zsum * zsum;                                     /* fmuls f0,f0,f0 */

    /* fcmpo cr0,f1,f0 ; cror 2,0,2 ; mfcr r3 ; rlwinm r3,r3,3,31,31  ==  (f1 <= f0) */
    cpu->gpr[3] = (cpu->fpr[1] <= (f64)zsq) ? 1u : 0u;

    cpu->gpr[31] = mem_read32(cpu, frame + 28u);        /* lwz r31,28(r1) */
    cpu->gpr[30] = mem_read32(cpu, frame + 24u);        /* lwz r30,24(r1) */
    cpu->lr = mem_read32(cpu, frame + 36u);             /* lwz r0,36(r1); mtlr r0 */
    cpu->gpr[1] = frame + 32u;                          /* addi r1,r1,32 */
    return cpu->lr;                                     /* blr */
}
