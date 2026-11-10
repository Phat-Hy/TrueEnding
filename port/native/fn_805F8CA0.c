/* Port of PSMTXInverse (0x805F8CA0, recomp/native/805F8CA0_PSMTXInverse.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x805F8CA0  tls_native_fn_805F8CA0  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_805F8CA0(CPUState* cpu) {
    goto label_805F8CA0;   /* the region is a graph: enter at the row's pc */
label_805F8CA0:;
    ppc_fp_available_inline(cpu, 0x805F8CA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)0, true, 0u, false, 0x805F8CA0u);   /* psq_l f0, 0(r3), 1, 0 */
label_805F8CA4:;
    ppc_fp_available_inline(cpu, 0x805F8CA4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)4, false, 0u, false, 0x805F8CA4u);   /* psq_l f1, 4(r3), 0, 0 */
label_805F8CA8:;
    ppc_fp_available_inline(cpu, 0x805F8CA8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)16, true, 0u, false, 0x805F8CA8u);   /* psq_l f2, 16(r3), 1, 0 */
label_805F8CAC:;
    ppc_fp_available_inline(cpu, 0x805F8CAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 ps0 = cpu->ps1[1]; f64 ps1 = cpu->fpr[0]; cpu->fpr[6] = ps0; cpu->ps1[6] = ps1; }   /* ps_merge10 f6, f1, f0 */
label_805F8CB0:;
    ppc_fp_available_inline(cpu, 0x805F8CB0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)20, false, 0u, false, 0x805F8CB0u);   /* psq_l f3, 20(r3), 0, 0 */
label_805F8CB4:;
    ppc_fp_available_inline(cpu, 0x805F8CB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)32, true, 0u, false, 0x805F8CB4u);   /* psq_l f4, 32(r3), 1, 0 */
label_805F8CB8:;
    ppc_fp_available_inline(cpu, 0x805F8CB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 ps0 = cpu->ps1[3]; f64 ps1 = cpu->fpr[2]; cpu->fpr[7] = ps0; cpu->ps1[7] = ps1; }   /* ps_merge10 f7, f3, f2 */
label_805F8CBC:;
    ppc_fp_available_inline(cpu, 0x805F8CBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)36, false, 0u, false, 0x805F8CBCu);   /* psq_l f5, 36(r3), 0, 0 */
label_805F8CC0:;
    ppc_fp_available_inline(cpu, 0x805F8CC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 11u, 3u, 6u);   /* ps_mul f11, f3, f6 */
label_805F8CC4:;
    ppc_fp_available_inline(cpu, 0x805F8CC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 ps0 = cpu->ps1[5]; f64 ps1 = cpu->fpr[4]; cpu->fpr[8] = ps0; cpu->ps1[8] = ps1; }   /* ps_merge10 f8, f5, f4 */
label_805F8CC8:;
    ppc_fp_available_inline(cpu, 0x805F8CC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 13u, 5u, 7u);   /* ps_mul f13, f5, f7 */
label_805F8CCC:;
    ppc_fp_available_inline(cpu, 0x805F8CCC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 11u, 1u, 7u, 11u, true, false);   /* ps_msub f11, f1, f7, f11 */
label_805F8CD0:;
    ppc_fp_available_inline(cpu, 0x805F8CD0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 12u, 1u, 8u);   /* ps_mul f12, f1, f8 */
label_805F8CD4:;
    ppc_fp_available_inline(cpu, 0x805F8CD4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 13u, 3u, 8u, 13u, true, false);   /* ps_msub f13, f3, f8, f13 */
label_805F8CD8:;
    ppc_fp_available_inline(cpu, 0x805F8CD8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 10u, 3u, 4u);   /* ps_mul f10, f3, f4 */
label_805F8CDC:;
    ppc_fp_available_inline(cpu, 0x805F8CDC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 12u, 5u, 6u, 12u, true, false);   /* ps_msub f12, f5, f6, f12 */
label_805F8CE0:;
    ppc_fp_available_inline(cpu, 0x805F8CE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 7u, 0u, 13u);   /* ps_mul f7, f0, f13 */
label_805F8CE4:;
    ppc_fp_available_inline(cpu, 0x805F8CE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 9u, 0u, 5u);   /* ps_mul f9, f0, f5 */
label_805F8CE8:;
    ppc_fp_available_inline(cpu, 0x805F8CE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 8u, 1u, 2u);   /* ps_mul f8, f1, f2 */
label_805F8CEC:;
    ppc_fp_available_inline(cpu, 0x805F8CEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 7u, 2u, 12u, 7u, false, false);   /* ps_madd f7, f2, f12, f7 */
label_805F8CF0:;
    ppc_fp_available_inline(cpu, 0x805F8CF0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_sub_op(cpu, 6u, 6u, 6u);   /* ps_sub f6, f6, f6 */
label_805F8CF4:;
    ppc_fp_available_inline(cpu, 0x805F8CF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 10u, 2u, 5u, 10u, true, false);   /* ps_msub f10, f2, f5, f10 */
label_805F8CF8:;
    ppc_fp_available_inline(cpu, 0x805F8CF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 7u, 4u, 11u, 7u, false, false);   /* ps_madd f7, f4, f11, f7 */
label_805F8CFC:;
    ppc_fp_available_inline(cpu, 0x805F8CFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 9u, 1u, 4u, 9u, true, false);   /* ps_msub f9, f1, f4, f9 */
label_805F8D00:;
    ppc_fp_available_inline(cpu, 0x805F8D00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 8u, 0u, 3u, 8u, true, false);   /* ps_msub f8, f0, f3, f8 */
label_805F8D04:;
    ppc_fp_available_inline(cpu, 0x805F8D04);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[7], cpu->fpr[6], true);   /* ps_cmpo0 cr0, f7, f6 */
label_805F8D08:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_805F8D14;   /* 4, 2, 0x805F8D14 */
label_805F8D0C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_805F8D10:;
    return cpu->lr;   /* blr */
label_805F8D14:;
    ppc_fp_available_inline(cpu, 0x805F8D14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fres(cpu, cpu->fpr[7], &r)) cpu->fpr[0] = cpu->ps1[0] = r; }   /* fres f0, f7 */
label_805F8D18:;
    ppc_fp_available_inline(cpu, 0x805F8D18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_add_op(cpu, 6u, 0u, 0u);   /* ps_add f6, f0, f0 */
label_805F8D1C:;
    ppc_fp_available_inline(cpu, 0x805F8D1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 5u, 7u, 0u);   /* ps_mul f5, f7, f0 */
label_805F8D20:;
    ppc_fp_available_inline(cpu, 0x805F8D20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 0u, 0u, 5u, 6u, true, true);   /* ps_nmsub f0, f0, f5, f6 */
label_805F8D24:;
    ppc_fp_available_inline(cpu, 0x805F8D24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lfs f1,12(r3) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_805F8D28:;
    ppc_fp_available_inline(cpu, 0x805F8D28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_muls0(cpu, 13u, 13u, 0u);   /* ps_muls0 f13, f13, f0 */
label_805F8D2C:;
    ppc_fp_available_inline(cpu, 0x805F8D2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)28);   /* lfs f2,28(r3) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_805F8D30:;
    ppc_fp_available_inline(cpu, 0x805F8D30);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_muls0(cpu, 12u, 12u, 0u);   /* ps_muls0 f12, f12, f0 */
label_805F8D34:;
    ppc_fp_available_inline(cpu, 0x805F8D34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)44);   /* lfs f3,44(r3) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_805F8D38:;
    ppc_fp_available_inline(cpu, 0x805F8D38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_muls0(cpu, 11u, 11u, 0u);   /* ps_muls0 f11, f11, f0 */
label_805F8D3C:;
    ppc_fp_available_inline(cpu, 0x805F8D3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 ps0 = cpu->fpr[13]; f64 ps1 = cpu->fpr[12]; cpu->fpr[5] = ps0; cpu->ps1[5] = ps1; }   /* ps_merge00 f5, f13, f12 */
label_805F8D40:;
    ppc_fp_available_inline(cpu, 0x805F8D40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 ps0 = cpu->ps1[13]; f64 ps1 = cpu->ps1[12]; cpu->fpr[4] = ps0; cpu->ps1[4] = ps1; }   /* ps_merge11 f4, f13, f12 */
label_805F8D44:;
    ppc_fp_available_inline(cpu, 0x805F8D44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 6u, 13u, 1u);   /* ps_mul f6, f13, f1 */
label_805F8D48:;
    ppc_fp_available_inline(cpu, 0x805F8D48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x805F8D48u);   /* psq_st f5, 0(r4), 0, 0 */
label_805F8D4C:;
    ppc_fp_available_inline(cpu, 0x805F8D4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x805F8D4Cu);   /* psq_st f4, 16(r4), 0, 0 */
label_805F8D50:;
    ppc_fp_available_inline(cpu, 0x805F8D50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_muls0(cpu, 10u, 10u, 0u);   /* ps_muls0 f10, f10, f0 */
label_805F8D54:;
    ppc_fp_available_inline(cpu, 0x805F8D54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_muls0(cpu, 9u, 9u, 0u);   /* ps_muls0 f9, f9, f0 */
label_805F8D58:;
    ppc_fp_available_inline(cpu, 0x805F8D58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 6u, 12u, 2u, 6u, false, false);   /* ps_madd f6, f12, f2, f6 */
label_805F8D5C:;
    ppc_fp_available_inline(cpu, 0x805F8D5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 10u, cpu->gpr[4] + (u32)(s32)32, true, 0u, false, 0x805F8D5Cu);   /* psq_st f10, 32(r4), 1, 0 */
label_805F8D60:;
    ppc_fp_available_inline(cpu, 0x805F8D60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_muls0(cpu, 8u, 8u, 0u);   /* ps_muls0 f8, f8, f0 */
label_805F8D64:;
    ppc_fp_available_inline(cpu, 0x805F8D64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 6u, 11u, 3u, 6u, false, true);   /* ps_nmadd f6, f11, f3, f6 */
label_805F8D68:;
    ppc_fp_available_inline(cpu, 0x805F8D68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 9u, cpu->gpr[4] + (u32)(s32)36, true, 0u, false, 0x805F8D68u);   /* psq_st f9, 36(r4), 1, 0 */
label_805F8D6C:;
    ppc_fp_available_inline(cpu, 0x805F8D6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 7u, 10u, 1u);   /* ps_mul f7, f10, f1 */
label_805F8D70:;
    ppc_fp_available_inline(cpu, 0x805F8D70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 ps0 = cpu->fpr[11]; f64 ps1 = cpu->fpr[6]; cpu->fpr[5] = ps0; cpu->ps1[5] = ps1; }   /* ps_merge00 f5, f11, f6 */
label_805F8D74:;
    ppc_fp_available_inline(cpu, 0x805F8D74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 8u, cpu->gpr[4] + (u32)(s32)40, true, 0u, false, 0x805F8D74u);   /* psq_st f8, 40(r4), 1, 0 */
label_805F8D78:;
    ppc_fp_available_inline(cpu, 0x805F8D78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 7u, 9u, 2u, 7u, false, false);   /* ps_madd f7, f9, f2, f7 */
label_805F8D7C:;
    ppc_fp_available_inline(cpu, 0x805F8D7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 ps0 = cpu->ps1[11]; f64 ps1 = cpu->ps1[6]; cpu->fpr[4] = ps0; cpu->ps1[4] = ps1; }   /* ps_merge11 f4, f11, f6 */
label_805F8D80:;
    ppc_fp_available_inline(cpu, 0x805F8D80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x805F8D80u);   /* psq_st f5, 8(r4), 0, 0 */
label_805F8D84:;
    ppc_fp_available_inline(cpu, 0x805F8D84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 7u, 8u, 3u, 7u, false, true);   /* ps_nmadd f7, f8, f3, f7 */
label_805F8D88:;
    ppc_fp_available_inline(cpu, 0x805F8D88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x805F8D88u);   /* psq_st f4, 24(r4), 0, 0 */
label_805F8D8C:;
    ppc_fp_available_inline(cpu, 0x805F8D8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 7u, cpu->gpr[4] + (u32)(s32)44, true, 0u, false, 0x805F8D8Cu);   /* psq_st f7, 44(r4), 1, 0 */
label_805F8D90:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_805F8D94:;
    return cpu->lr;   /* blr */
}
