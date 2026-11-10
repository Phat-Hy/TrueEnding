/* Port of fn_8005E838 (0x8005E838, game_equip.c) - 6 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 7 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x8005E838  tls_native_fn_8005E838  pc  none  0x80695E90  0x8005E8B4
// PORT-ROW: 0x8005E9CC  tls_native_fn_8005E9CC  pc  none  0x805F93C0  0x8005EA1C
// PORT-ROW: 0x8005EA1C  tls_native_fn_8005EA1C  pc  none  0x805F93C0  0x8005EA70
// PORT-ROW: 0x8005EA70  tls_native_fn_8005EA70  pc  none  0x805F93C0  0x8005EAC0
// PORT-ROW: 0x8005ECE8  tls_native_fn_8005ECE8  pc  none  0x80695EDC  0x8005ED58
// PORT-ROW: 0x8005ED58  tls_native_fn_8005ED58  pc  none  ret:484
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

u32 tls_native_fn_8005E838(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-480; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -480(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)484, cpu->gpr[0]);   /* stw r0,484(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 272u;   /* addi r11,r1,272 */
    ppc_fp_available_inline(cpu, 0x8005E848);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)464, cpu->fpr[31]);   /* stfd f31,464(r1) */
    ppc_fp_available_inline(cpu, 0x8005E84C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)472, false, 0u, false, 0x8005E84Cu);   /* psq_st f31, 472(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8005E850);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)448, cpu->fpr[30]);   /* stfd f30,448(r1) */
    ppc_fp_available_inline(cpu, 0x8005E854);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)456, false, 0u, false, 0x8005E854u);   /* psq_st f30, 456(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8005E858);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)432, cpu->fpr[29]);   /* stfd f29,432(r1) */
    ppc_fp_available_inline(cpu, 0x8005E85C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)440, false, 0u, false, 0x8005E85Cu);   /* psq_st f29, 440(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8005E860);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)416, cpu->fpr[28]);   /* stfd f28,416(r1) */
    ppc_fp_available_inline(cpu, 0x8005E864);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)424, false, 0u, false, 0x8005E864u);   /* psq_st f28, 424(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8005E868);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)400, cpu->fpr[27]);   /* stfd f27,400(r1) */
    ppc_fp_available_inline(cpu, 0x8005E86C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)408, false, 0u, false, 0x8005E86Cu);   /* psq_st f27, 408(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8005E870);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)384, cpu->fpr[26]);   /* stfd f26,384(r1) */
    ppc_fp_available_inline(cpu, 0x8005E874);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)392, false, 0u, false, 0x8005E874u);   /* psq_st f26, 392(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8005E878);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)368, cpu->fpr[25]);   /* stfd f25,368(r1) */
    ppc_fp_available_inline(cpu, 0x8005E87C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)376, false, 0u, false, 0x8005E87Cu);   /* psq_st f25, 376(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8005E880);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)352, cpu->fpr[24]);   /* stfd f24,352(r1) */
    ppc_fp_available_inline(cpu, 0x8005E884);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)360, false, 0u, false, 0x8005E884u);   /* psq_st f24, 360(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8005E888);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)336, cpu->fpr[23]);   /* stfd f23,336(r1) */
    ppc_fp_available_inline(cpu, 0x8005E88C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)344, false, 0u, false, 0x8005E88Cu);   /* psq_st f23, 344(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8005E890);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)320, cpu->fpr[22]);   /* stfd f22,320(r1) */
    ppc_fp_available_inline(cpu, 0x8005E894);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)328, false, 0u, false, 0x8005E894u);   /* psq_st f22, 328(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8005E898);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)304, cpu->fpr[21]);   /* stfd f21,304(r1) */
    ppc_fp_available_inline(cpu, 0x8005E89C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 21u, cpu->gpr[1] + (u32)(s32)312, false, 0u, false, 0x8005E89Cu);   /* psq_st f21, 312(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8005E8A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)288, cpu->fpr[20]);   /* stfd f20,288(r1) */
    ppc_fp_available_inline(cpu, 0x8005E8A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 20u, cpu->gpr[1] + (u32)(s32)296, false, 0u, false, 0x8005E8A4u);   /* psq_st f20, 296(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8005E8A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)272, cpu->fpr[19]);   /* stfd f19,272(r1) */
    ppc_fp_available_inline(cpu, 0x8005E8AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 19u, cpu->gpr[1] + (u32)(s32)280, false, 0u, false, 0x8005E8ACu);   /* psq_st f19, 280(r1), 0, 0 */
    cpu->lr = 0x8005E8B4u;
    return 0x80695E90u;
}

u32 tls_native_fn_8005E9CC(CPUState* cpu) {
    ppc_fadds(cpu, 3u, 20u, 19u);   /* fadds f3, f20, f19 */
    cpu->gpr[22] = cpu->gpr[1] + 132u;   /* addi r22,r1,132 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31744);   /* lfs f0,-31744(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[30] = cpu->gpr[1] + 168u;   /* addi r30,r1,168 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)164);   /* lfs f2,164(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[6] = cpu->gpr[1] + 120u;   /* addi r6,r1,120 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)176, (f32)cpu->fpr[2]);   /* stfs f2,176(r1) */
    cpu->fpr[2] = cpu->fpr[0];   /* fmr f2, f0 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[24] + (u32)(s32)0, false, 0u, false, 0x8005E9ECu);   /* psq_l f1, 0(r24), 0, 0 */
    cpu->gpr[4] = cpu->gpr[22];   /* or r4, r22, r22 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)120, (f32)cpu->fpr[3]);   /* stfs f3,120(r1) */
    cpu->gpr[5] = cpu->gpr[22];   /* or r5, r22, r22 */
    cpu->gpr[3] = cpu->gpr[25] + 164u;   /* addi r3,r25,164 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)124, (f32)cpu->fpr[21]);   /* stfs f21,124(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x8005EA04u);   /* psq_st f1, 0(r30), 0, 0 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x8005EA08u);   /* psq_l f1, 0(r6), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)128, (f32)cpu->fpr[0]);   /* stfs f0,128(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[22] + (u32)(s32)0, false, 0u, false, 0x8005EA10u);   /* psq_st f1, 0(r22), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)140, (f32)cpu->fpr[2]);   /* stfs f2,140(r1) */
    cpu->lr = 0x8005EA1Cu;
    return 0x805F93C0u;
}

u32 tls_native_fn_8005EA1C(CPUState* cpu) {
    ppc_fadds(cpu, 4u, 20u, 19u);   /* fadds f4, f20, f19 */
    cpu->gpr[21] = cpu->gpr[1] + 108u;   /* addi r21,r1,108 */
    ppc_fadds(cpu, 3u, 21u, 23u);   /* fadds f3, f21, f23 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31744);   /* lfs f0,-31744(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lfs f2,140(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[24] = cpu->gpr[1] + 180u;   /* addi r24,r1,180 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)188, (f32)cpu->fpr[2]);   /* stfs f2,188(r1) */
    cpu->fpr[2] = cpu->fpr[0];   /* fmr f2, f0 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[22] + (u32)(s32)0, false, 0u, false, 0x8005EA3Cu);   /* psq_l f1, 0(r22), 0, 0 */
    cpu->gpr[6] = cpu->gpr[1] + 96u;   /* addi r6,r1,96 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)96, (f32)cpu->fpr[4]);   /* stfs f4,96(r1) */
    cpu->gpr[4] = cpu->gpr[21];   /* or r4, r21, r21 */
    cpu->gpr[5] = cpu->gpr[21];   /* or r5, r21, r21 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)100, (f32)cpu->fpr[3]);   /* stfs f3,100(r1) */
    cpu->gpr[3] = cpu->gpr[25] + 164u;   /* addi r3,r25,164 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[24] + (u32)(s32)0, false, 0u, false, 0x8005EA58u);   /* psq_st f1, 0(r24), 0, 0 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x8005EA5Cu);   /* psq_l f1, 0(r6), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)104, (f32)cpu->fpr[0]);   /* stfs f0,104(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[21] + (u32)(s32)0, false, 0u, false, 0x8005EA64u);   /* psq_st f1, 0(r21), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)116, (f32)cpu->fpr[2]);   /* stfs f2,116(r1) */
    cpu->lr = 0x8005EA70u;
    return 0x805F93C0u;
}

u32 tls_native_fn_8005EA70(CPUState* cpu) {
    ppc_fadds(cpu, 3u, 21u, 23u);   /* fadds f3, f21, f23 */
    cpu->gpr[20] = cpu->gpr[1] + 84u;   /* addi r20,r1,84 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31744);   /* lfs f0,-31744(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[22] = cpu->gpr[1] + 192u;   /* addi r22,r1,192 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lfs f2,116(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[6] = cpu->gpr[1] + 72u;   /* addi r6,r1,72 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)200, (f32)cpu->fpr[2]);   /* stfs f2,200(r1) */
    cpu->fpr[2] = cpu->fpr[0];   /* fmr f2, f0 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[21] + (u32)(s32)0, false, 0u, false, 0x8005EA90u);   /* psq_l f1, 0(r21), 0, 0 */
    cpu->gpr[4] = cpu->gpr[20];   /* or r4, r20, r20 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)72, (f32)cpu->fpr[20]);   /* stfs f20,72(r1) */
    cpu->gpr[5] = cpu->gpr[20];   /* or r5, r20, r20 */
    cpu->gpr[3] = cpu->gpr[25] + 164u;   /* addi r3,r25,164 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)76, (f32)cpu->fpr[3]);   /* stfs f3,76(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[22] + (u32)(s32)0, false, 0u, false, 0x8005EAA8u);   /* psq_st f1, 0(r22), 0, 0 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x8005EAACu);   /* psq_l f1, 0(r6), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)80, (f32)cpu->fpr[0]);   /* stfs f0,80(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[20] + (u32)(s32)0, false, 0u, false, 0x8005EAB4u);   /* psq_st f1, 0(r20), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)92, (f32)cpu->fpr[2]);   /* stfs f2,92(r1) */
    cpu->lr = 0x8005EAC0u;
    return 0x805F93C0u;
}

u32 tls_native_fn_8005ECE8(CPUState* cpu) {
    cpu->gpr[11] = cpu->gpr[1] + 272u;   /* addi r11,r1,272 */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)472, false, 0u, false, 0x8005ECECu);   /* psq_l f31, 472(r1), 0, 0 */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)464);   /* lfd f31,464(r1) */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)456, false, 0u, false, 0x8005ECF4u);   /* psq_l f30, 456(r1), 0, 0 */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)448);   /* lfd f30,448(r1) */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)440, false, 0u, false, 0x8005ECFCu);   /* psq_l f29, 440(r1), 0, 0 */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)432);   /* lfd f29,432(r1) */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)424, false, 0u, false, 0x8005ED04u);   /* psq_l f28, 424(r1), 0, 0 */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)416);   /* lfd f28,416(r1) */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)408, false, 0u, false, 0x8005ED0Cu);   /* psq_l f27, 408(r1), 0, 0 */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)400);   /* lfd f27,400(r1) */
    ppc_psq_load_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)392, false, 0u, false, 0x8005ED14u);   /* psq_l f26, 392(r1), 0, 0 */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)384);   /* lfd f26,384(r1) */
    ppc_psq_load_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)376, false, 0u, false, 0x8005ED1Cu);   /* psq_l f25, 376(r1), 0, 0 */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)368);   /* lfd f25,368(r1) */
    ppc_psq_load_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)360, false, 0u, false, 0x8005ED24u);   /* psq_l f24, 360(r1), 0, 0 */
    cpu->fpr[24] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)352);   /* lfd f24,352(r1) */
    ppc_psq_load_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)344, false, 0u, false, 0x8005ED2Cu);   /* psq_l f23, 344(r1), 0, 0 */
    cpu->fpr[23] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)336);   /* lfd f23,336(r1) */
    ppc_psq_load_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)328, false, 0u, false, 0x8005ED34u);   /* psq_l f22, 328(r1), 0, 0 */
    cpu->fpr[22] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)320);   /* lfd f22,320(r1) */
    ppc_psq_load_inline(cpu, 21u, cpu->gpr[1] + (u32)(s32)312, false, 0u, false, 0x8005ED3Cu);   /* psq_l f21, 312(r1), 0, 0 */
    cpu->fpr[21] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)304);   /* lfd f21,304(r1) */
    ppc_psq_load_inline(cpu, 20u, cpu->gpr[1] + (u32)(s32)296, false, 0u, false, 0x8005ED44u);   /* psq_l f20, 296(r1), 0, 0 */
    cpu->fpr[20] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)288);   /* lfd f20,288(r1) */
    ppc_psq_load_inline(cpu, 19u, cpu->gpr[1] + (u32)(s32)280, false, 0u, false, 0x8005ED4Cu);   /* psq_l f19, 280(r1), 0, 0 */
    cpu->fpr[19] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)272);   /* lfd f19,272(r1) */
    cpu->lr = 0x8005ED58u;
    return 0x80695EDCu;
}

u32 tls_native_fn_8005ED58(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)484);   /* lwz r0,484(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 480u;   /* addi r1,r1,480 */
    return cpu->lr;   /* blr */
}
