/* Port of fn_801F03AC (0x801F03AC, recomp/native/801F03AC_fn_801F03AC.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x801F03AC  tls_native_fn_801F03AC  pc  none  yield:0x801F0400   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_801F03AC(CPUState* cpu) {
    goto label_801F03AC;   /* the region is a graph: enter at the row's pc */
label_801F03AC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-48; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -48(r1) */
label_801F03B0:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r5,4(r3) */
label_801F03B4:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0xF0FFFFFFu) | (cr_bits << 24u); }   /* cmpwi cr1, r5, 0 */
label_801F03B8:;
    if ((cpu->cr & 0x02000000u) == 0u) goto label_801F03C4;   /* 4, 6, 0x801F03C4 */
label_801F03BC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_801F03C0:;
    goto label_801F04F4;   /* b 0x801F04F4 */
label_801F03C4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 1 */
label_801F03C8:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_801F03DC;   /* 4, 1, 0x801F03DC */
label_801F03CC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r6,0(r3) */
label_801F03D0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)0);   /* lwz r0,0(r6) */
label_801F03D4:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r0 */
label_801F03D8:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_801F03E8;   /* 12, 1, 0x801F03E8 */
label_801F03DC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r3,0(r3) */
label_801F03E0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r3,4(r3) */
label_801F03E4:;
    goto label_801F04F4;   /* b 0x801F04F4 */
label_801F03E8:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[8] = cpu->gpr[6];   /* or r8, r6, r6 */
label_801F03EC:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_801F03F0:;
    cpu->gpr[9] = 0u;   /* li r9,0 */
label_801F03F4:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_801F03F8:;
    cpu->ctr = cpu->gpr[5];   /* mtctr r5 */
label_801F03FC:;
    if ((cpu->cr & 0x04000000u) == 0u) goto label_801F0424;   /* 4, 5, 0x801F0424 */
label_801F0400:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[6] + cpu->gpr[3]);   /* lwzx r0, r6, r3 */
label_801F0404:;
    cpu->gpr[7] = cpu->gpr[8];   /* or r7, r8, r8 */
label_801F0408:;
    cpu->gpr[8] = cpu->gpr[6] + cpu->gpr[3];   /* add r8, r6, r3 */
label_801F040C:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r0 */
label_801F0410:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_801F041C;   /* 12, 1, 0x801F041C */
label_801F0414:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[9] = 1u;   /* li r9,1 */
label_801F0418:;
    goto label_801F0424;   /* b 0x801F0424 */
label_801F041C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[3] + 8u;   /* addi r3,r3,8 */
label_801F0420:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801F0400u;   /* loop yield: hand the head back */
        goto label_801F0400;
    }   /* 16, 0, 0x801F0400 */
label_801F0424:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[9]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r9, 0 */
label_801F0428:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_801F0434;   /* 4, 2, 0x801F0434 */
label_801F042C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)4);   /* lwz r3,4(r8) */
label_801F0430:;
    goto label_801F04F4;   /* b 0x801F04F4 */
label_801F0434:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_801F0438:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_801F043C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_801F0450;   /* 12, 2, 0x801F0450 */
label_801F0440:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r8, 0 */
label_801F0444:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_801F0450;   /* 4, 2, 0x801F0450 */
label_801F0448:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)4);   /* lwz r3,4(r7) */
label_801F044C:;
    goto label_801F04F4;   /* b 0x801F04F4 */
label_801F0450:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_801F0454:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_801F0468;   /* 4, 2, 0x801F0468 */
label_801F0458:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r8, 0 */
label_801F045C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_801F0468;   /* 12, 2, 0x801F0468 */
label_801F0460:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)4);   /* lwz r3,4(r8) */
label_801F0464:;
    goto label_801F04F4;   /* b 0x801F04F4 */
label_801F0468:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_801F046C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_801F04F4;   /* 12, 2, 0x801F04F4 */
label_801F0470:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r8, 0 */
label_801F0474:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_801F04F4;   /* 12, 2, 0x801F04F4 */
label_801F0478:;
    cpu->downcount -= 47u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)0);   /* lwz r6,0(r7) */
label_801F047C:;
    cpu->gpr[3] = 0x43300000u;   /* lis r3,17200 */
label_801F0480:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)0);   /* lwz r0,0(r8) */
label_801F0484:;
    cpu->gpr[5] = 0x80740000u;   /* lis r5,-32652 */
label_801F0488:;
    cpu->gpr[4] = cpu->gpr[4] - cpu->gpr[6];   /* subf r4, r6, r4 */
label_801F048C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[3]);   /* stw r3,8(r1) */
label_801F0490:;
    cpu->gpr[4] = cpu->gpr[4] ^ 0x80000000u;   /* xoris r4, r4, 0x8000 */
label_801F0494:;
    cpu->gpr[0] = cpu->gpr[0] - cpu->gpr[6];   /* subf r0, r6, r0 */
label_801F0498:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[4]);   /* stw r4,12(r1) */
label_801F049C:;
    cpu->gpr[0] = cpu->gpr[0] ^ 0x80000000u;   /* xoris r0, r0, 0x8000 */
label_801F04A0:;
    ppc_fp_available_inline(cpu, 0x801F04A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[5] + (u32)(s32)-12856);   /* lfd f2,-12856(r5) */
label_801F04A4:;
    ppc_fp_available_inline(cpu, 0x801F04A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lfd f0,8(r1) */
label_801F04A8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
label_801F04AC:;
    ppc_fp_available_inline(cpu, 0x801F04AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 1u, 0u, 2u);   /* fsubs f1, f0, f2 */
label_801F04B0:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)4);   /* lwz r4,4(r7) */
label_801F04B4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[3]);   /* stw r3,16(r1) */
label_801F04B8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)4);   /* lwz r0,4(r8) */
label_801F04BC:;
    ppc_fp_available_inline(cpu, 0x801F04BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lfd f0,16(r1) */
label_801F04C0:;
    cpu->gpr[0] = cpu->gpr[0] - cpu->gpr[4];   /* subf r0, r4, r0 */
label_801F04C4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[3]);   /* stw r3,24(r1) */
label_801F04C8:;
    ppc_fp_available_inline(cpu, 0x801F04C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 0u, 2u);   /* fsubs f0, f0, f2 */
label_801F04CC:;
    cpu->gpr[0] = cpu->gpr[0] ^ 0x80000000u;   /* xoris r0, r0, 0x8000 */
label_801F04D0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[0]);   /* stw r0,28(r1) */
label_801F04D4:;
    ppc_fp_available_inline(cpu, 0x801F04D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 1u, 1u, 0u);   /* fdivs f1, f1, f0 */
label_801F04D8:;
    ppc_fp_available_inline(cpu, 0x801F04D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lfd f0,24(r1) */
label_801F04DC:;
    ppc_fp_available_inline(cpu, 0x801F04DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 0u, 2u);   /* fsubs f0, f0, f2 */
label_801F04E0:;
    ppc_fp_available_inline(cpu, 0x801F04E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 1u, 0u);   /* fmuls f0, f1, f0 */
label_801F04E4:;
    ppc_fp_available_inline(cpu, 0x801F04E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[0], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f0 */
label_801F04E8:;
    ppc_fp_available_inline(cpu, 0x801F04E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->fpr[0]);   /* stfd f0,32(r1) */
label_801F04EC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_801F04F0:;
    cpu->gpr[3] = cpu->gpr[4] + cpu->gpr[0];   /* add r3, r4, r0 */
label_801F04F4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_801F04F8:;
    return cpu->lr;   /* blr */
}
