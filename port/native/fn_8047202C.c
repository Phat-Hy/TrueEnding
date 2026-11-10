/* Port of atn_Curve_evaluate (0x8047202C, game_boss_cocoon_rush.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8047202C  tls_native_fn_8047202C  pc  none  yield:0x80471FD0,yield:0x804720F8,yield:0x804722C0   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_8047202C(CPUState* cpu) {
    goto label_8047202C;   /* the region is a graph: enter at the row's pc */
label_8047202C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
label_80472030:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80472034:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
label_80472038:;
    cpu->gpr[0] = mem_read16(cpu, cpu->gpr[3] + (u32)(s32)2);   /* lhz r0,2(r3) */
label_8047203C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80472040:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80472050;   /* 4, 2, 0x80472050 */
label_80472044:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r3,8(r3) */
label_80472048:;
    ppc_fp_available_inline(cpu, 0x80472048);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lfs f1,0(r3) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8047204C:;
    goto label_80472330;   /* b 0x80472330 */
label_80472050:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0003 */
label_80472054:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80472174;   /* 4, 2, 0x80472174 */
label_80472058:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read16(cpu, cpu->gpr[3] + (u32)(s32)6);   /* lhz r0,6(r3) */
label_8047205C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 8) & 0xFFFFFF00u;   /* rlwinm r0, r0, 8, 0, 23 */
label_80472060:;
    cpu->gpr[5] = cpu->gpr[0] | 0x00000007u;   /* ori r5, r0, 0x0007 */
label_80472064:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[5], 16) & 0xFFFF0000u;   /* rlwinm r0, r5, 16, 0, 15 */
label_80472068:;
    cpu->gpr[0] = cpu->gpr[5] | cpu->gpr[0];   /* or r0, r5, r0 */
label_8047206C:;
    cpu->gqr[6] = cpu->gpr[0];   /* mtgqr6 */
label_80472070:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r7,8(r3) */
label_80472074:;
    cpu->gpr[5] = mem_read16(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lhz r5,4(r3) */
label_80472078:;
    ppc_fp_available_inline(cpu, 0x80472078);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[7] + (u32)(s32)0, true, 5u, false, 0x80472078u);   /* psq_l f0, 0(r7), 1, 5 */
label_8047207C:;
    ppc_fp_available_inline(cpu, 0x8047207C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_80472080:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_80472084:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80472090;   /* 4, 2, 0x80472090 */
label_80472088:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80472088);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[7] + (u32)(s32)2, true, 6u, false, 0x80472088u);   /* psq_l f1, 2(r7), 1, 6 */
label_8047208C:;
    goto label_80472330;   /* b 0x80472330 */
label_80472090:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[5] + 4294967295u;   /* addi r0,r5,-1 */
label_80472094:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_80472098:;
    cpu->gpr[3] = cpu->gpr[7] + cpu->gpr[0];   /* add r3, r7, r0 */
label_8047209C:;
    ppc_fp_available_inline(cpu, 0x8047209C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)0, true, 5u, false, 0x8047209Cu);   /* psq_l f0, 0(r3), 1, 5 */
label_804720A0:;
    ppc_fp_available_inline(cpu, 0x804720A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_804720A4:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_804720A8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_804720B4;   /* 4, 2, 0x804720B4 */
label_804720AC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x804720AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)2, true, 6u, false, 0x804720ACu);   /* psq_l f1, 2(r3), 1, 6 */
label_804720B0:;
    goto label_80472330;   /* b 0x80472330 */
label_804720B4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = (u32)(s32)(s16)mem_read16(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lha r3,0(r4) */
label_804720B8:;
    cpu->gpr[0] = cpu->gpr[5] + 4294967294u;   /* addi r0,r5,-2 */
label_804720BC:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r3, r0 */
label_804720C0:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_804720CC;   /* 12, 1, 0x804720CC */
label_804720C4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_804720C8:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_804720D4;   /* 4, 0, 0x804720D4 */
label_804720CC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_804720D0:;
    mem_write16(cpu, cpu->gpr[4] + (u32)(s32)0, (u16)cpu->gpr[0]);   /* sth r0,0(r4) */
label_804720D4:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)(s32)(s16)mem_read16(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lha r0,0(r4) */
label_804720D8:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_804720DC:;
    ppc_fp_available_inline(cpu, 0x804720DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[7] + cpu->gpr[0], true, 5u, true, 0x804720DCu);   /* psq_lx f0, r7, r0, 1, 5 */
label_804720E0:;
    ppc_fp_available_inline(cpu, 0x804720E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_804720E4:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_804720F0;   /* 4, 0, 0x804720F0 */
label_804720E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_804720EC:;
    mem_write16(cpu, cpu->gpr[4] + (u32)(s32)0, (u16)cpu->gpr[0]);   /* sth r0,0(r4) */
label_804720F0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[5] + 4294967295u;   /* addi r0,r5,-1 */
label_804720F4:;
    goto label_80472104;   /* b 0x80472104 */
label_804720F8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = (u32)(s32)(s16)mem_read16(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lha r3,0(r4) */
label_804720FC:;
    cpu->gpr[3] = cpu->gpr[3] + 1u;   /* addi r3,r3,1 */
label_80472100:;
    mem_write16(cpu, cpu->gpr[4] + (u32)(s32)0, (u16)cpu->gpr[3]);   /* sth r3,0(r4) */
label_80472104:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[6] = (u32)(s32)(s16)mem_read16(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lha r6,0(r4) */
label_80472108:;
    cpu->gpr[5] = cpu->gpr[6] + 1u;   /* addi r5,r6,1 */
label_8047210C:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[5], 2) & 0xFFFFFFFCu;   /* rlwinm r3, r5, 2, 0, 29 */
label_80472110:;
    ppc_fp_available_inline(cpu, 0x80472110);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[7] + cpu->gpr[3], true, 5u, true, 0x80472110u);   /* psq_lx f0, r7, r3, 1, 5 */
label_80472114:;
    ppc_fp_available_inline(cpu, 0x80472114);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_80472118:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_8047211C:;
    cpu->gpr[3] = cpu->cr;   /* mfcr r3 */
label_80472120:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 3) & 0x00000001u;   /* rlwinm. r3, r3, 3, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[3]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80472124:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80472130;   /* 12, 2, 0x80472130 */
label_80472128:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r6, r0 */
label_8047212C:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x804720F8u;   /* loop yield: hand the head back */
        goto label_804720F8;
    }   /* 12, 0, 0x804720F8 */
label_80472130:;
    cpu->downcount -= 33u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)(s32)(s16)cpu->gpr[5];   /* extsh r0, r5 */
label_80472134:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[6], 2) & 0xFFFFFFFCu;   /* rlwinm r3, r6, 2, 0, 29 */
label_80472138:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_8047213C:;
    cpu->gpr[3] = cpu->gpr[7] + cpu->gpr[3];   /* add r3, r7, r3 */
label_80472140:;
    cpu->gpr[4] = cpu->gpr[7] + cpu->gpr[0];   /* add r4, r7, r0 */
label_80472144:;
    ppc_fp_available_inline(cpu, 0x80472144);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)0, true, 5u, false, 0x80472144u);   /* psq_l f0, 0(r3), 1, 5 */
label_80472148:;
    ppc_fp_available_inline(cpu, 0x80472148);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)0, true, 5u, false, 0x80472148u);   /* psq_l f2, 0(r4), 1, 5 */
label_8047214C:;
    ppc_fp_available_inline(cpu, 0x8047214C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)2, true, 6u, false, 0x8047214Cu);   /* psq_l f3, 2(r3), 1, 6 */
label_80472150:;
    ppc_fp_available_inline(cpu, 0x80472150);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)2, true, 6u, false, 0x80472150u);   /* psq_l f4, 2(r4), 1, 6 */
label_80472154:;
    ppc_fp_available_inline(cpu, 0x80472154);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 2u, 2u, 0u);   /* fsubs f2, f2, f0 */
label_80472158:;
    ppc_fp_available_inline(cpu, 0x80472158);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 1u, 1u, 0u);   /* fsubs f1, f1, f0 */
label_8047215C:;
    ppc_fp_available_inline(cpu, 0x8047215C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-5824);   /* lfs f0,-5824(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80472160:;
    ppc_fp_available_inline(cpu, 0x80472160);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 1u, 1u, 2u);   /* fdivs f1, f1, f2 */
label_80472164:;
    ppc_fp_available_inline(cpu, 0x80472164);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 0u, 1u);   /* fsubs f0, f0, f1 */
label_80472168:;
    ppc_fp_available_inline(cpu, 0x80472168);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 3u);   /* fmuls f0, f0, f3 */
label_8047216C:;
    ppc_fp_available_inline(cpu, 0x8047216C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[4], cpu->fpr[1], cpu->fpr[0], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f4, f1, f0 */
label_80472170:;
    goto label_80472330;   /* b 0x80472330 */
label_80472174:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_80472178:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80472220;   /* 4, 2, 0x80472220 */
label_8047217C:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read16(cpu, cpu->gpr[3] + (u32)(s32)6);   /* lhz r0,6(r3) */
label_80472180:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 8) & 0xFFFFFF00u;   /* rlwinm r0, r0, 8, 0, 23 */
label_80472184:;
    cpu->gpr[4] = cpu->gpr[0] | 0x00000007u;   /* ori r4, r0, 0x0007 */
label_80472188:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 16) & 0xFFFF0000u;   /* rlwinm r0, r4, 16, 0, 15 */
label_8047218C:;
    cpu->gpr[0] = cpu->gpr[4] | cpu->gpr[0];   /* or r0, r4, r0 */
label_80472190:;
    cpu->gqr[6] = cpu->gpr[0];   /* mtgqr6 */
label_80472194:;
    ppc_fp_available_inline(cpu, 0x80472194);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-5820);   /* lfs f0,-5820(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80472198:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r5,8(r3) */
label_8047219C:;
    ppc_fp_available_inline(cpu, 0x8047219C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_804721A0:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_804721AC;   /* 4, 0, 0x804721AC */
label_804721A4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x804721A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[5] + (u32)(s32)0, true, 6u, false, 0x804721A4u);   /* psq_l f1, 0(r5), 1, 6 */
label_804721A8:;
    goto label_80472330;   /* b 0x80472330 */
label_804721AC:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x804721AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[1], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f1 */
label_804721B0:;
    cpu->gpr[3] = mem_read16(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lhz r3,4(r3) */
label_804721B4:;
    ppc_fp_available_inline(cpu, 0x804721B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->fpr[0]);   /* stfd f0,8(r1) */
label_804721B8:;
    cpu->gpr[0] = cpu->gpr[3] + 4294967295u;   /* addi r0,r3,-1 */
label_804721BC:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r6,12(r1) */
label_804721C0:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r6, r0 */
label_804721C4:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_804721D8;   /* 12, 0, 0x804721D8 */
label_804721C8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 1) & 0x0001FFFEu;   /* rlwinm r0, r3, 1, 15, 30 */
label_804721CC:;
    cpu->gpr[3] = cpu->gpr[5] + cpu->gpr[0];   /* add r3, r5, r0 */
label_804721D0:;
    ppc_fp_available_inline(cpu, 0x804721D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)-2, true, 6u, false, 0x804721D0u);   /* psq_l f1, -2(r3), 1, 6 */
label_804721D4:;
    goto label_80472330;   /* b 0x80472330 */
label_804721D8:;
    cpu->downcount -= 18u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[6] ^ 0x80000000u;   /* xoris r3, r6, 0x8000 */
label_804721DC:;
    cpu->gpr[0] = 0x43300000u;   /* lis r0,17200 */
label_804721E0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[3]);   /* stw r3,12(r1) */
label_804721E4:;
    cpu->gpr[4] = 0x80750000u;   /* lis r4,-32651 */
label_804721E8:;
    ppc_fp_available_inline(cpu, 0x804721E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[4] + (u32)(s32)23584);   /* lfd f2,23584(r4) */
label_804721EC:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[6], 1) & 0xFFFFFFFEu;   /* rlwinm r3, r6, 1, 0, 30 */
label_804721F0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
label_804721F4:;
    cpu->gpr[3] = cpu->gpr[5] + cpu->gpr[3];   /* add r3, r5, r3 */
label_804721F8:;
    ppc_fp_available_inline(cpu, 0x804721F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lfd f0,8(r1) */
label_804721FC:;
    ppc_fp_available_inline(cpu, 0x804721FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 0u, 2u);   /* fsubs f0, f0, f2 */
label_80472200:;
    ppc_fp_available_inline(cpu, 0x80472200);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 3u, 1u, 0u);   /* fsubs f3, f1, f0 */
label_80472204:;
    ppc_fp_available_inline(cpu, 0x80472204);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, true, 6u, false, 0x80472204u);   /* psq_l f1, 0(r3), 1, 6 */
label_80472208:;
    ppc_fp_available_inline(cpu, 0x80472208);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)2, true, 6u, false, 0x80472208u);   /* psq_l f2, 2(r3), 1, 6 */
label_8047220C:;
    ppc_fp_available_inline(cpu, 0x8047220C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-5824);   /* lfs f0,-5824(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80472210:;
    ppc_fp_available_inline(cpu, 0x80472210);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 0u, 3u);   /* fsubs f0, f0, f3 */
label_80472214:;
    ppc_fp_available_inline(cpu, 0x80472214);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 1u);   /* fmuls f0, f0, f1 */
label_80472218:;
    ppc_fp_available_inline(cpu, 0x80472218);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[2], cpu->fpr[3], cpu->fpr[0], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f2, f3, f0 */
label_8047221C:;
    goto label_80472330;   /* b 0x80472330 */
label_80472220:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read16(cpu, cpu->gpr[3] + (u32)(s32)6);   /* lhz r0,6(r3) */
label_80472224:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 8) & 0xFFFFFF00u;   /* rlwinm r0, r0, 8, 0, 23 */
label_80472228:;
    cpu->gpr[5] = cpu->gpr[0] | 0x00000007u;   /* ori r5, r0, 0x0007 */
label_8047222C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[5], 16) & 0xFFFF0000u;   /* rlwinm r0, r5, 16, 0, 15 */
label_80472230:;
    cpu->gpr[0] = cpu->gpr[5] | cpu->gpr[0];   /* or r0, r5, r0 */
label_80472234:;
    cpu->gqr[6] = cpu->gpr[0];   /* mtgqr6 */
label_80472238:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r7,8(r3) */
label_8047223C:;
    cpu->gpr[5] = mem_read16(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lhz r5,4(r3) */
label_80472240:;
    ppc_fp_available_inline(cpu, 0x80472240);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[7] + (u32)(s32)0, true, 5u, false, 0x80472240u);   /* psq_l f0, 0(r7), 1, 5 */
label_80472244:;
    ppc_fp_available_inline(cpu, 0x80472244);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_80472248:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_8047224C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80472258;   /* 4, 2, 0x80472258 */
label_80472250:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80472250);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[7] + (u32)(s32)2, true, 6u, false, 0x80472250u);   /* psq_l f1, 2(r7), 1, 6 */
label_80472254:;
    goto label_80472330;   /* b 0x80472330 */
label_80472258:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[5] + 4294967295u;   /* addi r0,r5,-1 */
label_8047225C:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 6);   /* mulli r0, r0, 6 */
label_80472260:;
    cpu->gpr[3] = cpu->gpr[7] + cpu->gpr[0];   /* add r3, r7, r0 */
label_80472264:;
    ppc_fp_available_inline(cpu, 0x80472264);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)0, true, 5u, false, 0x80472264u);   /* psq_l f0, 0(r3), 1, 5 */
label_80472268:;
    ppc_fp_available_inline(cpu, 0x80472268);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_8047226C:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_80472270:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8047227C;   /* 4, 2, 0x8047227C */
label_80472274:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80472274);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)2, true, 6u, false, 0x80472274u);   /* psq_l f1, 2(r3), 1, 6 */
label_80472278:;
    goto label_80472330;   /* b 0x80472330 */
label_8047227C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = (u32)(s32)(s16)mem_read16(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lha r3,0(r4) */
label_80472280:;
    cpu->gpr[0] = cpu->gpr[5] + 4294967294u;   /* addi r0,r5,-2 */
label_80472284:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r3, r0 */
label_80472288:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80472294;   /* 12, 1, 0x80472294 */
label_8047228C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80472290:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8047229C;   /* 4, 0, 0x8047229C */
label_80472294:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80472298:;
    mem_write16(cpu, cpu->gpr[4] + (u32)(s32)0, (u16)cpu->gpr[0]);   /* sth r0,0(r4) */
label_8047229C:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)(s32)(s16)mem_read16(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lha r0,0(r4) */
label_804722A0:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 6);   /* mulli r0, r0, 6 */
label_804722A4:;
    ppc_fp_available_inline(cpu, 0x804722A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[7] + cpu->gpr[0], true, 5u, true, 0x804722A4u);   /* psq_lx f0, r7, r0, 1, 5 */
label_804722A8:;
    ppc_fp_available_inline(cpu, 0x804722A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_804722AC:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_804722B8;   /* 4, 0, 0x804722B8 */
label_804722B0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_804722B4:;
    mem_write16(cpu, cpu->gpr[4] + (u32)(s32)0, (u16)cpu->gpr[0]);   /* sth r0,0(r4) */
label_804722B8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[5] + 4294967295u;   /* addi r0,r5,-1 */
label_804722BC:;
    goto label_804722CC;   /* b 0x804722CC */
label_804722C0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = (u32)(s32)(s16)mem_read16(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lha r3,0(r4) */
label_804722C4:;
    cpu->gpr[3] = cpu->gpr[3] + 1u;   /* addi r3,r3,1 */
label_804722C8:;
    mem_write16(cpu, cpu->gpr[4] + (u32)(s32)0, (u16)cpu->gpr[3]);   /* sth r3,0(r4) */
label_804722CC:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    cpu->gpr[6] = (u32)(s32)(s16)mem_read16(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lha r6,0(r4) */
label_804722D0:;
    cpu->gpr[5] = cpu->gpr[6] + 1u;   /* addi r5,r6,1 */
label_804722D4:;
    cpu->gpr[3] = (u32)((s32)cpu->gpr[5] * 6);   /* mulli r3, r5, 6 */
label_804722D8:;
    ppc_fp_available_inline(cpu, 0x804722D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[7] + cpu->gpr[3], true, 5u, true, 0x804722D8u);   /* psq_lx f0, r7, r3, 1, 5 */
label_804722DC:;
    ppc_fp_available_inline(cpu, 0x804722DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_804722E0:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_804722E4:;
    cpu->gpr[3] = cpu->cr;   /* mfcr r3 */
label_804722E8:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 3) & 0x00000001u;   /* rlwinm. r3, r3, 3, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[3]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_804722EC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_804722F8;   /* 12, 2, 0x804722F8 */
label_804722F0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r6, r0 */
label_804722F4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x804722C0u;   /* loop yield: hand the head back */
        goto label_804722C0;
    }   /* 12, 0, 0x804722C0 */
label_804722F8:;
    cpu->downcount -= 18u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)(s32)(s16)cpu->gpr[5];   /* extsh r0, r5 */
label_804722FC:;
    cpu->gpr[3] = (u32)((s32)cpu->gpr[6] * 6);   /* mulli r3, r6, 6 */
label_80472300:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 6);   /* mulli r0, r0, 6 */
label_80472304:;
    cpu->gpr[3] = cpu->gpr[7] + cpu->gpr[3];   /* add r3, r7, r3 */
label_80472308:;
    cpu->gpr[4] = cpu->gpr[7] + cpu->gpr[0];   /* add r4, r7, r0 */
label_8047230C:;
    ppc_fp_available_inline(cpu, 0x8047230C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)0, true, 5u, false, 0x8047230Cu);   /* psq_l f0, 0(r3), 1, 5 */
label_80472310:;
    ppc_fp_available_inline(cpu, 0x80472310);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)0, true, 5u, false, 0x80472310u);   /* psq_l f2, 0(r4), 1, 5 */
label_80472314:;
    cpu->gpr[5] = 0x80790000u;   /* lis r5,-32647 */
label_80472318:;
    ppc_fp_available_inline(cpu, 0x80472318);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 1u, 1u, 0u);   /* fsubs f1, f1, f0 */
label_8047231C:;
    cpu->gpr[3] = cpu->gpr[3] + 2u;   /* addi r3,r3,2 */
label_80472320:;
    ppc_fp_available_inline(cpu, 0x80472320);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 2u, 2u, 0u);   /* fsubs f2, f2, f0 */
label_80472324:;
    cpu->gpr[4] = cpu->gpr[4] + 2u;   /* addi r4,r4,2 */
label_80472328:;
    cpu->gpr[5] = cpu->gpr[5] + 4294966256u;   /* addi r5,r5,-1040 */
label_8047232C:;
    cpu->lr = 0x80472330u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x80471FD0u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x80471FD0u, &tls_cyc);   /* in-block call 0x80471FD0 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED: hand it over */ }
    if (tls_native_call_continuation(cpu, 0x80472330u))
        return 0x80472330u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80472330:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
label_80472334:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80472338:;
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
label_8047233C:;
    return cpu->lr;   /* blr */
}
