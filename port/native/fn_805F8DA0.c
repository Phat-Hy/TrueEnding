/* Port of PSMTXInvXpose (0x805F8DA0, PSMTX.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x805F8DA0  tls_native_fn_805F8DA0  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_805F8DA0(CPUState* cpu) {
    goto label_805F8DA0;   /* the region is a graph: enter at the row's pc */
label_805F8DA0:;
    ppc_fp_available_inline(cpu, 0x805F8DA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)0, true, 0u, false, 0x805F8DA0u);   /* psq_l f0, 0(r3), 1, 0 */
label_805F8DA4:;
    ppc_fp_available_inline(cpu, 0x805F8DA4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)4, false, 0u, false, 0x805F8DA4u);   /* psq_l f1, 4(r3), 0, 0 */
label_805F8DA8:;
    ppc_fp_available_inline(cpu, 0x805F8DA8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)16, true, 0u, false, 0x805F8DA8u);   /* psq_l f2, 16(r3), 1, 0 */
label_805F8DAC:;
    ppc_fp_available_inline(cpu, 0x805F8DAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 ps0 = cpu->ps1[1]; f64 ps1 = cpu->fpr[0]; cpu->fpr[6] = ps0; cpu->ps1[6] = ps1; }   /* ps_merge10 f6, f1, f0 */
label_805F8DB0:;
    ppc_fp_available_inline(cpu, 0x805F8DB0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)20, false, 0u, false, 0x805F8DB0u);   /* psq_l f3, 20(r3), 0, 0 */
label_805F8DB4:;
    ppc_fp_available_inline(cpu, 0x805F8DB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)32, true, 0u, false, 0x805F8DB4u);   /* psq_l f4, 32(r3), 1, 0 */
label_805F8DB8:;
    ppc_fp_available_inline(cpu, 0x805F8DB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 ps0 = cpu->ps1[3]; f64 ps1 = cpu->fpr[2]; cpu->fpr[7] = ps0; cpu->ps1[7] = ps1; }   /* ps_merge10 f7, f3, f2 */
label_805F8DBC:;
    ppc_fp_available_inline(cpu, 0x805F8DBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)36, false, 0u, false, 0x805F8DBCu);   /* psq_l f5, 36(r3), 0, 0 */
label_805F8DC0:;
    ppc_fp_available_inline(cpu, 0x805F8DC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 11u, 3u, 6u);   /* ps_mul f11, f3, f6 */
label_805F8DC4:;
    ppc_fp_available_inline(cpu, 0x805F8DC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 ps0 = cpu->ps1[5]; f64 ps1 = cpu->fpr[4]; cpu->fpr[8] = ps0; cpu->ps1[8] = ps1; }   /* ps_merge10 f8, f5, f4 */
label_805F8DC8:;
    ppc_fp_available_inline(cpu, 0x805F8DC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 13u, 5u, 7u);   /* ps_mul f13, f5, f7 */
label_805F8DCC:;
    ppc_fp_available_inline(cpu, 0x805F8DCC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 11u, 1u, 7u, 11u, true, false);   /* ps_msub f11, f1, f7, f11 */
label_805F8DD0:;
    ppc_fp_available_inline(cpu, 0x805F8DD0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 12u, 1u, 8u);   /* ps_mul f12, f1, f8 */
label_805F8DD4:;
    ppc_fp_available_inline(cpu, 0x805F8DD4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 13u, 3u, 8u, 13u, true, false);   /* ps_msub f13, f3, f8, f13 */
label_805F8DD8:;
    ppc_fp_available_inline(cpu, 0x805F8DD8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 10u, 3u, 4u);   /* ps_mul f10, f3, f4 */
label_805F8DDC:;
    ppc_fp_available_inline(cpu, 0x805F8DDC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 12u, 5u, 6u, 12u, true, false);   /* ps_msub f12, f5, f6, f12 */
label_805F8DE0:;
    ppc_fp_available_inline(cpu, 0x805F8DE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 7u, 0u, 13u);   /* ps_mul f7, f0, f13 */
label_805F8DE4:;
    ppc_fp_available_inline(cpu, 0x805F8DE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 9u, 0u, 5u);   /* ps_mul f9, f0, f5 */
label_805F8DE8:;
    ppc_fp_available_inline(cpu, 0x805F8DE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 8u, 1u, 2u);   /* ps_mul f8, f1, f2 */
label_805F8DEC:;
    ppc_fp_available_inline(cpu, 0x805F8DEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 7u, 2u, 12u, 7u, false, false);   /* ps_madd f7, f2, f12, f7 */
label_805F8DF0:;
    ppc_fp_available_inline(cpu, 0x805F8DF0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_sub_op(cpu, 6u, 6u, 6u);   /* ps_sub f6, f6, f6 */
label_805F8DF4:;
    ppc_fp_available_inline(cpu, 0x805F8DF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 10u, 2u, 5u, 10u, true, false);   /* ps_msub f10, f2, f5, f10 */
label_805F8DF8:;
    ppc_fp_available_inline(cpu, 0x805F8DF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 7u, 4u, 11u, 7u, false, false);   /* ps_madd f7, f4, f11, f7 */
label_805F8DFC:;
    ppc_fp_available_inline(cpu, 0x805F8DFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 9u, 1u, 4u, 9u, true, false);   /* ps_msub f9, f1, f4, f9 */
label_805F8E00:;
    ppc_fp_available_inline(cpu, 0x805F8E00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 8u, 0u, 3u, 8u, true, false);   /* ps_msub f8, f0, f3, f8 */
label_805F8E04:;
    ppc_fp_available_inline(cpu, 0x805F8E04);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[7], cpu->fpr[6], true);   /* ps_cmpo0 cr0, f7, f6 */
label_805F8E08:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_805F8E14;   /* 4, 2, 0x805F8E14 */
label_805F8E0C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_805F8E10:;
    return cpu->lr;   /* blr */
label_805F8E14:;
    ppc_fp_available_inline(cpu, 0x805F8E14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fres(cpu, cpu->fpr[7], &r)) cpu->fpr[0] = cpu->ps1[0] = r; }   /* fres f0, f7 */
label_805F8E18:;
    ppc_fp_available_inline(cpu, 0x805F8E18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)12, true, 0u, false, 0x805F8E18u);   /* psq_st f6, 12(r4), 1, 0 */
label_805F8E1C:;
    ppc_fp_available_inline(cpu, 0x805F8E1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_add_op(cpu, 4u, 0u, 0u);   /* ps_add f4, f0, f0 */
label_805F8E20:;
    ppc_fp_available_inline(cpu, 0x805F8E20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 5u, 7u, 0u);   /* ps_mul f5, f7, f0 */
label_805F8E24:;
    ppc_fp_available_inline(cpu, 0x805F8E24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)28, true, 0u, false, 0x805F8E24u);   /* psq_st f6, 28(r4), 1, 0 */
label_805F8E28:;
    ppc_fp_available_inline(cpu, 0x805F8E28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 0u, 0u, 5u, 4u, true, true);   /* ps_nmsub f0, f0, f5, f4 */
label_805F8E2C:;
    ppc_fp_available_inline(cpu, 0x805F8E2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)44, true, 0u, false, 0x805F8E2Cu);   /* psq_st f6, 44(r4), 1, 0 */
label_805F8E30:;
    ppc_fp_available_inline(cpu, 0x805F8E30);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_muls0(cpu, 13u, 13u, 0u);   /* ps_muls0 f13, f13, f0 */
label_805F8E34:;
    ppc_fp_available_inline(cpu, 0x805F8E34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_muls0(cpu, 12u, 12u, 0u);   /* ps_muls0 f12, f12, f0 */
label_805F8E38:;
    ppc_fp_available_inline(cpu, 0x805F8E38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 13u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x805F8E38u);   /* psq_st f13, 0(r4), 0, 0 */
label_805F8E3C:;
    ppc_fp_available_inline(cpu, 0x805F8E3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_muls0(cpu, 11u, 11u, 0u);   /* ps_muls0 f11, f11, f0 */
label_805F8E40:;
    ppc_fp_available_inline(cpu, 0x805F8E40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 12u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x805F8E40u);   /* psq_st f12, 16(r4), 0, 0 */
label_805F8E44:;
    ppc_fp_available_inline(cpu, 0x805F8E44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_muls0(cpu, 10u, 10u, 0u);   /* ps_muls0 f10, f10, f0 */
label_805F8E48:;
    ppc_fp_available_inline(cpu, 0x805F8E48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 11u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x805F8E48u);   /* psq_st f11, 32(r4), 0, 0 */
label_805F8E4C:;
    ppc_fp_available_inline(cpu, 0x805F8E4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_muls0(cpu, 9u, 9u, 0u);   /* ps_muls0 f9, f9, f0 */
label_805F8E50:;
    ppc_fp_available_inline(cpu, 0x805F8E50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 10u, cpu->gpr[4] + (u32)(s32)8, true, 0u, false, 0x805F8E50u);   /* psq_st f10, 8(r4), 1, 0 */
label_805F8E54:;
    ppc_fp_available_inline(cpu, 0x805F8E54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_muls0(cpu, 8u, 8u, 0u);   /* ps_muls0 f8, f8, f0 */
label_805F8E58:;
    ppc_fp_available_inline(cpu, 0x805F8E58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 9u, cpu->gpr[4] + (u32)(s32)24, true, 0u, false, 0x805F8E58u);   /* psq_st f9, 24(r4), 1, 0 */
label_805F8E5C:;
    ppc_fp_available_inline(cpu, 0x805F8E5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 8u, cpu->gpr[4] + (u32)(s32)40, true, 0u, false, 0x805F8E5Cu);   /* psq_st f8, 40(r4), 1, 0 */
label_805F8E60:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_805F8E64:;
    return cpu->lr;   /* blr */
}
