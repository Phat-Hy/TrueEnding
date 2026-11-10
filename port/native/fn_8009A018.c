/* Port of fn_8009A018 (0x8009A018, recomp/native/8009A018_fn_8009A018.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8009A018  tls_native_fn_8009A018  pc  none  yield:0x8009A020   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_8009A018(CPUState* cpu) {
    goto label_8009A018;   /* the region is a graph: enter at the row's pc */
label_8009A018:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->ctr = cpu->gpr[6];   /* mtctr r6 */
label_8009A01C:;
    cpu->gpr[5] = cpu->gpr[5] + 4294967288u;   /* addi r5,r5,-8 */
label_8009A020:;
    cpu->downcount -= 59u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r7,4(r3) */
label_8009A024:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r8,12(r3) */
label_8009A028:;
    ppc_fp_available_inline(cpu, 0x8009A028);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lfs f0,8(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009A02C:;
    ppc_fp_available_inline(cpu, 0x8009A02C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lfs f1,16(r3) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8009A030:;
    cpu->gpr[7] = (u32)((s32)cpu->gpr[7] * 48);   /* mulli r7, r7, 48 */
label_8009A034:;
    cpu->gpr[8] = (u32)((s32)cpu->gpr[8] * 48);   /* mulli r8, r8, 48 */
label_8009A038:;
    ppc_fp_available_inline(cpu, 0x8009A038);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[7] + cpu->gpr[4]; bool ok = ppc_psq_load_inline(cpu, 2u, ea, false, 0u, true, 0x8009A038u);
      if (ok) cpu->gpr[7] = ea; }   /* psq_lux f2, r7, r4, 0, 0 */
label_8009A03C:;
    ppc_fp_available_inline(cpu, 0x8009A03C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[7] + (u32)(s32)8; bool ok = ppc_psq_load_inline(cpu, 3u, ea, false, 0u, false, 0x8009A03Cu);
      if (ok) cpu->gpr[7] = ea; }   /* psq_lu f3, 8(r7), 0, 0 */
label_8009A040:;
    ppc_fp_available_inline(cpu, 0x8009A040);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[7] + (u32)(s32)8; bool ok = ppc_psq_load_inline(cpu, 4u, ea, false, 0u, false, 0x8009A040u);
      if (ok) cpu->gpr[7] = ea; }   /* psq_lu f4, 8(r7), 0, 0 */
label_8009A044:;
    ppc_fp_available_inline(cpu, 0x8009A044);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[7] + (u32)(s32)8; bool ok = ppc_psq_load_inline(cpu, 5u, ea, false, 0u, false, 0x8009A044u);
      if (ok) cpu->gpr[7] = ea; }   /* psq_lu f5, 8(r7), 0, 0 */
label_8009A048:;
    ppc_fp_available_inline(cpu, 0x8009A048);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[7] + (u32)(s32)8; bool ok = ppc_psq_load_inline(cpu, 6u, ea, false, 0u, false, 0x8009A048u);
      if (ok) cpu->gpr[7] = ea; }   /* psq_lu f6, 8(r7), 0, 0 */
label_8009A04C:;
    ppc_fp_available_inline(cpu, 0x8009A04C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[7] + (u32)(s32)8; bool ok = ppc_psq_load_inline(cpu, 7u, ea, false, 0u, false, 0x8009A04Cu);
      if (ok) cpu->gpr[7] = ea; }   /* psq_lu f7, 8(r7), 0, 0 */
label_8009A050:;
    ppc_fp_available_inline(cpu, 0x8009A050);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[8] + cpu->gpr[4]; bool ok = ppc_psq_load_inline(cpu, 8u, ea, false, 0u, true, 0x8009A050u);
      if (ok) cpu->gpr[8] = ea; }   /* psq_lux f8, r8, r4, 0, 0 */
label_8009A054:;
    ppc_fp_available_inline(cpu, 0x8009A054);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[8] + (u32)(s32)8; bool ok = ppc_psq_load_inline(cpu, 9u, ea, false, 0u, false, 0x8009A054u);
      if (ok) cpu->gpr[8] = ea; }   /* psq_lu f9, 8(r8), 0, 0 */
label_8009A058:;
    ppc_fp_available_inline(cpu, 0x8009A058);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[8] + (u32)(s32)8; bool ok = ppc_psq_load_inline(cpu, 10u, ea, false, 0u, false, 0x8009A058u);
      if (ok) cpu->gpr[8] = ea; }   /* psq_lu f10, 8(r8), 0, 0 */
label_8009A05C:;
    ppc_fp_available_inline(cpu, 0x8009A05C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[8] + (u32)(s32)8; bool ok = ppc_psq_load_inline(cpu, 11u, ea, false, 0u, false, 0x8009A05Cu);
      if (ok) cpu->gpr[8] = ea; }   /* psq_lu f11, 8(r8), 0, 0 */
label_8009A060:;
    ppc_fp_available_inline(cpu, 0x8009A060);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[8] + (u32)(s32)8; bool ok = ppc_psq_load_inline(cpu, 12u, ea, false, 0u, false, 0x8009A060u);
      if (ok) cpu->gpr[8] = ea; }   /* psq_lu f12, 8(r8), 0, 0 */
label_8009A064:;
    ppc_fp_available_inline(cpu, 0x8009A064);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[8] + (u32)(s32)8; bool ok = ppc_psq_load_inline(cpu, 13u, ea, false, 0u, false, 0x8009A064u);
      if (ok) cpu->gpr[8] = ea; }   /* psq_lu f13, 8(r8), 0, 0 */
label_8009A068:;
    ppc_fp_available_inline(cpu, 0x8009A068);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_muls0(cpu, 2u, 2u, 0u);   /* ps_muls0 f2, f2, f0 */
label_8009A06C:;
    ppc_fp_available_inline(cpu, 0x8009A06C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_muls0(cpu, 3u, 3u, 0u);   /* ps_muls0 f3, f3, f0 */
label_8009A070:;
    ppc_fp_available_inline(cpu, 0x8009A070);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_muls0(cpu, 4u, 4u, 0u);   /* ps_muls0 f4, f4, f0 */
label_8009A074:;
    ppc_fp_available_inline(cpu, 0x8009A074);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_muls0(cpu, 5u, 5u, 0u);   /* ps_muls0 f5, f5, f0 */
label_8009A078:;
    ppc_fp_available_inline(cpu, 0x8009A078);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_muls0(cpu, 6u, 6u, 0u);   /* ps_muls0 f6, f6, f0 */
label_8009A07C:;
    ppc_fp_available_inline(cpu, 0x8009A07C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_muls0(cpu, 7u, 7u, 0u);   /* ps_muls0 f7, f7, f0 */
label_8009A080:;
    ppc_fp_available_inline(cpu, 0x8009A080);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madds0(cpu, 2u, 8u, 1u, 2u);   /* ps_madds0 f2, f8, f1, f2 */
label_8009A084:;
    ppc_fp_available_inline(cpu, 0x8009A084);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madds0(cpu, 3u, 9u, 1u, 3u);   /* ps_madds0 f3, f9, f1, f3 */
label_8009A088:;
    ppc_fp_available_inline(cpu, 0x8009A088);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madds0(cpu, 4u, 10u, 1u, 4u);   /* ps_madds0 f4, f10, f1, f4 */
label_8009A08C:;
    ppc_fp_available_inline(cpu, 0x8009A08C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madds0(cpu, 5u, 11u, 1u, 5u);   /* ps_madds0 f5, f11, f1, f5 */
label_8009A090:;
    ppc_fp_available_inline(cpu, 0x8009A090);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madds0(cpu, 6u, 12u, 1u, 6u);   /* ps_madds0 f6, f12, f1, f6 */
label_8009A094:;
    ppc_fp_available_inline(cpu, 0x8009A094);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madds0(cpu, 7u, 13u, 1u, 7u);   /* ps_madds0 f7, f13, f1, f7 */
label_8009A098:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)20);   /* lwz r8,20(r3) */
label_8009A09C:;
    ppc_fp_available_inline(cpu, 0x8009A09C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)24);   /* lfs f1,24(r3) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8009A0A0:;
    cpu->gpr[8] = (u32)((s32)cpu->gpr[8] * 48);   /* mulli r8, r8, 48 */
label_8009A0A4:;
    ppc_fp_available_inline(cpu, 0x8009A0A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[8] + cpu->gpr[4]; bool ok = ppc_psq_load_inline(cpu, 8u, ea, false, 0u, true, 0x8009A0A4u);
      if (ok) cpu->gpr[8] = ea; }   /* psq_lux f8, r8, r4, 0, 0 */
label_8009A0A8:;
    ppc_fp_available_inline(cpu, 0x8009A0A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[8] + (u32)(s32)8; bool ok = ppc_psq_load_inline(cpu, 9u, ea, false, 0u, false, 0x8009A0A8u);
      if (ok) cpu->gpr[8] = ea; }   /* psq_lu f9, 8(r8), 0, 0 */
label_8009A0AC:;
    ppc_fp_available_inline(cpu, 0x8009A0AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[8] + (u32)(s32)8; bool ok = ppc_psq_load_inline(cpu, 10u, ea, false, 0u, false, 0x8009A0ACu);
      if (ok) cpu->gpr[8] = ea; }   /* psq_lu f10, 8(r8), 0, 0 */
label_8009A0B0:;
    ppc_fp_available_inline(cpu, 0x8009A0B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[8] + (u32)(s32)8; bool ok = ppc_psq_load_inline(cpu, 11u, ea, false, 0u, false, 0x8009A0B0u);
      if (ok) cpu->gpr[8] = ea; }   /* psq_lu f11, 8(r8), 0, 0 */
label_8009A0B4:;
    ppc_fp_available_inline(cpu, 0x8009A0B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[8] + (u32)(s32)8; bool ok = ppc_psq_load_inline(cpu, 12u, ea, false, 0u, false, 0x8009A0B4u);
      if (ok) cpu->gpr[8] = ea; }   /* psq_lu f12, 8(r8), 0, 0 */
label_8009A0B8:;
    ppc_fp_available_inline(cpu, 0x8009A0B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[8] + (u32)(s32)8; bool ok = ppc_psq_load_inline(cpu, 13u, ea, false, 0u, false, 0x8009A0B8u);
      if (ok) cpu->gpr[8] = ea; }   /* psq_lu f13, 8(r8), 0, 0 */
label_8009A0BC:;
    ppc_fp_available_inline(cpu, 0x8009A0BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madds0(cpu, 2u, 8u, 1u, 2u);   /* ps_madds0 f2, f8, f1, f2 */
label_8009A0C0:;
    ppc_fp_available_inline(cpu, 0x8009A0C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madds0(cpu, 3u, 9u, 1u, 3u);   /* ps_madds0 f3, f9, f1, f3 */
label_8009A0C4:;
    ppc_fp_available_inline(cpu, 0x8009A0C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madds0(cpu, 4u, 10u, 1u, 4u);   /* ps_madds0 f4, f10, f1, f4 */
label_8009A0C8:;
    ppc_fp_available_inline(cpu, 0x8009A0C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madds0(cpu, 5u, 11u, 1u, 5u);   /* ps_madds0 f5, f11, f1, f5 */
label_8009A0CC:;
    ppc_fp_available_inline(cpu, 0x8009A0CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madds0(cpu, 6u, 12u, 1u, 6u);   /* ps_madds0 f6, f12, f1, f6 */
label_8009A0D0:;
    ppc_fp_available_inline(cpu, 0x8009A0D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_madds0(cpu, 7u, 13u, 1u, 7u);   /* ps_madds0 f7, f13, f1, f7 */
label_8009A0D4:;
    ppc_fp_available_inline(cpu, 0x8009A0D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[5] + (u32)(s32)8; bool ok = ppc_psq_store_inline(cpu, 2u, ea, false, 0u, false, 0x8009A0D4u);
      if (ok) cpu->gpr[5] = ea; }   /* psq_stu f2, 8(r5), 0, 0 */
label_8009A0D8:;
    ppc_fp_available_inline(cpu, 0x8009A0D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[5] + (u32)(s32)8; bool ok = ppc_psq_store_inline(cpu, 3u, ea, false, 0u, false, 0x8009A0D8u);
      if (ok) cpu->gpr[5] = ea; }   /* psq_stu f3, 8(r5), 0, 0 */
label_8009A0DC:;
    ppc_fp_available_inline(cpu, 0x8009A0DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[5] + (u32)(s32)8; bool ok = ppc_psq_store_inline(cpu, 4u, ea, false, 0u, false, 0x8009A0DCu);
      if (ok) cpu->gpr[5] = ea; }   /* psq_stu f4, 8(r5), 0, 0 */
label_8009A0E0:;
    ppc_fp_available_inline(cpu, 0x8009A0E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[5] + (u32)(s32)8; bool ok = ppc_psq_store_inline(cpu, 5u, ea, false, 0u, false, 0x8009A0E0u);
      if (ok) cpu->gpr[5] = ea; }   /* psq_stu f5, 8(r5), 0, 0 */
label_8009A0E4:;
    ppc_fp_available_inline(cpu, 0x8009A0E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[5] + (u32)(s32)8; bool ok = ppc_psq_store_inline(cpu, 6u, ea, false, 0u, false, 0x8009A0E4u);
      if (ok) cpu->gpr[5] = ea; }   /* psq_stu f6, 8(r5), 0, 0 */
label_8009A0E8:;
    ppc_fp_available_inline(cpu, 0x8009A0E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[5] + (u32)(s32)8; bool ok = ppc_psq_store_inline(cpu, 7u, ea, false, 0u, false, 0x8009A0E8u);
      if (ok) cpu->gpr[5] = ea; }   /* psq_stu f7, 8(r5), 0, 0 */
label_8009A0EC:;
    cpu->gpr[3] = cpu->gpr[3] + 28u;   /* addi r3,r3,28 */
label_8009A0F0:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009A020u;   /* loop yield: hand the head back */
        goto label_8009A020;
    }   /* 16, 0, 0x8009A020 */
label_8009A0F4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    return cpu->lr;   /* blr */
}
