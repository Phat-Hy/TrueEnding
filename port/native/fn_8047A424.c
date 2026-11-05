/* Port of fn_8047A424 (0x8047A424, game_event_cutscene_actor.c) - 2 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8047A424  tls_native_fn_8047A424  pc  none   # returns cpu->lr (4 columns)
// PORT-ROW: 0x8047A494  tls_native_fn_8047A494  pc  none  ret:20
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

u32 tls_native_fn_8047A424(CPUState* cpu) {
label_8047A424:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
label_8047A428:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8047A42C:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 3 */
label_8047A430:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
label_8047A434:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
label_8047A438:;
    cpu->gpr[31] = cpu->gpr[4];   /* or r31, r4, r4 */
label_8047A43C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[30]);   /* stw r30,8(r1) */
label_8047A440:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_8047A444:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8047A458;   /* 4, 2, 0x8047A458 */
label_8047A448:;
    cpu->gpr[3] = 0x80790000u;   /* lis r3,-32647 */
label_8047A44C:;
    cpu->gpr[3] = cpu->gpr[3] + 96u;   /* addi r3,r3,96 */
label_8047A450:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r4) */
label_8047A454:;
    goto label_8047A4B0;   /* b 0x8047A4B0 */
label_8047A458:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_8047A45C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8047A46C;   /* 4, 2, 0x8047A46C */
label_8047A460:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r0,0(r3) */
label_8047A464:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r4) */
label_8047A468:;
    goto label_8047A4B0;   /* b 0x8047A4B0 */
label_8047A46C:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 1 */
label_8047A470:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8047A480;   /* 4, 2, 0x8047A480 */
label_8047A474:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8047A478:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r4) */
label_8047A47C:;
    goto label_8047A4B0;   /* b 0x8047A4B0 */
label_8047A480:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r5,0(r4) */
label_8047A484:;
    cpu->gpr[3] = 0x80790000u;   /* lis r3,-32647 */
label_8047A488:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)96);   /* lwz r4,96(r3) */
label_8047A48C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r3,0(r5) */
label_8047A490:;
    cpu->lr = 0x8047A494u;   /* continuation of the call at 8047A490 */
    return 0x80682428u;
label_8047A4B0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
label_8047A4B4:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
label_8047A4B8:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r30,8(r1) */
label_8047A4BC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8047A4C0:;
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
label_8047A4C4:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8047A494(CPUState* cpu) {
label_8047A494:;
    cpu->gpr[0] = cpu->gpr[3] ? (u32)__builtin_clz(cpu->gpr[3]) : 32u;   /* cntlzw r0, r3 */
label_8047A498:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm. r0, r0, 27, 5, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8047A49C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8047A4A8;   /* 12, 2, 0x8047A4A8 */
label_8047A4A0:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)0, cpu->gpr[30]);   /* stw r30,0(r31) */
label_8047A4A4:;
    goto label_8047A4B0;   /* b 0x8047A4B0 */
label_8047A4A8:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8047A4AC:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r31) */
label_8047A4B0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
label_8047A4B4:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
label_8047A4B8:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r30,8(r1) */
label_8047A4BC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8047A4C0:;
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
label_8047A4C4:;
    return cpu->lr;   /* blr */
}
