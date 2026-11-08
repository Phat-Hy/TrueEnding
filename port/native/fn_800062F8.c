/* Port of memcpy (0x800062F8, memcpy.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800062F8  tls_native_fn_800062F8  pc  none  yield:0x8000634C,yield:0x80006368,yield:0x800063A8,yield:0x800063E8,yield:0x80006404,yield:0x80006444,yield:0x80006460,yield:0x800064A0,yield:0x800064B8,yield:0x800064EC,yield:0x80006524,yield:0x8000653C,yield:0x80006570,yield:0x80006584   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_800062F8(CPUState* cpu) {
    goto label_800062F8;   /* the region is a graph: enter at the row's pc */
label_800062F8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[5]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0xF0FFFFFFu) | (cr_bits << 24u); }   /* cmplwi cr1, r5, 0x0000 */
label_800062FC:;
    if ((cpu->cr & 0x02000000u) != 0u) return cpu->lr;   /* 12, 6 */
label_80006300:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0xF0FFFFFFu) | (cr_bits << 24u); }   /* cmplw cr1, r4, r3 */
label_80006304:;
    if ((cpu->cr & 0x08000000u) != 0u) goto label_80006470;   /* 12, 4, 0x80006470 */
label_80006308:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x02000000u) != 0u) return cpu->lr;   /* 12, 6 */
label_8000630C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 128u;   /* li r6,128 */
label_80006310:;
    { u32 val_a = (u32)(cpu->gpr[5]); u32 val_b = (u32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0xFFFFF0FFu) | (cr_bits << 8u); }   /* cmplw cr5, r5, r6 */
label_80006314:;
    if ((cpu->cr & 0x00000800u) != 0u) goto label_800063B8;   /* 12, 20, 0x800063B8 */
label_80006318:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[9] = cpu->gpr[4] & 0x00000007u;   /* rlwinm r9,r4,0,29,31 */
label_8000631C:;
    cpu->gpr[10] = cpu->gpr[3] & 0x00000007u;   /* rlwinm r10,r3,0,29,31 */
label_80006320:;
    cpu->gpr[8] = cpu->gpr[3] - cpu->gpr[10];   /* subf r8, r10, r3 */
label_80006324:;
    (void)cpu;   /* dcbt 0, r4 - the chunk renders this as (void)ctx */
label_80006328:;
    cpu->gpr[11] = cpu->gpr[10] ^ cpu->gpr[9];   /* xor. r11, r10, r9 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[11]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8000632C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80006454;   /* 4, 2, 0x80006454 */
label_80006330:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[10] = cpu->gpr[10] & 0x00000007u;   /* andi. r10, r10, 0x0007 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[10]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80006334:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80006360;   /* 13, 2, 0x80006360 */
label_80006338:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 8u;   /* li r6,8 */
label_8000633C:;
    cpu->gpr[9] = cpu->gpr[6] - cpu->gpr[9];   /* subf r9, r9, r6 */
label_80006340:;
    cpu->gpr[8] = cpu->gpr[3] + 0u;   /* addi r8,r3,0 */
label_80006344:;
    cpu->ctr = cpu->gpr[9];   /* mtctr r9 */
label_80006348:;
    cpu->gpr[5] = cpu->gpr[5] - cpu->gpr[9];   /* subf r5, r9, r5 */
label_8000634C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[9] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lbz r9,0(r4) */
label_80006350:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80006354:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)0, (u8)cpu->gpr[9]);   /* stb r9,0(r8) */
label_80006358:;
    cpu->gpr[8] = cpu->gpr[8] + 1u;   /* addi r8,r8,1 */
label_8000635C:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8000634Cu;   /* loop yield: hand the head back */
        goto label_8000634C;
    }   /* 16, 0, 0x8000634C */
label_80006360:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[6] = tls_rotl32(cpu->gpr[5], 27) & 0x07FFFFFFu;   /* rlwinm r6, r5, 27, 5, 31 */
label_80006364:;
    cpu->ctr = cpu->gpr[6];   /* mtctr r6 */
label_80006368:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80006368);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lfd f1,0(r4) */
label_8000636C:;
    ppc_fp_available_inline(cpu, 0x8000636C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lfd f2,8(r4) */
label_80006370:;
    ppc_fp_available_inline(cpu, 0x80006370);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = tls_ldf64(cpu, cpu->gpr[4] + (u32)(s32)16);   /* lfd f3,16(r4) */
label_80006374:;
    ppc_fp_available_inline(cpu, 0x80006374);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = tls_ldf64(cpu, cpu->gpr[4] + (u32)(s32)24);   /* lfd f4,24(r4) */
label_80006378:;
    cpu->gpr[4] = cpu->gpr[4] + 32u;   /* addi r4,r4,32 */
label_8000637C:;
    ppc_fp_available_inline(cpu, 0x8000637C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[8] + (u32)(s32)0, cpu->fpr[1]);   /* stfd f1,0(r8) */
label_80006380:;
    ppc_fp_available_inline(cpu, 0x80006380);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[8] + (u32)(s32)8, cpu->fpr[2]);   /* stfd f2,8(r8) */
label_80006384:;
    ppc_fp_available_inline(cpu, 0x80006384);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[8] + (u32)(s32)16, cpu->fpr[3]);   /* stfd f3,16(r8) */
label_80006388:;
    ppc_fp_available_inline(cpu, 0x80006388);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[8] + (u32)(s32)24, cpu->fpr[4]);   /* stfd f4,24(r8) */
label_8000638C:;
    cpu->gpr[8] = cpu->gpr[8] + 32u;   /* addi r8,r8,32 */
label_80006390:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80006368u;   /* loop yield: hand the head back */
        goto label_80006368;
    }   /* 16, 0, 0x80006368 */
label_80006394:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[5] & 0x0000001Fu;   /* andi. r6, r5, 0x001F */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[6]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80006398:;
    if ((cpu->cr & 0x20000000u) != 0u) return cpu->lr;   /* 12, 2 */
label_8000639C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 4294967295u;   /* addi r4,r4,-1 */
label_800063A0:;
    cpu->ctr = cpu->gpr[6];   /* mtctr r6 */
label_800063A4:;
    cpu->gpr[8] = cpu->gpr[8] + 4294967295u;   /* addi r8,r8,-1 */
label_800063A8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[4] + (u32)(s32)1; cpu->gpr[9] = mem_read8(cpu, ea); cpu->gpr[4] = ea; }   /* lbzu r9, 1(r4) */
label_800063AC:;
    { u32 ea = cpu->gpr[8] + (u32)(s32)1; mem_write8(cpu, ea, (u8)cpu->gpr[9]); cpu->gpr[8] = ea; }   /* stbu r9,1(r8) */
label_800063B0:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800063A8u;   /* loop yield: hand the head back */
        goto label_800063A8;
    }   /* 16, 0, 0x800063A8 */
label_800063B4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    return cpu->lr;   /* blr */
label_800063B8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 20u;   /* li r6,20 */
label_800063BC:;
    { u32 val_a = (u32)(cpu->gpr[5]); u32 val_b = (u32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0xFFFFF0FFu) | (cr_bits << 8u); }   /* cmplw cr5, r5, r6 */
label_800063C0:;
    if ((cpu->cr & 0x00000400u) == 0u) goto label_80006454;   /* 4, 21, 0x80006454 */
label_800063C4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[9] = cpu->gpr[4] & 0x00000003u;   /* rlwinm r9,r4,0,30,31 */
label_800063C8:;
    cpu->gpr[10] = cpu->gpr[3] & 0x00000003u;   /* rlwinm r10,r3,0,30,31 */
label_800063CC:;
    cpu->gpr[11] = cpu->gpr[10] ^ cpu->gpr[9];   /* xor. r11, r10, r9 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[11]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800063D0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80006454;   /* 4, 2, 0x80006454 */
label_800063D4:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 4u;   /* li r6,4 */
label_800063D8:;
    cpu->gpr[9] = cpu->gpr[6] - cpu->gpr[9];   /* subf r9, r9, r6 */
label_800063DC:;
    cpu->gpr[8] = cpu->gpr[3] + 0u;   /* addi r8,r3,0 */
label_800063E0:;
    cpu->gpr[5] = cpu->gpr[5] - cpu->gpr[9];   /* subf r5, r9, r5 */
label_800063E4:;
    cpu->ctr = cpu->gpr[9];   /* mtctr r9 */
label_800063E8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[9] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lbz r9,0(r4) */
label_800063EC:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_800063F0:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)0, (u8)cpu->gpr[9]);   /* stb r9,0(r8) */
label_800063F4:;
    cpu->gpr[8] = cpu->gpr[8] + 1u;   /* addi r8,r8,1 */
label_800063F8:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800063E8u;   /* loop yield: hand the head back */
        goto label_800063E8;
    }   /* 16, 0, 0x800063E8 */
label_800063FC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[6] = tls_rotl32(cpu->gpr[5], 28) & 0x0FFFFFFFu;   /* rlwinm r6, r5, 28, 4, 31 */
label_80006400:;
    cpu->ctr = cpu->gpr[6];   /* mtctr r6 */
label_80006404:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r9,0(r4) */
label_80006408:;
    cpu->gpr[10] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r10,4(r4) */
label_8000640C:;
    cpu->gpr[11] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lwz r11,8(r4) */
label_80006410:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)12);   /* lwz r12,12(r4) */
label_80006414:;
    cpu->gpr[4] = cpu->gpr[4] + 16u;   /* addi r4,r4,16 */
label_80006418:;
    mem_write32(cpu, cpu->gpr[8] + (u32)(s32)0, cpu->gpr[9]);   /* stw r9,0(r8) */
label_8000641C:;
    mem_write32(cpu, cpu->gpr[8] + (u32)(s32)4, cpu->gpr[10]);   /* stw r10,4(r8) */
label_80006420:;
    mem_write32(cpu, cpu->gpr[8] + (u32)(s32)8, cpu->gpr[11]);   /* stw r11,8(r8) */
label_80006424:;
    mem_write32(cpu, cpu->gpr[8] + (u32)(s32)12, cpu->gpr[12]);   /* stw r12,12(r8) */
label_80006428:;
    cpu->gpr[8] = cpu->gpr[8] + 16u;   /* addi r8,r8,16 */
label_8000642C:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80006404u;   /* loop yield: hand the head back */
        goto label_80006404;
    }   /* 16, 0, 0x80006404 */
label_80006430:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[5] & 0x0000000Fu;   /* andi. r6, r5, 0x000F */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[6]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80006434:;
    if ((cpu->cr & 0x20000000u) != 0u) return cpu->lr;   /* 12, 2 */
label_80006438:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 4294967295u;   /* addi r4,r4,-1 */
label_8000643C:;
    cpu->ctr = cpu->gpr[6];   /* mtctr r6 */
label_80006440:;
    cpu->gpr[8] = cpu->gpr[8] + 4294967295u;   /* addi r8,r8,-1 */
label_80006444:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[4] + (u32)(s32)1; cpu->gpr[9] = mem_read8(cpu, ea); cpu->gpr[4] = ea; }   /* lbzu r9, 1(r4) */
label_80006448:;
    { u32 ea = cpu->gpr[8] + (u32)(s32)1; mem_write8(cpu, ea, (u8)cpu->gpr[9]); cpu->gpr[8] = ea; }   /* stbu r9,1(r8) */
label_8000644C:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80006444u;   /* loop yield: hand the head back */
        goto label_80006444;
    }   /* 16, 0, 0x80006444 */
label_80006450:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    return cpu->lr;   /* blr */
label_80006454:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[4] + 4294967295u;   /* addi r7,r4,-1 */
label_80006458:;
    cpu->gpr[8] = cpu->gpr[3] + 4294967295u;   /* addi r8,r3,-1 */
label_8000645C:;
    cpu->ctr = cpu->gpr[5];   /* mtctr r5 */
label_80006460:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[7] + (u32)(s32)1; cpu->gpr[9] = mem_read8(cpu, ea); cpu->gpr[7] = ea; }   /* lbzu r9, 1(r7) */
label_80006464:;
    { u32 ea = cpu->gpr[8] + (u32)(s32)1; mem_write8(cpu, ea, (u8)cpu->gpr[9]); cpu->gpr[8] = ea; }   /* stbu r9,1(r8) */
label_80006468:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80006460u;   /* loop yield: hand the head back */
        goto label_80006460;
    }   /* 16, 0, 0x80006460 */
label_8000646C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    return cpu->lr;   /* blr */
label_80006470:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[5];   /* add r4, r4, r5 */
label_80006474:;
    cpu->gpr[12] = cpu->gpr[3] + cpu->gpr[5];   /* add r12, r3, r5 */
label_80006478:;
    cpu->gpr[6] = 128u;   /* li r6,128 */
label_8000647C:;
    { u32 val_a = (u32)(cpu->gpr[5]); u32 val_b = (u32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0xFFFFF0FFu) | (cr_bits << 8u); }   /* cmplw cr5, r5, r6 */
label_80006480:;
    if ((cpu->cr & 0x00000800u) != 0u) goto label_800064FC;   /* 12, 20, 0x800064FC */
label_80006484:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[9] = cpu->gpr[4] & 0x00000007u;   /* rlwinm r9,r4,0,29,31 */
label_80006488:;
    cpu->gpr[10] = cpu->gpr[12] & 0x00000007u;   /* rlwinm r10,r12,0,29,31 */
label_8000648C:;
    cpu->gpr[11] = cpu->gpr[10] ^ cpu->gpr[9];   /* xor. r11, r10, r9 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[11]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80006490:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80006580;   /* 4, 2, 0x80006580 */
label_80006494:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[10] = cpu->gpr[10] & 0x00000007u;   /* andi. r10, r10, 0x0007 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[10]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80006498:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800064AC;   /* 13, 2, 0x800064AC */
label_8000649C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->ctr = cpu->gpr[10];   /* mtctr r10 */
label_800064A0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[4] + (u32)(s32)-1; cpu->gpr[9] = mem_read8(cpu, ea); cpu->gpr[4] = ea; }   /* lbzu r9, -1(r4) */
label_800064A4:;
    { u32 ea = cpu->gpr[12] + (u32)(s32)-1; mem_write8(cpu, ea, (u8)cpu->gpr[9]); cpu->gpr[12] = ea; }   /* stbu r9,-1(r12) */
label_800064A8:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800064A0u;   /* loop yield: hand the head back */
        goto label_800064A0;
    }   /* 16, 0, 0x800064A0 */
label_800064AC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[5] - cpu->gpr[10];   /* subf r5, r10, r5 */
label_800064B0:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[5], 27) & 0x07FFFFFFu;   /* rlwinm r6, r5, 27, 5, 31 */
label_800064B4:;
    cpu->ctr = cpu->gpr[6];   /* mtctr r6 */
label_800064B8:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x800064B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[4] + (u32)(s32)-8);   /* lfd f1,-8(r4) */
label_800064BC:;
    ppc_fp_available_inline(cpu, 0x800064BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[4] + (u32)(s32)-16);   /* lfd f2,-16(r4) */
label_800064C0:;
    ppc_fp_available_inline(cpu, 0x800064C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = tls_ldf64(cpu, cpu->gpr[4] + (u32)(s32)-24);   /* lfd f3,-24(r4) */
label_800064C4:;
    ppc_fp_available_inline(cpu, 0x800064C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = tls_ldf64(cpu, cpu->gpr[4] + (u32)(s32)-32);   /* lfd f4,-32(r4) */
label_800064C8:;
    cpu->gpr[4] = cpu->gpr[4] + 4294967264u;   /* addi r4,r4,-32 */
label_800064CC:;
    ppc_fp_available_inline(cpu, 0x800064CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[12] + (u32)(s32)-8, cpu->fpr[1]);   /* stfd f1,-8(r12) */
label_800064D0:;
    ppc_fp_available_inline(cpu, 0x800064D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[12] + (u32)(s32)-16, cpu->fpr[2]);   /* stfd f2,-16(r12) */
label_800064D4:;
    ppc_fp_available_inline(cpu, 0x800064D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[12] + (u32)(s32)-24, cpu->fpr[3]);   /* stfd f3,-24(r12) */
label_800064D8:;
    ppc_fp_available_inline(cpu, 0x800064D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[12] + (u32)(s32)-32; tls_stf64(cpu, ea, cpu->fpr[4]); cpu->gpr[12] = ea; }   /* stfdu f4,-32(r12) */
label_800064DC:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800064B8u;   /* loop yield: hand the head back */
        goto label_800064B8;
    }   /* 16, 0, 0x800064B8 */
label_800064E0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[5] & 0x0000001Fu;   /* andi. r6, r5, 0x001F */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[6]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800064E4:;
    if ((cpu->cr & 0x20000000u) != 0u) return cpu->lr;   /* 12, 2 */
label_800064E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->ctr = cpu->gpr[6];   /* mtctr r6 */
label_800064EC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[4] + (u32)(s32)-1; cpu->gpr[9] = mem_read8(cpu, ea); cpu->gpr[4] = ea; }   /* lbzu r9, -1(r4) */
label_800064F0:;
    { u32 ea = cpu->gpr[12] + (u32)(s32)-1; mem_write8(cpu, ea, (u8)cpu->gpr[9]); cpu->gpr[12] = ea; }   /* stbu r9,-1(r12) */
label_800064F4:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800064ECu;   /* loop yield: hand the head back */
        goto label_800064EC;
    }   /* 16, 0, 0x800064EC */
label_800064F8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    return cpu->lr;   /* blr */
label_800064FC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 20u;   /* li r6,20 */
label_80006500:;
    { u32 val_a = (u32)(cpu->gpr[5]); u32 val_b = (u32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0xFFFFF0FFu) | (cr_bits << 8u); }   /* cmplw cr5, r5, r6 */
label_80006504:;
    if ((cpu->cr & 0x00000400u) == 0u) goto label_80006580;   /* 4, 21, 0x80006580 */
label_80006508:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[9] = cpu->gpr[4] & 0x00000003u;   /* rlwinm r9,r4,0,30,31 */
label_8000650C:;
    cpu->gpr[10] = cpu->gpr[12] & 0x00000003u;   /* rlwinm r10,r12,0,30,31 */
label_80006510:;
    cpu->gpr[11] = cpu->gpr[10] ^ cpu->gpr[9];   /* xor. r11, r10, r9 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[11]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80006514:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80006580;   /* 4, 2, 0x80006580 */
label_80006518:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[10] = cpu->gpr[10] & 0x00000007u;   /* andi. r10, r10, 0x0007 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[10]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8000651C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80006530;   /* 13, 2, 0x80006530 */
label_80006520:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->ctr = cpu->gpr[10];   /* mtctr r10 */
label_80006524:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[4] + (u32)(s32)-1; cpu->gpr[9] = mem_read8(cpu, ea); cpu->gpr[4] = ea; }   /* lbzu r9, -1(r4) */
label_80006528:;
    { u32 ea = cpu->gpr[12] + (u32)(s32)-1; mem_write8(cpu, ea, (u8)cpu->gpr[9]); cpu->gpr[12] = ea; }   /* stbu r9,-1(r12) */
label_8000652C:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80006524u;   /* loop yield: hand the head back */
        goto label_80006524;
    }   /* 16, 0, 0x80006524 */
label_80006530:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[5] - cpu->gpr[10];   /* subf r5, r10, r5 */
label_80006534:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[5], 28) & 0x0FFFFFFFu;   /* rlwinm r6, r5, 28, 4, 31 */
label_80006538:;
    cpu->ctr = cpu->gpr[6];   /* mtctr r6 */
label_8000653C:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-4);   /* lwz r9,-4(r4) */
label_80006540:;
    cpu->gpr[10] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-8);   /* lwz r10,-8(r4) */
label_80006544:;
    cpu->gpr[11] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-12);   /* lwz r11,-12(r4) */
label_80006548:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-16);   /* lwz r8,-16(r4) */
label_8000654C:;
    cpu->gpr[4] = cpu->gpr[4] + 4294967280u;   /* addi r4,r4,-16 */
label_80006550:;
    mem_write32(cpu, cpu->gpr[12] + (u32)(s32)-4, cpu->gpr[9]);   /* stw r9,-4(r12) */
label_80006554:;
    mem_write32(cpu, cpu->gpr[12] + (u32)(s32)-8, cpu->gpr[10]);   /* stw r10,-8(r12) */
label_80006558:;
    mem_write32(cpu, cpu->gpr[12] + (u32)(s32)-12, cpu->gpr[11]);   /* stw r11,-12(r12) */
label_8000655C:;
    { u32 ea = cpu->gpr[12] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[8]); cpu->gpr[12] = ea; }   /* stwu r8, -16(r12) */
label_80006560:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8000653Cu;   /* loop yield: hand the head back */
        goto label_8000653C;
    }   /* 16, 0, 0x8000653C */
label_80006564:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[5] & 0x0000000Fu;   /* andi. r6, r5, 0x000F */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[6]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80006568:;
    if ((cpu->cr & 0x20000000u) != 0u) return cpu->lr;   /* 12, 2 */
label_8000656C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->ctr = cpu->gpr[6];   /* mtctr r6 */
label_80006570:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[4] + (u32)(s32)-1; cpu->gpr[9] = mem_read8(cpu, ea); cpu->gpr[4] = ea; }   /* lbzu r9, -1(r4) */
label_80006574:;
    { u32 ea = cpu->gpr[12] + (u32)(s32)-1; mem_write8(cpu, ea, (u8)cpu->gpr[9]); cpu->gpr[12] = ea; }   /* stbu r9,-1(r12) */
label_80006578:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80006570u;   /* loop yield: hand the head back */
        goto label_80006570;
    }   /* 16, 0, 0x80006570 */
label_8000657C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    return cpu->lr;   /* blr */
label_80006580:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->ctr = cpu->gpr[5];   /* mtctr r5 */
label_80006584:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[4] + (u32)(s32)-1; cpu->gpr[9] = mem_read8(cpu, ea); cpu->gpr[4] = ea; }   /* lbzu r9, -1(r4) */
label_80006588:;
    { u32 ea = cpu->gpr[12] + (u32)(s32)-1; mem_write8(cpu, ea, (u8)cpu->gpr[9]); cpu->gpr[12] = ea; }   /* stbu r9,-1(r12) */
label_8000658C:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80006584u;   /* loop yield: hand the head back */
        goto label_80006584;
    }   /* 16, 0, 0x80006584 */
label_80006590:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    return cpu->lr;   /* blr */
}
