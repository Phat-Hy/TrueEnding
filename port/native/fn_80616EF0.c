/* Port of fn_80616EF0 (0x80616EF0, recomp/native/80616EF0_fn_80616EF0.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80616EF0  tls_native_fn_80616EF0  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80616EF0(CPUState* cpu) {
    goto label_80616EF0;   /* the region is a graph: enter at the row's pc */
label_80616EF0:;
    cpu->gpr[6] = cpu->gpr[3] + 4294967295u;   /* addi r6,r3,-1 */
label_80616EF4:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-64; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -64(r1) */
label_80616EF8:;
    { u32 val_a = (u32)(cpu->gpr[6]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r6, 0x0002 */
label_80616EFC:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80616F2C;   /* 4, 1, 0x80616F2C */
label_80616F00:;
    cpu->gpr[6] = cpu->gpr[3] + 4294967291u;   /* addi r6,r3,-5 */
label_80616F04:;
    { u32 val_a = (u32)(cpu->gpr[6]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r6, 0x0002 */
label_80616F08:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80616F2C;   /* 4, 1, 0x80616F2C */
label_80616F0C:;
    cpu->gpr[6] = cpu->gpr[3] + 4294967287u;   /* addi r6,r3,-9 */
label_80616F10:;
    { u32 val_a = (u32)(cpu->gpr[6]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r6, 0x0002 */
label_80616F14:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80616F2C;   /* 4, 1, 0x80616F2C */
label_80616F18:;
    goto label_80616F28;   /* b 0x80616F28 */
label_80616F28:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_80616F2C:;
    ppc_fp_available_inline(cpu, 0x80616F2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)528);   /* lfs f6,528(r2) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
label_80616F30:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[6], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r6, 2, 0, 29 */
label_80616F34:;
    ppc_fp_available_inline(cpu, 0x80616F34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lfs f1,0(r4) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_80616F38:;
    cpu->gpr[10] = cpu->gpr[0] - cpu->gpr[6];   /* subf r10, r6, r0 */
label_80616F3C:;
    ppc_fp_available_inline(cpu, 0x80616F3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)12);   /* lfs f0,12(r4) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80616F40:;
    cpu->gpr[9] = cpu->gpr[5] + 17u;   /* addi r9,r5,17 */
label_80616F44:;
    ppc_fp_available_inline(cpu, 0x80616F44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 6u, 1u);   /* fmuls f1, f6, f1 */
label_80616F48:;
    ppc_fp_available_inline(cpu, 0x80616F48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lfs f3,4(r4) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_80616F4C:;
    ppc_fp_available_inline(cpu, 0x80616F4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 6u, 0u);   /* fmuls f0, f6, f0 */
label_80616F50:;
    ppc_fp_available_inline(cpu, 0x80616F50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)16);   /* lfs f2,16(r4) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80616F54:;
    ppc_fp_available_inline(cpu, 0x80616F54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 6u, 3u);   /* fmuls f3, f6, f3 */
label_80616F58:;
    cpu->gpr[7] = 0xCC010000u;   /* lis r7,-13311 */
label_80616F5C:;
    ppc_fp_available_inline(cpu, 0x80616F5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[1], true, &r)) cpu->fpr[5] = tls_f64_from_bits(r); }   /* fctiwz f5, f1 */
label_80616F60:;
    ppc_fp_available_inline(cpu, 0x80616F60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lfs f1,8(r4) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_80616F64:;
    ppc_fp_available_inline(cpu, 0x80616F64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[0], true, &r)) cpu->fpr[4] = tls_f64_from_bits(r); }   /* fctiwz f4, f0 */
label_80616F68:;
    ppc_fp_available_inline(cpu, 0x80616F68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)20);   /* lfs f0,20(r4) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80616F6C:;
    ppc_fp_available_inline(cpu, 0x80616F6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->fpr[5]);   /* stfd f5,8(r1) */
label_80616F70:;
    ppc_fp_available_inline(cpu, 0x80616F70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 2u, 6u, 2u);   /* fmuls f2, f6, f2 */
label_80616F74:;
    cpu->gpr[8] = 97u;   /* li r8,97 */
label_80616F78:;
    ppc_fp_available_inline(cpu, 0x80616F78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[3], true, &r)) cpu->fpr[3] = tls_f64_from_bits(r); }   /* fctiwz f3, f3 */
label_80616F7C:;
    ppc_fp_available_inline(cpu, 0x80616F7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[2], true, &r)) cpu->fpr[2] = tls_f64_from_bits(r); }   /* fctiwz f2, f2 */
label_80616F80:;
    ppc_fp_available_inline(cpu, 0x80616F80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->fpr[4]);   /* stfd f4,16(r1) */
label_80616F84:;
    ppc_fp_available_inline(cpu, 0x80616F84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 6u, 1u);   /* fmuls f1, f6, f1 */
label_80616F88:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r0,12(r1) */
label_80616F8C:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80616F90:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 0u);
      cpu->gpr[5] = (cpu->gpr[5] & 0xFFFFF800u) | (rot & 0x000007FFu); }   /* rlwimi r5, r0, 0, 21, 31 */
label_80616F94:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
label_80616F98:;
    ppc_fp_available_inline(cpu, 0x80616F98);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 6u, 0u);   /* fmuls f0, f6, f0 */
label_80616F9C:;
    ppc_fp_available_inline(cpu, 0x80616F9C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->fpr[3]);   /* stfd f3,24(r1) */
label_80616FA0:;
    ppc_fp_available_inline(cpu, 0x80616FA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[1], true, &r)) cpu->fpr[1] = tls_f64_from_bits(r); }   /* fctiwz f1, f1 */
label_80616FA4:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 11u);
      cpu->gpr[5] = (cpu->gpr[5] & 0xFFC007FFu) | (rot & 0x003FF800u); }   /* rlwimi r5, r0, 11, 10, 20 */
label_80616FA8:;
    cpu->gpr[4] = cpu->gpr[10] + 6u;   /* addi r4,r10,6 */
label_80616FAC:;
    ppc_fp_available_inline(cpu, 0x80616FAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->fpr[2]);   /* stfd f2,32(r1) */
label_80616FB0:;
    { u32 rot = tls_rotl32(cpu->gpr[9], 22u);
      cpu->gpr[5] = (cpu->gpr[5] & 0xFF3FFFFFu) | (rot & 0x00C00000u); }   /* rlwimi r5, r9, 22, 8, 9 */
label_80616FB4:;
    ppc_fp_available_inline(cpu, 0x80616FB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[0], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f0 */
label_80616FB8:;
    { u32 rot = tls_rotl32(cpu->gpr[4], 24u);
      cpu->gpr[5] = (cpu->gpr[5] & 0x00FFFFFFu) | (rot & 0xFF000000u); }   /* rlwimi r5, r4, 24, 0, 7 */
label_80616FBC:;
    mem_write8(cpu, cpu->gpr[7] + (u32)(s32)-32768, (u8)cpu->gpr[8]);   /* stb r8,-32768(r7) */
label_80616FC0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r3,28(r1) */
label_80616FC4:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_80616FC8:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)-32768, cpu->gpr[5]);   /* stw r5,-32768(r7) */
label_80616FCC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_80616FD0:;
    { u32 rot = tls_rotl32(cpu->gpr[3], 0u);
      cpu->gpr[6] = (cpu->gpr[6] & 0xFFFFF800u) | (rot & 0x000007FFu); }   /* rlwimi r6, r3, 0, 21, 31 */
label_80616FD4:;
    ppc_fp_available_inline(cpu, 0x80616FD4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)40, cpu->fpr[1]);   /* stfd f1,40(r1) */
label_80616FD8:;
    cpu->gpr[4] = cpu->gpr[10] + 7u;   /* addi r4,r10,7 */
label_80616FDC:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 11u);
      cpu->gpr[6] = (cpu->gpr[6] & 0xFFC007FFu) | (rot & 0x003FF800u); }   /* rlwimi r6, r0, 11, 10, 20 */
label_80616FE0:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80616FE4:;
    ppc_fp_available_inline(cpu, 0x80616FE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->fpr[0]);   /* stfd f0,48(r1) */
label_80616FE8:;
    { u32 rot = tls_rotl32(cpu->gpr[9], 20u);
      cpu->gpr[6] = (cpu->gpr[6] & 0xFF3FFFFFu) | (rot & 0x00C00000u); }   /* rlwimi r6, r9, 20, 8, 9 */
label_80616FEC:;
    { u32 rot = tls_rotl32(cpu->gpr[4], 24u);
      cpu->gpr[6] = (cpu->gpr[6] & 0x00FFFFFFu) | (rot & 0xFF000000u); }   /* rlwimi r6, r4, 24, 0, 7 */
label_80616FF0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)44);   /* lwz r3,44(r1) */
label_80616FF4:;
    mem_write8(cpu, cpu->gpr[7] + (u32)(s32)-32768, (u8)cpu->gpr[8]);   /* stb r8,-32768(r7) */
label_80616FF8:;
    cpu->gpr[4] = cpu->gpr[10] + 8u;   /* addi r4,r10,8 */
label_80616FFC:;
    { u32 rot = tls_rotl32(cpu->gpr[3], 0u);
      cpu->gpr[5] = (cpu->gpr[5] & 0xFFFFF800u) | (rot & 0x000007FFu); }   /* rlwimi r5, r3, 0, 21, 31 */
label_80617000:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_80617004:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)-32768, cpu->gpr[6]);   /* stw r6,-32768(r7) */
label_80617008:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 11u);
      cpu->gpr[5] = (cpu->gpr[5] & 0xFFC007FFu) | (rot & 0x003FF800u); }   /* rlwimi r5, r0, 11, 10, 20 */
label_8061700C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r3,376(r2) */
label_80617010:;
    { u32 rot = tls_rotl32(cpu->gpr[9], 18u);
      cpu->gpr[5] = (cpu->gpr[5] & 0xFF3FFFFFu) | (rot & 0x00C00000u); }   /* rlwimi r5, r9, 18, 8, 9 */
label_80617014:;
    mem_write8(cpu, cpu->gpr[7] + (u32)(s32)-32768, (u8)cpu->gpr[8]);   /* stb r8,-32768(r7) */
label_80617018:;
    { u32 rot = tls_rotl32(cpu->gpr[4], 24u);
      cpu->gpr[5] = (cpu->gpr[5] & 0x00FFFFFFu) | (rot & 0xFF000000u); }   /* rlwimi r5, r4, 24, 0, 7 */
label_8061701C:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80617020:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)-32768, cpu->gpr[5]);   /* stw r5,-32768(r7) */
label_80617024:;
    mem_write16(cpu, cpu->gpr[3] + (u32)(s32)2, (u16)cpu->gpr[0]);   /* sth r0,2(r3) */
label_80617028:;
    cpu->gpr[1] = cpu->gpr[1] + 64u;   /* addi r1,r1,64 */
label_8061702C:;
    return cpu->lr;   /* blr */
}
