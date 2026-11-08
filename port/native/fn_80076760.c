/* Port of gx_setRenderStateParam (0x80076760, game_sequence.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80076760  tls_native_fn_80076760  pc  none  dyn   # piece 0 (indirect exit: the body returns the target it computes)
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

u32 tls_native_fn_80076760(CPUState* cpu) {
    goto label_80076760;   /* the region is a graph: enter at the row's pc */
label_80076760:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(11u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r4, 0x000B */
label_80076764:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_8007683C;   /* 12, 1, 0x8007683C */
label_80076768:;
    cpu->gpr[6] = 0x80770000u;   /* lis r6,-32649 */
label_8007676C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r4, 2, 0, 29 */
label_80076770:;
    cpu->gpr[6] = cpu->gpr[6] + 31960u;   /* addi r6,r6,31960 */
label_80076774:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[6] + cpu->gpr[0]);   /* lwzx r6, r6, r0 */
label_80076778:;
    cpu->ctr = cpu->gpr[6];   /* mtctr r6 */
label_8007677C:;
    return cpu->ctr & ~3u;   /* bctr: the target is DATA-DEPENDENT - the chassis dispatches it, and lr is untouched (no link) */
label_8007683C:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(11u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r4, 0x000B */
label_80076840:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80076A0C;   /* 12, 1, 0x80076A0C */
label_80076844:;
    cpu->gpr[5] = 0x80770000u;   /* lis r5,-32649 */
label_80076848:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r4, 2, 0, 29 */
label_8007684C:;
    cpu->gpr[5] = cpu->gpr[5] + 31912u;   /* addi r5,r5,31912 */
label_80076850:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[5] + cpu->gpr[0]);   /* lwzx r5, r5, r0 */
label_80076854:;
    cpu->ctr = cpu->gpr[5];   /* mtctr r5 */
label_80076858:;
    return cpu->ctr & ~3u;   /* bctr: the target is DATA-DEPENDENT - the chassis dispatches it, and lr is untouched (no link) */
label_80076A0C:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80076A10:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)216);   /* lwz r4,216(r3) */
label_80076A14:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 12) & 0x00000FFFu;   /* rlwinm r0, r4, 12, 20, 31 */
label_80076A18:;
    cpu->gpr[0] = cpu->gpr[0] | cpu->gpr[5];   /* or r0, r0, r5 */
label_80076A1C:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 20u);
      cpu->gpr[4] = (cpu->gpr[4] & 0x000FFFFFu) | (rot & 0xFFF00000u); }   /* rlwimi r4, r0, 20, 0, 11 */
label_80076A20:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)216, cpu->gpr[4]);   /* stw r4,216(r3) */
label_80076A24:;
    return cpu->lr;   /* blr */
}
