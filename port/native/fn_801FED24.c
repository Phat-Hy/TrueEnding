/* Port of thread_findAndNotifySlot (0x801FED24, recomp/native/801FED24_thread_findAndNotifySlot.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x801FED24  tls_native_fn_801FED24  pc  none  yield:0x801FED38   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_801FED24(CPUState* cpu) {
    goto label_801FED24;   /* the region is a graph: enter at the row's pc */
label_801FED24:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r0,12(r3) */
label_801FED28:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)20);   /* lwz r7,20(r3) */
label_801FED2C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_801FED30:;
    cpu->gpr[3] = cpu->gpr[7] + cpu->gpr[0];   /* add r3, r7, r0 */
label_801FED34:;
    goto label_801FED64;   /* b 0x801FED64 */
label_801FED38:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)0);   /* lwz r6,0(r7) */
label_801FED3C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)0);   /* lwz r0,0(r6) */
label_801FED40:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r0 */
label_801FED44:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_801FED60;   /* 4, 2, 0x801FED60 */
label_801FED48:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[5], 3) & 0xFFFFFFF8u;   /* rlwinm r0, r5, 3, 0, 28 */
label_801FED4C:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_801FED50:;
    cpu->gpr[3] = cpu->gpr[6] + cpu->gpr[0];   /* add r3, r6, r0 */
label_801FED54:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_801FED58:;
    cpu->gpr[3] = cpu->gpr[3] + 4u;   /* addi r3,r3,4 */
label_801FED5C:;
    return 0x801F04FCu;   /* b 0x801F04FC */
label_801FED60:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[7] + 4u;   /* addi r7,r7,4 */
label_801FED64:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[7]); u32 val_b = (u32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r7, r3 */
label_801FED68:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FED38u;   /* loop yield: hand the head back */
        goto label_801FED38;
    }   /* 4, 2, 0x801FED38 */
label_801FED6C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    return cpu->lr;   /* blr */
}
