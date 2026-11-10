/* Port of fn_8008F5F8 (0x8008F5F8, game_marker.c) - 3 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 1 pieces are REFUSED rather than approximated. A piece that contains a branch is emitted as a
 * REGION (5c.46 AP-DH): the whole instruction set every path reaches, rendered as C control flow,
 * with each exit the body's own hand-over - so one row covers a piece that can end at any one of
 * several calls, or at a call on one path and its own return on another.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x8008F5F8  tls_native_fn_8008F5F8  pc  none  0x80695E9C	0x8008F61C   # piece 0
// PORT-ROW: 0x8008F61C  tls_native_fn_8008F61C  pc  none  0x805F9420	0x8008F754   # piece 1
// PORT-ROW: 0x8008FA14  tls_native_fn_8008FA14  pc  none  ret:308   # piece 3 (returns the caller's lr from r1+308 - 4 columns?)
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

u32 tls_native_fn_8008F5F8(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-304; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -304(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)308, cpu->gpr[0]);   /* stw r0,308(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 272u;   /* addi r11,r1,272 */
    ppc_fp_available_inline(cpu, 0x8008F608);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)288, cpu->fpr[31]);   /* stfd f31,288(r1) */
    ppc_fp_available_inline(cpu, 0x8008F60C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)296, false, 0u, false, 0x8008F60Cu);   /* psq_st f31, 296(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008F610);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)272, cpu->fpr[30]);   /* stfd f30,272(r1) */
    ppc_fp_available_inline(cpu, 0x8008F614);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)280, false, 0u, false, 0x8008F614u);   /* psq_st f30, 280(r1), 0, 0 */
    cpu->lr = 0x8008F61Cu;
    return 0x80695E9Cu;
}

u32 tls_native_fn_8008F61C(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x8008F61C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)16);   /* lfs f11,16(r4) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
    cpu->gpr[24] = cpu->gpr[3];   /* or r24, r3, r3 */
    ppc_fp_available_inline(cpu, 0x8008F624);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)12);   /* lfs f12,12(r4) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
    cpu->gpr[6] = cpu->gpr[1] + 92u;   /* addi r6,r1,92 */
    ppc_fp_available_inline(cpu, 0x8008F62C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[13] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lfs f13,0(r4) */
    cpu->ps1[13] = cpu->fpr[13];   /* lfs writes the paired-single half too */
    cpu->gpr[23] = cpu->gpr[1] + 128u;   /* addi r23,r1,128 */
    ppc_fp_available_inline(cpu, 0x8008F634);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lfs f31,4(r4) */
    cpu->ps1[31] = cpu->fpr[31];   /* lfs writes the paired-single half too */
    cpu->gpr[7] = cpu->gpr[1] + 80u;   /* addi r7,r1,80 */
    ppc_fp_available_inline(cpu, 0x8008F63C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)92, (f32)cpu->fpr[12]);   /* stfs f12,92(r1) */
    cpu->gpr[31] = cpu->gpr[1] + 140u;   /* addi r31,r1,140 */
    ppc_fp_available_inline(cpu, 0x8008F644);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)20);   /* lfs f10,20(r4) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
    cpu->gpr[8] = cpu->gpr[1] + 68u;   /* addi r8,r1,68 */
    ppc_fp_available_inline(cpu, 0x8008F64C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)96, (f32)cpu->fpr[11]);   /* stfs f11,96(r1) */
    cpu->gpr[30] = cpu->gpr[1] + 152u;   /* addi r30,r1,152 */
    ppc_fp_available_inline(cpu, 0x8008F654);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lfs f30,8(r4) */
    cpu->ps1[30] = cpu->fpr[30];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8008F658);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = cpu->fpr[10];   /* fmr f2, f10 */
    ppc_fp_available_inline(cpu, 0x8008F65C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x8008F65Cu);   /* psq_l f1, 0(r6), 0, 0 */
    cpu->gpr[9] = cpu->gpr[1] + 56u;   /* addi r9,r1,56 */
    ppc_fp_available_inline(cpu, 0x8008F664);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)80, (f32)cpu->fpr[13]);   /* stfs f13,80(r1) */
    cpu->gpr[29] = cpu->gpr[1] + 164u;   /* addi r29,r1,164 */
    cpu->gpr[10] = cpu->gpr[1] + 44u;   /* addi r10,r1,44 */
    ppc_fp_available_inline(cpu, 0x8008F670);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)84, (f32)cpu->fpr[11]);   /* stfs f11,84(r1) */
    cpu->gpr[28] = cpu->gpr[1] + 176u;   /* addi r28,r1,176 */
    cpu->gpr[3] = cpu->gpr[5];   /* or r3, r5, r5 */
    cpu->gpr[11] = cpu->gpr[1] + 32u;   /* addi r11,r1,32 */
    ppc_fp_available_inline(cpu, 0x8008F680);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[23] + (u32)(s32)0, false, 0u, false, 0x8008F680u);   /* psq_st f1, 0(r23), 0, 0 */
    cpu->gpr[27] = cpu->gpr[1] + 188u;   /* addi r27,r1,188 */
    ppc_fp_available_inline(cpu, 0x8008F688);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[7] + (u32)(s32)0, false, 0u, false, 0x8008F688u);   /* psq_l f1, 0(r7), 0, 0 */
    cpu->gpr[7] = cpu->gpr[1] + 20u;   /* addi r7,r1,20 */
    ppc_fp_available_inline(cpu, 0x8008F690);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)68, (f32)cpu->fpr[12]);   /* stfs f12,68(r1) */
    cpu->gpr[26] = cpu->gpr[1] + 200u;   /* addi r26,r1,200 */
    cpu->gpr[12] = cpu->gpr[1] + 8u;   /* addi r12,r1,8 */
    cpu->gpr[25] = cpu->gpr[1] + 212u;   /* addi r25,r1,212 */
    ppc_fp_available_inline(cpu, 0x8008F6A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)72, (f32)cpu->fpr[31]);   /* stfs f31,72(r1) */
    cpu->gpr[4] = cpu->gpr[23];   /* or r4, r23, r23 */
    cpu->gpr[5] = cpu->gpr[23];   /* or r5, r23, r23 */
    cpu->gpr[6] = 8u;   /* li r6,8 */
    ppc_fp_available_inline(cpu, 0x8008F6B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)0, false, 0u, false, 0x8008F6B0u);   /* psq_st f1, 0(r31), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008F6B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[8] + (u32)(s32)0, false, 0u, false, 0x8008F6B4u);   /* psq_l f1, 0(r8), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008F6B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)56, (f32)cpu->fpr[13]);   /* stfs f13,56(r1) */
    ppc_fp_available_inline(cpu, 0x8008F6BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)60, (f32)cpu->fpr[31]);   /* stfs f31,60(r1) */
    ppc_fp_available_inline(cpu, 0x8008F6C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x8008F6C0u);   /* psq_st f1, 0(r30), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008F6C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[9] + (u32)(s32)0, false, 0u, false, 0x8008F6C4u);   /* psq_l f1, 0(r9), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008F6C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[12]);   /* stfs f12,44(r1) */
    ppc_fp_available_inline(cpu, 0x8008F6CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[11]);   /* stfs f11,48(r1) */
    ppc_fp_available_inline(cpu, 0x8008F6D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)0, false, 0u, false, 0x8008F6D0u);   /* psq_st f1, 0(r29), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008F6D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[10] + (u32)(s32)0, false, 0u, false, 0x8008F6D4u);   /* psq_l f1, 0(r10), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008F6D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[13]);   /* stfs f13,32(r1) */
    ppc_fp_available_inline(cpu, 0x8008F6DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[11]);   /* stfs f11,36(r1) */
    ppc_fp_available_inline(cpu, 0x8008F6E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x8008F6E0u);   /* psq_st f1, 0(r28), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008F6E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[11] + (u32)(s32)0, false, 0u, false, 0x8008F6E4u);   /* psq_l f1, 0(r11), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008F6E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)20, (f32)cpu->fpr[12]);   /* stfs f12,20(r1) */
    ppc_fp_available_inline(cpu, 0x8008F6EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)24, (f32)cpu->fpr[31]);   /* stfs f31,24(r1) */
    ppc_fp_available_inline(cpu, 0x8008F6F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[27] + (u32)(s32)0, false, 0u, false, 0x8008F6F0u);   /* psq_st f1, 0(r27), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008F6F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[7] + (u32)(s32)0, false, 0u, false, 0x8008F6F4u);   /* psq_l f1, 0(r7), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008F6F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)8, (f32)cpu->fpr[13]);   /* stfs f13,8(r1) */
    ppc_fp_available_inline(cpu, 0x8008F6FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)12, (f32)cpu->fpr[31]);   /* stfs f31,12(r1) */
    ppc_fp_available_inline(cpu, 0x8008F700);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)0, false, 0u, false, 0x8008F700u);   /* psq_st f1, 0(r26), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008F704);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[12] + (u32)(s32)0, false, 0u, false, 0x8008F704u);   /* psq_l f1, 0(r12), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008F708);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)136, (f32)cpu->fpr[2]);   /* stfs f2,136(r1) */
    ppc_fp_available_inline(cpu, 0x8008F70C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)148, (f32)cpu->fpr[2]);   /* stfs f2,148(r1) */
    ppc_fp_available_inline(cpu, 0x8008F710);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)160, (f32)cpu->fpr[2]);   /* stfs f2,160(r1) */
    ppc_fp_available_inline(cpu, 0x8008F714);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)172, (f32)cpu->fpr[2]);   /* stfs f2,172(r1) */
    ppc_fp_available_inline(cpu, 0x8008F718);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = cpu->fpr[30];   /* fmr f2, f30 */
    ppc_fp_available_inline(cpu, 0x8008F71C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)100, (f32)cpu->fpr[10]);   /* stfs f10,100(r1) */
    ppc_fp_available_inline(cpu, 0x8008F720);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)88, (f32)cpu->fpr[10]);   /* stfs f10,88(r1) */
    ppc_fp_available_inline(cpu, 0x8008F724);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)76, (f32)cpu->fpr[10]);   /* stfs f10,76(r1) */
    ppc_fp_available_inline(cpu, 0x8008F728);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)64, (f32)cpu->fpr[10]);   /* stfs f10,64(r1) */
    ppc_fp_available_inline(cpu, 0x8008F72C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[30]);   /* stfs f30,52(r1) */
    ppc_fp_available_inline(cpu, 0x8008F730);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)184, (f32)cpu->fpr[2]);   /* stfs f2,184(r1) */
    ppc_fp_available_inline(cpu, 0x8008F734);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[30]);   /* stfs f30,40(r1) */
    ppc_fp_available_inline(cpu, 0x8008F738);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)196, (f32)cpu->fpr[2]);   /* stfs f2,196(r1) */
    ppc_fp_available_inline(cpu, 0x8008F73C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[30]);   /* stfs f30,28(r1) */
    ppc_fp_available_inline(cpu, 0x8008F740);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)208, (f32)cpu->fpr[2]);   /* stfs f2,208(r1) */
    ppc_fp_available_inline(cpu, 0x8008F744);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[30]);   /* stfs f30,16(r1) */
    ppc_fp_available_inline(cpu, 0x8008F748);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[25] + (u32)(s32)0, false, 0u, false, 0x8008F748u);   /* psq_st f1, 0(r25), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008F74C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)220, (f32)cpu->fpr[2]);   /* stfs f2,220(r1) */
    cpu->lr = 0x8008F754u;
    return 0x805F9420u;
}

u32 tls_native_fn_8008FA14(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)308);   /* lwz r0,308(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 304u;   /* addi r1,r1,304 */
    return cpu->lr;   /* blr */
}
