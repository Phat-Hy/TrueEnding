/* Port of reticle_updateTargetNodes (0x8009DCE0, game_reticle.c) - 4 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8009DCE0  tls_native_fn_8009DCE0  pc  none  yield:0x8009DD08,yield:0x8009DD2C   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x8009DDB4  tls_native_fn_8009DDB4  pc  none   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x8009DDC4  tls_native_fn_8009DDC4  pc  none   # piece 2 (returns cpu->lr)
// PORT-ROW: 0x8009DE38  tls_native_fn_8009DE38  pc  none  ret:68,yield:0x8009DD08,yield:0x8009DD2C   # piece 3 (returns the caller's lr from r1+68 - 4 columns?)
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

u32 tls_native_fn_8009DCE0(CPUState* cpu) {
    goto label_8009DCE0;   /* the region is a graph: enter at the row's pc */
label_8009DCE0:;
    cpu->downcount -= 20u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-64; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -64(r1) */
label_8009DCE4:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8009DCE8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r1) */
label_8009DCEC:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)20; for (u32 k = 21u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 21u), cpu->gpr[k]); }   /* stmw r21, 20(r1) */
label_8009DCF0:;
    cpu->gpr[26] = cpu->gpr[3];   /* or r26, r3, r3 */
label_8009DCF4:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r29,8(r3) */
label_8009DCF8:;
    cpu->gpr[28] = 0u;   /* li r28,0 */
label_8009DCFC:;
    cpu->gpr[27] = 0u;   /* li r27,0 */
label_8009DD00:;
    cpu->gpr[25] = 0u;   /* li r25,0 */
label_8009DD04:;
    goto label_8009DE40;   /* b 0x8009DE40 */
label_8009DD08:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)4);   /* lwz r0,4(r29) */
label_8009DD0C:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[25] + cpu->gpr[0]);   /* lwzx r30, r25, r0 */
label_8009DD10:;
    cpu->gpr[6] = cpu->gpr[0] + cpu->gpr[25];   /* add r6, r0, r25 */
label_8009DD14:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)4);   /* lwz r31,4(r6) */
label_8009DD18:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(11u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 11 */
label_8009DD1C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DE38;   /* 4, 2, 0x8009DE38 */
label_8009DD20:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[5] = (u32)((s32)cpu->gpr[28] * 24);   /* mulli r5, r28, 24 */
label_8009DD24:;
    cpu->gpr[4] = mem_read8(cpu, cpu->gpr[26] + (u32)(s32)74);   /* lbz r4,74(r26) */
label_8009DD28:;
    goto label_8009DD34;   /* b 0x8009DD34 */
label_8009DD2C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[5] + 24u;   /* addi r5,r5,24 */
label_8009DD30:;
    cpu->gpr[28] = cpu->gpr[28] + 1u;   /* addi r28,r28,1 */
label_8009DD34:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r28, r4 */
label_8009DD38:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8009DD54;   /* 4, 0, 0x8009DD54 */
label_8009DD3C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)12);   /* lwz r0,12(r26) */
label_8009DD40:;
    cpu->gpr[3] = cpu->gpr[0] + cpu->gpr[5];   /* add r3, r0, r5 */
label_8009DD44:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lbz r0,16(r3) */
label_8009DD48:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r0, r0 */
label_8009DD4C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[30]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r30 */
label_8009DD50:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009DD2Cu;   /* loop yield: hand the head back */
        goto label_8009DD2C;
    }   /* 12, 0, 0x8009DD2C */
label_8009DD54:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r28, r4 */
label_8009DD58:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8009DD80;   /* 4, 0, 0x8009DD80 */
label_8009DD5C:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[28] * 24);   /* mulli r0, r28, 24 */
label_8009DD60:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)12);   /* lwz r3,12(r26) */
label_8009DD64:;
    cpu->gpr[23] = cpu->gpr[3] + cpu->gpr[0];   /* add r23, r3, r0 */
label_8009DD68:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[23] + (u32)(s32)16);   /* lbz r0,16(r23) */
label_8009DD6C:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r0, r0 */
label_8009DD70:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r30, r0 */
label_8009DD74:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DD80;   /* 4, 2, 0x8009DD80 */
label_8009DD78:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[28] = cpu->gpr[28] + 1u;   /* addi r28,r28,1 */
label_8009DD7C:;
    goto label_8009DD84;   /* b 0x8009DD84 */
label_8009DD80:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[23] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)8);   /* lwz r23,8(r6) */
label_8009DD84:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[23]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r23, 0 */
label_8009DD88:;
    cpu->gpr[21] = 0u;   /* li r21,0 */
label_8009DD8C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DDF8;   /* 12, 2, 0x8009DDF8 */
label_8009DD90:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[22] = mem_read32(cpu, cpu->gpr[23] + (u32)(s32)4);   /* lwz r22,4(r23) */
label_8009DD94:;
    { s32 val_a = (s32)(cpu->gpr[22]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r22, 0 */
label_8009DD98:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DDE0;   /* 12, 2, 0x8009DDE0 */
label_8009DD9C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)40);   /* lwz r0,40(r22) */
label_8009DDA0:;
    cpu->gpr[24] = 0u;   /* li r24,0 */
label_8009DDA4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009DDA8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DDCC;   /* 4, 2, 0x8009DDCC */
label_8009DDAC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[22];   /* or r3, r22, r22 */
label_8009DDB0:;
    cpu->lr = 0x8009DDB4u;   /* continuation of the call at 8009DDB0 */
    return 0x800D59B8u;
label_8009DDCC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[24] = 1u;   /* li r24,1 */
label_8009DDD0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r24, 0 */
label_8009DDD4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DDE0;   /* 12, 2, 0x8009DDE0 */
label_8009DDD8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[23] + (u32)(s32)4);   /* lwz r21,4(r23) */
label_8009DDDC:;
    goto label_8009DDF8;   /* b 0x8009DDF8 */
label_8009DDE0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)4);   /* lwz r0,4(r29) */
label_8009DDE4:;
    cpu->gpr[3] = cpu->gpr[0] + cpu->gpr[25];   /* add r3, r0, r25 */
label_8009DDE8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r3,8(r3) */
label_8009DDEC:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009DDF0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DDF8;   /* 12, 2, 0x8009DDF8 */
label_8009DDF4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r21,4(r3) */
label_8009DDF8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(11u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 11 */
label_8009DDFC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DE18;   /* 4, 2, 0x8009DE18 */
label_8009DE00:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_8009DE04:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)40);   /* lwz r0,40(r3) */
label_8009DE08:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009DE0C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DE18;   /* 12, 2, 0x8009DE18 */
label_8009DE10:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_8009DE14:;
    cpu->gpr[21] = cpu->gpr[3] + 64u;   /* addi r21,r3,64 */
label_8009DE18:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[21]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r21, 0 */
label_8009DE1C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DE28;   /* 4, 2, 0x8009DE28 */
label_8009DE20:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_8009DE24:;
    cpu->gpr[21] = cpu->gpr[3] + 16u;   /* addi r21,r3,16 */
label_8009DE28:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
label_8009DE2C:;
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
label_8009DE30:;
    cpu->gpr[5] = cpu->gpr[21];   /* or r5, r21, r21 */
label_8009DE34:;
    cpu->lr = 0x8009DE38u;   /* continuation of the call at 8009DE34 */
    return 0x800763C0u;
label_8009DE38:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[27] = cpu->gpr[27] + 1u;   /* addi r27,r27,1 */
label_8009DE3C:;
    cpu->gpr[25] = cpu->gpr[25] + 12u;   /* addi r25,r25,12 */
label_8009DE40:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r0,0(r29) */
label_8009DE44:;
    { u32 val_a = (u32)(cpu->gpr[27]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r27, r0 */
label_8009DE48:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009DD08u;   /* loop yield: hand the head back */
        goto label_8009DD08;
    }   /* 12, 0, 0x8009DD08 */
label_8009DE4C:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)20; for (u32 k = 21u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 21u)); }   /* lmw r21, 20(r1) */
label_8009DE50:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r0,68(r1) */
label_8009DE54:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8009DE58:;
    cpu->gpr[1] = cpu->gpr[1] + 64u;   /* addi r1,r1,64 */
label_8009DE5C:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8009DDB4(CPUState* cpu) {
    goto label_8009DDB4;   /* the region is a graph: enter at the row's pc */
label_8009DDB4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009DDB8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DDD0;   /* 4, 2, 0x8009DDD0 */
label_8009DDBC:;
    cpu->gpr[3] = cpu->gpr[22] + 32u;   /* addi r3,r22,32 */
label_8009DDC0:;
    cpu->lr = 0x8009DDC4u;   /* continuation of the call at 8009DDC0 */
    return 0x80473EFCu;
label_8009DDD0:;
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r24, 0 */
label_8009DDD4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DDE0;   /* 12, 2, 0x8009DDE0 */
label_8009DDD8:;
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[23] + (u32)(s32)4);   /* lwz r21,4(r23) */
label_8009DDDC:;
    goto label_8009DDF8;   /* b 0x8009DDF8 */
label_8009DDE0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)4);   /* lwz r0,4(r29) */
label_8009DDE4:;
    cpu->gpr[3] = cpu->gpr[0] + cpu->gpr[25];   /* add r3, r0, r25 */
label_8009DDE8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r3,8(r3) */
label_8009DDEC:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009DDF0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DDF8;   /* 12, 2, 0x8009DDF8 */
label_8009DDF4:;
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r21,4(r3) */
label_8009DDF8:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(11u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 11 */
label_8009DDFC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DE18;   /* 4, 2, 0x8009DE18 */
label_8009DE00:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_8009DE04:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)40);   /* lwz r0,40(r3) */
label_8009DE08:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009DE0C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DE18;   /* 12, 2, 0x8009DE18 */
label_8009DE10:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_8009DE14:;
    cpu->gpr[21] = cpu->gpr[3] + 64u;   /* addi r21,r3,64 */
label_8009DE18:;
    { s32 val_a = (s32)(cpu->gpr[21]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r21, 0 */
label_8009DE1C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DE28;   /* 4, 2, 0x8009DE28 */
label_8009DE20:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_8009DE24:;
    cpu->gpr[21] = cpu->gpr[3] + 16u;   /* addi r21,r3,16 */
label_8009DE28:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
label_8009DE2C:;
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
label_8009DE30:;
    cpu->gpr[5] = cpu->gpr[21];   /* or r5, r21, r21 */
label_8009DE34:;
    cpu->lr = 0x8009DE38u;   /* continuation of the call at 8009DE34 */
    return 0x800763C0u;
}

u32 tls_native_fn_8009DDC4(CPUState* cpu) {
    goto label_8009DDC4;   /* the region is a graph: enter at the row's pc */
label_8009DDC4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 3 */
label_8009DDC8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DDD0;   /* 4, 2, 0x8009DDD0 */
label_8009DDCC:;
    cpu->gpr[24] = 1u;   /* li r24,1 */
label_8009DDD0:;
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r24, 0 */
label_8009DDD4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DDE0;   /* 12, 2, 0x8009DDE0 */
label_8009DDD8:;
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[23] + (u32)(s32)4);   /* lwz r21,4(r23) */
label_8009DDDC:;
    goto label_8009DDF8;   /* b 0x8009DDF8 */
label_8009DDE0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)4);   /* lwz r0,4(r29) */
label_8009DDE4:;
    cpu->gpr[3] = cpu->gpr[0] + cpu->gpr[25];   /* add r3, r0, r25 */
label_8009DDE8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r3,8(r3) */
label_8009DDEC:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009DDF0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DDF8;   /* 12, 2, 0x8009DDF8 */
label_8009DDF4:;
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r21,4(r3) */
label_8009DDF8:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(11u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 11 */
label_8009DDFC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DE18;   /* 4, 2, 0x8009DE18 */
label_8009DE00:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_8009DE04:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)40);   /* lwz r0,40(r3) */
label_8009DE08:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009DE0C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DE18;   /* 12, 2, 0x8009DE18 */
label_8009DE10:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_8009DE14:;
    cpu->gpr[21] = cpu->gpr[3] + 64u;   /* addi r21,r3,64 */
label_8009DE18:;
    { s32 val_a = (s32)(cpu->gpr[21]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r21, 0 */
label_8009DE1C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DE28;   /* 4, 2, 0x8009DE28 */
label_8009DE20:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_8009DE24:;
    cpu->gpr[21] = cpu->gpr[3] + 16u;   /* addi r21,r3,16 */
label_8009DE28:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
label_8009DE2C:;
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
label_8009DE30:;
    cpu->gpr[5] = cpu->gpr[21];   /* or r5, r21, r21 */
label_8009DE34:;
    cpu->lr = 0x8009DE38u;   /* continuation of the call at 8009DE34 */
    return 0x800763C0u;
}

u32 tls_native_fn_8009DE38(CPUState* cpu) {
    goto label_8009DE38;   /* the region is a graph: enter at the row's pc */
label_8009DD08:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)4);   /* lwz r0,4(r29) */
label_8009DD0C:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[25] + cpu->gpr[0]);   /* lwzx r30, r25, r0 */
label_8009DD10:;
    cpu->gpr[6] = cpu->gpr[0] + cpu->gpr[25];   /* add r6, r0, r25 */
label_8009DD14:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)4);   /* lwz r31,4(r6) */
label_8009DD18:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(11u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 11 */
label_8009DD1C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DE38;   /* 4, 2, 0x8009DE38 */
label_8009DD20:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[5] = (u32)((s32)cpu->gpr[28] * 24);   /* mulli r5, r28, 24 */
label_8009DD24:;
    cpu->gpr[4] = mem_read8(cpu, cpu->gpr[26] + (u32)(s32)74);   /* lbz r4,74(r26) */
label_8009DD28:;
    goto label_8009DD34;   /* b 0x8009DD34 */
label_8009DD2C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[5] + 24u;   /* addi r5,r5,24 */
label_8009DD30:;
    cpu->gpr[28] = cpu->gpr[28] + 1u;   /* addi r28,r28,1 */
label_8009DD34:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r28, r4 */
label_8009DD38:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8009DD54;   /* 4, 0, 0x8009DD54 */
label_8009DD3C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)12);   /* lwz r0,12(r26) */
label_8009DD40:;
    cpu->gpr[3] = cpu->gpr[0] + cpu->gpr[5];   /* add r3, r0, r5 */
label_8009DD44:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lbz r0,16(r3) */
label_8009DD48:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r0, r0 */
label_8009DD4C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[30]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r30 */
label_8009DD50:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009DD2Cu;   /* loop yield: hand the head back */
        goto label_8009DD2C;
    }   /* 12, 0, 0x8009DD2C */
label_8009DD54:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r28, r4 */
label_8009DD58:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8009DD80;   /* 4, 0, 0x8009DD80 */
label_8009DD5C:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[28] * 24);   /* mulli r0, r28, 24 */
label_8009DD60:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)12);   /* lwz r3,12(r26) */
label_8009DD64:;
    cpu->gpr[23] = cpu->gpr[3] + cpu->gpr[0];   /* add r23, r3, r0 */
label_8009DD68:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[23] + (u32)(s32)16);   /* lbz r0,16(r23) */
label_8009DD6C:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r0, r0 */
label_8009DD70:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r30, r0 */
label_8009DD74:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DD80;   /* 4, 2, 0x8009DD80 */
label_8009DD78:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[28] = cpu->gpr[28] + 1u;   /* addi r28,r28,1 */
label_8009DD7C:;
    goto label_8009DD84;   /* b 0x8009DD84 */
label_8009DD80:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[23] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)8);   /* lwz r23,8(r6) */
label_8009DD84:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[23]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r23, 0 */
label_8009DD88:;
    cpu->gpr[21] = 0u;   /* li r21,0 */
label_8009DD8C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DDF8;   /* 12, 2, 0x8009DDF8 */
label_8009DD90:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[22] = mem_read32(cpu, cpu->gpr[23] + (u32)(s32)4);   /* lwz r22,4(r23) */
label_8009DD94:;
    { s32 val_a = (s32)(cpu->gpr[22]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r22, 0 */
label_8009DD98:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DDE0;   /* 12, 2, 0x8009DDE0 */
label_8009DD9C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)40);   /* lwz r0,40(r22) */
label_8009DDA0:;
    cpu->gpr[24] = 0u;   /* li r24,0 */
label_8009DDA4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009DDA8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DDCC;   /* 4, 2, 0x8009DDCC */
label_8009DDAC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[22];   /* or r3, r22, r22 */
label_8009DDB0:;
    cpu->lr = 0x8009DDB4u;   /* continuation of the call at 8009DDB0 */
    return 0x800D59B8u;
label_8009DDCC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[24] = 1u;   /* li r24,1 */
label_8009DDD0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r24, 0 */
label_8009DDD4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DDE0;   /* 12, 2, 0x8009DDE0 */
label_8009DDD8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[23] + (u32)(s32)4);   /* lwz r21,4(r23) */
label_8009DDDC:;
    goto label_8009DDF8;   /* b 0x8009DDF8 */
label_8009DDE0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)4);   /* lwz r0,4(r29) */
label_8009DDE4:;
    cpu->gpr[3] = cpu->gpr[0] + cpu->gpr[25];   /* add r3, r0, r25 */
label_8009DDE8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r3,8(r3) */
label_8009DDEC:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009DDF0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DDF8;   /* 12, 2, 0x8009DDF8 */
label_8009DDF4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r21,4(r3) */
label_8009DDF8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(11u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 11 */
label_8009DDFC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DE18;   /* 4, 2, 0x8009DE18 */
label_8009DE00:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_8009DE04:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)40);   /* lwz r0,40(r3) */
label_8009DE08:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009DE0C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DE18;   /* 12, 2, 0x8009DE18 */
label_8009DE10:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_8009DE14:;
    cpu->gpr[21] = cpu->gpr[3] + 64u;   /* addi r21,r3,64 */
label_8009DE18:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[21]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r21, 0 */
label_8009DE1C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DE28;   /* 4, 2, 0x8009DE28 */
label_8009DE20:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_8009DE24:;
    cpu->gpr[21] = cpu->gpr[3] + 16u;   /* addi r21,r3,16 */
label_8009DE28:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
label_8009DE2C:;
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
label_8009DE30:;
    cpu->gpr[5] = cpu->gpr[21];   /* or r5, r21, r21 */
label_8009DE34:;
    cpu->lr = 0x8009DE38u;   /* continuation of the call at 8009DE34 */
    return 0x800763C0u;
label_8009DE38:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[27] = cpu->gpr[27] + 1u;   /* addi r27,r27,1 */
label_8009DE3C:;
    cpu->gpr[25] = cpu->gpr[25] + 12u;   /* addi r25,r25,12 */
label_8009DE40:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r0,0(r29) */
label_8009DE44:;
    { u32 val_a = (u32)(cpu->gpr[27]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r27, r0 */
label_8009DE48:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009DD08u;   /* loop yield: hand the head back */
        goto label_8009DD08;
    }   /* 12, 0, 0x8009DD08 */
label_8009DE4C:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)20; for (u32 k = 21u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 21u)); }   /* lmw r21, 20(r1) */
label_8009DE50:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r0,68(r1) */
label_8009DE54:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8009DE58:;
    cpu->gpr[1] = cpu->gpr[1] + 64u;   /* addi r1,r1,64 */
label_8009DE5C:;
    return cpu->lr;   /* blr */
}
