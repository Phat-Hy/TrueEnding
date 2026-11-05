/* Port of net_listClearAll (0x80725170, game_net_sdk_064.c) - 2 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80725170  tls_native_fn_80725170  pc  none  yield:0x8072519C   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x807251DC  tls_native_fn_807251DC  pc  none  ret:20   # piece 1 (returns the caller's lr from r1+20 - 4 columns?)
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

u32 tls_native_fn_80725170(CPUState* cpu) {
    goto label_80725170;   /* the region is a graph: enter at the row's pc */
label_80725170:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
label_80725174:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80725178:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8072517C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
label_80725180:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
label_80725184:;
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
label_80725188:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_807251DC;   /* 12, 2, 0x807251DC */
label_8072518C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r7,4(r3) */
label_80725190:;
    cpu->gpr[6] = cpu->gpr[3] + 4u;   /* addi r6,r3,4 */
label_80725194:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80725198:;
    goto label_807251C4;   /* b 0x807251C4 */
label_8072519C:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)0);   /* lwz r8,0(r7) */
label_807251A0:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)4);   /* lwz r5,4(r7) */
label_807251A4:;
    mem_write32(cpu, cpu->gpr[8] + (u32)(s32)4, cpu->gpr[5]);   /* stw r5,4(r8) */
label_807251A8:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[8]);   /* stw r8,0(r5) */
label_807251AC:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r5,0(r3) */
label_807251B0:;
    cpu->gpr[5] = cpu->gpr[5] + 4294967295u;   /* addi r5,r5,-1 */
label_807251B4:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[5]);   /* stw r5,0(r3) */
label_807251B8:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r7) */
label_807251BC:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r7) */
label_807251C0:;
    cpu->gpr[7] = cpu->gpr[8];   /* or r7, r8, r8 */
label_807251C4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[7]); u32 val_b = (u32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r7, r6 */
label_807251C8:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8072519Cu;   /* loop yield: hand the head back */
        goto label_8072519C;
    }   /* 4, 2, 0x8072519C */
label_807251CC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_807251D0:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_807251DC;   /* 4, 1, 0x807251DC */
label_807251D4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_807251D8:;
    cpu->lr = 0x807251DCu;   /* continuation of the call at 807251D8 */
    return 0x80084684u;
label_807251DC:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_807251E0:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
label_807251E4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
label_807251E8:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_807251EC:;
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
label_807251F0:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_807251DC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
    return cpu->lr;   /* blr */
}
