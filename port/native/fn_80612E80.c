/* Port of GXSetVtxDesc (0x80612E80, recomp/native/80612E80_GXSetVtxDesc.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80612E80  tls_native_fn_80612E80  pc  none  dyn   # piece 0 (indirect exit: the body returns the target it computes)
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

u32 tls_native_fn_80612E80(CPUState* cpu) {
    goto label_80612E80;   /* the region is a graph: enter at the row's pc */
label_80612E80:;
    { u32 val_a = (u32)(cpu->gpr[3]); u32 val_b = (u32)(25u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r3, 0x0019 */
label_80612E84:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80613094;   /* 12, 1, 0x80613094 */
label_80612E88:;
    cpu->gpr[5] = 0x807B0000u;   /* lis r5,-32645 */
label_80612E8C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r3, 2, 0, 29 */
label_80612E90:;
    cpu->gpr[5] = cpu->gpr[5] + 1872u;   /* addi r5,r5,1872 */
label_80612E94:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[5] + cpu->gpr[0]);   /* lwzx r5, r5, r0 */
label_80612E98:;
    cpu->ctr = cpu->gpr[5];   /* mtctr r5 */
label_80612E9C:;
    return cpu->ctr & ~3u;   /* bctr: the target is DATA-DEPENDENT - the chassis dispatches it, and lr is untouched (no link) */
label_80613094:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r4,376(r2) */
label_80613098:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)1316);   /* lbz r0,1316(r4) */
label_8061309C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_806130A0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806130B0;   /* 4, 2, 0x806130B0 */
label_806130A4:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)1317);   /* lbz r0,1317(r4) */
label_806130A8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_806130AC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806130C8;   /* 12, 2, 0x806130C8 */
label_806130B0:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r5,376(r2) */
label_806130B4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)1312);   /* lwz r0,1312(r5) */
label_806130B8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)20);   /* lwz r3,20(r5) */
label_806130BC:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 11u);
      cpu->gpr[3] = (cpu->gpr[3] & 0xFFFFE7FFu) | (rot & 0x00001800u); }   /* rlwimi r3, r0, 11, 19, 20 */
label_806130C0:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)20, cpu->gpr[3]);   /* stw r3,20(r5) */
label_806130C4:;
    goto label_806130D4;   /* b 0x806130D4 */
label_806130C8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)20);   /* lwz r0,20(r4) */
label_806130CC:;
    cpu->gpr[0] = cpu->gpr[0] & 0xFFFFE7FFu;   /* rlwinm r0,r0,0,21,18 */
label_806130D0:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r4) */
label_806130D4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)1532);   /* lwz r0,1532(r4) */
label_806130D8:;
    cpu->gpr[0] = cpu->gpr[0] | 0x00000008u;   /* ori r0, r0, 0x0008 */
label_806130DC:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)1532, cpu->gpr[0]);   /* stw r0,1532(r4) */
label_806130E0:;
    return cpu->lr;   /* blr */
}
