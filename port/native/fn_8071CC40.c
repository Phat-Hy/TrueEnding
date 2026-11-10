/* Port of fn_8071CC40 (0x8071CC40, game_net_sdk_060.c) - 4 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8071CC40  tls_native_fn_8071CC40  pc  none  0x80695EAC	0x8071CC5C   # piece 0
// PORT-ROW: 0x8071CC5C  tls_native_fn_8071CC5C  pc  none  0x8070A620	0x8071CC64   # piece 1
// PORT-ROW: 0x8071CC64  tls_native_fn_8071CC64  pc  none  yield:0x8071C420,yield:0x8071C4B0,yield:0x8071CC78   # piece 2 (returns cpu->lr)
// PORT-ROW: 0x8071CD10  tls_native_fn_8071CD10  pc  none  ret:68   # piece 3 (returns the caller's lr from r1+68 - 4 columns?)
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

u32 tls_native_fn_8071CC40(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-64; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -64(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 48u;   /* addi r11,r1,48 */
    ppc_fp_available_inline(cpu, 0x8071CC50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->fpr[31]);   /* stfd f31,48(r1) */
    ppc_fp_available_inline(cpu, 0x8071CC54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)56, false, 0u, false, 0x8071CC54u);   /* psq_st f31, 56(r1), 0, 0 */
    cpu->lr = 0x8071CC5Cu;
    return 0x80695EACu;
}

u32 tls_native_fn_8071CC5C(CPUState* cpu) {
    cpu->gpr[27] = cpu->gpr[3];   /* or r27, r3, r3 */
    cpu->lr = 0x8071CC64u;
    return 0x8070A620u;
}

u32 tls_native_fn_8071CC64(CPUState* cpu) {
    goto label_8071CC64;   /* the region is a graph: enter at the row's pc */
label_8071C420:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
label_8071C424:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8071C428:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
label_8071C42C:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->fpr[31]);   /* stfd f31,24(r1) */
label_8071C430:;
    cpu->fpr[31] = cpu->fpr[1];   /* fmr f31, f1 */
label_8071C434:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[31]);   /* stw r31,20(r1) */
label_8071C438:;
    cpu->gpr[31] = cpu->gpr[4];   /* or r31, r4, r4 */
label_8071C43C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[30]);   /* stw r30,16(r1) */
label_8071C440:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_8071C444:;
    cpu->lr = 0x8071C448u;   /* continuation of the call at 8071C444 */
    return 0x805F1E80u;
label_8071CC64:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)3320);   /* lfd f31,3320(r2) */
label_8071CC68:;
    cpu->gpr[29] = cpu->gpr[27];   /* or r29, r27, r27 */
label_8071CC6C:;
    cpu->gpr[28] = 0u;   /* li r28,0 */
label_8071CC70:;
    cpu->gpr[30] = 1u;   /* li r30,1 */
label_8071CC74:;
    cpu->gpr[31] = 0x43300000u;   /* lis r31,17200 */
label_8071CC78:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_8071CC7C:;
    cpu->gpr[3] = cpu->gpr[27] + 272u;   /* addi r3,r27,272 */
label_8071CC80:;
    cpu->lr = 0x8071CC84u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8071C4B0u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8071C4B0u, &tls_cyc);   /* in-block call 0x8071C4B0 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED: hand it over */ }
    if (tls_native_call_continuation(cpu, 0x8071CC84u))
        return 0x8071CC84u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8071CC84:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8071CC88:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8071CCF0;   /* 12, 2, 0x8071CCF0 */
label_8071CC8C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)3640);   /* lwz r5,3640(r29) */
label_8071CC90:;
    cpu->gpr[3] = cpu->gpr[27] + 272u;   /* addi r3,r27,272 */
label_8071CC94:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)3644);   /* lwz r0,3644(r29) */
label_8071CC98:;
    { u32 sh = cpu->gpr[28] & 63u; cpu->gpr[4] = (sh > 31u) ? 0u : (cpu->gpr[30] << sh); }   /* slw r4, r30, r28 */
label_8071CC9C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r5 */
label_8071CCA0:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8071CCAC;   /* 12, 0, 0x8071CCAC */
label_8071CCA4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)3636);   /* lfs f1,3636(r29) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8071CCA8:;
    goto label_8071CCEC;   /* b 0x8071CCEC */
label_8071CCAC:;
    cpu->downcount -= 32u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[0] ^ 0x80000000u;   /* xoris r0, r0, 0x8000 */
label_8071CCB0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r1) */
label_8071CCB4:;
    cpu->gpr[0] = cpu->gpr[5] ^ 0x80000000u;   /* xoris r0, r5, 0x8000 */
label_8071CCB8:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)3636);   /* lfs f0,3636(r29) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8071CCBC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[31]);   /* stw r31,8(r1) */
label_8071CCC0:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)3632);   /* lfs f2,3632(r29) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8071CCC4:;
    cpu->fpr[3] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lfd f3,8(r1) */
label_8071CCC8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
label_8071CCCC:;
    ppc_fsubs(cpu, 1u, 0u, 2u);   /* fsubs f1, f0, f2 */
label_8071CCD0:;
    ppc_fsubs(cpu, 3u, 3u, 31u);   /* fsubs f3, f3, f31 */
label_8071CCD4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[31]);   /* stw r31,16(r1) */
label_8071CCD8:;
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lfd f0,16(r1) */
label_8071CCDC:;
    ppc_fmuls(cpu, 1u, 3u, 1u);   /* fmuls f1, f3, f1 */
label_8071CCE0:;
    ppc_fsubs(cpu, 0u, 0u, 31u);   /* fsubs f0, f0, f31 */
label_8071CCE4:;
    ppc_fdivs(cpu, 0u, 1u, 0u);   /* fdivs f0, f1, f0 */
label_8071CCE8:;
    ppc_fadds(cpu, 1u, 2u, 0u);   /* fadds f1, f2, f0 */
label_8071CCEC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x8071CCF0u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8071C420u;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_8071C420;   /* INLINED: the callee cannot return, so its code is in this region */
label_8071CCF0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[28] = cpu->gpr[28] + 1u;   /* addi r28,r28,1 */
label_8071CCF4:;
    cpu->gpr[29] = cpu->gpr[29] + 16u;   /* addi r29,r29,16 */
label_8071CCF8:;
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 8 */
label_8071CCFC:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8071CC78u;   /* loop yield: hand the head back */
        goto label_8071CC78;
    }   /* 12, 0, 0x8071CC78 */
label_8071CD00:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 48u;   /* addi r11,r1,48 */
label_8071CD04:;
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)56, false, 0u, false, 0x8071CD04u);   /* psq_l f31, 56(r1), 0, 0 */
label_8071CD08:;
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfd f31,48(r1) */
label_8071CD0C:;
    cpu->lr = 0x8071CD10u;   /* continuation of the call at 8071CD0C */
    return 0x80695EF8u;
}

u32 tls_native_fn_8071CD10(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r0,68(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 64u;   /* addi r1,r1,64 */
    return cpu->lr;   /* blr */
}
