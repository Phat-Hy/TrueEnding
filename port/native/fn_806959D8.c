/* Port of __destroy_new_array (0x806959D8, game_actor_spawn.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x806959D8  tls_native_fn_806959D8  pc  none  yield:0x80695A0C   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_806959D8(CPUState* cpu) {
    goto label_806959D8;   /* the region is a graph: enter at the row's pc */
label_806959D8:;
    cpu->downcount -= 17u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
label_806959DC:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_806959E0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
label_806959E4:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[5] * (s32)cpu->gpr[6]);   /* mullw r0, r5, r6 */
label_806959E8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[31]);   /* stw r31,28(r1) */
label_806959EC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[30]);   /* stw r30,24(r1) */
label_806959F0:;
    cpu->gpr[30] = cpu->gpr[6];   /* or r30, r6, r6 */
label_806959F4:;
    cpu->gpr[31] = cpu->gpr[3] + cpu->gpr[0];   /* add r31, r3, r0 */
label_806959F8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[29]);   /* stw r29,20(r1) */
label_806959FC:;
    cpu->gpr[29] = cpu->gpr[5];   /* or r29, r5, r5 */
label_80695A00:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[28]);   /* stw r28,16(r1) */
label_80695A04:;
    cpu->gpr[28] = cpu->gpr[4];   /* or r28, r4, r4 */
label_80695A08:;
    goto label_80695A28;   /* b 0x80695A28 */
label_80695A0C:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] - cpu->gpr[29];   /* subf r31, r29, r31 */
label_80695A10:;
    cpu->gpr[12] = cpu->gpr[28];   /* or r12, r28, r28 */
label_80695A14:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_80695A18:;
    cpu->gpr[4] = 4294967295u;   /* li r4,-1 */
label_80695A1C:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80695A20:;
    cpu->lr = 0x80695A24u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_80695A28:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 0 */
label_80695A2C:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80695A0Cu;   /* loop yield: hand the head back */
        goto label_80695A0C;
    }   /* 4, 2, 0x80695A0C */
label_80695A30:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_80695A34:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_80695A38:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_80695A3C:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_80695A40:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r28,16(r1) */
label_80695A44:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80695A48:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_80695A4C:;
    return cpu->lr;   /* blr */
}
