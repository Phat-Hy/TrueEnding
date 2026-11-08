/* Port of mem_findBlockById (0x8020924C, recomp/native/8020924C_mem_findBlockById.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8020924C  tls_native_fn_8020924C  pc  none  yield:0x80209268   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_8020924C(CPUState* cpu) {
    goto label_8020924C;   /* the region is a graph: enter at the row's pc */
label_8020924C:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25896);   /* lwz r5,-25896(r13) */
label_80209250:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_80209254:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25892);   /* lwz r0,-25892(r13) */
label_80209258:;
    cpu->gpr[4] = cpu->gpr[5];   /* or r4, r5, r5 */
label_8020925C:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_80209260:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_80209264:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8020928C;   /* 4, 1, 0x8020928C */
label_80209268:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r0,0(r4) */
label_8020926C:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r3, r0 */
label_80209270:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80209280;   /* 4, 2, 0x80209280 */
label_80209274:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[6] * 48);   /* mulli r0, r6, 48 */
label_80209278:;
    cpu->gpr[3] = cpu->gpr[5] + cpu->gpr[0];   /* add r3, r5, r0 */
label_8020927C:;
    return cpu->lr;   /* blr */
label_80209280:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 48u;   /* addi r4,r4,48 */
label_80209284:;
    cpu->gpr[6] = cpu->gpr[6] + 1u;   /* addi r6,r6,1 */
label_80209288:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80209268u;   /* loop yield: hand the head back */
        goto label_80209268;
    }   /* 16, 0, 0x80209268 */
label_8020928C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80209290:;
    return cpu->lr;   /* blr */
}
