/* Port of motion_updateFogAdj (0x800BFAC8, 168 B, game_motion.c) - THE ENTRY PIECE of a THREE-PIECE
 * continuation split, and the first split with a piece that CALLS AGAIN:
 *
 *   PIECE 0  0x800BFAC8 (this file)  build the two GX argument blocks, call 0x806185A0
 *   PIECE 1  0x800BFB2C              call 0x806180B0 with three floats + six integer args
 *   PIECE 2  0x800BFB54              restore r29..r31 and lr, drop the 80-byte frame, return
 *
 * The chassis runs all three in order, with the two callees dispatched between them - exactly the
 * block sequence the original chunk produced, because both callees are cross-chunk. Nothing is
 * charged: each piece replaces one dispatch 1:1 and restores its own cycles (25 here, 10 at
 * 0x800BFB2C, 8 at 0x800BFB54).
 *
 * WHAT IT DOES, read off the assembly:
 *
 *     stwu r1, -0x50(r1)                 ; 80-byte frame; linkage area at entry_sp + 4
 *     mflr r0 / stw r0, 0x54(r1) / stw r31,0x4C(r1) / stw r30,0x48(r1) / stw r29,0x44(r1)
 *     or r31, r5, r5                     ; r31 = arg2 (a vec3)
 *     or r30, r4, r4                     ; r30 = arg1 (the fog object)
 *     or r29, r3, r3                     ; r29 = arg0 (the target)
 *     addi r3, r1, 8                     ; the second block starts at frame + 8
 *     lfs f0, lbl_80881088 (r2-relative) ; a .sdata2 constant
 *     stfs f0, 0x20(r1)                  ; block A: [frame+0x20] = the constant
 *     lfs f0, 0x18C(r4) / stfs f0, 0x24(r1)
 *     lfs f0, 0x194(r4) / stfs f0, 0x28(r1)
 *     lfs f0, 0x1A0(r4) / stfs f0, 0x2C(r1)
 *     lfs f0, 0x1A4(r4) / stfs f0, 0x30(r1)
 *     lfs f0, 0x1B4(r4) / stfs f0, 0x34(r1)
 *     lfs f0, 0x1B8(r4) / stfs f0, 0x38(r1)
 *     bl 0x806185A0                      ; PIECE 1 runs at 0x800BFB2C
 *
 * The six `(lfs, stfs)` pairs copy six fog parameters out of the object into a 28-byte block on the
 * frame; PIECE 1 hands that block to 0x806180B0. Every value is loaded with `lfs`, i.e. exactly an
 * f32, so the `stfs` back is bit-exact - no rounding is involved and the frame bytes are the
 * original's.
 *
 * THE FRAME IS DEAD MEMORY, WHICH IS WHY THIS IS LEGAL: [frame+0x20 .. frame+0x38] is below
 * entry_sp, the probe excludes it, and the two callees only READ it. It is also not optional - PIECE
 * 1 passes frame+0x20 to the second callee, so a body that kept the block in host variables would
 * hand the callee a pointer to stale memory.
 */
// PORT-ROW: 0x800BFAC8  tls_native_fn_800BFAC8  pc  u32,u32,u32  0x806185A0  0x800BFB2C
#include "cpu/cpu.h"
#include <string.h>

static f64 tls_fog_f32_of(u32 bits) {
    f32 v;
    memcpy(&v, &bits, sizeof(v));
    return (f64)v;
}

static u32 tls_fog_f32_bits(f64 value) {
    const f32 narrow = (f32)value;     /* exact here: every value came from an `lfs` */
    u32 bits;
    memcpy(&bits, &narrow, sizeof(bits));
    return bits;
}

/* lfs f0 -> fpr[0] and ps1[0]; stfs f0 -> the same register's bits. The chunk mirrors both halves
 * on an lfs, so a body that set only fpr[0] would differ from the oracle for a paired-single callee. */
static void tls_fog_set_f0(CPUState* cpu, f64 value) {
    cpu->fpr[0] = value;
    cpu->ps1[0] = value;
}

u32 tls_native_fn_800BFAC8(CPUState* cpu, u32 target, u32 fog, u32 vec) {
    /* stwu r1, -0x50(r1): the store writes the OLD r1 at the new frame base. */
    const u32 caller_sp = cpu->gpr[1];
    const u32 frame = caller_sp - 80u;
    mem_write32(cpu, frame, caller_sp);
    cpu->gpr[1] = frame;

    /* mflr r0 / stw r0, 0x54(r1): the lr lives at entry_sp + 4, where PIECE 2 finds it. */
    mem_write32(cpu, frame + 84u, cpu->lr);
    mem_write32(cpu, frame + 76u, cpu->gpr[31]);
    mem_write32(cpu, frame + 72u, cpu->gpr[30]);
    mem_write32(cpu, frame + 68u, cpu->gpr[29]);

    /* or r31,r5 / or r30,r4 / or r29,r3 - the three arguments, in the registers PIECE 1 reads. */
    cpu->gpr[31] = vec;
    cpu->gpr[30] = fog;
    cpu->gpr[29] = target;

    cpu->gpr[3] = frame + 8u;                       /* addi r3, r1, 8 */

    /* lfs f0, lbl_80881088 (r2-relative) then stfs f0, 0x20(r1); then six (lfs, stfs) pairs. */
    ppc_fp_available_inline(cpu, 0x800BFAD0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    f64 f0 = tls_fog_f32_of(mem_read32(cpu, cpu->gpr[2] - 29976u));
    tls_fog_set_f0(cpu, f0);
    ppc_fp_available_inline(cpu, 0x800BFAF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    mem_write32(cpu, frame + 32u, tls_fog_f32_bits(f0));

    static const u32 kSrc[6] = { 396u, 404u, 416u, 420u, 436u, 440u };   /* 0x18C,0x194,0x1A0,.. */
    ppc_fp_available_inline(cpu, 0x800BFAF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    for (u32 i = 0; i < 6u; i++) {
        f0 = tls_fog_f32_of(mem_read32(cpu, fog + kSrc[i]));
        tls_fog_set_f0(cpu, f0);
        mem_write32(cpu, frame + 36u + i * 4u, tls_fog_f32_bits(f0));
    }

    cpu->lr = 0x800BFB2Cu;                          /* bl 0x806185A0 */
    return 0x806185A0u;
}
