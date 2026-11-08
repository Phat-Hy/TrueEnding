/* Port of fn_800A9738 (0x800A9738, recomp/native/800A9738_fn_800A9738.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800A9738  tls_native_fn_800A9738  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_800A9738(CPUState* cpu) {
    goto label_800A9738;   /* the region is a graph: enter at the row's pc */
label_800A9738:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r6,12(r3) */
label_800A973C:;
    { u32 divisor = cpu->gpr[5]; cpu->gpr[0] = divisor == 0 ? 0u : cpu->gpr[6] / divisor; }   /* divwu r0, r6, r5 */
label_800A9740:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * (s32)cpu->gpr[5]);   /* mullw r0, r0, r5 */
label_800A9744:;
    cpu->gpr[7] = cpu->gpr[6] - cpu->gpr[0];   /* subf. r7, r0, r6 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[7]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A9748:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A9750;   /* 12, 2, 0x800A9750 */
label_800A974C:;
    cpu->gpr[7] = cpu->gpr[5] - cpu->gpr[7];   /* subf r7, r7, r5 */
label_800A9750:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r0,8(r3) */
label_800A9754:;
    cpu->gpr[5] = cpu->gpr[6] + cpu->gpr[7];   /* add r5, r6, r7 */
label_800A9758:;
    cpu->gpr[0] = cpu->gpr[0] - cpu->gpr[5];   /* subf r0, r5, r0 */
label_800A975C:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r0 */
label_800A9760:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800A976C;   /* 4, 1, 0x800A976C */
label_800A9764:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800A9768:;
    return cpu->lr;   /* blr */
label_800A976C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r0,12(r3) */
label_800A9770:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r5,4(r3) */
label_800A9774:;
    cpu->gpr[6] = cpu->gpr[0] + cpu->gpr[7];   /* add r6, r0, r7 */
label_800A9778:;
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[4];   /* add r0, r6, r4 */
label_800A977C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r3) */
label_800A9780:;
    cpu->gpr[3] = cpu->gpr[5] + cpu->gpr[6];   /* add r3, r5, r6 */
label_800A9784:;
    return cpu->lr;   /* blr */
}
