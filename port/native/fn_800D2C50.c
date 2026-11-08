/* Port of atn_Task_resume (0x800D2C50, game_task.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800D2C50  tls_native_fn_800D2C50  pc  none  yield:0x800D2C50,yield:0x800D2C74,yield:0x800D2CBC,yield:0x800D2D04,selfdc   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_800D2C50(CPUState* cpu) {
    goto label_800D2C50;   /* the region is a graph: enter at the row's pc */
label_800D2C50:;
    cpu->downcount -= 17u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-48; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -48(r1) */
label_800D2C54:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800D2C58:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
label_800D2C5C:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)20; for (u32 k = 25u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 25u), cpu->gpr[k]); }   /* stmw r25, 20(r1) */
label_800D2C60:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)24);   /* lwz r31,24(r3) */
label_800D2C64:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 0 */
label_800D2C68:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D2D68;   /* 12, 2, 0x800D2D68 */
label_800D2C6C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[30] = 0xDEAD0000u;   /* lis r30,-8531 */
label_800D2C70:;
    cpu->gpr[27] = cpu->gpr[30] + 4u;   /* addi r27,r30,4 */
label_800D2C74:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)56);   /* lwz r3,56(r31) */
label_800D2C78:;
    cpu->gpr[0] = cpu->gpr[3] & cpu->gpr[27];   /* and. r0, r3, r27 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800D2C7C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800D2D5C;   /* 4, 2, 0x800D2D5C */
label_800D2C80:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] & 0x00000022u;   /* andi. r0, r3, 0x0022 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800D2C84:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(34u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0022 */
label_800D2C88:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800D2CA0;   /* 4, 2, 0x800D2CA0 */
label_800D2C8C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r12,0(r31) */
label_800D2C90:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_800D2C94:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[12] + (u32)(s32)20);   /* lwz r12,20(r12) */
label_800D2C98:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_800D2C9C:;
    cpu->lr = 0x800D2CA0u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_800D2CA0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)56);   /* lwz r0,56(r31) */
label_800D2CA4:;
    cpu->gpr[28] = cpu->gpr[30] + 4u;   /* addi r28,r30,4 */
label_800D2CA8:;
    cpu->gpr[0] = cpu->gpr[0] & cpu->gpr[28];   /* and. r0, r0, r28 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800D2CAC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800D2D5C;   /* 4, 2, 0x800D2D5C */
label_800D2CB0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[25] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)24);   /* lwz r25,24(r31) */
label_800D2CB4:;
    { s32 val_a = (s32)(cpu->gpr[25]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r25, 0 */
label_800D2CB8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D2D5C;   /* 12, 2, 0x800D2D5C */
label_800D2CBC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)56);   /* lwz r3,56(r25) */
label_800D2CC0:;
    cpu->gpr[0] = cpu->gpr[3] & cpu->gpr[28];   /* and. r0, r3, r28 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800D2CC4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800D2D50;   /* 4, 2, 0x800D2D50 */
label_800D2CC8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] & 0x00000022u;   /* andi. r0, r3, 0x0022 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800D2CCC:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(34u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0022 */
label_800D2CD0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800D2CE8;   /* 4, 2, 0x800D2CE8 */
label_800D2CD4:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)0);   /* lwz r12,0(r25) */
label_800D2CD8:;
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
label_800D2CDC:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[12] + (u32)(s32)20);   /* lwz r12,20(r12) */
label_800D2CE0:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_800D2CE4:;
    cpu->lr = 0x800D2CE8u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_800D2CE8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)56);   /* lwz r0,56(r25) */
label_800D2CEC:;
    cpu->gpr[29] = cpu->gpr[30] + 4u;   /* addi r29,r30,4 */
label_800D2CF0:;
    cpu->gpr[0] = cpu->gpr[0] & cpu->gpr[29];   /* and. r0, r0, r29 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800D2CF4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800D2D50;   /* 4, 2, 0x800D2D50 */
label_800D2CF8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)24);   /* lwz r26,24(r25) */
label_800D2CFC:;
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 0 */
label_800D2D00:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D2D50;   /* 12, 2, 0x800D2D50 */
label_800D2D04:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)56);   /* lwz r3,56(r26) */
label_800D2D08:;
    cpu->gpr[0] = cpu->gpr[3] & cpu->gpr[29];   /* and. r0, r3, r29 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800D2D0C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800D2D44;   /* 4, 2, 0x800D2D44 */
label_800D2D10:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] & 0x00000022u;   /* andi. r0, r3, 0x0022 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800D2D14:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(34u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0022 */
label_800D2D18:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800D2D30;   /* 4, 2, 0x800D2D30 */
label_800D2D1C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)0);   /* lwz r12,0(r26) */
label_800D2D20:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_800D2D24:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[12] + (u32)(s32)20);   /* lwz r12,20(r12) */
label_800D2D28:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_800D2D2C:;
    cpu->lr = 0x800D2D30u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_800D2D30:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)56);   /* lwz r0,56(r26) */
label_800D2D34:;
    cpu->gpr[0] = cpu->gpr[0] & cpu->gpr[29];   /* and. r0, r0, r29 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800D2D38:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800D2D44;   /* 4, 2, 0x800D2D44 */
label_800D2D3C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_800D2D40:;
    cpu->lr = 0x800D2D44u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800D2C50u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x800D2C50u, &tls_cyc);   /* in-block call 0x800D2C50 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x800D2D44u))
        return 0x800D2D44u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_800D2D44:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)28);   /* lwz r26,28(r26) */
label_800D2D48:;
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 0 */
label_800D2D4C:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800D2D04u;   /* loop yield: hand the head back */
        goto label_800D2D04;
    }   /* 4, 2, 0x800D2D04 */
label_800D2D50:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[25] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)28);   /* lwz r25,28(r25) */
label_800D2D54:;
    { s32 val_a = (s32)(cpu->gpr[25]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r25, 0 */
label_800D2D58:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800D2CBCu;   /* loop yield: hand the head back */
        goto label_800D2CBC;
    }   /* 4, 2, 0x800D2CBC */
label_800D2D5C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)28);   /* lwz r31,28(r31) */
label_800D2D60:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 0 */
label_800D2D64:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800D2C74u;   /* loop yield: hand the head back */
        goto label_800D2C74;
    }   /* 4, 2, 0x800D2C74 */
label_800D2D68:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)20; for (u32 k = 25u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 25u)); }   /* lmw r25, 20(r1) */
label_800D2D6C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_800D2D70:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800D2D74:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_800D2D78:;
    return cpu->lr;   /* blr */
}
