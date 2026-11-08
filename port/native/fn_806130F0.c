/* Port of fn_806130F0 (0x806130F0, GXAttr.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x806130F0  tls_native_fn_806130F0  pc  none  yield:0x80613108   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_806130F0(CPUState* cpu) {
    goto label_806130F0;   /* the region is a graph: enter at the row's pc */
label_806130F0:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r5,376(r2) */
label_806130F4:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_806130F8:;
    cpu->gpr[8] = 1u;   /* li r8,1 */
label_806130FC:;
    cpu->gpr[4] = 0x807B0000u;   /* lis r4,-32645 */
label_80613100:;
    goto label_806132AC;   /* b 0x806132AC */
label_80613108:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r6,0(r3) */
label_8061310C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r0,4(r3) */
label_80613110:;
    { u32 val_a = (u32)(cpu->gpr[6]); u32 val_b = (u32)(25u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r6, 0x0019 */
label_80613114:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_806132A8;   /* 12, 1, 0x806132A8 */
label_80613118:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[9] = cpu->gpr[4] + 1976u;   /* addi r9,r4,1976 */
label_8061311C:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[6], 2) & 0xFFFFFFFCu;   /* rlwinm r6, r6, 2, 0, 29 */
label_80613120:;
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[9] + cpu->gpr[6]);   /* lwzx r9, r9, r6 */
label_80613124:;
    cpu->ctr = cpu->gpr[9];   /* mtctr r9 */
label_80613128:;
    return cpu->ctr & ~3u;   /* bctr: the target is DATA-DEPENDENT - the chassis dispatches it, and lr is untouched (no link) */
label_806132A8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[3] + 8u;   /* addi r3,r3,8 */
label_806132AC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r0,0(r3) */
label_806132B0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(255u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 255 */
label_806132B4:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80613108u;   /* loop yield: hand the head back */
        goto label_80613108;
    }   /* 4, 2, 0x80613108 */
label_806132B8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[5] + (u32)(s32)1316);   /* lbz r0,1316(r5) */
label_806132BC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_806132C0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806132D0;   /* 4, 2, 0x806132D0 */
label_806132C4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[5] + (u32)(s32)1317);   /* lbz r0,1317(r5) */
label_806132C8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_806132CC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806132E4;   /* 12, 2, 0x806132E4 */
label_806132D0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)1312);   /* lwz r0,1312(r5) */
label_806132D4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)20);   /* lwz r3,20(r5) */
label_806132D8:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 11u);
      cpu->gpr[3] = (cpu->gpr[3] & 0xFFFFE7FFu) | (rot & 0x00001800u); }   /* rlwimi r3, r0, 11, 19, 20 */
label_806132DC:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)20, cpu->gpr[3]);   /* stw r3,20(r5) */
label_806132E0:;
    goto label_806132F0;   /* b 0x806132F0 */
label_806132E4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)20);   /* lwz r0,20(r5) */
label_806132E8:;
    cpu->gpr[0] = cpu->gpr[0] & 0xFFFFE7FFu;   /* rlwinm r0,r0,0,21,18 */
label_806132EC:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r5) */
label_806132F0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)1532);   /* lwz r0,1532(r5) */
label_806132F4:;
    cpu->gpr[0] = cpu->gpr[0] | 0x00000008u;   /* ori r0, r0, 0x0008 */
label_806132F8:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)1532, cpu->gpr[0]);   /* stw r0,1532(r5) */
label_806132FC:;
    return cpu->lr;   /* blr */
}
