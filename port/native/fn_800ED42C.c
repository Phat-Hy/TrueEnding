/* Port of cam_setLookAtTarget (0x800ED42C, game_cam_controller.c) - 5 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800ED42C  tls_native_fn_800ED42C  pc  none   # returns cpu->lr (4 columns)
// PORT-ROW: 0x800ED46C  tls_native_fn_800ED46C  pc  none  ret:20
// PORT-ROW: 0x800ED490  tls_native_fn_800ED490  pc  none  ret:20
// PORT-ROW: 0x800ED4AC  tls_native_fn_800ED4AC  pc  none  ret:20
// PORT-ROW: 0x800ED4BC  tls_native_fn_800ED4BC  pc  none  ret:20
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

u32 tls_native_fn_800ED42C(CPUState* cpu) {
label_800ED42C:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
label_800ED430:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800ED434:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800ED438:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
label_800ED43C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
label_800ED440:;
    cpu->gpr[31] = cpu->gpr[4];   /* or r31, r4, r4 */
label_800ED444:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[30]);   /* stw r30,8(r1) */
label_800ED448:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_800ED44C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800ED4BC;   /* 12, 2, 0x800ED4BC */
label_800ED450:;
    /* 5c.46 AP-DV: `addic` SETS XER[CA] AND THIS BODY WAS EMITTED BEFORE AP-DM TAUGHT THE PIECE
     * EMITTER THAT (tools/port_emit_pieces.py's addic branch carries the note). The old rendering was
     * a bare `cpu->gpr[0] = cpu->gpr[3] + 48u;`, so the guest kept whatever CA the last adde/subfe
     * left - 0x20000000 against the chunk's 0 - on 320 183 calls (the register check's xer row).
     * A FIXED EMITTER DOES NOT REWRITE A BODY ALREADY ON DISK; these three lines are the stale copy.
     * The chunk's own shape: a 64-bit sum with CA taken from bit 32. */
    { u64 tls_res = (u64)cpu->gpr[3] + (u64)(u32)(s32)48u;
      cpu->gpr[0] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r0, r3, 48 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800ED454:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800ED46C;   /* 12, 2, 0x800ED46C */
label_800ED458:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)48);   /* lwz r0,48(r3) */
label_800ED45C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm. r0, r0, 1, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800ED460:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800ED46C;   /* 12, 2, 0x800ED46C */
label_800ED464:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)56);   /* lwz r3,56(r3) */
label_800ED468:;
    cpu->lr = 0x800ED46Cu;   /* continuation of the call at 800ED468 */
    return 0x80084684u;
label_800ED46C:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 0 */
label_800ED470:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800ED4AC;   /* 12, 2, 0x800ED4AC */
label_800ED474:;
    { u64 tls_res = (u64)cpu->gpr[30] + (u64)(u32)(s32)12u;   /* addic. r0, r30, 12 - AP-DV: sets CA */
      cpu->gpr[0] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800ED478:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800ED490;   /* 12, 2, 0x800ED490 */
label_800ED47C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)12);   /* lwz r0,12(r30) */
label_800ED480:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm. r0, r0, 1, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800ED484:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800ED490;   /* 12, 2, 0x800ED490 */
label_800ED488:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)20);   /* lwz r3,20(r30) */
label_800ED48C:;
    cpu->lr = 0x800ED490u;   /* continuation of the call at 800ED48C */
    return 0x80084684u;
label_800ED490:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 0 */
label_800ED494:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800ED4AC;   /* 12, 2, 0x800ED4AC */
label_800ED498:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r0,0(r30) */
label_800ED49C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm. r0, r0, 1, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800ED4A0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800ED4AC;   /* 12, 2, 0x800ED4AC */
label_800ED4A4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)8);   /* lwz r3,8(r30) */
label_800ED4A8:;
    cpu->lr = 0x800ED4ACu;   /* continuation of the call at 800ED4A8 */
    return 0x80084684u;
label_800ED4AC:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 0 */
label_800ED4B0:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800ED4BC;   /* 4, 1, 0x800ED4BC */
label_800ED4B4:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_800ED4B8:;
    cpu->lr = 0x800ED4BCu;   /* continuation of the call at 800ED4B8 */
    return 0x80084684u;
label_800ED4BC:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_800ED4C0:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
label_800ED4C4:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r30,8(r1) */
label_800ED4C8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
label_800ED4CC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800ED4D0:;
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
label_800ED4D4:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_800ED46C(CPUState* cpu) {
label_800ED46C:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 0 */
label_800ED470:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800ED4AC;   /* 12, 2, 0x800ED4AC */
label_800ED474:;
    { u64 tls_res = (u64)cpu->gpr[30] + (u64)(u32)(s32)12u;   /* addic. r0, r30, 12 - AP-DV: sets CA */
      cpu->gpr[0] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800ED478:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800ED490;   /* 12, 2, 0x800ED490 */
label_800ED47C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)12);   /* lwz r0,12(r30) */
label_800ED480:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm. r0, r0, 1, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800ED484:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800ED490;   /* 12, 2, 0x800ED490 */
label_800ED488:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)20);   /* lwz r3,20(r30) */
label_800ED48C:;
    cpu->lr = 0x800ED490u;   /* continuation of the call at 800ED48C */
    return 0x80084684u;
label_800ED490:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 0 */
label_800ED494:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800ED4AC;   /* 12, 2, 0x800ED4AC */
label_800ED498:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r0,0(r30) */
label_800ED49C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm. r0, r0, 1, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800ED4A0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800ED4AC;   /* 12, 2, 0x800ED4AC */
label_800ED4A4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)8);   /* lwz r3,8(r30) */
label_800ED4A8:;
    cpu->lr = 0x800ED4ACu;   /* continuation of the call at 800ED4A8 */
    return 0x80084684u;
label_800ED4AC:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 0 */
label_800ED4B0:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800ED4BC;   /* 4, 1, 0x800ED4BC */
label_800ED4B4:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_800ED4B8:;
    cpu->lr = 0x800ED4BCu;   /* continuation of the call at 800ED4B8 */
    return 0x80084684u;
label_800ED4BC:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_800ED4C0:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
label_800ED4C4:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r30,8(r1) */
label_800ED4C8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
label_800ED4CC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800ED4D0:;
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
label_800ED4D4:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_800ED490(CPUState* cpu) {
label_800ED490:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 0 */
label_800ED494:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800ED4AC;   /* 12, 2, 0x800ED4AC */
label_800ED498:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r0,0(r30) */
label_800ED49C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm. r0, r0, 1, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800ED4A0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800ED4AC;   /* 12, 2, 0x800ED4AC */
label_800ED4A4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)8);   /* lwz r3,8(r30) */
label_800ED4A8:;
    cpu->lr = 0x800ED4ACu;   /* continuation of the call at 800ED4A8 */
    return 0x80084684u;
label_800ED4AC:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 0 */
label_800ED4B0:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800ED4BC;   /* 4, 1, 0x800ED4BC */
label_800ED4B4:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_800ED4B8:;
    cpu->lr = 0x800ED4BCu;   /* continuation of the call at 800ED4B8 */
    return 0x80084684u;
label_800ED4BC:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_800ED4C0:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
label_800ED4C4:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r30,8(r1) */
label_800ED4C8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
label_800ED4CC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800ED4D0:;
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
label_800ED4D4:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_800ED4AC(CPUState* cpu) {
label_800ED4AC:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 0 */
label_800ED4B0:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800ED4BC;   /* 4, 1, 0x800ED4BC */
label_800ED4B4:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_800ED4B8:;
    cpu->lr = 0x800ED4BCu;   /* continuation of the call at 800ED4B8 */
    return 0x80084684u;
label_800ED4BC:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_800ED4C0:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
label_800ED4C4:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r30,8(r1) */
label_800ED4C8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
label_800ED4CC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800ED4D0:;
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
label_800ED4D4:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_800ED4BC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r30,8(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
    return cpu->lr;   /* blr */
}
