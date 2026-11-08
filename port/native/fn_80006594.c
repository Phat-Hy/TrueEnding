/* Port of __fill_mem (0x80006594, memset.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80006594  tls_native_fn_80006594  pc  none  yield:0x800065B4,yield:0x800065EC,yield:0x8000661C,yield:0x80006638   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80006594(CPUState* cpu) {
    goto label_80006594;   /* the region is a graph: enter at the row's pc */
label_80006594:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[5]); u32 val_b = (u32)(32u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r5, 0x0020 */
label_80006598:;
    cpu->gpr[7] = cpu->gpr[4] & 0x000000FFu;   /* rlwinm r7,r4,0,24,31 */
label_8000659C:;
    cpu->gpr[6] = cpu->gpr[3] + 4294967295u;   /* addi r6,r3,-1 */
label_800065A0:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_80006630;   /* 12, 0, 0x80006630 */
label_800065A4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = ~(cpu->gpr[6] | cpu->gpr[6]);   /* nor r0, r6, r6 */
label_800065A8:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000003u;   /* rlwinm. r0,r0,0,30,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800065AC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800065C0;   /* 12, 2, 0x800065C0 */
label_800065B0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[5] - cpu->gpr[0];   /* subf r5, r0, r5 */
label_800065B4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u64 tls_res = (u64)cpu->gpr[0] + (u64)(u32)(s32)-1u;
      cpu->gpr[0] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r0, r0, -1 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800065B8:;
    { u32 ea = cpu->gpr[6] + (u32)(s32)1; mem_write8(cpu, ea, (u8)cpu->gpr[7]); cpu->gpr[6] = ea; }   /* stbu r7,1(r6) */
label_800065BC:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800065B4u;   /* loop yield: hand the head back */
        goto label_800065B4;
    }   /* 4, 2, 0x800065B4 */
label_800065C0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_800065C4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800065E0;   /* 12, 2, 0x800065E0 */
label_800065C8:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[4] = tls_rotl32(cpu->gpr[7], 8) & 0xFFFFFF00u;   /* rlwinm r4, r7, 8, 0, 23 */
label_800065CC:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[7], 24) & 0xFF000000u;   /* rlwinm r3, r7, 24, 0, 7 */
label_800065D0:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[7], 16) & 0xFFFF0000u;   /* rlwinm r0, r7, 16, 0, 15 */
label_800065D4:;
    cpu->gpr[4] = cpu->gpr[7] | cpu->gpr[4];   /* or r4, r7, r4 */
label_800065D8:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800065DC:;
    cpu->gpr[7] = cpu->gpr[4] | cpu->gpr[0];   /* or r7, r4, r0 */
label_800065E0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[5], 27) & 0x07FFFFFFu;   /* rlwinm. r0, r5, 27, 5, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800065E4:;
    cpu->gpr[3] = cpu->gpr[6] + 4294967293u;   /* addi r3,r6,-3 */
label_800065E8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80006614;   /* 12, 2, 0x80006614 */
label_800065EC:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[7]);   /* stw r7,4(r3) */
label_800065F0:;
    { u64 tls_res = (u64)cpu->gpr[0] + (u64)(u32)(s32)-1u;
      cpu->gpr[0] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r0, r0, -1 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800065F4:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)8, cpu->gpr[7]);   /* stw r7,8(r3) */
label_800065F8:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)12, cpu->gpr[7]);   /* stw r7,12(r3) */
label_800065FC:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)16, cpu->gpr[7]);   /* stw r7,16(r3) */
label_80006600:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)20, cpu->gpr[7]);   /* stw r7,20(r3) */
label_80006604:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)24, cpu->gpr[7]);   /* stw r7,24(r3) */
label_80006608:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)28, cpu->gpr[7]);   /* stw r7,28(r3) */
label_8000660C:;
    { u32 ea = cpu->gpr[3] + (u32)(s32)32; mem_write32(cpu, ea, cpu->gpr[7]); cpu->gpr[3] = ea; }   /* stwu r7, 32(r3) */
label_80006610:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800065ECu;   /* loop yield: hand the head back */
        goto label_800065EC;
    }   /* 4, 2, 0x800065EC */
label_80006614:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[5], 30) & 0x00000007u;   /* rlwinm. r0, r5, 30, 29, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80006618:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80006628;   /* 12, 2, 0x80006628 */
label_8000661C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u64 tls_res = (u64)cpu->gpr[0] + (u64)(u32)(s32)-1u;
      cpu->gpr[0] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r0, r0, -1 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80006620:;
    { u32 ea = cpu->gpr[3] + (u32)(s32)4; mem_write32(cpu, ea, cpu->gpr[7]); cpu->gpr[3] = ea; }   /* stwu r7, 4(r3) */
label_80006624:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8000661Cu;   /* loop yield: hand the head back */
        goto label_8000661C;
    }   /* 4, 2, 0x8000661C */
label_80006628:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[3] + 3u;   /* addi r6,r3,3 */
label_8000662C:;
    cpu->gpr[5] = cpu->gpr[5] & 0x00000003u;   /* rlwinm r5,r5,0,30,31 */
label_80006630:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_80006634:;
    if ((cpu->cr & 0x20000000u) != 0u) return cpu->lr;   /* 12, 2 */
label_80006638:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u64 tls_res = (u64)cpu->gpr[5] + (u64)(u32)(s32)-1u;
      cpu->gpr[5] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r5, r5, -1 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[5]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8000663C:;
    { u32 ea = cpu->gpr[6] + (u32)(s32)1; mem_write8(cpu, ea, (u8)cpu->gpr[7]); cpu->gpr[6] = ea; }   /* stbu r7,1(r6) */
label_80006640:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80006638u;   /* loop yield: hand the head back */
        goto label_80006638;
    }   /* 4, 2, 0x80006638 */
label_80006644:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    return cpu->lr;   /* blr */
}
