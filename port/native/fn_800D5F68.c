/* Port of fn_800D5F68 (0x800D5F68, game_depth.c) - 24 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 2 pieces are REFUSED rather than approximated. A piece that contains a branch is emitted as a
 * REGION (5c.46 AP-DH): the whole instruction set every path reaches, rendered as C control flow,
 * with each exit the body's own hand-over - so one row covers a piece that can end at any one of
 * several calls, or at a call on one path and its own return on another.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x800D5F68  tls_native_fn_800D5F68  pc  none  0x80695EA8	0x800D5F9C   # piece 0
// PORT-ROW: 0x800D612C  tls_native_fn_800D612C  pc  none   # piece 2 (returns cpu->lr)
// PORT-ROW: 0x800D61C4  tls_native_fn_800D61C4  pc  none  0x805F98D0	0x800D61E8   # piece 3
// PORT-ROW: 0x800D61E8  tls_native_fn_800D61E8  pc  none  0x805F99B0	0x800D61F8   # piece 4
// PORT-ROW: 0x800D61F8  tls_native_fn_800D61F8  pc  none  0x805F89F0	0x800D62A4   # piece 5
// PORT-ROW: 0x800D62A4  tls_native_fn_800D62A4  pc  none  0x805F89F0	0x800D62B4   # piece 6
// PORT-ROW: 0x800D62B4  tls_native_fn_800D62B4  pc  none   # piece 7 (returns cpu->lr)
// PORT-ROW: 0x800D62FC  tls_native_fn_800D62FC  pc  none  0x800C2448	0x800D639C   # piece 8
// PORT-ROW: 0x800D639C  tls_native_fn_800D639C  pc  none   # piece 9 (returns cpu->lr)
// PORT-ROW: 0x800D6430  tls_native_fn_800D6430  pc  none   # piece 10 (returns cpu->lr)
// PORT-ROW: 0x800D64A4  tls_native_fn_800D64A4  pc  none   # piece 11 (returns cpu->lr)
// PORT-ROW: 0x800D6534  tls_native_fn_800D6534  pc  none  0x805F98D0	0x800D6540   # piece 12
// PORT-ROW: 0x800D6540  tls_native_fn_800D6540  pc  none  0x805F99B0	0x800D6550   # piece 13
// PORT-ROW: 0x800D6550  tls_native_fn_800D6550  pc  none  0x805F98D0	0x800D655C   # piece 14
// PORT-ROW: 0x800D655C  tls_native_fn_800D655C  pc  none  0x805F89F0	0x800D65D0   # piece 15
// PORT-ROW: 0x800D65D0  tls_native_fn_800D65D0  pc  none  0x805F89F0	0x800D65E0   # piece 16
// PORT-ROW: 0x800D65E0  tls_native_fn_800D65E0  pc  none   # piece 17 (returns cpu->lr)
// PORT-ROW: 0x800D664C  tls_native_fn_800D664C  pc  none  0x80695420	0x800D6664   # piece 18
// PORT-ROW: 0x800D6710  tls_native_fn_800D6710  pc  none  yield:0x800D5D00,yield:0x800D5E18   # piece 20 (returns cpu->lr)
// PORT-ROW: 0x800D6724  tls_native_fn_800D6724  pc  none  yield:0x800D5D00,yield:0x800D5E18   # piece 21 (returns cpu->lr)
// PORT-ROW: 0x800D6738  tls_native_fn_800D6738  pc  none  yield:0x800D5D00,yield:0x800D5E18   # piece 22 (returns cpu->lr)
// PORT-ROW: 0x800D681C  tls_native_fn_800D681C  pc  none  0x805F89F0	0x800D682C   # piece 23
// PORT-ROW: 0x800D682C  tls_native_fn_800D682C  pc  none  0x80695EF4	0x800D6888   # piece 24
// PORT-ROW: 0x800D6888  tls_native_fn_800D6888  pc  none  ret:1172   # piece 25 (returns the caller's lr from r1+1172 - 4 columns?)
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

u32 tls_native_fn_800D5F68(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-1168; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -1168(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)1172, cpu->gpr[0]);   /* stw r0,1172(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 1104u;   /* addi r11,r1,1104 */
    ppc_fp_available_inline(cpu, 0x800D5F78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1152, cpu->fpr[31]);   /* stfd f31,1152(r1) */
    ppc_fp_available_inline(cpu, 0x800D5F7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)1160, false, 0u, false, 0x800D5F7Cu);   /* psq_st f31, 1160(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800D5F80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1136, cpu->fpr[30]);   /* stfd f30,1136(r1) */
    ppc_fp_available_inline(cpu, 0x800D5F84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)1144, false, 0u, false, 0x800D5F84u);   /* psq_st f30, 1144(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800D5F88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1120, cpu->fpr[29]);   /* stfd f29,1120(r1) */
    ppc_fp_available_inline(cpu, 0x800D5F8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)1128, false, 0u, false, 0x800D5F8Cu);   /* psq_st f29, 1128(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800D5F90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1104, cpu->fpr[28]);   /* stfd f28,1104(r1) */
    ppc_fp_available_inline(cpu, 0x800D5F94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)1112, false, 0u, false, 0x800D5F94u);   /* psq_st f28, 1112(r1), 0, 0 */
    cpu->lr = 0x800D5F9Cu;
    return 0x80695EA8u;
}

u32 tls_native_fn_800D612C(CPUState* cpu) {
    goto label_800D612C;   /* the region is a graph: enter at the row's pc */
label_800D612C:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)28);   /* lfs f2,28(r3) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800D6130:;
    cpu->gpr[4] = cpu->gpr[1] + 200u;   /* addi r4,r1,200 */
label_800D6134:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)20, false, 0u, false, 0x800D6134u);   /* psq_l f1, 20(r3), 0, 0 */
label_800D6138:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x800D6138u);   /* psq_st f1, 0(r4), 0, 0 */
label_800D613C:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29604);   /* lfs f0,-29604(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800D6140:;
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)200);   /* lfs f7,200(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_800D6144:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)208, (f32)cpu->fpr[2]);   /* stfs f2,208(r1) */
label_800D6148:;
    cpu->fpr[7] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[7]) & 0x7FFFFFFFFFFFFFFFull);   /* fabs f7, f7 */
label_800D614C:;
    ppc_frsp(cpu, 7u, 7u);   /* frsp f7, f7 */
label_800D6150:;
    ppc_fcmp(cpu, 0u, cpu->fpr[7], cpu->fpr[0], true);   /* fcmpo cr0, f7, f0 */
label_800D6154:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800D61A0;   /* 4, 0, 0x800D61A0 */
label_800D6158:;
    ppc_frsp(cpu, 7u, 2u);   /* frsp f7, f2 */
label_800D615C:;
    cpu->fpr[7] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[7]) & 0x7FFFFFFFFFFFFFFFull);   /* fabs f7, f7 */
label_800D6160:;
    ppc_frsp(cpu, 7u, 7u);   /* frsp f7, f7 */
label_800D6164:;
    ppc_fcmp(cpu, 0u, cpu->fpr[7], cpu->fpr[0], true);   /* fcmpo cr0, f7, f0 */
label_800D6168:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800D61A0;   /* 4, 0, 0x800D61A0 */
label_800D616C:;
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29632);   /* lfs f7,-29632(r2) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_800D6170:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)204);   /* lfs f0,204(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800D6174:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)192, (f32)cpu->fpr[7]);   /* stfs f7,192(r1) */
label_800D6178:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[7], true);   /* fcmpo cr0, f0, f7 */
label_800D617C:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)188, (f32)cpu->fpr[7]);   /* stfs f7,188(r1) */
label_800D6180:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800D6184:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800D6194;   /* 4, 2, 0x800D6194 */
label_800D6188:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29612);   /* lfs f0,-29612(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800D618C:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)196, (f32)cpu->fpr[0]);   /* stfs f0,196(r1) */
label_800D6190:;
    goto label_800D61B4;   /* b 0x800D61B4 */
label_800D6194:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29620);   /* lfs f0,-29620(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800D6198:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)196, (f32)cpu->fpr[0]);   /* stfs f0,196(r1) */
label_800D619C:;
    goto label_800D61B4;   /* b 0x800D61B4 */
label_800D61A0:;
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29632);   /* lfs f7,-29632(r2) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_800D61A4:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29620);   /* lfs f0,-29620(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800D61A8:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)196, (f32)cpu->fpr[7]);   /* stfs f7,196(r1) */
label_800D61AC:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)188, (f32)cpu->fpr[7]);   /* stfs f7,188(r1) */
label_800D61B0:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)192, (f32)cpu->fpr[0]);   /* stfs f0,192(r1) */
label_800D61B4:;
    cpu->gpr[3] = cpu->gpr[1] + 200u;   /* addi r3,r1,200 */
label_800D61B8:;
    cpu->gpr[4] = cpu->gpr[1] + 188u;   /* addi r4,r1,188 */
label_800D61BC:;
    cpu->gpr[5] = cpu->gpr[1] + 68u;   /* addi r5,r1,68 */
label_800D61C0:;
    cpu->lr = 0x800D61C4u;   /* continuation of the call at 800D61C0 */
    return 0x805F99B0u;
}

u32 tls_native_fn_800D61C4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 68u;   /* addi r3,r1,68 */
    cpu->gpr[30] = cpu->gpr[1] + 176u;   /* addi r30,r1,176 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800D61CCu);   /* psq_l f1, 0(r3), 0, 0 */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)76);   /* lfs f2,76(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x800D61DCu);   /* psq_st f1, 0(r30), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)184, (f32)cpu->fpr[2]);   /* stfs f2,184(r1) */
    cpu->lr = 0x800D61E8u;
    return 0x805F98D0u;
}

u32 tls_native_fn_800D61E8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->gpr[4] = cpu->gpr[1] + 200u;   /* addi r4,r1,200 */
    cpu->gpr[5] = cpu->gpr[1] + 56u;   /* addi r5,r1,56 */
    cpu->lr = 0x800D61F8u;
    return 0x805F99B0u;
}

u32 tls_native_fn_800D61F8(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)208);   /* lfs f0,208(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 56u;   /* addi r4,r1,56 */
    cpu->fpr[30] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29632);   /* lfs f30,-29632(r2) */
    cpu->ps1[30] = cpu->fpr[30];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 164u;   /* addi r3,r1,164 */
    cpu->fpr[31] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[0]) ^ 0x8000000000000000ull);   /* fneg f31, f0 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)204);   /* lfs f7,204(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)200);   /* lfs f0,200(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[1] + 408u;   /* addi r5,r1,408 */
    cpu->fpr[29] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[7]) ^ 0x8000000000000000ull);   /* fneg f29, f7 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x800D621Cu);   /* psq_l f1, 0(r4), 0, 0 */
    cpu->fpr[28] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[0]) ^ 0x8000000000000000ull);   /* fneg f28, f0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800D6224u);   /* psq_st f1, 0(r3), 0, 0 */
    ppc_frsp(cpu, 7u, 29u);   /* frsp f7, f29 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lfs f2,64(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    ppc_frsp(cpu, 0u, 31u);   /* frsp f0, f31 */
    cpu->fpr[13] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)176);   /* lfs f13,176(r1) */
    cpu->ps1[13] = cpu->fpr[13];   /* lfs writes the paired-single half too */
    ppc_frsp(cpu, 8u, 28u);   /* frsp f8, f28 */
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)180);   /* lfs f12,180(r1) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)184);   /* lfs f11,184(r1) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 840u;   /* addi r3,r1,840 */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)164);   /* lfs f10,164(r1) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 888u;   /* addi r4,r1,888 */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)168);   /* lfs f9,168(r1) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)172, (f32)cpu->fpr[2]);   /* stfs f2,172(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)884, (f32)cpu->fpr[30]);   /* stfs f30,884(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)868, (f32)cpu->fpr[30]);   /* stfs f30,868(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)852, (f32)cpu->fpr[30]);   /* stfs f30,852(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)840, (f32)cpu->fpr[13]);   /* stfs f13,840(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)844, (f32)cpu->fpr[12]);   /* stfs f12,844(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)848, (f32)cpu->fpr[11]);   /* stfs f11,848(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)856, (f32)cpu->fpr[10]);   /* stfs f10,856(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)860, (f32)cpu->fpr[9]);   /* stfs f9,860(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)864, (f32)cpu->fpr[2]);   /* stfs f2,864(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[28]);   /* stfs f28,44(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[29]);   /* stfs f29,48(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[31]);   /* stfs f31,52(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)872, (f32)cpu->fpr[8]);   /* stfs f8,872(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)876, (f32)cpu->fpr[7]);   /* stfs f7,876(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)880, (f32)cpu->fpr[0]);   /* stfs f0,880(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)900, (f32)cpu->fpr[30]);   /* stfs f30,900(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)916, (f32)cpu->fpr[30]);   /* stfs f30,916(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)932, (f32)cpu->fpr[30]);   /* stfs f30,932(r1) */
    cpu->lr = 0x800D62A4u;
    return 0x805F89F0u;
}

u32 tls_native_fn_800D62A4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 984u;   /* addi r3,r1,984 */
    cpu->gpr[4] = cpu->gpr[1] + 408u;   /* addi r4,r1,408 */
    cpu->gpr[5] = cpu->gpr[1] + 456u;   /* addi r5,r1,456 */
    cpu->lr = 0x800D62B4u;
    return 0x805F89F0u;
}

u32 tls_native_fn_800D62B4(CPUState* cpu) {
    goto label_800D62B4;   /* the region is a graph: enter at the row's pc */
label_800D62B4:;
    cpu->gpr[3] = cpu->gpr[1] + 456u;   /* addi r3,r1,456 */
label_800D62B8:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800D62B8u);   /* psq_l f1, 0(r3), 0, 0 */
label_800D62BC:;
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x800D62BCu);   /* psq_l f2, 8(r3), 0, 0 */
label_800D62C0:;
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x800D62C0u);   /* psq_l f3, 16(r3), 0, 0 */
label_800D62C4:;
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x800D62C4u);   /* psq_l f4, 24(r3), 0, 0 */
label_800D62C8:;
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x800D62C8u);   /* psq_l f5, 32(r3), 0, 0 */
label_800D62CC:;
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x800D62CCu);   /* psq_l f6, 40(r3), 0, 0 */
label_800D62D0:;
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[31] + (u32)(s32)40, false, 0u, false, 0x800D62D0u);   /* psq_st f6, 40(r31), 0, 0 */
label_800D62D4:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)0, false, 0u, false, 0x800D62D4u);   /* psq_st f1, 0(r31), 0, 0 */
label_800D62D8:;
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[31] + (u32)(s32)8, false, 0u, false, 0x800D62D8u);   /* psq_st f2, 8(r31), 0, 0 */
label_800D62DC:;
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[31] + (u32)(s32)16, false, 0u, false, 0x800D62DCu);   /* psq_st f3, 16(r31), 0, 0 */
label_800D62E0:;
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[31] + (u32)(s32)24, false, 0u, false, 0x800D62E0u);   /* psq_st f4, 24(r31), 0, 0 */
label_800D62E4:;
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[31] + (u32)(s32)32, false, 0u, false, 0x800D62E4u);   /* psq_st f5, 32(r31), 0, 0 */
label_800D62E8:;
    goto label_800D6860;   /* b 0x800D6860 */
label_800D6860:;
    cpu->gpr[11] = cpu->gpr[1] + 1104u;   /* addi r11,r1,1104 */
label_800D6864:;
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)1160, false, 0u, false, 0x800D6864u);   /* psq_l f31, 1160(r1), 0, 0 */
label_800D6868:;
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)1152);   /* lfd f31,1152(r1) */
label_800D686C:;
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)1144, false, 0u, false, 0x800D686Cu);   /* psq_l f30, 1144(r1), 0, 0 */
label_800D6870:;
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)1136);   /* lfd f30,1136(r1) */
label_800D6874:;
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)1128, false, 0u, false, 0x800D6874u);   /* psq_l f29, 1128(r1), 0, 0 */
label_800D6878:;
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)1120);   /* lfd f29,1120(r1) */
label_800D687C:;
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)1112, false, 0u, false, 0x800D687Cu);   /* psq_l f28, 1112(r1), 0, 0 */
label_800D6880:;
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)1104);   /* lfd f28,1104(r1) */
label_800D6884:;
    cpu->lr = 0x800D6888u;   /* continuation of the call at 800D6884 */
    return 0x80695EF4u;
}

u32 tls_native_fn_800D62FC(CPUState* cpu) {
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29628);   /* lfs f9,-29628(r2) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[1] + 744u;   /* addi r5,r1,744 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29624);   /* lfs f8,-29624(r2) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    cpu->gpr[6] = cpu->gpr[1] + 696u;   /* addi r6,r1,696 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29632);   /* lfs f7,-29632(r2) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29620);   /* lfs f0,-29620(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)792, (f32)cpu->fpr[9]);   /* stfs f9,792(r1) */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)804, (f32)cpu->fpr[9]);   /* stfs f9,804(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)812, (f32)cpu->fpr[8]);   /* stfs f8,812(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)820, (f32)cpu->fpr[9]);   /* stfs f9,820(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)832, (f32)cpu->fpr[7]);   /* stfs f7,832(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)836, (f32)cpu->fpr[0]);   /* stfs f0,836(r1) */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)348, false, 0u, false, 0x800D6334u);   /* psq_l f1, 348(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)356, false, 0u, false, 0x800D6338u);   /* psq_l f2, 356(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)364, false, 0u, false, 0x800D633Cu);   /* psq_l f3, 364(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)372, false, 0u, false, 0x800D6340u);   /* psq_l f4, 372(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)380, false, 0u, false, 0x800D6344u);   /* psq_l f5, 380(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)388, false, 0u, false, 0x800D6348u);   /* psq_l f6, 388(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x800D634Cu);   /* psq_st f1, 0(r5), 0, 0 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)468, false, 0u, false, 0x800D6350u);   /* psq_l f1, 468(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[5] + (u32)(s32)8, false, 0u, false, 0x800D6354u);   /* psq_st f2, 8(r5), 0, 0 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)476, false, 0u, false, 0x800D6358u);   /* psq_l f2, 476(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[5] + (u32)(s32)16, false, 0u, false, 0x800D635Cu);   /* psq_st f3, 16(r5), 0, 0 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)484, false, 0u, false, 0x800D6360u);   /* psq_l f3, 484(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[5] + (u32)(s32)24, false, 0u, false, 0x800D6364u);   /* psq_st f4, 24(r5), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)492, false, 0u, false, 0x800D6368u);   /* psq_l f4, 492(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[5] + (u32)(s32)32, false, 0u, false, 0x800D636Cu);   /* psq_st f5, 32(r5), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)500, false, 0u, false, 0x800D6370u);   /* psq_l f5, 500(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[5] + (u32)(s32)40, false, 0u, false, 0x800D6374u);   /* psq_st f6, 40(r5), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)508, false, 0u, false, 0x800D6378u);   /* psq_l f6, 508(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[6] + (u32)(s32)40, false, 0u, false, 0x800D637Cu);   /* psq_st f6, 40(r6), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x800D6380u);   /* psq_st f1, 0(r6), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[6] + (u32)(s32)8, false, 0u, false, 0x800D6384u);   /* psq_st f2, 8(r6), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[6] + (u32)(s32)16, false, 0u, false, 0x800D6388u);   /* psq_st f3, 16(r6), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[6] + (u32)(s32)24, false, 0u, false, 0x800D638Cu);   /* psq_st f4, 24(r6), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[6] + (u32)(s32)32, false, 0u, false, 0x800D6390u);   /* psq_st f5, 32(r6), 0, 0 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)764);   /* lwz r3,764(r3) */
    cpu->lr = 0x800D639Cu;
    return 0x800C2448u;
}

u32 tls_native_fn_800D639C(CPUState* cpu) {
    goto label_800D639C;   /* the region is a graph: enter at the row's pc */
label_800D639C:;
    cpu->gpr[4] = cpu->gpr[1] + 152u;   /* addi r4,r1,152 */
label_800D63A0:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)20, false, 0u, false, 0x800D63A0u);   /* psq_l f1, 20(r3), 0, 0 */
label_800D63A4:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x800D63A4u);   /* psq_st f1, 0(r4), 0, 0 */
label_800D63A8:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)28);   /* lfs f2,28(r3) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800D63AC:;
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29632);   /* lfs f7,-29632(r2) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_800D63B0:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)152);   /* lfs f0,152(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800D63B4:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)160, (f32)cpu->fpr[2]);   /* stfs f2,160(r1) */
label_800D63B8:;
    ppc_fcmp(cpu, 0u, cpu->fpr[7], cpu->fpr[0], false);   /* fcmpu cr0, f7, f0 */
label_800D63BC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800D63E0;   /* 4, 2, 0x800D63E0 */
label_800D63C0:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)156);   /* lfs f0,156(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800D63C4:;
    ppc_fcmp(cpu, 0u, cpu->fpr[7], cpu->fpr[0], false);   /* fcmpu cr0, f7, f0 */
label_800D63C8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800D63E0;   /* 4, 2, 0x800D63E0 */
label_800D63CC:;
    ppc_frsp(cpu, 0u, 2u);   /* frsp f0, f2 */
label_800D63D0:;
    ppc_fcmp(cpu, 0u, cpu->fpr[7], cpu->fpr[0], false);   /* fcmpu cr0, f7, f0 */
label_800D63D4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800D63E0;   /* 4, 2, 0x800D63E0 */
label_800D63D8:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29612);   /* lfs f0,-29612(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800D63DC:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)156, (f32)cpu->fpr[0]);   /* stfs f0,156(r1) */
label_800D63E0:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r5,-26380(r13) */
label_800D63E4:;
    cpu->gpr[3] = cpu->gpr[1] + 140u;   /* addi r3,r1,140 */
label_800D63E8:;
    cpu->gpr[6] = cpu->gpr[1] + 8u;   /* addi r6,r1,8 */
label_800D63EC:;
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)288);   /* lfs f7,288(r5) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_800D63F0:;
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
label_800D63F4:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)276);   /* lfs f0,276(r5) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800D63F8:;
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)284);   /* lfs f9,284(r5) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
label_800D63FC:;
    ppc_fsubs(cpu, 2u, 7u, 0u);   /* fsubs f2, f7, f0 */
label_800D6400:;
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)272);   /* lfs f8,272(r5) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
label_800D6404:;
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)280);   /* lfs f7,280(r5) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_800D6408:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)268);   /* lfs f0,268(r5) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800D640C:;
    ppc_fsubs(cpu, 8u, 9u, 8u);   /* fsubs f8, f9, f8 */
label_800D6410:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[2]);   /* stfs f2,16(r1) */
label_800D6414:;
    ppc_fsubs(cpu, 0u, 7u, 0u);   /* fsubs f0, f7, f0 */
label_800D6418:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)12, (f32)cpu->fpr[8]);   /* stfs f8,12(r1) */
label_800D641C:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)8, (f32)cpu->fpr[0]);   /* stfs f0,8(r1) */
label_800D6420:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x800D6420u);   /* psq_l f1, 0(r6), 0, 0 */
label_800D6424:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800D6424u);   /* psq_st f1, 0(r3), 0, 0 */
label_800D6428:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)148, (f32)cpu->fpr[2]);   /* stfs f2,148(r1) */
label_800D642C:;
    cpu->lr = 0x800D6430u;   /* continuation of the call at 800D642C */
    return 0x805F98D0u;
}

u32 tls_native_fn_800D6430(CPUState* cpu) {
    goto label_800D6430;   /* the region is a graph: enter at the row's pc */
label_800D6430:;
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)152);   /* lfs f7,152(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_800D6434:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lfs f0,140(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800D6438:;
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)160);   /* lfs f8,160(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
label_800D643C:;
    ppc_fadds(cpu, 10u, 7u, 0u);   /* fadds f10, f7, f0 */
label_800D6440:;
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)148);   /* lfs f7,148(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_800D6444:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29632);   /* lfs f0,-29632(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800D6448:;
    ppc_fadds(cpu, 9u, 8u, 7u);   /* fadds f9, f8, f7 */
label_800D644C:;
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)156);   /* lfs f8,156(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
label_800D6450:;
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lfs f7,144(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_800D6454:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[10], false);   /* fcmpu cr0, f0, f10 */
label_800D6458:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)128, (f32)cpu->fpr[10]);   /* stfs f10,128(r1) */
label_800D645C:;
    ppc_fadds(cpu, 7u, 8u, 7u);   /* fadds f7, f8, f7 */
label_800D6460:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)136, (f32)cpu->fpr[9]);   /* stfs f9,136(r1) */
label_800D6464:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)132, (f32)cpu->fpr[7]);   /* stfs f7,132(r1) */
label_800D6468:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800D6484;   /* 4, 2, 0x800D6484 */
label_800D646C:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[7], false);   /* fcmpu cr0, f0, f7 */
label_800D6470:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800D6484;   /* 4, 2, 0x800D6484 */
label_800D6474:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[9], false);   /* fcmpu cr0, f0, f9 */
label_800D6478:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800D6484;   /* 4, 2, 0x800D6484 */
label_800D647C:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29612);   /* lfs f0,-29612(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800D6480:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)136, (f32)cpu->fpr[0]);   /* stfs f0,136(r1) */
label_800D6484:;
    cpu->gpr[4] = cpu->gpr[1] + 128u;   /* addi r4,r1,128 */
label_800D6488:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)136);   /* lfs f2,136(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800D648C:;
    cpu->gpr[3] = cpu->gpr[1] + 116u;   /* addi r3,r1,116 */
label_800D6490:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x800D6490u);   /* psq_l f1, 0(r4), 0, 0 */
label_800D6494:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800D6494u);   /* psq_st f1, 0(r3), 0, 0 */
label_800D6498:;
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
label_800D649C:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)124, (f32)cpu->fpr[2]);   /* stfs f2,124(r1) */
label_800D64A0:;
    cpu->lr = 0x800D64A4u;   /* continuation of the call at 800D64A0 */
    return 0x805F98D0u;
}

u32 tls_native_fn_800D64A4(CPUState* cpu) {
    goto label_800D64A4;   /* the region is a graph: enter at the row's pc */
label_800D64A4:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lfs f0,128(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800D64A8:;
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29632);   /* lfs f8,-29632(r2) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
label_800D64AC:;
    cpu->fpr[9] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[0]) & 0x7FFFFFFFFFFFFFFFull);   /* fabs f9, f0 */
label_800D64B0:;
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29620);   /* lfs f7,-29620(r2) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_800D64B4:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29604);   /* lfs f0,-29604(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800D64B8:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)104, (f32)cpu->fpr[8]);   /* stfs f8,104(r1) */
label_800D64BC:;
    ppc_frsp(cpu, 9u, 9u);   /* frsp f9, f9 */
label_800D64C0:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)108, (f32)cpu->fpr[7]);   /* stfs f7,108(r1) */
label_800D64C4:;
    ppc_fcmp(cpu, 0u, cpu->fpr[9], cpu->fpr[0], true);   /* fcmpo cr0, f9, f0 */
label_800D64C8:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)112, (f32)cpu->fpr[8]);   /* stfs f8,112(r1) */
label_800D64CC:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800D6510;   /* 4, 0, 0x800D6510 */
label_800D64D0:;
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)136);   /* lfs f9,136(r1) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
label_800D64D4:;
    cpu->fpr[9] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[9]) & 0x7FFFFFFFFFFFFFFFull);   /* fabs f9, f9 */
label_800D64D8:;
    ppc_frsp(cpu, 9u, 9u);   /* frsp f9, f9 */
label_800D64DC:;
    ppc_fcmp(cpu, 0u, cpu->fpr[9], cpu->fpr[0], true);   /* fcmpo cr0, f9, f0 */
label_800D64E0:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800D6510;   /* 4, 0, 0x800D6510 */
label_800D64E4:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lfs f0,132(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800D64E8:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)108, (f32)cpu->fpr[8]);   /* stfs f8,108(r1) */
label_800D64EC:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[8], true);   /* fcmpo cr0, f0, f8 */
label_800D64F0:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)104, (f32)cpu->fpr[8]);   /* stfs f8,104(r1) */
label_800D64F4:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800D64F8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800D6508;   /* 4, 2, 0x800D6508 */
label_800D64FC:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29612);   /* lfs f0,-29612(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800D6500:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)112, (f32)cpu->fpr[0]);   /* stfs f0,112(r1) */
label_800D6504:;
    goto label_800D6524;   /* b 0x800D6524 */
label_800D6508:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)112, (f32)cpu->fpr[7]);   /* stfs f7,112(r1) */
label_800D650C:;
    goto label_800D6524;   /* b 0x800D6524 */
label_800D6510:;
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29632);   /* lfs f7,-29632(r2) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_800D6514:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29620);   /* lfs f0,-29620(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800D6518:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)112, (f32)cpu->fpr[7]);   /* stfs f7,112(r1) */
label_800D651C:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)104, (f32)cpu->fpr[7]);   /* stfs f7,104(r1) */
label_800D6520:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)108, (f32)cpu->fpr[0]);   /* stfs f0,108(r1) */
label_800D6524:;
    cpu->gpr[3] = cpu->gpr[1] + 116u;   /* addi r3,r1,116 */
label_800D6528:;
    cpu->gpr[4] = cpu->gpr[1] + 104u;   /* addi r4,r1,104 */
label_800D652C:;
    cpu->gpr[5] = cpu->gpr[1] + 92u;   /* addi r5,r1,92 */
label_800D6530:;
    cpu->lr = 0x800D6534u;   /* continuation of the call at 800D6530 */
    return 0x805F99B0u;
}

u32 tls_native_fn_800D6534(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 92u;   /* addi r3,r1,92 */
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
    cpu->lr = 0x800D6540u;
    return 0x805F98D0u;
}

u32 tls_native_fn_800D6540(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 92u;   /* addi r3,r1,92 */
    cpu->gpr[4] = cpu->gpr[1] + 116u;   /* addi r4,r1,116 */
    cpu->gpr[5] = cpu->gpr[1] + 80u;   /* addi r5,r1,80 */
    cpu->lr = 0x800D6550u;
    return 0x805F99B0u;
}

u32 tls_native_fn_800D6550(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 80u;   /* addi r3,r1,80 */
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
    cpu->lr = 0x800D655Cu;
    return 0x805F98D0u;
}

u32 tls_native_fn_800D655C(CPUState* cpu) {
    cpu->fpr[30] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29632);   /* lfs f30,-29632(r2) */
    cpu->ps1[30] = cpu->fpr[30];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 648u;   /* addi r3,r1,648 */
    cpu->fpr[31] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)92);   /* lfs f31,92(r1) */
    cpu->ps1[31] = cpu->fpr[31];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 696u;   /* addi r4,r1,696 */
    cpu->fpr[13] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfs f13,96(r1) */
    cpu->ps1[13] = cpu->fpr[13];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[1] + 312u;   /* addi r5,r1,312 */
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)100);   /* lfs f12,100(r1) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)80);   /* lfs f11,80(r1) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lfs f10,84(r1) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)88);   /* lfs f9,88(r1) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lfs f8,116(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lfs f7,120(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lfs f0,124(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)692, (f32)cpu->fpr[30]);   /* stfs f30,692(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)676, (f32)cpu->fpr[30]);   /* stfs f30,676(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)660, (f32)cpu->fpr[30]);   /* stfs f30,660(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)648, (f32)cpu->fpr[31]);   /* stfs f31,648(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)652, (f32)cpu->fpr[13]);   /* stfs f13,652(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)656, (f32)cpu->fpr[12]);   /* stfs f12,656(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)664, (f32)cpu->fpr[11]);   /* stfs f11,664(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)668, (f32)cpu->fpr[10]);   /* stfs f10,668(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)672, (f32)cpu->fpr[9]);   /* stfs f9,672(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)680, (f32)cpu->fpr[8]);   /* stfs f8,680(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)684, (f32)cpu->fpr[7]);   /* stfs f7,684(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)688, (f32)cpu->fpr[0]);   /* stfs f0,688(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)708, (f32)cpu->fpr[30]);   /* stfs f30,708(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)724, (f32)cpu->fpr[30]);   /* stfs f30,724(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)740, (f32)cpu->fpr[30]);   /* stfs f30,740(r1) */
    cpu->lr = 0x800D65D0u;
    return 0x805F89F0u;
}

u32 tls_native_fn_800D65D0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 792u;   /* addi r3,r1,792 */
    cpu->gpr[4] = cpu->gpr[1] + 312u;   /* addi r4,r1,312 */
    cpu->gpr[5] = cpu->gpr[1] + 360u;   /* addi r5,r1,360 */
    cpu->lr = 0x800D65E0u;
    return 0x805F89F0u;
}

u32 tls_native_fn_800D65E0(CPUState* cpu) {
    goto label_800D65E0;   /* the region is a graph: enter at the row's pc */
label_800D65E0:;
    cpu->gpr[3] = cpu->gpr[1] + 360u;   /* addi r3,r1,360 */
label_800D65E4:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800D65E4u);   /* psq_l f1, 0(r3), 0, 0 */
label_800D65E8:;
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x800D65E8u);   /* psq_l f2, 8(r3), 0, 0 */
label_800D65EC:;
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x800D65ECu);   /* psq_l f3, 16(r3), 0, 0 */
label_800D65F0:;
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x800D65F0u);   /* psq_l f4, 24(r3), 0, 0 */
label_800D65F4:;
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x800D65F4u);   /* psq_l f5, 32(r3), 0, 0 */
label_800D65F8:;
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x800D65F8u);   /* psq_l f6, 40(r3), 0, 0 */
label_800D65FC:;
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[31] + (u32)(s32)40, false, 0u, false, 0x800D65FCu);   /* psq_st f6, 40(r31), 0, 0 */
label_800D6600:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)0, false, 0u, false, 0x800D6600u);   /* psq_st f1, 0(r31), 0, 0 */
label_800D6604:;
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[31] + (u32)(s32)8, false, 0u, false, 0x800D6604u);   /* psq_st f2, 8(r31), 0, 0 */
label_800D6608:;
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[31] + (u32)(s32)16, false, 0u, false, 0x800D6608u);   /* psq_st f3, 16(r31), 0, 0 */
label_800D660C:;
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[31] + (u32)(s32)24, false, 0u, false, 0x800D660Cu);   /* psq_st f4, 24(r31), 0, 0 */
label_800D6610:;
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[31] + (u32)(s32)32, false, 0u, false, 0x800D6610u);   /* psq_st f5, 32(r31), 0, 0 */
label_800D6614:;
    goto label_800D6860;   /* b 0x800D6860 */
label_800D6860:;
    cpu->gpr[11] = cpu->gpr[1] + 1104u;   /* addi r11,r1,1104 */
label_800D6864:;
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)1160, false, 0u, false, 0x800D6864u);   /* psq_l f31, 1160(r1), 0, 0 */
label_800D6868:;
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)1152);   /* lfd f31,1152(r1) */
label_800D686C:;
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)1144, false, 0u, false, 0x800D686Cu);   /* psq_l f30, 1144(r1), 0, 0 */
label_800D6870:;
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)1136);   /* lfd f30,1136(r1) */
label_800D6874:;
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)1128, false, 0u, false, 0x800D6874u);   /* psq_l f29, 1128(r1), 0, 0 */
label_800D6878:;
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)1120);   /* lfd f29,1120(r1) */
label_800D687C:;
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)1112, false, 0u, false, 0x800D687Cu);   /* psq_l f28, 1112(r1), 0, 0 */
label_800D6880:;
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)1104);   /* lfd f28,1104(r1) */
label_800D6884:;
    cpu->lr = 0x800D6888u;   /* continuation of the call at 800D6884 */
    return 0x80695EF4u;
}

u32 tls_native_fn_800D664C(CPUState* cpu) {
    cpu->gpr[4] = 0x80050000u;   /* lis r4,-32763 */
    cpu->gpr[5] = 0x807C0000u;   /* lis r5,-32644 */
    cpu->gpr[3] = cpu->gpr[30] + 30196u;   /* addi r3,r30,30196 */
    cpu->gpr[4] = cpu->gpr[4] + 4294947640u;   /* addi r4,r4,-19656 */
    cpu->gpr[5] = cpu->gpr[5] + 30184u;   /* addi r5,r5,30184 */
    cpu->lr = 0x800D6664u;
    return 0x80695420u;
}

u32 tls_native_fn_800D6710(CPUState* cpu) {
    goto label_800D6710;   /* the region is a graph: enter at the row's pc */
label_800D5D00:;
    cpu->downcount -= 27u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-112; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -112(r1) */
label_800D5D04:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800D5D08:;
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29628);   /* lfs f7,-29628(r2) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_800D5D0C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)116, cpu->gpr[0]);   /* stw r0,116(r1) */
label_800D5D10:;
    ppc_fmuls(cpu, 1u, 7u, 1u);   /* fmuls f1, f7, f1 */
label_800D5D14:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29616);   /* lfs f0,-29616(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800D5D18:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->fpr[31]);   /* stfd f31,96(r1) */
label_800D5D1C:;
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x800D5D1Cu);   /* psq_st f31, 104(r1), 0, 0 */
label_800D5D20:;
    ppc_fmuls(cpu, 1u, 0u, 1u);   /* fmuls f1, f0, f1 */
label_800D5D24:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)80, cpu->fpr[30]);   /* stfd f30,80(r1) */
label_800D5D28:;
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)88, false, 0u, false, 0x800D5D28u);   /* psq_st f30, 88(r1), 0, 0 */
label_800D5D2C:;
    cpu->fpr[30] = cpu->fpr[6];   /* fmr f30, f6 */
label_800D5D30:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->fpr[29]);   /* stfd f29,64(r1) */
label_800D5D34:;
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x800D5D34u);   /* psq_st f29, 72(r1), 0, 0 */
label_800D5D38:;
    cpu->fpr[29] = cpu->fpr[5];   /* fmr f29, f5 */
label_800D5D3C:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->fpr[28]);   /* stfd f28,48(r1) */
label_800D5D40:;
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)56, false, 0u, false, 0x800D5D40u);   /* psq_st f28, 56(r1), 0, 0 */
label_800D5D44:;
    cpu->fpr[28] = cpu->fpr[4];   /* fmr f28, f4 */
label_800D5D48:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->fpr[27]);   /* stfd f27,32(r1) */
label_800D5D4C:;
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)40, false, 0u, false, 0x800D5D4Cu);   /* psq_st f27, 40(r1), 0, 0 */
label_800D5D50:;
    cpu->fpr[27] = cpu->fpr[3];   /* fmr f27, f3 */
label_800D5D54:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->fpr[26]);   /* stfd f26,16(r1) */
label_800D5D58:;
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)24, false, 0u, false, 0x800D5D58u);   /* psq_st f26, 24(r1), 0, 0 */
label_800D5D5C:;
    cpu->fpr[26] = cpu->fpr[2];   /* fmr f26, f2 */
label_800D5D60:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
label_800D5D64:;
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
label_800D5D68:;
    cpu->lr = 0x800D5D6Cu;   /* continuation of the call at 800D5D68 */
    return 0x8068AE24u;
label_800D5E18:;
    cpu->downcount -= 32u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-144; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -144(r1) */
label_800D5E1C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800D5E20:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800D5E24:;
    cpu->gpr[5] = 48u;   /* li r5,48 */
label_800D5E28:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)148, cpu->gpr[0]);   /* stw r0,148(r1) */
label_800D5E2C:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)128, cpu->fpr[31]);   /* stfd f31,128(r1) */
label_800D5E30:;
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x800D5E30u);   /* psq_st f31, 136(r1), 0, 0 */
label_800D5E34:;
    cpu->fpr[31] = cpu->fpr[8];   /* fmr f31, f8 */
label_800D5E38:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)112, cpu->fpr[30]);   /* stfd f30,112(r1) */
label_800D5E3C:;
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)120, false, 0u, false, 0x800D5E3Cu);   /* psq_st f30, 120(r1), 0, 0 */
label_800D5E40:;
    cpu->fpr[30] = cpu->fpr[7];   /* fmr f30, f7 */
label_800D5E44:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->fpr[29]);   /* stfd f29,96(r1) */
label_800D5E48:;
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x800D5E48u);   /* psq_st f29, 104(r1), 0, 0 */
label_800D5E4C:;
    cpu->fpr[29] = cpu->fpr[6];   /* fmr f29, f6 */
label_800D5E50:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)80, cpu->fpr[28]);   /* stfd f28,80(r1) */
label_800D5E54:;
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)88, false, 0u, false, 0x800D5E54u);   /* psq_st f28, 88(r1), 0, 0 */
label_800D5E58:;
    cpu->fpr[28] = cpu->fpr[5];   /* fmr f28, f5 */
label_800D5E5C:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->fpr[27]);   /* stfd f27,64(r1) */
label_800D5E60:;
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x800D5E60u);   /* psq_st f27, 72(r1), 0, 0 */
label_800D5E64:;
    cpu->fpr[27] = cpu->fpr[4];   /* fmr f27, f4 */
label_800D5E68:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->fpr[26]);   /* stfd f26,48(r1) */
label_800D5E6C:;
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)56, false, 0u, false, 0x800D5E6Cu);   /* psq_st f26, 56(r1), 0, 0 */
label_800D5E70:;
    cpu->fpr[26] = cpu->fpr[3];   /* fmr f26, f3 */
label_800D5E74:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->fpr[25]);   /* stfd f25,32(r1) */
label_800D5E78:;
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)40, false, 0u, false, 0x800D5E78u);   /* psq_st f25, 40(r1), 0, 0 */
label_800D5E7C:;
    cpu->fpr[25] = cpu->fpr[2];   /* fmr f25, f2 */
label_800D5E80:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->fpr[24]);   /* stfd f24,16(r1) */
label_800D5E84:;
    ppc_psq_store_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)24, false, 0u, false, 0x800D5E84u);   /* psq_st f24, 24(r1), 0, 0 */
label_800D5E88:;
    cpu->fpr[24] = cpu->fpr[1];   /* fmr f24, f1 */
label_800D5E8C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
label_800D5E90:;
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
label_800D5E94:;
    cpu->lr = 0x800D5E98u;   /* continuation of the call at 800D5E94 */
    return 0x80006648u;
label_800D6710:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_800D673C;   /* b 0x800D673C */
label_800D673C:;
    cpu->downcount -= 29u;   /* the chunk pays this on entry */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)208, false, 0u, false, 0x800D673Cu);   /* psq_l f1, 208(r29), 0, 0 */
label_800D6740:;
    cpu->gpr[3] = cpu->gpr[1] + 600u;   /* addi r3,r1,600 */
label_800D6744:;
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[29] + (u32)(s32)216, false, 0u, false, 0x800D6744u);   /* psq_l f2, 216(r29), 0, 0 */
label_800D6748:;
    cpu->gpr[4] = cpu->gpr[1] + 552u;   /* addi r4,r1,552 */
label_800D674C:;
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[29] + (u32)(s32)224, false, 0u, false, 0x800D674Cu);   /* psq_l f3, 224(r29), 0, 0 */
label_800D6750:;
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[29] + (u32)(s32)232, false, 0u, false, 0x800D6750u);   /* psq_l f4, 232(r29), 0, 0 */
label_800D6754:;
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[29] + (u32)(s32)240, false, 0u, false, 0x800D6754u);   /* psq_l f5, 240(r29), 0, 0 */
label_800D6758:;
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[29] + (u32)(s32)248, false, 0u, false, 0x800D6758u);   /* psq_l f6, 248(r29), 0, 0 */
label_800D675C:;
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x800D675Cu);   /* psq_st f6, 40(r3), 0, 0 */
label_800D6760:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800D6760u);   /* psq_st f1, 0(r3), 0, 0 */
label_800D6764:;
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x800D6764u);   /* psq_st f2, 8(r3), 0, 0 */
label_800D6768:;
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x800D6768u);   /* psq_st f3, 16(r3), 0, 0 */
label_800D676C:;
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x800D676Cu);   /* psq_st f4, 24(r3), 0, 0 */
label_800D6770:;
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x800D6770u);   /* psq_st f5, 32(r3), 0, 0 */
label_800D6774:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)88, false, 0u, false, 0x800D6774u);   /* psq_l f1, 88(r28), 0, 0 */
label_800D6778:;
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[28] + (u32)(s32)96, false, 0u, false, 0x800D6778u);   /* psq_l f2, 96(r28), 0, 0 */
label_800D677C:;
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[28] + (u32)(s32)104, false, 0u, false, 0x800D677Cu);   /* psq_l f3, 104(r28), 0, 0 */
label_800D6780:;
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[28] + (u32)(s32)112, false, 0u, false, 0x800D6780u);   /* psq_l f4, 112(r28), 0, 0 */
label_800D6784:;
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[28] + (u32)(s32)120, false, 0u, false, 0x800D6784u);   /* psq_l f5, 120(r28), 0, 0 */
label_800D6788:;
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[28] + (u32)(s32)128, false, 0u, false, 0x800D6788u);   /* psq_l f6, 128(r28), 0, 0 */
label_800D678C:;
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x800D678Cu);   /* psq_st f6, 40(r4), 0, 0 */
label_800D6790:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x800D6790u);   /* psq_st f1, 0(r4), 0, 0 */
label_800D6794:;
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x800D6794u);   /* psq_st f2, 8(r4), 0, 0 */
label_800D6798:;
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x800D6798u);   /* psq_st f3, 16(r4), 0, 0 */
label_800D679C:;
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x800D679Cu);   /* psq_st f4, 24(r4), 0, 0 */
label_800D67A0:;
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x800D67A0u);   /* psq_st f5, 32(r4), 0, 0 */
label_800D67A4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)4);   /* lwz r0,4(r28) */
label_800D67A8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_800D67AC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800D67DC;   /* 4, 2, 0x800D67DC */
label_800D67B0:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29628);   /* lfs f5,-29628(r2) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_800D67B4:;
    cpu->gpr[3] = cpu->gpr[1] + 504u;   /* addi r3,r1,504 */
label_800D67B8:;
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)72);   /* lfs f4,72(r28) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_800D67BC:;
    cpu->fpr[7] = cpu->fpr[5];   /* fmr f7, f5 */
label_800D67C0:;
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)68);   /* lfs f3,68(r28) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800D67C4:;
    cpu->fpr[8] = cpu->fpr[5];   /* fmr f8, f5 */
label_800D67C8:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)64);   /* lfs f2,64(r28) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800D67CC:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)60);   /* lfs f1,60(r28) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800D67D0:;
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29624);   /* lfs f6,-29624(r2) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
label_800D67D4:;
    cpu->lr = 0x800D67D8u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800D5E18u;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_800D5E18;   /* INLINED: the callee cannot return, so its code is in this region */
label_800D67DC:;
    cpu->downcount -= 28u;   /* the chunk pays this on entry */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)80);   /* lfs f7,80(r28) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_800D67E0:;
    cpu->gpr[3] = cpu->gpr[1] + 504u;   /* addi r3,r1,504 */
label_800D67E4:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29600);   /* lfs f0,-29600(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800D67E8:;
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29628);   /* lfs f3,-29628(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800D67EC:;
    ppc_fmuls(cpu, 7u, 0u, 7u);   /* fmuls f7, f0, f7 */
label_800D67F0:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29596);   /* lfs f0,-29596(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800D67F4:;
    cpu->fpr[5] = cpu->fpr[3];   /* fmr f5, f3 */
label_800D67F8:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)84);   /* lfs f2,84(r28) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800D67FC:;
    cpu->fpr[6] = cpu->fpr[3];   /* fmr f6, f3 */
label_800D6800:;
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29624);   /* lfs f4,-29624(r2) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_800D6804:;
    ppc_fdivs(cpu, 1u, 7u, 0u);   /* fdivs f1, f7, f0 */
label_800D6808:;
    cpu->lr = 0x800D680Cu;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800D5D00u;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_800D5D00;   /* INLINED: the callee cannot return, so its code is in this region */
}

u32 tls_native_fn_800D6724(CPUState* cpu) {
    goto label_800D6724;   /* the region is a graph: enter at the row's pc */
label_800D5D00:;
    cpu->downcount -= 27u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-112; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -112(r1) */
label_800D5D04:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800D5D08:;
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29628);   /* lfs f7,-29628(r2) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_800D5D0C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)116, cpu->gpr[0]);   /* stw r0,116(r1) */
label_800D5D10:;
    ppc_fmuls(cpu, 1u, 7u, 1u);   /* fmuls f1, f7, f1 */
label_800D5D14:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29616);   /* lfs f0,-29616(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800D5D18:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->fpr[31]);   /* stfd f31,96(r1) */
label_800D5D1C:;
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x800D5D1Cu);   /* psq_st f31, 104(r1), 0, 0 */
label_800D5D20:;
    ppc_fmuls(cpu, 1u, 0u, 1u);   /* fmuls f1, f0, f1 */
label_800D5D24:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)80, cpu->fpr[30]);   /* stfd f30,80(r1) */
label_800D5D28:;
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)88, false, 0u, false, 0x800D5D28u);   /* psq_st f30, 88(r1), 0, 0 */
label_800D5D2C:;
    cpu->fpr[30] = cpu->fpr[6];   /* fmr f30, f6 */
label_800D5D30:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->fpr[29]);   /* stfd f29,64(r1) */
label_800D5D34:;
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x800D5D34u);   /* psq_st f29, 72(r1), 0, 0 */
label_800D5D38:;
    cpu->fpr[29] = cpu->fpr[5];   /* fmr f29, f5 */
label_800D5D3C:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->fpr[28]);   /* stfd f28,48(r1) */
label_800D5D40:;
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)56, false, 0u, false, 0x800D5D40u);   /* psq_st f28, 56(r1), 0, 0 */
label_800D5D44:;
    cpu->fpr[28] = cpu->fpr[4];   /* fmr f28, f4 */
label_800D5D48:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->fpr[27]);   /* stfd f27,32(r1) */
label_800D5D4C:;
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)40, false, 0u, false, 0x800D5D4Cu);   /* psq_st f27, 40(r1), 0, 0 */
label_800D5D50:;
    cpu->fpr[27] = cpu->fpr[3];   /* fmr f27, f3 */
label_800D5D54:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->fpr[26]);   /* stfd f26,16(r1) */
label_800D5D58:;
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)24, false, 0u, false, 0x800D5D58u);   /* psq_st f26, 24(r1), 0, 0 */
label_800D5D5C:;
    cpu->fpr[26] = cpu->fpr[2];   /* fmr f26, f2 */
label_800D5D60:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
label_800D5D64:;
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
label_800D5D68:;
    cpu->lr = 0x800D5D6Cu;   /* continuation of the call at 800D5D68 */
    return 0x8068AE24u;
label_800D5E18:;
    cpu->downcount -= 32u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-144; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -144(r1) */
label_800D5E1C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800D5E20:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800D5E24:;
    cpu->gpr[5] = 48u;   /* li r5,48 */
label_800D5E28:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)148, cpu->gpr[0]);   /* stw r0,148(r1) */
label_800D5E2C:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)128, cpu->fpr[31]);   /* stfd f31,128(r1) */
label_800D5E30:;
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x800D5E30u);   /* psq_st f31, 136(r1), 0, 0 */
label_800D5E34:;
    cpu->fpr[31] = cpu->fpr[8];   /* fmr f31, f8 */
label_800D5E38:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)112, cpu->fpr[30]);   /* stfd f30,112(r1) */
label_800D5E3C:;
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)120, false, 0u, false, 0x800D5E3Cu);   /* psq_st f30, 120(r1), 0, 0 */
label_800D5E40:;
    cpu->fpr[30] = cpu->fpr[7];   /* fmr f30, f7 */
label_800D5E44:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->fpr[29]);   /* stfd f29,96(r1) */
label_800D5E48:;
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x800D5E48u);   /* psq_st f29, 104(r1), 0, 0 */
label_800D5E4C:;
    cpu->fpr[29] = cpu->fpr[6];   /* fmr f29, f6 */
label_800D5E50:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)80, cpu->fpr[28]);   /* stfd f28,80(r1) */
label_800D5E54:;
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)88, false, 0u, false, 0x800D5E54u);   /* psq_st f28, 88(r1), 0, 0 */
label_800D5E58:;
    cpu->fpr[28] = cpu->fpr[5];   /* fmr f28, f5 */
label_800D5E5C:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->fpr[27]);   /* stfd f27,64(r1) */
label_800D5E60:;
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x800D5E60u);   /* psq_st f27, 72(r1), 0, 0 */
label_800D5E64:;
    cpu->fpr[27] = cpu->fpr[4];   /* fmr f27, f4 */
label_800D5E68:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->fpr[26]);   /* stfd f26,48(r1) */
label_800D5E6C:;
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)56, false, 0u, false, 0x800D5E6Cu);   /* psq_st f26, 56(r1), 0, 0 */
label_800D5E70:;
    cpu->fpr[26] = cpu->fpr[3];   /* fmr f26, f3 */
label_800D5E74:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->fpr[25]);   /* stfd f25,32(r1) */
label_800D5E78:;
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)40, false, 0u, false, 0x800D5E78u);   /* psq_st f25, 40(r1), 0, 0 */
label_800D5E7C:;
    cpu->fpr[25] = cpu->fpr[2];   /* fmr f25, f2 */
label_800D5E80:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->fpr[24]);   /* stfd f24,16(r1) */
label_800D5E84:;
    ppc_psq_store_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)24, false, 0u, false, 0x800D5E84u);   /* psq_st f24, 24(r1), 0, 0 */
label_800D5E88:;
    cpu->fpr[24] = cpu->fpr[1];   /* fmr f24, f1 */
label_800D5E8C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
label_800D5E90:;
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
label_800D5E94:;
    cpu->lr = 0x800D5E98u;   /* continuation of the call at 800D5E94 */
    return 0x80006648u;
label_800D6724:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r26, r3 */
label_800D6728:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800D673C;   /* 4, 0, 0x800D673C */
label_800D672C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_800D6730:;
    cpu->gpr[4] = cpu->gpr[26];   /* or r4, r26, r26 */
label_800D6734:;
    cpu->lr = 0x800D6738u;   /* continuation of the call at 800D6734 */
    return 0x800C2520u;
label_800D673C:;
    cpu->downcount -= 29u;   /* the chunk pays this on entry */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)208, false, 0u, false, 0x800D673Cu);   /* psq_l f1, 208(r29), 0, 0 */
label_800D6740:;
    cpu->gpr[3] = cpu->gpr[1] + 600u;   /* addi r3,r1,600 */
label_800D6744:;
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[29] + (u32)(s32)216, false, 0u, false, 0x800D6744u);   /* psq_l f2, 216(r29), 0, 0 */
label_800D6748:;
    cpu->gpr[4] = cpu->gpr[1] + 552u;   /* addi r4,r1,552 */
label_800D674C:;
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[29] + (u32)(s32)224, false, 0u, false, 0x800D674Cu);   /* psq_l f3, 224(r29), 0, 0 */
label_800D6750:;
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[29] + (u32)(s32)232, false, 0u, false, 0x800D6750u);   /* psq_l f4, 232(r29), 0, 0 */
label_800D6754:;
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[29] + (u32)(s32)240, false, 0u, false, 0x800D6754u);   /* psq_l f5, 240(r29), 0, 0 */
label_800D6758:;
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[29] + (u32)(s32)248, false, 0u, false, 0x800D6758u);   /* psq_l f6, 248(r29), 0, 0 */
label_800D675C:;
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x800D675Cu);   /* psq_st f6, 40(r3), 0, 0 */
label_800D6760:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800D6760u);   /* psq_st f1, 0(r3), 0, 0 */
label_800D6764:;
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x800D6764u);   /* psq_st f2, 8(r3), 0, 0 */
label_800D6768:;
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x800D6768u);   /* psq_st f3, 16(r3), 0, 0 */
label_800D676C:;
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x800D676Cu);   /* psq_st f4, 24(r3), 0, 0 */
label_800D6770:;
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x800D6770u);   /* psq_st f5, 32(r3), 0, 0 */
label_800D6774:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)88, false, 0u, false, 0x800D6774u);   /* psq_l f1, 88(r28), 0, 0 */
label_800D6778:;
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[28] + (u32)(s32)96, false, 0u, false, 0x800D6778u);   /* psq_l f2, 96(r28), 0, 0 */
label_800D677C:;
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[28] + (u32)(s32)104, false, 0u, false, 0x800D677Cu);   /* psq_l f3, 104(r28), 0, 0 */
label_800D6780:;
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[28] + (u32)(s32)112, false, 0u, false, 0x800D6780u);   /* psq_l f4, 112(r28), 0, 0 */
label_800D6784:;
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[28] + (u32)(s32)120, false, 0u, false, 0x800D6784u);   /* psq_l f5, 120(r28), 0, 0 */
label_800D6788:;
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[28] + (u32)(s32)128, false, 0u, false, 0x800D6788u);   /* psq_l f6, 128(r28), 0, 0 */
label_800D678C:;
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x800D678Cu);   /* psq_st f6, 40(r4), 0, 0 */
label_800D6790:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x800D6790u);   /* psq_st f1, 0(r4), 0, 0 */
label_800D6794:;
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x800D6794u);   /* psq_st f2, 8(r4), 0, 0 */
label_800D6798:;
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x800D6798u);   /* psq_st f3, 16(r4), 0, 0 */
label_800D679C:;
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x800D679Cu);   /* psq_st f4, 24(r4), 0, 0 */
label_800D67A0:;
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x800D67A0u);   /* psq_st f5, 32(r4), 0, 0 */
label_800D67A4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)4);   /* lwz r0,4(r28) */
label_800D67A8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_800D67AC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800D67DC;   /* 4, 2, 0x800D67DC */
label_800D67B0:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29628);   /* lfs f5,-29628(r2) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_800D67B4:;
    cpu->gpr[3] = cpu->gpr[1] + 504u;   /* addi r3,r1,504 */
label_800D67B8:;
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)72);   /* lfs f4,72(r28) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_800D67BC:;
    cpu->fpr[7] = cpu->fpr[5];   /* fmr f7, f5 */
label_800D67C0:;
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)68);   /* lfs f3,68(r28) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800D67C4:;
    cpu->fpr[8] = cpu->fpr[5];   /* fmr f8, f5 */
label_800D67C8:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)64);   /* lfs f2,64(r28) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800D67CC:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)60);   /* lfs f1,60(r28) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800D67D0:;
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29624);   /* lfs f6,-29624(r2) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
label_800D67D4:;
    cpu->lr = 0x800D67D8u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800D5E18u;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_800D5E18;   /* INLINED: the callee cannot return, so its code is in this region */
label_800D67DC:;
    cpu->downcount -= 28u;   /* the chunk pays this on entry */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)80);   /* lfs f7,80(r28) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_800D67E0:;
    cpu->gpr[3] = cpu->gpr[1] + 504u;   /* addi r3,r1,504 */
label_800D67E4:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29600);   /* lfs f0,-29600(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800D67E8:;
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29628);   /* lfs f3,-29628(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800D67EC:;
    ppc_fmuls(cpu, 7u, 0u, 7u);   /* fmuls f7, f0, f7 */
label_800D67F0:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29596);   /* lfs f0,-29596(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800D67F4:;
    cpu->fpr[5] = cpu->fpr[3];   /* fmr f5, f3 */
label_800D67F8:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)84);   /* lfs f2,84(r28) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800D67FC:;
    cpu->fpr[6] = cpu->fpr[3];   /* fmr f6, f3 */
label_800D6800:;
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29624);   /* lfs f4,-29624(r2) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_800D6804:;
    ppc_fdivs(cpu, 1u, 7u, 0u);   /* fdivs f1, f7, f0 */
label_800D6808:;
    cpu->lr = 0x800D680Cu;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800D5D00u;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_800D5D00;   /* INLINED: the callee cannot return, so its code is in this region */
}

u32 tls_native_fn_800D6738(CPUState* cpu) {
    goto label_800D6738;   /* the region is a graph: enter at the row's pc */
label_800D5D00:;
    cpu->downcount -= 27u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-112; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -112(r1) */
label_800D5D04:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800D5D08:;
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29628);   /* lfs f7,-29628(r2) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_800D5D0C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)116, cpu->gpr[0]);   /* stw r0,116(r1) */
label_800D5D10:;
    ppc_fmuls(cpu, 1u, 7u, 1u);   /* fmuls f1, f7, f1 */
label_800D5D14:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29616);   /* lfs f0,-29616(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800D5D18:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->fpr[31]);   /* stfd f31,96(r1) */
label_800D5D1C:;
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x800D5D1Cu);   /* psq_st f31, 104(r1), 0, 0 */
label_800D5D20:;
    ppc_fmuls(cpu, 1u, 0u, 1u);   /* fmuls f1, f0, f1 */
label_800D5D24:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)80, cpu->fpr[30]);   /* stfd f30,80(r1) */
label_800D5D28:;
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)88, false, 0u, false, 0x800D5D28u);   /* psq_st f30, 88(r1), 0, 0 */
label_800D5D2C:;
    cpu->fpr[30] = cpu->fpr[6];   /* fmr f30, f6 */
label_800D5D30:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->fpr[29]);   /* stfd f29,64(r1) */
label_800D5D34:;
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x800D5D34u);   /* psq_st f29, 72(r1), 0, 0 */
label_800D5D38:;
    cpu->fpr[29] = cpu->fpr[5];   /* fmr f29, f5 */
label_800D5D3C:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->fpr[28]);   /* stfd f28,48(r1) */
label_800D5D40:;
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)56, false, 0u, false, 0x800D5D40u);   /* psq_st f28, 56(r1), 0, 0 */
label_800D5D44:;
    cpu->fpr[28] = cpu->fpr[4];   /* fmr f28, f4 */
label_800D5D48:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->fpr[27]);   /* stfd f27,32(r1) */
label_800D5D4C:;
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)40, false, 0u, false, 0x800D5D4Cu);   /* psq_st f27, 40(r1), 0, 0 */
label_800D5D50:;
    cpu->fpr[27] = cpu->fpr[3];   /* fmr f27, f3 */
label_800D5D54:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->fpr[26]);   /* stfd f26,16(r1) */
label_800D5D58:;
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)24, false, 0u, false, 0x800D5D58u);   /* psq_st f26, 24(r1), 0, 0 */
label_800D5D5C:;
    cpu->fpr[26] = cpu->fpr[2];   /* fmr f26, f2 */
label_800D5D60:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
label_800D5D64:;
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
label_800D5D68:;
    cpu->lr = 0x800D5D6Cu;   /* continuation of the call at 800D5D68 */
    return 0x8068AE24u;
label_800D5E18:;
    cpu->downcount -= 32u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-144; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -144(r1) */
label_800D5E1C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800D5E20:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800D5E24:;
    cpu->gpr[5] = 48u;   /* li r5,48 */
label_800D5E28:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)148, cpu->gpr[0]);   /* stw r0,148(r1) */
label_800D5E2C:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)128, cpu->fpr[31]);   /* stfd f31,128(r1) */
label_800D5E30:;
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x800D5E30u);   /* psq_st f31, 136(r1), 0, 0 */
label_800D5E34:;
    cpu->fpr[31] = cpu->fpr[8];   /* fmr f31, f8 */
label_800D5E38:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)112, cpu->fpr[30]);   /* stfd f30,112(r1) */
label_800D5E3C:;
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)120, false, 0u, false, 0x800D5E3Cu);   /* psq_st f30, 120(r1), 0, 0 */
label_800D5E40:;
    cpu->fpr[30] = cpu->fpr[7];   /* fmr f30, f7 */
label_800D5E44:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->fpr[29]);   /* stfd f29,96(r1) */
label_800D5E48:;
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x800D5E48u);   /* psq_st f29, 104(r1), 0, 0 */
label_800D5E4C:;
    cpu->fpr[29] = cpu->fpr[6];   /* fmr f29, f6 */
label_800D5E50:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)80, cpu->fpr[28]);   /* stfd f28,80(r1) */
label_800D5E54:;
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)88, false, 0u, false, 0x800D5E54u);   /* psq_st f28, 88(r1), 0, 0 */
label_800D5E58:;
    cpu->fpr[28] = cpu->fpr[5];   /* fmr f28, f5 */
label_800D5E5C:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->fpr[27]);   /* stfd f27,64(r1) */
label_800D5E60:;
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x800D5E60u);   /* psq_st f27, 72(r1), 0, 0 */
label_800D5E64:;
    cpu->fpr[27] = cpu->fpr[4];   /* fmr f27, f4 */
label_800D5E68:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->fpr[26]);   /* stfd f26,48(r1) */
label_800D5E6C:;
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)56, false, 0u, false, 0x800D5E6Cu);   /* psq_st f26, 56(r1), 0, 0 */
label_800D5E70:;
    cpu->fpr[26] = cpu->fpr[3];   /* fmr f26, f3 */
label_800D5E74:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->fpr[25]);   /* stfd f25,32(r1) */
label_800D5E78:;
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)40, false, 0u, false, 0x800D5E78u);   /* psq_st f25, 40(r1), 0, 0 */
label_800D5E7C:;
    cpu->fpr[25] = cpu->fpr[2];   /* fmr f25, f2 */
label_800D5E80:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->fpr[24]);   /* stfd f24,16(r1) */
label_800D5E84:;
    ppc_psq_store_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)24, false, 0u, false, 0x800D5E84u);   /* psq_st f24, 24(r1), 0, 0 */
label_800D5E88:;
    cpu->fpr[24] = cpu->fpr[1];   /* fmr f24, f1 */
label_800D5E8C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
label_800D5E90:;
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
label_800D5E94:;
    cpu->lr = 0x800D5E98u;   /* continuation of the call at 800D5E94 */
    return 0x80006648u;
label_800D6738:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[28] = cpu->gpr[3];   /* or r28, r3, r3 */
label_800D673C:;
    cpu->downcount -= 29u;   /* the chunk pays this on entry */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)208, false, 0u, false, 0x800D673Cu);   /* psq_l f1, 208(r29), 0, 0 */
label_800D6740:;
    cpu->gpr[3] = cpu->gpr[1] + 600u;   /* addi r3,r1,600 */
label_800D6744:;
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[29] + (u32)(s32)216, false, 0u, false, 0x800D6744u);   /* psq_l f2, 216(r29), 0, 0 */
label_800D6748:;
    cpu->gpr[4] = cpu->gpr[1] + 552u;   /* addi r4,r1,552 */
label_800D674C:;
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[29] + (u32)(s32)224, false, 0u, false, 0x800D674Cu);   /* psq_l f3, 224(r29), 0, 0 */
label_800D6750:;
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[29] + (u32)(s32)232, false, 0u, false, 0x800D6750u);   /* psq_l f4, 232(r29), 0, 0 */
label_800D6754:;
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[29] + (u32)(s32)240, false, 0u, false, 0x800D6754u);   /* psq_l f5, 240(r29), 0, 0 */
label_800D6758:;
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[29] + (u32)(s32)248, false, 0u, false, 0x800D6758u);   /* psq_l f6, 248(r29), 0, 0 */
label_800D675C:;
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x800D675Cu);   /* psq_st f6, 40(r3), 0, 0 */
label_800D6760:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800D6760u);   /* psq_st f1, 0(r3), 0, 0 */
label_800D6764:;
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x800D6764u);   /* psq_st f2, 8(r3), 0, 0 */
label_800D6768:;
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x800D6768u);   /* psq_st f3, 16(r3), 0, 0 */
label_800D676C:;
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x800D676Cu);   /* psq_st f4, 24(r3), 0, 0 */
label_800D6770:;
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x800D6770u);   /* psq_st f5, 32(r3), 0, 0 */
label_800D6774:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)88, false, 0u, false, 0x800D6774u);   /* psq_l f1, 88(r28), 0, 0 */
label_800D6778:;
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[28] + (u32)(s32)96, false, 0u, false, 0x800D6778u);   /* psq_l f2, 96(r28), 0, 0 */
label_800D677C:;
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[28] + (u32)(s32)104, false, 0u, false, 0x800D677Cu);   /* psq_l f3, 104(r28), 0, 0 */
label_800D6780:;
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[28] + (u32)(s32)112, false, 0u, false, 0x800D6780u);   /* psq_l f4, 112(r28), 0, 0 */
label_800D6784:;
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[28] + (u32)(s32)120, false, 0u, false, 0x800D6784u);   /* psq_l f5, 120(r28), 0, 0 */
label_800D6788:;
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[28] + (u32)(s32)128, false, 0u, false, 0x800D6788u);   /* psq_l f6, 128(r28), 0, 0 */
label_800D678C:;
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x800D678Cu);   /* psq_st f6, 40(r4), 0, 0 */
label_800D6790:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x800D6790u);   /* psq_st f1, 0(r4), 0, 0 */
label_800D6794:;
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x800D6794u);   /* psq_st f2, 8(r4), 0, 0 */
label_800D6798:;
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x800D6798u);   /* psq_st f3, 16(r4), 0, 0 */
label_800D679C:;
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x800D679Cu);   /* psq_st f4, 24(r4), 0, 0 */
label_800D67A0:;
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x800D67A0u);   /* psq_st f5, 32(r4), 0, 0 */
label_800D67A4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)4);   /* lwz r0,4(r28) */
label_800D67A8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_800D67AC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800D67DC;   /* 4, 2, 0x800D67DC */
label_800D67B0:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29628);   /* lfs f5,-29628(r2) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_800D67B4:;
    cpu->gpr[3] = cpu->gpr[1] + 504u;   /* addi r3,r1,504 */
label_800D67B8:;
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)72);   /* lfs f4,72(r28) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_800D67BC:;
    cpu->fpr[7] = cpu->fpr[5];   /* fmr f7, f5 */
label_800D67C0:;
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)68);   /* lfs f3,68(r28) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800D67C4:;
    cpu->fpr[8] = cpu->fpr[5];   /* fmr f8, f5 */
label_800D67C8:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)64);   /* lfs f2,64(r28) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800D67CC:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)60);   /* lfs f1,60(r28) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800D67D0:;
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29624);   /* lfs f6,-29624(r2) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
label_800D67D4:;
    cpu->lr = 0x800D67D8u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800D5E18u;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_800D5E18;   /* INLINED: the callee cannot return, so its code is in this region */
label_800D67DC:;
    cpu->downcount -= 28u;   /* the chunk pays this on entry */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)80);   /* lfs f7,80(r28) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_800D67E0:;
    cpu->gpr[3] = cpu->gpr[1] + 504u;   /* addi r3,r1,504 */
label_800D67E4:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29600);   /* lfs f0,-29600(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800D67E8:;
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29628);   /* lfs f3,-29628(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800D67EC:;
    ppc_fmuls(cpu, 7u, 0u, 7u);   /* fmuls f7, f0, f7 */
label_800D67F0:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29596);   /* lfs f0,-29596(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800D67F4:;
    cpu->fpr[5] = cpu->fpr[3];   /* fmr f5, f3 */
label_800D67F8:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)84);   /* lfs f2,84(r28) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800D67FC:;
    cpu->fpr[6] = cpu->fpr[3];   /* fmr f6, f3 */
label_800D6800:;
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29624);   /* lfs f4,-29624(r2) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_800D6804:;
    ppc_fdivs(cpu, 1u, 7u, 0u);   /* fdivs f1, f7, f0 */
label_800D6808:;
    cpu->lr = 0x800D680Cu;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800D5D00u;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_800D5D00;   /* INLINED: the callee cannot return, so its code is in this region */
}

u32 tls_native_fn_800D681C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 504u;   /* addi r3,r1,504 */
    cpu->gpr[4] = cpu->gpr[1] + 216u;   /* addi r4,r1,216 */
    cpu->gpr[5] = cpu->gpr[1] + 264u;   /* addi r5,r1,264 */
    cpu->lr = 0x800D682Cu;
    return 0x805F89F0u;
}

u32 tls_native_fn_800D682C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 264u;   /* addi r3,r1,264 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800D6830u);   /* psq_l f1, 0(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x800D6834u);   /* psq_l f2, 8(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x800D6838u);   /* psq_l f3, 16(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x800D683Cu);   /* psq_l f4, 24(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x800D6840u);   /* psq_l f5, 32(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x800D6844u);   /* psq_l f6, 40(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[31] + (u32)(s32)40, false, 0u, false, 0x800D6848u);   /* psq_st f6, 40(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)0, false, 0u, false, 0x800D684Cu);   /* psq_st f1, 0(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[31] + (u32)(s32)8, false, 0u, false, 0x800D6850u);   /* psq_st f2, 8(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[31] + (u32)(s32)16, false, 0u, false, 0x800D6854u);   /* psq_st f3, 16(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[31] + (u32)(s32)24, false, 0u, false, 0x800D6858u);   /* psq_st f4, 24(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[31] + (u32)(s32)32, false, 0u, false, 0x800D685Cu);   /* psq_st f5, 32(r31), 0, 0 */
    cpu->gpr[11] = cpu->gpr[1] + 1104u;   /* addi r11,r1,1104 */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)1160, false, 0u, false, 0x800D6864u);   /* psq_l f31, 1160(r1), 0, 0 */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)1152);   /* lfd f31,1152(r1) */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)1144, false, 0u, false, 0x800D686Cu);   /* psq_l f30, 1144(r1), 0, 0 */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)1136);   /* lfd f30,1136(r1) */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)1128, false, 0u, false, 0x800D6874u);   /* psq_l f29, 1128(r1), 0, 0 */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)1120);   /* lfd f29,1120(r1) */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)1112, false, 0u, false, 0x800D687Cu);   /* psq_l f28, 1112(r1), 0, 0 */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)1104);   /* lfd f28,1104(r1) */
    cpu->lr = 0x800D6888u;
    return 0x80695EF4u;
}

u32 tls_native_fn_800D6888(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)1172);   /* lwz r0,1172(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 1168u;   /* addi r1,r1,1168 */
    return cpu->lr;   /* blr */
}
