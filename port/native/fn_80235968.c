/* Port of fn_80235968 (0x80235968, game_res_font.c) - 2 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80235968  tls_native_fn_80235968  pc  none  0x80006648	0x802359B8   # piece 0
// PORT-ROW: 0x802359B8  tls_native_fn_802359B8  pc  none  ret:84,yield:0x802359EC   # piece 1 (returns the caller's lr from r1+84 - 4 columns?)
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

u32 tls_native_fn_80235968(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-80; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -80(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[0]);   /* stw r0,84(r1) */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->fpr[31]);   /* stfd f31,64(r1) */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x80235978u);   /* psq_st f31, 72(r1), 0, 0 */
    cpu->fpr[31] = cpu->fpr[2];   /* fmr f31, f2 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->fpr[30]);   /* stfd f30,48(r1) */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)56, false, 0u, false, 0x80235984u);   /* psq_st f30, 56(r1), 0, 0 */
    cpu->fpr[30] = cpu->fpr[1];   /* fmr f30, f1 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)44, cpu->gpr[31]);   /* stw r31,44(r1) */
    cpu->gpr[31] = cpu->gpr[6];   /* or r31, r6, r6 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)40, cpu->gpr[30]);   /* stw r30,40(r1) */
    cpu->gpr[30] = cpu->gpr[5];   /* or r30, r5, r5 */
    cpu->gpr[5] = tls_rotl32(cpu->gpr[6], 2) & 0xFFFFFFFCu;   /* rlwinm r5, r6, 2, 0, 29 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[29]);   /* stw r29,36(r1) */
    cpu->gpr[29] = cpu->gpr[4];   /* or r29, r4, r4 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->gpr[28]);   /* stw r28,32(r1) */
    cpu->gpr[28] = cpu->gpr[3];   /* or r28, r3, r3 */
    cpu->lr = 0x802359B8u;
    return 0x80006648u;
}

u32 tls_native_fn_802359B8(CPUState* cpu) {
    goto label_802359B8;   /* the region is a graph: enter at the row's pc */
label_802359B8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fsubs(cpu, 5u, 30u, 31u);   /* fsubs f5, f30, f31 */
label_802359BC:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21636);   /* lfs f0,-21636(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_802359C0:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[5], false);   /* fcmpu cr0, f0, f5 */
label_802359C4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_802359CC;   /* 4, 2, 0x802359CC */
label_802359C8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21632);   /* lfs f5,-21632(r2) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_802359CC:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0x80740000u;   /* lis r3,-32652 */
label_802359D0:;
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21636);   /* lfs f3,-21636(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_802359D4:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21632);   /* lfs f2,-21632(r2) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_802359D8:;
    cpu->gpr[4] = 0x43300000u;   /* lis r4,17200 */
label_802359DC:;
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[3] + (u32)(s32)12184);   /* lfd f1,12184(r3) */
label_802359E0:;
    cpu->ctr = cpu->gpr[30];   /* mtctr r30 */
label_802359E4:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r30, 0x0000 */
label_802359E8:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80235A80;   /* 4, 1, 0x80235A80 */
label_802359EC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r3,8(r29) */
label_802359F0:;
    cpu->gpr[0] = cpu->gpr[3] & 0x00010000u;   /* rlwinm. r0,r3,0,15,15 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_802359F4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80235A00;   /* 12, 2, 0x80235A00 */
label_802359F8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[31] + 4294967295u;   /* addi r0,r31,-1 */
label_802359FC:;
    goto label_80235A68;   /* b 0x80235A68 */
label_80235A00:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] & 0x00020000u;   /* rlwinm. r0,r3,0,14,14 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80235A04:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80235A10;   /* 12, 2, 0x80235A10 */
label_80235A08:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80235A0C:;
    goto label_80235A68;   /* b 0x80235A68 */
label_80235A10:;
    cpu->downcount -= 21u;   /* the chunk pays this on entry */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lfs f0,0(r29) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80235A14:;
    ppc_fsubs(cpu, 0u, 0u, 31u);   /* fsubs f0, f0, f31 */
label_80235A18:;
    ppc_fdivs(cpu, 0u, 0u, 5u);   /* fdivs f0, f0, f5 */
label_80235A1C:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[3], true);   /* fcmpo cr0, f0, f3 */
label_80235A20:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80235A2C;   /* 4, 0, 0x80235A2C */
label_80235A24:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->fpr[0] = cpu->fpr[3];   /* fmr f0, f3 */
label_80235A28:;
    goto label_80235A38;   /* b 0x80235A38 */
label_80235A2C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[2], true);   /* fcmpo cr0, f0, f2 */
label_80235A30:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80235A38;   /* 4, 1, 0x80235A38 */
label_80235A34:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->fpr[0] = cpu->fpr[2];   /* fmr f0, f2 */
label_80235A38:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[31] + 4294967293u;   /* addi r0,r31,-3 */
label_80235A3C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[4]);   /* stw r4,8(r1) */
label_80235A40:;
    cpu->gpr[0] = cpu->gpr[0] ^ 0x80000000u;   /* xoris r0, r0, 0x8000 */
label_80235A44:;
    ppc_fsubs(cpu, 4u, 2u, 0u);   /* fsubs f4, f2, f0 */
label_80235A48:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r1) */
label_80235A4C:;
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lfd f0,8(r1) */
label_80235A50:;
    ppc_fsubs(cpu, 0u, 0u, 1u);   /* fsubs f0, f0, f1 */
label_80235A54:;
    ppc_fmuls(cpu, 0u, 4u, 0u);   /* fmuls f0, f4, f0 */
label_80235A58:;
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[0], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f0 */
label_80235A5C:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->fpr[0]);   /* stfd f0,16(r1) */
label_80235A60:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r3,20(r1) */
label_80235A64:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_80235A68:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r3, r0, 2, 0, 29 */
label_80235A6C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + cpu->gpr[3]);   /* lwzx r0, r28, r3 */
label_80235A70:;
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r29) */
label_80235A74:;
    mem_write32(cpu, cpu->gpr[28] + cpu->gpr[3], cpu->gpr[29]);   /* stwx r29, r28, r3 */
label_80235A78:;
    cpu->gpr[29] = cpu->gpr[29] + 112u;   /* addi r29,r29,112 */
label_80235A7C:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x802359ECu;   /* loop yield: hand the head back */
        goto label_802359EC;
    }   /* 16, 0, 0x802359EC */
label_80235A80:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lwz r0,84(r1) */
label_80235A84:;
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x80235A84u);   /* psq_l f31, 72(r1), 0, 0 */
label_80235A88:;
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lfd f31,64(r1) */
label_80235A8C:;
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)56, false, 0u, false, 0x80235A8Cu);   /* psq_l f30, 56(r1), 0, 0 */
label_80235A90:;
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfd f30,48(r1) */
label_80235A94:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)44);   /* lwz r31,44(r1) */
label_80235A98:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lwz r30,40(r1) */
label_80235A9C:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r29,36(r1) */
label_80235AA0:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)32);   /* lwz r28,32(r1) */
label_80235AA4:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80235AA8:;
    cpu->gpr[1] = cpu->gpr[1] + 80u;   /* addi r1,r1,80 */
label_80235AAC:;
    return cpu->lr;   /* blr */
}
