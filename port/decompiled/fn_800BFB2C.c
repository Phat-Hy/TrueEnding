/* Port of 0x800BFB2C (game_motion.c) - THE MIDDLE PIECE of motion_updateFogAdj's split: a
 * CONTINUATION that CALLS AGAIN. It is dispatched after 0x806185A0 returns, reads the three
 * registers PIECE 0 left (r29/r30/r31) and the two frame blocks PIECE 0 built, and hands the second
 * callee its arguments:
 *
 *     lfs f1, 0(r31) / lfs f2, 4(r31) / lfs f3, 8(r31)   ; three floats from arg2 (a vec3)
 *     or  r6, r29, r29                                   ; the target
 *     addi r3, r30, 0x15C                                ; the fog object + 348
 *     addi r4, r1, 0x20                                  ; the 28-byte block PIECE 0 built
 *     addi r5, r1, 0x8                                   ; the second block
 *     addi r7, r29, 4 / addi r8, r29, 8                  ; the target's neighbours
 *     bl 0x806180B0                                      ; PIECE 2 runs at 0x800BFB54
 *
 * r29/r30/r31 are NOT argument registers (the vehicle passes gpr[3..] in order), so the body reads
 * them through cpu->gpr[] - the same thing the generated chunk does, and the same state the oracle
 * starts from. The three `lfs` also mirror the value into ps1[], like every generated lfs.
 *
 * Nothing is charged: this pc was one dispatch in the original too (the callee's return landed on it
 * and the chunk charged 10 cycles at this label), and its own 10 cycles are measured and given back.
 */
// PORT-ROW: 0x800BFB2C  tls_native_fn_800BFB2C  pc  none  0x806180B0  0x800BFB54
#include "cpu/cpu.h"
#include <string.h>

static f64 tls_fog2_f32_of(u32 bits) {
    f32 v;
    memcpy(&v, &bits, sizeof(v));
    return (f64)v;
}

static void tls_fog2_set_f(CPUState* cpu, int reg, f64 value) {
    cpu->fpr[reg] = value;
    cpu->ps1[reg] = value;
}

u32 tls_native_fn_800BFB2C(CPUState* cpu) {
    const u32 frame = cpu->gpr[1];
    const u32 target = cpu->gpr[29];
    const u32 fog = cpu->gpr[30];
    const u32 vec = cpu->gpr[31];

    /* lfs f1/f2/f3, 0/4/8(r31) - the vec3, in the assembly's order (each load interleaved with an
     * integer setup instruction). */
    tls_fog2_set_f(cpu, 1, tls_fog2_f32_of(mem_read32(cpu, vec + 0u)));
    cpu->gpr[6] = target;
    tls_fog2_set_f(cpu, 2, tls_fog2_f32_of(mem_read32(cpu, vec + 4u)));
    cpu->gpr[3] = fog + 348u;                       /* addi r3, r30, 0x15C */
    tls_fog2_set_f(cpu, 3, tls_fog2_f32_of(mem_read32(cpu, vec + 8u)));
    cpu->gpr[4] = frame + 32u;                      /* addi r4, r1, 0x20 - PIECE 0's block   */
    cpu->gpr[5] = frame + 8u;                       /* addi r5, r1, 0x8                      */
    cpu->gpr[7] = target + 4u;
    cpu->gpr[8] = target + 8u;

    cpu->lr = 0x800BFB54u;                          /* bl 0x806180B0 */
    return 0x806180B0u;
}
