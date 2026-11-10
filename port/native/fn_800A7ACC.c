/* Port of fn_800A7ACC (0x800A7ACC, game_window.c) - 21 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800A7ACC  tls_native_fn_800A7ACC  pc  none  dyn   # piece 0 (indirect exit: the body returns the target it computes)
// PORT-ROW: 0x800A7C70  tls_native_fn_800A7C70  pc  none  0x805F98D0	0x800A7CA0   # piece 1
// PORT-ROW: 0x800A7CA0  tls_native_fn_800A7CA0  pc  none  0x805F93C0	0x800A7CB0   # piece 2
// PORT-ROW: 0x800A7CB0  tls_native_fn_800A7CB0  pc  none  yield:0x800A73A4,selfdc   # piece 3 (returns cpu->lr)
// PORT-ROW: 0x800A7D88  tls_native_fn_800A7D88  pc  none  0x805F89F0	0x800A7D98   # piece 4
// PORT-ROW: 0x800A7D98  tls_native_fn_800A7D98  pc  none   # piece 5 (returns cpu->lr)
// PORT-ROW: 0x800A7DE8  tls_native_fn_800A7DE8  pc  none  0x805F89F0	0x800A7DF8   # piece 6
// PORT-ROW: 0x800A7DF8  tls_native_fn_800A7DF8  pc  none   # piece 7 (returns cpu->lr)
// PORT-ROW: 0x800A7E48  tls_native_fn_800A7E48  pc  none  0x805F89F0	0x800A7E58   # piece 8
// PORT-ROW: 0x800A7E58  tls_native_fn_800A7E58  pc  none  0x805F93C0	0x800A7E9C   # piece 9
// PORT-ROW: 0x800A7E9C  tls_native_fn_800A7E9C  pc  none  0x805F93C0	0x800A7EAC   # piece 10
// PORT-ROW: 0x800A7EAC  tls_native_fn_800A7EAC  pc  none  0x805F8E70	0x800A7F1C   # piece 11
// PORT-ROW: 0x800A7F1C  tls_native_fn_800A7F1C  pc  none  0x805F89F0	0x800A7F2C   # piece 12
// PORT-ROW: 0x800A7F2C  tls_native_fn_800A7F2C  pc  none  0x805F8E70	0x800A7F78   # piece 13
// PORT-ROW: 0x800A7F78  tls_native_fn_800A7F78  pc  none  0x805F89F0	0x800A7F88   # piece 14
// PORT-ROW: 0x800A7F88  tls_native_fn_800A7F88  pc  none  0x805F89F0	0x800A7FCC   # piece 15
// PORT-ROW: 0x800A7FCC  tls_native_fn_800A7FCC  pc  none   # piece 16 (returns cpu->lr)
// PORT-ROW: 0x800A80B8  tls_native_fn_800A80B8  pc  none  dyn   # piece 17 (indirect exit: the body returns the target it computes)
// PORT-ROW: 0x800A812C  tls_native_fn_800A812C  pc  none  dyn   # piece 18 (indirect exit: the body returns the target it computes)
// PORT-ROW: 0x800A81C0  tls_native_fn_800A81C0  pc  none  dyn   # piece 19 (indirect exit: the body returns the target it computes)
// PORT-ROW: 0x800A81D0  tls_native_fn_800A81D0  pc  none  ret:948   # piece 20 (returns the caller's lr from r1+948 - 4 columns?)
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

u32 tls_native_fn_800A7ACC(CPUState* cpu) {
    goto label_800A7ACC;   /* the region is a graph: enter at the row's pc */
label_800A7ACC:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-944; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -944(r1) */
label_800A7AD0:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800A7AD4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)948, cpu->gpr[0]);   /* stw r0,948(r1) */
label_800A7AD8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)940, cpu->gpr[31]);   /* stw r31,940(r1) */
label_800A7ADC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)936, cpu->gpr[30]);   /* stw r30,936(r1) */
label_800A7AE0:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_800A7AE4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)932, cpu->gpr[29]);   /* stw r29,932(r1) */
label_800A7AE8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)928, cpu->gpr[28]);   /* stw r28,928(r1) */
label_800A7AEC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r0,4(r3) */
label_800A7AF0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800A7AF4:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x800A81D8u;   /* 12, 2, 0x800A81D8 */
label_800A7AF8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)56);   /* lwz r0,56(r3) */
label_800A7AFC:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)100);   /* lwz r5,100(r3) */
label_800A7B00:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800A7B04:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800A7B10;   /* 4, 0, 0x800A7B10 */
label_800A7B08:;
    cpu->gpr[31] = 0u;   /* li r31,0 */
label_800A7B0C:;
    goto label_800A7B1C;   /* b 0x800A7B1C */
label_800A7B10:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 48);   /* mulli r0, r0, 48 */
label_800A7B14:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)60);   /* lwz r4,60(r5) */
label_800A7B18:;
    cpu->gpr[31] = cpu->gpr[4] + cpu->gpr[0];   /* add r31, r4, r0 */
label_800A7B1C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)60);   /* lwz r0,60(r3) */
label_800A7B20:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800A7B24:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800A7B30;   /* 4, 0, 0x800A7B30 */
label_800A7B28:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800A7B2C:;
    goto label_800A7B3C;   /* b 0x800A7B3C */
label_800A7B30:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 48);   /* mulli r0, r0, 48 */
label_800A7B34:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)60);   /* lwz r4,60(r5) */
label_800A7B38:;
    cpu->gpr[0] = cpu->gpr[4] + cpu->gpr[0];   /* add r0, r4, r0 */
label_800A7B3C:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 0 */
label_800A7B40:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x800A81D8u;   /* 12, 2, 0x800A81D8 */
label_800A7B44:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800A7B48:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A7B50;   /* 4, 2, 0x800A7B50 */
label_800A7B4C:;
    return 0x800A81D8u;   /* b 0x800A81D8 */
label_800A7B50:;
    ppc_fp_available_inline(cpu, 0x800A7B50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30924);   /* lfs f7,-30924(r2) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_800A7B54:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800A7B58:;
    ppc_fp_available_inline(cpu, 0x800A7B58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)20);   /* lfs f0,20(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800A7B5C:;
    ppc_fp_available_inline(cpu, 0x800A7B5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[7], cpu->fpr[0], false);   /* fcmpu cr0, f7, f0 */
label_800A7B60:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A7B80;   /* 4, 2, 0x800A7B80 */
label_800A7B64:;
    ppc_fp_available_inline(cpu, 0x800A7B64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)24);   /* lfs f0,24(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800A7B68:;
    ppc_fp_available_inline(cpu, 0x800A7B68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[7], cpu->fpr[0], false);   /* fcmpu cr0, f7, f0 */
label_800A7B6C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A7B80;   /* 4, 2, 0x800A7B80 */
label_800A7B70:;
    ppc_fp_available_inline(cpu, 0x800A7B70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)28);   /* lfs f0,28(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800A7B74:;
    ppc_fp_available_inline(cpu, 0x800A7B74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[7], cpu->fpr[0], false);   /* fcmpu cr0, f7, f0 */
label_800A7B78:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A7B80;   /* 4, 2, 0x800A7B80 */
label_800A7B7C:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800A7B80:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800A7B84:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A7B9C;   /* 12, 2, 0x800A7B9C */
label_800A7B88:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r12,0(r30) */
label_800A7B8C:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_800A7B90:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[12] + (u32)(s32)12);   /* lwz r12,12(r12) */
label_800A7B94:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_800A7B98:;
    cpu->lr = 0x800A7B9Cu;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_800A7B9C:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r12,0(r30) */
label_800A7BA0:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_800A7BA4:;
    ppc_fp_available_inline(cpu, 0x800A7BA4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)44);   /* lfs f0,44(r31) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800A7BA8:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[12] + (u32)(s32)52);   /* lwz r12,52(r12) */
label_800A7BAC:;
    ppc_fp_available_inline(cpu, 0x800A7BAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)28);   /* lfs f7,28(r31) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_800A7BB0:;
    ppc_fp_available_inline(cpu, 0x800A7BB0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)12);   /* lfs f8,12(r31) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
label_800A7BB4:;
    ppc_fp_available_inline(cpu, 0x800A7BB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)92, (f32)cpu->fpr[8]);   /* stfs f8,92(r1) */
label_800A7BB8:;
    ppc_fp_available_inline(cpu, 0x800A7BB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)96, (f32)cpu->fpr[7]);   /* stfs f7,96(r1) */
label_800A7BBC:;
    ppc_fp_available_inline(cpu, 0x800A7BBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)100, (f32)cpu->fpr[0]);   /* stfs f0,100(r1) */
label_800A7BC0:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_800A7BC4:;
    cpu->lr = 0x800A7BC8u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
}

u32 tls_native_fn_800A7C70(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x800A7C70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30924);   /* lfs f0,-30924(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[28] = cpu->gpr[1] + 68u;   /* addi r28,r1,68 */
    ppc_fp_available_inline(cpu, 0x800A7C78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)80, (f32)cpu->fpr[0]);   /* stfs f0,80(r1) */
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
    ppc_fp_available_inline(cpu, 0x800A7C84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)84, (f32)cpu->fpr[0]);   /* stfs f0,84(r1) */
    ppc_fp_available_inline(cpu, 0x800A7C88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)88, (f32)cpu->fpr[0]);   /* stfs f0,88(r1) */
    ppc_fp_available_inline(cpu, 0x800A7C8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)20, false, 0u, false, 0x800A7C8Cu);   /* psq_l f1, 20(r30), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A7C90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)28);   /* lfs f2,28(r30) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x800A7C94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)76, (f32)cpu->fpr[2]);   /* stfs f2,76(r1) */
    ppc_fp_available_inline(cpu, 0x800A7C98);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x800A7C98u);   /* psq_st f1, 0(r28), 0, 0 */
    cpu->lr = 0x800A7CA0u;
    return 0x805F98D0u;
}

u32 tls_native_fn_800A7CA0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
    cpu->lr = 0x800A7CB0u;
    return 0x805F93C0u;
}

u32 tls_native_fn_800A7CB0(CPUState* cpu) {
    goto label_800A7CB0;   /* the region is a graph: enter at the row's pc */
label_800A7CB0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_800A7CB4:;
    cpu->gpr[3] = cpu->gpr[1] + 80u;   /* addi r3,r1,80 */
label_800A7CB8:;
    cpu->lr = 0x800A7CBCu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800A73A4u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x800A73A4u, &tls_cyc);   /* in-block call 0x800A73A4 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x800A7CBCu))
        return 0x800A7CBCu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_800A7CBC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x800A7CBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lfs f7,84(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_800A7CC0:;
    ppc_fp_available_inline(cpu, 0x800A7CC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)72);   /* lfs f0,72(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800A7CC4:;
    ppc_fp_available_inline(cpu, 0x800A7CC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[7], cpu->fpr[0], true);   /* fcmpo cr0, f7, f0 */
label_800A7CC8:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800A7CD0;   /* 4, 0, 0x800A7CD0 */
label_800A7CCC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x800A7CCC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)84, (f32)cpu->fpr[0]);   /* stfs f0,84(r1) */
label_800A7CD0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x800A7CD0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lfs f7,84(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_800A7CD4:;
    ppc_fp_available_inline(cpu, 0x800A7CD4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)84);   /* lfs f0,84(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800A7CD8:;
    ppc_fp_available_inline(cpu, 0x800A7CD8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[7], cpu->fpr[0], true);   /* fcmpo cr0, f7, f0 */
label_800A7CDC:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800A7CE4;   /* 4, 1, 0x800A7CE4 */
label_800A7CE0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x800A7CE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)84, (f32)cpu->fpr[0]);   /* stfs f0,84(r1) */
label_800A7CE4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x800A7CE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)88);   /* lfs f7,88(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_800A7CE8:;
    ppc_fp_available_inline(cpu, 0x800A7CE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)76);   /* lfs f0,76(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800A7CEC:;
    ppc_fp_available_inline(cpu, 0x800A7CEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[7], cpu->fpr[0], true);   /* fcmpo cr0, f7, f0 */
label_800A7CF0:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800A7CF8;   /* 4, 0, 0x800A7CF8 */
label_800A7CF4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x800A7CF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)88, (f32)cpu->fpr[0]);   /* stfs f0,88(r1) */
label_800A7CF8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x800A7CF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)88);   /* lfs f7,88(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_800A7CFC:;
    ppc_fp_available_inline(cpu, 0x800A7CFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)88);   /* lfs f0,88(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800A7D00:;
    ppc_fp_available_inline(cpu, 0x800A7D00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[7], cpu->fpr[0], true);   /* fcmpo cr0, f7, f0 */
label_800A7D04:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800A7D0C;   /* 4, 1, 0x800A7D0C */
label_800A7D08:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x800A7D08);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)88, (f32)cpu->fpr[0]);   /* stfs f0,88(r1) */
label_800A7D0C:;
    cpu->downcount -= 28u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x800A7D0C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30924);   /* lfs f2,-30924(r2) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800A7D10:;
    cpu->gpr[3] = cpu->gpr[1] + 44u;   /* addi r3,r1,44 */
label_800A7D14:;
    ppc_fp_available_inline(cpu, 0x800A7D14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30920);   /* lfs f0,-30920(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800A7D18:;
    cpu->gpr[28] = cpu->gpr[1] + 656u;   /* addi r28,r1,656 */
label_800A7D1C:;
    ppc_fp_available_inline(cpu, 0x800A7D1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[0]);   /* stfs f0,44(r1) */
label_800A7D20:;
    ppc_fp_available_inline(cpu, 0x800A7D20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[2]);   /* stfs f2,48(r1) */
label_800A7D24:;
    ppc_fp_available_inline(cpu, 0x800A7D24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800A7D24u);   /* psq_l f1, 0(r3), 0, 0 */
label_800A7D28:;
    ppc_fp_available_inline(cpu, 0x800A7D28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)20, false, 0u, false, 0x800A7D28u);   /* psq_st f1, 20(r30), 0, 0 */
label_800A7D2C:;
    ppc_fp_available_inline(cpu, 0x800A7D2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[30] + (u32)(s32)28, (f32)cpu->fpr[2]);   /* stfs f2,28(r30) */
label_800A7D30:;
    ppc_fp_available_inline(cpu, 0x800A7D30);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)88);   /* lfs f1,88(r1) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800A7D34:;
    ppc_fp_available_inline(cpu, 0x800A7D34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)56, (f32)cpu->fpr[0]);   /* stfs f0,56(r1) */
label_800A7D38:;
    ppc_fp_available_inline(cpu, 0x800A7D38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[2], cpu->fpr[1], false);   /* fcmpu cr0, f2, f1 */
label_800A7D3C:;
    ppc_fp_available_inline(cpu, 0x800A7D3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)12, (f32)cpu->fpr[2]);   /* stfs f2,12(r1) */
label_800A7D40:;
    ppc_fp_available_inline(cpu, 0x800A7D40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[2]);   /* stfs f2,28(r1) */
label_800A7D44:;
    ppc_fp_available_inline(cpu, 0x800A7D44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[2]);   /* stfs f2,52(r1) */
label_800A7D48:;
    ppc_fp_available_inline(cpu, 0x800A7D48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)700, (f32)cpu->fpr[2]);   /* stfs f2,700(r1) */
label_800A7D4C:;
    ppc_fp_available_inline(cpu, 0x800A7D4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)692, (f32)cpu->fpr[2]);   /* stfs f2,692(r1) */
label_800A7D50:;
    ppc_fp_available_inline(cpu, 0x800A7D50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)688, (f32)cpu->fpr[2]);   /* stfs f2,688(r1) */
label_800A7D54:;
    ppc_fp_available_inline(cpu, 0x800A7D54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)684, (f32)cpu->fpr[2]);   /* stfs f2,684(r1) */
label_800A7D58:;
    ppc_fp_available_inline(cpu, 0x800A7D58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)680, (f32)cpu->fpr[2]);   /* stfs f2,680(r1) */
label_800A7D5C:;
    ppc_fp_available_inline(cpu, 0x800A7D5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)672, (f32)cpu->fpr[2]);   /* stfs f2,672(r1) */
label_800A7D60:;
    ppc_fp_available_inline(cpu, 0x800A7D60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)668, (f32)cpu->fpr[2]);   /* stfs f2,668(r1) */
label_800A7D64:;
    ppc_fp_available_inline(cpu, 0x800A7D64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)664, (f32)cpu->fpr[2]);   /* stfs f2,664(r1) */
label_800A7D68:;
    ppc_fp_available_inline(cpu, 0x800A7D68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)660, (f32)cpu->fpr[2]);   /* stfs f2,660(r1) */
label_800A7D6C:;
    ppc_fp_available_inline(cpu, 0x800A7D6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)696, (f32)cpu->fpr[0]);   /* stfs f0,696(r1) */
label_800A7D70:;
    ppc_fp_available_inline(cpu, 0x800A7D70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)676, (f32)cpu->fpr[0]);   /* stfs f0,676(r1) */
label_800A7D74:;
    ppc_fp_available_inline(cpu, 0x800A7D74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)656, (f32)cpu->fpr[0]);   /* stfs f0,656(r1) */
label_800A7D78:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A7DCC;   /* 12, 2, 0x800A7DCC */
label_800A7D7C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 368u;   /* addi r3,r1,368 */
label_800A7D80:;
    cpu->gpr[4] = 122u;   /* li r4,122 */
label_800A7D84:;
    cpu->lr = 0x800A7D88u;   /* continuation of the call at 800A7D84 */
    return 0x805F8E70u;
label_800A7DCC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x800A7DCC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30924);   /* lfs f0,-30924(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800A7DD0:;
    ppc_fp_available_inline(cpu, 0x800A7DD0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lfs f1,84(r1) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800A7DD4:;
    ppc_fp_available_inline(cpu, 0x800A7DD4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[1], false);   /* fcmpu cr0, f0, f1 */
label_800A7DD8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A7E2C;   /* 12, 2, 0x800A7E2C */
label_800A7DDC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 464u;   /* addi r3,r1,464 */
label_800A7DE0:;
    cpu->gpr[4] = 121u;   /* li r4,121 */
label_800A7DE4:;
    cpu->lr = 0x800A7DE8u;   /* continuation of the call at 800A7DE4 */
    return 0x805F8E70u;
label_800A7E2C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x800A7E2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30924);   /* lfs f0,-30924(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800A7E30:;
    ppc_fp_available_inline(cpu, 0x800A7E30);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)80);   /* lfs f1,80(r1) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800A7E34:;
    ppc_fp_available_inline(cpu, 0x800A7E34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[1], false);   /* fcmpu cr0, f0, f1 */
label_800A7E38:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A7E8C;   /* 12, 2, 0x800A7E8C */
label_800A7E3C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 560u;   /* addi r3,r1,560 */
label_800A7E40:;
    cpu->gpr[4] = 120u;   /* li r4,120 */
label_800A7E44:;
    cpu->lr = 0x800A7E48u;   /* continuation of the call at 800A7E44 */
    return 0x805F8E70u;
label_800A7E8C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[30] + 20u;   /* addi r4,r30,20 */
label_800A7E90:;
    cpu->gpr[3] = cpu->gpr[1] + 656u;   /* addi r3,r1,656 */
label_800A7E94:;
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
label_800A7E98:;
    cpu->lr = 0x800A7E9Cu;   /* continuation of the call at 800A7E98 */
    return 0x805F93C0u;
}

u32 tls_native_fn_800A7D88(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->gpr[4] = cpu->gpr[1] + 368u;   /* addi r4,r1,368 */
    cpu->gpr[5] = cpu->gpr[1] + 320u;   /* addi r5,r1,320 */
    cpu->lr = 0x800A7D98u;
    return 0x805F89F0u;
}

u32 tls_native_fn_800A7D98(CPUState* cpu) {
    goto label_800A7D98;   /* the region is a graph: enter at the row's pc */
label_800A7D98:;
    cpu->gpr[3] = cpu->gpr[1] + 320u;   /* addi r3,r1,320 */
label_800A7D9C:;
    ppc_fp_available_inline(cpu, 0x800A7D9C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800A7D9Cu);   /* psq_l f1, 0(r3), 0, 0 */
label_800A7DA0:;
    ppc_fp_available_inline(cpu, 0x800A7DA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x800A7DA0u);   /* psq_l f2, 8(r3), 0, 0 */
label_800A7DA4:;
    ppc_fp_available_inline(cpu, 0x800A7DA4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x800A7DA4u);   /* psq_l f3, 16(r3), 0, 0 */
label_800A7DA8:;
    ppc_fp_available_inline(cpu, 0x800A7DA8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x800A7DA8u);   /* psq_l f4, 24(r3), 0, 0 */
label_800A7DAC:;
    ppc_fp_available_inline(cpu, 0x800A7DAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x800A7DACu);   /* psq_l f5, 32(r3), 0, 0 */
label_800A7DB0:;
    ppc_fp_available_inline(cpu, 0x800A7DB0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x800A7DB0u);   /* psq_l f6, 40(r3), 0, 0 */
label_800A7DB4:;
    ppc_fp_available_inline(cpu, 0x800A7DB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x800A7DB4u);   /* psq_st f1, 0(r28), 0, 0 */
label_800A7DB8:;
    ppc_fp_available_inline(cpu, 0x800A7DB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[28] + (u32)(s32)8, false, 0u, false, 0x800A7DB8u);   /* psq_st f2, 8(r28), 0, 0 */
label_800A7DBC:;
    ppc_fp_available_inline(cpu, 0x800A7DBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[28] + (u32)(s32)16, false, 0u, false, 0x800A7DBCu);   /* psq_st f3, 16(r28), 0, 0 */
label_800A7DC0:;
    ppc_fp_available_inline(cpu, 0x800A7DC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[28] + (u32)(s32)24, false, 0u, false, 0x800A7DC0u);   /* psq_st f4, 24(r28), 0, 0 */
label_800A7DC4:;
    ppc_fp_available_inline(cpu, 0x800A7DC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[28] + (u32)(s32)32, false, 0u, false, 0x800A7DC4u);   /* psq_st f5, 32(r28), 0, 0 */
label_800A7DC8:;
    ppc_fp_available_inline(cpu, 0x800A7DC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[28] + (u32)(s32)40, false, 0u, false, 0x800A7DC8u);   /* psq_st f6, 40(r28), 0, 0 */
label_800A7DCC:;
    ppc_fp_available_inline(cpu, 0x800A7DCC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30924);   /* lfs f0,-30924(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800A7DD0:;
    ppc_fp_available_inline(cpu, 0x800A7DD0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lfs f1,84(r1) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800A7DD4:;
    ppc_fp_available_inline(cpu, 0x800A7DD4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[1], false);   /* fcmpu cr0, f0, f1 */
label_800A7DD8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A7E2C;   /* 12, 2, 0x800A7E2C */
label_800A7DDC:;
    cpu->gpr[3] = cpu->gpr[1] + 464u;   /* addi r3,r1,464 */
label_800A7DE0:;
    cpu->gpr[4] = 121u;   /* li r4,121 */
label_800A7DE4:;
    cpu->lr = 0x800A7DE8u;   /* continuation of the call at 800A7DE4 */
    return 0x805F8E70u;
label_800A7E2C:;
    ppc_fp_available_inline(cpu, 0x800A7E2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30924);   /* lfs f0,-30924(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800A7E30:;
    ppc_fp_available_inline(cpu, 0x800A7E30);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)80);   /* lfs f1,80(r1) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800A7E34:;
    ppc_fp_available_inline(cpu, 0x800A7E34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[1], false);   /* fcmpu cr0, f0, f1 */
label_800A7E38:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A7E8C;   /* 12, 2, 0x800A7E8C */
label_800A7E3C:;
    cpu->gpr[3] = cpu->gpr[1] + 560u;   /* addi r3,r1,560 */
label_800A7E40:;
    cpu->gpr[4] = 120u;   /* li r4,120 */
label_800A7E44:;
    cpu->lr = 0x800A7E48u;   /* continuation of the call at 800A7E44 */
    return 0x805F8E70u;
label_800A7E8C:;
    cpu->gpr[4] = cpu->gpr[30] + 20u;   /* addi r4,r30,20 */
label_800A7E90:;
    cpu->gpr[3] = cpu->gpr[1] + 656u;   /* addi r3,r1,656 */
label_800A7E94:;
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
label_800A7E98:;
    cpu->lr = 0x800A7E9Cu;   /* continuation of the call at 800A7E98 */
    return 0x805F93C0u;
}

u32 tls_native_fn_800A7DE8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->gpr[4] = cpu->gpr[1] + 464u;   /* addi r4,r1,464 */
    cpu->gpr[5] = cpu->gpr[1] + 416u;   /* addi r5,r1,416 */
    cpu->lr = 0x800A7DF8u;
    return 0x805F89F0u;
}

u32 tls_native_fn_800A7DF8(CPUState* cpu) {
    goto label_800A7DF8;   /* the region is a graph: enter at the row's pc */
label_800A7DF8:;
    cpu->gpr[3] = cpu->gpr[1] + 416u;   /* addi r3,r1,416 */
label_800A7DFC:;
    ppc_fp_available_inline(cpu, 0x800A7DFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800A7DFCu);   /* psq_l f1, 0(r3), 0, 0 */
label_800A7E00:;
    ppc_fp_available_inline(cpu, 0x800A7E00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x800A7E00u);   /* psq_l f2, 8(r3), 0, 0 */
label_800A7E04:;
    ppc_fp_available_inline(cpu, 0x800A7E04);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x800A7E04u);   /* psq_l f3, 16(r3), 0, 0 */
label_800A7E08:;
    ppc_fp_available_inline(cpu, 0x800A7E08);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x800A7E08u);   /* psq_l f4, 24(r3), 0, 0 */
label_800A7E0C:;
    ppc_fp_available_inline(cpu, 0x800A7E0C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x800A7E0Cu);   /* psq_l f5, 32(r3), 0, 0 */
label_800A7E10:;
    ppc_fp_available_inline(cpu, 0x800A7E10);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x800A7E10u);   /* psq_l f6, 40(r3), 0, 0 */
label_800A7E14:;
    ppc_fp_available_inline(cpu, 0x800A7E14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x800A7E14u);   /* psq_st f1, 0(r28), 0, 0 */
label_800A7E18:;
    ppc_fp_available_inline(cpu, 0x800A7E18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[28] + (u32)(s32)8, false, 0u, false, 0x800A7E18u);   /* psq_st f2, 8(r28), 0, 0 */
label_800A7E1C:;
    ppc_fp_available_inline(cpu, 0x800A7E1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[28] + (u32)(s32)16, false, 0u, false, 0x800A7E1Cu);   /* psq_st f3, 16(r28), 0, 0 */
label_800A7E20:;
    ppc_fp_available_inline(cpu, 0x800A7E20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[28] + (u32)(s32)24, false, 0u, false, 0x800A7E20u);   /* psq_st f4, 24(r28), 0, 0 */
label_800A7E24:;
    ppc_fp_available_inline(cpu, 0x800A7E24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[28] + (u32)(s32)32, false, 0u, false, 0x800A7E24u);   /* psq_st f5, 32(r28), 0, 0 */
label_800A7E28:;
    ppc_fp_available_inline(cpu, 0x800A7E28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[28] + (u32)(s32)40, false, 0u, false, 0x800A7E28u);   /* psq_st f6, 40(r28), 0, 0 */
label_800A7E2C:;
    ppc_fp_available_inline(cpu, 0x800A7E2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30924);   /* lfs f0,-30924(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800A7E30:;
    ppc_fp_available_inline(cpu, 0x800A7E30);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)80);   /* lfs f1,80(r1) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800A7E34:;
    ppc_fp_available_inline(cpu, 0x800A7E34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[1], false);   /* fcmpu cr0, f0, f1 */
label_800A7E38:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A7E8C;   /* 12, 2, 0x800A7E8C */
label_800A7E3C:;
    cpu->gpr[3] = cpu->gpr[1] + 560u;   /* addi r3,r1,560 */
label_800A7E40:;
    cpu->gpr[4] = 120u;   /* li r4,120 */
label_800A7E44:;
    cpu->lr = 0x800A7E48u;   /* continuation of the call at 800A7E44 */
    return 0x805F8E70u;
label_800A7E8C:;
    cpu->gpr[4] = cpu->gpr[30] + 20u;   /* addi r4,r30,20 */
label_800A7E90:;
    cpu->gpr[3] = cpu->gpr[1] + 656u;   /* addi r3,r1,656 */
label_800A7E94:;
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
label_800A7E98:;
    cpu->lr = 0x800A7E9Cu;   /* continuation of the call at 800A7E98 */
    return 0x805F93C0u;
}

u32 tls_native_fn_800A7E48(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->gpr[4] = cpu->gpr[1] + 560u;   /* addi r4,r1,560 */
    cpu->gpr[5] = cpu->gpr[1] + 512u;   /* addi r5,r1,512 */
    cpu->lr = 0x800A7E58u;
    return 0x805F89F0u;
}

u32 tls_native_fn_800A7E58(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 512u;   /* addi r3,r1,512 */
    ppc_fp_available_inline(cpu, 0x800A7E5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800A7E5Cu);   /* psq_l f1, 0(r3), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A7E60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x800A7E60u);   /* psq_l f2, 8(r3), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A7E64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x800A7E64u);   /* psq_l f3, 16(r3), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A7E68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x800A7E68u);   /* psq_l f4, 24(r3), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A7E6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x800A7E6Cu);   /* psq_l f5, 32(r3), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A7E70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x800A7E70u);   /* psq_l f6, 40(r3), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A7E74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x800A7E74u);   /* psq_st f1, 0(r28), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A7E78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[28] + (u32)(s32)8, false, 0u, false, 0x800A7E78u);   /* psq_st f2, 8(r28), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A7E7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[28] + (u32)(s32)16, false, 0u, false, 0x800A7E7Cu);   /* psq_st f3, 16(r28), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A7E80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[28] + (u32)(s32)24, false, 0u, false, 0x800A7E80u);   /* psq_st f4, 24(r28), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A7E84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[28] + (u32)(s32)32, false, 0u, false, 0x800A7E84u);   /* psq_st f5, 32(r28), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A7E88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[28] + (u32)(s32)40, false, 0u, false, 0x800A7E88u);   /* psq_st f6, 40(r28), 0, 0 */
    cpu->gpr[4] = cpu->gpr[30] + 20u;   /* addi r4,r30,20 */
    cpu->gpr[3] = cpu->gpr[1] + 656u;   /* addi r3,r1,656 */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    cpu->lr = 0x800A7E9Cu;
    return 0x805F93C0u;
}

u32 tls_native_fn_800A7E9C(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[30] + 20u;   /* addi r4,r30,20 */
    cpu->gpr[3] = cpu->gpr[1] + 800u;   /* addi r3,r1,800 */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    cpu->lr = 0x800A7EACu;
    return 0x805F93C0u;
}

u32 tls_native_fn_800A7EAC(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x800A7EAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)92);   /* lfs f11,92(r30) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 272u;   /* addi r3,r1,272 */
    ppc_fp_available_inline(cpu, 0x800A7EB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)20);   /* lfs f8,20(r30) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = 121u;   /* li r4,121 */
    ppc_fp_available_inline(cpu, 0x800A7EBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)24);   /* lfs f7,24(r30) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x800A7EC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 10u, 8u, 11u);   /* fmuls f10, f8, f11 */
    ppc_fp_available_inline(cpu, 0x800A7EC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)28);   /* lfs f0,28(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x800A7EC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 9u, 7u, 11u);   /* fmuls f9, f7, f11 */
    ppc_fp_available_inline(cpu, 0x800A7ECC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30924);   /* lfs f7,-30924(r2) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x800A7ED0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 8u, 0u, 11u);   /* fmuls f8, f0, f11 */
    ppc_fp_available_inline(cpu, 0x800A7ED4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[30] + (u32)(s32)20, (f32)cpu->fpr[10]);   /* stfs f10,20(r30) */
    ppc_fp_available_inline(cpu, 0x800A7ED8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[30] + (u32)(s32)24, (f32)cpu->fpr[9]);   /* stfs f9,24(r30) */
    ppc_fp_available_inline(cpu, 0x800A7EDC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30920);   /* lfs f0,-30920(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x800A7EE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[30] + (u32)(s32)28, (f32)cpu->fpr[8]);   /* stfs f8,28(r30) */
    ppc_fp_available_inline(cpu, 0x800A7EE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lfs f1,84(r1) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x800A7EE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)748, (f32)cpu->fpr[7]);   /* stfs f7,748(r1) */
    ppc_fp_available_inline(cpu, 0x800A7EEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)740, (f32)cpu->fpr[7]);   /* stfs f7,740(r1) */
    ppc_fp_available_inline(cpu, 0x800A7EF0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)736, (f32)cpu->fpr[7]);   /* stfs f7,736(r1) */
    ppc_fp_available_inline(cpu, 0x800A7EF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)732, (f32)cpu->fpr[7]);   /* stfs f7,732(r1) */
    ppc_fp_available_inline(cpu, 0x800A7EF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)728, (f32)cpu->fpr[7]);   /* stfs f7,728(r1) */
    ppc_fp_available_inline(cpu, 0x800A7EFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)720, (f32)cpu->fpr[7]);   /* stfs f7,720(r1) */
    ppc_fp_available_inline(cpu, 0x800A7F00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)716, (f32)cpu->fpr[7]);   /* stfs f7,716(r1) */
    ppc_fp_available_inline(cpu, 0x800A7F04);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)712, (f32)cpu->fpr[7]);   /* stfs f7,712(r1) */
    ppc_fp_available_inline(cpu, 0x800A7F08);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)708, (f32)cpu->fpr[7]);   /* stfs f7,708(r1) */
    ppc_fp_available_inline(cpu, 0x800A7F0C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)744, (f32)cpu->fpr[0]);   /* stfs f0,744(r1) */
    ppc_fp_available_inline(cpu, 0x800A7F10);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)724, (f32)cpu->fpr[0]);   /* stfs f0,724(r1) */
    ppc_fp_available_inline(cpu, 0x800A7F14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)704, (f32)cpu->fpr[0]);   /* stfs f0,704(r1) */
    cpu->lr = 0x800A7F1Cu;
    return 0x805F8E70u;
}

u32 tls_native_fn_800A7F1C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 704u;   /* addi r3,r1,704 */
    cpu->gpr[4] = cpu->gpr[1] + 272u;   /* addi r4,r1,272 */
    cpu->gpr[5] = cpu->gpr[1] + 224u;   /* addi r5,r1,224 */
    cpu->lr = 0x800A7F2Cu;
    return 0x805F89F0u;
}

u32 tls_native_fn_800A7F2C(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[1] + 224u;   /* addi r5,r1,224 */
    ppc_fp_available_inline(cpu, 0x800A7F30);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)88);   /* lfs f0,88(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[28] = cpu->gpr[1] + 704u;   /* addi r28,r1,704 */
    ppc_fp_available_inline(cpu, 0x800A7F38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x800A7F38u);   /* psq_l f1, 0(r5), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A7F3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x800A7F3Cu);   /* psq_st f1, 0(r28), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A7F40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[0];   /* fmr f1, f0 */
    ppc_fp_available_inline(cpu, 0x800A7F44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[5] + (u32)(s32)8, false, 0u, false, 0x800A7F44u);   /* psq_l f2, 8(r5), 0, 0 */
    cpu->gpr[3] = cpu->gpr[1] + 176u;   /* addi r3,r1,176 */
    ppc_fp_available_inline(cpu, 0x800A7F4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[5] + (u32)(s32)16, false, 0u, false, 0x800A7F4Cu);   /* psq_l f3, 16(r5), 0, 0 */
    cpu->gpr[4] = 122u;   /* li r4,122 */
    ppc_fp_available_inline(cpu, 0x800A7F54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[5] + (u32)(s32)24, false, 0u, false, 0x800A7F54u);   /* psq_l f4, 24(r5), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A7F58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[5] + (u32)(s32)32, false, 0u, false, 0x800A7F58u);   /* psq_l f5, 32(r5), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A7F5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[5] + (u32)(s32)40, false, 0u, false, 0x800A7F5Cu);   /* psq_l f6, 40(r5), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A7F60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[28] + (u32)(s32)8, false, 0u, false, 0x800A7F60u);   /* psq_st f2, 8(r28), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A7F64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[28] + (u32)(s32)16, false, 0u, false, 0x800A7F64u);   /* psq_st f3, 16(r28), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A7F68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[28] + (u32)(s32)24, false, 0u, false, 0x800A7F68u);   /* psq_st f4, 24(r28), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A7F6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[28] + (u32)(s32)32, false, 0u, false, 0x800A7F6Cu);   /* psq_st f5, 32(r28), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A7F70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[28] + (u32)(s32)40, false, 0u, false, 0x800A7F70u);   /* psq_st f6, 40(r28), 0, 0 */
    cpu->lr = 0x800A7F78u;
    return 0x805F8E70u;
}

u32 tls_native_fn_800A7F78(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->gpr[4] = cpu->gpr[1] + 176u;   /* addi r4,r1,176 */
    cpu->gpr[5] = cpu->gpr[1] + 128u;   /* addi r5,r1,128 */
    cpu->lr = 0x800A7F88u;
    return 0x805F89F0u;
}

u32 tls_native_fn_800A7F88(CPUState* cpu) {
    cpu->gpr[6] = cpu->gpr[1] + 128u;   /* addi r6,r1,128 */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    ppc_fp_available_inline(cpu, 0x800A7F90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x800A7F90u);   /* psq_l f1, 0(r6), 0, 0 */
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
    ppc_fp_available_inline(cpu, 0x800A7F98);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[6] + (u32)(s32)8, false, 0u, false, 0x800A7F98u);   /* psq_l f2, 8(r6), 0, 0 */
    cpu->gpr[5] = cpu->gpr[1] + 608u;   /* addi r5,r1,608 */
    ppc_fp_available_inline(cpu, 0x800A7FA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[6] + (u32)(s32)16, false, 0u, false, 0x800A7FA0u);   /* psq_l f3, 16(r6), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A7FA4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[6] + (u32)(s32)24, false, 0u, false, 0x800A7FA4u);   /* psq_l f4, 24(r6), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A7FA8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[6] + (u32)(s32)32, false, 0u, false, 0x800A7FA8u);   /* psq_l f5, 32(r6), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A7FAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[6] + (u32)(s32)40, false, 0u, false, 0x800A7FACu);   /* psq_l f6, 40(r6), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A7FB0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x800A7FB0u);   /* psq_st f1, 0(r28), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A7FB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[28] + (u32)(s32)8, false, 0u, false, 0x800A7FB4u);   /* psq_st f2, 8(r28), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A7FB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[28] + (u32)(s32)16, false, 0u, false, 0x800A7FB8u);   /* psq_st f3, 16(r28), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A7FBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[28] + (u32)(s32)24, false, 0u, false, 0x800A7FBCu);   /* psq_st f4, 24(r28), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A7FC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[28] + (u32)(s32)32, false, 0u, false, 0x800A7FC0u);   /* psq_st f5, 32(r28), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A7FC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[28] + (u32)(s32)40, false, 0u, false, 0x800A7FC4u);   /* psq_st f6, 40(r28), 0, 0 */
    cpu->lr = 0x800A7FCCu;
    return 0x805F89F0u;
}

u32 tls_native_fn_800A7FCC(CPUState* cpu) {
    goto label_800A7FCC;   /* the region is a graph: enter at the row's pc */
label_800A7FCC:;
    cpu->gpr[3] = cpu->gpr[1] + 608u;   /* addi r3,r1,608 */
label_800A7FD0:;
    ppc_fp_available_inline(cpu, 0x800A7FD0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)92);   /* lfs f11,92(r1) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
label_800A7FD4:;
    ppc_fp_available_inline(cpu, 0x800A7FD4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x800A7FD4u);   /* psq_l f2, 8(r3), 0, 0 */
label_800A7FD8:;
    ppc_fp_available_inline(cpu, 0x800A7FD8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x800A7FD8u);   /* psq_l f3, 16(r3), 0, 0 */
label_800A7FDC:;
    ppc_fp_available_inline(cpu, 0x800A7FDC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x800A7FDCu);   /* psq_l f4, 24(r3), 0, 0 */
label_800A7FE0:;
    ppc_fp_available_inline(cpu, 0x800A7FE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x800A7FE0u);   /* psq_l f5, 32(r3), 0, 0 */
label_800A7FE4:;
    ppc_fp_available_inline(cpu, 0x800A7FE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x800A7FE4u);   /* psq_l f6, 40(r3), 0, 0 */
label_800A7FE8:;
    ppc_fp_available_inline(cpu, 0x800A7FE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800A7FE8u);   /* psq_l f1, 0(r3), 0, 0 */
label_800A7FEC:;
    ppc_fp_available_inline(cpu, 0x800A7FEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)0, false, 0u, false, 0x800A7FECu);   /* psq_st f1, 0(r31), 0, 0 */
label_800A7FF0:;
    ppc_fp_available_inline(cpu, 0x800A7FF0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfs f10,96(r1) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
label_800A7FF4:;
    ppc_fp_available_inline(cpu, 0x800A7FF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[31] + (u32)(s32)8, false, 0u, false, 0x800A7FF4u);   /* psq_st f2, 8(r31), 0, 0 */
label_800A7FF8:;
    ppc_fp_available_inline(cpu, 0x800A7FF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)100);   /* lfs f9,100(r1) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
label_800A7FFC:;
    ppc_fp_available_inline(cpu, 0x800A7FFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[31] + (u32)(s32)16, false, 0u, false, 0x800A7FFCu);   /* psq_st f3, 16(r31), 0, 0 */
label_800A8000:;
    ppc_fp_available_inline(cpu, 0x800A8000);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[31] + (u32)(s32)24, false, 0u, false, 0x800A8000u);   /* psq_st f4, 24(r31), 0, 0 */
label_800A8004:;
    ppc_fp_available_inline(cpu, 0x800A8004);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[31] + (u32)(s32)32, false, 0u, false, 0x800A8004u);   /* psq_st f5, 32(r31), 0, 0 */
label_800A8008:;
    ppc_fp_available_inline(cpu, 0x800A8008);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[31] + (u32)(s32)40, false, 0u, false, 0x800A8008u);   /* psq_st f6, 40(r31), 0, 0 */
label_800A800C:;
    ppc_fp_available_inline(cpu, 0x800A800C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[31] + (u32)(s32)12, (f32)cpu->fpr[11]);   /* stfs f11,12(r31) */
label_800A8010:;
    ppc_fp_available_inline(cpu, 0x800A8010);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[31] + (u32)(s32)28, (f32)cpu->fpr[10]);   /* stfs f10,28(r31) */
label_800A8014:;
    ppc_fp_available_inline(cpu, 0x800A8014);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[31] + (u32)(s32)44, (f32)cpu->fpr[9]);   /* stfs f9,44(r31) */
label_800A8018:;
    ppc_fp_available_inline(cpu, 0x800A8018);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)28);   /* lfs f8,28(r30) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
label_800A801C:;
    ppc_fp_available_inline(cpu, 0x800A801C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)24);   /* lfs f7,24(r30) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_800A8020:;
    ppc_fp_available_inline(cpu, 0x800A8020);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)20);   /* lfs f0,20(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800A8024:;
    ppc_fp_available_inline(cpu, 0x800A8024);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 8u, 9u, 8u);   /* fadds f8, f9, f8 */
label_800A8028:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)60);   /* lwz r0,60(r30) */
label_800A802C:;
    ppc_fp_available_inline(cpu, 0x800A802C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 7u, 10u, 7u);   /* fadds f7, f10, f7 */
label_800A8030:;
    ppc_fp_available_inline(cpu, 0x800A8030);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 11u, 0u);   /* fadds f0, f11, f0 */
label_800A8034:;
    ppc_fp_available_inline(cpu, 0x800A8034);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[8]);   /* stfs f8,40(r1) */
label_800A8038:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800A803C:;
    ppc_fp_available_inline(cpu, 0x800A803C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[0]);   /* stfs f0,32(r1) */
label_800A8040:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)100);   /* lwz r3,100(r30) */
label_800A8044:;
    ppc_fp_available_inline(cpu, 0x800A8044);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[7]);   /* stfs f7,36(r1) */
label_800A8048:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800A8054;   /* 4, 0, 0x800A8054 */
label_800A804C:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800A8050:;
    goto label_800A8060;   /* b 0x800A8060 */
label_800A8054:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 48);   /* mulli r0, r0, 48 */
label_800A8058:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)60);   /* lwz r3,60(r3) */
label_800A805C:;
    cpu->gpr[4] = cpu->gpr[3] + cpu->gpr[0];   /* add r4, r3, r0 */
label_800A8060:;
    ppc_fp_available_inline(cpu, 0x800A8060);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)32);   /* lfs f0,32(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800A8064:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800A8068:;
    ppc_fp_available_inline(cpu, 0x800A8068);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)12, (f32)cpu->fpr[0]);   /* stfs f0,12(r4) */
label_800A806C:;
    cpu->gpr[3] = cpu->gpr[1] + 848u;   /* addi r3,r1,848 */
label_800A8070:;
    ppc_fp_available_inline(cpu, 0x800A8070);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lfs f0,36(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800A8074:;
    cpu->gpr[7] = cpu->gpr[1] + 104u;   /* addi r7,r1,104 */
label_800A8078:;
    ppc_fp_available_inline(cpu, 0x800A8078);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)28, (f32)cpu->fpr[0]);   /* stfs f0,28(r4) */
label_800A807C:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_800A8080:;
    ppc_fp_available_inline(cpu, 0x800A8080);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lfs f0,40(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800A8084:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_800A8088:;
    ppc_fp_available_inline(cpu, 0x800A8088);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)44, (f32)cpu->fpr[0]);   /* stfs f0,44(r4) */
label_800A808C:;
    cpu->gpr[9] = 0u;   /* li r9,0 */
label_800A8090:;
    cpu->gpr[10] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)100);   /* lwz r10,100(r30) */
label_800A8094:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)60);   /* lwz r4,60(r30) */
label_800A8098:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[10] + (u32)(s32)364);   /* lwz r5,364(r10) */
label_800A809C:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[4], 2) & 0xFFFFFFFCu;   /* rlwinm r4, r4, 2, 0, 29 */
label_800A80A0:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)72);   /* lwz r5,72(r5) */
label_800A80A4:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[5] + cpu->gpr[4]);   /* lwzx r28, r5, r4 */
label_800A80A8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)104, cpu->gpr[0]);   /* stw r0,104(r1) */
label_800A80AC:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[10] + (u32)(s32)60);   /* lwz r5,60(r10) */
label_800A80B0:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[10] + (u32)(s32)364);   /* lwz r4,364(r10) */
label_800A80B4:;
    cpu->lr = 0x800A80B8u;   /* continuation of the call at 800A80B4 */
    return 0x800904E0u;
}

u32 tls_native_fn_800A80B8(CPUState* cpu) {
    goto label_800A80B8;   /* the region is a graph: enter at the row's pc */
label_800A80B8:;
    { u64 tls_res = (u64)cpu->gpr[1] + (u64)(u32)(s32)104u;
      cpu->gpr[3] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r3, r1, 104 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[3]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A80BC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A80F4;   /* 12, 2, 0x800A80F4 */
label_800A80C0:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lwz r4,104(r1) */
label_800A80C4:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_800A80C8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A80F4;   /* 12, 2, 0x800A80F4 */
label_800A80CC:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r12,0(r4) */
label_800A80D0:;
    { s32 val_a = (s32)(cpu->gpr[12]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r12, 0 */
label_800A80D4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A80EC;   /* 12, 2, 0x800A80EC */
label_800A80D8:;
    cpu->gpr[3] = cpu->gpr[3] + 4u;   /* addi r3,r3,4 */
label_800A80DC:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_800A80E0:;
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
label_800A80E4:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_800A80E8:;
    cpu->lr = 0x800A80ECu;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_800A80EC:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800A80F0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)104, cpu->gpr[0]);   /* stw r0,104(r1) */
label_800A80F4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)28);   /* lwz r0,28(r28) */
label_800A80F8:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)100);   /* lwz r4,100(r30) */
label_800A80FC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800A8100:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800A810C;   /* 4, 0, 0x800A810C */
label_800A8104:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_800A8108:;
    goto label_800A8118;   /* b 0x800A8118 */
label_800A810C:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 48);   /* mulli r0, r0, 48 */
label_800A8110:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)60);   /* lwz r3,60(r4) */
label_800A8114:;
    cpu->gpr[6] = cpu->gpr[3] + cpu->gpr[0];   /* add r6, r3, r0 */
label_800A8118:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)544);   /* lwz r5,544(r4) */
label_800A811C:;
    cpu->gpr[3] = cpu->gpr[1] + 848u;   /* addi r3,r1,848 */
label_800A8120:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)60);   /* lwz r4,60(r30) */
label_800A8124:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800A8128:;
    cpu->lr = 0x800A812Cu;   /* continuation of the call at 800A8128 */
    return 0x8009ADA4u;
}

u32 tls_native_fn_800A812C(CPUState* cpu) {
    goto label_800A812C;   /* the region is a graph: enter at the row's pc */
label_800A812C:;
    cpu->gpr[3] = cpu->gpr[1] + 92u;   /* addi r3,r1,92 */
label_800A8130:;
    ppc_fp_available_inline(cpu, 0x800A8130);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)100);   /* lfs f2,100(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800A8134:;
    ppc_fp_available_inline(cpu, 0x800A8134);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800A8134u);   /* psq_l f1, 0(r3), 0, 0 */
label_800A8138:;
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_800A813C:;
    ppc_fp_available_inline(cpu, 0x800A813C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)8, false, 0u, false, 0x800A813Cu);   /* psq_st f1, 8(r30), 0, 0 */
label_800A8140:;
    cpu->gpr[3] = cpu->gpr[3] + 28720u;   /* addi r3,r3,28720 */
label_800A8144:;
    { u64 tls_res = (u64)cpu->gpr[1] + (u64)(u32)(s32)892u;
      cpu->gpr[4] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r4, r1, 892 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[4]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A8148:;
    ppc_fp_available_inline(cpu, 0x800A8148);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[30] + (u32)(s32)16, (f32)cpu->fpr[2]);   /* stfs f2,16(r30) */
label_800A814C:;
    ppc_fp_available_inline(cpu, 0x800A814C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x800A814Cu);   /* psq_l f1, 0(r3), 0, 0 */
label_800A8150:;
    ppc_fp_available_inline(cpu, 0x800A8150);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lfs f2,8(r3) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800A8154:;
    ppc_fp_available_inline(cpu, 0x800A8154);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[30] + (u32)(s32)52, (f32)cpu->fpr[2]);   /* stfs f2,52(r30) */
label_800A8158:;
    ppc_fp_available_inline(cpu, 0x800A8158);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)44, false, 0u, false, 0x800A8158u);   /* psq_st f1, 44(r30), 0, 0 */
label_800A815C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A8198;   /* 12, 2, 0x800A8198 */
label_800A8160:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A8198;   /* 12, 2, 0x800A8198 */
label_800A8164:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)892);   /* lwz r3,892(r1) */
label_800A8168:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800A816C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A8198;   /* 12, 2, 0x800A8198 */
label_800A8170:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r12,0(r3) */
label_800A8174:;
    { s32 val_a = (s32)(cpu->gpr[12]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r12, 0 */
label_800A8178:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A8190;   /* 12, 2, 0x800A8190 */
label_800A817C:;
    cpu->gpr[3] = cpu->gpr[4] + 4u;   /* addi r3,r4,4 */
label_800A8180:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_800A8184:;
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
label_800A8188:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_800A818C:;
    cpu->lr = 0x800A8190u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_800A8190:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800A8194:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)892, cpu->gpr[0]);   /* stw r0,892(r1) */
label_800A8198:;
    { u64 tls_res = (u64)cpu->gpr[1] + (u64)(u32)(s32)872u;
      cpu->gpr[3] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r3, r1, 872 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[3]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A819C:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x800A81D8u;   /* 12, 2, 0x800A81D8 */
label_800A81A0:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x800A81D8u;   /* 12, 2, 0x800A81D8 */
label_800A81A4:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)872);   /* lwz r4,872(r1) */
label_800A81A8:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_800A81AC:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x800A81D8u;   /* 12, 2, 0x800A81D8 */
label_800A81B0:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r12,0(r4) */
label_800A81B4:;
    { s32 val_a = (s32)(cpu->gpr[12]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r12, 0 */
label_800A81B8:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x800A81D0u;   /* 12, 2, 0x800A81D0 */
label_800A81BC:;
    cpu->gpr[3] = cpu->gpr[3] + 4u;   /* addi r3,r3,4 */
}

u32 tls_native_fn_800A81C0(CPUState* cpu) {
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
    cpu->lr = 0x800A81D0u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
}

u32 tls_native_fn_800A81D0(CPUState* cpu) {
    cpu->gpr[0] = 0u;   /* li r0,0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)872, cpu->gpr[0]);   /* stw r0,872(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)948);   /* lwz r0,948(r1) */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)940);   /* lwz r31,940(r1) */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)936);   /* lwz r30,936(r1) */
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)932);   /* lwz r29,932(r1) */
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)928);   /* lwz r28,928(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 944u;   /* addi r1,r1,944 */
    return cpu->lr;   /* blr */
}
