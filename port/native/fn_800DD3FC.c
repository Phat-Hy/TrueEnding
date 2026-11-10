/* Port of wcs_vformat (0x800DD3FC, game_sky.c) - 10 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 10 pieces are REFUSED rather than approximated. A piece that contains a branch is emitted as a
 * REGION (5c.46 AP-DH): the whole instruction set every path reaches, rendered as C control flow,
 * with each exit the body's own hand-over - so one row covers a piece that can end at any one of
 * several calls, or at a call on one path and its own return on another.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x800DD3FC  tls_native_fn_800DD3FC  pc  none  0x80695E80	0x800DD420   # piece 0
// PORT-ROW: 0x800DD5D8  tls_native_fn_800DD5D8  pc  none  0x8068B2A0	0x800DD5E8   # piece 4
// PORT-ROW: 0x800DD614  tls_native_fn_800DD614  pc  none  0x8068B2A0	0x800DD624   # piece 6
// PORT-ROW: 0x800DD650  tls_native_fn_800DD650  pc  none  0x8068B2A0	0x800DD660   # piece 8
// PORT-ROW: 0x800DD68C  tls_native_fn_800DD68C  pc  none  0x8068B2A0	0x800DD6A0   # piece 10
// PORT-ROW: 0x800DD720  tls_native_fn_800DD720  pc  none   # piece 14 (returns cpu->lr)
// PORT-ROW: 0x800DD77C  tls_native_fn_800DD77C  pc  none  0x80686A48	0x800DD784   # piece 15
// PORT-ROW: 0x800DD784  tls_native_fn_800DD784  pc  none  0x8006BA30	0x800DD78C   # piece 16
// PORT-ROW: 0x800DD78C  tls_native_fn_800DD78C  pc  none   # piece 17 (returns cpu->lr)
// PORT-ROW: 0x800DD898  tls_native_fn_800DD898  pc  none  ret:500   # piece 19 (returns the caller's lr from r1+500 - 4 columns?)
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

u32 tls_native_fn_800DD3FC(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-496; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -496(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)500, cpu->gpr[0]);   /* stw r0,500(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 464u;   /* addi r11,r1,464 */
    ppc_fp_available_inline(cpu, 0x800DD40C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)480, cpu->fpr[31]);   /* stfd f31,480(r1) */
    ppc_fp_available_inline(cpu, 0x800DD410);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)488, false, 0u, false, 0x800DD410u);   /* psq_st f31, 488(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800DD414);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)464, cpu->fpr[30]);   /* stfd f30,464(r1) */
    ppc_fp_available_inline(cpu, 0x800DD418);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)472, false, 0u, false, 0x800DD418u);   /* psq_st f30, 472(r1), 0, 0 */
    cpu->lr = 0x800DD420u;
    return 0x80695E80u;
}

u32 tls_native_fn_800DD5D8(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r3,0(r3) */
    cpu->gpr[4] = cpu->gpr[1] + 248u;   /* addi r4,r1,248 */
    cpu->gpr[5] = 2u;   /* li r5,2 */
    cpu->lr = 0x800DD5E8u;
    return 0x8068B2A0u;
}

u32 tls_native_fn_800DD614(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r3,0(r3) */
    cpu->gpr[4] = cpu->gpr[1] + 248u;   /* addi r4,r1,248 */
    cpu->gpr[5] = 8u;   /* li r5,8 */
    cpu->lr = 0x800DD624u;
    return 0x8068B2A0u;
}

u32 tls_native_fn_800DD650(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r3,0(r3) */
    cpu->gpr[4] = cpu->gpr[1] + 248u;   /* addi r4,r1,248 */
    cpu->gpr[5] = 16u;   /* li r5,16 */
    cpu->lr = 0x800DD660u;
    return 0x8068B2A0u;
}

u32 tls_native_fn_800DD68C(CPUState* cpu) {
    cpu->gpr[25] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r25,0(r3) */
    cpu->gpr[4] = cpu->gpr[1] + 248u;   /* addi r4,r1,248 */
    cpu->gpr[5] = 10u;   /* li r5,10 */
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
    cpu->lr = 0x800DD6A0u;
    return 0x8068B2A0u;
}

u32 tls_native_fn_800DD720(CPUState* cpu) {
    goto label_800DD720;   /* the region is a graph: enter at the row's pc */
label_800DD720:;
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lfd f1,0(r3) */
label_800DD724:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)384, cpu->gpr[28]);   /* stw r28,384(r1) */
label_800DD728:;
    ppc_frsp(cpu, 1u, 1u);   /* frsp f1, f1 */
label_800DD72C:;
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[1], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f1 */
label_800DD730:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)376, cpu->fpr[0]);   /* stfd f0,376(r1) */
label_800DD734:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)380);   /* lwz r3,380(r1) */
label_800DD738:;
    cpu->gpr[0] = cpu->gpr[3] ^ 0x80000000u;   /* xoris r0, r3, 0x8000 */
label_800DD73C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)388, cpu->gpr[0]);   /* stw r0,388(r1) */
label_800DD740:;
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)384);   /* lfd f0,384(r1) */
label_800DD744:;
    ppc_fsubs(cpu, 0u, 0u, 30u);   /* fsubs f0, f0, f30 */
label_800DD748:;
    ppc_fsubs(cpu, 0u, 1u, 0u);   /* fsubs f0, f1, f0 */
label_800DD74C:;
    ppc_fmuls(cpu, 0u, 31u, 0u);   /* fmuls f0, f31, f0 */
label_800DD750:;
    cpu->fpr[0] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[0]) & 0x7FFFFFFFFFFFFFFFull);   /* fabs f0, f0 */
label_800DD754:;
    ppc_frsp(cpu, 0u, 0u);   /* frsp f0, f0 */
label_800DD758:;
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[0], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f0 */
label_800DD75C:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)392, cpu->fpr[0]);   /* stfd f0,392(r1) */
label_800DD760:;
    cpu->gpr[25] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)396);   /* lwz r25,396(r1) */
label_800DD764:;
    { s32 val_a = (s32)(cpu->gpr[25]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r25, 0 */
label_800DD768:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800DD770;   /* 4, 1, 0x800DD770 */
label_800DD76C:;
    cpu->gpr[25] = cpu->gpr[25] + 5u;   /* addi r25,r25,5 */
label_800DD770:;
    cpu->gpr[4] = cpu->gpr[1] + 248u;   /* addi r4,r1,248 */
label_800DD774:;
    cpu->gpr[5] = 10u;   /* li r5,10 */
label_800DD778:;
    cpu->lr = 0x800DD77Cu;   /* continuation of the call at 800DD778 */
    return 0x8068B2A0u;
}

u32 tls_native_fn_800DD77C(CPUState* cpu) {
    cpu->gpr[24] = cpu->gpr[3];   /* or r24, r3, r3 */
    cpu->lr = 0x800DD784u;
    return 0x80686A48u;
}

u32 tls_native_fn_800DD784(CPUState* cpu) {
    cpu->gpr[29] = cpu->gpr[3];   /* or r29, r3, r3 */
    cpu->lr = 0x800DD78Cu;
    return 0x8006BA30u;
}

u32 tls_native_fn_800DD78C(CPUState* cpu) {
    goto label_800DD78C;   /* the region is a graph: enter at the row's pc */
label_800DD78C:;
    cpu->gpr[0] = cpu->gpr[3] + 4294967294u;   /* addi r0,r3,-2 */
label_800DD790:;
    cpu->gpr[4] = 46u;   /* li r4,46 */
label_800DD794:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0003 */
label_800DD798:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800DD7A0;   /* 12, 1, 0x800DD7A0 */
label_800DD79C:;
    cpu->gpr[4] = 44u;   /* li r4,44 */
label_800DD7A0:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[29], 1) & 0xFFFFFFFEu;   /* rlwinm r3, r29, 1, 0, 30 */
label_800DD7A4:;
    cpu->gpr[0] = cpu->gpr[29] + 1u;   /* addi r0,r29,1 */
label_800DD7A8:;
    mem_write16(cpu, cpu->gpr[24] + cpu->gpr[3], (u16)cpu->gpr[4]);   /* sthx r4, r24, r3 */
label_800DD7AC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r0, 1, 0, 30 */
label_800DD7B0:;
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
label_800DD7B4:;
    cpu->gpr[5] = 10u;   /* li r5,10 */
label_800DD7B8:;
    cpu->gpr[4] = cpu->gpr[24] + cpu->gpr[0];   /* add r4, r24, r0 */
label_800DD7BC:;
    cpu->lr = 0x800DD7C0u;   /* continuation of the call at 800DD7BC */
    return 0x8068B2A0u;
}

u32 tls_native_fn_800DD898(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)500);   /* lwz r0,500(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 496u;   /* addi r1,r1,496 */
    return cpu->lr;   /* blr */
}
