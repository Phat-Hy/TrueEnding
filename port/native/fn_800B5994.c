/* Port of fn_800B5994 (0x800B5994, game_sprite.c) - 15 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800B5994  tls_native_fn_800B5994  pc  none  0x80695E94	0x800B59C8   # piece 0
// PORT-ROW: 0x800B59C8  tls_native_fn_800B59C8  pc  none   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x800B5E18  tls_native_fn_800B5E18  pc  none   # piece 3 (returns cpu->lr)
// PORT-ROW: 0x800B5E2C  tls_native_fn_800B5E2C  pc  none   # piece 4 (returns cpu->lr)
// PORT-ROW: 0x800B5F68  tls_native_fn_800B5F68  pc  none   # piece 5 (returns cpu->lr)
// PORT-ROW: 0x800B5FB8  tls_native_fn_800B5FB8  pc  none   # piece 6 (returns cpu->lr)
// PORT-ROW: 0x800B6000  tls_native_fn_800B6000  pc  none   # piece 7 (returns cpu->lr)
// PORT-ROW: 0x800B6048  tls_native_fn_800B6048  pc  none   # piece 8 (returns cpu->lr)
// PORT-ROW: 0x800B6090  tls_native_fn_800B6090  pc  none   # piece 9 (returns cpu->lr)
// PORT-ROW: 0x800B6104  tls_native_fn_800B6104  pc  none   # piece 10 (returns cpu->lr)
// PORT-ROW: 0x800B6160  tls_native_fn_800B6160  pc  none   # piece 11 (returns cpu->lr)
// PORT-ROW: 0x800B6180  tls_native_fn_800B6180  pc  none   # piece 12 (returns cpu->lr)
// PORT-ROW: 0x800B61BC  tls_native_fn_800B61BC  pc  none   # piece 13 (returns cpu->lr)
// PORT-ROW: 0x800B61DC  tls_native_fn_800B61DC  pc  none  0x80695EE0	0x800B6208   # piece 14
// PORT-ROW: 0x800B6208  tls_native_fn_800B6208  pc  none  ret:420   # piece 15 (returns the caller's lr from r1+420 - 4 columns?)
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

u32 tls_native_fn_800B5994(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-416; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -416(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)420, cpu->gpr[0]);   /* stw r0,420(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 352u;   /* addi r11,r1,352 */
    ppc_fp_available_inline(cpu, 0x800B59A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)400, cpu->fpr[31]);   /* stfd f31,400(r1) */
    ppc_fp_available_inline(cpu, 0x800B59A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)408, false, 0u, false, 0x800B59A8u);   /* psq_st f31, 408(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800B59AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)384, cpu->fpr[30]);   /* stfd f30,384(r1) */
    ppc_fp_available_inline(cpu, 0x800B59B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)392, false, 0u, false, 0x800B59B0u);   /* psq_st f30, 392(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800B59B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)368, cpu->fpr[29]);   /* stfd f29,368(r1) */
    ppc_fp_available_inline(cpu, 0x800B59B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)376, false, 0u, false, 0x800B59B8u);   /* psq_st f29, 376(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800B59BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)352, cpu->fpr[28]);   /* stfd f28,352(r1) */
    ppc_fp_available_inline(cpu, 0x800B59C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)360, false, 0u, false, 0x800B59C0u);   /* psq_st f28, 360(r1), 0, 0 */
    cpu->lr = 0x800B59C8u;
    return 0x80695E94u;
}

u32 tls_native_fn_800B59C8(CPUState* cpu) {
    goto label_800B59C8;   /* the region is a graph: enter at the row's pc */
label_800B59C8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)44);   /* lwz r0,44(r3) */
label_800B59CC:;
    cpu->gpr[5] = 0x43300000u;   /* lis r5,17200 */
label_800B59D0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)272, cpu->gpr[5]);   /* stw r5,272(r1) */
label_800B59D4:;
    cpu->gpr[22] = cpu->gpr[3];   /* or r22, r3, r3 */
label_800B59D8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800B59DC:;
    cpu->gpr[23] = cpu->gpr[4];   /* or r23, r4, r4 */
label_800B59E0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)280, cpu->gpr[5]);   /* stw r5,280(r1) */
label_800B59E4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B59F0;   /* 4, 2, 0x800B59F0 */
label_800B59E8:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B59EC:;
    goto label_800B61E0;   /* b 0x800B61E0 */
label_800B59F0:;
    ppc_fp_available_inline(cpu, 0x800B59F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)20);   /* lfs f28,20(r4) */
    cpu->ps1[28] = cpu->fpr[28];   /* lfs writes the paired-single half too */
label_800B59F4:;
    cpu->gpr[5] = cpu->gpr[1] + 32u;   /* addi r5,r1,32 */
label_800B59F8:;
    ppc_fp_available_inline(cpu, 0x800B59F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[13] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)16);   /* lfs f13,16(r4) */
    cpu->ps1[13] = cpu->fpr[13];   /* lfs writes the paired-single half too */
label_800B59FC:;
    cpu->gpr[24] = cpu->gpr[1] + 176u;   /* addi r24,r1,176 */
label_800B5A00:;
    ppc_fp_available_inline(cpu, 0x800B5A00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)12);   /* lfs f12,12(r4) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
label_800B5A04:;
    ppc_fp_available_inline(cpu, 0x800B5A04);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = cpu->fpr[28];   /* fmr f2, f28 */
label_800B5A08:;
    ppc_fp_available_inline(cpu, 0x800B5A08);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[12]);   /* stfs f12,32(r1) */
label_800B5A0C:;
    cpu->gpr[6] = cpu->gpr[1] + 44u;   /* addi r6,r1,44 */
label_800B5A10:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_800B5A14:;
    cpu->gpr[25] = cpu->gpr[1] + 188u;   /* addi r25,r1,188 */
label_800B5A18:;
    ppc_fp_available_inline(cpu, 0x800B5A18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[13]);   /* stfs f13,36(r1) */
label_800B5A1C:;
    cpu->gpr[12] = cpu->gpr[1] + 56u;   /* addi r12,r1,56 */
label_800B5A20:;
    cpu->gpr[26] = cpu->gpr[1] + 200u;   /* addi r26,r1,200 */
label_800B5A24:;
    ppc_fp_available_inline(cpu, 0x800B5A24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x800B5A24u);   /* psq_l f1, 0(r5), 0, 0 */
label_800B5A28:;
    cpu->gpr[11] = cpu->gpr[1] + 68u;   /* addi r11,r1,68 */
label_800B5A2C:;
    ppc_fp_available_inline(cpu, 0x800B5A2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[24] + (u32)(s32)0, false, 0u, false, 0x800B5A2Cu);   /* psq_st f1, 0(r24), 0, 0 */
label_800B5A30:;
    cpu->gpr[27] = cpu->gpr[1] + 212u;   /* addi r27,r1,212 */
label_800B5A34:;
    cpu->gpr[10] = cpu->gpr[1] + 80u;   /* addi r10,r1,80 */
label_800B5A38:;
    cpu->gpr[28] = cpu->gpr[1] + 224u;   /* addi r28,r1,224 */
label_800B5A3C:;
    ppc_fp_available_inline(cpu, 0x800B5A3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)184, (f32)cpu->fpr[2]);   /* stfs f2,184(r1) */
label_800B5A40:;
    cpu->gpr[9] = cpu->gpr[1] + 92u;   /* addi r9,r1,92 */
label_800B5A44:;
    cpu->gpr[29] = cpu->gpr[1] + 236u;   /* addi r29,r1,236 */
label_800B5A48:;
    cpu->gpr[8] = cpu->gpr[1] + 104u;   /* addi r8,r1,104 */
label_800B5A4C:;
    ppc_fp_available_inline(cpu, 0x800B5A4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lfs f11,0(r4) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
label_800B5A50:;
    cpu->gpr[30] = cpu->gpr[1] + 248u;   /* addi r30,r1,248 */
label_800B5A54:;
    ppc_fp_available_inline(cpu, 0x800B5A54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[11]);   /* stfs f11,44(r1) */
label_800B5A58:;
    cpu->gpr[7] = cpu->gpr[1] + 116u;   /* addi r7,r1,116 */
label_800B5A5C:;
    cpu->gpr[31] = cpu->gpr[1] + 260u;   /* addi r31,r1,260 */
label_800B5A60:;
    cpu->gpr[3] = cpu->gpr[3] + 348u;   /* addi r3,r3,348 */
label_800B5A64:;
    ppc_fp_available_inline(cpu, 0x800B5A64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[13]);   /* stfs f13,48(r1) */
label_800B5A68:;
    cpu->gpr[5] = cpu->gpr[24];   /* or r5, r24, r24 */
label_800B5A6C:;
    cpu->gpr[21] = cpu->gpr[1] + 152u;   /* addi r21,r1,152 */
label_800B5A70:;
    ppc_fp_available_inline(cpu, 0x800B5A70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x800B5A70u);   /* psq_l f1, 0(r6), 0, 0 */
label_800B5A74:;
    cpu->gpr[6] = 8u;   /* li r6,8 */
label_800B5A78:;
    ppc_fp_available_inline(cpu, 0x800B5A78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[25] + (u32)(s32)0, false, 0u, false, 0x800B5A78u);   /* psq_st f1, 0(r25), 0, 0 */
label_800B5A7C:;
    ppc_fp_available_inline(cpu, 0x800B5A7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)196, (f32)cpu->fpr[2]);   /* stfs f2,196(r1) */
label_800B5A80:;
    ppc_fp_available_inline(cpu, 0x800B5A80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lfs f10,4(r4) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
label_800B5A84:;
    ppc_fp_available_inline(cpu, 0x800B5A84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)56, (f32)cpu->fpr[12]);   /* stfs f12,56(r1) */
label_800B5A88:;
    ppc_fp_available_inline(cpu, 0x800B5A88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)60, (f32)cpu->fpr[10]);   /* stfs f10,60(r1) */
label_800B5A8C:;
    ppc_fp_available_inline(cpu, 0x800B5A8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[12] + (u32)(s32)0, false, 0u, false, 0x800B5A8Cu);   /* psq_l f1, 0(r12), 0, 0 */
label_800B5A90:;
    ppc_fp_available_inline(cpu, 0x800B5A90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)68, (f32)cpu->fpr[11]);   /* stfs f11,68(r1) */
label_800B5A94:;
    ppc_fp_available_inline(cpu, 0x800B5A94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)72, (f32)cpu->fpr[10]);   /* stfs f10,72(r1) */
label_800B5A98:;
    ppc_fp_available_inline(cpu, 0x800B5A98);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)0, false, 0u, false, 0x800B5A98u);   /* psq_st f1, 0(r26), 0, 0 */
label_800B5A9C:;
    ppc_fp_available_inline(cpu, 0x800B5A9C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[11] + (u32)(s32)0, false, 0u, false, 0x800B5A9Cu);   /* psq_l f1, 0(r11), 0, 0 */
label_800B5AA0:;
    ppc_fp_available_inline(cpu, 0x800B5AA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)208, (f32)cpu->fpr[2]);   /* stfs f2,208(r1) */
label_800B5AA4:;
    ppc_fp_available_inline(cpu, 0x800B5AA4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[27] + (u32)(s32)0, false, 0u, false, 0x800B5AA4u);   /* psq_st f1, 0(r27), 0, 0 */
label_800B5AA8:;
    ppc_fp_available_inline(cpu, 0x800B5AA8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)220, (f32)cpu->fpr[2]);   /* stfs f2,220(r1) */
label_800B5AAC:;
    ppc_fp_available_inline(cpu, 0x800B5AAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lfs f2,8(r4) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B5AB0:;
    cpu->gpr[4] = cpu->gpr[24];   /* or r4, r24, r24 */
label_800B5AB4:;
    ppc_fp_available_inline(cpu, 0x800B5AB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)80, (f32)cpu->fpr[12]);   /* stfs f12,80(r1) */
label_800B5AB8:;
    ppc_fp_available_inline(cpu, 0x800B5AB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)84, (f32)cpu->fpr[13]);   /* stfs f13,84(r1) */
label_800B5ABC:;
    ppc_fp_available_inline(cpu, 0x800B5ABC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[10] + (u32)(s32)0, false, 0u, false, 0x800B5ABCu);   /* psq_l f1, 0(r10), 0, 0 */
label_800B5AC0:;
    ppc_fp_available_inline(cpu, 0x800B5AC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)92, (f32)cpu->fpr[11]);   /* stfs f11,92(r1) */
label_800B5AC4:;
    ppc_fp_available_inline(cpu, 0x800B5AC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)96, (f32)cpu->fpr[13]);   /* stfs f13,96(r1) */
label_800B5AC8:;
    ppc_fp_available_inline(cpu, 0x800B5AC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x800B5AC8u);   /* psq_st f1, 0(r28), 0, 0 */
label_800B5ACC:;
    ppc_fp_available_inline(cpu, 0x800B5ACC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[9] + (u32)(s32)0, false, 0u, false, 0x800B5ACCu);   /* psq_l f1, 0(r9), 0, 0 */
label_800B5AD0:;
    ppc_fp_available_inline(cpu, 0x800B5AD0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)104, (f32)cpu->fpr[12]);   /* stfs f12,104(r1) */
label_800B5AD4:;
    ppc_fp_available_inline(cpu, 0x800B5AD4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)108, (f32)cpu->fpr[10]);   /* stfs f10,108(r1) */
label_800B5AD8:;
    ppc_fp_available_inline(cpu, 0x800B5AD8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)0, false, 0u, false, 0x800B5AD8u);   /* psq_st f1, 0(r29), 0, 0 */
label_800B5ADC:;
    ppc_fp_available_inline(cpu, 0x800B5ADC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[8] + (u32)(s32)0, false, 0u, false, 0x800B5ADCu);   /* psq_l f1, 0(r8), 0, 0 */
label_800B5AE0:;
    ppc_fp_available_inline(cpu, 0x800B5AE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)116, (f32)cpu->fpr[11]);   /* stfs f11,116(r1) */
label_800B5AE4:;
    ppc_fp_available_inline(cpu, 0x800B5AE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)120, (f32)cpu->fpr[10]);   /* stfs f10,120(r1) */
label_800B5AE8:;
    ppc_fp_available_inline(cpu, 0x800B5AE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x800B5AE8u);   /* psq_st f1, 0(r30), 0, 0 */
label_800B5AEC:;
    ppc_fp_available_inline(cpu, 0x800B5AEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[7] + (u32)(s32)0, false, 0u, false, 0x800B5AECu);   /* psq_l f1, 0(r7), 0, 0 */
label_800B5AF0:;
    ppc_fp_available_inline(cpu, 0x800B5AF0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[28]);   /* stfs f28,40(r1) */
label_800B5AF4:;
    ppc_fp_available_inline(cpu, 0x800B5AF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[28]);   /* stfs f28,52(r1) */
label_800B5AF8:;
    ppc_fp_available_inline(cpu, 0x800B5AF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)64, (f32)cpu->fpr[28]);   /* stfs f28,64(r1) */
label_800B5AFC:;
    ppc_fp_available_inline(cpu, 0x800B5AFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)76, (f32)cpu->fpr[28]);   /* stfs f28,76(r1) */
label_800B5B00:;
    ppc_fp_available_inline(cpu, 0x800B5B00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)88, (f32)cpu->fpr[2]);   /* stfs f2,88(r1) */
label_800B5B04:;
    ppc_fp_available_inline(cpu, 0x800B5B04);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)232, (f32)cpu->fpr[2]);   /* stfs f2,232(r1) */
label_800B5B08:;
    ppc_fp_available_inline(cpu, 0x800B5B08);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)100, (f32)cpu->fpr[2]);   /* stfs f2,100(r1) */
label_800B5B0C:;
    ppc_fp_available_inline(cpu, 0x800B5B0C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)244, (f32)cpu->fpr[2]);   /* stfs f2,244(r1) */
label_800B5B10:;
    ppc_fp_available_inline(cpu, 0x800B5B10);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)112, (f32)cpu->fpr[2]);   /* stfs f2,112(r1) */
label_800B5B14:;
    ppc_fp_available_inline(cpu, 0x800B5B14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)256, (f32)cpu->fpr[2]);   /* stfs f2,256(r1) */
label_800B5B18:;
    ppc_fp_available_inline(cpu, 0x800B5B18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)124, (f32)cpu->fpr[2]);   /* stfs f2,124(r1) */
label_800B5B1C:;
    ppc_fp_available_inline(cpu, 0x800B5B1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)0, false, 0u, false, 0x800B5B1Cu);   /* psq_st f1, 0(r31), 0, 0 */
label_800B5B20:;
    ppc_fp_available_inline(cpu, 0x800B5B20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)268, (f32)cpu->fpr[2]);   /* stfs f2,268(r1) */
label_800B5B24:;
    cpu->lr = 0x800B5B28u;   /* continuation of the call at 800B5B24 */
    return 0x805F9420u;
label_800B61E0:;
    cpu->gpr[11] = cpu->gpr[1] + 352u;   /* addi r11,r1,352 */
label_800B61E4:;
    ppc_fp_available_inline(cpu, 0x800B61E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)408, false, 0u, false, 0x800B61E4u);   /* psq_l f31, 408(r1), 0, 0 */
label_800B61E8:;
    ppc_fp_available_inline(cpu, 0x800B61E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)400);   /* lfd f31,400(r1) */
label_800B61EC:;
    ppc_fp_available_inline(cpu, 0x800B61EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)392, false, 0u, false, 0x800B61ECu);   /* psq_l f30, 392(r1), 0, 0 */
label_800B61F0:;
    ppc_fp_available_inline(cpu, 0x800B61F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)384);   /* lfd f30,384(r1) */
label_800B61F4:;
    ppc_fp_available_inline(cpu, 0x800B61F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)376, false, 0u, false, 0x800B61F4u);   /* psq_l f29, 376(r1), 0, 0 */
label_800B61F8:;
    ppc_fp_available_inline(cpu, 0x800B61F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)368);   /* lfd f29,368(r1) */
label_800B61FC:;
    ppc_fp_available_inline(cpu, 0x800B61FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)360, false, 0u, false, 0x800B61FCu);   /* psq_l f28, 360(r1), 0, 0 */
label_800B6200:;
    ppc_fp_available_inline(cpu, 0x800B6200);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)352);   /* lfd f28,352(r1) */
label_800B6204:;
    cpu->lr = 0x800B6208u;   /* continuation of the call at 800B6204 */
    return 0x80695EE0u;
}

u32 tls_native_fn_800B5E18(CPUState* cpu) {
    goto label_800B5E18;   /* the region is a graph: enter at the row's pc */
label_800B5E18:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B5E1C:;
    goto label_800B61E0;   /* b 0x800B61E0 */
label_800B61E0:;
    cpu->gpr[11] = cpu->gpr[1] + 352u;   /* addi r11,r1,352 */
label_800B61E4:;
    ppc_fp_available_inline(cpu, 0x800B61E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)408, false, 0u, false, 0x800B61E4u);   /* psq_l f31, 408(r1), 0, 0 */
label_800B61E8:;
    ppc_fp_available_inline(cpu, 0x800B61E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)400);   /* lfd f31,400(r1) */
label_800B61EC:;
    ppc_fp_available_inline(cpu, 0x800B61EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)392, false, 0u, false, 0x800B61ECu);   /* psq_l f30, 392(r1), 0, 0 */
label_800B61F0:;
    ppc_fp_available_inline(cpu, 0x800B61F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)384);   /* lfd f30,384(r1) */
label_800B61F4:;
    ppc_fp_available_inline(cpu, 0x800B61F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)376, false, 0u, false, 0x800B61F4u);   /* psq_l f29, 376(r1), 0, 0 */
label_800B61F8:;
    ppc_fp_available_inline(cpu, 0x800B61F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)368);   /* lfd f29,368(r1) */
label_800B61FC:;
    ppc_fp_available_inline(cpu, 0x800B61FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)360, false, 0u, false, 0x800B61FCu);   /* psq_l f28, 360(r1), 0, 0 */
label_800B6200:;
    ppc_fp_available_inline(cpu, 0x800B6200);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)352);   /* lfd f28,352(r1) */
label_800B6204:;
    cpu->lr = 0x800B6208u;   /* continuation of the call at 800B6204 */
    return 0x80695EE0u;
}

u32 tls_native_fn_800B5E2C(CPUState* cpu) {
    goto label_800B5E2C;   /* the region is a graph: enter at the row's pc */
label_800B5E2C:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r5,-26592(r13) */
label_800B5E30:;
    cpu->gpr[3] = 0x80730000u;   /* lis r3,-32653 */
label_800B5E34:;
    ppc_fp_available_inline(cpu, 0x800B5E34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[12] = tls_ldf64(cpu, cpu->gpr[3] + (u32)(s32)11816);   /* lfd f12,11816(r3) */
label_800B5E38:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)60);   /* lwz r3,60(r5) */
label_800B5E3C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)64);   /* lwz r0,64(r5) */
label_800B5E40:;
    cpu->gpr[3] = cpu->gpr[3] ^ 0x80000000u;   /* xoris r3, r3, 0x8000 */
label_800B5E44:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)276, cpu->gpr[3]);   /* stw r3,276(r1) */
label_800B5E48:;
    cpu->gpr[0] = cpu->gpr[0] ^ 0x80000000u;   /* xoris r0, r0, 0x8000 */
label_800B5E4C:;
    ppc_fp_available_inline(cpu, 0x800B5E4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lfs f28,128(r1) */
    cpu->ps1[28] = cpu->fpr[28];   /* lfs writes the paired-single half too */
label_800B5E50:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)284, cpu->gpr[0]);   /* stw r0,284(r1) */
label_800B5E54:;
    ppc_fp_available_inline(cpu, 0x800B5E54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[11] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)272);   /* lfd f11,272(r1) */
label_800B5E58:;
    ppc_fp_available_inline(cpu, 0x800B5E58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[10] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)280);   /* lfd f10,280(r1) */
label_800B5E5C:;
    ppc_fp_available_inline(cpu, 0x800B5E5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[13] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-32296);   /* lfs f13,-32296(r13) */
    cpu->ps1[13] = cpu->fpr[13];   /* lfs writes the paired-single half too */
label_800B5E60:;
    ppc_fp_available_inline(cpu, 0x800B5E60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 29u, 11u, 12u);   /* fsubs f29, f11, f12 */
label_800B5E64:;
    ppc_fp_available_inline(cpu, 0x800B5E64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 30u, 10u, 12u);   /* fsubs f30, f10, f12 */
label_800B5E68:;
    ppc_fp_available_inline(cpu, 0x800B5E68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[28], cpu->fpr[13], true);   /* fcmpo cr0, f28, f13 */
label_800B5E6C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800B5E74;   /* 4, 0, 0x800B5E74 */
label_800B5E70:;
    goto label_800B5E84;   /* b 0x800B5E84 */
label_800B5E74:;
    ppc_fp_available_inline(cpu, 0x800B5E74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[28], cpu->fpr[29], true);   /* fcmpo cr0, f28, f29 */
label_800B5E78:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800B5E80;   /* 4, 1, 0x800B5E80 */
label_800B5E7C:;
    ppc_fp_available_inline(cpu, 0x800B5E7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = cpu->fpr[29];   /* fmr f28, f29 */
label_800B5E80:;
    ppc_fp_available_inline(cpu, 0x800B5E80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[13] = cpu->fpr[28];   /* fmr f13, f28 */
label_800B5E84:;
    ppc_fp_available_inline(cpu, 0x800B5E84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lfs f10,132(r1) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
label_800B5E88:;
    ppc_fp_available_inline(cpu, 0x800B5E88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-32292);   /* lfs f11,-32292(r13) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
label_800B5E8C:;
    ppc_fp_available_inline(cpu, 0x800B5E8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)128, (f32)cpu->fpr[13]);   /* stfs f13,128(r1) */
label_800B5E90:;
    ppc_fp_available_inline(cpu, 0x800B5E90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[10], cpu->fpr[11], true);   /* fcmpo cr0, f10, f11 */
label_800B5E94:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800B5E9C;   /* 4, 0, 0x800B5E9C */
label_800B5E98:;
    goto label_800B5EAC;   /* b 0x800B5EAC */
label_800B5E9C:;
    ppc_fp_available_inline(cpu, 0x800B5E9C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[10], cpu->fpr[30], true);   /* fcmpo cr0, f10, f30 */
label_800B5EA0:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800B5EA8;   /* 4, 1, 0x800B5EA8 */
label_800B5EA4:;
    ppc_fp_available_inline(cpu, 0x800B5EA4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[10] = cpu->fpr[30];   /* fmr f10, f30 */
label_800B5EA8:;
    ppc_fp_available_inline(cpu, 0x800B5EA8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[11] = cpu->fpr[10];   /* fmr f11, f10 */
label_800B5EAC:;
    ppc_fp_available_inline(cpu, 0x800B5EAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lfs f10,140(r1) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
label_800B5EB0:;
    ppc_fp_available_inline(cpu, 0x800B5EB0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-32288);   /* lfs f12,-32288(r13) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
label_800B5EB4:;
    ppc_fp_available_inline(cpu, 0x800B5EB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)132, (f32)cpu->fpr[11]);   /* stfs f11,132(r1) */
label_800B5EB8:;
    ppc_fp_available_inline(cpu, 0x800B5EB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[10], cpu->fpr[12], true);   /* fcmpo cr0, f10, f12 */
label_800B5EBC:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800B5EC4;   /* 4, 0, 0x800B5EC4 */
label_800B5EC0:;
    goto label_800B5ED8;   /* b 0x800B5ED8 */
label_800B5EC4:;
    ppc_fp_available_inline(cpu, 0x800B5EC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[10], cpu->fpr[29], true);   /* fcmpo cr0, f10, f29 */
label_800B5EC8:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800B5ED0;   /* 4, 1, 0x800B5ED0 */
label_800B5ECC:;
    goto label_800B5ED4;   /* b 0x800B5ED4 */
label_800B5ED0:;
    ppc_fp_available_inline(cpu, 0x800B5ED0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = cpu->fpr[10];   /* fmr f29, f10 */
label_800B5ED4:;
    ppc_fp_available_inline(cpu, 0x800B5ED4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[12] = cpu->fpr[29];   /* fmr f12, f29 */
label_800B5ED8:;
    ppc_fp_available_inline(cpu, 0x800B5ED8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lfs f10,144(r1) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
label_800B5EDC:;
    ppc_fp_available_inline(cpu, 0x800B5EDC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[13] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-32284);   /* lfs f13,-32284(r13) */
    cpu->ps1[13] = cpu->fpr[13];   /* lfs writes the paired-single half too */
label_800B5EE0:;
    ppc_fp_available_inline(cpu, 0x800B5EE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)140, (f32)cpu->fpr[12]);   /* stfs f12,140(r1) */
label_800B5EE4:;
    ppc_fp_available_inline(cpu, 0x800B5EE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[10], cpu->fpr[13], true);   /* fcmpo cr0, f10, f13 */
label_800B5EE8:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800B5EF0;   /* 4, 0, 0x800B5EF0 */
label_800B5EEC:;
    goto label_800B5F04;   /* b 0x800B5F04 */
label_800B5EF0:;
    ppc_fp_available_inline(cpu, 0x800B5EF0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[10], cpu->fpr[30], true);   /* fcmpo cr0, f10, f30 */
label_800B5EF4:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800B5EFC;   /* 4, 1, 0x800B5EFC */
label_800B5EF8:;
    goto label_800B5F00;   /* b 0x800B5F00 */
label_800B5EFC:;
    ppc_fp_available_inline(cpu, 0x800B5EFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = cpu->fpr[10];   /* fmr f30, f10 */
label_800B5F00:;
    ppc_fp_available_inline(cpu, 0x800B5F00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[13] = cpu->fpr[30];   /* fmr f13, f30 */
label_800B5F04:;
    ppc_fp_available_inline(cpu, 0x800B5F04);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 10u, 13u);   /* frsp f10, f13 */
label_800B5F08:;
    ppc_fp_available_inline(cpu, 0x800B5F08);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lfs f2,132(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B5F0C:;
    ppc_fp_available_inline(cpu, 0x800B5F0C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lfs f11,140(r1) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
label_800B5F10:;
    ppc_fp_available_inline(cpu, 0x800B5F10);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lfs f1,128(r1) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800B5F14:;
    ppc_fp_available_inline(cpu, 0x800B5F14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)144, (f32)cpu->fpr[13]);   /* stfs f13,144(r1) */
label_800B5F18:;
    ppc_fp_available_inline(cpu, 0x800B5F18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 30u, 10u, 2u);   /* fsubs f30, f10, f2 */
label_800B5F1C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_800B5F20:;
    ppc_fp_available_inline(cpu, 0x800B5F20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 31u, 11u, 1u);   /* fsubs f31, f11, f1 */
label_800B5F24:;
    ppc_fp_available_inline(cpu, 0x800B5F24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)500);   /* lfs f10,500(r3) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
label_800B5F28:;
    ppc_fp_available_inline(cpu, 0x800B5F28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 11u, 31u, 30u);   /* fmuls f11, f31, f30 */
label_800B5F2C:;
    ppc_fp_available_inline(cpu, 0x800B5F2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[31], cpu->fpr[10], true);   /* fcmpo cr0, f31, f10 */
label_800B5F30:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800B5F70;   /* 4, 0, 0x800B5F70 */
label_800B5F34:;
    ppc_fp_available_inline(cpu, 0x800B5F34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[30], cpu->fpr[10], true);   /* fcmpo cr0, f30, f10 */
label_800B5F38:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800B5F70;   /* 4, 0, 0x800B5F70 */
label_800B5F3C:;
    ppc_fp_available_inline(cpu, 0x800B5F3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[11], cpu->fpr[10], true);   /* fcmpo cr0, f11, f10 */
label_800B5F40:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800B5F70;   /* 4, 0, 0x800B5F70 */
label_800B5F44:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)476);   /* lwz r0,476(r3) */
label_800B5F48:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800B5F4C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800B5F68;   /* 12, 2, 0x800B5F68 */
label_800B5F50:;
    ppc_fp_available_inline(cpu, 0x800B5F50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = cpu->fpr[31];   /* fmr f4, f31 */
label_800B5F54:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_800B5F58:;
    ppc_fp_available_inline(cpu, 0x800B5F58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = cpu->fpr[30];   /* fmr f5, f30 */
label_800B5F5C:;
    ppc_fp_available_inline(cpu, 0x800B5F5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30296);   /* lfs f3,-30296(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800B5F60:;
    cpu->gpr[4] = 4294967040u;   /* li r4,-256 */
label_800B5F64:;
    cpu->lr = 0x800B5F68u;   /* continuation of the call at 800B5F64 */
    return 0x800610A4u;
label_800B5F68:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800B5F6C:;
    goto label_800B61E0;   /* b 0x800B61E0 */
label_800B5F70:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)60);   /* lwz r3,60(r5) */
label_800B5F74:;
    cpu->gpr[4] = 0x80730000u;   /* lis r4,-32653 */
label_800B5F78:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)64);   /* lwz r0,64(r5) */
label_800B5F7C:;
    cpu->gpr[3] = cpu->gpr[3] ^ 0x80000000u;   /* xoris r3, r3, 0x8000 */
label_800B5F80:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)276, cpu->gpr[3]);   /* stw r3,276(r1) */
label_800B5F84:;
    cpu->gpr[0] = cpu->gpr[0] ^ 0x80000000u;   /* xoris r0, r0, 0x8000 */
label_800B5F88:;
    ppc_fp_available_inline(cpu, 0x800B5F88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[4] + (u32)(s32)11816);   /* lfd f28,11816(r4) */
label_800B5F8C:;
    ppc_fp_available_inline(cpu, 0x800B5F8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[10] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)272);   /* lfd f10,272(r1) */
label_800B5F90:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)284, cpu->gpr[0]);   /* stw r0,284(r1) */
label_800B5F94:;
    ppc_fp_available_inline(cpu, 0x800B5F94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 13u, 10u, 28u);   /* fsubs f13, f10, f28 */
label_800B5F98:;
    ppc_fp_available_inline(cpu, 0x800B5F98);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30284);   /* lfs f12,-30284(r2) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
label_800B5F9C:;
    ppc_fp_available_inline(cpu, 0x800B5F9C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[11] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)280);   /* lfd f11,280(r1) */
label_800B5FA0:;
    ppc_fp_available_inline(cpu, 0x800B5FA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lfs f10,128(r1) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
label_800B5FA4:;
    ppc_fp_available_inline(cpu, 0x800B5FA4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 29u, 12u, 13u);   /* fdivs f29, f12, f13 */
label_800B5FA8:;
    ppc_fp_available_inline(cpu, 0x800B5FA8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 11u, 11u, 28u);   /* fsubs f11, f11, f28 */
label_800B5FAC:;
    ppc_fp_available_inline(cpu, 0x800B5FAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 10u, 29u);   /* fmuls f1, f10, f29 */
label_800B5FB0:;
    ppc_fp_available_inline(cpu, 0x800B5FB0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 28u, 12u, 11u);   /* fdivs f28, f12, f11 */
label_800B5FB4:;
    cpu->lr = 0x800B5FB8u;   /* continuation of the call at 800B5FB4 */
    return 0x8068A918u;
label_800B61E0:;
    cpu->gpr[11] = cpu->gpr[1] + 352u;   /* addi r11,r1,352 */
label_800B61E4:;
    ppc_fp_available_inline(cpu, 0x800B61E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)408, false, 0u, false, 0x800B61E4u);   /* psq_l f31, 408(r1), 0, 0 */
label_800B61E8:;
    ppc_fp_available_inline(cpu, 0x800B61E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)400);   /* lfd f31,400(r1) */
label_800B61EC:;
    ppc_fp_available_inline(cpu, 0x800B61EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)392, false, 0u, false, 0x800B61ECu);   /* psq_l f30, 392(r1), 0, 0 */
label_800B61F0:;
    ppc_fp_available_inline(cpu, 0x800B61F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)384);   /* lfd f30,384(r1) */
label_800B61F4:;
    ppc_fp_available_inline(cpu, 0x800B61F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)376, false, 0u, false, 0x800B61F4u);   /* psq_l f29, 376(r1), 0, 0 */
label_800B61F8:;
    ppc_fp_available_inline(cpu, 0x800B61F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)368);   /* lfd f29,368(r1) */
label_800B61FC:;
    ppc_fp_available_inline(cpu, 0x800B61FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)360, false, 0u, false, 0x800B61FCu);   /* psq_l f28, 360(r1), 0, 0 */
label_800B6200:;
    ppc_fp_available_inline(cpu, 0x800B6200);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)352);   /* lfd f28,352(r1) */
label_800B6204:;
    cpu->lr = 0x800B6208u;   /* continuation of the call at 800B6204 */
    return 0x80695EE0u;
}

u32 tls_native_fn_800B5F68(CPUState* cpu) {
    goto label_800B5F68;   /* the region is a graph: enter at the row's pc */
label_800B5F68:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800B5F6C:;
    goto label_800B61E0;   /* b 0x800B61E0 */
label_800B61E0:;
    cpu->gpr[11] = cpu->gpr[1] + 352u;   /* addi r11,r1,352 */
label_800B61E4:;
    ppc_fp_available_inline(cpu, 0x800B61E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)408, false, 0u, false, 0x800B61E4u);   /* psq_l f31, 408(r1), 0, 0 */
label_800B61E8:;
    ppc_fp_available_inline(cpu, 0x800B61E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)400);   /* lfd f31,400(r1) */
label_800B61EC:;
    ppc_fp_available_inline(cpu, 0x800B61EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)392, false, 0u, false, 0x800B61ECu);   /* psq_l f30, 392(r1), 0, 0 */
label_800B61F0:;
    ppc_fp_available_inline(cpu, 0x800B61F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)384);   /* lfd f30,384(r1) */
label_800B61F4:;
    ppc_fp_available_inline(cpu, 0x800B61F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)376, false, 0u, false, 0x800B61F4u);   /* psq_l f29, 376(r1), 0, 0 */
label_800B61F8:;
    ppc_fp_available_inline(cpu, 0x800B61F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)368);   /* lfd f29,368(r1) */
label_800B61FC:;
    ppc_fp_available_inline(cpu, 0x800B61FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)360, false, 0u, false, 0x800B61FCu);   /* psq_l f28, 360(r1), 0, 0 */
label_800B6200:;
    ppc_fp_available_inline(cpu, 0x800B6200);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)352);   /* lfd f28,352(r1) */
label_800B6204:;
    cpu->lr = 0x800B6208u;   /* continuation of the call at 800B6204 */
    return 0x80695EE0u;
}

u32 tls_native_fn_800B5FB8(CPUState* cpu) {
    goto label_800B5FB8;   /* the region is a graph: enter at the row's pc */
label_800B5FB8:;
    ppc_fp_available_inline(cpu, 0x800B5FB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 10u, 1u);   /* frsp f10, f1 */
label_800B5FBC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-32280);   /* lwz r0,-32280(r13) */
label_800B5FC0:;
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-32280);   /* lwz r21,-32280(r13) */
label_800B5FC4:;
    ppc_fp_available_inline(cpu, 0x800B5FC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[10], true, &r)) cpu->fpr[10] = tls_f64_from_bits(r); }   /* fctiwz f10, f10 */
label_800B5FC8:;
    ppc_fp_available_inline(cpu, 0x800B5FC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)288, cpu->fpr[10]);   /* stfd f10,288(r1) */
label_800B5FCC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)292);   /* lwz r3,292(r1) */
label_800B5FD0:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r3, r0 */
label_800B5FD4:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800B5FDC;   /* 4, 0, 0x800B5FDC */
label_800B5FD8:;
    goto label_800B5FF4;   /* b 0x800B5FF4 */
label_800B5FDC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-32276);   /* lwz r0,-32276(r13) */
label_800B5FE0:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-32276);   /* lwz r4,-32276(r13) */
label_800B5FE4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r3, r0 */
label_800B5FE8:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800B5FF0;   /* 4, 1, 0x800B5FF0 */
label_800B5FEC:;
    cpu->gpr[3] = cpu->gpr[4];   /* or r3, r4, r4 */
label_800B5FF0:;
    cpu->gpr[21] = cpu->gpr[3];   /* or r21, r3, r3 */
label_800B5FF4:;
    ppc_fp_available_inline(cpu, 0x800B5FF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lfs f10,132(r1) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
label_800B5FF8:;
    ppc_fp_available_inline(cpu, 0x800B5FF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 10u, 28u);   /* fmuls f1, f10, f28 */
label_800B5FFC:;
    cpu->lr = 0x800B6000u;   /* continuation of the call at 800B5FFC */
    return 0x8068A918u;
}

u32 tls_native_fn_800B6000(CPUState* cpu) {
    goto label_800B6000;   /* the region is a graph: enter at the row's pc */
label_800B6000:;
    ppc_fp_available_inline(cpu, 0x800B6000);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 10u, 1u);   /* frsp f10, f1 */
label_800B6004:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-32272);   /* lwz r0,-32272(r13) */
label_800B6008:;
    cpu->gpr[24] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-32272);   /* lwz r24,-32272(r13) */
label_800B600C:;
    ppc_fp_available_inline(cpu, 0x800B600C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[10], true, &r)) cpu->fpr[10] = tls_f64_from_bits(r); }   /* fctiwz f10, f10 */
label_800B6010:;
    ppc_fp_available_inline(cpu, 0x800B6010);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)288, cpu->fpr[10]);   /* stfd f10,288(r1) */
label_800B6014:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)292);   /* lwz r3,292(r1) */
label_800B6018:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r3, r0 */
label_800B601C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800B6024;   /* 4, 0, 0x800B6024 */
label_800B6020:;
    goto label_800B603C;   /* b 0x800B603C */
label_800B6024:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-32268);   /* lwz r0,-32268(r13) */
label_800B6028:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-32268);   /* lwz r4,-32268(r13) */
label_800B602C:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r3, r0 */
label_800B6030:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800B6038;   /* 4, 1, 0x800B6038 */
label_800B6034:;
    cpu->gpr[3] = cpu->gpr[4];   /* or r3, r4, r4 */
label_800B6038:;
    cpu->gpr[24] = cpu->gpr[3];   /* or r24, r3, r3 */
label_800B603C:;
    ppc_fp_available_inline(cpu, 0x800B603C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lfs f10,140(r1) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
label_800B6040:;
    ppc_fp_available_inline(cpu, 0x800B6040);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 10u, 29u);   /* fmuls f1, f10, f29 */
label_800B6044:;
    cpu->lr = 0x800B6048u;   /* continuation of the call at 800B6044 */
    return 0x8068A6D8u;
}

u32 tls_native_fn_800B6048(CPUState* cpu) {
    goto label_800B6048;   /* the region is a graph: enter at the row's pc */
label_800B6048:;
    ppc_fp_available_inline(cpu, 0x800B6048);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 10u, 1u);   /* frsp f10, f1 */
label_800B604C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-32264);   /* lwz r0,-32264(r13) */
label_800B6050:;
    cpu->gpr[25] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-32264);   /* lwz r25,-32264(r13) */
label_800B6054:;
    ppc_fp_available_inline(cpu, 0x800B6054);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[10], true, &r)) cpu->fpr[10] = tls_f64_from_bits(r); }   /* fctiwz f10, f10 */
label_800B6058:;
    ppc_fp_available_inline(cpu, 0x800B6058);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)288, cpu->fpr[10]);   /* stfd f10,288(r1) */
label_800B605C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)292);   /* lwz r3,292(r1) */
label_800B6060:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r3, r0 */
label_800B6064:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800B606C;   /* 4, 0, 0x800B606C */
label_800B6068:;
    goto label_800B6084;   /* b 0x800B6084 */
label_800B606C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-32260);   /* lwz r0,-32260(r13) */
label_800B6070:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-32260);   /* lwz r4,-32260(r13) */
label_800B6074:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r3, r0 */
label_800B6078:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800B6080;   /* 4, 1, 0x800B6080 */
label_800B607C:;
    cpu->gpr[3] = cpu->gpr[4];   /* or r3, r4, r4 */
label_800B6080:;
    cpu->gpr[25] = cpu->gpr[3];   /* or r25, r3, r3 */
label_800B6084:;
    ppc_fp_available_inline(cpu, 0x800B6084);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lfs f10,144(r1) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
label_800B6088:;
    ppc_fp_available_inline(cpu, 0x800B6088);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 10u, 28u);   /* fmuls f1, f10, f28 */
label_800B608C:;
    cpu->lr = 0x800B6090u;   /* continuation of the call at 800B608C */
    return 0x8068A6D8u;
}

u32 tls_native_fn_800B6090(CPUState* cpu) {
    goto label_800B6090;   /* the region is a graph: enter at the row's pc */
label_800B6090:;
    ppc_fp_available_inline(cpu, 0x800B6090);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 10u, 1u);   /* frsp f10, f1 */
label_800B6094:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-32256);   /* lwz r0,-32256(r13) */
label_800B6098:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-32256);   /* lwz r7,-32256(r13) */
label_800B609C:;
    ppc_fp_available_inline(cpu, 0x800B609C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[10], true, &r)) cpu->fpr[10] = tls_f64_from_bits(r); }   /* fctiwz f10, f10 */
label_800B60A0:;
    ppc_fp_available_inline(cpu, 0x800B60A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)288, cpu->fpr[10]);   /* stfd f10,288(r1) */
label_800B60A4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)292);   /* lwz r3,292(r1) */
label_800B60A8:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r3, r0 */
label_800B60AC:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800B60B4;   /* 4, 0, 0x800B60B4 */
label_800B60B0:;
    goto label_800B60CC;   /* b 0x800B60CC */
label_800B60B4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-32252);   /* lwz r0,-32252(r13) */
label_800B60B8:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-32252);   /* lwz r4,-32252(r13) */
label_800B60BC:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r3, r0 */
label_800B60C0:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800B60C8;   /* 4, 1, 0x800B60C8 */
label_800B60C4:;
    cpu->gpr[3] = cpu->gpr[4];   /* or r3, r4, r4 */
label_800B60C8:;
    cpu->gpr[7] = cpu->gpr[3];   /* or r7, r3, r3 */
label_800B60CC:;
    cpu->gpr[0] = cpu->gpr[25] - cpu->gpr[21];   /* subf r0, r21, r25 */
label_800B60D0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(31u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 31 */
label_800B60D4:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800B60E4;   /* 4, 0, 0x800B60E4 */
label_800B60D8:;
    cpu->gpr[0] = cpu->gpr[7] - cpu->gpr[24];   /* subf r0, r24, r7 */
label_800B60DC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(31u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 31 */
label_800B60E0:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_800B610C;   /* 12, 0, 0x800B610C */
label_800B60E4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_800B60E8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)484);   /* lwz r0,484(r3) */
label_800B60EC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800B60F0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800B6104;   /* 12, 2, 0x800B6104 */
label_800B60F4:;
    cpu->gpr[4] = 0xFF000000u;   /* lis r4,-256 */
label_800B60F8:;
    cpu->gpr[3] = cpu->gpr[23];   /* or r3, r23, r23 */
label_800B60FC:;
    cpu->gpr[4] = cpu->gpr[4] + 255u;   /* addi r4,r4,255 */
label_800B6100:;
    cpu->lr = 0x800B6104u;   /* continuation of the call at 800B6100 */
    return 0x8006FE08u;
label_800B6104:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B6108:;
    goto label_800B61E0;   /* b 0x800B61E0 */
label_800B610C:;
    ppc_fp_available_inline(cpu, 0x800B610C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)136);   /* lfs f1,136(r1) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800B6110:;
    cpu->gpr[3] = cpu->gpr[22];   /* or r3, r22, r22 */
label_800B6114:;
    cpu->gpr[4] = cpu->gpr[21];   /* or r4, r21, r21 */
label_800B6118:;
    cpu->gpr[5] = cpu->gpr[24];   /* or r5, r24, r24 */
label_800B611C:;
    cpu->gpr[6] = cpu->gpr[25];   /* or r6, r25, r25 */
label_800B6120:;
    cpu->gpr[8] = 4u;   /* li r8,4 */
label_800B6124:;
    cpu->lr = 0x800B6128u;   /* the chunk's bl */
    goto label_800B64DC;   /* INLINED: the callee cannot return, so its code is in this region */
label_800B61E0:;
    cpu->gpr[11] = cpu->gpr[1] + 352u;   /* addi r11,r1,352 */
label_800B61E4:;
    ppc_fp_available_inline(cpu, 0x800B61E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)408, false, 0u, false, 0x800B61E4u);   /* psq_l f31, 408(r1), 0, 0 */
label_800B61E8:;
    ppc_fp_available_inline(cpu, 0x800B61E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)400);   /* lfd f31,400(r1) */
label_800B61EC:;
    ppc_fp_available_inline(cpu, 0x800B61EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)392, false, 0u, false, 0x800B61ECu);   /* psq_l f30, 392(r1), 0, 0 */
label_800B61F0:;
    ppc_fp_available_inline(cpu, 0x800B61F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)384);   /* lfd f30,384(r1) */
label_800B61F4:;
    ppc_fp_available_inline(cpu, 0x800B61F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)376, false, 0u, false, 0x800B61F4u);   /* psq_l f29, 376(r1), 0, 0 */
label_800B61F8:;
    ppc_fp_available_inline(cpu, 0x800B61F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)368);   /* lfd f29,368(r1) */
label_800B61FC:;
    ppc_fp_available_inline(cpu, 0x800B61FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)360, false, 0u, false, 0x800B61FCu);   /* psq_l f28, 360(r1), 0, 0 */
label_800B6200:;
    ppc_fp_available_inline(cpu, 0x800B6200);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)352);   /* lfd f28,352(r1) */
label_800B6204:;
    cpu->lr = 0x800B6208u;   /* continuation of the call at 800B6204 */
    return 0x80695EE0u;
label_800B64DC:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
label_800B64E0:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800B64E4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
label_800B64E8:;
    cpu->gpr[11] = cpu->gpr[1] + 32u;   /* addi r11,r1,32 */
label_800B64EC:;
    cpu->lr = 0x800B64F0u;   /* continuation of the call at 800B64EC */
    return 0x80695EA8u;
}

u32 tls_native_fn_800B6104(CPUState* cpu) {
    goto label_800B6104;   /* the region is a graph: enter at the row's pc */
label_800B6104:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B6108:;
    goto label_800B61E0;   /* b 0x800B61E0 */
label_800B61E0:;
    cpu->gpr[11] = cpu->gpr[1] + 352u;   /* addi r11,r1,352 */
label_800B61E4:;
    ppc_fp_available_inline(cpu, 0x800B61E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)408, false, 0u, false, 0x800B61E4u);   /* psq_l f31, 408(r1), 0, 0 */
label_800B61E8:;
    ppc_fp_available_inline(cpu, 0x800B61E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)400);   /* lfd f31,400(r1) */
label_800B61EC:;
    ppc_fp_available_inline(cpu, 0x800B61EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)392, false, 0u, false, 0x800B61ECu);   /* psq_l f30, 392(r1), 0, 0 */
label_800B61F0:;
    ppc_fp_available_inline(cpu, 0x800B61F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)384);   /* lfd f30,384(r1) */
label_800B61F4:;
    ppc_fp_available_inline(cpu, 0x800B61F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)376, false, 0u, false, 0x800B61F4u);   /* psq_l f29, 376(r1), 0, 0 */
label_800B61F8:;
    ppc_fp_available_inline(cpu, 0x800B61F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)368);   /* lfd f29,368(r1) */
label_800B61FC:;
    ppc_fp_available_inline(cpu, 0x800B61FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)360, false, 0u, false, 0x800B61FCu);   /* psq_l f28, 360(r1), 0, 0 */
label_800B6200:;
    ppc_fp_available_inline(cpu, 0x800B6200);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)352);   /* lfd f28,352(r1) */
label_800B6204:;
    cpu->lr = 0x800B6208u;   /* continuation of the call at 800B6204 */
    return 0x80695EE0u;
}

u32 tls_native_fn_800B6160(CPUState* cpu) {
    goto label_800B6160;   /* the region is a graph: enter at the row's pc */
label_800B6160:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_800B6164:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)484);   /* lwz r0,484(r3) */
label_800B6168:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800B616C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800B6180;   /* 12, 2, 0x800B6180 */
label_800B6170:;
    cpu->gpr[4] = 0xFF010000u;   /* lis r4,-255 */
label_800B6174:;
    cpu->gpr[3] = cpu->gpr[23];   /* or r3, r23, r23 */
label_800B6178:;
    cpu->gpr[4] = cpu->gpr[4] + 4294967295u;   /* addi r4,r4,-1 */
label_800B617C:;
    cpu->lr = 0x800B6180u;   /* continuation of the call at 800B617C */
    return 0x8006FE08u;
label_800B6180:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800B6184:;
    goto label_800B61E0;   /* b 0x800B61E0 */
label_800B61E0:;
    cpu->gpr[11] = cpu->gpr[1] + 352u;   /* addi r11,r1,352 */
label_800B61E4:;
    ppc_fp_available_inline(cpu, 0x800B61E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)408, false, 0u, false, 0x800B61E4u);   /* psq_l f31, 408(r1), 0, 0 */
label_800B61E8:;
    ppc_fp_available_inline(cpu, 0x800B61E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)400);   /* lfd f31,400(r1) */
label_800B61EC:;
    ppc_fp_available_inline(cpu, 0x800B61EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)392, false, 0u, false, 0x800B61ECu);   /* psq_l f30, 392(r1), 0, 0 */
label_800B61F0:;
    ppc_fp_available_inline(cpu, 0x800B61F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)384);   /* lfd f30,384(r1) */
label_800B61F4:;
    ppc_fp_available_inline(cpu, 0x800B61F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)376, false, 0u, false, 0x800B61F4u);   /* psq_l f29, 376(r1), 0, 0 */
label_800B61F8:;
    ppc_fp_available_inline(cpu, 0x800B61F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)368);   /* lfd f29,368(r1) */
label_800B61FC:;
    ppc_fp_available_inline(cpu, 0x800B61FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)360, false, 0u, false, 0x800B61FCu);   /* psq_l f28, 360(r1), 0, 0 */
label_800B6200:;
    ppc_fp_available_inline(cpu, 0x800B6200);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)352);   /* lfd f28,352(r1) */
label_800B6204:;
    cpu->lr = 0x800B6208u;   /* continuation of the call at 800B6204 */
    return 0x80695EE0u;
}

u32 tls_native_fn_800B6180(CPUState* cpu) {
    goto label_800B6180;   /* the region is a graph: enter at the row's pc */
label_800B6180:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800B6184:;
    goto label_800B61E0;   /* b 0x800B61E0 */
label_800B61E0:;
    cpu->gpr[11] = cpu->gpr[1] + 352u;   /* addi r11,r1,352 */
label_800B61E4:;
    ppc_fp_available_inline(cpu, 0x800B61E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)408, false, 0u, false, 0x800B61E4u);   /* psq_l f31, 408(r1), 0, 0 */
label_800B61E8:;
    ppc_fp_available_inline(cpu, 0x800B61E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)400);   /* lfd f31,400(r1) */
label_800B61EC:;
    ppc_fp_available_inline(cpu, 0x800B61EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)392, false, 0u, false, 0x800B61ECu);   /* psq_l f30, 392(r1), 0, 0 */
label_800B61F0:;
    ppc_fp_available_inline(cpu, 0x800B61F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)384);   /* lfd f30,384(r1) */
label_800B61F4:;
    ppc_fp_available_inline(cpu, 0x800B61F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)376, false, 0u, false, 0x800B61F4u);   /* psq_l f29, 376(r1), 0, 0 */
label_800B61F8:;
    ppc_fp_available_inline(cpu, 0x800B61F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)368);   /* lfd f29,368(r1) */
label_800B61FC:;
    ppc_fp_available_inline(cpu, 0x800B61FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)360, false, 0u, false, 0x800B61FCu);   /* psq_l f28, 360(r1), 0, 0 */
label_800B6200:;
    ppc_fp_available_inline(cpu, 0x800B6200);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)352);   /* lfd f28,352(r1) */
label_800B6204:;
    cpu->lr = 0x800B6208u;   /* continuation of the call at 800B6204 */
    return 0x80695EE0u;
}

u32 tls_native_fn_800B61BC(CPUState* cpu) {
    goto label_800B61BC;   /* the region is a graph: enter at the row's pc */
label_800B61BC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_800B61C0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)484);   /* lwz r0,484(r3) */
label_800B61C4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800B61C8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800B61DC;   /* 12, 2, 0x800B61DC */
label_800B61CC:;
    cpu->gpr[4] = 0xFF010000u;   /* lis r4,-255 */
label_800B61D0:;
    cpu->gpr[3] = cpu->gpr[23];   /* or r3, r23, r23 */
label_800B61D4:;
    cpu->gpr[4] = cpu->gpr[4] + 4294967040u;   /* addi r4,r4,-256 */
label_800B61D8:;
    cpu->lr = 0x800B61DCu;   /* continuation of the call at 800B61D8 */
    return 0x8006FE08u;
label_800B61DC:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B61E0:;
    cpu->gpr[11] = cpu->gpr[1] + 352u;   /* addi r11,r1,352 */
label_800B61E4:;
    ppc_fp_available_inline(cpu, 0x800B61E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)408, false, 0u, false, 0x800B61E4u);   /* psq_l f31, 408(r1), 0, 0 */
label_800B61E8:;
    ppc_fp_available_inline(cpu, 0x800B61E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)400);   /* lfd f31,400(r1) */
label_800B61EC:;
    ppc_fp_available_inline(cpu, 0x800B61EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)392, false, 0u, false, 0x800B61ECu);   /* psq_l f30, 392(r1), 0, 0 */
label_800B61F0:;
    ppc_fp_available_inline(cpu, 0x800B61F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)384);   /* lfd f30,384(r1) */
label_800B61F4:;
    ppc_fp_available_inline(cpu, 0x800B61F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)376, false, 0u, false, 0x800B61F4u);   /* psq_l f29, 376(r1), 0, 0 */
label_800B61F8:;
    ppc_fp_available_inline(cpu, 0x800B61F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)368);   /* lfd f29,368(r1) */
label_800B61FC:;
    ppc_fp_available_inline(cpu, 0x800B61FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)360, false, 0u, false, 0x800B61FCu);   /* psq_l f28, 360(r1), 0, 0 */
label_800B6200:;
    ppc_fp_available_inline(cpu, 0x800B6200);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)352);   /* lfd f28,352(r1) */
label_800B6204:;
    cpu->lr = 0x800B6208u;   /* continuation of the call at 800B6204 */
    return 0x80695EE0u;
}

u32 tls_native_fn_800B61DC(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[11] = cpu->gpr[1] + 352u;   /* addi r11,r1,352 */
    ppc_fp_available_inline(cpu, 0x800B61E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)408, false, 0u, false, 0x800B61E4u);   /* psq_l f31, 408(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800B61E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)400);   /* lfd f31,400(r1) */
    ppc_fp_available_inline(cpu, 0x800B61EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)392, false, 0u, false, 0x800B61ECu);   /* psq_l f30, 392(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800B61F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)384);   /* lfd f30,384(r1) */
    ppc_fp_available_inline(cpu, 0x800B61F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)376, false, 0u, false, 0x800B61F4u);   /* psq_l f29, 376(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800B61F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)368);   /* lfd f29,368(r1) */
    ppc_fp_available_inline(cpu, 0x800B61FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)360, false, 0u, false, 0x800B61FCu);   /* psq_l f28, 360(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800B6200);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)352);   /* lfd f28,352(r1) */
    cpu->lr = 0x800B6208u;
    return 0x80695EE0u;
}

u32 tls_native_fn_800B6208(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)420);   /* lwz r0,420(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 416u;   /* addi r1,r1,416 */
    return cpu->lr;   /* blr */
}
