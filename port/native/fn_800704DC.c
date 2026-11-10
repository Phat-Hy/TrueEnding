/* Port of fn_800704DC (0x800704DC, game_script.c) - 3 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800704DC  tls_native_fn_800704DC  pc  none  0x80695E98	0x80070520   # piece 0
// PORT-ROW: 0x80070520  tls_native_fn_80070520  pc  none  0x805F97D0	0x80070664   # piece 1
// PORT-ROW: 0x800709E4  tls_native_fn_800709E4  pc  none  ret:404   # piece 3 (returns the caller's lr from r1+404 - 4 columns?)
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

u32 tls_native_fn_800704DC(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-400; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -400(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)404, cpu->gpr[0]);   /* stw r0,404(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 304u;   /* addi r11,r1,304 */
    ppc_fp_available_inline(cpu, 0x800704EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)384, cpu->fpr[31]);   /* stfd f31,384(r1) */
    ppc_fp_available_inline(cpu, 0x800704F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)392, false, 0u, false, 0x800704F0u);   /* psq_st f31, 392(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800704F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)368, cpu->fpr[30]);   /* stfd f30,368(r1) */
    ppc_fp_available_inline(cpu, 0x800704F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)376, false, 0u, false, 0x800704F8u);   /* psq_st f30, 376(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800704FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)352, cpu->fpr[29]);   /* stfd f29,352(r1) */
    ppc_fp_available_inline(cpu, 0x80070500);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)360, false, 0u, false, 0x80070500u);   /* psq_st f29, 360(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80070504);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)336, cpu->fpr[28]);   /* stfd f28,336(r1) */
    ppc_fp_available_inline(cpu, 0x80070508);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)344, false, 0u, false, 0x80070508u);   /* psq_st f28, 344(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8007050C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)320, cpu->fpr[27]);   /* stfd f27,320(r1) */
    ppc_fp_available_inline(cpu, 0x80070510);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)328, false, 0u, false, 0x80070510u);   /* psq_st f27, 328(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80070514);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)304, cpu->fpr[26]);   /* stfd f26,304(r1) */
    ppc_fp_available_inline(cpu, 0x80070518);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)312, false, 0u, false, 0x80070518u);   /* psq_st f26, 312(r1), 0, 0 */
    cpu->lr = 0x80070520u;
    return 0x80695E98u;
}

u32 tls_native_fn_80070520(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x80070520);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)16);   /* lfs f27,16(r4) */
    cpu->ps1[27] = cpu->fpr[27];   /* lfs writes the paired-single half too */
    cpu->gpr[6] = cpu->gpr[1] + 32u;   /* addi r6,r1,32 */
    ppc_fp_available_inline(cpu, 0x80070528);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[13] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)12);   /* lfs f13,12(r4) */
    cpu->ps1[13] = cpu->fpr[13];   /* lfs writes the paired-single half too */
    cpu->gpr[24] = cpu->gpr[1] + 152u;   /* addi r24,r1,152 */
    ppc_fp_available_inline(cpu, 0x80070530);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lfs f12,0(r4) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[1] + 44u;   /* addi r5,r1,44 */
    ppc_fp_available_inline(cpu, 0x80070538);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lfs f11,4(r4) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
    cpu->gpr[25] = cpu->gpr[1] + 164u;   /* addi r25,r1,164 */
    ppc_fp_available_inline(cpu, 0x80070540);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[13]);   /* stfs f13,32(r1) */
    cpu->gpr[12] = cpu->gpr[1] + 56u;   /* addi r12,r1,56 */
    ppc_fp_available_inline(cpu, 0x80070548);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)20);   /* lfs f28,20(r4) */
    cpu->ps1[28] = cpu->fpr[28];   /* lfs writes the paired-single half too */
    cpu->gpr[26] = cpu->gpr[1] + 176u;   /* addi r26,r1,176 */
    ppc_fp_available_inline(cpu, 0x80070550);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[27]);   /* stfs f27,36(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 68u;   /* addi r11,r1,68 */
    ppc_fp_available_inline(cpu, 0x80070558);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lfs f10,8(r4) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8007055C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = cpu->fpr[28];   /* fmr f2, f28 */
    ppc_fp_available_inline(cpu, 0x80070560);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x80070560u);   /* psq_l f1, 0(r6), 0, 0 */
    cpu->gpr[27] = cpu->gpr[1] + 188u;   /* addi r27,r1,188 */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
    cpu->gpr[10] = cpu->gpr[1] + 80u;   /* addi r10,r1,80 */
    ppc_fp_available_inline(cpu, 0x80070570);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[12]);   /* stfs f12,44(r1) */
    cpu->gpr[0] = cpu->gpr[4] + 396u;   /* addi r0,r4,396 */
    cpu->gpr[28] = cpu->gpr[1] + 200u;   /* addi r28,r1,200 */
    cpu->gpr[23] = cpu->gpr[3];   /* or r23, r3, r3 */
    ppc_fp_available_inline(cpu, 0x80070580);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[27]);   /* stfs f27,48(r1) */
    cpu->gpr[9] = cpu->gpr[1] + 92u;   /* addi r9,r1,92 */
    cpu->gpr[29] = cpu->gpr[1] + 212u;   /* addi r29,r1,212 */
    ppc_fp_available_inline(cpu, 0x8007058C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[24] + (u32)(s32)0, false, 0u, false, 0x8007058Cu);   /* psq_st f1, 0(r24), 0, 0 */
    cpu->gpr[8] = cpu->gpr[1] + 104u;   /* addi r8,r1,104 */
    ppc_fp_available_inline(cpu, 0x80070594);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x80070594u);   /* psq_l f1, 0(r5), 0, 0 */
    cpu->gpr[30] = cpu->gpr[1] + 224u;   /* addi r30,r1,224 */
    ppc_fp_available_inline(cpu, 0x8007059C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)56, (f32)cpu->fpr[13]);   /* stfs f13,56(r1) */
    cpu->gpr[7] = cpu->gpr[1] + 116u;   /* addi r7,r1,116 */
    cpu->gpr[31] = cpu->gpr[1] + 236u;   /* addi r31,r1,236 */
    cpu->gpr[4] = cpu->gpr[24];   /* or r4, r24, r24 */
    ppc_fp_available_inline(cpu, 0x800705AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)60, (f32)cpu->fpr[11]);   /* stfs f11,60(r1) */
    cpu->gpr[3] = cpu->gpr[0];   /* or r3, r0, r0 */
    cpu->gpr[5] = cpu->gpr[24];   /* or r5, r24, r24 */
    cpu->gpr[22] = cpu->gpr[1] + 128u;   /* addi r22,r1,128 */
    ppc_fp_available_inline(cpu, 0x800705BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[25] + (u32)(s32)0, false, 0u, false, 0x800705BCu);   /* psq_st f1, 0(r25), 0, 0 */
    cpu->gpr[6] = 8u;   /* li r6,8 */
    ppc_fp_available_inline(cpu, 0x800705C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[12] + (u32)(s32)0, false, 0u, false, 0x800705C4u);   /* psq_l f1, 0(r12), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800705C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)68, (f32)cpu->fpr[12]);   /* stfs f12,68(r1) */
    ppc_fp_available_inline(cpu, 0x800705CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)72, (f32)cpu->fpr[11]);   /* stfs f11,72(r1) */
    ppc_fp_available_inline(cpu, 0x800705D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)0, false, 0u, false, 0x800705D0u);   /* psq_st f1, 0(r26), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800705D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[11] + (u32)(s32)0, false, 0u, false, 0x800705D4u);   /* psq_l f1, 0(r11), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800705D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)80, (f32)cpu->fpr[13]);   /* stfs f13,80(r1) */
    ppc_fp_available_inline(cpu, 0x800705DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)84, (f32)cpu->fpr[27]);   /* stfs f27,84(r1) */
    ppc_fp_available_inline(cpu, 0x800705E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[27] + (u32)(s32)0, false, 0u, false, 0x800705E0u);   /* psq_st f1, 0(r27), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800705E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[10] + (u32)(s32)0, false, 0u, false, 0x800705E4u);   /* psq_l f1, 0(r10), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800705E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)92, (f32)cpu->fpr[12]);   /* stfs f12,92(r1) */
    ppc_fp_available_inline(cpu, 0x800705EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)96, (f32)cpu->fpr[27]);   /* stfs f27,96(r1) */
    ppc_fp_available_inline(cpu, 0x800705F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x800705F0u);   /* psq_st f1, 0(r28), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800705F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[9] + (u32)(s32)0, false, 0u, false, 0x800705F4u);   /* psq_l f1, 0(r9), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800705F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)104, (f32)cpu->fpr[13]);   /* stfs f13,104(r1) */
    ppc_fp_available_inline(cpu, 0x800705FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)108, (f32)cpu->fpr[11]);   /* stfs f11,108(r1) */
    ppc_fp_available_inline(cpu, 0x80070600);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)0, false, 0u, false, 0x80070600u);   /* psq_st f1, 0(r29), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80070604);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[8] + (u32)(s32)0, false, 0u, false, 0x80070604u);   /* psq_l f1, 0(r8), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80070608);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)116, (f32)cpu->fpr[12]);   /* stfs f12,116(r1) */
    ppc_fp_available_inline(cpu, 0x8007060C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)120, (f32)cpu->fpr[11]);   /* stfs f11,120(r1) */
    ppc_fp_available_inline(cpu, 0x80070610);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x80070610u);   /* psq_st f1, 0(r30), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80070614);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[7] + (u32)(s32)0, false, 0u, false, 0x80070614u);   /* psq_l f1, 0(r7), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80070618);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)160, (f32)cpu->fpr[2]);   /* stfs f2,160(r1) */
    ppc_fp_available_inline(cpu, 0x8007061C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)172, (f32)cpu->fpr[2]);   /* stfs f2,172(r1) */
    ppc_fp_available_inline(cpu, 0x80070620);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)184, (f32)cpu->fpr[2]);   /* stfs f2,184(r1) */
    ppc_fp_available_inline(cpu, 0x80070624);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)196, (f32)cpu->fpr[2]);   /* stfs f2,196(r1) */
    ppc_fp_available_inline(cpu, 0x80070628);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = cpu->fpr[10];   /* fmr f2, f10 */
    ppc_fp_available_inline(cpu, 0x8007062C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[28]);   /* stfs f28,40(r1) */
    ppc_fp_available_inline(cpu, 0x80070630);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[28]);   /* stfs f28,52(r1) */
    ppc_fp_available_inline(cpu, 0x80070634);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)64, (f32)cpu->fpr[28]);   /* stfs f28,64(r1) */
    ppc_fp_available_inline(cpu, 0x80070638);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)76, (f32)cpu->fpr[28]);   /* stfs f28,76(r1) */
    ppc_fp_available_inline(cpu, 0x8007063C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)88, (f32)cpu->fpr[10]);   /* stfs f10,88(r1) */
    ppc_fp_available_inline(cpu, 0x80070640);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)208, (f32)cpu->fpr[2]);   /* stfs f2,208(r1) */
    ppc_fp_available_inline(cpu, 0x80070644);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)100, (f32)cpu->fpr[10]);   /* stfs f10,100(r1) */
    ppc_fp_available_inline(cpu, 0x80070648);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)220, (f32)cpu->fpr[2]);   /* stfs f2,220(r1) */
    ppc_fp_available_inline(cpu, 0x8007064C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)112, (f32)cpu->fpr[10]);   /* stfs f10,112(r1) */
    ppc_fp_available_inline(cpu, 0x80070650);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)232, (f32)cpu->fpr[2]);   /* stfs f2,232(r1) */
    ppc_fp_available_inline(cpu, 0x80070654);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)124, (f32)cpu->fpr[10]);   /* stfs f10,124(r1) */
    ppc_fp_available_inline(cpu, 0x80070658);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)0, false, 0u, false, 0x80070658u);   /* psq_st f1, 0(r31), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8007065C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)244, (f32)cpu->fpr[2]);   /* stfs f2,244(r1) */
    cpu->lr = 0x80070664u;
    return 0x805F97D0u;
}

u32 tls_native_fn_800709E4(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)404);   /* lwz r0,404(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 400u;   /* addi r1,r1,400 */
    return cpu->lr;   /* blr */
}
