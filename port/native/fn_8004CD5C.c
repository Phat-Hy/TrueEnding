/* Port of fn_8004CD5C (0x8004CD5C, fn_8004CD5C.c) - 2 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8004CD5C  tls_native_fn_8004CD5C  pc  none  yield:0x8004CDC4   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x8004CEBC  tls_native_fn_8004CEBC  pc  none  ret:84,yield:0x8004CDC4   # piece 1 (returns the caller's lr from r1+84 - 4 columns?)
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

u32 tls_native_fn_8004CD5C(CPUState* cpu) {
    goto label_8004CD5C;   /* the region is a graph: enter at the row's pc */
label_8004CD5C:;
    cpu->downcount -= 26u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-80; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -80(r1) */
label_8004CD60:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8004CD64:;
    cpu->gpr[11] = cpu->gpr[7] & 0x04000000u;   /* rlwinm r11,r7,0,5,5 */
label_8004CD68:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[0]);   /* stw r0,84(r1) */
label_8004CD6C:;
    cpu->gpr[0] = cpu->gpr[11] + 0xFC000000u;   /* addis r0,r11,-1024 */
label_8004CD70:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_8004CD74:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)12; for (u32 k = 15u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 15u), cpu->gpr[k]); }   /* stmw r15, 12(r1) */
label_8004CD78:;
    cpu->gpr[15] = cpu->gpr[3];   /* or r15, r3, r3 */
label_8004CD7C:;
    cpu->gpr[16] = cpu->gpr[4];   /* or r16, r4, r4 */
label_8004CD80:;
    cpu->gpr[17] = cpu->gpr[5];   /* or r17, r5, r5 */
label_8004CD84:;
    cpu->gpr[18] = cpu->gpr[6];   /* or r18, r6, r6 */
label_8004CD88:;
    cpu->gpr[19] = cpu->gpr[8];   /* or r19, r8, r8 */
label_8004CD8C:;
    cpu->gpr[20] = cpu->gpr[9];   /* or r20, r9, r9 */
label_8004CD90:;
    cpu->gpr[21] = cpu->gpr[10];   /* or r21, r10, r10 */
label_8004CD94:;
    cpu->gpr[25] = cpu->gpr[7] & 0x00FFFFFFu;   /* rlwinm r25,r7,0,8,31 */
label_8004CD98:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8004CDA0;   /* 12, 2, 0x8004CDA0 */
label_8004CD9C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[20] = 4294967295u;   /* li r20,-1 */
label_8004CDA0:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[15];   /* or r31, r15, r15 */
label_8004CDA4:;
    cpu->gpr[30] = cpu->gpr[7] & 0x80000000u;   /* rlwinm r30,r7,0,0,0 */
label_8004CDA8:;
    cpu->gpr[29] = cpu->gpr[7] & 0x40000000u;   /* rlwinm r29,r7,0,1,1 */
label_8004CDAC:;
    cpu->gpr[28] = cpu->gpr[7] & 0x20000000u;   /* rlwinm r28,r7,0,2,2 */
label_8004CDB0:;
    cpu->gpr[27] = cpu->gpr[7] & 0x10000000u;   /* rlwinm r27,r7,0,3,3 */
label_8004CDB4:;
    cpu->gpr[26] = cpu->gpr[7] & 0x08000000u;   /* rlwinm r26,r7,0,4,4 */
label_8004CDB8:;
    cpu->gpr[24] = 0u;   /* li r24,0 */
label_8004CDBC:;
    cpu->gpr[23] = 0u;   /* li r23,0 */
label_8004CDC0:;
    goto label_8004CF10;   /* b 0x8004CF10 */
label_8004CDC4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[22] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)8200);   /* lwz r22,8200(r31) */
label_8004CDC8:;
    { u32 val_a = (u32)(cpu->gpr[22]); u32 val_b = (u32)(cpu->gpr[19]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r22, r19 */
label_8004CDCC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8004CF08;   /* 12, 2, 0x8004CF08 */
label_8004CDD0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[30] + 0x80000000u;   /* addis r0,r30,-32768 */
label_8004CDD4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_8004CDD8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8004CDFC;   /* 4, 2, 0x8004CDFC */
label_8004CDDC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)8);   /* lwz r3,8(r22) */
label_8004CDE0:;
    cpu->gpr[0] = cpu->gpr[3] & 0x00000002u;   /* rlwinm r0,r3,0,30,30 */
label_8004CDE4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_8004CDE8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8004CDFC;   /* 4, 2, 0x8004CDFC */
label_8004CDEC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[3] & 0x40000000u;   /* rlwinm r3,r3,0,1,1 */
label_8004CDF0:;
    cpu->gpr[0] = cpu->gpr[3] + 0xC0000000u;   /* addis r0,r3,-16384 */
label_8004CDF4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_8004CDF8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8004CF08;   /* 4, 2, 0x8004CF08 */
label_8004CDFC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[30] + 0x80000000u;   /* addis r0,r30,-32768 */
label_8004CE00:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_8004CE04:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8004CE18;   /* 4, 2, 0x8004CE18 */
label_8004CE08:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)8);   /* lwz r0,8(r22) */
label_8004CE0C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000010u;   /* rlwinm r0,r0,0,27,27 */
label_8004CE10:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0010 */
label_8004CE14:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8004CF08;   /* 12, 2, 0x8004CF08 */
label_8004CE18:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[29] + 0xC0000000u;   /* addis r0,r29,-16384 */
label_8004CE1C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_8004CE20:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8004CE34;   /* 4, 2, 0x8004CE34 */
label_8004CE24:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)8);   /* lwz r0,8(r22) */
label_8004CE28:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm r0,r0,0,30,30 */
label_8004CE2C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_8004CE30:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8004CF08;   /* 4, 2, 0x8004CF08 */
label_8004CE34:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[28] + 0xE0000000u;   /* addis r0,r28,-8192 */
label_8004CE38:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_8004CE3C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8004CE50;   /* 4, 2, 0x8004CE50 */
label_8004CE40:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)8);   /* lwz r0,8(r22) */
label_8004CE44:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000004u;   /* rlwinm r0,r0,0,29,29 */
label_8004CE48:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_8004CE4C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8004CF08;   /* 4, 2, 0x8004CF08 */
label_8004CE50:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[27] + 0xF0000000u;   /* addis r0,r27,-4096 */
label_8004CE54:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_8004CE58:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8004CE6C;   /* 4, 2, 0x8004CE6C */
label_8004CE5C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)8);   /* lwz r0,8(r22) */
label_8004CE60:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000010u;   /* rlwinm r0,r0,0,27,27 */
label_8004CE64:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0010 */
label_8004CE68:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8004CF08;   /* 4, 2, 0x8004CF08 */
label_8004CE6C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[26] + 0xF8000000u;   /* addis r0,r26,-2048 */
label_8004CE70:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_8004CE74:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8004CE88;   /* 4, 2, 0x8004CE88 */
label_8004CE78:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)8);   /* lwz r0,8(r22) */
label_8004CE7C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000020u;   /* rlwinm r0,r0,0,26,26 */
label_8004CE80:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(32u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0020 */
label_8004CE84:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8004CF08;   /* 4, 2, 0x8004CF08 */
label_8004CE88:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[26] + 0xF8000000u;   /* addis r0,r26,-2048 */
label_8004CE8C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_8004CE90:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8004CEA4;   /* 12, 2, 0x8004CEA4 */
label_8004CE94:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)8);   /* lwz r0,8(r22) */
label_8004CE98:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000020u;   /* rlwinm r0,r0,0,26,26 */
label_8004CE9C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(32u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0020 */
label_8004CEA0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8004CF08;   /* 12, 2, 0x8004CF08 */
label_8004CEA4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)32);   /* lwz r0,32(r22) */
label_8004CEA8:;
    cpu->gpr[0] = cpu->gpr[25] & cpu->gpr[0];   /* and. r0, r25, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8004CEAC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8004CF08;   /* 4, 2, 0x8004CF08 */
label_8004CEB0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[22];   /* or r3, r22, r22 */
label_8004CEB4:;
    cpu->gpr[4] = cpu->gpr[21];   /* or r4, r21, r21 */
label_8004CEB8:;
    cpu->lr = 0x8004CEBCu;   /* continuation of the call at 8004CEB8 */
    return 0x80056EB0u;
label_8004CF08:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] + 4u;   /* addi r31,r31,4 */
label_8004CF0C:;
    cpu->gpr[23] = cpu->gpr[23] + 1u;   /* addi r23,r23,1 */
label_8004CF10:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)8196);   /* lwz r0,8196(r15) */
label_8004CF14:;
    { u32 val_a = (u32)(cpu->gpr[23]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r23, r0 */
label_8004CF18:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8004CDC4u;   /* loop yield: hand the head back */
        goto label_8004CDC4;
    }   /* 12, 0, 0x8004CDC4 */
label_8004CF1C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
label_8004CF20:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)12; for (u32 k = 15u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 15u)); }   /* lmw r15, 12(r1) */
label_8004CF24:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lwz r0,84(r1) */
label_8004CF28:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8004CF2C:;
    cpu->gpr[1] = cpu->gpr[1] + 80u;   /* addi r1,r1,80 */
label_8004CF30:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8004CEBC(CPUState* cpu) {
    goto label_8004CEBC;   /* the region is a graph: enter at the row's pc */
label_8004CDC4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[22] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)8200);   /* lwz r22,8200(r31) */
label_8004CDC8:;
    { u32 val_a = (u32)(cpu->gpr[22]); u32 val_b = (u32)(cpu->gpr[19]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r22, r19 */
label_8004CDCC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8004CF08;   /* 12, 2, 0x8004CF08 */
label_8004CDD0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[30] + 0x80000000u;   /* addis r0,r30,-32768 */
label_8004CDD4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_8004CDD8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8004CDFC;   /* 4, 2, 0x8004CDFC */
label_8004CDDC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)8);   /* lwz r3,8(r22) */
label_8004CDE0:;
    cpu->gpr[0] = cpu->gpr[3] & 0x00000002u;   /* rlwinm r0,r3,0,30,30 */
label_8004CDE4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_8004CDE8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8004CDFC;   /* 4, 2, 0x8004CDFC */
label_8004CDEC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[3] & 0x40000000u;   /* rlwinm r3,r3,0,1,1 */
label_8004CDF0:;
    cpu->gpr[0] = cpu->gpr[3] + 0xC0000000u;   /* addis r0,r3,-16384 */
label_8004CDF4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_8004CDF8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8004CF08;   /* 4, 2, 0x8004CF08 */
label_8004CDFC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[30] + 0x80000000u;   /* addis r0,r30,-32768 */
label_8004CE00:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_8004CE04:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8004CE18;   /* 4, 2, 0x8004CE18 */
label_8004CE08:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)8);   /* lwz r0,8(r22) */
label_8004CE0C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000010u;   /* rlwinm r0,r0,0,27,27 */
label_8004CE10:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0010 */
label_8004CE14:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8004CF08;   /* 12, 2, 0x8004CF08 */
label_8004CE18:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[29] + 0xC0000000u;   /* addis r0,r29,-16384 */
label_8004CE1C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_8004CE20:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8004CE34;   /* 4, 2, 0x8004CE34 */
label_8004CE24:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)8);   /* lwz r0,8(r22) */
label_8004CE28:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm r0,r0,0,30,30 */
label_8004CE2C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_8004CE30:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8004CF08;   /* 4, 2, 0x8004CF08 */
label_8004CE34:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[28] + 0xE0000000u;   /* addis r0,r28,-8192 */
label_8004CE38:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_8004CE3C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8004CE50;   /* 4, 2, 0x8004CE50 */
label_8004CE40:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)8);   /* lwz r0,8(r22) */
label_8004CE44:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000004u;   /* rlwinm r0,r0,0,29,29 */
label_8004CE48:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_8004CE4C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8004CF08;   /* 4, 2, 0x8004CF08 */
label_8004CE50:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[27] + 0xF0000000u;   /* addis r0,r27,-4096 */
label_8004CE54:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_8004CE58:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8004CE6C;   /* 4, 2, 0x8004CE6C */
label_8004CE5C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)8);   /* lwz r0,8(r22) */
label_8004CE60:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000010u;   /* rlwinm r0,r0,0,27,27 */
label_8004CE64:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0010 */
label_8004CE68:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8004CF08;   /* 4, 2, 0x8004CF08 */
label_8004CE6C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[26] + 0xF8000000u;   /* addis r0,r26,-2048 */
label_8004CE70:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_8004CE74:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8004CE88;   /* 4, 2, 0x8004CE88 */
label_8004CE78:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)8);   /* lwz r0,8(r22) */
label_8004CE7C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000020u;   /* rlwinm r0,r0,0,26,26 */
label_8004CE80:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(32u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0020 */
label_8004CE84:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8004CF08;   /* 4, 2, 0x8004CF08 */
label_8004CE88:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[26] + 0xF8000000u;   /* addis r0,r26,-2048 */
label_8004CE8C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_8004CE90:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8004CEA4;   /* 12, 2, 0x8004CEA4 */
label_8004CE94:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)8);   /* lwz r0,8(r22) */
label_8004CE98:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000020u;   /* rlwinm r0,r0,0,26,26 */
label_8004CE9C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(32u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0020 */
label_8004CEA0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8004CF08;   /* 12, 2, 0x8004CF08 */
label_8004CEA4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)32);   /* lwz r0,32(r22) */
label_8004CEA8:;
    cpu->gpr[0] = cpu->gpr[25] & cpu->gpr[0];   /* and. r0, r25, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8004CEAC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8004CF08;   /* 4, 2, 0x8004CF08 */
label_8004CEB0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[22];   /* or r3, r22, r22 */
label_8004CEB4:;
    cpu->gpr[4] = cpu->gpr[21];   /* or r4, r21, r21 */
label_8004CEB8:;
    cpu->lr = 0x8004CEBCu;   /* continuation of the call at 8004CEB8 */
    return 0x80056EB0u;
label_8004CEBC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8004CEC0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8004CF08;   /* 12, 2, 0x8004CF08 */
label_8004CEC4:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)0);   /* lwz r12,0(r22) */
label_8004CEC8:;
    cpu->gpr[3] = cpu->gpr[22];   /* or r3, r22, r22 */
label_8004CECC:;
    cpu->gpr[4] = cpu->gpr[16];   /* or r4, r16, r16 */
label_8004CED0:;
    cpu->gpr[6] = cpu->gpr[18];   /* or r6, r18, r18 */
label_8004CED4:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[12] + (u32)(s32)12);   /* lwz r12,12(r12) */
label_8004CED8:;
    cpu->gpr[7] = cpu->gpr[25];   /* or r7, r25, r25 */
label_8004CEDC:;
    cpu->gpr[8] = cpu->gpr[20];   /* or r8, r20, r20 */
label_8004CEE0:;
    cpu->gpr[5] = cpu->gpr[17] - cpu->gpr[24];   /* subf r5, r24, r17 */
label_8004CEE4:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_8004CEE8:;
    cpu->lr = 0x8004CEECu;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_8004CF08:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] + 4u;   /* addi r31,r31,4 */
label_8004CF0C:;
    cpu->gpr[23] = cpu->gpr[23] + 1u;   /* addi r23,r23,1 */
label_8004CF10:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)8196);   /* lwz r0,8196(r15) */
label_8004CF14:;
    { u32 val_a = (u32)(cpu->gpr[23]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r23, r0 */
label_8004CF18:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8004CDC4u;   /* loop yield: hand the head back */
        goto label_8004CDC4;
    }   /* 12, 0, 0x8004CDC4 */
label_8004CF1C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
label_8004CF20:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)12; for (u32 k = 15u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 15u)); }   /* lmw r15, 12(r1) */
label_8004CF24:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lwz r0,84(r1) */
label_8004CF28:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8004CF2C:;
    cpu->gpr[1] = cpu->gpr[1] + 80u;   /* addi r1,r1,80 */
label_8004CF30:;
    return cpu->lr;   /* blr */
}
