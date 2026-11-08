/* Port of GXBegin (0x80614790, recomp/native/80614790_GXBegin.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80614790  tls_native_fn_80614790  pc  none  yield:0x80614510,yield:0x80614854,yield:0x8061489C,selfdc   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80614790(CPUState* cpu) {
    goto label_80614790;   /* the region is a graph: enter at the row's pc */
label_80614790:;
    cpu->downcount -= 14u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
label_80614794:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80614798:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
label_8061479C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[31]);   /* stw r31,28(r1) */
label_806147A0:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r31,376(r2) */
label_806147A4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[30]);   /* stw r30,24(r1) */
label_806147A8:;
    cpu->gpr[30] = cpu->gpr[5];   /* or r30, r5, r5 */
label_806147AC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[29]);   /* stw r29,20(r1) */
label_806147B0:;
    cpu->gpr[29] = cpu->gpr[4];   /* or r29, r4, r4 */
label_806147B4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[28]);   /* stw r28,16(r1) */
label_806147B8:;
    cpu->gpr[28] = cpu->gpr[3];   /* or r28, r3, r3 */
label_806147BC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)1532);   /* lwz r0,1532(r31) */
label_806147C0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_806147C4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806147CC;   /* 12, 2, 0x806147CC */
label_806147C8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x806147CCu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x80614510u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x80614510u, &tls_cyc);   /* in-block call 0x80614510 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x806147CCu))
        return 0x806147CCu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_806147CC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r0,0(r31) */
label_806147D0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_806147D4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806148AC;   /* 4, 2, 0x806148AC */
label_806147D8:;
    cpu->downcount -= 15u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r7,376(r2) */
label_806147DC:;
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_806147E0:;
    cpu->gpr[0] = 152u;   /* li r0,152 */
label_806147E4:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_806147E8:;
    cpu->gpr[5] = mem_read16(cpu, cpu->gpr[7] + (u32)(s32)4);   /* lhz r5,4(r7) */
label_806147EC:;
    cpu->gpr[4] = mem_read16(cpu, cpu->gpr[7] + (u32)(s32)6);   /* lhz r4,6(r7) */
label_806147F0:;
    cpu->gpr[5] = (u32)((s32)cpu->gpr[5] * (s32)cpu->gpr[4]);   /* mullw. r5, r5, r4 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[5]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806147F4:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r3) */
label_806147F8:;
    cpu->gpr[0] = mem_read16(cpu, cpu->gpr[7] + (u32)(s32)4);   /* lhz r0,4(r7) */
label_806147FC:;
    mem_write16(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u16)cpu->gpr[0]);   /* sth r0,-32768(r3) */
label_80614800:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806148A4;   /* 12, 2, 0x806148A4 */
label_80614804:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[5] + 3u;   /* addi r3,r5,3 */
label_80614808:;
    cpu->gpr[7] = cpu->gpr[5] + 4294967264u;   /* addi r7,r5,-32 */
label_8061480C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 30) & 0x3FFFFFFFu;   /* rlwinm r0, r3, 30, 2, 31 */
label_80614810:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0008 */
label_80614814:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8061487C;   /* 4, 1, 0x8061487C */
label_80614818:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[3]); u32 val_b = (u32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r3, 0x0003 */
label_8061481C:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80614820:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_80614830;   /* 12, 0, 0x80614830 */
label_80614824:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[5]); u32 val_b = (u32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r5, r3 */
label_80614828:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80614830;   /* 12, 1, 0x80614830 */
label_8061482C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_80614830:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80614834:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8061487C;   /* 12, 2, 0x8061487C */
label_80614838:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[7] + 31u;   /* addi r0,r7,31 */
label_8061483C:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80614840:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm r0, r0, 27, 5, 31 */
label_80614844:;
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_80614848:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_8061484C:;
    { u32 val_a = (u32)(cpu->gpr[7]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r7, 0x0000 */
label_80614850:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8061487C;   /* 4, 1, 0x8061487C */
label_80614854:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[4]);   /* stw r4,-32768(r3) */
label_80614858:;
    cpu->gpr[6] = cpu->gpr[6] + 32u;   /* addi r6,r6,32 */
label_8061485C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[4]);   /* stw r4,-32768(r3) */
label_80614860:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[4]);   /* stw r4,-32768(r3) */
label_80614864:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[4]);   /* stw r4,-32768(r3) */
label_80614868:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[4]);   /* stw r4,-32768(r3) */
label_8061486C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[4]);   /* stw r4,-32768(r3) */
label_80614870:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[4]);   /* stw r4,-32768(r3) */
label_80614874:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[4]);   /* stw r4,-32768(r3) */
label_80614878:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80614854u;   /* loop yield: hand the head back */
        goto label_80614854;
    }   /* 16, 0, 0x80614854 */
label_8061487C:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[5] + 3u;   /* addi r0,r5,3 */
label_80614880:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80614884:;
    cpu->gpr[0] = cpu->gpr[0] - cpu->gpr[6];   /* subf r0, r6, r0 */
label_80614888:;
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_8061488C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 30) & 0x3FFFFFFFu;   /* rlwinm r0, r0, 30, 2, 31 */
label_80614890:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_80614894:;
    { u32 val_a = (u32)(cpu->gpr[6]); u32 val_b = (u32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r6, r5 */
label_80614898:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_806148A4;   /* 4, 0, 0x806148A4 */
label_8061489C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[4]);   /* stw r4,-32768(r3) */
label_806148A0:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8061489Cu;   /* loop yield: hand the head back */
        goto label_8061489C;
    }   /* 16, 0, 0x8061489C */
label_806148A4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_806148A8:;
    mem_write16(cpu, cpu->gpr[31] + (u32)(s32)2, (u16)cpu->gpr[0]);   /* sth r0,2(r31) */
label_806148AC:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_806148B0:;
    cpu->gpr[0] = cpu->gpr[29] | cpu->gpr[28];   /* or r0, r29, r28 */
label_806148B4:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r3) */
label_806148B8:;
    mem_write16(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u16)cpu->gpr[30]);   /* sth r30,-32768(r3) */
label_806148BC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_806148C0:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_806148C4:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_806148C8:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_806148CC:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r28,16(r1) */
label_806148D0:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_806148D4:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_806148D8:;
    return cpu->lr;   /* blr */
}
