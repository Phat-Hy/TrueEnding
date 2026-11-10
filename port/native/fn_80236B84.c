/* Port of fn_80236B84 (0x80236B84, game_msg.c) - 5 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80236B84  tls_native_fn_80236B84  pc  none  0x80695E90	0x80236BA8   # piece 0
// PORT-ROW: 0x80236BA8  tls_native_fn_80236BA8  pc  none  yield:0x80236C50,yield:0x80236D4C,yield:0x80236E44   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x80236E14  tls_native_fn_80236E14  pc  none   # piece 2 (returns cpu->lr)
// PORT-ROW: 0x80236E68  tls_native_fn_80236E68  pc  none  yield:0x80236E44   # piece 3 (returns cpu->lr)
// PORT-ROW: 0x80236FEC  tls_native_fn_80236FEC  pc  none  ret:164   # piece 4 (returns the caller's lr from r1+164 - 4 columns?)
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
static f64 tls_ps_from_bits(u32 bits) { u64 x = bits; u64 exp = (x >> 23) & 0xFFu; u64 frac = x & 0x007FFFFFu; u64 result; if (exp > 0 && exp < 255) {  u64 y = !(exp >> 7); u64 z = (y << 61) | (y << 60) | (y << 59);  result = ((x & 0xC0000000u) << 32) | z | ((x & 0x3FFFFFFFu) << 29); } else if (exp == 0 && frac != 0) {  exp = 1023 - 126;  do { frac <<= 1; exp -= 1; } while ((frac & 0x00800000u) == 0);  result = ((x & 0x80000000u) << 32) | (exp << 52) | ((frac & 0x007FFFFFu) << 29); } else {  u64 y = exp >> 7; u64 z = (y << 61) | (y << 60) | (y << 59);  result = ((x & 0xC0000000u) << 32) | z | ((x & 0x3FFFFFFFu) << 29); } f64 value; memcpy(&value, &result, sizeof(value)); return value; }
static u32 tls_ps_to_bits(f64 value) { u64 bits; memcpy(&bits, &value, sizeof(bits)); u32 exp = (u32)((bits >> 52) & 0x7FFu); if (exp > 896 || (bits & 0x7FFFFFFFFFFFFFFFull) == 0)  return (u32)(((bits >> 32) & 0xC0000000u) | ((bits >> 29) & 0x3FFFFFFFu)); if (exp >= 874) {  u32 result = (u32)(0x80000000u | ((bits & 0x000FFFFFFFFFFFFFull) >> 21));  result >>= 905 - exp; result |= (u32)((bits >> 32) & 0x80000000u); return result; } return (u32)(((bits >> 32) & 0xC0000000u) | ((bits >> 29) & 0x3FFFFFFFu)); }

u32 tls_native_fn_80236B84(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-160; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -160(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)164, cpu->gpr[0]);   /* stw r0,164(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 128u;   /* addi r11,r1,128 */
    ppc_fp_available_inline(cpu, 0x80236B94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)144, cpu->fpr[31]);   /* stfd f31,144(r1) */
    ppc_fp_available_inline(cpu, 0x80236B98);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)152, false, 0u, false, 0x80236B98u);   /* psq_st f31, 152(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80236B9C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)128, cpu->fpr[30]);   /* stfd f30,128(r1) */
    ppc_fp_available_inline(cpu, 0x80236BA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x80236BA0u);   /* psq_st f30, 136(r1), 0, 0 */
    cpu->lr = 0x80236BA8u;
    return 0x80695E90u;
}

u32 tls_native_fn_80236BA8(CPUState* cpu) {
    goto label_80236BA8;   /* the region is a graph: enter at the row's pc */
label_80236BA8:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    cpu->gpr[11] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25396);   /* lwz r11,-25396(r13) */
label_80236BAC:;
    ppc_fp_available_inline(cpu, 0x80236BAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = cpu->fpr[1];   /* fmr f30, f1 */
label_80236BB0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-31432);   /* lwz r0,-31432(r13) */
label_80236BB4:;
    cpu->gpr[24] = cpu->gpr[3];   /* or r24, r3, r3 */
label_80236BB8:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)168);   /* lwz r31,168(r1) */
label_80236BBC:;
    cpu->gpr[25] = cpu->gpr[4];   /* or r25, r4, r4 */
label_80236BC0:;
    { s32 val_a = (s32)(cpu->gpr[11]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r11, r0 */
label_80236BC4:;
    cpu->gpr[26] = cpu->gpr[5];   /* or r26, r5, r5 */
label_80236BC8:;
    cpu->gpr[27] = cpu->gpr[6];   /* or r27, r6, r6 */
label_80236BCC:;
    cpu->gpr[28] = cpu->gpr[7];   /* or r28, r7, r7 */
label_80236BD0:;
    cpu->gpr[29] = cpu->gpr[8];   /* or r29, r8, r8 */
label_80236BD4:;
    cpu->gpr[30] = cpu->gpr[10];   /* or r30, r10, r10 */
label_80236BD8:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80236FD4;   /* 4, 0, 0x80236FD4 */
label_80236BDC:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80236BDC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21636);   /* lfs f0,-21636(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236BE0:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0xF0FFFFFFu) | (cr_bits << 24u); }   /* cmpwi cr1, r3, 0 */
label_80236BE4:;
    ppc_fp_available_inline(cpu, 0x80236BE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[0]);   /* stfs f0,44(r1) */
label_80236BE8:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_80236BEC:;
    ppc_fp_available_inline(cpu, 0x80236BEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21624);   /* lfs f31,-21624(r2) */
    cpu->ps1[31] = cpu->fpr[31];   /* lfs writes the paired-single half too */
label_80236BF0:;
    ppc_fp_available_inline(cpu, 0x80236BF0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[0]);   /* stfs f0,48(r1) */
label_80236BF4:;
    ppc_fp_available_inline(cpu, 0x80236BF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[0]);   /* stfs f0,52(r1) */
label_80236BF8:;
    ppc_fp_available_inline(cpu, 0x80236BF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[0]);   /* stfs f0,32(r1) */
label_80236BFC:;
    ppc_fp_available_inline(cpu, 0x80236BFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[0]);   /* stfs f0,36(r1) */
label_80236C00:;
    ppc_fp_available_inline(cpu, 0x80236C00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[0]);   /* stfs f0,40(r1) */
label_80236C04:;
    if ((cpu->cr & 0x04000000u) == 0u) goto label_80236D84;   /* 4, 5, 0x80236D84 */
label_80236C08:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 8 */
label_80236C0C:;
    cpu->gpr[6] = cpu->gpr[3] + 4294967288u;   /* addi r6,r3,-8 */
label_80236C10:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80236D34;   /* 4, 1, 0x80236D34 */
label_80236C14:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80236C18:;
    if ((cpu->cr & 0x08000000u) != 0u) goto label_80236C30;   /* 12, 4, 0x80236C30 */
label_80236C1C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[5] = 0x80000000u;   /* lis r5,-32768 */
label_80236C20:;
    cpu->gpr[0] = cpu->gpr[5] + 4294967294u;   /* addi r0,r5,-2 */
label_80236C24:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r3, r0 */
label_80236C28:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80236C30;   /* 12, 1, 0x80236C30 */
label_80236C2C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[7] = 1u;   /* li r7,1 */
label_80236C30:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_80236C34:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80236D34;   /* 12, 2, 0x80236D34 */
label_80236C38:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[6] + 7u;   /* addi r0,r6,7 */
label_80236C3C:;
    cpu->gpr[5] = cpu->gpr[25];   /* or r5, r25, r25 */
label_80236C40:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 29) & 0x1FFFFFFFu;   /* rlwinm r0, r0, 29, 3, 31 */
label_80236C44:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_80236C48:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_80236C4C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80236D34;   /* 4, 1, 0x80236D34 */
label_80236C50:;
    cpu->downcount -= 57u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80236C50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)32);   /* lfs f9,32(r1) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
label_80236C54:;
    cpu->gpr[8] = cpu->gpr[8] + 8u;   /* addi r8,r8,8 */
label_80236C58:;
    ppc_fp_available_inline(cpu, 0x80236C58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lfs f0,0(r5) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236C5C:;
    ppc_fp_available_inline(cpu, 0x80236C5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lfs f8,36(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
label_80236C60:;
    ppc_fp_available_inline(cpu, 0x80236C60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)4);   /* lfs f7,4(r5) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_80236C64:;
    ppc_fp_available_inline(cpu, 0x80236C64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 9u, 9u, 0u);   /* fadds f9, f9, f0 */
label_80236C68:;
    ppc_fp_available_inline(cpu, 0x80236C68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)20);   /* lfs f0,20(r5) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236C6C:;
    ppc_fp_available_inline(cpu, 0x80236C6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 11u, 8u, 7u);   /* fadds f11, f8, f7 */
label_80236C70:;
    ppc_fp_available_inline(cpu, 0x80236C70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lfs f10,40(r1) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
label_80236C74:;
    ppc_fp_available_inline(cpu, 0x80236C74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)8);   /* lfs f8,8(r5) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
label_80236C78:;
    ppc_fp_available_inline(cpu, 0x80236C78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 9u, 9u, 0u);   /* fadds f9, f9, f0 */
label_80236C7C:;
    ppc_fp_available_inline(cpu, 0x80236C7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)24);   /* lfs f0,24(r5) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236C80:;
    ppc_fp_available_inline(cpu, 0x80236C80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 12u, 10u, 8u);   /* fadds f12, f10, f8 */
label_80236C84:;
    ppc_fp_available_inline(cpu, 0x80236C84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)28);   /* lfs f8,28(r5) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
label_80236C88:;
    ppc_fp_available_inline(cpu, 0x80236C88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 10u, 11u, 0u);   /* fadds f10, f11, f0 */
label_80236C8C:;
    ppc_fp_available_inline(cpu, 0x80236C8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)40);   /* lfs f7,40(r5) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_80236C90:;
    ppc_fp_available_inline(cpu, 0x80236C90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 12u, 12u, 8u);   /* fadds f12, f12, f8 */
label_80236C94:;
    ppc_fp_available_inline(cpu, 0x80236C94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)44);   /* lfs f0,44(r5) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236C98:;
    ppc_fp_available_inline(cpu, 0x80236C98);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 11u, 9u, 7u);   /* fadds f11, f9, f7 */
label_80236C9C:;
    ppc_fp_available_inline(cpu, 0x80236C9C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)48);   /* lfs f9,48(r5) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
label_80236CA0:;
    ppc_fp_available_inline(cpu, 0x80236CA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 10u, 10u, 0u);   /* fadds f10, f10, f0 */
label_80236CA4:;
    ppc_fp_available_inline(cpu, 0x80236CA4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)60);   /* lfs f7,60(r5) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_80236CA8:;
    ppc_fp_available_inline(cpu, 0x80236CA8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 12u, 12u, 9u);   /* fadds f12, f12, f9 */
label_80236CAC:;
    ppc_fp_available_inline(cpu, 0x80236CAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)64);   /* lfs f0,64(r5) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236CB0:;
    ppc_fp_available_inline(cpu, 0x80236CB0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)68);   /* lfs f8,68(r5) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
label_80236CB4:;
    ppc_fp_available_inline(cpu, 0x80236CB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 11u, 11u, 7u);   /* fadds f11, f11, f7 */
label_80236CB8:;
    ppc_fp_available_inline(cpu, 0x80236CB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 10u, 10u, 0u);   /* fadds f10, f10, f0 */
label_80236CBC:;
    ppc_fp_available_inline(cpu, 0x80236CBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)80);   /* lfs f7,80(r5) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_80236CC0:;
    ppc_fp_available_inline(cpu, 0x80236CC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 12u, 12u, 8u);   /* fadds f12, f12, f8 */
label_80236CC4:;
    ppc_fp_available_inline(cpu, 0x80236CC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)84);   /* lfs f0,84(r5) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236CC8:;
    ppc_fp_available_inline(cpu, 0x80236CC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)88);   /* lfs f9,88(r5) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
label_80236CCC:;
    ppc_fp_available_inline(cpu, 0x80236CCC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 11u, 11u, 7u);   /* fadds f11, f11, f7 */
label_80236CD0:;
    ppc_fp_available_inline(cpu, 0x80236CD0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 10u, 10u, 0u);   /* fadds f10, f10, f0 */
label_80236CD4:;
    ppc_fp_available_inline(cpu, 0x80236CD4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)100);   /* lfs f7,100(r5) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_80236CD8:;
    ppc_fp_available_inline(cpu, 0x80236CD8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 12u, 12u, 9u);   /* fadds f12, f12, f9 */
label_80236CDC:;
    ppc_fp_available_inline(cpu, 0x80236CDC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)104);   /* lfs f0,104(r5) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236CE0:;
    ppc_fp_available_inline(cpu, 0x80236CE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)108);   /* lfs f8,108(r5) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
label_80236CE4:;
    ppc_fp_available_inline(cpu, 0x80236CE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 11u, 11u, 7u);   /* fadds f11, f11, f7 */
label_80236CE8:;
    ppc_fp_available_inline(cpu, 0x80236CE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 10u, 10u, 0u);   /* fadds f10, f10, f0 */
label_80236CEC:;
    ppc_fp_available_inline(cpu, 0x80236CEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)120);   /* lfs f7,120(r5) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_80236CF0:;
    ppc_fp_available_inline(cpu, 0x80236CF0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 12u, 12u, 8u);   /* fadds f12, f12, f8 */
label_80236CF4:;
    ppc_fp_available_inline(cpu, 0x80236CF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)124);   /* lfs f0,124(r5) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236CF8:;
    ppc_fp_available_inline(cpu, 0x80236CF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)128);   /* lfs f9,128(r5) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
label_80236CFC:;
    ppc_fp_available_inline(cpu, 0x80236CFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 11u, 11u, 7u);   /* fadds f11, f11, f7 */
label_80236D00:;
    ppc_fp_available_inline(cpu, 0x80236D00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 10u, 10u, 0u);   /* fadds f10, f10, f0 */
label_80236D04:;
    ppc_fp_available_inline(cpu, 0x80236D04);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)140);   /* lfs f8,140(r5) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
label_80236D08:;
    ppc_fp_available_inline(cpu, 0x80236D08);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)144);   /* lfs f7,144(r5) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_80236D0C:;
    ppc_fp_available_inline(cpu, 0x80236D0C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 8u, 11u, 8u);   /* fadds f8, f11, f8 */
label_80236D10:;
    ppc_fp_available_inline(cpu, 0x80236D10);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)148);   /* lfs f0,148(r5) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236D14:;
    ppc_fp_available_inline(cpu, 0x80236D14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 9u, 12u, 9u);   /* fadds f9, f12, f9 */
label_80236D18:;
    ppc_fp_available_inline(cpu, 0x80236D18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 7u, 10u, 7u);   /* fadds f7, f10, f7 */
label_80236D1C:;
    ppc_fp_available_inline(cpu, 0x80236D1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[8]);   /* stfs f8,32(r1) */
label_80236D20:;
    cpu->gpr[5] = cpu->gpr[5] + 160u;   /* addi r5,r5,160 */
label_80236D24:;
    ppc_fp_available_inline(cpu, 0x80236D24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 9u, 0u);   /* fadds f0, f9, f0 */
label_80236D28:;
    ppc_fp_available_inline(cpu, 0x80236D28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[7]);   /* stfs f7,36(r1) */
label_80236D2C:;
    ppc_fp_available_inline(cpu, 0x80236D2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[0]);   /* stfs f0,40(r1) */
label_80236D30:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80236C50u;   /* loop yield: hand the head back */
        goto label_80236C50;
    }   /* 16, 0, 0x80236C50 */
label_80236D34:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[5] = (u32)((s32)cpu->gpr[8] * 20);   /* mulli r5, r8, 20 */
label_80236D38:;
    cpu->gpr[0] = cpu->gpr[3] - cpu->gpr[8];   /* subf r0, r8, r3 */
label_80236D3C:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[5];   /* add r4, r4, r5 */
label_80236D40:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_80236D44:;
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r8, r3 */
label_80236D48:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80236D84;   /* 4, 0, 0x80236D84 */
label_80236D4C:;
    cpu->downcount -= 14u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80236D4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)32);   /* lfs f7,32(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_80236D50:;
    ppc_fp_available_inline(cpu, 0x80236D50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lfs f0,0(r4) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236D54:;
    ppc_fp_available_inline(cpu, 0x80236D54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lfs f9,36(r1) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
label_80236D58:;
    ppc_fp_available_inline(cpu, 0x80236D58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 10u, 7u, 0u);   /* fadds f10, f7, f0 */
label_80236D5C:;
    ppc_fp_available_inline(cpu, 0x80236D5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lfs f8,4(r4) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
label_80236D60:;
    ppc_fp_available_inline(cpu, 0x80236D60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lfs f0,8(r4) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236D64:;
    cpu->gpr[4] = cpu->gpr[4] + 20u;   /* addi r4,r4,20 */
label_80236D68:;
    ppc_fp_available_inline(cpu, 0x80236D68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lfs f7,40(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_80236D6C:;
    ppc_fp_available_inline(cpu, 0x80236D6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 8u, 9u, 8u);   /* fadds f8, f9, f8 */
label_80236D70:;
    ppc_fp_available_inline(cpu, 0x80236D70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 7u, 0u);   /* fadds f0, f7, f0 */
label_80236D74:;
    ppc_fp_available_inline(cpu, 0x80236D74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[10]);   /* stfs f10,32(r1) */
label_80236D78:;
    ppc_fp_available_inline(cpu, 0x80236D78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[8]);   /* stfs f8,36(r1) */
label_80236D7C:;
    ppc_fp_available_inline(cpu, 0x80236D7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[0]);   /* stfs f0,40(r1) */
label_80236D80:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80236D4Cu;   /* loop yield: hand the head back */
        goto label_80236D4C;
    }   /* 16, 0, 0x80236D4C */
label_80236D84:;
    cpu->downcount -= 75u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[3] ^ 0x80000000u;   /* xoris r3, r3, 0x8000 */
label_80236D88:;
    cpu->gpr[0] = 0x43300000u;   /* lis r0,17200 */
label_80236D8C:;
    cpu->gpr[4] = 0x80740000u;   /* lis r4,-32652 */
label_80236D90:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)60, cpu->gpr[3]);   /* stw r3,60(r1) */
label_80236D94:;
    ppc_fp_available_inline(cpu, 0x80236D94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[11] = tls_ldf64(cpu, cpu->gpr[4] + (u32)(s32)12184);   /* lfd f11,12184(r4) */
label_80236D98:;
    { s32 val_a = (s32)(cpu->gpr[9]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r9, 0 */
label_80236D9C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)56, cpu->gpr[0]);   /* stw r0,56(r1) */
label_80236DA0:;
    ppc_fp_available_inline(cpu, 0x80236DA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)32);   /* lfs f7,32(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_80236DA4:;
    ppc_fp_available_inline(cpu, 0x80236DA4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)56);   /* lfd f0,56(r1) */
label_80236DA8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[3]);   /* stw r3,68(r1) */
label_80236DAC:;
    ppc_fp_available_inline(cpu, 0x80236DAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 10u, 0u, 11u);   /* fsubs f10, f0, f11 */
label_80236DB0:;
    ppc_fp_available_inline(cpu, 0x80236DB0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lfs f8,36(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
label_80236DB4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->gpr[0]);   /* stw r0,64(r1) */
label_80236DB8:;
    ppc_fp_available_inline(cpu, 0x80236DB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lfs f0,40(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236DBC:;
    ppc_fp_available_inline(cpu, 0x80236DBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[9] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lfd f9,64(r1) */
label_80236DC0:;
    ppc_fp_available_inline(cpu, 0x80236DC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 10u, 7u, 10u);   /* fdivs f10, f7, f10 */
label_80236DC4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)76, cpu->gpr[3]);   /* stw r3,76(r1) */
label_80236DC8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)72, cpu->gpr[0]);   /* stw r0,72(r1) */
label_80236DCC:;
    ppc_fp_available_inline(cpu, 0x80236DCC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lfd f7,72(r1) */
label_80236DD0:;
    ppc_fp_available_inline(cpu, 0x80236DD0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[10]);   /* stfs f10,32(r1) */
label_80236DD4:;
    ppc_fp_available_inline(cpu, 0x80236DD4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 9u, 9u, 11u);   /* fsubs f9, f9, f11 */
label_80236DD8:;
    ppc_fp_available_inline(cpu, 0x80236DD8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 7u, 7u, 11u);   /* fsubs f7, f7, f11 */
label_80236DDC:;
    ppc_fp_available_inline(cpu, 0x80236DDC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 8u, 8u, 9u);   /* fdivs f8, f8, f9 */
label_80236DE0:;
    ppc_fp_available_inline(cpu, 0x80236DE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[8]);   /* stfs f8,36(r1) */
label_80236DE4:;
    ppc_fp_available_inline(cpu, 0x80236DE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 2u, 0u, 7u);   /* fdivs f2, f0, f7 */
label_80236DE8:;
    ppc_fp_available_inline(cpu, 0x80236DE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[2]);   /* stfs f2,40(r1) */
label_80236DEC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80236E30;   /* 12, 2, 0x80236E30 */
label_80236DF0:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 32u;   /* addi r3,r1,32 */
label_80236DF4:;
    cpu->gpr[23] = cpu->gpr[1] + 20u;   /* addi r23,r1,20 */
label_80236DF8:;
    ppc_fp_available_inline(cpu, 0x80236DF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x80236DF8u);   /* psq_l f1, 0(r3), 0, 0 */
label_80236DFC:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_80236E00:;
    ppc_fp_available_inline(cpu, 0x80236E00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[23] + (u32)(s32)0, false, 0u, false, 0x80236E00u);   /* psq_st f1, 0(r23), 0, 0 */
label_80236E04:;
    cpu->gpr[4] = cpu->gpr[23];   /* or r4, r23, r23 */
label_80236E08:;
    cpu->gpr[5] = cpu->gpr[23];   /* or r5, r23, r23 */
label_80236E0C:;
    ppc_fp_available_inline(cpu, 0x80236E0C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[2]);   /* stfs f2,28(r1) */
label_80236E10:;
    cpu->lr = 0x80236E14u;   /* continuation of the call at 80236E10 */
    return 0x805F93C0u;
label_80236E30:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[22] = cpu->gpr[1] + 8u;   /* addi r22,r1,8 */
label_80236E34:;
    cpu->gpr[21] = cpu->gpr[1] + 44u;   /* addi r21,r1,44 */
label_80236E38:;
    cpu->gpr[20] = 0u;   /* li r20,0 */
label_80236E3C:;
    cpu->gpr[23] = 0u;   /* li r23,0 */
label_80236E40:;
    goto label_80236E8C;   /* b 0x80236E8C */
label_80236E44:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[25] + cpu->gpr[23];   /* add r5, r25, r23 */
label_80236E48:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_80236E4C:;
    ppc_fp_available_inline(cpu, 0x80236E4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x80236E4Cu);   /* psq_l f1, 0(r5), 0, 0 */
label_80236E50:;
    cpu->gpr[4] = cpu->gpr[22];   /* or r4, r22, r22 */
label_80236E54:;
    ppc_fp_available_inline(cpu, 0x80236E54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)8);   /* lfs f2,8(r5) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80236E58:;
    cpu->gpr[5] = cpu->gpr[22];   /* or r5, r22, r22 */
label_80236E5C:;
    ppc_fp_available_inline(cpu, 0x80236E5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[2]);   /* stfs f2,16(r1) */
label_80236E60:;
    ppc_fp_available_inline(cpu, 0x80236E60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[22] + (u32)(s32)0, false, 0u, false, 0x80236E60u);   /* psq_st f1, 0(r22), 0, 0 */
label_80236E64:;
    cpu->lr = 0x80236E68u;   /* continuation of the call at 80236E64 */
    return 0x805F93C0u;
label_80236E8C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[20]); s32 val_b = (s32)(cpu->gpr[24]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r20, r24 */
label_80236E90:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80236E44u;   /* loop yield: hand the head back */
        goto label_80236E44;
    }   /* 12, 0, 0x80236E44 */
label_80236E94:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[29] & 0x00800000u;   /* rlwinm r3,r29,0,8,8 */
label_80236E98:;
    cpu->gpr[0] = cpu->gpr[3] + 0xFF800000u;   /* addis r0,r3,-128 */
label_80236E9C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_80236EA0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80236EB4;   /* 4, 2, 0x80236EB4 */
label_80236EA4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80236EA4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21604);   /* lfs f7,-21604(r2) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_80236EA8:;
    ppc_fp_available_inline(cpu, 0x80236EA8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31420);   /* lfs f0,-31420(r13) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236EAC:;
    ppc_fp_available_inline(cpu, 0x80236EAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 10u, 7u, 0u);   /* fmuls f10, f7, f0 */
label_80236EB0:;
    goto label_80236EB8;   /* b 0x80236EB8 */
label_80236EB4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80236EB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31420);   /* lfs f10,-31420(r13) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
label_80236EB8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[29] & 0x00400000u;   /* rlwinm r3,r29,0,9,9 */
label_80236EBC:;
    cpu->gpr[0] = cpu->gpr[3] + 0xFFC00000u;   /* addis r0,r3,-64 */
label_80236EC0:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_80236EC4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80236ED4;   /* 4, 2, 0x80236ED4 */
label_80236EC8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80236EC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[31], cpu->fpr[10], true);   /* fcmpo cr0, f31, f10 */
label_80236ECC:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_80236ED0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80236FD4;   /* 12, 2, 0x80236FD4 */
label_80236ED4:;
    cpu->downcount -= 24u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25396);   /* lwz r4,-25396(r13) */
label_80236ED8:;
    cpu->gpr[0] = cpu->gpr[3] + 0xFFC00000u;   /* addis r0,r3,-64 */
label_80236EDC:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25400);   /* lwz r5,-25400(r13) */
label_80236EE0:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80236EE4:;
    cpu->gpr[4] = (u32)((s32)cpu->gpr[4] * 112);   /* mulli r4, r4, 112 */
label_80236EE8:;
    ppc_fp_available_inline(cpu, 0x80236EE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lfs f9,0(r28) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
label_80236EEC:;
    ppc_fp_available_inline(cpu, 0x80236EEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[4] + cpu->gpr[5]; tls_stf32(cpu, ea, (f32)cpu->fpr[31]); cpu->gpr[4] = ea; }   /* stfsux f31, r4, r5 */
label_80236EF0:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_80236EF4:;
    ppc_fp_available_inline(cpu, 0x80236EF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)4);   /* lfs f8,4(r28) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
label_80236EF8:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)4, cpu->gpr[3]);   /* stw r3,4(r4) */
label_80236EFC:;
    ppc_fp_available_inline(cpu, 0x80236EFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)8);   /* lfs f7,8(r28) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_80236F00:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)12, cpu->gpr[26]);   /* stw r26,12(r4) */
label_80236F04:;
    ppc_fp_available_inline(cpu, 0x80236F04);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)12);   /* lfs f0,12(r28) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236F08:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)16, cpu->gpr[27]);   /* stw r27,16(r4) */
label_80236F0C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)20, cpu->gpr[25]);   /* stw r25,20(r4) */
label_80236F10:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)8, cpu->gpr[29]);   /* stw r29,8(r4) */
label_80236F14:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)24, cpu->gpr[24]);   /* stw r24,24(r4) */
label_80236F18:;
    ppc_fp_available_inline(cpu, 0x80236F18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)28, (f32)cpu->fpr[9]);   /* stfs f9,28(r4) */
label_80236F1C:;
    ppc_fp_available_inline(cpu, 0x80236F1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)32, (f32)cpu->fpr[8]);   /* stfs f8,32(r4) */
label_80236F20:;
    ppc_fp_available_inline(cpu, 0x80236F20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)36, (f32)cpu->fpr[7]);   /* stfs f7,36(r4) */
label_80236F24:;
    ppc_fp_available_inline(cpu, 0x80236F24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)40, (f32)cpu->fpr[0]);   /* stfs f0,40(r4) */
label_80236F28:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80236F5C;   /* 4, 2, 0x80236F5C */
label_80236F2C:;
    cpu->downcount -= 23u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80236F2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 7u, 31u, 10u);   /* fsubs f7, f31, f10 */
label_80236F30:;
    ppc_fp_available_inline(cpu, 0x80236F30);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31416);   /* lfs f0,-31416(r13) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236F34:;
    ppc_fp_available_inline(cpu, 0x80236F34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21632);   /* lfs f8,-21632(r2) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
label_80236F38:;
    ppc_fp_available_inline(cpu, 0x80236F38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[7]) ^ 0x8000000000000000ull);   /* fneg f7, f7 */
label_80236F3C:;
    ppc_fp_available_inline(cpu, 0x80236F3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 0u, 7u, 0u);   /* fdivs f0, f7, f0 */
label_80236F40:;
    ppc_fp_available_inline(cpu, 0x80236F40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[8], cpu->fpr[0], true);   /* fcmpo cr0, f8, f0 */
label_80236F44:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80236F4C;   /* 4, 0, 0x80236F4C */
label_80236F48:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80236F50;   /* b 0x80236F50 */
label_80236F4C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80236F4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = cpu->fpr[0];   /* fmr f8, f0 */
label_80236F50:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80236F50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)12);   /* lfs f0,12(r28) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236F54:;
    ppc_fp_available_inline(cpu, 0x80236F54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 8u);   /* fmuls f0, f0, f8 */
label_80236F58:;
    ppc_fp_available_inline(cpu, 0x80236F58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)40, (f32)cpu->fpr[0]);   /* stfs f0,40(r4) */
label_80236F5C:;
    cpu->downcount -= 22u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 32u;   /* addi r3,r1,32 */
label_80236F60:;
    ppc_fp_available_inline(cpu, 0x80236F60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lfs f2,40(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80236F64:;
    ppc_fp_available_inline(cpu, 0x80236F64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x80236F64u);   /* psq_l f1, 0(r3), 0, 0 */
label_80236F68:;
    ppc_fp_available_inline(cpu, 0x80236F68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)44, false, 0u, false, 0x80236F68u);   /* psq_st f1, 44(r4), 0, 0 */
label_80236F6C:;
    ppc_fp_available_inline(cpu, 0x80236F6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)52, (f32)cpu->fpr[2]);   /* stfs f2,52(r4) */
label_80236F70:;
    ppc_fp_available_inline(cpu, 0x80236F70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)56, (f32)cpu->fpr[30]);   /* stfs f30,56(r4) */
label_80236F74:;
    ppc_fp_available_inline(cpu, 0x80236F74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[30] + (u32)(s32)8, false, 0u, false, 0x80236F74u);   /* psq_l f2, 8(r30), 0, 0 */
label_80236F78:;
    ppc_fp_available_inline(cpu, 0x80236F78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[30] + (u32)(s32)16, false, 0u, false, 0x80236F78u);   /* psq_l f3, 16(r30), 0, 0 */
label_80236F7C:;
    ppc_fp_available_inline(cpu, 0x80236F7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[30] + (u32)(s32)24, false, 0u, false, 0x80236F7Cu);   /* psq_l f4, 24(r30), 0, 0 */
label_80236F80:;
    ppc_fp_available_inline(cpu, 0x80236F80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[30] + (u32)(s32)32, false, 0u, false, 0x80236F80u);   /* psq_l f5, 32(r30), 0, 0 */
label_80236F84:;
    ppc_fp_available_inline(cpu, 0x80236F84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[30] + (u32)(s32)40, false, 0u, false, 0x80236F84u);   /* psq_l f6, 40(r30), 0, 0 */
label_80236F88:;
    ppc_fp_available_inline(cpu, 0x80236F88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x80236F88u);   /* psq_l f1, 0(r30), 0, 0 */
label_80236F8C:;
    ppc_fp_available_inline(cpu, 0x80236F8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)60, false, 0u, false, 0x80236F8Cu);   /* psq_st f1, 60(r4), 0, 0 */
label_80236F90:;
    ppc_fp_available_inline(cpu, 0x80236F90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)68, false, 0u, false, 0x80236F90u);   /* psq_st f2, 68(r4), 0, 0 */
label_80236F94:;
    ppc_fp_available_inline(cpu, 0x80236F94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)76, false, 0u, false, 0x80236F94u);   /* psq_st f3, 76(r4), 0, 0 */
label_80236F98:;
    ppc_fp_available_inline(cpu, 0x80236F98);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)84, false, 0u, false, 0x80236F98u);   /* psq_st f4, 84(r4), 0, 0 */
label_80236F9C:;
    ppc_fp_available_inline(cpu, 0x80236F9C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)92, false, 0u, false, 0x80236F9Cu);   /* psq_st f5, 92(r4), 0, 0 */
label_80236FA0:;
    ppc_fp_available_inline(cpu, 0x80236FA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)100, false, 0u, false, 0x80236FA0u);   /* psq_st f6, 100(r4), 0, 0 */
label_80236FA4:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)108, cpu->gpr[31]);   /* stw r31,108(r4) */
label_80236FA8:;
    ppc_fp_available_inline(cpu, 0x80236FA8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-25408);   /* lfs f0,-25408(r13) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236FAC:;
    ppc_fp_available_inline(cpu, 0x80236FAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_80236FB0:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80236FB8;   /* 4, 1, 0x80236FB8 */
label_80236FB4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80236FB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[13] + (u32)(s32)-25408, (f32)cpu->fpr[31]);   /* stfs f31,-25408(r13) */
label_80236FB8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80236FB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-25404);   /* lfs f0,-25404(r13) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236FBC:;
    ppc_fp_available_inline(cpu, 0x80236FBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_80236FC0:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80236FC8;   /* 4, 0, 0x80236FC8 */
label_80236FC4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80236FC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[13] + (u32)(s32)-25404, (f32)cpu->fpr[31]);   /* stfs f31,-25404(r13) */
label_80236FC8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25396);   /* lwz r3,-25396(r13) */
label_80236FCC:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_80236FD0:;
    mem_write32(cpu, cpu->gpr[13] + (u32)(s32)-25396, cpu->gpr[0]);   /* stw r0,-25396(r13) */
label_80236FD4:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 128u;   /* addi r11,r1,128 */
label_80236FD8:;
    ppc_fp_available_inline(cpu, 0x80236FD8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)152, false, 0u, false, 0x80236FD8u);   /* psq_l f31, 152(r1), 0, 0 */
label_80236FDC:;
    ppc_fp_available_inline(cpu, 0x80236FDC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lfd f31,144(r1) */
label_80236FE0:;
    ppc_fp_available_inline(cpu, 0x80236FE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x80236FE0u);   /* psq_l f30, 136(r1), 0, 0 */
label_80236FE4:;
    ppc_fp_available_inline(cpu, 0x80236FE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lfd f30,128(r1) */
label_80236FE8:;
    cpu->lr = 0x80236FECu;   /* continuation of the call at 80236FE8 */
    return 0x80695EDCu;
}

u32 tls_native_fn_80236E14(CPUState* cpu) {
    goto label_80236E14;   /* the region is a graph: enter at the row's pc */
label_80236E14:;
    ppc_fp_available_inline(cpu, 0x80236E14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lfs f2,28(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80236E18:;
    cpu->gpr[3] = cpu->gpr[1] + 44u;   /* addi r3,r1,44 */
label_80236E1C:;
    ppc_fp_available_inline(cpu, 0x80236E1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[23] + (u32)(s32)0, false, 0u, false, 0x80236E1Cu);   /* psq_l f1, 0(r23), 0, 0 */
label_80236E20:;
    ppc_fp_available_inline(cpu, 0x80236E20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = cpu->fpr[2];   /* fmr f31, f2 */
label_80236E24:;
    ppc_fp_available_inline(cpu, 0x80236E24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x80236E24u);   /* psq_st f1, 0(r3), 0, 0 */
label_80236E28:;
    ppc_fp_available_inline(cpu, 0x80236E28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[2]);   /* stfs f2,52(r1) */
label_80236E2C:;
    goto label_80236E94;   /* b 0x80236E94 */
label_80236E94:;
    cpu->gpr[3] = cpu->gpr[29] & 0x00800000u;   /* rlwinm r3,r29,0,8,8 */
label_80236E98:;
    cpu->gpr[0] = cpu->gpr[3] + 0xFF800000u;   /* addis r0,r3,-128 */
label_80236E9C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_80236EA0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80236EB4;   /* 4, 2, 0x80236EB4 */
label_80236EA4:;
    ppc_fp_available_inline(cpu, 0x80236EA4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21604);   /* lfs f7,-21604(r2) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_80236EA8:;
    ppc_fp_available_inline(cpu, 0x80236EA8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31420);   /* lfs f0,-31420(r13) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236EAC:;
    ppc_fp_available_inline(cpu, 0x80236EAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 10u, 7u, 0u);   /* fmuls f10, f7, f0 */
label_80236EB0:;
    goto label_80236EB8;   /* b 0x80236EB8 */
label_80236EB4:;
    ppc_fp_available_inline(cpu, 0x80236EB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31420);   /* lfs f10,-31420(r13) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
label_80236EB8:;
    cpu->gpr[3] = cpu->gpr[29] & 0x00400000u;   /* rlwinm r3,r29,0,9,9 */
label_80236EBC:;
    cpu->gpr[0] = cpu->gpr[3] + 0xFFC00000u;   /* addis r0,r3,-64 */
label_80236EC0:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_80236EC4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80236ED4;   /* 4, 2, 0x80236ED4 */
label_80236EC8:;
    ppc_fp_available_inline(cpu, 0x80236EC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[31], cpu->fpr[10], true);   /* fcmpo cr0, f31, f10 */
label_80236ECC:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_80236ED0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80236FD4;   /* 12, 2, 0x80236FD4 */
label_80236ED4:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25396);   /* lwz r4,-25396(r13) */
label_80236ED8:;
    cpu->gpr[0] = cpu->gpr[3] + 0xFFC00000u;   /* addis r0,r3,-64 */
label_80236EDC:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25400);   /* lwz r5,-25400(r13) */
label_80236EE0:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80236EE4:;
    cpu->gpr[4] = (u32)((s32)cpu->gpr[4] * 112);   /* mulli r4, r4, 112 */
label_80236EE8:;
    ppc_fp_available_inline(cpu, 0x80236EE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lfs f9,0(r28) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
label_80236EEC:;
    ppc_fp_available_inline(cpu, 0x80236EEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[4] + cpu->gpr[5]; tls_stf32(cpu, ea, (f32)cpu->fpr[31]); cpu->gpr[4] = ea; }   /* stfsux f31, r4, r5 */
label_80236EF0:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_80236EF4:;
    ppc_fp_available_inline(cpu, 0x80236EF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)4);   /* lfs f8,4(r28) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
label_80236EF8:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)4, cpu->gpr[3]);   /* stw r3,4(r4) */
label_80236EFC:;
    ppc_fp_available_inline(cpu, 0x80236EFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)8);   /* lfs f7,8(r28) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_80236F00:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)12, cpu->gpr[26]);   /* stw r26,12(r4) */
label_80236F04:;
    ppc_fp_available_inline(cpu, 0x80236F04);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)12);   /* lfs f0,12(r28) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236F08:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)16, cpu->gpr[27]);   /* stw r27,16(r4) */
label_80236F0C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)20, cpu->gpr[25]);   /* stw r25,20(r4) */
label_80236F10:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)8, cpu->gpr[29]);   /* stw r29,8(r4) */
label_80236F14:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)24, cpu->gpr[24]);   /* stw r24,24(r4) */
label_80236F18:;
    ppc_fp_available_inline(cpu, 0x80236F18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)28, (f32)cpu->fpr[9]);   /* stfs f9,28(r4) */
label_80236F1C:;
    ppc_fp_available_inline(cpu, 0x80236F1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)32, (f32)cpu->fpr[8]);   /* stfs f8,32(r4) */
label_80236F20:;
    ppc_fp_available_inline(cpu, 0x80236F20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)36, (f32)cpu->fpr[7]);   /* stfs f7,36(r4) */
label_80236F24:;
    ppc_fp_available_inline(cpu, 0x80236F24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)40, (f32)cpu->fpr[0]);   /* stfs f0,40(r4) */
label_80236F28:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80236F5C;   /* 4, 2, 0x80236F5C */
label_80236F2C:;
    ppc_fp_available_inline(cpu, 0x80236F2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 7u, 31u, 10u);   /* fsubs f7, f31, f10 */
label_80236F30:;
    ppc_fp_available_inline(cpu, 0x80236F30);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31416);   /* lfs f0,-31416(r13) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236F34:;
    ppc_fp_available_inline(cpu, 0x80236F34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21632);   /* lfs f8,-21632(r2) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
label_80236F38:;
    ppc_fp_available_inline(cpu, 0x80236F38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[7]) ^ 0x8000000000000000ull);   /* fneg f7, f7 */
label_80236F3C:;
    ppc_fp_available_inline(cpu, 0x80236F3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 0u, 7u, 0u);   /* fdivs f0, f7, f0 */
label_80236F40:;
    ppc_fp_available_inline(cpu, 0x80236F40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[8], cpu->fpr[0], true);   /* fcmpo cr0, f8, f0 */
label_80236F44:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80236F4C;   /* 4, 0, 0x80236F4C */
label_80236F48:;
    goto label_80236F50;   /* b 0x80236F50 */
label_80236F4C:;
    ppc_fp_available_inline(cpu, 0x80236F4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = cpu->fpr[0];   /* fmr f8, f0 */
label_80236F50:;
    ppc_fp_available_inline(cpu, 0x80236F50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)12);   /* lfs f0,12(r28) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236F54:;
    ppc_fp_available_inline(cpu, 0x80236F54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 8u);   /* fmuls f0, f0, f8 */
label_80236F58:;
    ppc_fp_available_inline(cpu, 0x80236F58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)40, (f32)cpu->fpr[0]);   /* stfs f0,40(r4) */
label_80236F5C:;
    cpu->gpr[3] = cpu->gpr[1] + 32u;   /* addi r3,r1,32 */
label_80236F60:;
    ppc_fp_available_inline(cpu, 0x80236F60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lfs f2,40(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80236F64:;
    ppc_fp_available_inline(cpu, 0x80236F64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x80236F64u);   /* psq_l f1, 0(r3), 0, 0 */
label_80236F68:;
    ppc_fp_available_inline(cpu, 0x80236F68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)44, false, 0u, false, 0x80236F68u);   /* psq_st f1, 44(r4), 0, 0 */
label_80236F6C:;
    ppc_fp_available_inline(cpu, 0x80236F6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)52, (f32)cpu->fpr[2]);   /* stfs f2,52(r4) */
label_80236F70:;
    ppc_fp_available_inline(cpu, 0x80236F70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)56, (f32)cpu->fpr[30]);   /* stfs f30,56(r4) */
label_80236F74:;
    ppc_fp_available_inline(cpu, 0x80236F74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[30] + (u32)(s32)8, false, 0u, false, 0x80236F74u);   /* psq_l f2, 8(r30), 0, 0 */
label_80236F78:;
    ppc_fp_available_inline(cpu, 0x80236F78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[30] + (u32)(s32)16, false, 0u, false, 0x80236F78u);   /* psq_l f3, 16(r30), 0, 0 */
label_80236F7C:;
    ppc_fp_available_inline(cpu, 0x80236F7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[30] + (u32)(s32)24, false, 0u, false, 0x80236F7Cu);   /* psq_l f4, 24(r30), 0, 0 */
label_80236F80:;
    ppc_fp_available_inline(cpu, 0x80236F80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[30] + (u32)(s32)32, false, 0u, false, 0x80236F80u);   /* psq_l f5, 32(r30), 0, 0 */
label_80236F84:;
    ppc_fp_available_inline(cpu, 0x80236F84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[30] + (u32)(s32)40, false, 0u, false, 0x80236F84u);   /* psq_l f6, 40(r30), 0, 0 */
label_80236F88:;
    ppc_fp_available_inline(cpu, 0x80236F88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x80236F88u);   /* psq_l f1, 0(r30), 0, 0 */
label_80236F8C:;
    ppc_fp_available_inline(cpu, 0x80236F8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)60, false, 0u, false, 0x80236F8Cu);   /* psq_st f1, 60(r4), 0, 0 */
label_80236F90:;
    ppc_fp_available_inline(cpu, 0x80236F90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)68, false, 0u, false, 0x80236F90u);   /* psq_st f2, 68(r4), 0, 0 */
label_80236F94:;
    ppc_fp_available_inline(cpu, 0x80236F94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)76, false, 0u, false, 0x80236F94u);   /* psq_st f3, 76(r4), 0, 0 */
label_80236F98:;
    ppc_fp_available_inline(cpu, 0x80236F98);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)84, false, 0u, false, 0x80236F98u);   /* psq_st f4, 84(r4), 0, 0 */
label_80236F9C:;
    ppc_fp_available_inline(cpu, 0x80236F9C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)92, false, 0u, false, 0x80236F9Cu);   /* psq_st f5, 92(r4), 0, 0 */
label_80236FA0:;
    ppc_fp_available_inline(cpu, 0x80236FA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)100, false, 0u, false, 0x80236FA0u);   /* psq_st f6, 100(r4), 0, 0 */
label_80236FA4:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)108, cpu->gpr[31]);   /* stw r31,108(r4) */
label_80236FA8:;
    ppc_fp_available_inline(cpu, 0x80236FA8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-25408);   /* lfs f0,-25408(r13) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236FAC:;
    ppc_fp_available_inline(cpu, 0x80236FAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_80236FB0:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80236FB8;   /* 4, 1, 0x80236FB8 */
label_80236FB4:;
    ppc_fp_available_inline(cpu, 0x80236FB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[13] + (u32)(s32)-25408, (f32)cpu->fpr[31]);   /* stfs f31,-25408(r13) */
label_80236FB8:;
    ppc_fp_available_inline(cpu, 0x80236FB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-25404);   /* lfs f0,-25404(r13) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236FBC:;
    ppc_fp_available_inline(cpu, 0x80236FBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_80236FC0:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80236FC8;   /* 4, 0, 0x80236FC8 */
label_80236FC4:;
    ppc_fp_available_inline(cpu, 0x80236FC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[13] + (u32)(s32)-25404, (f32)cpu->fpr[31]);   /* stfs f31,-25404(r13) */
label_80236FC8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25396);   /* lwz r3,-25396(r13) */
label_80236FCC:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_80236FD0:;
    mem_write32(cpu, cpu->gpr[13] + (u32)(s32)-25396, cpu->gpr[0]);   /* stw r0,-25396(r13) */
label_80236FD4:;
    cpu->gpr[11] = cpu->gpr[1] + 128u;   /* addi r11,r1,128 */
label_80236FD8:;
    ppc_fp_available_inline(cpu, 0x80236FD8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)152, false, 0u, false, 0x80236FD8u);   /* psq_l f31, 152(r1), 0, 0 */
label_80236FDC:;
    ppc_fp_available_inline(cpu, 0x80236FDC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lfd f31,144(r1) */
label_80236FE0:;
    ppc_fp_available_inline(cpu, 0x80236FE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x80236FE0u);   /* psq_l f30, 136(r1), 0, 0 */
label_80236FE4:;
    ppc_fp_available_inline(cpu, 0x80236FE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lfd f30,128(r1) */
label_80236FE8:;
    cpu->lr = 0x80236FECu;   /* continuation of the call at 80236FE8 */
    return 0x80695EDCu;
}

u32 tls_native_fn_80236E68(CPUState* cpu) {
    goto label_80236E68;   /* the region is a graph: enter at the row's pc */
label_80236E44:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[25] + cpu->gpr[23];   /* add r5, r25, r23 */
label_80236E48:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_80236E4C:;
    ppc_fp_available_inline(cpu, 0x80236E4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x80236E4Cu);   /* psq_l f1, 0(r5), 0, 0 */
label_80236E50:;
    cpu->gpr[4] = cpu->gpr[22];   /* or r4, r22, r22 */
label_80236E54:;
    ppc_fp_available_inline(cpu, 0x80236E54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)8);   /* lfs f2,8(r5) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80236E58:;
    cpu->gpr[5] = cpu->gpr[22];   /* or r5, r22, r22 */
label_80236E5C:;
    ppc_fp_available_inline(cpu, 0x80236E5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[2]);   /* stfs f2,16(r1) */
label_80236E60:;
    ppc_fp_available_inline(cpu, 0x80236E60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[22] + (u32)(s32)0, false, 0u, false, 0x80236E60u);   /* psq_st f1, 0(r22), 0, 0 */
label_80236E64:;
    cpu->lr = 0x80236E68u;   /* continuation of the call at 80236E64 */
    return 0x805F93C0u;
label_80236E68:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80236E68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lfs f2,16(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80236E6C:;
    ppc_fp_available_inline(cpu, 0x80236E6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[22] + (u32)(s32)0, false, 0u, false, 0x80236E6Cu);   /* psq_l f1, 0(r22), 0, 0 */
label_80236E70:;
    ppc_fp_available_inline(cpu, 0x80236E70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[2], cpu->fpr[31], true);   /* fcmpo cr0, f2, f31 */
label_80236E74:;
    ppc_fp_available_inline(cpu, 0x80236E74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[21] + (u32)(s32)0, false, 0u, false, 0x80236E74u);   /* psq_st f1, 0(r21), 0, 0 */
label_80236E78:;
    ppc_fp_available_inline(cpu, 0x80236E78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[2]);   /* stfs f2,52(r1) */
label_80236E7C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80236E84;   /* 4, 0, 0x80236E84 */
label_80236E80:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80236E80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 31u, 2u);   /* frsp f31, f2 */
label_80236E84:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[20] = cpu->gpr[20] + 1u;   /* addi r20,r20,1 */
label_80236E88:;
    cpu->gpr[23] = cpu->gpr[23] + 20u;   /* addi r23,r23,20 */
label_80236E8C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[20]); s32 val_b = (s32)(cpu->gpr[24]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r20, r24 */
label_80236E90:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80236E44u;   /* loop yield: hand the head back */
        goto label_80236E44;
    }   /* 12, 0, 0x80236E44 */
label_80236E94:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[29] & 0x00800000u;   /* rlwinm r3,r29,0,8,8 */
label_80236E98:;
    cpu->gpr[0] = cpu->gpr[3] + 0xFF800000u;   /* addis r0,r3,-128 */
label_80236E9C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_80236EA0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80236EB4;   /* 4, 2, 0x80236EB4 */
label_80236EA4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80236EA4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21604);   /* lfs f7,-21604(r2) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_80236EA8:;
    ppc_fp_available_inline(cpu, 0x80236EA8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31420);   /* lfs f0,-31420(r13) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236EAC:;
    ppc_fp_available_inline(cpu, 0x80236EAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 10u, 7u, 0u);   /* fmuls f10, f7, f0 */
label_80236EB0:;
    goto label_80236EB8;   /* b 0x80236EB8 */
label_80236EB4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80236EB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31420);   /* lfs f10,-31420(r13) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
label_80236EB8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[29] & 0x00400000u;   /* rlwinm r3,r29,0,9,9 */
label_80236EBC:;
    cpu->gpr[0] = cpu->gpr[3] + 0xFFC00000u;   /* addis r0,r3,-64 */
label_80236EC0:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_80236EC4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80236ED4;   /* 4, 2, 0x80236ED4 */
label_80236EC8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80236EC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[31], cpu->fpr[10], true);   /* fcmpo cr0, f31, f10 */
label_80236ECC:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_80236ED0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80236FD4;   /* 12, 2, 0x80236FD4 */
label_80236ED4:;
    cpu->downcount -= 24u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25396);   /* lwz r4,-25396(r13) */
label_80236ED8:;
    cpu->gpr[0] = cpu->gpr[3] + 0xFFC00000u;   /* addis r0,r3,-64 */
label_80236EDC:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25400);   /* lwz r5,-25400(r13) */
label_80236EE0:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80236EE4:;
    cpu->gpr[4] = (u32)((s32)cpu->gpr[4] * 112);   /* mulli r4, r4, 112 */
label_80236EE8:;
    ppc_fp_available_inline(cpu, 0x80236EE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lfs f9,0(r28) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
label_80236EEC:;
    ppc_fp_available_inline(cpu, 0x80236EEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u32 ea = cpu->gpr[4] + cpu->gpr[5]; tls_stf32(cpu, ea, (f32)cpu->fpr[31]); cpu->gpr[4] = ea; }   /* stfsux f31, r4, r5 */
label_80236EF0:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_80236EF4:;
    ppc_fp_available_inline(cpu, 0x80236EF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)4);   /* lfs f8,4(r28) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
label_80236EF8:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)4, cpu->gpr[3]);   /* stw r3,4(r4) */
label_80236EFC:;
    ppc_fp_available_inline(cpu, 0x80236EFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)8);   /* lfs f7,8(r28) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_80236F00:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)12, cpu->gpr[26]);   /* stw r26,12(r4) */
label_80236F04:;
    ppc_fp_available_inline(cpu, 0x80236F04);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)12);   /* lfs f0,12(r28) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236F08:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)16, cpu->gpr[27]);   /* stw r27,16(r4) */
label_80236F0C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)20, cpu->gpr[25]);   /* stw r25,20(r4) */
label_80236F10:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)8, cpu->gpr[29]);   /* stw r29,8(r4) */
label_80236F14:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)24, cpu->gpr[24]);   /* stw r24,24(r4) */
label_80236F18:;
    ppc_fp_available_inline(cpu, 0x80236F18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)28, (f32)cpu->fpr[9]);   /* stfs f9,28(r4) */
label_80236F1C:;
    ppc_fp_available_inline(cpu, 0x80236F1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)32, (f32)cpu->fpr[8]);   /* stfs f8,32(r4) */
label_80236F20:;
    ppc_fp_available_inline(cpu, 0x80236F20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)36, (f32)cpu->fpr[7]);   /* stfs f7,36(r4) */
label_80236F24:;
    ppc_fp_available_inline(cpu, 0x80236F24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)40, (f32)cpu->fpr[0]);   /* stfs f0,40(r4) */
label_80236F28:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80236F5C;   /* 4, 2, 0x80236F5C */
label_80236F2C:;
    cpu->downcount -= 23u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80236F2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 7u, 31u, 10u);   /* fsubs f7, f31, f10 */
label_80236F30:;
    ppc_fp_available_inline(cpu, 0x80236F30);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31416);   /* lfs f0,-31416(r13) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236F34:;
    ppc_fp_available_inline(cpu, 0x80236F34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21632);   /* lfs f8,-21632(r2) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
label_80236F38:;
    ppc_fp_available_inline(cpu, 0x80236F38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[7]) ^ 0x8000000000000000ull);   /* fneg f7, f7 */
label_80236F3C:;
    ppc_fp_available_inline(cpu, 0x80236F3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 0u, 7u, 0u);   /* fdivs f0, f7, f0 */
label_80236F40:;
    ppc_fp_available_inline(cpu, 0x80236F40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[8], cpu->fpr[0], true);   /* fcmpo cr0, f8, f0 */
label_80236F44:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80236F4C;   /* 4, 0, 0x80236F4C */
label_80236F48:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80236F50;   /* b 0x80236F50 */
label_80236F4C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80236F4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = cpu->fpr[0];   /* fmr f8, f0 */
label_80236F50:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80236F50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)12);   /* lfs f0,12(r28) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236F54:;
    ppc_fp_available_inline(cpu, 0x80236F54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 8u);   /* fmuls f0, f0, f8 */
label_80236F58:;
    ppc_fp_available_inline(cpu, 0x80236F58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)40, (f32)cpu->fpr[0]);   /* stfs f0,40(r4) */
label_80236F5C:;
    cpu->downcount -= 22u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 32u;   /* addi r3,r1,32 */
label_80236F60:;
    ppc_fp_available_inline(cpu, 0x80236F60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lfs f2,40(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80236F64:;
    ppc_fp_available_inline(cpu, 0x80236F64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x80236F64u);   /* psq_l f1, 0(r3), 0, 0 */
label_80236F68:;
    ppc_fp_available_inline(cpu, 0x80236F68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)44, false, 0u, false, 0x80236F68u);   /* psq_st f1, 44(r4), 0, 0 */
label_80236F6C:;
    ppc_fp_available_inline(cpu, 0x80236F6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)52, (f32)cpu->fpr[2]);   /* stfs f2,52(r4) */
label_80236F70:;
    ppc_fp_available_inline(cpu, 0x80236F70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)56, (f32)cpu->fpr[30]);   /* stfs f30,56(r4) */
label_80236F74:;
    ppc_fp_available_inline(cpu, 0x80236F74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[30] + (u32)(s32)8, false, 0u, false, 0x80236F74u);   /* psq_l f2, 8(r30), 0, 0 */
label_80236F78:;
    ppc_fp_available_inline(cpu, 0x80236F78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[30] + (u32)(s32)16, false, 0u, false, 0x80236F78u);   /* psq_l f3, 16(r30), 0, 0 */
label_80236F7C:;
    ppc_fp_available_inline(cpu, 0x80236F7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[30] + (u32)(s32)24, false, 0u, false, 0x80236F7Cu);   /* psq_l f4, 24(r30), 0, 0 */
label_80236F80:;
    ppc_fp_available_inline(cpu, 0x80236F80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[30] + (u32)(s32)32, false, 0u, false, 0x80236F80u);   /* psq_l f5, 32(r30), 0, 0 */
label_80236F84:;
    ppc_fp_available_inline(cpu, 0x80236F84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[30] + (u32)(s32)40, false, 0u, false, 0x80236F84u);   /* psq_l f6, 40(r30), 0, 0 */
label_80236F88:;
    ppc_fp_available_inline(cpu, 0x80236F88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x80236F88u);   /* psq_l f1, 0(r30), 0, 0 */
label_80236F8C:;
    ppc_fp_available_inline(cpu, 0x80236F8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)60, false, 0u, false, 0x80236F8Cu);   /* psq_st f1, 60(r4), 0, 0 */
label_80236F90:;
    ppc_fp_available_inline(cpu, 0x80236F90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)68, false, 0u, false, 0x80236F90u);   /* psq_st f2, 68(r4), 0, 0 */
label_80236F94:;
    ppc_fp_available_inline(cpu, 0x80236F94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)76, false, 0u, false, 0x80236F94u);   /* psq_st f3, 76(r4), 0, 0 */
label_80236F98:;
    ppc_fp_available_inline(cpu, 0x80236F98);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)84, false, 0u, false, 0x80236F98u);   /* psq_st f4, 84(r4), 0, 0 */
label_80236F9C:;
    ppc_fp_available_inline(cpu, 0x80236F9C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)92, false, 0u, false, 0x80236F9Cu);   /* psq_st f5, 92(r4), 0, 0 */
label_80236FA0:;
    ppc_fp_available_inline(cpu, 0x80236FA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)100, false, 0u, false, 0x80236FA0u);   /* psq_st f6, 100(r4), 0, 0 */
label_80236FA4:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)108, cpu->gpr[31]);   /* stw r31,108(r4) */
label_80236FA8:;
    ppc_fp_available_inline(cpu, 0x80236FA8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-25408);   /* lfs f0,-25408(r13) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236FAC:;
    ppc_fp_available_inline(cpu, 0x80236FAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_80236FB0:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80236FB8;   /* 4, 1, 0x80236FB8 */
label_80236FB4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80236FB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[13] + (u32)(s32)-25408, (f32)cpu->fpr[31]);   /* stfs f31,-25408(r13) */
label_80236FB8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80236FB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-25404);   /* lfs f0,-25404(r13) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236FBC:;
    ppc_fp_available_inline(cpu, 0x80236FBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_80236FC0:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80236FC8;   /* 4, 0, 0x80236FC8 */
label_80236FC4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80236FC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[13] + (u32)(s32)-25404, (f32)cpu->fpr[31]);   /* stfs f31,-25404(r13) */
label_80236FC8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25396);   /* lwz r3,-25396(r13) */
label_80236FCC:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_80236FD0:;
    mem_write32(cpu, cpu->gpr[13] + (u32)(s32)-25396, cpu->gpr[0]);   /* stw r0,-25396(r13) */
label_80236FD4:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 128u;   /* addi r11,r1,128 */
label_80236FD8:;
    ppc_fp_available_inline(cpu, 0x80236FD8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)152, false, 0u, false, 0x80236FD8u);   /* psq_l f31, 152(r1), 0, 0 */
label_80236FDC:;
    ppc_fp_available_inline(cpu, 0x80236FDC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lfd f31,144(r1) */
label_80236FE0:;
    ppc_fp_available_inline(cpu, 0x80236FE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x80236FE0u);   /* psq_l f30, 136(r1), 0, 0 */
label_80236FE4:;
    ppc_fp_available_inline(cpu, 0x80236FE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lfd f30,128(r1) */
label_80236FE8:;
    cpu->lr = 0x80236FECu;   /* continuation of the call at 80236FE8 */
    return 0x80695EDCu;
}

u32 tls_native_fn_80236FEC(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)164);   /* lwz r0,164(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 160u;   /* addi r1,r1,160 */
    return cpu->lr;   /* blr */
}
