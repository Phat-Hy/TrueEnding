/* Port of fn_8009CC28 (0x8009CC28, game_reticle.c) - 28 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 9 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x8009CC28  tls_native_fn_8009CC28  pc  none  0x800C08B0  0x8009CC8C
// PORT-ROW: 0x8009CE08  tls_native_fn_8009CE08  pc  none  0x80615D20  0x8009CE10
// PORT-ROW: 0x8009CE10  tls_native_fn_8009CE10  pc  none  0x80615D50  0x8009CE30
// PORT-ROW: 0x8009CE4C  tls_native_fn_8009CE4C  pc  none  0x80076760  0x8009CE5C
// PORT-ROW: 0x8009CE5C  tls_native_fn_8009CE5C  pc  none  0x80076760  0x8009CE6C
// PORT-ROW: 0x8009CE6C  tls_native_fn_8009CE6C  pc  none  0x80076760  0x8009CE7C
// PORT-ROW: 0x8009CE7C  tls_native_fn_8009CE7C  pc  none  0x800761A8  0x8009CE84
// PORT-ROW: 0x8009CE84  tls_native_fn_8009CE84  pc  none  0x80080528  0x8009CE90
// PORT-ROW: 0x8009CEA8  tls_native_fn_8009CEA8  pc  none  0x800763C0  0x8009CEBC
// PORT-ROW: 0x8009CF38  tls_native_fn_8009CF38  pc  none  0x8068AD58  0x8009CF44
// PORT-ROW: 0x8009CF44  tls_native_fn_8009CF44  pc  none  0x800D5C84  0x8009CF64
// PORT-ROW: 0x8009CFC4  tls_native_fn_8009CFC4  pc  none  0x80613BB0  0x8009CFCC
// PORT-ROW: 0x8009CFCC  tls_native_fn_8009CFCC  pc  none  0x80617730  0x8009CFF8
// PORT-ROW: 0x8009CFF8  tls_native_fn_8009CFF8  pc  none  0x806176F0  0x8009D008
// PORT-ROW: 0x8009D008  tls_native_fn_8009D008  pc  none  0x80617880  0x8009D01C
// PORT-ROW: 0x8009D01C  tls_native_fn_8009D01C  pc  none  0x806173E0  0x8009D034
// PORT-ROW: 0x8009D034  tls_native_fn_8009D034  pc  none  0x80617460  0x8009D050
// PORT-ROW: 0x8009D050  tls_native_fn_8009D050  pc  none  0x80617420  0x8009D068
// PORT-ROW: 0x8009D068  tls_native_fn_8009D068  pc  none  0x806174C0  0x8009D084
// PORT-ROW: 0x8009D09C  tls_native_fn_8009D09C  pc  none  0x80613960  0x8009D0B8
// PORT-ROW: 0x8009D0CC  tls_native_fn_8009D0CC  pc  none  0x80613960  0x8009D0E8
// PORT-ROW: 0x8009D0FC  tls_native_fn_8009D0FC  pc  none  0x80076760  0x8009D10C
// PORT-ROW: 0x8009D10C  tls_native_fn_8009D10C  pc  none  0x800761A8  0x8009D114
// PORT-ROW: 0x8009D114  tls_native_fn_8009D114  pc  none  0x806179E0  0x8009D11C
// PORT-ROW: 0x8009D11C  tls_native_fn_8009D11C  pc  none  0x80613BB0  0x8009D124
// PORT-ROW: 0x8009D124  tls_native_fn_8009D124  pc  none  0x806176F0  0x8009D134
// PORT-ROW: 0x8009D134  tls_native_fn_8009D134  pc  none  0x80617340  0x8009D140
// PORT-ROW: 0x8009D140  tls_native_fn_8009D140  pc  none  0x80617880  0x8009D154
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

u32 tls_native_fn_8009CC28(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-240; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -240(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)244, cpu->gpr[0]);   /* stw r0,244(r1) */
    ppc_fp_available_inline(cpu, 0x8009CC34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)224, cpu->fpr[31]);   /* stfd f31,224(r1) */
    ppc_fp_available_inline(cpu, 0x8009CC38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)232, false, 0u, false, 0x8009CC38u);   /* psq_st f31, 232(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009CC3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)208, cpu->fpr[30]);   /* stfd f30,208(r1) */
    ppc_fp_available_inline(cpu, 0x8009CC40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)216, false, 0u, false, 0x8009CC40u);   /* psq_st f30, 216(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009CC44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)192, cpu->fpr[29]);   /* stfd f29,192(r1) */
    ppc_fp_available_inline(cpu, 0x8009CC48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)200, false, 0u, false, 0x8009CC48u);   /* psq_st f29, 200(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009CC4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)176, cpu->fpr[28]);   /* stfd f28,176(r1) */
    ppc_fp_available_inline(cpu, 0x8009CC50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)184, false, 0u, false, 0x8009CC50u);   /* psq_st f28, 184(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009CC54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)160, cpu->fpr[27]);   /* stfd f27,160(r1) */
    ppc_fp_available_inline(cpu, 0x8009CC58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)168, false, 0u, false, 0x8009CC58u);   /* psq_st f27, 168(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009CC5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)144, cpu->fpr[26]);   /* stfd f26,144(r1) */
    ppc_fp_available_inline(cpu, 0x8009CC60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)152, false, 0u, false, 0x8009CC60u);   /* psq_st f26, 152(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009CC64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = cpu->fpr[1];   /* fmr f26, f1 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)140, cpu->gpr[31]);   /* stw r31,140(r1) */
    cpu->gpr[31] = cpu->gpr[4];   /* or r31, r4, r4 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)136, cpu->gpr[30]);   /* stw r30,136(r1) */
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)132, cpu->gpr[29]);   /* stw r29,132(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)128, cpu->gpr[28]);   /* stw r28,128(r1) */
    cpu->gpr[28] = cpu->gpr[6];   /* or r28, r6, r6 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
    cpu->lr = 0x8009CC8Cu;
    return 0x800C08B0u;
}

u32 tls_native_fn_8009CE08(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x8009CE10u;
    return 0x80615D20u;
}

u32 tls_native_fn_8009CE10(CPUState* cpu) {
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 2u;   /* li r8,2 */
    cpu->gpr[9] = 2u;   /* li r9,2 */
    cpu->lr = 0x8009CE30u;
    return 0x80615D50u;
}

u32 tls_native_fn_8009CE4C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x8009CE5Cu;
    return 0x80076760u;
}

u32 tls_native_fn_8009CE5C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->lr = 0x8009CE6Cu;
    return 0x80076760u;
}

u32 tls_native_fn_8009CE6C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = 2u;   /* li r4,2 */
    cpu->gpr[5] = 64u;   /* li r5,64 */
    cpu->lr = 0x8009CE7Cu;
    return 0x80076760u;
}

u32 tls_native_fn_8009CE7C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->lr = 0x8009CE84u;
    return 0x800761A8u;
}

u32 tls_native_fn_8009CE84(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = 3u;   /* li r4,3 */
    cpu->lr = 0x8009CE90u;
    return 0x80080528u;
}

u32 tls_native_fn_8009CEA8(CPUState* cpu) {
    cpu->gpr[28] = cpu->gpr[3];   /* or r28, r3, r3 */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)4);   /* lwz r5,4(r28) */
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x8009CEBCu;
    return 0x800763C0u;
}

u32 tls_native_fn_8009CF38(CPUState* cpu) {
    ppc_frsp(cpu, 26u, 1u);   /* frsp f26, f1 */
    cpu->fpr[1] = cpu->fpr[27];   /* fmr f1, f27 */
    cpu->lr = 0x8009CF44u;
    return 0x8068AD58u;
}

u32 tls_native_fn_8009CF44(CPUState* cpu) {
    ppc_frsp(cpu, 3u, 1u);   /* frsp f3, f1 */
    cpu->gpr[3] = cpu->gpr[1] + 48u;   /* addi r3,r1,48 */
    cpu->fpr[1] = cpu->fpr[31];   /* fmr f1, f31 */
    cpu->fpr[2] = cpu->fpr[30];   /* fmr f2, f30 */
    cpu->fpr[4] = cpu->fpr[26];   /* fmr f4, f26 */
    cpu->fpr[5] = cpu->fpr[29];   /* fmr f5, f29 */
    cpu->fpr[6] = cpu->fpr[28];   /* fmr f6, f28 */
    cpu->lr = 0x8009CF64u;
    return 0x800D5C84u;
}

u32 tls_native_fn_8009CFC4(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x8009CFCCu;
    return 0x80613BB0u;
}

u32 tls_native_fn_8009CFCC(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)56);   /* lwz r0,56(r31) */
    cpu->gpr[3] = 3u;   /* li r3,3 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[0]);   /* stw r0,16(r1) */
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)15);   /* lbz r7,15(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)18);   /* lbz r6,18(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[0]);   /* stw r0,24(r1) */
    cpu->gpr[5] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)21);   /* lbz r5,21(r1) */
    cpu->gpr[4] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lbz r4,24(r1) */
    cpu->lr = 0x8009CFF8u;
    return 0x80617730u;
}

u32 tls_native_fn_8009CFF8(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 3u;   /* li r5,3 */
    cpu->lr = 0x8009D008u;
    return 0x806176F0u;
}

u32 tls_native_fn_8009D008(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->lr = 0x8009D01Cu;
    return 0x80617880u;
}

u32 tls_native_fn_8009D01C(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 15u;   /* li r4,15 */
    cpu->gpr[5] = 15u;   /* li r5,15 */
    cpu->gpr[6] = 15u;   /* li r6,15 */
    cpu->gpr[7] = 10u;   /* li r7,10 */
    cpu->lr = 0x8009D034u;
    return 0x806173E0u;
}

u32 tls_native_fn_8009D034(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x8009D050u;
    return 0x80617460u;
}

u32 tls_native_fn_8009D050(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 7u;   /* li r4,7 */
    cpu->gpr[5] = 7u;   /* li r5,7 */
    cpu->gpr[6] = 7u;   /* li r6,7 */
    cpu->gpr[7] = 4u;   /* li r7,4 */
    cpu->lr = 0x8009D068u;
    return 0x80617420u;
}

u32 tls_native_fn_8009D068(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x8009D084u;
    return 0x806174C0u;
}

u32 tls_native_fn_8009D09C(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 30u;   /* li r6,30 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x8009D0B8u;
    return 0x80613960u;
}

u32 tls_native_fn_8009D0CC(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 64u;   /* li r8,64 */
    cpu->lr = 0x8009D0E8u;
    return 0x80613960u;
}

u32 tls_native_fn_8009D0FC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x8009D10Cu;
    return 0x80076760u;
}

u32 tls_native_fn_8009D10C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->lr = 0x8009D114u;
    return 0x800761A8u;
}

u32 tls_native_fn_8009D114(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x8009D11Cu;
    return 0x806179E0u;
}

u32 tls_native_fn_8009D11C(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x8009D124u;
    return 0x80613BB0u;
}

u32 tls_native_fn_8009D124(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x8009D134u;
    return 0x806176F0u;
}

u32 tls_native_fn_8009D134(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 4u;   /* li r4,4 */
    cpu->lr = 0x8009D140u;
    return 0x80617340u;
}

u32 tls_native_fn_8009D140(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 255u;   /* li r4,255 */
    cpu->gpr[5] = 255u;   /* li r5,255 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->lr = 0x8009D154u;
    return 0x80617880u;
}
