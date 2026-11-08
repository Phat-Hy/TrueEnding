/* Port of GXInitLightObj (0x80615FF0, GXLight.c) - 4 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80615FF0  tls_native_fn_80615FF0  pc  none  0x80695EA0	0x80616004   # piece 0
// PORT-ROW: 0x80616004  tls_native_fn_80616004  pc  none  0x80006648	0x80616030   # piece 1
// PORT-ROW: 0x80616030  tls_native_fn_80616030  pc  none  dyn   # piece 2 (indirect exit: the body returns the target it computes)
// PORT-ROW: 0x806161EC  tls_native_fn_806161EC  pc  none  ret:68   # piece 3 (returns the caller's lr from r1+68 - 4 columns?)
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

u32 tls_native_fn_80615FF0(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-64; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -64(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 64u;   /* addi r11,r1,64 */
    cpu->lr = 0x80616004u;
    return 0x80695EA0u;
}

u32 tls_native_fn_80616004(CPUState* cpu) {
    cpu->gpr[27] = cpu->gpr[4];   /* or r27, r4, r4 */
    cpu->gpr[28] = cpu->gpr[5];   /* or r28, r5, r5 */
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
    cpu->gpr[29] = cpu->gpr[6];   /* or r29, r6, r6 */
    cpu->gpr[30] = cpu->gpr[7];   /* or r30, r7, r7 */
    cpu->gpr[24] = cpu->gpr[8];   /* or r24, r8, r8 */
    cpu->gpr[25] = cpu->gpr[9];   /* or r25, r9, r9 */
    cpu->gpr[26] = cpu->gpr[10];   /* or r26, r10, r10 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 32u;   /* li r5,32 */
    cpu->lr = 0x80616030u;
    return 0x80006648u;
}

u32 tls_native_fn_80616030(CPUState* cpu) {
    goto label_80616030;   /* the region is a graph: enter at the row's pc */
label_80616030:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r0,0(r31) */
label_80616034:;
    { u32 rot = tls_rotl32(cpu->gpr[24], 0u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xFFFFFFFCu) | (rot & 0x00000003u); }   /* rlwimi r0, r24, 0, 30, 31 */
label_80616038:;
    { u32 rot = tls_rotl32(cpu->gpr[25], 2u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xFFFFFFF3u) | (rot & 0x0000000Cu); }   /* rlwimi r0, r25, 2, 28, 29 */
label_8061603C:;
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 0 */
label_80616040:;
    cpu->gpr[4] = cpu->gpr[0] | 0x00000010u;   /* ori r4, r0, 0x0010 */
label_80616044:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)0, cpu->gpr[4]);   /* stw r4,0(r31) */
label_80616048:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806160D8;   /* 12, 2, 0x806160D8 */
label_8061604C:;
    cpu->gpr[0] = cpu->gpr[30] + 4294967288u;   /* addi r0,r30,-8 */
label_80616050:;
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[31] + (u32)(s32)31);   /* lbz r3,31(r31) */
label_80616054:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_80616058:;
    cpu->gpr[0] = cpu->gpr[3] | 0x00000001u;   /* ori r0, r3, 0x0001 */
label_8061605C:;
    mem_write8(cpu, cpu->gpr[31] + (u32)(s32)31, (u8)cpu->gpr[0]);   /* stb r0,31(r31) */
label_80616060:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80616074;   /* 12, 1, 0x80616074 */
label_80616064:;
    cpu->gpr[0] = 5u;   /* li r0,5 */
label_80616068:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 5u);
      cpu->gpr[4] = (cpu->gpr[4] & 0xFFFFFF1Fu) | (rot & 0x000000E0u); }   /* rlwimi r4, r0, 5, 24, 26 */
label_8061606C:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)0, cpu->gpr[4]);   /* stw r4,0(r31) */
label_80616070:;
    goto label_80616080;   /* b 0x80616080 */
label_80616074:;
    cpu->gpr[0] = 6u;   /* li r0,6 */
label_80616078:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 5u);
      cpu->gpr[4] = (cpu->gpr[4] & 0xFFFFFF1Fu) | (rot & 0x000000E0u); }   /* rlwimi r4, r0, 5, 24, 26 */
label_8061607C:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)0, cpu->gpr[4]);   /* stw r4,0(r31) */
label_80616080:;
    { u32 val_a = (u32)(cpu->gpr[28]); u32 val_b = (u32)(cpu->gpr[29]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r28, r29 */
label_80616084:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80616094;   /* 4, 1, 0x80616094 */
label_80616088:;
    cpu->gpr[0] = cpu->gpr[28] ? (u32)__builtin_clz(cpu->gpr[28]) : 32u;   /* cntlzw r0, r28 */
label_8061608C:;
    { u64 res = (u64)(u32)31u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[3] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r3, r0, 31 */
label_80616090:;
    goto label_8061609C;   /* b 0x8061609C */
label_80616094:;
    cpu->gpr[0] = cpu->gpr[29] ? (u32)__builtin_clz(cpu->gpr[29]) : 32u;   /* cntlzw r0, r29 */
label_80616098:;
    { u64 res = (u64)(u32)31u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[3] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r3, r0, 31 */
label_8061609C:;
    cpu->gpr[0] = 0x43300000u;   /* lis r0,17200 */
label_806160A0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
label_806160A4:;
    ppc_fp_available_inline(cpu, 0x806160A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)496);   /* lfd f2,496(r2) */
label_806160A8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[3]);   /* stw r3,12(r1) */
label_806160AC:;
    ppc_fp_available_inline(cpu, 0x806160AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)488);   /* lfs f0,488(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_806160B0:;
    ppc_fp_available_inline(cpu, 0x806160B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lfd f1,8(r1) */
label_806160B4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r0,4(r31) */
label_806160B8:;
    ppc_fsubs(cpu, 1u, 1u, 2u);   /* fsubs f1, f1, f2 */
label_806160BC:;
    ppc_fmuls(cpu, 0u, 0u, 1u);   /* fmuls f0, f0, f1 */
label_806160C0:;
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[0], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f0 */
label_806160C4:;
    ppc_fp_available_inline(cpu, 0x806160C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->fpr[0]);   /* stfd f0,16(r1) */
label_806160C8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r3,20(r1) */
label_806160CC:;
    { u32 rot = tls_rotl32(cpu->gpr[3], 8u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xFFFF00FFu) | (rot & 0x0000FF00u); }   /* rlwimi r0, r3, 8, 16, 23 */
label_806160D0:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r31) */
label_806160D4:;
    goto label_806160E4;   /* b 0x806160E4 */
label_806160D8:;
    cpu->gpr[0] = 4u;   /* li r0,4 */
label_806160DC:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 5u);
      cpu->gpr[4] = (cpu->gpr[4] & 0xFFFFFF1Fu) | (rot & 0x000000E0u); }   /* rlwimi r4, r0, 5, 24, 26 */
label_806160E0:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)0, cpu->gpr[4]);   /* stw r4,0(r31) */
label_806160E4:;
    cpu->gpr[5] = cpu->gpr[30] & 0x0000000Fu;   /* rlwinm r5,r30,0,28,31 */
label_806160E8:;
    cpu->gpr[0] = cpu->gpr[28] + 4294967295u;   /* addi r0,r28,-1 */
label_806160EC:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)8);   /* lwz r4,8(r31) */
label_806160F0:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 0u);
      cpu->gpr[4] = (cpu->gpr[4] & 0xFFFFFC00u) | (rot & 0x000003FFu); }   /* rlwimi r4, r0, 0, 22, 31 */
label_806160F4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)12);   /* lwz r0,12(r31) */
label_806160F8:;
    cpu->gpr[3] = cpu->gpr[29] + 4294967295u;   /* addi r3,r29,-1 */
label_806160FC:;
    { u32 rot = tls_rotl32(cpu->gpr[27], 27u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xFF000000u) | (rot & 0x00FFFFFFu); }   /* rlwimi r0, r27, 27, 8, 31 */
label_80616100:;
    { u32 val_a = (u32)(cpu->gpr[5]); u32 val_b = (u32)(14u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r5, 0x000E */
label_80616104:;
    { u32 rot = tls_rotl32(cpu->gpr[3], 10u);
      cpu->gpr[4] = (cpu->gpr[4] & 0xFFF003FFu) | (rot & 0x000FFC00u); }   /* rlwimi r4, r3, 10, 12, 21 */
label_80616108:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)20, cpu->gpr[30]);   /* stw r30,20(r31) */
label_8061610C:;
    { u32 rot = tls_rotl32(cpu->gpr[30], 20u);
      cpu->gpr[4] = (cpu->gpr[4] & 0xFF0FFFFFu) | (rot & 0x00F00000u); }   /* rlwimi r4, r30, 20, 8, 11 */
label_80616110:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)8, cpu->gpr[4]);   /* stw r4,8(r31) */
label_80616114:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r31) */
label_80616118:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80616198;   /* 12, 1, 0x80616198 */
label_8061611C:;
    cpu->gpr[3] = 0x807B0000u;   /* lis r3,-32645 */
label_80616120:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[5], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r5, 2, 0, 29 */
label_80616124:;
    cpu->gpr[3] = cpu->gpr[3] + 3456u;   /* addi r3,r3,3456 */
label_80616128:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lwzx r3, r3, r0 */
label_8061612C:;
    cpu->ctr = cpu->gpr[3];   /* mtctr r3 */
label_80616130:;
    return cpu->ctr & ~3u;   /* bctr: the target is DATA-DEPENDENT - the chassis dispatches it, and lr is untouched (no link) */
label_80616198:;
    cpu->gpr[0] = 2u;   /* li r0,2 */
label_8061619C:;
    mem_write8(cpu, cpu->gpr[31] + (u32)(s32)30, (u8)cpu->gpr[0]);   /* stb r0,30(r31) */
label_806161A0:;
    cpu->gpr[6] = 2u;   /* li r6,2 */
label_806161A4:;
    cpu->gpr[7] = 2u;   /* li r7,2 */
label_806161A8:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_806161AC:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[31] + (u32)(s32)31);   /* lbz r0,31(r31) */
label_806161B0:;
    { u32 sh = cpu->gpr[6] & 63u; cpu->gpr[3] = (sh > 31u) ? 0u : (cpu->gpr[5] << sh); }   /* slw r3, r5, r6 */
label_806161B4:;
    cpu->gpr[11] = cpu->gpr[1] + 64u;   /* addi r11,r1,64 */
label_806161B8:;
    cpu->gpr[4] = cpu->gpr[28] + cpu->gpr[3];   /* add r4, r28, r3 */
label_806161BC:;
    cpu->gpr[0] = cpu->gpr[0] | 0x00000002u;   /* ori r0, r0, 0x0002 */
label_806161C0:;
    { u32 sh = cpu->gpr[7] & 63u; cpu->gpr[3] = (sh > 31u) ? 0u : (cpu->gpr[5] << sh); }   /* slw r3, r5, r7 */
label_806161C4:;
    mem_write8(cpu, cpu->gpr[31] + (u32)(s32)31, (u8)cpu->gpr[0]);   /* stb r0,31(r31) */
label_806161C8:;
    cpu->gpr[4] = cpu->gpr[4] + 4294967295u;   /* addi r4,r4,-1 */
label_806161CC:;
    cpu->gpr[3] = cpu->gpr[29] + cpu->gpr[3];   /* add r3, r29, r3 */
label_806161D0:;
    { u32 sh = cpu->gpr[6] & 63u; u32 value = cpu->gpr[4]; bool ca = false;
      if (sh > 31u) { cpu->gpr[4] = (value & 0x80000000u) ? 0xFFFFFFFFu : 0u; ca = (value & 0x80000000u) != 0; }
      else { cpu->gpr[4] = (u32)((s32)value >> sh); ca = sh == 0u ? false : ((value & 0x80000000u) && ((value << (32u - sh)) != 0)); }
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }   /* sraw r4, r4, r6 */
label_806161D4:;
    cpu->gpr[0] = cpu->gpr[3] + 4294967295u;   /* addi r0,r3,-1 */
label_806161D8:;
    { u32 sh = cpu->gpr[7] & 63u; u32 value = cpu->gpr[0]; bool ca = false;
      if (sh > 31u) { cpu->gpr[0] = (value & 0x80000000u) ? 0xFFFFFFFFu : 0u; ca = (value & 0x80000000u) != 0; }
      else { cpu->gpr[0] = (u32)((s32)value >> sh); ca = sh == 0u ? false : ((value & 0x80000000u) && ((value << (32u - sh)) != 0)); }
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }   /* sraw r0, r0, r7 */
label_806161DC:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[4] * (s32)cpu->gpr[0]);   /* mullw r0, r4, r0 */
label_806161E0:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00007FFFu;   /* rlwinm r0,r0,0,17,31 */
label_806161E4:;
    mem_write16(cpu, cpu->gpr[31] + (u32)(s32)28, (u16)cpu->gpr[0]);   /* sth r0,28(r31) */
label_806161E8:;
    cpu->lr = 0x806161ECu;   /* continuation of the call at 806161E8 */
    return 0x80695EECu;
}

u32 tls_native_fn_806161EC(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r0,68(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 64u;   /* addi r1,r1,64 */
    return cpu->lr;   /* blr */
}
