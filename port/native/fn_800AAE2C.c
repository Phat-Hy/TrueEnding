/* Port of fn_800AAE2C (0x800AAE2C, game_layout.c) - 48 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 1 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x800AAE2C  tls_native_fn_800AAE2C  pc  none  0x800C0508  0x800AAE64
// PORT-ROW: 0x800AAE64  tls_native_fn_800AAE64  pc  none  0x806167B0  0x800AAE68
// PORT-ROW: 0x800AAE68  tls_native_fn_800AAE68  pc  none  0x80613BB0  0x800AAE70
// PORT-ROW: 0x800AAE70  tls_native_fn_800AAE70  pc  none  0x80615D20  0x800AAE78
// PORT-ROW: 0x800AAE78  tls_native_fn_800AAE78  pc  none  0x806179E0  0x800AAE80
// PORT-ROW: 0x800AAE80  tls_native_fn_800AAE80  pc  none  0x80617200  0x800AAE88
// PORT-ROW: 0x800AAE88  tls_native_fn_800AAE88  pc  none  0x800763FC  0x800AAE9C
// PORT-ROW: 0x800AAE9C  tls_native_fn_800AAE9C  pc  none  0x80613960  0x800AAEB8
// PORT-ROW: 0x800AB348  tls_native_fn_800AB348  pc  none  0x806175F0  0x800AB3C0
// PORT-ROW: 0x800AB3C0  tls_native_fn_800AB3C0  pc  none  0x806175F0  0x800AB438
// PORT-ROW: 0x800AB438  tls_native_fn_800AB438  pc  none  0x806175F0  0x800AB4B0
// PORT-ROW: 0x800AB4B0  tls_native_fn_800AB4B0  pc  none  0x80617730  0x800AB4C8
// PORT-ROW: 0x800AB4C8  tls_native_fn_800AB4C8  pc  none  0x80617730  0x800AB4E0
// PORT-ROW: 0x800AB4E0  tls_native_fn_800AB4E0  pc  none  0x80617730  0x800AB4F8
// PORT-ROW: 0x800AB4F8  tls_native_fn_800AB4F8  pc  none  0x806176F0  0x800AB508
// PORT-ROW: 0x800AB508  tls_native_fn_800AB508  pc  none  0x80617650  0x800AB514
// PORT-ROW: 0x800AB514  tls_native_fn_800AB514  pc  none  0x806173E0  0x800AB52C
// PORT-ROW: 0x800AB52C  tls_native_fn_800AB52C  pc  none  0x80617460  0x800AB548
// PORT-ROW: 0x800AB548  tls_native_fn_800AB548  pc  none  0x80617880  0x800AB55C
// PORT-ROW: 0x800AB55C  tls_native_fn_800AB55C  pc  none  0x80617220  0x800AB564
// PORT-ROW: 0x800AB564  tls_native_fn_800AB564  pc  none  0x806176F0  0x800AB574
// PORT-ROW: 0x800AB574  tls_native_fn_800AB574  pc  none  0x80617650  0x800AB580
// PORT-ROW: 0x800AB580  tls_native_fn_800AB580  pc  none  0x806173E0  0x800AB598
// PORT-ROW: 0x800AB598  tls_native_fn_800AB598  pc  none  0x80617460  0x800AB5B4
// PORT-ROW: 0x800AB5B4  tls_native_fn_800AB5B4  pc  none  0x80617880  0x800AB5C8
// PORT-ROW: 0x800AB5C8  tls_native_fn_800AB5C8  pc  none  0x80617220  0x800AB5D0
// PORT-ROW: 0x800AB5D0  tls_native_fn_800AB5D0  pc  none  0x806176F0  0x800AB5E0
// PORT-ROW: 0x800AB5E0  tls_native_fn_800AB5E0  pc  none  0x80617650  0x800AB5EC
// PORT-ROW: 0x800AB5EC  tls_native_fn_800AB5EC  pc  none  0x806173E0  0x800AB604
// PORT-ROW: 0x800AB604  tls_native_fn_800AB604  pc  none  0x80617460  0x800AB620
// PORT-ROW: 0x800AB620  tls_native_fn_800AB620  pc  none  0x80617880  0x800AB634
// PORT-ROW: 0x800AB634  tls_native_fn_800AB634  pc  none  0x80617220  0x800AB63C
// PORT-ROW: 0x800AB63C  tls_native_fn_800AB63C  pc  none  0x80617650  0x800AB648
// PORT-ROW: 0x800AB648  tls_native_fn_800AB648  pc  none  0x806173E0  0x800AB660
// PORT-ROW: 0x800AB660  tls_native_fn_800AB660  pc  none  0x80617460  0x800AB67C
// PORT-ROW: 0x800AB67C  tls_native_fn_800AB67C  pc  none  0x80617880  0x800AB690
// PORT-ROW: 0x800AB690  tls_native_fn_800AB690  pc  none  0x80617220  0x800AB698
// PORT-ROW: 0x800AB698  tls_native_fn_800AB698  pc  none  0x80617D50  0x800AB6AC
// PORT-ROW: 0x800AB6AC  tls_native_fn_800AB6AC  pc  none  0x800BFB70  0x800AB6B4
// PORT-ROW: 0x800AB6B4  tls_native_fn_800AB6B4  pc  none  0x80617730  0x800AB6CC
// PORT-ROW: 0x800AB6CC  tls_native_fn_800AB6CC  pc  none  0x80617730  0x800AB6E4
// PORT-ROW: 0x800AB6E4  tls_native_fn_800AB6E4  pc  none  0x80617730  0x800AB6FC
// PORT-ROW: 0x800AB6FC  tls_native_fn_800AB6FC  pc  none  0x80617730  0x800AB714
// PORT-ROW: 0x800AB714  tls_native_fn_800AB714  pc  none  0x806176F0  0x800AB724
// PORT-ROW: 0x800AB724  tls_native_fn_800AB724  pc  none  0x806176F0  0x800AB734
// PORT-ROW: 0x800AB734  tls_native_fn_800AB734  pc  none  0x806176F0  0x800AB744
// PORT-ROW: 0x800AB744  tls_native_fn_800AB744  pc  none  0x806176F0  0x800AB754
// PORT-ROW: 0x800AB754  tls_native_fn_800AB754  pc  none  ret:436
#include <string.h>
#include <math.h>
#include "cpu/cpu.h"
/* tls_native_guest_call (recomp/tls_native_decls.h, generated from the manifest). */
#include "tls_native_decls.h"

static f32 tls_f32_of(u32 bits) { f32 v; memcpy(&v, &bits, sizeof(v)); return v; }
static u32 tls_f32_bits(f32 v) { u32 b; memcpy(&b, &v, sizeof(b)); return b; }
static f32 tls_ldf32(CPUState* cpu, u32 ea) { return tls_f32_of(mem_read32(cpu, ea)); }
static void tls_stf32(CPUState* cpu, u32 ea, f32 v) { mem_write32(cpu, ea, tls_f32_bits(v)); }
static f64 tls_ldf64(CPUState* cpu, u32 ea) { u64 b = mem_read64(cpu, ea); f64 v; memcpy(&v, &b, sizeof(v)); return v; }
static void tls_stf64(CPUState* cpu, u32 ea, f64 v) { u64 b; memcpy(&b, &v, sizeof(b)); mem_write64(cpu, ea, b); }
static u64 tls_f64_bits(f64 v) { u64 b; memcpy(&b, &v, sizeof(b)); return b; }
static f64 tls_f64_from_bits(u64 b) { f64 v; memcpy(&v, &b, sizeof(v)); return v; }
static u32 tls_rotl32(u32 x, u32 n) { n &= 31u; return n ? ((x << n) | (x >> (32u - n))) : x; }

u32 tls_native_fn_800AAE2C(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-432; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -432(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)436, cpu->gpr[0]);   /* stw r0,436(r1) */
    cpu->gpr[0] = 0x43300000u;   /* lis r0,17200 */
    ppc_fp_available_inline(cpu, 0x800AAE40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)416, cpu->fpr[31]);   /* stfd f31,416(r1) */
    ppc_fp_available_inline(cpu, 0x800AAE44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)424, false, 0u, false, 0x800AAE44u);   /* psq_st f31, 424(r1), 0, 0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)412, cpu->gpr[31]);   /* stw r31,412(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)408, cpu->gpr[30]);   /* stw r30,408(r1) */
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)256, cpu->gpr[0]);   /* stw r0,256(r1) */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)264, cpu->gpr[0]);   /* stw r0,264(r1) */
    cpu->lr = 0x800AAE64u;
    return 0x800C0508u;
}

u32 tls_native_fn_800AAE64(CPUState* cpu) {
    cpu->lr = 0x800AAE68u;
    return 0x806167B0u;
}

u32 tls_native_fn_800AAE68(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800AAE70u;
    return 0x80613BB0u;
}

u32 tls_native_fn_800AAE70(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x800AAE78u;
    return 0x80615D20u;
}

u32 tls_native_fn_800AAE78(CPUState* cpu) {
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->lr = 0x800AAE80u;
    return 0x806179E0u;
}

u32 tls_native_fn_800AAE80(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x800AAE88u;
    return 0x80617200u;
}

u32 tls_native_fn_800AAE88(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->gpr[4] = cpu->gpr[4] + 1868u;   /* addi r4,r4,1868 */
    cpu->lr = 0x800AAE9Cu;
    return 0x800763FCu;
}

u32 tls_native_fn_800AAE9C(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800AAEB8u;
    return 0x80613960u;
}

u32 tls_native_fn_800AB348(CPUState* cpu) {
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30768);   /* lfs f4,-30768(r2) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 36u;   /* addi r4,r1,36 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lfs f0,144(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)148);   /* lfs f2,148(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 3u, 4u, 0u);   /* fmuls f3, f4, f0 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)152);   /* lfs f1,152(r1) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)156);   /* lfs f0,156(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 2u, 4u, 2u);   /* fmuls f2, f4, f2 */
    ppc_fmuls(cpu, 1u, 4u, 1u);   /* fmuls f1, f4, f1 */
    ppc_fmuls(cpu, 0u, 4u, 0u);   /* fmuls f0, f4, f0 */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[3], true, &r)) cpu->fpr[3] = tls_f64_from_bits(r); }   /* fctiwz f3, f3 */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[2], true, &r)) cpu->fpr[2] = tls_f64_from_bits(r); }   /* fctiwz f2, f2 */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[1], true, &r)) cpu->fpr[1] = tls_f64_from_bits(r); }   /* fctiwz f1, f1 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)304, cpu->fpr[3]);   /* stfd f3,304(r1) */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[0], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)312, cpu->fpr[2]);   /* stfd f2,312(r1) */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)308);   /* lwz r7,308(r1) */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)320, cpu->fpr[1]);   /* stfd f1,320(r1) */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)316);   /* lwz r6,316(r1) */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)328, cpu->fpr[0]);   /* stfd f0,328(r1) */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)324);   /* lwz r5,324(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)332);   /* lwz r0,332(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)16, (u8)cpu->gpr[7]);   /* stb r7,16(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)17, (u8)cpu->gpr[6]);   /* stb r6,17(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)18, (u8)cpu->gpr[5]);   /* stb r5,18(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)19, (u8)cpu->gpr[0]);   /* stb r0,19(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r0,16(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
    cpu->lr = 0x800AB3C0u;
    return 0x806175F0u;
}

u32 tls_native_fn_800AB3C0(CPUState* cpu) {
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30768);   /* lfs f4,-30768(r2) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 32u;   /* addi r4,r1,32 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)160);   /* lfs f0,160(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)164);   /* lfs f2,164(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 3u, 4u, 0u);   /* fmuls f3, f4, f0 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)168);   /* lfs f1,168(r1) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)172);   /* lfs f0,172(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 2u, 4u, 2u);   /* fmuls f2, f4, f2 */
    ppc_fmuls(cpu, 1u, 4u, 1u);   /* fmuls f1, f4, f1 */
    ppc_fmuls(cpu, 0u, 4u, 0u);   /* fmuls f0, f4, f0 */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[3], true, &r)) cpu->fpr[3] = tls_f64_from_bits(r); }   /* fctiwz f3, f3 */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[2], true, &r)) cpu->fpr[2] = tls_f64_from_bits(r); }   /* fctiwz f2, f2 */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[1], true, &r)) cpu->fpr[1] = tls_f64_from_bits(r); }   /* fctiwz f1, f1 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)336, cpu->fpr[3]);   /* stfd f3,336(r1) */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[0], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)344, cpu->fpr[2]);   /* stfd f2,344(r1) */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)340);   /* lwz r7,340(r1) */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)352, cpu->fpr[1]);   /* stfd f1,352(r1) */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)348);   /* lwz r6,348(r1) */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)360, cpu->fpr[0]);   /* stfd f0,360(r1) */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)356);   /* lwz r5,356(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)364);   /* lwz r0,364(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)12, (u8)cpu->gpr[7]);   /* stb r7,12(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)13, (u8)cpu->gpr[6]);   /* stb r6,13(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)14, (u8)cpu->gpr[5]);   /* stb r5,14(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)15, (u8)cpu->gpr[0]);   /* stb r0,15(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r0,12(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->gpr[0]);   /* stw r0,32(r1) */
    cpu->lr = 0x800AB438u;
    return 0x806175F0u;
}

u32 tls_native_fn_800AB438(CPUState* cpu) {
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30768);   /* lfs f4,-30768(r2) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 28u;   /* addi r4,r1,28 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)176);   /* lfs f0,176(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)180);   /* lfs f2,180(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 3u, 4u, 0u);   /* fmuls f3, f4, f0 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)184);   /* lfs f1,184(r1) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)188);   /* lfs f0,188(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 2u, 4u, 2u);   /* fmuls f2, f4, f2 */
    ppc_fmuls(cpu, 1u, 4u, 1u);   /* fmuls f1, f4, f1 */
    ppc_fmuls(cpu, 0u, 4u, 0u);   /* fmuls f0, f4, f0 */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[3], true, &r)) cpu->fpr[3] = tls_f64_from_bits(r); }   /* fctiwz f3, f3 */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[2], true, &r)) cpu->fpr[2] = tls_f64_from_bits(r); }   /* fctiwz f2, f2 */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[1], true, &r)) cpu->fpr[1] = tls_f64_from_bits(r); }   /* fctiwz f1, f1 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)368, cpu->fpr[3]);   /* stfd f3,368(r1) */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[0], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)376, cpu->fpr[2]);   /* stfd f2,376(r1) */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)372);   /* lwz r7,372(r1) */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)384, cpu->fpr[1]);   /* stfd f1,384(r1) */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)380);   /* lwz r6,380(r1) */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)392, cpu->fpr[0]);   /* stfd f0,392(r1) */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)388);   /* lwz r5,388(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)396);   /* lwz r0,396(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)8, (u8)cpu->gpr[7]);   /* stb r7,8(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)9, (u8)cpu->gpr[6]);   /* stb r6,9(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)10, (u8)cpu->gpr[5]);   /* stb r5,10(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)11, (u8)cpu->gpr[0]);   /* stb r0,11(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r0,8(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[0]);   /* stw r0,28(r1) */
    cpu->lr = 0x800AB4B0u;
    return 0x806175F0u;
}

u32 tls_native_fn_800AB4B0(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x800AB4C8u;
    return 0x80617730u;
}

u32 tls_native_fn_800AB4C8(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 1u;   /* li r6,1 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->lr = 0x800AB4E0u;
    return 0x80617730u;
}

u32 tls_native_fn_800AB4E0(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 2u;   /* li r4,2 */
    cpu->gpr[5] = 2u;   /* li r5,2 */
    cpu->gpr[6] = 2u;   /* li r6,2 */
    cpu->gpr[7] = 2u;   /* li r7,2 */
    cpu->lr = 0x800AB4F8u;
    return 0x80617730u;
}

u32 tls_native_fn_800AB4F8(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800AB508u;
    return 0x806176F0u;
}

u32 tls_native_fn_800AB508(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 12u;   /* li r4,12 */
    cpu->lr = 0x800AB514u;
    return 0x80617650u;
}

u32 tls_native_fn_800AB514(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 15u;   /* li r4,15 */
    cpu->gpr[5] = 14u;   /* li r5,14 */
    cpu->gpr[6] = 8u;   /* li r6,8 */
    cpu->gpr[7] = 15u;   /* li r7,15 */
    cpu->lr = 0x800AB52Cu;
    return 0x806173E0u;
}

u32 tls_native_fn_800AB52C(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800AB548u;
    return 0x80617460u;
}

u32 tls_native_fn_800AB548(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800AB55Cu;
    return 0x80617880u;
}

u32 tls_native_fn_800AB55C(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x800AB564u;
    return 0x80617220u;
}

u32 tls_native_fn_800AB564(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800AB574u;
    return 0x806176F0u;
}

u32 tls_native_fn_800AB574(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 13u;   /* li r4,13 */
    cpu->lr = 0x800AB580u;
    return 0x80617650u;
}

u32 tls_native_fn_800AB580(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 15u;   /* li r4,15 */
    cpu->gpr[5] = 14u;   /* li r5,14 */
    cpu->gpr[6] = 8u;   /* li r6,8 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x800AB598u;
    return 0x806173E0u;
}

u32 tls_native_fn_800AB598(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800AB5B4u;
    return 0x80617460u;
}

u32 tls_native_fn_800AB5B4(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800AB5C8u;
    return 0x80617880u;
}

u32 tls_native_fn_800AB5C8(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800AB5D0u;
    return 0x80617220u;
}

u32 tls_native_fn_800AB5D0(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 2u;   /* li r4,2 */
    cpu->gpr[5] = 2u;   /* li r5,2 */
    cpu->lr = 0x800AB5E0u;
    return 0x806176F0u;
}

u32 tls_native_fn_800AB5E0(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 14u;   /* li r4,14 */
    cpu->lr = 0x800AB5ECu;
    return 0x80617650u;
}

u32 tls_native_fn_800AB5EC(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 15u;   /* li r4,15 */
    cpu->gpr[5] = 14u;   /* li r5,14 */
    cpu->gpr[6] = 8u;   /* li r6,8 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x800AB604u;
    return 0x806173E0u;
}

u32 tls_native_fn_800AB604(CPUState* cpu) {
    cpu->gpr[6] = cpu->gpr[31];   /* or r6, r31, r31 */
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800AB620u;
    return 0x80617460u;
}

u32 tls_native_fn_800AB620(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800AB634u;
    return 0x80617880u;
}

u32 tls_native_fn_800AB634(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->lr = 0x800AB63Cu;
    return 0x80617220u;
}

u32 tls_native_fn_800AB63C(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->gpr[4] = 15u;   /* li r4,15 */
    cpu->lr = 0x800AB648u;
    return 0x80617650u;
}

u32 tls_native_fn_800AB648(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->gpr[4] = 14u;   /* li r4,14 */
    cpu->gpr[5] = 15u;   /* li r5,15 */
    cpu->gpr[6] = 15u;   /* li r6,15 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x800AB660u;
    return 0x806173E0u;
}

u32 tls_native_fn_800AB660(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 2u;   /* li r5,2 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800AB67Cu;
    return 0x80617460u;
}

u32 tls_native_fn_800AB67C(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->gpr[4] = 255u;   /* li r4,255 */
    cpu->gpr[5] = 255u;   /* li r5,255 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800AB690u;
    return 0x80617880u;
}

u32 tls_native_fn_800AB690(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->lr = 0x800AB698u;
    return 0x80617220u;
}

u32 tls_native_fn_800AB698(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 4u;   /* li r4,4 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 3u;   /* li r6,3 */
    cpu->lr = 0x800AB6ACu;
    return 0x80617D50u;
}

u32 tls_native_fn_800AB6AC(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
    cpu->lr = 0x800AB6B4u;
    return 0x800BFB70u;
}

u32 tls_native_fn_800AB6B4(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 2u;   /* li r6,2 */
    cpu->gpr[7] = 3u;   /* li r7,3 */
    cpu->lr = 0x800AB6CCu;
    return 0x80617730u;
}

u32 tls_native_fn_800AB6CC(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 2u;   /* li r6,2 */
    cpu->gpr[7] = 3u;   /* li r7,3 */
    cpu->lr = 0x800AB6E4u;
    return 0x80617730u;
}

u32 tls_native_fn_800AB6E4(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 2u;   /* li r6,2 */
    cpu->gpr[7] = 3u;   /* li r7,3 */
    cpu->lr = 0x800AB6FCu;
    return 0x80617730u;
}

u32 tls_native_fn_800AB6FC(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 2u;   /* li r6,2 */
    cpu->gpr[7] = 3u;   /* li r7,3 */
    cpu->lr = 0x800AB714u;
    return 0x80617730u;
}

u32 tls_native_fn_800AB714(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800AB724u;
    return 0x806176F0u;
}

u32 tls_native_fn_800AB724(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800AB734u;
    return 0x806176F0u;
}

u32 tls_native_fn_800AB734(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800AB744u;
    return 0x806176F0u;
}

u32 tls_native_fn_800AB744(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800AB754u;
    return 0x806176F0u;
}

u32 tls_native_fn_800AB754(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)436);   /* lwz r0,436(r1) */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)424, false, 0u, false, 0x800AB758u);   /* psq_l f31, 424(r1), 0, 0 */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)416);   /* lfd f31,416(r1) */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)412);   /* lwz r31,412(r1) */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)408);   /* lwz r30,408(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 432u;   /* addi r1,r1,432 */
    return cpu->lr;   /* blr */
}
