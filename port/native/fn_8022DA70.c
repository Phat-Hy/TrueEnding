/* Port of fn_8022DA70 (0x8022DA70, game_res_model.c) - 6 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 1 pieces are REFUSED rather than approximated. A piece that contains a branch is emitted as a
 * REGION (5c.46 AP-DH): the whole instruction set every path reaches, rendered as C control flow,
 * with each exit the body's own hand-over - so one row covers a piece that can end at any one of
 * several calls, or at a call on one path and its own return on another.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x8022DA70  tls_native_fn_8022DA70  pc  none  0x80695EAC	0x8022DA8C   # piece 0
// PORT-ROW: 0x8022DA8C  tls_native_fn_8022DA8C  pc  none  0x80237B8C	0x8022DAB0   # piece 1
// PORT-ROW: 0x8022DAB0  tls_native_fn_8022DAB0  pc  none  yield:0x8022C9C8   # piece 2 (returns cpu->lr)
// PORT-ROW: 0x8022DB30  tls_native_fn_8022DB30  pc  none   # piece 3 (returns cpu->lr)
// PORT-ROW: 0x8022DB6C  tls_native_fn_8022DB6C  pc  none  0x80231508	0x8022DBD8   # piece 4
// PORT-ROW: 0x8022DD0C  tls_native_fn_8022DD0C  pc  none  ret:84   # piece 6 (returns the caller's lr from r1+84 - 4 columns?)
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

u32 tls_native_fn_8022DA70(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-80; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -80(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[0]);   /* stw r0,84(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 64u;   /* addi r11,r1,64 */
    ppc_fp_available_inline(cpu, 0x8022DA80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->fpr[31]);   /* stfd f31,64(r1) */
    ppc_fp_available_inline(cpu, 0x8022DA84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x8022DA84u);   /* psq_st f31, 72(r1), 0, 0 */
    cpu->lr = 0x8022DA8Cu;
    return 0x80695EACu;
}

u32 tls_native_fn_8022DA8C(CPUState* cpu) {
    cpu->fpr[31] = cpu->fpr[1];   /* fmr f31, f1 */
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
    cpu->gpr[27] = cpu->gpr[4];   /* or r27, r4, r4 */
    cpu->gpr[28] = cpu->gpr[5];   /* or r28, r5, r5 */
    cpu->gpr[3] = cpu->gpr[5] + 196u;   /* addi r3,r5,196 */
    cpu->gpr[29] = cpu->gpr[6];   /* or r29, r6, r6 */
    cpu->gpr[4] = cpu->gpr[30] + 24u;   /* addi r4,r30,24 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x8022DAB0u;
    return 0x80237B8Cu;
}

u32 tls_native_fn_8022DAB0(CPUState* cpu) {
    goto label_8022DAB0;   /* the region is a graph: enter at the row's pc */
label_8022C9C8:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-1328; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -1328(r1) */
label_8022C9CC:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8022C9D0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)1332, cpu->gpr[0]);   /* stw r0,1332(r1) */
label_8022C9D4:;
    cpu->gpr[11] = cpu->gpr[1] + 1296u;   /* addi r11,r1,1296 */
label_8022C9D8:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1312, cpu->fpr[31]);   /* stfd f31,1312(r1) */
label_8022C9DC:;
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)1320, false, 0u, false, 0x8022C9DCu);   /* psq_st f31, 1320(r1), 0, 0 */
label_8022C9E0:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1296, cpu->fpr[30]);   /* stfd f30,1296(r1) */
label_8022C9E4:;
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)1304, false, 0u, false, 0x8022C9E4u);   /* psq_st f30, 1304(r1), 0, 0 */
label_8022C9E8:;
    cpu->lr = 0x8022C9ECu;   /* continuation of the call at 8022C9E8 */
    return 0x80695EA4u;
label_8022DAB0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8022DAB4:;
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
label_8022DAB8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8022DAC4;   /* 4, 2, 0x8022DAC4 */
label_8022DABC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8022DAC0:;
    goto label_8022DCFC;   /* b 0x8022DCFC */
label_8022DAC4:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f0,-21712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8022DAC8:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8022DACC:;
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)24, (f32)cpu->fpr[0]);   /* stfs f0,24(r3) */
label_8022DAD0:;
    cpu->gpr[4] = 0x807D0000u;   /* lis r4,-32643 */
label_8022DAD4:;
    cpu->gpr[5] = cpu->gpr[31] + 56u;   /* addi r5,r31,56 */
label_8022DAD8:;
    cpu->gpr[6] = cpu->gpr[31] + 116u;   /* addi r6,r31,116 */
label_8022DADC:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)400, cpu->gpr[0]);   /* stw r0,400(r3) */
label_8022DAE0:;
    cpu->gpr[3] = cpu->gpr[4] + 4294935232u;   /* addi r3,r4,-32064 */
label_8022DAE4:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_8022DAE8:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)76);   /* lwz r7,76(r29) */
label_8022DAEC:;
    cpu->lr = 0x8022DAF0u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8022C9C8u;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_8022C9C8;   /* INLINED: the callee cannot return, so its code is in this region */
label_8022DCFC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 64u;   /* addi r11,r1,64 */
label_8022DD00:;
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x8022DD00u);   /* psq_l f31, 72(r1), 0, 0 */
label_8022DD04:;
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lfd f31,64(r1) */
label_8022DD08:;
    cpu->lr = 0x8022DD0Cu;   /* continuation of the call at 8022DD08 */
    return 0x80695EF8u;
}

u32 tls_native_fn_8022DB30(CPUState* cpu) {
    goto label_8022DB30;   /* the region is a graph: enter at the row's pc */
label_8022DB30:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8022DB34:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8022DB4C;   /* 4, 2, 0x8022DB4C */
label_8022DB38:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)400);   /* lwz r0,400(r31) */
label_8022DB3C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8022DB40:;
    cpu->gpr[0] = cpu->gpr[0] | 0x00000004u;   /* ori r0, r0, 0x0004 */
label_8022DB44:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)400, cpu->gpr[0]);   /* stw r0,400(r31) */
label_8022DB48:;
    goto label_8022DCFC;   /* b 0x8022DCFC */
label_8022DB4C:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)104, false, 0u, false, 0x8022DB4Cu);   /* psq_l f1, 104(r31), 0, 0 */
label_8022DB50:;
    cpu->gpr[4] = cpu->gpr[1] + 20u;   /* addi r4,r1,20 */
label_8022DB54:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)112);   /* lfs f2,112(r31) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8022DB58:;
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
label_8022DB5C:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[2]);   /* stfs f2,28(r1) */
label_8022DB60:;
    cpu->gpr[3] = cpu->gpr[31] + 56u;   /* addi r3,r31,56 */
label_8022DB64:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x8022DB64u);   /* psq_st f1, 0(r4), 0, 0 */
label_8022DB68:;
    cpu->lr = 0x8022DB6Cu;   /* continuation of the call at 8022DB68 */
    return 0x805F93C0u;
label_8022DCFC:;
    cpu->gpr[11] = cpu->gpr[1] + 64u;   /* addi r11,r1,64 */
label_8022DD00:;
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x8022DD00u);   /* psq_l f31, 72(r1), 0, 0 */
label_8022DD04:;
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lfd f31,64(r1) */
label_8022DD08:;
    cpu->lr = 0x8022DD0Cu;   /* continuation of the call at 8022DD08 */
    return 0x80695EF8u;
}

u32 tls_native_fn_8022DB6C(CPUState* cpu) {
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)116);   /* lfs f3,116(r31) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 8u;   /* addi r4,r1,8 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lfs f0,20(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    ppc_fadds(cpu, 6u, 3u, 0u);   /* fadds f6, f3, f0 */
    tls_stf32(cpu, cpu->gpr[31] + (u32)(s32)116, (f32)cpu->fpr[6]);   /* stfs f6,116(r31) */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)120);   /* lfs f3,120(r31) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lfs f0,24(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fadds(cpu, 5u, 3u, 0u);   /* fadds f5, f3, f0 */
    tls_stf32(cpu, cpu->gpr[31] + (u32)(s32)120, (f32)cpu->fpr[5]);   /* stfs f5,120(r31) */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)124);   /* lfs f3,124(r31) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lfs f0,28(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fadds(cpu, 4u, 3u, 0u);   /* fadds f4, f3, f0 */
    tls_stf32(cpu, cpu->gpr[31] + (u32)(s32)124, (f32)cpu->fpr[4]);   /* stfs f4,124(r31) */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)144);   /* lfs f3,144(r31) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)140);   /* lfs f0,140(r31) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fadds(cpu, 5u, 5u, 3u);   /* fadds f5, f5, f3 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)148);   /* lfs f3,148(r31) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    ppc_fadds(cpu, 0u, 6u, 0u);   /* fadds f0, f6, f0 */
    ppc_fadds(cpu, 2u, 4u, 3u);   /* fadds f2, f4, f3 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)12, (f32)cpu->fpr[5]);   /* stfs f5,12(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)8, (f32)cpu->fpr[0]);   /* stfs f0,8(r1) */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x8022DBC4u);   /* psq_l f1, 0(r4), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)128, false, 0u, false, 0x8022DBC8u);   /* psq_st f1, 128(r31), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[2]);   /* stfs f2,16(r1) */
    tls_stf32(cpu, cpu->gpr[31] + (u32)(s32)136, (f32)cpu->fpr[2]);   /* stfs f2,136(r31) */
    cpu->lr = 0x8022DBD8u;
    return 0x80231508u;
}

u32 tls_native_fn_8022DD0C(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lwz r0,84(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 80u;   /* addi r1,r1,80 */
    return cpu->lr;   /* blr */
}
