/* Port of fn_800D6B5C (0x800D6B5C, recomp/native/800D6B5C_fn_800D6B5C.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800D6B5C  tls_native_fn_800D6B5C  pc  none  yield:0x800D6898   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_800D6B5C(CPUState* cpu) {
    goto label_800D6B5C;   /* the region is a graph: enter at the row's pc */
label_800D6898:;
    cpu->downcount -= 19u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
label_800D689C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800D68A0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
label_800D68A4:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)12; for (u32 k = 27u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 27u), cpu->gpr[k]); }   /* stmw r27, 12(r1) */
label_800D68A8:;
    cpu->gpr[27] = cpu->gpr[4];   /* or r27, r4, r4 */
label_800D68AC:;
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
label_800D68B0:;
    cpu->gpr[28] = cpu->gpr[5];   /* or r28, r5, r5 */
label_800D68B4:;
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
label_800D68B8:;
    cpu->lr = 0x800D68BCu;   /* continuation of the call at 800D68B8 */
    return 0x80616400u;
label_800D6B5C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800D6898u;   /* loop yield: hand the head back */
    goto label_800D6898;   /* 0x800D6898 */
label_800D6B60:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
label_800D6B64:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800D6B68:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800D6B6C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
label_800D6B70:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
label_800D6B74:;
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
label_800D6B78:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D6B88;   /* 12, 2, 0x800D6B88 */
label_800D6B7C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_800D6B80:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800D6B88;   /* 4, 1, 0x800D6B88 */
label_800D6B84:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x800D6B88u;   /* continuation of the call at 800D6B84 */
    return 0x80084684u;
label_800D6B88:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_800D6B8C:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
label_800D6B90:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
label_800D6B94:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800D6B98:;
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
label_800D6B9C:;
    return cpu->lr;   /* blr */
}
