/* Port of fn_80234C84 (0x80234C84, recomp/native/80234C84_fn_80234C84.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80234C84  tls_native_fn_80234C84  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80234C84(CPUState* cpu) {
    goto label_80234C84;   /* the region is a graph: enter at the row's pc */
label_80234C84:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25364);   /* lwz r0,-25364(r13) */
label_80234C88:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25416);   /* lwz r4,-25416(r13) */
label_80234C8C:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[3];   /* add r0, r0, r3 */
label_80234C90:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r4 */
label_80234C94:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_80234CA0;   /* 12, 0, 0x80234CA0 */
label_80234C98:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80234C9C:;
    mem_write32(cpu, cpu->gpr[13] + (u32)(s32)-25364, cpu->gpr[0]);   /* stw r0,-25364(r13) */
label_80234CA0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25360);   /* lwz r0,-25360(r13) */
label_80234CA4:;
    cpu->gpr[6] = cpu->gpr[0] + cpu->gpr[3];   /* add r6, r0, r3 */
label_80234CA8:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r6, r4 */
label_80234CAC:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_80234CB8;   /* 12, 0, 0x80234CB8 */
label_80234CB0:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80234CB4:;
    return cpu->lr;   /* blr */
label_80234CB8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25364);   /* lwz r0,-25364(r13) */
label_80234CBC:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25368);   /* lwz r5,-25368(r13) */
label_80234CC0:;
    cpu->gpr[4] = (u32)((s32)cpu->gpr[0] * 20);   /* mulli r4, r0, 20 */
label_80234CC4:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[3];   /* add r0, r0, r3 */
label_80234CC8:;
    mem_write32(cpu, cpu->gpr[13] + (u32)(s32)-25364, cpu->gpr[0]);   /* stw r0,-25364(r13) */
label_80234CCC:;
    mem_write32(cpu, cpu->gpr[13] + (u32)(s32)-25360, cpu->gpr[6]);   /* stw r6,-25360(r13) */
label_80234CD0:;
    cpu->gpr[3] = cpu->gpr[5] + cpu->gpr[4];   /* add r3, r5, r4 */
label_80234CD4:;
    return cpu->lr;   /* blr */
}
