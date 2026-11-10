/* Port of fn_803CB044 (0x803CB044, game_town_npc_manager.c) - 15 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 0 pieces are REFUSED rather than approximated. A piece that contains a branch is emitted as a
 * REGION (5c.46 AP-DH): the whole instruction set every path reaches, rendered as C control flow,
 * with each exit the body's own hand-over - so one row covers a piece that can end at any one of
 * several calls, or at a call on one path and its own return on another.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x803CB044  tls_native_fn_803CB044  pc  none  0x80695E7C	0x803CB0A8   # piece 0
// PORT-ROW: 0x803CB0A8  tls_native_fn_803CB0A8  pc  none  0x805F8E70	0x803CB0F4   # piece 1
// PORT-ROW: 0x803CB0F4  tls_native_fn_803CB0F4  pc  none  0x805F93C0	0x803CB104   # piece 2
// PORT-ROW: 0x803CB104  tls_native_fn_803CB104  pc  none  yield:0x803CAED0,yield:0x803CB154   # piece 3 (returns cpu->lr)
// PORT-ROW: 0x803CB1D4  tls_native_fn_803CB1D4  pc  none  yield:0x803CAED0,yield:0x803CB154   # piece 4 (returns cpu->lr)
// PORT-ROW: 0x803CB250  tls_native_fn_803CB250  pc  none  0x805F99B0	0x803CB26C   # piece 5
// PORT-ROW: 0x803CB26C  tls_native_fn_803CB26C  pc  none  0x805F9990	0x803CB278   # piece 6
// PORT-ROW: 0x803CB278  tls_native_fn_803CB278  pc  none  yield:0x803CAED0,yield:0x803CB154   # piece 7 (returns cpu->lr)
// PORT-ROW: 0x803CB2D0  tls_native_fn_803CB2D0  pc  none  yield:0x803CAED0,yield:0x803CB154   # piece 8 (returns cpu->lr)
// PORT-ROW: 0x803CB318  tls_native_fn_803CB318  pc  none  yield:0x803CAED0,yield:0x803CB154   # piece 9 (returns cpu->lr)
// PORT-ROW: 0x803CB33C  tls_native_fn_803CB33C  pc  none  0x805F9990	0x803CB348   # piece 10
// PORT-ROW: 0x803CB348  tls_native_fn_803CB348  pc  none  yield:0x803CAED0,yield:0x803CB154   # piece 11 (returns cpu->lr)
// PORT-ROW: 0x803CB378  tls_native_fn_803CB378  pc  none  0x8004ED34	0x803CB398   # piece 12
// PORT-ROW: 0x803CB398  tls_native_fn_803CB398  pc  none  yield:0x803CAED0,yield:0x803CB154   # piece 13 (returns cpu->lr)
// PORT-ROW: 0x803CB464  tls_native_fn_803CB464  pc  none  ret:596   # piece 14 (returns the caller's lr from r1+596 - 4 columns?)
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
static f64 tls_ps_from_bits(u32 bits) { u64 x = bits; u64 exp = (x >> 23) & 0xFFu; u64 frac = x & 0x007FFFFFu; u64 result; if (exp > 0 && exp < 255) {  u64 y = !(exp >> 7); u64 z = (y << 61) | (y << 60) | (y << 59);  result = ((x & 0xC0000000u) << 32) | z | ((x & 0x3FFFFFFFu) << 29); } else if (exp == 0 && frac != 0) {  exp = 1023 - 126;  do { frac <<= 1; exp -= 1; } while ((frac & 0x00800000u) == 0);  result = ((x & 0x80000000u) << 32) | (exp << 52) | ((frac & 0x007FFFFFu) << 29); } else {  u64 y = exp >> 7; u64 z = (y << 61) | (y << 60) | (y << 59);  result = ((x & 0xC0000000u) << 32) | z | ((x & 0x3FFFFFFFu) << 29); } f64 value; memcpy(&value, &result, sizeof(value)); return value; }
static u32 tls_ps_to_bits(f64 value) { u64 bits; memcpy(&bits, &value, sizeof(bits)); u32 exp = (u32)((bits >> 52) & 0x7FFu); if (exp > 896 || (bits & 0x7FFFFFFFFFFFFFFFull) == 0)  return (u32)(((bits >> 32) & 0xC0000000u) | ((bits >> 29) & 0x3FFFFFFFu)); if (exp >= 874) {  u32 result = (u32)(0x80000000u | ((bits & 0x000FFFFFFFFFFFFFull) >> 21));  result >>= 905 - exp; result |= (u32)((bits >> 32) & 0x80000000u); return result; } return (u32)(((bits >> 32) & 0xC0000000u) | ((bits >> 29) & 0x3FFFFFFFu)); }

u32 tls_native_fn_803CB044(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-592; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -592(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)596, cpu->gpr[0]);   /* stw r0,596(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 432u;   /* addi r11,r1,432 */
    ppc_fp_available_inline(cpu, 0x803CB054);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)576, cpu->fpr[31]);   /* stfd f31,576(r1) */
    ppc_fp_available_inline(cpu, 0x803CB058);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)584, false, 0u, false, 0x803CB058u);   /* psq_st f31, 584(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x803CB05C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)560, cpu->fpr[30]);   /* stfd f30,560(r1) */
    ppc_fp_available_inline(cpu, 0x803CB060);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)568, false, 0u, false, 0x803CB060u);   /* psq_st f30, 568(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x803CB064);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)544, cpu->fpr[29]);   /* stfd f29,544(r1) */
    ppc_fp_available_inline(cpu, 0x803CB068);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)552, false, 0u, false, 0x803CB068u);   /* psq_st f29, 552(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x803CB06C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)528, cpu->fpr[28]);   /* stfd f28,528(r1) */
    ppc_fp_available_inline(cpu, 0x803CB070);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)536, false, 0u, false, 0x803CB070u);   /* psq_st f28, 536(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x803CB074);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)512, cpu->fpr[27]);   /* stfd f27,512(r1) */
    ppc_fp_available_inline(cpu, 0x803CB078);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)520, false, 0u, false, 0x803CB078u);   /* psq_st f27, 520(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x803CB07C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)496, cpu->fpr[26]);   /* stfd f26,496(r1) */
    ppc_fp_available_inline(cpu, 0x803CB080);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)504, false, 0u, false, 0x803CB080u);   /* psq_st f26, 504(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x803CB084);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)480, cpu->fpr[25]);   /* stfd f25,480(r1) */
    ppc_fp_available_inline(cpu, 0x803CB088);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)488, false, 0u, false, 0x803CB088u);   /* psq_st f25, 488(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x803CB08C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)464, cpu->fpr[24]);   /* stfd f24,464(r1) */
    ppc_fp_available_inline(cpu, 0x803CB090);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)472, false, 0u, false, 0x803CB090u);   /* psq_st f24, 472(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x803CB094);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)448, cpu->fpr[23]);   /* stfd f23,448(r1) */
    ppc_fp_available_inline(cpu, 0x803CB098);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)456, false, 0u, false, 0x803CB098u);   /* psq_st f23, 456(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x803CB09C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)432, cpu->fpr[22]);   /* stfd f22,432(r1) */
    ppc_fp_available_inline(cpu, 0x803CB0A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)440, false, 0u, false, 0x803CB0A0u);   /* psq_st f22, 440(r1), 0, 0 */
    cpu->lr = 0x803CB0A8u;
    return 0x80695E7Cu;
}

u32 tls_native_fn_803CB0A8(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x803CB0A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-10468);   /* lfs f3,-10468(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->gpr[31] = 0u;   /* li r31,0 */
    ppc_fp_available_inline(cpu, 0x803CB0B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-10472);   /* lfs f0,-10472(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[16] = cpu->gpr[3];   /* or r16, r3, r3 */
    ppc_fp_available_inline(cpu, 0x803CB0B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)112, (f32)cpu->fpr[3]);   /* stfs f3,112(r1) */
    cpu->gpr[17] = cpu->gpr[4];   /* or r17, r4, r4 */
    cpu->gpr[18] = cpu->gpr[5];   /* or r18, r5, r5 */
    cpu->gpr[19] = cpu->gpr[6];   /* or r19, r6, r6 */
    ppc_fp_available_inline(cpu, 0x803CB0C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)116, (f32)cpu->fpr[3]);   /* stfs f3,116(r1) */
    cpu->gpr[20] = cpu->gpr[7];   /* or r20, r7, r7 */
    cpu->gpr[3] = cpu->gpr[1] + 152u;   /* addi r3,r1,152 */
    cpu->gpr[4] = 121u;   /* li r4,121 */
    ppc_fp_available_inline(cpu, 0x803CB0D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)120, (f32)cpu->fpr[0]);   /* stfs f0,120(r1) */
    ppc_fp_available_inline(cpu, 0x803CB0DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)1336);   /* lfs f1,1336(r5) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)332, cpu->gpr[31]);   /* stw r31,332(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)336, cpu->gpr[31]);   /* stw r31,336(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)340, cpu->gpr[31]);   /* stw r31,340(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)344, cpu->gpr[31]);   /* stw r31,344(r1) */
    cpu->lr = 0x803CB0F4u;
    return 0x805F8E70u;
}

u32 tls_native_fn_803CB0F4(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[1] + 112u;   /* addi r4,r1,112 */
    cpu->gpr[3] = cpu->gpr[1] + 152u;   /* addi r3,r1,152 */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    cpu->lr = 0x803CB104u;
    return 0x805F93C0u;
}

u32 tls_native_fn_803CB104(CPUState* cpu) {
    goto label_803CB104;   /* the region is a graph: enter at the row's pc */
label_803CAED0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-80; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -80(r1) */
label_803CAED4:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_803CAED8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[0]);   /* stw r0,84(r1) */
label_803CAEDC:;
    cpu->gpr[11] = cpu->gpr[1] + 80u;   /* addi r11,r1,80 */
label_803CAEE0:;
    cpu->lr = 0x803CAEE4u;   /* continuation of the call at 803CAEE0 */
    return 0x80695EACu;
label_803CB104:;
    cpu->downcount -= 20u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x803CB104);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[18] + (u32)(s32)1392);   /* lfs f0,1392(r18) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_803CB108:;
    cpu->gpr[15] = cpu->gpr[31];   /* or r15, r31, r31 */
label_803CB10C:;
    ppc_fp_available_inline(cpu, 0x803CB10C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-10400);   /* lfs f27,-10400(r2) */
    cpu->ps1[27] = cpu->fpr[27];   /* lfs writes the paired-single half too */
label_803CB110:;
    cpu->gpr[30] = cpu->gpr[1] + 128u;   /* addi r30,r1,128 */
label_803CB114:;
    ppc_fp_available_inline(cpu, 0x803CB114);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-10440);   /* lfs f25,-10440(r2) */
    cpu->ps1[25] = cpu->fpr[25];   /* lfs writes the paired-single half too */
label_803CB118:;
    cpu->gpr[29] = cpu->gpr[1] + 140u;   /* addi r29,r1,140 */
label_803CB11C:;
    ppc_fp_available_inline(cpu, 0x803CB11C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 26u, 27u, 0u);   /* fmuls f26, f27, f0 */
label_803CB120:;
    ppc_fp_available_inline(cpu, 0x803CB120);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-10468);   /* lfs f29,-10468(r2) */
    cpu->ps1[29] = cpu->fpr[29];   /* lfs writes the paired-single half too */
label_803CB124:;
    ppc_fp_available_inline(cpu, 0x803CB124);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-10472);   /* lfs f30,-10472(r2) */
    cpu->ps1[30] = cpu->fpr[30];   /* lfs writes the paired-single half too */
label_803CB128:;
    cpu->gpr[28] = cpu->gpr[1] + 72u;   /* addi r28,r1,72 */
label_803CB12C:;
    ppc_fp_available_inline(cpu, 0x803CB12C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-10392);   /* lfs f31,-10392(r2) */
    cpu->ps1[31] = cpu->fpr[31];   /* lfs writes the paired-single half too */
label_803CB130:;
    cpu->gpr[27] = cpu->gpr[1] + 8u;   /* addi r27,r1,8 */
label_803CB134:;
    ppc_fp_available_inline(cpu, 0x803CB134);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[23] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-10404);   /* lfs f23,-10404(r2) */
    cpu->ps1[23] = cpu->fpr[23];   /* lfs writes the paired-single half too */
label_803CB138:;
    cpu->gpr[26] = cpu->gpr[1] + 44u;   /* addi r26,r1,44 */
label_803CB13C:;
    ppc_fp_available_inline(cpu, 0x803CB13C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[22] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-10452);   /* lfs f22,-10452(r2) */
    cpu->ps1[22] = cpu->fpr[22];   /* lfs writes the paired-single half too */
label_803CB140:;
    cpu->gpr[24] = 0u;   /* li r24,0 */
label_803CB144:;
    ppc_fp_available_inline(cpu, 0x803CB144);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-10396);   /* lfs f28,-10396(r2) */
    cpu->ps1[28] = cpu->fpr[28];   /* lfs writes the paired-single half too */
label_803CB148:;
    cpu->gpr[23] = 0u;   /* li r23,0 */
label_803CB14C:;
    cpu->gpr[20] = cpu->gpr[20] + 4294967295u;   /* addi r20,r20,-1 */
label_803CB150:;
    goto label_803CB3DC;   /* b 0x803CB3DC */
label_803CB154:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[16] + (u32)(s32)184);   /* lwz r0,184(r16) */
label_803CB158:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[16] + (u32)(s32)176);   /* lwz r4,176(r16) */
label_803CB15C:;
    cpu->gpr[22] = cpu->gpr[0] + cpu->gpr[15];   /* add r22, r0, r15 */
label_803CB160:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)8);   /* lwz r0,8(r22) */
label_803CB164:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)0);   /* lwz r5,0(r22) */
label_803CB168:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)4);   /* lwz r6,4(r22) */
label_803CB16C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_803CB170:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[5], 6) & 0xFFFFFFC0u;   /* rlwinm r3, r5, 6, 0, 25 */
label_803CB174:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[6], 6) & 0xFFFFFFC0u;   /* rlwinm r0, r6, 6, 0, 25 */
label_803CB178:;
    cpu->gpr[25] = cpu->gpr[4] + cpu->gpr[3];   /* add r25, r4, r3 */
label_803CB17C:;
    cpu->gpr[21] = cpu->gpr[4] + cpu->gpr[0];   /* add r21, r4, r0 */
label_803CB180:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803CB3D4;   /* 12, 2, 0x803CB3D4 */
label_803CB184:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[20]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r20, 0 */
label_803CB188:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_803CB19C;   /* 12, 0, 0x803CB19C */
label_803CB18C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(cpu->gpr[20]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r5, r20 */
label_803CB190:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803CB19C;   /* 12, 2, 0x803CB19C */
label_803CB194:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(cpu->gpr[20]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r6, r20 */
label_803CB198:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_803CB3D4;   /* 4, 2, 0x803CB3D4 */
label_803CB19C:;
    cpu->downcount -= 14u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x803CB19C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)20);   /* lfs f3,20(r22) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_803CB1A0:;
    cpu->gpr[3] = cpu->gpr[1] + 32u;   /* addi r3,r1,32 */
label_803CB1A4:;
    ppc_fp_available_inline(cpu, 0x803CB1A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[18] + (u32)(s32)1564);   /* lfs f0,1564(r18) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_803CB1A8:;
    ppc_fp_available_inline(cpu, 0x803CB1A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)16);   /* lfs f5,16(r22) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_803CB1AC:;
    ppc_fp_available_inline(cpu, 0x803CB1AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 6u, 3u, 0u);   /* fsubs f6, f3, f0 */
label_803CB1B0:;
    ppc_fp_available_inline(cpu, 0x803CB1B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[18] + (u32)(s32)1560);   /* lfs f4,1560(r18) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_803CB1B4:;
    ppc_fp_available_inline(cpu, 0x803CB1B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)12);   /* lfs f3,12(r22) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_803CB1B8:;
    ppc_fp_available_inline(cpu, 0x803CB1B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[18] + (u32)(s32)1556);   /* lfs f0,1556(r18) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_803CB1BC:;
    ppc_fp_available_inline(cpu, 0x803CB1BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 4u, 5u, 4u);   /* fsubs f4, f5, f4 */
label_803CB1C0:;
    ppc_fp_available_inline(cpu, 0x803CB1C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 3u, 0u);   /* fsubs f0, f3, f0 */
label_803CB1C4:;
    ppc_fp_available_inline(cpu, 0x803CB1C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[4]);   /* stfs f4,36(r1) */
label_803CB1C8:;
    ppc_fp_available_inline(cpu, 0x803CB1C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[0]);   /* stfs f0,32(r1) */
label_803CB1CC:;
    ppc_fp_available_inline(cpu, 0x803CB1CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[6]);   /* stfs f6,40(r1) */
label_803CB1D0:;
    cpu->lr = 0x803CB1D4u;   /* continuation of the call at 803CB1D0 */
    return 0x805F9920u;
label_803CB3D4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[23] = cpu->gpr[23] + 1u;   /* addi r23,r23,1 */
label_803CB3D8:;
    cpu->gpr[15] = cpu->gpr[15] + 24u;   /* addi r15,r15,24 */
label_803CB3DC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[16] + (u32)(s32)180);   /* lwz r0,180(r16) */
label_803CB3E0:;
    { u32 val_a = (u32)(cpu->gpr[23]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r23, r0 */
label_803CB3E4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x803CB154u;   /* loop yield: hand the head back */
        goto label_803CB154;
    }   /* 12, 0, 0x803CB154 */
label_803CB3E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r24, 0 */
label_803CB3EC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803CB408;   /* 12, 2, 0x803CB408 */
label_803CB3F0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[16];   /* or r3, r16, r16 */
label_803CB3F4:;
    cpu->gpr[4] = cpu->gpr[17];   /* or r4, r17, r17 */
label_803CB3F8:;
    cpu->gpr[5] = cpu->gpr[24];   /* or r5, r24, r24 */
label_803CB3FC:;
    cpu->lr = 0x803CB400u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x803CAED0u;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_803CAED0;   /* INLINED: the callee cannot return, so its code is in this region */
label_803CB408:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_803CB40C:;
    cpu->downcount -= 22u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 432u;   /* addi r11,r1,432 */
label_803CB410:;
    ppc_fp_available_inline(cpu, 0x803CB410);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)584, false, 0u, false, 0x803CB410u);   /* psq_l f31, 584(r1), 0, 0 */
label_803CB414:;
    ppc_fp_available_inline(cpu, 0x803CB414);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)576);   /* lfd f31,576(r1) */
label_803CB418:;
    ppc_fp_available_inline(cpu, 0x803CB418);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)568, false, 0u, false, 0x803CB418u);   /* psq_l f30, 568(r1), 0, 0 */
label_803CB41C:;
    ppc_fp_available_inline(cpu, 0x803CB41C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)560);   /* lfd f30,560(r1) */
label_803CB420:;
    ppc_fp_available_inline(cpu, 0x803CB420);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)552, false, 0u, false, 0x803CB420u);   /* psq_l f29, 552(r1), 0, 0 */
label_803CB424:;
    ppc_fp_available_inline(cpu, 0x803CB424);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)544);   /* lfd f29,544(r1) */
label_803CB428:;
    ppc_fp_available_inline(cpu, 0x803CB428);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)536, false, 0u, false, 0x803CB428u);   /* psq_l f28, 536(r1), 0, 0 */
label_803CB42C:;
    ppc_fp_available_inline(cpu, 0x803CB42C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)528);   /* lfd f28,528(r1) */
label_803CB430:;
    ppc_fp_available_inline(cpu, 0x803CB430);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)520, false, 0u, false, 0x803CB430u);   /* psq_l f27, 520(r1), 0, 0 */
label_803CB434:;
    ppc_fp_available_inline(cpu, 0x803CB434);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)512);   /* lfd f27,512(r1) */
label_803CB438:;
    ppc_fp_available_inline(cpu, 0x803CB438);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)504, false, 0u, false, 0x803CB438u);   /* psq_l f26, 504(r1), 0, 0 */
label_803CB43C:;
    ppc_fp_available_inline(cpu, 0x803CB43C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)496);   /* lfd f26,496(r1) */
label_803CB440:;
    ppc_fp_available_inline(cpu, 0x803CB440);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)488, false, 0u, false, 0x803CB440u);   /* psq_l f25, 488(r1), 0, 0 */
label_803CB444:;
    ppc_fp_available_inline(cpu, 0x803CB444);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)480);   /* lfd f25,480(r1) */
label_803CB448:;
    ppc_fp_available_inline(cpu, 0x803CB448);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)472, false, 0u, false, 0x803CB448u);   /* psq_l f24, 472(r1), 0, 0 */
label_803CB44C:;
    ppc_fp_available_inline(cpu, 0x803CB44C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[24] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)464);   /* lfd f24,464(r1) */
label_803CB450:;
    ppc_fp_available_inline(cpu, 0x803CB450);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)456, false, 0u, false, 0x803CB450u);   /* psq_l f23, 456(r1), 0, 0 */
label_803CB454:;
    ppc_fp_available_inline(cpu, 0x803CB454);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[23] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)448);   /* lfd f23,448(r1) */
label_803CB458:;
    ppc_fp_available_inline(cpu, 0x803CB458);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)440, false, 0u, false, 0x803CB458u);   /* psq_l f22, 440(r1), 0, 0 */
label_803CB45C:;
    ppc_fp_available_inline(cpu, 0x803CB45C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[22] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)432);   /* lfd f22,432(r1) */
label_803CB460:;
    cpu->lr = 0x803CB464u;   /* continuation of the call at 803CB460 */
    return 0x80695EC8u;
}

u32 tls_native_fn_803CB1D4(CPUState* cpu) {
    goto label_803CB1D4;   /* the region is a graph: enter at the row's pc */
label_803CAED0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-80; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -80(r1) */
label_803CAED4:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_803CAED8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[0]);   /* stw r0,84(r1) */
label_803CAEDC:;
    cpu->gpr[11] = cpu->gpr[1] + 80u;   /* addi r11,r1,80 */
label_803CAEE0:;
    cpu->lr = 0x803CAEE4u;   /* continuation of the call at 803CAEE0 */
    return 0x80695EACu;
label_803CB154:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[16] + (u32)(s32)184);   /* lwz r0,184(r16) */
label_803CB158:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[16] + (u32)(s32)176);   /* lwz r4,176(r16) */
label_803CB15C:;
    cpu->gpr[22] = cpu->gpr[0] + cpu->gpr[15];   /* add r22, r0, r15 */
label_803CB160:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)8);   /* lwz r0,8(r22) */
label_803CB164:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)0);   /* lwz r5,0(r22) */
label_803CB168:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)4);   /* lwz r6,4(r22) */
label_803CB16C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_803CB170:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[5], 6) & 0xFFFFFFC0u;   /* rlwinm r3, r5, 6, 0, 25 */
label_803CB174:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[6], 6) & 0xFFFFFFC0u;   /* rlwinm r0, r6, 6, 0, 25 */
label_803CB178:;
    cpu->gpr[25] = cpu->gpr[4] + cpu->gpr[3];   /* add r25, r4, r3 */
label_803CB17C:;
    cpu->gpr[21] = cpu->gpr[4] + cpu->gpr[0];   /* add r21, r4, r0 */
label_803CB180:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803CB3D4;   /* 12, 2, 0x803CB3D4 */
label_803CB184:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[20]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r20, 0 */
label_803CB188:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_803CB19C;   /* 12, 0, 0x803CB19C */
label_803CB18C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(cpu->gpr[20]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r5, r20 */
label_803CB190:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803CB19C;   /* 12, 2, 0x803CB19C */
label_803CB194:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(cpu->gpr[20]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r6, r20 */
label_803CB198:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_803CB3D4;   /* 4, 2, 0x803CB3D4 */
label_803CB19C:;
    cpu->downcount -= 14u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x803CB19C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)20);   /* lfs f3,20(r22) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_803CB1A0:;
    cpu->gpr[3] = cpu->gpr[1] + 32u;   /* addi r3,r1,32 */
label_803CB1A4:;
    ppc_fp_available_inline(cpu, 0x803CB1A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[18] + (u32)(s32)1564);   /* lfs f0,1564(r18) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_803CB1A8:;
    ppc_fp_available_inline(cpu, 0x803CB1A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)16);   /* lfs f5,16(r22) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_803CB1AC:;
    ppc_fp_available_inline(cpu, 0x803CB1AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 6u, 3u, 0u);   /* fsubs f6, f3, f0 */
label_803CB1B0:;
    ppc_fp_available_inline(cpu, 0x803CB1B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[18] + (u32)(s32)1560);   /* lfs f4,1560(r18) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_803CB1B4:;
    ppc_fp_available_inline(cpu, 0x803CB1B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)12);   /* lfs f3,12(r22) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_803CB1B8:;
    ppc_fp_available_inline(cpu, 0x803CB1B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[18] + (u32)(s32)1556);   /* lfs f0,1556(r18) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_803CB1BC:;
    ppc_fp_available_inline(cpu, 0x803CB1BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 4u, 5u, 4u);   /* fsubs f4, f5, f4 */
label_803CB1C0:;
    ppc_fp_available_inline(cpu, 0x803CB1C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 3u, 0u);   /* fsubs f0, f3, f0 */
label_803CB1C4:;
    ppc_fp_available_inline(cpu, 0x803CB1C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[4]);   /* stfs f4,36(r1) */
label_803CB1C8:;
    ppc_fp_available_inline(cpu, 0x803CB1C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[0]);   /* stfs f0,32(r1) */
label_803CB1CC:;
    ppc_fp_available_inline(cpu, 0x803CB1CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[6]);   /* stfs f6,40(r1) */
label_803CB1D0:;
    cpu->lr = 0x803CB1D4u;   /* continuation of the call at 803CB1D0 */
    return 0x805F9920u;
label_803CB1D4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x803CB1D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[28], true);   /* fcmpo cr0, f1, f28 */
label_803CB1D8:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_803CB3D4;   /* 12, 1, 0x803CB3D4 */
label_803CB1DC:;
    cpu->downcount -= 29u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x803CB1DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)12);   /* lfs f2,12(r25) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_803CB1E0:;
    cpu->gpr[3] = cpu->gpr[1] + 100u;   /* addi r3,r1,100 */
label_803CB1E4:;
    ppc_fp_available_inline(cpu, 0x803CB1E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[25] + (u32)(s32)4, false, 0u, false, 0x803CB1E4u);   /* psq_l f1, 4(r25), 0, 0 */
label_803CB1E8:;
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
label_803CB1EC:;
    ppc_fp_available_inline(cpu, 0x803CB1EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x803CB1ECu);   /* psq_st f1, 0(r30), 0, 0 */
label_803CB1F0:;
    ppc_fp_available_inline(cpu, 0x803CB1F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 0u, 2u);   /* frsp f0, f2 */
label_803CB1F4:;
    ppc_fp_available_inline(cpu, 0x803CB1F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)136, (f32)cpu->fpr[2]);   /* stfs f2,136(r1) */
label_803CB1F8:;
    ppc_fp_available_inline(cpu, 0x803CB1F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lfs f5,132(r1) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_803CB1FC:;
    ppc_fp_available_inline(cpu, 0x803CB1FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[21] + (u32)(s32)12);   /* lfs f2,12(r21) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_803CB200:;
    ppc_fp_available_inline(cpu, 0x803CB200);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[21] + (u32)(s32)4, false, 0u, false, 0x803CB200u);   /* psq_l f1, 4(r21), 0, 0 */
label_803CB204:;
    ppc_fp_available_inline(cpu, 0x803CB204);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)0, false, 0u, false, 0x803CB204u);   /* psq_st f1, 0(r29), 0, 0 */
label_803CB208:;
    ppc_fp_available_inline(cpu, 0x803CB208);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 7u, 2u, 0u);   /* fsubs f7, f2, f0 */
label_803CB20C:;
    ppc_fp_available_inline(cpu, 0x803CB20C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)148, (f32)cpu->fpr[2]);   /* stfs f2,148(r1) */
label_803CB210:;
    ppc_fp_available_inline(cpu, 0x803CB210);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lfs f4,144(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_803CB214:;
    ppc_fp_available_inline(cpu, 0x803CB214);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[18] + (u32)(s32)1448);   /* lfs f6,1448(r18) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
label_803CB218:;
    ppc_fp_available_inline(cpu, 0x803CB218);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[18] + (u32)(s32)1568);   /* lfs f0,1568(r18) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_803CB21C:;
    ppc_fp_available_inline(cpu, 0x803CB21C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lfs f3,140(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_803CB220:;
    ppc_fp_available_inline(cpu, 0x803CB220);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 6u, 6u, 0u);   /* fadds f6, f6, f0 */
label_803CB224:;
    ppc_fp_available_inline(cpu, 0x803CB224);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lfs f0,128(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_803CB228:;
    ppc_fp_available_inline(cpu, 0x803CB228);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)108, (f32)cpu->fpr[7]);   /* stfs f7,108(r1) */
label_803CB22C:;
    ppc_fp_available_inline(cpu, 0x803CB22C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 7u, 3u, 0u);   /* fsubs f7, f3, f0 */
label_803CB230:;
    ppc_fp_available_inline(cpu, 0x803CB230);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 3u, 5u, 6u);   /* fadds f3, f5, f6 */
label_803CB234:;
    ppc_fp_available_inline(cpu, 0x803CB234);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 4u, 6u);   /* fadds f0, f4, f6 */
label_803CB238:;
    ppc_fp_available_inline(cpu, 0x803CB238);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)100, (f32)cpu->fpr[7]);   /* stfs f7,100(r1) */
label_803CB23C:;
    ppc_fp_available_inline(cpu, 0x803CB23C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)132, (f32)cpu->fpr[3]);   /* stfs f3,132(r1) */
label_803CB240:;
    ppc_fp_available_inline(cpu, 0x803CB240);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 3u, 0u, 3u);   /* fsubs f3, f0, f3 */
label_803CB244:;
    ppc_fp_available_inline(cpu, 0x803CB244);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)144, (f32)cpu->fpr[0]);   /* stfs f0,144(r1) */
label_803CB248:;
    ppc_fp_available_inline(cpu, 0x803CB248);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)104, (f32)cpu->fpr[3]);   /* stfs f3,104(r1) */
label_803CB24C:;
    cpu->lr = 0x803CB250u;   /* continuation of the call at 803CB24C */
    return 0x805F98D0u;
label_803CB3D4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[23] = cpu->gpr[23] + 1u;   /* addi r23,r23,1 */
label_803CB3D8:;
    cpu->gpr[15] = cpu->gpr[15] + 24u;   /* addi r15,r15,24 */
label_803CB3DC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[16] + (u32)(s32)180);   /* lwz r0,180(r16) */
label_803CB3E0:;
    { u32 val_a = (u32)(cpu->gpr[23]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r23, r0 */
label_803CB3E4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x803CB154u;   /* loop yield: hand the head back */
        goto label_803CB154;
    }   /* 12, 0, 0x803CB154 */
label_803CB3E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r24, 0 */
label_803CB3EC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803CB408;   /* 12, 2, 0x803CB408 */
label_803CB3F0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[16];   /* or r3, r16, r16 */
label_803CB3F4:;
    cpu->gpr[4] = cpu->gpr[17];   /* or r4, r17, r17 */
label_803CB3F8:;
    cpu->gpr[5] = cpu->gpr[24];   /* or r5, r24, r24 */
label_803CB3FC:;
    cpu->lr = 0x803CB400u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x803CAED0u;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_803CAED0;   /* INLINED: the callee cannot return, so its code is in this region */
label_803CB408:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_803CB40C:;
    cpu->downcount -= 22u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 432u;   /* addi r11,r1,432 */
label_803CB410:;
    ppc_fp_available_inline(cpu, 0x803CB410);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)584, false, 0u, false, 0x803CB410u);   /* psq_l f31, 584(r1), 0, 0 */
label_803CB414:;
    ppc_fp_available_inline(cpu, 0x803CB414);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)576);   /* lfd f31,576(r1) */
label_803CB418:;
    ppc_fp_available_inline(cpu, 0x803CB418);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)568, false, 0u, false, 0x803CB418u);   /* psq_l f30, 568(r1), 0, 0 */
label_803CB41C:;
    ppc_fp_available_inline(cpu, 0x803CB41C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)560);   /* lfd f30,560(r1) */
label_803CB420:;
    ppc_fp_available_inline(cpu, 0x803CB420);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)552, false, 0u, false, 0x803CB420u);   /* psq_l f29, 552(r1), 0, 0 */
label_803CB424:;
    ppc_fp_available_inline(cpu, 0x803CB424);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)544);   /* lfd f29,544(r1) */
label_803CB428:;
    ppc_fp_available_inline(cpu, 0x803CB428);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)536, false, 0u, false, 0x803CB428u);   /* psq_l f28, 536(r1), 0, 0 */
label_803CB42C:;
    ppc_fp_available_inline(cpu, 0x803CB42C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)528);   /* lfd f28,528(r1) */
label_803CB430:;
    ppc_fp_available_inline(cpu, 0x803CB430);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)520, false, 0u, false, 0x803CB430u);   /* psq_l f27, 520(r1), 0, 0 */
label_803CB434:;
    ppc_fp_available_inline(cpu, 0x803CB434);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)512);   /* lfd f27,512(r1) */
label_803CB438:;
    ppc_fp_available_inline(cpu, 0x803CB438);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)504, false, 0u, false, 0x803CB438u);   /* psq_l f26, 504(r1), 0, 0 */
label_803CB43C:;
    ppc_fp_available_inline(cpu, 0x803CB43C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)496);   /* lfd f26,496(r1) */
label_803CB440:;
    ppc_fp_available_inline(cpu, 0x803CB440);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)488, false, 0u, false, 0x803CB440u);   /* psq_l f25, 488(r1), 0, 0 */
label_803CB444:;
    ppc_fp_available_inline(cpu, 0x803CB444);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)480);   /* lfd f25,480(r1) */
label_803CB448:;
    ppc_fp_available_inline(cpu, 0x803CB448);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)472, false, 0u, false, 0x803CB448u);   /* psq_l f24, 472(r1), 0, 0 */
label_803CB44C:;
    ppc_fp_available_inline(cpu, 0x803CB44C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[24] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)464);   /* lfd f24,464(r1) */
label_803CB450:;
    ppc_fp_available_inline(cpu, 0x803CB450);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)456, false, 0u, false, 0x803CB450u);   /* psq_l f23, 456(r1), 0, 0 */
label_803CB454:;
    ppc_fp_available_inline(cpu, 0x803CB454);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[23] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)448);   /* lfd f23,448(r1) */
label_803CB458:;
    ppc_fp_available_inline(cpu, 0x803CB458);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)440, false, 0u, false, 0x803CB458u);   /* psq_l f22, 440(r1), 0, 0 */
label_803CB45C:;
    ppc_fp_available_inline(cpu, 0x803CB45C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[22] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)432);   /* lfd f22,432(r1) */
label_803CB460:;
    cpu->lr = 0x803CB464u;   /* continuation of the call at 803CB460 */
    return 0x80695EC8u;
}

u32 tls_native_fn_803CB250(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x803CB250);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)20, (f32)cpu->fpr[29]);   /* stfs f29,20(r1) */
    cpu->gpr[3] = cpu->gpr[1] + 100u;   /* addi r3,r1,100 */
    cpu->gpr[4] = cpu->gpr[1] + 20u;   /* addi r4,r1,20 */
    cpu->gpr[5] = cpu->gpr[1] + 88u;   /* addi r5,r1,88 */
    ppc_fp_available_inline(cpu, 0x803CB260);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)24, (f32)cpu->fpr[30]);   /* stfs f30,24(r1) */
    ppc_fp_available_inline(cpu, 0x803CB264);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[29]);   /* stfs f29,28(r1) */
    cpu->lr = 0x803CB26Cu;
    return 0x805F99B0u;
}

u32 tls_native_fn_803CB26C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 88u;   /* addi r3,r1,88 */
    cpu->gpr[4] = cpu->gpr[1] + 112u;   /* addi r4,r1,112 */
    cpu->lr = 0x803CB278u;
    return 0x805F9990u;
}

u32 tls_native_fn_803CB278(CPUState* cpu) {
    goto label_803CB278;   /* the region is a graph: enter at the row's pc */
label_803CAED0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-80; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -80(r1) */
label_803CAED4:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_803CAED8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[0]);   /* stw r0,84(r1) */
label_803CAEDC:;
    cpu->gpr[11] = cpu->gpr[1] + 80u;   /* addi r11,r1,80 */
label_803CAEE0:;
    cpu->lr = 0x803CAEE4u;   /* continuation of the call at 803CAEE0 */
    return 0x80695EACu;
label_803CB154:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[16] + (u32)(s32)184);   /* lwz r0,184(r16) */
label_803CB158:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[16] + (u32)(s32)176);   /* lwz r4,176(r16) */
label_803CB15C:;
    cpu->gpr[22] = cpu->gpr[0] + cpu->gpr[15];   /* add r22, r0, r15 */
label_803CB160:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)8);   /* lwz r0,8(r22) */
label_803CB164:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)0);   /* lwz r5,0(r22) */
label_803CB168:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)4);   /* lwz r6,4(r22) */
label_803CB16C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_803CB170:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[5], 6) & 0xFFFFFFC0u;   /* rlwinm r3, r5, 6, 0, 25 */
label_803CB174:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[6], 6) & 0xFFFFFFC0u;   /* rlwinm r0, r6, 6, 0, 25 */
label_803CB178:;
    cpu->gpr[25] = cpu->gpr[4] + cpu->gpr[3];   /* add r25, r4, r3 */
label_803CB17C:;
    cpu->gpr[21] = cpu->gpr[4] + cpu->gpr[0];   /* add r21, r4, r0 */
label_803CB180:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803CB3D4;   /* 12, 2, 0x803CB3D4 */
label_803CB184:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[20]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r20, 0 */
label_803CB188:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_803CB19C;   /* 12, 0, 0x803CB19C */
label_803CB18C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(cpu->gpr[20]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r5, r20 */
label_803CB190:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803CB19C;   /* 12, 2, 0x803CB19C */
label_803CB194:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(cpu->gpr[20]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r6, r20 */
label_803CB198:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_803CB3D4;   /* 4, 2, 0x803CB3D4 */
label_803CB19C:;
    cpu->downcount -= 14u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x803CB19C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)20);   /* lfs f3,20(r22) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_803CB1A0:;
    cpu->gpr[3] = cpu->gpr[1] + 32u;   /* addi r3,r1,32 */
label_803CB1A4:;
    ppc_fp_available_inline(cpu, 0x803CB1A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[18] + (u32)(s32)1564);   /* lfs f0,1564(r18) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_803CB1A8:;
    ppc_fp_available_inline(cpu, 0x803CB1A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)16);   /* lfs f5,16(r22) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_803CB1AC:;
    ppc_fp_available_inline(cpu, 0x803CB1AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 6u, 3u, 0u);   /* fsubs f6, f3, f0 */
label_803CB1B0:;
    ppc_fp_available_inline(cpu, 0x803CB1B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[18] + (u32)(s32)1560);   /* lfs f4,1560(r18) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_803CB1B4:;
    ppc_fp_available_inline(cpu, 0x803CB1B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)12);   /* lfs f3,12(r22) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_803CB1B8:;
    ppc_fp_available_inline(cpu, 0x803CB1B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[18] + (u32)(s32)1556);   /* lfs f0,1556(r18) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_803CB1BC:;
    ppc_fp_available_inline(cpu, 0x803CB1BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 4u, 5u, 4u);   /* fsubs f4, f5, f4 */
label_803CB1C0:;
    ppc_fp_available_inline(cpu, 0x803CB1C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 3u, 0u);   /* fsubs f0, f3, f0 */
label_803CB1C4:;
    ppc_fp_available_inline(cpu, 0x803CB1C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[4]);   /* stfs f4,36(r1) */
label_803CB1C8:;
    ppc_fp_available_inline(cpu, 0x803CB1C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[0]);   /* stfs f0,32(r1) */
label_803CB1CC:;
    ppc_fp_available_inline(cpu, 0x803CB1CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[6]);   /* stfs f6,40(r1) */
label_803CB1D0:;
    cpu->lr = 0x803CB1D4u;   /* continuation of the call at 803CB1D0 */
    return 0x805F9920u;
label_803CB278:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x803CB278);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = cpu->fpr[1];   /* fmr f3, f1 */
label_803CB27C:;
    { s32 val_a = (s32)(cpu->gpr[19]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r19, 0 */
label_803CB280:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803CB28C;   /* 12, 2, 0x803CB28C */
label_803CB284:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x803CB284);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[22], true);   /* fcmpo cr0, f1, f22 */
label_803CB288:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_803CB3D4;   /* 12, 0, 0x803CB3D4 */
label_803CB28C:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x803CB28C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[18] + (u32)(s32)1556, false, 0u, false, 0x803CB28Cu);   /* psq_l f1, 1556(r18), 0, 0 */
label_803CB290:;
    ppc_fp_available_inline(cpu, 0x803CB290);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[18] + (u32)(s32)1564);   /* lfs f2,1564(r18) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_803CB294:;
    ppc_fp_available_inline(cpu, 0x803CB294);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)80, (f32)cpu->fpr[2]);   /* stfs f2,80(r1) */
label_803CB298:;
    ppc_fp_available_inline(cpu, 0x803CB298);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x803CB298u);   /* psq_st f1, 0(r28), 0, 0 */
label_803CB29C:;
    ppc_fp_available_inline(cpu, 0x803CB29C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[18] + (u32)(s32)1568);   /* lfs f0,1568(r18) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_803CB2A0:;
    ppc_fp_available_inline(cpu, 0x803CB2A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)84, (f32)cpu->fpr[0]);   /* stfs f0,84(r1) */
label_803CB2A4:;
    ppc_fp_available_inline(cpu, 0x803CB2A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_803CB2A8:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_803CB2B0;   /* 4, 1, 0x803CB2B0 */
label_803CB2AC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_803CB2B4;   /* b 0x803CB2B4 */
label_803CB2B0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x803CB2B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = cpu->fpr[31];   /* fmr f0, f31 */
label_803CB2B4:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x803CB2B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 0u, 0u);   /* frsp f0, f0 */
label_803CB2B8:;
    cpu->gpr[3] = cpu->gpr[1] + 72u;   /* addi r3,r1,72 */
label_803CB2BC:;
    cpu->gpr[4] = cpu->gpr[1] + 128u;   /* addi r4,r1,128 */
label_803CB2C0:;
    cpu->gpr[5] = cpu->gpr[1] + 56u;   /* addi r5,r1,56 */
label_803CB2C4:;
    ppc_fp_available_inline(cpu, 0x803CB2C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[3], cpu->fpr[26], cpu->fpr[0], true, false, false, &r)) cpu->fpr[0] = cpu->ps1[0] = r; }   /* fmadds f0, f3, f26, f0 */
label_803CB2C8:;
    ppc_fp_available_inline(cpu, 0x803CB2C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)84, (f32)cpu->fpr[0]);   /* stfs f0,84(r1) */
label_803CB2CC:;
    cpu->lr = 0x803CB2D0u;   /* continuation of the call at 803CB2CC */
    return 0x80050A1Cu;
label_803CB3D4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[23] = cpu->gpr[23] + 1u;   /* addi r23,r23,1 */
label_803CB3D8:;
    cpu->gpr[15] = cpu->gpr[15] + 24u;   /* addi r15,r15,24 */
label_803CB3DC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[16] + (u32)(s32)180);   /* lwz r0,180(r16) */
label_803CB3E0:;
    { u32 val_a = (u32)(cpu->gpr[23]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r23, r0 */
label_803CB3E4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x803CB154u;   /* loop yield: hand the head back */
        goto label_803CB154;
    }   /* 12, 0, 0x803CB154 */
label_803CB3E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r24, 0 */
label_803CB3EC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803CB408;   /* 12, 2, 0x803CB408 */
label_803CB3F0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[16];   /* or r3, r16, r16 */
label_803CB3F4:;
    cpu->gpr[4] = cpu->gpr[17];   /* or r4, r17, r17 */
label_803CB3F8:;
    cpu->gpr[5] = cpu->gpr[24];   /* or r5, r24, r24 */
label_803CB3FC:;
    cpu->lr = 0x803CB400u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x803CAED0u;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_803CAED0;   /* INLINED: the callee cannot return, so its code is in this region */
label_803CB408:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_803CB40C:;
    cpu->downcount -= 22u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 432u;   /* addi r11,r1,432 */
label_803CB410:;
    ppc_fp_available_inline(cpu, 0x803CB410);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)584, false, 0u, false, 0x803CB410u);   /* psq_l f31, 584(r1), 0, 0 */
label_803CB414:;
    ppc_fp_available_inline(cpu, 0x803CB414);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)576);   /* lfd f31,576(r1) */
label_803CB418:;
    ppc_fp_available_inline(cpu, 0x803CB418);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)568, false, 0u, false, 0x803CB418u);   /* psq_l f30, 568(r1), 0, 0 */
label_803CB41C:;
    ppc_fp_available_inline(cpu, 0x803CB41C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)560);   /* lfd f30,560(r1) */
label_803CB420:;
    ppc_fp_available_inline(cpu, 0x803CB420);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)552, false, 0u, false, 0x803CB420u);   /* psq_l f29, 552(r1), 0, 0 */
label_803CB424:;
    ppc_fp_available_inline(cpu, 0x803CB424);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)544);   /* lfd f29,544(r1) */
label_803CB428:;
    ppc_fp_available_inline(cpu, 0x803CB428);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)536, false, 0u, false, 0x803CB428u);   /* psq_l f28, 536(r1), 0, 0 */
label_803CB42C:;
    ppc_fp_available_inline(cpu, 0x803CB42C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)528);   /* lfd f28,528(r1) */
label_803CB430:;
    ppc_fp_available_inline(cpu, 0x803CB430);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)520, false, 0u, false, 0x803CB430u);   /* psq_l f27, 520(r1), 0, 0 */
label_803CB434:;
    ppc_fp_available_inline(cpu, 0x803CB434);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)512);   /* lfd f27,512(r1) */
label_803CB438:;
    ppc_fp_available_inline(cpu, 0x803CB438);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)504, false, 0u, false, 0x803CB438u);   /* psq_l f26, 504(r1), 0, 0 */
label_803CB43C:;
    ppc_fp_available_inline(cpu, 0x803CB43C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)496);   /* lfd f26,496(r1) */
label_803CB440:;
    ppc_fp_available_inline(cpu, 0x803CB440);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)488, false, 0u, false, 0x803CB440u);   /* psq_l f25, 488(r1), 0, 0 */
label_803CB444:;
    ppc_fp_available_inline(cpu, 0x803CB444);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)480);   /* lfd f25,480(r1) */
label_803CB448:;
    ppc_fp_available_inline(cpu, 0x803CB448);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)472, false, 0u, false, 0x803CB448u);   /* psq_l f24, 472(r1), 0, 0 */
label_803CB44C:;
    ppc_fp_available_inline(cpu, 0x803CB44C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[24] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)464);   /* lfd f24,464(r1) */
label_803CB450:;
    ppc_fp_available_inline(cpu, 0x803CB450);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)456, false, 0u, false, 0x803CB450u);   /* psq_l f23, 456(r1), 0, 0 */
label_803CB454:;
    ppc_fp_available_inline(cpu, 0x803CB454);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[23] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)448);   /* lfd f23,448(r1) */
label_803CB458:;
    ppc_fp_available_inline(cpu, 0x803CB458);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)440, false, 0u, false, 0x803CB458u);   /* psq_l f22, 440(r1), 0, 0 */
label_803CB45C:;
    ppc_fp_available_inline(cpu, 0x803CB45C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[22] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)432);   /* lfd f22,432(r1) */
label_803CB460:;
    cpu->lr = 0x803CB464u;   /* continuation of the call at 803CB460 */
    return 0x80695EC8u;
}

u32 tls_native_fn_803CB2D0(CPUState* cpu) {
    goto label_803CB2D0;   /* the region is a graph: enter at the row's pc */
label_803CAED0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-80; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -80(r1) */
label_803CAED4:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_803CAED8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[0]);   /* stw r0,84(r1) */
label_803CAEDC:;
    cpu->gpr[11] = cpu->gpr[1] + 80u;   /* addi r11,r1,80 */
label_803CAEE0:;
    cpu->lr = 0x803CAEE4u;   /* continuation of the call at 803CAEE0 */
    return 0x80695EACu;
label_803CB154:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[16] + (u32)(s32)184);   /* lwz r0,184(r16) */
label_803CB158:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[16] + (u32)(s32)176);   /* lwz r4,176(r16) */
label_803CB15C:;
    cpu->gpr[22] = cpu->gpr[0] + cpu->gpr[15];   /* add r22, r0, r15 */
label_803CB160:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)8);   /* lwz r0,8(r22) */
label_803CB164:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)0);   /* lwz r5,0(r22) */
label_803CB168:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)4);   /* lwz r6,4(r22) */
label_803CB16C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_803CB170:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[5], 6) & 0xFFFFFFC0u;   /* rlwinm r3, r5, 6, 0, 25 */
label_803CB174:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[6], 6) & 0xFFFFFFC0u;   /* rlwinm r0, r6, 6, 0, 25 */
label_803CB178:;
    cpu->gpr[25] = cpu->gpr[4] + cpu->gpr[3];   /* add r25, r4, r3 */
label_803CB17C:;
    cpu->gpr[21] = cpu->gpr[4] + cpu->gpr[0];   /* add r21, r4, r0 */
label_803CB180:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803CB3D4;   /* 12, 2, 0x803CB3D4 */
label_803CB184:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[20]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r20, 0 */
label_803CB188:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_803CB19C;   /* 12, 0, 0x803CB19C */
label_803CB18C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(cpu->gpr[20]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r5, r20 */
label_803CB190:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803CB19C;   /* 12, 2, 0x803CB19C */
label_803CB194:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(cpu->gpr[20]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r6, r20 */
label_803CB198:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_803CB3D4;   /* 4, 2, 0x803CB3D4 */
label_803CB19C:;
    cpu->downcount -= 14u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x803CB19C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)20);   /* lfs f3,20(r22) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_803CB1A0:;
    cpu->gpr[3] = cpu->gpr[1] + 32u;   /* addi r3,r1,32 */
label_803CB1A4:;
    ppc_fp_available_inline(cpu, 0x803CB1A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[18] + (u32)(s32)1564);   /* lfs f0,1564(r18) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_803CB1A8:;
    ppc_fp_available_inline(cpu, 0x803CB1A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)16);   /* lfs f5,16(r22) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_803CB1AC:;
    ppc_fp_available_inline(cpu, 0x803CB1AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 6u, 3u, 0u);   /* fsubs f6, f3, f0 */
label_803CB1B0:;
    ppc_fp_available_inline(cpu, 0x803CB1B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[18] + (u32)(s32)1560);   /* lfs f4,1560(r18) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_803CB1B4:;
    ppc_fp_available_inline(cpu, 0x803CB1B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)12);   /* lfs f3,12(r22) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_803CB1B8:;
    ppc_fp_available_inline(cpu, 0x803CB1B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[18] + (u32)(s32)1556);   /* lfs f0,1556(r18) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_803CB1BC:;
    ppc_fp_available_inline(cpu, 0x803CB1BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 4u, 5u, 4u);   /* fsubs f4, f5, f4 */
label_803CB1C0:;
    ppc_fp_available_inline(cpu, 0x803CB1C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 3u, 0u);   /* fsubs f0, f3, f0 */
label_803CB1C4:;
    ppc_fp_available_inline(cpu, 0x803CB1C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[4]);   /* stfs f4,36(r1) */
label_803CB1C8:;
    ppc_fp_available_inline(cpu, 0x803CB1C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[0]);   /* stfs f0,32(r1) */
label_803CB1CC:;
    ppc_fp_available_inline(cpu, 0x803CB1CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[6]);   /* stfs f6,40(r1) */
label_803CB1D0:;
    cpu->lr = 0x803CB1D4u;   /* continuation of the call at 803CB1D0 */
    return 0x805F9920u;
label_803CB2D0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x803CB2D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lfs f0,84(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_803CB2D4:;
    ppc_fp_available_inline(cpu, 0x803CB2D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[24] = cpu->fpr[1];   /* fmr f24, f1 */
label_803CB2D8:;
    ppc_fp_available_inline(cpu, 0x803CB2D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 0u);   /* fmuls f0, f0, f0 */
label_803CB2DC:;
    ppc_fp_available_inline(cpu, 0x803CB2DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_803CB2E0:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_803CB3D4;   /* 4, 0, 0x803CB3D4 */
label_803CB2E4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x803CB2E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[25], true);   /* fcmpo cr0, f1, f25 */
label_803CB2E8:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_803CB3D4;   /* 4, 0, 0x803CB3D4 */
label_803CB2EC:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x803CB2EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lfs f5,64(r1) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_803CB2F0:;
    cpu->gpr[3] = cpu->gpr[1] + 44u;   /* addi r3,r1,44 */
label_803CB2F4:;
    ppc_fp_available_inline(cpu, 0x803CB2F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[18] + (u32)(s32)1564);   /* lfs f4,1564(r18) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_803CB2F8:;
    ppc_fp_available_inline(cpu, 0x803CB2F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[18] + (u32)(s32)1556);   /* lfs f0,1556(r18) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_803CB2FC:;
    ppc_fp_available_inline(cpu, 0x803CB2FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)56);   /* lfs f3,56(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_803CB300:;
    ppc_fp_available_inline(cpu, 0x803CB300);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 4u, 5u, 4u);   /* fsubs f4, f5, f4 */
label_803CB304:;
    ppc_fp_available_inline(cpu, 0x803CB304);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[29]);   /* stfs f29,48(r1) */
label_803CB308:;
    ppc_fp_available_inline(cpu, 0x803CB308);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 3u, 0u);   /* fsubs f0, f3, f0 */
label_803CB30C:;
    ppc_fp_available_inline(cpu, 0x803CB30C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[4]);   /* stfs f4,52(r1) */
label_803CB310:;
    ppc_fp_available_inline(cpu, 0x803CB310);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[0]);   /* stfs f0,44(r1) */
label_803CB314:;
    cpu->lr = 0x803CB318u;   /* continuation of the call at 803CB314 */
    return 0x805F9920u;
label_803CB3D4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[23] = cpu->gpr[23] + 1u;   /* addi r23,r23,1 */
label_803CB3D8:;
    cpu->gpr[15] = cpu->gpr[15] + 24u;   /* addi r15,r15,24 */
label_803CB3DC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[16] + (u32)(s32)180);   /* lwz r0,180(r16) */
label_803CB3E0:;
    { u32 val_a = (u32)(cpu->gpr[23]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r23, r0 */
label_803CB3E4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x803CB154u;   /* loop yield: hand the head back */
        goto label_803CB154;
    }   /* 12, 0, 0x803CB154 */
label_803CB3E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r24, 0 */
label_803CB3EC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803CB408;   /* 12, 2, 0x803CB408 */
label_803CB3F0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[16];   /* or r3, r16, r16 */
label_803CB3F4:;
    cpu->gpr[4] = cpu->gpr[17];   /* or r4, r17, r17 */
label_803CB3F8:;
    cpu->gpr[5] = cpu->gpr[24];   /* or r5, r24, r24 */
label_803CB3FC:;
    cpu->lr = 0x803CB400u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x803CAED0u;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_803CAED0;   /* INLINED: the callee cannot return, so its code is in this region */
label_803CB408:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_803CB40C:;
    cpu->downcount -= 22u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 432u;   /* addi r11,r1,432 */
label_803CB410:;
    ppc_fp_available_inline(cpu, 0x803CB410);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)584, false, 0u, false, 0x803CB410u);   /* psq_l f31, 584(r1), 0, 0 */
label_803CB414:;
    ppc_fp_available_inline(cpu, 0x803CB414);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)576);   /* lfd f31,576(r1) */
label_803CB418:;
    ppc_fp_available_inline(cpu, 0x803CB418);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)568, false, 0u, false, 0x803CB418u);   /* psq_l f30, 568(r1), 0, 0 */
label_803CB41C:;
    ppc_fp_available_inline(cpu, 0x803CB41C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)560);   /* lfd f30,560(r1) */
label_803CB420:;
    ppc_fp_available_inline(cpu, 0x803CB420);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)552, false, 0u, false, 0x803CB420u);   /* psq_l f29, 552(r1), 0, 0 */
label_803CB424:;
    ppc_fp_available_inline(cpu, 0x803CB424);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)544);   /* lfd f29,544(r1) */
label_803CB428:;
    ppc_fp_available_inline(cpu, 0x803CB428);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)536, false, 0u, false, 0x803CB428u);   /* psq_l f28, 536(r1), 0, 0 */
label_803CB42C:;
    ppc_fp_available_inline(cpu, 0x803CB42C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)528);   /* lfd f28,528(r1) */
label_803CB430:;
    ppc_fp_available_inline(cpu, 0x803CB430);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)520, false, 0u, false, 0x803CB430u);   /* psq_l f27, 520(r1), 0, 0 */
label_803CB434:;
    ppc_fp_available_inline(cpu, 0x803CB434);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)512);   /* lfd f27,512(r1) */
label_803CB438:;
    ppc_fp_available_inline(cpu, 0x803CB438);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)504, false, 0u, false, 0x803CB438u);   /* psq_l f26, 504(r1), 0, 0 */
label_803CB43C:;
    ppc_fp_available_inline(cpu, 0x803CB43C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)496);   /* lfd f26,496(r1) */
label_803CB440:;
    ppc_fp_available_inline(cpu, 0x803CB440);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)488, false, 0u, false, 0x803CB440u);   /* psq_l f25, 488(r1), 0, 0 */
label_803CB444:;
    ppc_fp_available_inline(cpu, 0x803CB444);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)480);   /* lfd f25,480(r1) */
label_803CB448:;
    ppc_fp_available_inline(cpu, 0x803CB448);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)472, false, 0u, false, 0x803CB448u);   /* psq_l f24, 472(r1), 0, 0 */
label_803CB44C:;
    ppc_fp_available_inline(cpu, 0x803CB44C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[24] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)464);   /* lfd f24,464(r1) */
label_803CB450:;
    ppc_fp_available_inline(cpu, 0x803CB450);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)456, false, 0u, false, 0x803CB450u);   /* psq_l f23, 456(r1), 0, 0 */
label_803CB454:;
    ppc_fp_available_inline(cpu, 0x803CB454);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[23] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)448);   /* lfd f23,448(r1) */
label_803CB458:;
    ppc_fp_available_inline(cpu, 0x803CB458);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)440, false, 0u, false, 0x803CB458u);   /* psq_l f22, 440(r1), 0, 0 */
label_803CB45C:;
    ppc_fp_available_inline(cpu, 0x803CB45C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[22] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)432);   /* lfd f22,432(r1) */
label_803CB460:;
    cpu->lr = 0x803CB464u;   /* continuation of the call at 803CB460 */
    return 0x80695EC8u;
}

u32 tls_native_fn_803CB318(CPUState* cpu) {
    goto label_803CB318;   /* the region is a graph: enter at the row's pc */
label_803CAED0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-80; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -80(r1) */
label_803CAED4:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_803CAED8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[0]);   /* stw r0,84(r1) */
label_803CAEDC:;
    cpu->gpr[11] = cpu->gpr[1] + 80u;   /* addi r11,r1,80 */
label_803CAEE0:;
    cpu->lr = 0x803CAEE4u;   /* continuation of the call at 803CAEE0 */
    return 0x80695EACu;
label_803CB154:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[16] + (u32)(s32)184);   /* lwz r0,184(r16) */
label_803CB158:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[16] + (u32)(s32)176);   /* lwz r4,176(r16) */
label_803CB15C:;
    cpu->gpr[22] = cpu->gpr[0] + cpu->gpr[15];   /* add r22, r0, r15 */
label_803CB160:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)8);   /* lwz r0,8(r22) */
label_803CB164:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)0);   /* lwz r5,0(r22) */
label_803CB168:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)4);   /* lwz r6,4(r22) */
label_803CB16C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_803CB170:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[5], 6) & 0xFFFFFFC0u;   /* rlwinm r3, r5, 6, 0, 25 */
label_803CB174:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[6], 6) & 0xFFFFFFC0u;   /* rlwinm r0, r6, 6, 0, 25 */
label_803CB178:;
    cpu->gpr[25] = cpu->gpr[4] + cpu->gpr[3];   /* add r25, r4, r3 */
label_803CB17C:;
    cpu->gpr[21] = cpu->gpr[4] + cpu->gpr[0];   /* add r21, r4, r0 */
label_803CB180:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803CB3D4;   /* 12, 2, 0x803CB3D4 */
label_803CB184:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[20]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r20, 0 */
label_803CB188:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_803CB19C;   /* 12, 0, 0x803CB19C */
label_803CB18C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(cpu->gpr[20]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r5, r20 */
label_803CB190:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803CB19C;   /* 12, 2, 0x803CB19C */
label_803CB194:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(cpu->gpr[20]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r6, r20 */
label_803CB198:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_803CB3D4;   /* 4, 2, 0x803CB3D4 */
label_803CB19C:;
    cpu->downcount -= 14u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x803CB19C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)20);   /* lfs f3,20(r22) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_803CB1A0:;
    cpu->gpr[3] = cpu->gpr[1] + 32u;   /* addi r3,r1,32 */
label_803CB1A4:;
    ppc_fp_available_inline(cpu, 0x803CB1A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[18] + (u32)(s32)1564);   /* lfs f0,1564(r18) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_803CB1A8:;
    ppc_fp_available_inline(cpu, 0x803CB1A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)16);   /* lfs f5,16(r22) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_803CB1AC:;
    ppc_fp_available_inline(cpu, 0x803CB1AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 6u, 3u, 0u);   /* fsubs f6, f3, f0 */
label_803CB1B0:;
    ppc_fp_available_inline(cpu, 0x803CB1B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[18] + (u32)(s32)1560);   /* lfs f4,1560(r18) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_803CB1B4:;
    ppc_fp_available_inline(cpu, 0x803CB1B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)12);   /* lfs f3,12(r22) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_803CB1B8:;
    ppc_fp_available_inline(cpu, 0x803CB1B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[18] + (u32)(s32)1556);   /* lfs f0,1556(r18) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_803CB1BC:;
    ppc_fp_available_inline(cpu, 0x803CB1BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 4u, 5u, 4u);   /* fsubs f4, f5, f4 */
label_803CB1C0:;
    ppc_fp_available_inline(cpu, 0x803CB1C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 3u, 0u);   /* fsubs f0, f3, f0 */
label_803CB1C4:;
    ppc_fp_available_inline(cpu, 0x803CB1C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[4]);   /* stfs f4,36(r1) */
label_803CB1C8:;
    ppc_fp_available_inline(cpu, 0x803CB1C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[0]);   /* stfs f0,32(r1) */
label_803CB1CC:;
    ppc_fp_available_inline(cpu, 0x803CB1CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[6]);   /* stfs f6,40(r1) */
label_803CB1D0:;
    cpu->lr = 0x803CB1D4u;   /* continuation of the call at 803CB1D0 */
    return 0x805F9920u;
label_803CB318:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x803CB318);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[27], true);   /* fcmpo cr0, f1, f27 */
label_803CB31C:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_803CB350;   /* 12, 0, 0x803CB350 */
label_803CB320:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x803CB320);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)0, false, 0u, false, 0x803CB320u);   /* psq_l f1, 0(r26), 0, 0 */
label_803CB324:;
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
label_803CB328:;
    ppc_fp_available_inline(cpu, 0x803CB328);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lfs f2,52(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_803CB32C:;
    cpu->gpr[4] = cpu->gpr[27];   /* or r4, r27, r27 */
label_803CB330:;
    ppc_fp_available_inline(cpu, 0x803CB330);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[27] + (u32)(s32)0, false, 0u, false, 0x803CB330u);   /* psq_st f1, 0(r27), 0, 0 */
label_803CB334:;
    ppc_fp_available_inline(cpu, 0x803CB334);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[2]);   /* stfs f2,16(r1) */
label_803CB338:;
    cpu->lr = 0x803CB33Cu;   /* continuation of the call at 803CB338 */
    return 0x805F98D0u;
label_803CB350:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[20]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r20, 0 */
label_803CB354:;
    cpu->gpr[25] = 0u;   /* li r25,0 */
label_803CB358:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_803CB3C4;   /* 4, 0, 0x803CB3C4 */
label_803CB35C:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)252, cpu->gpr[31]);   /* stw r31,252(r1) */
label_803CB360:;
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
label_803CB364:;
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26664);   /* lwz r21,-26664(r13) */
label_803CB368:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)256, cpu->gpr[31]);   /* stw r31,256(r1) */
label_803CB36C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)260, cpu->gpr[31]);   /* stw r31,260(r1) */
label_803CB370:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)264, cpu->gpr[31]);   /* stw r31,264(r1) */
label_803CB374:;
    cpu->lr = 0x803CB378u;   /* continuation of the call at 803CB374 */
    return 0x80179D44u;
label_803CB3C4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[25]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r25, 0 */
label_803CB3C8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_803CB3D4;   /* 4, 2, 0x803CB3D4 */
label_803CB3CC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x803CB3CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = cpu->fpr[24];   /* fmr f25, f24 */
label_803CB3D0:;
    cpu->gpr[24] = cpu->gpr[22];   /* or r24, r22, r22 */
label_803CB3D4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[23] = cpu->gpr[23] + 1u;   /* addi r23,r23,1 */
label_803CB3D8:;
    cpu->gpr[15] = cpu->gpr[15] + 24u;   /* addi r15,r15,24 */
label_803CB3DC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[16] + (u32)(s32)180);   /* lwz r0,180(r16) */
label_803CB3E0:;
    { u32 val_a = (u32)(cpu->gpr[23]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r23, r0 */
label_803CB3E4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x803CB154u;   /* loop yield: hand the head back */
        goto label_803CB154;
    }   /* 12, 0, 0x803CB154 */
label_803CB3E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r24, 0 */
label_803CB3EC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803CB408;   /* 12, 2, 0x803CB408 */
label_803CB3F0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[16];   /* or r3, r16, r16 */
label_803CB3F4:;
    cpu->gpr[4] = cpu->gpr[17];   /* or r4, r17, r17 */
label_803CB3F8:;
    cpu->gpr[5] = cpu->gpr[24];   /* or r5, r24, r24 */
label_803CB3FC:;
    cpu->lr = 0x803CB400u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x803CAED0u;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_803CAED0;   /* INLINED: the callee cannot return, so its code is in this region */
label_803CB408:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_803CB40C:;
    cpu->downcount -= 22u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 432u;   /* addi r11,r1,432 */
label_803CB410:;
    ppc_fp_available_inline(cpu, 0x803CB410);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)584, false, 0u, false, 0x803CB410u);   /* psq_l f31, 584(r1), 0, 0 */
label_803CB414:;
    ppc_fp_available_inline(cpu, 0x803CB414);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)576);   /* lfd f31,576(r1) */
label_803CB418:;
    ppc_fp_available_inline(cpu, 0x803CB418);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)568, false, 0u, false, 0x803CB418u);   /* psq_l f30, 568(r1), 0, 0 */
label_803CB41C:;
    ppc_fp_available_inline(cpu, 0x803CB41C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)560);   /* lfd f30,560(r1) */
label_803CB420:;
    ppc_fp_available_inline(cpu, 0x803CB420);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)552, false, 0u, false, 0x803CB420u);   /* psq_l f29, 552(r1), 0, 0 */
label_803CB424:;
    ppc_fp_available_inline(cpu, 0x803CB424);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)544);   /* lfd f29,544(r1) */
label_803CB428:;
    ppc_fp_available_inline(cpu, 0x803CB428);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)536, false, 0u, false, 0x803CB428u);   /* psq_l f28, 536(r1), 0, 0 */
label_803CB42C:;
    ppc_fp_available_inline(cpu, 0x803CB42C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)528);   /* lfd f28,528(r1) */
label_803CB430:;
    ppc_fp_available_inline(cpu, 0x803CB430);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)520, false, 0u, false, 0x803CB430u);   /* psq_l f27, 520(r1), 0, 0 */
label_803CB434:;
    ppc_fp_available_inline(cpu, 0x803CB434);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)512);   /* lfd f27,512(r1) */
label_803CB438:;
    ppc_fp_available_inline(cpu, 0x803CB438);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)504, false, 0u, false, 0x803CB438u);   /* psq_l f26, 504(r1), 0, 0 */
label_803CB43C:;
    ppc_fp_available_inline(cpu, 0x803CB43C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)496);   /* lfd f26,496(r1) */
label_803CB440:;
    ppc_fp_available_inline(cpu, 0x803CB440);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)488, false, 0u, false, 0x803CB440u);   /* psq_l f25, 488(r1), 0, 0 */
label_803CB444:;
    ppc_fp_available_inline(cpu, 0x803CB444);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)480);   /* lfd f25,480(r1) */
label_803CB448:;
    ppc_fp_available_inline(cpu, 0x803CB448);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)472, false, 0u, false, 0x803CB448u);   /* psq_l f24, 472(r1), 0, 0 */
label_803CB44C:;
    ppc_fp_available_inline(cpu, 0x803CB44C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[24] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)464);   /* lfd f24,464(r1) */
label_803CB450:;
    ppc_fp_available_inline(cpu, 0x803CB450);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)456, false, 0u, false, 0x803CB450u);   /* psq_l f23, 456(r1), 0, 0 */
label_803CB454:;
    ppc_fp_available_inline(cpu, 0x803CB454);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[23] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)448);   /* lfd f23,448(r1) */
label_803CB458:;
    ppc_fp_available_inline(cpu, 0x803CB458);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)440, false, 0u, false, 0x803CB458u);   /* psq_l f22, 440(r1), 0, 0 */
label_803CB45C:;
    ppc_fp_available_inline(cpu, 0x803CB45C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[22] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)432);   /* lfd f22,432(r1) */
label_803CB460:;
    cpu->lr = 0x803CB464u;   /* continuation of the call at 803CB460 */
    return 0x80695EC8u;
}

u32 tls_native_fn_803CB33C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
    cpu->gpr[4] = cpu->gpr[1] + 112u;   /* addi r4,r1,112 */
    cpu->lr = 0x803CB348u;
    return 0x805F9990u;
}

u32 tls_native_fn_803CB348(CPUState* cpu) {
    goto label_803CB348;   /* the region is a graph: enter at the row's pc */
label_803CAED0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-80; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -80(r1) */
label_803CAED4:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_803CAED8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[0]);   /* stw r0,84(r1) */
label_803CAEDC:;
    cpu->gpr[11] = cpu->gpr[1] + 80u;   /* addi r11,r1,80 */
label_803CAEE0:;
    cpu->lr = 0x803CAEE4u;   /* continuation of the call at 803CAEE0 */
    return 0x80695EACu;
label_803CB154:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[16] + (u32)(s32)184);   /* lwz r0,184(r16) */
label_803CB158:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[16] + (u32)(s32)176);   /* lwz r4,176(r16) */
label_803CB15C:;
    cpu->gpr[22] = cpu->gpr[0] + cpu->gpr[15];   /* add r22, r0, r15 */
label_803CB160:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)8);   /* lwz r0,8(r22) */
label_803CB164:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)0);   /* lwz r5,0(r22) */
label_803CB168:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)4);   /* lwz r6,4(r22) */
label_803CB16C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_803CB170:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[5], 6) & 0xFFFFFFC0u;   /* rlwinm r3, r5, 6, 0, 25 */
label_803CB174:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[6], 6) & 0xFFFFFFC0u;   /* rlwinm r0, r6, 6, 0, 25 */
label_803CB178:;
    cpu->gpr[25] = cpu->gpr[4] + cpu->gpr[3];   /* add r25, r4, r3 */
label_803CB17C:;
    cpu->gpr[21] = cpu->gpr[4] + cpu->gpr[0];   /* add r21, r4, r0 */
label_803CB180:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803CB3D4;   /* 12, 2, 0x803CB3D4 */
label_803CB184:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[20]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r20, 0 */
label_803CB188:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_803CB19C;   /* 12, 0, 0x803CB19C */
label_803CB18C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(cpu->gpr[20]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r5, r20 */
label_803CB190:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803CB19C;   /* 12, 2, 0x803CB19C */
label_803CB194:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(cpu->gpr[20]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r6, r20 */
label_803CB198:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_803CB3D4;   /* 4, 2, 0x803CB3D4 */
label_803CB19C:;
    cpu->downcount -= 14u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x803CB19C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)20);   /* lfs f3,20(r22) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_803CB1A0:;
    cpu->gpr[3] = cpu->gpr[1] + 32u;   /* addi r3,r1,32 */
label_803CB1A4:;
    ppc_fp_available_inline(cpu, 0x803CB1A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[18] + (u32)(s32)1564);   /* lfs f0,1564(r18) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_803CB1A8:;
    ppc_fp_available_inline(cpu, 0x803CB1A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)16);   /* lfs f5,16(r22) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_803CB1AC:;
    ppc_fp_available_inline(cpu, 0x803CB1AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 6u, 3u, 0u);   /* fsubs f6, f3, f0 */
label_803CB1B0:;
    ppc_fp_available_inline(cpu, 0x803CB1B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[18] + (u32)(s32)1560);   /* lfs f4,1560(r18) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_803CB1B4:;
    ppc_fp_available_inline(cpu, 0x803CB1B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)12);   /* lfs f3,12(r22) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_803CB1B8:;
    ppc_fp_available_inline(cpu, 0x803CB1B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[18] + (u32)(s32)1556);   /* lfs f0,1556(r18) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_803CB1BC:;
    ppc_fp_available_inline(cpu, 0x803CB1BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 4u, 5u, 4u);   /* fsubs f4, f5, f4 */
label_803CB1C0:;
    ppc_fp_available_inline(cpu, 0x803CB1C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 3u, 0u);   /* fsubs f0, f3, f0 */
label_803CB1C4:;
    ppc_fp_available_inline(cpu, 0x803CB1C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[4]);   /* stfs f4,36(r1) */
label_803CB1C8:;
    ppc_fp_available_inline(cpu, 0x803CB1C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[0]);   /* stfs f0,32(r1) */
label_803CB1CC:;
    ppc_fp_available_inline(cpu, 0x803CB1CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[6]);   /* stfs f6,40(r1) */
label_803CB1D0:;
    cpu->lr = 0x803CB1D4u;   /* continuation of the call at 803CB1D0 */
    return 0x805F9920u;
label_803CB348:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x803CB348);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[22], true);   /* fcmpo cr0, f1, f22 */
label_803CB34C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_803CB3D4;   /* 4, 1, 0x803CB3D4 */
label_803CB350:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[20]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r20, 0 */
label_803CB354:;
    cpu->gpr[25] = 0u;   /* li r25,0 */
label_803CB358:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_803CB3C4;   /* 4, 0, 0x803CB3C4 */
label_803CB35C:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)252, cpu->gpr[31]);   /* stw r31,252(r1) */
label_803CB360:;
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
label_803CB364:;
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26664);   /* lwz r21,-26664(r13) */
label_803CB368:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)256, cpu->gpr[31]);   /* stw r31,256(r1) */
label_803CB36C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)260, cpu->gpr[31]);   /* stw r31,260(r1) */
label_803CB370:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)264, cpu->gpr[31]);   /* stw r31,264(r1) */
label_803CB374:;
    cpu->lr = 0x803CB378u;   /* continuation of the call at 803CB374 */
    return 0x80179D44u;
label_803CB3C4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[25]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r25, 0 */
label_803CB3C8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_803CB3D4;   /* 4, 2, 0x803CB3D4 */
label_803CB3CC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x803CB3CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = cpu->fpr[24];   /* fmr f25, f24 */
label_803CB3D0:;
    cpu->gpr[24] = cpu->gpr[22];   /* or r24, r22, r22 */
label_803CB3D4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[23] = cpu->gpr[23] + 1u;   /* addi r23,r23,1 */
label_803CB3D8:;
    cpu->gpr[15] = cpu->gpr[15] + 24u;   /* addi r15,r15,24 */
label_803CB3DC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[16] + (u32)(s32)180);   /* lwz r0,180(r16) */
label_803CB3E0:;
    { u32 val_a = (u32)(cpu->gpr[23]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r23, r0 */
label_803CB3E4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x803CB154u;   /* loop yield: hand the head back */
        goto label_803CB154;
    }   /* 12, 0, 0x803CB154 */
label_803CB3E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r24, 0 */
label_803CB3EC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803CB408;   /* 12, 2, 0x803CB408 */
label_803CB3F0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[16];   /* or r3, r16, r16 */
label_803CB3F4:;
    cpu->gpr[4] = cpu->gpr[17];   /* or r4, r17, r17 */
label_803CB3F8:;
    cpu->gpr[5] = cpu->gpr[24];   /* or r5, r24, r24 */
label_803CB3FC:;
    cpu->lr = 0x803CB400u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x803CAED0u;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_803CAED0;   /* INLINED: the callee cannot return, so its code is in this region */
label_803CB408:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_803CB40C:;
    cpu->downcount -= 22u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 432u;   /* addi r11,r1,432 */
label_803CB410:;
    ppc_fp_available_inline(cpu, 0x803CB410);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)584, false, 0u, false, 0x803CB410u);   /* psq_l f31, 584(r1), 0, 0 */
label_803CB414:;
    ppc_fp_available_inline(cpu, 0x803CB414);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)576);   /* lfd f31,576(r1) */
label_803CB418:;
    ppc_fp_available_inline(cpu, 0x803CB418);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)568, false, 0u, false, 0x803CB418u);   /* psq_l f30, 568(r1), 0, 0 */
label_803CB41C:;
    ppc_fp_available_inline(cpu, 0x803CB41C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)560);   /* lfd f30,560(r1) */
label_803CB420:;
    ppc_fp_available_inline(cpu, 0x803CB420);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)552, false, 0u, false, 0x803CB420u);   /* psq_l f29, 552(r1), 0, 0 */
label_803CB424:;
    ppc_fp_available_inline(cpu, 0x803CB424);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)544);   /* lfd f29,544(r1) */
label_803CB428:;
    ppc_fp_available_inline(cpu, 0x803CB428);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)536, false, 0u, false, 0x803CB428u);   /* psq_l f28, 536(r1), 0, 0 */
label_803CB42C:;
    ppc_fp_available_inline(cpu, 0x803CB42C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)528);   /* lfd f28,528(r1) */
label_803CB430:;
    ppc_fp_available_inline(cpu, 0x803CB430);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)520, false, 0u, false, 0x803CB430u);   /* psq_l f27, 520(r1), 0, 0 */
label_803CB434:;
    ppc_fp_available_inline(cpu, 0x803CB434);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)512);   /* lfd f27,512(r1) */
label_803CB438:;
    ppc_fp_available_inline(cpu, 0x803CB438);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)504, false, 0u, false, 0x803CB438u);   /* psq_l f26, 504(r1), 0, 0 */
label_803CB43C:;
    ppc_fp_available_inline(cpu, 0x803CB43C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)496);   /* lfd f26,496(r1) */
label_803CB440:;
    ppc_fp_available_inline(cpu, 0x803CB440);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)488, false, 0u, false, 0x803CB440u);   /* psq_l f25, 488(r1), 0, 0 */
label_803CB444:;
    ppc_fp_available_inline(cpu, 0x803CB444);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)480);   /* lfd f25,480(r1) */
label_803CB448:;
    ppc_fp_available_inline(cpu, 0x803CB448);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)472, false, 0u, false, 0x803CB448u);   /* psq_l f24, 472(r1), 0, 0 */
label_803CB44C:;
    ppc_fp_available_inline(cpu, 0x803CB44C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[24] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)464);   /* lfd f24,464(r1) */
label_803CB450:;
    ppc_fp_available_inline(cpu, 0x803CB450);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)456, false, 0u, false, 0x803CB450u);   /* psq_l f23, 456(r1), 0, 0 */
label_803CB454:;
    ppc_fp_available_inline(cpu, 0x803CB454);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[23] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)448);   /* lfd f23,448(r1) */
label_803CB458:;
    ppc_fp_available_inline(cpu, 0x803CB458);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)440, false, 0u, false, 0x803CB458u);   /* psq_l f22, 440(r1), 0, 0 */
label_803CB45C:;
    ppc_fp_available_inline(cpu, 0x803CB45C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[22] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)432);   /* lfd f22,432(r1) */
label_803CB460:;
    cpu->lr = 0x803CB464u;   /* continuation of the call at 803CB460 */
    return 0x80695EC8u;
}

u32 tls_native_fn_803CB378(CPUState* cpu) {
    cpu->gpr[7] = cpu->gpr[3] | 0x80000000u;   /* oris r7, r3, 0x8000 */
    cpu->gpr[3] = cpu->gpr[21];   /* or r3, r21, r21 */
    cpu->gpr[4] = cpu->gpr[1] + 200u;   /* addi r4,r1,200 */
    cpu->gpr[5] = cpu->gpr[1] + 72u;   /* addi r5,r1,72 */
    cpu->gpr[6] = cpu->gpr[1] + 56u;   /* addi r6,r1,56 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[9] = 0u;   /* li r9,0 */
    cpu->lr = 0x803CB398u;
    return 0x8004ED34u;
}

u32 tls_native_fn_803CB398(CPUState* cpu) {
    goto label_803CB398;   /* the region is a graph: enter at the row's pc */
label_803CAED0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-80; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -80(r1) */
label_803CAED4:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_803CAED8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[0]);   /* stw r0,84(r1) */
label_803CAEDC:;
    cpu->gpr[11] = cpu->gpr[1] + 80u;   /* addi r11,r1,80 */
label_803CAEE0:;
    cpu->lr = 0x803CAEE4u;   /* continuation of the call at 803CAEE0 */
    return 0x80695EACu;
label_803CB154:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[16] + (u32)(s32)184);   /* lwz r0,184(r16) */
label_803CB158:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[16] + (u32)(s32)176);   /* lwz r4,176(r16) */
label_803CB15C:;
    cpu->gpr[22] = cpu->gpr[0] + cpu->gpr[15];   /* add r22, r0, r15 */
label_803CB160:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)8);   /* lwz r0,8(r22) */
label_803CB164:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)0);   /* lwz r5,0(r22) */
label_803CB168:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)4);   /* lwz r6,4(r22) */
label_803CB16C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_803CB170:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[5], 6) & 0xFFFFFFC0u;   /* rlwinm r3, r5, 6, 0, 25 */
label_803CB174:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[6], 6) & 0xFFFFFFC0u;   /* rlwinm r0, r6, 6, 0, 25 */
label_803CB178:;
    cpu->gpr[25] = cpu->gpr[4] + cpu->gpr[3];   /* add r25, r4, r3 */
label_803CB17C:;
    cpu->gpr[21] = cpu->gpr[4] + cpu->gpr[0];   /* add r21, r4, r0 */
label_803CB180:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803CB3D4;   /* 12, 2, 0x803CB3D4 */
label_803CB184:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[20]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r20, 0 */
label_803CB188:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_803CB19C;   /* 12, 0, 0x803CB19C */
label_803CB18C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(cpu->gpr[20]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r5, r20 */
label_803CB190:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803CB19C;   /* 12, 2, 0x803CB19C */
label_803CB194:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(cpu->gpr[20]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r6, r20 */
label_803CB198:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_803CB3D4;   /* 4, 2, 0x803CB3D4 */
label_803CB19C:;
    cpu->downcount -= 14u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x803CB19C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)20);   /* lfs f3,20(r22) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_803CB1A0:;
    cpu->gpr[3] = cpu->gpr[1] + 32u;   /* addi r3,r1,32 */
label_803CB1A4:;
    ppc_fp_available_inline(cpu, 0x803CB1A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[18] + (u32)(s32)1564);   /* lfs f0,1564(r18) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_803CB1A8:;
    ppc_fp_available_inline(cpu, 0x803CB1A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)16);   /* lfs f5,16(r22) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_803CB1AC:;
    ppc_fp_available_inline(cpu, 0x803CB1AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 6u, 3u, 0u);   /* fsubs f6, f3, f0 */
label_803CB1B0:;
    ppc_fp_available_inline(cpu, 0x803CB1B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[18] + (u32)(s32)1560);   /* lfs f4,1560(r18) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_803CB1B4:;
    ppc_fp_available_inline(cpu, 0x803CB1B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)12);   /* lfs f3,12(r22) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_803CB1B8:;
    ppc_fp_available_inline(cpu, 0x803CB1B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[18] + (u32)(s32)1556);   /* lfs f0,1556(r18) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_803CB1BC:;
    ppc_fp_available_inline(cpu, 0x803CB1BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 4u, 5u, 4u);   /* fsubs f4, f5, f4 */
label_803CB1C0:;
    ppc_fp_available_inline(cpu, 0x803CB1C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 3u, 0u);   /* fsubs f0, f3, f0 */
label_803CB1C4:;
    ppc_fp_available_inline(cpu, 0x803CB1C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[4]);   /* stfs f4,36(r1) */
label_803CB1C8:;
    ppc_fp_available_inline(cpu, 0x803CB1C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[0]);   /* stfs f0,32(r1) */
label_803CB1CC:;
    ppc_fp_available_inline(cpu, 0x803CB1CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[6]);   /* stfs f6,40(r1) */
label_803CB1D0:;
    cpu->lr = 0x803CB1D4u;   /* continuation of the call at 803CB1D0 */
    return 0x805F9920u;
label_803CB398:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_803CB39C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803CB3A4;   /* 12, 2, 0x803CB3A4 */
label_803CB3A0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[25] = 1u;   /* li r25,1 */
label_803CB3A4:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x803CB3A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)60);   /* lfs f3,60(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_803CB3A8:;
    ppc_fp_available_inline(cpu, 0x803CB3A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[18] + (u32)(s32)1324);   /* lfs f0,1324(r18) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_803CB3AC:;
    ppc_fp_available_inline(cpu, 0x803CB3AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 3u, 0u);   /* fsubs f0, f3, f0 */
label_803CB3B0:;
    ppc_fp_available_inline(cpu, 0x803CB3B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[0]) & 0x7FFFFFFFFFFFFFFFull);   /* fabs f0, f0 */
label_803CB3B4:;
    ppc_fp_available_inline(cpu, 0x803CB3B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 0u, 0u);   /* frsp f0, f0 */
label_803CB3B8:;
    ppc_fp_available_inline(cpu, 0x803CB3B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[23], true);   /* fcmpo cr0, f0, f23 */
label_803CB3BC:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_803CB3C4;   /* 4, 1, 0x803CB3C4 */
label_803CB3C0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[25] = 1u;   /* li r25,1 */
label_803CB3C4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[25]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r25, 0 */
label_803CB3C8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_803CB3D4;   /* 4, 2, 0x803CB3D4 */
label_803CB3CC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x803CB3CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = cpu->fpr[24];   /* fmr f25, f24 */
label_803CB3D0:;
    cpu->gpr[24] = cpu->gpr[22];   /* or r24, r22, r22 */
label_803CB3D4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[23] = cpu->gpr[23] + 1u;   /* addi r23,r23,1 */
label_803CB3D8:;
    cpu->gpr[15] = cpu->gpr[15] + 24u;   /* addi r15,r15,24 */
label_803CB3DC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[16] + (u32)(s32)180);   /* lwz r0,180(r16) */
label_803CB3E0:;
    { u32 val_a = (u32)(cpu->gpr[23]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r23, r0 */
label_803CB3E4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x803CB154u;   /* loop yield: hand the head back */
        goto label_803CB154;
    }   /* 12, 0, 0x803CB154 */
label_803CB3E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r24, 0 */
label_803CB3EC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803CB408;   /* 12, 2, 0x803CB408 */
label_803CB3F0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[16];   /* or r3, r16, r16 */
label_803CB3F4:;
    cpu->gpr[4] = cpu->gpr[17];   /* or r4, r17, r17 */
label_803CB3F8:;
    cpu->gpr[5] = cpu->gpr[24];   /* or r5, r24, r24 */
label_803CB3FC:;
    cpu->lr = 0x803CB400u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x803CAED0u;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_803CAED0;   /* INLINED: the callee cannot return, so its code is in this region */
label_803CB408:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_803CB40C:;
    cpu->downcount -= 22u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 432u;   /* addi r11,r1,432 */
label_803CB410:;
    ppc_fp_available_inline(cpu, 0x803CB410);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)584, false, 0u, false, 0x803CB410u);   /* psq_l f31, 584(r1), 0, 0 */
label_803CB414:;
    ppc_fp_available_inline(cpu, 0x803CB414);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)576);   /* lfd f31,576(r1) */
label_803CB418:;
    ppc_fp_available_inline(cpu, 0x803CB418);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)568, false, 0u, false, 0x803CB418u);   /* psq_l f30, 568(r1), 0, 0 */
label_803CB41C:;
    ppc_fp_available_inline(cpu, 0x803CB41C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)560);   /* lfd f30,560(r1) */
label_803CB420:;
    ppc_fp_available_inline(cpu, 0x803CB420);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)552, false, 0u, false, 0x803CB420u);   /* psq_l f29, 552(r1), 0, 0 */
label_803CB424:;
    ppc_fp_available_inline(cpu, 0x803CB424);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)544);   /* lfd f29,544(r1) */
label_803CB428:;
    ppc_fp_available_inline(cpu, 0x803CB428);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)536, false, 0u, false, 0x803CB428u);   /* psq_l f28, 536(r1), 0, 0 */
label_803CB42C:;
    ppc_fp_available_inline(cpu, 0x803CB42C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)528);   /* lfd f28,528(r1) */
label_803CB430:;
    ppc_fp_available_inline(cpu, 0x803CB430);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)520, false, 0u, false, 0x803CB430u);   /* psq_l f27, 520(r1), 0, 0 */
label_803CB434:;
    ppc_fp_available_inline(cpu, 0x803CB434);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)512);   /* lfd f27,512(r1) */
label_803CB438:;
    ppc_fp_available_inline(cpu, 0x803CB438);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)504, false, 0u, false, 0x803CB438u);   /* psq_l f26, 504(r1), 0, 0 */
label_803CB43C:;
    ppc_fp_available_inline(cpu, 0x803CB43C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)496);   /* lfd f26,496(r1) */
label_803CB440:;
    ppc_fp_available_inline(cpu, 0x803CB440);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)488, false, 0u, false, 0x803CB440u);   /* psq_l f25, 488(r1), 0, 0 */
label_803CB444:;
    ppc_fp_available_inline(cpu, 0x803CB444);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)480);   /* lfd f25,480(r1) */
label_803CB448:;
    ppc_fp_available_inline(cpu, 0x803CB448);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)472, false, 0u, false, 0x803CB448u);   /* psq_l f24, 472(r1), 0, 0 */
label_803CB44C:;
    ppc_fp_available_inline(cpu, 0x803CB44C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[24] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)464);   /* lfd f24,464(r1) */
label_803CB450:;
    ppc_fp_available_inline(cpu, 0x803CB450);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)456, false, 0u, false, 0x803CB450u);   /* psq_l f23, 456(r1), 0, 0 */
label_803CB454:;
    ppc_fp_available_inline(cpu, 0x803CB454);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[23] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)448);   /* lfd f23,448(r1) */
label_803CB458:;
    ppc_fp_available_inline(cpu, 0x803CB458);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)440, false, 0u, false, 0x803CB458u);   /* psq_l f22, 440(r1), 0, 0 */
label_803CB45C:;
    ppc_fp_available_inline(cpu, 0x803CB45C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[22] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)432);   /* lfd f22,432(r1) */
label_803CB460:;
    cpu->lr = 0x803CB464u;   /* continuation of the call at 803CB460 */
    return 0x80695EC8u;
}

u32 tls_native_fn_803CB464(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)596);   /* lwz r0,596(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 592u;   /* addi r1,r1,592 */
    return cpu->lr;   /* blr */
}
