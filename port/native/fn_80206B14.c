/* Port of sys_findModuleById (0x80206B14, recomp/native/80206B14_sys_findModuleById.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80206B14  tls_native_fn_80206B14  pc  none  yield:0x80206B30   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80206B14(CPUState* cpu) {
    goto label_80206B14;   /* the region is a graph: enter at the row's pc */
label_80206B14:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25952);   /* lwz r6,-25952(r13) */
label_80206B18:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80206B1C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25944);   /* lwz r0,-25944(r13) */
label_80206B20:;
    cpu->gpr[5] = cpu->gpr[6];   /* or r5, r6, r6 */
label_80206B24:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_80206B28:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_80206B2C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80206B60;   /* 4, 1, 0x80206B60 */
label_80206B30:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)120);   /* lwz r0,120(r5) */
label_80206B34:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r3, r0 */
label_80206B38:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80206B54;   /* 4, 2, 0x80206B54 */
label_80206B3C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)128);   /* lwz r0,128(r5) */
label_80206B40:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r0 */
label_80206B44:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80206B54;   /* 4, 2, 0x80206B54 */
label_80206B48:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[7] * 304);   /* mulli r0, r7, 304 */
label_80206B4C:;
    cpu->gpr[3] = cpu->gpr[6] + cpu->gpr[0];   /* add r3, r6, r0 */
label_80206B50:;
    return cpu->lr;   /* blr */
label_80206B54:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[5] + 304u;   /* addi r5,r5,304 */
label_80206B58:;
    cpu->gpr[7] = cpu->gpr[7] + 1u;   /* addi r7,r7,1 */
label_80206B5C:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80206B30u;   /* loop yield: hand the head back */
        goto label_80206B30;
    }   /* 16, 0, 0x80206B30 */
label_80206B60:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80206B64:;
    return cpu->lr;   /* blr */
}
