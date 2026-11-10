/* Port of fn_8010ACCC (0x8010ACCC, recomp/native/8010ACCC_fn_8010ACCC.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8010ACCC  tls_native_fn_8010ACCC  pc  none  yield:0x8010AD2C,yield:0x8010ADF4   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_8010ACCC(CPUState* cpu) {
    goto label_8010ACCC;   /* the region is a graph: enter at the row's pc */
label_8010ACCC:;
    cpu->downcount -= 24u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-48; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -48(r1) */
label_8010ACD0:;
    cpu->gpr[11] = cpu->gpr[3] + 0x00040000u;   /* addis r11,r3,4 */
label_8010ACD4:;
    cpu->gpr[4] = 0x80730000u;   /* lis r4,-32653 */
label_8010ACD8:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8010ACDC:;
    cpu->gpr[10] = mem_read32(cpu, cpu->gpr[11] + (u32)(s32)-29552);   /* lwz r10,-29552(r11) */
label_8010ACE0:;
    cpu->gpr[8] = 0x43300000u;   /* lis r8,17200 */
label_8010ACE4:;
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[11] + (u32)(s32)-29548);   /* lwz r9,-29548(r11) */
label_8010ACE8:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[11] + (u32)(s32)-29544);   /* lwz r7,-29544(r11) */
label_8010ACEC:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[11] + (u32)(s32)-29540);   /* lwz r6,-29540(r11) */
label_8010ACF0:;
    cpu->gpr[5] = mem_read8(cpu, cpu->gpr[11] + (u32)(s32)-29536);   /* lbz r5,-29536(r11) */
label_8010ACF4:;
    mem_write32(cpu, cpu->gpr[11] + (u32)(s32)-29532, cpu->gpr[10]);   /* stw r10,-29532(r11) */
label_8010ACF8:;
    ppc_fp_available_inline(cpu, 0x8010ACF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[4] + (u32)(s32)24240);   /* lfd f2,24240(r4) */
label_8010ACFC:;
    mem_write32(cpu, cpu->gpr[11] + (u32)(s32)-29528, cpu->gpr[9]);   /* stw r9,-29528(r11) */
label_8010AD00:;
    mem_write32(cpu, cpu->gpr[11] + (u32)(s32)-29524, cpu->gpr[7]);   /* stw r7,-29524(r11) */
label_8010AD04:;
    mem_write32(cpu, cpu->gpr[11] + (u32)(s32)-29520, cpu->gpr[6]);   /* stw r6,-29520(r11) */
label_8010AD08:;
    mem_write8(cpu, cpu->gpr[11] + (u32)(s32)-29516, (u8)cpu->gpr[5]);   /* stb r5,-29516(r11) */
label_8010AD0C:;
    mem_write32(cpu, cpu->gpr[11] + (u32)(s32)-29552, cpu->gpr[0]);   /* stw r0,-29552(r11) */
label_8010AD10:;
    mem_write32(cpu, cpu->gpr[11] + (u32)(s32)-29548, cpu->gpr[0]);   /* stw r0,-29548(r11) */
label_8010AD14:;
    mem_write32(cpu, cpu->gpr[11] + (u32)(s32)-29544, cpu->gpr[0]);   /* stw r0,-29544(r11) */
label_8010AD18:;
    mem_write32(cpu, cpu->gpr[11] + (u32)(s32)-29540, cpu->gpr[0]);   /* stw r0,-29540(r11) */
label_8010AD1C:;
    mem_write8(cpu, cpu->gpr[11] + (u32)(s32)-29536, (u8)cpu->gpr[0]);   /* stb r0,-29536(r11) */
label_8010AD20:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-24096);   /* lwz r4,-24096(r13) */
label_8010AD24:;
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)72);   /* lwz r9,72(r4) */
label_8010AD28:;
    goto label_8010ADDC;   /* b 0x8010ADDC */
label_8010AD2C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[9] + (u32)(s32)56);   /* lwz r0,56(r9) */
label_8010AD30:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000004u;   /* rlwinm r0,r0,0,29,29 */
label_8010AD34:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_8010AD38:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8010ADD8;   /* 12, 2, 0x8010ADD8 */
label_8010AD3C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[9] + (u32)(s32)2552);   /* lwz r5,2552(r9) */
label_8010AD40:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_8010AD44:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8010ADD8;   /* 4, 1, 0x8010ADD8 */
label_8010AD48:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[9] + (u32)(s32)1356);   /* lwz r0,1356(r9) */
label_8010AD4C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00002000u;   /* rlwinm r0,r0,0,18,18 */
label_8010AD50:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(8192u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x2000 */
label_8010AD54:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8010ADD8;   /* 12, 2, 0x8010ADD8 */
label_8010AD58:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[9] + (u32)(s32)3156);   /* lwz r0,3156(r9) */
label_8010AD5C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8010AD60:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8010ADD8;   /* 12, 2, 0x8010ADD8 */
label_8010AD64:;
    cpu->downcount -= 45u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[9] + (u32)(s32)2388);   /* lwz r4,2388(r9) */
label_8010AD68:;
    cpu->gpr[5] = cpu->gpr[5] ^ 0x80000000u;   /* xoris r5, r5, 0x8000 */
label_8010AD6C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[5]);   /* stw r5,12(r1) */
label_8010AD70:;
    cpu->gpr[6] = cpu->gpr[3] + 0x00040000u;   /* addis r6,r3,4 */
label_8010AD74:;
    cpu->gpr[7] = cpu->gpr[4] ^ 0x80000000u;   /* xoris r7, r4, 0x8000 */
label_8010AD78:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[9] + (u32)(s32)2356);   /* lwz r0,2356(r9) */
label_8010AD7C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[8]);   /* stw r8,8(r1) */
label_8010AD80:;
    cpu->gpr[5] = cpu->gpr[0] ^ 0x80000000u;   /* xoris r5, r0, 0x8000 */
label_8010AD84:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)-29544);   /* lwz r4,-29544(r6) */
label_8010AD88:;
    ppc_fp_available_inline(cpu, 0x8010AD88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lfd f0,8(r1) */
label_8010AD8C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[7]);   /* stw r7,20(r1) */
label_8010AD90:;
    cpu->gpr[0] = cpu->gpr[4] + 1u;   /* addi r0,r4,1 */
label_8010AD94:;
    ppc_fp_available_inline(cpu, 0x8010AD94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 1u, 0u, 2u);   /* fsubs f1, f0, f2 */
label_8010AD98:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)-29552);   /* lwz r4,-29552(r6) */
label_8010AD9C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[8]);   /* stw r8,16(r1) */
label_8010ADA0:;
    ppc_fp_available_inline(cpu, 0x8010ADA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lfd f0,16(r1) */
label_8010ADA4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[5]);   /* stw r5,28(r1) */
label_8010ADA8:;
    ppc_fp_available_inline(cpu, 0x8010ADA8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 0u, 2u);   /* fsubs f0, f0, f2 */
label_8010ADAC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[8]);   /* stw r8,24(r1) */
label_8010ADB0:;
    ppc_fp_available_inline(cpu, 0x8010ADB0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 1u, 1u, 0u);   /* fdivs f1, f1, f0 */
label_8010ADB4:;
    ppc_fp_available_inline(cpu, 0x8010ADB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lfd f0,24(r1) */
label_8010ADB8:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)-29544, cpu->gpr[0]);   /* stw r0,-29544(r6) */
label_8010ADBC:;
    ppc_fp_available_inline(cpu, 0x8010ADBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 0u, 2u);   /* fsubs f0, f0, f2 */
label_8010ADC0:;
    ppc_fp_available_inline(cpu, 0x8010ADC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 1u, 0u);   /* fmuls f0, f1, f0 */
label_8010ADC4:;
    ppc_fp_available_inline(cpu, 0x8010ADC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[0], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f0 */
label_8010ADC8:;
    ppc_fp_available_inline(cpu, 0x8010ADC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->fpr[0]);   /* stfd f0,32(r1) */
label_8010ADCC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_8010ADD0:;
    cpu->gpr[0] = cpu->gpr[4] + cpu->gpr[0];   /* add r0, r4, r0 */
label_8010ADD4:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)-29552, cpu->gpr[0]);   /* stw r0,-29552(r6) */
label_8010ADD8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[9] + (u32)(s32)5292);   /* lwz r9,5292(r9) */
label_8010ADDC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[9]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r9, 0 */
label_8010ADE0:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8010AD2Cu;   /* loop yield: hand the head back */
        goto label_8010AD2C;
    }   /* 4, 2, 0x8010AD2C */
label_8010ADE4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25272);   /* lwz r4,-25272(r13) */
label_8010ADE8:;
    cpu->gpr[7] = 1u;   /* li r7,1 */
label_8010ADEC:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)72);   /* lwz r4,72(r4) */
label_8010ADF0:;
    goto label_8010AEE4;   /* b 0x8010AEE4 */
label_8010ADF4:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)56);   /* lwz r9,56(r4) */
label_8010ADF8:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_8010ADFC:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8010AE00:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_8010AE04:;
    cpu->gpr[0] = cpu->gpr[9] & 0x00000004u;   /* rlwinm r0,r9,0,29,29 */
label_8010AE08:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_8010AE0C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8010AE20;   /* 12, 2, 0x8010AE20 */
label_8010AE10:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[9] & 0x00000001u;   /* rlwinm r0,r9,0,31,31 */
label_8010AE14:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0001 */
label_8010AE18:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8010AE20;   /* 12, 2, 0x8010AE20 */
label_8010AE1C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[8] = 1u;   /* li r8,1 */
label_8010AE20:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r8, 0 */
label_8010AE24:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8010AE3C;   /* 12, 2, 0x8010AE3C */
label_8010AE28:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)2016);   /* lwz r0,2016(r4) */
label_8010AE2C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000020u;   /* rlwinm r0,r0,0,26,26 */
label_8010AE30:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(32u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0020 */
label_8010AE34:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8010AE3C;   /* 12, 2, 0x8010AE3C */
label_8010AE38:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_8010AE3C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_8010AE40:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8010AE70;   /* 12, 2, 0x8010AE70 */
label_8010AE44:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)1372);   /* lwz r0,1372(r4) */
label_8010AE48:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8010AE4C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 6 */
label_8010AE50:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8010AE64;   /* 4, 2, 0x8010AE64 */
label_8010AE54:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)1376);   /* lwz r0,1376(r4) */
label_8010AE58:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(28u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 28 */
label_8010AE5C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8010AE64;   /* 4, 2, 0x8010AE64 */
label_8010AE60:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_8010AE64:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_8010AE68:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8010AE70;   /* 4, 2, 0x8010AE70 */
label_8010AE6C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 1u;   /* li r6,1 */
label_8010AE70:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_8010AE74:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8010AE8C;   /* 4, 2, 0x8010AE8C */
label_8010AE78:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)1356);   /* lwz r0,1356(r4) */
label_8010AE7C:;
    cpu->gpr[5] = cpu->gpr[0] & 0x00080000u;   /* rlwinm r5,r0,0,12,12 */
label_8010AE80:;
    cpu->gpr[0] = cpu->gpr[5] + 0xFFF80000u;   /* addis r0,r5,-8 */
label_8010AE84:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_8010AE88:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8010AEE0;   /* 4, 2, 0x8010AEE0 */
label_8010AE8C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)1356);   /* lwz r0,1356(r4) */
label_8010AE90:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00002000u;   /* rlwinm r0,r0,0,18,18 */
label_8010AE94:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(8192u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x2000 */
label_8010AE98:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8010AEE0;   /* 12, 2, 0x8010AEE0 */
label_8010AE9C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)3156);   /* lwz r0,3156(r4) */
label_8010AEA0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8010AEA4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8010AEE0;   /* 12, 2, 0x8010AEE0 */
label_8010AEA8:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[3] + 0x00040000u;   /* addis r6,r3,4 */
label_8010AEAC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)2356);   /* lwz r0,2356(r4) */
label_8010AEB0:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)-29548);   /* lwz r5,-29548(r6) */
label_8010AEB4:;
    cpu->gpr[0] = cpu->gpr[5] + cpu->gpr[0];   /* add r0, r5, r0 */
label_8010AEB8:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)-29548, cpu->gpr[0]);   /* stw r0,-29548(r6) */
label_8010AEBC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4772);   /* lwz r0,4772(r4) */
label_8010AEC0:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 10) & 0x00000001u;   /* rlwinm r0, r0, 10, 31, 31 */
label_8010AEC4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0001 */
label_8010AEC8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8010AED0;   /* 4, 2, 0x8010AED0 */
label_8010AECC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write8(cpu, cpu->gpr[6] + (u32)(s32)-29536, (u8)cpu->gpr[7]);   /* stb r7,-29536(r6) */
label_8010AED0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[3] + 0x00040000u;   /* addis r6,r3,4 */
label_8010AED4:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)-29540);   /* lwz r5,-29540(r6) */
label_8010AED8:;
    cpu->gpr[0] = cpu->gpr[5] + 1u;   /* addi r0,r5,1 */
label_8010AEDC:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)-29540, cpu->gpr[0]);   /* stw r0,-29540(r6) */
label_8010AEE0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)5292);   /* lwz r4,5292(r4) */
label_8010AEE4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_8010AEE8:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8010ADF4u;   /* loop yield: hand the head back */
        goto label_8010ADF4;
    }   /* 4, 2, 0x8010ADF4 */
label_8010AEEC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_8010AEF0:;
    return cpu->lr;   /* blr */
}
