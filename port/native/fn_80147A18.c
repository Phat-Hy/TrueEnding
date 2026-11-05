/* Port of fn_80147A18 (0x80147A18, game_quest_reward.c) - 6 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80147A18  tls_native_fn_80147A18  pc  none  0x80094E2C	0x80147A48   # piece 0
// PORT-ROW: 0x80147A48  tls_native_fn_80147A48  pc  none  ret:36,yield:0x80147A80,yield:0x80147AB4   # piece 1 (returns the caller's lr from r1+36 - 4 columns?)
// PORT-ROW: 0x80147A60  tls_native_fn_80147A60  pc  none  ret:36,yield:0x80147A80,yield:0x80147AB4   # piece 2 (returns the caller's lr from r1+36 - 4 columns?)
// PORT-ROW: 0x80147A78  tls_native_fn_80147A78  pc  none  ret:36,yield:0x80147A80,yield:0x80147AB4   # piece 3 (returns the caller's lr from r1+36 - 4 columns?)
// PORT-ROW: 0x80147A98  tls_native_fn_80147A98  pc  none  ret:36,yield:0x80147A80,yield:0x80147AB4   # piece 4 (returns the caller's lr from r1+36 - 4 columns?)
// PORT-ROW: 0x80147AD0  tls_native_fn_80147AD0  pc  none  ret:36,yield:0x80147AB4   # piece 5 (returns the caller's lr from r1+36 - 4 columns?)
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

u32 tls_native_fn_80147A18(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[31]);   /* stw r31,28(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[30]);   /* stw r30,24(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[29]);   /* stw r29,20(r1) */
    cpu->gpr[29] = cpu->gpr[4];   /* or r29, r4, r4 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[28]);   /* stw r28,16(r1) */
    cpu->gpr[28] = cpu->gpr[3];   /* or r28, r3, r3 */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)5108, cpu->gpr[4]);   /* stw r4,5108(r3) */
    cpu->gpr[3] = cpu->gpr[3] + 176u;   /* addi r3,r3,176 */
    cpu->lr = 0x80147A48u;
    return 0x80094E2Cu;
}

u32 tls_native_fn_80147A48(CPUState* cpu) {
    goto label_80147A48;   /* the region is a graph: enter at the row's pc */
label_80147A48:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)1608);   /* lwz r3,1608(r28) */
label_80147A4C:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80147A50:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80147A78;   /* 12, 2, 0x80147A78 */
label_80147A54:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_80147A58:;
    cpu->gpr[3] = cpu->gpr[3] + 16u;   /* addi r3,r3,16 */
label_80147A5C:;
    cpu->lr = 0x80147A60u;   /* continuation of the call at 80147A5C */
    return 0x80094E2Cu;
label_80147A78:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[28] + 1664u;   /* addi r31,r28,1664 */
label_80147A7C:;
    cpu->gpr[30] = 0u;   /* li r30,0 */
label_80147A80:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r3,0(r31) */
label_80147A84:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80147A88:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80147A98;   /* 12, 2, 0x80147A98 */
label_80147A8C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_80147A90:;
    cpu->gpr[3] = cpu->gpr[3] + 36u;   /* addi r3,r3,36 */
label_80147A94:;
    cpu->lr = 0x80147A98u;   /* continuation of the call at 80147A94 */
    return 0x80094E2Cu;
label_80147A98:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 1u;   /* addi r30,r30,1 */
label_80147A9C:;
    cpu->gpr[31] = cpu->gpr[31] + 4u;   /* addi r31,r31,4 */
label_80147AA0:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r30, 0x0008 */
label_80147AA4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80147A80u;   /* loop yield: hand the head back */
        goto label_80147A80;
    }   /* 12, 0, 0x80147A80 */
label_80147AA8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[28];   /* or r31, r28, r28 */
label_80147AAC:;
    cpu->gpr[30] = 0u;   /* li r30,0 */
label_80147AB0:;
    goto label_80147AD8;   /* b 0x80147AD8 */
label_80147AB4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)1704);   /* lwz r3,1704(r31) */
label_80147AB8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)988);   /* lwz r0,988(r3) */
label_80147ABC:;
    { u32 value = cpu->gpr[0]; bool ca;
      if (31u == 0u) ca = false;
      else ca = (value & 0x80000000u) && ((value << (32u - 31u)) != 0);
      cpu->gpr[0] = (u32)((s32)value >> 31u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80147AC0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80147AD0;   /* 12, 2, 0x80147AD0 */
label_80147AC4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_80147AC8:;
    cpu->gpr[3] = cpu->gpr[3] + 4u;   /* addi r3,r3,4 */
label_80147ACC:;
    cpu->lr = 0x80147AD0u;   /* continuation of the call at 80147ACC */
    return 0x80094E2Cu;
label_80147AD0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] + 4u;   /* addi r31,r31,4 */
label_80147AD4:;
    cpu->gpr[30] = cpu->gpr[30] + 1u;   /* addi r30,r30,1 */
label_80147AD8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)1700);   /* lwz r0,1700(r28) */
label_80147ADC:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_80147AE0:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80147AB4u;   /* loop yield: hand the head back */
        goto label_80147AB4;
    }   /* 12, 0, 0x80147AB4 */
label_80147AE4:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_80147AE8:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_80147AEC:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_80147AF0:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_80147AF4:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r28,16(r1) */
label_80147AF8:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80147AFC:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_80147B00:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80147A60(CPUState* cpu) {
    goto label_80147A60;   /* the region is a graph: enter at the row's pc */
label_80147A60:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)1612);   /* lwz r3,1612(r28) */
label_80147A64:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80147A68:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80147A78;   /* 12, 2, 0x80147A78 */
label_80147A6C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_80147A70:;
    cpu->gpr[3] = cpu->gpr[3] + 16u;   /* addi r3,r3,16 */
label_80147A74:;
    cpu->lr = 0x80147A78u;   /* continuation of the call at 80147A74 */
    return 0x80094E2Cu;
label_80147A78:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[28] + 1664u;   /* addi r31,r28,1664 */
label_80147A7C:;
    cpu->gpr[30] = 0u;   /* li r30,0 */
label_80147A80:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r3,0(r31) */
label_80147A84:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80147A88:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80147A98;   /* 12, 2, 0x80147A98 */
label_80147A8C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_80147A90:;
    cpu->gpr[3] = cpu->gpr[3] + 36u;   /* addi r3,r3,36 */
label_80147A94:;
    cpu->lr = 0x80147A98u;   /* continuation of the call at 80147A94 */
    return 0x80094E2Cu;
label_80147A98:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 1u;   /* addi r30,r30,1 */
label_80147A9C:;
    cpu->gpr[31] = cpu->gpr[31] + 4u;   /* addi r31,r31,4 */
label_80147AA0:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r30, 0x0008 */
label_80147AA4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80147A80u;   /* loop yield: hand the head back */
        goto label_80147A80;
    }   /* 12, 0, 0x80147A80 */
label_80147AA8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[28];   /* or r31, r28, r28 */
label_80147AAC:;
    cpu->gpr[30] = 0u;   /* li r30,0 */
label_80147AB0:;
    goto label_80147AD8;   /* b 0x80147AD8 */
label_80147AB4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)1704);   /* lwz r3,1704(r31) */
label_80147AB8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)988);   /* lwz r0,988(r3) */
label_80147ABC:;
    { u32 value = cpu->gpr[0]; bool ca;
      if (31u == 0u) ca = false;
      else ca = (value & 0x80000000u) && ((value << (32u - 31u)) != 0);
      cpu->gpr[0] = (u32)((s32)value >> 31u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80147AC0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80147AD0;   /* 12, 2, 0x80147AD0 */
label_80147AC4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_80147AC8:;
    cpu->gpr[3] = cpu->gpr[3] + 4u;   /* addi r3,r3,4 */
label_80147ACC:;
    cpu->lr = 0x80147AD0u;   /* continuation of the call at 80147ACC */
    return 0x80094E2Cu;
label_80147AD0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] + 4u;   /* addi r31,r31,4 */
label_80147AD4:;
    cpu->gpr[30] = cpu->gpr[30] + 1u;   /* addi r30,r30,1 */
label_80147AD8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)1700);   /* lwz r0,1700(r28) */
label_80147ADC:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_80147AE0:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80147AB4u;   /* loop yield: hand the head back */
        goto label_80147AB4;
    }   /* 12, 0, 0x80147AB4 */
label_80147AE4:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_80147AE8:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_80147AEC:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_80147AF0:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_80147AF4:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r28,16(r1) */
label_80147AF8:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80147AFC:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_80147B00:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80147A78(CPUState* cpu) {
    goto label_80147A78;   /* the region is a graph: enter at the row's pc */
label_80147A78:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[28] + 1664u;   /* addi r31,r28,1664 */
label_80147A7C:;
    cpu->gpr[30] = 0u;   /* li r30,0 */
label_80147A80:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r3,0(r31) */
label_80147A84:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80147A88:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80147A98;   /* 12, 2, 0x80147A98 */
label_80147A8C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_80147A90:;
    cpu->gpr[3] = cpu->gpr[3] + 36u;   /* addi r3,r3,36 */
label_80147A94:;
    cpu->lr = 0x80147A98u;   /* continuation of the call at 80147A94 */
    return 0x80094E2Cu;
label_80147A98:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 1u;   /* addi r30,r30,1 */
label_80147A9C:;
    cpu->gpr[31] = cpu->gpr[31] + 4u;   /* addi r31,r31,4 */
label_80147AA0:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r30, 0x0008 */
label_80147AA4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80147A80u;   /* loop yield: hand the head back */
        goto label_80147A80;
    }   /* 12, 0, 0x80147A80 */
label_80147AA8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[28];   /* or r31, r28, r28 */
label_80147AAC:;
    cpu->gpr[30] = 0u;   /* li r30,0 */
label_80147AB0:;
    goto label_80147AD8;   /* b 0x80147AD8 */
label_80147AB4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)1704);   /* lwz r3,1704(r31) */
label_80147AB8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)988);   /* lwz r0,988(r3) */
label_80147ABC:;
    { u32 value = cpu->gpr[0]; bool ca;
      if (31u == 0u) ca = false;
      else ca = (value & 0x80000000u) && ((value << (32u - 31u)) != 0);
      cpu->gpr[0] = (u32)((s32)value >> 31u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80147AC0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80147AD0;   /* 12, 2, 0x80147AD0 */
label_80147AC4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_80147AC8:;
    cpu->gpr[3] = cpu->gpr[3] + 4u;   /* addi r3,r3,4 */
label_80147ACC:;
    cpu->lr = 0x80147AD0u;   /* continuation of the call at 80147ACC */
    return 0x80094E2Cu;
label_80147AD0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] + 4u;   /* addi r31,r31,4 */
label_80147AD4:;
    cpu->gpr[30] = cpu->gpr[30] + 1u;   /* addi r30,r30,1 */
label_80147AD8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)1700);   /* lwz r0,1700(r28) */
label_80147ADC:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_80147AE0:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80147AB4u;   /* loop yield: hand the head back */
        goto label_80147AB4;
    }   /* 12, 0, 0x80147AB4 */
label_80147AE4:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_80147AE8:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_80147AEC:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_80147AF0:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_80147AF4:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r28,16(r1) */
label_80147AF8:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80147AFC:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_80147B00:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80147A98(CPUState* cpu) {
    goto label_80147A98;   /* the region is a graph: enter at the row's pc */
label_80147A80:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r3,0(r31) */
label_80147A84:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80147A88:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80147A98;   /* 12, 2, 0x80147A98 */
label_80147A8C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_80147A90:;
    cpu->gpr[3] = cpu->gpr[3] + 36u;   /* addi r3,r3,36 */
label_80147A94:;
    cpu->lr = 0x80147A98u;   /* continuation of the call at 80147A94 */
    return 0x80094E2Cu;
label_80147A98:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 1u;   /* addi r30,r30,1 */
label_80147A9C:;
    cpu->gpr[31] = cpu->gpr[31] + 4u;   /* addi r31,r31,4 */
label_80147AA0:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r30, 0x0008 */
label_80147AA4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80147A80u;   /* loop yield: hand the head back */
        goto label_80147A80;
    }   /* 12, 0, 0x80147A80 */
label_80147AA8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[28];   /* or r31, r28, r28 */
label_80147AAC:;
    cpu->gpr[30] = 0u;   /* li r30,0 */
label_80147AB0:;
    goto label_80147AD8;   /* b 0x80147AD8 */
label_80147AB4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)1704);   /* lwz r3,1704(r31) */
label_80147AB8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)988);   /* lwz r0,988(r3) */
label_80147ABC:;
    { u32 value = cpu->gpr[0]; bool ca;
      if (31u == 0u) ca = false;
      else ca = (value & 0x80000000u) && ((value << (32u - 31u)) != 0);
      cpu->gpr[0] = (u32)((s32)value >> 31u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80147AC0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80147AD0;   /* 12, 2, 0x80147AD0 */
label_80147AC4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_80147AC8:;
    cpu->gpr[3] = cpu->gpr[3] + 4u;   /* addi r3,r3,4 */
label_80147ACC:;
    cpu->lr = 0x80147AD0u;   /* continuation of the call at 80147ACC */
    return 0x80094E2Cu;
label_80147AD0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] + 4u;   /* addi r31,r31,4 */
label_80147AD4:;
    cpu->gpr[30] = cpu->gpr[30] + 1u;   /* addi r30,r30,1 */
label_80147AD8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)1700);   /* lwz r0,1700(r28) */
label_80147ADC:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_80147AE0:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80147AB4u;   /* loop yield: hand the head back */
        goto label_80147AB4;
    }   /* 12, 0, 0x80147AB4 */
label_80147AE4:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_80147AE8:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_80147AEC:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_80147AF0:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_80147AF4:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r28,16(r1) */
label_80147AF8:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80147AFC:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_80147B00:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80147AD0(CPUState* cpu) {
    goto label_80147AD0;   /* the region is a graph: enter at the row's pc */
label_80147AB4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)1704);   /* lwz r3,1704(r31) */
label_80147AB8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)988);   /* lwz r0,988(r3) */
label_80147ABC:;
    { u32 value = cpu->gpr[0]; bool ca;
      if (31u == 0u) ca = false;
      else ca = (value & 0x80000000u) && ((value << (32u - 31u)) != 0);
      cpu->gpr[0] = (u32)((s32)value >> 31u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80147AC0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80147AD0;   /* 12, 2, 0x80147AD0 */
label_80147AC4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_80147AC8:;
    cpu->gpr[3] = cpu->gpr[3] + 4u;   /* addi r3,r3,4 */
label_80147ACC:;
    cpu->lr = 0x80147AD0u;   /* continuation of the call at 80147ACC */
    return 0x80094E2Cu;
label_80147AD0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] + 4u;   /* addi r31,r31,4 */
label_80147AD4:;
    cpu->gpr[30] = cpu->gpr[30] + 1u;   /* addi r30,r30,1 */
label_80147AD8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)1700);   /* lwz r0,1700(r28) */
label_80147ADC:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_80147AE0:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80147AB4u;   /* loop yield: hand the head back */
        goto label_80147AB4;
    }   /* 12, 0, 0x80147AB4 */
label_80147AE4:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_80147AE8:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_80147AEC:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_80147AF0:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_80147AF4:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r28,16(r1) */
label_80147AF8:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80147AFC:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_80147B00:;
    return cpu->lr;   /* blr */
}
