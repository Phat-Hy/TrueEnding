/* Port of seq_stepPlaybackTimer (0x80075DEC, 364 B, game_sequence.c) - NINE PIECES, the twin of
 * fn_80075F58: same frame, same four staged-int conversions, same two GX calls, driven from the
 * timer's own fields instead of a render packet's arguments.
 *
 *   PIECE 0  0x80075DEC  frame 48; save lr; r11 = r1+48;              bl _savegpr_27
 *   PIECE 1  0x80075E00  r31 = self; r27 = 0x80730000 (the pool base);
 *                        r8 = *(u32*)(self+60), r9 = *(u32*)(self+64);
 *                        f1 = lfs 88(self) + (f32)(s32)0,  f2 = lfs 92(self) + (f32)(s32)0,
 *                        f3 = lfs 88(self) + (f32)(s32)r8,  f4 = lfs 92(self) + (f32)(s32)r9;
 *                        *(u32*)(self+96)=0; +100=0; +104=r8; +108=r9;
 *                        f5/f6 = lfs -31536(r2) / -31532(r2);        bl GXSetViewport
 *   PIECE 2  0x80075E94  f1 = (f32)(s32)*(u32*)(r31+108) + lfs 92(r31);  bl runtime_clampDouble
 *   PIECE 3  0x80075EB8  r28 = r3; f1 = *(u32*)(r31+104) + lfs 88(r31);  bl again
 *   PIECE 4  0x80075EE0  r29 = r3; f1 = *(u32*)(r31+100) + lfs 92(r31);  bl again
 *   PIECE 5  0x80075F08  r30 = r3; f1 = *(u32*)(r31+96)  + lfs 88(r31);  bl again
 *   PIECE 6  0x80075F30  r4 = r30; r5 = r29; r6 = r28;                  bl GXSetScissor
 *   PIECE 7  0x80075F40  r11 = r1+48;                                   bl _restgpr_27
 *   PIECE 8  0x80075F48  lwz lr / addi r1 / blr
 *
 * The staged-int idiom is fn_80075F58's, written once there and re-stated here with the same helper
 * - the pair is why AP-CT asked for ONE helper instead of eighteen casts. Two of piece 1's four
 * conversions take a literal 0, which the reference still stages (li r6,0; xoris r5,r6,0x8000) and
 * then `fadds`es onto the loaded coordinate: written as the same add, not as "just the coordinate",
 * because `fadds(-0.0, +0.0)` is `+0.0` and a shortcut would differ in the sign bit. No branch
 * leaves any piece (`--plan` prints no BRANCH line).
 *
 * 5c.46 AP-DV: THE HELPER IS NO LONGER USED HERE. The staged word is written to the frame in guest
 * memory and read back with `lfd`, exactly as the original does, and the arithmetic is the chunk's
 * own ppc_fsubs/ppc_fadds - so the four viewport values are the reference's own rounding AND the
 * FPSCR they write is the reference's too. See the note on piece 1.
 */
// PORT-ROW: 0x80075DEC  tls_native_fn_80075DEC  pc  none  0x80695EAC  0x80075E00
// PORT-ROW: 0x80075E00  tls_native_fn_80075E00  pc  u32  0x80618570  0x80075E94
// PORT-ROW: 0x80075E94  tls_native_fn_80075E94  pc  none  0x80695D84  0x80075EB8
// PORT-ROW: 0x80075EB8  tls_native_fn_80075EB8  pc  none  0x80695D84  0x80075EE0
// PORT-ROW: 0x80075EE0  tls_native_fn_80075EE0  pc  none  0x80695D84  0x80075F08
// PORT-ROW: 0x80075F08  tls_native_fn_80075F08  pc  none  0x80695D84  0x80075F30
// PORT-ROW: 0x80075F30  tls_native_fn_80075F30  pc  none  0x806185C0  0x80075F40
// PORT-ROW: 0x80075F40  tls_native_fn_80075F40  pc  none  0x80695EF8  0x80075F48
// PORT-ROW: 0x80075F48  tls_native_fn_80075F48  pc  none
#include <string.h>
#include "cpu/cpu.h"

static f32 tls_f32_of(u32 bits) { f32 v; memcpy(&v, &bits, sizeof(v)); return v; }
static f64 tls_f64_of(u64 bits) { f64 v; memcpy(&v, &bits, sizeof(v)); return v; }
static f32 tls_ldf32(CPUState* cpu, u32 ea) { return tls_f32_of(mem_read32(cpu, ea)); }   /* lfs */
static f64 tls_ldf64(CPUState* cpu, u32 ea) { return tls_f64_of(mem_read64(cpu, ea)); }   /* lfd */

u32 tls_native_fn_80075DEC(CPUState* cpu) {
    const u32 entry_sp = cpu->gpr[1];
    const u32 frame = entry_sp - 48u;
    mem_write32(cpu, frame, entry_sp);                  /* stwu r1,-48(r1) */
    cpu->gpr[1] = frame;
    mem_write32(cpu, frame + 52u, cpu->lr);             /* stw r0,52(r1) */
    cpu->gpr[11] = frame + 48u;                         /* addi r11,r1,48 */
    cpu->lr = 0x80075E00u;
    return 0x80695EACu;                                 /* bl _savegpr_27 */
}

/* 5c.46 AP-DV: THE PIECES BELOW ARE TRANSLATED INSTRUCTION FOR INSTRUCTION, NOT FOLDED.
 *
 * This body used to keep r8/r9/r4/r5 and f7/f4 in C locals and to compute the four viewport values
 * as one expression per value, then write only fpr[1..4]. The register comparison named the first
 * casualty (gpr4) and the reason is the AP-DT rule applied to a HAND-WRITTEN body: a fold drops
 * every architected write of the instructions it folds. Here that is
 *   - `xoris r5,r6,0x8000` / `xoris r4,r8,0x8000` / `lwz r8` / `lwz r9`      (gpr 4,5,8,9)
 *   - `lfs f7,88(r3)` / `lfs f4,92(r3)`                                     (fpr AND ps1 7,4)
 *   - `fsubs`/`fadds` results                                               (ps1 1..4)
 *   - and FPSCR, which every `fadds`/`fsubs` writes (FPRF, FI, FR) - a C `+` on floats does not.
 * So the arithmetic is the chunk's own helpers (ppc_fsubs/ppc_fadds) in the chunk's own ORDER, and
 * every load lands in the register the instruction names. The values are identical by construction
 * (this is the same model the emitter now emits), so the guest path and the charge cannot move;
 * only the register file the next block reads becomes the original's.
 *
 * THE STAGING WORDS ARE GUEST MEMORY AND THE FRAME IS COMPARED. A continuation piece is dispatched
 * with r1 already at the frame (piece 0 did the `stwu`), so the frame lies ABOVE sp_entry and the
 * store comparison does not skip it - measured on this body: skipping the six stores below produced
 * eight MISMATCH-MEM lines (the print cap) and 938 379 differing bytes. They are written in the
 * original's order too, including the two overwrites. */
u32 tls_native_fn_80075E00(CPUState* cpu, u32 self) {
    const u32 frame = cpu->gpr[1];
    cpu->gpr[6] = 0u;                                       /* li r6,0 */
    cpu->gpr[7] = 0x43300000u;                              /* lis r7,17200 */
    cpu->gpr[5] = cpu->gpr[6] ^ 0x80000000u;                /* xoris r5,r6,0x8000 */
    mem_write32(cpu, frame + 8u, cpu->gpr[7]);              /* stw r7,8(r1) */
    cpu->gpr[27] = 0x80730000u;                             /* lis r27,-32653 */
    cpu->gpr[9] = mem_read32(cpu, self + 64u);              /* lwz r9,64(r3) */
    mem_write32(cpu, frame + 12u, cpu->gpr[5]);             /* stw r5,12(r1)   (staged 0) */
    cpu->gpr[31] = self;                                    /* or r31,r3,r3 */
    cpu->fpr[6] = tls_ldf64(cpu, cpu->gpr[27] + 5832u);     /* lfd f6,5832(r27) */
    cpu->gpr[0] = cpu->gpr[9] ^ 0x80000000u;                /* xoris r0,r9,0x8000 */
    cpu->gpr[8] = mem_read32(cpu, self + 60u);              /* lwz r8,60(r3) */
    cpu->fpr[0] = tls_ldf64(cpu, frame + 8u);               /* lfd f0,8(r1) */
    cpu->gpr[4] = cpu->gpr[8] ^ 0x80000000u;                /* xoris r4,r8,0x8000 */
    mem_write32(cpu, frame + 16u, cpu->gpr[7]);             /* stw r7,16(r1) */
    ppc_fsubs(cpu, 1u, 0u, 6u);                             /* fsubs f1,f0,f6 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, self + 88u);          /* lfs f7,88(r3) */
    cpu->ps1[7] = cpu->fpr[7];                              /* lfs writes the paired-single half too */
    mem_write32(cpu, frame + 20u, cpu->gpr[5]);             /* stw r5,20(r1)   (staged 0) */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, self + 92u);          /* lfs f4,92(r3) */
    cpu->ps1[4] = cpu->fpr[4];
    cpu->fpr[0] = tls_ldf64(cpu, frame + 16u);              /* lfd f0,16(r1) */
    ppc_fadds(cpu, 1u, 7u, 1u);                             /* fadds f1,f7,f1 */
    mem_write32(cpu, frame + 12u, cpu->gpr[4]);             /* stw r4,12(r1)   (staged r8) */
    ppc_fsubs(cpu, 2u, 0u, 6u);                             /* fsubs f2,f0,f6 */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[2] - 31536u);/* lfs f5,-31536(r2) */
    cpu->ps1[5] = cpu->fpr[5];
    mem_write32(cpu, frame + 20u, cpu->gpr[0]);             /* stw r0,20(r1)   (staged r9) */
    cpu->fpr[3] = tls_ldf64(cpu, frame + 8u);               /* lfd f3,8(r1) */
    cpu->fpr[0] = tls_ldf64(cpu, frame + 16u);              /* lfd f0,16(r1) */
    ppc_fadds(cpu, 2u, 4u, 2u);                             /* fadds f2,f4,f2 */
    ppc_fsubs(cpu, 3u, 3u, 6u);                             /* fsubs f3,f3,f6 */
    mem_write32(cpu, self + 96u, cpu->gpr[6]);              /* stw r6,96(r3) */
    ppc_fsubs(cpu, 0u, 0u, 6u);                             /* fsubs f0,f0,f6 */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[2] - 31532u);/* lfs f6,-31532(r2) */
    cpu->ps1[6] = cpu->fpr[6];
    mem_write32(cpu, self + 100u, cpu->gpr[6]);             /* stw r6,100(r3) */
    ppc_fadds(cpu, 3u, 3u, 7u);                             /* fadds f3,f3,f7 */
    ppc_fadds(cpu, 4u, 0u, 4u);                             /* fadds f4,f0,f4 */
    mem_write32(cpu, self + 104u, cpu->gpr[8]);             /* stw r8,104(r3) */
    mem_write32(cpu, self + 108u, cpu->gpr[9]);             /* stw r9,108(r3) */
    cpu->lr = 0x80075E94u;
    return 0x80618570u;                                 /* bl GXSetViewport */
}

/* 0x80075E94..0x80075EB4, in the original's order:
 *   lwz r0,108(r31) ; lfd f2,5832(r27) ; xoris r0,r0,0x8000 ; stw r0,12(r1) ;
 *   lfs f0,92(r31) ; lfd f1,8(r1) ; fsubs f1,f1,f2 ; fadds f1,f1,f0 ; bl
 * The old body folded all of it into `fpr[1] = (f64)(f32)(stage + v)`: fpr[2] (the lfd constant),
 * ps1[1] and the FPSCR the two float ops write were all missing. */
u32 tls_native_fn_80075E94(CPUState* cpu) {
    const u32 self = cpu->gpr[31];
    const u32 frame = cpu->gpr[1];
    cpu->gpr[0] = mem_read32(cpu, self + 108u);             /* lwz r0,108(r31) */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[27] + 5832u);     /* lfd f2,5832(r27) */
    cpu->gpr[0] ^= 0x80000000u;                             /* xoris r0,r0,0x8000 */
    mem_write32(cpu, frame + 12u, cpu->gpr[0]);             /* stw r0,12(r1) */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, self + 92u);          /* lfs f0,92(r31) */
    cpu->ps1[0] = cpu->fpr[0];
    cpu->fpr[1] = tls_ldf64(cpu, frame + 8u);               /* lfd f1,8(r1) */
    ppc_fsubs(cpu, 1u, 1u, 2u);                             /* fsubs f1,f1,f2 */
    ppc_fadds(cpu, 1u, 1u, 0u);                             /* fadds f1,f1,f0 */
    cpu->lr = 0x80075EB8u;
    return 0x80695D84u;                                 /* bl runtime_clampDouble */
}

/* 0x80075EB8..0x80075ED8: same shape, staged word at 20(r1), lfs 88(r31), lfd f1,16(r1). */
u32 tls_native_fn_80075EB8(CPUState* cpu) {
    const u32 self = cpu->gpr[31];
    const u32 frame = cpu->gpr[1];
    cpu->gpr[0] = mem_read32(cpu, self + 104u);             /* lwz r0,104(r31) */
    cpu->gpr[28] = cpu->gpr[3];                             /* or r28,r3,r3 */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[27] + 5832u);     /* lfd f2,5832(r27) */
    cpu->gpr[0] ^= 0x80000000u;                             /* xoris r0,r0,0x8000 */
    mem_write32(cpu, frame + 20u, cpu->gpr[0]);             /* stw r0,20(r1) */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, self + 88u);          /* lfs f0,88(r31) */
    cpu->ps1[0] = cpu->fpr[0];
    cpu->fpr[1] = tls_ldf64(cpu, frame + 16u);              /* lfd f1,16(r1) */
    ppc_fsubs(cpu, 1u, 1u, 2u);                             /* fsubs f1,f1,f2 */
    ppc_fadds(cpu, 1u, 1u, 0u);                             /* fadds f1,f1,f0 */
    cpu->lr = 0x80075EE0u;
    return 0x80695D84u;
}

/* 0x80075EE0..0x80075F00: the constant is lfd f1 and the loaded coordinate is lfs f2, so the fold
 * hid fpr2 (the comparison's first casualty here) as well as ps1[1] and FPSCR. */
u32 tls_native_fn_80075EE0(CPUState* cpu) {
    const u32 self = cpu->gpr[31];
    const u32 frame = cpu->gpr[1];
    cpu->gpr[0] = mem_read32(cpu, self + 100u);             /* lwz r0,100(r31) */
    cpu->gpr[29] = cpu->gpr[3];                             /* or r29,r3,r3 */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[27] + 5832u);     /* lfd f1,5832(r27) */
    cpu->gpr[0] ^= 0x80000000u;                             /* xoris r0,r0,0x8000 */
    mem_write32(cpu, frame + 12u, cpu->gpr[0]);             /* stw r0,12(r1) */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, self + 92u);          /* lfs f2,92(r31) */
    cpu->ps1[2] = cpu->fpr[2];
    cpu->fpr[0] = tls_ldf64(cpu, frame + 8u);               /* lfd f0,8(r1) */
    ppc_fsubs(cpu, 0u, 0u, 1u);                             /* fsubs f0,f0,f1 */
    ppc_fadds(cpu, 1u, 2u, 0u);                             /* fadds f1,f2,f0 */
    cpu->lr = 0x80075F08u;
    return 0x80695D84u;
}

/* 0x80075F08..0x80075F28: the twin of the piece above with 20(r1) and lfs 88(r31). */
u32 tls_native_fn_80075F08(CPUState* cpu) {
    const u32 self = cpu->gpr[31];
    const u32 frame = cpu->gpr[1];
    cpu->gpr[0] = mem_read32(cpu, self + 96u);              /* lwz r0,96(r31) */
    cpu->gpr[30] = cpu->gpr[3];                             /* or r30,r3,r3 */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[27] + 5832u);     /* lfd f1,5832(r27) */
    cpu->gpr[0] ^= 0x80000000u;                             /* xoris r0,r0,0x8000 */
    mem_write32(cpu, frame + 20u, cpu->gpr[0]);             /* stw r0,20(r1) */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, self + 88u);          /* lfs f2,88(r31) */
    cpu->ps1[2] = cpu->fpr[2];
    cpu->fpr[0] = tls_ldf64(cpu, frame + 16u);              /* lfd f0,16(r1) */
    ppc_fsubs(cpu, 0u, 0u, 1u);                             /* fsubs f0,f0,f1 */
    ppc_fadds(cpu, 1u, 2u, 0u);                             /* fadds f1,f2,f0 */
    cpu->lr = 0x80075F30u;
    return 0x80695D84u;
}

u32 tls_native_fn_80075F30(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[30];                         /* or r4,r30,r30 */
    cpu->gpr[5] = cpu->gpr[29];                         /* or r5,r29,r29 */
    cpu->gpr[6] = cpu->gpr[28];                         /* or r6,r28,r28 */
    cpu->lr = 0x80075F40u;
    return 0x806185C0u;                                 /* bl GXSetScissor */
}

u32 tls_native_fn_80075F40(CPUState* cpu) {
    cpu->gpr[11] = cpu->gpr[1] + 48u;                   /* addi r11,r1,48 */
    cpu->lr = 0x80075F48u;
    return 0x80695EF8u;                                 /* bl _restgpr_27 */
}

u32 tls_native_fn_80075F48(CPUState* cpu) {
    const u32 frame = cpu->gpr[1];
    cpu->lr = mem_read32(cpu, frame + 52u);             /* lwz r0,52(r1); mtlr r0 */
    cpu->gpr[1] = frame + 48u;                          /* addi r1,r1,48 */
    return cpu->lr;                                     /* blr */
}
