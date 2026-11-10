/* Port of fn_800C0900 (0x800C0900, game_motion.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800C0900  tls_native_fn_800C0900  pc  none   # returns cpu->lr (4 columns)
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

u32 tls_native_fn_800C0900(CPUState* cpu) {
label_800C0900:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 1 */
label_800C0904:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800C0924;   /* 12, 2, 0x800C0924 */
label_800C0908:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 2 */
label_800C090C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800C095C;   /* 12, 2, 0x800C095C */
label_800C0910:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 3 */
label_800C0914:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800C0990;   /* 12, 2, 0x800C0990 */
label_800C0918:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 4 */
label_800C091C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800C09C4;   /* 12, 2, 0x800C09C4 */
label_800C0920:;
    goto label_800C0A18;   /* b 0x800C0A18 */
label_800C0924:;
    cpu->gpr[4] = cpu->gpr[4] + 2048u;   /* addi r4,r4,2048 */
label_800C0928:;
    ppc_fp_available_inline(cpu, 0x800C0928);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x800C0928u);   /* psq_l f1, 0(r4), 0, 0 */
label_800C092C:;
    ppc_fp_available_inline(cpu, 0x800C092C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x800C092Cu);   /* psq_l f2, 8(r4), 0, 0 */
label_800C0930:;
    ppc_fp_available_inline(cpu, 0x800C0930);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x800C0930u);   /* psq_l f3, 16(r4), 0, 0 */
label_800C0934:;
    ppc_fp_available_inline(cpu, 0x800C0934);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x800C0934u);   /* psq_l f4, 24(r4), 0, 0 */
label_800C0938:;
    ppc_fp_available_inline(cpu, 0x800C0938);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x800C0938u);   /* psq_l f5, 32(r4), 0, 0 */
label_800C093C:;
    ppc_fp_available_inline(cpu, 0x800C093C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x800C093Cu);   /* psq_l f6, 40(r4), 0, 0 */
label_800C0940:;
    ppc_fp_available_inline(cpu, 0x800C0940);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x800C0940u);   /* psq_st f6, 40(r3), 0, 0 */
label_800C0944:;
    ppc_fp_available_inline(cpu, 0x800C0944);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800C0944u);   /* psq_st f1, 0(r3), 0, 0 */
label_800C0948:;
    ppc_fp_available_inline(cpu, 0x800C0948);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x800C0948u);   /* psq_st f2, 8(r3), 0, 0 */
label_800C094C:;
    ppc_fp_available_inline(cpu, 0x800C094C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x800C094Cu);   /* psq_st f3, 16(r3), 0, 0 */
label_800C0950:;
    ppc_fp_available_inline(cpu, 0x800C0950);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x800C0950u);   /* psq_st f4, 24(r3), 0, 0 */
label_800C0954:;
    ppc_fp_available_inline(cpu, 0x800C0954);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x800C0954u);   /* psq_st f5, 32(r3), 0, 0 */
label_800C0958:;
    return cpu->lr;   /* blr */
label_800C095C:;
    ppc_fp_available_inline(cpu, 0x800C095C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)1952, false, 0u, false, 0x800C095Cu);   /* psq_l f1, 1952(r4), 0, 0 */
label_800C0960:;
    ppc_fp_available_inline(cpu, 0x800C0960);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)1960, false, 0u, false, 0x800C0960u);   /* psq_l f2, 1960(r4), 0, 0 */
label_800C0964:;
    ppc_fp_available_inline(cpu, 0x800C0964);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)1968, false, 0u, false, 0x800C0964u);   /* psq_l f3, 1968(r4), 0, 0 */
label_800C0968:;
    ppc_fp_available_inline(cpu, 0x800C0968);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)1976, false, 0u, false, 0x800C0968u);   /* psq_l f4, 1976(r4), 0, 0 */
label_800C096C:;
    ppc_fp_available_inline(cpu, 0x800C096C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)1984, false, 0u, false, 0x800C096Cu);   /* psq_l f5, 1984(r4), 0, 0 */
label_800C0970:;
    ppc_fp_available_inline(cpu, 0x800C0970);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)1992, false, 0u, false, 0x800C0970u);   /* psq_l f6, 1992(r4), 0, 0 */
label_800C0974:;
    ppc_fp_available_inline(cpu, 0x800C0974);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x800C0974u);   /* psq_st f6, 40(r3), 0, 0 */
label_800C0978:;
    ppc_fp_available_inline(cpu, 0x800C0978);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800C0978u);   /* psq_st f1, 0(r3), 0, 0 */
label_800C097C:;
    ppc_fp_available_inline(cpu, 0x800C097C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x800C097Cu);   /* psq_st f2, 8(r3), 0, 0 */
label_800C0980:;
    ppc_fp_available_inline(cpu, 0x800C0980);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x800C0980u);   /* psq_st f3, 16(r3), 0, 0 */
label_800C0984:;
    ppc_fp_available_inline(cpu, 0x800C0984);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x800C0984u);   /* psq_st f4, 24(r3), 0, 0 */
label_800C0988:;
    ppc_fp_available_inline(cpu, 0x800C0988);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x800C0988u);   /* psq_st f5, 32(r3), 0, 0 */
label_800C098C:;
    return cpu->lr;   /* blr */
label_800C0990:;
    ppc_fp_available_inline(cpu, 0x800C0990);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)2000, false, 0u, false, 0x800C0990u);   /* psq_l f1, 2000(r4), 0, 0 */
label_800C0994:;
    ppc_fp_available_inline(cpu, 0x800C0994);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)2008, false, 0u, false, 0x800C0994u);   /* psq_l f2, 2008(r4), 0, 0 */
label_800C0998:;
    ppc_fp_available_inline(cpu, 0x800C0998);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)2016, false, 0u, false, 0x800C0998u);   /* psq_l f3, 2016(r4), 0, 0 */
label_800C099C:;
    ppc_fp_available_inline(cpu, 0x800C099C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)2024, false, 0u, false, 0x800C099Cu);   /* psq_l f4, 2024(r4), 0, 0 */
label_800C09A0:;
    ppc_fp_available_inline(cpu, 0x800C09A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)2032, false, 0u, false, 0x800C09A0u);   /* psq_l f5, 2032(r4), 0, 0 */
label_800C09A4:;
    ppc_fp_available_inline(cpu, 0x800C09A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)2040, false, 0u, false, 0x800C09A4u);   /* psq_l f6, 2040(r4), 0, 0 */
label_800C09A8:;
    ppc_fp_available_inline(cpu, 0x800C09A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x800C09A8u);   /* psq_st f6, 40(r3), 0, 0 */
label_800C09AC:;
    ppc_fp_available_inline(cpu, 0x800C09AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800C09ACu);   /* psq_st f1, 0(r3), 0, 0 */
label_800C09B0:;
    ppc_fp_available_inline(cpu, 0x800C09B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x800C09B0u);   /* psq_st f2, 8(r3), 0, 0 */
label_800C09B4:;
    ppc_fp_available_inline(cpu, 0x800C09B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x800C09B4u);   /* psq_st f3, 16(r3), 0, 0 */
label_800C09B8:;
    ppc_fp_available_inline(cpu, 0x800C09B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x800C09B8u);   /* psq_st f4, 24(r3), 0, 0 */
label_800C09BC:;
    ppc_fp_available_inline(cpu, 0x800C09BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x800C09BCu);   /* psq_st f5, 32(r3), 0, 0 */
label_800C09C0:;
    return cpu->lr;   /* blr */
label_800C09C4:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_800C09C8:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800C0A04;   /* 12, 1, 0x800C0A04 */
label_800C09CC:;
    cpu->gpr[4] = cpu->gpr[4] + 2096u;   /* addi r4,r4,2096 */
label_800C09D0:;
    ppc_fp_available_inline(cpu, 0x800C09D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x800C09D0u);   /* psq_l f1, 0(r4), 0, 0 */
label_800C09D4:;
    ppc_fp_available_inline(cpu, 0x800C09D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x800C09D4u);   /* psq_l f2, 8(r4), 0, 0 */
label_800C09D8:;
    ppc_fp_available_inline(cpu, 0x800C09D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x800C09D8u);   /* psq_l f3, 16(r4), 0, 0 */
label_800C09DC:;
    ppc_fp_available_inline(cpu, 0x800C09DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x800C09DCu);   /* psq_l f4, 24(r4), 0, 0 */
label_800C09E0:;
    ppc_fp_available_inline(cpu, 0x800C09E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x800C09E0u);   /* psq_l f5, 32(r4), 0, 0 */
label_800C09E4:;
    ppc_fp_available_inline(cpu, 0x800C09E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x800C09E4u);   /* psq_l f6, 40(r4), 0, 0 */
label_800C09E8:;
    ppc_fp_available_inline(cpu, 0x800C09E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x800C09E8u);   /* psq_st f6, 40(r3), 0, 0 */
label_800C09EC:;
    ppc_fp_available_inline(cpu, 0x800C09EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800C09ECu);   /* psq_st f1, 0(r3), 0, 0 */
label_800C09F0:;
    ppc_fp_available_inline(cpu, 0x800C09F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x800C09F0u);   /* psq_st f2, 8(r3), 0, 0 */
label_800C09F4:;
    ppc_fp_available_inline(cpu, 0x800C09F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x800C09F4u);   /* psq_st f3, 16(r3), 0, 0 */
label_800C09F8:;
    ppc_fp_available_inline(cpu, 0x800C09F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x800C09F8u);   /* psq_st f4, 24(r3), 0, 0 */
label_800C09FC:;
    ppc_fp_available_inline(cpu, 0x800C09FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x800C09FCu);   /* psq_st f5, 32(r3), 0, 0 */
label_800C0A00:;
    return cpu->lr;   /* blr */
label_800C0A04:;
    cpu->gpr[5] = cpu->gpr[6];   /* or r5, r6, r6 */
label_800C0A08:;
    cpu->gpr[6] = cpu->gpr[7];   /* or r6, r7, r7 */
label_800C0A0C:;
    cpu->gpr[7] = cpu->gpr[8];   /* or r7, r8, r8 */
label_800C0A10:;
    cpu->gpr[4] = 4u;   /* li r4,4 */
label_800C0A14:;
    return 0x800D5F68u;   /* b 0x800D5F68 */
label_800C0A18:;
    cpu->gpr[4] = cpu->gpr[4] + 2144u;   /* addi r4,r4,2144 */
label_800C0A1C:;
    ppc_fp_available_inline(cpu, 0x800C0A1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x800C0A1Cu);   /* psq_l f1, 0(r4), 0, 0 */
label_800C0A20:;
    ppc_fp_available_inline(cpu, 0x800C0A20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x800C0A20u);   /* psq_l f2, 8(r4), 0, 0 */
label_800C0A24:;
    ppc_fp_available_inline(cpu, 0x800C0A24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x800C0A24u);   /* psq_l f3, 16(r4), 0, 0 */
label_800C0A28:;
    ppc_fp_available_inline(cpu, 0x800C0A28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x800C0A28u);   /* psq_l f4, 24(r4), 0, 0 */
label_800C0A2C:;
    ppc_fp_available_inline(cpu, 0x800C0A2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x800C0A2Cu);   /* psq_l f5, 32(r4), 0, 0 */
label_800C0A30:;
    ppc_fp_available_inline(cpu, 0x800C0A30);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x800C0A30u);   /* psq_l f6, 40(r4), 0, 0 */
label_800C0A34:;
    ppc_fp_available_inline(cpu, 0x800C0A34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x800C0A34u);   /* psq_st f6, 40(r3), 0, 0 */
label_800C0A38:;
    ppc_fp_available_inline(cpu, 0x800C0A38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800C0A38u);   /* psq_st f1, 0(r3), 0, 0 */
label_800C0A3C:;
    ppc_fp_available_inline(cpu, 0x800C0A3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x800C0A3Cu);   /* psq_st f2, 8(r3), 0, 0 */
label_800C0A40:;
    ppc_fp_available_inline(cpu, 0x800C0A40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x800C0A40u);   /* psq_st f3, 16(r3), 0, 0 */
label_800C0A44:;
    ppc_fp_available_inline(cpu, 0x800C0A44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x800C0A44u);   /* psq_st f4, 24(r3), 0, 0 */
label_800C0A48:;
    ppc_fp_available_inline(cpu, 0x800C0A48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x800C0A48u);   /* psq_st f5, 32(r3), 0, 0 */
label_800C0A4C:;
    return cpu->lr;   /* blr */
}
