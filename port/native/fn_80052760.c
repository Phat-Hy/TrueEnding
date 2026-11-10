/* Port of fn_80052760 (0x80052760, game_player.c) - 13 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 15 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x80052760  tls_native_fn_80052760  pc  none  0x80695EA4  0x80052804
// PORT-ROW: 0x80052804  tls_native_fn_80052804  pc  none  0x805F99B0  0x80052980
// PORT-ROW: 0x80052980  tls_native_fn_80052980  pc  none  0x805F99B0  0x80052990
// PORT-ROW: 0x80052990  tls_native_fn_80052990  pc  none  0x805F99B0  0x800529A0
// PORT-ROW: 0x800529A0  tls_native_fn_800529A0  pc  none  0x805F9990  0x800529AC
// PORT-ROW: 0x80052B4C  tls_native_fn_80052B4C  pc  none  0x805F9990  0x80052B58
// PORT-ROW: 0x80052B58  tls_native_fn_80052B58  pc  none  0x805F9920  0x80052BAC
// PORT-ROW: 0x80052CE8  tls_native_fn_80052CE8  pc  none  0x805F9990  0x80052CF4
// PORT-ROW: 0x80052CF4  tls_native_fn_80052CF4  pc  none  0x805F9920  0x80052D48
// PORT-ROW: 0x80052E84  tls_native_fn_80052E84  pc  none  0x805F9990  0x80052E90
// PORT-ROW: 0x80052E90  tls_native_fn_80052E90  pc  none  0x805F9920  0x80052EE4
// PORT-ROW: 0x80053128  tls_native_fn_80053128  pc  none  0x80695EF0  0x80053244
// PORT-ROW: 0x80053244  tls_native_fn_80053244  pc  none  ret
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

u32 tls_native_fn_80052760(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-880; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -880(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)884, cpu->gpr[0]);   /* stw r0,884(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 592u;   /* addi r11,r1,592 */
    ppc_fp_available_inline(cpu, 0x80052770);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)864, cpu->fpr[31]);   /* stfd f31,864(r1) */
    ppc_fp_available_inline(cpu, 0x80052774);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)872, false, 0u, false, 0x80052774u);   /* psq_st f31, 872(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80052778);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)848, cpu->fpr[30]);   /* stfd f30,848(r1) */
    ppc_fp_available_inline(cpu, 0x8005277C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)856, false, 0u, false, 0x8005277Cu);   /* psq_st f30, 856(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80052780);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)832, cpu->fpr[29]);   /* stfd f29,832(r1) */
    ppc_fp_available_inline(cpu, 0x80052784);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)840, false, 0u, false, 0x80052784u);   /* psq_st f29, 840(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80052788);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)816, cpu->fpr[28]);   /* stfd f28,816(r1) */
    ppc_fp_available_inline(cpu, 0x8005278C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)824, false, 0u, false, 0x8005278Cu);   /* psq_st f28, 824(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80052790);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)800, cpu->fpr[27]);   /* stfd f27,800(r1) */
    ppc_fp_available_inline(cpu, 0x80052794);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)808, false, 0u, false, 0x80052794u);   /* psq_st f27, 808(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80052798);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)784, cpu->fpr[26]);   /* stfd f26,784(r1) */
    ppc_fp_available_inline(cpu, 0x8005279C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)792, false, 0u, false, 0x8005279Cu);   /* psq_st f26, 792(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800527A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)768, cpu->fpr[25]);   /* stfd f25,768(r1) */
    ppc_fp_available_inline(cpu, 0x800527A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)776, false, 0u, false, 0x800527A4u);   /* psq_st f25, 776(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800527A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)752, cpu->fpr[24]);   /* stfd f24,752(r1) */
    ppc_fp_available_inline(cpu, 0x800527AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)760, false, 0u, false, 0x800527ACu);   /* psq_st f24, 760(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800527B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)736, cpu->fpr[23]);   /* stfd f23,736(r1) */
    ppc_fp_available_inline(cpu, 0x800527B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)744, false, 0u, false, 0x800527B4u);   /* psq_st f23, 744(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800527B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)720, cpu->fpr[22]);   /* stfd f22,720(r1) */
    ppc_fp_available_inline(cpu, 0x800527BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)728, false, 0u, false, 0x800527BCu);   /* psq_st f22, 728(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800527C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)704, cpu->fpr[21]);   /* stfd f21,704(r1) */
    ppc_fp_available_inline(cpu, 0x800527C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 21u, cpu->gpr[1] + (u32)(s32)712, false, 0u, false, 0x800527C4u);   /* psq_st f21, 712(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800527C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)688, cpu->fpr[20]);   /* stfd f20,688(r1) */
    ppc_fp_available_inline(cpu, 0x800527CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 20u, cpu->gpr[1] + (u32)(s32)696, false, 0u, false, 0x800527CCu);   /* psq_st f20, 696(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800527D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)672, cpu->fpr[19]);   /* stfd f19,672(r1) */
    ppc_fp_available_inline(cpu, 0x800527D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 19u, cpu->gpr[1] + (u32)(s32)680, false, 0u, false, 0x800527D4u);   /* psq_st f19, 680(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800527D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)656, cpu->fpr[18]);   /* stfd f18,656(r1) */
    ppc_fp_available_inline(cpu, 0x800527DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 18u, cpu->gpr[1] + (u32)(s32)664, false, 0u, false, 0x800527DCu);   /* psq_st f18, 664(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800527E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)640, cpu->fpr[17]);   /* stfd f17,640(r1) */
    ppc_fp_available_inline(cpu, 0x800527E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 17u, cpu->gpr[1] + (u32)(s32)648, false, 0u, false, 0x800527E4u);   /* psq_st f17, 648(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800527E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)624, cpu->fpr[16]);   /* stfd f16,624(r1) */
    ppc_fp_available_inline(cpu, 0x800527EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 16u, cpu->gpr[1] + (u32)(s32)632, false, 0u, false, 0x800527ECu);   /* psq_st f16, 632(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800527F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)608, cpu->fpr[15]);   /* stfd f15,608(r1) */
    ppc_fp_available_inline(cpu, 0x800527F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 15u, cpu->gpr[1] + (u32)(s32)616, false, 0u, false, 0x800527F4u);   /* psq_st f15, 616(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800527F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)592, cpu->fpr[14]);   /* stfd f14,592(r1) */
    ppc_fp_available_inline(cpu, 0x800527FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 14u, cpu->gpr[1] + (u32)(s32)600, false, 0u, false, 0x800527FCu);   /* psq_st f14, 600(r1), 0, 0 */
    cpu->lr = 0x80052804u;
    return 0x80695EA4u;
}

u32 tls_native_fn_80052804(CPUState* cpu) {
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[8] + (u32)(s32)8);   /* lfs f4,8(r8) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->gpr[29] = cpu->gpr[3];   /* or r29, r3, r3 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[8] + (u32)(s32)4);   /* lfs f0,4(r8) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[31] = cpu->fpr[1];   /* fmr f31, f1 */
    ppc_fmuls(cpu, 12u, 4u, 2u);   /* fmuls f12, f4, f2 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[8] + (u32)(s32)0);   /* lfs f3,0(r8) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 13u, 0u, 2u);   /* fmuls f13, f0, f2 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lfs f0,8(r4) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 14u, 3u, 2u);   /* fmuls f14, f3, f2 */
    ppc_fsubs(cpu, 30u, 0u, 12u);   /* fsubs f30, f0, f12 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lfs f3,4(r4) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->gpr[30] = cpu->gpr[4];   /* or r30, r4, r4 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lfs f0,0(r4) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[25] = cpu->gpr[5];   /* or r25, r5, r5 */
    ppc_fsubs(cpu, 29u, 3u, 13u);   /* fsubs f29, f3, f13 */
    ppc_fsubs(cpu, 28u, 0u, 14u);   /* fsubs f28, f0, f14 */
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)8);   /* lfs f11,8(r6) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)8);   /* lfs f10,8(r5) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
    cpu->gpr[26] = cpu->gpr[6];   /* or r26, r6, r6 */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)8);   /* lfs f5,8(r7) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 3u, 11u, 10u);   /* fsubs f3, f11, f10 */
    ppc_fsubs(cpu, 0u, 30u, 11u);   /* fsubs f0, f30, f11 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)120, (f32)cpu->fpr[13]);   /* stfs f13,120(r1) */
    ppc_fsubs(cpu, 25u, 5u, 10u);   /* fsubs f25, f5, f10 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)0);   /* lfs f7,0(r6) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lfs f6,0(r5) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)548, (f32)cpu->fpr[3]);   /* stfs f3,548(r1) */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)0);   /* lfs f3,0(r7) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 26u, 7u, 6u);   /* fsubs f26, f7, f6 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)4);   /* lfs f8,4(r5) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 22u, 5u, 11u);   /* fsubs f22, f5, f11 */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)4);   /* lfs f9,4(r6) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 19u, 10u, 11u);   /* fsubs f19, f10, f11 */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)4);   /* lfs f4,4(r7) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 13u, 10u, 5u);   /* fsubs f13, f10, f5 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)116, (f32)cpu->fpr[14]);   /* stfs f14,116(r1) */
    ppc_fsubs(cpu, 11u, 11u, 5u);   /* fsubs f11, f11, f5 */
    cpu->gpr[31] = cpu->gpr[7];   /* or r31, r7, r7 */
    ppc_fsubs(cpu, 27u, 9u, 8u);   /* fsubs f27, f9, f8 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)124, (f32)cpu->fpr[12]);   /* stfs f12,124(r1) */
    ppc_fsubs(cpu, 24u, 4u, 8u);   /* fsubs f24, f4, f8 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)524, (f32)cpu->fpr[26]);   /* stfs f26,524(r1) */
    ppc_fsubs(cpu, 23u, 3u, 6u);   /* fsubs f23, f3, f6 */
    cpu->gpr[28] = cpu->gpr[8];   /* or r28, r8, r8 */
    ppc_fsubs(cpu, 21u, 4u, 9u);   /* fsubs f21, f4, f9 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)536, (f32)cpu->fpr[28]);   /* stfs f28,536(r1) */
    ppc_fsubs(cpu, 20u, 3u, 7u);   /* fsubs f20, f3, f7 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)540, (f32)cpu->fpr[29]);   /* stfs f29,540(r1) */
    ppc_fsubs(cpu, 18u, 8u, 9u);   /* fsubs f18, f8, f9 */
    cpu->gpr[3] = cpu->gpr[1] + 452u;   /* addi r3,r1,452 */
    ppc_fsubs(cpu, 16u, 8u, 4u);   /* fsubs f16, f8, f4 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)544, (f32)cpu->fpr[30]);   /* stfs f30,544(r1) */
    ppc_fsubs(cpu, 15u, 9u, 4u);   /* fsubs f15, f9, f4 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)528, (f32)cpu->fpr[27]);   /* stfs f27,528(r1) */
    ppc_fsubs(cpu, 17u, 6u, 7u);   /* fsubs f17, f6, f7 */
    cpu->gpr[4] = cpu->gpr[1] + 440u;   /* addi r4,r1,440 */
    ppc_fsubs(cpu, 12u, 6u, 3u);   /* fsubs f12, f6, f3 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)512, (f32)cpu->fpr[23]);   /* stfs f23,512(r1) */
    ppc_fsubs(cpu, 14u, 7u, 3u);   /* fsubs f14, f7, f3 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)516, (f32)cpu->fpr[24]);   /* stfs f24,516(r1) */
    ppc_fsubs(cpu, 26u, 28u, 3u);   /* fsubs f26, f28, f3 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)548);   /* lfs f3,548(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 10u, 30u, 10u);   /* fsubs f10, f30, f10 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)532, (f32)cpu->fpr[3]);   /* stfs f3,532(r1) */
    ppc_fsubs(cpu, 8u, 29u, 8u);   /* fsubs f8, f29, f8 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)520, (f32)cpu->fpr[25]);   /* stfs f25,520(r1) */
    ppc_fsubs(cpu, 6u, 28u, 6u);   /* fsubs f6, f28, f6 */
    cpu->gpr[5] = cpu->gpr[1] + 416u;   /* addi r5,r1,416 */
    ppc_fsubs(cpu, 9u, 29u, 9u);   /* fsubs f9, f29, f9 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)500, (f32)cpu->fpr[20]);   /* stfs f20,500(r1) */
    ppc_fsubs(cpu, 7u, 28u, 7u);   /* fsubs f7, f28, f7 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)504, (f32)cpu->fpr[21]);   /* stfs f21,504(r1) */
    ppc_fsubs(cpu, 5u, 30u, 5u);   /* fsubs f5, f30, f5 */
    cpu->gpr[27] = 4294967295u;   /* li r27,-1 */
    ppc_fsubs(cpu, 4u, 29u, 4u);   /* fsubs f4, f29, f4 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)508, (f32)cpu->fpr[22]);   /* stfs f22,508(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)488, (f32)cpu->fpr[17]);   /* stfs f17,488(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)492, (f32)cpu->fpr[18]);   /* stfs f18,492(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)496, (f32)cpu->fpr[19]);   /* stfs f19,496(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)476, (f32)cpu->fpr[12]);   /* stfs f12,476(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)480, (f32)cpu->fpr[16]);   /* stfs f16,480(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)484, (f32)cpu->fpr[13]);   /* stfs f13,484(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)464, (f32)cpu->fpr[14]);   /* stfs f14,464(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)468, (f32)cpu->fpr[15]);   /* stfs f15,468(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)472, (f32)cpu->fpr[11]);   /* stfs f11,472(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)452, (f32)cpu->fpr[6]);   /* stfs f6,452(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)456, (f32)cpu->fpr[8]);   /* stfs f8,456(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)460, (f32)cpu->fpr[10]);   /* stfs f10,460(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)440, (f32)cpu->fpr[7]);   /* stfs f7,440(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)444, (f32)cpu->fpr[9]);   /* stfs f9,444(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)448, (f32)cpu->fpr[0]);   /* stfs f0,448(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)428, (f32)cpu->fpr[26]);   /* stfs f26,428(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)432, (f32)cpu->fpr[4]);   /* stfs f4,432(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)436, (f32)cpu->fpr[5]);   /* stfs f5,436(r1) */
    cpu->lr = 0x80052980u;
    return 0x805F99B0u;
}

u32 tls_native_fn_80052980(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 440u;   /* addi r3,r1,440 */
    cpu->gpr[4] = cpu->gpr[1] + 428u;   /* addi r4,r1,428 */
    cpu->gpr[5] = cpu->gpr[1] + 404u;   /* addi r5,r1,404 */
    cpu->lr = 0x80052990u;
    return 0x805F99B0u;
}

u32 tls_native_fn_80052990(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 428u;   /* addi r3,r1,428 */
    cpu->gpr[4] = cpu->gpr[1] + 452u;   /* addi r4,r1,452 */
    cpu->gpr[5] = cpu->gpr[1] + 392u;   /* addi r5,r1,392 */
    cpu->lr = 0x800529A0u;
    return 0x805F99B0u;
}

u32 tls_native_fn_800529A0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->gpr[4] = cpu->gpr[1] + 416u;   /* addi r4,r1,416 */
    cpu->lr = 0x800529ACu;
    return 0x805F9990u;
}

u32 tls_native_fn_80052B4C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->gpr[4] = cpu->gpr[1] + 380u;   /* addi r4,r1,380 */
    cpu->lr = 0x80052B58u;
    return 0x805F9990u;
}

u32 tls_native_fn_80052B58(CPUState* cpu) {
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)352);   /* lfs f4,352(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->fpr[15] = cpu->fpr[1];   /* fmr f15, f1 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)348);   /* lfs f3,348(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 332u;   /* addi r3,r1,332 */
    ppc_fmuls(cpu, 5u, 4u, 1u);   /* fmuls f5, f4, f1 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)344);   /* lfs f0,344(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 6u, 3u, 1u);   /* fmuls f6, f3, f1 */
    ppc_fmuls(cpu, 7u, 0u, 1u);   /* fmuls f7, f0, f1 */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)388);   /* lfs f4,388(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)384);   /* lfs f3,384(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)380);   /* lfs f0,380(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 4u, 4u, 5u);   /* fsubs f4, f4, f5 */
    ppc_fsubs(cpu, 3u, 3u, 6u);   /* fsubs f3, f3, f6 */
    ppc_fsubs(cpu, 0u, 0u, 7u);   /* fsubs f0, f0, f7 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)80, (f32)cpu->fpr[7]);   /* stfs f7,80(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)84, (f32)cpu->fpr[6]);   /* stfs f6,84(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)88, (f32)cpu->fpr[5]);   /* stfs f5,88(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)332, (f32)cpu->fpr[0]);   /* stfs f0,332(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)336, (f32)cpu->fpr[3]);   /* stfs f3,336(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)340, (f32)cpu->fpr[4]);   /* stfs f4,340(r1) */
    cpu->lr = 0x80052BACu;
    return 0x805F9920u;
}

u32 tls_native_fn_80052CE8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->gpr[4] = cpu->gpr[1] + 368u;   /* addi r4,r1,368 */
    cpu->lr = 0x80052CF4u;
    return 0x805F9990u;
}

u32 tls_native_fn_80052CF4(CPUState* cpu) {
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)292);   /* lfs f4,292(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->fpr[15] = cpu->fpr[1];   /* fmr f15, f1 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)288);   /* lfs f3,288(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 272u;   /* addi r3,r1,272 */
    ppc_fmuls(cpu, 5u, 4u, 1u);   /* fmuls f5, f4, f1 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)284);   /* lfs f0,284(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 6u, 3u, 1u);   /* fmuls f6, f3, f1 */
    ppc_fmuls(cpu, 7u, 0u, 1u);   /* fmuls f7, f0, f1 */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)376);   /* lfs f4,376(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)372);   /* lfs f3,372(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)368);   /* lfs f0,368(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 4u, 4u, 5u);   /* fsubs f4, f4, f5 */
    ppc_fsubs(cpu, 3u, 3u, 6u);   /* fsubs f3, f3, f6 */
    ppc_fsubs(cpu, 0u, 0u, 7u);   /* fsubs f0, f0, f7 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)56, (f32)cpu->fpr[7]);   /* stfs f7,56(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)60, (f32)cpu->fpr[6]);   /* stfs f6,60(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)64, (f32)cpu->fpr[5]);   /* stfs f5,64(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)272, (f32)cpu->fpr[0]);   /* stfs f0,272(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)276, (f32)cpu->fpr[3]);   /* stfs f3,276(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)280, (f32)cpu->fpr[4]);   /* stfs f4,280(r1) */
    cpu->lr = 0x80052D48u;
    return 0x805F9920u;
}

u32 tls_native_fn_80052E84(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->gpr[4] = cpu->gpr[1] + 356u;   /* addi r4,r1,356 */
    cpu->lr = 0x80052E90u;
    return 0x805F9990u;
}

u32 tls_native_fn_80052E90(CPUState* cpu) {
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)232);   /* lfs f4,232(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->fpr[15] = cpu->fpr[1];   /* fmr f15, f1 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)228);   /* lfs f3,228(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 212u;   /* addi r3,r1,212 */
    ppc_fmuls(cpu, 5u, 4u, 1u);   /* fmuls f5, f4, f1 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)224);   /* lfs f0,224(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 6u, 3u, 1u);   /* fmuls f6, f3, f1 */
    ppc_fmuls(cpu, 7u, 0u, 1u);   /* fmuls f7, f0, f1 */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)364);   /* lfs f4,364(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)360);   /* lfs f3,360(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)356);   /* lfs f0,356(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 4u, 4u, 5u);   /* fsubs f4, f4, f5 */
    ppc_fsubs(cpu, 3u, 3u, 6u);   /* fsubs f3, f3, f6 */
    ppc_fsubs(cpu, 0u, 0u, 7u);   /* fsubs f0, f0, f7 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[7]);   /* stfs f7,32(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[6]);   /* stfs f6,36(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[5]);   /* stfs f5,40(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)212, (f32)cpu->fpr[0]);   /* stfs f0,212(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)216, (f32)cpu->fpr[3]);   /* stfs f3,216(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)220, (f32)cpu->fpr[4]);   /* stfs f4,220(r1) */
    cpu->lr = 0x80052EE4u;
    return 0x805F9920u;
}

u32 tls_native_fn_80053128(CPUState* cpu) {
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)148);   /* lfs f4,148(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 164u;   /* addi r3,r1,164 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lfs f3,144(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 128u;   /* addi r4,r1,128 */
    ppc_fmuls(cpu, 5u, 4u, 31u);   /* fmuls f5, f4, f31 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lfs f0,140(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 6u, 3u, 31u);   /* fmuls f6, f3, f31 */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)172);   /* lfs f4,172(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 7u, 0u, 31u);   /* fmuls f7, f0, f31 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)168);   /* lfs f3,168(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)164);   /* lfs f0,164(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fadds(cpu, 4u, 4u, 5u);   /* fadds f4, f4, f5 */
    ppc_fadds(cpu, 3u, 3u, 6u);   /* fadds f3, f3, f6 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)172);   /* lfs f2,172(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    ppc_fadds(cpu, 0u, 0u, 7u);   /* fadds f0, f0, f7 */
    tls_stf32(cpu, cpu->gpr[29] + (u32)(s32)12, (f32)cpu->fpr[2]);   /* stfs f2,12(r29) */
    cpu->fpr[2] = cpu->fpr[4];   /* fmr f2, f4 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8005316Cu);   /* psq_l f1, 0(r3), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)128, (f32)cpu->fpr[0]);   /* stfs f0,128(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)132, (f32)cpu->fpr[3]);   /* stfs f3,132(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)4, false, 0u, false, 0x80053178u);   /* psq_st f1, 4(r29), 0, 0 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x8005317Cu);   /* psq_l f1, 0(r4), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)16, false, 0u, false, 0x80053180u);   /* psq_st f1, 16(r29), 0, 0 */
    tls_stf32(cpu, cpu->gpr[29] + (u32)(s32)24, (f32)cpu->fpr[2]);   /* stfs f2,24(r29) */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x80053188u);   /* psq_l f1, 0(r28), 0, 0 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)148);   /* lfs f2,148(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)8, (f32)cpu->fpr[7]);   /* stfs f7,8(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)12, (f32)cpu->fpr[6]);   /* stfs f6,12(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[5]);   /* stfs f5,16(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)136, (f32)cpu->fpr[4]);   /* stfs f4,136(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)28, false, 0u, false, 0x800531A0u);   /* psq_st f1, 28(r29), 0, 0 */
    tls_stf32(cpu, cpu->gpr[29] + (u32)(s32)36, (f32)cpu->fpr[2]);   /* stfs f2,36(r29) */
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[11] = cpu->gpr[1] + 592u;   /* addi r11,r1,592 */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)872, false, 0u, false, 0x800531B0u);   /* psq_l f31, 872(r1), 0, 0 */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)864);   /* lfd f31,864(r1) */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)856, false, 0u, false, 0x800531B8u);   /* psq_l f30, 856(r1), 0, 0 */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)848);   /* lfd f30,848(r1) */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)840, false, 0u, false, 0x800531C0u);   /* psq_l f29, 840(r1), 0, 0 */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)832);   /* lfd f29,832(r1) */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)824, false, 0u, false, 0x800531C8u);   /* psq_l f28, 824(r1), 0, 0 */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)816);   /* lfd f28,816(r1) */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)808, false, 0u, false, 0x800531D0u);   /* psq_l f27, 808(r1), 0, 0 */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)800);   /* lfd f27,800(r1) */
    ppc_psq_load_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)792, false, 0u, false, 0x800531D8u);   /* psq_l f26, 792(r1), 0, 0 */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)784);   /* lfd f26,784(r1) */
    ppc_psq_load_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)776, false, 0u, false, 0x800531E0u);   /* psq_l f25, 776(r1), 0, 0 */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)768);   /* lfd f25,768(r1) */
    ppc_psq_load_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)760, false, 0u, false, 0x800531E8u);   /* psq_l f24, 760(r1), 0, 0 */
    cpu->fpr[24] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)752);   /* lfd f24,752(r1) */
    ppc_psq_load_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)744, false, 0u, false, 0x800531F0u);   /* psq_l f23, 744(r1), 0, 0 */
    cpu->fpr[23] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)736);   /* lfd f23,736(r1) */
    ppc_psq_load_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)728, false, 0u, false, 0x800531F8u);   /* psq_l f22, 728(r1), 0, 0 */
    cpu->fpr[22] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)720);   /* lfd f22,720(r1) */
    ppc_psq_load_inline(cpu, 21u, cpu->gpr[1] + (u32)(s32)712, false, 0u, false, 0x80053200u);   /* psq_l f21, 712(r1), 0, 0 */
    cpu->fpr[21] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)704);   /* lfd f21,704(r1) */
    ppc_psq_load_inline(cpu, 20u, cpu->gpr[1] + (u32)(s32)696, false, 0u, false, 0x80053208u);   /* psq_l f20, 696(r1), 0, 0 */
    cpu->fpr[20] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)688);   /* lfd f20,688(r1) */
    ppc_psq_load_inline(cpu, 19u, cpu->gpr[1] + (u32)(s32)680, false, 0u, false, 0x80053210u);   /* psq_l f19, 680(r1), 0, 0 */
    cpu->fpr[19] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)672);   /* lfd f19,672(r1) */
    ppc_psq_load_inline(cpu, 18u, cpu->gpr[1] + (u32)(s32)664, false, 0u, false, 0x80053218u);   /* psq_l f18, 664(r1), 0, 0 */
    cpu->fpr[18] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)656);   /* lfd f18,656(r1) */
    ppc_psq_load_inline(cpu, 17u, cpu->gpr[1] + (u32)(s32)648, false, 0u, false, 0x80053220u);   /* psq_l f17, 648(r1), 0, 0 */
    cpu->fpr[17] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)640);   /* lfd f17,640(r1) */
    ppc_psq_load_inline(cpu, 16u, cpu->gpr[1] + (u32)(s32)632, false, 0u, false, 0x80053228u);   /* psq_l f16, 632(r1), 0, 0 */
    cpu->fpr[16] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)624);   /* lfd f16,624(r1) */
    ppc_psq_load_inline(cpu, 15u, cpu->gpr[1] + (u32)(s32)616, false, 0u, false, 0x80053230u);   /* psq_l f15, 616(r1), 0, 0 */
    cpu->fpr[15] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)608);   /* lfd f15,608(r1) */
    ppc_psq_load_inline(cpu, 14u, cpu->gpr[1] + (u32)(s32)600, false, 0u, false, 0x80053238u);   /* psq_l f14, 600(r1), 0, 0 */
    cpu->fpr[14] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)592);   /* lfd f14,592(r1) */
    cpu->lr = 0x80053244u;
    return 0x80695EF0u;
}

u32 tls_native_fn_80053244(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)884);   /* lwz r0,884(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 880u;   /* addi r1,r1,880 */
    return cpu->lr;   /* blr */
}
