/* Port of fn_800B64DC (0x800B64DC, game_texture.c) - 3 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800B64DC  tls_native_fn_800B64DC  pc  none  0x80695EA8	0x800B64F0   # piece 0
// PORT-ROW: 0x800B64F0  tls_native_fn_800B64F0  pc  none  yield:0x800B64DC,yield:0x800B6528,yield:0x800B654C   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x800B65A4  tls_native_fn_800B65A4  pc  none  ret:36   # piece 2 (returns the caller's lr from r1+36 - 4 columns?)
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

u32 tls_native_fn_800B64DC(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 32u;   /* addi r11,r1,32 */
    cpu->lr = 0x800B64F0u;
    return 0x80695EA8u;
}

u32 tls_native_fn_800B64F0(CPUState* cpu) {
    goto label_800B64F0;   /* the region is a graph: enter at the row's pc */
label_800B64DC:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
label_800B64E0:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800B64E4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
label_800B64E8:;
    cpu->gpr[11] = cpu->gpr[1] + 32u;   /* addi r11,r1,32 */
label_800B64EC:;
    cpu->lr = 0x800B64F0u;   /* continuation of the call at 800B64EC */
    return 0x80695EA8u;
label_800B64F0:;
    cpu->downcount -= 18u;   /* the chunk pays this on entry */
    { u32 sh = cpu->gpr[8] & 63u; u32 value = cpu->gpr[4]; bool ca = false;
      if (sh > 31u) { cpu->gpr[12] = (value & 0x80000000u) ? 0xFFFFFFFFu : 0u; ca = (value & 0x80000000u) != 0; }
      else { cpu->gpr[12] = (u32)((s32)value >> sh); ca = sh == 0u ? false : ((value & 0x80000000u) && ((value << (32u - sh)) != 0)); }
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }   /* sraw r12, r4, r8 */
label_800B64F4:;
    cpu->gpr[10] = tls_rotl32(cpu->gpr[8], 2) & 0xFFFFFFFCu;   /* rlwinm r10, r8, 2, 0, 29 */
label_800B64F8:;
    { u32 sh = cpu->gpr[8] & 63u; u32 value = cpu->gpr[6]; bool ca = false;
      if (sh > 31u) { cpu->gpr[31] = (value & 0x80000000u) ? 0xFFFFFFFFu : 0u; ca = (value & 0x80000000u) != 0; }
      else { cpu->gpr[31] = (u32)((s32)value >> sh); ca = sh == 0u ? false : ((value & 0x80000000u) && ((value << (32u - sh)) != 0)); }
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }   /* sraw r31, r6, r8 */
label_800B64FC:;
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r9,-26392(r13) */
label_800B6500:;
    { u32 sh = cpu->gpr[8] & 63u; u32 value = cpu->gpr[7]; bool ca = false;
      if (sh > 31u) { cpu->gpr[30] = (value & 0x80000000u) ? 0xFFFFFFFFu : 0u; ca = (value & 0x80000000u) != 0; }
      else { cpu->gpr[30] = (u32)((s32)value >> sh); ca = sh == 0u ? false : ((value & 0x80000000u) && ((value << (32u - sh)) != 0)); }
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }   /* sraw r30, r7, r8 */
label_800B6504:;
    cpu->gpr[0] = 32u;   /* li r0,32 */
label_800B6508:;
    { u32 sh = cpu->gpr[8] & 63u; u32 value = cpu->gpr[0]; bool ca = false;
      if (sh > 31u) { cpu->gpr[28] = (value & 0x80000000u) ? 0xFFFFFFFFu : 0u; ca = (value & 0x80000000u) != 0; }
      else { cpu->gpr[28] = (u32)((s32)value >> sh); ca = sh == 0u ? false : ((value & 0x80000000u) && ((value << (32u - sh)) != 0)); }
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }   /* sraw r28, r0, r8 */
label_800B650C:;
    cpu->gpr[10] = cpu->gpr[3] + cpu->gpr[10];   /* add r10, r3, r10 */
label_800B6510:;
    { u32 sh = cpu->gpr[8] & 63u; u32 value = cpu->gpr[5]; bool ca = false;
      if (sh > 31u) { cpu->gpr[27] = (value & 0x80000000u) ? 0xFFFFFFFFu : 0u; ca = (value & 0x80000000u) != 0; }
      else { cpu->gpr[27] = (u32)((s32)value >> sh); ca = sh == 0u ? false : ((value & 0x80000000u) && ((value << (32u - sh)) != 0)); }
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }   /* sraw r27, r5, r8 */
label_800B6514:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[10] + (u32)(s32)20);   /* lwz r29,20(r10) */
label_800B6518:;
    cpu->gpr[11] = (u32)((s32)cpu->gpr[27] * (s32)cpu->gpr[28]);   /* mullw r11, r27, r28 */
label_800B651C:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[9] + (u32)(s32)472);   /* lfs f0,472(r9) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B6520:;
    cpu->gpr[10] = tls_rotl32(cpu->gpr[12], 2) & 0xFFFFFFFCu;   /* rlwinm r10, r12, 2, 0, 29 */
label_800B6524:;
    goto label_800B6590;   /* b 0x800B6590 */
label_800B6528:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[9] = tls_rotl32(cpu->gpr[11], 2) & 0xFFFFFFFCu;   /* rlwinm r9, r11, 2, 0, 29 */
label_800B652C:;
    cpu->gpr[0] = cpu->gpr[31] + 1u;   /* addi r0,r31,1 */
label_800B6530:;
    cpu->gpr[9] = cpu->gpr[29] + cpu->gpr[9];   /* add r9, r29, r9 */
label_800B6534:;
    cpu->gpr[26] = cpu->gpr[12];   /* or r26, r12, r12 */
label_800B6538:;
    cpu->gpr[0] = cpu->gpr[0] - cpu->gpr[12];   /* subf r0, r12, r0 */
label_800B653C:;
    cpu->gpr[9] = cpu->gpr[10] + cpu->gpr[9];   /* add r9, r10, r9 */
label_800B6540:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_800B6544:;
    { s32 val_a = (s32)(cpu->gpr[12]); s32 val_b = (s32)(cpu->gpr[31]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r12, r31 */
label_800B6548:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800B6588;   /* 12, 1, 0x800B6588 */
label_800B654C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[9] + (u32)(s32)0);   /* lfs f2,0(r9) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B6550:;
    ppc_fadds(cpu, 2u, 2u, 0u);   /* fadds f2, f2, f0 */
label_800B6554:;
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[2], true);   /* fcmpo cr0, f1, f2 */
label_800B6558:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B655C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B6568;   /* 4, 2, 0x800B6568 */
label_800B6560:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B6564:;
    goto label_800B659C;   /* b 0x800B659C */
label_800B6568:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r8, 0 */
label_800B656C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800B657C;   /* 4, 1, 0x800B657C */
label_800B6570:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[8] = cpu->gpr[8] + 4294967295u;   /* addi r8,r8,-1 */
label_800B6574:;
    cpu->lr = 0x800B6578u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800B64DCu;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_800B64DC;   /* INLINED: the callee cannot return, so its code is in this region */
label_800B657C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[9] = cpu->gpr[9] + 4u;   /* addi r9,r9,4 */
label_800B6580:;
    cpu->gpr[26] = cpu->gpr[26] + 1u;   /* addi r26,r26,1 */
label_800B6584:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800B654Cu;   /* loop yield: hand the head back */
        goto label_800B654C;
    }   /* 16, 0, 0x800B654C */
label_800B6588:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[11] + cpu->gpr[28];   /* add r11, r11, r28 */
label_800B658C:;
    cpu->gpr[27] = cpu->gpr[27] + 1u;   /* addi r27,r27,1 */
label_800B6590:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(cpu->gpr[30]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r27, r30 */
label_800B6594:;
    if ((cpu->cr & 0x40000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800B6528u;   /* loop yield: hand the head back */
        goto label_800B6528;
    }   /* 4, 1, 0x800B6528 */
label_800B6598:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800B659C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 32u;   /* addi r11,r1,32 */
label_800B65A0:;
    cpu->lr = 0x800B65A4u;   /* continuation of the call at 800B65A0 */
    return 0x80695EF4u;
}

u32 tls_native_fn_800B65A4(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
    return cpu->lr;   /* blr */
}
