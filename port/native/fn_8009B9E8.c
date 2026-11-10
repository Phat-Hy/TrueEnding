/* Port of atn_Model_loadNodeMatrices (0x8009B9E8, 436 B, game_reticle.c) - NINE of its thirteen
 * pieces: the flat prologue, the six GX/MTX hand-overs that bracket the two 10-iteration table loops
 * (pieces 6, 7 and 11 are the loops themselves and are refused - see below), and the epilogue.
 *
 *   PIECE 0   0x8009B9E8  frame 160; save lr; r11 = r1+144; stfd f31,144; psq_st f31,152;
 *                                                                       bl _savegpr_25
 *   PIECE 1   (refused: its `bc 12,2` CROSSes to 0x8009BA68, the no-node path, which contains a
 *              different call chain; the chunk runs it, sets r31, and hands over to piece 2)
 *   PIECE 2   0x8009BA28  r3 = r31; r4 = r1+56;                           bl 0x805F8DA0
 *   PIECE 3   0x8009BA34  f0 = lfs -31064(r2); r3 = r1+56; stfs f0 to frame 68/84/100; li r4,0;
 *                                                                        bl 0x806183A0
 *   PIECE 4   0x8009BA50  r3 = r1+56; li r4,3;                            bl 0x80618350
 *   PIECE 5   0x8009BA5C  li r3,0;                                       bl 0x80618400
 *   (6/7 = the 10-entry loop with a two-way exit into the epilogue: refused)
 *   PIECE 8   0x8009BB30  r3 = r30; r4 = r1+8;                            bl 0x805F8DA0
 *   PIECE 9   0x8009BB3C  stfs f31 to frame 20/36/52; r4 = r27; r3 = r1+8; bl 0x806183A0
 *   PIECE 10  0x8009BB54  r4 = r26; r3 = r1+8; li r5,0;                   bl 0x80618420
 *   (11 = the second loop's increment path AND the shared epilogue tail 0x8009BB7C: refused)
 *   PIECE 12  0x8009BB8C  lwz lr / addi r1 / blr
 *
 * TWO THINGS A READER MUST NOT "SIMPLIFY", both measured elsewhere and both live here:
 *   * pieces 3 and 9 STORE INTO THE FRAME (68/84/100 and 20/36/52). A continuation piece is
 *     dispatched with r1 already at the frame, so those slots are ABOVE sp_entry and the store
 *     comparison checks them byte for byte (AP-CU §3). They are written through stfs, so the value
 *     is the SINGLE - `tls_stf32` stores `(f32)value`'s bits, not the f64's.
 *   * `f31` is a local across the (refused) loops: piece 0 spills the caller's f31 with stfd, piece
 *     11 restores it with lfd. The `psq_st f31,152(r1)` beside it is a paired-single spill whose
 *     reload is immediately overwritten by that lfd, so it carries no value and is not reproduced.
 *
 * Refused, and safe to refuse: piece 6's `b 0x8009BB7C` and piece 7's `bc 12,0` both land on the
 * epilogue tail, and piece 11 both increments the loop and owns that tail - each is a multi-exit
 * piece (one row has one 6th column). The chunk runs them; a pc with no row is not a hole.
 */
// PORT-ROW: 0x8009B9E8  tls_native_fn_8009B9E8  pc  none  0x80695EA4  0x8009BA04
// PORT-ROW: 0x8009BA28  tls_native_fn_8009BA28  pc  none  0x805F8DA0  0x8009BA34
// PORT-ROW: 0x8009BA34  tls_native_fn_8009BA34  pc  none  0x806183A0  0x8009BA50
// PORT-ROW: 0x8009BA50  tls_native_fn_8009BA50  pc  none  0x80618350  0x8009BA5C
// PORT-ROW: 0x8009BA5C  tls_native_fn_8009BA5C  pc  none  0x80618400  0x8009BA64
// PORT-ROW: 0x8009BB30  tls_native_fn_8009BB30  pc  none  0x805F8DA0  0x8009BB3C
// PORT-ROW: 0x8009BB3C  tls_native_fn_8009BB3C  pc  none  0x806183A0  0x8009BB54
// PORT-ROW: 0x8009BB54  tls_native_fn_8009BB54  pc  none  0x80618420  0x8009BB64
// PORT-ROW: 0x8009BB8C  tls_native_fn_8009BB8C  pc  none
#include <string.h>
#include "cpu/cpu.h"

static f32 tls_f32_of(u32 bits) { f32 v; memcpy(&v, &bits, sizeof(v)); return v; }
static u32 tls_f32_bits(f32 v) { u32 b; memcpy(&b, &v, sizeof(b)); return b; }
static u64 tls_f64_bits(f64 v) { u64 b; memcpy(&b, &v, sizeof(b)); return b; }
static f32 tls_ldf32(CPUState* cpu, u32 ea) { return tls_f32_of(mem_read32(cpu, ea)); }   /* lfs */
static void tls_stf32(CPUState* cpu, u32 ea, f32 v) { mem_write32(cpu, ea, tls_f32_bits(v)); }  /* stfs */

u32 tls_native_fn_8009B9E8(CPUState* cpu) {
    const u32 entry_sp = cpu->gpr[1];
    const u32 frame = entry_sp - 160u;
    mem_write32(cpu, frame, entry_sp);                  /* stwu r1,-160(r1) */
    cpu->gpr[1] = frame;
    mem_write32(cpu, frame + 164u, cpu->lr);            /* stw r0,164(r1) */
    cpu->gpr[11] = frame + 144u;                        /* addi r11,r1,144 */
    ppc_fp_available_inline(cpu, 0x8009B9F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    mem_write64(cpu, frame + 144u, tls_f64_bits(cpu->fpr[31]));   /* stfd f31,144(r1) */
    ppc_fp_available_inline(cpu, 0x8009B9FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->lr = 0x8009BA04u;
    return 0x80695EA4u;                                 /* bl _savegpr_25 */
}

u32 tls_native_fn_8009BA28(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];                         /* or r3,r31,r31 */
    cpu->gpr[4] = cpu->gpr[1] + 56u;                    /* addi r4,r1,56 */
    cpu->lr = 0x8009BA34u;
    return 0x805F8DA0u;
}

u32 tls_native_fn_8009BA34(CPUState* cpu) {
    const u32 frame = cpu->gpr[1];
    const f32 f0 = tls_ldf32(cpu, cpu->gpr[2] - 31064u);   /* lfs f0,-31064(r2) */
    cpu->gpr[3] = frame + 56u;                          /* addi r3,r1,56 */
    tls_stf32(cpu, frame + 68u, f0);                    /* stfs f0,68(r1) */
    cpu->gpr[4] = 0u;                                   /* li r4,0 */
    tls_stf32(cpu, frame + 84u, f0);                    /* stfs f0,84(r1) */
    tls_stf32(cpu, frame + 100u, f0);                   /* stfs f0,100(r1) */
    cpu->lr = 0x8009BA50u;
    return 0x806183A0u;
}

u32 tls_native_fn_8009BA50(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 56u;                    /* addi r3,r1,56 */
    cpu->gpr[4] = 3u;                                   /* li r4,3 */
    cpu->lr = 0x8009BA5Cu;
    return 0x80618350u;
}

u32 tls_native_fn_8009BA5C(CPUState* cpu) {
    cpu->gpr[3] = 0u;                                   /* li r3,0 */
    cpu->lr = 0x8009BA64u;
    return 0x80618400u;
}

u32 tls_native_fn_8009BB30(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];                         /* or r3,r30,r30 */
    cpu->gpr[4] = cpu->gpr[1] + 8u;                     /* addi r4,r1,8 */
    cpu->lr = 0x8009BB3Cu;
    return 0x805F8DA0u;
}

u32 tls_native_fn_8009BB3C(CPUState* cpu) {
    const u32 frame = cpu->gpr[1];
    const f32 v = (f32)cpu->fpr[31];                    /* stfs f31 - the single, not the double */
    tls_stf32(cpu, frame + 20u, v);                     /* stfs f31,20(r1) */
    cpu->gpr[4] = cpu->gpr[27];                         /* or r4,r27,r27 */
    cpu->gpr[3] = frame + 8u;                           /* addi r3,r1,8 */
    tls_stf32(cpu, frame + 36u, v);                     /* stfs f31,36(r1) */
    tls_stf32(cpu, frame + 52u, v);                     /* stfs f31,52(r1) */
    cpu->lr = 0x8009BB54u;
    return 0x806183A0u;
}

u32 tls_native_fn_8009BB54(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[26];                         /* or r4,r26,r26 */
    cpu->gpr[3] = cpu->gpr[1] + 8u;                     /* addi r3,r1,8 */
    cpu->gpr[5] = 0u;                                   /* li r5,0 */
    cpu->lr = 0x8009BB64u;
    return 0x80618420u;
}

u32 tls_native_fn_8009BB8C(CPUState* cpu) {
    const u32 frame = cpu->gpr[1];
    cpu->lr = mem_read32(cpu, frame + 164u);            /* lwz r0,164(r1); mtlr r0 */
    cpu->gpr[1] = frame + 160u;                         /* addi r1,r1,160 */
    return cpu->lr;                                     /* blr */
}
