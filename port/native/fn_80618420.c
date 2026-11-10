/* Port of GXLoadTexMtxImm (0x80618420, recomp/native/80618420_GXLoadTexMtxImm.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80618420  tls_native_fn_80618420  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80618420(CPUState* cpu) {
    goto label_80618420;   /* the region is a graph: enter at the row's pc */
label_80618420:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(64u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r4, 0x0040 */
label_80618424:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_80618438;   /* 12, 0, 0x80618438 */
label_80618428:;
    cpu->gpr[0] = cpu->gpr[4] + 4294967232u;   /* addi r0,r4,-64 */
label_8061842C:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r4, r0, 2, 0, 29 */
label_80618430:;
    cpu->gpr[7] = cpu->gpr[4] + 1280u;   /* addi r7,r4,1280 */
label_80618434:;
    goto label_8061843C;   /* b 0x8061843C */
label_80618438:;
    cpu->gpr[7] = tls_rotl32(cpu->gpr[4], 2) & 0xFFFFFFFCu;   /* rlwinm r7, r4, 2, 0, 29 */
label_8061843C:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 1 */
label_80618440:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8061844C;   /* 4, 2, 0x8061844C */
label_80618444:;
    cpu->gpr[6] = 8u;   /* li r6,8 */
label_80618448:;
    goto label_80618450;   /* b 0x80618450 */
label_8061844C:;
    cpu->gpr[6] = 12u;   /* li r6,12 */
label_80618450:;
    cpu->gpr[4] = 0xCC010000u;   /* lis r4,-13311 */
label_80618454:;
    cpu->gpr[6] = cpu->gpr[6] + 4294967295u;   /* addi r6,r6,-1 */
label_80618458:;
    cpu->gpr[0] = 16u;   /* li r0,16 */
label_8061845C:;
    mem_write8(cpu, cpu->gpr[4] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r4) */
label_80618460:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[6], 16) & 0xFFFF0000u;   /* rlwinm r0, r6, 16, 0, 15 */
label_80618464:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_80618468:;
    cpu->gpr[0] = cpu->gpr[7] | cpu->gpr[0];   /* or r0, r7, r0 */
label_8061846C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r4) */
label_80618470:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806184AC;   /* 4, 2, 0x806184AC */
label_80618474:;
    cpu->gpr[4] = cpu->gpr[4] + 4294934528u;   /* addi r4,r4,-32768 */
label_80618478:;
    ppc_fp_available_inline(cpu, 0x80618478);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x80618478u);   /* psq_l f5, 0(r3), 0, 0 */
label_8061847C:;
    ppc_fp_available_inline(cpu, 0x8061847C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x8061847Cu);   /* psq_l f4, 8(r3), 0, 0 */
label_80618480:;
    ppc_fp_available_inline(cpu, 0x80618480);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x80618480u);   /* psq_l f3, 16(r3), 0, 0 */
label_80618484:;
    ppc_fp_available_inline(cpu, 0x80618484);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x80618484u);   /* psq_l f2, 24(r3), 0, 0 */
label_80618488:;
    ppc_fp_available_inline(cpu, 0x80618488);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x80618488u);   /* psq_l f1, 32(r3), 0, 0 */
label_8061848C:;
    ppc_fp_available_inline(cpu, 0x8061848C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x8061848Cu);   /* psq_l f0, 40(r3), 0, 0 */
label_80618490:;
    ppc_fp_available_inline(cpu, 0x80618490);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x80618490u);   /* psq_st f5, 0(r4), 0, 0 */
label_80618494:;
    ppc_fp_available_inline(cpu, 0x80618494);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x80618494u);   /* psq_st f4, 0(r4), 0, 0 */
label_80618498:;
    ppc_fp_available_inline(cpu, 0x80618498);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x80618498u);   /* psq_st f3, 0(r4), 0, 0 */
label_8061849C:;
    ppc_fp_available_inline(cpu, 0x8061849C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x8061849Cu);   /* psq_st f2, 0(r4), 0, 0 */
label_806184A0:;
    ppc_fp_available_inline(cpu, 0x806184A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x806184A0u);   /* psq_st f1, 0(r4), 0, 0 */
label_806184A4:;
    ppc_fp_available_inline(cpu, 0x806184A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 0u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x806184A4u);   /* psq_st f0, 0(r4), 0, 0 */
label_806184A8:;
    return cpu->lr;   /* blr */
label_806184AC:;
    cpu->gpr[4] = cpu->gpr[4] + 4294934528u;   /* addi r4,r4,-32768 */
label_806184B0:;
    ppc_fp_available_inline(cpu, 0x806184B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x806184B0u);   /* psq_l f3, 0(r3), 0, 0 */
label_806184B4:;
    ppc_fp_available_inline(cpu, 0x806184B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x806184B4u);   /* psq_l f2, 8(r3), 0, 0 */
label_806184B8:;
    ppc_fp_available_inline(cpu, 0x806184B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x806184B8u);   /* psq_l f1, 16(r3), 0, 0 */
label_806184BC:;
    ppc_fp_available_inline(cpu, 0x806184BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x806184BCu);   /* psq_l f0, 24(r3), 0, 0 */
label_806184C0:;
    ppc_fp_available_inline(cpu, 0x806184C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x806184C0u);   /* psq_st f3, 0(r4), 0, 0 */
label_806184C4:;
    ppc_fp_available_inline(cpu, 0x806184C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x806184C4u);   /* psq_st f2, 0(r4), 0, 0 */
label_806184C8:;
    ppc_fp_available_inline(cpu, 0x806184C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x806184C8u);   /* psq_st f1, 0(r4), 0, 0 */
label_806184CC:;
    ppc_fp_available_inline(cpu, 0x806184CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 0u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x806184CCu);   /* psq_st f0, 0(r4), 0, 0 */
label_806184D0:;
    return cpu->lr;   /* blr */
}
