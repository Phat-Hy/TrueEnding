/* Port of gx_drawScreenQuad (0x80071E04, 2832 B, game_sequence.c) - NINETY-SIX of its 119 pieces: every
 * piece the plan's instruction stream lets a mechanical translator render, i.e. everything that is
 * `li`/`or`/`addi`/`lwz`/`lfs`/`stw`/`stfs` and then a cross-chunk `bl`.
 *
 * THIS FILE IS EMITTED, NOT TYPED. `tools/port_emit_pieces.py` reads `port_split_bl.py --plan --asm`
 * and renders each instruction through a fixed table; a piece whose stream contains anything the table
 * does not model is REFUSED rather than approximated. 23 pieces were refused here, and every refusal is
 * an honest "not yet": the entry prologue (0, stwu), the staged-int pairs and pool loads (1-6, 51-55,
 * `lis`/`xoris`/`lfd`), the branch chains (69-74, 97, 102, `cmpwi`/`b`), the string-literal address
 * builds (72, 74, `lis`), a float move (107, `fmr`), an `oris` (116) and the return piece (118).
 * Reading the emitted bodies is still the review step - the generator cannot know what a piece MEANS -
 * but transcription is no longer a source of error, and the gate checks every row anyway (pc, lr, and
 * the stores byte for byte).
 *
 * WHAT IT IS. A 2D quad draw: pieces 10-16 and 26-45 are per-material GX state (`li` x6 + `bl` into the
 * 0x80613xxx/0x80614xxx/0x80617xxx wrappers), pieces 17-25 are the TEV/stage setup, and the long run of
 * four-instruction traffic pieces 46-90 is the quad's vertex/texcoord stream. This is the hottest
 * function still unmigrated (coverage rank 26, 381 217 samples), so each row is worth far more
 * dispatches than the same row on a textbox path - the point AP-CW made for render-path rows.
 *
 * The two frame stores (pieces 7-9 write `stw r30,N(r29)` into the record at r29, and 8 stores f0 into
 * the frame at r1+32..44) are reproduced in the reference's own order: a continuation piece is
 * dispatched with r1 at the frame, so those bytes ARE compared (AP-CU 3).
 */
// PORT-ROW: 0x80071F64  tls_native_fn_80071F64  pc  none  0x806185C0  0x80071F74
// PORT-ROW: 0x80071F74  tls_native_fn_80071F74  pc  none  0x8009BF3C  0x80071F9C
// PORT-ROW: 0x80071F9C  tls_native_fn_80071F9C  pc  none  0x80613960  0x80071FF8
// PORT-ROW: 0x80071FF8  tls_native_fn_80071FF8  pc  none  0x80613960  0x80072014
// PORT-ROW: 0x80072014  tls_native_fn_80072014  pc  none  0x80613960  0x80072030
// PORT-ROW: 0x80072030  tls_native_fn_80072030  pc  none  0x80613960  0x8007204C
// PORT-ROW: 0x8007204C  tls_native_fn_8007204C  pc  none  0x80613960  0x80072068
// PORT-ROW: 0x80072068  tls_native_fn_80072068  pc  none  0x80613960  0x80072084
// PORT-ROW: 0x80072084  tls_native_fn_80072084  pc  none  0x80613960  0x800720A0
// PORT-ROW: 0x800720A0  tls_native_fn_800720A0  pc  none  0x80613960  0x800720BC
// PORT-ROW: 0x800720BC  tls_native_fn_800720BC  pc  none  0x80613BB0  0x800720C4
// PORT-ROW: 0x800720C4  tls_native_fn_800720C4  pc  none  0x806134E0  0x800720C8
// PORT-ROW: 0x800720C8  tls_native_fn_800720C8  pc  none  0x80613950  0x800720CC
// PORT-ROW: 0x800720CC  tls_native_fn_800720CC  pc  none  0x806149C0  0x800720D8
// PORT-ROW: 0x800720D8  tls_native_fn_800720D8  pc  none  0x80614A00  0x800720E4
// PORT-ROW: 0x800720E4  tls_native_fn_800720E4  pc  none  0x80614A40  0x800720F4
// PORT-ROW: 0x800720F4  tls_native_fn_800720F4  pc  none  0x80614A40  0x80072104
// PORT-ROW: 0x80072104  tls_native_fn_80072104  pc  none  0x80614A40  0x80072114
// PORT-ROW: 0x80072114  tls_native_fn_80072114  pc  none  0x80614A40  0x80072124
// PORT-ROW: 0x80072124  tls_native_fn_80072124  pc  none  0x80614A40  0x80072134
// PORT-ROW: 0x80072134  tls_native_fn_80072134  pc  none  0x80614A40  0x80072144
// PORT-ROW: 0x80072144  tls_native_fn_80072144  pc  none  0x80614A40  0x80072154
// PORT-ROW: 0x80072154  tls_native_fn_80072154  pc  none  0x80614A40  0x80072164
// PORT-ROW: 0x80072164  tls_native_fn_80072164  pc  none  0x80616840  0x80072178
// PORT-ROW: 0x80072178  tls_native_fn_80072178  pc  none  0x806168C0  0x80072188
// PORT-ROW: 0x80072188  tls_native_fn_80072188  pc  none  0x80616840  0x8007219C
// PORT-ROW: 0x8007219C  tls_native_fn_8007219C  pc  none  0x806168C0  0x800721AC
// PORT-ROW: 0x800721AC  tls_native_fn_800721AC  pc  none  0x80616840  0x800721C0
// PORT-ROW: 0x800721C0  tls_native_fn_800721C0  pc  none  0x806168C0  0x800721D0
// PORT-ROW: 0x800721D0  tls_native_fn_800721D0  pc  none  0x80616840  0x800721E4
// PORT-ROW: 0x800721E4  tls_native_fn_800721E4  pc  none  0x806168C0  0x800721F4
// PORT-ROW: 0x800721F4  tls_native_fn_800721F4  pc  none  0x80616840  0x80072208
// PORT-ROW: 0x80072208  tls_native_fn_80072208  pc  none  0x806168C0  0x80072218
// PORT-ROW: 0x80072218  tls_native_fn_80072218  pc  none  0x80616840  0x8007222C
// PORT-ROW: 0x8007222C  tls_native_fn_8007222C  pc  none  0x806168C0  0x8007223C
// PORT-ROW: 0x8007223C  tls_native_fn_8007223C  pc  none  0x80616840  0x80072250
// PORT-ROW: 0x80072250  tls_native_fn_80072250  pc  none  0x806168C0  0x80072260
// PORT-ROW: 0x80072260  tls_native_fn_80072260  pc  none  0x80616840  0x80072274
// PORT-ROW: 0x80072274  tls_native_fn_80072274  pc  none  0x806168C0  0x80072284
// PORT-ROW: 0x80072284  tls_native_fn_80072284  pc  none  0x80618350  0x800722C8
// PORT-ROW: 0x800722C8  tls_native_fn_800722C8  pc  none  0x806183A0  0x800722D4
// PORT-ROW: 0x800722D4  tls_native_fn_800722D4  pc  none  0x80618400  0x800722DC
// PORT-ROW: 0x800722DC  tls_native_fn_800722DC  pc  none  0x80618420  0x800722EC
// PORT-ROW: 0x800722EC  tls_native_fn_800722EC  pc  none  0x80618420  0x800722FC
// PORT-ROW: 0x80072414  tls_native_fn_80072414  pc  none  0x806185C0  0x80072424
// PORT-ROW: 0x80072424  tls_native_fn_80072424  pc  none  0x80614AB0  0x8007242C
// PORT-ROW: 0x8007242C  tls_native_fn_8007242C  pc  none  0x80614A80  0x80072434
// PORT-ROW: 0x80072434  tls_native_fn_80072434  pc  none  0x80618670  0x8007243C
// PORT-ROW: 0x8007243C  tls_native_fn_8007243C  pc  none  0x80618630  0x80072448
// PORT-ROW: 0x80072448  tls_native_fn_80072448  pc  none  0x80615D20  0x80072450
// PORT-ROW: 0x80072450  tls_native_fn_80072450  pc  none  0x80615D50  0x80072470
// PORT-ROW: 0x80072470  tls_native_fn_80072470  pc  none  0x80615B60  0x80072480
// PORT-ROW: 0x80072480  tls_native_fn_80072480  pc  none  0x80615C40  0x80072494
// PORT-ROW: 0x80072494  tls_native_fn_80072494  pc  none  0x80615D50  0x800724B4
// PORT-ROW: 0x800724B4  tls_native_fn_800724B4  pc  none  0x80615B60  0x800724C4
// PORT-ROW: 0x800724C4  tls_native_fn_800724C4  pc  none  0x80615C40  0x800724D8
// PORT-ROW: 0x800724D8  tls_native_fn_800724D8  pc  none  0x806167B0  0x800724DC
// PORT-ROW: 0x800725C4  tls_native_fn_800725C4  pc  none  0x80617880  0x800725D8
// PORT-ROW: 0x800725D8  tls_native_fn_800725D8  pc  none  0x80617880  0x800725EC
// PORT-ROW: 0x800725EC  tls_native_fn_800725EC  pc  none  0x80617880  0x80072600
// PORT-ROW: 0x80072600  tls_native_fn_80072600  pc  none  0x80617880  0x80072614
// PORT-ROW: 0x80072614  tls_native_fn_80072614  pc  none  0x80617880  0x80072628
// PORT-ROW: 0x80072628  tls_native_fn_80072628  pc  none  0x80617880  0x8007263C
// PORT-ROW: 0x8007263C  tls_native_fn_8007263C  pc  none  0x80617880  0x80072650
// PORT-ROW: 0x80072650  tls_native_fn_80072650  pc  none  0x80617880  0x80072664
// PORT-ROW: 0x80072664  tls_native_fn_80072664  pc  none  0x80617880  0x80072678
// PORT-ROW: 0x80072678  tls_native_fn_80072678  pc  none  0x80617880  0x8007268C
// PORT-ROW: 0x8007268C  tls_native_fn_8007268C  pc  none  0x80617880  0x800726A0
// PORT-ROW: 0x800726A0  tls_native_fn_800726A0  pc  none  0x80617880  0x800726B4
// PORT-ROW: 0x800726B4  tls_native_fn_800726B4  pc  none  0x80617880  0x800726C8
// PORT-ROW: 0x800726C8  tls_native_fn_800726C8  pc  none  0x80617880  0x800726DC
// PORT-ROW: 0x800726DC  tls_native_fn_800726DC  pc  none  0x80617880  0x800726F0
// PORT-ROW: 0x800726F0  tls_native_fn_800726F0  pc  none  0x806179E0  0x800726F8
// PORT-ROW: 0x800726F8  tls_native_fn_800726F8  pc  none  0x80617340  0x80072704
// PORT-ROW: 0x80072704  tls_native_fn_80072704  pc  none  0x806177B0  0x8007271C
// PORT-ROW: 0x8007271C  tls_native_fn_8007271C  pc  none  0x806177F0  0x8007272C
// PORT-ROW: 0x8007272C  tls_native_fn_8007272C  pc  none  0x80617650  0x8007273C
// PORT-ROW: 0x8007273C  tls_native_fn_8007273C  pc  none  0x806176A0  0x80072748
// PORT-ROW: 0x80072748  tls_native_fn_80072748  pc  none  0x806176F0  0x80072758
// PORT-ROW: 0x8007277C  tls_native_fn_8007277C  pc  none  0x80617730  0x80072794
// PORT-ROW: 0x80072794  tls_native_fn_80072794  pc  none  0x80617730  0x800727AC
// PORT-ROW: 0x800727AC  tls_native_fn_800727AC  pc  none  0x80617730  0x800727C4
// PORT-ROW: 0x800727C4  tls_native_fn_800727C4  pc  none  0x80617220  0x800727D0
// PORT-ROW: 0x800727E4  tls_native_fn_800727E4  pc  none  0x80617030  0x800727F4
// PORT-ROW: 0x800727F4  tls_native_fn_800727F4  pc  none  0x80617030  0x80072804
// PORT-ROW: 0x80072804  tls_native_fn_80072804  pc  none  0x80617030  0x80072814
// PORT-ROW: 0x80072814  tls_native_fn_80072814  pc  none  0x80617030  0x80072824
// PORT-ROW: 0x80072848  tls_native_fn_80072848  pc  none  0x80617C40  0x80072858
// PORT-ROW: 0x80072858  tls_native_fn_80072858  pc  none  0x80617D50  0x8007286C
// PORT-ROW: 0x8007286C  tls_native_fn_8007286C  pc  none  0x80617DA0  0x80072874
// PORT-ROW: 0x80072874  tls_native_fn_80072874  pc  none  0x80617DD0  0x8007287C
// PORT-ROW: 0x8007287C  tls_native_fn_8007287C  pc  none  0x80617E00  0x8007288C
// PORT-ROW: 0x8007288C  tls_native_fn_8007288C  pc  none  0x80617E40  0x80072894
// PORT-ROW: 0x80072894  tls_native_fn_80072894  pc  none  0x80617F20  0x8007289C
// PORT-ROW: 0x8007289C  tls_native_fn_8007289C  pc  none  0x80617F50  0x800728A8
// PORT-ROW: 0x800728FC  tls_native_fn_800728FC  pc  none  0x80695EF4  0x80072904
#include <string.h>
#include "cpu/cpu.h"

static f32 tls_f32_of(u32 bits) { f32 v; memcpy(&v, &bits, sizeof(v)); return v; }
static u32 tls_f32_bits(f32 v) { u32 b; memcpy(&b, &v, sizeof(b)); return b; }
static f32 tls_ldf32(CPUState* cpu, u32 ea) { return tls_f32_of(mem_read32(cpu, ea)); }
static void tls_stf32(CPUState* cpu, u32 ea, f32 v) { mem_write32(cpu, ea, tls_f32_bits(v)); }

u32 tls_native_fn_80071F64(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[26];   /* or r4, r26, r26 */
    cpu->gpr[5] = cpu->gpr[27];   /* or r5, r27, r27 */
    cpu->gpr[6] = cpu->gpr[28];   /* or r6, r28, r28 */
    cpu->lr = 0x80071F74u;
    return 0x806185C0u;
}

u32 tls_native_fn_80071F74(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + 4294935764u);   /* lfs f0,-31532(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[6] = cpu->gpr[1] + 32u;   /* addi r6,r1,32 */
    tls_stf32(cpu, cpu->gpr[1] + 32u, (f32)cpu->fpr[0]);   /* stfs f0,32(r1) */
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    tls_stf32(cpu, cpu->gpr[1] + 36u, (f32)cpu->fpr[0]);   /* stfs f0,36(r1) */
    tls_stf32(cpu, cpu->gpr[1] + 40u, (f32)cpu->fpr[0]);   /* stfs f0,40(r1) */
    tls_stf32(cpu, cpu->gpr[1] + 44u, (f32)cpu->fpr[0]);   /* stfs f0,44(r1) */
    cpu->lr = 0x80071F9Cu;
    return 0x8009BF3Cu;
}

u32 tls_native_fn_80071F9C(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[29] + 128u, cpu->gpr[30]);   /* stw r30,128(r29) */
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    mem_write32(cpu, cpu->gpr[29] + 132u, cpu->gpr[30]);   /* stw r30,132(r29) */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    mem_write32(cpu, cpu->gpr[29] + 136u, cpu->gpr[30]);   /* stw r30,136(r29) */
    mem_write32(cpu, cpu->gpr[29] + 140u, cpu->gpr[30]);   /* stw r30,140(r29) */
    mem_write32(cpu, cpu->gpr[29] + 144u, cpu->gpr[30]);   /* stw r30,144(r29) */
    mem_write32(cpu, cpu->gpr[29] + 148u, cpu->gpr[30]);   /* stw r30,148(r29) */
    mem_write32(cpu, cpu->gpr[29] + 152u, cpu->gpr[30]);   /* stw r30,152(r29) */
    mem_write32(cpu, cpu->gpr[29] + 156u, cpu->gpr[30]);   /* stw r30,156(r29) */
    mem_write32(cpu, cpu->gpr[29] + 160u, cpu->gpr[30]);   /* stw r30,160(r29) */
    mem_write32(cpu, cpu->gpr[29] + 164u, cpu->gpr[30]);   /* stw r30,164(r29) */
    mem_write32(cpu, cpu->gpr[29] + 168u, cpu->gpr[30]);   /* stw r30,168(r29) */
    mem_write32(cpu, cpu->gpr[29] + 172u, cpu->gpr[30]);   /* stw r30,172(r29) */
    mem_write32(cpu, cpu->gpr[29] + 176u, cpu->gpr[30]);   /* stw r30,176(r29) */
    mem_write32(cpu, cpu->gpr[29] + 180u, cpu->gpr[30]);   /* stw r30,180(r29) */
    mem_write32(cpu, cpu->gpr[29] + 184u, cpu->gpr[30]);   /* stw r30,184(r29) */
    mem_write32(cpu, cpu->gpr[29] + 188u, cpu->gpr[30]);   /* stw r30,188(r29) */
    cpu->lr = 0x80071FF8u;
    return 0x80613960u;
}

u32 tls_native_fn_80071FF8(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 5u;   /* li r5,5 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x80072014u;
    return 0x80613960u;
}

u32 tls_native_fn_80072014(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 6u;   /* li r5,6 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x80072030u;
    return 0x80613960u;
}

u32 tls_native_fn_80072030(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 7u;   /* li r5,7 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x8007204Cu;
    return 0x80613960u;
}

u32 tls_native_fn_8007204C(CPUState* cpu) {
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 8u;   /* li r5,8 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x80072068u;
    return 0x80613960u;
}

u32 tls_native_fn_80072068(CPUState* cpu) {
    cpu->gpr[3] = 5u;   /* li r3,5 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 9u;   /* li r5,9 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x80072084u;
    return 0x80613960u;
}

u32 tls_native_fn_80072084(CPUState* cpu) {
    cpu->gpr[3] = 6u;   /* li r3,6 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 10u;   /* li r5,10 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800720A0u;
    return 0x80613960u;
}

u32 tls_native_fn_800720A0(CPUState* cpu) {
    cpu->gpr[3] = 7u;   /* li r3,7 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 11u;   /* li r5,11 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800720BCu;
    return 0x80613960u;
}

u32 tls_native_fn_800720BC(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800720C4u;
    return 0x80613BB0u;
}

u32 tls_native_fn_800720C4(CPUState* cpu) {
    cpu->lr = 0x800720C8u;
    return 0x806134E0u;
}

u32 tls_native_fn_800720C8(CPUState* cpu) {
    cpu->lr = 0x800720CCu;
    return 0x80613950u;
}

u32 tls_native_fn_800720CC(CPUState* cpu) {
    cpu->gpr[3] = 6u;   /* li r3,6 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800720D8u;
    return 0x806149C0u;
}

u32 tls_native_fn_800720D8(CPUState* cpu) {
    cpu->gpr[3] = 6u;   /* li r3,6 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800720E4u;
    return 0x80614A00u;
}

u32 tls_native_fn_800720E4(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800720F4u;
    return 0x80614A40u;
}

u32 tls_native_fn_800720F4(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80072104u;
    return 0x80614A40u;
}

u32 tls_native_fn_80072104(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80072114u;
    return 0x80614A40u;
}

u32 tls_native_fn_80072114(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80072124u;
    return 0x80614A40u;
}

u32 tls_native_fn_80072124(CPUState* cpu) {
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80072134u;
    return 0x80614A40u;
}

u32 tls_native_fn_80072134(CPUState* cpu) {
    cpu->gpr[3] = 5u;   /* li r3,5 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80072144u;
    return 0x80614A40u;
}

u32 tls_native_fn_80072144(CPUState* cpu) {
    cpu->gpr[3] = 6u;   /* li r3,6 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80072154u;
    return 0x80614A40u;
}

u32 tls_native_fn_80072154(CPUState* cpu) {
    cpu->gpr[3] = 7u;   /* li r3,7 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80072164u;
    return 0x80614A40u;
}

u32 tls_native_fn_80072164(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->lr = 0x80072178u;
    return 0x80616840u;
}

u32 tls_native_fn_80072178(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80072188u;
    return 0x806168C0u;
}

u32 tls_native_fn_80072188(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->lr = 0x8007219Cu;
    return 0x80616840u;
}

u32 tls_native_fn_8007219C(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800721ACu;
    return 0x806168C0u;
}

u32 tls_native_fn_800721AC(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->lr = 0x800721C0u;
    return 0x80616840u;
}

u32 tls_native_fn_800721C0(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800721D0u;
    return 0x806168C0u;
}

u32 tls_native_fn_800721D0(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->lr = 0x800721E4u;
    return 0x80616840u;
}

u32 tls_native_fn_800721E4(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800721F4u;
    return 0x806168C0u;
}

u32 tls_native_fn_800721F4(CPUState* cpu) {
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->lr = 0x80072208u;
    return 0x80616840u;
}

u32 tls_native_fn_80072208(CPUState* cpu) {
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80072218u;
    return 0x806168C0u;
}

u32 tls_native_fn_80072218(CPUState* cpu) {
    cpu->gpr[3] = 5u;   /* li r3,5 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->lr = 0x8007222Cu;
    return 0x80616840u;
}

u32 tls_native_fn_8007222C(CPUState* cpu) {
    cpu->gpr[3] = 5u;   /* li r3,5 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x8007223Cu;
    return 0x806168C0u;
}

u32 tls_native_fn_8007223C(CPUState* cpu) {
    cpu->gpr[3] = 6u;   /* li r3,6 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->lr = 0x80072250u;
    return 0x80616840u;
}

u32 tls_native_fn_80072250(CPUState* cpu) {
    cpu->gpr[3] = 6u;   /* li r3,6 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80072260u;
    return 0x806168C0u;
}

u32 tls_native_fn_80072260(CPUState* cpu) {
    cpu->gpr[3] = 7u;   /* li r3,7 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->lr = 0x80072274u;
    return 0x80616840u;
}

u32 tls_native_fn_80072274(CPUState* cpu) {
    cpu->gpr[3] = 7u;   /* li r3,7 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80072284u;
    return 0x806168C0u;
}

u32 tls_native_fn_80072284(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + 4294935760u);   /* lfs f1,-31536(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 48u;   /* addi r3,r1,48 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + 4294935764u);   /* lfs f0,-31532(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    tls_stf32(cpu, cpu->gpr[1] + 92u, (f32)cpu->fpr[1]);   /* stfs f1,92(r1) */
    tls_stf32(cpu, cpu->gpr[1] + 84u, (f32)cpu->fpr[1]);   /* stfs f1,84(r1) */
    tls_stf32(cpu, cpu->gpr[1] + 80u, (f32)cpu->fpr[1]);   /* stfs f1,80(r1) */
    tls_stf32(cpu, cpu->gpr[1] + 76u, (f32)cpu->fpr[1]);   /* stfs f1,76(r1) */
    tls_stf32(cpu, cpu->gpr[1] + 72u, (f32)cpu->fpr[1]);   /* stfs f1,72(r1) */
    tls_stf32(cpu, cpu->gpr[1] + 64u, (f32)cpu->fpr[1]);   /* stfs f1,64(r1) */
    tls_stf32(cpu, cpu->gpr[1] + 60u, (f32)cpu->fpr[1]);   /* stfs f1,60(r1) */
    tls_stf32(cpu, cpu->gpr[1] + 56u, (f32)cpu->fpr[1]);   /* stfs f1,56(r1) */
    tls_stf32(cpu, cpu->gpr[1] + 52u, (f32)cpu->fpr[1]);   /* stfs f1,52(r1) */
    tls_stf32(cpu, cpu->gpr[1] + 88u, (f32)cpu->fpr[0]);   /* stfs f0,88(r1) */
    tls_stf32(cpu, cpu->gpr[1] + 68u, (f32)cpu->fpr[0]);   /* stfs f0,68(r1) */
    tls_stf32(cpu, cpu->gpr[1] + 48u, (f32)cpu->fpr[0]);   /* stfs f0,48(r1) */
    cpu->lr = 0x800722C8u;
    return 0x80618350u;
}

u32 tls_native_fn_800722C8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 48u;   /* addi r3,r1,48 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800722D4u;
    return 0x806183A0u;
}

u32 tls_native_fn_800722D4(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x800722DCu;
    return 0x80618400u;
}

u32 tls_native_fn_800722DC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 48u;   /* addi r3,r1,48 */
    cpu->gpr[4] = 60u;   /* li r4,60 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800722ECu;
    return 0x80618420u;
}

u32 tls_native_fn_800722EC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 48u;   /* addi r3,r1,48 */
    cpu->gpr[4] = 125u;   /* li r4,125 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800722FCu;
    return 0x80618420u;
}

u32 tls_native_fn_80072414(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
    cpu->gpr[5] = cpu->gpr[27];   /* or r5, r27, r27 */
    cpu->gpr[6] = cpu->gpr[26];   /* or r6, r26, r26 */
    cpu->lr = 0x80072424u;
    return 0x806185C0u;
}

u32 tls_native_fn_80072424(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x8007242Cu;
    return 0x80614AB0u;
}

u32 tls_native_fn_8007242C(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->lr = 0x80072434u;
    return 0x80614A80u;
}

u32 tls_native_fn_80072434(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x8007243Cu;
    return 0x80618670u;
}

u32 tls_native_fn_8007243C(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x80072448u;
    return 0x80618630u;
}

u32 tls_native_fn_80072448(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x80072450u;
    return 0x80615D20u;
}

u32 tls_native_fn_80072450(CPUState* cpu) {
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 1u;   /* li r6,1 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[9] = 2u;   /* li r9,2 */
    cpu->lr = 0x80072470u;
    return 0x80615D50u;
}

u32 tls_native_fn_80072470(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[1] + 24u, cpu->gpr[30]);   /* stw r30,24(r1) */
    cpu->gpr[4] = cpu->gpr[1] + 24u;   /* addi r4,r1,24 */
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->lr = 0x80072480u;
    return 0x80615B60u;
}

u32 tls_native_fn_80072480(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[2] + 4294935768u);   /* lwz r0,-31528(r2) */
    cpu->gpr[4] = cpu->gpr[1] + 20u;   /* addi r4,r1,20 */
    mem_write32(cpu, cpu->gpr[1] + 20u, cpu->gpr[0]);   /* stw r0,20(r1) */
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->lr = 0x80072494u;
    return 0x80615C40u;
}

u32 tls_native_fn_80072494(CPUState* cpu) {
    cpu->gpr[3] = 5u;   /* li r3,5 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 1u;   /* li r6,1 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[9] = 2u;   /* li r9,2 */
    cpu->lr = 0x800724B4u;
    return 0x80615D50u;
}

u32 tls_native_fn_800724B4(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[1] + 16u, cpu->gpr[30]);   /* stw r30,16(r1) */
    cpu->gpr[4] = cpu->gpr[1] + 16u;   /* addi r4,r1,16 */
    cpu->gpr[3] = 5u;   /* li r3,5 */
    cpu->lr = 0x800724C4u;
    return 0x80615B60u;
}

u32 tls_native_fn_800724C4(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[2] + 4294935772u);   /* lwz r0,-31524(r2) */
    cpu->gpr[4] = cpu->gpr[1] + 12u;   /* addi r4,r1,12 */
    mem_write32(cpu, cpu->gpr[1] + 12u, cpu->gpr[0]);   /* stw r0,12(r1) */
    cpu->gpr[3] = 5u;   /* li r3,5 */
    cpu->lr = 0x800724D8u;
    return 0x80615C40u;
}

u32 tls_native_fn_800724D8(CPUState* cpu) {
    cpu->lr = 0x800724DCu;
    return 0x806167B0u;
}

u32 tls_native_fn_800725C4(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->lr = 0x800725D8u;
    return 0x80617880u;
}

u32 tls_native_fn_800725D8(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 2u;   /* li r4,2 */
    cpu->gpr[5] = 2u;   /* li r5,2 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->lr = 0x800725ECu;
    return 0x80617880u;
}

u32 tls_native_fn_800725EC(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->gpr[4] = 3u;   /* li r4,3 */
    cpu->gpr[5] = 3u;   /* li r5,3 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->lr = 0x80072600u;
    return 0x80617880u;
}

u32 tls_native_fn_80072600(CPUState* cpu) {
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->gpr[4] = 4u;   /* li r4,4 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->lr = 0x80072614u;
    return 0x80617880u;
}

u32 tls_native_fn_80072614(CPUState* cpu) {
    cpu->gpr[3] = 5u;   /* li r3,5 */
    cpu->gpr[4] = 5u;   /* li r4,5 */
    cpu->gpr[5] = 5u;   /* li r5,5 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->lr = 0x80072628u;
    return 0x80617880u;
}

u32 tls_native_fn_80072628(CPUState* cpu) {
    cpu->gpr[3] = 6u;   /* li r3,6 */
    cpu->gpr[4] = 6u;   /* li r4,6 */
    cpu->gpr[5] = 6u;   /* li r5,6 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->lr = 0x8007263Cu;
    return 0x80617880u;
}

u32 tls_native_fn_8007263C(CPUState* cpu) {
    cpu->gpr[3] = 7u;   /* li r3,7 */
    cpu->gpr[4] = 7u;   /* li r4,7 */
    cpu->gpr[5] = 7u;   /* li r5,7 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->lr = 0x80072650u;
    return 0x80617880u;
}

u32 tls_native_fn_80072650(CPUState* cpu) {
    cpu->gpr[3] = 8u;   /* li r3,8 */
    cpu->gpr[4] = 255u;   /* li r4,255 */
    cpu->gpr[5] = 255u;   /* li r5,255 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x80072664u;
    return 0x80617880u;
}

u32 tls_native_fn_80072664(CPUState* cpu) {
    cpu->gpr[3] = 9u;   /* li r3,9 */
    cpu->gpr[4] = 255u;   /* li r4,255 */
    cpu->gpr[5] = 255u;   /* li r5,255 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x80072678u;
    return 0x80617880u;
}

u32 tls_native_fn_80072678(CPUState* cpu) {
    cpu->gpr[3] = 10u;   /* li r3,10 */
    cpu->gpr[4] = 255u;   /* li r4,255 */
    cpu->gpr[5] = 255u;   /* li r5,255 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x8007268Cu;
    return 0x80617880u;
}

u32 tls_native_fn_8007268C(CPUState* cpu) {
    cpu->gpr[3] = 11u;   /* li r3,11 */
    cpu->gpr[4] = 255u;   /* li r4,255 */
    cpu->gpr[5] = 255u;   /* li r5,255 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800726A0u;
    return 0x80617880u;
}

u32 tls_native_fn_800726A0(CPUState* cpu) {
    cpu->gpr[3] = 12u;   /* li r3,12 */
    cpu->gpr[4] = 255u;   /* li r4,255 */
    cpu->gpr[5] = 255u;   /* li r5,255 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800726B4u;
    return 0x80617880u;
}

u32 tls_native_fn_800726B4(CPUState* cpu) {
    cpu->gpr[3] = 13u;   /* li r3,13 */
    cpu->gpr[4] = 255u;   /* li r4,255 */
    cpu->gpr[5] = 255u;   /* li r5,255 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800726C8u;
    return 0x80617880u;
}

u32 tls_native_fn_800726C8(CPUState* cpu) {
    cpu->gpr[3] = 14u;   /* li r3,14 */
    cpu->gpr[4] = 255u;   /* li r4,255 */
    cpu->gpr[5] = 255u;   /* li r5,255 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800726DCu;
    return 0x80617880u;
}

u32 tls_native_fn_800726DC(CPUState* cpu) {
    cpu->gpr[3] = 15u;   /* li r3,15 */
    cpu->gpr[4] = 255u;   /* li r4,255 */
    cpu->gpr[5] = 255u;   /* li r5,255 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800726F0u;
    return 0x80617880u;
}

u32 tls_native_fn_800726F0(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800726F8u;
    return 0x806179E0u;
}

u32 tls_native_fn_800726F8(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 3u;   /* li r4,3 */
    cpu->lr = 0x80072704u;
    return 0x80617340u;
}

u32 tls_native_fn_80072704(CPUState* cpu) {
    cpu->gpr[3] = 7u;   /* li r3,7 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 7u;   /* li r6,7 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x8007271Cu;
    return 0x806177B0u;
}

u32 tls_native_fn_8007271C(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 17u;   /* li r4,17 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x8007272Cu;
    return 0x806177F0u;
}

u32 tls_native_fn_8007272C(CPUState* cpu) {
    cpu->gpr[26] = 0u;   /* li r26,0 */
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[4] = 6u;   /* li r4,6 */
    cpu->lr = 0x8007273Cu;
    return 0x80617650u;
}

u32 tls_native_fn_8007273C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x80072748u;
    return 0x806176A0u;
}

u32 tls_native_fn_80072748(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80072758u;
    return 0x806176F0u;
}

u32 tls_native_fn_8007277C(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 3u;   /* li r7,3 */
    cpu->lr = 0x80072794u;
    return 0x80617730u;
}

u32 tls_native_fn_80072794(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 1u;   /* li r6,1 */
    cpu->gpr[7] = 3u;   /* li r7,3 */
    cpu->lr = 0x800727ACu;
    return 0x80617730u;
}

u32 tls_native_fn_800727AC(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->gpr[4] = 2u;   /* li r4,2 */
    cpu->gpr[5] = 2u;   /* li r5,2 */
    cpu->gpr[6] = 2u;   /* li r6,2 */
    cpu->gpr[7] = 3u;   /* li r7,3 */
    cpu->lr = 0x800727C4u;
    return 0x80617730u;
}

u32 tls_native_fn_800727C4(CPUState* cpu) {
    cpu->gpr[26] = 0u;   /* li r26,0 */
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->lr = 0x800727D0u;
    return 0x80617220u;
}

u32 tls_native_fn_800727E4(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800727F4u;
    return 0x80617030u;
}

u32 tls_native_fn_800727F4(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80072804u;
    return 0x80617030u;
}

u32 tls_native_fn_80072804(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80072814u;
    return 0x80617030u;
}

u32 tls_native_fn_80072814(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80072824u;
    return 0x80617030u;
}

u32 tls_native_fn_80072848(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80072858u;
    return 0x80617C40u;
}

u32 tls_native_fn_80072858(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 4u;   /* li r4,4 */
    cpu->gpr[5] = 5u;   /* li r5,5 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->lr = 0x8007286Cu;
    return 0x80617D50u;
}

u32 tls_native_fn_8007286C(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x80072874u;
    return 0x80617DA0u;
}

u32 tls_native_fn_80072874(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x8007287Cu;
    return 0x80617DD0u;
}

u32 tls_native_fn_8007287C(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 3u;   /* li r4,3 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x8007288Cu;
    return 0x80617E00u;
}

u32 tls_native_fn_8007288C(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x80072894u;
    return 0x80617E40u;
}

u32 tls_native_fn_80072894(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x8007289Cu;
    return 0x80617F20u;
}

u32 tls_native_fn_8007289C(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800728A8u;
    return 0x80617F50u;
}

u32 tls_native_fn_800728FC(CPUState* cpu) {
    cpu->gpr[11] = cpu->gpr[1] + 144u;   /* addi r11,r1,144 */
    cpu->lr = 0x80072904u;
    return 0x80695EF4u;
}
