/* Port of fn_805A1E8C (0x805A1E8C, recomp/native/805A1E8C_fn_805A1E8C.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x805A1E8C  tls_native_fn_805A1E8C  pc  none  yield:0x805A1EA8,yield:0x805A1EF8   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_805A1E8C(CPUState* cpu) {
    goto label_805A1E8C;   /* the region is a graph: enter at the row's pc */
label_805A1E8C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)24);   /* lwz r0,24(r3) */
label_805A1E90:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_805A1E94:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_805A1EDC;   /* 12, 2, 0x805A1EDC */
label_805A1E98:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[9] = 0u;   /* li r9,0 */
label_805A1E9C:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_805A1EA0:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_805A1EA4:;
    goto label_805A1ECC;   /* b 0x805A1ECC */
label_805A1EA8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[8] = cpu->gpr[8] + cpu->gpr[7];   /* add r8, r8, r7 */
label_805A1EAC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)8);   /* lwz r0,8(r8) */
label_805A1EB0:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r0 */
label_805A1EB4:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_805A1EC4;   /* 12, 1, 0x805A1EC4 */
label_805A1EB8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r5 */
label_805A1EBC:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_805A1EC4;   /* 12, 1, 0x805A1EC4 */
label_805A1EC0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[8] + (u32)(s32)8, cpu->gpr[6]);   /* stw r6,8(r8) */
label_805A1EC4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[7] + 8u;   /* addi r7,r7,8 */
label_805A1EC8:;
    cpu->gpr[9] = cpu->gpr[9] + 1u;   /* addi r9,r9,1 */
label_805A1ECC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)24);   /* lwz r8,24(r3) */
label_805A1ED0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)0);   /* lwz r0,0(r8) */
label_805A1ED4:;
    { u32 val_a = (u32)(cpu->gpr[9]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r9, r0 */
label_805A1ED8:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x805A1EA8u;   /* loop yield: hand the head back */
        goto label_805A1EA8;
    }   /* 12, 0, 0x805A1EA8 */
label_805A1EDC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)20);   /* lwz r0,20(r3) */
label_805A1EE0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_805A1EE4:;
    if ((cpu->cr & 0x20000000u) != 0u) return cpu->lr;   /* 12, 2 */
label_805A1EE8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[9] = 0u;   /* li r9,0 */
label_805A1EEC:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_805A1EF0:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_805A1EF4:;
    goto label_805A1F1C;   /* b 0x805A1F1C */
label_805A1EF8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[8] = cpu->gpr[8] + cpu->gpr[7];   /* add r8, r8, r7 */
label_805A1EFC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)8);   /* lwz r0,8(r8) */
label_805A1F00:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r0 */
label_805A1F04:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_805A1F14;   /* 12, 1, 0x805A1F14 */
label_805A1F08:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r5 */
label_805A1F0C:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_805A1F14;   /* 12, 1, 0x805A1F14 */
label_805A1F10:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[8] + (u32)(s32)8, cpu->gpr[6]);   /* stw r6,8(r8) */
label_805A1F14:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[7] + 8u;   /* addi r7,r7,8 */
label_805A1F18:;
    cpu->gpr[9] = cpu->gpr[9] + 1u;   /* addi r9,r9,1 */
label_805A1F1C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)20);   /* lwz r8,20(r3) */
label_805A1F20:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)0);   /* lwz r0,0(r8) */
label_805A1F24:;
    { u32 val_a = (u32)(cpu->gpr[9]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r9, r0 */
label_805A1F28:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x805A1EF8u;   /* loop yield: hand the head back */
        goto label_805A1EF8;
    }   /* 12, 0, 0x805A1EF8 */
label_805A1F2C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    return cpu->lr;   /* blr */
}
