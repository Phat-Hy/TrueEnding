/* Port of strncpy (0x8068236C, recomp/native/8068236C_strncpy.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8068236C  tls_native_fn_8068236C  pc  none  yield:0x8068237C,yield:0x80682394   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_8068236C(CPUState* cpu) {
    goto label_8068236C;   /* the region is a graph: enter at the row's pc */
label_8068236C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 4294967295u;   /* addi r4,r4,-1 */
label_80682370:;
    cpu->gpr[6] = cpu->gpr[3] + 4294967295u;   /* addi r6,r3,-1 */
label_80682374:;
    cpu->gpr[5] = cpu->gpr[5] + 1u;   /* addi r5,r5,1 */
label_80682378:;
    goto label_806823A4;   /* b 0x806823A4 */
label_8068237C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[4] + (u32)(s32)1; cpu->gpr[0] = mem_read8(cpu, ea); cpu->gpr[4] = ea; }   /* lbzu r0, 1(r4) */
label_80682380:;
    { u32 ea = cpu->gpr[6] + (u32)(s32)1; mem_write8(cpu, ea, (u8)cpu->gpr[0]); cpu->gpr[6] = ea; }   /* stbu r0,1(r6) */
label_80682384:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80682388:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806823A4;   /* 4, 2, 0x806823A4 */
label_8068238C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80682390:;
    cpu->downcount -= 2u; goto label_80682398;   /* b 0x80682398 */
label_80682394:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[6] + (u32)(s32)1; mem_write8(cpu, ea, (u8)cpu->gpr[0]); cpu->gpr[6] = ea; }   /* stbu r0,1(r6) */
label_80682398:;
    { u64 tls_res = (u64)cpu->gpr[5] + (u64)(u32)(s32)-1u;
      cpu->gpr[5] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r5, r5, -1 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[5]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8068239C:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80682394u;   /* loop yield: hand the head back */
        goto label_80682394;
    }   /* 4, 2, 0x80682394 */
label_806823A0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    return cpu->lr;   /* blr */
label_806823A4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 tls_res = (u64)cpu->gpr[5] + (u64)(u32)(s32)-1u;
      cpu->gpr[5] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r5, r5, -1 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[5]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806823A8:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8068237Cu;   /* loop yield: hand the head back */
        goto label_8068237C;
    }   /* 4, 2, 0x8068237C */
label_806823AC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    return cpu->lr;   /* blr */
}
