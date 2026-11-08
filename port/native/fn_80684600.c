/* Port of atoi (0x80684600, msl_c.c) - 2 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80684600  tls_native_fn_80684600  pc  none  0x80683BB0	0x80684644   # piece 0
// PORT-ROW: 0x80684644  tls_native_fn_80684644  pc  none  ret:52   # piece 1 (returns the caller's lr from r1+52 - 4 columns?)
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

u32 tls_native_fn_80684600(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-48; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -48(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    cpu->gpr[5] = 0x80680000u;   /* lis r5,-32664 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
    cpu->gpr[0] = 0u;   /* li r0,0 */
    cpu->gpr[5] = cpu->gpr[5] + 8268u;   /* addi r5,r5,8268 */
    cpu->gpr[6] = cpu->gpr[1] + 24u;   /* addi r6,r1,24 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)44, cpu->gpr[31]);   /* stw r31,44(r1) */
    cpu->gpr[31] = 0x80000000u;   /* lis r31,-32768 */
    cpu->gpr[4] = cpu->gpr[31] + 4294967295u;   /* addi r4,r31,-1 */
    cpu->gpr[7] = cpu->gpr[1] + 8u;   /* addi r7,r1,8 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[3]);   /* stw r3,24(r1) */
    cpu->gpr[8] = cpu->gpr[1] + 12u;   /* addi r8,r1,12 */
    cpu->gpr[9] = cpu->gpr[1] + 16u;   /* addi r9,r1,16 */
    cpu->gpr[3] = 10u;   /* li r3,10 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[0]);   /* stw r0,28(r1) */
    cpu->lr = 0x80684644u;
    return 0x80683BB0u;
}

u32 tls_native_fn_80684644(CPUState* cpu) {
    goto label_80684644;   /* the region is a graph: enter at the row's pc */
label_80684644:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r0,16(r1) */
label_80684648:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8068464C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8068467C;   /* 4, 2, 0x8068467C */
label_80684650:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r4,12(r1) */
label_80684654:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80684658:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80684668;   /* 4, 2, 0x80684668 */
label_8068465C:;
    cpu->gpr[0] = cpu->gpr[31] + 4294967295u;   /* addi r0,r31,-1 */
label_80684660:;
    { u32 val_a = (u32)(cpu->gpr[3]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r3, r0 */
label_80684664:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_8068467C;   /* 12, 1, 0x8068467C */
label_80684668:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_8068466C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806846A4;   /* 12, 2, 0x806846A4 */
label_80684670:;
    cpu->gpr[0] = 0x80000000u;   /* lis r0,-32768 */
label_80684674:;
    { u32 val_a = (u32)(cpu->gpr[3]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r3, r0 */
label_80684678:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_806846A4;   /* 4, 1, 0x806846A4 */
label_8068467C:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r5,12(r1) */
label_80684680:;
    cpu->gpr[0] = 34u;   /* li r0,34 */
label_80684684:;
    cpu->gpr[3] = 0x80000000u;   /* lis r3,-32768 */
label_80684688:;
    mem_write32(cpu, cpu->gpr[13] + (u32)(s32)-21368, cpu->gpr[0]);   /* stw r0,-21368(r13) */
label_8068468C:;
    cpu->gpr[4] = 0u - cpu->gpr[5];   /* neg r4, r5 */
label_80684690:;
    cpu->gpr[0] = cpu->gpr[3] + 4294967295u;   /* addi r0,r3,-1 */
label_80684694:;
    cpu->gpr[3] = cpu->gpr[4] | cpu->gpr[5];   /* or r3, r4, r5 */
label_80684698:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 1) & 0x00000001u;   /* rlwinm r3, r3, 1, 31, 31 */
label_8068469C:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
label_806846A0:;
    goto label_806846B0;   /* b 0x806846B0 */
label_806846A4:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_806846A8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806846B0;   /* 12, 2, 0x806846B0 */
label_806846AC:;
    cpu->gpr[3] = 0u - cpu->gpr[3];   /* neg r3, r3 */
label_806846B0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_806846B4:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)44);   /* lwz r31,44(r1) */
label_806846B8:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_806846BC:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_806846C0:;
    return cpu->lr;   /* blr */
}
