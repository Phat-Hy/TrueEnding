/* Port of fn_800AB774 (0x800AB774, game_pane.c) - 45 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 5 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x800AB774  tls_native_fn_800AB774  pc  none  0x80695EA8  0x800AB7A8
// PORT-ROW: 0x800AB7F8  tls_native_fn_800AB7F8  pc  none  0x80075F58  0x800AB810
// PORT-ROW: 0x800AB948  tls_native_fn_800AB948  pc  none  0x806175F0  0x800AB958
// PORT-ROW: 0x800AB958  tls_native_fn_800AB958  pc  none  0x806179E0  0x800AB960
// PORT-ROW: 0x800AB960  tls_native_fn_800AB960  pc  none  0x80615D20  0x800AB968
// PORT-ROW: 0x800AB968  tls_native_fn_800AB968  pc  none  0x80617200  0x800AB970
// PORT-ROW: 0x800AB970  tls_native_fn_800AB970  pc  none  0x80615D50  0x800AB990
// PORT-ROW: 0x800AB990  tls_native_fn_800AB990  pc  none  0x80613BB0  0x800AB998
// PORT-ROW: 0x800AB998  tls_native_fn_800AB998  pc  none  0x80613960  0x800AB9B4
// PORT-ROW: 0x800AB9B4  tls_native_fn_800AB9B4  pc  none  0x80613960  0x800AB9D0
// PORT-ROW: 0x800AB9D0  tls_native_fn_800AB9D0  pc  none  0x80613960  0x800AB9EC
// PORT-ROW: 0x800AB9EC  tls_native_fn_800AB9EC  pc  none  0x80613960  0x800ABA08
// PORT-ROW: 0x800ABA08  tls_native_fn_800ABA08  pc  none  0x80613960  0x800ABA24
// PORT-ROW: 0x800ABA24  tls_native_fn_800ABA24  pc  none  0x8068A850  0x800ABAA8
// PORT-ROW: 0x800ABAA8  tls_native_fn_800ABAA8  pc  none  0x8068AD58  0x800ABAB4
// PORT-ROW: 0x800ABAB4  tls_native_fn_800ABAB4  pc  none  0x800D5C84  0x800ABADC
// PORT-ROW: 0x800ABADC  tls_native_fn_800ABADC  pc  none  0x8068A850  0x800ABAE8
// PORT-ROW: 0x800ABAE8  tls_native_fn_800ABAE8  pc  none  0x8068AD58  0x800ABAF8
// PORT-ROW: 0x800ABAF8  tls_native_fn_800ABAF8  pc  none  0x800D5C84  0x800ABB2C
// PORT-ROW: 0x800ABB2C  tls_native_fn_800ABB2C  pc  none  0x8068A850  0x800ABB38
// PORT-ROW: 0x800ABB38  tls_native_fn_800ABB38  pc  none  0x8068AD58  0x800ABB48
// PORT-ROW: 0x800ABB48  tls_native_fn_800ABB48  pc  none  0x800D5C84  0x800ABB7C
// PORT-ROW: 0x800ABB7C  tls_native_fn_800ABB7C  pc  none  0x8068A850  0x800ABB88
// PORT-ROW: 0x800ABB88  tls_native_fn_800ABB88  pc  none  0x8068AD58  0x800ABB98
// PORT-ROW: 0x800ABB98  tls_native_fn_800ABB98  pc  none  0x800D5C84  0x800ABBCC
// PORT-ROW: 0x800ABBCC  tls_native_fn_800ABBCC  pc  none  0x80618420  0x800ABBDC
// PORT-ROW: 0x800ABBDC  tls_native_fn_800ABBDC  pc  none  0x80618420  0x800ABBEC
// PORT-ROW: 0x800ABBEC  tls_native_fn_800ABBEC  pc  none  0x80618420  0x800ABBFC
// PORT-ROW: 0x800ABBFC  tls_native_fn_800ABBFC  pc  none  0x80618420  0x800ABC0C
// PORT-ROW: 0x800ABC0C  tls_native_fn_800ABC0C  pc  none  0x80618420  0x800ABC1C
// PORT-ROW: 0x800ABC1C  tls_native_fn_800ABC1C  pc  none  0x800763FC  0x800ABC2C
// PORT-ROW: 0x800ABC2C  tls_native_fn_800ABC2C  pc  none  0x80617730  0x800ABC44
// PORT-ROW: 0x800ABC88  tls_native_fn_800ABC88  pc  none  0x80617650  0x800ABC94
// PORT-ROW: 0x800ABC94  tls_native_fn_800ABC94  pc  none  0x80617460  0x800ABCB8
// PORT-ROW: 0x800ABCB8  tls_native_fn_800ABCB8  pc  none  0x806176F0  0x800ABCC8
// PORT-ROW: 0x800ABCC8  tls_native_fn_800ABCC8  pc  none  0x80617880  0x800ABCDC
// PORT-ROW: 0x800ABCDC  tls_native_fn_800ABCDC  pc  none  0x80617220  0x800ABCE4
// PORT-ROW: 0x800ABD08  tls_native_fn_800ABD08  pc  none  0x800BFB70  0x800ABD10
// PORT-ROW: 0x800ABD10  tls_native_fn_800ABD10  pc  none  0x80614CC0  0x800ABD24
// PORT-ROW: 0x800ABD24  tls_native_fn_800ABD24  pc  none  0x80614D30  0x800ABD38
// PORT-ROW: 0x800ABD38  tls_native_fn_800ABD38  pc  none  0x80615560  0x800ABD44
// PORT-ROW: 0x800ABD44  tls_native_fn_800ABD44  pc  none  0x80614190  0x800ABD48
// PORT-ROW: 0x800ABD48  tls_native_fn_800ABD48  pc  none  0x806167B0  0x800ABD4C
// PORT-ROW: 0x800ABD4C  tls_native_fn_800ABD4C  pc  none  0x80695EF4  0x800ABD74
// PORT-ROW: 0x800ABD74  tls_native_fn_800ABD74  pc  none  ret:468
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

u32 tls_native_fn_800AB774(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-464; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -464(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)468, cpu->gpr[0]);   /* stw r0,468(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 400u;   /* addi r11,r1,400 */
    ppc_fp_available_inline(cpu, 0x800AB784);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)448, cpu->fpr[31]);   /* stfd f31,448(r1) */
    ppc_fp_available_inline(cpu, 0x800AB788);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)456, false, 0u, false, 0x800AB788u);   /* psq_st f31, 456(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800AB78C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)432, cpu->fpr[30]);   /* stfd f30,432(r1) */
    ppc_fp_available_inline(cpu, 0x800AB790);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)440, false, 0u, false, 0x800AB790u);   /* psq_st f30, 440(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800AB794);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)416, cpu->fpr[29]);   /* stfd f29,416(r1) */
    ppc_fp_available_inline(cpu, 0x800AB798);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)424, false, 0u, false, 0x800AB798u);   /* psq_st f29, 424(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800AB79C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)400, cpu->fpr[28]);   /* stfd f28,400(r1) */
    ppc_fp_available_inline(cpu, 0x800AB7A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)408, false, 0u, false, 0x800AB7A0u);   /* psq_st f28, 408(r1), 0, 0 */
    cpu->lr = 0x800AB7A8u;
    return 0x80695EA8u;
}

u32 tls_native_fn_800AB7F8(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->gpr[6] = cpu->gpr[29];   /* or r6, r29, r29 */
    cpu->gpr[7] = cpu->gpr[30];   /* or r7, r30, r30 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800AB810u;
    return 0x80075F58u;
}

u32 tls_native_fn_800AB948(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[26]);   /* stw r26,8(r1) */
    cpu->gpr[4] = cpu->gpr[1] + 8u;   /* addi r4,r1,8 */
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800AB958u;
    return 0x806175F0u;
}

u32 tls_native_fn_800AB958(CPUState* cpu) {
    cpu->gpr[3] = 5u;   /* li r3,5 */
    cpu->lr = 0x800AB960u;
    return 0x806179E0u;
}

u32 tls_native_fn_800AB960(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800AB968u;
    return 0x80615D20u;
}

u32 tls_native_fn_800AB968(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x800AB970u;
    return 0x80617200u;
}

u32 tls_native_fn_800AB970(CPUState* cpu) {
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 1u;   /* li r6,1 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[9] = 2u;   /* li r9,2 */
    cpu->lr = 0x800AB990u;
    return 0x80615D50u;
}

u32 tls_native_fn_800AB990(CPUState* cpu) {
    cpu->gpr[3] = 5u;   /* li r3,5 */
    cpu->lr = 0x800AB998u;
    return 0x80613BB0u;
}

u32 tls_native_fn_800AB998(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 30u;   /* li r6,30 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800AB9B4u;
    return 0x80613960u;
}

u32 tls_native_fn_800AB9B4(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 33u;   /* li r6,33 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800AB9D0u;
    return 0x80613960u;
}

u32 tls_native_fn_800AB9D0(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 36u;   /* li r6,36 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800AB9ECu;
    return 0x80613960u;
}

u32 tls_native_fn_800AB9EC(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 39u;   /* li r6,39 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800ABA08u;
    return 0x80613960u;
}

u32 tls_native_fn_800ABA08(CPUState* cpu) {
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 42u;   /* li r6,42 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800ABA24u;
    return 0x80613960u;
}

u32 tls_native_fn_800ABA24(CPUState* cpu) {
    cpu->gpr[3] = 0x43300000u;   /* lis r3,17200 */
    cpu->gpr[4] = cpu->gpr[29] ^ 0x80000000u;   /* xoris r4, r29, 0x8000 */
    cpu->gpr[0] = cpu->gpr[30] ^ 0x80000000u;   /* xoris r0, r30, 0x8000 */
    cpu->gpr[5] = 0x80730000u;   /* lis r5,-32653 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)364, cpu->gpr[4]);   /* stw r4,364(r1) */
    cpu->fpr[1] = cpu->fpr[29];   /* fmr f1, f29 */
    cpu->fpr[5] = tls_ldf64(cpu, cpu->gpr[5] + (u32)(s32)11184);   /* lfd f5,11184(r5) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)360, cpu->gpr[3]);   /* stw r3,360(r1) */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30756);   /* lfs f3,-30756(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)360);   /* lfd f0,360(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)372, cpu->gpr[0]);   /* stw r0,372(r1) */
    ppc_fsubs(cpu, 4u, 0u, 5u);   /* fsubs f4, f0, f5 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30760);   /* lfs f0,-30760(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)368, cpu->gpr[3]);   /* stw r3,368(r1) */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)368);   /* lfd f2,368(r1) */
    ppc_fdivs(cpu, 4u, 3u, 4u);   /* fdivs f4, f3, f4 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)308, (f32)cpu->fpr[0]);   /* stfs f0,308(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)300, (f32)cpu->fpr[0]);   /* stfs f0,300(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)296, (f32)cpu->fpr[0]);   /* stfs f0,296(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)292, (f32)cpu->fpr[0]);   /* stfs f0,292(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)288, (f32)cpu->fpr[0]);   /* stfs f0,288(r1) */
    ppc_fsubs(cpu, 2u, 2u, 5u);   /* fsubs f2, f2, f5 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)280, (f32)cpu->fpr[0]);   /* stfs f0,280(r1) */
    ppc_fmuls(cpu, 31u, 30u, 4u);   /* fmuls f31, f30, f4 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)276, (f32)cpu->fpr[0]);   /* stfs f0,276(r1) */
    ppc_fdivs(cpu, 2u, 3u, 2u);   /* fdivs f2, f3, f2 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)272, (f32)cpu->fpr[0]);   /* stfs f0,272(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)268, (f32)cpu->fpr[0]);   /* stfs f0,268(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)304, (f32)cpu->fpr[3]);   /* stfs f3,304(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)284, (f32)cpu->fpr[3]);   /* stfs f3,284(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)264, (f32)cpu->fpr[3]);   /* stfs f3,264(r1) */
    ppc_fmuls(cpu, 30u, 30u, 2u);   /* fmuls f30, f30, f2 */
    cpu->lr = 0x800ABAA8u;
    return 0x8068A850u;
}

u32 tls_native_fn_800ABAA8(CPUState* cpu) {
    ppc_frsp(cpu, 28u, 1u);   /* frsp f28, f1 */
    cpu->fpr[1] = cpu->fpr[29];   /* fmr f1, f29 */
    cpu->lr = 0x800ABAB4u;
    return 0x8068AD58u;
}

u32 tls_native_fn_800ABAB4(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30748);   /* lfs f0,-30748(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_frsp(cpu, 3u, 1u);   /* frsp f3, f1 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30756);   /* lfs f2,-30756(r2) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->fpr[4] = cpu->fpr[28];   /* fmr f4, f28 */
    ppc_fmuls(cpu, 5u, 0u, 31u);   /* fmuls f5, f0, f31 */
    cpu->gpr[3] = cpu->gpr[1] + 216u;   /* addi r3,r1,216 */
    ppc_fadds(cpu, 1u, 2u, 31u);   /* fadds f1, f2, f31 */
    ppc_fadds(cpu, 2u, 2u, 30u);   /* fadds f2, f2, f30 */
    ppc_fmuls(cpu, 6u, 0u, 30u);   /* fmuls f6, f0, f30 */
    cpu->lr = 0x800ABADCu;
    return 0x800D5C84u;
}

u32 tls_native_fn_800ABADC(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30744);   /* lfs f0,-30744(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 1u, 0u, 29u);   /* fmuls f1, f0, f29 */
    cpu->lr = 0x800ABAE8u;
    return 0x8068A850u;
}

u32 tls_native_fn_800ABAE8(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30744);   /* lfs f0,-30744(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_frsp(cpu, 28u, 1u);   /* frsp f28, f1 */
    ppc_fmuls(cpu, 1u, 0u, 29u);   /* fmuls f1, f0, f29 */
    cpu->lr = 0x800ABAF8u;
    return 0x8068AD58u;
}

u32 tls_native_fn_800ABAF8(CPUState* cpu) {
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30744);   /* lfs f7,-30744(r2) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    ppc_frsp(cpu, 3u, 1u);   /* frsp f3, f1 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30756);   /* lfs f2,-30756(r2) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->fpr[4] = cpu->fpr[28];   /* fmr f4, f28 */
    ppc_fmuls(cpu, 5u, 7u, 31u);   /* fmuls f5, f7, f31 */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30748);   /* lfs f6,-30748(r2) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 0u, 7u, 30u);   /* fmuls f0, f7, f30 */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[7], cpu->fpr[31], cpu->fpr[2], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f7, f31, f2 */
    cpu->gpr[3] = cpu->gpr[1] + 168u;   /* addi r3,r1,168 */
    ppc_fmuls(cpu, 5u, 6u, 5u);   /* fmuls f5, f6, f5 */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[7], cpu->fpr[30], cpu->fpr[2], true, false, false, &r)) cpu->fpr[2] = cpu->ps1[2] = r; }   /* fmadds f2, f7, f30, f2 */
    ppc_fmuls(cpu, 6u, 6u, 0u);   /* fmuls f6, f6, f0 */
    cpu->lr = 0x800ABB2Cu;
    return 0x800D5C84u;
}

u32 tls_native_fn_800ABB2C(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30740);   /* lfs f0,-30740(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 1u, 0u, 29u);   /* fmuls f1, f0, f29 */
    cpu->lr = 0x800ABB38u;
    return 0x8068A850u;
}

u32 tls_native_fn_800ABB38(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30740);   /* lfs f0,-30740(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_frsp(cpu, 28u, 1u);   /* frsp f28, f1 */
    ppc_fmuls(cpu, 1u, 0u, 29u);   /* fmuls f1, f0, f29 */
    cpu->lr = 0x800ABB48u;
    return 0x8068AD58u;
}

u32 tls_native_fn_800ABB48(CPUState* cpu) {
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30736);   /* lfs f7,-30736(r2) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    ppc_frsp(cpu, 3u, 1u);   /* frsp f3, f1 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30756);   /* lfs f2,-30756(r2) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->fpr[4] = cpu->fpr[28];   /* fmr f4, f28 */
    ppc_fmuls(cpu, 5u, 7u, 31u);   /* fmuls f5, f7, f31 */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30748);   /* lfs f6,-30748(r2) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 0u, 7u, 30u);   /* fmuls f0, f7, f30 */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[7], cpu->fpr[31], cpu->fpr[2], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f7, f31, f2 */
    cpu->gpr[3] = cpu->gpr[1] + 120u;   /* addi r3,r1,120 */
    ppc_fmuls(cpu, 5u, 6u, 5u);   /* fmuls f5, f6, f5 */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[7], cpu->fpr[30], cpu->fpr[2], true, false, false, &r)) cpu->fpr[2] = cpu->ps1[2] = r; }   /* fmadds f2, f7, f30, f2 */
    ppc_fmuls(cpu, 6u, 6u, 0u);   /* fmuls f6, f6, f0 */
    cpu->lr = 0x800ABB7Cu;
    return 0x800D5C84u;
}

u32 tls_native_fn_800ABB7C(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30732);   /* lfs f0,-30732(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 1u, 0u, 29u);   /* fmuls f1, f0, f29 */
    cpu->lr = 0x800ABB88u;
    return 0x8068A850u;
}

u32 tls_native_fn_800ABB88(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30732);   /* lfs f0,-30732(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_frsp(cpu, 28u, 1u);   /* frsp f28, f1 */
    ppc_fmuls(cpu, 1u, 0u, 29u);   /* fmuls f1, f0, f29 */
    cpu->lr = 0x800ABB98u;
    return 0x8068AD58u;
}

u32 tls_native_fn_800ABB98(CPUState* cpu) {
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30728);   /* lfs f7,-30728(r2) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    ppc_frsp(cpu, 3u, 1u);   /* frsp f3, f1 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30756);   /* lfs f2,-30756(r2) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->fpr[4] = cpu->fpr[28];   /* fmr f4, f28 */
    ppc_fmuls(cpu, 5u, 7u, 31u);   /* fmuls f5, f7, f31 */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30748);   /* lfs f6,-30748(r2) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 0u, 7u, 30u);   /* fmuls f0, f7, f30 */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[7], cpu->fpr[31], cpu->fpr[2], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f7, f31, f2 */
    cpu->gpr[3] = cpu->gpr[1] + 72u;   /* addi r3,r1,72 */
    ppc_fmuls(cpu, 5u, 6u, 5u);   /* fmuls f5, f6, f5 */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[7], cpu->fpr[30], cpu->fpr[2], true, false, false, &r)) cpu->fpr[2] = cpu->ps1[2] = r; }   /* fmadds f2, f7, f30, f2 */
    ppc_fmuls(cpu, 6u, 6u, 0u);   /* fmuls f6, f6, f0 */
    cpu->lr = 0x800ABBCCu;
    return 0x800D5C84u;
}

u32 tls_native_fn_800ABBCC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 264u;   /* addi r3,r1,264 */
    cpu->gpr[4] = 30u;   /* li r4,30 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800ABBDCu;
    return 0x80618420u;
}

u32 tls_native_fn_800ABBDC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 216u;   /* addi r3,r1,216 */
    cpu->gpr[4] = 33u;   /* li r4,33 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800ABBECu;
    return 0x80618420u;
}

u32 tls_native_fn_800ABBEC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 168u;   /* addi r3,r1,168 */
    cpu->gpr[4] = 36u;   /* li r4,36 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800ABBFCu;
    return 0x80618420u;
}

u32 tls_native_fn_800ABBFC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 120u;   /* addi r3,r1,120 */
    cpu->gpr[4] = 39u;   /* li r4,39 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800ABC0Cu;
    return 0x80618420u;
}

u32 tls_native_fn_800ABC0C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 72u;   /* addi r3,r1,72 */
    cpu->gpr[4] = 42u;   /* li r4,42 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800ABC1Cu;
    return 0x80618420u;
}

u32 tls_native_fn_800ABC1C(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->gpr[4] = cpu->gpr[27];   /* or r4, r27, r27 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800ABC2Cu;
    return 0x800763FCu;
}

u32 tls_native_fn_800ABC2C(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 2u;   /* li r6,2 */
    cpu->gpr[7] = 3u;   /* li r7,3 */
    cpu->lr = 0x800ABC44u;
    return 0x80617730u;
}

u32 tls_native_fn_800ABC88(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)0);   /* lwz r4,0(r26) */
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
    cpu->lr = 0x800ABC94u;
    return 0x80617650u;
}

u32 tls_native_fn_800ABC94(CPUState* cpu) {
    cpu->gpr[0] = cpu->gpr[27] + 4294967292u;   /* addi r0,r27,-4 */
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
    cpu->gpr[0] = cpu->gpr[0] ? (u32)__builtin_clz(cpu->gpr[0]) : 32u;   /* cntlzw r0, r0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[7] = tls_rotl32(cpu->gpr[0], 27) & 0x000000FFu;   /* rlwinm r7, r0, 27, 24, 31 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800ABCB8u;
    return 0x80617460u;
}

u32 tls_native_fn_800ABCB8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800ABCC8u;
    return 0x806176F0u;
}

u32 tls_native_fn_800ABCC8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
    cpu->gpr[4] = cpu->gpr[27];   /* or r4, r27, r27 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800ABCDCu;
    return 0x80617880u;
}

u32 tls_native_fn_800ABCDC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
    cpu->lr = 0x800ABCE4u;
    return 0x80617220u;
}

u32 tls_native_fn_800ABD08(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
    cpu->lr = 0x800ABD10u;
    return 0x800BFB70u;
}

u32 tls_native_fn_800ABD10(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[29] & 0x0000FFFFu;   /* rlwinm r5,r29,0,16,31 */
    cpu->gpr[6] = cpu->gpr[30] & 0x0000FFFFu;   /* rlwinm r6,r30,0,16,31 */
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800ABD24u;
    return 0x80614CC0u;
}

u32 tls_native_fn_800ABD24(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[31];   /* or r5, r31, r31 */
    cpu->gpr[3] = cpu->gpr[29] & 0x0000FFFFu;   /* rlwinm r3,r29,0,16,31 */
    cpu->gpr[4] = cpu->gpr[30] & 0x0000FFFFu;   /* rlwinm r4,r30,0,16,31 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->lr = 0x800ABD38u;
    return 0x80614D30u;
}

u32 tls_native_fn_800ABD38(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800ABD44u;
    return 0x80615560u;
}

u32 tls_native_fn_800ABD44(CPUState* cpu) {
    cpu->lr = 0x800ABD48u;
    return 0x80614190u;
}

u32 tls_native_fn_800ABD48(CPUState* cpu) {
    cpu->lr = 0x800ABD4Cu;
    return 0x806167B0u;
}

u32 tls_native_fn_800ABD4C(CPUState* cpu) {
    cpu->gpr[11] = cpu->gpr[1] + 400u;   /* addi r11,r1,400 */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)456, false, 0u, false, 0x800ABD50u);   /* psq_l f31, 456(r1), 0, 0 */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)448);   /* lfd f31,448(r1) */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)440, false, 0u, false, 0x800ABD58u);   /* psq_l f30, 440(r1), 0, 0 */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)432);   /* lfd f30,432(r1) */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)424, false, 0u, false, 0x800ABD60u);   /* psq_l f29, 424(r1), 0, 0 */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)416);   /* lfd f29,416(r1) */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)408, false, 0u, false, 0x800ABD68u);   /* psq_l f28, 408(r1), 0, 0 */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)400);   /* lfd f28,400(r1) */
    cpu->lr = 0x800ABD74u;
    return 0x80695EF4u;
}

u32 tls_native_fn_800ABD74(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)468);   /* lwz r0,468(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 464u;   /* addi r1,r1,464 */
    return cpu->lr;   /* blr */
}
