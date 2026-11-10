/* Port of atn_Model_draw (0x8008FA24, game_marker.c) - 5 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8008FA24  tls_native_fn_8008FA24  pc  none  0x80695EA0  0x8008FAB0
// PORT-ROW: 0x80090060  tls_native_fn_80090060  pc  none  0x8004FF58  0x80090098
// PORT-ROW: 0x800901C0  tls_native_fn_800901C0  pc  none  0x8008EEDC  0x80090228
// PORT-ROW: 0x80090228  tls_native_fn_80090228  pc  none  0x80695EEC  0x800902AC
// PORT-ROW: 0x800902AC  tls_native_fn_800902AC  pc  none  ret:836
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

u32 tls_native_fn_8008FA24(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-832; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -832(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)836, cpu->gpr[0]);   /* stw r0,836(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 592u;   /* addi r11,r1,592 */
    ppc_fp_available_inline(cpu, 0x8008FA34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)816, cpu->fpr[31]);   /* stfd f31,816(r1) */
    ppc_fp_available_inline(cpu, 0x8008FA38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)824, false, 0u, false, 0x8008FA38u);   /* psq_st f31, 824(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008FA3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)800, cpu->fpr[30]);   /* stfd f30,800(r1) */
    ppc_fp_available_inline(cpu, 0x8008FA40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)808, false, 0u, false, 0x8008FA40u);   /* psq_st f30, 808(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008FA44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)784, cpu->fpr[29]);   /* stfd f29,784(r1) */
    ppc_fp_available_inline(cpu, 0x8008FA48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)792, false, 0u, false, 0x8008FA48u);   /* psq_st f29, 792(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008FA4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)768, cpu->fpr[28]);   /* stfd f28,768(r1) */
    ppc_fp_available_inline(cpu, 0x8008FA50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)776, false, 0u, false, 0x8008FA50u);   /* psq_st f28, 776(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008FA54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)752, cpu->fpr[27]);   /* stfd f27,752(r1) */
    ppc_fp_available_inline(cpu, 0x8008FA58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)760, false, 0u, false, 0x8008FA58u);   /* psq_st f27, 760(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008FA5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)736, cpu->fpr[26]);   /* stfd f26,736(r1) */
    ppc_fp_available_inline(cpu, 0x8008FA60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)744, false, 0u, false, 0x8008FA60u);   /* psq_st f26, 744(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008FA64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)720, cpu->fpr[25]);   /* stfd f25,720(r1) */
    ppc_fp_available_inline(cpu, 0x8008FA68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)728, false, 0u, false, 0x8008FA68u);   /* psq_st f25, 728(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008FA6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)704, cpu->fpr[24]);   /* stfd f24,704(r1) */
    ppc_fp_available_inline(cpu, 0x8008FA70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)712, false, 0u, false, 0x8008FA70u);   /* psq_st f24, 712(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008FA74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)688, cpu->fpr[23]);   /* stfd f23,688(r1) */
    ppc_fp_available_inline(cpu, 0x8008FA78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)696, false, 0u, false, 0x8008FA78u);   /* psq_st f23, 696(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008FA7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)672, cpu->fpr[22]);   /* stfd f22,672(r1) */
    ppc_fp_available_inline(cpu, 0x8008FA80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)680, false, 0u, false, 0x8008FA80u);   /* psq_st f22, 680(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008FA84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)656, cpu->fpr[21]);   /* stfd f21,656(r1) */
    ppc_fp_available_inline(cpu, 0x8008FA88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 21u, cpu->gpr[1] + (u32)(s32)664, false, 0u, false, 0x8008FA88u);   /* psq_st f21, 664(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008FA8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)640, cpu->fpr[20]);   /* stfd f20,640(r1) */
    ppc_fp_available_inline(cpu, 0x8008FA90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 20u, cpu->gpr[1] + (u32)(s32)648, false, 0u, false, 0x8008FA90u);   /* psq_st f20, 648(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008FA94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)624, cpu->fpr[19]);   /* stfd f19,624(r1) */
    ppc_fp_available_inline(cpu, 0x8008FA98);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 19u, cpu->gpr[1] + (u32)(s32)632, false, 0u, false, 0x8008FA98u);   /* psq_st f19, 632(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008FA9C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)608, cpu->fpr[18]);   /* stfd f18,608(r1) */
    ppc_fp_available_inline(cpu, 0x8008FAA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 18u, cpu->gpr[1] + (u32)(s32)616, false, 0u, false, 0x8008FAA0u);   /* psq_st f18, 616(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008FAA4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)592, cpu->fpr[17]);   /* stfd f17,592(r1) */
    ppc_fp_available_inline(cpu, 0x8008FAA8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 17u, cpu->gpr[1] + (u32)(s32)600, false, 0u, false, 0x8008FAA8u);   /* psq_st f17, 600(r1), 0, 0 */
    cpu->lr = 0x8008FAB0u;
    return 0x80695EA0u;
}

u32 tls_native_fn_80090060(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)168);   /* lfs f0,168(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 232u;   /* addi r3,r1,232 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[25] + (u32)(s32)0, false, 0u, false, 0x80090068u);   /* psq_l f1, 0(r25), 0, 0 */
    ppc_fmuls(cpu, 0u, 0u, 17u);   /* fmuls f0, f0, f17 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lfs f2,28(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[24] + (u32)(s32)0, false, 0u, false, 0x80090074u);   /* psq_st f1, 0(r24), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)208, (f32)cpu->fpr[2]);   /* stfs f2,208(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)212, (f32)cpu->fpr[0]);   /* stfs f0,212(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x80090080u);   /* psq_st f1, 0(r3), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)240, (f32)cpu->fpr[2]);   /* stfs f2,240(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)244, (f32)cpu->fpr[0]);   /* stfs f0,244(r1) */
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = cpu->gpr[1] + 232u;   /* addi r4,r1,232 */
    cpu->lr = 0x80090098u;
    return 0x8004FF58u;
}

u32 tls_native_fn_800901C0(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)364);   /* lwz r3,364(r31) */
    cpu->gpr[8] = cpu->gpr[1] + 140u;   /* addi r8,r1,140 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31108);   /* lfs f7,-31108(r2) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[9] = cpu->gpr[1] + 128u;   /* addi r9,r1,128 */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r4,72(r3) */
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31104);   /* lfs f0,-31104(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[2] = cpu->fpr[7];   /* fmr f2, f7 */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r4,0(r4) */
    cpu->gpr[5] = cpu->gpr[27];   /* or r5, r27, r27 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)140, (f32)cpu->fpr[7]);   /* stfs f7,140(r1) */
    cpu->gpr[6] = cpu->gpr[29];   /* or r6, r29, r29 */
    cpu->gpr[7] = cpu->gpr[30];   /* or r7, r30, r30 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)144, (f32)cpu->fpr[7]);   /* stfs f7,144(r1) */
    tls_stf32(cpu, cpu->gpr[30] + (u32)(s32)8, (f32)cpu->fpr[2]);   /* stfs f2,8(r30) */
    cpu->fpr[2] = cpu->fpr[0];   /* fmr f2, f0 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[8] + (u32)(s32)0, false, 0u, false, 0x80090200u);   /* psq_l f1, 0(r8), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)128, (f32)cpu->fpr[0]);   /* stfs f0,128(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)132, (f32)cpu->fpr[0]);   /* stfs f0,132(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x8009020Cu);   /* psq_st f1, 0(r30), 0, 0 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[9] + (u32)(s32)0, false, 0u, false, 0x80090210u);   /* psq_l f1, 0(r9), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)148, (f32)cpu->fpr[7]);   /* stfs f7,148(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)136, (f32)cpu->fpr[0]);   /* stfs f0,136(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)12, false, 0u, false, 0x8009021Cu);   /* psq_st f1, 12(r30), 0, 0 */
    tls_stf32(cpu, cpu->gpr[30] + (u32)(s32)20, (f32)cpu->fpr[2]);   /* stfs f2,20(r30) */
    cpu->lr = 0x80090228u;
    return 0x8008EEDCu;
}

u32 tls_native_fn_80090228(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[11] = cpu->gpr[1] + 592u;   /* addi r11,r1,592 */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)824, false, 0u, false, 0x80090230u);   /* psq_l f31, 824(r1), 0, 0 */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)816);   /* lfd f31,816(r1) */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)808, false, 0u, false, 0x80090238u);   /* psq_l f30, 808(r1), 0, 0 */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)800);   /* lfd f30,800(r1) */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)792, false, 0u, false, 0x80090240u);   /* psq_l f29, 792(r1), 0, 0 */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)784);   /* lfd f29,784(r1) */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)776, false, 0u, false, 0x80090248u);   /* psq_l f28, 776(r1), 0, 0 */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)768);   /* lfd f28,768(r1) */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)760, false, 0u, false, 0x80090250u);   /* psq_l f27, 760(r1), 0, 0 */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)752);   /* lfd f27,752(r1) */
    ppc_psq_load_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)744, false, 0u, false, 0x80090258u);   /* psq_l f26, 744(r1), 0, 0 */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)736);   /* lfd f26,736(r1) */
    ppc_psq_load_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)728, false, 0u, false, 0x80090260u);   /* psq_l f25, 728(r1), 0, 0 */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)720);   /* lfd f25,720(r1) */
    ppc_psq_load_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)712, false, 0u, false, 0x80090268u);   /* psq_l f24, 712(r1), 0, 0 */
    cpu->fpr[24] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)704);   /* lfd f24,704(r1) */
    ppc_psq_load_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)696, false, 0u, false, 0x80090270u);   /* psq_l f23, 696(r1), 0, 0 */
    cpu->fpr[23] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)688);   /* lfd f23,688(r1) */
    ppc_psq_load_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)680, false, 0u, false, 0x80090278u);   /* psq_l f22, 680(r1), 0, 0 */
    cpu->fpr[22] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)672);   /* lfd f22,672(r1) */
    ppc_psq_load_inline(cpu, 21u, cpu->gpr[1] + (u32)(s32)664, false, 0u, false, 0x80090280u);   /* psq_l f21, 664(r1), 0, 0 */
    cpu->fpr[21] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)656);   /* lfd f21,656(r1) */
    ppc_psq_load_inline(cpu, 20u, cpu->gpr[1] + (u32)(s32)648, false, 0u, false, 0x80090288u);   /* psq_l f20, 648(r1), 0, 0 */
    cpu->fpr[20] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)640);   /* lfd f20,640(r1) */
    ppc_psq_load_inline(cpu, 19u, cpu->gpr[1] + (u32)(s32)632, false, 0u, false, 0x80090290u);   /* psq_l f19, 632(r1), 0, 0 */
    cpu->fpr[19] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)624);   /* lfd f19,624(r1) */
    ppc_psq_load_inline(cpu, 18u, cpu->gpr[1] + (u32)(s32)616, false, 0u, false, 0x80090298u);   /* psq_l f18, 616(r1), 0, 0 */
    cpu->fpr[18] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)608);   /* lfd f18,608(r1) */
    ppc_psq_load_inline(cpu, 17u, cpu->gpr[1] + (u32)(s32)600, false, 0u, false, 0x800902A0u);   /* psq_l f17, 600(r1), 0, 0 */
    cpu->fpr[17] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)592);   /* lfd f17,592(r1) */
    cpu->lr = 0x800902ACu;
    return 0x80695EECu;
}

u32 tls_native_fn_800902AC(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)836);   /* lwz r0,836(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 832u;   /* addi r1,r1,832 */
    return cpu->lr;   /* blr */
}
