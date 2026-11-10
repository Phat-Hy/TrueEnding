/* Port of fn_800B47AC (0x800B47AC, game_sprite.c) - 41 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800B47AC  tls_native_fn_800B47AC  pc  none  0x80695E78	0x800B47E0   # piece 0
// PORT-ROW: 0x800B49DC  tls_native_fn_800B49DC  pc  none  0x805F93C0	0x800B49EC   # piece 2
// PORT-ROW: 0x800B49EC  tls_native_fn_800B49EC  pc  none  0x805F93C0	0x800B49FC   # piece 3
// PORT-ROW: 0x800B49FC  tls_native_fn_800B49FC  pc  none  0x805F99B0	0x800B4A88   # piece 4
// PORT-ROW: 0x800B4A88  tls_native_fn_800B4A88  pc  none  0x805F9990	0x800B4A94   # piece 5
// PORT-ROW: 0x800B4A94  tls_native_fn_800B4A94  pc  none  yield:0x800B4390,yield:0x800B48BC,yield:0x800B5164,yield:0x800B51E0   # piece 6 (returns cpu->lr)
// PORT-ROW: 0x800B4AEC  tls_native_fn_800B4AEC  pc  none   # piece 7 (returns cpu->lr)
// PORT-ROW: 0x800B4B24  tls_native_fn_800B4B24  pc  none   # piece 8 (returns cpu->lr)
// PORT-ROW: 0x800B4B5C  tls_native_fn_800B4B5C  pc  none   # piece 9 (returns cpu->lr)
// PORT-ROW: 0x800B4B94  tls_native_fn_800B4B94  pc  none  0x80063764	0x800B4BC0   # piece 10
// PORT-ROW: 0x800B4BC0  tls_native_fn_800B4BC0  pc  none   # piece 11 (returns cpu->lr)
// PORT-ROW: 0x800B4BF4  tls_native_fn_800B4BF4  pc  none   # piece 12 (returns cpu->lr)
// PORT-ROW: 0x800B4C2C  tls_native_fn_800B4C2C  pc  none   # piece 13 (returns cpu->lr)
// PORT-ROW: 0x800B4C64  tls_native_fn_800B4C64  pc  none   # piece 14 (returns cpu->lr)
// PORT-ROW: 0x800B4C9C  tls_native_fn_800B4C9C  pc  none  0x80063764	0x800B4CC8   # piece 15
// PORT-ROW: 0x800B4CC8  tls_native_fn_800B4CC8  pc  none   # piece 16 (returns cpu->lr)
// PORT-ROW: 0x800B4CFC  tls_native_fn_800B4CFC  pc  none   # piece 17 (returns cpu->lr)
// PORT-ROW: 0x800B4D34  tls_native_fn_800B4D34  pc  none   # piece 18 (returns cpu->lr)
// PORT-ROW: 0x800B4D6C  tls_native_fn_800B4D6C  pc  none   # piece 19 (returns cpu->lr)
// PORT-ROW: 0x800B4DA4  tls_native_fn_800B4DA4  pc  none  0x80063764	0x800B4DD0   # piece 20
// PORT-ROW: 0x800B4DD0  tls_native_fn_800B4DD0  pc  none  yield:0x800B48BC   # piece 21 (returns cpu->lr)
// PORT-ROW: 0x800B4E64  tls_native_fn_800B4E64  pc  none   # piece 22 (returns cpu->lr)
// PORT-ROW: 0x800B4E9C  tls_native_fn_800B4E9C  pc  none   # piece 23 (returns cpu->lr)
// PORT-ROW: 0x800B4ED4  tls_native_fn_800B4ED4  pc  none   # piece 24 (returns cpu->lr)
// PORT-ROW: 0x800B4F0C  tls_native_fn_800B4F0C  pc  none  0x80063764	0x800B4F38   # piece 25
// PORT-ROW: 0x800B4F38  tls_native_fn_800B4F38  pc  none   # piece 26 (returns cpu->lr)
// PORT-ROW: 0x800B4F6C  tls_native_fn_800B4F6C  pc  none   # piece 27 (returns cpu->lr)
// PORT-ROW: 0x800B4FA4  tls_native_fn_800B4FA4  pc  none   # piece 28 (returns cpu->lr)
// PORT-ROW: 0x800B4FDC  tls_native_fn_800B4FDC  pc  none   # piece 29 (returns cpu->lr)
// PORT-ROW: 0x800B5014  tls_native_fn_800B5014  pc  none  0x80063764	0x800B5040   # piece 30
// PORT-ROW: 0x800B5040  tls_native_fn_800B5040  pc  none   # piece 31 (returns cpu->lr)
// PORT-ROW: 0x800B5074  tls_native_fn_800B5074  pc  none   # piece 32 (returns cpu->lr)
// PORT-ROW: 0x800B50AC  tls_native_fn_800B50AC  pc  none   # piece 33 (returns cpu->lr)
// PORT-ROW: 0x800B50E4  tls_native_fn_800B50E4  pc  none   # piece 34 (returns cpu->lr)
// PORT-ROW: 0x800B511C  tls_native_fn_800B511C  pc  none  0x80063764	0x800B5148   # piece 35
// PORT-ROW: 0x800B5148  tls_native_fn_800B5148  pc  none  yield:0x800B4390,yield:0x800B48BC,yield:0x800B5164,yield:0x800B51E0   # piece 36 (returns cpu->lr)
// PORT-ROW: 0x800B5204  tls_native_fn_800B5204  pc  none  yield:0x800B51E0   # piece 37 (returns cpu->lr)
// PORT-ROW: 0x800B52B4  tls_native_fn_800B52B4  pc  none   # piece 38 (returns cpu->lr)
// PORT-ROW: 0x800B5330  tls_native_fn_800B5330  pc  none   # piece 39 (returns cpu->lr)
// PORT-ROW: 0x800B53AC  tls_native_fn_800B53AC  pc  none   # piece 40 (returns cpu->lr)
// PORT-ROW: 0x800B542C  tls_native_fn_800B542C  pc  none  ret:356   # piece 41 (returns the caller's lr from r1+356 - 4 columns?)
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

u32 tls_native_fn_800B47AC(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-352; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -352(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)356, cpu->gpr[0]);   /* stw r0,356(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 288u;   /* addi r11,r1,288 */
    ppc_fp_available_inline(cpu, 0x800B47BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)336, cpu->fpr[31]);   /* stfd f31,336(r1) */
    ppc_fp_available_inline(cpu, 0x800B47C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)344, false, 0u, false, 0x800B47C0u);   /* psq_st f31, 344(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800B47C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)320, cpu->fpr[30]);   /* stfd f30,320(r1) */
    ppc_fp_available_inline(cpu, 0x800B47C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)328, false, 0u, false, 0x800B47C8u);   /* psq_st f30, 328(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800B47CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)304, cpu->fpr[29]);   /* stfd f29,304(r1) */
    ppc_fp_available_inline(cpu, 0x800B47D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)312, false, 0u, false, 0x800B47D0u);   /* psq_st f29, 312(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800B47D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)288, cpu->fpr[28]);   /* stfd f28,288(r1) */
    ppc_fp_available_inline(cpu, 0x800B47D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)296, false, 0u, false, 0x800B47D8u);   /* psq_st f28, 296(r1), 0, 0 */
    cpu->lr = 0x800B47E0u;
    return 0x80695E78u;
}

u32 tls_native_fn_800B49DC(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[1] + 184u;   /* addi r4,r1,184 */
    cpu->gpr[3] = cpu->gpr[23];   /* or r3, r23, r23 */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    cpu->lr = 0x800B49ECu;
    return 0x805F93C0u;
}

u32 tls_native_fn_800B49EC(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[1] + 172u;   /* addi r4,r1,172 */
    cpu->gpr[3] = cpu->gpr[23];   /* or r3, r23, r23 */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    cpu->lr = 0x800B49FCu;
    return 0x805F93C0u;
}

u32 tls_native_fn_800B49FC(CPUState* cpu) {
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r31,-26380(r13) */
    cpu->gpr[3] = cpu->gpr[1] + 44u;   /* addi r3,r1,44 */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)204);   /* lfs f5,204(r1) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 56u;   /* addi r4,r1,56 */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)276);   /* lfs f4,276(r31) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[1] + 68u;   /* addi r5,r1,68 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)192);   /* lfs f3,192(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)180);   /* lfs f0,180(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 12u, 5u, 4u);   /* fsubs f12, f5, f4 */
    ppc_fsubs(cpu, 9u, 3u, 5u);   /* fsubs f9, f3, f5 */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)200);   /* lfs f6,200(r1) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 7u, 0u, 5u);   /* fsubs f7, f0, f5 */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)272);   /* lfs f4,272(r31) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)268);   /* lfs f3,268(r31) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 11u, 6u, 4u);   /* fsubs f11, f6, f4 */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)196);   /* lfs f5,196(r1) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)188);   /* lfs f0,188(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 10u, 5u, 3u);   /* fsubs f10, f5, f3 */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)184);   /* lfs f4,184(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 8u, 0u, 6u);   /* fsubs f8, f0, f6 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)176);   /* lfs f3,176(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)172);   /* lfs f0,172(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 4u, 4u, 5u);   /* fsubs f4, f4, f5 */
    ppc_fsubs(cpu, 3u, 3u, 6u);   /* fsubs f3, f3, f6 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[10]);   /* stfs f10,32(r1) */
    ppc_fsubs(cpu, 0u, 0u, 5u);   /* fsubs f0, f0, f5 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[11]);   /* stfs f11,36(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[12]);   /* stfs f12,40(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[4]);   /* stfs f4,44(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[8]);   /* stfs f8,48(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[9]);   /* stfs f9,52(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)56, (f32)cpu->fpr[0]);   /* stfs f0,56(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)60, (f32)cpu->fpr[3]);   /* stfs f3,60(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)64, (f32)cpu->fpr[7]);   /* stfs f7,64(r1) */
    cpu->lr = 0x800B4A88u;
    return 0x805F99B0u;
}

u32 tls_native_fn_800B4A88(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 68u;   /* addi r3,r1,68 */
    cpu->gpr[4] = cpu->gpr[1] + 32u;   /* addi r4,r1,32 */
    cpu->lr = 0x800B4A94u;
    return 0x805F9990u;
}

u32 tls_native_fn_800B4A94(CPUState* cpu) {
    goto label_800B4A94;   /* the region is a graph: enter at the row's pc */
label_800B48BC:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[14]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r14, 4 */
label_800B48C0:;
    cpu->gpr[26] = mem_read16(cpu, cpu->gpr[21] + (u32)(s32)0);   /* lhz r26,0(r21) */
label_800B48C4:;
    cpu->gpr[25] = mem_read16(cpu, cpu->gpr[21] + (u32)(s32)2);   /* lhz r25,2(r21) */
label_800B48C8:;
    cpu->gpr[24] = mem_read16(cpu, cpu->gpr[21] + (u32)(s32)4);   /* lhz r24,4(r21) */
label_800B48CC:;
    cpu->gpr[21] = cpu->gpr[21] + 6u;   /* addi r21,r21,6 */
label_800B48D0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B492C;   /* 4, 2, 0x800B492C */
label_800B48D4:;
    cpu->downcount -= 28u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[26] * 12);   /* mulli r0, r26, 12 */
label_800B48D8:;
    cpu->gpr[3] = cpu->gpr[22] + cpu->gpr[0];   /* add r3, r22, r0 */
label_800B48DC:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lfs f2,8(r3) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B48E0:;
    cpu->gpr[4] = (u32)((s32)cpu->gpr[25] * 12);   /* mulli r4, r25, 12 */
label_800B48E4:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800B48E4u);   /* psq_l f1, 0(r3), 0, 0 */
label_800B48E8:;
    cpu->gpr[3] = cpu->gpr[1] + 196u;   /* addi r3,r1,196 */
label_800B48EC:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800B48ECu);   /* psq_st f1, 0(r3), 0, 0 */
label_800B48F0:;
    cpu->gpr[3] = cpu->gpr[22] + cpu->gpr[4];   /* add r3, r22, r4 */
label_800B48F4:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[24] * 12);   /* mulli r0, r24, 12 */
label_800B48F8:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)204, (f32)cpu->fpr[2]);   /* stfs f2,204(r1) */
label_800B48FC:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lfs f2,8(r3) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B4900:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800B4900u);   /* psq_l f1, 0(r3), 0, 0 */
label_800B4904:;
    cpu->gpr[3] = cpu->gpr[1] + 184u;   /* addi r3,r1,184 */
label_800B4908:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800B4908u);   /* psq_st f1, 0(r3), 0, 0 */
label_800B490C:;
    cpu->gpr[4] = cpu->gpr[22] + cpu->gpr[0];   /* add r4, r22, r0 */
label_800B4910:;
    cpu->gpr[3] = cpu->gpr[1] + 172u;   /* addi r3,r1,172 */
label_800B4914:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x800B4914u);   /* psq_l f1, 0(r4), 0, 0 */
label_800B4918:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)192, (f32)cpu->fpr[2]);   /* stfs f2,192(r1) */
label_800B491C:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lfs f2,8(r4) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B4920:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800B4920u);   /* psq_st f1, 0(r3), 0, 0 */
label_800B4924:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)180, (f32)cpu->fpr[2]);   /* stfs f2,180(r1) */
label_800B4928:;
    goto label_800B49C4;   /* b 0x800B49C4 */
label_800B492C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[14]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r14, 1 */
label_800B4930:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B49C4;   /* 4, 2, 0x800B49C4 */
label_800B4934:;
    cpu->downcount -= 37u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r0,12(r1) */
label_800B4938:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 8) & 0xFFFFFF00u;   /* rlwinm r0, r0, 8, 0, 23 */
label_800B493C:;
    cpu->gpr[3] = cpu->gpr[0] | 0x00000007u;   /* ori r3, r0, 0x0007 */
label_800B4940:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 16) & 0xFFFF0000u;   /* rlwinm r0, r3, 16, 0, 15 */
label_800B4944:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4948:;
    cpu->gqr[6] = cpu->gpr[0];   /* mtgqr6 */
label_800B494C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[26], 2) & 0x0003FFFCu;   /* rlwinm r0, r26, 2, 14, 29 */
label_800B4950:;
    cpu->gpr[0] = cpu->gpr[0] - cpu->gpr[26];   /* subf r0, r26, r0 */
label_800B4954:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r0, 1, 0, 30 */
label_800B4958:;
    cpu->gpr[3] = cpu->gpr[22] + cpu->gpr[0];   /* add r3, r22, r0 */
label_800B495C:;
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)0, true, 6u, false, 0x800B495Cu);   /* psq_l f0, 0(r3), 1, 6 */
label_800B4960:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)196, (f32)cpu->fpr[0]);   /* stfs f0,196(r1) */
label_800B4964:;
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)2, true, 6u, false, 0x800B4964u);   /* psq_l f0, 2(r3), 1, 6 */
label_800B4968:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)200, (f32)cpu->fpr[0]);   /* stfs f0,200(r1) */
label_800B496C:;
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)4, true, 6u, false, 0x800B496Cu);   /* psq_l f0, 4(r3), 1, 6 */
label_800B4970:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[25], 2) & 0x0003FFFCu;   /* rlwinm r0, r25, 2, 14, 29 */
label_800B4974:;
    cpu->gpr[0] = cpu->gpr[0] - cpu->gpr[25];   /* subf r0, r25, r0 */
label_800B4978:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)204, (f32)cpu->fpr[0]);   /* stfs f0,204(r1) */
label_800B497C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r0, 1, 0, 30 */
label_800B4980:;
    cpu->gpr[3] = cpu->gpr[22] + cpu->gpr[0];   /* add r3, r22, r0 */
label_800B4984:;
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)0, true, 6u, false, 0x800B4984u);   /* psq_l f0, 0(r3), 1, 6 */
label_800B4988:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)184, (f32)cpu->fpr[0]);   /* stfs f0,184(r1) */
label_800B498C:;
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)2, true, 6u, false, 0x800B498Cu);   /* psq_l f0, 2(r3), 1, 6 */
label_800B4990:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)188, (f32)cpu->fpr[0]);   /* stfs f0,188(r1) */
label_800B4994:;
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)4, true, 6u, false, 0x800B4994u);   /* psq_l f0, 4(r3), 1, 6 */
label_800B4998:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[24], 2) & 0x0003FFFCu;   /* rlwinm r0, r24, 2, 14, 29 */
label_800B499C:;
    cpu->gpr[0] = cpu->gpr[0] - cpu->gpr[24];   /* subf r0, r24, r0 */
label_800B49A0:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)192, (f32)cpu->fpr[0]);   /* stfs f0,192(r1) */
label_800B49A4:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r0, 1, 0, 30 */
label_800B49A8:;
    cpu->gpr[3] = cpu->gpr[22] + cpu->gpr[0];   /* add r3, r22, r0 */
label_800B49AC:;
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)0, true, 6u, false, 0x800B49ACu);   /* psq_l f0, 0(r3), 1, 6 */
label_800B49B0:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)172, (f32)cpu->fpr[0]);   /* stfs f0,172(r1) */
label_800B49B4:;
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)2, true, 6u, false, 0x800B49B4u);   /* psq_l f0, 2(r3), 1, 6 */
label_800B49B8:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)176, (f32)cpu->fpr[0]);   /* stfs f0,176(r1) */
label_800B49BC:;
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)4, true, 6u, false, 0x800B49BCu);   /* psq_l f0, 4(r3), 1, 6 */
label_800B49C0:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)180, (f32)cpu->fpr[0]);   /* stfs f0,180(r1) */
label_800B49C4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[23]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r23, 0 */
label_800B49C8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800B49FC;   /* 12, 2, 0x800B49FC */
label_800B49CC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[1] + 196u;   /* addi r4,r1,196 */
label_800B49D0:;
    cpu->gpr[3] = cpu->gpr[23];   /* or r3, r23, r23 */
label_800B49D4:;
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
label_800B49D8:;
    cpu->lr = 0x800B49DCu;   /* continuation of the call at 800B49D8 */
    return 0x805F93C0u;
label_800B49FC:;
    cpu->downcount -= 35u;   /* the chunk pays this on entry */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r31,-26380(r13) */
label_800B4A00:;
    cpu->gpr[3] = cpu->gpr[1] + 44u;   /* addi r3,r1,44 */
label_800B4A04:;
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)204);   /* lfs f5,204(r1) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_800B4A08:;
    cpu->gpr[4] = cpu->gpr[1] + 56u;   /* addi r4,r1,56 */
label_800B4A0C:;
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)276);   /* lfs f4,276(r31) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_800B4A10:;
    cpu->gpr[5] = cpu->gpr[1] + 68u;   /* addi r5,r1,68 */
label_800B4A14:;
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)192);   /* lfs f3,192(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800B4A18:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)180);   /* lfs f0,180(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4A1C:;
    ppc_fsubs(cpu, 12u, 5u, 4u);   /* fsubs f12, f5, f4 */
label_800B4A20:;
    ppc_fsubs(cpu, 9u, 3u, 5u);   /* fsubs f9, f3, f5 */
label_800B4A24:;
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)200);   /* lfs f6,200(r1) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
label_800B4A28:;
    ppc_fsubs(cpu, 7u, 0u, 5u);   /* fsubs f7, f0, f5 */
label_800B4A2C:;
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)272);   /* lfs f4,272(r31) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_800B4A30:;
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)268);   /* lfs f3,268(r31) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800B4A34:;
    ppc_fsubs(cpu, 11u, 6u, 4u);   /* fsubs f11, f6, f4 */
label_800B4A38:;
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)196);   /* lfs f5,196(r1) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_800B4A3C:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)188);   /* lfs f0,188(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4A40:;
    ppc_fsubs(cpu, 10u, 5u, 3u);   /* fsubs f10, f5, f3 */
label_800B4A44:;
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)184);   /* lfs f4,184(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_800B4A48:;
    ppc_fsubs(cpu, 8u, 0u, 6u);   /* fsubs f8, f0, f6 */
label_800B4A4C:;
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)176);   /* lfs f3,176(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800B4A50:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)172);   /* lfs f0,172(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4A54:;
    ppc_fsubs(cpu, 4u, 4u, 5u);   /* fsubs f4, f4, f5 */
label_800B4A58:;
    ppc_fsubs(cpu, 3u, 3u, 6u);   /* fsubs f3, f3, f6 */
label_800B4A5C:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[10]);   /* stfs f10,32(r1) */
label_800B4A60:;
    ppc_fsubs(cpu, 0u, 0u, 5u);   /* fsubs f0, f0, f5 */
label_800B4A64:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[11]);   /* stfs f11,36(r1) */
label_800B4A68:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[12]);   /* stfs f12,40(r1) */
label_800B4A6C:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[4]);   /* stfs f4,44(r1) */
label_800B4A70:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[8]);   /* stfs f8,48(r1) */
label_800B4A74:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[9]);   /* stfs f9,52(r1) */
label_800B4A78:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)56, (f32)cpu->fpr[0]);   /* stfs f0,56(r1) */
label_800B4A7C:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)60, (f32)cpu->fpr[3]);   /* stfs f3,60(r1) */
label_800B4A80:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)64, (f32)cpu->fpr[7]);   /* stfs f7,64(r1) */
label_800B4A84:;
    cpu->lr = 0x800B4A88u;   /* continuation of the call at 800B4A84 */
    return 0x805F99B0u;
label_800B4A94:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[31], true);   /* fcmpo cr0, f1, f31 */
label_800B4A98:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800B4DD4;   /* 4, 0, 0x800B4DD4 */
label_800B4A9C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_800B4AA0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)480);   /* lwz r0,480(r3) */
label_800B4AA4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800B4AA8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800B53F4;   /* 12, 2, 0x800B53F4 */
label_800B4AAC:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fcmp(cpu, 0u, cpu->fpr[31], cpu->fpr[28], true);   /* fcmpo cr0, f31, f28 */
label_800B4AB0:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)144, (f32)cpu->fpr[31]);   /* stfs f31,144(r1) */
label_800B4AB4:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)148, (f32)cpu->fpr[28]);   /* stfs f28,148(r1) */
label_800B4AB8:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)152, (f32)cpu->fpr[31]);   /* stfs f31,152(r1) */
label_800B4ABC:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)156, (f32)cpu->fpr[28]);   /* stfs f28,156(r1) */
label_800B4AC0:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4AC4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4AD0;   /* 4, 2, 0x800B4AD0 */
label_800B4AC8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[17] = 255u;   /* li r17,255 */
label_800B4ACC:;
    goto label_800B4AF0;   /* b 0x800B4AF0 */
label_800B4AD0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fcmp(cpu, 0u, cpu->fpr[31], cpu->fpr[31], true);   /* fcmpo cr0, f31, f31 */
label_800B4AD4:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4AD8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4AE4;   /* 4, 2, 0x800B4AE4 */
label_800B4ADC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4AE0:;
    goto label_800B4AEC;   /* b 0x800B4AEC */
label_800B4AE4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[31], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f31, f30 */
label_800B4AE8:;
    cpu->lr = 0x800B4AECu;   /* continuation of the call at 800B4AE8 */
    return 0x80695D84u;
label_800B4AEC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[17] = cpu->gpr[3];   /* or r17, r3, r3 */
label_800B4AF0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)148);   /* lfs f0,148(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4AF4:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4AF8:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4AFC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4B08;   /* 4, 2, 0x800B4B08 */
label_800B4B00:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[16] = 255u;   /* li r16,255 */
label_800B4B04:;
    goto label_800B4B28;   /* b 0x800B4B28 */
label_800B4B08:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4B0C:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4B10:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4B1C;   /* 4, 2, 0x800B4B1C */
label_800B4B14:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4B18:;
    goto label_800B4B24;   /* b 0x800B4B24 */
label_800B4B1C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4B20:;
    cpu->lr = 0x800B4B24u;   /* continuation of the call at 800B4B20 */
    return 0x80695D84u;
label_800B4B24:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[16] = cpu->gpr[3];   /* or r16, r3, r3 */
label_800B4B28:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)152);   /* lfs f0,152(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4B2C:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4B30:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4B34:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4B40;   /* 4, 2, 0x800B4B40 */
label_800B4B38:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[15] = 255u;   /* li r15,255 */
label_800B4B3C:;
    goto label_800B4B60;   /* b 0x800B4B60 */
label_800B4B40:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4B44:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4B48:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4B54;   /* 4, 2, 0x800B4B54 */
label_800B4B4C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4B50:;
    goto label_800B4B5C;   /* b 0x800B4B5C */
label_800B4B54:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4B58:;
    cpu->lr = 0x800B4B5Cu;   /* continuation of the call at 800B4B58 */
    return 0x80695D84u;
label_800B4B5C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[15] = cpu->gpr[3];   /* or r15, r3, r3 */
label_800B4B60:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)156);   /* lfs f0,156(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4B64:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4B68:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4B6C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4B78;   /* 4, 2, 0x800B4B78 */
label_800B4B70:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 255u;   /* li r3,255 */
label_800B4B74:;
    goto label_800B4B94;   /* b 0x800B4B94 */
label_800B4B78:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4B7C:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4B80:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4B8C;   /* 4, 2, 0x800B4B8C */
label_800B4B84:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4B88:;
    goto label_800B4B94;   /* b 0x800B4B94 */
label_800B4B8C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4B90:;
    cpu->lr = 0x800B4B94u;   /* continuation of the call at 800B4B90 */
    return 0x80695D84u;
label_800B4B94:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[17], 16) & 0xFFFF0000u;   /* rlwinm r0, r17, 16, 0, 15 */
label_800B4B98:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 24) & 0xFF000000u;   /* rlwinm r3, r3, 24, 0, 7 */
label_800B4B9C:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4BA0:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30296);   /* lfs f1,-30296(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800B4BA4:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[16], 8) & 0xFFFFFF00u;   /* rlwinm r3, r16, 8, 0, 23 */
label_800B4BA8:;
    cpu->gpr[4] = cpu->gpr[1] + 196u;   /* addi r4,r1,196 */
label_800B4BAC:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4BB0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_800B4BB4:;
    cpu->gpr[6] = cpu->gpr[15] | cpu->gpr[0];   /* or r6, r15, r0 */
label_800B4BB8:;
    cpu->gpr[5] = cpu->gpr[1] + 184u;   /* addi r5,r1,184 */
label_800B4BBC:;
    cpu->lr = 0x800B4BC0u;   /* continuation of the call at 800B4BBC */
    return 0x80063764u;
label_800B4DD4:;
    cpu->downcount -= 20u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 196u;   /* addi r3,r1,196 */
label_800B4DD8:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r4,24(r1) */
label_800B4DDC:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800B4DDCu);   /* psq_l f1, 0(r3), 0, 0 */
label_800B4DE0:;
    cpu->gpr[3] = cpu->gpr[1] + 184u;   /* addi r3,r1,184 */
label_800B4DE4:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)204);   /* lfs f2,204(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B4DE8:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x800B4DE8u);   /* psq_st f1, 0(r4), 0, 0 */
label_800B4DEC:;
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)8, (f32)cpu->fpr[2]);   /* stfs f2,8(r4) */
label_800B4DF0:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800B4DF0u);   /* psq_l f1, 0(r3), 0, 0 */
label_800B4DF4:;
    cpu->gpr[3] = cpu->gpr[1] + 172u;   /* addi r3,r1,172 */
label_800B4DF8:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)192);   /* lfs f2,192(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B4DFC:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)12, false, 0u, false, 0x800B4DFCu);   /* psq_st f1, 12(r4), 0, 0 */
label_800B4E00:;
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)20, (f32)cpu->fpr[2]);   /* stfs f2,20(r4) */
label_800B4E04:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)180);   /* lfs f2,180(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B4E08:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800B4E08u);   /* psq_l f1, 0(r3), 0, 0 */
label_800B4E0C:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x800B4E0Cu);   /* psq_st f1, 24(r4), 0, 0 */
label_800B4E10:;
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)32, (f32)cpu->fpr[2]);   /* stfs f2,32(r4) */
label_800B4E14:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_800B4E18:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)480);   /* lwz r0,480(r3) */
label_800B4E1C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800B4E20:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800B5148;   /* 12, 2, 0x800B5148 */
label_800B4E24:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fcmp(cpu, 0u, cpu->fpr[28], cpu->fpr[28], true);   /* fcmpo cr0, f28, f28 */
label_800B4E28:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)128, (f32)cpu->fpr[28]);   /* stfs f28,128(r1) */
label_800B4E2C:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)132, (f32)cpu->fpr[28]);   /* stfs f28,132(r1) */
label_800B4E30:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)136, (f32)cpu->fpr[28]);   /* stfs f28,136(r1) */
label_800B4E34:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)140, (f32)cpu->fpr[28]);   /* stfs f28,140(r1) */
label_800B4E38:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4E3C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4E48;   /* 4, 2, 0x800B4E48 */
label_800B4E40:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[17] = 255u;   /* li r17,255 */
label_800B4E44:;
    goto label_800B4E68;   /* b 0x800B4E68 */
label_800B4E48:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fcmp(cpu, 0u, cpu->fpr[28], cpu->fpr[31], true);   /* fcmpo cr0, f28, f31 */
label_800B4E4C:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4E50:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4E5C;   /* 4, 2, 0x800B4E5C */
label_800B4E54:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4E58:;
    goto label_800B4E64;   /* b 0x800B4E64 */
label_800B4E5C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[28], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f28, f30 */
label_800B4E60:;
    cpu->lr = 0x800B4E64u;   /* continuation of the call at 800B4E60 */
    return 0x80695D84u;
label_800B4E64:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[17] = cpu->gpr[3];   /* or r17, r3, r3 */
label_800B4E68:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lfs f0,132(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4E6C:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4E70:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4E74:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4E80;   /* 4, 2, 0x800B4E80 */
label_800B4E78:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[16] = 255u;   /* li r16,255 */
label_800B4E7C:;
    goto label_800B4EA0;   /* b 0x800B4EA0 */
label_800B4E80:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4E84:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4E88:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4E94;   /* 4, 2, 0x800B4E94 */
label_800B4E8C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4E90:;
    goto label_800B4E9C;   /* b 0x800B4E9C */
label_800B4E94:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4E98:;
    cpu->lr = 0x800B4E9Cu;   /* continuation of the call at 800B4E98 */
    return 0x80695D84u;
label_800B4E9C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[16] = cpu->gpr[3];   /* or r16, r3, r3 */
label_800B4EA0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)136);   /* lfs f0,136(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4EA4:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4EA8:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4EAC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4EB8;   /* 4, 2, 0x800B4EB8 */
label_800B4EB0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[15] = 255u;   /* li r15,255 */
label_800B4EB4:;
    goto label_800B4ED8;   /* b 0x800B4ED8 */
label_800B4EB8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4EBC:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4EC0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4ECC;   /* 4, 2, 0x800B4ECC */
label_800B4EC4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4EC8:;
    goto label_800B4ED4;   /* b 0x800B4ED4 */
label_800B4ECC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4ED0:;
    cpu->lr = 0x800B4ED4u;   /* continuation of the call at 800B4ED0 */
    return 0x80695D84u;
label_800B4ED4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[15] = cpu->gpr[3];   /* or r15, r3, r3 */
label_800B4ED8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lfs f0,140(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4EDC:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4EE0:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4EE4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4EF0;   /* 4, 2, 0x800B4EF0 */
label_800B4EE8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 255u;   /* li r3,255 */
label_800B4EEC:;
    goto label_800B4F0C;   /* b 0x800B4F0C */
label_800B4EF0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4EF4:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4EF8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4F04;   /* 4, 2, 0x800B4F04 */
label_800B4EFC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4F00:;
    goto label_800B4F0C;   /* b 0x800B4F0C */
label_800B4F04:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4F08:;
    cpu->lr = 0x800B4F0Cu;   /* continuation of the call at 800B4F08 */
    return 0x80695D84u;
label_800B4F0C:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[17], 16) & 0xFFFF0000u;   /* rlwinm r0, r17, 16, 0, 15 */
label_800B4F10:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 24) & 0xFF000000u;   /* rlwinm r3, r3, 24, 0, 7 */
label_800B4F14:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4F18:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30296);   /* lfs f1,-30296(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800B4F1C:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[16], 8) & 0xFFFFFF00u;   /* rlwinm r3, r16, 8, 0, 23 */
label_800B4F20:;
    cpu->gpr[4] = cpu->gpr[1] + 196u;   /* addi r4,r1,196 */
label_800B4F24:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4F28:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_800B4F2C:;
    cpu->gpr[6] = cpu->gpr[15] | cpu->gpr[0];   /* or r6, r15, r0 */
label_800B4F30:;
    cpu->gpr[5] = cpu->gpr[1] + 184u;   /* addi r5,r1,184 */
label_800B4F34:;
    cpu->lr = 0x800B4F38u;   /* continuation of the call at 800B4F34 */
    return 0x80063764u;
label_800B5148:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r0,16(r1) */
label_800B514C:;
    cpu->gpr[15] = 3u;   /* li r15,3 */
label_800B5150:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800B5154:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800B522C;   /* 12, 2, 0x800B522C */
label_800B5158:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[16] = cpu->gpr[31] + 664u;   /* addi r16,r31,664 */
label_800B515C:;
    cpu->gpr[17] = 0u;   /* li r17,0 */
label_800B5160:;
    goto label_800B51B8;   /* b 0x800B51B8 */
label_800B5164:;
    cpu->downcount -= 18u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[17] + 1u;   /* addi r0,r17,1 */
label_800B5168:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[17], 1) & 0x00000001u;   /* rlwinm r6, r17, 1, 31, 31 */
label_800B516C:;
    cpu->gpr[3] = cpu->gpr[17] & 0x00000001u;   /* rlwinm r3,r17,0,31,31 */
label_800B5170:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[18]);   /* stw r18,20(r1) */
label_800B5174:;
    cpu->gpr[5] = cpu->gpr[3] ^ cpu->gpr[6];   /* xor r5, r3, r6 */
label_800B5178:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r4, r0, 1, 31, 31 */
label_800B517C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000001u;   /* rlwinm r0,r0,0,31,31 */
label_800B5180:;
    cpu->gpr[3] = cpu->gpr[16];   /* or r3, r16, r16 */
label_800B5184:;
    cpu->gpr[0] = cpu->gpr[0] ^ cpu->gpr[4];   /* xor r0, r0, r4 */
label_800B5188:;
    cpu->gpr[6] = cpu->gpr[5] - cpu->gpr[6];   /* subf r6, r6, r5 */
label_800B518C:;
    cpu->gpr[0] = cpu->gpr[0] - cpu->gpr[4];   /* subf r0, r4, r0 */
label_800B5190:;
    cpu->gpr[5] = cpu->gpr[15];   /* or r5, r15, r15 */
label_800B5194:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[6], 2) & 0xFFFFFFFCu;   /* rlwinm r4, r6, 2, 0, 29 */
label_800B5198:;
    cpu->gpr[7] = cpu->gpr[1] + 20u;   /* addi r7,r1,20 */
label_800B519C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_800B51A0:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[19] + cpu->gpr[4]);   /* lwzx r4, r19, r4 */
label_800B51A4:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[19] + cpu->gpr[0]);   /* lwzx r6, r19, r0 */
label_800B51A8:;
    cpu->lr = 0x800B51ACu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800B4390u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x800B4390u, &tls_cyc);   /* in-block call 0x800B4390 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED: hand it over */ }
    if (tls_native_call_continuation(cpu, 0x800B51ACu))
        return 0x800B51ACu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_800B51AC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[15] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r15,20(r1) */
label_800B51B0:;
    cpu->gpr[16] = cpu->gpr[16] + 16u;   /* addi r16,r16,16 */
label_800B51B4:;
    cpu->gpr[17] = cpu->gpr[17] + 1u;   /* addi r17,r17,1 */
label_800B51B8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[17]); s32 val_b = (s32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r17, 6 */
label_800B51BC:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800B51C8;   /* 4, 0, 0x800B51C8 */
label_800B51C0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[15]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r15, 3 */
label_800B51C4:;
    if ((cpu->cr & 0x80000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800B5164u;   /* loop yield: hand the head back */
        goto label_800B5164;
    }   /* 4, 0, 0x800B5164 */
label_800B51C8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[15]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r15, 3 */
label_800B51CC:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_800B53F4;   /* 12, 0, 0x800B53F4 */
label_800B51D0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[17] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r17,24(r1) */
label_800B51D4:;
    cpu->gpr[24] = 0u;   /* li r24,0 */
label_800B51D8:;
    cpu->gpr[16] = 0u;   /* li r16,0 */
label_800B51DC:;
    goto label_800B5220;   /* b 0x800B5220 */
label_800B51E0:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[17] + cpu->gpr[16];   /* add r3, r17, r16 */
label_800B51E4:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
label_800B51E8:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800B51E8u);   /* psq_l f1, 0(r3), 0, 0 */
label_800B51EC:;
    cpu->gpr[5] = cpu->gpr[30];   /* or r5, r30, r30 */
label_800B51F0:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lfs f2,8(r3) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B51F4:;
    cpu->gpr[3] = cpu->gpr[1] + 116u;   /* addi r3,r1,116 */
label_800B51F8:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)168, (f32)cpu->fpr[2]);   /* stfs f2,168(r1) */
label_800B51FC:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x800B51FCu);   /* psq_st f1, 0(r30), 0, 0 */
label_800B5200:;
    cpu->lr = 0x800B5204u;   /* continuation of the call at 800B5200 */
    return 0x800BFAC8u;
label_800B5220:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(cpu->gpr[15]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r24, r15 */
label_800B5224:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800B51E0u;   /* loop yield: hand the head back */
        goto label_800B51E0;
    }   /* 12, 0, 0x800B51E0 */
label_800B5228:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_800B53E4;   /* b 0x800B53E4 */
label_800B522C:;
    cpu->downcount -= 22u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[26], 28) & 0xF0000000u;   /* rlwinm r0, r26, 28, 0, 3 */
label_800B5230:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[26], 1) & 0x00000001u;   /* rlwinm r3, r26, 1, 31, 31 */
label_800B5234:;
    cpu->gpr[0] = cpu->gpr[0] - cpu->gpr[3];   /* subf r0, r3, r0 */
label_800B5238:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[25], 28) & 0xF0000000u;   /* rlwinm r5, r25, 28, 0, 3 */
label_800B523C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 4) & 0xFFFFFFFFu;   /* rlwinm r0, r0, 4, 0, 31 */
label_800B5240:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[25], 1) & 0x00000001u;   /* rlwinm r6, r25, 1, 31, 31 */
label_800B5244:;
    cpu->gpr[7] = cpu->gpr[0] + cpu->gpr[3];   /* add r7, r0, r3 */
label_800B5248:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[24], 28) & 0xF0000000u;   /* rlwinm r3, r24, 28, 0, 3 */
label_800B524C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[7], 1) & 0x0001FFFEu;   /* rlwinm r0, r7, 1, 15, 30 */
label_800B5250:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[24], 1) & 0x00000001u;   /* rlwinm r4, r24, 1, 31, 31 */
label_800B5254:;
    cpu->gpr[0] = mem_read16(cpu, cpu->gpr[28] + cpu->gpr[0]);   /* lhzx r0, r28, r0 */
label_800B5258:;
    cpu->gpr[5] = cpu->gpr[5] - cpu->gpr[6];   /* subf r5, r6, r5 */
label_800B525C:;
    cpu->gpr[3] = cpu->gpr[3] - cpu->gpr[4];   /* subf r3, r4, r3 */
label_800B5260:;
    cpu->gpr[16] = cpu->gpr[7] & 0x0000FFFFu;   /* rlwinm r16,r7,0,16,31 */
label_800B5264:;
    { u32 val_a = (u32)(cpu->gpr[26]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r26, r0 */
label_800B5268:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[5], 4) & 0xFFFFFFFFu;   /* rlwinm r5, r5, 4, 0, 31 */
label_800B526C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 4) & 0xFFFFFFFFu;   /* rlwinm r0, r3, 4, 0, 31 */
label_800B5270:;
    cpu->gpr[3] = cpu->gpr[5] + cpu->gpr[6];   /* add r3, r5, r6 */
label_800B5274:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[4];   /* add r0, r0, r4 */
label_800B5278:;
    cpu->gpr[17] = cpu->gpr[3] & 0x0000FFFFu;   /* rlwinm r17,r3,0,16,31 */
label_800B527C:;
    cpu->gpr[31] = cpu->gpr[0] & 0x0000FFFFu;   /* rlwinm r31,r0,0,16,31 */
label_800B5280:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B52A4;   /* 4, 2, 0x800B52A4 */
label_800B5284:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[16] * 12);   /* mulli r0, r16, 12 */
label_800B5288:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r3,24(r1) */
label_800B528C:;
    cpu->gpr[4] = cpu->gpr[20] + cpu->gpr[0];   /* add r4, r20, r0 */
label_800B5290:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lfs f2,8(r4) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B5294:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x800B5294u);   /* psq_l f1, 0(r4), 0, 0 */
label_800B5298:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800B5298u);   /* psq_st f1, 0(r3), 0, 0 */
label_800B529C:;
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)8, (f32)cpu->fpr[2]);   /* stfs f2,8(r3) */
label_800B52A0:;
    goto label_800B52EC;   /* b 0x800B52EC */
label_800B52A4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
label_800B52A8:;
    cpu->gpr[3] = cpu->gpr[1] + 104u;   /* addi r3,r1,104 */
label_800B52AC:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r5,24(r1) */
label_800B52B0:;
    cpu->lr = 0x800B52B4u;   /* continuation of the call at 800B52B0 */
    return 0x800BFAC8u;
label_800B52EC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[17], 1) & 0x0001FFFEu;   /* rlwinm r0, r17, 1, 15, 30 */
label_800B52F0:;
    cpu->gpr[0] = mem_read16(cpu, cpu->gpr[28] + cpu->gpr[0]);   /* lhzx r0, r28, r0 */
label_800B52F4:;
    { u32 val_a = (u32)(cpu->gpr[25]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r25, r0 */
label_800B52F8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B531C;   /* 4, 2, 0x800B531C */
label_800B52FC:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[17] * 12);   /* mulli r0, r17, 12 */
label_800B5300:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r3,24(r1) */
label_800B5304:;
    cpu->gpr[4] = cpu->gpr[20] + cpu->gpr[0];   /* add r4, r20, r0 */
label_800B5308:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lfs f2,8(r4) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B530C:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x800B530Cu);   /* psq_l f1, 0(r4), 0, 0 */
label_800B5310:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)12, false, 0u, false, 0x800B5310u);   /* psq_st f1, 12(r3), 0, 0 */
label_800B5314:;
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)20, (f32)cpu->fpr[2]);   /* stfs f2,20(r3) */
label_800B5318:;
    goto label_800B5368;   /* b 0x800B5368 */
label_800B531C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r5,24(r1) */
label_800B5320:;
    cpu->gpr[3] = cpu->gpr[1] + 92u;   /* addi r3,r1,92 */
label_800B5324:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
label_800B5328:;
    cpu->gpr[5] = cpu->gpr[5] + 12u;   /* addi r5,r5,12 */
label_800B532C:;
    cpu->lr = 0x800B5330u;   /* continuation of the call at 800B532C */
    return 0x800BFAC8u;
label_800B5368:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[31], 1) & 0x0001FFFEu;   /* rlwinm r0, r31, 1, 15, 30 */
label_800B536C:;
    cpu->gpr[0] = mem_read16(cpu, cpu->gpr[28] + cpu->gpr[0]);   /* lhzx r0, r28, r0 */
label_800B5370:;
    { u32 val_a = (u32)(cpu->gpr[24]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r24, r0 */
label_800B5374:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B5398;   /* 4, 2, 0x800B5398 */
label_800B5378:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[31] * 12);   /* mulli r0, r31, 12 */
label_800B537C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r3,24(r1) */
label_800B5380:;
    cpu->gpr[4] = cpu->gpr[20] + cpu->gpr[0];   /* add r4, r20, r0 */
label_800B5384:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lfs f2,8(r4) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B5388:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x800B5388u);   /* psq_l f1, 0(r4), 0, 0 */
label_800B538C:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x800B538Cu);   /* psq_st f1, 24(r3), 0, 0 */
label_800B5390:;
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)32, (f32)cpu->fpr[2]);   /* stfs f2,32(r3) */
label_800B5394:;
    goto label_800B53E4;   /* b 0x800B53E4 */
label_800B5398:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r5,24(r1) */
label_800B539C:;
    cpu->gpr[3] = cpu->gpr[1] + 80u;   /* addi r3,r1,80 */
label_800B53A0:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
label_800B53A4:;
    cpu->gpr[5] = cpu->gpr[5] + 24u;   /* addi r5,r5,24 */
label_800B53A8:;
    cpu->lr = 0x800B53ACu;   /* continuation of the call at 800B53A8 */
    return 0x800BFAC8u;
label_800B53E4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r4,24(r1) */
label_800B53E8:;
    cpu->gpr[5] = cpu->gpr[15];   /* or r5, r15, r15 */
label_800B53EC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r3,8(r1) */
label_800B53F0:;
    cpu->lr = 0x800B53F4u;   /* the chunk's bl */
    goto label_800B5528;   /* INLINED: the callee cannot return, so its code is in this region */
label_800B53F4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[27] = cpu->gpr[27] + 1u;   /* addi r27,r27,1 */
label_800B53F8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)208);   /* lwz r0,208(r1) */
label_800B53FC:;
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r27, r0 */
label_800B5400:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800B48BCu;   /* loop yield: hand the head back */
        goto label_800B48BC;
    }   /* 12, 0, 0x800B48BC */
label_800B5404:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 288u;   /* addi r11,r1,288 */
label_800B5408:;
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)344, false, 0u, false, 0x800B5408u);   /* psq_l f31, 344(r1), 0, 0 */
label_800B540C:;
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)336);   /* lfd f31,336(r1) */
label_800B5410:;
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)328, false, 0u, false, 0x800B5410u);   /* psq_l f30, 328(r1), 0, 0 */
label_800B5414:;
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)320);   /* lfd f30,320(r1) */
label_800B5418:;
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)312, false, 0u, false, 0x800B5418u);   /* psq_l f29, 312(r1), 0, 0 */
label_800B541C:;
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)304);   /* lfd f29,304(r1) */
label_800B5420:;
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)296, false, 0u, false, 0x800B5420u);   /* psq_l f28, 296(r1), 0, 0 */
label_800B5424:;
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)288);   /* lfd f28,288(r1) */
label_800B5428:;
    cpu->lr = 0x800B542Cu;   /* continuation of the call at 800B5428 */
    return 0x80695EC4u;
label_800B5528:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-224; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -224(r1) */
label_800B552C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800B5530:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)228, cpu->gpr[0]);   /* stw r0,228(r1) */
label_800B5534:;
    cpu->gpr[11] = cpu->gpr[1] + 208u;   /* addi r11,r1,208 */
label_800B5538:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)208, cpu->fpr[31]);   /* stfd f31,208(r1) */
label_800B553C:;
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)216, false, 0u, false, 0x800B553Cu);   /* psq_st f31, 216(r1), 0, 0 */
label_800B5540:;
    cpu->lr = 0x800B5544u;   /* continuation of the call at 800B5540 */
    return 0x80695E9Cu;
}

u32 tls_native_fn_800B4AEC(CPUState* cpu) {
    goto label_800B4AEC;   /* the region is a graph: enter at the row's pc */
label_800B4AEC:;
    cpu->gpr[17] = cpu->gpr[3];   /* or r17, r3, r3 */
label_800B4AF0:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)148);   /* lfs f0,148(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4AF4:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4AF8:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4AFC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4B08;   /* 4, 2, 0x800B4B08 */
label_800B4B00:;
    cpu->gpr[16] = 255u;   /* li r16,255 */
label_800B4B04:;
    goto label_800B4B28;   /* b 0x800B4B28 */
label_800B4B08:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4B0C:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4B10:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4B1C;   /* 4, 2, 0x800B4B1C */
label_800B4B14:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4B18:;
    goto label_800B4B24;   /* b 0x800B4B24 */
label_800B4B1C:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4B20:;
    cpu->lr = 0x800B4B24u;   /* continuation of the call at 800B4B20 */
    return 0x80695D84u;
label_800B4B24:;
    cpu->gpr[16] = cpu->gpr[3];   /* or r16, r3, r3 */
label_800B4B28:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)152);   /* lfs f0,152(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4B2C:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4B30:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4B34:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4B40;   /* 4, 2, 0x800B4B40 */
label_800B4B38:;
    cpu->gpr[15] = 255u;   /* li r15,255 */
label_800B4B3C:;
    goto label_800B4B60;   /* b 0x800B4B60 */
label_800B4B40:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4B44:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4B48:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4B54;   /* 4, 2, 0x800B4B54 */
label_800B4B4C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4B50:;
    goto label_800B4B5C;   /* b 0x800B4B5C */
label_800B4B54:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4B58:;
    cpu->lr = 0x800B4B5Cu;   /* continuation of the call at 800B4B58 */
    return 0x80695D84u;
label_800B4B5C:;
    cpu->gpr[15] = cpu->gpr[3];   /* or r15, r3, r3 */
label_800B4B60:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)156);   /* lfs f0,156(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4B64:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4B68:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4B6C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4B78;   /* 4, 2, 0x800B4B78 */
label_800B4B70:;
    cpu->gpr[3] = 255u;   /* li r3,255 */
label_800B4B74:;
    goto label_800B4B94;   /* b 0x800B4B94 */
label_800B4B78:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4B7C:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4B80:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4B8C;   /* 4, 2, 0x800B4B8C */
label_800B4B84:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4B88:;
    goto label_800B4B94;   /* b 0x800B4B94 */
label_800B4B8C:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4B90:;
    cpu->lr = 0x800B4B94u;   /* continuation of the call at 800B4B90 */
    return 0x80695D84u;
label_800B4B94:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[17], 16) & 0xFFFF0000u;   /* rlwinm r0, r17, 16, 0, 15 */
label_800B4B98:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 24) & 0xFF000000u;   /* rlwinm r3, r3, 24, 0, 7 */
label_800B4B9C:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4BA0:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30296);   /* lfs f1,-30296(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800B4BA4:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[16], 8) & 0xFFFFFF00u;   /* rlwinm r3, r16, 8, 0, 23 */
label_800B4BA8:;
    cpu->gpr[4] = cpu->gpr[1] + 196u;   /* addi r4,r1,196 */
label_800B4BAC:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4BB0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_800B4BB4:;
    cpu->gpr[6] = cpu->gpr[15] | cpu->gpr[0];   /* or r6, r15, r0 */
label_800B4BB8:;
    cpu->gpr[5] = cpu->gpr[1] + 184u;   /* addi r5,r1,184 */
label_800B4BBC:;
    cpu->lr = 0x800B4BC0u;   /* continuation of the call at 800B4BBC */
    return 0x80063764u;
}

u32 tls_native_fn_800B4B24(CPUState* cpu) {
    goto label_800B4B24;   /* the region is a graph: enter at the row's pc */
label_800B4B24:;
    cpu->gpr[16] = cpu->gpr[3];   /* or r16, r3, r3 */
label_800B4B28:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)152);   /* lfs f0,152(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4B2C:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4B30:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4B34:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4B40;   /* 4, 2, 0x800B4B40 */
label_800B4B38:;
    cpu->gpr[15] = 255u;   /* li r15,255 */
label_800B4B3C:;
    goto label_800B4B60;   /* b 0x800B4B60 */
label_800B4B40:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4B44:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4B48:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4B54;   /* 4, 2, 0x800B4B54 */
label_800B4B4C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4B50:;
    goto label_800B4B5C;   /* b 0x800B4B5C */
label_800B4B54:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4B58:;
    cpu->lr = 0x800B4B5Cu;   /* continuation of the call at 800B4B58 */
    return 0x80695D84u;
label_800B4B5C:;
    cpu->gpr[15] = cpu->gpr[3];   /* or r15, r3, r3 */
label_800B4B60:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)156);   /* lfs f0,156(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4B64:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4B68:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4B6C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4B78;   /* 4, 2, 0x800B4B78 */
label_800B4B70:;
    cpu->gpr[3] = 255u;   /* li r3,255 */
label_800B4B74:;
    goto label_800B4B94;   /* b 0x800B4B94 */
label_800B4B78:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4B7C:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4B80:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4B8C;   /* 4, 2, 0x800B4B8C */
label_800B4B84:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4B88:;
    goto label_800B4B94;   /* b 0x800B4B94 */
label_800B4B8C:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4B90:;
    cpu->lr = 0x800B4B94u;   /* continuation of the call at 800B4B90 */
    return 0x80695D84u;
label_800B4B94:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[17], 16) & 0xFFFF0000u;   /* rlwinm r0, r17, 16, 0, 15 */
label_800B4B98:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 24) & 0xFF000000u;   /* rlwinm r3, r3, 24, 0, 7 */
label_800B4B9C:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4BA0:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30296);   /* lfs f1,-30296(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800B4BA4:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[16], 8) & 0xFFFFFF00u;   /* rlwinm r3, r16, 8, 0, 23 */
label_800B4BA8:;
    cpu->gpr[4] = cpu->gpr[1] + 196u;   /* addi r4,r1,196 */
label_800B4BAC:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4BB0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_800B4BB4:;
    cpu->gpr[6] = cpu->gpr[15] | cpu->gpr[0];   /* or r6, r15, r0 */
label_800B4BB8:;
    cpu->gpr[5] = cpu->gpr[1] + 184u;   /* addi r5,r1,184 */
label_800B4BBC:;
    cpu->lr = 0x800B4BC0u;   /* continuation of the call at 800B4BBC */
    return 0x80063764u;
}

u32 tls_native_fn_800B4B5C(CPUState* cpu) {
    goto label_800B4B5C;   /* the region is a graph: enter at the row's pc */
label_800B4B5C:;
    cpu->gpr[15] = cpu->gpr[3];   /* or r15, r3, r3 */
label_800B4B60:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)156);   /* lfs f0,156(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4B64:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4B68:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4B6C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4B78;   /* 4, 2, 0x800B4B78 */
label_800B4B70:;
    cpu->gpr[3] = 255u;   /* li r3,255 */
label_800B4B74:;
    goto label_800B4B94;   /* b 0x800B4B94 */
label_800B4B78:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4B7C:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4B80:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4B8C;   /* 4, 2, 0x800B4B8C */
label_800B4B84:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4B88:;
    goto label_800B4B94;   /* b 0x800B4B94 */
label_800B4B8C:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4B90:;
    cpu->lr = 0x800B4B94u;   /* continuation of the call at 800B4B90 */
    return 0x80695D84u;
label_800B4B94:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[17], 16) & 0xFFFF0000u;   /* rlwinm r0, r17, 16, 0, 15 */
label_800B4B98:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 24) & 0xFF000000u;   /* rlwinm r3, r3, 24, 0, 7 */
label_800B4B9C:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4BA0:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30296);   /* lfs f1,-30296(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800B4BA4:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[16], 8) & 0xFFFFFF00u;   /* rlwinm r3, r16, 8, 0, 23 */
label_800B4BA8:;
    cpu->gpr[4] = cpu->gpr[1] + 196u;   /* addi r4,r1,196 */
label_800B4BAC:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4BB0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_800B4BB4:;
    cpu->gpr[6] = cpu->gpr[15] | cpu->gpr[0];   /* or r6, r15, r0 */
label_800B4BB8:;
    cpu->gpr[5] = cpu->gpr[1] + 184u;   /* addi r5,r1,184 */
label_800B4BBC:;
    cpu->lr = 0x800B4BC0u;   /* continuation of the call at 800B4BBC */
    return 0x80063764u;
}

u32 tls_native_fn_800B4B94(CPUState* cpu) {
    cpu->gpr[0] = tls_rotl32(cpu->gpr[17], 16) & 0xFFFF0000u;   /* rlwinm r0, r17, 16, 0, 15 */
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 24) & 0xFF000000u;   /* rlwinm r3, r3, 24, 0, 7 */
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30296);   /* lfs f1,-30296(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = tls_rotl32(cpu->gpr[16], 8) & 0xFFFFFF00u;   /* rlwinm r3, r16, 8, 0, 23 */
    cpu->gpr[4] = cpu->gpr[1] + 196u;   /* addi r4,r1,196 */
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
    cpu->gpr[6] = cpu->gpr[15] | cpu->gpr[0];   /* or r6, r15, r0 */
    cpu->gpr[5] = cpu->gpr[1] + 184u;   /* addi r5,r1,184 */
    cpu->lr = 0x800B4BC0u;
    return 0x80063764u;
}

u32 tls_native_fn_800B4BC0(CPUState* cpu) {
    goto label_800B4BC0;   /* the region is a graph: enter at the row's pc */
label_800B4BC0:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lfs f0,144(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4BC4:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4BC8:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4BCC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4BD8;   /* 4, 2, 0x800B4BD8 */
label_800B4BD0:;
    cpu->gpr[17] = 255u;   /* li r17,255 */
label_800B4BD4:;
    goto label_800B4BF8;   /* b 0x800B4BF8 */
label_800B4BD8:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4BDC:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4BE0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4BEC;   /* 4, 2, 0x800B4BEC */
label_800B4BE4:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4BE8:;
    goto label_800B4BF4;   /* b 0x800B4BF4 */
label_800B4BEC:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4BF0:;
    cpu->lr = 0x800B4BF4u;   /* continuation of the call at 800B4BF0 */
    return 0x80695D84u;
label_800B4BF4:;
    cpu->gpr[17] = cpu->gpr[3];   /* or r17, r3, r3 */
label_800B4BF8:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)148);   /* lfs f0,148(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4BFC:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4C00:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4C04:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4C10;   /* 4, 2, 0x800B4C10 */
label_800B4C08:;
    cpu->gpr[16] = 255u;   /* li r16,255 */
label_800B4C0C:;
    goto label_800B4C30;   /* b 0x800B4C30 */
label_800B4C10:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4C14:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4C18:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4C24;   /* 4, 2, 0x800B4C24 */
label_800B4C1C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4C20:;
    goto label_800B4C2C;   /* b 0x800B4C2C */
label_800B4C24:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4C28:;
    cpu->lr = 0x800B4C2Cu;   /* continuation of the call at 800B4C28 */
    return 0x80695D84u;
label_800B4C2C:;
    cpu->gpr[16] = cpu->gpr[3];   /* or r16, r3, r3 */
label_800B4C30:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)152);   /* lfs f0,152(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4C34:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4C38:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4C3C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4C48;   /* 4, 2, 0x800B4C48 */
label_800B4C40:;
    cpu->gpr[15] = 255u;   /* li r15,255 */
label_800B4C44:;
    goto label_800B4C68;   /* b 0x800B4C68 */
label_800B4C48:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4C4C:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4C50:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4C5C;   /* 4, 2, 0x800B4C5C */
label_800B4C54:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4C58:;
    goto label_800B4C64;   /* b 0x800B4C64 */
label_800B4C5C:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4C60:;
    cpu->lr = 0x800B4C64u;   /* continuation of the call at 800B4C60 */
    return 0x80695D84u;
label_800B4C64:;
    cpu->gpr[15] = cpu->gpr[3];   /* or r15, r3, r3 */
label_800B4C68:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)156);   /* lfs f0,156(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4C6C:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4C70:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4C74:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4C80;   /* 4, 2, 0x800B4C80 */
label_800B4C78:;
    cpu->gpr[3] = 255u;   /* li r3,255 */
label_800B4C7C:;
    goto label_800B4C9C;   /* b 0x800B4C9C */
label_800B4C80:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4C84:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4C88:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4C94;   /* 4, 2, 0x800B4C94 */
label_800B4C8C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4C90:;
    goto label_800B4C9C;   /* b 0x800B4C9C */
label_800B4C94:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4C98:;
    cpu->lr = 0x800B4C9Cu;   /* continuation of the call at 800B4C98 */
    return 0x80695D84u;
label_800B4C9C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[17], 16) & 0xFFFF0000u;   /* rlwinm r0, r17, 16, 0, 15 */
label_800B4CA0:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 24) & 0xFF000000u;   /* rlwinm r3, r3, 24, 0, 7 */
label_800B4CA4:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4CA8:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30296);   /* lfs f1,-30296(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800B4CAC:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[16], 8) & 0xFFFFFF00u;   /* rlwinm r3, r16, 8, 0, 23 */
label_800B4CB0:;
    cpu->gpr[4] = cpu->gpr[1] + 184u;   /* addi r4,r1,184 */
label_800B4CB4:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4CB8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_800B4CBC:;
    cpu->gpr[6] = cpu->gpr[15] | cpu->gpr[0];   /* or r6, r15, r0 */
label_800B4CC0:;
    cpu->gpr[5] = cpu->gpr[1] + 172u;   /* addi r5,r1,172 */
label_800B4CC4:;
    cpu->lr = 0x800B4CC8u;   /* continuation of the call at 800B4CC4 */
    return 0x80063764u;
}

u32 tls_native_fn_800B4BF4(CPUState* cpu) {
    goto label_800B4BF4;   /* the region is a graph: enter at the row's pc */
label_800B4BF4:;
    cpu->gpr[17] = cpu->gpr[3];   /* or r17, r3, r3 */
label_800B4BF8:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)148);   /* lfs f0,148(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4BFC:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4C00:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4C04:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4C10;   /* 4, 2, 0x800B4C10 */
label_800B4C08:;
    cpu->gpr[16] = 255u;   /* li r16,255 */
label_800B4C0C:;
    goto label_800B4C30;   /* b 0x800B4C30 */
label_800B4C10:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4C14:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4C18:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4C24;   /* 4, 2, 0x800B4C24 */
label_800B4C1C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4C20:;
    goto label_800B4C2C;   /* b 0x800B4C2C */
label_800B4C24:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4C28:;
    cpu->lr = 0x800B4C2Cu;   /* continuation of the call at 800B4C28 */
    return 0x80695D84u;
label_800B4C2C:;
    cpu->gpr[16] = cpu->gpr[3];   /* or r16, r3, r3 */
label_800B4C30:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)152);   /* lfs f0,152(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4C34:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4C38:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4C3C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4C48;   /* 4, 2, 0x800B4C48 */
label_800B4C40:;
    cpu->gpr[15] = 255u;   /* li r15,255 */
label_800B4C44:;
    goto label_800B4C68;   /* b 0x800B4C68 */
label_800B4C48:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4C4C:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4C50:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4C5C;   /* 4, 2, 0x800B4C5C */
label_800B4C54:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4C58:;
    goto label_800B4C64;   /* b 0x800B4C64 */
label_800B4C5C:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4C60:;
    cpu->lr = 0x800B4C64u;   /* continuation of the call at 800B4C60 */
    return 0x80695D84u;
label_800B4C64:;
    cpu->gpr[15] = cpu->gpr[3];   /* or r15, r3, r3 */
label_800B4C68:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)156);   /* lfs f0,156(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4C6C:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4C70:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4C74:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4C80;   /* 4, 2, 0x800B4C80 */
label_800B4C78:;
    cpu->gpr[3] = 255u;   /* li r3,255 */
label_800B4C7C:;
    goto label_800B4C9C;   /* b 0x800B4C9C */
label_800B4C80:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4C84:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4C88:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4C94;   /* 4, 2, 0x800B4C94 */
label_800B4C8C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4C90:;
    goto label_800B4C9C;   /* b 0x800B4C9C */
label_800B4C94:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4C98:;
    cpu->lr = 0x800B4C9Cu;   /* continuation of the call at 800B4C98 */
    return 0x80695D84u;
label_800B4C9C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[17], 16) & 0xFFFF0000u;   /* rlwinm r0, r17, 16, 0, 15 */
label_800B4CA0:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 24) & 0xFF000000u;   /* rlwinm r3, r3, 24, 0, 7 */
label_800B4CA4:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4CA8:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30296);   /* lfs f1,-30296(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800B4CAC:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[16], 8) & 0xFFFFFF00u;   /* rlwinm r3, r16, 8, 0, 23 */
label_800B4CB0:;
    cpu->gpr[4] = cpu->gpr[1] + 184u;   /* addi r4,r1,184 */
label_800B4CB4:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4CB8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_800B4CBC:;
    cpu->gpr[6] = cpu->gpr[15] | cpu->gpr[0];   /* or r6, r15, r0 */
label_800B4CC0:;
    cpu->gpr[5] = cpu->gpr[1] + 172u;   /* addi r5,r1,172 */
label_800B4CC4:;
    cpu->lr = 0x800B4CC8u;   /* continuation of the call at 800B4CC4 */
    return 0x80063764u;
}

u32 tls_native_fn_800B4C2C(CPUState* cpu) {
    goto label_800B4C2C;   /* the region is a graph: enter at the row's pc */
label_800B4C2C:;
    cpu->gpr[16] = cpu->gpr[3];   /* or r16, r3, r3 */
label_800B4C30:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)152);   /* lfs f0,152(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4C34:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4C38:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4C3C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4C48;   /* 4, 2, 0x800B4C48 */
label_800B4C40:;
    cpu->gpr[15] = 255u;   /* li r15,255 */
label_800B4C44:;
    goto label_800B4C68;   /* b 0x800B4C68 */
label_800B4C48:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4C4C:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4C50:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4C5C;   /* 4, 2, 0x800B4C5C */
label_800B4C54:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4C58:;
    goto label_800B4C64;   /* b 0x800B4C64 */
label_800B4C5C:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4C60:;
    cpu->lr = 0x800B4C64u;   /* continuation of the call at 800B4C60 */
    return 0x80695D84u;
label_800B4C64:;
    cpu->gpr[15] = cpu->gpr[3];   /* or r15, r3, r3 */
label_800B4C68:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)156);   /* lfs f0,156(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4C6C:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4C70:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4C74:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4C80;   /* 4, 2, 0x800B4C80 */
label_800B4C78:;
    cpu->gpr[3] = 255u;   /* li r3,255 */
label_800B4C7C:;
    goto label_800B4C9C;   /* b 0x800B4C9C */
label_800B4C80:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4C84:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4C88:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4C94;   /* 4, 2, 0x800B4C94 */
label_800B4C8C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4C90:;
    goto label_800B4C9C;   /* b 0x800B4C9C */
label_800B4C94:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4C98:;
    cpu->lr = 0x800B4C9Cu;   /* continuation of the call at 800B4C98 */
    return 0x80695D84u;
label_800B4C9C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[17], 16) & 0xFFFF0000u;   /* rlwinm r0, r17, 16, 0, 15 */
label_800B4CA0:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 24) & 0xFF000000u;   /* rlwinm r3, r3, 24, 0, 7 */
label_800B4CA4:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4CA8:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30296);   /* lfs f1,-30296(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800B4CAC:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[16], 8) & 0xFFFFFF00u;   /* rlwinm r3, r16, 8, 0, 23 */
label_800B4CB0:;
    cpu->gpr[4] = cpu->gpr[1] + 184u;   /* addi r4,r1,184 */
label_800B4CB4:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4CB8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_800B4CBC:;
    cpu->gpr[6] = cpu->gpr[15] | cpu->gpr[0];   /* or r6, r15, r0 */
label_800B4CC0:;
    cpu->gpr[5] = cpu->gpr[1] + 172u;   /* addi r5,r1,172 */
label_800B4CC4:;
    cpu->lr = 0x800B4CC8u;   /* continuation of the call at 800B4CC4 */
    return 0x80063764u;
}

u32 tls_native_fn_800B4C64(CPUState* cpu) {
    goto label_800B4C64;   /* the region is a graph: enter at the row's pc */
label_800B4C64:;
    cpu->gpr[15] = cpu->gpr[3];   /* or r15, r3, r3 */
label_800B4C68:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)156);   /* lfs f0,156(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4C6C:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4C70:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4C74:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4C80;   /* 4, 2, 0x800B4C80 */
label_800B4C78:;
    cpu->gpr[3] = 255u;   /* li r3,255 */
label_800B4C7C:;
    goto label_800B4C9C;   /* b 0x800B4C9C */
label_800B4C80:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4C84:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4C88:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4C94;   /* 4, 2, 0x800B4C94 */
label_800B4C8C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4C90:;
    goto label_800B4C9C;   /* b 0x800B4C9C */
label_800B4C94:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4C98:;
    cpu->lr = 0x800B4C9Cu;   /* continuation of the call at 800B4C98 */
    return 0x80695D84u;
label_800B4C9C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[17], 16) & 0xFFFF0000u;   /* rlwinm r0, r17, 16, 0, 15 */
label_800B4CA0:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 24) & 0xFF000000u;   /* rlwinm r3, r3, 24, 0, 7 */
label_800B4CA4:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4CA8:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30296);   /* lfs f1,-30296(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800B4CAC:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[16], 8) & 0xFFFFFF00u;   /* rlwinm r3, r16, 8, 0, 23 */
label_800B4CB0:;
    cpu->gpr[4] = cpu->gpr[1] + 184u;   /* addi r4,r1,184 */
label_800B4CB4:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4CB8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_800B4CBC:;
    cpu->gpr[6] = cpu->gpr[15] | cpu->gpr[0];   /* or r6, r15, r0 */
label_800B4CC0:;
    cpu->gpr[5] = cpu->gpr[1] + 172u;   /* addi r5,r1,172 */
label_800B4CC4:;
    cpu->lr = 0x800B4CC8u;   /* continuation of the call at 800B4CC4 */
    return 0x80063764u;
}

u32 tls_native_fn_800B4C9C(CPUState* cpu) {
    cpu->gpr[0] = tls_rotl32(cpu->gpr[17], 16) & 0xFFFF0000u;   /* rlwinm r0, r17, 16, 0, 15 */
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 24) & 0xFF000000u;   /* rlwinm r3, r3, 24, 0, 7 */
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30296);   /* lfs f1,-30296(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = tls_rotl32(cpu->gpr[16], 8) & 0xFFFFFF00u;   /* rlwinm r3, r16, 8, 0, 23 */
    cpu->gpr[4] = cpu->gpr[1] + 184u;   /* addi r4,r1,184 */
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
    cpu->gpr[6] = cpu->gpr[15] | cpu->gpr[0];   /* or r6, r15, r0 */
    cpu->gpr[5] = cpu->gpr[1] + 172u;   /* addi r5,r1,172 */
    cpu->lr = 0x800B4CC8u;
    return 0x80063764u;
}

u32 tls_native_fn_800B4CC8(CPUState* cpu) {
    goto label_800B4CC8;   /* the region is a graph: enter at the row's pc */
label_800B4CC8:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lfs f0,144(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4CCC:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4CD0:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4CD4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4CE0;   /* 4, 2, 0x800B4CE0 */
label_800B4CD8:;
    cpu->gpr[17] = 255u;   /* li r17,255 */
label_800B4CDC:;
    goto label_800B4D00;   /* b 0x800B4D00 */
label_800B4CE0:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4CE4:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4CE8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4CF4;   /* 4, 2, 0x800B4CF4 */
label_800B4CEC:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4CF0:;
    goto label_800B4CFC;   /* b 0x800B4CFC */
label_800B4CF4:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4CF8:;
    cpu->lr = 0x800B4CFCu;   /* continuation of the call at 800B4CF8 */
    return 0x80695D84u;
label_800B4CFC:;
    cpu->gpr[17] = cpu->gpr[3];   /* or r17, r3, r3 */
label_800B4D00:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)148);   /* lfs f0,148(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4D04:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4D08:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4D0C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4D18;   /* 4, 2, 0x800B4D18 */
label_800B4D10:;
    cpu->gpr[16] = 255u;   /* li r16,255 */
label_800B4D14:;
    goto label_800B4D38;   /* b 0x800B4D38 */
label_800B4D18:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4D1C:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4D20:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4D2C;   /* 4, 2, 0x800B4D2C */
label_800B4D24:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4D28:;
    goto label_800B4D34;   /* b 0x800B4D34 */
label_800B4D2C:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4D30:;
    cpu->lr = 0x800B4D34u;   /* continuation of the call at 800B4D30 */
    return 0x80695D84u;
label_800B4D34:;
    cpu->gpr[16] = cpu->gpr[3];   /* or r16, r3, r3 */
label_800B4D38:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)152);   /* lfs f0,152(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4D3C:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4D40:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4D44:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4D50;   /* 4, 2, 0x800B4D50 */
label_800B4D48:;
    cpu->gpr[15] = 255u;   /* li r15,255 */
label_800B4D4C:;
    goto label_800B4D70;   /* b 0x800B4D70 */
label_800B4D50:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4D54:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4D58:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4D64;   /* 4, 2, 0x800B4D64 */
label_800B4D5C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4D60:;
    goto label_800B4D6C;   /* b 0x800B4D6C */
label_800B4D64:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4D68:;
    cpu->lr = 0x800B4D6Cu;   /* continuation of the call at 800B4D68 */
    return 0x80695D84u;
label_800B4D6C:;
    cpu->gpr[15] = cpu->gpr[3];   /* or r15, r3, r3 */
label_800B4D70:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)156);   /* lfs f0,156(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4D74:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4D78:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4D7C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4D88;   /* 4, 2, 0x800B4D88 */
label_800B4D80:;
    cpu->gpr[3] = 255u;   /* li r3,255 */
label_800B4D84:;
    goto label_800B4DA4;   /* b 0x800B4DA4 */
label_800B4D88:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4D8C:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4D90:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4D9C;   /* 4, 2, 0x800B4D9C */
label_800B4D94:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4D98:;
    goto label_800B4DA4;   /* b 0x800B4DA4 */
label_800B4D9C:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4DA0:;
    cpu->lr = 0x800B4DA4u;   /* continuation of the call at 800B4DA0 */
    return 0x80695D84u;
label_800B4DA4:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[17], 16) & 0xFFFF0000u;   /* rlwinm r0, r17, 16, 0, 15 */
label_800B4DA8:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 24) & 0xFF000000u;   /* rlwinm r3, r3, 24, 0, 7 */
label_800B4DAC:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4DB0:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30296);   /* lfs f1,-30296(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800B4DB4:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[16], 8) & 0xFFFFFF00u;   /* rlwinm r3, r16, 8, 0, 23 */
label_800B4DB8:;
    cpu->gpr[4] = cpu->gpr[1] + 172u;   /* addi r4,r1,172 */
label_800B4DBC:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4DC0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_800B4DC4:;
    cpu->gpr[6] = cpu->gpr[15] | cpu->gpr[0];   /* or r6, r15, r0 */
label_800B4DC8:;
    cpu->gpr[5] = cpu->gpr[1] + 196u;   /* addi r5,r1,196 */
label_800B4DCC:;
    cpu->lr = 0x800B4DD0u;   /* continuation of the call at 800B4DCC */
    return 0x80063764u;
}

u32 tls_native_fn_800B4CFC(CPUState* cpu) {
    goto label_800B4CFC;   /* the region is a graph: enter at the row's pc */
label_800B4CFC:;
    cpu->gpr[17] = cpu->gpr[3];   /* or r17, r3, r3 */
label_800B4D00:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)148);   /* lfs f0,148(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4D04:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4D08:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4D0C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4D18;   /* 4, 2, 0x800B4D18 */
label_800B4D10:;
    cpu->gpr[16] = 255u;   /* li r16,255 */
label_800B4D14:;
    goto label_800B4D38;   /* b 0x800B4D38 */
label_800B4D18:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4D1C:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4D20:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4D2C;   /* 4, 2, 0x800B4D2C */
label_800B4D24:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4D28:;
    goto label_800B4D34;   /* b 0x800B4D34 */
label_800B4D2C:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4D30:;
    cpu->lr = 0x800B4D34u;   /* continuation of the call at 800B4D30 */
    return 0x80695D84u;
label_800B4D34:;
    cpu->gpr[16] = cpu->gpr[3];   /* or r16, r3, r3 */
label_800B4D38:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)152);   /* lfs f0,152(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4D3C:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4D40:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4D44:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4D50;   /* 4, 2, 0x800B4D50 */
label_800B4D48:;
    cpu->gpr[15] = 255u;   /* li r15,255 */
label_800B4D4C:;
    goto label_800B4D70;   /* b 0x800B4D70 */
label_800B4D50:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4D54:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4D58:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4D64;   /* 4, 2, 0x800B4D64 */
label_800B4D5C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4D60:;
    goto label_800B4D6C;   /* b 0x800B4D6C */
label_800B4D64:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4D68:;
    cpu->lr = 0x800B4D6Cu;   /* continuation of the call at 800B4D68 */
    return 0x80695D84u;
label_800B4D6C:;
    cpu->gpr[15] = cpu->gpr[3];   /* or r15, r3, r3 */
label_800B4D70:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)156);   /* lfs f0,156(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4D74:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4D78:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4D7C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4D88;   /* 4, 2, 0x800B4D88 */
label_800B4D80:;
    cpu->gpr[3] = 255u;   /* li r3,255 */
label_800B4D84:;
    goto label_800B4DA4;   /* b 0x800B4DA4 */
label_800B4D88:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4D8C:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4D90:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4D9C;   /* 4, 2, 0x800B4D9C */
label_800B4D94:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4D98:;
    goto label_800B4DA4;   /* b 0x800B4DA4 */
label_800B4D9C:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4DA0:;
    cpu->lr = 0x800B4DA4u;   /* continuation of the call at 800B4DA0 */
    return 0x80695D84u;
label_800B4DA4:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[17], 16) & 0xFFFF0000u;   /* rlwinm r0, r17, 16, 0, 15 */
label_800B4DA8:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 24) & 0xFF000000u;   /* rlwinm r3, r3, 24, 0, 7 */
label_800B4DAC:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4DB0:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30296);   /* lfs f1,-30296(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800B4DB4:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[16], 8) & 0xFFFFFF00u;   /* rlwinm r3, r16, 8, 0, 23 */
label_800B4DB8:;
    cpu->gpr[4] = cpu->gpr[1] + 172u;   /* addi r4,r1,172 */
label_800B4DBC:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4DC0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_800B4DC4:;
    cpu->gpr[6] = cpu->gpr[15] | cpu->gpr[0];   /* or r6, r15, r0 */
label_800B4DC8:;
    cpu->gpr[5] = cpu->gpr[1] + 196u;   /* addi r5,r1,196 */
label_800B4DCC:;
    cpu->lr = 0x800B4DD0u;   /* continuation of the call at 800B4DCC */
    return 0x80063764u;
}

u32 tls_native_fn_800B4D34(CPUState* cpu) {
    goto label_800B4D34;   /* the region is a graph: enter at the row's pc */
label_800B4D34:;
    cpu->gpr[16] = cpu->gpr[3];   /* or r16, r3, r3 */
label_800B4D38:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)152);   /* lfs f0,152(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4D3C:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4D40:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4D44:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4D50;   /* 4, 2, 0x800B4D50 */
label_800B4D48:;
    cpu->gpr[15] = 255u;   /* li r15,255 */
label_800B4D4C:;
    goto label_800B4D70;   /* b 0x800B4D70 */
label_800B4D50:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4D54:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4D58:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4D64;   /* 4, 2, 0x800B4D64 */
label_800B4D5C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4D60:;
    goto label_800B4D6C;   /* b 0x800B4D6C */
label_800B4D64:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4D68:;
    cpu->lr = 0x800B4D6Cu;   /* continuation of the call at 800B4D68 */
    return 0x80695D84u;
label_800B4D6C:;
    cpu->gpr[15] = cpu->gpr[3];   /* or r15, r3, r3 */
label_800B4D70:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)156);   /* lfs f0,156(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4D74:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4D78:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4D7C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4D88;   /* 4, 2, 0x800B4D88 */
label_800B4D80:;
    cpu->gpr[3] = 255u;   /* li r3,255 */
label_800B4D84:;
    goto label_800B4DA4;   /* b 0x800B4DA4 */
label_800B4D88:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4D8C:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4D90:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4D9C;   /* 4, 2, 0x800B4D9C */
label_800B4D94:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4D98:;
    goto label_800B4DA4;   /* b 0x800B4DA4 */
label_800B4D9C:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4DA0:;
    cpu->lr = 0x800B4DA4u;   /* continuation of the call at 800B4DA0 */
    return 0x80695D84u;
label_800B4DA4:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[17], 16) & 0xFFFF0000u;   /* rlwinm r0, r17, 16, 0, 15 */
label_800B4DA8:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 24) & 0xFF000000u;   /* rlwinm r3, r3, 24, 0, 7 */
label_800B4DAC:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4DB0:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30296);   /* lfs f1,-30296(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800B4DB4:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[16], 8) & 0xFFFFFF00u;   /* rlwinm r3, r16, 8, 0, 23 */
label_800B4DB8:;
    cpu->gpr[4] = cpu->gpr[1] + 172u;   /* addi r4,r1,172 */
label_800B4DBC:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4DC0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_800B4DC4:;
    cpu->gpr[6] = cpu->gpr[15] | cpu->gpr[0];   /* or r6, r15, r0 */
label_800B4DC8:;
    cpu->gpr[5] = cpu->gpr[1] + 196u;   /* addi r5,r1,196 */
label_800B4DCC:;
    cpu->lr = 0x800B4DD0u;   /* continuation of the call at 800B4DCC */
    return 0x80063764u;
}

u32 tls_native_fn_800B4D6C(CPUState* cpu) {
    goto label_800B4D6C;   /* the region is a graph: enter at the row's pc */
label_800B4D6C:;
    cpu->gpr[15] = cpu->gpr[3];   /* or r15, r3, r3 */
label_800B4D70:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)156);   /* lfs f0,156(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4D74:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4D78:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4D7C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4D88;   /* 4, 2, 0x800B4D88 */
label_800B4D80:;
    cpu->gpr[3] = 255u;   /* li r3,255 */
label_800B4D84:;
    goto label_800B4DA4;   /* b 0x800B4DA4 */
label_800B4D88:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4D8C:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4D90:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4D9C;   /* 4, 2, 0x800B4D9C */
label_800B4D94:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4D98:;
    goto label_800B4DA4;   /* b 0x800B4DA4 */
label_800B4D9C:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4DA0:;
    cpu->lr = 0x800B4DA4u;   /* continuation of the call at 800B4DA0 */
    return 0x80695D84u;
label_800B4DA4:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[17], 16) & 0xFFFF0000u;   /* rlwinm r0, r17, 16, 0, 15 */
label_800B4DA8:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 24) & 0xFF000000u;   /* rlwinm r3, r3, 24, 0, 7 */
label_800B4DAC:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4DB0:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30296);   /* lfs f1,-30296(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800B4DB4:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[16], 8) & 0xFFFFFF00u;   /* rlwinm r3, r16, 8, 0, 23 */
label_800B4DB8:;
    cpu->gpr[4] = cpu->gpr[1] + 172u;   /* addi r4,r1,172 */
label_800B4DBC:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4DC0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_800B4DC4:;
    cpu->gpr[6] = cpu->gpr[15] | cpu->gpr[0];   /* or r6, r15, r0 */
label_800B4DC8:;
    cpu->gpr[5] = cpu->gpr[1] + 196u;   /* addi r5,r1,196 */
label_800B4DCC:;
    cpu->lr = 0x800B4DD0u;   /* continuation of the call at 800B4DCC */
    return 0x80063764u;
}

u32 tls_native_fn_800B4DA4(CPUState* cpu) {
    cpu->gpr[0] = tls_rotl32(cpu->gpr[17], 16) & 0xFFFF0000u;   /* rlwinm r0, r17, 16, 0, 15 */
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 24) & 0xFF000000u;   /* rlwinm r3, r3, 24, 0, 7 */
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30296);   /* lfs f1,-30296(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = tls_rotl32(cpu->gpr[16], 8) & 0xFFFFFF00u;   /* rlwinm r3, r16, 8, 0, 23 */
    cpu->gpr[4] = cpu->gpr[1] + 172u;   /* addi r4,r1,172 */
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
    cpu->gpr[6] = cpu->gpr[15] | cpu->gpr[0];   /* or r6, r15, r0 */
    cpu->gpr[5] = cpu->gpr[1] + 196u;   /* addi r5,r1,196 */
    cpu->lr = 0x800B4DD0u;
    return 0x80063764u;
}

u32 tls_native_fn_800B4DD0(CPUState* cpu) {
    goto label_800B4DD0;   /* the region is a graph: enter at the row's pc */
label_800B48BC:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[14]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r14, 4 */
label_800B48C0:;
    cpu->gpr[26] = mem_read16(cpu, cpu->gpr[21] + (u32)(s32)0);   /* lhz r26,0(r21) */
label_800B48C4:;
    cpu->gpr[25] = mem_read16(cpu, cpu->gpr[21] + (u32)(s32)2);   /* lhz r25,2(r21) */
label_800B48C8:;
    cpu->gpr[24] = mem_read16(cpu, cpu->gpr[21] + (u32)(s32)4);   /* lhz r24,4(r21) */
label_800B48CC:;
    cpu->gpr[21] = cpu->gpr[21] + 6u;   /* addi r21,r21,6 */
label_800B48D0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B492C;   /* 4, 2, 0x800B492C */
label_800B48D4:;
    cpu->downcount -= 28u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[26] * 12);   /* mulli r0, r26, 12 */
label_800B48D8:;
    cpu->gpr[3] = cpu->gpr[22] + cpu->gpr[0];   /* add r3, r22, r0 */
label_800B48DC:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lfs f2,8(r3) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B48E0:;
    cpu->gpr[4] = (u32)((s32)cpu->gpr[25] * 12);   /* mulli r4, r25, 12 */
label_800B48E4:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800B48E4u);   /* psq_l f1, 0(r3), 0, 0 */
label_800B48E8:;
    cpu->gpr[3] = cpu->gpr[1] + 196u;   /* addi r3,r1,196 */
label_800B48EC:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800B48ECu);   /* psq_st f1, 0(r3), 0, 0 */
label_800B48F0:;
    cpu->gpr[3] = cpu->gpr[22] + cpu->gpr[4];   /* add r3, r22, r4 */
label_800B48F4:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[24] * 12);   /* mulli r0, r24, 12 */
label_800B48F8:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)204, (f32)cpu->fpr[2]);   /* stfs f2,204(r1) */
label_800B48FC:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lfs f2,8(r3) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B4900:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800B4900u);   /* psq_l f1, 0(r3), 0, 0 */
label_800B4904:;
    cpu->gpr[3] = cpu->gpr[1] + 184u;   /* addi r3,r1,184 */
label_800B4908:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800B4908u);   /* psq_st f1, 0(r3), 0, 0 */
label_800B490C:;
    cpu->gpr[4] = cpu->gpr[22] + cpu->gpr[0];   /* add r4, r22, r0 */
label_800B4910:;
    cpu->gpr[3] = cpu->gpr[1] + 172u;   /* addi r3,r1,172 */
label_800B4914:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x800B4914u);   /* psq_l f1, 0(r4), 0, 0 */
label_800B4918:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)192, (f32)cpu->fpr[2]);   /* stfs f2,192(r1) */
label_800B491C:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lfs f2,8(r4) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B4920:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800B4920u);   /* psq_st f1, 0(r3), 0, 0 */
label_800B4924:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)180, (f32)cpu->fpr[2]);   /* stfs f2,180(r1) */
label_800B4928:;
    goto label_800B49C4;   /* b 0x800B49C4 */
label_800B492C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[14]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r14, 1 */
label_800B4930:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B49C4;   /* 4, 2, 0x800B49C4 */
label_800B4934:;
    cpu->downcount -= 37u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r0,12(r1) */
label_800B4938:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 8) & 0xFFFFFF00u;   /* rlwinm r0, r0, 8, 0, 23 */
label_800B493C:;
    cpu->gpr[3] = cpu->gpr[0] | 0x00000007u;   /* ori r3, r0, 0x0007 */
label_800B4940:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 16) & 0xFFFF0000u;   /* rlwinm r0, r3, 16, 0, 15 */
label_800B4944:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4948:;
    cpu->gqr[6] = cpu->gpr[0];   /* mtgqr6 */
label_800B494C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[26], 2) & 0x0003FFFCu;   /* rlwinm r0, r26, 2, 14, 29 */
label_800B4950:;
    cpu->gpr[0] = cpu->gpr[0] - cpu->gpr[26];   /* subf r0, r26, r0 */
label_800B4954:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r0, 1, 0, 30 */
label_800B4958:;
    cpu->gpr[3] = cpu->gpr[22] + cpu->gpr[0];   /* add r3, r22, r0 */
label_800B495C:;
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)0, true, 6u, false, 0x800B495Cu);   /* psq_l f0, 0(r3), 1, 6 */
label_800B4960:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)196, (f32)cpu->fpr[0]);   /* stfs f0,196(r1) */
label_800B4964:;
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)2, true, 6u, false, 0x800B4964u);   /* psq_l f0, 2(r3), 1, 6 */
label_800B4968:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)200, (f32)cpu->fpr[0]);   /* stfs f0,200(r1) */
label_800B496C:;
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)4, true, 6u, false, 0x800B496Cu);   /* psq_l f0, 4(r3), 1, 6 */
label_800B4970:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[25], 2) & 0x0003FFFCu;   /* rlwinm r0, r25, 2, 14, 29 */
label_800B4974:;
    cpu->gpr[0] = cpu->gpr[0] - cpu->gpr[25];   /* subf r0, r25, r0 */
label_800B4978:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)204, (f32)cpu->fpr[0]);   /* stfs f0,204(r1) */
label_800B497C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r0, 1, 0, 30 */
label_800B4980:;
    cpu->gpr[3] = cpu->gpr[22] + cpu->gpr[0];   /* add r3, r22, r0 */
label_800B4984:;
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)0, true, 6u, false, 0x800B4984u);   /* psq_l f0, 0(r3), 1, 6 */
label_800B4988:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)184, (f32)cpu->fpr[0]);   /* stfs f0,184(r1) */
label_800B498C:;
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)2, true, 6u, false, 0x800B498Cu);   /* psq_l f0, 2(r3), 1, 6 */
label_800B4990:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)188, (f32)cpu->fpr[0]);   /* stfs f0,188(r1) */
label_800B4994:;
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)4, true, 6u, false, 0x800B4994u);   /* psq_l f0, 4(r3), 1, 6 */
label_800B4998:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[24], 2) & 0x0003FFFCu;   /* rlwinm r0, r24, 2, 14, 29 */
label_800B499C:;
    cpu->gpr[0] = cpu->gpr[0] - cpu->gpr[24];   /* subf r0, r24, r0 */
label_800B49A0:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)192, (f32)cpu->fpr[0]);   /* stfs f0,192(r1) */
label_800B49A4:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r0, 1, 0, 30 */
label_800B49A8:;
    cpu->gpr[3] = cpu->gpr[22] + cpu->gpr[0];   /* add r3, r22, r0 */
label_800B49AC:;
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)0, true, 6u, false, 0x800B49ACu);   /* psq_l f0, 0(r3), 1, 6 */
label_800B49B0:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)172, (f32)cpu->fpr[0]);   /* stfs f0,172(r1) */
label_800B49B4:;
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)2, true, 6u, false, 0x800B49B4u);   /* psq_l f0, 2(r3), 1, 6 */
label_800B49B8:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)176, (f32)cpu->fpr[0]);   /* stfs f0,176(r1) */
label_800B49BC:;
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)4, true, 6u, false, 0x800B49BCu);   /* psq_l f0, 4(r3), 1, 6 */
label_800B49C0:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)180, (f32)cpu->fpr[0]);   /* stfs f0,180(r1) */
label_800B49C4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[23]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r23, 0 */
label_800B49C8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800B49FC;   /* 12, 2, 0x800B49FC */
label_800B49CC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[1] + 196u;   /* addi r4,r1,196 */
label_800B49D0:;
    cpu->gpr[3] = cpu->gpr[23];   /* or r3, r23, r23 */
label_800B49D4:;
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
label_800B49D8:;
    cpu->lr = 0x800B49DCu;   /* continuation of the call at 800B49D8 */
    return 0x805F93C0u;
label_800B49FC:;
    cpu->downcount -= 35u;   /* the chunk pays this on entry */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r31,-26380(r13) */
label_800B4A00:;
    cpu->gpr[3] = cpu->gpr[1] + 44u;   /* addi r3,r1,44 */
label_800B4A04:;
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)204);   /* lfs f5,204(r1) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_800B4A08:;
    cpu->gpr[4] = cpu->gpr[1] + 56u;   /* addi r4,r1,56 */
label_800B4A0C:;
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)276);   /* lfs f4,276(r31) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_800B4A10:;
    cpu->gpr[5] = cpu->gpr[1] + 68u;   /* addi r5,r1,68 */
label_800B4A14:;
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)192);   /* lfs f3,192(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800B4A18:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)180);   /* lfs f0,180(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4A1C:;
    ppc_fsubs(cpu, 12u, 5u, 4u);   /* fsubs f12, f5, f4 */
label_800B4A20:;
    ppc_fsubs(cpu, 9u, 3u, 5u);   /* fsubs f9, f3, f5 */
label_800B4A24:;
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)200);   /* lfs f6,200(r1) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
label_800B4A28:;
    ppc_fsubs(cpu, 7u, 0u, 5u);   /* fsubs f7, f0, f5 */
label_800B4A2C:;
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)272);   /* lfs f4,272(r31) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_800B4A30:;
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)268);   /* lfs f3,268(r31) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800B4A34:;
    ppc_fsubs(cpu, 11u, 6u, 4u);   /* fsubs f11, f6, f4 */
label_800B4A38:;
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)196);   /* lfs f5,196(r1) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_800B4A3C:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)188);   /* lfs f0,188(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4A40:;
    ppc_fsubs(cpu, 10u, 5u, 3u);   /* fsubs f10, f5, f3 */
label_800B4A44:;
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)184);   /* lfs f4,184(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_800B4A48:;
    ppc_fsubs(cpu, 8u, 0u, 6u);   /* fsubs f8, f0, f6 */
label_800B4A4C:;
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)176);   /* lfs f3,176(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800B4A50:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)172);   /* lfs f0,172(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4A54:;
    ppc_fsubs(cpu, 4u, 4u, 5u);   /* fsubs f4, f4, f5 */
label_800B4A58:;
    ppc_fsubs(cpu, 3u, 3u, 6u);   /* fsubs f3, f3, f6 */
label_800B4A5C:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[10]);   /* stfs f10,32(r1) */
label_800B4A60:;
    ppc_fsubs(cpu, 0u, 0u, 5u);   /* fsubs f0, f0, f5 */
label_800B4A64:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[11]);   /* stfs f11,36(r1) */
label_800B4A68:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[12]);   /* stfs f12,40(r1) */
label_800B4A6C:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[4]);   /* stfs f4,44(r1) */
label_800B4A70:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[8]);   /* stfs f8,48(r1) */
label_800B4A74:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[9]);   /* stfs f9,52(r1) */
label_800B4A78:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)56, (f32)cpu->fpr[0]);   /* stfs f0,56(r1) */
label_800B4A7C:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)60, (f32)cpu->fpr[3]);   /* stfs f3,60(r1) */
label_800B4A80:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)64, (f32)cpu->fpr[7]);   /* stfs f7,64(r1) */
label_800B4A84:;
    cpu->lr = 0x800B4A88u;   /* continuation of the call at 800B4A84 */
    return 0x805F99B0u;
label_800B4DD0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_800B53F4;   /* b 0x800B53F4 */
label_800B53F4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[27] = cpu->gpr[27] + 1u;   /* addi r27,r27,1 */
label_800B53F8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)208);   /* lwz r0,208(r1) */
label_800B53FC:;
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r27, r0 */
label_800B5400:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800B48BCu;   /* loop yield: hand the head back */
        goto label_800B48BC;
    }   /* 12, 0, 0x800B48BC */
label_800B5404:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 288u;   /* addi r11,r1,288 */
label_800B5408:;
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)344, false, 0u, false, 0x800B5408u);   /* psq_l f31, 344(r1), 0, 0 */
label_800B540C:;
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)336);   /* lfd f31,336(r1) */
label_800B5410:;
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)328, false, 0u, false, 0x800B5410u);   /* psq_l f30, 328(r1), 0, 0 */
label_800B5414:;
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)320);   /* lfd f30,320(r1) */
label_800B5418:;
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)312, false, 0u, false, 0x800B5418u);   /* psq_l f29, 312(r1), 0, 0 */
label_800B541C:;
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)304);   /* lfd f29,304(r1) */
label_800B5420:;
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)296, false, 0u, false, 0x800B5420u);   /* psq_l f28, 296(r1), 0, 0 */
label_800B5424:;
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)288);   /* lfd f28,288(r1) */
label_800B5428:;
    cpu->lr = 0x800B542Cu;   /* continuation of the call at 800B5428 */
    return 0x80695EC4u;
}

u32 tls_native_fn_800B4E64(CPUState* cpu) {
    goto label_800B4E64;   /* the region is a graph: enter at the row's pc */
label_800B4E64:;
    cpu->gpr[17] = cpu->gpr[3];   /* or r17, r3, r3 */
label_800B4E68:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lfs f0,132(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4E6C:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4E70:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4E74:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4E80;   /* 4, 2, 0x800B4E80 */
label_800B4E78:;
    cpu->gpr[16] = 255u;   /* li r16,255 */
label_800B4E7C:;
    goto label_800B4EA0;   /* b 0x800B4EA0 */
label_800B4E80:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4E84:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4E88:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4E94;   /* 4, 2, 0x800B4E94 */
label_800B4E8C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4E90:;
    goto label_800B4E9C;   /* b 0x800B4E9C */
label_800B4E94:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4E98:;
    cpu->lr = 0x800B4E9Cu;   /* continuation of the call at 800B4E98 */
    return 0x80695D84u;
label_800B4E9C:;
    cpu->gpr[16] = cpu->gpr[3];   /* or r16, r3, r3 */
label_800B4EA0:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)136);   /* lfs f0,136(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4EA4:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4EA8:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4EAC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4EB8;   /* 4, 2, 0x800B4EB8 */
label_800B4EB0:;
    cpu->gpr[15] = 255u;   /* li r15,255 */
label_800B4EB4:;
    goto label_800B4ED8;   /* b 0x800B4ED8 */
label_800B4EB8:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4EBC:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4EC0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4ECC;   /* 4, 2, 0x800B4ECC */
label_800B4EC4:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4EC8:;
    goto label_800B4ED4;   /* b 0x800B4ED4 */
label_800B4ECC:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4ED0:;
    cpu->lr = 0x800B4ED4u;   /* continuation of the call at 800B4ED0 */
    return 0x80695D84u;
label_800B4ED4:;
    cpu->gpr[15] = cpu->gpr[3];   /* or r15, r3, r3 */
label_800B4ED8:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lfs f0,140(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4EDC:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4EE0:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4EE4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4EF0;   /* 4, 2, 0x800B4EF0 */
label_800B4EE8:;
    cpu->gpr[3] = 255u;   /* li r3,255 */
label_800B4EEC:;
    goto label_800B4F0C;   /* b 0x800B4F0C */
label_800B4EF0:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4EF4:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4EF8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4F04;   /* 4, 2, 0x800B4F04 */
label_800B4EFC:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4F00:;
    goto label_800B4F0C;   /* b 0x800B4F0C */
label_800B4F04:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4F08:;
    cpu->lr = 0x800B4F0Cu;   /* continuation of the call at 800B4F08 */
    return 0x80695D84u;
label_800B4F0C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[17], 16) & 0xFFFF0000u;   /* rlwinm r0, r17, 16, 0, 15 */
label_800B4F10:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 24) & 0xFF000000u;   /* rlwinm r3, r3, 24, 0, 7 */
label_800B4F14:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4F18:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30296);   /* lfs f1,-30296(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800B4F1C:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[16], 8) & 0xFFFFFF00u;   /* rlwinm r3, r16, 8, 0, 23 */
label_800B4F20:;
    cpu->gpr[4] = cpu->gpr[1] + 196u;   /* addi r4,r1,196 */
label_800B4F24:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4F28:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_800B4F2C:;
    cpu->gpr[6] = cpu->gpr[15] | cpu->gpr[0];   /* or r6, r15, r0 */
label_800B4F30:;
    cpu->gpr[5] = cpu->gpr[1] + 184u;   /* addi r5,r1,184 */
label_800B4F34:;
    cpu->lr = 0x800B4F38u;   /* continuation of the call at 800B4F34 */
    return 0x80063764u;
}

u32 tls_native_fn_800B4E9C(CPUState* cpu) {
    goto label_800B4E9C;   /* the region is a graph: enter at the row's pc */
label_800B4E9C:;
    cpu->gpr[16] = cpu->gpr[3];   /* or r16, r3, r3 */
label_800B4EA0:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)136);   /* lfs f0,136(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4EA4:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4EA8:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4EAC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4EB8;   /* 4, 2, 0x800B4EB8 */
label_800B4EB0:;
    cpu->gpr[15] = 255u;   /* li r15,255 */
label_800B4EB4:;
    goto label_800B4ED8;   /* b 0x800B4ED8 */
label_800B4EB8:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4EBC:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4EC0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4ECC;   /* 4, 2, 0x800B4ECC */
label_800B4EC4:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4EC8:;
    goto label_800B4ED4;   /* b 0x800B4ED4 */
label_800B4ECC:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4ED0:;
    cpu->lr = 0x800B4ED4u;   /* continuation of the call at 800B4ED0 */
    return 0x80695D84u;
label_800B4ED4:;
    cpu->gpr[15] = cpu->gpr[3];   /* or r15, r3, r3 */
label_800B4ED8:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lfs f0,140(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4EDC:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4EE0:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4EE4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4EF0;   /* 4, 2, 0x800B4EF0 */
label_800B4EE8:;
    cpu->gpr[3] = 255u;   /* li r3,255 */
label_800B4EEC:;
    goto label_800B4F0C;   /* b 0x800B4F0C */
label_800B4EF0:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4EF4:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4EF8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4F04;   /* 4, 2, 0x800B4F04 */
label_800B4EFC:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4F00:;
    goto label_800B4F0C;   /* b 0x800B4F0C */
label_800B4F04:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4F08:;
    cpu->lr = 0x800B4F0Cu;   /* continuation of the call at 800B4F08 */
    return 0x80695D84u;
label_800B4F0C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[17], 16) & 0xFFFF0000u;   /* rlwinm r0, r17, 16, 0, 15 */
label_800B4F10:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 24) & 0xFF000000u;   /* rlwinm r3, r3, 24, 0, 7 */
label_800B4F14:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4F18:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30296);   /* lfs f1,-30296(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800B4F1C:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[16], 8) & 0xFFFFFF00u;   /* rlwinm r3, r16, 8, 0, 23 */
label_800B4F20:;
    cpu->gpr[4] = cpu->gpr[1] + 196u;   /* addi r4,r1,196 */
label_800B4F24:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4F28:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_800B4F2C:;
    cpu->gpr[6] = cpu->gpr[15] | cpu->gpr[0];   /* or r6, r15, r0 */
label_800B4F30:;
    cpu->gpr[5] = cpu->gpr[1] + 184u;   /* addi r5,r1,184 */
label_800B4F34:;
    cpu->lr = 0x800B4F38u;   /* continuation of the call at 800B4F34 */
    return 0x80063764u;
}

u32 tls_native_fn_800B4ED4(CPUState* cpu) {
    goto label_800B4ED4;   /* the region is a graph: enter at the row's pc */
label_800B4ED4:;
    cpu->gpr[15] = cpu->gpr[3];   /* or r15, r3, r3 */
label_800B4ED8:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lfs f0,140(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4EDC:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4EE0:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4EE4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4EF0;   /* 4, 2, 0x800B4EF0 */
label_800B4EE8:;
    cpu->gpr[3] = 255u;   /* li r3,255 */
label_800B4EEC:;
    goto label_800B4F0C;   /* b 0x800B4F0C */
label_800B4EF0:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4EF4:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4EF8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4F04;   /* 4, 2, 0x800B4F04 */
label_800B4EFC:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4F00:;
    goto label_800B4F0C;   /* b 0x800B4F0C */
label_800B4F04:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4F08:;
    cpu->lr = 0x800B4F0Cu;   /* continuation of the call at 800B4F08 */
    return 0x80695D84u;
label_800B4F0C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[17], 16) & 0xFFFF0000u;   /* rlwinm r0, r17, 16, 0, 15 */
label_800B4F10:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 24) & 0xFF000000u;   /* rlwinm r3, r3, 24, 0, 7 */
label_800B4F14:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4F18:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30296);   /* lfs f1,-30296(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800B4F1C:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[16], 8) & 0xFFFFFF00u;   /* rlwinm r3, r16, 8, 0, 23 */
label_800B4F20:;
    cpu->gpr[4] = cpu->gpr[1] + 196u;   /* addi r4,r1,196 */
label_800B4F24:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4F28:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_800B4F2C:;
    cpu->gpr[6] = cpu->gpr[15] | cpu->gpr[0];   /* or r6, r15, r0 */
label_800B4F30:;
    cpu->gpr[5] = cpu->gpr[1] + 184u;   /* addi r5,r1,184 */
label_800B4F34:;
    cpu->lr = 0x800B4F38u;   /* continuation of the call at 800B4F34 */
    return 0x80063764u;
}

u32 tls_native_fn_800B4F0C(CPUState* cpu) {
    cpu->gpr[0] = tls_rotl32(cpu->gpr[17], 16) & 0xFFFF0000u;   /* rlwinm r0, r17, 16, 0, 15 */
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 24) & 0xFF000000u;   /* rlwinm r3, r3, 24, 0, 7 */
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30296);   /* lfs f1,-30296(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = tls_rotl32(cpu->gpr[16], 8) & 0xFFFFFF00u;   /* rlwinm r3, r16, 8, 0, 23 */
    cpu->gpr[4] = cpu->gpr[1] + 196u;   /* addi r4,r1,196 */
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
    cpu->gpr[6] = cpu->gpr[15] | cpu->gpr[0];   /* or r6, r15, r0 */
    cpu->gpr[5] = cpu->gpr[1] + 184u;   /* addi r5,r1,184 */
    cpu->lr = 0x800B4F38u;
    return 0x80063764u;
}

u32 tls_native_fn_800B4F38(CPUState* cpu) {
    goto label_800B4F38;   /* the region is a graph: enter at the row's pc */
label_800B4F38:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lfs f0,128(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4F3C:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4F40:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4F44:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4F50;   /* 4, 2, 0x800B4F50 */
label_800B4F48:;
    cpu->gpr[17] = 255u;   /* li r17,255 */
label_800B4F4C:;
    goto label_800B4F70;   /* b 0x800B4F70 */
label_800B4F50:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4F54:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4F58:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4F64;   /* 4, 2, 0x800B4F64 */
label_800B4F5C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4F60:;
    goto label_800B4F6C;   /* b 0x800B4F6C */
label_800B4F64:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4F68:;
    cpu->lr = 0x800B4F6Cu;   /* continuation of the call at 800B4F68 */
    return 0x80695D84u;
label_800B4F6C:;
    cpu->gpr[17] = cpu->gpr[3];   /* or r17, r3, r3 */
label_800B4F70:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lfs f0,132(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4F74:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4F78:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4F7C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4F88;   /* 4, 2, 0x800B4F88 */
label_800B4F80:;
    cpu->gpr[16] = 255u;   /* li r16,255 */
label_800B4F84:;
    goto label_800B4FA8;   /* b 0x800B4FA8 */
label_800B4F88:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4F8C:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4F90:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4F9C;   /* 4, 2, 0x800B4F9C */
label_800B4F94:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4F98:;
    goto label_800B4FA4;   /* b 0x800B4FA4 */
label_800B4F9C:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4FA0:;
    cpu->lr = 0x800B4FA4u;   /* continuation of the call at 800B4FA0 */
    return 0x80695D84u;
label_800B4FA4:;
    cpu->gpr[16] = cpu->gpr[3];   /* or r16, r3, r3 */
label_800B4FA8:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)136);   /* lfs f0,136(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4FAC:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4FB0:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4FB4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4FC0;   /* 4, 2, 0x800B4FC0 */
label_800B4FB8:;
    cpu->gpr[15] = 255u;   /* li r15,255 */
label_800B4FBC:;
    goto label_800B4FE0;   /* b 0x800B4FE0 */
label_800B4FC0:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4FC4:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4FC8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4FD4;   /* 4, 2, 0x800B4FD4 */
label_800B4FCC:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4FD0:;
    goto label_800B4FDC;   /* b 0x800B4FDC */
label_800B4FD4:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4FD8:;
    cpu->lr = 0x800B4FDCu;   /* continuation of the call at 800B4FD8 */
    return 0x80695D84u;
label_800B4FDC:;
    cpu->gpr[15] = cpu->gpr[3];   /* or r15, r3, r3 */
label_800B4FE0:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lfs f0,140(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4FE4:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4FE8:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4FEC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4FF8;   /* 4, 2, 0x800B4FF8 */
label_800B4FF0:;
    cpu->gpr[3] = 255u;   /* li r3,255 */
label_800B4FF4:;
    goto label_800B5014;   /* b 0x800B5014 */
label_800B4FF8:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4FFC:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B5000:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B500C;   /* 4, 2, 0x800B500C */
label_800B5004:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B5008:;
    goto label_800B5014;   /* b 0x800B5014 */
label_800B500C:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B5010:;
    cpu->lr = 0x800B5014u;   /* continuation of the call at 800B5010 */
    return 0x80695D84u;
label_800B5014:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[17], 16) & 0xFFFF0000u;   /* rlwinm r0, r17, 16, 0, 15 */
label_800B5018:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 24) & 0xFF000000u;   /* rlwinm r3, r3, 24, 0, 7 */
label_800B501C:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B5020:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30296);   /* lfs f1,-30296(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800B5024:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[16], 8) & 0xFFFFFF00u;   /* rlwinm r3, r16, 8, 0, 23 */
label_800B5028:;
    cpu->gpr[4] = cpu->gpr[1] + 184u;   /* addi r4,r1,184 */
label_800B502C:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B5030:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_800B5034:;
    cpu->gpr[6] = cpu->gpr[15] | cpu->gpr[0];   /* or r6, r15, r0 */
label_800B5038:;
    cpu->gpr[5] = cpu->gpr[1] + 172u;   /* addi r5,r1,172 */
label_800B503C:;
    cpu->lr = 0x800B5040u;   /* continuation of the call at 800B503C */
    return 0x80063764u;
}

u32 tls_native_fn_800B4F6C(CPUState* cpu) {
    goto label_800B4F6C;   /* the region is a graph: enter at the row's pc */
label_800B4F6C:;
    cpu->gpr[17] = cpu->gpr[3];   /* or r17, r3, r3 */
label_800B4F70:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lfs f0,132(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4F74:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4F78:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4F7C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4F88;   /* 4, 2, 0x800B4F88 */
label_800B4F80:;
    cpu->gpr[16] = 255u;   /* li r16,255 */
label_800B4F84:;
    goto label_800B4FA8;   /* b 0x800B4FA8 */
label_800B4F88:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4F8C:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4F90:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4F9C;   /* 4, 2, 0x800B4F9C */
label_800B4F94:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4F98:;
    goto label_800B4FA4;   /* b 0x800B4FA4 */
label_800B4F9C:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4FA0:;
    cpu->lr = 0x800B4FA4u;   /* continuation of the call at 800B4FA0 */
    return 0x80695D84u;
label_800B4FA4:;
    cpu->gpr[16] = cpu->gpr[3];   /* or r16, r3, r3 */
label_800B4FA8:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)136);   /* lfs f0,136(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4FAC:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4FB0:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4FB4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4FC0;   /* 4, 2, 0x800B4FC0 */
label_800B4FB8:;
    cpu->gpr[15] = 255u;   /* li r15,255 */
label_800B4FBC:;
    goto label_800B4FE0;   /* b 0x800B4FE0 */
label_800B4FC0:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4FC4:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4FC8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4FD4;   /* 4, 2, 0x800B4FD4 */
label_800B4FCC:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4FD0:;
    goto label_800B4FDC;   /* b 0x800B4FDC */
label_800B4FD4:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4FD8:;
    cpu->lr = 0x800B4FDCu;   /* continuation of the call at 800B4FD8 */
    return 0x80695D84u;
label_800B4FDC:;
    cpu->gpr[15] = cpu->gpr[3];   /* or r15, r3, r3 */
label_800B4FE0:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lfs f0,140(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4FE4:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4FE8:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4FEC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4FF8;   /* 4, 2, 0x800B4FF8 */
label_800B4FF0:;
    cpu->gpr[3] = 255u;   /* li r3,255 */
label_800B4FF4:;
    goto label_800B5014;   /* b 0x800B5014 */
label_800B4FF8:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4FFC:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B5000:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B500C;   /* 4, 2, 0x800B500C */
label_800B5004:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B5008:;
    goto label_800B5014;   /* b 0x800B5014 */
label_800B500C:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B5010:;
    cpu->lr = 0x800B5014u;   /* continuation of the call at 800B5010 */
    return 0x80695D84u;
label_800B5014:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[17], 16) & 0xFFFF0000u;   /* rlwinm r0, r17, 16, 0, 15 */
label_800B5018:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 24) & 0xFF000000u;   /* rlwinm r3, r3, 24, 0, 7 */
label_800B501C:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B5020:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30296);   /* lfs f1,-30296(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800B5024:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[16], 8) & 0xFFFFFF00u;   /* rlwinm r3, r16, 8, 0, 23 */
label_800B5028:;
    cpu->gpr[4] = cpu->gpr[1] + 184u;   /* addi r4,r1,184 */
label_800B502C:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B5030:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_800B5034:;
    cpu->gpr[6] = cpu->gpr[15] | cpu->gpr[0];   /* or r6, r15, r0 */
label_800B5038:;
    cpu->gpr[5] = cpu->gpr[1] + 172u;   /* addi r5,r1,172 */
label_800B503C:;
    cpu->lr = 0x800B5040u;   /* continuation of the call at 800B503C */
    return 0x80063764u;
}

u32 tls_native_fn_800B4FA4(CPUState* cpu) {
    goto label_800B4FA4;   /* the region is a graph: enter at the row's pc */
label_800B4FA4:;
    cpu->gpr[16] = cpu->gpr[3];   /* or r16, r3, r3 */
label_800B4FA8:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)136);   /* lfs f0,136(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4FAC:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4FB0:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4FB4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4FC0;   /* 4, 2, 0x800B4FC0 */
label_800B4FB8:;
    cpu->gpr[15] = 255u;   /* li r15,255 */
label_800B4FBC:;
    goto label_800B4FE0;   /* b 0x800B4FE0 */
label_800B4FC0:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4FC4:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B4FC8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4FD4;   /* 4, 2, 0x800B4FD4 */
label_800B4FCC:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B4FD0:;
    goto label_800B4FDC;   /* b 0x800B4FDC */
label_800B4FD4:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B4FD8:;
    cpu->lr = 0x800B4FDCu;   /* continuation of the call at 800B4FD8 */
    return 0x80695D84u;
label_800B4FDC:;
    cpu->gpr[15] = cpu->gpr[3];   /* or r15, r3, r3 */
label_800B4FE0:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lfs f0,140(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4FE4:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4FE8:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4FEC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4FF8;   /* 4, 2, 0x800B4FF8 */
label_800B4FF0:;
    cpu->gpr[3] = 255u;   /* li r3,255 */
label_800B4FF4:;
    goto label_800B5014;   /* b 0x800B5014 */
label_800B4FF8:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4FFC:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B5000:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B500C;   /* 4, 2, 0x800B500C */
label_800B5004:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B5008:;
    goto label_800B5014;   /* b 0x800B5014 */
label_800B500C:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B5010:;
    cpu->lr = 0x800B5014u;   /* continuation of the call at 800B5010 */
    return 0x80695D84u;
label_800B5014:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[17], 16) & 0xFFFF0000u;   /* rlwinm r0, r17, 16, 0, 15 */
label_800B5018:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 24) & 0xFF000000u;   /* rlwinm r3, r3, 24, 0, 7 */
label_800B501C:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B5020:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30296);   /* lfs f1,-30296(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800B5024:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[16], 8) & 0xFFFFFF00u;   /* rlwinm r3, r16, 8, 0, 23 */
label_800B5028:;
    cpu->gpr[4] = cpu->gpr[1] + 184u;   /* addi r4,r1,184 */
label_800B502C:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B5030:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_800B5034:;
    cpu->gpr[6] = cpu->gpr[15] | cpu->gpr[0];   /* or r6, r15, r0 */
label_800B5038:;
    cpu->gpr[5] = cpu->gpr[1] + 172u;   /* addi r5,r1,172 */
label_800B503C:;
    cpu->lr = 0x800B5040u;   /* continuation of the call at 800B503C */
    return 0x80063764u;
}

u32 tls_native_fn_800B4FDC(CPUState* cpu) {
    goto label_800B4FDC;   /* the region is a graph: enter at the row's pc */
label_800B4FDC:;
    cpu->gpr[15] = cpu->gpr[3];   /* or r15, r3, r3 */
label_800B4FE0:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lfs f0,140(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4FE4:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B4FE8:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B4FEC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B4FF8;   /* 4, 2, 0x800B4FF8 */
label_800B4FF0:;
    cpu->gpr[3] = 255u;   /* li r3,255 */
label_800B4FF4:;
    goto label_800B5014;   /* b 0x800B5014 */
label_800B4FF8:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B4FFC:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B5000:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B500C;   /* 4, 2, 0x800B500C */
label_800B5004:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B5008:;
    goto label_800B5014;   /* b 0x800B5014 */
label_800B500C:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B5010:;
    cpu->lr = 0x800B5014u;   /* continuation of the call at 800B5010 */
    return 0x80695D84u;
label_800B5014:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[17], 16) & 0xFFFF0000u;   /* rlwinm r0, r17, 16, 0, 15 */
label_800B5018:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 24) & 0xFF000000u;   /* rlwinm r3, r3, 24, 0, 7 */
label_800B501C:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B5020:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30296);   /* lfs f1,-30296(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800B5024:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[16], 8) & 0xFFFFFF00u;   /* rlwinm r3, r16, 8, 0, 23 */
label_800B5028:;
    cpu->gpr[4] = cpu->gpr[1] + 184u;   /* addi r4,r1,184 */
label_800B502C:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B5030:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_800B5034:;
    cpu->gpr[6] = cpu->gpr[15] | cpu->gpr[0];   /* or r6, r15, r0 */
label_800B5038:;
    cpu->gpr[5] = cpu->gpr[1] + 172u;   /* addi r5,r1,172 */
label_800B503C:;
    cpu->lr = 0x800B5040u;   /* continuation of the call at 800B503C */
    return 0x80063764u;
}

u32 tls_native_fn_800B5014(CPUState* cpu) {
    cpu->gpr[0] = tls_rotl32(cpu->gpr[17], 16) & 0xFFFF0000u;   /* rlwinm r0, r17, 16, 0, 15 */
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 24) & 0xFF000000u;   /* rlwinm r3, r3, 24, 0, 7 */
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30296);   /* lfs f1,-30296(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = tls_rotl32(cpu->gpr[16], 8) & 0xFFFFFF00u;   /* rlwinm r3, r16, 8, 0, 23 */
    cpu->gpr[4] = cpu->gpr[1] + 184u;   /* addi r4,r1,184 */
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
    cpu->gpr[6] = cpu->gpr[15] | cpu->gpr[0];   /* or r6, r15, r0 */
    cpu->gpr[5] = cpu->gpr[1] + 172u;   /* addi r5,r1,172 */
    cpu->lr = 0x800B5040u;
    return 0x80063764u;
}

u32 tls_native_fn_800B5040(CPUState* cpu) {
    goto label_800B5040;   /* the region is a graph: enter at the row's pc */
label_800B5040:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lfs f0,128(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B5044:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B5048:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B504C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B5058;   /* 4, 2, 0x800B5058 */
label_800B5050:;
    cpu->gpr[15] = 255u;   /* li r15,255 */
label_800B5054:;
    goto label_800B5078;   /* b 0x800B5078 */
label_800B5058:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B505C:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B5060:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B506C;   /* 4, 2, 0x800B506C */
label_800B5064:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B5068:;
    goto label_800B5074;   /* b 0x800B5074 */
label_800B506C:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B5070:;
    cpu->lr = 0x800B5074u;   /* continuation of the call at 800B5070 */
    return 0x80695D84u;
label_800B5074:;
    cpu->gpr[15] = cpu->gpr[3];   /* or r15, r3, r3 */
label_800B5078:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lfs f0,132(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B507C:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B5080:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B5084:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B5090;   /* 4, 2, 0x800B5090 */
label_800B5088:;
    cpu->gpr[16] = 255u;   /* li r16,255 */
label_800B508C:;
    goto label_800B50B0;   /* b 0x800B50B0 */
label_800B5090:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B5094:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B5098:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B50A4;   /* 4, 2, 0x800B50A4 */
label_800B509C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B50A0:;
    goto label_800B50AC;   /* b 0x800B50AC */
label_800B50A4:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B50A8:;
    cpu->lr = 0x800B50ACu;   /* continuation of the call at 800B50A8 */
    return 0x80695D84u;
label_800B50AC:;
    cpu->gpr[16] = cpu->gpr[3];   /* or r16, r3, r3 */
label_800B50B0:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)136);   /* lfs f0,136(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B50B4:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B50B8:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B50BC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B50C8;   /* 4, 2, 0x800B50C8 */
label_800B50C0:;
    cpu->gpr[17] = 255u;   /* li r17,255 */
label_800B50C4:;
    goto label_800B50E8;   /* b 0x800B50E8 */
label_800B50C8:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B50CC:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B50D0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B50DC;   /* 4, 2, 0x800B50DC */
label_800B50D4:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B50D8:;
    goto label_800B50E4;   /* b 0x800B50E4 */
label_800B50DC:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B50E0:;
    cpu->lr = 0x800B50E4u;   /* continuation of the call at 800B50E0 */
    return 0x80695D84u;
label_800B50E4:;
    cpu->gpr[17] = cpu->gpr[3];   /* or r17, r3, r3 */
label_800B50E8:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lfs f0,140(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B50EC:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B50F0:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B50F4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B5100;   /* 4, 2, 0x800B5100 */
label_800B50F8:;
    cpu->gpr[3] = 255u;   /* li r3,255 */
label_800B50FC:;
    goto label_800B511C;   /* b 0x800B511C */
label_800B5100:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B5104:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B5108:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B5114;   /* 4, 2, 0x800B5114 */
label_800B510C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B5110:;
    goto label_800B511C;   /* b 0x800B511C */
label_800B5114:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B5118:;
    cpu->lr = 0x800B511Cu;   /* continuation of the call at 800B5118 */
    return 0x80695D84u;
label_800B511C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[15], 16) & 0xFFFF0000u;   /* rlwinm r0, r15, 16, 0, 15 */
label_800B5120:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 24) & 0xFF000000u;   /* rlwinm r3, r3, 24, 0, 7 */
label_800B5124:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B5128:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30296);   /* lfs f1,-30296(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800B512C:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[16], 8) & 0xFFFFFF00u;   /* rlwinm r3, r16, 8, 0, 23 */
label_800B5130:;
    cpu->gpr[4] = cpu->gpr[1] + 172u;   /* addi r4,r1,172 */
label_800B5134:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B5138:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_800B513C:;
    cpu->gpr[6] = cpu->gpr[17] | cpu->gpr[0];   /* or r6, r17, r0 */
label_800B5140:;
    cpu->gpr[5] = cpu->gpr[1] + 196u;   /* addi r5,r1,196 */
label_800B5144:;
    cpu->lr = 0x800B5148u;   /* continuation of the call at 800B5144 */
    return 0x80063764u;
}

u32 tls_native_fn_800B5074(CPUState* cpu) {
    goto label_800B5074;   /* the region is a graph: enter at the row's pc */
label_800B5074:;
    cpu->gpr[15] = cpu->gpr[3];   /* or r15, r3, r3 */
label_800B5078:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lfs f0,132(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B507C:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B5080:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B5084:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B5090;   /* 4, 2, 0x800B5090 */
label_800B5088:;
    cpu->gpr[16] = 255u;   /* li r16,255 */
label_800B508C:;
    goto label_800B50B0;   /* b 0x800B50B0 */
label_800B5090:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B5094:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B5098:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B50A4;   /* 4, 2, 0x800B50A4 */
label_800B509C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B50A0:;
    goto label_800B50AC;   /* b 0x800B50AC */
label_800B50A4:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B50A8:;
    cpu->lr = 0x800B50ACu;   /* continuation of the call at 800B50A8 */
    return 0x80695D84u;
label_800B50AC:;
    cpu->gpr[16] = cpu->gpr[3];   /* or r16, r3, r3 */
label_800B50B0:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)136);   /* lfs f0,136(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B50B4:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B50B8:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B50BC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B50C8;   /* 4, 2, 0x800B50C8 */
label_800B50C0:;
    cpu->gpr[17] = 255u;   /* li r17,255 */
label_800B50C4:;
    goto label_800B50E8;   /* b 0x800B50E8 */
label_800B50C8:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B50CC:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B50D0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B50DC;   /* 4, 2, 0x800B50DC */
label_800B50D4:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B50D8:;
    goto label_800B50E4;   /* b 0x800B50E4 */
label_800B50DC:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B50E0:;
    cpu->lr = 0x800B50E4u;   /* continuation of the call at 800B50E0 */
    return 0x80695D84u;
label_800B50E4:;
    cpu->gpr[17] = cpu->gpr[3];   /* or r17, r3, r3 */
label_800B50E8:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lfs f0,140(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B50EC:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B50F0:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B50F4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B5100;   /* 4, 2, 0x800B5100 */
label_800B50F8:;
    cpu->gpr[3] = 255u;   /* li r3,255 */
label_800B50FC:;
    goto label_800B511C;   /* b 0x800B511C */
label_800B5100:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B5104:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B5108:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B5114;   /* 4, 2, 0x800B5114 */
label_800B510C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B5110:;
    goto label_800B511C;   /* b 0x800B511C */
label_800B5114:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B5118:;
    cpu->lr = 0x800B511Cu;   /* continuation of the call at 800B5118 */
    return 0x80695D84u;
label_800B511C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[15], 16) & 0xFFFF0000u;   /* rlwinm r0, r15, 16, 0, 15 */
label_800B5120:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 24) & 0xFF000000u;   /* rlwinm r3, r3, 24, 0, 7 */
label_800B5124:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B5128:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30296);   /* lfs f1,-30296(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800B512C:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[16], 8) & 0xFFFFFF00u;   /* rlwinm r3, r16, 8, 0, 23 */
label_800B5130:;
    cpu->gpr[4] = cpu->gpr[1] + 172u;   /* addi r4,r1,172 */
label_800B5134:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B5138:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_800B513C:;
    cpu->gpr[6] = cpu->gpr[17] | cpu->gpr[0];   /* or r6, r17, r0 */
label_800B5140:;
    cpu->gpr[5] = cpu->gpr[1] + 196u;   /* addi r5,r1,196 */
label_800B5144:;
    cpu->lr = 0x800B5148u;   /* continuation of the call at 800B5144 */
    return 0x80063764u;
}

u32 tls_native_fn_800B50AC(CPUState* cpu) {
    goto label_800B50AC;   /* the region is a graph: enter at the row's pc */
label_800B50AC:;
    cpu->gpr[16] = cpu->gpr[3];   /* or r16, r3, r3 */
label_800B50B0:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)136);   /* lfs f0,136(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B50B4:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B50B8:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B50BC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B50C8;   /* 4, 2, 0x800B50C8 */
label_800B50C0:;
    cpu->gpr[17] = 255u;   /* li r17,255 */
label_800B50C4:;
    goto label_800B50E8;   /* b 0x800B50E8 */
label_800B50C8:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B50CC:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B50D0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B50DC;   /* 4, 2, 0x800B50DC */
label_800B50D4:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B50D8:;
    goto label_800B50E4;   /* b 0x800B50E4 */
label_800B50DC:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B50E0:;
    cpu->lr = 0x800B50E4u;   /* continuation of the call at 800B50E0 */
    return 0x80695D84u;
label_800B50E4:;
    cpu->gpr[17] = cpu->gpr[3];   /* or r17, r3, r3 */
label_800B50E8:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lfs f0,140(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B50EC:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B50F0:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B50F4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B5100;   /* 4, 2, 0x800B5100 */
label_800B50F8:;
    cpu->gpr[3] = 255u;   /* li r3,255 */
label_800B50FC:;
    goto label_800B511C;   /* b 0x800B511C */
label_800B5100:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B5104:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B5108:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B5114;   /* 4, 2, 0x800B5114 */
label_800B510C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B5110:;
    goto label_800B511C;   /* b 0x800B511C */
label_800B5114:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B5118:;
    cpu->lr = 0x800B511Cu;   /* continuation of the call at 800B5118 */
    return 0x80695D84u;
label_800B511C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[15], 16) & 0xFFFF0000u;   /* rlwinm r0, r15, 16, 0, 15 */
label_800B5120:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 24) & 0xFF000000u;   /* rlwinm r3, r3, 24, 0, 7 */
label_800B5124:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B5128:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30296);   /* lfs f1,-30296(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800B512C:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[16], 8) & 0xFFFFFF00u;   /* rlwinm r3, r16, 8, 0, 23 */
label_800B5130:;
    cpu->gpr[4] = cpu->gpr[1] + 172u;   /* addi r4,r1,172 */
label_800B5134:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B5138:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_800B513C:;
    cpu->gpr[6] = cpu->gpr[17] | cpu->gpr[0];   /* or r6, r17, r0 */
label_800B5140:;
    cpu->gpr[5] = cpu->gpr[1] + 196u;   /* addi r5,r1,196 */
label_800B5144:;
    cpu->lr = 0x800B5148u;   /* continuation of the call at 800B5144 */
    return 0x80063764u;
}

u32 tls_native_fn_800B50E4(CPUState* cpu) {
    goto label_800B50E4;   /* the region is a graph: enter at the row's pc */
label_800B50E4:;
    cpu->gpr[17] = cpu->gpr[3];   /* or r17, r3, r3 */
label_800B50E8:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lfs f0,140(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B50EC:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[28], true);   /* fcmpo cr0, f0, f28 */
label_800B50F0:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_800B50F4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B5100;   /* 4, 2, 0x800B5100 */
label_800B50F8:;
    cpu->gpr[3] = 255u;   /* li r3,255 */
label_800B50FC:;
    goto label_800B511C;   /* b 0x800B511C */
label_800B5100:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_800B5104:;
    { u32 a = (cpu->cr >> (31u - 0u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 0, 2 */
label_800B5108:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B5114;   /* 4, 2, 0x800B5114 */
label_800B510C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800B5110:;
    goto label_800B511C;   /* b 0x800B511C */
label_800B5114:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[29], cpu->fpr[0], cpu->fpr[30], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f29, f0, f30 */
label_800B5118:;
    cpu->lr = 0x800B511Cu;   /* continuation of the call at 800B5118 */
    return 0x80695D84u;
label_800B511C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[15], 16) & 0xFFFF0000u;   /* rlwinm r0, r15, 16, 0, 15 */
label_800B5120:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 24) & 0xFF000000u;   /* rlwinm r3, r3, 24, 0, 7 */
label_800B5124:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B5128:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30296);   /* lfs f1,-30296(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800B512C:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[16], 8) & 0xFFFFFF00u;   /* rlwinm r3, r16, 8, 0, 23 */
label_800B5130:;
    cpu->gpr[4] = cpu->gpr[1] + 172u;   /* addi r4,r1,172 */
label_800B5134:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B5138:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_800B513C:;
    cpu->gpr[6] = cpu->gpr[17] | cpu->gpr[0];   /* or r6, r17, r0 */
label_800B5140:;
    cpu->gpr[5] = cpu->gpr[1] + 196u;   /* addi r5,r1,196 */
label_800B5144:;
    cpu->lr = 0x800B5148u;   /* continuation of the call at 800B5144 */
    return 0x80063764u;
}

u32 tls_native_fn_800B511C(CPUState* cpu) {
    cpu->gpr[0] = tls_rotl32(cpu->gpr[15], 16) & 0xFFFF0000u;   /* rlwinm r0, r15, 16, 0, 15 */
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 24) & 0xFF000000u;   /* rlwinm r3, r3, 24, 0, 7 */
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30296);   /* lfs f1,-30296(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = tls_rotl32(cpu->gpr[16], 8) & 0xFFFFFF00u;   /* rlwinm r3, r16, 8, 0, 23 */
    cpu->gpr[4] = cpu->gpr[1] + 172u;   /* addi r4,r1,172 */
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
    cpu->gpr[6] = cpu->gpr[17] | cpu->gpr[0];   /* or r6, r17, r0 */
    cpu->gpr[5] = cpu->gpr[1] + 196u;   /* addi r5,r1,196 */
    cpu->lr = 0x800B5148u;
    return 0x80063764u;
}

u32 tls_native_fn_800B5148(CPUState* cpu) {
    goto label_800B5148;   /* the region is a graph: enter at the row's pc */
label_800B48BC:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[14]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r14, 4 */
label_800B48C0:;
    cpu->gpr[26] = mem_read16(cpu, cpu->gpr[21] + (u32)(s32)0);   /* lhz r26,0(r21) */
label_800B48C4:;
    cpu->gpr[25] = mem_read16(cpu, cpu->gpr[21] + (u32)(s32)2);   /* lhz r25,2(r21) */
label_800B48C8:;
    cpu->gpr[24] = mem_read16(cpu, cpu->gpr[21] + (u32)(s32)4);   /* lhz r24,4(r21) */
label_800B48CC:;
    cpu->gpr[21] = cpu->gpr[21] + 6u;   /* addi r21,r21,6 */
label_800B48D0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B492C;   /* 4, 2, 0x800B492C */
label_800B48D4:;
    cpu->downcount -= 28u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[26] * 12);   /* mulli r0, r26, 12 */
label_800B48D8:;
    cpu->gpr[3] = cpu->gpr[22] + cpu->gpr[0];   /* add r3, r22, r0 */
label_800B48DC:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lfs f2,8(r3) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B48E0:;
    cpu->gpr[4] = (u32)((s32)cpu->gpr[25] * 12);   /* mulli r4, r25, 12 */
label_800B48E4:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800B48E4u);   /* psq_l f1, 0(r3), 0, 0 */
label_800B48E8:;
    cpu->gpr[3] = cpu->gpr[1] + 196u;   /* addi r3,r1,196 */
label_800B48EC:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800B48ECu);   /* psq_st f1, 0(r3), 0, 0 */
label_800B48F0:;
    cpu->gpr[3] = cpu->gpr[22] + cpu->gpr[4];   /* add r3, r22, r4 */
label_800B48F4:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[24] * 12);   /* mulli r0, r24, 12 */
label_800B48F8:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)204, (f32)cpu->fpr[2]);   /* stfs f2,204(r1) */
label_800B48FC:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lfs f2,8(r3) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B4900:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800B4900u);   /* psq_l f1, 0(r3), 0, 0 */
label_800B4904:;
    cpu->gpr[3] = cpu->gpr[1] + 184u;   /* addi r3,r1,184 */
label_800B4908:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800B4908u);   /* psq_st f1, 0(r3), 0, 0 */
label_800B490C:;
    cpu->gpr[4] = cpu->gpr[22] + cpu->gpr[0];   /* add r4, r22, r0 */
label_800B4910:;
    cpu->gpr[3] = cpu->gpr[1] + 172u;   /* addi r3,r1,172 */
label_800B4914:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x800B4914u);   /* psq_l f1, 0(r4), 0, 0 */
label_800B4918:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)192, (f32)cpu->fpr[2]);   /* stfs f2,192(r1) */
label_800B491C:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lfs f2,8(r4) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B4920:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800B4920u);   /* psq_st f1, 0(r3), 0, 0 */
label_800B4924:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)180, (f32)cpu->fpr[2]);   /* stfs f2,180(r1) */
label_800B4928:;
    goto label_800B49C4;   /* b 0x800B49C4 */
label_800B492C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[14]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r14, 1 */
label_800B4930:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B49C4;   /* 4, 2, 0x800B49C4 */
label_800B4934:;
    cpu->downcount -= 37u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r0,12(r1) */
label_800B4938:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 8) & 0xFFFFFF00u;   /* rlwinm r0, r0, 8, 0, 23 */
label_800B493C:;
    cpu->gpr[3] = cpu->gpr[0] | 0x00000007u;   /* ori r3, r0, 0x0007 */
label_800B4940:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 16) & 0xFFFF0000u;   /* rlwinm r0, r3, 16, 0, 15 */
label_800B4944:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800B4948:;
    cpu->gqr[6] = cpu->gpr[0];   /* mtgqr6 */
label_800B494C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[26], 2) & 0x0003FFFCu;   /* rlwinm r0, r26, 2, 14, 29 */
label_800B4950:;
    cpu->gpr[0] = cpu->gpr[0] - cpu->gpr[26];   /* subf r0, r26, r0 */
label_800B4954:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r0, 1, 0, 30 */
label_800B4958:;
    cpu->gpr[3] = cpu->gpr[22] + cpu->gpr[0];   /* add r3, r22, r0 */
label_800B495C:;
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)0, true, 6u, false, 0x800B495Cu);   /* psq_l f0, 0(r3), 1, 6 */
label_800B4960:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)196, (f32)cpu->fpr[0]);   /* stfs f0,196(r1) */
label_800B4964:;
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)2, true, 6u, false, 0x800B4964u);   /* psq_l f0, 2(r3), 1, 6 */
label_800B4968:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)200, (f32)cpu->fpr[0]);   /* stfs f0,200(r1) */
label_800B496C:;
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)4, true, 6u, false, 0x800B496Cu);   /* psq_l f0, 4(r3), 1, 6 */
label_800B4970:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[25], 2) & 0x0003FFFCu;   /* rlwinm r0, r25, 2, 14, 29 */
label_800B4974:;
    cpu->gpr[0] = cpu->gpr[0] - cpu->gpr[25];   /* subf r0, r25, r0 */
label_800B4978:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)204, (f32)cpu->fpr[0]);   /* stfs f0,204(r1) */
label_800B497C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r0, 1, 0, 30 */
label_800B4980:;
    cpu->gpr[3] = cpu->gpr[22] + cpu->gpr[0];   /* add r3, r22, r0 */
label_800B4984:;
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)0, true, 6u, false, 0x800B4984u);   /* psq_l f0, 0(r3), 1, 6 */
label_800B4988:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)184, (f32)cpu->fpr[0]);   /* stfs f0,184(r1) */
label_800B498C:;
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)2, true, 6u, false, 0x800B498Cu);   /* psq_l f0, 2(r3), 1, 6 */
label_800B4990:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)188, (f32)cpu->fpr[0]);   /* stfs f0,188(r1) */
label_800B4994:;
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)4, true, 6u, false, 0x800B4994u);   /* psq_l f0, 4(r3), 1, 6 */
label_800B4998:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[24], 2) & 0x0003FFFCu;   /* rlwinm r0, r24, 2, 14, 29 */
label_800B499C:;
    cpu->gpr[0] = cpu->gpr[0] - cpu->gpr[24];   /* subf r0, r24, r0 */
label_800B49A0:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)192, (f32)cpu->fpr[0]);   /* stfs f0,192(r1) */
label_800B49A4:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r0, 1, 0, 30 */
label_800B49A8:;
    cpu->gpr[3] = cpu->gpr[22] + cpu->gpr[0];   /* add r3, r22, r0 */
label_800B49AC:;
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)0, true, 6u, false, 0x800B49ACu);   /* psq_l f0, 0(r3), 1, 6 */
label_800B49B0:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)172, (f32)cpu->fpr[0]);   /* stfs f0,172(r1) */
label_800B49B4:;
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)2, true, 6u, false, 0x800B49B4u);   /* psq_l f0, 2(r3), 1, 6 */
label_800B49B8:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)176, (f32)cpu->fpr[0]);   /* stfs f0,176(r1) */
label_800B49BC:;
    ppc_psq_load_inline(cpu, 0u, cpu->gpr[3] + (u32)(s32)4, true, 6u, false, 0x800B49BCu);   /* psq_l f0, 4(r3), 1, 6 */
label_800B49C0:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)180, (f32)cpu->fpr[0]);   /* stfs f0,180(r1) */
label_800B49C4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[23]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r23, 0 */
label_800B49C8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800B49FC;   /* 12, 2, 0x800B49FC */
label_800B49CC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[1] + 196u;   /* addi r4,r1,196 */
label_800B49D0:;
    cpu->gpr[3] = cpu->gpr[23];   /* or r3, r23, r23 */
label_800B49D4:;
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
label_800B49D8:;
    cpu->lr = 0x800B49DCu;   /* continuation of the call at 800B49D8 */
    return 0x805F93C0u;
label_800B49FC:;
    cpu->downcount -= 35u;   /* the chunk pays this on entry */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r31,-26380(r13) */
label_800B4A00:;
    cpu->gpr[3] = cpu->gpr[1] + 44u;   /* addi r3,r1,44 */
label_800B4A04:;
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)204);   /* lfs f5,204(r1) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_800B4A08:;
    cpu->gpr[4] = cpu->gpr[1] + 56u;   /* addi r4,r1,56 */
label_800B4A0C:;
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)276);   /* lfs f4,276(r31) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_800B4A10:;
    cpu->gpr[5] = cpu->gpr[1] + 68u;   /* addi r5,r1,68 */
label_800B4A14:;
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)192);   /* lfs f3,192(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800B4A18:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)180);   /* lfs f0,180(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4A1C:;
    ppc_fsubs(cpu, 12u, 5u, 4u);   /* fsubs f12, f5, f4 */
label_800B4A20:;
    ppc_fsubs(cpu, 9u, 3u, 5u);   /* fsubs f9, f3, f5 */
label_800B4A24:;
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)200);   /* lfs f6,200(r1) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
label_800B4A28:;
    ppc_fsubs(cpu, 7u, 0u, 5u);   /* fsubs f7, f0, f5 */
label_800B4A2C:;
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)272);   /* lfs f4,272(r31) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_800B4A30:;
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)268);   /* lfs f3,268(r31) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800B4A34:;
    ppc_fsubs(cpu, 11u, 6u, 4u);   /* fsubs f11, f6, f4 */
label_800B4A38:;
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)196);   /* lfs f5,196(r1) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_800B4A3C:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)188);   /* lfs f0,188(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4A40:;
    ppc_fsubs(cpu, 10u, 5u, 3u);   /* fsubs f10, f5, f3 */
label_800B4A44:;
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)184);   /* lfs f4,184(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_800B4A48:;
    ppc_fsubs(cpu, 8u, 0u, 6u);   /* fsubs f8, f0, f6 */
label_800B4A4C:;
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)176);   /* lfs f3,176(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800B4A50:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)172);   /* lfs f0,172(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800B4A54:;
    ppc_fsubs(cpu, 4u, 4u, 5u);   /* fsubs f4, f4, f5 */
label_800B4A58:;
    ppc_fsubs(cpu, 3u, 3u, 6u);   /* fsubs f3, f3, f6 */
label_800B4A5C:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[10]);   /* stfs f10,32(r1) */
label_800B4A60:;
    ppc_fsubs(cpu, 0u, 0u, 5u);   /* fsubs f0, f0, f5 */
label_800B4A64:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[11]);   /* stfs f11,36(r1) */
label_800B4A68:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[12]);   /* stfs f12,40(r1) */
label_800B4A6C:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[4]);   /* stfs f4,44(r1) */
label_800B4A70:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[8]);   /* stfs f8,48(r1) */
label_800B4A74:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[9]);   /* stfs f9,52(r1) */
label_800B4A78:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)56, (f32)cpu->fpr[0]);   /* stfs f0,56(r1) */
label_800B4A7C:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)60, (f32)cpu->fpr[3]);   /* stfs f3,60(r1) */
label_800B4A80:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)64, (f32)cpu->fpr[7]);   /* stfs f7,64(r1) */
label_800B4A84:;
    cpu->lr = 0x800B4A88u;   /* continuation of the call at 800B4A84 */
    return 0x805F99B0u;
label_800B5148:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r0,16(r1) */
label_800B514C:;
    cpu->gpr[15] = 3u;   /* li r15,3 */
label_800B5150:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800B5154:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800B522C;   /* 12, 2, 0x800B522C */
label_800B5158:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[16] = cpu->gpr[31] + 664u;   /* addi r16,r31,664 */
label_800B515C:;
    cpu->gpr[17] = 0u;   /* li r17,0 */
label_800B5160:;
    goto label_800B51B8;   /* b 0x800B51B8 */
label_800B5164:;
    cpu->downcount -= 18u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[17] + 1u;   /* addi r0,r17,1 */
label_800B5168:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[17], 1) & 0x00000001u;   /* rlwinm r6, r17, 1, 31, 31 */
label_800B516C:;
    cpu->gpr[3] = cpu->gpr[17] & 0x00000001u;   /* rlwinm r3,r17,0,31,31 */
label_800B5170:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[18]);   /* stw r18,20(r1) */
label_800B5174:;
    cpu->gpr[5] = cpu->gpr[3] ^ cpu->gpr[6];   /* xor r5, r3, r6 */
label_800B5178:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r4, r0, 1, 31, 31 */
label_800B517C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000001u;   /* rlwinm r0,r0,0,31,31 */
label_800B5180:;
    cpu->gpr[3] = cpu->gpr[16];   /* or r3, r16, r16 */
label_800B5184:;
    cpu->gpr[0] = cpu->gpr[0] ^ cpu->gpr[4];   /* xor r0, r0, r4 */
label_800B5188:;
    cpu->gpr[6] = cpu->gpr[5] - cpu->gpr[6];   /* subf r6, r6, r5 */
label_800B518C:;
    cpu->gpr[0] = cpu->gpr[0] - cpu->gpr[4];   /* subf r0, r4, r0 */
label_800B5190:;
    cpu->gpr[5] = cpu->gpr[15];   /* or r5, r15, r15 */
label_800B5194:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[6], 2) & 0xFFFFFFFCu;   /* rlwinm r4, r6, 2, 0, 29 */
label_800B5198:;
    cpu->gpr[7] = cpu->gpr[1] + 20u;   /* addi r7,r1,20 */
label_800B519C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_800B51A0:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[19] + cpu->gpr[4]);   /* lwzx r4, r19, r4 */
label_800B51A4:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[19] + cpu->gpr[0]);   /* lwzx r6, r19, r0 */
label_800B51A8:;
    cpu->lr = 0x800B51ACu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800B4390u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x800B4390u, &tls_cyc);   /* in-block call 0x800B4390 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED: hand it over */ }
    if (tls_native_call_continuation(cpu, 0x800B51ACu))
        return 0x800B51ACu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_800B51AC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[15] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r15,20(r1) */
label_800B51B0:;
    cpu->gpr[16] = cpu->gpr[16] + 16u;   /* addi r16,r16,16 */
label_800B51B4:;
    cpu->gpr[17] = cpu->gpr[17] + 1u;   /* addi r17,r17,1 */
label_800B51B8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[17]); s32 val_b = (s32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r17, 6 */
label_800B51BC:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800B51C8;   /* 4, 0, 0x800B51C8 */
label_800B51C0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[15]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r15, 3 */
label_800B51C4:;
    if ((cpu->cr & 0x80000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800B5164u;   /* loop yield: hand the head back */
        goto label_800B5164;
    }   /* 4, 0, 0x800B5164 */
label_800B51C8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[15]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r15, 3 */
label_800B51CC:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_800B53F4;   /* 12, 0, 0x800B53F4 */
label_800B51D0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[17] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r17,24(r1) */
label_800B51D4:;
    cpu->gpr[24] = 0u;   /* li r24,0 */
label_800B51D8:;
    cpu->gpr[16] = 0u;   /* li r16,0 */
label_800B51DC:;
    goto label_800B5220;   /* b 0x800B5220 */
label_800B51E0:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[17] + cpu->gpr[16];   /* add r3, r17, r16 */
label_800B51E4:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
label_800B51E8:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800B51E8u);   /* psq_l f1, 0(r3), 0, 0 */
label_800B51EC:;
    cpu->gpr[5] = cpu->gpr[30];   /* or r5, r30, r30 */
label_800B51F0:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lfs f2,8(r3) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B51F4:;
    cpu->gpr[3] = cpu->gpr[1] + 116u;   /* addi r3,r1,116 */
label_800B51F8:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)168, (f32)cpu->fpr[2]);   /* stfs f2,168(r1) */
label_800B51FC:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x800B51FCu);   /* psq_st f1, 0(r30), 0, 0 */
label_800B5200:;
    cpu->lr = 0x800B5204u;   /* continuation of the call at 800B5200 */
    return 0x800BFAC8u;
label_800B5220:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(cpu->gpr[15]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r24, r15 */
label_800B5224:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800B51E0u;   /* loop yield: hand the head back */
        goto label_800B51E0;
    }   /* 12, 0, 0x800B51E0 */
label_800B5228:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_800B53E4;   /* b 0x800B53E4 */
label_800B522C:;
    cpu->downcount -= 22u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[26], 28) & 0xF0000000u;   /* rlwinm r0, r26, 28, 0, 3 */
label_800B5230:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[26], 1) & 0x00000001u;   /* rlwinm r3, r26, 1, 31, 31 */
label_800B5234:;
    cpu->gpr[0] = cpu->gpr[0] - cpu->gpr[3];   /* subf r0, r3, r0 */
label_800B5238:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[25], 28) & 0xF0000000u;   /* rlwinm r5, r25, 28, 0, 3 */
label_800B523C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 4) & 0xFFFFFFFFu;   /* rlwinm r0, r0, 4, 0, 31 */
label_800B5240:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[25], 1) & 0x00000001u;   /* rlwinm r6, r25, 1, 31, 31 */
label_800B5244:;
    cpu->gpr[7] = cpu->gpr[0] + cpu->gpr[3];   /* add r7, r0, r3 */
label_800B5248:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[24], 28) & 0xF0000000u;   /* rlwinm r3, r24, 28, 0, 3 */
label_800B524C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[7], 1) & 0x0001FFFEu;   /* rlwinm r0, r7, 1, 15, 30 */
label_800B5250:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[24], 1) & 0x00000001u;   /* rlwinm r4, r24, 1, 31, 31 */
label_800B5254:;
    cpu->gpr[0] = mem_read16(cpu, cpu->gpr[28] + cpu->gpr[0]);   /* lhzx r0, r28, r0 */
label_800B5258:;
    cpu->gpr[5] = cpu->gpr[5] - cpu->gpr[6];   /* subf r5, r6, r5 */
label_800B525C:;
    cpu->gpr[3] = cpu->gpr[3] - cpu->gpr[4];   /* subf r3, r4, r3 */
label_800B5260:;
    cpu->gpr[16] = cpu->gpr[7] & 0x0000FFFFu;   /* rlwinm r16,r7,0,16,31 */
label_800B5264:;
    { u32 val_a = (u32)(cpu->gpr[26]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r26, r0 */
label_800B5268:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[5], 4) & 0xFFFFFFFFu;   /* rlwinm r5, r5, 4, 0, 31 */
label_800B526C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 4) & 0xFFFFFFFFu;   /* rlwinm r0, r3, 4, 0, 31 */
label_800B5270:;
    cpu->gpr[3] = cpu->gpr[5] + cpu->gpr[6];   /* add r3, r5, r6 */
label_800B5274:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[4];   /* add r0, r0, r4 */
label_800B5278:;
    cpu->gpr[17] = cpu->gpr[3] & 0x0000FFFFu;   /* rlwinm r17,r3,0,16,31 */
label_800B527C:;
    cpu->gpr[31] = cpu->gpr[0] & 0x0000FFFFu;   /* rlwinm r31,r0,0,16,31 */
label_800B5280:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B52A4;   /* 4, 2, 0x800B52A4 */
label_800B5284:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[16] * 12);   /* mulli r0, r16, 12 */
label_800B5288:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r3,24(r1) */
label_800B528C:;
    cpu->gpr[4] = cpu->gpr[20] + cpu->gpr[0];   /* add r4, r20, r0 */
label_800B5290:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lfs f2,8(r4) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B5294:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x800B5294u);   /* psq_l f1, 0(r4), 0, 0 */
label_800B5298:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800B5298u);   /* psq_st f1, 0(r3), 0, 0 */
label_800B529C:;
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)8, (f32)cpu->fpr[2]);   /* stfs f2,8(r3) */
label_800B52A0:;
    goto label_800B52EC;   /* b 0x800B52EC */
label_800B52A4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
label_800B52A8:;
    cpu->gpr[3] = cpu->gpr[1] + 104u;   /* addi r3,r1,104 */
label_800B52AC:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r5,24(r1) */
label_800B52B0:;
    cpu->lr = 0x800B52B4u;   /* continuation of the call at 800B52B0 */
    return 0x800BFAC8u;
label_800B52EC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[17], 1) & 0x0001FFFEu;   /* rlwinm r0, r17, 1, 15, 30 */
label_800B52F0:;
    cpu->gpr[0] = mem_read16(cpu, cpu->gpr[28] + cpu->gpr[0]);   /* lhzx r0, r28, r0 */
label_800B52F4:;
    { u32 val_a = (u32)(cpu->gpr[25]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r25, r0 */
label_800B52F8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B531C;   /* 4, 2, 0x800B531C */
label_800B52FC:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[17] * 12);   /* mulli r0, r17, 12 */
label_800B5300:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r3,24(r1) */
label_800B5304:;
    cpu->gpr[4] = cpu->gpr[20] + cpu->gpr[0];   /* add r4, r20, r0 */
label_800B5308:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lfs f2,8(r4) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B530C:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x800B530Cu);   /* psq_l f1, 0(r4), 0, 0 */
label_800B5310:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)12, false, 0u, false, 0x800B5310u);   /* psq_st f1, 12(r3), 0, 0 */
label_800B5314:;
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)20, (f32)cpu->fpr[2]);   /* stfs f2,20(r3) */
label_800B5318:;
    goto label_800B5368;   /* b 0x800B5368 */
label_800B531C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r5,24(r1) */
label_800B5320:;
    cpu->gpr[3] = cpu->gpr[1] + 92u;   /* addi r3,r1,92 */
label_800B5324:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
label_800B5328:;
    cpu->gpr[5] = cpu->gpr[5] + 12u;   /* addi r5,r5,12 */
label_800B532C:;
    cpu->lr = 0x800B5330u;   /* continuation of the call at 800B532C */
    return 0x800BFAC8u;
label_800B5368:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[31], 1) & 0x0001FFFEu;   /* rlwinm r0, r31, 1, 15, 30 */
label_800B536C:;
    cpu->gpr[0] = mem_read16(cpu, cpu->gpr[28] + cpu->gpr[0]);   /* lhzx r0, r28, r0 */
label_800B5370:;
    { u32 val_a = (u32)(cpu->gpr[24]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r24, r0 */
label_800B5374:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B5398;   /* 4, 2, 0x800B5398 */
label_800B5378:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[31] * 12);   /* mulli r0, r31, 12 */
label_800B537C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r3,24(r1) */
label_800B5380:;
    cpu->gpr[4] = cpu->gpr[20] + cpu->gpr[0];   /* add r4, r20, r0 */
label_800B5384:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lfs f2,8(r4) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B5388:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x800B5388u);   /* psq_l f1, 0(r4), 0, 0 */
label_800B538C:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x800B538Cu);   /* psq_st f1, 24(r3), 0, 0 */
label_800B5390:;
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)32, (f32)cpu->fpr[2]);   /* stfs f2,32(r3) */
label_800B5394:;
    goto label_800B53E4;   /* b 0x800B53E4 */
label_800B5398:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r5,24(r1) */
label_800B539C:;
    cpu->gpr[3] = cpu->gpr[1] + 80u;   /* addi r3,r1,80 */
label_800B53A0:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
label_800B53A4:;
    cpu->gpr[5] = cpu->gpr[5] + 24u;   /* addi r5,r5,24 */
label_800B53A8:;
    cpu->lr = 0x800B53ACu;   /* continuation of the call at 800B53A8 */
    return 0x800BFAC8u;
label_800B53E4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r4,24(r1) */
label_800B53E8:;
    cpu->gpr[5] = cpu->gpr[15];   /* or r5, r15, r15 */
label_800B53EC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r3,8(r1) */
label_800B53F0:;
    cpu->lr = 0x800B53F4u;   /* the chunk's bl */
    goto label_800B5528;   /* INLINED: the callee cannot return, so its code is in this region */
label_800B53F4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[27] = cpu->gpr[27] + 1u;   /* addi r27,r27,1 */
label_800B53F8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)208);   /* lwz r0,208(r1) */
label_800B53FC:;
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r27, r0 */
label_800B5400:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800B48BCu;   /* loop yield: hand the head back */
        goto label_800B48BC;
    }   /* 12, 0, 0x800B48BC */
label_800B5404:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 288u;   /* addi r11,r1,288 */
label_800B5408:;
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)344, false, 0u, false, 0x800B5408u);   /* psq_l f31, 344(r1), 0, 0 */
label_800B540C:;
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)336);   /* lfd f31,336(r1) */
label_800B5410:;
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)328, false, 0u, false, 0x800B5410u);   /* psq_l f30, 328(r1), 0, 0 */
label_800B5414:;
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)320);   /* lfd f30,320(r1) */
label_800B5418:;
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)312, false, 0u, false, 0x800B5418u);   /* psq_l f29, 312(r1), 0, 0 */
label_800B541C:;
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)304);   /* lfd f29,304(r1) */
label_800B5420:;
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)296, false, 0u, false, 0x800B5420u);   /* psq_l f28, 296(r1), 0, 0 */
label_800B5424:;
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)288);   /* lfd f28,288(r1) */
label_800B5428:;
    cpu->lr = 0x800B542Cu;   /* continuation of the call at 800B5428 */
    return 0x80695EC4u;
label_800B5528:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-224; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -224(r1) */
label_800B552C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800B5530:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)228, cpu->gpr[0]);   /* stw r0,228(r1) */
label_800B5534:;
    cpu->gpr[11] = cpu->gpr[1] + 208u;   /* addi r11,r1,208 */
label_800B5538:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)208, cpu->fpr[31]);   /* stfd f31,208(r1) */
label_800B553C:;
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)216, false, 0u, false, 0x800B553Cu);   /* psq_st f31, 216(r1), 0, 0 */
label_800B5540:;
    cpu->lr = 0x800B5544u;   /* continuation of the call at 800B5540 */
    return 0x80695E9Cu;
}

u32 tls_native_fn_800B5204(CPUState* cpu) {
    goto label_800B5204;   /* the region is a graph: enter at the row's pc */
label_800B51E0:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[17] + cpu->gpr[16];   /* add r3, r17, r16 */
label_800B51E4:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
label_800B51E8:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800B51E8u);   /* psq_l f1, 0(r3), 0, 0 */
label_800B51EC:;
    cpu->gpr[5] = cpu->gpr[30];   /* or r5, r30, r30 */
label_800B51F0:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lfs f2,8(r3) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B51F4:;
    cpu->gpr[3] = cpu->gpr[1] + 116u;   /* addi r3,r1,116 */
label_800B51F8:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)168, (f32)cpu->fpr[2]);   /* stfs f2,168(r1) */
label_800B51FC:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x800B51FCu);   /* psq_st f1, 0(r30), 0, 0 */
label_800B5200:;
    cpu->lr = 0x800B5204u;   /* continuation of the call at 800B5200 */
    return 0x800BFAC8u;
label_800B5204:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lfs f2,124(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B5208:;
    cpu->gpr[3] = cpu->gpr[17] + cpu->gpr[16];   /* add r3, r17, r16 */
label_800B520C:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)0, false, 0u, false, 0x800B520Cu);   /* psq_l f1, 0(r29), 0, 0 */
label_800B5210:;
    cpu->gpr[24] = cpu->gpr[24] + 1u;   /* addi r24,r24,1 */
label_800B5214:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800B5214u);   /* psq_st f1, 0(r3), 0, 0 */
label_800B5218:;
    cpu->gpr[16] = cpu->gpr[16] + 12u;   /* addi r16,r16,12 */
label_800B521C:;
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)8, (f32)cpu->fpr[2]);   /* stfs f2,8(r3) */
label_800B5220:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(cpu->gpr[15]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r24, r15 */
label_800B5224:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800B51E0u;   /* loop yield: hand the head back */
        goto label_800B51E0;
    }   /* 12, 0, 0x800B51E0 */
label_800B5228:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_800B53E4;   /* b 0x800B53E4 */
label_800B53E4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r4,24(r1) */
label_800B53E8:;
    cpu->gpr[5] = cpu->gpr[15];   /* or r5, r15, r15 */
label_800B53EC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r3,8(r1) */
label_800B53F0:;
    cpu->lr = 0x800B53F4u;   /* the chunk's bl */
    goto label_800B5528;   /* INLINED: the callee cannot return, so its code is in this region */
label_800B5528:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-224; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -224(r1) */
label_800B552C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800B5530:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)228, cpu->gpr[0]);   /* stw r0,228(r1) */
label_800B5534:;
    cpu->gpr[11] = cpu->gpr[1] + 208u;   /* addi r11,r1,208 */
label_800B5538:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)208, cpu->fpr[31]);   /* stfd f31,208(r1) */
label_800B553C:;
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)216, false, 0u, false, 0x800B553Cu);   /* psq_st f31, 216(r1), 0, 0 */
label_800B5540:;
    cpu->lr = 0x800B5544u;   /* continuation of the call at 800B5540 */
    return 0x80695E9Cu;
}

u32 tls_native_fn_800B52B4(CPUState* cpu) {
    goto label_800B52B4;   /* the region is a graph: enter at the row's pc */
label_800B52B4:;
    cpu->gpr[3] = cpu->gpr[1] + 104u;   /* addi r3,r1,104 */
label_800B52B8:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r4,24(r1) */
label_800B52BC:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfs f2,112(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B52C0:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[16], 1) & 0x0001FFFEu;   /* rlwinm r0, r16, 1, 15, 30 */
label_800B52C4:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800B52C4u);   /* psq_l f1, 0(r3), 0, 0 */
label_800B52C8:;
    cpu->gpr[5] = (u32)((s32)cpu->gpr[16] * 12);   /* mulli r5, r16, 12 */
label_800B52CC:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x800B52CCu);   /* psq_st f1, 0(r4), 0, 0 */
label_800B52D0:;
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)8, (f32)cpu->fpr[2]);   /* stfs f2,8(r4) */
label_800B52D4:;
    cpu->gpr[3] = cpu->gpr[20] + cpu->gpr[5];   /* add r3, r20, r5 */
label_800B52D8:;
    mem_write16(cpu, cpu->gpr[28] + cpu->gpr[0], (u16)cpu->gpr[26]);   /* sthx r26, r28, r0 */
label_800B52DC:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lfs f2,8(r4) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B52E0:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x800B52E0u);   /* psq_l f1, 0(r4), 0, 0 */
label_800B52E4:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800B52E4u);   /* psq_st f1, 0(r3), 0, 0 */
label_800B52E8:;
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)8, (f32)cpu->fpr[2]);   /* stfs f2,8(r3) */
label_800B52EC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[17], 1) & 0x0001FFFEu;   /* rlwinm r0, r17, 1, 15, 30 */
label_800B52F0:;
    cpu->gpr[0] = mem_read16(cpu, cpu->gpr[28] + cpu->gpr[0]);   /* lhzx r0, r28, r0 */
label_800B52F4:;
    { u32 val_a = (u32)(cpu->gpr[25]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r25, r0 */
label_800B52F8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B531C;   /* 4, 2, 0x800B531C */
label_800B52FC:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[17] * 12);   /* mulli r0, r17, 12 */
label_800B5300:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r3,24(r1) */
label_800B5304:;
    cpu->gpr[4] = cpu->gpr[20] + cpu->gpr[0];   /* add r4, r20, r0 */
label_800B5308:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lfs f2,8(r4) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B530C:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x800B530Cu);   /* psq_l f1, 0(r4), 0, 0 */
label_800B5310:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)12, false, 0u, false, 0x800B5310u);   /* psq_st f1, 12(r3), 0, 0 */
label_800B5314:;
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)20, (f32)cpu->fpr[2]);   /* stfs f2,20(r3) */
label_800B5318:;
    goto label_800B5368;   /* b 0x800B5368 */
label_800B531C:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r5,24(r1) */
label_800B5320:;
    cpu->gpr[3] = cpu->gpr[1] + 92u;   /* addi r3,r1,92 */
label_800B5324:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
label_800B5328:;
    cpu->gpr[5] = cpu->gpr[5] + 12u;   /* addi r5,r5,12 */
label_800B532C:;
    cpu->lr = 0x800B5330u;   /* continuation of the call at 800B532C */
    return 0x800BFAC8u;
label_800B5368:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[31], 1) & 0x0001FFFEu;   /* rlwinm r0, r31, 1, 15, 30 */
label_800B536C:;
    cpu->gpr[0] = mem_read16(cpu, cpu->gpr[28] + cpu->gpr[0]);   /* lhzx r0, r28, r0 */
label_800B5370:;
    { u32 val_a = (u32)(cpu->gpr[24]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r24, r0 */
label_800B5374:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B5398;   /* 4, 2, 0x800B5398 */
label_800B5378:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[31] * 12);   /* mulli r0, r31, 12 */
label_800B537C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r3,24(r1) */
label_800B5380:;
    cpu->gpr[4] = cpu->gpr[20] + cpu->gpr[0];   /* add r4, r20, r0 */
label_800B5384:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lfs f2,8(r4) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B5388:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x800B5388u);   /* psq_l f1, 0(r4), 0, 0 */
label_800B538C:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x800B538Cu);   /* psq_st f1, 24(r3), 0, 0 */
label_800B5390:;
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)32, (f32)cpu->fpr[2]);   /* stfs f2,32(r3) */
label_800B5394:;
    goto label_800B53E4;   /* b 0x800B53E4 */
label_800B5398:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r5,24(r1) */
label_800B539C:;
    cpu->gpr[3] = cpu->gpr[1] + 80u;   /* addi r3,r1,80 */
label_800B53A0:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
label_800B53A4:;
    cpu->gpr[5] = cpu->gpr[5] + 24u;   /* addi r5,r5,24 */
label_800B53A8:;
    cpu->lr = 0x800B53ACu;   /* continuation of the call at 800B53A8 */
    return 0x800BFAC8u;
label_800B53E4:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r4,24(r1) */
label_800B53E8:;
    cpu->gpr[5] = cpu->gpr[15];   /* or r5, r15, r15 */
label_800B53EC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r3,8(r1) */
label_800B53F0:;
    cpu->lr = 0x800B53F4u;   /* the chunk's bl */
    goto label_800B5528;   /* INLINED: the callee cannot return, so its code is in this region */
label_800B5528:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-224; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -224(r1) */
label_800B552C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800B5530:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)228, cpu->gpr[0]);   /* stw r0,228(r1) */
label_800B5534:;
    cpu->gpr[11] = cpu->gpr[1] + 208u;   /* addi r11,r1,208 */
label_800B5538:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)208, cpu->fpr[31]);   /* stfd f31,208(r1) */
label_800B553C:;
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)216, false, 0u, false, 0x800B553Cu);   /* psq_st f31, 216(r1), 0, 0 */
label_800B5540:;
    cpu->lr = 0x800B5544u;   /* continuation of the call at 800B5540 */
    return 0x80695E9Cu;
}

u32 tls_native_fn_800B5330(CPUState* cpu) {
    goto label_800B5330;   /* the region is a graph: enter at the row's pc */
label_800B5330:;
    cpu->gpr[3] = cpu->gpr[1] + 92u;   /* addi r3,r1,92 */
label_800B5334:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r4,24(r1) */
label_800B5338:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)100);   /* lfs f2,100(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B533C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[17], 1) & 0x0001FFFEu;   /* rlwinm r0, r17, 1, 15, 30 */
label_800B5340:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800B5340u);   /* psq_l f1, 0(r3), 0, 0 */
label_800B5344:;
    cpu->gpr[5] = (u32)((s32)cpu->gpr[17] * 12);   /* mulli r5, r17, 12 */
label_800B5348:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)12, false, 0u, false, 0x800B5348u);   /* psq_st f1, 12(r4), 0, 0 */
label_800B534C:;
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)20, (f32)cpu->fpr[2]);   /* stfs f2,20(r4) */
label_800B5350:;
    cpu->gpr[3] = cpu->gpr[20] + cpu->gpr[5];   /* add r3, r20, r5 */
label_800B5354:;
    mem_write16(cpu, cpu->gpr[28] + cpu->gpr[0], (u16)cpu->gpr[25]);   /* sthx r25, r28, r0 */
label_800B5358:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)20);   /* lfs f2,20(r4) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B535C:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)12, false, 0u, false, 0x800B535Cu);   /* psq_l f1, 12(r4), 0, 0 */
label_800B5360:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800B5360u);   /* psq_st f1, 0(r3), 0, 0 */
label_800B5364:;
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)8, (f32)cpu->fpr[2]);   /* stfs f2,8(r3) */
label_800B5368:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[31], 1) & 0x0001FFFEu;   /* rlwinm r0, r31, 1, 15, 30 */
label_800B536C:;
    cpu->gpr[0] = mem_read16(cpu, cpu->gpr[28] + cpu->gpr[0]);   /* lhzx r0, r28, r0 */
label_800B5370:;
    { u32 val_a = (u32)(cpu->gpr[24]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r24, r0 */
label_800B5374:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800B5398;   /* 4, 2, 0x800B5398 */
label_800B5378:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[31] * 12);   /* mulli r0, r31, 12 */
label_800B537C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r3,24(r1) */
label_800B5380:;
    cpu->gpr[4] = cpu->gpr[20] + cpu->gpr[0];   /* add r4, r20, r0 */
label_800B5384:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lfs f2,8(r4) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B5388:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x800B5388u);   /* psq_l f1, 0(r4), 0, 0 */
label_800B538C:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x800B538Cu);   /* psq_st f1, 24(r3), 0, 0 */
label_800B5390:;
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)32, (f32)cpu->fpr[2]);   /* stfs f2,32(r3) */
label_800B5394:;
    goto label_800B53E4;   /* b 0x800B53E4 */
label_800B5398:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r5,24(r1) */
label_800B539C:;
    cpu->gpr[3] = cpu->gpr[1] + 80u;   /* addi r3,r1,80 */
label_800B53A0:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
label_800B53A4:;
    cpu->gpr[5] = cpu->gpr[5] + 24u;   /* addi r5,r5,24 */
label_800B53A8:;
    cpu->lr = 0x800B53ACu;   /* continuation of the call at 800B53A8 */
    return 0x800BFAC8u;
label_800B53E4:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r4,24(r1) */
label_800B53E8:;
    cpu->gpr[5] = cpu->gpr[15];   /* or r5, r15, r15 */
label_800B53EC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r3,8(r1) */
label_800B53F0:;
    cpu->lr = 0x800B53F4u;   /* the chunk's bl */
    goto label_800B5528;   /* INLINED: the callee cannot return, so its code is in this region */
label_800B5528:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-224; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -224(r1) */
label_800B552C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800B5530:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)228, cpu->gpr[0]);   /* stw r0,228(r1) */
label_800B5534:;
    cpu->gpr[11] = cpu->gpr[1] + 208u;   /* addi r11,r1,208 */
label_800B5538:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)208, cpu->fpr[31]);   /* stfd f31,208(r1) */
label_800B553C:;
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)216, false, 0u, false, 0x800B553Cu);   /* psq_st f31, 216(r1), 0, 0 */
label_800B5540:;
    cpu->lr = 0x800B5544u;   /* continuation of the call at 800B5540 */
    return 0x80695E9Cu;
}

u32 tls_native_fn_800B53AC(CPUState* cpu) {
    goto label_800B53AC;   /* the region is a graph: enter at the row's pc */
label_800B53AC:;
    cpu->gpr[3] = cpu->gpr[1] + 80u;   /* addi r3,r1,80 */
label_800B53B0:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r4,24(r1) */
label_800B53B4:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)88);   /* lfs f2,88(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B53B8:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[31], 1) & 0x0001FFFEu;   /* rlwinm r0, r31, 1, 15, 30 */
label_800B53BC:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800B53BCu);   /* psq_l f1, 0(r3), 0, 0 */
label_800B53C0:;
    cpu->gpr[5] = (u32)((s32)cpu->gpr[31] * 12);   /* mulli r5, r31, 12 */
label_800B53C4:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x800B53C4u);   /* psq_st f1, 24(r4), 0, 0 */
label_800B53C8:;
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)32, (f32)cpu->fpr[2]);   /* stfs f2,32(r4) */
label_800B53CC:;
    cpu->gpr[3] = cpu->gpr[20] + cpu->gpr[5];   /* add r3, r20, r5 */
label_800B53D0:;
    mem_write16(cpu, cpu->gpr[28] + cpu->gpr[0], (u16)cpu->gpr[24]);   /* sthx r24, r28, r0 */
label_800B53D4:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)32);   /* lfs f2,32(r4) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800B53D8:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x800B53D8u);   /* psq_l f1, 24(r4), 0, 0 */
label_800B53DC:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800B53DCu);   /* psq_st f1, 0(r3), 0, 0 */
label_800B53E0:;
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)8, (f32)cpu->fpr[2]);   /* stfs f2,8(r3) */
label_800B53E4:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r4,24(r1) */
label_800B53E8:;
    cpu->gpr[5] = cpu->gpr[15];   /* or r5, r15, r15 */
label_800B53EC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r3,8(r1) */
label_800B53F0:;
    cpu->lr = 0x800B53F4u;   /* the chunk's bl */
    goto label_800B5528;   /* INLINED: the callee cannot return, so its code is in this region */
label_800B5528:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-224; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -224(r1) */
label_800B552C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800B5530:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)228, cpu->gpr[0]);   /* stw r0,228(r1) */
label_800B5534:;
    cpu->gpr[11] = cpu->gpr[1] + 208u;   /* addi r11,r1,208 */
label_800B5538:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)208, cpu->fpr[31]);   /* stfd f31,208(r1) */
label_800B553C:;
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)216, false, 0u, false, 0x800B553Cu);   /* psq_st f31, 216(r1), 0, 0 */
label_800B5540:;
    cpu->lr = 0x800B5544u;   /* continuation of the call at 800B5540 */
    return 0x80695E9Cu;
}

u32 tls_native_fn_800B542C(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)356);   /* lwz r0,356(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 352u;   /* addi r1,r1,352 */
    return cpu->lr;   /* blr */
}
