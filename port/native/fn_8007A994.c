/* Port of str_nextToken (0x8007A994, str.c) - 3 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8007A994  tls_native_fn_8007A994  pc  none   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x8007A9D0  tls_native_fn_8007A9D0  pc  none  ret:36,yield:0x8007A9B8   # piece 1 (returns the caller's lr from r1+36 - 4 columns?)
// PORT-ROW: 0x8007A9FC  tls_native_fn_8007A9FC  pc  none  ret:36,yield:0x8007A9E0   # piece 2 (returns the caller's lr from r1+36 - 4 columns?)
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

u32 tls_native_fn_8007A994(CPUState* cpu) {
    goto label_8007A994;   /* the region is a graph: enter at the row's pc */
label_8007A994:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
label_8007A998:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8007A99C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
label_8007A9A0:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)12; for (u32 k = 27u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 27u), cpu->gpr[k]); }   /* stmw r27, 12(r1) */
label_8007A9A4:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_8007A9A8:;
    cpu->gpr[27] = cpu->gpr[4];   /* or r27, r4, r4 */
label_8007A9AC:;
    cpu->gpr[28] = cpu->gpr[5];   /* or r28, r5, r5 */
label_8007A9B0:;
    cpu->gpr[31] = 0u;   /* li r31,0 */
label_8007A9B4:;
    goto label_8007A9BC;   /* b 0x8007A9BC */
label_8007A9BC:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lbz r0,0(r30) */
label_8007A9C0:;
    cpu->gpr[4] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[4]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8007A9C4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007A9D8;   /* 12, 2, 0x8007A9D8 */
label_8007A9C8:;
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
label_8007A9CC:;
    cpu->lr = 0x8007A9D0u;   /* continuation of the call at 8007A9CC */
    return 0x80682584u;
label_8007A9D8:;
    cpu->gpr[29] = cpu->gpr[30];   /* or r29, r30, r30 */
label_8007A9DC:;
    goto label_8007A9E8;   /* b 0x8007A9E8 */
label_8007A9E8:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lbz r0,0(r29) */
label_8007A9EC:;
    cpu->gpr[4] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[4]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8007A9F0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007AA04;   /* 12, 2, 0x8007AA04 */
label_8007A9F4:;
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
label_8007A9F8:;
    cpu->lr = 0x8007A9FCu;   /* continuation of the call at 8007A9F8 */
    return 0x80682584u;
label_8007AA04:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 0 */
label_8007AA08:;
    mem_write32(cpu, cpu->gpr[28] + (u32)(s32)0, cpu->gpr[31]);   /* stw r31,0(r28) */
label_8007AA0C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8007AA18;   /* 4, 2, 0x8007AA18 */
label_8007AA10:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8007AA14:;
    goto label_8007AA1C;   /* b 0x8007AA1C */
label_8007AA18:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_8007AA1C:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)12; for (u32 k = 27u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 27u)); }   /* lmw r27, 12(r1) */
label_8007AA20:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_8007AA24:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8007AA28:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_8007AA2C:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8007A9D0(CPUState* cpu) {
    goto label_8007A9D0;   /* the region is a graph: enter at the row's pc */
label_8007A9B8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 1u;   /* addi r30,r30,1 */
label_8007A9BC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lbz r0,0(r30) */
label_8007A9C0:;
    cpu->gpr[4] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[4]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8007A9C4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007A9D8;   /* 12, 2, 0x8007A9D8 */
label_8007A9C8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
label_8007A9CC:;
    cpu->lr = 0x8007A9D0u;   /* continuation of the call at 8007A9CC */
    return 0x80682584u;
label_8007A9D0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8007A9D4:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8007A9B8u;   /* loop yield: hand the head back */
        goto label_8007A9B8;
    }   /* 4, 2, 0x8007A9B8 */
label_8007A9D8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[30];   /* or r29, r30, r30 */
label_8007A9DC:;
    goto label_8007A9E8;   /* b 0x8007A9E8 */
label_8007A9E8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lbz r0,0(r29) */
label_8007A9EC:;
    cpu->gpr[4] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[4]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8007A9F0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007AA04;   /* 12, 2, 0x8007AA04 */
label_8007A9F4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
label_8007A9F8:;
    cpu->lr = 0x8007A9FCu;   /* continuation of the call at 8007A9F8 */
    return 0x80682584u;
label_8007AA04:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 0 */
label_8007AA08:;
    mem_write32(cpu, cpu->gpr[28] + (u32)(s32)0, cpu->gpr[31]);   /* stw r31,0(r28) */
label_8007AA0C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8007AA18;   /* 4, 2, 0x8007AA18 */
label_8007AA10:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8007AA14:;
    goto label_8007AA1C;   /* b 0x8007AA1C */
label_8007AA18:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_8007AA1C:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)12; for (u32 k = 27u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 27u)); }   /* lmw r27, 12(r1) */
label_8007AA20:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_8007AA24:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8007AA28:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_8007AA2C:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8007A9FC(CPUState* cpu) {
    goto label_8007A9FC;   /* the region is a graph: enter at the row's pc */
label_8007A9E0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[29] + 1u;   /* addi r29,r29,1 */
label_8007A9E4:;
    cpu->gpr[31] = cpu->gpr[31] + 1u;   /* addi r31,r31,1 */
label_8007A9E8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lbz r0,0(r29) */
label_8007A9EC:;
    cpu->gpr[4] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[4]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8007A9F0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007AA04;   /* 12, 2, 0x8007AA04 */
label_8007A9F4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
label_8007A9F8:;
    cpu->lr = 0x8007A9FCu;   /* continuation of the call at 8007A9F8 */
    return 0x80682584u;
label_8007A9FC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8007AA00:;
    if ((cpu->cr & 0x20000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8007A9E0u;   /* loop yield: hand the head back */
        goto label_8007A9E0;
    }   /* 12, 2, 0x8007A9E0 */
label_8007AA04:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 0 */
label_8007AA08:;
    mem_write32(cpu, cpu->gpr[28] + (u32)(s32)0, cpu->gpr[31]);   /* stw r31,0(r28) */
label_8007AA0C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8007AA18;   /* 4, 2, 0x8007AA18 */
label_8007AA10:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8007AA14:;
    goto label_8007AA1C;   /* b 0x8007AA1C */
label_8007AA18:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_8007AA1C:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)12; for (u32 k = 27u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 27u)); }   /* lmw r27, 12(r1) */
label_8007AA20:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_8007AA24:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8007AA28:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_8007AA2C:;
    return cpu->lr;   /* blr */
}
