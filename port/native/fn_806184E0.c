/* Port of fn_806184E0 (0x806184E0, recomp/native/806184E0_fn_806184E0.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x806184E0  tls_native_fn_806184E0  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_806184E0(CPUState* cpu) {
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r6,376(r2) */
    cpu->gpr[3] = 0x00050000u;   /* lis r3,5 */
    ppc_fp_available_inline(cpu, 0x806184E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)600);   /* lfs f7,600(r2) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = 0xCC010000u;   /* lis r4,-13311 */
    ppc_fp_available_inline(cpu, 0x806184F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)1360);   /* lfs f1,1360(r6) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = 16u;   /* li r5,16 */
    ppc_fp_available_inline(cpu, 0x806184F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)1356);   /* lfs f2,1356(r6) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[0] = cpu->gpr[3] + 4122u;   /* addi r0,r3,4122 */
    ppc_fp_available_inline(cpu, 0x80618500);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[1]) ^ 0x8000000000000000ull);   /* fneg f0, f1 */
    ppc_fp_available_inline(cpu, 0x80618504);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)1348);   /* lfs f6,1348(r6) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x80618508);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 8u, 2u, 7u);   /* fmuls f8, f2, f7 */
    ppc_fp_available_inline(cpu, 0x8061850C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)1352);   /* lfs f4,1352(r6) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x80618510);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 5u, 1u, 7u);   /* fmuls f5, f1, f7 */
    ppc_fp_available_inline(cpu, 0x80618514);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)1364);   /* lfs f3,1364(r6) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x80618518);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)1376);   /* lfs f2,1376(r6) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8061851C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 7u, 0u, 7u);   /* fmuls f7, f0, f7 */
    ppc_fp_available_inline(cpu, 0x80618520);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)1368);   /* lfs f1,1368(r6) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x80618524);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)1372);   /* lfs f0,1372(r6) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x80618528);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 9u, 3u, 2u);   /* fmuls f9, f3, f2 */
    ppc_fp_available_inline(cpu, 0x8061852C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 10u, 1u, 2u);   /* fmuls f10, f1, f2 */
    ppc_fp_available_inline(cpu, 0x80618530);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)604);   /* lfs f2,604(r2) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    mem_write8(cpu, cpu->gpr[4] + (u32)(s32)-32768, (u8)cpu->gpr[5]);   /* stb r5,-32768(r4) */
    ppc_fp_available_inline(cpu, 0x80618538);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 1u, 4u, 5u);   /* fadds f1, f4, f5 */
    ppc_fp_available_inline(cpu, 0x8061853C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 3u, 6u, 8u);   /* fadds f3, f6, f8 */
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r4) */
    ppc_fp_available_inline(cpu, 0x80618544);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 4u, 10u, 9u);   /* fsubs f4, f10, f9 */
    ppc_fp_available_inline(cpu, 0x80618548);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)-32768, (f32)cpu->fpr[8]);   /* stfs f8,-32768(r4) */
    ppc_fp_available_inline(cpu, 0x8061854C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 3u, 2u, 3u);   /* fadds f3, f2, f3 */
    ppc_fp_available_inline(cpu, 0x80618550);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 1u, 2u, 1u);   /* fadds f1, f2, f1 */
    ppc_fp_available_inline(cpu, 0x80618554);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)-32768, (f32)cpu->fpr[7]);   /* stfs f7,-32768(r4) */
    ppc_fp_available_inline(cpu, 0x80618558);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 10u, 0u);   /* fadds f0, f10, f0 */
    ppc_fp_available_inline(cpu, 0x8061855C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)-32768, (f32)cpu->fpr[4]);   /* stfs f4,-32768(r4) */
    ppc_fp_available_inline(cpu, 0x80618560);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)-32768, (f32)cpu->fpr[3]);   /* stfs f3,-32768(r4) */
    ppc_fp_available_inline(cpu, 0x80618564);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)-32768, (f32)cpu->fpr[1]);   /* stfs f1,-32768(r4) */
    ppc_fp_available_inline(cpu, 0x80618568);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)-32768, (f32)cpu->fpr[0]);   /* stfs f0,-32768(r4) */
    return cpu->lr;   /* blr */
}
