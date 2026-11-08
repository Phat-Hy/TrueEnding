/* Port of str_parseInt (0x800DC12C, str.c) - 2 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800DC12C  tls_native_fn_800DC12C  pc  none  yield:0x800DC144   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x800DC1C0  tls_native_fn_800DC1C0  pc  none   # piece 1 (returns cpu->lr)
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

u32 tls_native_fn_800DC12C(CPUState* cpu) {
    goto label_800DC12C;   /* the region is a graph: enter at the row's pc */
label_800DC12C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_800DC130;   /* b 0x800DC130 */
label_800DC130:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800DC134:;
    if ((cpu->cr & 0x20000000u) == 0u) { cpu->downcount -= 4u; goto label_800DC148; }   /* 4, 2, 0x800DC148 */
label_800DC138:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800DC13C:;
    return cpu->lr;   /* blr */
label_800DC144:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[3] + 1u;   /* addi r3,r3,1 */
label_800DC148:;
    cpu->gpr[5] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lbz r5,0(r3) */
label_800DC14C:;
    cpu->gpr[4] = (u32)(s32)(s8)cpu->gpr[5];   /* extsb r4, r5 */
label_800DC150:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(32u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 32 */
label_800DC154:;
    if ((cpu->cr & 0x20000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800DC144u;   /* loop yield: hand the head back */
        goto label_800DC144;
    }   /* 12, 2, 0x800DC144 */
label_800DC158:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[5] + 4294967248u;   /* addi r0,r5,-48 */
label_800DC15C:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_800DC160:;
    cpu->gpr[0] = cpu->gpr[0] & 0x000000FFu;   /* rlwinm r0,r0,0,24,31 */
label_800DC164:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(9u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0009 */
label_800DC168:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800DC184;   /* 4, 1, 0x800DC184 */
label_800DC16C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(45u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 45 */
label_800DC170:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800DC184;   /* 12, 2, 0x800DC184 */
label_800DC174:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(46u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 46 */
label_800DC178:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800DC184;   /* 12, 2, 0x800DC184 */
label_800DC17C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800DC180:;
    return cpu->lr;   /* blr */
label_800DC184:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[5];   /* extsb r0, r5 */
label_800DC188:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_800DC18C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(45u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 45 */
label_800DC190:;
    cpu->gpr[7] = 1u;   /* li r7,1 */
label_800DC194:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800DC1A0;   /* 4, 2, 0x800DC1A0 */
label_800DC198:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[7] = 4294967295u;   /* li r7,-1 */
label_800DC19C:;
    cpu->gpr[6] = 1u;   /* li r6,1 */
label_800DC1A0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[6];   /* add r3, r3, r6 */
label_800DC1A4:;
    return 0x800DC1C0u;   /* b 0x800DC1C0 */
}

u32 tls_native_fn_800DC1C0(CPUState* cpu) {
    goto label_800DC1C0;   /* the region is a graph: enter at the row's pc */
label_800DC1C0:;
    cpu->gpr[4] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lbz r4,0(r3) */
label_800DC1C4:;
    cpu->gpr[0] = cpu->gpr[4] + 4294967248u;   /* addi r0,r4,-48 */
label_800DC1C8:;
    cpu->gpr[0] = cpu->gpr[0] & 0x000000FFu;   /* rlwinm r0,r0,0,24,31 */
label_800DC1CC:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(9u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0009 */
label_800DC1D0:;
    if ((cpu->cr & 0x40000000u) == 0u) return 0x800DC1A8u;   /* 4, 1, 0x800DC1A8 */
label_800DC1D4:;
    cpu->gpr[3] = (u32)((s32)cpu->gpr[5] * (s32)cpu->gpr[7]);   /* mullw r3, r5, r7 */
label_800DC1D8:;
    return cpu->lr;   /* blr */
}
