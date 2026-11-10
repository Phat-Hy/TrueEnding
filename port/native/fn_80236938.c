/* Port of msg_drawText (0x80236938, game_msg.c) - 9 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80236938  tls_native_fn_80236938  pc  none  0x80695E8C	0x8023694C   # piece 0
// PORT-ROW: 0x8023694C  tls_native_fn_8023694C  pc  none   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x802369F4  tls_native_fn_802369F4  pc  none  0x800761A8	0x802369FC   # piece 2
// PORT-ROW: 0x802369FC  tls_native_fn_802369FC  pc  none  0x80614790	0x80236A0C   # piece 3
// PORT-ROW: 0x80236A0C  tls_native_fn_80236A0C  pc  none  yield:0x80236A34   # piece 4 (returns cpu->lr)
// PORT-ROW: 0x80236AA0  tls_native_fn_80236AA0  pc  none  0x805F98D0	0x80236AE8   # piece 5
// PORT-ROW: 0x80236AE8  tls_native_fn_80236AE8  pc  none  0x805F98D0	0x80236B30   # piece 6
// PORT-ROW: 0x80236B30  tls_native_fn_80236B30  pc  none  yield:0x80236A34   # piece 7 (returns cpu->lr)
// PORT-ROW: 0x80236B74  tls_native_fn_80236B74  pc  none  ret:212   # piece 8 (returns the caller's lr from r1+212 - 4 columns?)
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

u32 tls_native_fn_80236938(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-208; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -208(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)212, cpu->gpr[0]);   /* stw r0,212(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 208u;   /* addi r11,r1,208 */
    cpu->lr = 0x8023694Cu;
    return 0x80695E8Cu;
}

u32 tls_native_fn_8023694C(CPUState* cpu) {
    goto label_8023694C;   /* the region is a graph: enter at the row's pc */
label_8023694C:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_80236950:;
    cpu->gpr[28] = cpu->gpr[3];   /* or r28, r3, r3 */
label_80236954:;
    cpu->gpr[29] = cpu->gpr[4];   /* or r29, r4, r4 */
label_80236958:;
    cpu->gpr[30] = cpu->gpr[6];   /* or r30, r6, r6 */
label_8023695C:;
    cpu->gpr[31] = cpu->gpr[7];   /* or r31, r7, r7 */
label_80236960:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8023697C;   /* 12, 2, 0x8023697C */
label_80236964:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_80236968:;
    cpu->gpr[4] = cpu->gpr[1] + 100u;   /* addi r4,r1,100 */
label_8023696C:;
    ppc_fp_available_inline(cpu, 0x8023696C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)268, false, 0u, false, 0x8023696Cu);   /* psq_l f1, 268(r3), 0, 0 */
label_80236970:;
    ppc_fp_available_inline(cpu, 0x80236970);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)276);   /* lfs f2,276(r3) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80236974:;
    ppc_fp_available_inline(cpu, 0x80236974);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x80236974u);   /* psq_st f1, 0(r4), 0, 0 */
label_80236978:;
    ppc_fp_available_inline(cpu, 0x80236978);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)108, (f32)cpu->fpr[2]);   /* stfs f2,108(r1) */
label_8023697C:;
    ppc_fp_available_inline(cpu, 0x8023697C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21616);   /* lfs f6,-21616(r2) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
label_80236980:;
    cpu->gpr[4] = cpu->gpr[1] + 12u;   /* addi r4,r1,12 */
label_80236984:;
    ppc_fp_available_inline(cpu, 0x80236984);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lfs f0,0(r5) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236988:;
    cpu->gpr[3] = 4u;   /* li r3,4 */
label_8023698C:;
    ppc_fp_available_inline(cpu, 0x8023698C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)4);   /* lfs f4,4(r5) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80236990:;
    ppc_fp_available_inline(cpu, 0x80236990);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 5u, 6u, 0u);   /* fmuls f5, f6, f0 */
label_80236994:;
    ppc_fp_available_inline(cpu, 0x80236994);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)8);   /* lfs f3,8(r5) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80236998:;
    ppc_fp_available_inline(cpu, 0x80236998);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)12);   /* lfs f0,12(r5) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8023699C:;
    ppc_fp_available_inline(cpu, 0x8023699C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 4u, 6u, 4u);   /* fmuls f4, f6, f4 */
label_802369A0:;
    ppc_fp_available_inline(cpu, 0x802369A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 6u, 3u);   /* fmuls f3, f6, f3 */
label_802369A4:;
    ppc_fp_available_inline(cpu, 0x802369A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 6u, 0u);   /* fmuls f0, f6, f0 */
label_802369A8:;
    ppc_fp_available_inline(cpu, 0x802369A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[5], true, &r)) cpu->fpr[5] = tls_f64_from_bits(r); }   /* fctiwz f5, f5 */
label_802369AC:;
    ppc_fp_available_inline(cpu, 0x802369AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[4], true, &r)) cpu->fpr[4] = tls_f64_from_bits(r); }   /* fctiwz f4, f4 */
label_802369B0:;
    ppc_fp_available_inline(cpu, 0x802369B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[3], true, &r)) cpu->fpr[3] = tls_f64_from_bits(r); }   /* fctiwz f3, f3 */
label_802369B4:;
    ppc_fp_available_inline(cpu, 0x802369B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)112, cpu->fpr[5]);   /* stfd f5,112(r1) */
label_802369B8:;
    ppc_fp_available_inline(cpu, 0x802369B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[0], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f0 */
label_802369BC:;
    ppc_fp_available_inline(cpu, 0x802369BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)120, cpu->fpr[4]);   /* stfd f4,120(r1) */
label_802369C0:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r7,116(r1) */
label_802369C4:;
    ppc_fp_available_inline(cpu, 0x802369C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)128, cpu->fpr[3]);   /* stfd f3,128(r1) */
label_802369C8:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r6,124(r1) */
label_802369CC:;
    ppc_fp_available_inline(cpu, 0x802369CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)136, cpu->fpr[0]);   /* stfd f0,136(r1) */
label_802369D0:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lwz r5,132(r1) */
label_802369D4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lwz r0,140(r1) */
label_802369D8:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)8, (u8)cpu->gpr[7]);   /* stb r7,8(r1) */
label_802369DC:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)9, (u8)cpu->gpr[6]);   /* stb r6,9(r1) */
label_802369E0:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)10, (u8)cpu->gpr[5]);   /* stb r5,10(r1) */
label_802369E4:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)11, (u8)cpu->gpr[0]);   /* stb r0,11(r1) */
label_802369E8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r0,8(r1) */
label_802369EC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r1) */
label_802369F0:;
    cpu->lr = 0x802369F4u;   /* continuation of the call at 802369F0 */
    return 0x80615C40u;
}

u32 tls_native_fn_802369F4(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->lr = 0x802369FCu;
    return 0x800761A8u;
}

u32 tls_native_fn_802369FC(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[28] & 0x0000FFFFu;   /* rlwinm r5,r28,0,16,31 */
    cpu->gpr[3] = 152u;   /* li r3,152 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x80236A0Cu;
    return 0x80614790u;
}

u32 tls_native_fn_80236A0C(CPUState* cpu) {
    goto label_80236A0C;   /* the region is a graph: enter at the row's pc */
label_80236A0C:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[25] = cpu->gpr[1] + 76u;   /* addi r25,r1,76 */
label_80236A10:;
    cpu->gpr[24] = cpu->gpr[1] + 40u;   /* addi r24,r1,40 */
label_80236A14:;
    cpu->gpr[23] = cpu->gpr[1] + 64u;   /* addi r23,r1,64 */
label_80236A18:;
    cpu->gpr[22] = cpu->gpr[1] + 28u;   /* addi r22,r1,28 */
label_80236A1C:;
    cpu->gpr[21] = cpu->gpr[1] + 52u;   /* addi r21,r1,52 */
label_80236A20:;
    cpu->gpr[20] = cpu->gpr[1] + 16u;   /* addi r20,r1,16 */
label_80236A24:;
    cpu->gpr[19] = 0u;   /* li r19,0 */
label_80236A28:;
    cpu->gpr[27] = 0u;   /* li r27,0 */
label_80236A2C:;
    cpu->gpr[26] = 0xCC010000u;   /* lis r26,-13311 */
label_80236A30:;
    goto label_80236B64;   /* b 0x80236B64 */
label_80236A34:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80236A34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[29] + cpu->gpr[27]);   /* lfsx f4, r29, r27 */
    cpu->ps1[4] = cpu->fpr[4];   /* lfsx writes the paired-single half too */
label_80236A38:;
    cpu->gpr[3] = cpu->gpr[29] + cpu->gpr[27];   /* add r3, r29, r27 */
label_80236A3C:;
    ppc_fp_available_inline(cpu, 0x80236A3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)-32768, (f32)cpu->fpr[4]);   /* stfs f4,-32768(r26) */
label_80236A40:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 0 */
label_80236A44:;
    ppc_fp_available_inline(cpu, 0x80236A44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lfs f5,4(r3) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80236A48:;
    ppc_fp_available_inline(cpu, 0x80236A48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)-32768, (f32)cpu->fpr[5]);   /* stfs f5,-32768(r26) */
label_80236A4C:;
    ppc_fp_available_inline(cpu, 0x80236A4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lfs f6,8(r3) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
label_80236A50:;
    ppc_fp_available_inline(cpu, 0x80236A50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)-32768, (f32)cpu->fpr[6]);   /* stfs f6,-32768(r26) */
label_80236A54:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80236B48;   /* 12, 2, 0x80236B48 */
label_80236A58:;
    cpu->downcount -= 18u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80236A58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)8);   /* lfs f0,8(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236A5C:;
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
label_80236A60:;
    ppc_fp_available_inline(cpu, 0x80236A60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)4);   /* lfs f3,4(r30) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80236A64:;
    cpu->gpr[4] = cpu->gpr[25];   /* or r4, r25, r25 */
label_80236A68:;
    ppc_fp_available_inline(cpu, 0x80236A68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 2u, 6u, 0u);   /* fsubs f2, f6, f0 */
label_80236A6C:;
    ppc_fp_available_inline(cpu, 0x80236A6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lfs f0,0(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236A70:;
    ppc_fp_available_inline(cpu, 0x80236A70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 3u, 5u, 3u);   /* fsubs f3, f5, f3 */
label_80236A74:;
    ppc_fp_available_inline(cpu, 0x80236A74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)88, (f32)cpu->fpr[4]);   /* stfs f4,88(r1) */
label_80236A78:;
    ppc_fp_available_inline(cpu, 0x80236A78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 4u, 0u);   /* fsubs f0, f4, f0 */
label_80236A7C:;
    ppc_fp_available_inline(cpu, 0x80236A7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[3]);   /* stfs f3,44(r1) */
label_80236A80:;
    ppc_fp_available_inline(cpu, 0x80236A80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[0]);   /* stfs f0,40(r1) */
label_80236A84:;
    ppc_fp_available_inline(cpu, 0x80236A84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[24] + (u32)(s32)0, false, 0u, false, 0x80236A84u);   /* psq_l f1, 0(r24), 0, 0 */
label_80236A88:;
    ppc_fp_available_inline(cpu, 0x80236A88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)92, (f32)cpu->fpr[5]);   /* stfs f5,92(r1) */
label_80236A8C:;
    ppc_fp_available_inline(cpu, 0x80236A8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)96, (f32)cpu->fpr[6]);   /* stfs f6,96(r1) */
label_80236A90:;
    ppc_fp_available_inline(cpu, 0x80236A90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[2]);   /* stfs f2,48(r1) */
label_80236A94:;
    ppc_fp_available_inline(cpu, 0x80236A94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[25] + (u32)(s32)0, false, 0u, false, 0x80236A94u);   /* psq_st f1, 0(r25), 0, 0 */
label_80236A98:;
    ppc_fp_available_inline(cpu, 0x80236A98);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)84, (f32)cpu->fpr[2]);   /* stfs f2,84(r1) */
label_80236A9C:;
    cpu->lr = 0x80236AA0u;   /* continuation of the call at 80236A9C */
    return 0x805F98D0u;
label_80236B48:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[29] + cpu->gpr[27];   /* add r3, r29, r27 */
label_80236B4C:;
    cpu->gpr[19] = cpu->gpr[19] + 1u;   /* addi r19,r19,1 */
label_80236B50:;
    ppc_fp_available_inline(cpu, 0x80236B50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lfs f0,12(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236B54:;
    cpu->gpr[27] = cpu->gpr[27] + 20u;   /* addi r27,r27,20 */
label_80236B58:;
    ppc_fp_available_inline(cpu, 0x80236B58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)-32768, (f32)cpu->fpr[0]);   /* stfs f0,-32768(r26) */
label_80236B5C:;
    ppc_fp_available_inline(cpu, 0x80236B5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lfs f0,16(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236B60:;
    ppc_fp_available_inline(cpu, 0x80236B60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)-32768, (f32)cpu->fpr[0]);   /* stfs f0,-32768(r26) */
label_80236B64:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[19]); s32 val_b = (s32)(cpu->gpr[28]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r19, r28 */
label_80236B68:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80236A34u;   /* loop yield: hand the head back */
        goto label_80236A34;
    }   /* 12, 0, 0x80236A34 */
label_80236B6C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 208u;   /* addi r11,r1,208 */
label_80236B70:;
    cpu->lr = 0x80236B74u;   /* continuation of the call at 80236B70 */
    return 0x80695ED8u;
}

u32 tls_native_fn_80236AA0(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x80236AA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)108);   /* lfs f3,108(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[23];   /* or r3, r23, r23 */
    ppc_fp_available_inline(cpu, 0x80236AA8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfs f0,96(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[23];   /* or r4, r23, r23 */
    ppc_fp_available_inline(cpu, 0x80236AB0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lfs f5,104(r1) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x80236AB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 2u, 3u, 0u);   /* fsubs f2, f3, f0 */
    ppc_fp_available_inline(cpu, 0x80236AB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)92);   /* lfs f4,92(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x80236ABC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)100);   /* lfs f3,100(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x80236AC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)88);   /* lfs f0,88(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x80236AC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 4u, 5u, 4u);   /* fsubs f4, f5, f4 */
    ppc_fp_available_inline(cpu, 0x80236AC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[2]);   /* stfs f2,36(r1) */
    ppc_fp_available_inline(cpu, 0x80236ACC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 3u, 0u);   /* fsubs f0, f3, f0 */
    ppc_fp_available_inline(cpu, 0x80236AD0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[4]);   /* stfs f4,32(r1) */
    ppc_fp_available_inline(cpu, 0x80236AD4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[0]);   /* stfs f0,28(r1) */
    ppc_fp_available_inline(cpu, 0x80236AD8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[22] + (u32)(s32)0, false, 0u, false, 0x80236AD8u);   /* psq_l f1, 0(r22), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80236ADC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[23] + (u32)(s32)0, false, 0u, false, 0x80236ADCu);   /* psq_st f1, 0(r23), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80236AE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)72, (f32)cpu->fpr[2]);   /* stfs f2,72(r1) */
    cpu->lr = 0x80236AE8u;
    return 0x805F98D0u;
}

u32 tls_native_fn_80236AE8(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x80236AE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lfs f3,84(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[21];   /* or r3, r21, r21 */
    ppc_fp_available_inline(cpu, 0x80236AF0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lfs f0,72(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[21];   /* or r4, r21, r21 */
    ppc_fp_available_inline(cpu, 0x80236AF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)80);   /* lfs f5,80(r1) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x80236AFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 2u, 3u, 0u);   /* fadds f2, f3, f0 */
    ppc_fp_available_inline(cpu, 0x80236B00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lfs f4,68(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x80236B04);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)76);   /* lfs f3,76(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x80236B08);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lfs f0,64(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x80236B0C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 4u, 5u, 4u);   /* fadds f4, f5, f4 */
    ppc_fp_available_inline(cpu, 0x80236B10);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)24, (f32)cpu->fpr[2]);   /* stfs f2,24(r1) */
    ppc_fp_available_inline(cpu, 0x80236B14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 3u, 0u);   /* fadds f0, f3, f0 */
    ppc_fp_available_inline(cpu, 0x80236B18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)20, (f32)cpu->fpr[4]);   /* stfs f4,20(r1) */
    ppc_fp_available_inline(cpu, 0x80236B1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[0]);   /* stfs f0,16(r1) */
    ppc_fp_available_inline(cpu, 0x80236B20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[20] + (u32)(s32)0, false, 0u, false, 0x80236B20u);   /* psq_l f1, 0(r20), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80236B24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[21] + (u32)(s32)0, false, 0u, false, 0x80236B24u);   /* psq_st f1, 0(r21), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80236B28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)60, (f32)cpu->fpr[2]);   /* stfs f2,60(r1) */
    cpu->lr = 0x80236B30u;
    return 0x805F98D0u;
}

u32 tls_native_fn_80236B30(CPUState* cpu) {
    goto label_80236B30;   /* the region is a graph: enter at the row's pc */
label_80236A34:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80236A34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[29] + cpu->gpr[27]);   /* lfsx f4, r29, r27 */
    cpu->ps1[4] = cpu->fpr[4];   /* lfsx writes the paired-single half too */
label_80236A38:;
    cpu->gpr[3] = cpu->gpr[29] + cpu->gpr[27];   /* add r3, r29, r27 */
label_80236A3C:;
    ppc_fp_available_inline(cpu, 0x80236A3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)-32768, (f32)cpu->fpr[4]);   /* stfs f4,-32768(r26) */
label_80236A40:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 0 */
label_80236A44:;
    ppc_fp_available_inline(cpu, 0x80236A44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lfs f5,4(r3) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_80236A48:;
    ppc_fp_available_inline(cpu, 0x80236A48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)-32768, (f32)cpu->fpr[5]);   /* stfs f5,-32768(r26) */
label_80236A4C:;
    ppc_fp_available_inline(cpu, 0x80236A4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lfs f6,8(r3) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
label_80236A50:;
    ppc_fp_available_inline(cpu, 0x80236A50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)-32768, (f32)cpu->fpr[6]);   /* stfs f6,-32768(r26) */
label_80236A54:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80236B48;   /* 12, 2, 0x80236B48 */
label_80236A58:;
    cpu->downcount -= 18u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80236A58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)8);   /* lfs f0,8(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236A5C:;
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
label_80236A60:;
    ppc_fp_available_inline(cpu, 0x80236A60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)4);   /* lfs f3,4(r30) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80236A64:;
    cpu->gpr[4] = cpu->gpr[25];   /* or r4, r25, r25 */
label_80236A68:;
    ppc_fp_available_inline(cpu, 0x80236A68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 2u, 6u, 0u);   /* fsubs f2, f6, f0 */
label_80236A6C:;
    ppc_fp_available_inline(cpu, 0x80236A6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lfs f0,0(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236A70:;
    ppc_fp_available_inline(cpu, 0x80236A70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 3u, 5u, 3u);   /* fsubs f3, f5, f3 */
label_80236A74:;
    ppc_fp_available_inline(cpu, 0x80236A74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)88, (f32)cpu->fpr[4]);   /* stfs f4,88(r1) */
label_80236A78:;
    ppc_fp_available_inline(cpu, 0x80236A78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 4u, 0u);   /* fsubs f0, f4, f0 */
label_80236A7C:;
    ppc_fp_available_inline(cpu, 0x80236A7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[3]);   /* stfs f3,44(r1) */
label_80236A80:;
    ppc_fp_available_inline(cpu, 0x80236A80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[0]);   /* stfs f0,40(r1) */
label_80236A84:;
    ppc_fp_available_inline(cpu, 0x80236A84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[24] + (u32)(s32)0, false, 0u, false, 0x80236A84u);   /* psq_l f1, 0(r24), 0, 0 */
label_80236A88:;
    ppc_fp_available_inline(cpu, 0x80236A88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)92, (f32)cpu->fpr[5]);   /* stfs f5,92(r1) */
label_80236A8C:;
    ppc_fp_available_inline(cpu, 0x80236A8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)96, (f32)cpu->fpr[6]);   /* stfs f6,96(r1) */
label_80236A90:;
    ppc_fp_available_inline(cpu, 0x80236A90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[2]);   /* stfs f2,48(r1) */
label_80236A94:;
    ppc_fp_available_inline(cpu, 0x80236A94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[25] + (u32)(s32)0, false, 0u, false, 0x80236A94u);   /* psq_st f1, 0(r25), 0, 0 */
label_80236A98:;
    ppc_fp_available_inline(cpu, 0x80236A98);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)84, (f32)cpu->fpr[2]);   /* stfs f2,84(r1) */
label_80236A9C:;
    cpu->lr = 0x80236AA0u;   /* continuation of the call at 80236A9C */
    return 0x805F98D0u;
label_80236B30:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80236B30);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)60);   /* lfs f4,60(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80236B34:;
    ppc_fp_available_inline(cpu, 0x80236B34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)56);   /* lfs f3,56(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80236B38:;
    ppc_fp_available_inline(cpu, 0x80236B38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lfs f0,52(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236B3C:;
    ppc_fp_available_inline(cpu, 0x80236B3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)-32768, (f32)cpu->fpr[0]);   /* stfs f0,-32768(r26) */
label_80236B40:;
    ppc_fp_available_inline(cpu, 0x80236B40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)-32768, (f32)cpu->fpr[3]);   /* stfs f3,-32768(r26) */
label_80236B44:;
    ppc_fp_available_inline(cpu, 0x80236B44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)-32768, (f32)cpu->fpr[4]);   /* stfs f4,-32768(r26) */
label_80236B48:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[29] + cpu->gpr[27];   /* add r3, r29, r27 */
label_80236B4C:;
    cpu->gpr[19] = cpu->gpr[19] + 1u;   /* addi r19,r19,1 */
label_80236B50:;
    ppc_fp_available_inline(cpu, 0x80236B50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lfs f0,12(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236B54:;
    cpu->gpr[27] = cpu->gpr[27] + 20u;   /* addi r27,r27,20 */
label_80236B58:;
    ppc_fp_available_inline(cpu, 0x80236B58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)-32768, (f32)cpu->fpr[0]);   /* stfs f0,-32768(r26) */
label_80236B5C:;
    ppc_fp_available_inline(cpu, 0x80236B5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lfs f0,16(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80236B60:;
    ppc_fp_available_inline(cpu, 0x80236B60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)-32768, (f32)cpu->fpr[0]);   /* stfs f0,-32768(r26) */
label_80236B64:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[19]); s32 val_b = (s32)(cpu->gpr[28]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r19, r28 */
label_80236B68:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80236A34u;   /* loop yield: hand the head back */
        goto label_80236A34;
    }   /* 12, 0, 0x80236A34 */
label_80236B6C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 208u;   /* addi r11,r1,208 */
label_80236B70:;
    cpu->lr = 0x80236B74u;   /* continuation of the call at 80236B70 */
    return 0x80695ED8u;
}

u32 tls_native_fn_80236B74(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)212);   /* lwz r0,212(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 208u;   /* addi r1,r1,208 */
    return cpu->lr;   /* blr */
}
