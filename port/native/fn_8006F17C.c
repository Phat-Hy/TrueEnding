/* Port of fn_8006F17C (0x8006F17C, recomp/native/8006F17C_fn_8006F17C.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8006F17C  tls_native_fn_8006F17C  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_8006F17C(CPUState* cpu) {
    goto label_8006F17C;   /* the region is a graph: enter at the row's pc */
label_8006F17C:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-96; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -96(r1) */
label_8006F180:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8006F184:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_8006F188:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)100, cpu->gpr[0]);   /* stw r0,100(r1) */
label_8006F18C:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)80, cpu->fpr[31]);   /* stfd f31,80(r1) */
label_8006F190:;
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)88, false, 0u, false, 0x8006F190u);   /* psq_st f31, 88(r1), 0, 0 */
label_8006F194:;
    cpu->fpr[31] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31592);   /* lfs f31,-31592(r2) */
    cpu->ps1[31] = cpu->fpr[31];   /* lfs writes the paired-single half too */
label_8006F198:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->fpr[30]);   /* stfd f30,64(r1) */
label_8006F19C:;
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x8006F19Cu);   /* psq_st f30, 72(r1), 0, 0 */
label_8006F1A0:;
    cpu->fpr[30] = cpu->fpr[1];   /* fmr f30, f1 */
label_8006F1A4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)60, cpu->gpr[31]);   /* stw r31,60(r1) */
label_8006F1A8:;
    cpu->gpr[31] = cpu->gpr[4];   /* or r31, r4, r4 */
label_8006F1AC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)56, cpu->gpr[30]);   /* stw r30,56(r1) */
label_8006F1B0:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_8006F1B4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8006F2AC;   /* 12, 2, 0x8006F2AC */
label_8006F1B8:;
    cpu->gpr[5] = cpu->gpr[6];   /* or r5, r6, r6 */
label_8006F1BC:;
    cpu->gpr[6] = cpu->gpr[1] + 8u;   /* addi r6,r1,8 */
label_8006F1C0:;
    tls_native_guest_call(cpu, 0x8006D680u);   /* in-block call 0x8006D680 */
label_8006F1C4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8006F1C8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8006F290;   /* 12, 2, 0x8006F290 */
label_8006F1CC:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r4,20(r1) */
label_8006F1D0:;
    cpu->gpr[0] = 0x43300000u;   /* lis r0,17200 */
label_8006F1D4:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r6,16(r1) */
label_8006F1D8:;
    cpu->gpr[3] = 0x80730000u;   /* lis r3,-32653 */
label_8006F1DC:;
    cpu->gpr[7] = (u32)((s32)cpu->gpr[4] * 224);   /* mulli r7, r4, 224 */
label_8006F1E0:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r5,8(r1) */
label_8006F1E4:;
    cpu->fpr[3] = tls_ldf64(cpu, cpu->gpr[3] + (u32)(s32)5424);   /* lfd f3,5424(r3) */
label_8006F1E8:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31592);   /* lfs f0,-31592(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8006F1EC:;
    cpu->gpr[6] = (u32)((s32)cpu->gpr[6] * 112);   /* mulli r6, r6, 112 */
label_8006F1F0:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r4,12(r1) */
label_8006F1F4:;
    cpu->gpr[7] = cpu->gpr[30] + cpu->gpr[7];   /* add r7, r30, r7 */
label_8006F1F8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[0]);   /* stw r0,24(r1) */
label_8006F1FC:;
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31584);   /* lfs f5,-31584(r2) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_8006F200:;
    ppc_fmuls(cpu, 0u, 30u, 0u);   /* fmuls f0, f30, f0 */
label_8006F204:;
    cpu->gpr[3] = (u32)((s32)cpu->gpr[5] * 28);   /* mulli r3, r5, 28 */
label_8006F208:;
    cpu->gpr[5] = cpu->gpr[7] + cpu->gpr[6];   /* add r5, r7, r6 */
label_8006F20C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->gpr[0]);   /* stw r0,32(r1) */
label_8006F210:;
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31576);   /* lfs f4,-31576(r2) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_8006F214:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)40, cpu->gpr[0]);   /* stw r0,40(r1) */
label_8006F218:;
    cpu->gpr[3] = cpu->gpr[5] + cpu->gpr[3];   /* add r3, r5, r3 */
label_8006F21C:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[4] * 14);   /* mulli r0, r4, 14 */
label_8006F220:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)2712);   /* lwz r3,2712(r3) */
label_8006F224:;
    cpu->gpr[4] = cpu->gpr[3] + cpu->gpr[0];   /* add r4, r3, r0 */
label_8006F228:;
    cpu->gpr[3] = (u32)(s32)(s16)mem_read16(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lha r3,8(r4) */
label_8006F22C:;
    cpu->gpr[0] = (u32)(s32)(s16)mem_read16(cpu, cpu->gpr[4] + (u32)(s32)10);   /* lha r0,10(r4) */
label_8006F230:;
    cpu->gpr[3] = cpu->gpr[3] ^ 0x80000000u;   /* xoris r3, r3, 0x8000 */
label_8006F234:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[3]);   /* stw r3,28(r1) */
label_8006F238:;
    cpu->gpr[3] = cpu->gpr[0] ^ 0x80000000u;   /* xoris r3, r0, 0x8000 */
label_8006F23C:;
    cpu->gpr[0] = (u32)(s32)(s16)mem_read16(cpu, cpu->gpr[4] + (u32)(s32)12);   /* lha r0,12(r4) */
label_8006F240:;
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lfd f1,24(r1) */
label_8006F244:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[3]);   /* stw r3,36(r1) */
label_8006F248:;
    cpu->gpr[0] = cpu->gpr[0] ^ 0x80000000u;   /* xoris r0, r0, 0x8000 */
label_8006F24C:;
    ppc_fsubs(cpu, 1u, 1u, 3u);   /* fsubs f1, f1, f3 */
label_8006F250:;
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)32);   /* lfd f2,32(r1) */
label_8006F254:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)44, cpu->gpr[0]);   /* stw r0,44(r1) */
label_8006F258:;
    ppc_fdivs(cpu, 6u, 1u, 5u);   /* fdivs f6, f1, f5 */
label_8006F25C:;
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lfd f1,40(r1) */
label_8006F260:;
    ppc_fsubs(cpu, 2u, 2u, 3u);   /* fsubs f2, f2, f3 */
label_8006F264:;
    ppc_fsubs(cpu, 1u, 1u, 3u);   /* fsubs f1, f1, f3 */
label_8006F268:;
    ppc_fmuls(cpu, 3u, 4u, 6u);   /* fmuls f3, f4, f6 */
label_8006F26C:;
    ppc_fdivs(cpu, 2u, 2u, 5u);   /* fdivs f2, f2, f5 */
label_8006F270:;
    ppc_fdivs(cpu, 1u, 1u, 5u);   /* fdivs f1, f1, f5 */
label_8006F274:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[30], cpu->fpr[3], cpu->fpr[31], true, false, false, &r)) cpu->fpr[31] = cpu->ps1[31] = r; }   /* fmadds f31, f30, f3, f31 */
label_8006F278:;
    ppc_fmuls(cpu, 2u, 4u, 2u);   /* fmuls f2, f4, f2 */
label_8006F27C:;
    ppc_fmuls(cpu, 1u, 4u, 1u);   /* fmuls f1, f4, f1 */
label_8006F280:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[30], cpu->fpr[2], cpu->fpr[31], true, false, false, &r)) cpu->fpr[31] = cpu->ps1[31] = r; }   /* fmadds f31, f30, f2, f31 */
label_8006F284:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[30], cpu->fpr[1], cpu->fpr[31], true, false, false, &r)) cpu->fpr[31] = cpu->ps1[31] = r; }   /* fmadds f31, f30, f1, f31 */
label_8006F288:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[0], cpu->fpr[31], true, true, true, &r)) cpu->fpr[31] = cpu->ps1[31] = r; }   /* fnmsubs f31, f4, f0, f31 */
label_8006F28C:;
    goto label_8006F2C4;   /* b 0x8006F2C4 */
label_8006F290:;
    { u32 val_a = (u32)(cpu->gpr[31]); u32 val_b = (u32)(255u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r31, 0x00FF */
label_8006F294:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_8006F2A4;   /* 12, 1, 0x8006F2A4 */
label_8006F298:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31568);   /* lfs f0,-31568(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8006F29C:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[0], cpu->fpr[30], cpu->fpr[31], true, false, false, &r)) cpu->fpr[31] = cpu->ps1[31] = r; }   /* fmadds f31, f0, f30, f31 */
label_8006F2A0:;
    goto label_8006F2C4;   /* b 0x8006F2C4 */
label_8006F2A4:;
    ppc_fadds(cpu, 31u, 31u, 30u);   /* fadds f31, f31, f30 */
label_8006F2A8:;
    goto label_8006F2C4;   /* b 0x8006F2C4 */
label_8006F2AC:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(255u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r4, 0x00FF */
label_8006F2B0:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_8006F2C0;   /* 12, 1, 0x8006F2C0 */
label_8006F2B4:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31568);   /* lfs f0,-31568(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8006F2B8:;
    ppc_fmuls(cpu, 31u, 0u, 1u);   /* fmuls f31, f0, f1 */
label_8006F2BC:;
    goto label_8006F2C4;   /* b 0x8006F2C4 */
label_8006F2C0:;
    cpu->fpr[31] = cpu->fpr[30];   /* fmr f31, f30 */
label_8006F2C4:;
    cpu->fpr[1] = cpu->fpr[31];   /* fmr f1, f31 */
label_8006F2C8:;
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)88, false, 0u, false, 0x8006F2C8u);   /* psq_l f31, 88(r1), 0, 0 */
label_8006F2CC:;
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)80);   /* lfd f31,80(r1) */
label_8006F2D0:;
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x8006F2D0u);   /* psq_l f30, 72(r1), 0, 0 */
label_8006F2D4:;
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lfd f30,64(r1) */
label_8006F2D8:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)60);   /* lwz r31,60(r1) */
label_8006F2DC:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)56);   /* lwz r30,56(r1) */
label_8006F2E0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)100);   /* lwz r0,100(r1) */
label_8006F2E4:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8006F2E8:;
    cpu->gpr[1] = cpu->gpr[1] + 96u;   /* addi r1,r1,96 */
label_8006F2EC:;
    return cpu->lr;   /* blr */
}
