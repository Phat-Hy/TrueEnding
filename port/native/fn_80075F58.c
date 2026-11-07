/* Port of fn_80075F58 (0x80075F58, 356 B, game_sequence.c) - NINE PIECES: the sequence layer's
 * "submit a viewport + scissor from a render-packet" helper, and the first body written with ONE
 * shared helper for the u32 -> double staging idiom the whole family uses.
 *
 *   PIECE 0  0x80075F58  frame 48; save lr; r11 = r1+48;         bl _savegpr_27
 *   PIECE 1  0x80075F6C  r27 = self; r28 = 0x80730000 (the constant pool base);
 *                        x4 the staged-int idiom  lis 0x43300000 / xoris 0x8000 / stw / lfd / fsubs
 *                        on r4,r5,r6,r7 -> f1..f4, each `fadds` with lfs 88(r3) or lfs 92(r3);
 *                        *(u32*)(self+96..108) = r4..r7; f5/f6 = lfs -31536(r2) / lfs -31532(r2);
 *                                                                bl GXSetViewport
 *   PIECE 2  0x80075FF8  f1 = (f32)(s32)*(u32*)(r27+108) + lfs 92(r27);   bl runtime_clampDouble
 *   PIECE 3  0x8007601C  r29 = r3 (the clamp's answer); f1 = *(u32*)(r27+104) + lfs 88;  bl again
 *   PIECE 4  0x80076044  r30 = r3; f1 = *(u32*)(r27+100) + lfs 92;        bl again
 *   PIECE 5  0x8007606C  r31 = r3; f1 = *(u32*)(r27+96)  + lfs 88;        bl again
 *   PIECE 6  0x80076094  r4 = r31; r5 = r30; r6 = r29;                    bl GXSetScissor
 *   PIECE 7  0x800760A4  r11 = r1+48;                                     bl _restgpr_27
 *   PIECE 8  0x800760AC  lwz lr / addi r1 / blr
 *
 * THE STAGED-INT IDIOM, written once. `lis 0x43300000` + `xoris rD,rS,0x8000` + `stw` the two words
 * + `lfd` gives 2^52 + (x ^ 0x80000000) as a double; subtracting the pool constant at 0x807316C8
 * (2^52 + 2^31) gives `(double)(s32)x`, and the reference's `fsubs` rounds it to a SINGLE. So the
 * value in f1 is exactly `(f32)(s32)x` - the same as C's cast with the default rounding mode - and
 * `tls_stage_s32()` below is that sentence as code. The constant itself is READ from guest memory
 * (r28+5832) rather than assumed, so the body cannot disagree with the reference about it.
 *
 * f5/f6 are NOT dead: GXSetViewport's last two arguments are near/far, loaded from -31536(r2) and
 * -31532(r2). They are read through r2 at run time for the same reason.
 *
 * No branch leaves any piece (measured: `--plan` prints no BRANCH line), so every body is its
 * piece's instruction range verbatim and each row charges zero blocks.
 */
// PORT-ROW: 0x80075F58  tls_native_fn_80075F58  pc  none  0x80695EAC  0x80075F6C
// PORT-ROW: 0x80075F6C  tls_native_fn_80075F6C  pc  u32,u32,u32,u32,u32  0x80618570  0x80075FF8
// PORT-ROW: 0x80075FF8  tls_native_fn_80075FF8  pc  none  0x80695D84  0x8007601C
// PORT-ROW: 0x8007601C  tls_native_fn_8007601C  pc  none  0x80695D84  0x80076044
// PORT-ROW: 0x80076044  tls_native_fn_80076044  pc  none  0x80695D84  0x8007606C
// PORT-ROW: 0x8007606C  tls_native_fn_8007606C  pc  none  0x80695D84  0x80076094
// PORT-ROW: 0x80076094  tls_native_fn_80076094  pc  none  0x806185C0  0x800760A4
// PORT-ROW: 0x800760A4  tls_native_fn_800760A4  pc  none  0x80695EF8  0x800760AC
// PORT-ROW: 0x800760AC  tls_native_fn_800760AC  pc  none
#include <string.h>
#include "cpu/cpu.h"

static f32 tls_f32_of(u32 bits) { f32 v; memcpy(&v, &bits, sizeof(v)); return v; }
static f64 tls_f64_of(u64 bits) { f64 v; memcpy(&v, &bits, sizeof(v)); return v; }
static f32 tls_ldf32(CPUState* cpu, u32 ea) { return tls_f32_of(mem_read32(cpu, ea)); }   /* lfs */
static f64 tls_ldf64(CPUState* cpu, u32 ea) { return tls_f64_of(mem_read64(cpu, ea)); }   /* lfd */

/* THE STAGED-INT IDIOM (see the header): 2^52 + (x ^ 0x80000000) as a double, minus the pool
 * constant at r28+5832, rounded to a single by the reference's own `fsubs`. */
static f32 tls_stage_s32(u32 x, f64 k) {
    const u64 bits = ((u64)0x43300000u << 32) | (u64)(x ^ 0x80000000u);
    f64 staged;
    memcpy(&staged, &bits, sizeof(staged));
    return (f32)(staged - k);                  /* fsubs fD, f0, f6 */
}

u32 tls_native_fn_80075F58(CPUState* cpu) {
    const u32 entry_sp = cpu->gpr[1];
    const u32 frame = entry_sp - 48u;
    mem_write32(cpu, frame, entry_sp);                  /* stwu r1,-48(r1) */
    cpu->gpr[1] = frame;
    mem_write32(cpu, frame + 52u, cpu->lr);             /* stw r0,52(r1) */
    cpu->gpr[11] = frame + 48u;                         /* addi r11,r1,48 */
    cpu->lr = 0x80075F6Cu;
    return 0x80695EACu;                                 /* bl _savegpr_27 */
}

/* 5c.46 AP-DV: TRANSLATED INSTRUCTION FOR INSTRUCTION, NOT FOLDED - the same repair as the twin
 * function's pieces (fn_80075DEC.c; read the note there). This body folded `xoris r9,r5` /
 * `xoris r8,r6` (gpr 9 and 8), `lfs f7,88(r3)` / `lfs f4,92(r3)` (fpr AND ps1 7,4), the four
 * fadds results (ps1 1..4) and FPSCR into C locals and one expression per value. The register
 * comparison named gpr8 first; the rest of the fold was behind it, which is AP-DU section 2's rule
 * (only the FIRST differing register is reported) and AP-DS section 8's list.
 *
 * THE STAGING WORDS GO TO GUEST MEMORY, even though only this body reads them, because a
 * CONTINUATION piece's frame is NOT dead memory: the dispatch sp of piece 1 is already the frame
 * (piece 0 did the `stwu`), so [frame, frame+48) lies ABOVE sp_entry and the store comparison
 * checks every byte of it. Measured: skipping these stores cost 938 379 differing bytes and
 * eight MISMATCH-MEM lines (the print cap) on this body's piece 1 in the first gate run of that
 * batch. The intermediate values are overwritten, exactly as in the reference. */
u32 tls_native_fn_80075F6C(CPUState* cpu, u32 self, u32 a4, u32 a5, u32 a6, u32 a7) {
    const u32 frame = cpu->gpr[1];
    cpu->gpr[10] = 0x43300000u;                             /* lis r10,17200 */
    cpu->gpr[0] = a4 ^ 0x80000000u;                         /* xoris r0,r4,0x8000 */
    mem_write32(cpu, frame + 12u, cpu->gpr[0]);             /* stw r0,12(r1)   (staged r4) */
    cpu->gpr[28] = 0x80730000u;                             /* lis r28,-32653 */
    cpu->gpr[9] = a5 ^ 0x80000000u;                         /* xoris r9,r5,0x8000 */
    cpu->fpr[6] = tls_ldf64(cpu, cpu->gpr[28] + 5832u);     /* lfd f6,5832(r28) */
    mem_write32(cpu, frame + 8u, cpu->gpr[10]);             /* stw r10,8(r1) */
    cpu->gpr[8] = a6 ^ 0x80000000u;                         /* xoris r8,r6,0x8000 */
    cpu->gpr[0] = a7 ^ 0x80000000u;                         /* xoris r0,r7,0x8000 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, self + 88u);          /* lfs f7,88(r3) */
    cpu->ps1[7] = cpu->fpr[7];
    cpu->fpr[0] = tls_ldf64(cpu, frame + 8u);               /* lfd f0,8(r1) */
    cpu->gpr[27] = self;                                    /* or r27,r3,r3 */
    mem_write32(cpu, frame + 16u, cpu->gpr[10]);            /* stw r10,16(r1) */
    ppc_fsubs(cpu, 1u, 0u, 6u);                             /* fsubs f1,f0,f6 */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, self + 92u);          /* lfs f4,92(r3) */
    cpu->ps1[4] = cpu->fpr[4];
    mem_write32(cpu, frame + 20u, cpu->gpr[9]);             /* stw r9,20(r1)   (staged r5) */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[2] - 31536u);/* lfs f5,-31536(r2) */
    cpu->ps1[5] = cpu->fpr[5];
    cpu->fpr[0] = tls_ldf64(cpu, frame + 16u);              /* lfd f0,16(r1) */
    ppc_fadds(cpu, 1u, 7u, 1u);                             /* fadds f1,f7,f1 */
    mem_write32(cpu, frame + 12u, cpu->gpr[8]);             /* stw r8,12(r1)   (staged r6) */
    ppc_fsubs(cpu, 2u, 0u, 6u);                             /* fsubs f2,f0,f6 */
    mem_write32(cpu, frame + 20u, cpu->gpr[0]);             /* stw r0,20(r1)   (staged r7) */
    cpu->fpr[3] = tls_ldf64(cpu, frame + 8u);               /* lfd f3,8(r1) */
    cpu->fpr[0] = tls_ldf64(cpu, frame + 16u);              /* lfd f0,16(r1) */
    ppc_fadds(cpu, 2u, 4u, 2u);                             /* fadds f2,f4,f2 */
    ppc_fsubs(cpu, 3u, 3u, 6u);                             /* fsubs f3,f3,f6 */
    mem_write32(cpu, self + 96u, a4);                       /* stw r4,96(r3) */
    ppc_fsubs(cpu, 0u, 0u, 6u);                             /* fsubs f0,f0,f6 */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[2] - 31532u);/* lfs f6,-31532(r2) */
    cpu->ps1[6] = cpu->fpr[6];
    mem_write32(cpu, self + 100u, a5);                      /* stw r5,100(r3) */
    ppc_fadds(cpu, 3u, 3u, 7u);                             /* fadds f3,f3,f7 */
    ppc_fadds(cpu, 4u, 0u, 4u);                             /* fadds f4,f0,f4 */
    mem_write32(cpu, self + 104u, a6);                      /* stw r6,104(r3) */
    mem_write32(cpu, self + 108u, a7);                      /* stw r7,108(r3) */
    cpu->lr = 0x80075FF8u;
    return 0x80618570u;                                 /* bl GXSetViewport */
}

/* 0x80075FF8..0x80076018: lwz r0,108(r27) ; lfd f2,5832(r28) ; xoris ; stw r0,12(r1) ;
 * lfs f0,92(r27) ; lfd f1,8(r1) ; fsubs f1,f1,f2 ; fadds f1,f1,f0 ; bl */
u32 tls_native_fn_80075FF8(CPUState* cpu) {
    const u32 self = cpu->gpr[27];
    const u32 frame = cpu->gpr[1];
    cpu->gpr[0] = mem_read32(cpu, self + 108u);             /* lwz r0,108(r27) */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[28] + 5832u);     /* lfd f2,5832(r28) */
    cpu->gpr[0] ^= 0x80000000u;                             /* xoris r0,r0,0x8000 */
    mem_write32(cpu, frame + 12u, cpu->gpr[0]);             /* stw r0,12(r1): the frame IS compared */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, self + 92u);          /* lfs f0,92(r27) */
    cpu->ps1[0] = cpu->fpr[0];
    cpu->fpr[1] = tls_ldf64(cpu, frame + 8u);               /* lfd f1,8(r1) */
    ppc_fsubs(cpu, 1u, 1u, 2u);                             /* fsubs f1,f1,f2 */
    ppc_fadds(cpu, 1u, 1u, 0u);                             /* fadds f1,f1,f0 */
    cpu->lr = 0x8007601Cu;
    return 0x80695D84u;                                 /* bl runtime_clampDouble */
}

/* 0x8007601C..0x8007603C: same shape, staged word at 20(r1), lfs 88(r27), lfd f1,16(r1). */
u32 tls_native_fn_8007601C(CPUState* cpu) {
    const u32 self = cpu->gpr[27];
    const u32 frame = cpu->gpr[1];
    cpu->gpr[0] = mem_read32(cpu, self + 104u);             /* lwz r0,104(r27) */
    cpu->gpr[29] = cpu->gpr[3];                             /* or r29,r3,r3 */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[28] + 5832u);     /* lfd f2,5832(r28) */
    cpu->gpr[0] ^= 0x80000000u;                             /* xoris r0,r0,0x8000 */
    mem_write32(cpu, frame + 20u, cpu->gpr[0]);             /* stw r0,20(r1) */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, self + 88u);          /* lfs f0,88(r27) */
    cpu->ps1[0] = cpu->fpr[0];
    cpu->fpr[1] = tls_ldf64(cpu, frame + 16u);              /* lfd f1,16(r1) */
    ppc_fsubs(cpu, 1u, 1u, 2u);                             /* fsubs f1,f1,f2 */
    ppc_fadds(cpu, 1u, 1u, 0u);                             /* fadds f1,f1,f0 */
    cpu->lr = 0x80076044u;
    return 0x80695D84u;
}

/* 0x80076044..0x80076064: lfd f1 is the constant and lfs f2 the coordinate, so the fold hid fpr2
 * as well (the register comparison's first casualty on this row). */
u32 tls_native_fn_80076044(CPUState* cpu) {
    const u32 self = cpu->gpr[27];
    const u32 frame = cpu->gpr[1];
    cpu->gpr[0] = mem_read32(cpu, self + 100u);             /* lwz r0,100(r27) */
    cpu->gpr[30] = cpu->gpr[3];                             /* or r30,r3,r3 */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[28] + 5832u);     /* lfd f1,5832(r28) */
    cpu->gpr[0] ^= 0x80000000u;                             /* xoris r0,r0,0x8000 */
    mem_write32(cpu, frame + 12u, cpu->gpr[0]);             /* stw r0,12(r1) */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, self + 92u);          /* lfs f2,92(r27) */
    cpu->ps1[2] = cpu->fpr[2];
    cpu->fpr[0] = tls_ldf64(cpu, frame + 8u);               /* lfd f0,8(r1) */
    ppc_fsubs(cpu, 0u, 0u, 1u);                             /* fsubs f0,f0,f1 */
    ppc_fadds(cpu, 1u, 2u, 0u);                             /* fadds f1,f2,f0 */
    cpu->lr = 0x8007606Cu;
    return 0x80695D84u;
}

/* 0x8007606C..0x8007608C: the twin of the piece above with 20(r1) and lfs 88(r27). */
u32 tls_native_fn_8007606C(CPUState* cpu) {
    const u32 self = cpu->gpr[27];
    const u32 frame = cpu->gpr[1];
    cpu->gpr[0] = mem_read32(cpu, self + 96u);              /* lwz r0,96(r27) */
    cpu->gpr[31] = cpu->gpr[3];                             /* or r31,r3,r3 */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[28] + 5832u);     /* lfd f1,5832(r28) */
    cpu->gpr[0] ^= 0x80000000u;                             /* xoris r0,r0,0x8000 */
    mem_write32(cpu, frame + 20u, cpu->gpr[0]);             /* stw r0,20(r1) */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, self + 88u);          /* lfs f2,88(r27) */
    cpu->ps1[2] = cpu->fpr[2];
    cpu->fpr[0] = tls_ldf64(cpu, frame + 16u);              /* lfd f0,16(r1) */
    ppc_fsubs(cpu, 0u, 0u, 1u);                             /* fsubs f0,f0,f1 */
    ppc_fadds(cpu, 1u, 2u, 0u);                             /* fadds f1,f2,f0 */
    cpu->lr = 0x80076094u;
    return 0x80695D84u;
}

u32 tls_native_fn_80076094(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[31];                         /* or r4,r31,r31 */
    cpu->gpr[5] = cpu->gpr[30];                         /* or r5,r30,r30 */
    cpu->gpr[6] = cpu->gpr[29];                         /* or r6,r29,r29 */
    cpu->lr = 0x800760A4u;
    return 0x806185C0u;                                 /* bl GXSetScissor */
}

u32 tls_native_fn_800760A4(CPUState* cpu) {
    cpu->gpr[11] = cpu->gpr[1] + 48u;                   /* addi r11,r1,48 */
    cpu->lr = 0x800760ACu;
    return 0x80695EF8u;                                 /* bl _restgpr_27 */
}

u32 tls_native_fn_800760AC(CPUState* cpu) {
    const u32 frame = cpu->gpr[1];
    cpu->lr = mem_read32(cpu, frame + 52u);             /* lwz r0,52(r1); mtlr r0 */
    cpu->gpr[1] = frame + 48u;                          /* addi r1,r1,48 */
    return cpu->lr;                                     /* blr */
}
