/* Port of fn_80237B8C (0x80237B8C, recomp/native/80237B8C_fn_80237B8C.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80237B8C  tls_native_fn_80237B8C  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80237B8C(CPUState* cpu) {
    goto label_80237B8C;   /* the region is a graph: enter at the row's pc */
label_80237B8C:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
label_80237B90:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80237B94:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
label_80237B98:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
label_80237B9C:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r31,0(r4) */
label_80237BA0:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 0 */
label_80237BA4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80237C04;   /* 12, 2, 0x80237C04 */
label_80237BA8:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r5,0(r31) */
label_80237BAC:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_80237BB0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80237BBC;   /* 12, 2, 0x80237BBC */
label_80237BB4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r0,4(r31) */
label_80237BB8:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r5) */
label_80237BBC:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r5,4(r31) */
label_80237BC0:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_80237BC4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80237BD0;   /* 12, 2, 0x80237BD0 */
label_80237BC8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r0,0(r31) */
label_80237BCC:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r5) */
label_80237BD0:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r5,4(r31) */
label_80237BD4:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)0, cpu->gpr[5]);   /* stw r5,0(r4) */
label_80237BD8:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_80237BDC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80237BE8;   /* 12, 2, 0x80237BE8 */
label_80237BE0:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80237BE4:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r5) */
label_80237BE8:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80237BEC:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r31) */
label_80237BF0:;
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
label_80237BF4:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_80237BF8:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r31) */
label_80237BFC:;
    tls_native_guest_call(cpu, 0x80237B20u);   /* in-block call 0x80237B20 */
label_80237C00:;
    goto label_80237C70;   /* b 0x80237C70 */
label_80237C04:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_80237C08:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80237C70;   /* 12, 2, 0x80237C70 */
label_80237C0C:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r31,0(r3) */
label_80237C10:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 0 */
label_80237C14:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80237C70;   /* 12, 2, 0x80237C70 */
label_80237C18:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r4,0(r31) */
label_80237C1C:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80237C20:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80237C2C;   /* 12, 2, 0x80237C2C */
label_80237C24:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r0,4(r31) */
label_80237C28:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r4) */
label_80237C2C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r4,4(r31) */
label_80237C30:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80237C34:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80237C40;   /* 12, 2, 0x80237C40 */
label_80237C38:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r0,0(r31) */
label_80237C3C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r4) */
label_80237C40:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r4,4(r31) */
label_80237C44:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[4]);   /* stw r4,0(r3) */
label_80237C48:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80237C4C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80237C58;   /* 12, 2, 0x80237C58 */
label_80237C50:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80237C54:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r4) */
label_80237C58:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80237C5C:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r31) */
label_80237C60:;
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
label_80237C64:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_80237C68:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r31) */
label_80237C6C:;
    tls_native_guest_call(cpu, 0x80237B20u);   /* in-block call 0x80237B20 */
label_80237C70:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_80237C74:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
label_80237C78:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
label_80237C7C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80237C80:;
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
label_80237C84:;
    return cpu->lr;   /* blr */
}
