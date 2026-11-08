/* Port of cam_testTargetVisibility (0x800EC254, recomp/native/800EC254_cam_testTargetVisibility.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800EC254  tls_native_fn_800EC254  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_800EC254(CPUState* cpu) {
    goto label_800EC254;   /* the region is a graph: enter at the row's pc */
label_800EC254:;
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)44);   /* lbz r6,44(r4) */
label_800EC258:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_800EC25C:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_800EC260:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800EC274;   /* 12, 2, 0x800EC274 */
label_800EC264:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)44);   /* lbz r0,44(r3) */
label_800EC268:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800EC26C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800EC274;   /* 12, 2, 0x800EC274 */
label_800EC270:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_800EC274:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_800EC278:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800EC2A8;   /* 12, 2, 0x800EC2A8 */
label_800EC27C:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)36);   /* lwz r5,36(r4) */
label_800EC280:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_800EC284:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)36);   /* lwz r0,36(r3) */
label_800EC288:;
    { u32 val_a = (u32)(cpu->gpr[5]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r5, r0 */
label_800EC28C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800EC2B8;   /* 4, 2, 0x800EC2B8 */
label_800EC290:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)40);   /* lwz r4,40(r4) */
label_800EC294:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)40);   /* lwz r0,40(r3) */
label_800EC298:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r0 */
label_800EC29C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800EC2B8;   /* 4, 2, 0x800EC2B8 */
label_800EC2A0:;
    cpu->gpr[6] = 1u;   /* li r6,1 */
label_800EC2A4:;
    goto label_800EC2B8;   /* b 0x800EC2B8 */
label_800EC2A8:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)44);   /* lbz r0,44(r3) */
label_800EC2AC:;
    cpu->gpr[0] = cpu->gpr[0] - cpu->gpr[6];   /* subf r0, r6, r0 */
label_800EC2B0:;
    cpu->gpr[0] = cpu->gpr[0] ? (u32)__builtin_clz(cpu->gpr[0]) : 32u;   /* cntlzw r0, r0 */
label_800EC2B4:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm r6, r0, 27, 5, 31 */
label_800EC2B8:;
    cpu->gpr[0] = cpu->gpr[6] ? (u32)__builtin_clz(cpu->gpr[6]) : 32u;   /* cntlzw r0, r6 */
label_800EC2BC:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm r3, r0, 27, 5, 31 */
label_800EC2C0:;
    return cpu->lr;   /* blr */
}
