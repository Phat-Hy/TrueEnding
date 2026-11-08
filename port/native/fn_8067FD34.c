/* Port of __pformatter (0x8067FD34, game_format.c) - 30 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 1 pieces are REFUSED rather than approximated. A piece that contains a branch is emitted as a
 * REGION (5c.46 AP-DH): the whole instruction set every path reaches, rendered as C control flow,
 * with each exit the body's own hand-over - so one row covers a piece that can end at any one of
 * several calls, or at a call on one path and its own return on another.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x8067FD34  tls_native_fn_8067FD34  pc  none   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x8067FD9C  tls_native_fn_8067FD9C  pc  none  dyn   # piece 2 (indirect exit: the body returns the target it computes)
// PORT-ROW: 0x8067FE50  tls_native_fn_8067FE50  pc  none  yield:0x8067EBB8,yield:0x8067EDF8,selfdc   # piece 3 (returns cpu->lr)
// PORT-ROW: 0x8067FE6C  tls_native_fn_8067FE6C  pc  none  yield:0x8067EBB8,yield:0x8067EDF8,selfdc   # piece 4 (returns cpu->lr)
// PORT-ROW: 0x8067FE8C  tls_native_fn_8067FE8C  pc  none  yield:0x8067EBB8,yield:0x8067EDF8,selfdc   # piece 5 (returns cpu->lr)
// PORT-ROW: 0x8067FEAC  tls_native_fn_8067FEAC  pc  none  yield:0x8067EBB8,yield:0x8067EDF8,selfdc   # piece 6 (returns cpu->lr)
// PORT-ROW: 0x8067FEC8  tls_native_fn_8067FEC8  pc  none  yield:0x8067EBB8,yield:0x8067EDF8,selfdc   # piece 7 (returns cpu->lr)
// PORT-ROW: 0x8067FEDC  tls_native_fn_8067FEDC  pc  none  yield:0x8067EBB8,yield:0x8067EDF8,selfdc   # piece 8 (returns cpu->lr)
// PORT-ROW: 0x8067FFAC  tls_native_fn_8067FFAC  pc  none  yield:0x8067EBB8,yield:0x8067EDF8,selfdc   # piece 9 (returns cpu->lr)
// PORT-ROW: 0x8067FFC8  tls_native_fn_8067FFC8  pc  none  yield:0x8067EBB8,yield:0x8067EDF8,selfdc   # piece 10 (returns cpu->lr)
// PORT-ROW: 0x8067FFE8  tls_native_fn_8067FFE8  pc  none  yield:0x8067EBB8,yield:0x8067EDF8,selfdc   # piece 11 (returns cpu->lr)
// PORT-ROW: 0x80680008  tls_native_fn_80680008  pc  none  yield:0x8067EBB8,yield:0x8067EDF8,selfdc   # piece 12 (returns cpu->lr)
// PORT-ROW: 0x80680024  tls_native_fn_80680024  pc  none  yield:0x8067EBB8,yield:0x8067EDF8,selfdc   # piece 13 (returns cpu->lr)
// PORT-ROW: 0x80680038  tls_native_fn_80680038  pc  none  yield:0x8067EBB8,yield:0x8067EDF8,selfdc   # piece 14 (returns cpu->lr)
// PORT-ROW: 0x80680108  tls_native_fn_80680108  pc  none  yield:0x8067F598,selfdc   # piece 15 (returns cpu->lr)
// PORT-ROW: 0x8068011C  tls_native_fn_8068011C  pc  none  yield:0x8067F598,selfdc   # piece 16 (returns cpu->lr)
// PORT-ROW: 0x80680178  tls_native_fn_80680178  pc  none  yield:0x8067F0A8,selfdc   # piece 17 (returns cpu->lr)
// PORT-ROW: 0x8068018C  tls_native_fn_8068018C  pc  none  yield:0x8067F0A8,selfdc   # piece 18 (returns cpu->lr)
// PORT-ROW: 0x806801C0  tls_native_fn_806801C0  pc  none  ret:724,yield:0x80680504,yield:0x8068057C   # piece 19 (returns the caller's lr from r1+724 - 4 columns?)
// PORT-ROW: 0x806801E8  tls_native_fn_806801E8  pc  none   # piece 20 (returns cpu->lr)
// PORT-ROW: 0x8068020C  tls_native_fn_8068020C  pc  none  ret:724   # piece 21 (returns the caller's lr from r1+724 - 4 columns?)
// PORT-ROW: 0x8068022C  tls_native_fn_8068022C  pc  none  ret:724,yield:0x80680504,yield:0x8068057C   # piece 22 (returns the caller's lr from r1+724 - 4 columns?)
// PORT-ROW: 0x80680248  tls_native_fn_80680248  pc  none  ret:724,yield:0x80680504,yield:0x8068057C   # piece 23 (returns the caller's lr from r1+724 - 4 columns?)
// PORT-ROW: 0x8068026C  tls_native_fn_8068026C  pc  none  ret:724   # piece 24 (returns the caller's lr from r1+724 - 4 columns?)
// PORT-ROW: 0x806802D4  tls_native_fn_806802D4  pc  none  ret:724,yield:0x80680504,yield:0x8068057C   # piece 25 (returns the caller's lr from r1+724 - 4 columns?)
// PORT-ROW: 0x806802EC  tls_native_fn_806802EC  pc  none  ret:724,yield:0x80680504,yield:0x8068057C   # piece 26 (returns the caller's lr from r1+724 - 4 columns?)
// PORT-ROW: 0x80680300  tls_native_fn_80680300  pc  none  ret:724   # piece 27 (returns the caller's lr from r1+724 - 4 columns?)
// PORT-ROW: 0x8068031C  tls_native_fn_8068031C  pc  none  ret:724   # piece 28 (returns the caller's lr from r1+724 - 4 columns?)
// PORT-ROW: 0x806803BC  tls_native_fn_806803BC  pc  none  ret:724,yield:0x80680504,yield:0x8068057C   # piece 29 (returns the caller's lr from r1+724 - 4 columns?)
// PORT-ROW: 0x806803E4  tls_native_fn_806803E4  pc  none  ret:724,dyn   # piece 30 (returns the caller's lr from r1+724 - 4 columns?)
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

u32 tls_native_fn_8067FD34(CPUState* cpu) {
    goto label_8067FD34;   /* the region is a graph: enter at the row's pc */
label_8067FD34:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-720; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -720(r1) */
label_8067FD38:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8067FD3C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)724, cpu->gpr[0]);   /* stw r0,724(r1) */
label_8067FD40:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)652; for (u32 k = 15u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 15u), cpu->gpr[k]); }   /* stmw r15, 652(r1) */
label_8067FD44:;
    cpu->gpr[24] = 32u;   /* li r24,32 */
label_8067FD48:;
    cpu->gpr[22] = 0x80760000u;   /* lis r22,-32650 */
label_8067FD4C:;
    cpu->gpr[25] = cpu->gpr[3];   /* or r25, r3, r3 */
label_8067FD50:;
    cpu->gpr[26] = cpu->gpr[4];   /* or r26, r4, r4 */
label_8067FD54:;
    cpu->gpr[15] = cpu->gpr[5];   /* or r15, r5, r5 */
label_8067FD58:;
    cpu->gpr[27] = cpu->gpr[6];   /* or r27, r6, r6 */
label_8067FD5C:;
    cpu->gpr[28] = cpu->gpr[7];   /* or r28, r7, r7 */
label_8067FD60:;
    cpu->gpr[22] = cpu->gpr[22] + 22592u;   /* addi r22,r22,22592 */
label_8067FD64:;
    cpu->gpr[21] = cpu->gpr[1] + 639u;   /* addi r21,r1,639 */
label_8067FD68:;
    cpu->gpr[17] = 0u;   /* li r17,0 */
label_8067FD6C:;
    cpu->gpr[20] = 0x807C0000u;   /* lis r20,-32644 */
label_8067FD70:;
    cpu->gpr[23] = 37u;   /* li r23,37 */
label_8067FD74:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)9, (u8)cpu->gpr[24]);   /* stb r24,9(r1) */
label_8067FD78:;
    return 0x806805BCu;   /* b 0x806805BC */
}

u32 tls_native_fn_8067FD9C(CPUState* cpu) {
    goto label_8067FD9C;   /* the region is a graph: enter at the row's pc */
label_8067FD9C:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8067FDA0:;
    cpu->gpr[5] = cpu->gpr[3];   /* or r5, r3, r3 */
label_8067FDA4:;
    cpu->gpr[17] = cpu->gpr[17] + cpu->gpr[3];   /* add r17, r17, r3 */
label_8067FDA8:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x806805C8u;   /* 12, 2, 0x806805C8 */
label_8067FDAC:;
    cpu->gpr[12] = cpu->gpr[25];   /* or r12, r25, r25 */
label_8067FDB0:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_8067FDB4:;
    cpu->gpr[4] = cpu->gpr[15];   /* or r4, r15, r15 */
label_8067FDB8:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_8067FDBC:;
    cpu->lr = 0x8067FDC0u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
}

u32 tls_native_fn_8067FE50(CPUState* cpu) {
    goto label_8067FE50;   /* the region is a graph: enter at the row's pc */
label_8067FE50:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r31,0(r3) */
label_8067FE54:;
    goto label_8067FEE0;   /* b 0x8067FEE0 */
label_8067FEE0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lbz r0,116(r1) */
label_8067FEE4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_8067FEE8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067FEF0;   /* 4, 2, 0x8067FEF0 */
label_8067FEEC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[31] = (u32)(s32)(s16)cpu->gpr[31];   /* extsh r31, r31 */
label_8067FEF0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0001 */
label_8067FEF4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067FEFC;   /* 4, 2, 0x8067FEFC */
label_8067FEF8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[31] = (u32)(s32)(s8)cpu->gpr[31];   /* extsb r31, r31 */
label_8067FEFC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_8067FF00:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067FF0C;   /* 12, 2, 0x8067FF0C */
label_8067FF04:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0006 */
label_8067FF08:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067FF50;   /* 4, 2, 0x8067FF50 */
label_8067FF0C:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r9,112(r1) */
label_8067FF10:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_8067FF14:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r8,116(r1) */
label_8067FF18:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_8067FF1C:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r7,120(r1) */
label_8067FF20:;
    cpu->gpr[5] = cpu->gpr[1] + 640u;   /* addi r5,r1,640 */
label_8067FF24:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_8067FF28:;
    cpu->gpr[6] = cpu->gpr[1] + 96u;   /* addi r6,r1,96 */
label_8067FF2C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->gpr[9]);   /* stw r9,96(r1) */
label_8067FF30:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)100, cpu->gpr[8]);   /* stw r8,100(r1) */
label_8067FF34:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)104, cpu->gpr[7]);   /* stw r7,104(r1) */
label_8067FF38:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)108, cpu->gpr[0]);   /* stw r0,108(r1) */
label_8067FF3C:;
    cpu->lr = 0x8067FF40u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8067EDF8u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8067EDF8u, &tls_cyc);   /* in-block call 0x8067EDF8 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8067FF40u))
        return 0x8067FF40u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8067FF40:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8067FF44:;
    cpu->gpr[18] = cpu->gpr[3];   /* or r18, r3, r3 */
label_8067FF48:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x806803DCu;   /* 12, 2, 0x806803DC */
label_8067FF4C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8067FF8C;   /* b 0x8067FF8C */
label_8067FF50:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r8,112(r1) */
label_8067FF54:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_8067FF58:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r7,116(r1) */
label_8067FF5C:;
    cpu->gpr[4] = cpu->gpr[1] + 640u;   /* addi r4,r1,640 */
label_8067FF60:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r6,120(r1) */
label_8067FF64:;
    cpu->gpr[5] = cpu->gpr[1] + 80u;   /* addi r5,r1,80 */
label_8067FF68:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_8067FF6C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)80, cpu->gpr[8]);   /* stw r8,80(r1) */
label_8067FF70:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[7]);   /* stw r7,84(r1) */
label_8067FF74:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)88, cpu->gpr[6]);   /* stw r6,88(r1) */
label_8067FF78:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)92, cpu->gpr[0]);   /* stw r0,92(r1) */
label_8067FF7C:;
    cpu->lr = 0x8067FF80u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8067EBB8u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8067EBB8u, &tls_cyc);   /* in-block call 0x8067EBB8 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8067FF80u))
        return 0x8067FF80u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8067FF80:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8067FF84:;
    cpu->gpr[18] = cpu->gpr[3];   /* or r18, r3, r3 */
label_8067FF88:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x806803DCu;   /* 12, 2, 0x806803DC */
label_8067FF8C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[19] = cpu->gpr[21] - cpu->gpr[18];   /* subf r19, r18, r21 */
label_8067FF90:;
    return 0x80680420u;   /* b 0x80680420 */
}

u32 tls_native_fn_8067FE6C(CPUState* cpu) {
    goto label_8067FE6C;   /* the region is a graph: enter at the row's pc */
label_8067FE6C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r30,0(r3) */
label_8067FE70:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r29,4(r3) */
label_8067FE74:;
    goto label_8067FEE0;   /* b 0x8067FEE0 */
label_8067FEE0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lbz r0,116(r1) */
label_8067FEE4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_8067FEE8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067FEF0;   /* 4, 2, 0x8067FEF0 */
label_8067FEEC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[31] = (u32)(s32)(s16)cpu->gpr[31];   /* extsh r31, r31 */
label_8067FEF0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0001 */
label_8067FEF4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067FEFC;   /* 4, 2, 0x8067FEFC */
label_8067FEF8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[31] = (u32)(s32)(s8)cpu->gpr[31];   /* extsb r31, r31 */
label_8067FEFC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_8067FF00:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067FF0C;   /* 12, 2, 0x8067FF0C */
label_8067FF04:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0006 */
label_8067FF08:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067FF50;   /* 4, 2, 0x8067FF50 */
label_8067FF0C:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r9,112(r1) */
label_8067FF10:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_8067FF14:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r8,116(r1) */
label_8067FF18:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_8067FF1C:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r7,120(r1) */
label_8067FF20:;
    cpu->gpr[5] = cpu->gpr[1] + 640u;   /* addi r5,r1,640 */
label_8067FF24:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_8067FF28:;
    cpu->gpr[6] = cpu->gpr[1] + 96u;   /* addi r6,r1,96 */
label_8067FF2C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->gpr[9]);   /* stw r9,96(r1) */
label_8067FF30:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)100, cpu->gpr[8]);   /* stw r8,100(r1) */
label_8067FF34:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)104, cpu->gpr[7]);   /* stw r7,104(r1) */
label_8067FF38:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)108, cpu->gpr[0]);   /* stw r0,108(r1) */
label_8067FF3C:;
    cpu->lr = 0x8067FF40u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8067EDF8u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8067EDF8u, &tls_cyc);   /* in-block call 0x8067EDF8 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8067FF40u))
        return 0x8067FF40u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8067FF40:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8067FF44:;
    cpu->gpr[18] = cpu->gpr[3];   /* or r18, r3, r3 */
label_8067FF48:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x806803DCu;   /* 12, 2, 0x806803DC */
label_8067FF4C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8067FF8C;   /* b 0x8067FF8C */
label_8067FF50:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r8,112(r1) */
label_8067FF54:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_8067FF58:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r7,116(r1) */
label_8067FF5C:;
    cpu->gpr[4] = cpu->gpr[1] + 640u;   /* addi r4,r1,640 */
label_8067FF60:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r6,120(r1) */
label_8067FF64:;
    cpu->gpr[5] = cpu->gpr[1] + 80u;   /* addi r5,r1,80 */
label_8067FF68:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_8067FF6C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)80, cpu->gpr[8]);   /* stw r8,80(r1) */
label_8067FF70:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[7]);   /* stw r7,84(r1) */
label_8067FF74:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)88, cpu->gpr[6]);   /* stw r6,88(r1) */
label_8067FF78:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)92, cpu->gpr[0]);   /* stw r0,92(r1) */
label_8067FF7C:;
    cpu->lr = 0x8067FF80u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8067EBB8u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8067EBB8u, &tls_cyc);   /* in-block call 0x8067EBB8 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8067FF80u))
        return 0x8067FF80u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8067FF80:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8067FF84:;
    cpu->gpr[18] = cpu->gpr[3];   /* or r18, r3, r3 */
label_8067FF88:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x806803DCu;   /* 12, 2, 0x806803DC */
label_8067FF8C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[19] = cpu->gpr[21] - cpu->gpr[18];   /* subf r19, r18, r21 */
label_8067FF90:;
    return 0x80680420u;   /* b 0x80680420 */
}

u32 tls_native_fn_8067FE8C(CPUState* cpu) {
    goto label_8067FE8C;   /* the region is a graph: enter at the row's pc */
label_8067FE8C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r30,0(r3) */
label_8067FE90:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r29,4(r3) */
label_8067FE94:;
    goto label_8067FEE0;   /* b 0x8067FEE0 */
label_8067FEE0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lbz r0,116(r1) */
label_8067FEE4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_8067FEE8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067FEF0;   /* 4, 2, 0x8067FEF0 */
label_8067FEEC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[31] = (u32)(s32)(s16)cpu->gpr[31];   /* extsh r31, r31 */
label_8067FEF0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0001 */
label_8067FEF4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067FEFC;   /* 4, 2, 0x8067FEFC */
label_8067FEF8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[31] = (u32)(s32)(s8)cpu->gpr[31];   /* extsb r31, r31 */
label_8067FEFC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_8067FF00:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067FF0C;   /* 12, 2, 0x8067FF0C */
label_8067FF04:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0006 */
label_8067FF08:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067FF50;   /* 4, 2, 0x8067FF50 */
label_8067FF0C:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r9,112(r1) */
label_8067FF10:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_8067FF14:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r8,116(r1) */
label_8067FF18:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_8067FF1C:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r7,120(r1) */
label_8067FF20:;
    cpu->gpr[5] = cpu->gpr[1] + 640u;   /* addi r5,r1,640 */
label_8067FF24:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_8067FF28:;
    cpu->gpr[6] = cpu->gpr[1] + 96u;   /* addi r6,r1,96 */
label_8067FF2C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->gpr[9]);   /* stw r9,96(r1) */
label_8067FF30:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)100, cpu->gpr[8]);   /* stw r8,100(r1) */
label_8067FF34:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)104, cpu->gpr[7]);   /* stw r7,104(r1) */
label_8067FF38:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)108, cpu->gpr[0]);   /* stw r0,108(r1) */
label_8067FF3C:;
    cpu->lr = 0x8067FF40u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8067EDF8u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8067EDF8u, &tls_cyc);   /* in-block call 0x8067EDF8 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8067FF40u))
        return 0x8067FF40u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8067FF40:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8067FF44:;
    cpu->gpr[18] = cpu->gpr[3];   /* or r18, r3, r3 */
label_8067FF48:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x806803DCu;   /* 12, 2, 0x806803DC */
label_8067FF4C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8067FF8C;   /* b 0x8067FF8C */
label_8067FF50:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r8,112(r1) */
label_8067FF54:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_8067FF58:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r7,116(r1) */
label_8067FF5C:;
    cpu->gpr[4] = cpu->gpr[1] + 640u;   /* addi r4,r1,640 */
label_8067FF60:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r6,120(r1) */
label_8067FF64:;
    cpu->gpr[5] = cpu->gpr[1] + 80u;   /* addi r5,r1,80 */
label_8067FF68:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_8067FF6C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)80, cpu->gpr[8]);   /* stw r8,80(r1) */
label_8067FF70:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[7]);   /* stw r7,84(r1) */
label_8067FF74:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)88, cpu->gpr[6]);   /* stw r6,88(r1) */
label_8067FF78:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)92, cpu->gpr[0]);   /* stw r0,92(r1) */
label_8067FF7C:;
    cpu->lr = 0x8067FF80u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8067EBB8u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8067EBB8u, &tls_cyc);   /* in-block call 0x8067EBB8 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8067FF80u))
        return 0x8067FF80u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8067FF80:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8067FF84:;
    cpu->gpr[18] = cpu->gpr[3];   /* or r18, r3, r3 */
label_8067FF88:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x806803DCu;   /* 12, 2, 0x806803DC */
label_8067FF8C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[19] = cpu->gpr[21] - cpu->gpr[18];   /* subf r19, r18, r21 */
label_8067FF90:;
    return 0x80680420u;   /* b 0x80680420 */
}

u32 tls_native_fn_8067FEAC(CPUState* cpu) {
    goto label_8067FEAC;   /* the region is a graph: enter at the row's pc */
label_8067FEAC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r31,0(r3) */
label_8067FEB0:;
    goto label_8067FEE0;   /* b 0x8067FEE0 */
label_8067FEE0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lbz r0,116(r1) */
label_8067FEE4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_8067FEE8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067FEF0;   /* 4, 2, 0x8067FEF0 */
label_8067FEEC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[31] = (u32)(s32)(s16)cpu->gpr[31];   /* extsh r31, r31 */
label_8067FEF0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0001 */
label_8067FEF4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067FEFC;   /* 4, 2, 0x8067FEFC */
label_8067FEF8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[31] = (u32)(s32)(s8)cpu->gpr[31];   /* extsb r31, r31 */
label_8067FEFC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_8067FF00:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067FF0C;   /* 12, 2, 0x8067FF0C */
label_8067FF04:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0006 */
label_8067FF08:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067FF50;   /* 4, 2, 0x8067FF50 */
label_8067FF0C:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r9,112(r1) */
label_8067FF10:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_8067FF14:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r8,116(r1) */
label_8067FF18:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_8067FF1C:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r7,120(r1) */
label_8067FF20:;
    cpu->gpr[5] = cpu->gpr[1] + 640u;   /* addi r5,r1,640 */
label_8067FF24:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_8067FF28:;
    cpu->gpr[6] = cpu->gpr[1] + 96u;   /* addi r6,r1,96 */
label_8067FF2C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->gpr[9]);   /* stw r9,96(r1) */
label_8067FF30:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)100, cpu->gpr[8]);   /* stw r8,100(r1) */
label_8067FF34:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)104, cpu->gpr[7]);   /* stw r7,104(r1) */
label_8067FF38:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)108, cpu->gpr[0]);   /* stw r0,108(r1) */
label_8067FF3C:;
    cpu->lr = 0x8067FF40u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8067EDF8u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8067EDF8u, &tls_cyc);   /* in-block call 0x8067EDF8 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8067FF40u))
        return 0x8067FF40u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8067FF40:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8067FF44:;
    cpu->gpr[18] = cpu->gpr[3];   /* or r18, r3, r3 */
label_8067FF48:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x806803DCu;   /* 12, 2, 0x806803DC */
label_8067FF4C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8067FF8C;   /* b 0x8067FF8C */
label_8067FF50:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r8,112(r1) */
label_8067FF54:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_8067FF58:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r7,116(r1) */
label_8067FF5C:;
    cpu->gpr[4] = cpu->gpr[1] + 640u;   /* addi r4,r1,640 */
label_8067FF60:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r6,120(r1) */
label_8067FF64:;
    cpu->gpr[5] = cpu->gpr[1] + 80u;   /* addi r5,r1,80 */
label_8067FF68:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_8067FF6C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)80, cpu->gpr[8]);   /* stw r8,80(r1) */
label_8067FF70:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[7]);   /* stw r7,84(r1) */
label_8067FF74:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)88, cpu->gpr[6]);   /* stw r6,88(r1) */
label_8067FF78:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)92, cpu->gpr[0]);   /* stw r0,92(r1) */
label_8067FF7C:;
    cpu->lr = 0x8067FF80u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8067EBB8u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8067EBB8u, &tls_cyc);   /* in-block call 0x8067EBB8 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8067FF80u))
        return 0x8067FF80u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8067FF80:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8067FF84:;
    cpu->gpr[18] = cpu->gpr[3];   /* or r18, r3, r3 */
label_8067FF88:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x806803DCu;   /* 12, 2, 0x806803DC */
label_8067FF8C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[19] = cpu->gpr[21] - cpu->gpr[18];   /* subf r19, r18, r21 */
label_8067FF90:;
    return 0x80680420u;   /* b 0x80680420 */
}

u32 tls_native_fn_8067FEC8(CPUState* cpu) {
    goto label_8067FEC8;   /* the region is a graph: enter at the row's pc */
label_8067FEC8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r31,0(r3) */
label_8067FECC:;
    goto label_8067FEE0;   /* b 0x8067FEE0 */
label_8067FEE0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lbz r0,116(r1) */
label_8067FEE4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_8067FEE8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067FEF0;   /* 4, 2, 0x8067FEF0 */
label_8067FEEC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[31] = (u32)(s32)(s16)cpu->gpr[31];   /* extsh r31, r31 */
label_8067FEF0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0001 */
label_8067FEF4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067FEFC;   /* 4, 2, 0x8067FEFC */
label_8067FEF8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[31] = (u32)(s32)(s8)cpu->gpr[31];   /* extsb r31, r31 */
label_8067FEFC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_8067FF00:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067FF0C;   /* 12, 2, 0x8067FF0C */
label_8067FF04:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0006 */
label_8067FF08:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067FF50;   /* 4, 2, 0x8067FF50 */
label_8067FF0C:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r9,112(r1) */
label_8067FF10:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_8067FF14:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r8,116(r1) */
label_8067FF18:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_8067FF1C:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r7,120(r1) */
label_8067FF20:;
    cpu->gpr[5] = cpu->gpr[1] + 640u;   /* addi r5,r1,640 */
label_8067FF24:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_8067FF28:;
    cpu->gpr[6] = cpu->gpr[1] + 96u;   /* addi r6,r1,96 */
label_8067FF2C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->gpr[9]);   /* stw r9,96(r1) */
label_8067FF30:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)100, cpu->gpr[8]);   /* stw r8,100(r1) */
label_8067FF34:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)104, cpu->gpr[7]);   /* stw r7,104(r1) */
label_8067FF38:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)108, cpu->gpr[0]);   /* stw r0,108(r1) */
label_8067FF3C:;
    cpu->lr = 0x8067FF40u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8067EDF8u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8067EDF8u, &tls_cyc);   /* in-block call 0x8067EDF8 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8067FF40u))
        return 0x8067FF40u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8067FF40:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8067FF44:;
    cpu->gpr[18] = cpu->gpr[3];   /* or r18, r3, r3 */
label_8067FF48:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x806803DCu;   /* 12, 2, 0x806803DC */
label_8067FF4C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8067FF8C;   /* b 0x8067FF8C */
label_8067FF50:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r8,112(r1) */
label_8067FF54:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_8067FF58:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r7,116(r1) */
label_8067FF5C:;
    cpu->gpr[4] = cpu->gpr[1] + 640u;   /* addi r4,r1,640 */
label_8067FF60:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r6,120(r1) */
label_8067FF64:;
    cpu->gpr[5] = cpu->gpr[1] + 80u;   /* addi r5,r1,80 */
label_8067FF68:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_8067FF6C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)80, cpu->gpr[8]);   /* stw r8,80(r1) */
label_8067FF70:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[7]);   /* stw r7,84(r1) */
label_8067FF74:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)88, cpu->gpr[6]);   /* stw r6,88(r1) */
label_8067FF78:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)92, cpu->gpr[0]);   /* stw r0,92(r1) */
label_8067FF7C:;
    cpu->lr = 0x8067FF80u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8067EBB8u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8067EBB8u, &tls_cyc);   /* in-block call 0x8067EBB8 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8067FF80u))
        return 0x8067FF80u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8067FF80:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8067FF84:;
    cpu->gpr[18] = cpu->gpr[3];   /* or r18, r3, r3 */
label_8067FF88:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x806803DCu;   /* 12, 2, 0x806803DC */
label_8067FF8C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[19] = cpu->gpr[21] - cpu->gpr[18];   /* subf r19, r18, r21 */
label_8067FF90:;
    return 0x80680420u;   /* b 0x80680420 */
}

u32 tls_native_fn_8067FEDC(CPUState* cpu) {
    goto label_8067FEDC;   /* the region is a graph: enter at the row's pc */
label_8067FEDC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r31,0(r3) */
label_8067FEE0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lbz r0,116(r1) */
label_8067FEE4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_8067FEE8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067FEF0;   /* 4, 2, 0x8067FEF0 */
label_8067FEEC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[31] = (u32)(s32)(s16)cpu->gpr[31];   /* extsh r31, r31 */
label_8067FEF0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0001 */
label_8067FEF4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067FEFC;   /* 4, 2, 0x8067FEFC */
label_8067FEF8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[31] = (u32)(s32)(s8)cpu->gpr[31];   /* extsb r31, r31 */
label_8067FEFC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_8067FF00:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067FF0C;   /* 12, 2, 0x8067FF0C */
label_8067FF04:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0006 */
label_8067FF08:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067FF50;   /* 4, 2, 0x8067FF50 */
label_8067FF0C:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r9,112(r1) */
label_8067FF10:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_8067FF14:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r8,116(r1) */
label_8067FF18:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_8067FF1C:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r7,120(r1) */
label_8067FF20:;
    cpu->gpr[5] = cpu->gpr[1] + 640u;   /* addi r5,r1,640 */
label_8067FF24:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_8067FF28:;
    cpu->gpr[6] = cpu->gpr[1] + 96u;   /* addi r6,r1,96 */
label_8067FF2C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->gpr[9]);   /* stw r9,96(r1) */
label_8067FF30:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)100, cpu->gpr[8]);   /* stw r8,100(r1) */
label_8067FF34:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)104, cpu->gpr[7]);   /* stw r7,104(r1) */
label_8067FF38:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)108, cpu->gpr[0]);   /* stw r0,108(r1) */
label_8067FF3C:;
    cpu->lr = 0x8067FF40u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8067EDF8u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8067EDF8u, &tls_cyc);   /* in-block call 0x8067EDF8 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8067FF40u))
        return 0x8067FF40u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8067FF40:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8067FF44:;
    cpu->gpr[18] = cpu->gpr[3];   /* or r18, r3, r3 */
label_8067FF48:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x806803DCu;   /* 12, 2, 0x806803DC */
label_8067FF4C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8067FF8C;   /* b 0x8067FF8C */
label_8067FF50:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r8,112(r1) */
label_8067FF54:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_8067FF58:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r7,116(r1) */
label_8067FF5C:;
    cpu->gpr[4] = cpu->gpr[1] + 640u;   /* addi r4,r1,640 */
label_8067FF60:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r6,120(r1) */
label_8067FF64:;
    cpu->gpr[5] = cpu->gpr[1] + 80u;   /* addi r5,r1,80 */
label_8067FF68:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_8067FF6C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)80, cpu->gpr[8]);   /* stw r8,80(r1) */
label_8067FF70:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[7]);   /* stw r7,84(r1) */
label_8067FF74:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)88, cpu->gpr[6]);   /* stw r6,88(r1) */
label_8067FF78:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)92, cpu->gpr[0]);   /* stw r0,92(r1) */
label_8067FF7C:;
    cpu->lr = 0x8067FF80u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8067EBB8u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8067EBB8u, &tls_cyc);   /* in-block call 0x8067EBB8 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8067FF80u))
        return 0x8067FF80u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8067FF80:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8067FF84:;
    cpu->gpr[18] = cpu->gpr[3];   /* or r18, r3, r3 */
label_8067FF88:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x806803DCu;   /* 12, 2, 0x806803DC */
label_8067FF8C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[19] = cpu->gpr[21] - cpu->gpr[18];   /* subf r19, r18, r21 */
label_8067FF90:;
    return 0x80680420u;   /* b 0x80680420 */
}

u32 tls_native_fn_8067FFAC(CPUState* cpu) {
    goto label_8067FFAC;   /* the region is a graph: enter at the row's pc */
label_8067FFAC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r31,0(r3) */
label_8067FFB0:;
    goto label_8068003C;   /* b 0x8068003C */
label_8068003C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lbz r0,116(r1) */
label_80680040:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_80680044:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8068004C;   /* 4, 2, 0x8068004C */
label_80680048:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] & 0x0000FFFFu;   /* rlwinm r31,r31,0,16,31 */
label_8068004C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0001 */
label_80680050:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80680058;   /* 4, 2, 0x80680058 */
label_80680054:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] & 0x000000FFu;   /* rlwinm r31,r31,0,24,31 */
label_80680058:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_8068005C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80680068;   /* 12, 2, 0x80680068 */
label_80680060:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0006 */
label_80680064:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806800AC;   /* 4, 2, 0x806800AC */
label_80680068:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r9,112(r1) */
label_8068006C:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_80680070:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r8,116(r1) */
label_80680074:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_80680078:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r7,120(r1) */
label_8068007C:;
    cpu->gpr[5] = cpu->gpr[1] + 640u;   /* addi r5,r1,640 */
label_80680080:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_80680084:;
    cpu->gpr[6] = cpu->gpr[1] + 64u;   /* addi r6,r1,64 */
label_80680088:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->gpr[9]);   /* stw r9,64(r1) */
label_8068008C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[8]);   /* stw r8,68(r1) */
label_80680090:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)72, cpu->gpr[7]);   /* stw r7,72(r1) */
label_80680094:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)76, cpu->gpr[0]);   /* stw r0,76(r1) */
label_80680098:;
    cpu->lr = 0x8068009Cu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8067EDF8u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8067EDF8u, &tls_cyc);   /* in-block call 0x8067EDF8 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8068009Cu))
        return 0x8068009Cu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8068009C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_806800A0:;
    cpu->gpr[18] = cpu->gpr[3];   /* or r18, r3, r3 */
label_806800A4:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x806803DCu;   /* 12, 2, 0x806803DC */
label_806800A8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_806800E8;   /* b 0x806800E8 */
label_806800AC:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r8,112(r1) */
label_806800B0:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_806800B4:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r7,116(r1) */
label_806800B8:;
    cpu->gpr[4] = cpu->gpr[1] + 640u;   /* addi r4,r1,640 */
label_806800BC:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r6,120(r1) */
label_806800C0:;
    cpu->gpr[5] = cpu->gpr[1] + 48u;   /* addi r5,r1,48 */
label_806800C4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_806800C8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->gpr[8]);   /* stw r8,48(r1) */
label_806800CC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[7]);   /* stw r7,52(r1) */
label_806800D0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)56, cpu->gpr[6]);   /* stw r6,56(r1) */
label_806800D4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)60, cpu->gpr[0]);   /* stw r0,60(r1) */
label_806800D8:;
    cpu->lr = 0x806800DCu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8067EBB8u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8067EBB8u, &tls_cyc);   /* in-block call 0x8067EBB8 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x806800DCu))
        return 0x806800DCu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_806800DC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_806800E0:;
    cpu->gpr[18] = cpu->gpr[3];   /* or r18, r3, r3 */
label_806800E4:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x806803DCu;   /* 12, 2, 0x806803DC */
label_806800E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[19] = cpu->gpr[21] - cpu->gpr[18];   /* subf r19, r18, r21 */
label_806800EC:;
    return 0x80680420u;   /* b 0x80680420 */
}

u32 tls_native_fn_8067FFC8(CPUState* cpu) {
    goto label_8067FFC8;   /* the region is a graph: enter at the row's pc */
label_8067FFC8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r30,0(r3) */
label_8067FFCC:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r29,4(r3) */
label_8067FFD0:;
    goto label_8068003C;   /* b 0x8068003C */
label_8068003C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lbz r0,116(r1) */
label_80680040:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_80680044:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8068004C;   /* 4, 2, 0x8068004C */
label_80680048:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] & 0x0000FFFFu;   /* rlwinm r31,r31,0,16,31 */
label_8068004C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0001 */
label_80680050:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80680058;   /* 4, 2, 0x80680058 */
label_80680054:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] & 0x000000FFu;   /* rlwinm r31,r31,0,24,31 */
label_80680058:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_8068005C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80680068;   /* 12, 2, 0x80680068 */
label_80680060:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0006 */
label_80680064:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806800AC;   /* 4, 2, 0x806800AC */
label_80680068:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r9,112(r1) */
label_8068006C:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_80680070:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r8,116(r1) */
label_80680074:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_80680078:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r7,120(r1) */
label_8068007C:;
    cpu->gpr[5] = cpu->gpr[1] + 640u;   /* addi r5,r1,640 */
label_80680080:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_80680084:;
    cpu->gpr[6] = cpu->gpr[1] + 64u;   /* addi r6,r1,64 */
label_80680088:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->gpr[9]);   /* stw r9,64(r1) */
label_8068008C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[8]);   /* stw r8,68(r1) */
label_80680090:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)72, cpu->gpr[7]);   /* stw r7,72(r1) */
label_80680094:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)76, cpu->gpr[0]);   /* stw r0,76(r1) */
label_80680098:;
    cpu->lr = 0x8068009Cu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8067EDF8u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8067EDF8u, &tls_cyc);   /* in-block call 0x8067EDF8 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8068009Cu))
        return 0x8068009Cu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8068009C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_806800A0:;
    cpu->gpr[18] = cpu->gpr[3];   /* or r18, r3, r3 */
label_806800A4:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x806803DCu;   /* 12, 2, 0x806803DC */
label_806800A8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_806800E8;   /* b 0x806800E8 */
label_806800AC:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r8,112(r1) */
label_806800B0:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_806800B4:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r7,116(r1) */
label_806800B8:;
    cpu->gpr[4] = cpu->gpr[1] + 640u;   /* addi r4,r1,640 */
label_806800BC:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r6,120(r1) */
label_806800C0:;
    cpu->gpr[5] = cpu->gpr[1] + 48u;   /* addi r5,r1,48 */
label_806800C4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_806800C8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->gpr[8]);   /* stw r8,48(r1) */
label_806800CC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[7]);   /* stw r7,52(r1) */
label_806800D0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)56, cpu->gpr[6]);   /* stw r6,56(r1) */
label_806800D4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)60, cpu->gpr[0]);   /* stw r0,60(r1) */
label_806800D8:;
    cpu->lr = 0x806800DCu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8067EBB8u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8067EBB8u, &tls_cyc);   /* in-block call 0x8067EBB8 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x806800DCu))
        return 0x806800DCu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_806800DC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_806800E0:;
    cpu->gpr[18] = cpu->gpr[3];   /* or r18, r3, r3 */
label_806800E4:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x806803DCu;   /* 12, 2, 0x806803DC */
label_806800E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[19] = cpu->gpr[21] - cpu->gpr[18];   /* subf r19, r18, r21 */
label_806800EC:;
    return 0x80680420u;   /* b 0x80680420 */
}

u32 tls_native_fn_8067FFE8(CPUState* cpu) {
    goto label_8067FFE8;   /* the region is a graph: enter at the row's pc */
label_8067FFE8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r30,0(r3) */
label_8067FFEC:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r29,4(r3) */
label_8067FFF0:;
    goto label_8068003C;   /* b 0x8068003C */
label_8068003C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lbz r0,116(r1) */
label_80680040:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_80680044:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8068004C;   /* 4, 2, 0x8068004C */
label_80680048:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] & 0x0000FFFFu;   /* rlwinm r31,r31,0,16,31 */
label_8068004C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0001 */
label_80680050:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80680058;   /* 4, 2, 0x80680058 */
label_80680054:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] & 0x000000FFu;   /* rlwinm r31,r31,0,24,31 */
label_80680058:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_8068005C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80680068;   /* 12, 2, 0x80680068 */
label_80680060:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0006 */
label_80680064:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806800AC;   /* 4, 2, 0x806800AC */
label_80680068:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r9,112(r1) */
label_8068006C:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_80680070:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r8,116(r1) */
label_80680074:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_80680078:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r7,120(r1) */
label_8068007C:;
    cpu->gpr[5] = cpu->gpr[1] + 640u;   /* addi r5,r1,640 */
label_80680080:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_80680084:;
    cpu->gpr[6] = cpu->gpr[1] + 64u;   /* addi r6,r1,64 */
label_80680088:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->gpr[9]);   /* stw r9,64(r1) */
label_8068008C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[8]);   /* stw r8,68(r1) */
label_80680090:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)72, cpu->gpr[7]);   /* stw r7,72(r1) */
label_80680094:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)76, cpu->gpr[0]);   /* stw r0,76(r1) */
label_80680098:;
    cpu->lr = 0x8068009Cu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8067EDF8u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8067EDF8u, &tls_cyc);   /* in-block call 0x8067EDF8 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8068009Cu))
        return 0x8068009Cu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8068009C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_806800A0:;
    cpu->gpr[18] = cpu->gpr[3];   /* or r18, r3, r3 */
label_806800A4:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x806803DCu;   /* 12, 2, 0x806803DC */
label_806800A8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_806800E8;   /* b 0x806800E8 */
label_806800AC:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r8,112(r1) */
label_806800B0:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_806800B4:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r7,116(r1) */
label_806800B8:;
    cpu->gpr[4] = cpu->gpr[1] + 640u;   /* addi r4,r1,640 */
label_806800BC:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r6,120(r1) */
label_806800C0:;
    cpu->gpr[5] = cpu->gpr[1] + 48u;   /* addi r5,r1,48 */
label_806800C4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_806800C8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->gpr[8]);   /* stw r8,48(r1) */
label_806800CC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[7]);   /* stw r7,52(r1) */
label_806800D0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)56, cpu->gpr[6]);   /* stw r6,56(r1) */
label_806800D4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)60, cpu->gpr[0]);   /* stw r0,60(r1) */
label_806800D8:;
    cpu->lr = 0x806800DCu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8067EBB8u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8067EBB8u, &tls_cyc);   /* in-block call 0x8067EBB8 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x806800DCu))
        return 0x806800DCu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_806800DC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_806800E0:;
    cpu->gpr[18] = cpu->gpr[3];   /* or r18, r3, r3 */
label_806800E4:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x806803DCu;   /* 12, 2, 0x806803DC */
label_806800E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[19] = cpu->gpr[21] - cpu->gpr[18];   /* subf r19, r18, r21 */
label_806800EC:;
    return 0x80680420u;   /* b 0x80680420 */
}

u32 tls_native_fn_80680008(CPUState* cpu) {
    goto label_80680008;   /* the region is a graph: enter at the row's pc */
label_80680008:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r31,0(r3) */
label_8068000C:;
    goto label_8068003C;   /* b 0x8068003C */
label_8068003C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lbz r0,116(r1) */
label_80680040:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_80680044:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8068004C;   /* 4, 2, 0x8068004C */
label_80680048:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] & 0x0000FFFFu;   /* rlwinm r31,r31,0,16,31 */
label_8068004C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0001 */
label_80680050:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80680058;   /* 4, 2, 0x80680058 */
label_80680054:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] & 0x000000FFu;   /* rlwinm r31,r31,0,24,31 */
label_80680058:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_8068005C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80680068;   /* 12, 2, 0x80680068 */
label_80680060:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0006 */
label_80680064:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806800AC;   /* 4, 2, 0x806800AC */
label_80680068:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r9,112(r1) */
label_8068006C:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_80680070:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r8,116(r1) */
label_80680074:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_80680078:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r7,120(r1) */
label_8068007C:;
    cpu->gpr[5] = cpu->gpr[1] + 640u;   /* addi r5,r1,640 */
label_80680080:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_80680084:;
    cpu->gpr[6] = cpu->gpr[1] + 64u;   /* addi r6,r1,64 */
label_80680088:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->gpr[9]);   /* stw r9,64(r1) */
label_8068008C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[8]);   /* stw r8,68(r1) */
label_80680090:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)72, cpu->gpr[7]);   /* stw r7,72(r1) */
label_80680094:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)76, cpu->gpr[0]);   /* stw r0,76(r1) */
label_80680098:;
    cpu->lr = 0x8068009Cu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8067EDF8u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8067EDF8u, &tls_cyc);   /* in-block call 0x8067EDF8 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8068009Cu))
        return 0x8068009Cu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8068009C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_806800A0:;
    cpu->gpr[18] = cpu->gpr[3];   /* or r18, r3, r3 */
label_806800A4:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x806803DCu;   /* 12, 2, 0x806803DC */
label_806800A8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_806800E8;   /* b 0x806800E8 */
label_806800AC:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r8,112(r1) */
label_806800B0:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_806800B4:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r7,116(r1) */
label_806800B8:;
    cpu->gpr[4] = cpu->gpr[1] + 640u;   /* addi r4,r1,640 */
label_806800BC:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r6,120(r1) */
label_806800C0:;
    cpu->gpr[5] = cpu->gpr[1] + 48u;   /* addi r5,r1,48 */
label_806800C4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_806800C8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->gpr[8]);   /* stw r8,48(r1) */
label_806800CC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[7]);   /* stw r7,52(r1) */
label_806800D0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)56, cpu->gpr[6]);   /* stw r6,56(r1) */
label_806800D4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)60, cpu->gpr[0]);   /* stw r0,60(r1) */
label_806800D8:;
    cpu->lr = 0x806800DCu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8067EBB8u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8067EBB8u, &tls_cyc);   /* in-block call 0x8067EBB8 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x806800DCu))
        return 0x806800DCu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_806800DC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_806800E0:;
    cpu->gpr[18] = cpu->gpr[3];   /* or r18, r3, r3 */
label_806800E4:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x806803DCu;   /* 12, 2, 0x806803DC */
label_806800E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[19] = cpu->gpr[21] - cpu->gpr[18];   /* subf r19, r18, r21 */
label_806800EC:;
    return 0x80680420u;   /* b 0x80680420 */
}

u32 tls_native_fn_80680024(CPUState* cpu) {
    goto label_80680024;   /* the region is a graph: enter at the row's pc */
label_80680024:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r31,0(r3) */
label_80680028:;
    goto label_8068003C;   /* b 0x8068003C */
label_8068003C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lbz r0,116(r1) */
label_80680040:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_80680044:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8068004C;   /* 4, 2, 0x8068004C */
label_80680048:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] & 0x0000FFFFu;   /* rlwinm r31,r31,0,16,31 */
label_8068004C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0001 */
label_80680050:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80680058;   /* 4, 2, 0x80680058 */
label_80680054:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] & 0x000000FFu;   /* rlwinm r31,r31,0,24,31 */
label_80680058:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_8068005C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80680068;   /* 12, 2, 0x80680068 */
label_80680060:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0006 */
label_80680064:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806800AC;   /* 4, 2, 0x806800AC */
label_80680068:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r9,112(r1) */
label_8068006C:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_80680070:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r8,116(r1) */
label_80680074:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_80680078:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r7,120(r1) */
label_8068007C:;
    cpu->gpr[5] = cpu->gpr[1] + 640u;   /* addi r5,r1,640 */
label_80680080:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_80680084:;
    cpu->gpr[6] = cpu->gpr[1] + 64u;   /* addi r6,r1,64 */
label_80680088:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->gpr[9]);   /* stw r9,64(r1) */
label_8068008C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[8]);   /* stw r8,68(r1) */
label_80680090:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)72, cpu->gpr[7]);   /* stw r7,72(r1) */
label_80680094:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)76, cpu->gpr[0]);   /* stw r0,76(r1) */
label_80680098:;
    cpu->lr = 0x8068009Cu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8067EDF8u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8067EDF8u, &tls_cyc);   /* in-block call 0x8067EDF8 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8068009Cu))
        return 0x8068009Cu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8068009C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_806800A0:;
    cpu->gpr[18] = cpu->gpr[3];   /* or r18, r3, r3 */
label_806800A4:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x806803DCu;   /* 12, 2, 0x806803DC */
label_806800A8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_806800E8;   /* b 0x806800E8 */
label_806800AC:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r8,112(r1) */
label_806800B0:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_806800B4:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r7,116(r1) */
label_806800B8:;
    cpu->gpr[4] = cpu->gpr[1] + 640u;   /* addi r4,r1,640 */
label_806800BC:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r6,120(r1) */
label_806800C0:;
    cpu->gpr[5] = cpu->gpr[1] + 48u;   /* addi r5,r1,48 */
label_806800C4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_806800C8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->gpr[8]);   /* stw r8,48(r1) */
label_806800CC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[7]);   /* stw r7,52(r1) */
label_806800D0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)56, cpu->gpr[6]);   /* stw r6,56(r1) */
label_806800D4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)60, cpu->gpr[0]);   /* stw r0,60(r1) */
label_806800D8:;
    cpu->lr = 0x806800DCu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8067EBB8u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8067EBB8u, &tls_cyc);   /* in-block call 0x8067EBB8 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x806800DCu))
        return 0x806800DCu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_806800DC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_806800E0:;
    cpu->gpr[18] = cpu->gpr[3];   /* or r18, r3, r3 */
label_806800E4:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x806803DCu;   /* 12, 2, 0x806803DC */
label_806800E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[19] = cpu->gpr[21] - cpu->gpr[18];   /* subf r19, r18, r21 */
label_806800EC:;
    return 0x80680420u;   /* b 0x80680420 */
}

u32 tls_native_fn_80680038(CPUState* cpu) {
    goto label_80680038;   /* the region is a graph: enter at the row's pc */
label_80680038:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r31,0(r3) */
label_8068003C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lbz r0,116(r1) */
label_80680040:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_80680044:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8068004C;   /* 4, 2, 0x8068004C */
label_80680048:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] & 0x0000FFFFu;   /* rlwinm r31,r31,0,16,31 */
label_8068004C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0001 */
label_80680050:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80680058;   /* 4, 2, 0x80680058 */
label_80680054:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] & 0x000000FFu;   /* rlwinm r31,r31,0,24,31 */
label_80680058:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_8068005C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80680068;   /* 12, 2, 0x80680068 */
label_80680060:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0006 */
label_80680064:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806800AC;   /* 4, 2, 0x806800AC */
label_80680068:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r9,112(r1) */
label_8068006C:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_80680070:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r8,116(r1) */
label_80680074:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_80680078:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r7,120(r1) */
label_8068007C:;
    cpu->gpr[5] = cpu->gpr[1] + 640u;   /* addi r5,r1,640 */
label_80680080:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_80680084:;
    cpu->gpr[6] = cpu->gpr[1] + 64u;   /* addi r6,r1,64 */
label_80680088:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->gpr[9]);   /* stw r9,64(r1) */
label_8068008C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[8]);   /* stw r8,68(r1) */
label_80680090:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)72, cpu->gpr[7]);   /* stw r7,72(r1) */
label_80680094:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)76, cpu->gpr[0]);   /* stw r0,76(r1) */
label_80680098:;
    cpu->lr = 0x8068009Cu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8067EDF8u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8067EDF8u, &tls_cyc);   /* in-block call 0x8067EDF8 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8068009Cu))
        return 0x8068009Cu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8068009C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_806800A0:;
    cpu->gpr[18] = cpu->gpr[3];   /* or r18, r3, r3 */
label_806800A4:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x806803DCu;   /* 12, 2, 0x806803DC */
label_806800A8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_806800E8;   /* b 0x806800E8 */
label_806800AC:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r8,112(r1) */
label_806800B0:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_806800B4:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r7,116(r1) */
label_806800B8:;
    cpu->gpr[4] = cpu->gpr[1] + 640u;   /* addi r4,r1,640 */
label_806800BC:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r6,120(r1) */
label_806800C0:;
    cpu->gpr[5] = cpu->gpr[1] + 48u;   /* addi r5,r1,48 */
label_806800C4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_806800C8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->gpr[8]);   /* stw r8,48(r1) */
label_806800CC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[7]);   /* stw r7,52(r1) */
label_806800D0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)56, cpu->gpr[6]);   /* stw r6,56(r1) */
label_806800D4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)60, cpu->gpr[0]);   /* stw r0,60(r1) */
label_806800D8:;
    cpu->lr = 0x806800DCu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8067EBB8u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8067EBB8u, &tls_cyc);   /* in-block call 0x8067EBB8 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x806800DCu))
        return 0x806800DCu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_806800DC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_806800E0:;
    cpu->gpr[18] = cpu->gpr[3];   /* or r18, r3, r3 */
label_806800E4:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x806803DCu;   /* 12, 2, 0x806803DC */
label_806800E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[19] = cpu->gpr[21] - cpu->gpr[18];   /* subf r19, r18, r21 */
label_806800EC:;
    return 0x80680420u;   /* b 0x80680420 */
}

u32 tls_native_fn_80680108(CPUState* cpu) {
    goto label_80680108;   /* the region is a graph: enter at the row's pc */
label_80680108:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lfd f1,0(r3) */
label_8068010C:;
    goto label_80680120;   /* b 0x80680120 */
label_80680120:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r7,112(r1) */
label_80680124:;
    cpu->gpr[3] = cpu->gpr[1] + 640u;   /* addi r3,r1,640 */
label_80680128:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r6,116(r1) */
label_8068012C:;
    cpu->gpr[4] = cpu->gpr[1] + 32u;   /* addi r4,r1,32 */
label_80680130:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r5,120(r1) */
label_80680134:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_80680138:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->gpr[7]);   /* stw r7,32(r1) */
label_8068013C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[6]);   /* stw r6,36(r1) */
label_80680140:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)40, cpu->gpr[5]);   /* stw r5,40(r1) */
label_80680144:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)44, cpu->gpr[0]);   /* stw r0,44(r1) */
label_80680148:;
    cpu->lr = 0x8068014Cu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8067F598u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8067F598u, &tls_cyc);   /* in-block call 0x8067F598 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8068014Cu))
        return 0x8068014Cu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8068014C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80680150:;
    cpu->gpr[18] = cpu->gpr[3];   /* or r18, r3, r3 */
label_80680154:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x806803DCu;   /* 12, 2, 0x806803DC */
label_80680158:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[19] = cpu->gpr[21] - cpu->gpr[3];   /* subf r19, r3, r21 */
label_8068015C:;
    return 0x80680420u;   /* b 0x80680420 */
}

u32 tls_native_fn_8068011C(CPUState* cpu) {
    goto label_8068011C;   /* the region is a graph: enter at the row's pc */
label_8068011C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lfd f1,0(r3) */
label_80680120:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r7,112(r1) */
label_80680124:;
    cpu->gpr[3] = cpu->gpr[1] + 640u;   /* addi r3,r1,640 */
label_80680128:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r6,116(r1) */
label_8068012C:;
    cpu->gpr[4] = cpu->gpr[1] + 32u;   /* addi r4,r1,32 */
label_80680130:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r5,120(r1) */
label_80680134:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_80680138:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->gpr[7]);   /* stw r7,32(r1) */
label_8068013C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[6]);   /* stw r6,36(r1) */
label_80680140:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)40, cpu->gpr[5]);   /* stw r5,40(r1) */
label_80680144:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)44, cpu->gpr[0]);   /* stw r0,44(r1) */
label_80680148:;
    cpu->lr = 0x8068014Cu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8067F598u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8067F598u, &tls_cyc);   /* in-block call 0x8067F598 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8068014Cu))
        return 0x8068014Cu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8068014C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80680150:;
    cpu->gpr[18] = cpu->gpr[3];   /* or r18, r3, r3 */
label_80680154:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x806803DCu;   /* 12, 2, 0x806803DC */
label_80680158:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[19] = cpu->gpr[21] - cpu->gpr[3];   /* subf r19, r3, r21 */
label_8068015C:;
    return 0x80680420u;   /* b 0x80680420 */
}

u32 tls_native_fn_80680178(CPUState* cpu) {
    goto label_80680178;   /* the region is a graph: enter at the row's pc */
label_80680178:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lfd f1,0(r3) */
label_8068017C:;
    goto label_80680190;   /* b 0x80680190 */
label_80680190:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r7,112(r1) */
label_80680194:;
    cpu->gpr[3] = cpu->gpr[1] + 640u;   /* addi r3,r1,640 */
label_80680198:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r6,116(r1) */
label_8068019C:;
    cpu->gpr[4] = cpu->gpr[1] + 16u;   /* addi r4,r1,16 */
label_806801A0:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r5,120(r1) */
label_806801A4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_806801A8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[7]);   /* stw r7,16(r1) */
label_806801AC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[6]);   /* stw r6,20(r1) */
label_806801B0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[5]);   /* stw r5,24(r1) */
label_806801B4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[0]);   /* stw r0,28(r1) */
label_806801B8:;
    cpu->lr = 0x806801BCu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8067F0A8u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8067F0A8u, &tls_cyc);   /* in-block call 0x8067F0A8 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x806801BCu))
        return 0x806801BCu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_806801BC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
}

u32 tls_native_fn_8068018C(CPUState* cpu) {
    goto label_8068018C;   /* the region is a graph: enter at the row's pc */
label_8068018C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lfd f1,0(r3) */
label_80680190:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r7,112(r1) */
label_80680194:;
    cpu->gpr[3] = cpu->gpr[1] + 640u;   /* addi r3,r1,640 */
label_80680198:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r6,116(r1) */
label_8068019C:;
    cpu->gpr[4] = cpu->gpr[1] + 16u;   /* addi r4,r1,16 */
label_806801A0:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r5,120(r1) */
label_806801A4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_806801A8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[7]);   /* stw r7,16(r1) */
label_806801AC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[6]);   /* stw r6,20(r1) */
label_806801B0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[5]);   /* stw r5,24(r1) */
label_806801B4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[0]);   /* stw r0,28(r1) */
label_806801B8:;
    cpu->lr = 0x806801BCu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8067F0A8u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8067F0A8u, &tls_cyc);   /* in-block call 0x8067F0A8 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x806801BCu))
        return 0x806801BCu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_806801BC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
}

u32 tls_native_fn_806801C0(CPUState* cpu) {
    goto label_806801C0;   /* the region is a graph: enter at the row's pc */
label_806801C0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[18] = cpu->gpr[3];   /* or r18, r3, r3 */
label_806801C4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806803DC;   /* 12, 2, 0x806803DC */
label_806801C8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[19] = cpu->gpr[21] - cpu->gpr[3];   /* subf r19, r3, r21 */
label_806801CC:;
    goto label_80680420;   /* b 0x80680420 */
label_806803DC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[16];   /* or r3, r16, r16 */
label_806803E0:;
    cpu->lr = 0x806803E4u;   /* continuation of the call at 806803E0 */
    return 0x8069533Cu;
label_80680420:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lbz r0,112(r1) */
label_80680424:;
    cpu->gpr[16] = cpu->gpr[19];   /* or r16, r19, r19 */
label_80680428:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8068042C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8068053C;   /* 12, 2, 0x8068053C */
label_80680430:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_80680434:;
    cpu->gpr[3] = 32u;   /* li r3,32 */
label_80680438:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80680440;   /* 4, 2, 0x80680440 */
label_8068043C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 48u;   /* li r3,48 */
label_80680440:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)9, (u8)cpu->gpr[3]);   /* stb r3,9(r1) */
label_80680444:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[18] + (u32)(s32)0);   /* lbz r0,0(r18) */
label_80680448:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r0, r0 */
label_8068044C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(43u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 43 */
label_80680450:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80680464;   /* 12, 2, 0x80680464 */
label_80680454:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(45u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 45 */
label_80680458:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80680464;   /* 12, 2, 0x80680464 */
label_8068045C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(32u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 32 */
label_80680460:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806804A0;   /* 4, 2, 0x806804A0 */
label_80680464:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[3];   /* extsb r0, r3 */
label_80680468:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(48u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 48 */
label_8068046C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806804A0;   /* 4, 2, 0x806804A0 */
label_80680470:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[25];   /* or r12, r25, r25 */
label_80680474:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_80680478:;
    cpu->gpr[4] = cpu->gpr[18];   /* or r4, r18, r18 */
label_8068047C:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_80680480:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80680484:;
    cpu->lr = 0x80680488u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_806804A0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lbz r0,112(r1) */
label_806804A4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_806804A8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80680530;   /* 4, 2, 0x80680530 */
label_806804AC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)117);   /* lbz r0,117(r1) */
label_806804B0:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(97u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0061 */
label_806804B4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806804C0;   /* 12, 2, 0x806804C0 */
label_806804B8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(65u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0041 */
label_806804BC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80680530;   /* 4, 2, 0x80680530 */
label_806804C0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[19]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r19, 2 */
label_806804C4:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_806804D0;   /* 4, 0, 0x806804D0 */
label_806804C8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 4294967295u;   /* li r3,-1 */
label_806804CC:;
    goto label_806805CC;   /* b 0x806805CC */
label_806804D0:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[25];   /* or r12, r25, r25 */
label_806804D4:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_806804D8:;
    cpu->gpr[4] = cpu->gpr[18];   /* or r4, r18, r18 */
label_806804DC:;
    cpu->gpr[5] = 2u;   /* li r5,2 */
label_806804E0:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_806804E4:;
    cpu->lr = 0x806804E8u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_80680504:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[25];   /* or r12, r25, r25 */
label_80680508:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_8068050C:;
    cpu->gpr[4] = cpu->gpr[1] + 9u;   /* addi r4,r1,9 */
label_80680510:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_80680514:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80680518:;
    cpu->lr = 0x8068051Cu;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_80680530:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r0,120(r1) */
label_80680534:;
    { s32 val_a = (s32)(cpu->gpr[16]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r16, r0 */
label_80680538:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80680504u;   /* loop yield: hand the head back */
        goto label_80680504;
    }   /* 12, 0, 0x80680504 */
label_8068053C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[19]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r19, 0 */
label_80680540:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8068056C;   /* 12, 2, 0x8068056C */
label_80680544:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[25];   /* or r12, r25, r25 */
label_80680548:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_8068054C:;
    cpu->gpr[4] = cpu->gpr[18];   /* or r4, r18, r18 */
label_80680550:;
    cpu->gpr[5] = cpu->gpr[19];   /* or r5, r19, r19 */
label_80680554:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80680558:;
    cpu->lr = 0x8068055Cu;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_8068056C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lbz r0,112(r1) */
label_80680570:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80680574:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806805B8;   /* 4, 2, 0x806805B8 */
label_80680578:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_806805AC;   /* b 0x806805AC */
label_8068057C:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[25];   /* or r12, r25, r25 */
label_80680580:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_80680584:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)8, (u8)cpu->gpr[24]);   /* stb r24,8(r1) */
label_80680588:;
    cpu->gpr[4] = cpu->gpr[1] + 8u;   /* addi r4,r1,8 */
label_8068058C:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_80680590:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80680594:;
    cpu->lr = 0x80680598u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_806805AC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r0,120(r1) */
label_806805B0:;
    { s32 val_a = (s32)(cpu->gpr[16]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r16, r0 */
label_806805B4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8068057Cu;   /* loop yield: hand the head back */
        goto label_8068057C;
    }   /* 12, 0, 0x8068057C */
label_806805B8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[17] = cpu->gpr[17] + cpu->gpr[16];   /* add r17, r17, r16 */
label_806805BC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[15] + (u32)(s32)0);   /* lbz r0,0(r15) */
label_806805C0:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806805C4:;
    if ((cpu->cr & 0x20000000u) == 0u) return 0x8067FD7Cu;   /* 4, 2, 0x8067FD7C */
label_806805C8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[17];   /* or r3, r17, r17 */
label_806805CC:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)652; for (u32 k = 15u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 15u)); }   /* lmw r15, 652(r1) */
label_806805D0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)724);   /* lwz r0,724(r1) */
label_806805D4:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_806805D8:;
    cpu->gpr[1] = cpu->gpr[1] + 720u;   /* addi r1,r1,720 */
label_806805DC:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_806801E8(CPUState* cpu) {
    goto label_806801E8;   /* the region is a graph: enter at the row's pc */
label_806801E8:;
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 0 */
label_806801EC:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r4,0(r3) */
label_806801F0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80680214;   /* 12, 2, 0x80680214 */
label_806801F4:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_806801F8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80680214;   /* 4, 2, 0x80680214 */
label_806801FC:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80680200:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80680204:;
    cpu->gpr[5] = 4294967295u;   /* li r5,-1 */
label_80680208:;
    cpu->lr = 0x8068020Cu;   /* continuation of the call at 80680208 */
    return 0x80686EDCu;
label_80680214:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80680218:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80680220;   /* 4, 2, 0x80680220 */
label_8068021C:;
    cpu->gpr[4] = cpu->gpr[13] + 4294939944u;   /* addi r4,r13,-27352 */
label_80680220:;
    cpu->gpr[3] = cpu->gpr[1] + 128u;   /* addi r3,r1,128 */
label_80680224:;
    cpu->gpr[5] = 512u;   /* li r5,512 */
label_80680228:;
    cpu->lr = 0x8068022Cu;   /* continuation of the call at 80680228 */
    return 0x8067E060u;
}

u32 tls_native_fn_8068020C(CPUState* cpu) {
    goto label_8068020C;   /* the region is a graph: enter at the row's pc */
label_8068020C:;
    cpu->gpr[3] = 4294967295u;   /* li r3,-1 */
label_80680210:;
    goto label_806805CC;   /* b 0x806805CC */
label_806805CC:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)652; for (u32 k = 15u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 15u)); }   /* lmw r15, 652(r1) */
label_806805D0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)724);   /* lwz r0,724(r1) */
label_806805D4:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_806805D8:;
    cpu->gpr[1] = cpu->gpr[1] + 720u;   /* addi r1,r1,720 */
label_806805DC:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8068022C(CPUState* cpu) {
    goto label_8068022C;   /* the region is a graph: enter at the row's pc */
label_8068022C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80680230:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_806803DC;   /* 12, 0, 0x806803DC */
label_80680234:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[18] = cpu->gpr[1] + 128u;   /* addi r18,r1,128 */
label_80680238:;
    goto label_8068024C;   /* b 0x8068024C */
label_8068024C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 0 */
label_80680250:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80680274;   /* 12, 2, 0x80680274 */
label_80680254:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[18]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r18, 0 */
label_80680258:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80680274;   /* 4, 2, 0x80680274 */
label_8068025C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80680260:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80680264:;
    cpu->gpr[5] = 4294967295u;   /* li r5,-1 */
label_80680268:;
    cpu->lr = 0x8068026Cu;   /* continuation of the call at 80680268 */
    return 0x80686EDCu;
label_80680274:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[18]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r18, 0 */
label_80680278:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80680280;   /* 4, 2, 0x80680280 */
label_8068027C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[18] = cpu->gpr[22] + 36u;   /* addi r18,r22,36 */
label_80680280:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)115);   /* lbz r0,115(r1) */
label_80680284:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80680288:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806802B4;   /* 12, 2, 0x806802B4 */
label_8068028C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)114);   /* lbz r0,114(r1) */
label_80680290:;
    cpu->gpr[19] = mem_read8(cpu, cpu->gpr[18] + (u32)(s32)0);   /* lbz r19,0(r18) */
label_80680294:;
    cpu->gpr[18] = cpu->gpr[18] + 1u;   /* addi r18,r18,1 */
label_80680298:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8068029C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80680420;   /* 12, 2, 0x80680420 */
label_806802A0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_806802A4:;
    { s32 val_a = (s32)(cpu->gpr[19]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r19, r0 */
label_806802A8:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80680420;   /* 4, 1, 0x80680420 */
label_806802AC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[19] = cpu->gpr[0];   /* or r19, r0, r0 */
label_806802B0:;
    goto label_80680420;   /* b 0x80680420 */
label_806802B4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)114);   /* lbz r0,114(r1) */
label_806802B8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_806802BC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806802E4;   /* 12, 2, 0x806802E4 */
label_806802C0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[19] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r19,124(r1) */
label_806802C4:;
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
label_806802C8:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_806802CC:;
    cpu->gpr[5] = cpu->gpr[19];   /* or r5, r19, r19 */
label_806802D0:;
    cpu->lr = 0x806802D4u;   /* continuation of the call at 806802D0 */
    return 0x8067E1E4u;
label_806802E4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
label_806802E8:;
    cpu->lr = 0x806802ECu;   /* continuation of the call at 806802E8 */
    return 0x8069533Cu;
label_806803DC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[16];   /* or r3, r16, r16 */
label_806803E0:;
    cpu->lr = 0x806803E4u;   /* continuation of the call at 806803E0 */
    return 0x8069533Cu;
label_80680420:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lbz r0,112(r1) */
label_80680424:;
    cpu->gpr[16] = cpu->gpr[19];   /* or r16, r19, r19 */
label_80680428:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8068042C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8068053C;   /* 12, 2, 0x8068053C */
label_80680430:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_80680434:;
    cpu->gpr[3] = 32u;   /* li r3,32 */
label_80680438:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80680440;   /* 4, 2, 0x80680440 */
label_8068043C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 48u;   /* li r3,48 */
label_80680440:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)9, (u8)cpu->gpr[3]);   /* stb r3,9(r1) */
label_80680444:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[18] + (u32)(s32)0);   /* lbz r0,0(r18) */
label_80680448:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r0, r0 */
label_8068044C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(43u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 43 */
label_80680450:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80680464;   /* 12, 2, 0x80680464 */
label_80680454:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(45u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 45 */
label_80680458:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80680464;   /* 12, 2, 0x80680464 */
label_8068045C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(32u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 32 */
label_80680460:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806804A0;   /* 4, 2, 0x806804A0 */
label_80680464:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[3];   /* extsb r0, r3 */
label_80680468:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(48u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 48 */
label_8068046C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806804A0;   /* 4, 2, 0x806804A0 */
label_80680470:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[25];   /* or r12, r25, r25 */
label_80680474:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_80680478:;
    cpu->gpr[4] = cpu->gpr[18];   /* or r4, r18, r18 */
label_8068047C:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_80680480:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80680484:;
    cpu->lr = 0x80680488u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_806804A0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lbz r0,112(r1) */
label_806804A4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_806804A8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80680530;   /* 4, 2, 0x80680530 */
label_806804AC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)117);   /* lbz r0,117(r1) */
label_806804B0:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(97u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0061 */
label_806804B4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806804C0;   /* 12, 2, 0x806804C0 */
label_806804B8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(65u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0041 */
label_806804BC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80680530;   /* 4, 2, 0x80680530 */
label_806804C0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[19]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r19, 2 */
label_806804C4:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_806804D0;   /* 4, 0, 0x806804D0 */
label_806804C8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 4294967295u;   /* li r3,-1 */
label_806804CC:;
    goto label_806805CC;   /* b 0x806805CC */
label_806804D0:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[25];   /* or r12, r25, r25 */
label_806804D4:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_806804D8:;
    cpu->gpr[4] = cpu->gpr[18];   /* or r4, r18, r18 */
label_806804DC:;
    cpu->gpr[5] = 2u;   /* li r5,2 */
label_806804E0:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_806804E4:;
    cpu->lr = 0x806804E8u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_80680504:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[25];   /* or r12, r25, r25 */
label_80680508:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_8068050C:;
    cpu->gpr[4] = cpu->gpr[1] + 9u;   /* addi r4,r1,9 */
label_80680510:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_80680514:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80680518:;
    cpu->lr = 0x8068051Cu;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_80680530:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r0,120(r1) */
label_80680534:;
    { s32 val_a = (s32)(cpu->gpr[16]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r16, r0 */
label_80680538:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80680504u;   /* loop yield: hand the head back */
        goto label_80680504;
    }   /* 12, 0, 0x80680504 */
label_8068053C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[19]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r19, 0 */
label_80680540:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8068056C;   /* 12, 2, 0x8068056C */
label_80680544:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[25];   /* or r12, r25, r25 */
label_80680548:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_8068054C:;
    cpu->gpr[4] = cpu->gpr[18];   /* or r4, r18, r18 */
label_80680550:;
    cpu->gpr[5] = cpu->gpr[19];   /* or r5, r19, r19 */
label_80680554:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80680558:;
    cpu->lr = 0x8068055Cu;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_8068056C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lbz r0,112(r1) */
label_80680570:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80680574:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806805B8;   /* 4, 2, 0x806805B8 */
label_80680578:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_806805AC;   /* b 0x806805AC */
label_8068057C:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[25];   /* or r12, r25, r25 */
label_80680580:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_80680584:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)8, (u8)cpu->gpr[24]);   /* stb r24,8(r1) */
label_80680588:;
    cpu->gpr[4] = cpu->gpr[1] + 8u;   /* addi r4,r1,8 */
label_8068058C:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_80680590:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80680594:;
    cpu->lr = 0x80680598u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_806805AC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r0,120(r1) */
label_806805B0:;
    { s32 val_a = (s32)(cpu->gpr[16]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r16, r0 */
label_806805B4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8068057Cu;   /* loop yield: hand the head back */
        goto label_8068057C;
    }   /* 12, 0, 0x8068057C */
label_806805B8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[17] = cpu->gpr[17] + cpu->gpr[16];   /* add r17, r17, r16 */
label_806805BC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[15] + (u32)(s32)0);   /* lbz r0,0(r15) */
label_806805C0:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806805C4:;
    if ((cpu->cr & 0x20000000u) == 0u) return 0x8067FD7Cu;   /* 4, 2, 0x8067FD7C */
label_806805C8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[17];   /* or r3, r17, r17 */
label_806805CC:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)652; for (u32 k = 15u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 15u)); }   /* lmw r15, 652(r1) */
label_806805D0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)724);   /* lwz r0,724(r1) */
label_806805D4:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_806805D8:;
    cpu->gpr[1] = cpu->gpr[1] + 720u;   /* addi r1,r1,720 */
label_806805DC:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80680248(CPUState* cpu) {
    goto label_80680248;   /* the region is a graph: enter at the row's pc */
label_80680248:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[18] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r18,0(r3) */
label_8068024C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 0 */
label_80680250:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80680274;   /* 12, 2, 0x80680274 */
label_80680254:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[18]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r18, 0 */
label_80680258:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80680274;   /* 4, 2, 0x80680274 */
label_8068025C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80680260:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80680264:;
    cpu->gpr[5] = 4294967295u;   /* li r5,-1 */
label_80680268:;
    cpu->lr = 0x8068026Cu;   /* continuation of the call at 80680268 */
    return 0x80686EDCu;
label_80680274:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[18]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r18, 0 */
label_80680278:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80680280;   /* 4, 2, 0x80680280 */
label_8068027C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[18] = cpu->gpr[22] + 36u;   /* addi r18,r22,36 */
label_80680280:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)115);   /* lbz r0,115(r1) */
label_80680284:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80680288:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806802B4;   /* 12, 2, 0x806802B4 */
label_8068028C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)114);   /* lbz r0,114(r1) */
label_80680290:;
    cpu->gpr[19] = mem_read8(cpu, cpu->gpr[18] + (u32)(s32)0);   /* lbz r19,0(r18) */
label_80680294:;
    cpu->gpr[18] = cpu->gpr[18] + 1u;   /* addi r18,r18,1 */
label_80680298:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8068029C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80680420;   /* 12, 2, 0x80680420 */
label_806802A0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_806802A4:;
    { s32 val_a = (s32)(cpu->gpr[19]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r19, r0 */
label_806802A8:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80680420;   /* 4, 1, 0x80680420 */
label_806802AC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[19] = cpu->gpr[0];   /* or r19, r0, r0 */
label_806802B0:;
    goto label_80680420;   /* b 0x80680420 */
label_806802B4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)114);   /* lbz r0,114(r1) */
label_806802B8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_806802BC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806802E4;   /* 12, 2, 0x806802E4 */
label_806802C0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[19] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r19,124(r1) */
label_806802C4:;
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
label_806802C8:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_806802CC:;
    cpu->gpr[5] = cpu->gpr[19];   /* or r5, r19, r19 */
label_806802D0:;
    cpu->lr = 0x806802D4u;   /* continuation of the call at 806802D0 */
    return 0x8067E1E4u;
label_806802E4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
label_806802E8:;
    cpu->lr = 0x806802ECu;   /* continuation of the call at 806802E8 */
    return 0x8069533Cu;
label_80680420:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lbz r0,112(r1) */
label_80680424:;
    cpu->gpr[16] = cpu->gpr[19];   /* or r16, r19, r19 */
label_80680428:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8068042C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8068053C;   /* 12, 2, 0x8068053C */
label_80680430:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_80680434:;
    cpu->gpr[3] = 32u;   /* li r3,32 */
label_80680438:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80680440;   /* 4, 2, 0x80680440 */
label_8068043C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 48u;   /* li r3,48 */
label_80680440:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)9, (u8)cpu->gpr[3]);   /* stb r3,9(r1) */
label_80680444:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[18] + (u32)(s32)0);   /* lbz r0,0(r18) */
label_80680448:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r0, r0 */
label_8068044C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(43u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 43 */
label_80680450:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80680464;   /* 12, 2, 0x80680464 */
label_80680454:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(45u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 45 */
label_80680458:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80680464;   /* 12, 2, 0x80680464 */
label_8068045C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(32u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 32 */
label_80680460:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806804A0;   /* 4, 2, 0x806804A0 */
label_80680464:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[3];   /* extsb r0, r3 */
label_80680468:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(48u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 48 */
label_8068046C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806804A0;   /* 4, 2, 0x806804A0 */
label_80680470:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[25];   /* or r12, r25, r25 */
label_80680474:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_80680478:;
    cpu->gpr[4] = cpu->gpr[18];   /* or r4, r18, r18 */
label_8068047C:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_80680480:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80680484:;
    cpu->lr = 0x80680488u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_806804A0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lbz r0,112(r1) */
label_806804A4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_806804A8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80680530;   /* 4, 2, 0x80680530 */
label_806804AC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)117);   /* lbz r0,117(r1) */
label_806804B0:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(97u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0061 */
label_806804B4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806804C0;   /* 12, 2, 0x806804C0 */
label_806804B8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(65u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0041 */
label_806804BC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80680530;   /* 4, 2, 0x80680530 */
label_806804C0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[19]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r19, 2 */
label_806804C4:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_806804D0;   /* 4, 0, 0x806804D0 */
label_806804C8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 4294967295u;   /* li r3,-1 */
label_806804CC:;
    goto label_806805CC;   /* b 0x806805CC */
label_806804D0:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[25];   /* or r12, r25, r25 */
label_806804D4:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_806804D8:;
    cpu->gpr[4] = cpu->gpr[18];   /* or r4, r18, r18 */
label_806804DC:;
    cpu->gpr[5] = 2u;   /* li r5,2 */
label_806804E0:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_806804E4:;
    cpu->lr = 0x806804E8u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_80680504:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[25];   /* or r12, r25, r25 */
label_80680508:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_8068050C:;
    cpu->gpr[4] = cpu->gpr[1] + 9u;   /* addi r4,r1,9 */
label_80680510:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_80680514:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80680518:;
    cpu->lr = 0x8068051Cu;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_80680530:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r0,120(r1) */
label_80680534:;
    { s32 val_a = (s32)(cpu->gpr[16]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r16, r0 */
label_80680538:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80680504u;   /* loop yield: hand the head back */
        goto label_80680504;
    }   /* 12, 0, 0x80680504 */
label_8068053C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[19]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r19, 0 */
label_80680540:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8068056C;   /* 12, 2, 0x8068056C */
label_80680544:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[25];   /* or r12, r25, r25 */
label_80680548:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_8068054C:;
    cpu->gpr[4] = cpu->gpr[18];   /* or r4, r18, r18 */
label_80680550:;
    cpu->gpr[5] = cpu->gpr[19];   /* or r5, r19, r19 */
label_80680554:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80680558:;
    cpu->lr = 0x8068055Cu;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_8068056C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lbz r0,112(r1) */
label_80680570:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80680574:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806805B8;   /* 4, 2, 0x806805B8 */
label_80680578:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_806805AC;   /* b 0x806805AC */
label_8068057C:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[25];   /* or r12, r25, r25 */
label_80680580:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_80680584:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)8, (u8)cpu->gpr[24]);   /* stb r24,8(r1) */
label_80680588:;
    cpu->gpr[4] = cpu->gpr[1] + 8u;   /* addi r4,r1,8 */
label_8068058C:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_80680590:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80680594:;
    cpu->lr = 0x80680598u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_806805AC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r0,120(r1) */
label_806805B0:;
    { s32 val_a = (s32)(cpu->gpr[16]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r16, r0 */
label_806805B4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8068057Cu;   /* loop yield: hand the head back */
        goto label_8068057C;
    }   /* 12, 0, 0x8068057C */
label_806805B8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[17] = cpu->gpr[17] + cpu->gpr[16];   /* add r17, r17, r16 */
label_806805BC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[15] + (u32)(s32)0);   /* lbz r0,0(r15) */
label_806805C0:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806805C4:;
    if ((cpu->cr & 0x20000000u) == 0u) return 0x8067FD7Cu;   /* 4, 2, 0x8067FD7C */
label_806805C8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[17];   /* or r3, r17, r17 */
label_806805CC:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)652; for (u32 k = 15u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 15u)); }   /* lmw r15, 652(r1) */
label_806805D0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)724);   /* lwz r0,724(r1) */
label_806805D4:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_806805D8:;
    cpu->gpr[1] = cpu->gpr[1] + 720u;   /* addi r1,r1,720 */
label_806805DC:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8068026C(CPUState* cpu) {
    goto label_8068026C;   /* the region is a graph: enter at the row's pc */
label_8068026C:;
    cpu->gpr[3] = 4294967295u;   /* li r3,-1 */
label_80680270:;
    goto label_806805CC;   /* b 0x806805CC */
label_806805CC:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)652; for (u32 k = 15u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 15u)); }   /* lmw r15, 652(r1) */
label_806805D0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)724);   /* lwz r0,724(r1) */
label_806805D4:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_806805D8:;
    cpu->gpr[1] = cpu->gpr[1] + 720u;   /* addi r1,r1,720 */
label_806805DC:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_806802D4(CPUState* cpu) {
    goto label_806802D4;   /* the region is a graph: enter at the row's pc */
label_806802D4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_806802D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80680420;   /* 12, 2, 0x80680420 */
label_806802DC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[19] = cpu->gpr[3] - cpu->gpr[18];   /* subf r19, r18, r3 */
label_806802E0:;
    goto label_80680420;   /* b 0x80680420 */
label_80680420:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lbz r0,112(r1) */
label_80680424:;
    cpu->gpr[16] = cpu->gpr[19];   /* or r16, r19, r19 */
label_80680428:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8068042C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8068053C;   /* 12, 2, 0x8068053C */
label_80680430:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_80680434:;
    cpu->gpr[3] = 32u;   /* li r3,32 */
label_80680438:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80680440;   /* 4, 2, 0x80680440 */
label_8068043C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 48u;   /* li r3,48 */
label_80680440:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)9, (u8)cpu->gpr[3]);   /* stb r3,9(r1) */
label_80680444:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[18] + (u32)(s32)0);   /* lbz r0,0(r18) */
label_80680448:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r0, r0 */
label_8068044C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(43u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 43 */
label_80680450:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80680464;   /* 12, 2, 0x80680464 */
label_80680454:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(45u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 45 */
label_80680458:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80680464;   /* 12, 2, 0x80680464 */
label_8068045C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(32u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 32 */
label_80680460:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806804A0;   /* 4, 2, 0x806804A0 */
label_80680464:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[3];   /* extsb r0, r3 */
label_80680468:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(48u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 48 */
label_8068046C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806804A0;   /* 4, 2, 0x806804A0 */
label_80680470:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[25];   /* or r12, r25, r25 */
label_80680474:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_80680478:;
    cpu->gpr[4] = cpu->gpr[18];   /* or r4, r18, r18 */
label_8068047C:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_80680480:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80680484:;
    cpu->lr = 0x80680488u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_806804A0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lbz r0,112(r1) */
label_806804A4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_806804A8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80680530;   /* 4, 2, 0x80680530 */
label_806804AC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)117);   /* lbz r0,117(r1) */
label_806804B0:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(97u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0061 */
label_806804B4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806804C0;   /* 12, 2, 0x806804C0 */
label_806804B8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(65u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0041 */
label_806804BC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80680530;   /* 4, 2, 0x80680530 */
label_806804C0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[19]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r19, 2 */
label_806804C4:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_806804D0;   /* 4, 0, 0x806804D0 */
label_806804C8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 4294967295u;   /* li r3,-1 */
label_806804CC:;
    goto label_806805CC;   /* b 0x806805CC */
label_806804D0:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[25];   /* or r12, r25, r25 */
label_806804D4:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_806804D8:;
    cpu->gpr[4] = cpu->gpr[18];   /* or r4, r18, r18 */
label_806804DC:;
    cpu->gpr[5] = 2u;   /* li r5,2 */
label_806804E0:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_806804E4:;
    cpu->lr = 0x806804E8u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_80680504:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[25];   /* or r12, r25, r25 */
label_80680508:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_8068050C:;
    cpu->gpr[4] = cpu->gpr[1] + 9u;   /* addi r4,r1,9 */
label_80680510:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_80680514:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80680518:;
    cpu->lr = 0x8068051Cu;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_80680530:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r0,120(r1) */
label_80680534:;
    { s32 val_a = (s32)(cpu->gpr[16]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r16, r0 */
label_80680538:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80680504u;   /* loop yield: hand the head back */
        goto label_80680504;
    }   /* 12, 0, 0x80680504 */
label_8068053C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[19]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r19, 0 */
label_80680540:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8068056C;   /* 12, 2, 0x8068056C */
label_80680544:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[25];   /* or r12, r25, r25 */
label_80680548:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_8068054C:;
    cpu->gpr[4] = cpu->gpr[18];   /* or r4, r18, r18 */
label_80680550:;
    cpu->gpr[5] = cpu->gpr[19];   /* or r5, r19, r19 */
label_80680554:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80680558:;
    cpu->lr = 0x8068055Cu;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_8068056C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lbz r0,112(r1) */
label_80680570:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80680574:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806805B8;   /* 4, 2, 0x806805B8 */
label_80680578:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_806805AC;   /* b 0x806805AC */
label_8068057C:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[25];   /* or r12, r25, r25 */
label_80680580:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_80680584:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)8, (u8)cpu->gpr[24]);   /* stb r24,8(r1) */
label_80680588:;
    cpu->gpr[4] = cpu->gpr[1] + 8u;   /* addi r4,r1,8 */
label_8068058C:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_80680590:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80680594:;
    cpu->lr = 0x80680598u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_806805AC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r0,120(r1) */
label_806805B0:;
    { s32 val_a = (s32)(cpu->gpr[16]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r16, r0 */
label_806805B4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8068057Cu;   /* loop yield: hand the head back */
        goto label_8068057C;
    }   /* 12, 0, 0x8068057C */
label_806805B8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[17] = cpu->gpr[17] + cpu->gpr[16];   /* add r17, r17, r16 */
label_806805BC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[15] + (u32)(s32)0);   /* lbz r0,0(r15) */
label_806805C0:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806805C4:;
    if ((cpu->cr & 0x20000000u) == 0u) return 0x8067FD7Cu;   /* 4, 2, 0x8067FD7C */
label_806805C8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[17];   /* or r3, r17, r17 */
label_806805CC:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)652; for (u32 k = 15u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 15u)); }   /* lmw r15, 652(r1) */
label_806805D0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)724);   /* lwz r0,724(r1) */
label_806805D4:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_806805D8:;
    cpu->gpr[1] = cpu->gpr[1] + 720u;   /* addi r1,r1,720 */
label_806805DC:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_806802EC(CPUState* cpu) {
    goto label_806802EC;   /* the region is a graph: enter at the row's pc */
label_806802EC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[19] = cpu->gpr[3];   /* or r19, r3, r3 */
label_806802F0:;
    goto label_80680420;   /* b 0x80680420 */
label_80680420:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lbz r0,112(r1) */
label_80680424:;
    cpu->gpr[16] = cpu->gpr[19];   /* or r16, r19, r19 */
label_80680428:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8068042C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8068053C;   /* 12, 2, 0x8068053C */
label_80680430:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_80680434:;
    cpu->gpr[3] = 32u;   /* li r3,32 */
label_80680438:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80680440;   /* 4, 2, 0x80680440 */
label_8068043C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 48u;   /* li r3,48 */
label_80680440:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)9, (u8)cpu->gpr[3]);   /* stb r3,9(r1) */
label_80680444:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[18] + (u32)(s32)0);   /* lbz r0,0(r18) */
label_80680448:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r0, r0 */
label_8068044C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(43u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 43 */
label_80680450:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80680464;   /* 12, 2, 0x80680464 */
label_80680454:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(45u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 45 */
label_80680458:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80680464;   /* 12, 2, 0x80680464 */
label_8068045C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(32u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 32 */
label_80680460:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806804A0;   /* 4, 2, 0x806804A0 */
label_80680464:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[3];   /* extsb r0, r3 */
label_80680468:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(48u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 48 */
label_8068046C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806804A0;   /* 4, 2, 0x806804A0 */
label_80680470:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[25];   /* or r12, r25, r25 */
label_80680474:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_80680478:;
    cpu->gpr[4] = cpu->gpr[18];   /* or r4, r18, r18 */
label_8068047C:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_80680480:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80680484:;
    cpu->lr = 0x80680488u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_806804A0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lbz r0,112(r1) */
label_806804A4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_806804A8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80680530;   /* 4, 2, 0x80680530 */
label_806804AC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)117);   /* lbz r0,117(r1) */
label_806804B0:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(97u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0061 */
label_806804B4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806804C0;   /* 12, 2, 0x806804C0 */
label_806804B8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(65u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0041 */
label_806804BC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80680530;   /* 4, 2, 0x80680530 */
label_806804C0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[19]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r19, 2 */
label_806804C4:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_806804D0;   /* 4, 0, 0x806804D0 */
label_806804C8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 4294967295u;   /* li r3,-1 */
label_806804CC:;
    goto label_806805CC;   /* b 0x806805CC */
label_806804D0:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[25];   /* or r12, r25, r25 */
label_806804D4:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_806804D8:;
    cpu->gpr[4] = cpu->gpr[18];   /* or r4, r18, r18 */
label_806804DC:;
    cpu->gpr[5] = 2u;   /* li r5,2 */
label_806804E0:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_806804E4:;
    cpu->lr = 0x806804E8u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_80680504:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[25];   /* or r12, r25, r25 */
label_80680508:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_8068050C:;
    cpu->gpr[4] = cpu->gpr[1] + 9u;   /* addi r4,r1,9 */
label_80680510:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_80680514:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80680518:;
    cpu->lr = 0x8068051Cu;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_80680530:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r0,120(r1) */
label_80680534:;
    { s32 val_a = (s32)(cpu->gpr[16]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r16, r0 */
label_80680538:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80680504u;   /* loop yield: hand the head back */
        goto label_80680504;
    }   /* 12, 0, 0x80680504 */
label_8068053C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[19]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r19, 0 */
label_80680540:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8068056C;   /* 12, 2, 0x8068056C */
label_80680544:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[25];   /* or r12, r25, r25 */
label_80680548:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_8068054C:;
    cpu->gpr[4] = cpu->gpr[18];   /* or r4, r18, r18 */
label_80680550:;
    cpu->gpr[5] = cpu->gpr[19];   /* or r5, r19, r19 */
label_80680554:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80680558:;
    cpu->lr = 0x8068055Cu;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_8068056C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lbz r0,112(r1) */
label_80680570:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80680574:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806805B8;   /* 4, 2, 0x806805B8 */
label_80680578:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_806805AC;   /* b 0x806805AC */
label_8068057C:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[25];   /* or r12, r25, r25 */
label_80680580:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_80680584:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)8, (u8)cpu->gpr[24]);   /* stb r24,8(r1) */
label_80680588:;
    cpu->gpr[4] = cpu->gpr[1] + 8u;   /* addi r4,r1,8 */
label_8068058C:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_80680590:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80680594:;
    cpu->lr = 0x80680598u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_806805AC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r0,120(r1) */
label_806805B0:;
    { s32 val_a = (s32)(cpu->gpr[16]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r16, r0 */
label_806805B4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8068057Cu;   /* loop yield: hand the head back */
        goto label_8068057C;
    }   /* 12, 0, 0x8068057C */
label_806805B8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[17] = cpu->gpr[17] + cpu->gpr[16];   /* add r17, r17, r16 */
label_806805BC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[15] + (u32)(s32)0);   /* lbz r0,0(r15) */
label_806805C0:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806805C4:;
    if ((cpu->cr & 0x20000000u) == 0u) return 0x8067FD7Cu;   /* 4, 2, 0x8067FD7C */
label_806805C8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[17];   /* or r3, r17, r17 */
label_806805CC:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)652; for (u32 k = 15u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 15u)); }   /* lmw r15, 652(r1) */
label_806805D0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)724);   /* lwz r0,724(r1) */
label_806805D4:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_806805D8:;
    cpu->gpr[1] = cpu->gpr[1] + 720u;   /* addi r1,r1,720 */
label_806805DC:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80680300(CPUState* cpu) {
    goto label_80680300;   /* the region is a graph: enter at the row's pc */
label_80680300:;
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 0 */
label_80680304:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r3,0(r3) */
label_80680308:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80680324;   /* 12, 2, 0x80680324 */
label_8068030C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80680310:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80680314:;
    cpu->gpr[5] = 4294967295u;   /* li r5,-1 */
label_80680318:;
    cpu->lr = 0x8068031Cu;   /* continuation of the call at 80680318 */
    return 0x80686EDCu;
label_80680324:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lbz r0,116(r1) */
label_80680328:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8068032C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80680364;   /* 12, 2, 0x80680364 */
label_80680330:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_80680334:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8068036C;   /* 12, 2, 0x8068036C */
label_80680338:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 3 */
label_8068033C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80680374;   /* 12, 2, 0x80680374 */
label_80680340:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 6 */
label_80680344:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8068037C;   /* 12, 2, 0x8068037C */
label_80680348:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(7u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 7 */
label_8068034C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8068038C;   /* 12, 2, 0x8068038C */
label_80680350:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 8 */
label_80680354:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80680394;   /* 12, 2, 0x80680394 */
label_80680358:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_8068035C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8068039C;   /* 12, 2, 0x8068039C */
label_80680360:;
    goto label_806805BC;   /* b 0x806805BC */
label_80680364:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[17]);   /* stw r17,0(r3) */
label_80680368:;
    goto label_806805BC;   /* b 0x806805BC */
label_8068036C:;
    mem_write16(cpu, cpu->gpr[3] + (u32)(s32)0, (u16)cpu->gpr[17]);   /* sth r17,0(r3) */
label_80680370:;
    goto label_806805BC;   /* b 0x806805BC */
label_80680374:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[17]);   /* stw r17,0(r3) */
label_80680378:;
    goto label_806805BC;   /* b 0x806805BC */
label_8068037C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[17]);   /* stw r17,4(r3) */
label_80680380:;
    { u32 value = cpu->gpr[17];
      cpu->gpr[0] = (u32)((s32)value >> 31u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 31u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r17, 31 */
label_80680384:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r3) */
label_80680388:;
    goto label_806805BC;   /* b 0x806805BC */
label_8068038C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[17]);   /* stw r17,0(r3) */
label_80680390:;
    goto label_806805BC;   /* b 0x806805BC */
label_80680394:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[17]);   /* stw r17,0(r3) */
label_80680398:;
    goto label_806805BC;   /* b 0x806805BC */
label_8068039C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[17]);   /* stw r17,4(r3) */
label_806803A0:;
    { u32 value = cpu->gpr[17];
      cpu->gpr[0] = (u32)((s32)value >> 31u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 31u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r17, 31 */
label_806803A4:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r3) */
label_806803A8:;
    goto label_806805BC;   /* b 0x806805BC */
label_806805BC:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[15] + (u32)(s32)0);   /* lbz r0,0(r15) */
label_806805C0:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806805C4:;
    if ((cpu->cr & 0x20000000u) == 0u) return 0x8067FD7Cu;   /* 4, 2, 0x8067FD7C */
label_806805C8:;
    cpu->gpr[3] = cpu->gpr[17];   /* or r3, r17, r17 */
label_806805CC:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)652; for (u32 k = 15u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 15u)); }   /* lmw r15, 652(r1) */
label_806805D0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)724);   /* lwz r0,724(r1) */
label_806805D4:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_806805D8:;
    cpu->gpr[1] = cpu->gpr[1] + 720u;   /* addi r1,r1,720 */
label_806805DC:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8068031C(CPUState* cpu) {
    goto label_8068031C;   /* the region is a graph: enter at the row's pc */
label_8068031C:;
    cpu->gpr[3] = 4294967295u;   /* li r3,-1 */
label_80680320:;
    goto label_806805CC;   /* b 0x806805CC */
label_806805CC:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)652; for (u32 k = 15u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 15u)); }   /* lmw r15, 652(r1) */
label_806805D0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)724);   /* lwz r0,724(r1) */
label_806805D4:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_806805D8:;
    cpu->gpr[1] = cpu->gpr[1] + 720u;   /* addi r1,r1,720 */
label_806805DC:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_806803BC(CPUState* cpu) {
    goto label_806803BC;   /* the region is a graph: enter at the row's pc */
label_806803BC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r0,0(r3) */
label_806803C0:;
    cpu->gpr[19] = 1u;   /* li r19,1 */
label_806803C4:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)128, (u8)cpu->gpr[0]);   /* stb r0,128(r1) */
label_806803C8:;
    goto label_80680420;   /* b 0x80680420 */
label_80680420:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lbz r0,112(r1) */
label_80680424:;
    cpu->gpr[16] = cpu->gpr[19];   /* or r16, r19, r19 */
label_80680428:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8068042C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8068053C;   /* 12, 2, 0x8068053C */
label_80680430:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_80680434:;
    cpu->gpr[3] = 32u;   /* li r3,32 */
label_80680438:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80680440;   /* 4, 2, 0x80680440 */
label_8068043C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 48u;   /* li r3,48 */
label_80680440:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)9, (u8)cpu->gpr[3]);   /* stb r3,9(r1) */
label_80680444:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[18] + (u32)(s32)0);   /* lbz r0,0(r18) */
label_80680448:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r0, r0 */
label_8068044C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(43u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 43 */
label_80680450:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80680464;   /* 12, 2, 0x80680464 */
label_80680454:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(45u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 45 */
label_80680458:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80680464;   /* 12, 2, 0x80680464 */
label_8068045C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(32u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 32 */
label_80680460:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806804A0;   /* 4, 2, 0x806804A0 */
label_80680464:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[3];   /* extsb r0, r3 */
label_80680468:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(48u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 48 */
label_8068046C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806804A0;   /* 4, 2, 0x806804A0 */
label_80680470:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[25];   /* or r12, r25, r25 */
label_80680474:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_80680478:;
    cpu->gpr[4] = cpu->gpr[18];   /* or r4, r18, r18 */
label_8068047C:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_80680480:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80680484:;
    cpu->lr = 0x80680488u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_806804A0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lbz r0,112(r1) */
label_806804A4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_806804A8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80680530;   /* 4, 2, 0x80680530 */
label_806804AC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)117);   /* lbz r0,117(r1) */
label_806804B0:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(97u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0061 */
label_806804B4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806804C0;   /* 12, 2, 0x806804C0 */
label_806804B8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(65u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0041 */
label_806804BC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80680530;   /* 4, 2, 0x80680530 */
label_806804C0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[19]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r19, 2 */
label_806804C4:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_806804D0;   /* 4, 0, 0x806804D0 */
label_806804C8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 4294967295u;   /* li r3,-1 */
label_806804CC:;
    goto label_806805CC;   /* b 0x806805CC */
label_806804D0:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[25];   /* or r12, r25, r25 */
label_806804D4:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_806804D8:;
    cpu->gpr[4] = cpu->gpr[18];   /* or r4, r18, r18 */
label_806804DC:;
    cpu->gpr[5] = 2u;   /* li r5,2 */
label_806804E0:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_806804E4:;
    cpu->lr = 0x806804E8u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_80680504:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[25];   /* or r12, r25, r25 */
label_80680508:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_8068050C:;
    cpu->gpr[4] = cpu->gpr[1] + 9u;   /* addi r4,r1,9 */
label_80680510:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_80680514:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80680518:;
    cpu->lr = 0x8068051Cu;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_80680530:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r0,120(r1) */
label_80680534:;
    { s32 val_a = (s32)(cpu->gpr[16]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r16, r0 */
label_80680538:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80680504u;   /* loop yield: hand the head back */
        goto label_80680504;
    }   /* 12, 0, 0x80680504 */
label_8068053C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[19]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r19, 0 */
label_80680540:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8068056C;   /* 12, 2, 0x8068056C */
label_80680544:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[25];   /* or r12, r25, r25 */
label_80680548:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_8068054C:;
    cpu->gpr[4] = cpu->gpr[18];   /* or r4, r18, r18 */
label_80680550:;
    cpu->gpr[5] = cpu->gpr[19];   /* or r5, r19, r19 */
label_80680554:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80680558:;
    cpu->lr = 0x8068055Cu;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_8068056C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lbz r0,112(r1) */
label_80680570:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80680574:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806805B8;   /* 4, 2, 0x806805B8 */
label_80680578:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_806805AC;   /* b 0x806805AC */
label_8068057C:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[25];   /* or r12, r25, r25 */
label_80680580:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_80680584:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)8, (u8)cpu->gpr[24]);   /* stb r24,8(r1) */
label_80680588:;
    cpu->gpr[4] = cpu->gpr[1] + 8u;   /* addi r4,r1,8 */
label_8068058C:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_80680590:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80680594:;
    cpu->lr = 0x80680598u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_806805AC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r0,120(r1) */
label_806805B0:;
    { s32 val_a = (s32)(cpu->gpr[16]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r16, r0 */
label_806805B4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8068057Cu;   /* loop yield: hand the head back */
        goto label_8068057C;
    }   /* 12, 0, 0x8068057C */
label_806805B8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[17] = cpu->gpr[17] + cpu->gpr[16];   /* add r17, r17, r16 */
label_806805BC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[15] + (u32)(s32)0);   /* lbz r0,0(r15) */
label_806805C0:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806805C4:;
    if ((cpu->cr & 0x20000000u) == 0u) return 0x8067FD7Cu;   /* 4, 2, 0x8067FD7C */
label_806805C8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[17];   /* or r3, r17, r17 */
label_806805CC:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)652; for (u32 k = 15u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 15u)); }   /* lmw r15, 652(r1) */
label_806805D0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)724);   /* lwz r0,724(r1) */
label_806805D4:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_806805D8:;
    cpu->gpr[1] = cpu->gpr[1] + 720u;   /* addi r1,r1,720 */
label_806805DC:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_806803E4(CPUState* cpu) {
    goto label_806803E4;   /* the region is a graph: enter at the row's pc */
label_806803E4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_806803E8:;
    cpu->gpr[5] = cpu->gpr[3];   /* or r5, r3, r3 */
label_806803EC:;
    cpu->gpr[17] = cpu->gpr[17] + cpu->gpr[3];   /* add r17, r17, r3 */
label_806803F0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80680418;   /* 12, 2, 0x80680418 */
label_806803F4:;
    cpu->gpr[12] = cpu->gpr[25];   /* or r12, r25, r25 */
label_806803F8:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_806803FC:;
    cpu->gpr[4] = cpu->gpr[16];   /* or r4, r16, r16 */
label_80680400:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80680404:;
    cpu->lr = 0x80680408u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_80680418:;
    cpu->gpr[3] = cpu->gpr[17];   /* or r3, r17, r17 */
label_8068041C:;
    goto label_806805CC;   /* b 0x806805CC */
label_806805CC:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)652; for (u32 k = 15u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 15u)); }   /* lmw r15, 652(r1) */
label_806805D0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)724);   /* lwz r0,724(r1) */
label_806805D4:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_806805D8:;
    cpu->gpr[1] = cpu->gpr[1] + 720u;   /* addi r1,r1,720 */
label_806805DC:;
    return cpu->lr;   /* blr */
}
