/* Port of fn_80103E60 (0x80103E60, recomp/native/80103E60_fn_80103E60.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80103E60  tls_native_fn_80103E60  pc  none  yield:0x80103E88   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80103E60(CPUState* cpu) {
    goto label_80103E60;   /* the region is a graph: enter at the row's pc */
label_80103E60:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80103E64:;
    if ((cpu->cr & 0x20000000u) != 0u) return cpu->lr;   /* 12, 2 */
label_80103E68:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[3] + 0x00030000u;   /* addis r5,r3,3 */
label_80103E6C:;
    cpu->gpr[7] = cpu->gpr[3] + 0x00010000u;   /* addis r7,r3,1 */
label_80103E70:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)25520);   /* lwz r0,25520(r5) */
label_80103E74:;
    cpu->gpr[10] = 0u;   /* li r10,0 */
label_80103E78:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_80103E7C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80103E80:;
    cpu->gpr[7] = cpu->gpr[7] + 4294953968u;   /* addi r7,r7,-13328 */
label_80103E84:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80103F58;   /* 4, 1, 0x80103F58 */
label_80103E88:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)0);   /* lwz r8,0(r7) */
label_80103E8C:;
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r8, 0 */
label_80103E90:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80103F50;   /* 12, 2, 0x80103F50 */
label_80103E94:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)56);   /* lwz r9,56(r8) */
label_80103E98:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80103E9C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80103EA0:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_80103EA4:;
    cpu->gpr[0] = cpu->gpr[9] & 0x00000004u;   /* rlwinm r0,r9,0,29,29 */
label_80103EA8:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_80103EAC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80103EC0;   /* 12, 2, 0x80103EC0 */
label_80103EB0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[9] & 0x00000001u;   /* rlwinm r0,r9,0,31,31 */
label_80103EB4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0001 */
label_80103EB8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80103EC0;   /* 12, 2, 0x80103EC0 */
label_80103EBC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 1u;   /* li r6,1 */
label_80103EC0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_80103EC4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80103EDC;   /* 12, 2, 0x80103EDC */
label_80103EC8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)2016);   /* lwz r0,2016(r8) */
label_80103ECC:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000020u;   /* rlwinm r0,r0,0,26,26 */
label_80103ED0:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(32u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0020 */
label_80103ED4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80103EDC;   /* 12, 2, 0x80103EDC */
label_80103ED8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_80103EDC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80103EE0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80103F10;   /* 12, 2, 0x80103F10 */
label_80103EE4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)1372);   /* lwz r0,1372(r8) */
label_80103EE8:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80103EEC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 6 */
label_80103EF0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80103F04;   /* 4, 2, 0x80103F04 */
label_80103EF4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)1376);   /* lwz r0,1376(r8) */
label_80103EF8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(28u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 28 */
label_80103EFC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80103F04;   /* 4, 2, 0x80103F04 */
label_80103F00:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_80103F04:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80103F08:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80103F10;   /* 4, 2, 0x80103F10 */
label_80103F0C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_80103F10:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_80103F14:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80103F50;   /* 12, 2, 0x80103F50 */
label_80103F18:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)1356);   /* lwz r0,1356(r8) */
label_80103F1C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00002000u;   /* rlwinm r0,r0,0,18,18 */
label_80103F20:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(8192u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x2000 */
label_80103F24:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80103F50;   /* 12, 2, 0x80103F50 */
label_80103F28:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)72);   /* lwz r0,72(r8) */
label_80103F2C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80103F30:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80103F40;   /* 12, 2, 0x80103F40 */
label_80103F34:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)3160);   /* lwz r0,3160(r8) */
label_80103F38:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80103F3C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80103F50;   /* 12, 2, 0x80103F50 */
label_80103F40:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)3356);   /* lwz r0,3356(r8) */
label_80103F44:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r4 */
label_80103F48:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80103F50;   /* 4, 2, 0x80103F50 */
label_80103F4C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[10] = cpu->gpr[10] + 1u;   /* addi r10,r10,1 */
label_80103F50:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[7] + 2356u;   /* addi r7,r7,2356 */
label_80103F54:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80103E88u;   /* loop yield: hand the head back */
        goto label_80103E88;
    }   /* 16, 0, 0x80103E88 */
label_80103F58:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)4140, cpu->gpr[10]);   /* stw r10,4140(r4) */
label_80103F5C:;
    return cpu->lr;   /* blr */
}
