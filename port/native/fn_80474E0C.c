/* Port of fn_80474E0C (0x80474E0C, recomp/native/80474E0C_fn_80474E0C.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80474E0C  tls_native_fn_80474E0C  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80474E0C(CPUState* cpu) {
    goto label_80474E0C;   /* the region is a graph: enter at the row's pc */
label_80474E0C:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r6,0(r4) */
label_80474E10:;
    cpu->gpr[0] = cpu->gpr[6] + 0x92910000u;   /* addis r0,r6,-28015 */
label_80474E14:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(25708u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x646C */
label_80474E18:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80474E20;   /* 4, 2, 0x80474E20 */
label_80474E1C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)92, cpu->gpr[5]);   /* stw r5,92(r3) */
label_80474E20:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r4,0(r4) */
label_80474E24:;
    cpu->gpr[0] = cpu->gpr[4] + 0x90930000u;   /* addis r0,r4,-28525 */
label_80474E28:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(25708u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x646C */
label_80474E2C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80474E38;   /* 4, 2, 0x80474E38 */
label_80474E30:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)96, cpu->gpr[5]);   /* stw r5,96(r3) */
label_80474E34:;
    return cpu->lr;   /* blr */
label_80474E38:;
    cpu->gpr[0] = cpu->gpr[4] + 0x909D0000u;   /* addis r0,r4,-28515 */
label_80474E3C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(25460u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x6374 */
label_80474E40:;
    if ((cpu->cr & 0x20000000u) == 0u) return cpu->lr;   /* 4, 2 */
label_80474E44:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)100, cpu->gpr[5]);   /* stw r5,100(r3) */
label_80474E48:;
    return cpu->lr;   /* blr */
}
