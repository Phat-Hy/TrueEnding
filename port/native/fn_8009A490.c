/* Port of fn_8009A490 (0x8009A490, game_focus.c) - 3 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8009A490  tls_native_fn_8009A490  pc  none  yield:0x8009A4B8   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x8009A4C8  tls_native_fn_8009A4C8  pc  none  0x805F89F0	0x8009A4D8   # piece 1
// PORT-ROW: 0x8009A4D8  tls_native_fn_8009A4D8  pc  none  ret:36,yield:0x8009A4B8   # piece 2 (returns the caller's lr from r1+36 - 4 columns?)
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

u32 tls_native_fn_8009A490(CPUState* cpu) {
    goto label_8009A490;   /* the region is a graph: enter at the row's pc */
label_8009A490:;
    cpu->downcount -= 20u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
label_8009A494:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8009A498:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
label_8009A49C:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)12; for (u32 k = 27u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 27u), cpu->gpr[k]); }   /* stmw r27, 12(r1) */
label_8009A4A0:;
    cpu->gpr[27] = cpu->gpr[3];   /* or r27, r3, r3 */
label_8009A4A4:;
    cpu->gpr[31] = cpu->gpr[4];   /* or r31, r4, r4 */
label_8009A4A8:;
    cpu->gpr[30] = cpu->gpr[5];   /* or r30, r5, r5 */
label_8009A4AC:;
    cpu->gpr[28] = cpu->gpr[6];   /* or r28, r6, r6 */
label_8009A4B0:;
    cpu->gpr[29] = cpu->gpr[7];   /* or r29, r7, r7 */
label_8009A4B4:;
    goto label_8009A4E8;   /* b 0x8009A4E8 */
label_8009A4B8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_8009A4BC:;
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
label_8009A4C0:;
    cpu->gpr[5] = cpu->gpr[27];   /* or r5, r27, r27 */
label_8009A4C4:;
    cpu->lr = 0x8009A4C8u;   /* continuation of the call at 8009A4C4 */
    return 0x805F89F0u;
label_8009A4E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 0 */
label_8009A4EC:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009A4B8u;   /* loop yield: hand the head back */
        goto label_8009A4B8;
    }   /* 4, 2, 0x8009A4B8 */
label_8009A4F0:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)12; for (u32 k = 27u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 27u)); }   /* lmw r27, 12(r1) */
label_8009A4F4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_8009A4F8:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8009A4FC:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_8009A500:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8009A4C8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = cpu->gpr[27];   /* or r4, r27, r27 */
    cpu->gpr[5] = cpu->gpr[27];   /* or r5, r27, r27 */
    cpu->lr = 0x8009A4D8u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8009A4D8(CPUState* cpu) {
    goto label_8009A4D8;   /* the region is a graph: enter at the row's pc */
label_8009A4B8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_8009A4BC:;
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
label_8009A4C0:;
    cpu->gpr[5] = cpu->gpr[27];   /* or r5, r27, r27 */
label_8009A4C4:;
    cpu->lr = 0x8009A4C8u;   /* continuation of the call at 8009A4C4 */
    return 0x805F89F0u;
label_8009A4D8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[27] = cpu->gpr[27] + 48u;   /* addi r27,r27,48 */
label_8009A4DC:;
    cpu->gpr[28] = cpu->gpr[28] + 4294967295u;   /* addi r28,r28,-1 */
label_8009A4E0:;
    cpu->gpr[31] = cpu->gpr[31] + 48u;   /* addi r31,r31,48 */
label_8009A4E4:;
    cpu->gpr[30] = cpu->gpr[30] + 48u;   /* addi r30,r30,48 */
label_8009A4E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 0 */
label_8009A4EC:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009A4B8u;   /* loop yield: hand the head back */
        goto label_8009A4B8;
    }   /* 4, 2, 0x8009A4B8 */
label_8009A4F0:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)12; for (u32 k = 27u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 27u)); }   /* lmw r27, 12(r1) */
label_8009A4F4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_8009A4F8:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8009A4FC:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_8009A500:;
    return cpu->lr;   /* blr */
}
