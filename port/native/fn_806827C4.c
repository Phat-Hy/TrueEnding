/* Port of strstr (0x806827C4, recomp/native/806827C4_strstr.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x806827C4  tls_native_fn_806827C4  pc  none  yield:0x806827E4,yield:0x806827F4   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_806827C4(CPUState* cpu) {
    goto label_806827C4;   /* the region is a graph: enter at the row's pc */
label_806827C4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_806827C8:;
    cpu->gpr[5] = cpu->gpr[3] + 4294967295u;   /* addi r5,r3,-1 */
label_806827CC:;
    if ((cpu->cr & 0x20000000u) != 0u) return cpu->lr;   /* 12, 2 */
label_806827D0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lbz r6,0(r4) */
label_806827D4:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_806827D8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8068281C;   /* 4, 2, 0x8068281C */
label_806827DC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    return cpu->lr;   /* blr */
label_806827E4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r6 */
label_806827E8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8068281C;   /* 4, 2, 0x8068281C */
label_806827EC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[5] + 4294967295u;   /* addi r7,r5,-1 */
label_806827F0:;
    cpu->gpr[8] = cpu->gpr[4] + 4294967295u;   /* addi r8,r4,-1 */
label_806827F4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[7] + (u32)(s32)1; cpu->gpr[0] = mem_read8(cpu, ea); cpu->gpr[7] = ea; }   /* lbzu r0, 1(r7) */
label_806827F8:;
    { u32 ea = cpu->gpr[8] + (u32)(s32)1; cpu->gpr[3] = mem_read8(cpu, ea); cpu->gpr[8] = ea; }   /* lbzu r3, 1(r8) */
label_806827FC:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r3 */
label_80682800:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8068280C;   /* 4, 2, 0x8068280C */
label_80682804:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80682808:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x806827F4u;   /* loop yield: hand the head back */
        goto label_806827F4;
    }   /* 4, 2, 0x806827F4 */
label_8068280C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80682810:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8068281C;   /* 4, 2, 0x8068281C */
label_80682814:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[5];   /* or r3, r5, r5 */
label_80682818:;
    return cpu->lr;   /* blr */
label_8068281C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[5] + (u32)(s32)1; cpu->gpr[0] = mem_read8(cpu, ea); cpu->gpr[5] = ea; }   /* lbzu r0, 1(r5) */
label_80682820:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80682824:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x806827E4u;   /* loop yield: hand the head back */
        goto label_806827E4;
    }   /* 4, 2, 0x806827E4 */
label_80682828:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8068282C:;
    return cpu->lr;   /* blr */
}
