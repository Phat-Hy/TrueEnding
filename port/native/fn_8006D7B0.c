/* Port of gimmick_updateAll (0x8006D7B0, game_gimmick.c) - 22 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8006D7B0  tls_native_fn_8006D7B0  pc  none  0x80695E78  0x8006D854
// PORT-ROW: 0x8006D854  tls_native_fn_8006D854  pc  none  0x80686A48  0x8006D89C
// PORT-ROW: 0x8006D9EC  tls_native_fn_8006D9EC  pc  none  0x80614790  0x8006D9FC
// PORT-ROW: 0x8006DAF8  tls_native_fn_8006DAF8  pc  none  0x80614790  0x8006DB08
// PORT-ROW: 0x8006DE28  tls_native_fn_8006DE28  pc  none  0x805F93C0  0x8006DE7C
// PORT-ROW: 0x8006DE7C  tls_native_fn_8006DE7C  pc  none  0x805F93C0  0x8006DED0
// PORT-ROW: 0x8006DED0  tls_native_fn_8006DED0  pc  none  0x805F93C0  0x8006DF24
// PORT-ROW: 0x8006E07C  tls_native_fn_8006E07C  pc  none  0x80614790  0x8006E08C
// PORT-ROW: 0x8006E188  tls_native_fn_8006E188  pc  none  0x80614790  0x8006E198
// PORT-ROW: 0x8006E2E8  tls_native_fn_8006E2E8  pc  none  0x805F93C0  0x8006E338
// PORT-ROW: 0x8006E338  tls_native_fn_8006E338  pc  none  0x805F93C0  0x8006E384
// PORT-ROW: 0x8006E384  tls_native_fn_8006E384  pc  none  0x805F93C0  0x8006E3CC
// PORT-ROW: 0x8006E52C  tls_native_fn_8006E52C  pc  none  0x80614790  0x8006E53C
// PORT-ROW: 0x8006E638  tls_native_fn_8006E638  pc  none  0x80614790  0x8006E648
// PORT-ROW: 0x8006E7D8  tls_native_fn_8006E7D8  pc  none  0x805F93C0  0x8006E820
// PORT-ROW: 0x8006E820  tls_native_fn_8006E820  pc  none  0x805F93C0  0x8006E868
// PORT-ROW: 0x8006E868  tls_native_fn_8006E868  pc  none  0x805F93C0  0x8006E8B0
// PORT-ROW: 0x8006EA04  tls_native_fn_8006EA04  pc  none  0x805F93C0  0x8006EA50
// PORT-ROW: 0x8006EA50  tls_native_fn_8006EA50  pc  none  0x805F93C0  0x8006EA9C
// PORT-ROW: 0x8006EA9C  tls_native_fn_8006EA9C  pc  none  0x805F93C0  0x8006EAE8
// PORT-ROW: 0x8006ECBC  tls_native_fn_8006ECBC  pc  none  0x80614790  0x8006ECCC
// PORT-ROW: 0x8006EDC8  tls_native_fn_8006EDC8  pc  none  0x80614790  0x8006EDD8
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

u32 tls_native_fn_8006D7B0(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-1184; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -1184(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)1188, cpu->gpr[0]);   /* stw r0,1188(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 896u;   /* addi r11,r1,896 */
    ppc_fp_available_inline(cpu, 0x8006D7C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1168, cpu->fpr[31]);   /* stfd f31,1168(r1) */
    ppc_fp_available_inline(cpu, 0x8006D7C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)1176, false, 0u, false, 0x8006D7C4u);   /* psq_st f31, 1176(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8006D7C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1152, cpu->fpr[30]);   /* stfd f30,1152(r1) */
    ppc_fp_available_inline(cpu, 0x8006D7CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)1160, false, 0u, false, 0x8006D7CCu);   /* psq_st f30, 1160(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8006D7D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1136, cpu->fpr[29]);   /* stfd f29,1136(r1) */
    ppc_fp_available_inline(cpu, 0x8006D7D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)1144, false, 0u, false, 0x8006D7D4u);   /* psq_st f29, 1144(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8006D7D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1120, cpu->fpr[28]);   /* stfd f28,1120(r1) */
    ppc_fp_available_inline(cpu, 0x8006D7DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)1128, false, 0u, false, 0x8006D7DCu);   /* psq_st f28, 1128(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8006D7E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1104, cpu->fpr[27]);   /* stfd f27,1104(r1) */
    ppc_fp_available_inline(cpu, 0x8006D7E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)1112, false, 0u, false, 0x8006D7E4u);   /* psq_st f27, 1112(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8006D7E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1088, cpu->fpr[26]);   /* stfd f26,1088(r1) */
    ppc_fp_available_inline(cpu, 0x8006D7EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)1096, false, 0u, false, 0x8006D7ECu);   /* psq_st f26, 1096(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8006D7F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1072, cpu->fpr[25]);   /* stfd f25,1072(r1) */
    ppc_fp_available_inline(cpu, 0x8006D7F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)1080, false, 0u, false, 0x8006D7F4u);   /* psq_st f25, 1080(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8006D7F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1056, cpu->fpr[24]);   /* stfd f24,1056(r1) */
    ppc_fp_available_inline(cpu, 0x8006D7FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)1064, false, 0u, false, 0x8006D7FCu);   /* psq_st f24, 1064(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8006D800);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1040, cpu->fpr[23]);   /* stfd f23,1040(r1) */
    ppc_fp_available_inline(cpu, 0x8006D804);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)1048, false, 0u, false, 0x8006D804u);   /* psq_st f23, 1048(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8006D808);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1024, cpu->fpr[22]);   /* stfd f22,1024(r1) */
    ppc_fp_available_inline(cpu, 0x8006D80C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)1032, false, 0u, false, 0x8006D80Cu);   /* psq_st f22, 1032(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8006D810);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1008, cpu->fpr[21]);   /* stfd f21,1008(r1) */
    ppc_fp_available_inline(cpu, 0x8006D814);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 21u, cpu->gpr[1] + (u32)(s32)1016, false, 0u, false, 0x8006D814u);   /* psq_st f21, 1016(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8006D818);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)992, cpu->fpr[20]);   /* stfd f20,992(r1) */
    ppc_fp_available_inline(cpu, 0x8006D81C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 20u, cpu->gpr[1] + (u32)(s32)1000, false, 0u, false, 0x8006D81Cu);   /* psq_st f20, 1000(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8006D820);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)976, cpu->fpr[19]);   /* stfd f19,976(r1) */
    ppc_fp_available_inline(cpu, 0x8006D824);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 19u, cpu->gpr[1] + (u32)(s32)984, false, 0u, false, 0x8006D824u);   /* psq_st f19, 984(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8006D828);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)960, cpu->fpr[18]);   /* stfd f18,960(r1) */
    ppc_fp_available_inline(cpu, 0x8006D82C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 18u, cpu->gpr[1] + (u32)(s32)968, false, 0u, false, 0x8006D82Cu);   /* psq_st f18, 968(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8006D830);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)944, cpu->fpr[17]);   /* stfd f17,944(r1) */
    ppc_fp_available_inline(cpu, 0x8006D834);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 17u, cpu->gpr[1] + (u32)(s32)952, false, 0u, false, 0x8006D834u);   /* psq_st f17, 952(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8006D838);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)928, cpu->fpr[16]);   /* stfd f16,928(r1) */
    ppc_fp_available_inline(cpu, 0x8006D83C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 16u, cpu->gpr[1] + (u32)(s32)936, false, 0u, false, 0x8006D83Cu);   /* psq_st f16, 936(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8006D840);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)912, cpu->fpr[15]);   /* stfd f15,912(r1) */
    ppc_fp_available_inline(cpu, 0x8006D844);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 15u, cpu->gpr[1] + (u32)(s32)920, false, 0u, false, 0x8006D844u);   /* psq_st f15, 920(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8006D848);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)896, cpu->fpr[14]);   /* stfd f14,896(r1) */
    ppc_fp_available_inline(cpu, 0x8006D84C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 14u, cpu->gpr[1] + (u32)(s32)904, false, 0u, false, 0x8006D84Cu);   /* psq_st f14, 904(r1), 0, 0 */
    cpu->lr = 0x8006D854u;
    return 0x80695E78u;
}

u32 tls_native_fn_8006D854(CPUState* cpu) {
    cpu->fpr[15] = cpu->fpr[3];   /* fmr f15, f3 */
    cpu->gpr[0] = 0x43300000u;   /* lis r0,17200 */
    cpu->fpr[22] = cpu->fpr[6];   /* fmr f22, f6 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)8, (f32)cpu->fpr[1]);   /* stfs f1,8(r1) */
    cpu->gpr[29] = cpu->gpr[3];   /* or r29, r3, r3 */
    cpu->fpr[23] = cpu->fpr[7];   /* fmr f23, f7 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)12, (f32)cpu->fpr[2]);   /* stfs f2,12(r1) */
    cpu->gpr[30] = cpu->gpr[7];   /* or r30, r7, r7 */
    cpu->gpr[31] = cpu->gpr[9];   /* or r31, r9, r9 */
    cpu->gpr[3] = cpu->gpr[5];   /* or r3, r5, r5 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[5]);   /* stw r5,20(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[4]);   /* stfs f4,16(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)744, cpu->gpr[0]);   /* stw r0,744(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[5]);   /* stfs f5,32(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[6]);   /* stw r6,24(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)752, cpu->gpr[0]);   /* stw r0,752(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[8]);   /* stw r8,28(r1) */
    cpu->lr = 0x8006D89Cu;
    return 0x80686A48u;
}

u32 tls_native_fn_8006D9EC(CPUState* cpu) {
    cpu->gpr[5] = tls_rotl32(cpu->gpr[17], 2) & 0x0000FFFCu;   /* rlwinm r5, r17, 2, 16, 29 */
    cpu->gpr[3] = 128u;   /* li r3,128 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x8006D9FCu;
    return 0x80614790u;
}

u32 tls_native_fn_8006DAF8(CPUState* cpu) {
    cpu->gpr[5] = tls_rotl32(cpu->gpr[17], 2) & 0x0000FFFCu;   /* rlwinm r5, r17, 2, 16, 29 */
    cpu->gpr[3] = 128u;   /* li r3,128 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x8006DB08u;
    return 0x80614790u;
}

u32 tls_native_fn_8006DE28(CPUState* cpu) {
    ppc_fadds(cpu, 3u, 25u, 22u);   /* fadds f3, f25, f22 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)676);   /* lfs f2,676(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    ppc_fadds(cpu, 0u, 26u, 23u);   /* fadds f0, f26, f23 */
    cpu->gpr[3] = cpu->gpr[1] + 668u;   /* addi r3,r1,668 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)632, (f32)cpu->fpr[3]);   /* stfs f3,632(r1) */
    cpu->gpr[4] = cpu->gpr[1] + 644u;   /* addi r4,r1,644 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8006DE40u);   /* psq_l f1, 0(r3), 0, 0 */
    cpu->gpr[6] = cpu->gpr[1] + 632u;   /* addi r6,r1,632 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)704, (f32)cpu->fpr[2]);   /* stfs f2,704(r1) */
    cpu->fpr[2] = cpu->fpr[18];   /* fmr f2, f18 */
    cpu->gpr[3] = cpu->gpr[29] + 0x00030000u;   /* addis r3,r29,3 */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)636, (f32)cpu->fpr[0]);   /* stfs f0,636(r1) */
    cpu->gpr[3] = cpu->gpr[3] + 12904u;   /* addi r3,r3,12904 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[24] + (u32)(s32)0, false, 0u, false, 0x8006DE60u);   /* psq_st f1, 0(r24), 0, 0 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x8006DE64u);   /* psq_l f1, 0(r6), 0, 0 */
    cpu->gpr[6] = cpu->gpr[4];   /* or r6, r4, r4 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)640, (f32)cpu->fpr[18]);   /* stfs f18,640(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x8006DE70u);   /* psq_st f1, 0(r6), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)652, (f32)cpu->fpr[2]);   /* stfs f2,652(r1) */
    cpu->lr = 0x8006DE7Cu;
    return 0x805F93C0u;
}

u32 tls_native_fn_8006DE7C(CPUState* cpu) {
    ppc_fadds(cpu, 3u, 25u, 22u);   /* fadds f3, f25, f22 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)652);   /* lfs f2,652(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    ppc_fadds(cpu, 0u, 24u, 23u);   /* fadds f0, f24, f23 */
    cpu->gpr[3] = cpu->gpr[1] + 644u;   /* addi r3,r1,644 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)608, (f32)cpu->fpr[3]);   /* stfs f3,608(r1) */
    cpu->gpr[4] = cpu->gpr[1] + 620u;   /* addi r4,r1,620 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8006DE94u);   /* psq_l f1, 0(r3), 0, 0 */
    cpu->gpr[6] = cpu->gpr[1] + 608u;   /* addi r6,r1,608 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)716, (f32)cpu->fpr[2]);   /* stfs f2,716(r1) */
    cpu->fpr[2] = cpu->fpr[18];   /* fmr f2, f18 */
    cpu->gpr[3] = cpu->gpr[29] + 0x00030000u;   /* addis r3,r29,3 */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)612, (f32)cpu->fpr[0]);   /* stfs f0,612(r1) */
    cpu->gpr[3] = cpu->gpr[3] + 12904u;   /* addi r3,r3,12904 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[22] + (u32)(s32)0, false, 0u, false, 0x8006DEB4u);   /* psq_st f1, 0(r22), 0, 0 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x8006DEB8u);   /* psq_l f1, 0(r6), 0, 0 */
    cpu->gpr[6] = cpu->gpr[4];   /* or r6, r4, r4 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)616, (f32)cpu->fpr[18]);   /* stfs f18,616(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x8006DEC4u);   /* psq_st f1, 0(r6), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)628, (f32)cpu->fpr[2]);   /* stfs f2,628(r1) */
    cpu->lr = 0x8006DED0u;
    return 0x805F93C0u;
}

u32 tls_native_fn_8006DED0(CPUState* cpu) {
    ppc_fadds(cpu, 3u, 27u, 22u);   /* fadds f3, f27, f22 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)628);   /* lfs f2,628(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    ppc_fadds(cpu, 0u, 24u, 23u);   /* fadds f0, f24, f23 */
    cpu->gpr[3] = cpu->gpr[1] + 620u;   /* addi r3,r1,620 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)584, (f32)cpu->fpr[3]);   /* stfs f3,584(r1) */
    cpu->gpr[4] = cpu->gpr[1] + 596u;   /* addi r4,r1,596 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8006DEE8u);   /* psq_l f1, 0(r3), 0, 0 */
    cpu->gpr[6] = cpu->gpr[1] + 584u;   /* addi r6,r1,584 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)728, (f32)cpu->fpr[2]);   /* stfs f2,728(r1) */
    cpu->fpr[2] = cpu->fpr[18];   /* fmr f2, f18 */
    cpu->gpr[3] = cpu->gpr[29] + 0x00030000u;   /* addis r3,r29,3 */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)588, (f32)cpu->fpr[0]);   /* stfs f0,588(r1) */
    cpu->gpr[3] = cpu->gpr[3] + 12904u;   /* addi r3,r3,12904 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[20] + (u32)(s32)0, false, 0u, false, 0x8006DF08u);   /* psq_st f1, 0(r20), 0, 0 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x8006DF0Cu);   /* psq_l f1, 0(r6), 0, 0 */
    cpu->gpr[6] = cpu->gpr[4];   /* or r6, r4, r4 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)592, (f32)cpu->fpr[18]);   /* stfs f18,592(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x8006DF18u);   /* psq_st f1, 0(r6), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)604, (f32)cpu->fpr[2]);   /* stfs f2,604(r1) */
    cpu->lr = 0x8006DF24u;
    return 0x805F93C0u;
}

u32 tls_native_fn_8006E07C(CPUState* cpu) {
    cpu->gpr[5] = tls_rotl32(cpu->gpr[17], 2) & 0x0000FFFCu;   /* rlwinm r5, r17, 2, 16, 29 */
    cpu->gpr[3] = 128u;   /* li r3,128 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x8006E08Cu;
    return 0x80614790u;
}

u32 tls_native_fn_8006E188(CPUState* cpu) {
    cpu->gpr[5] = tls_rotl32(cpu->gpr[17], 2) & 0x0000FFFCu;   /* rlwinm r5, r17, 2, 16, 29 */
    cpu->gpr[3] = 128u;   /* li r3,128 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x8006E198u;
    return 0x80614790u;
}

u32 tls_native_fn_8006E2E8(CPUState* cpu) {
    ppc_fadds(cpu, 3u, 25u, 17u);   /* fadds f3, f25, f17 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)516);   /* lfs f2,516(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    ppc_fadds(cpu, 0u, 26u, 16u);   /* fadds f0, f26, f16 */
    cpu->gpr[3] = cpu->gpr[1] + 508u;   /* addi r3,r1,508 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)472, (f32)cpu->fpr[3]);   /* stfs f3,472(r1) */
    cpu->gpr[4] = cpu->gpr[1] + 484u;   /* addi r4,r1,484 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8006E300u);   /* psq_l f1, 0(r3), 0, 0 */
    cpu->gpr[6] = cpu->gpr[1] + 472u;   /* addi r6,r1,472 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)704, (f32)cpu->fpr[2]);   /* stfs f2,704(r1) */
    cpu->fpr[2] = cpu->fpr[18];   /* fmr f2, f18 */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    cpu->gpr[3] = cpu->gpr[27] + 12904u;   /* addi r3,r27,12904 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)476, (f32)cpu->fpr[0]);   /* stfs f0,476(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[24] + (u32)(s32)0, false, 0u, false, 0x8006E31Cu);   /* psq_st f1, 0(r24), 0, 0 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x8006E320u);   /* psq_l f1, 0(r6), 0, 0 */
    cpu->gpr[6] = cpu->gpr[4];   /* or r6, r4, r4 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)480, (f32)cpu->fpr[18]);   /* stfs f18,480(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x8006E32Cu);   /* psq_st f1, 0(r6), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)492, (f32)cpu->fpr[2]);   /* stfs f2,492(r1) */
    cpu->lr = 0x8006E338u;
    return 0x805F93C0u;
}

u32 tls_native_fn_8006E338(CPUState* cpu) {
    ppc_fadds(cpu, 3u, 25u, 17u);   /* fadds f3, f25, f17 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)492);   /* lfs f2,492(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    ppc_fadds(cpu, 0u, 24u, 16u);   /* fadds f0, f24, f16 */
    cpu->gpr[3] = cpu->gpr[1] + 484u;   /* addi r3,r1,484 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)448, (f32)cpu->fpr[3]);   /* stfs f3,448(r1) */
    cpu->gpr[6] = cpu->gpr[1] + 448u;   /* addi r6,r1,448 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8006E350u);   /* psq_l f1, 0(r3), 0, 0 */
    cpu->gpr[4] = cpu->gpr[14];   /* or r4, r14, r14 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)716, (f32)cpu->fpr[2]);   /* stfs f2,716(r1) */
    cpu->fpr[2] = cpu->fpr[18];   /* fmr f2, f18 */
    cpu->gpr[5] = cpu->gpr[14];   /* or r5, r14, r14 */
    cpu->gpr[3] = cpu->gpr[27] + 12904u;   /* addi r3,r27,12904 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)452, (f32)cpu->fpr[0]);   /* stfs f0,452(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[22] + (u32)(s32)0, false, 0u, false, 0x8006E36Cu);   /* psq_st f1, 0(r22), 0, 0 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x8006E370u);   /* psq_l f1, 0(r6), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)456, (f32)cpu->fpr[18]);   /* stfs f18,456(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[14] + (u32)(s32)0, false, 0u, false, 0x8006E378u);   /* psq_st f1, 0(r14), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)468, (f32)cpu->fpr[2]);   /* stfs f2,468(r1) */
    cpu->lr = 0x8006E384u;
    return 0x805F93C0u;
}

u32 tls_native_fn_8006E384(CPUState* cpu) {
    ppc_fadds(cpu, 3u, 27u, 17u);   /* fadds f3, f27, f17 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)468);   /* lfs f2,468(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    ppc_fadds(cpu, 0u, 24u, 16u);   /* fadds f0, f24, f16 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)728, (f32)cpu->fpr[2]);   /* stfs f2,728(r1) */
    cpu->fpr[2] = cpu->fpr[18];   /* fmr f2, f18 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[14] + (u32)(s32)0, false, 0u, false, 0x8006E398u);   /* psq_l f1, 0(r14), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)424, (f32)cpu->fpr[3]);   /* stfs f3,424(r1) */
    cpu->gpr[6] = cpu->gpr[1] + 424u;   /* addi r6,r1,424 */
    cpu->gpr[4] = cpu->gpr[26];   /* or r4, r26, r26 */
    cpu->gpr[5] = cpu->gpr[26];   /* or r5, r26, r26 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)428, (f32)cpu->fpr[0]);   /* stfs f0,428(r1) */
    cpu->gpr[3] = cpu->gpr[27] + 12904u;   /* addi r3,r27,12904 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[20] + (u32)(s32)0, false, 0u, false, 0x8006E3B4u);   /* psq_st f1, 0(r20), 0, 0 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x8006E3B8u);   /* psq_l f1, 0(r6), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)432, (f32)cpu->fpr[18]);   /* stfs f18,432(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)0, false, 0u, false, 0x8006E3C0u);   /* psq_st f1, 0(r26), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)444, (f32)cpu->fpr[2]);   /* stfs f2,444(r1) */
    cpu->lr = 0x8006E3CCu;
    return 0x805F93C0u;
}

u32 tls_native_fn_8006E52C(CPUState* cpu) {
    cpu->gpr[5] = tls_rotl32(cpu->gpr[17], 2) & 0x0000FFFCu;   /* rlwinm r5, r17, 2, 16, 29 */
    cpu->gpr[3] = 128u;   /* li r3,128 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x8006E53Cu;
    return 0x80614790u;
}

u32 tls_native_fn_8006E638(CPUState* cpu) {
    cpu->gpr[5] = tls_rotl32(cpu->gpr[17], 2) & 0x0000FFFCu;   /* rlwinm r5, r17, 2, 16, 29 */
    cpu->gpr[3] = 128u;   /* li r3,128 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x8006E648u;
    return 0x80614790u;
}

u32 tls_native_fn_8006E7D8(CPUState* cpu) {
    ppc_fadds(cpu, 3u, 25u, 16u);   /* fadds f3, f25, f16 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)356);   /* lfs f2,356(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    ppc_fadds(cpu, 0u, 26u, 17u);   /* fadds f0, f26, f17 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)704, (f32)cpu->fpr[2]);   /* stfs f2,704(r1) */
    cpu->fpr[2] = cpu->fpr[18];   /* fmr f2, f18 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[25] + (u32)(s32)0, false, 0u, false, 0x8006E7ECu);   /* psq_l f1, 0(r25), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)312, (f32)cpu->fpr[3]);   /* stfs f3,312(r1) */
    cpu->gpr[6] = cpu->gpr[1] + 312u;   /* addi r6,r1,312 */
    cpu->gpr[4] = cpu->gpr[23];   /* or r4, r23, r23 */
    cpu->gpr[5] = cpu->gpr[23];   /* or r5, r23, r23 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)316, (f32)cpu->fpr[0]);   /* stfs f0,316(r1) */
    cpu->gpr[3] = cpu->gpr[27] + 12904u;   /* addi r3,r27,12904 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[24] + (u32)(s32)0, false, 0u, false, 0x8006E808u);   /* psq_st f1, 0(r24), 0, 0 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x8006E80Cu);   /* psq_l f1, 0(r6), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)320, (f32)cpu->fpr[18]);   /* stfs f18,320(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[23] + (u32)(s32)0, false, 0u, false, 0x8006E814u);   /* psq_st f1, 0(r23), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)332, (f32)cpu->fpr[2]);   /* stfs f2,332(r1) */
    cpu->lr = 0x8006E820u;
    return 0x805F93C0u;
}

u32 tls_native_fn_8006E820(CPUState* cpu) {
    ppc_fadds(cpu, 3u, 25u, 16u);   /* fadds f3, f25, f16 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)332);   /* lfs f2,332(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    ppc_fadds(cpu, 0u, 24u, 17u);   /* fadds f0, f24, f17 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)716, (f32)cpu->fpr[2]);   /* stfs f2,716(r1) */
    cpu->fpr[2] = cpu->fpr[18];   /* fmr f2, f18 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[23] + (u32)(s32)0, false, 0u, false, 0x8006E834u);   /* psq_l f1, 0(r23), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)288, (f32)cpu->fpr[3]);   /* stfs f3,288(r1) */
    cpu->gpr[6] = cpu->gpr[1] + 288u;   /* addi r6,r1,288 */
    cpu->gpr[4] = cpu->gpr[21];   /* or r4, r21, r21 */
    cpu->gpr[5] = cpu->gpr[21];   /* or r5, r21, r21 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)292, (f32)cpu->fpr[0]);   /* stfs f0,292(r1) */
    cpu->gpr[3] = cpu->gpr[27] + 12904u;   /* addi r3,r27,12904 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[22] + (u32)(s32)0, false, 0u, false, 0x8006E850u);   /* psq_st f1, 0(r22), 0, 0 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x8006E854u);   /* psq_l f1, 0(r6), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)296, (f32)cpu->fpr[18]);   /* stfs f18,296(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[21] + (u32)(s32)0, false, 0u, false, 0x8006E85Cu);   /* psq_st f1, 0(r21), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)308, (f32)cpu->fpr[2]);   /* stfs f2,308(r1) */
    cpu->lr = 0x8006E868u;
    return 0x805F93C0u;
}

u32 tls_native_fn_8006E868(CPUState* cpu) {
    ppc_fadds(cpu, 3u, 27u, 16u);   /* fadds f3, f27, f16 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)308);   /* lfs f2,308(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    ppc_fadds(cpu, 0u, 24u, 17u);   /* fadds f0, f24, f17 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)728, (f32)cpu->fpr[2]);   /* stfs f2,728(r1) */
    cpu->fpr[2] = cpu->fpr[18];   /* fmr f2, f18 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[21] + (u32)(s32)0, false, 0u, false, 0x8006E87Cu);   /* psq_l f1, 0(r21), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)264, (f32)cpu->fpr[3]);   /* stfs f3,264(r1) */
    cpu->gpr[6] = cpu->gpr[1] + 264u;   /* addi r6,r1,264 */
    cpu->gpr[4] = cpu->gpr[19];   /* or r4, r19, r19 */
    cpu->gpr[5] = cpu->gpr[19];   /* or r5, r19, r19 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)268, (f32)cpu->fpr[0]);   /* stfs f0,268(r1) */
    cpu->gpr[3] = cpu->gpr[27] + 12904u;   /* addi r3,r27,12904 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[20] + (u32)(s32)0, false, 0u, false, 0x8006E898u);   /* psq_st f1, 0(r20), 0, 0 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x8006E89Cu);   /* psq_l f1, 0(r6), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)272, (f32)cpu->fpr[18]);   /* stfs f18,272(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[19] + (u32)(s32)0, false, 0u, false, 0x8006E8A4u);   /* psq_st f1, 0(r19), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)284, (f32)cpu->fpr[2]);   /* stfs f2,284(r1) */
    cpu->lr = 0x8006E8B0u;
    return 0x805F93C0u;
}

u32 tls_native_fn_8006EA04(CPUState* cpu) {
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)196);   /* lfs f2,196(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 188u;   /* addi r3,r1,188 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)704, (f32)cpu->fpr[2]);   /* stfs f2,704(r1) */
    cpu->fpr[2] = cpu->fpr[18];   /* fmr f2, f18 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8006EA14u);   /* psq_l f1, 0(r3), 0, 0 */
    cpu->gpr[6] = cpu->gpr[29] + 0x00030000u;   /* addis r6,r29,3 */
    cpu->gpr[4] = cpu->gpr[1] + 164u;   /* addi r4,r1,164 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)152, (f32)cpu->fpr[25]);   /* stfs f25,152(r1) */
    cpu->gpr[3] = cpu->gpr[6] + 12904u;   /* addi r3,r6,12904 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)156, (f32)cpu->fpr[26]);   /* stfs f26,156(r1) */
    cpu->gpr[6] = cpu->gpr[1] + 152u;   /* addi r6,r1,152 */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[24] + (u32)(s32)0, false, 0u, false, 0x8006EA34u);   /* psq_st f1, 0(r24), 0, 0 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x8006EA38u);   /* psq_l f1, 0(r6), 0, 0 */
    cpu->gpr[6] = cpu->gpr[4];   /* or r6, r4, r4 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)160, (f32)cpu->fpr[18]);   /* stfs f18,160(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x8006EA44u);   /* psq_st f1, 0(r6), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)172, (f32)cpu->fpr[2]);   /* stfs f2,172(r1) */
    cpu->lr = 0x8006EA50u;
    return 0x805F93C0u;
}

u32 tls_native_fn_8006EA50(CPUState* cpu) {
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)172);   /* lfs f2,172(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 164u;   /* addi r3,r1,164 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)716, (f32)cpu->fpr[2]);   /* stfs f2,716(r1) */
    cpu->fpr[2] = cpu->fpr[18];   /* fmr f2, f18 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8006EA60u);   /* psq_l f1, 0(r3), 0, 0 */
    cpu->gpr[6] = cpu->gpr[29] + 0x00030000u;   /* addis r6,r29,3 */
    cpu->gpr[4] = cpu->gpr[1] + 140u;   /* addi r4,r1,140 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)128, (f32)cpu->fpr[25]);   /* stfs f25,128(r1) */
    cpu->gpr[3] = cpu->gpr[6] + 12904u;   /* addi r3,r6,12904 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)132, (f32)cpu->fpr[24]);   /* stfs f24,132(r1) */
    cpu->gpr[6] = cpu->gpr[1] + 128u;   /* addi r6,r1,128 */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[22] + (u32)(s32)0, false, 0u, false, 0x8006EA80u);   /* psq_st f1, 0(r22), 0, 0 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x8006EA84u);   /* psq_l f1, 0(r6), 0, 0 */
    cpu->gpr[6] = cpu->gpr[4];   /* or r6, r4, r4 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)136, (f32)cpu->fpr[18]);   /* stfs f18,136(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x8006EA90u);   /* psq_st f1, 0(r6), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)148, (f32)cpu->fpr[2]);   /* stfs f2,148(r1) */
    cpu->lr = 0x8006EA9Cu;
    return 0x805F93C0u;
}

u32 tls_native_fn_8006EA9C(CPUState* cpu) {
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)148);   /* lfs f2,148(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 140u;   /* addi r3,r1,140 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)728, (f32)cpu->fpr[2]);   /* stfs f2,728(r1) */
    cpu->fpr[2] = cpu->fpr[18];   /* fmr f2, f18 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8006EAACu);   /* psq_l f1, 0(r3), 0, 0 */
    cpu->gpr[6] = cpu->gpr[29] + 0x00030000u;   /* addis r6,r29,3 */
    cpu->gpr[4] = cpu->gpr[1] + 116u;   /* addi r4,r1,116 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)104, (f32)cpu->fpr[27]);   /* stfs f27,104(r1) */
    cpu->gpr[3] = cpu->gpr[6] + 12904u;   /* addi r3,r6,12904 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)108, (f32)cpu->fpr[24]);   /* stfs f24,108(r1) */
    cpu->gpr[6] = cpu->gpr[1] + 104u;   /* addi r6,r1,104 */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[20] + (u32)(s32)0, false, 0u, false, 0x8006EACCu);   /* psq_st f1, 0(r20), 0, 0 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x8006EAD0u);   /* psq_l f1, 0(r6), 0, 0 */
    cpu->gpr[6] = cpu->gpr[4];   /* or r6, r4, r4 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)112, (f32)cpu->fpr[18]);   /* stfs f18,112(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x8006EADCu);   /* psq_st f1, 0(r6), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)124, (f32)cpu->fpr[2]);   /* stfs f2,124(r1) */
    cpu->lr = 0x8006EAE8u;
    return 0x805F93C0u;
}

u32 tls_native_fn_8006ECBC(CPUState* cpu) {
    cpu->gpr[5] = tls_rotl32(cpu->gpr[17], 2) & 0x0000FFFCu;   /* rlwinm r5, r17, 2, 16, 29 */
    cpu->gpr[3] = 128u;   /* li r3,128 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x8006ECCCu;
    return 0x80614790u;
}

u32 tls_native_fn_8006EDC8(CPUState* cpu) {
    cpu->gpr[5] = tls_rotl32(cpu->gpr[17], 2) & 0x0000FFFCu;   /* rlwinm r5, r17, 2, 16, 29 */
    cpu->gpr[3] = 128u;   /* li r3,128 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x8006EDD8u;
    return 0x80614790u;
}
