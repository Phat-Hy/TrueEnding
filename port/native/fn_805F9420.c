/* Port of PSMTXMultVecArray (0x805F9420, mtx.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x805F9420  tls_native_fn_805F9420  pc  none  yield:0x805F946C   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_805F9420(CPUState* cpu) {
    goto label_805F9420;   /* the region is a graph: enter at the row's pc */
label_805F9420:;
    ppc_fp_available_inline(cpu, 0x805F9420);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 13u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x805F9420u);   /* psq_l f13, 0(r3), 0, 0 */
label_805F9424:;
    ppc_fp_available_inline(cpu, 0x805F9424);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 12u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x805F9424u);   /* psq_l f12, 16(r3), 0, 0 */
label_805F9428:;
    cpu->gpr[6] = cpu->gpr[6] + 4294967295u;   /* addi r6,r6,-1 */
label_805F942C:;
    ppc_fp_available_inline(cpu, 0x805F942C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 11u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x805F942Cu);   /* psq_l f11, 8(r3), 0, 0 */
label_805F9430:;
    ppc_fp_available_inline(cpu, 0x805F9430);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 ps0 = cpu->fpr[13]; f64 ps1 = cpu->fpr[12]; cpu->fpr[0] = ps0; cpu->ps1[0] = ps1; }   /* ps_merge00 f0, f13, f12 */
label_805F9434:;
    cpu->gpr[5] = cpu->gpr[5] + 4294967292u;   /* addi r5,r5,-4 */
label_805F9438:;
    ppc_fp_available_inline(cpu, 0x805F9438);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 10u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x805F9438u);   /* psq_l f10, 24(r3), 0, 0 */
label_805F943C:;
    ppc_fp_available_inline(cpu, 0x805F943C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 ps0 = cpu->ps1[13]; f64 ps1 = cpu->ps1[12]; cpu->fpr[1] = ps0; cpu->ps1[1] = ps1; }   /* ps_merge11 f1, f13, f12 */
label_805F9440:;
    cpu->ctr = cpu->gpr[6];   /* mtctr r6 */
label_805F9444:;
    ppc_fp_available_inline(cpu, 0x805F9444);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x805F9444u);   /* psq_l f4, 32(r3), 0, 0 */
label_805F9448:;
    ppc_fp_available_inline(cpu, 0x805F9448);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 ps0 = cpu->fpr[11]; f64 ps1 = cpu->fpr[10]; cpu->fpr[2] = ps0; cpu->ps1[2] = ps1; }   /* ps_merge00 f2, f11, f10 */
label_805F944C:;
    ppc_fp_available_inline(cpu, 0x805F944C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x805F944Cu);   /* psq_l f5, 40(r3), 0, 0 */
label_805F9450:;
    ppc_fp_available_inline(cpu, 0x805F9450);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 ps0 = cpu->ps1[11]; f64 ps1 = cpu->ps1[10]; cpu->fpr[3] = ps0; cpu->ps1[3] = ps1; }   /* ps_merge11 f3, f11, f10 */
label_805F9454:;
    ppc_fp_available_inline(cpu, 0x805F9454);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x805F9454u);   /* psq_l f6, 0(r4), 0, 0 */
label_805F9458:;
    ppc_fp_available_inline(cpu, 0x805F9458);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[4] + (u32)(s32)8; bool ok = ppc_psq_load_inline(cpu, 7u, ea, true, 0u, false, 0x805F9458u);
      if (ok) cpu->gpr[4] = ea; }   /* psq_lu f7, 8(r4), 1, 0 */
label_805F945C:;
    ppc_fp_available_inline(cpu, 0x805F945C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madds0(cpu, 8u, 0u, 6u, 3u);   /* ps_madds0 f8, f0, f6, f3 */
label_805F9460:;
    ppc_fp_available_inline(cpu, 0x805F9460);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 9u, 4u, 6u);   /* ps_mul f9, f4, f6 */
label_805F9464:;
    ppc_fp_available_inline(cpu, 0x805F9464);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madds1(cpu, 8u, 1u, 6u, 8u);   /* ps_madds1 f8, f1, f6, f8 */
label_805F9468:;
    ppc_fp_available_inline(cpu, 0x805F9468);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 10u, 5u, 7u, 9u, false, false);   /* ps_madd f10, f5, f7, f9 */
label_805F946C:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x805F946C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[4] + (u32)(s32)4; bool ok = ppc_psq_load_inline(cpu, 6u, ea, false, 0u, false, 0x805F946Cu);
      if (ok) cpu->gpr[4] = ea; }   /* psq_lu f6, 4(r4), 0, 0 */
label_805F9470:;
    ppc_fp_available_inline(cpu, 0x805F9470);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madds0(cpu, 12u, 2u, 7u, 8u);   /* ps_madds0 f12, f2, f7, f8 */
label_805F9474:;
    ppc_fp_available_inline(cpu, 0x805F9474);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[4] + (u32)(s32)8; bool ok = ppc_psq_load_inline(cpu, 7u, ea, true, 0u, false, 0x805F9474u);
      if (ok) cpu->gpr[4] = ea; }   /* psq_lu f7, 8(r4), 1, 0 */
label_805F9478:;
    ppc_fp_available_inline(cpu, 0x805F9478);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_sum0(cpu, 13u, 10u, 9u, 10u);   /* ps_sum0 f13, f10, f9, f10 */
label_805F947C:;
    ppc_fp_available_inline(cpu, 0x805F947C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madds0(cpu, 8u, 0u, 6u, 3u);   /* ps_madds0 f8, f0, f6, f3 */
label_805F9480:;
    ppc_fp_available_inline(cpu, 0x805F9480);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 9u, 4u, 6u);   /* ps_mul f9, f4, f6 */
label_805F9484:;
    ppc_fp_available_inline(cpu, 0x805F9484);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[5] + (u32)(s32)4; bool ok = ppc_psq_store_inline(cpu, 12u, ea, false, 0u, false, 0x805F9484u);
      if (ok) cpu->gpr[5] = ea; }   /* psq_stu f12, 4(r5), 0, 0 */
label_805F9488:;
    ppc_fp_available_inline(cpu, 0x805F9488);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madds1(cpu, 8u, 1u, 6u, 8u);   /* ps_madds1 f8, f1, f6, f8 */
label_805F948C:;
    ppc_fp_available_inline(cpu, 0x805F948C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[5] + (u32)(s32)8; bool ok = ppc_psq_store_inline(cpu, 13u, ea, true, 0u, false, 0x805F948Cu);
      if (ok) cpu->gpr[5] = ea; }   /* psq_stu f13, 8(r5), 1, 0 */
label_805F9490:;
    ppc_fp_available_inline(cpu, 0x805F9490);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madd_op(cpu, 10u, 5u, 7u, 9u, false, false);   /* ps_madd f10, f5, f7, f9 */
label_805F9494:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x805F946Cu;   /* loop yield: hand the head back */
        goto label_805F946C;
    }   /* 16, 0, 0x805F946C */
label_805F9498:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x805F9498);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madds0(cpu, 12u, 2u, 7u, 8u);   /* ps_madds0 f12, f2, f7, f8 */
label_805F949C:;
    ppc_fp_available_inline(cpu, 0x805F949C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_sum0(cpu, 13u, 10u, 9u, 10u);   /* ps_sum0 f13, f10, f9, f10 */
label_805F94A0:;
    ppc_fp_available_inline(cpu, 0x805F94A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[5] + (u32)(s32)4; bool ok = ppc_psq_store_inline(cpu, 12u, ea, false, 0u, false, 0x805F94A0u);
      if (ok) cpu->gpr[5] = ea; }   /* psq_stu f12, 4(r5), 0, 0 */
label_805F94A4:;
    ppc_fp_available_inline(cpu, 0x805F94A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[5] + (u32)(s32)8; bool ok = ppc_psq_store_inline(cpu, 13u, ea, true, 0u, false, 0x805F94A4u);
      if (ok) cpu->gpr[5] = ea; }   /* psq_stu f13, 8(r5), 1, 0 */
label_805F94A8:;
    return cpu->lr;   /* blr */
}
