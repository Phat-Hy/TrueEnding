/* Port of fn_80073194 (0x80073194, game_sequence.c) - 32 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 17 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x80073194  tls_native_fn_80073194  pc  none  0x80695E9C  0x800731C8
// PORT-ROW: 0x80073394  tls_native_fn_80073394  pc  none  0x8068A850  0x8007339C
// PORT-ROW: 0x8007339C  tls_native_fn_8007339C  pc  none  0x8068AD58  0x800733A8
// PORT-ROW: 0x800733A8  tls_native_fn_800733A8  pc  none  0x800D5C84  0x800733C8
// PORT-ROW: 0x800733C8  tls_native_fn_800733C8  pc  none  0x805F9920  0x800733D0
// PORT-ROW: 0x80073444  tls_native_fn_80073444  pc  none  0x80006648  0x80073470
// PORT-ROW: 0x80073470  tls_native_fn_80073470  pc  none  0x805F89F0  0x800734A4
// PORT-ROW: 0x800734A4  tls_native_fn_800734A4  pc  none  0x805F89F0  0x800734B4
// PORT-ROW: 0x800734B4  tls_native_fn_800734B4  pc  none  0x805F89F0  0x800734C4
// PORT-ROW: 0x800734C4  tls_native_fn_800734C4  pc  none  0x805F89F0  0x800734D4
// PORT-ROW: 0x80073520  tls_native_fn_80073520  pc  none  0x805F98D0  0x80073534
// PORT-ROW: 0x80073534  tls_native_fn_80073534  pc  none  0x805F9990  0x800735D8
// PORT-ROW: 0x800736E8  tls_native_fn_800736E8  pc  none  0x800D5E18  0x80073748
// PORT-ROW: 0x80073748  tls_native_fn_80073748  pc  none  0x805F89F0  0x80073758
// PORT-ROW: 0x80073758  tls_native_fn_80073758  pc  none  0x805F89F0  0x80073768
// PORT-ROW: 0x80073768  tls_native_fn_80073768  pc  none  0x805F89F0  0x80073778
// PORT-ROW: 0x80073778  tls_native_fn_80073778  pc  none  0x8004B338  0x800737BC
// PORT-ROW: 0x800737BC  tls_native_fn_800737BC  pc  none  0x80618420  0x800737CC
// PORT-ROW: 0x800737CC  tls_native_fn_800737CC  pc  none  0x806176F0  0x800737DC
// PORT-ROW: 0x800737DC  tls_native_fn_800737DC  pc  none  0x80617880  0x800737F0
// PORT-ROW: 0x80073848  tls_native_fn_80073848  pc  none  0x80617460  0x80073864
// PORT-ROW: 0x80073880  tls_native_fn_80073880  pc  none  0x80617460  0x8007389C
// PORT-ROW: 0x800738B8  tls_native_fn_800738B8  pc  none  0x80617460  0x800738D4
// PORT-ROW: 0x800738F0  tls_native_fn_800738F0  pc  none  0x80617460  0x8007390C
// PORT-ROW: 0x80073928  tls_native_fn_80073928  pc  none  0x80617460  0x80073944
// PORT-ROW: 0x80073960  tls_native_fn_80073960  pc  none  0x80617460  0x8007397C
// PORT-ROW: 0x80073998  tls_native_fn_80073998  pc  none  0x80617460  0x800739B4
// PORT-ROW: 0x800739DC  tls_native_fn_800739DC  pc  none  0x80617460  0x800739F8
// PORT-ROW: 0x800739F8  tls_native_fn_800739F8  pc  none  0x80617220  0x80073A00
// PORT-ROW: 0x80073A00  tls_native_fn_80073A00  pc  none  0x80617420  0x80073A18
// PORT-ROW: 0x80073A18  tls_native_fn_80073A18  pc  none  0x806174C0  0x80073A34
// PORT-ROW: 0x80073A34  tls_native_fn_80073A34  pc  none  0x80695EE8  0x80073A5C
#include <string.h>
#include <math.h>
#include "cpu/cpu.h"

static f32 tls_f32_of(u32 bits) { f32 v; memcpy(&v, &bits, sizeof(v)); return v; }
static u32 tls_f32_bits(f32 v) { u32 b; memcpy(&b, &v, sizeof(b)); return b; }
static f32 tls_ldf32(CPUState* cpu, u32 ea) { return tls_f32_of(mem_read32(cpu, ea)); }
static void tls_stf32(CPUState* cpu, u32 ea, f32 v) { mem_write32(cpu, ea, tls_f32_bits(v)); }
static f64 tls_ldf64(CPUState* cpu, u32 ea) { u64 b = mem_read64(cpu, ea); f64 v; memcpy(&v, &b, sizeof(v)); return v; }
static void tls_stf64(CPUState* cpu, u32 ea, f64 v) { u64 b; memcpy(&b, &v, sizeof(b)); mem_write64(cpu, ea, b); }
static u64 tls_f64_bits(f64 v) { u64 b; memcpy(&b, &v, sizeof(b)); return b; }
static f64 tls_f64_from_bits(u64 b) { f64 v; memcpy(&v, &b, sizeof(v)); return v; }
static u32 tls_rotl32(u32 x, u32 n) { n &= 31u; return n ? ((x << n) | (x >> (32u - n))) : x; }

u32 tls_native_fn_80073194(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-1392; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -1392(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)1396, cpu->gpr[0]);   /* stw r0,1396(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 1328u;   /* addi r11,r1,1328 */
    ppc_fp_available_inline(cpu, 0x800731A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1376, cpu->fpr[31]);   /* stfd f31,1376(r1) */
    ppc_fp_available_inline(cpu, 0x800731A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)1384, false, 0u, false, 0x800731A8u);   /* psq_st f31, 1384(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800731AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1360, cpu->fpr[30]);   /* stfd f30,1360(r1) */
    ppc_fp_available_inline(cpu, 0x800731B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)1368, false, 0u, false, 0x800731B0u);   /* psq_st f30, 1368(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800731B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1344, cpu->fpr[29]);   /* stfd f29,1344(r1) */
    ppc_fp_available_inline(cpu, 0x800731B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)1352, false, 0u, false, 0x800731B8u);   /* psq_st f29, 1352(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800731BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1328, cpu->fpr[28]);   /* stfd f28,1328(r1) */
    ppc_fp_available_inline(cpu, 0x800731C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)1336, false, 0u, false, 0x800731C0u);   /* psq_st f28, 1336(r1), 0, 0 */
    cpu->lr = 0x800731C8u;
    return 0x80695E9Cu;
}

u32 tls_native_fn_80073394(CPUState* cpu) {
    cpu->fpr[1] = cpu->fpr[29];   /* fmr f1, f29 */
    cpu->lr = 0x8007339Cu;
    return 0x8068A850u;
}

u32 tls_native_fn_8007339C(CPUState* cpu) {
    ppc_frsp(cpu, 28u, 1u);   /* frsp f28, f1 */
    cpu->fpr[1] = cpu->fpr[29];   /* fmr f1, f29 */
    cpu->lr = 0x800733A8u;
    return 0x8068AD58u;
}

u32 tls_native_fn_800733A8(CPUState* cpu) {
    ppc_frsp(cpu, 3u, 1u);   /* frsp f3, f1 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31532);   /* lfs f1,-31532(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31536);   /* lfs f5,-31536(r2) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    cpu->fpr[4] = cpu->fpr[28];   /* fmr f4, f28 */
    cpu->fpr[2] = cpu->fpr[1];   /* fmr f2, f1 */
    cpu->gpr[3] = cpu->gpr[1] + 688u;   /* addi r3,r1,688 */
    cpu->fpr[6] = cpu->fpr[5];   /* fmr f6, f5 */
    cpu->lr = 0x800733C8u;
    return 0x800D5C84u;
}

u32 tls_native_fn_800733C8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 144u;   /* addi r3,r1,144 */
    cpu->lr = 0x800733D0u;
    return 0x805F9920u;
}

u32 tls_native_fn_80073444(CPUState* cpu) {
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31508);   /* lfs f8,-31508(r2) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 544u;   /* addi r3,r1,544 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lfs f7,16(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lfs f0,20(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = 48u;   /* li r5,48 */
    ppc_fdivs(cpu, 7u, 8u, 7u);   /* fdivs f7, f8, f7 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)592, (f32)cpu->fpr[7]);   /* stfs f7,592(r1) */
    ppc_fdivs(cpu, 0u, 8u, 0u);   /* fdivs f0, f8, f0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)616, (f32)cpu->fpr[0]);   /* stfs f0,616(r1) */
    cpu->lr = 0x80073470u;
    return 0x80006648u;
}

u32 tls_native_fn_80073470(CPUState* cpu) {
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31504);   /* lfs f8,-31504(r2) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[25] + 468u;   /* addi r4,r25,468 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31536);   /* lfs f7,-31536(r2) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 640u;   /* addi r3,r1,640 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31532);   /* lfs f0,-31532(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[1] + 304u;   /* addi r5,r1,304 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)544, (f32)cpu->fpr[8]);   /* stfs f8,544(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)556, (f32)cpu->fpr[8]);   /* stfs f8,556(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)564, (f32)cpu->fpr[8]);   /* stfs f8,564(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)572, (f32)cpu->fpr[8]);   /* stfs f8,572(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)584, (f32)cpu->fpr[7]);   /* stfs f7,584(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)588, (f32)cpu->fpr[0]);   /* stfs f0,588(r1) */
    cpu->lr = 0x800734A4u;
    return 0x805F89F0u;
}

u32 tls_native_fn_800734A4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 592u;   /* addi r3,r1,592 */
    cpu->gpr[4] = cpu->gpr[1] + 304u;   /* addi r4,r1,304 */
    cpu->gpr[5] = cpu->gpr[1] + 352u;   /* addi r5,r1,352 */
    cpu->lr = 0x800734B4u;
    return 0x805F89F0u;
}

u32 tls_native_fn_800734B4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 544u;   /* addi r3,r1,544 */
    cpu->gpr[4] = cpu->gpr[1] + 352u;   /* addi r4,r1,352 */
    cpu->gpr[5] = cpu->gpr[1] + 400u;   /* addi r5,r1,400 */
    cpu->lr = 0x800734C4u;
    return 0x805F89F0u;
}

u32 tls_native_fn_800734C4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 688u;   /* addi r3,r1,688 */
    cpu->gpr[4] = cpu->gpr[1] + 400u;   /* addi r4,r1,400 */
    cpu->gpr[5] = cpu->gpr[1] + 448u;   /* addi r5,r1,448 */
    cpu->lr = 0x800734D4u;
    return 0x805F89F0u;
}

u32 tls_native_fn_80073520(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 144u;   /* addi r3,r1,144 */
    cpu->gpr[0] = 1u;   /* li r0,1 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)788, cpu->gpr[0]);   /* stw r0,788(r1) */
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
    cpu->lr = 0x80073534u;
    return 0x805F98D0u;
}

u32 tls_native_fn_80073534(CPUState* cpu) {
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lfs f11,8(r1) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 144u;   /* addi r3,r1,144 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lfs f7,132(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 60u;   /* addi r4,r1,60 */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31536);   /* lfs f10,-31536(r2) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
    ppc_fadds(cpu, 30u, 11u, 7u);   /* fadds f30, f11, f7 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)136);   /* lfs f8,136(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lfs f12,12(r1) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
    ppc_fadds(cpu, 31u, 10u, 8u);   /* fadds f31, f10, f8 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lfs f0,140(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)152);   /* lfs f7,152(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    ppc_fadds(cpu, 13u, 12u, 0u);   /* fadds f13, f12, f0 */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31500);   /* lfs f9,-31500(r2) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)148);   /* lfs f8,148(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 29u, 7u, 9u);   /* fmuls f29, f7, f9 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lfs f7,144(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31532);   /* lfs f0,-31532(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 7u, 7u, 9u);   /* fmuls f7, f7, f9 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)84, (f32)cpu->fpr[11]);   /* stfs f11,84(r1) */
    ppc_fmuls(cpu, 8u, 8u, 9u);   /* fmuls f8, f8, f9 */
    ppc_fsubs(cpu, 9u, 13u, 29u);   /* fsubs f9, f13, f29 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)88, (f32)cpu->fpr[10]);   /* stfs f10,88(r1) */
    ppc_fsubs(cpu, 28u, 30u, 7u);   /* fsubs f28, f30, f7 */
    ppc_fsubs(cpu, 11u, 31u, 8u);   /* fsubs f11, f31, f8 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)92, (f32)cpu->fpr[12]);   /* stfs f12,92(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)120, (f32)cpu->fpr[30]);   /* stfs f30,120(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)124, (f32)cpu->fpr[31]);   /* stfs f31,124(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)128, (f32)cpu->fpr[13]);   /* stfs f13,128(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)72, (f32)cpu->fpr[7]);   /* stfs f7,72(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)76, (f32)cpu->fpr[8]);   /* stfs f8,76(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)80, (f32)cpu->fpr[29]);   /* stfs f29,80(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)108, (f32)cpu->fpr[28]);   /* stfs f28,108(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)112, (f32)cpu->fpr[11]);   /* stfs f11,112(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)116, (f32)cpu->fpr[9]);   /* stfs f9,116(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)96, (f32)cpu->fpr[10]);   /* stfs f10,96(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)100, (f32)cpu->fpr[0]);   /* stfs f0,100(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)104, (f32)cpu->fpr[10]);   /* stfs f10,104(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)60, (f32)cpu->fpr[10]);   /* stfs f10,60(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)64, (f32)cpu->fpr[0]);   /* stfs f0,64(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)68, (f32)cpu->fpr[10]);   /* stfs f10,68(r1) */
    cpu->lr = 0x800735D8u;
    return 0x805F9990u;
}

u32 tls_native_fn_800736E8(CPUState* cpu) {
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31504);   /* lfs f5,-31504(r2) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 496u;   /* addi r3,r1,496 */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31536);   /* lfs f9,-31536(r2) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31532);   /* lfs f0,-31532(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[7] = cpu->fpr[5];   /* fmr f7, f5 */
    cpu->fpr[8] = cpu->fpr[5];   /* fmr f8, f5 */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)856);   /* lfs f4,856(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)852);   /* lfs f3,852(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)848);   /* lfs f2,848(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)844);   /* lfs f1,844(r1) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)540, (f32)cpu->fpr[9]);   /* stfs f9,540(r1) */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31492);   /* lfs f6,-31492(r2) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)532, (f32)cpu->fpr[9]);   /* stfs f9,532(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)528, (f32)cpu->fpr[9]);   /* stfs f9,528(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)524, (f32)cpu->fpr[9]);   /* stfs f9,524(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)520, (f32)cpu->fpr[9]);   /* stfs f9,520(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)512, (f32)cpu->fpr[9]);   /* stfs f9,512(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)508, (f32)cpu->fpr[9]);   /* stfs f9,508(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)504, (f32)cpu->fpr[9]);   /* stfs f9,504(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)500, (f32)cpu->fpr[9]);   /* stfs f9,500(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)536, (f32)cpu->fpr[0]);   /* stfs f0,536(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)516, (f32)cpu->fpr[0]);   /* stfs f0,516(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)496, (f32)cpu->fpr[0]);   /* stfs f0,496(r1) */
    cpu->lr = 0x80073748u;
    return 0x800D5E18u;
}

u32 tls_native_fn_80073748(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[25] + 468u;   /* addi r4,r25,468 */
    cpu->gpr[3] = cpu->gpr[1] + 872u;   /* addi r3,r1,872 */
    cpu->gpr[5] = cpu->gpr[1] + 160u;   /* addi r5,r1,160 */
    cpu->lr = 0x80073758u;
    return 0x805F89F0u;
}

u32 tls_native_fn_80073758(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 688u;   /* addi r3,r1,688 */
    cpu->gpr[4] = cpu->gpr[1] + 160u;   /* addi r4,r1,160 */
    cpu->gpr[5] = cpu->gpr[1] + 208u;   /* addi r5,r1,208 */
    cpu->lr = 0x80073768u;
    return 0x805F89F0u;
}

u32 tls_native_fn_80073768(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 496u;   /* addi r3,r1,496 */
    cpu->gpr[4] = cpu->gpr[1] + 208u;   /* addi r4,r1,208 */
    cpu->gpr[5] = cpu->gpr[1] + 256u;   /* addi r5,r1,256 */
    cpu->lr = 0x80073778u;
    return 0x805F89F0u;
}

u32 tls_native_fn_80073778(CPUState* cpu) {
    cpu->gpr[6] = cpu->gpr[1] + 256u;   /* addi r6,r1,256 */
    cpu->gpr[5] = cpu->gpr[1] + 736u;   /* addi r5,r1,736 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x80073780u);   /* psq_l f1, 0(r6), 0, 0 */
    cpu->gpr[3] = cpu->gpr[1] + 784u;   /* addi r3,r1,784 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[6] + (u32)(s32)8, false, 0u, false, 0x80073788u);   /* psq_l f2, 8(r6), 0, 0 */
    cpu->gpr[4] = 4294967295u;   /* li r4,-1 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[6] + (u32)(s32)16, false, 0u, false, 0x80073790u);   /* psq_l f3, 16(r6), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[6] + (u32)(s32)24, false, 0u, false, 0x80073794u);   /* psq_l f4, 24(r6), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[6] + (u32)(s32)32, false, 0u, false, 0x80073798u);   /* psq_l f5, 32(r6), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[6] + (u32)(s32)40, false, 0u, false, 0x8007379Cu);   /* psq_l f6, 40(r6), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x800737A0u);   /* psq_st f1, 0(r5), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[5] + (u32)(s32)8, false, 0u, false, 0x800737A4u);   /* psq_st f2, 8(r5), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[5] + (u32)(s32)16, false, 0u, false, 0x800737A8u);   /* psq_st f3, 16(r5), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[5] + (u32)(s32)24, false, 0u, false, 0x800737ACu);   /* psq_st f4, 24(r5), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[5] + (u32)(s32)32, false, 0u, false, 0x800737B0u);   /* psq_st f5, 32(r5), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[5] + (u32)(s32)40, false, 0u, false, 0x800737B4u);   /* psq_st f6, 40(r5), 0, 0 */
    cpu->lr = 0x800737BCu;
    return 0x8004B338u;
}

u32 tls_native_fn_800737BC(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
    cpu->gpr[3] = cpu->gpr[1] + 736u;   /* addi r3,r1,736 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800737CCu;
    return 0x80618420u;
}

u32 tls_native_fn_800737CC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800737DCu;
    return 0x806176F0u;
}

u32 tls_native_fn_800737DC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
    cpu->gpr[5] = cpu->gpr[30];   /* or r5, r30, r30 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800737F0u;
    return 0x80617880u;
}

u32 tls_native_fn_80073848(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x80073864u;
    return 0x80617460u;
}

u32 tls_native_fn_80073880(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 1u;   /* li r6,1 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x8007389Cu;
    return 0x80617460u;
}

u32 tls_native_fn_800738B8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 2u;   /* li r6,2 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800738D4u;
    return 0x80617460u;
}

u32 tls_native_fn_800738F0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x8007390Cu;
    return 0x80617460u;
}

u32 tls_native_fn_80073928(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 2u;   /* li r5,2 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x80073944u;
    return 0x80617460u;
}

u32 tls_native_fn_80073960(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x8007397Cu;
    return 0x80617460u;
}

u32 tls_native_fn_80073998(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800739B4u;
    return 0x80617460u;
}

u32 tls_native_fn_800739DC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800739F8u;
    return 0x80617460u;
}

u32 tls_native_fn_800739F8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->lr = 0x80073A00u;
    return 0x80617220u;
}

u32 tls_native_fn_80073A00(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = 7u;   /* li r4,7 */
    cpu->gpr[5] = 7u;   /* li r5,7 */
    cpu->gpr[6] = 7u;   /* li r6,7 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x80073A18u;
    return 0x80617420u;
}

u32 tls_native_fn_80073A18(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x80073A34u;
    return 0x806174C0u;
}

u32 tls_native_fn_80073A34(CPUState* cpu) {
    cpu->gpr[11] = cpu->gpr[1] + 1328u;   /* addi r11,r1,1328 */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)1384, false, 0u, false, 0x80073A38u);   /* psq_l f31, 1384(r1), 0, 0 */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)1376);   /* lfd f31,1376(r1) */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)1368, false, 0u, false, 0x80073A40u);   /* psq_l f30, 1368(r1), 0, 0 */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)1360);   /* lfd f30,1360(r1) */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)1352, false, 0u, false, 0x80073A48u);   /* psq_l f29, 1352(r1), 0, 0 */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)1344);   /* lfd f29,1344(r1) */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)1336, false, 0u, false, 0x80073A50u);   /* psq_l f28, 1336(r1), 0, 0 */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)1328);   /* lfd f28,1328(r1) */
    cpu->lr = 0x80073A5Cu;
    return 0x80695EE8u;
}
