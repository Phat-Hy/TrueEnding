/* Port of fn_8009EC2C (0x8009EC2C, game_hud.c) - 2 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8009EC2C  tls_native_fn_8009EC2C  pc  none  dyn   # piece 0 (indirect exit: the body returns the target it computes)
// PORT-ROW: 0x8009EDA4  tls_native_fn_8009EDA4  pc  none  dyn   # piece 1 (indirect exit: the body returns the target it computes)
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

u32 tls_native_fn_8009EC2C(CPUState* cpu) {
    goto label_8009EC2C;   /* the region is a graph: enter at the row's pc */
label_8009EC2C:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-80; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -80(r1) */
label_8009EC30:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8009EC34:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[0]);   /* stw r0,84(r1) */
label_8009EC38:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)76, cpu->gpr[31]);   /* stw r31,76(r1) */
label_8009EC3C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)72, cpu->gpr[30]);   /* stw r30,72(r1) */
label_8009EC40:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_8009EC44:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[29]);   /* stw r29,68(r1) */
label_8009EC48:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)760);   /* lwz r0,760(r4) */
label_8009EC4C:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r5,4(r3) */
label_8009EC50:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009EC54:;
    cpu->gpr[31] = cpu->gpr[5] + 16u;   /* addi r31,r5,16 */
label_8009EC58:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009EC78;   /* 12, 2, 0x8009EC78 */
label_8009EC5C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_8009EC60:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009EC88;   /* 12, 2, 0x8009EC88 */
label_8009EC64:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 6 */
label_8009EC68:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009EC98;   /* 12, 2, 0x8009EC98 */
label_8009EC6C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 8 */
label_8009EC70:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009EC98;   /* 12, 2, 0x8009EC98 */
label_8009EC74:;
    goto label_8009ECA4;   /* b 0x8009ECA4 */
label_8009EC78:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)132);   /* lbz r0,132(r3) */
label_8009EC7C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 26) & 0x00000001u;   /* rlwinm. r0, r0, 26, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009EC80:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009ECA4;   /* 4, 2, 0x8009ECA4 */
label_8009EC84:;
    goto label_8009EE14;   /* b 0x8009EE14 */
label_8009EC88:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)132);   /* lbz r0,132(r3) */
label_8009EC8C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 27) & 0x00000001u;   /* rlwinm. r0, r0, 27, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009EC90:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009ECA4;   /* 4, 2, 0x8009ECA4 */
label_8009EC94:;
    goto label_8009EE14;   /* b 0x8009EE14 */
label_8009EC98:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)132);   /* lbz r0,132(r3) */
label_8009EC9C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 25) & 0x00000001u;   /* rlwinm. r0, r0, 25, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009ECA0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009EE14;   /* 12, 2, 0x8009EE14 */
label_8009ECA4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)524);   /* lwz r0,524(r31) */
label_8009ECA8:;
    cpu->gpr[29] = cpu->gpr[4];   /* or r29, r4, r4 */
label_8009ECAC:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[0] = (u32)((s32)value >> 24u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 24u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r0, 24 */
label_8009ECB0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 8 */
label_8009ECB4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009EDB0;   /* 4, 2, 0x8009EDB0 */
label_8009ECB8:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)108);   /* lwz r6,108(r3) */
label_8009ECBC:;
    cpu->gpr[5] = 0x800A0000u;   /* lis r5,-32758 */
label_8009ECC0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r0,4(r31) */
label_8009ECC4:;
    cpu->gpr[5] = cpu->gpr[5] + 4294964292u;   /* addi r5,r5,-3004 */
label_8009ECC8:;
    cpu->gpr[4] = 0x800A0000u;   /* lis r4,-32758 */
label_8009ECCC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[5]);   /* stw r5,24(r1) */
label_8009ECD0:;
    cpu->gpr[0] = cpu->gpr[0] | cpu->gpr[6];   /* or r0, r0, r6 */
label_8009ECD4:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r31) */
label_8009ECD8:;
    cpu->gpr[4] = cpu->gpr[4] + 4294964296u;   /* addi r4,r4,-3000 */
label_8009ECDC:;
    ppc_fp_available_inline(cpu, 0x8009ECDC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)56, false, 0u, false, 0x8009ECDCu);   /* psq_l f2, 56(r3), 0, 0 */
label_8009ECE0:;
    ppc_fp_available_inline(cpu, 0x8009ECE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)64, false, 0u, false, 0x8009ECE0u);   /* psq_l f3, 64(r3), 0, 0 */
label_8009ECE4:;
    ppc_fp_available_inline(cpu, 0x8009ECE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)72, false, 0u, false, 0x8009ECE4u);   /* psq_l f4, 72(r3), 0, 0 */
label_8009ECE8:;
    ppc_fp_available_inline(cpu, 0x8009ECE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)80, false, 0u, false, 0x8009ECE8u);   /* psq_l f5, 80(r3), 0, 0 */
label_8009ECEC:;
    ppc_fp_available_inline(cpu, 0x8009ECEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)88, false, 0u, false, 0x8009ECECu);   /* psq_l f6, 88(r3), 0, 0 */
label_8009ECF0:;
    ppc_fp_available_inline(cpu, 0x8009ECF0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)48, false, 0u, false, 0x8009ECF0u);   /* psq_l f1, 48(r3), 0, 0 */
label_8009ECF4:;
    ppc_fp_available_inline(cpu, 0x8009ECF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)8, false, 0u, false, 0x8009ECF4u);   /* psq_st f1, 8(r31), 0, 0 */
label_8009ECF8:;
    ppc_fp_available_inline(cpu, 0x8009ECF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[31] + (u32)(s32)16, false, 0u, false, 0x8009ECF8u);   /* psq_st f2, 16(r31), 0, 0 */
label_8009ECFC:;
    ppc_fp_available_inline(cpu, 0x8009ECFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[31] + (u32)(s32)24, false, 0u, false, 0x8009ECFCu);   /* psq_st f3, 24(r31), 0, 0 */
label_8009ED00:;
    ppc_fp_available_inline(cpu, 0x8009ED00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[31] + (u32)(s32)32, false, 0u, false, 0x8009ED00u);   /* psq_st f4, 32(r31), 0, 0 */
label_8009ED04:;
    ppc_fp_available_inline(cpu, 0x8009ED04);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[31] + (u32)(s32)40, false, 0u, false, 0x8009ED04u);   /* psq_st f5, 40(r31), 0, 0 */
label_8009ED08:;
    ppc_fp_available_inline(cpu, 0x8009ED08);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[31] + (u32)(s32)48, false, 0u, false, 0x8009ED08u);   /* psq_st f6, 48(r31), 0, 0 */
label_8009ED0C:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)496, cpu->gpr[5]);   /* stw r5,496(r31) */
label_8009ED10:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)500, cpu->gpr[4]);   /* stw r4,500(r31) */
label_8009ED14:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)504, cpu->gpr[3]);   /* stw r3,504(r31) */
label_8009ED18:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)508, cpu->gpr[31]);   /* stw r31,508(r31) */
label_8009ED1C:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)96);   /* lwz r5,96(r3) */
label_8009ED20:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)80, cpu->gpr[5]);   /* stw r5,80(r31) */
label_8009ED24:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)524);   /* lwz r0,524(r31) */
label_8009ED28:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[4]);   /* stw r4,28(r1) */
label_8009ED2C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 8) & 0xFF800000u;   /* rlwinm r0, r0, 8, 0, 8 */
label_8009ED30:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[4] = (u32)((s32)value >> 24u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 24u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r4, r0, 24 */
label_8009ED34:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->gpr[3]);   /* stw r3,32(r1) */
label_8009ED38:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r5, r4 */
label_8009ED3C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[31]);   /* stw r31,36(r1) */
label_8009ED40:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8009ED4C;   /* 12, 0, 0x8009ED4C */
label_8009ED44:;
    cpu->gpr[0] = cpu->gpr[4] + 4294967295u;   /* addi r0,r4,-1 */
label_8009ED48:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)80, cpu->gpr[0]);   /* stw r0,80(r31) */
label_8009ED4C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r4,4(r3) */
label_8009ED50:;
    cpu->gpr[0] = cpu->gpr[4] + 16u;   /* addi r0,r4,16 */
label_8009ED54:;
    { u32 val_a = (u32)(cpu->gpr[31]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r31, r0 */
label_8009ED58:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009EDB0;   /* 4, 2, 0x8009EDB0 */
label_8009ED5C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)476);   /* lwz r4,476(r31) */
label_8009ED60:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)100);   /* lwz r0,100(r3) */
label_8009ED64:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_8009ED68:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009ED74;   /* 4, 2, 0x8009ED74 */
label_8009ED6C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
label_8009ED70:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)764);   /* lwz r4,764(r4) */
label_8009ED74:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009ED78:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)104, cpu->gpr[4]);   /* stw r4,104(r3) */
label_8009ED7C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009EDAC;   /* 4, 2, 0x8009EDAC */
label_8009ED80:;
    ppc_fp_available_inline(cpu, 0x8009ED80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x8009ED80u);   /* psq_l f1, 8(r3), 0, 0 */
label_8009ED84:;
    cpu->gpr[4] = cpu->gpr[1] + 8u;   /* addi r4,r1,8 */
label_8009ED88:;
    ppc_fp_available_inline(cpu, 0x8009ED88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lfs f2,16(r3) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8009ED8C:;
    ppc_fp_available_inline(cpu, 0x8009ED8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[2]);   /* stfs f2,16(r1) */
label_8009ED90:;
    ppc_fp_available_inline(cpu, 0x8009ED90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x8009ED90u);   /* psq_st f1, 0(r4), 0, 0 */
label_8009ED94:;
    ppc_fp_available_inline(cpu, 0x8009ED94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)20);   /* lfs f0,20(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009ED98:;
    ppc_fp_available_inline(cpu, 0x8009ED98);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)20, (f32)cpu->fpr[0]);   /* stfs f0,20(r1) */
label_8009ED9C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_8009EDA0:;
    cpu->lr = 0x8009EDA4u;   /* continuation of the call at 8009EDA0 */
    return 0x800C122Cu;
label_8009EDAC:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)476, cpu->gpr[0]);   /* stw r0,476(r31) */
label_8009EDB0:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r12,0(r31) */
label_8009EDB4:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_8009EDB8:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_8009EDBC:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[12] + (u32)(s32)16);   /* lwz r12,16(r12) */
label_8009EDC0:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_8009EDC4:;
    cpu->lr = 0x8009EDC8u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_8009EE14:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lwz r0,84(r1) */
label_8009EE18:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)76);   /* lwz r31,76(r1) */
label_8009EE1C:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lwz r30,72(r1) */
label_8009EE20:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r29,68(r1) */
label_8009EE24:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8009EE28:;
    cpu->gpr[1] = cpu->gpr[1] + 80u;   /* addi r1,r1,80 */
label_8009EE2C:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8009EDA4(CPUState* cpu) {
    goto label_8009EDA4;   /* the region is a graph: enter at the row's pc */
label_8009EDA4:;
    cpu->gpr[0] = cpu->gpr[3];   /* or r0, r3, r3 */
label_8009EDA8:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)100, cpu->gpr[3]);   /* stw r3,100(r30) */
label_8009EDAC:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)476, cpu->gpr[0]);   /* stw r0,476(r31) */
label_8009EDB0:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r12,0(r31) */
label_8009EDB4:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_8009EDB8:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_8009EDBC:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[12] + (u32)(s32)16);   /* lwz r12,16(r12) */
label_8009EDC0:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_8009EDC4:;
    cpu->lr = 0x8009EDC8u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
}
