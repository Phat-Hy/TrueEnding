/* Port of fn_8068204C (0x8068204C, msl_c.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8068204C  tls_native_fn_8068204C  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_8068204C(CPUState* cpu) {
    goto label_8068204C;   /* the region is a graph: enter at the row's pc */
label_8068204C:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_80682050:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80682068;   /* 12, 2, 0x80682068 */
label_80682054:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 1 */
label_80682058:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80682098;   /* 12, 2, 0x80682098 */
label_8068205C:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 2 */
label_80682060:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806820C4;   /* 12, 2, 0x806820C4 */
label_80682064:;
    goto label_806820CC;   /* b 0x806820CC */
label_80682068:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r4,0(r3) */
label_8068206C:;
    cpu->gpr[5] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lbz r5,0(r4) */
label_80682070:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[5];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80682074:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80682088;   /* 4, 2, 0x80682088 */
label_80682078:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8068207C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r3) */
label_80682080:;
    cpu->gpr[3] = 4294967295u;   /* li r3,-1 */
label_80682084:;
    return cpu->lr;   /* blr */
label_80682088:;
    cpu->gpr[0] = cpu->gpr[4] + 1u;   /* addi r0,r4,1 */
label_8068208C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r3) */
label_80682090:;
    cpu->gpr[3] = cpu->gpr[5];   /* or r3, r5, r5 */
label_80682094:;
    return cpu->lr;   /* blr */
label_80682098:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r0,4(r3) */
label_8068209C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_806820A0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806820B4;   /* 4, 2, 0x806820B4 */
label_806820A4:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r5,0(r3) */
label_806820A8:;
    cpu->gpr[0] = cpu->gpr[5] + 4294967295u;   /* addi r0,r5,-1 */
label_806820AC:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r3) */
label_806820B0:;
    goto label_806820BC;   /* b 0x806820BC */
label_806820B4:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_806820B8:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r3) */
label_806820BC:;
    cpu->gpr[3] = cpu->gpr[4];   /* or r3, r4, r4 */
label_806820C0:;
    return cpu->lr;   /* blr */
label_806820C4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r3,4(r3) */
label_806820C8:;
    return cpu->lr;   /* blr */
label_806820CC:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_806820D0:;
    return cpu->lr;   /* blr */
}
