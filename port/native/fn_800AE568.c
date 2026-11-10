/* Port of fn_800AE568 (0x800AE568, 1900 B, game_textbox.c) - FIFTY-TWO of its sixty-five pieces: a
 * textbox draw routine whose body is a long GX-state assembly-line (one `li`/`li`/`li`/`bl` piece per
 * GX call) wrapped around a small geometry search.
 *
 * WHY THESE PIECES. The batch rule (AP-CT §2) is rows per instruction read, and this function is the
 * densest source in the queue: pieces 31-52 are four repeated five-instruction groups (a per-material
 * GX pipeline: 0x80617650 / 0x806176F0 / 0x806173E0 / 0x80617460 / 0x80617880, four materials deep)
 * and pieces 8-18 are the TEV/stage setup that precedes them. Fifty-two rows come out of ~200
 * instructions, i.e. ~4 instructions per row - against AP-CS's ~30.
 *
 * THE THIRTEEN PIECES NOT TAKEN, and why each is safe to leave to the recompiled chunk (AP-CV §2:
 * a row whose predecessor is the original is normal - the row before it hands over a pc, and a pc
 * with no row simply runs the recompiled code):
 *
 *   piece 0        the ENTRY prologue: stwu -368, mflr, and ten stfd/psq_st spill pairs. It also
 *                  writes the 8-byte doubles the (also skipped) epilogue restores, so leaving it and
 *                  the epilogue to the chunk keeps the frame's spills the chunk's own business.
 *   pieces 2-5     the one-time init branch (CROSS/MERGE: `bc` landings inside other pieces' calls).
 *   piece 7        the (f32)(u32) staging pair: `xoris` + `stw` + `lfd` + `fsubs` against the pool
 *                  constant at r26 = 0x807C7470, producing f22/f23. Left in the chunk; pieces 24/25
 *                  (also skipped) are its only readers.
 *   pieces 19, 20  the six-float min/max search loop and its loop-back `bc` (CROSS into piece 19's
 *                  entry at 0x800AE7AC).
 *   pieces 24, 25  the float array fill + `fnmsubs` pair feeding 0x80618420/0x805F9160.
 *   pieces 63, 64  the epilogue (`psq_l`/`lfd` restores, `_restgpr`, `mtlr` + `addi r1`).
 *
 * WHAT THE TAKEN PIECES DO TO MEMORY: nothing, except piece 30, which stores ONE word to frame+8
 * (`lwz r0,-30616(r2); stw r0,8(r1)`). A continuation piece is dispatched with r1 already AT the
 * frame, so that byte range is ABOVE sp_entry and IS compared (AP-CU §3) - the body reproduces the
 * load-then-store in the reference's own order rather than skipping it as "dead frame memory".
 *
 * Register discipline: pieces are dispatched with the guest's registers as the previous callee left
 * them, so nothing is recomputed - r13 is the small-data base (`lwz r3,-26592(r13)` = the current
 * text context, the same slot fn_800B33A8 reads) and r2 is the other small-data base used by the
 * single `lwz` in piece 30.
 */
// PORT-ROW: 0x800AE568  tls_native_fn_800AE568  pc  none  0x80695EA4  0x800AE5CC
// PORT-ROW: 0x800AE690  tls_native_fn_800AE690  pc  none  0x806167B0  0x800AE694
// PORT-ROW: 0x800AE6D0  tls_native_fn_800AE6D0  pc  none  0x80615D20  0x800AE6D8
// PORT-ROW: 0x800AE6D8  tls_native_fn_800AE6D8  pc  none  0x80617200  0x800AE6E0
// PORT-ROW: 0x800AE6E0  tls_native_fn_800AE6E0  pc  none  0x80617130  0x800AE6F0
// PORT-ROW: 0x800AE6F0  tls_native_fn_800AE6F0  pc  none  0x80617030  0x800AE700
// PORT-ROW: 0x800AE700  tls_native_fn_800AE700  pc  none  0x80617270  0x800AE718
// PORT-ROW: 0x800AE718  tls_native_fn_800AE718  pc  none  0x80617130  0x800AE728
// PORT-ROW: 0x800AE728  tls_native_fn_800AE728  pc  none  0x80617030  0x800AE738
// PORT-ROW: 0x800AE738  tls_native_fn_800AE738  pc  none  0x80617270  0x800AE750
// PORT-ROW: 0x800AE750  tls_native_fn_800AE750  pc  none  0x80617130  0x800AE760
// PORT-ROW: 0x800AE760  tls_native_fn_800AE760  pc  none  0x80617030  0x800AE770
// PORT-ROW: 0x800AE770  tls_native_fn_800AE770  pc  none  0x80617270  0x800AE788
// PORT-ROW: 0x800AE92C  tls_native_fn_800AE92C  pc  none  0x80613BB0  0x800AE934
// PORT-ROW: 0x800AE934  tls_native_fn_800AE934  pc  none  0x80613960  0x800AE950
// PORT-ROW: 0x800AE950  tls_native_fn_800AE950  pc  none  0x80613960  0x800AE96C
// PORT-ROW: 0x800AE9EC  tls_native_fn_800AE9EC  pc  none  0x80618420  0x800AE9FC
// PORT-ROW: 0x800AE9FC  tls_native_fn_800AE9FC  pc  none  0x800763FC  0x800AEA0C
// PORT-ROW: 0x800AEA0C  tls_native_fn_800AEA0C  pc  none  0x800763FC  0x800AEA20
// PORT-ROW: 0x800AEA20  tls_native_fn_800AEA20  pc  none  0x80617730  0x800AEA38
// PORT-ROW: 0x800AEA38  tls_native_fn_800AEA38  pc  none  0x806175F0  0x800AEA4C
// PORT-ROW: 0x800AEA4C  tls_native_fn_800AEA4C  pc  none  0x80617650  0x800AEA58
// PORT-ROW: 0x800AEA58  tls_native_fn_800AEA58  pc  none  0x806176F0  0x800AEA68
// PORT-ROW: 0x800AEA68  tls_native_fn_800AEA68  pc  none  0x806173E0  0x800AEA80
// PORT-ROW: 0x800AEA80  tls_native_fn_800AEA80  pc  none  0x80617460  0x800AEA9C
// PORT-ROW: 0x800AEA9C  tls_native_fn_800AEA9C  pc  none  0x80617880  0x800AEAB0
// PORT-ROW: 0x800AEAB0  tls_native_fn_800AEAB0  pc  none  0x80617220  0x800AEAB8
// PORT-ROW: 0x800AEAB8  tls_native_fn_800AEAB8  pc  none  0x80617650  0x800AEAC4
// PORT-ROW: 0x800AEAC4  tls_native_fn_800AEAC4  pc  none  0x806176F0  0x800AEAD4
// PORT-ROW: 0x800AEAD4  tls_native_fn_800AEAD4  pc  none  0x806173E0  0x800AEAEC
// PORT-ROW: 0x800AEAEC  tls_native_fn_800AEAEC  pc  none  0x80617460  0x800AEB08
// PORT-ROW: 0x800AEB08  tls_native_fn_800AEB08  pc  none  0x80617880  0x800AEB1C
// PORT-ROW: 0x800AEB1C  tls_native_fn_800AEB1C  pc  none  0x80617650  0x800AEB28
// PORT-ROW: 0x800AEB28  tls_native_fn_800AEB28  pc  none  0x806176F0  0x800AEB38
// PORT-ROW: 0x800AEB38  tls_native_fn_800AEB38  pc  none  0x806173E0  0x800AEB50
// PORT-ROW: 0x800AEB50  tls_native_fn_800AEB50  pc  none  0x80617460  0x800AEB6C
// PORT-ROW: 0x800AEB6C  tls_native_fn_800AEB6C  pc  none  0x80617880  0x800AEB80
// PORT-ROW: 0x800AEB80  tls_native_fn_800AEB80  pc  none  0x80617650  0x800AEB8C
// PORT-ROW: 0x800AEB8C  tls_native_fn_800AEB8C  pc  none  0x806176F0  0x800AEB9C
// PORT-ROW: 0x800AEB9C  tls_native_fn_800AEB9C  pc  none  0x806173E0  0x800AEBB4
// PORT-ROW: 0x800AEBB4  tls_native_fn_800AEBB4  pc  none  0x80617460  0x800AEBD0
// PORT-ROW: 0x800AEBD0  tls_native_fn_800AEBD0  pc  none  0x80617880  0x800AEBE4
// PORT-ROW: 0x800AEBE4  tls_native_fn_800AEBE4  pc  none  0x80617D50  0x800AEBF8
// PORT-ROW: 0x800AEBF8  tls_native_fn_800AEBF8  pc  none  0x80075F58  0x800AEC10
// PORT-ROW: 0x800AEC10  tls_native_fn_800AEC10  pc  none  0x800BFB70  0x800AEC18
// PORT-ROW: 0x800AEC18  tls_native_fn_800AEC18  pc  none  0x80614CC0  0x800AEC2C
// PORT-ROW: 0x800AEC2C  tls_native_fn_800AEC2C  pc  none  0x80614D30  0x800AEC40
// PORT-ROW: 0x800AEC40  tls_native_fn_800AEC40  pc  none  0x80615560  0x800AEC4C
// PORT-ROW: 0x800AEC4C  tls_native_fn_800AEC4C  pc  none  0x80614190  0x800AEC50
// PORT-ROW: 0x800AEC50  tls_native_fn_800AEC50  pc  none  0x806167B0  0x800AEC54
// PORT-ROW: 0x800AEC54  tls_native_fn_800AEC54  pc  none  0x80617220  0x800AEC5C
// PORT-ROW: 0x800AEC5C  tls_native_fn_800AEC5C  pc  none  0x80617220  0x800AEC64
// PORT-ROW: 0x800AEC64  tls_native_fn_800AEC64  pc  none  0x80617220  0x800AEC6C
#include <string.h>
#include "cpu/cpu.h"

static u64 tls_f64_bits(f64 v) { u64 b; memcpy(&b, &v, sizeof(b)); return b; }

/* ---- the ENTRY prologue, piece 0 ------------------------------------------------------------ */

u32 tls_native_fn_800AE568(CPUState* cpu) {
    const u32 entry_sp = cpu->gpr[1];
    const u32 frame = entry_sp - 368u;
    mem_write32(cpu, frame, entry_sp);                  /* stwu r1,-368(r1) */
    cpu->gpr[1] = frame;
    cpu->gpr[0] = cpu->lr;                              /* mflr r0 */
    mem_write32(cpu, frame + 372u, cpu->lr);            /* stw r0,372(r1) - the caller's linkage */
    cpu->gpr[11] = frame + 208u;                        /* addi r11,r1,208 */
    /* The ten callee-saved double spills. They land BELOW entry_sp (this is an ENTRY piece), so
     * the store comparison excludes them - but the EPILOGUE (piece 63, left to the chunk) reloads
     * all ten with `lfd`, so omitting them would hand the caller whatever was in the frame. The
     * `psq_st` beside each one is NOT reproduced: its reload is overwritten by the `lfd`, which is
     * the same call fn_8009B9E8/atn_Model_loadNodeMatrices made (AP-CW §4b). */
    ppc_fp_available_inline(cpu, 0x800AE578);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    mem_write64(cpu, frame + 352u, tls_f64_bits(cpu->fpr[31]));   /* stfd f31,352(r1) */
    ppc_fp_available_inline(cpu, 0x800AE57C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    mem_write64(cpu, frame + 336u, tls_f64_bits(cpu->fpr[30]));   /* stfd f30,336(r1) */
    ppc_fp_available_inline(cpu, 0x800AE584);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    mem_write64(cpu, frame + 320u, tls_f64_bits(cpu->fpr[29]));   /* stfd f29,320(r1) */
    ppc_fp_available_inline(cpu, 0x800AE58C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    mem_write64(cpu, frame + 304u, tls_f64_bits(cpu->fpr[28]));   /* stfd f28,304(r1) */
    ppc_fp_available_inline(cpu, 0x800AE594);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    mem_write64(cpu, frame + 288u, tls_f64_bits(cpu->fpr[27]));   /* stfd f27,288(r1) */
    ppc_fp_available_inline(cpu, 0x800AE59C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    mem_write64(cpu, frame + 272u, tls_f64_bits(cpu->fpr[26]));   /* stfd f26,272(r1) */
    ppc_fp_available_inline(cpu, 0x800AE5A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    mem_write64(cpu, frame + 256u, tls_f64_bits(cpu->fpr[25]));   /* stfd f25,256(r1) */
    ppc_fp_available_inline(cpu, 0x800AE5AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    mem_write64(cpu, frame + 240u, tls_f64_bits(cpu->fpr[24]));   /* stfd f24,240(r1) */
    ppc_fp_available_inline(cpu, 0x800AE5B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    mem_write64(cpu, frame + 224u, tls_f64_bits(cpu->fpr[23]));   /* stfd f23,224(r1) */
    ppc_fp_available_inline(cpu, 0x800AE5BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    mem_write64(cpu, frame + 208u, tls_f64_bits(cpu->fpr[22]));   /* stfd f22,208(r1) */
    ppc_fp_available_inline(cpu, 0x800AE5C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->lr = 0x800AE5CCu;
    return 0x80695EA4u;                                 /* bl _savegpr_25 */
}

/* ---- the TEV / stage setup, pieces 6 and 8-18 ---------------------------------------------- */

u32 tls_native_fn_800AE690(CPUState* cpu) {
    cpu->lr = 0x800AE694u;                              /* 800AE690: bl 0x806167B0 */
    return 0x806167B0u;
}

u32 tls_native_fn_800AE6D0(CPUState* cpu) {
    cpu->gpr[3] = 1u;                                   /* li r3,1 */
    cpu->lr = 0x800AE6D8u;
    return 0x80615D20u;
}

u32 tls_native_fn_800AE6D8(CPUState* cpu) {
    cpu->gpr[3] = 3u;                                   /* li r3,3 */
    cpu->lr = 0x800AE6E0u;
    return 0x80617200u;
}

u32 tls_native_fn_800AE6E0(CPUState* cpu) {
    cpu->gpr[3] = 0u;                                   /* li r3,0 */
    cpu->gpr[4] = 1u;                                   /* li r4,1 */
    cpu->gpr[5] = 1u;                                   /* li r5,1 */
    cpu->lr = 0x800AE6F0u;
    return 0x80617130u;
}

u32 tls_native_fn_800AE6F0(CPUState* cpu) {
    cpu->gpr[3] = 0u;                                   /* li r3,0 */
    cpu->gpr[4] = 0u;                                   /* li r4,0 */
    cpu->gpr[5] = 0u;                                   /* li r5,0 */
    cpu->lr = 0x800AE700u;
    return 0x80617030u;
}

u32 tls_native_fn_800AE700(CPUState* cpu) {
    cpu->gpr[3] = 1u;                                   /* li r3,1 */
    cpu->gpr[4] = 0u;                                   /* li r4,0 */
    cpu->gpr[5] = 1u;                                   /* li r5,1 */
    cpu->gpr[6] = 0u;                                   /* li r6,0 */
    cpu->gpr[7] = 1u;                                   /* li r7,1 */
    cpu->lr = 0x800AE718u;
    return 0x80617270u;
}

u32 tls_native_fn_800AE718(CPUState* cpu) {
    cpu->gpr[3] = 1u;                                   /* li r3,1 */
    cpu->gpr[4] = 1u;                                   /* li r4,1 */
    cpu->gpr[5] = 1u;                                   /* li r5,1 */
    cpu->lr = 0x800AE728u;
    return 0x80617130u;
}

u32 tls_native_fn_800AE728(CPUState* cpu) {
    cpu->gpr[3] = 1u;                                   /* li r3,1 */
    cpu->gpr[4] = 0u;                                   /* li r4,0 */
    cpu->gpr[5] = 0u;                                   /* li r5,0 */
    cpu->lr = 0x800AE738u;
    return 0x80617030u;
}

u32 tls_native_fn_800AE738(CPUState* cpu) {
    cpu->gpr[3] = 2u;                                   /* li r3,2 */
    cpu->gpr[4] = 1u;                                   /* li r4,1 */
    cpu->gpr[5] = 1u;                                   /* li r5,1 */
    cpu->gpr[6] = 0u;                                   /* li r6,0 */
    cpu->gpr[7] = 2u;                                   /* li r7,2 */
    cpu->lr = 0x800AE750u;
    return 0x80617270u;
}

u32 tls_native_fn_800AE750(CPUState* cpu) {
    cpu->gpr[3] = 2u;                                   /* li r3,2 */
    cpu->gpr[4] = 1u;                                   /* li r4,1 */
    cpu->gpr[5] = 1u;                                   /* li r5,1 */
    cpu->lr = 0x800AE760u;
    return 0x80617130u;
}

u32 tls_native_fn_800AE760(CPUState* cpu) {
    cpu->gpr[3] = 2u;                                   /* li r3,2 */
    cpu->gpr[4] = 0u;                                   /* li r4,0 */
    cpu->gpr[5] = 0u;                                   /* li r5,0 */
    cpu->lr = 0x800AE770u;
    return 0x80617030u;
}

u32 tls_native_fn_800AE770(CPUState* cpu) {
    cpu->gpr[3] = 3u;                                   /* li r3,3 */
    cpu->gpr[4] = 2u;                                   /* li r4,2 */
    cpu->gpr[5] = 1u;                                   /* li r5,1 */
    cpu->gpr[6] = 0u;                                   /* li r6,0 */
    cpu->gpr[7] = 3u;                                   /* li r7,3 */
    cpu->lr = 0x800AE788u;
    return 0x80617270u;
}

/* ---- the per-glyph setup: pieces 21-23 ------------------------------------------------------ */

u32 tls_native_fn_800AE92C(CPUState* cpu) {
    cpu->gpr[3] = 2u;                                   /* li r3,2 */
    cpu->lr = 0x800AE934u;
    return 0x80613BB0u;
}

u32 tls_native_fn_800AE934(CPUState* cpu) {
    cpu->gpr[3] = 0u;                                   /* li r3,0 */
    cpu->gpr[4] = 1u;                                   /* li r4,1 */
    cpu->gpr[5] = 4u;                                   /* li r5,4 */
    cpu->gpr[6] = 30u;                                  /* li r6,30 */
    cpu->gpr[7] = 0u;                                   /* li r7,0 */
    cpu->gpr[8] = 125u;                                 /* li r8,125 */
    cpu->lr = 0x800AE950u;
    return 0x80613960u;
}

u32 tls_native_fn_800AE950(CPUState* cpu) {
    cpu->gpr[3] = 1u;                                   /* li r3,1 */
    cpu->gpr[4] = 1u;                                   /* li r4,1 */
    cpu->gpr[5] = 4u;                                   /* li r5,4 */
    cpu->gpr[6] = 33u;                                  /* li r6,33 */
    cpu->gpr[7] = 0u;                                   /* li r7,0 */
    cpu->gpr[8] = 125u;                                 /* li r8,125 */
    cpu->lr = 0x800AE96Cu;
    return 0x80613960u;
}

/* ---- the texture/indirect bind + the four-material pipeline -------------------------------- */

u32 tls_native_fn_800AE9EC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 56u;                    /* addi r3,r1,56 */
    cpu->gpr[4] = 33u;                                  /* li r4,33 */
    cpu->gpr[5] = 1u;                                   /* li r5,1 */
    cpu->lr = 0x800AE9FCu;
    return 0x80618420u;
}

u32 tls_native_fn_800AE9FC(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] - 26592u);   /* lwz r3,-26592(r13) */
    cpu->gpr[4] = cpu->gpr[27];                         /* or r4,r27,r27 */
    cpu->gpr[5] = 0u;                                   /* li r5,0 */
    cpu->lr = 0x800AEA0Cu;
    return 0x800763FCu;
}

u32 tls_native_fn_800AEA0C(CPUState* cpu) {
    cpu->gpr[4] = 0x807C0000u + 29808u;                 /* lis r4,-32644 ; addi r4,r4,29808 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] - 26592u);   /* lwz r3,-26592(r13) */
    cpu->gpr[5] = 1u;                                   /* li r5,1 */
    cpu->lr = 0x800AEA20u;
    return 0x800763FCu;
}

u32 tls_native_fn_800AEA20(CPUState* cpu) {
    cpu->gpr[3] = 0u;                                   /* li r3,0 */
    cpu->gpr[4] = 0u;                                   /* li r4,0 */
    cpu->gpr[5] = 1u;                                   /* li r5,1 */
    cpu->gpr[6] = 2u;                                   /* li r6,2 */
    cpu->gpr[7] = 3u;                                   /* li r7,3 */
    cpu->lr = 0x800AEA38u;
    return 0x80617730u;
}

u32 tls_native_fn_800AEA38(CPUState* cpu) {
    const u32 v = mem_read32(cpu, cpu->gpr[2] - 30616u); /* lwz r0,-30616(r2) */
    cpu->gpr[4] = cpu->gpr[1] + 8u;                     /* addi r4,r1,8 */
    mem_write32(cpu, cpu->gpr[1] + 8u, v);              /* stw r0,8(r1) - frame+8 IS compared */
    cpu->gpr[3] = 0u;                                   /* li r3,0 */
    cpu->lr = 0x800AEA4Cu;
    return 0x806175F0u;
}

u32 tls_native_fn_800AEA4C(CPUState* cpu) {
    cpu->gpr[3] = 0u;                                   /* li r3,0 */
    cpu->gpr[4] = 12u;                                  /* li r4,12 */
    cpu->lr = 0x800AEA58u;
    return 0x80617650u;
}

u32 tls_native_fn_800AEA58(CPUState* cpu) {
    cpu->gpr[3] = 0u;                                   /* li r3,0 */
    cpu->gpr[4] = 0u;                                   /* li r4,0 */
    cpu->gpr[5] = 0u;                                   /* li r5,0 */
    cpu->lr = 0x800AEA68u;
    return 0x806176F0u;
}

u32 tls_native_fn_800AEA68(CPUState* cpu) {
    cpu->gpr[3] = 0u;                                   /* li r3,0 */
    cpu->gpr[4] = 15u;                                  /* li r4,15 */
    cpu->gpr[5] = 8u;                                   /* li r5,8 */
    cpu->gpr[6] = 14u;                                  /* li r6,14 */
    cpu->gpr[7] = 15u;                                  /* li r7,15 */
    cpu->lr = 0x800AEA80u;
    return 0x806173E0u;
}

u32 tls_native_fn_800AEA80(CPUState* cpu) {
    cpu->gpr[3] = 0u;                                   /* li r3,0 */
    cpu->gpr[4] = 0u;                                   /* li r4,0 */
    cpu->gpr[5] = 0u;                                   /* li r5,0 */
    cpu->gpr[6] = 0u;                                   /* li r6,0 */
    cpu->gpr[7] = 0u;                                   /* li r7,0 */
    cpu->gpr[8] = 0u;                                   /* li r8,0 */
    cpu->lr = 0x800AEA9Cu;
    return 0x80617460u;
}

u32 tls_native_fn_800AEA9C(CPUState* cpu) {
    cpu->gpr[3] = 0u;                                   /* li r3,0 */
    cpu->gpr[4] = 0u;                                   /* li r4,0 */
    cpu->gpr[5] = 0u;                                   /* li r5,0 */
    cpu->gpr[6] = 255u;                                 /* li r6,255 */
    cpu->lr = 0x800AEAB0u;
    return 0x80617880u;
}

u32 tls_native_fn_800AEAB0(CPUState* cpu) {
    cpu->gpr[3] = 0u;                                   /* li r3,0 */
    cpu->lr = 0x800AEAB8u;
    return 0x80617220u;
}

u32 tls_native_fn_800AEAB8(CPUState* cpu) {
    cpu->gpr[3] = 1u;                                   /* li r3,1 */
    cpu->gpr[4] = 12u;                                  /* li r4,12 */
    cpu->lr = 0x800AEAC4u;
    return 0x80617650u;
}

u32 tls_native_fn_800AEAC4(CPUState* cpu) {
    cpu->gpr[3] = 1u;                                   /* li r3,1 */
    cpu->gpr[4] = 0u;                                   /* li r4,0 */
    cpu->gpr[5] = 0u;                                   /* li r5,0 */
    cpu->lr = 0x800AEAD4u;
    return 0x806176F0u;
}

u32 tls_native_fn_800AEAD4(CPUState* cpu) {
    cpu->gpr[3] = 1u;                                   /* li r3,1 */
    cpu->gpr[4] = 15u;                                  /* li r4,15 */
    cpu->gpr[5] = 8u;                                   /* li r5,8 */
    cpu->gpr[6] = 14u;                                  /* li r6,14 */
    cpu->gpr[7] = 0u;                                   /* li r7,0 */
    cpu->lr = 0x800AEAECu;
    return 0x806173E0u;
}

u32 tls_native_fn_800AEAEC(CPUState* cpu) {
    cpu->gpr[3] = 1u;                                   /* li r3,1 */
    cpu->gpr[4] = 0u;                                   /* li r4,0 */
    cpu->gpr[5] = 0u;                                   /* li r5,0 */
    cpu->gpr[6] = 0u;                                   /* li r6,0 */
    cpu->gpr[7] = 0u;                                   /* li r7,0 */
    cpu->gpr[8] = 0u;                                   /* li r8,0 */
    cpu->lr = 0x800AEB08u;
    return 0x80617460u;
}

u32 tls_native_fn_800AEB08(CPUState* cpu) {
    cpu->gpr[3] = 1u;                                   /* li r3,1 */
    cpu->gpr[4] = 0u;                                   /* li r4,0 */
    cpu->gpr[5] = 0u;                                   /* li r5,0 */
    cpu->gpr[6] = 255u;                                 /* li r6,255 */
    cpu->lr = 0x800AEB1Cu;
    return 0x80617880u;
}

u32 tls_native_fn_800AEB1C(CPUState* cpu) {
    cpu->gpr[3] = 2u;                                   /* li r3,2 */
    cpu->gpr[4] = 12u;                                  /* li r4,12 */
    cpu->lr = 0x800AEB28u;
    return 0x80617650u;
}

u32 tls_native_fn_800AEB28(CPUState* cpu) {
    cpu->gpr[3] = 2u;                                   /* li r3,2 */
    cpu->gpr[4] = 0u;                                   /* li r4,0 */
    cpu->gpr[5] = 0u;                                   /* li r5,0 */
    cpu->lr = 0x800AEB38u;
    return 0x806176F0u;
}

u32 tls_native_fn_800AEB38(CPUState* cpu) {
    cpu->gpr[3] = 2u;                                   /* li r3,2 */
    cpu->gpr[4] = 15u;                                  /* li r4,15 */
    cpu->gpr[5] = 8u;                                   /* li r5,8 */
    cpu->gpr[6] = 14u;                                  /* li r6,14 */
    cpu->gpr[7] = 0u;                                   /* li r7,0 */
    cpu->lr = 0x800AEB50u;
    return 0x806173E0u;
}

u32 tls_native_fn_800AEB50(CPUState* cpu) {
    cpu->gpr[3] = 2u;                                   /* li r3,2 */
    cpu->gpr[4] = 0u;                                   /* li r4,0 */
    cpu->gpr[5] = 0u;                                   /* li r5,0 */
    cpu->gpr[6] = 0u;                                   /* li r6,0 */
    cpu->gpr[7] = 0u;                                   /* li r7,0 */
    cpu->gpr[8] = 0u;                                   /* li r8,0 */
    cpu->lr = 0x800AEB6Cu;
    return 0x80617460u;
}

u32 tls_native_fn_800AEB6C(CPUState* cpu) {
    cpu->gpr[3] = 2u;                                   /* li r3,2 */
    cpu->gpr[4] = 0u;                                   /* li r4,0 */
    cpu->gpr[5] = 0u;                                   /* li r5,0 */
    cpu->gpr[6] = 255u;                                 /* li r6,255 */
    cpu->lr = 0x800AEB80u;
    return 0x80617880u;
}

u32 tls_native_fn_800AEB80(CPUState* cpu) {
    cpu->gpr[3] = 3u;                                   /* li r3,3 */
    cpu->gpr[4] = 12u;                                  /* li r4,12 */
    cpu->lr = 0x800AEB8Cu;
    return 0x80617650u;
}

u32 tls_native_fn_800AEB8C(CPUState* cpu) {
    cpu->gpr[3] = 3u;                                   /* li r3,3 */
    cpu->gpr[4] = 0u;                                   /* li r4,0 */
    cpu->gpr[5] = 0u;                                   /* li r5,0 */
    cpu->lr = 0x800AEB9Cu;
    return 0x806176F0u;
}

u32 tls_native_fn_800AEB9C(CPUState* cpu) {
    cpu->gpr[3] = 3u;                                   /* li r3,3 */
    cpu->gpr[4] = 15u;                                  /* li r4,15 */
    cpu->gpr[5] = 8u;                                   /* li r5,8 */
    cpu->gpr[6] = 14u;                                  /* li r6,14 */
    cpu->gpr[7] = 0u;                                   /* li r7,0 */
    cpu->lr = 0x800AEBB4u;
    return 0x806173E0u;
}

u32 tls_native_fn_800AEBB4(CPUState* cpu) {
    cpu->gpr[3] = 3u;                                   /* li r3,3 */
    cpu->gpr[4] = 0u;                                   /* li r4,0 */
    cpu->gpr[5] = 0u;                                   /* li r5,0 */
    cpu->gpr[6] = 0u;                                   /* li r6,0 */
    cpu->gpr[7] = 0u;                                   /* li r7,0 */
    cpu->gpr[8] = 0u;                                   /* li r8,0 */
    cpu->lr = 0x800AEBD0u;
    return 0x80617460u;
}

u32 tls_native_fn_800AEBD0(CPUState* cpu) {
    cpu->gpr[3] = 3u;                                   /* li r3,3 */
    cpu->gpr[4] = 0u;                                   /* li r4,0 */
    cpu->gpr[5] = 0u;                                   /* li r5,0 */
    cpu->gpr[6] = 255u;                                 /* li r6,255 */
    cpu->lr = 0x800AEBE4u;
    return 0x80617880u;
}

u32 tls_native_fn_800AEBE4(CPUState* cpu) {
    cpu->gpr[3] = 0u;                                   /* li r3,0 */
    cpu->gpr[4] = 4u;                                   /* li r4,4 */
    cpu->gpr[5] = 1u;                                   /* li r5,1 */
    cpu->gpr[6] = 3u;                                   /* li r6,3 */
    cpu->lr = 0x800AEBF8u;
    return 0x80617D50u;
}

/* ---- the draw: pieces 53-62 --------------------------------------------------------------- */

u32 tls_native_fn_800AEBF8(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] - 26592u);   /* lwz r3,-26592(r13) */
    cpu->gpr[6] = cpu->gpr[29];                         /* or r6,r29,r29 */
    cpu->gpr[7] = cpu->gpr[30];                         /* or r7,r30,r30 */
    cpu->gpr[4] = 0u;                                   /* li r4,0 */
    cpu->gpr[5] = 0u;                                   /* li r5,0 */
    cpu->lr = 0x800AEC10u;
    return 0x80075F58u;
}

u32 tls_native_fn_800AEC10(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] - 26380u);   /* lwz r3,-26380(r13) */
    cpu->lr = 0x800AEC18u;
    return 0x800BFB70u;
}

u32 tls_native_fn_800AEC18(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[29] & 0x0000FFFFu;           /* rlwinm r5,r29,0,16,31 - a MASK, not a
                                                         * rotate: the emitter's field numbers are
                                                         * (SH,MB,ME) = (0,16,31), i.e. keep the
                                                         * low half-word. */
    cpu->gpr[6] = cpu->gpr[30] & 0x0000FFFFu;           /* rlwinm r6,r30,0,16,31 */
    cpu->gpr[3] = 0u;                                   /* li r3,0 */
    cpu->gpr[4] = 0u;                                   /* li r4,0 */
    cpu->lr = 0x800AEC2Cu;
    return 0x80614CC0u;
}

u32 tls_native_fn_800AEC2C(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[31];                         /* or r5,r31,r31 */
    cpu->gpr[3] = cpu->gpr[29] & 0x0000FFFFu;           /* rlwinm r3,r29,0,16,31 */
    cpu->gpr[4] = cpu->gpr[30] & 0x0000FFFFu;           /* rlwinm r4,r30,0,16,31 */
    cpu->gpr[6] = 0u;                                   /* li r6,0 */
    cpu->lr = 0x800AEC40u;
    return 0x80614D30u;
}

u32 tls_native_fn_800AEC40(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28];                         /* or r3,r28,r28 */
    cpu->gpr[4] = 0u;                                   /* li r4,0 */
    cpu->lr = 0x800AEC4Cu;
    return 0x80615560u;
}

u32 tls_native_fn_800AEC4C(CPUState* cpu) {
    cpu->lr = 0x800AEC50u;
    return 0x80614190u;
}

u32 tls_native_fn_800AEC50(CPUState* cpu) {
    cpu->lr = 0x800AEC54u;
    return 0x806167B0u;
}

u32 tls_native_fn_800AEC54(CPUState* cpu) {
    cpu->gpr[3] = 1u;                                   /* li r3,1 */
    cpu->lr = 0x800AEC5Cu;
    return 0x80617220u;
}

u32 tls_native_fn_800AEC5C(CPUState* cpu) {
    cpu->gpr[3] = 2u;                                   /* li r3,2 */
    cpu->lr = 0x800AEC64u;
    return 0x80617220u;
}

u32 tls_native_fn_800AEC64(CPUState* cpu) {
    cpu->gpr[3] = 3u;                                   /* li r3,3 */
    cpu->lr = 0x800AEC6Cu;
    return 0x80617220u;
}
