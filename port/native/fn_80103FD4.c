/* Port of fn_80103FD4 (0x80103FD4, game_collision_bsp.c) - 7 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 24 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x80103FD4  tls_native_fn_80103FD4  pc  none  0x80695E78  0x80104078
// PORT-ROW: 0x80104078  tls_native_fn_80104078  pc  none  0x80210220  0x8010409C
// PORT-ROW: 0x8010491C  tls_native_fn_8010491C  pc  none  0x805F93C0  0x8010492C
// PORT-ROW: 0x8010492C  tls_native_fn_8010492C  pc  none  0x805F9940  0x80104988
// PORT-ROW: 0x80104F24  tls_native_fn_80104F24  pc  none  0x805F9920  0x80104F64
// PORT-ROW: 0x80105294  tls_native_fn_80105294  pc  none  0x8017A5D8  0x801052A0
// PORT-ROW: 0x80105500  tls_native_fn_80105500  pc  none  ret:596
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

u32 tls_native_fn_80103FD4(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-592; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -592(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)596, cpu->gpr[0]);   /* stw r0,596(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 304u;   /* addi r11,r1,304 */
    ppc_fp_available_inline(cpu, 0x80103FE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)576, cpu->fpr[31]);   /* stfd f31,576(r1) */
    ppc_fp_available_inline(cpu, 0x80103FE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)584, false, 0u, false, 0x80103FE8u);   /* psq_st f31, 584(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80103FEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)560, cpu->fpr[30]);   /* stfd f30,560(r1) */
    ppc_fp_available_inline(cpu, 0x80103FF0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)568, false, 0u, false, 0x80103FF0u);   /* psq_st f30, 568(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80103FF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)544, cpu->fpr[29]);   /* stfd f29,544(r1) */
    ppc_fp_available_inline(cpu, 0x80103FF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)552, false, 0u, false, 0x80103FF8u);   /* psq_st f29, 552(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80103FFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)528, cpu->fpr[28]);   /* stfd f28,528(r1) */
    ppc_fp_available_inline(cpu, 0x80104000);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)536, false, 0u, false, 0x80104000u);   /* psq_st f28, 536(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80104004);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)512, cpu->fpr[27]);   /* stfd f27,512(r1) */
    ppc_fp_available_inline(cpu, 0x80104008);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)520, false, 0u, false, 0x80104008u);   /* psq_st f27, 520(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8010400C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)496, cpu->fpr[26]);   /* stfd f26,496(r1) */
    ppc_fp_available_inline(cpu, 0x80104010);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)504, false, 0u, false, 0x80104010u);   /* psq_st f26, 504(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80104014);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)480, cpu->fpr[25]);   /* stfd f25,480(r1) */
    ppc_fp_available_inline(cpu, 0x80104018);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)488, false, 0u, false, 0x80104018u);   /* psq_st f25, 488(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8010401C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)464, cpu->fpr[24]);   /* stfd f24,464(r1) */
    ppc_fp_available_inline(cpu, 0x80104020);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)472, false, 0u, false, 0x80104020u);   /* psq_st f24, 472(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80104024);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)448, cpu->fpr[23]);   /* stfd f23,448(r1) */
    ppc_fp_available_inline(cpu, 0x80104028);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)456, false, 0u, false, 0x80104028u);   /* psq_st f23, 456(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8010402C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)432, cpu->fpr[22]);   /* stfd f22,432(r1) */
    ppc_fp_available_inline(cpu, 0x80104030);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)440, false, 0u, false, 0x80104030u);   /* psq_st f22, 440(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80104034);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)416, cpu->fpr[21]);   /* stfd f21,416(r1) */
    ppc_fp_available_inline(cpu, 0x80104038);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 21u, cpu->gpr[1] + (u32)(s32)424, false, 0u, false, 0x80104038u);   /* psq_st f21, 424(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8010403C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)400, cpu->fpr[20]);   /* stfd f20,400(r1) */
    ppc_fp_available_inline(cpu, 0x80104040);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 20u, cpu->gpr[1] + (u32)(s32)408, false, 0u, false, 0x80104040u);   /* psq_st f20, 408(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80104044);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)384, cpu->fpr[19]);   /* stfd f19,384(r1) */
    ppc_fp_available_inline(cpu, 0x80104048);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 19u, cpu->gpr[1] + (u32)(s32)392, false, 0u, false, 0x80104048u);   /* psq_st f19, 392(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8010404C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)368, cpu->fpr[18]);   /* stfd f18,368(r1) */
    ppc_fp_available_inline(cpu, 0x80104050);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 18u, cpu->gpr[1] + (u32)(s32)376, false, 0u, false, 0x80104050u);   /* psq_st f18, 376(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80104054);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)352, cpu->fpr[17]);   /* stfd f17,352(r1) */
    ppc_fp_available_inline(cpu, 0x80104058);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 17u, cpu->gpr[1] + (u32)(s32)360, false, 0u, false, 0x80104058u);   /* psq_st f17, 360(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8010405C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)336, cpu->fpr[16]);   /* stfd f16,336(r1) */
    ppc_fp_available_inline(cpu, 0x80104060);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 16u, cpu->gpr[1] + (u32)(s32)344, false, 0u, false, 0x80104060u);   /* psq_st f16, 344(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80104064);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)320, cpu->fpr[15]);   /* stfd f15,320(r1) */
    ppc_fp_available_inline(cpu, 0x80104068);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 15u, cpu->gpr[1] + (u32)(s32)328, false, 0u, false, 0x80104068u);   /* psq_st f15, 328(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8010406C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)304, cpu->fpr[14]);   /* stfd f14,304(r1) */
    ppc_fp_available_inline(cpu, 0x80104070);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 14u, cpu->gpr[1] + (u32)(s32)312, false, 0u, false, 0x80104070u);   /* psq_st f14, 312(r1), 0, 0 */
    cpu->lr = 0x80104078u;
    return 0x80695E78u;
}

u32 tls_native_fn_80104078(CPUState* cpu) {
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26136);   /* lwz r5,-26136(r13) */
    cpu->gpr[4] = 0x43300000u;   /* lis r4,17200 */
    cpu->gpr[25] = cpu->gpr[3];   /* or r25, r3, r3 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)128, cpu->gpr[4]);   /* stw r4,128(r1) */
    cpu->gpr[0] = cpu->gpr[5] + 848u;   /* addi r0,r5,848 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)972);   /* lwz r3,972(r5) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)216, cpu->gpr[0]);   /* stw r0,216(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)136, cpu->gpr[4]);   /* stw r4,136(r1) */
    cpu->lr = 0x8010409Cu;
    return 0x80210220u;
}

u32 tls_native_fn_8010491C(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[1] + 56u;   /* addi r4,r1,56 */
    cpu->gpr[3] = cpu->gpr[1] + 80u;   /* addi r3,r1,80 */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    cpu->lr = 0x8010492Cu;
    return 0x805F93C0u;
}

u32 tls_native_fn_8010492C(CPUState* cpu) {
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lfs f5,68(r1) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 32u;   /* addi r3,r1,32 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)56);   /* lfs f0,56(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lfs f4,72(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    ppc_fadds(cpu, 7u, 5u, 0u);   /* fadds f7, f5, f0 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)60);   /* lfs f3,60(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)1320);   /* lfs f0,1320(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fadds(cpu, 6u, 4u, 3u);   /* fadds f6, f4, f3 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)1324);   /* lfs f3,1324(r26) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 8u, 7u, 0u);   /* fsubs f8, f7, f0 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)1328);   /* lfs f0,1328(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 3u, 6u, 3u);   /* fsubs f3, f6, f3 */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)76);   /* lfs f5,76(r1) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lfs f4,64(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)68, (f32)cpu->fpr[7]);   /* stfs f7,68(r1) */
    ppc_fadds(cpu, 4u, 5u, 4u);   /* fadds f4, f5, f4 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)72, (f32)cpu->fpr[6]);   /* stfs f6,72(r1) */
    ppc_fsubs(cpu, 0u, 4u, 0u);   /* fsubs f0, f4, f0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)76, (f32)cpu->fpr[4]);   /* stfs f4,76(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[8]);   /* stfs f8,32(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[3]);   /* stfs f3,36(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[0]);   /* stfs f0,40(r1) */
    cpu->lr = 0x80104988u;
    return 0x805F9940u;
}

u32 tls_native_fn_80104F24(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lwz r4,0(r28) */
    cpu->fpr[16] = cpu->fpr[1];   /* fmr f16, f1 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[15] + (u32)(s32)1328);   /* lfs f0,1328(r15) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)1328);   /* lfs f3,1328(r4) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)1324);   /* lfs f5,1324(r4) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 6u, 3u, 0u);   /* fsubs f6, f3, f0 */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[15] + (u32)(s32)1324);   /* lfs f4,1324(r15) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)1320);   /* lfs f3,1320(r4) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[15] + (u32)(s32)1320);   /* lfs f0,1320(r15) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 4u, 5u, 4u);   /* fsubs f4, f5, f4 */
    ppc_fsubs(cpu, 0u, 3u, 0u);   /* fsubs f0, f3, f0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)12, (f32)cpu->fpr[4]);   /* stfs f4,12(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)8, (f32)cpu->fpr[0]);   /* stfs f0,8(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[6]);   /* stfs f6,16(r1) */
    cpu->lr = 0x80104F64u;
    return 0x805F9920u;
}

u32 tls_native_fn_80105294(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lwz r3,0(r28) */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->lr = 0x801052A0u;
    return 0x8017A5D8u;
}

u32 tls_native_fn_80105500(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)596);   /* lwz r0,596(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 592u;   /* addi r1,r1,592 */
    return cpu->lr;   /* blr */
}
