/* Port of fn_806180B0 (0x806180B0, str.c) - 2 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x806180B0  tls_native_fn_806180B0  pc  none   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x806181C0  tls_native_fn_806181C0  pc  none   # piece 1 (returns cpu->lr)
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

u32 tls_native_fn_806180B0(CPUState* cpu) {
    goto label_806180B0;   /* the region is a graph: enter at the row's pc */
label_806180B0:;
    ppc_fp_available_inline(cpu, 0x806180B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lfs f5,0(r3) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_806180B4:;
    ppc_fp_available_inline(cpu, 0x806180B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lfs f4,4(r3) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_806180B8:;
    ppc_fp_available_inline(cpu, 0x806180B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lfs f0,16(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_806180BC:;
    ppc_fp_available_inline(cpu, 0x806180BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 12u, 5u, 1u);   /* fmuls f12, f5, f1 */
label_806180C0:;
    ppc_fp_available_inline(cpu, 0x806180C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)20);   /* lfs f5,20(r3) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_806180C4:;
    ppc_fp_available_inline(cpu, 0x806180C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 7u, 4u, 2u);   /* fmuls f7, f4, f2 */
label_806180C8:;
    ppc_fp_available_inline(cpu, 0x806180C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 9u, 0u, 1u);   /* fmuls f9, f0, f1 */
label_806180CC:;
    ppc_fp_available_inline(cpu, 0x806180CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)32);   /* lfs f4,32(r3) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_806180D0:;
    ppc_fp_available_inline(cpu, 0x806180D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 8u, 5u, 2u);   /* fmuls f8, f5, f2 */
label_806180D4:;
    ppc_fp_available_inline(cpu, 0x806180D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 5u, 4u, 1u);   /* fmuls f5, f4, f1 */
label_806180D8:;
    ppc_fp_available_inline(cpu, 0x806180D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)36);   /* lfs f0,36(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_806180DC:;
    ppc_fp_available_inline(cpu, 0x806180DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lfs f11,8(r3) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
label_806180E0:;
    ppc_fp_available_inline(cpu, 0x806180E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 4u, 0u, 2u);   /* fmuls f4, f0, f2 */
label_806180E4:;
    ppc_fp_available_inline(cpu, 0x806180E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)24);   /* lfs f10,24(r3) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
label_806180E8:;
    ppc_fp_available_inline(cpu, 0x806180E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)40);   /* lfs f6,40(r3) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
label_806180EC:;
    ppc_fp_available_inline(cpu, 0x806180EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 13u, 11u, 3u);   /* fmuls f13, f11, f3 */
label_806180F0:;
    ppc_fp_available_inline(cpu, 0x806180F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lfs f11,12(r3) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
label_806180F4:;
    ppc_fp_available_inline(cpu, 0x806180F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 12u, 7u);   /* fadds f0, f12, f7 */
label_806180F8:;
    ppc_fp_available_inline(cpu, 0x806180F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 8u, 9u, 8u);   /* fadds f8, f9, f8 */
label_806180FC:;
    ppc_fp_available_inline(cpu, 0x806180FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)28);   /* lfs f7,28(r3) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_80618100:;
    ppc_fp_available_inline(cpu, 0x80618100);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 10u, 10u, 3u);   /* fmuls f10, f10, f3 */
label_80618104:;
    ppc_fp_available_inline(cpu, 0x80618104);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 9u, 13u, 0u);   /* fadds f9, f13, f0 */
label_80618108:;
    ppc_fp_available_inline(cpu, 0x80618108);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)44);   /* lfs f2,44(r3) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8061810C:;
    ppc_fp_available_inline(cpu, 0x8061810C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 6u, 6u, 3u);   /* fmuls f6, f6, f3 */
label_80618110:;
    ppc_fp_available_inline(cpu, 0x80618110);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 3u, 5u, 4u);   /* fadds f3, f5, f4 */
label_80618114:;
    ppc_fp_available_inline(cpu, 0x80618114);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)592);   /* lfs f1,592(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_80618118:;
    ppc_fp_available_inline(cpu, 0x80618118);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 4u, 10u, 8u);   /* fadds f4, f10, f8 */
label_8061811C:;
    ppc_fp_available_inline(cpu, 0x8061811C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lfs f0,0(r4) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80618120:;
    ppc_fp_available_inline(cpu, 0x80618120);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 9u, 11u, 9u);   /* fadds f9, f11, f9 */
label_80618124:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
label_80618128:;
    ppc_fp_available_inline(cpu, 0x80618128);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 8u, 7u, 4u);   /* fadds f8, f7, f4 */
label_8061812C:;
    ppc_fp_available_inline(cpu, 0x8061812C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 3u, 6u, 3u);   /* fadds f3, f6, f3 */
label_80618130:;
    ppc_fp_available_inline(cpu, 0x80618130);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)8, (f32)cpu->fpr[9]);   /* stfs f9,8(r1) */
label_80618134:;
    ppc_fp_available_inline(cpu, 0x80618134);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], false);   /* fcmpu cr0, f1, f0 */
label_80618138:;
    ppc_fp_available_inline(cpu, 0x80618138);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)12, (f32)cpu->fpr[8]);   /* stfs f8,12(r1) */
label_8061813C:;
    ppc_fp_available_inline(cpu, 0x8061813C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 7u, 2u, 3u);   /* fadds f7, f2, f3 */
label_80618140:;
    ppc_fp_available_inline(cpu, 0x80618140);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[7]);   /* stfs f7,16(r1) */
label_80618144:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80618190;   /* 4, 2, 0x80618190 */
label_80618148:;
    ppc_fp_available_inline(cpu, 0x80618148);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[7]) ^ 0x8000000000000000ull);   /* fneg f1, f7 */
label_8061814C:;
    ppc_fp_available_inline(cpu, 0x8061814C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)596);   /* lfs f0,596(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80618150:;
    ppc_fp_available_inline(cpu, 0x80618150);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lfs f6,4(r4) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
label_80618154:;
    ppc_fp_available_inline(cpu, 0x80618154);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lfs f5,8(r4) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80618158:;
    ppc_fp_available_inline(cpu, 0x80618158);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 0u, 0u, 1u);   /* fdivs f0, f0, f1 */
label_8061815C:;
    ppc_fp_available_inline(cpu, 0x8061815C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)12);   /* lfs f4,12(r4) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80618160:;
    ppc_fp_available_inline(cpu, 0x80618160);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)16);   /* lfs f3,16(r4) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80618164:;
    ppc_fp_available_inline(cpu, 0x80618164);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)20);   /* lfs f2,20(r4) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80618168:;
    ppc_fp_available_inline(cpu, 0x80618168);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)24);   /* lfs f1,24(r4) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8061816C:;
    ppc_fp_available_inline(cpu, 0x8061816C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 2u, 7u, 2u);   /* fmuls f2, f7, f2 */
label_80618170:;
    ppc_fp_available_inline(cpu, 0x80618170);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 6u, 9u, 6u);   /* fmuls f6, f9, f6 */
label_80618174:;
    ppc_fp_available_inline(cpu, 0x80618174);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 5u, 7u, 5u);   /* fmuls f5, f7, f5 */
label_80618178:;
    ppc_fp_available_inline(cpu, 0x80618178);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 7u, 3u);   /* fmuls f3, f7, f3 */
label_8061817C:;
    ppc_fp_available_inline(cpu, 0x8061817C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 4u, 8u, 4u);   /* fmuls f4, f8, f4 */
label_80618180:;
    ppc_fp_available_inline(cpu, 0x80618180);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 7u, 6u, 5u);   /* fadds f7, f6, f5 */
label_80618184:;
    ppc_fp_available_inline(cpu, 0x80618184);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 10u, 1u, 2u);   /* fadds f10, f1, f2 */
label_80618188:;
    ppc_fp_available_inline(cpu, 0x80618188);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 3u, 4u, 3u);   /* fadds f3, f4, f3 */
label_8061818C:;
    return 0x806181C4u;   /* b 0x806181C4 */
label_80618190:;
    ppc_fp_available_inline(cpu, 0x80618190);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lfs f2,4(r4) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80618194:;
    ppc_fp_available_inline(cpu, 0x80618194);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)12);   /* lfs f1,12(r4) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_80618198:;
    ppc_fp_available_inline(cpu, 0x80618198);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)20);   /* lfs f0,20(r4) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8061819C:;
    ppc_fp_available_inline(cpu, 0x8061819C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 6u, 9u, 2u);   /* fmuls f6, f9, f2 */
label_806181A0:;
    ppc_fp_available_inline(cpu, 0x806181A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 4u, 8u, 1u);   /* fmuls f4, f8, f1 */
label_806181A4:;
    ppc_fp_available_inline(cpu, 0x806181A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)16);   /* lfs f3,16(r4) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_806181A8:;
    ppc_fp_available_inline(cpu, 0x806181A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 2u, 7u, 0u);   /* fmuls f2, f7, f0 */
label_806181AC:;
    ppc_fp_available_inline(cpu, 0x806181AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lfs f5,8(r4) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_806181B0:;
    ppc_fp_available_inline(cpu, 0x806181B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)24);   /* lfs f1,24(r4) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_806181B4:;
    ppc_fp_available_inline(cpu, 0x806181B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 7u, 5u, 6u);   /* fadds f7, f5, f6 */
label_806181B8:;
    ppc_fp_available_inline(cpu, 0x806181B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 3u, 3u, 4u);   /* fadds f3, f3, f4 */
label_806181BC:;
    ppc_fp_available_inline(cpu, 0x806181BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)596);   /* lfs f0,596(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
}

u32 tls_native_fn_806181C0(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x806181C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 10u, 1u, 2u);   /* fadds f10, f1, f2 */
    ppc_fp_available_inline(cpu, 0x806181C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)8);   /* lfs f6,8(r5) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x806181C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[3]) ^ 0x8000000000000000ull);   /* fneg f1, f3 */
    ppc_fp_available_inline(cpu, 0x806181CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)12);   /* lfs f5,12(r5) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x806181D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 4u, 7u, 6u);   /* fmuls f4, f7, f6 */
    ppc_fp_available_inline(cpu, 0x806181D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)600);   /* lfs f9,600(r2) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x806181D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 1u, 5u);   /* fmuls f3, f1, f5 */
    ppc_fp_available_inline(cpu, 0x806181DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)20);   /* lfs f2,20(r5) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x806181E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)16);   /* lfs f1,16(r5) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x806181E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 8u, 6u, 9u);   /* fmuls f8, f6, f9 */
    ppc_fp_available_inline(cpu, 0x806181E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 7u, 4u, 9u);   /* fmuls f7, f4, f9 */
    ppc_fp_available_inline(cpu, 0x806181EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lfs f6,0(r5) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x806181F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 4u, 3u, 9u);   /* fmuls f4, f3, f9 */
    ppc_fp_available_inline(cpu, 0x806181F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)4);   /* lfs f3,4(r5) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x806181F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 1u, 2u, 1u);   /* fsubs f1, f2, f1 */
    ppc_fp_available_inline(cpu, 0x806181FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 7u, 0u, 7u);   /* fmuls f7, f0, f7 */
    ppc_fp_available_inline(cpu, 0x80618200);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 4u, 0u, 4u);   /* fmuls f4, f0, f4 */
    ppc_fp_available_inline(cpu, 0x80618204);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 10u, 1u);   /* fmuls f1, f10, f1 */
    ppc_fp_available_inline(cpu, 0x80618208);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 6u, 6u, 7u);   /* fadds f6, f6, f7 */
    ppc_fp_available_inline(cpu, 0x8061820C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 3u, 3u, 4u);   /* fadds f3, f3, f4 */
    ppc_fp_available_inline(cpu, 0x80618210);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 5u, 5u, 9u);   /* fmuls f5, f5, f9 */
    ppc_fp_available_inline(cpu, 0x80618214);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 1u);   /* fmuls f0, f0, f1 */
    ppc_fp_available_inline(cpu, 0x80618218);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 4u, 8u, 6u);   /* fadds f4, f8, f6 */
    ppc_fp_available_inline(cpu, 0x8061821C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 1u, 5u, 3u);   /* fadds f1, f5, f3 */
    ppc_fp_available_inline(cpu, 0x80618220);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[6] + (u32)(s32)0, (f32)cpu->fpr[4]);   /* stfs f4,0(r6) */
    ppc_fp_available_inline(cpu, 0x80618224);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 2u, 0u);   /* fadds f0, f2, f0 */
    ppc_fp_available_inline(cpu, 0x80618228);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[7] + (u32)(s32)0, (f32)cpu->fpr[1]);   /* stfs f1,0(r7) */
    ppc_fp_available_inline(cpu, 0x8061822C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[8] + (u32)(s32)0, (f32)cpu->fpr[0]);   /* stfs f0,0(r8) */
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
    return cpu->lr;   /* blr */
}
