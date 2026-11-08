/* Port of fn_8068864C (0x8068864C, recomp/native/8068864C_fn_8068864C.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8068864C  tls_native_fn_8068864C  pc  none  yield:0x80688968   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_8068864C(CPUState* cpu) {
    goto label_8068864C;   /* the region is a graph: enter at the row's pc */
label_8068864C:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-96; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -96(r1) */
label_80688650:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80688654:;
    cpu->gpr[4] = 0x3FE90000u;   /* lis r4,16361 */
label_80688658:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)100, cpu->gpr[0]);   /* stw r0,100(r1) */
label_8068865C:;
    cpu->gpr[0] = cpu->gpr[4] + 8699u;   /* addi r0,r4,8699 */
label_80688660:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)92, cpu->gpr[31]);   /* stw r31,92(r1) */
label_80688664:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->fpr[1]);   /* stfd f1,8(r1) */
label_80688668:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r31,8(r1) */
label_8068866C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)88, cpu->gpr[30]);   /* stw r30,88(r1) */
label_80688670:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_80688674:;
    cpu->gpr[6] = cpu->gpr[31] & 0x7FFFFFFFu;   /* rlwinm r6,r31,0,1,31 */
label_80688678:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r6, r0 */
label_8068867C:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80688694;   /* 12, 1, 0x80688694 */
label_80688680:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2168);   /* lfd f0,2168(r2) */
label_80688684:;
    tls_stf64(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->fpr[1]);   /* stfd f1,0(r3) */
label_80688688:;
    tls_stf64(cpu, cpu->gpr[3] + (u32)(s32)8, cpu->fpr[0]);   /* stfd f0,8(r3) */
label_8068868C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80688690:;
    goto label_806889B8;   /* b 0x806889B8 */
label_80688694:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0x40030000u;   /* lis r4,16387 */
label_80688698:;
    cpu->gpr[0] = cpu->gpr[4] + 4294957436u;   /* addi r0,r4,-9860 */
label_8068869C:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r6, r0 */
label_806886A0:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8068875C;   /* 4, 0, 0x8068875C */
label_806886A4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 0 */
label_806886A8:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80688704;   /* 4, 1, 0x80688704 */
label_806886AC:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2176);   /* lfd f0,2176(r2) */
label_806886B0:;
    cpu->gpr[0] = cpu->gpr[6] + 0xC0070000u;   /* addis r0,r6,-16377 */
label_806886B4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(8699u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x21FB */
label_806886B8:;
    ppc_fsub(cpu, 2u, 1u, 0u);   /* fsub f2, f1, f0 */
label_806886BC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806886DC;   /* 12, 2, 0x806886DC */
label_806886C0:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2184);   /* lfd f1,2184(r2) */
label_806886C4:;
    ppc_fsub(cpu, 0u, 2u, 1u);   /* fsub f0, f2, f1 */
label_806886C8:;
    tls_stf64(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->fpr[0]);   /* stfd f0,0(r3) */
label_806886CC:;
    ppc_fsub(cpu, 0u, 2u, 0u);   /* fsub f0, f2, f0 */
label_806886D0:;
    ppc_fsub(cpu, 0u, 0u, 1u);   /* fsub f0, f0, f1 */
label_806886D4:;
    tls_stf64(cpu, cpu->gpr[3] + (u32)(s32)8, cpu->fpr[0]);   /* stfd f0,8(r3) */
label_806886D8:;
    goto label_806886FC;   /* b 0x806886FC */
label_806886DC:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2192);   /* lfd f0,2192(r2) */
label_806886E0:;
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2200);   /* lfd f1,2200(r2) */
label_806886E4:;
    ppc_fsub(cpu, 2u, 2u, 0u);   /* fsub f2, f2, f0 */
label_806886E8:;
    ppc_fsub(cpu, 0u, 2u, 1u);   /* fsub f0, f2, f1 */
label_806886EC:;
    tls_stf64(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->fpr[0]);   /* stfd f0,0(r3) */
label_806886F0:;
    ppc_fsub(cpu, 0u, 2u, 0u);   /* fsub f0, f2, f0 */
label_806886F4:;
    ppc_fsub(cpu, 0u, 0u, 1u);   /* fsub f0, f0, f1 */
label_806886F8:;
    tls_stf64(cpu, cpu->gpr[3] + (u32)(s32)8, cpu->fpr[0]);   /* stfd f0,8(r3) */
label_806886FC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_80688700:;
    goto label_806889B8;   /* b 0x806889B8 */
label_80688704:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2176);   /* lfd f0,2176(r2) */
label_80688708:;
    cpu->gpr[0] = cpu->gpr[6] + 0xC0070000u;   /* addis r0,r6,-16377 */
label_8068870C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(8699u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x21FB */
label_80688710:;
    ppc_fadd(cpu, 2u, 0u, 1u);   /* fadd f2, f0, f1 */
label_80688714:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80688734;   /* 12, 2, 0x80688734 */
label_80688718:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2184);   /* lfd f1,2184(r2) */
label_8068871C:;
    ppc_fadd(cpu, 0u, 1u, 2u);   /* fadd f0, f1, f2 */
label_80688720:;
    tls_stf64(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->fpr[0]);   /* stfd f0,0(r3) */
label_80688724:;
    ppc_fsub(cpu, 0u, 2u, 0u);   /* fsub f0, f2, f0 */
label_80688728:;
    ppc_fadd(cpu, 0u, 1u, 0u);   /* fadd f0, f1, f0 */
label_8068872C:;
    tls_stf64(cpu, cpu->gpr[3] + (u32)(s32)8, cpu->fpr[0]);   /* stfd f0,8(r3) */
label_80688730:;
    goto label_80688754;   /* b 0x80688754 */
label_80688734:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2192);   /* lfd f0,2192(r2) */
label_80688738:;
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2200);   /* lfd f1,2200(r2) */
label_8068873C:;
    ppc_fadd(cpu, 2u, 2u, 0u);   /* fadd f2, f2, f0 */
label_80688740:;
    ppc_fadd(cpu, 0u, 1u, 2u);   /* fadd f0, f1, f2 */
label_80688744:;
    tls_stf64(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->fpr[0]);   /* stfd f0,0(r3) */
label_80688748:;
    ppc_fsub(cpu, 0u, 2u, 0u);   /* fsub f0, f2, f0 */
label_8068874C:;
    ppc_fadd(cpu, 0u, 1u, 0u);   /* fadd f0, f1, f0 */
label_80688750:;
    tls_stf64(cpu, cpu->gpr[3] + (u32)(s32)8, cpu->fpr[0]);   /* stfd f0,8(r3) */
label_80688754:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 4294967295u;   /* li r3,-1 */
label_80688758:;
    goto label_806889B8;   /* b 0x806889B8 */
label_8068875C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0x41390000u;   /* lis r4,16697 */
label_80688760:;
    cpu->gpr[0] = cpu->gpr[4] + 8699u;   /* addi r0,r4,8699 */
label_80688764:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r6, r0 */
label_80688768:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_806888B0;   /* 12, 1, 0x806888B0 */
label_8068876C:;
    cpu->downcount -= 22u;   /* the chunk pays this on entry */
    cpu->fpr[5] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[1]) & 0x7FFFFFFFFFFFFFFFull);   /* fabs f5, f1 */
label_80688770:;
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2216);   /* lfd f0,2216(r2) */
label_80688774:;
    cpu->gpr[0] = 0x43300000u;   /* lis r0,17200 */
label_80688778:;
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2208);   /* lfd f2,2208(r2) */
label_8068877C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)56, cpu->gpr[0]);   /* stw r0,56(r1) */
label_80688780:;
    ppc_fmul(cpu, 4u, 0u, 5u);   /* fmul f4, f0, f5 */
label_80688784:;
    cpu->fpr[3] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2248);   /* lfd f3,2248(r2) */
label_80688788:;
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2176);   /* lfd f1,2176(r2) */
label_8068878C:;
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2184);   /* lfd f0,2184(r2) */
label_80688790:;
    ppc_fadd(cpu, 2u, 2u, 4u);   /* fadd f2, f2, f4 */
label_80688794:;
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[2], true, &r)) cpu->fpr[2] = tls_f64_from_bits(r); }   /* fctiwz f2, f2 */
label_80688798:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->fpr[2]);   /* stfd f2,48(r1) */
label_8068879C:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r5,52(r1) */
label_806887A0:;
    cpu->gpr[0] = cpu->gpr[5] ^ 0x80000000u;   /* xoris r0, r5, 0x8000 */
label_806887A4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)60, cpu->gpr[0]);   /* stw r0,60(r1) */
label_806887A8:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(32u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 32 */
label_806887AC:;
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)56);   /* lfd f2,56(r1) */
label_806887B0:;
    ppc_fsub(cpu, 6u, 2u, 3u);   /* fsub f6, f2, f3 */
label_806887B4:;
    ppc_fmul(cpu, 1u, 1u, 6u);   /* fmul f1, f1, f6 */
label_806887B8:;
    ppc_fmul(cpu, 2u, 0u, 6u);   /* fmul f2, f0, f6 */
label_806887BC:;
    ppc_fsub(cpu, 4u, 5u, 1u);   /* fsub f4, f5, f1 */
label_806887C0:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_806887EC;   /* 4, 0, 0x806887EC */
label_806887C4:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[5] + 4294967295u;   /* addi r0,r5,-1 */
label_806887C8:;
    cpu->gpr[4] = 0x80760000u;   /* lis r4,-32650 */
label_806887CC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_806887D0:;
    cpu->gpr[4] = cpu->gpr[4] + 24560u;   /* addi r4,r4,24560 */
label_806887D4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[0]);   /* lwzx r0, r4, r0 */
label_806887D8:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r6, r0 */
label_806887DC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806887EC;   /* 12, 2, 0x806887EC */
label_806887E0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fsub(cpu, 0u, 4u, 2u);   /* fsub f0, f4, f2 */
label_806887E4:;
    tls_stf64(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->fpr[0]);   /* stfd f0,0(r3) */
label_806887E8:;
    goto label_80688878;   /* b 0x80688878 */
label_806887EC:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    ppc_fsub(cpu, 0u, 4u, 2u);   /* fsub f0, f4, f2 */
label_806887F0:;
    { u32 value = cpu->gpr[6];
      cpu->gpr[4] = (u32)((s32)value >> 20u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 20u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r4, r6, 20 */
label_806887F4:;
    tls_stf64(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->fpr[0]);   /* stfd f0,0(r3) */
label_806887F8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r0,0(r3) */
label_806887FC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 12) & 0x000007FFu;   /* rlwinm r0, r0, 12, 21, 31 */
label_80688800:;
    cpu->gpr[0] = cpu->gpr[4] - cpu->gpr[0];   /* subf r0, r0, r4 */
label_80688804:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 16 */
label_80688808:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80688878;   /* 4, 1, 0x80688878 */
label_8068880C:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2192);   /* lfd f1,2192(r2) */
label_80688810:;
    cpu->fpr[2] = cpu->fpr[4];   /* fmr f2, f4 */
label_80688814:;
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2200);   /* lfd f0,2200(r2) */
label_80688818:;
    ppc_fmul(cpu, 3u, 1u, 6u);   /* fmul f3, f1, f6 */
label_8068881C:;
    ppc_fmul(cpu, 1u, 0u, 6u);   /* fmul f1, f0, f6 */
label_80688820:;
    ppc_fsub(cpu, 4u, 4u, 3u);   /* fsub f4, f4, f3 */
label_80688824:;
    ppc_fsub(cpu, 0u, 2u, 4u);   /* fsub f0, f2, f4 */
label_80688828:;
    ppc_fsub(cpu, 0u, 0u, 3u);   /* fsub f0, f0, f3 */
label_8068882C:;
    ppc_fsub(cpu, 2u, 1u, 0u);   /* fsub f2, f1, f0 */
label_80688830:;
    ppc_fsub(cpu, 0u, 4u, 2u);   /* fsub f0, f4, f2 */
label_80688834:;
    tls_stf64(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->fpr[0]);   /* stfd f0,0(r3) */
label_80688838:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r0,0(r3) */
label_8068883C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 12) & 0x000007FFu;   /* rlwinm r0, r0, 12, 21, 31 */
label_80688840:;
    cpu->gpr[0] = cpu->gpr[4] - cpu->gpr[0];   /* subf r0, r0, r4 */
label_80688844:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(49u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 49 */
label_80688848:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80688878;   /* 4, 1, 0x80688878 */
label_8068884C:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2224);   /* lfd f1,2224(r2) */
label_80688850:;
    cpu->fpr[2] = cpu->fpr[4];   /* fmr f2, f4 */
label_80688854:;
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2232);   /* lfd f0,2232(r2) */
label_80688858:;
    ppc_fmul(cpu, 3u, 1u, 6u);   /* fmul f3, f1, f6 */
label_8068885C:;
    ppc_fmul(cpu, 1u, 0u, 6u);   /* fmul f1, f0, f6 */
label_80688860:;
    ppc_fsub(cpu, 4u, 4u, 3u);   /* fsub f4, f4, f3 */
label_80688864:;
    ppc_fsub(cpu, 0u, 2u, 4u);   /* fsub f0, f2, f4 */
label_80688868:;
    ppc_fsub(cpu, 0u, 0u, 3u);   /* fsub f0, f0, f3 */
label_8068886C:;
    ppc_fsub(cpu, 2u, 1u, 0u);   /* fsub f2, f1, f0 */
label_80688870:;
    ppc_fsub(cpu, 0u, 4u, 2u);   /* fsub f0, f4, f2 */
label_80688874:;
    tls_stf64(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->fpr[0]);   /* stfd f0,0(r3) */
label_80688878:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lfd f1,0(r3) */
label_8068887C:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 0 */
label_80688880:;
    ppc_fsub(cpu, 0u, 4u, 1u);   /* fsub f0, f4, f1 */
label_80688884:;
    ppc_fsub(cpu, 0u, 0u, 2u);   /* fsub f0, f0, f2 */
label_80688888:;
    tls_stf64(cpu, cpu->gpr[3] + (u32)(s32)8, cpu->fpr[0]);   /* stfd f0,8(r3) */
label_8068888C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_806888A8;   /* 4, 0, 0x806888A8 */
label_80688890:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->fpr[1] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[1]) ^ 0x8000000000000000ull);   /* fneg f1, f1 */
label_80688894:;
    cpu->fpr[0] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[0]) ^ 0x8000000000000000ull);   /* fneg f0, f0 */
label_80688898:;
    tls_stf64(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->fpr[1]);   /* stfd f1,0(r3) */
label_8068889C:;
    tls_stf64(cpu, cpu->gpr[3] + (u32)(s32)8, cpu->fpr[0]);   /* stfd f0,8(r3) */
label_806888A0:;
    cpu->gpr[3] = 0u - cpu->gpr[5];   /* neg r3, r5 */
label_806888A4:;
    goto label_806889B8;   /* b 0x806889B8 */
label_806888A8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[5];   /* or r3, r5, r5 */
label_806888AC:;
    goto label_806889B8;   /* b 0x806889B8 */
label_806888B0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0x7FF00000u;   /* lis r0,32752 */
label_806888B4:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r6, r0 */
label_806888B8:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_806888D0;   /* 12, 0, 0x806888D0 */
label_806888BC:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    ppc_fsub(cpu, 0u, 1u, 1u);   /* fsub f0, f1, f1 */
label_806888C0:;
    tls_stf64(cpu, cpu->gpr[3] + (u32)(s32)8, cpu->fpr[0]);   /* stfd f0,8(r3) */
label_806888C4:;
    tls_stf64(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->fpr[0]);   /* stfd f0,0(r3) */
label_806888C8:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_806888CC:;
    goto label_806889B8;   /* b 0x806889B8 */
label_806888D0:;
    cpu->downcount -= 38u;   /* the chunk pays this on entry */
    { u32 value = cpu->gpr[6];
      cpu->gpr[3] = (u32)((s32)value >> 20u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 20u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r3, r6, 20 */
label_806888D4:;
    cpu->gpr[0] = 0x43300000u;   /* lis r0,17200 */
label_806888D8:;
    cpu->gpr[5] = cpu->gpr[3] + 4294966250u;   /* addi r5,r3,-1046 */
label_806888DC:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r4,12(r1) */
label_806888E0:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[5], 20) & 0xFFF00000u;   /* rlwinm r3, r5, 20, 0, 11 */
label_806888E4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[4]);   /* stw r4,20(r1) */
label_806888E8:;
    cpu->gpr[3] = cpu->gpr[6] - cpu->gpr[3];   /* subf r3, r3, r6 */
label_806888EC:;
    cpu->fpr[4] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2248);   /* lfd f4,2248(r2) */
label_806888F0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[3]);   /* stw r3,16(r1) */
label_806888F4:;
    cpu->gpr[3] = cpu->gpr[1] + 48u;   /* addi r3,r1,48 */
label_806888F8:;
    cpu->fpr[3] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2240);   /* lfd f3,2240(r2) */
label_806888FC:;
    cpu->gpr[6] = 3u;   /* li r6,3 */
label_80688900:;
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lfd f2,16(r1) */
label_80688904:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->gpr[0]);   /* stw r0,48(r1) */
label_80688908:;
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[2], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f2 */
label_8068890C:;
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2168);   /* lfd f1,2168(r2) */
label_80688910:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)72, cpu->gpr[0]);   /* stw r0,72(r1) */
label_80688914:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)56, cpu->fpr[0]);   /* stfd f0,56(r1) */
label_80688918:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)60);   /* lwz r0,60(r1) */
label_8068891C:;
    cpu->gpr[0] = cpu->gpr[0] ^ 0x80000000u;   /* xoris r0, r0, 0x8000 */
label_80688920:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
label_80688924:;
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfd f0,48(r1) */
label_80688928:;
    ppc_fsub(cpu, 0u, 0u, 4u);   /* fsub f0, f0, f4 */
label_8068892C:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->fpr[0]);   /* stfd f0,24(r1) */
label_80688930:;
    ppc_fsub(cpu, 0u, 2u, 0u);   /* fsub f0, f2, f0 */
label_80688934:;
    ppc_fmul(cpu, 2u, 3u, 0u);   /* fmul f2, f3, f0 */
label_80688938:;
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[2], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f2 */
label_8068893C:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->fpr[0]);   /* stfd f0,64(r1) */
label_80688940:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r0,68(r1) */
label_80688944:;
    cpu->gpr[0] = cpu->gpr[0] ^ 0x80000000u;   /* xoris r0, r0, 0x8000 */
label_80688948:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)76, cpu->gpr[0]);   /* stw r0,76(r1) */
label_8068894C:;
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lfd f0,72(r1) */
label_80688950:;
    ppc_fsub(cpu, 0u, 0u, 4u);   /* fsub f0, f0, f4 */
label_80688954:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->fpr[0]);   /* stfd f0,32(r1) */
label_80688958:;
    ppc_fsub(cpu, 0u, 2u, 0u);   /* fsub f0, f2, f0 */
label_8068895C:;
    ppc_fmul(cpu, 0u, 3u, 0u);   /* fmul f0, f3, f0 */
label_80688960:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)40, cpu->fpr[0]);   /* stfd f0,40(r1) */
label_80688964:;
    goto label_80688970;   /* b 0x80688970 */
label_80688968:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[3] + 4294967288u;   /* addi r3,r3,-8 */
label_8068896C:;
    cpu->gpr[6] = cpu->gpr[6] + 4294967295u;   /* addi r6,r6,-1 */
label_80688970:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[3] + (u32)(s32)-8);   /* lfd f0,-8(r3) */
label_80688974:;
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], false);   /* fcmpu cr0, f1, f0 */
label_80688978:;
    if ((cpu->cr & 0x20000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80688968u;   /* loop yield: hand the head back */
        goto label_80688968;
    }   /* 12, 2, 0x80688968 */
label_8068897C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[8] = 0x80760000u;   /* lis r8,-32650 */
label_80688980:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80688984:;
    cpu->gpr[3] = cpu->gpr[1] + 24u;   /* addi r3,r1,24 */
label_80688988:;
    cpu->gpr[7] = 2u;   /* li r7,2 */
label_8068898C:;
    cpu->gpr[8] = cpu->gpr[8] + 24296u;   /* addi r8,r8,24296 */
label_80688990:;
    cpu->lr = 0x80688994u;   /* the chunk's bl */
    goto label_80688AE0;   /* INLINED: the callee cannot return, so its code is in this region */
label_806889B8:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)100);   /* lwz r0,100(r1) */
label_806889BC:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)92);   /* lwz r31,92(r1) */
label_806889C0:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)88);   /* lwz r30,88(r1) */
label_806889C4:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_806889C8:;
    cpu->gpr[1] = cpu->gpr[1] + 96u;   /* addi r1,r1,96 */
label_806889CC:;
    return cpu->lr;   /* blr */
label_80688AE0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-880; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -880(r1) */
label_80688AE4:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80688AE8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)884, cpu->gpr[0]);   /* stw r0,884(r1) */
label_80688AEC:;
    cpu->gpr[11] = cpu->gpr[1] + 880u;   /* addi r11,r1,880 */
label_80688AF0:;
    cpu->lr = 0x80688AF4u;   /* continuation of the call at 80688AF0 */
    return 0x80695E04u;
}
