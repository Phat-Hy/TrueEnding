/* Port of math_normalizeAngle (0x8072D210, math.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8072D210  tls_native_fn_8072D210  pc  none  yield:0x8072D230   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_8072D210(CPUState* cpu) {
    goto label_8072D210;   /* the region is a graph: enter at the row's pc */
label_8072D210:;
    ppc_fp_available_inline(cpu, 0x8072D210);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[1]) & 0x7FFFFFFFFFFFFFFFull);   /* fabs f0, f1 */
label_8072D214:;
    cpu->gpr[5] = 0x80770000u;   /* lis r5,-32649 */
label_8072D218:;
    ppc_fp_available_inline(cpu, 0x8072D218);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)3568);   /* lfs f2,3568(r2) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8072D21C:;
    cpu->gpr[5] = cpu->gpr[5] + 4294964360u;   /* addi r5,r5,-2936 */
label_8072D220:;
    ppc_fp_available_inline(cpu, 0x8072D220);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)0, true, 3u, false, 0x8072D220u);   /* psq_st f0, 0(r3), 1, 3 */
label_8072D224:;
    ppc_fp_available_inline(cpu, 0x8072D224);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[2], false);   /* fcmpu cr0, f0, f2 */
label_8072D228:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8072D240;   /* 4, 1, 0x8072D240 */
label_8072D22C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    /* nop */
label_8072D230:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8072D230);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 0u, 2u);   /* fsubs f0, f0, f2 */
label_8072D234:;
    ppc_fp_available_inline(cpu, 0x8072D234);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[2], false);   /* fcmpu cr0, f0, f2 */
label_8072D238:;
    if ((cpu->cr & 0x40000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8072D230u;   /* loop yield: hand the head back */
        goto label_8072D230;
    }   /* 12, 1, 0x8072D230 */
label_8072D23C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8072D23C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)0, true, 3u, false, 0x8072D23Cu);   /* psq_st f0, 0(r3), 1, 3 */
label_8072D240:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read16(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lhz r0,0(r3) */
label_8072D244:;
    ppc_fp_available_inline(cpu, 0x8072D244);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 4u, 2u, 2u);   /* fsubs f4, f2, f2 */
label_8072D248:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 4) & 0x00000FF0u;   /* rlwinm r0, r0, 4, 20, 27 */
label_8072D24C:;
    cpu->gpr[5] = cpu->gpr[5] + cpu->gpr[0];   /* add r5, r5, r0 */
label_8072D250:;
    ppc_fp_available_inline(cpu, 0x8072D250);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)0, true, 3u, false, 0x8072D250u);   /* psq_l f2, 0(r3), 1, 3 */
label_8072D254:;
    ppc_fp_available_inline(cpu, 0x8072D254);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x8072D254u);   /* psq_l f3, 0(r5), 0, 0 */
label_8072D258:;
    ppc_fp_available_inline(cpu, 0x8072D258);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[4], false);   /* fcmpu cr0, f1, f4 */
label_8072D25C:;
    ppc_fp_available_inline(cpu, 0x8072D25C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 2u, 0u, 2u);   /* fsubs f2, f0, f2 */
label_8072D260:;
    ppc_fp_available_inline(cpu, 0x8072D260);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[5] + (u32)(s32)8, false, 0u, false, 0x8072D260u);   /* psq_l f0, 8(r5), 0, 0 */
label_8072D264:;
    ppc_fp_available_inline(cpu, 0x8072D264);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madds0(cpu, 0u, 0u, 2u, 3u);   /* ps_madds0 f0, f0, f2, f3 */
label_8072D268:;
    ppc_fp_available_inline(cpu, 0x8072D268);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 ps0 = cpu->ps1[0]; f64 ps1 = cpu->fpr[0]; cpu->fpr[2] = ps0; cpu->ps1[2] = ps1; }   /* ps_merge10 f2, f0, f0 */
label_8072D26C:;
    ppc_fp_available_inline(cpu, 0x8072D26C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)0, true, 0u, false, 0x8072D26Cu);   /* psq_st f2, 0(r4), 1, 0 */
label_8072D270:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8072D278;   /* 4, 0, 0x8072D278 */
label_8072D274:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8072D274);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ps_from_bits(tls_ps_to_bits(cpu->fpr[0]) ^ 0x80000000u);   /* ps_neg f0, f0 */
    cpu->ps1[0] = tls_ps_from_bits(tls_ps_to_bits(cpu->ps1[0]) ^ 0x80000000u);   /* ps_neg writes the paired-single half too */
label_8072D278:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8072D278);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)0, true, 0u, false, 0x8072D278u);   /* psq_st f0, 0(r3), 1, 0 */
label_8072D27C:;
    return cpu->lr;   /* blr */
}
