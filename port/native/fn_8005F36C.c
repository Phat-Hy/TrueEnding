/* Port of fn_8005F36C (0x8005F36C, game_equip.c) - 4 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 8 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x8005F36C  tls_native_fn_8005F36C  pc  none  0x80695E8C  0x8005F410
// PORT-ROW: 0x8005F628  tls_native_fn_8005F628  pc  none  0x805F93C0  0x8005F65C
// PORT-ROW: 0x8005F864  tls_native_fn_8005F864  pc  none  0x80695ED8  0x8005F8FC
// PORT-ROW: 0x8005F8FC  tls_native_fn_8005F8FC  pc  none  ret:516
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

u32 tls_native_fn_8005F36C(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-512; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -512(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)516, cpu->gpr[0]);   /* stw r0,516(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 224u;   /* addi r11,r1,224 */
    ppc_fp_available_inline(cpu, 0x8005F37C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)496, cpu->fpr[31]);   /* stfd f31,496(r1) */
    ppc_fp_available_inline(cpu, 0x8005F380);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)504, false, 0u, false, 0x8005F380u);   /* psq_st f31, 504(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8005F384);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)480, cpu->fpr[30]);   /* stfd f30,480(r1) */
    ppc_fp_available_inline(cpu, 0x8005F388);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)488, false, 0u, false, 0x8005F388u);   /* psq_st f30, 488(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8005F38C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)464, cpu->fpr[29]);   /* stfd f29,464(r1) */
    ppc_fp_available_inline(cpu, 0x8005F390);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)472, false, 0u, false, 0x8005F390u);   /* psq_st f29, 472(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8005F394);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)448, cpu->fpr[28]);   /* stfd f28,448(r1) */
    ppc_fp_available_inline(cpu, 0x8005F398);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)456, false, 0u, false, 0x8005F398u);   /* psq_st f28, 456(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8005F39C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)432, cpu->fpr[27]);   /* stfd f27,432(r1) */
    ppc_fp_available_inline(cpu, 0x8005F3A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)440, false, 0u, false, 0x8005F3A0u);   /* psq_st f27, 440(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8005F3A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)416, cpu->fpr[26]);   /* stfd f26,416(r1) */
    ppc_fp_available_inline(cpu, 0x8005F3A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)424, false, 0u, false, 0x8005F3A8u);   /* psq_st f26, 424(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8005F3AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)400, cpu->fpr[25]);   /* stfd f25,400(r1) */
    ppc_fp_available_inline(cpu, 0x8005F3B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)408, false, 0u, false, 0x8005F3B0u);   /* psq_st f25, 408(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8005F3B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)384, cpu->fpr[24]);   /* stfd f24,384(r1) */
    ppc_fp_available_inline(cpu, 0x8005F3B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)392, false, 0u, false, 0x8005F3B8u);   /* psq_st f24, 392(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8005F3BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)368, cpu->fpr[23]);   /* stfd f23,368(r1) */
    ppc_fp_available_inline(cpu, 0x8005F3C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)376, false, 0u, false, 0x8005F3C0u);   /* psq_st f23, 376(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8005F3C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)352, cpu->fpr[22]);   /* stfd f22,352(r1) */
    ppc_fp_available_inline(cpu, 0x8005F3C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)360, false, 0u, false, 0x8005F3C8u);   /* psq_st f22, 360(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8005F3CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)336, cpu->fpr[21]);   /* stfd f21,336(r1) */
    ppc_fp_available_inline(cpu, 0x8005F3D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 21u, cpu->gpr[1] + (u32)(s32)344, false, 0u, false, 0x8005F3D0u);   /* psq_st f21, 344(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8005F3D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)320, cpu->fpr[20]);   /* stfd f20,320(r1) */
    ppc_fp_available_inline(cpu, 0x8005F3D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 20u, cpu->gpr[1] + (u32)(s32)328, false, 0u, false, 0x8005F3D8u);   /* psq_st f20, 328(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8005F3DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)304, cpu->fpr[19]);   /* stfd f19,304(r1) */
    ppc_fp_available_inline(cpu, 0x8005F3E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 19u, cpu->gpr[1] + (u32)(s32)312, false, 0u, false, 0x8005F3E0u);   /* psq_st f19, 312(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8005F3E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)288, cpu->fpr[18]);   /* stfd f18,288(r1) */
    ppc_fp_available_inline(cpu, 0x8005F3E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 18u, cpu->gpr[1] + (u32)(s32)296, false, 0u, false, 0x8005F3E8u);   /* psq_st f18, 296(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8005F3EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)272, cpu->fpr[17]);   /* stfd f17,272(r1) */
    ppc_fp_available_inline(cpu, 0x8005F3F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 17u, cpu->gpr[1] + (u32)(s32)280, false, 0u, false, 0x8005F3F0u);   /* psq_st f17, 280(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8005F3F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)256, cpu->fpr[16]);   /* stfd f16,256(r1) */
    ppc_fp_available_inline(cpu, 0x8005F3F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 16u, cpu->gpr[1] + (u32)(s32)264, false, 0u, false, 0x8005F3F8u);   /* psq_st f16, 264(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8005F3FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)240, cpu->fpr[15]);   /* stfd f15,240(r1) */
    ppc_fp_available_inline(cpu, 0x8005F400);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 15u, cpu->gpr[1] + (u32)(s32)248, false, 0u, false, 0x8005F400u);   /* psq_st f15, 248(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8005F404);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)224, cpu->fpr[14]);   /* stfd f14,224(r1) */
    ppc_fp_available_inline(cpu, 0x8005F408);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 14u, cpu->gpr[1] + (u32)(s32)232, false, 0u, false, 0x8005F408u);   /* psq_st f14, 232(r1), 0, 0 */
    cpu->lr = 0x8005F410u;
    return 0x80695E8Cu;
}

u32 tls_native_fn_8005F628(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lfs f0,0(r28) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
    cpu->gpr[3] = cpu->gpr[21] + 164u;   /* addi r3,r21,164 */
    ppc_fadds(cpu, 0u, 0u, 31u);   /* fadds f0, f0, f31 */
    tls_stf32(cpu, cpu->gpr[28] + (u32)(s32)0, (f32)cpu->fpr[0]);   /* stfs f0,0(r28) */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)4);   /* lfs f0,4(r28) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fadds(cpu, 0u, 0u, 30u);   /* fadds f0, f0, f30 */
    tls_stf32(cpu, cpu->gpr[28] + (u32)(s32)4, (f32)cpu->fpr[0]);   /* stfs f0,4(r28) */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)8);   /* lfs f0,8(r28) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fadds(cpu, 0u, 0u, 29u);   /* fadds f0, f0, f29 */
    tls_stf32(cpu, cpu->gpr[28] + (u32)(s32)8, (f32)cpu->fpr[0]);   /* stfs f0,8(r28) */
    cpu->lr = 0x8005F65Cu;
    return 0x805F93C0u;
}

u32 tls_native_fn_8005F864(CPUState* cpu) {
    cpu->gpr[11] = cpu->gpr[1] + 224u;   /* addi r11,r1,224 */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)504, false, 0u, false, 0x8005F868u);   /* psq_l f31, 504(r1), 0, 0 */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)496);   /* lfd f31,496(r1) */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)488, false, 0u, false, 0x8005F870u);   /* psq_l f30, 488(r1), 0, 0 */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)480);   /* lfd f30,480(r1) */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)472, false, 0u, false, 0x8005F878u);   /* psq_l f29, 472(r1), 0, 0 */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)464);   /* lfd f29,464(r1) */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)456, false, 0u, false, 0x8005F880u);   /* psq_l f28, 456(r1), 0, 0 */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)448);   /* lfd f28,448(r1) */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)440, false, 0u, false, 0x8005F888u);   /* psq_l f27, 440(r1), 0, 0 */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)432);   /* lfd f27,432(r1) */
    ppc_psq_load_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)424, false, 0u, false, 0x8005F890u);   /* psq_l f26, 424(r1), 0, 0 */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)416);   /* lfd f26,416(r1) */
    ppc_psq_load_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)408, false, 0u, false, 0x8005F898u);   /* psq_l f25, 408(r1), 0, 0 */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)400);   /* lfd f25,400(r1) */
    ppc_psq_load_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)392, false, 0u, false, 0x8005F8A0u);   /* psq_l f24, 392(r1), 0, 0 */
    cpu->fpr[24] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)384);   /* lfd f24,384(r1) */
    ppc_psq_load_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)376, false, 0u, false, 0x8005F8A8u);   /* psq_l f23, 376(r1), 0, 0 */
    cpu->fpr[23] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)368);   /* lfd f23,368(r1) */
    ppc_psq_load_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)360, false, 0u, false, 0x8005F8B0u);   /* psq_l f22, 360(r1), 0, 0 */
    cpu->fpr[22] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)352);   /* lfd f22,352(r1) */
    ppc_psq_load_inline(cpu, 21u, cpu->gpr[1] + (u32)(s32)344, false, 0u, false, 0x8005F8B8u);   /* psq_l f21, 344(r1), 0, 0 */
    cpu->fpr[21] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)336);   /* lfd f21,336(r1) */
    ppc_psq_load_inline(cpu, 20u, cpu->gpr[1] + (u32)(s32)328, false, 0u, false, 0x8005F8C0u);   /* psq_l f20, 328(r1), 0, 0 */
    cpu->fpr[20] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)320);   /* lfd f20,320(r1) */
    ppc_psq_load_inline(cpu, 19u, cpu->gpr[1] + (u32)(s32)312, false, 0u, false, 0x8005F8C8u);   /* psq_l f19, 312(r1), 0, 0 */
    cpu->fpr[19] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)304);   /* lfd f19,304(r1) */
    ppc_psq_load_inline(cpu, 18u, cpu->gpr[1] + (u32)(s32)296, false, 0u, false, 0x8005F8D0u);   /* psq_l f18, 296(r1), 0, 0 */
    cpu->fpr[18] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)288);   /* lfd f18,288(r1) */
    ppc_psq_load_inline(cpu, 17u, cpu->gpr[1] + (u32)(s32)280, false, 0u, false, 0x8005F8D8u);   /* psq_l f17, 280(r1), 0, 0 */
    cpu->fpr[17] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)272);   /* lfd f17,272(r1) */
    ppc_psq_load_inline(cpu, 16u, cpu->gpr[1] + (u32)(s32)264, false, 0u, false, 0x8005F8E0u);   /* psq_l f16, 264(r1), 0, 0 */
    cpu->fpr[16] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)256);   /* lfd f16,256(r1) */
    ppc_psq_load_inline(cpu, 15u, cpu->gpr[1] + (u32)(s32)248, false, 0u, false, 0x8005F8E8u);   /* psq_l f15, 248(r1), 0, 0 */
    cpu->fpr[15] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)240);   /* lfd f15,240(r1) */
    ppc_psq_load_inline(cpu, 14u, cpu->gpr[1] + (u32)(s32)232, false, 0u, false, 0x8005F8F0u);   /* psq_l f14, 232(r1), 0, 0 */
    cpu->fpr[14] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)224);   /* lfd f14,224(r1) */
    cpu->lr = 0x8005F8FCu;
    return 0x80695ED8u;
}

u32 tls_native_fn_8005F8FC(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)516);   /* lwz r0,516(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 512u;   /* addi r1,r1,512 */
    return cpu->lr;   /* blr */
}
