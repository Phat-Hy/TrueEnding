/* Port of fn_800BEDA8 (0x800BEDA8, game_model.c) - 2 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800BEDA8  tls_native_fn_800BEDA8  pc  none  0x80006648	0x800BEDE4   # piece 0
// PORT-ROW: 0x800BEDE4  tls_native_fn_800BEDE4  pc  none  ret:1060,yield:0x800BEE04,yield:0x800BEED8,yield:0x800BEF08,yield:0x800BEFE8,yield:0x800BF09C   # piece 1 (returns the caller's lr from r1+1060 - 4 columns?)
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

u32 tls_native_fn_800BEDA8(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-1056; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -1056(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)1060, cpu->gpr[0]);   /* stw r0,1060(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)1052, cpu->gpr[31]);   /* stw r31,1052(r1) */
    cpu->gpr[31] = cpu->gpr[6];   /* or r31, r6, r6 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)1048, cpu->gpr[30]);   /* stw r30,1048(r1) */
    cpu->gpr[30] = cpu->gpr[5];   /* or r30, r5, r5 */
    cpu->gpr[5] = 1024u;   /* li r5,1024 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)1044, cpu->gpr[29]);   /* stw r29,1044(r1) */
    cpu->gpr[29] = cpu->gpr[4];   /* or r29, r4, r4 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)1040, cpu->gpr[28]);   /* stw r28,1040(r1) */
    cpu->gpr[28] = cpu->gpr[3];   /* or r28, r3, r3 */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
    cpu->lr = 0x800BEDE4u;
    return 0x80006648u;
}

u32 tls_native_fn_800BEDE4(CPUState* cpu) {
    goto label_800BEDE4;   /* the region is a graph: enter at the row's pc */
label_800BEDE4:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 0 */
label_800BEDE8:;
    cpu->gpr[8] = cpu->gpr[29];   /* or r8, r29, r29 */
label_800BEDEC:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_800BEDF0:;
    cpu->gpr[4] = cpu->gpr[1] + 8u;   /* addi r4,r1,8 */
label_800BEDF4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800BEEF8;   /* 12, 2, 0x800BEEF8 */
label_800BEDF8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[31], 29) & 0x1FFFFFFFu;   /* rlwinm. r0, r31, 29, 3, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800BEDFC:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_800BEE00:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800BEED4;   /* 12, 2, 0x800BEED4 */
label_800BEE04:;
    cpu->downcount -= 50u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)0);   /* lwz r7,0(r8) */
label_800BEE08:;
    { u32 sh = cpu->gpr[28] & 63u; cpu->gpr[6] = (sh > 31u) ? 0u : (cpu->gpr[7] >> sh); }   /* srw r6, r7, r28 */
label_800BEE0C:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)8);   /* lwz r7,8(r8) */
label_800BEE10:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[6], 2) & 0x000003FCu;   /* rlwinm r5, r6, 2, 22, 29 */
label_800BEE14:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[5]);   /* lwzx r3, r4, r5 */
label_800BEE18:;
    { u32 sh = cpu->gpr[28] & 63u; cpu->gpr[6] = (sh > 31u) ? 0u : (cpu->gpr[7] >> sh); }   /* srw r6, r7, r28 */
label_800BEE1C:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)16);   /* lwz r7,16(r8) */
label_800BEE20:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_800BEE24:;
    mem_write32(cpu, cpu->gpr[4] + cpu->gpr[5], cpu->gpr[0]);   /* stwx r0, r4, r5 */
label_800BEE28:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[6], 2) & 0x000003FCu;   /* rlwinm r5, r6, 2, 22, 29 */
label_800BEE2C:;
    { u32 sh = cpu->gpr[28] & 63u; cpu->gpr[6] = (sh > 31u) ? 0u : (cpu->gpr[7] >> sh); }   /* srw r6, r7, r28 */
label_800BEE30:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[5]);   /* lwzx r3, r4, r5 */
label_800BEE34:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)24);   /* lwz r7,24(r8) */
label_800BEE38:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_800BEE3C:;
    mem_write32(cpu, cpu->gpr[4] + cpu->gpr[5], cpu->gpr[0]);   /* stwx r0, r4, r5 */
label_800BEE40:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[6], 2) & 0x000003FCu;   /* rlwinm r5, r6, 2, 22, 29 */
label_800BEE44:;
    { u32 sh = cpu->gpr[28] & 63u; cpu->gpr[6] = (sh > 31u) ? 0u : (cpu->gpr[7] >> sh); }   /* srw r6, r7, r28 */
label_800BEE48:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[5]);   /* lwzx r3, r4, r5 */
label_800BEE4C:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)32);   /* lwz r7,32(r8) */
label_800BEE50:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_800BEE54:;
    mem_write32(cpu, cpu->gpr[4] + cpu->gpr[5], cpu->gpr[0]);   /* stwx r0, r4, r5 */
label_800BEE58:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[6], 2) & 0x000003FCu;   /* rlwinm r5, r6, 2, 22, 29 */
label_800BEE5C:;
    { u32 sh = cpu->gpr[28] & 63u; cpu->gpr[6] = (sh > 31u) ? 0u : (cpu->gpr[7] >> sh); }   /* srw r6, r7, r28 */
label_800BEE60:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[5]);   /* lwzx r3, r4, r5 */
label_800BEE64:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)40);   /* lwz r7,40(r8) */
label_800BEE68:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_800BEE6C:;
    mem_write32(cpu, cpu->gpr[4] + cpu->gpr[5], cpu->gpr[0]);   /* stwx r0, r4, r5 */
label_800BEE70:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[6], 2) & 0x000003FCu;   /* rlwinm r5, r6, 2, 22, 29 */
label_800BEE74:;
    { u32 sh = cpu->gpr[28] & 63u; cpu->gpr[6] = (sh > 31u) ? 0u : (cpu->gpr[7] >> sh); }   /* srw r6, r7, r28 */
label_800BEE78:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[5]);   /* lwzx r3, r4, r5 */
label_800BEE7C:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)48);   /* lwz r7,48(r8) */
label_800BEE80:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_800BEE84:;
    mem_write32(cpu, cpu->gpr[4] + cpu->gpr[5], cpu->gpr[0]);   /* stwx r0, r4, r5 */
label_800BEE88:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[6], 2) & 0x000003FCu;   /* rlwinm r5, r6, 2, 22, 29 */
label_800BEE8C:;
    { u32 sh = cpu->gpr[28] & 63u; cpu->gpr[6] = (sh > 31u) ? 0u : (cpu->gpr[7] >> sh); }   /* srw r6, r7, r28 */
label_800BEE90:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[5]);   /* lwzx r3, r4, r5 */
label_800BEE94:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)56);   /* lwz r7,56(r8) */
label_800BEE98:;
    cpu->gpr[8] = cpu->gpr[8] + 64u;   /* addi r8,r8,64 */
label_800BEE9C:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_800BEEA0:;
    mem_write32(cpu, cpu->gpr[4] + cpu->gpr[5], cpu->gpr[0]);   /* stwx r0, r4, r5 */
label_800BEEA4:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[6], 2) & 0x000003FCu;   /* rlwinm r5, r6, 2, 22, 29 */
label_800BEEA8:;
    { u32 sh = cpu->gpr[28] & 63u; cpu->gpr[6] = (sh > 31u) ? 0u : (cpu->gpr[7] >> sh); }   /* srw r6, r7, r28 */
label_800BEEAC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[5]);   /* lwzx r3, r4, r5 */
label_800BEEB0:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_800BEEB4:;
    mem_write32(cpu, cpu->gpr[4] + cpu->gpr[5], cpu->gpr[0]);   /* stwx r0, r4, r5 */
label_800BEEB8:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[6], 2) & 0x000003FCu;   /* rlwinm r5, r6, 2, 22, 29 */
label_800BEEBC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[5]);   /* lwzx r3, r4, r5 */
label_800BEEC0:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_800BEEC4:;
    mem_write32(cpu, cpu->gpr[4] + cpu->gpr[5], cpu->gpr[0]);   /* stwx r0, r4, r5 */
label_800BEEC8:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800BEE04u;   /* loop yield: hand the head back */
        goto label_800BEE04;
    }   /* 16, 0, 0x800BEE04 */
label_800BEECC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31] & 0x00000007u;   /* andi. r3, r31, 0x0007 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[3]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800BEED0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800BEEF8;   /* 12, 2, 0x800BEEF8 */
label_800BEED4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->ctr = cpu->gpr[3];   /* mtctr r3 */
label_800BEED8:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)0);   /* lwz r7,0(r8) */
label_800BEEDC:;
    cpu->gpr[8] = cpu->gpr[8] + 8u;   /* addi r8,r8,8 */
label_800BEEE0:;
    { u32 sh = cpu->gpr[28] & 63u; cpu->gpr[6] = (sh > 31u) ? 0u : (cpu->gpr[7] >> sh); }   /* srw r6, r7, r28 */
label_800BEEE4:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[6], 2) & 0x000003FCu;   /* rlwinm r5, r6, 2, 22, 29 */
label_800BEEE8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[5]);   /* lwzx r3, r4, r5 */
label_800BEEEC:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_800BEEF0:;
    mem_write32(cpu, cpu->gpr[4] + cpu->gpr[5], cpu->gpr[0]);   /* stwx r0, r4, r5 */
label_800BEEF4:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800BEED8u;   /* loop yield: hand the head back */
        goto label_800BEED8;
    }   /* 16, 0, 0x800BEED8 */
label_800BEEF8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 16u;   /* li r0,16 */
label_800BEEFC:;
    cpu->gpr[4] = cpu->gpr[1] + 8u;   /* addi r4,r1,8 */
label_800BEF00:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800BEF04:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_800BEF08:;
    cpu->downcount -= 50u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r0,0(r4) */
label_800BEF0C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r4) */
label_800BEF10:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
label_800BEF14:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r0,4(r4) */
label_800BEF18:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)4, cpu->gpr[3]);   /* stw r3,4(r4) */
label_800BEF1C:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
label_800BEF20:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lwz r0,8(r4) */
label_800BEF24:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)8, cpu->gpr[3]);   /* stw r3,8(r4) */
label_800BEF28:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
label_800BEF2C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)12);   /* lwz r0,12(r4) */
label_800BEF30:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)12, cpu->gpr[3]);   /* stw r3,12(r4) */
label_800BEF34:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
label_800BEF38:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)16);   /* lwz r0,16(r4) */
label_800BEF3C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)16, cpu->gpr[3]);   /* stw r3,16(r4) */
label_800BEF40:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
label_800BEF44:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)20);   /* lwz r0,20(r4) */
label_800BEF48:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)20, cpu->gpr[3]);   /* stw r3,20(r4) */
label_800BEF4C:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
label_800BEF50:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)24);   /* lwz r0,24(r4) */
label_800BEF54:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)24, cpu->gpr[3]);   /* stw r3,24(r4) */
label_800BEF58:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
label_800BEF5C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)28);   /* lwz r0,28(r4) */
label_800BEF60:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)28, cpu->gpr[3]);   /* stw r3,28(r4) */
label_800BEF64:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
label_800BEF68:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)32);   /* lwz r0,32(r4) */
label_800BEF6C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)32, cpu->gpr[3]);   /* stw r3,32(r4) */
label_800BEF70:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
label_800BEF74:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)36);   /* lwz r0,36(r4) */
label_800BEF78:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)36, cpu->gpr[3]);   /* stw r3,36(r4) */
label_800BEF7C:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
label_800BEF80:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)40);   /* lwz r0,40(r4) */
label_800BEF84:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)40, cpu->gpr[3]);   /* stw r3,40(r4) */
label_800BEF88:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
label_800BEF8C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)44);   /* lwz r0,44(r4) */
label_800BEF90:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)44, cpu->gpr[3]);   /* stw r3,44(r4) */
label_800BEF94:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
label_800BEF98:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)48);   /* lwz r0,48(r4) */
label_800BEF9C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)48, cpu->gpr[3]);   /* stw r3,48(r4) */
label_800BEFA0:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
label_800BEFA4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)52);   /* lwz r0,52(r4) */
label_800BEFA8:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)52, cpu->gpr[3]);   /* stw r3,52(r4) */
label_800BEFAC:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
label_800BEFB0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)56);   /* lwz r0,56(r4) */
label_800BEFB4:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)56, cpu->gpr[3]);   /* stw r3,56(r4) */
label_800BEFB8:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
label_800BEFBC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)60);   /* lwz r0,60(r4) */
label_800BEFC0:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)60, cpu->gpr[3]);   /* stw r3,60(r4) */
label_800BEFC4:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
label_800BEFC8:;
    cpu->gpr[4] = cpu->gpr[4] + 64u;   /* addi r4,r4,64 */
label_800BEFCC:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800BEF08u;   /* loop yield: hand the head back */
        goto label_800BEF08;
    }   /* 16, 0, 0x800BEF08 */
label_800BEFD0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 0 */
label_800BEFD4:;
    cpu->gpr[5] = cpu->gpr[1] + 8u;   /* addi r5,r1,8 */
label_800BEFD8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800BF0CC;   /* 12, 2, 0x800BF0CC */
label_800BEFDC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[31], 30) & 0x3FFFFFFFu;   /* rlwinm. r0, r31, 30, 2, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800BEFE0:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_800BEFE4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800BF098;   /* 12, 2, 0x800BF098 */
label_800BEFE8:;
    cpu->downcount -= 42u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r7,0(r29) */
label_800BEFEC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)4);   /* lwz r0,4(r29) */
label_800BEFF0:;
    { u32 sh = cpu->gpr[28] & 63u; cpu->gpr[3] = (sh > 31u) ? 0u : (cpu->gpr[7] >> sh); }   /* srw r3, r7, r28 */
label_800BEFF4:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[3], 2) & 0x000003FCu;   /* rlwinm r6, r3, 2, 22, 29 */
label_800BEFF8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + cpu->gpr[6]);   /* lwzx r3, r5, r6 */
label_800BEFFC:;
    cpu->gpr[4] = cpu->gpr[3] + 1u;   /* addi r4,r3,1 */
label_800BF000:;
    mem_write32(cpu, cpu->gpr[5] + cpu->gpr[6], cpu->gpr[4]);   /* stwx r4, r5, r6 */
label_800BF004:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 3) & 0xFFFFFFF8u;   /* rlwinm r3, r3, 3, 0, 28 */
label_800BF008:;
    { u32 ea = cpu->gpr[3] + cpu->gpr[30]; mem_write32(cpu, ea, cpu->gpr[7]); cpu->gpr[3] = ea; }   /* stwux r7, r3, r30 */
label_800BF00C:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r7,8(r29) */
label_800BF010:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r3) */
label_800BF014:;
    { u32 sh = cpu->gpr[28] & 63u; cpu->gpr[3] = (sh > 31u) ? 0u : (cpu->gpr[7] >> sh); }   /* srw r3, r7, r28 */
label_800BF018:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)12);   /* lwz r0,12(r29) */
label_800BF01C:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[3], 2) & 0x000003FCu;   /* rlwinm r6, r3, 2, 22, 29 */
label_800BF020:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + cpu->gpr[6]);   /* lwzx r3, r5, r6 */
label_800BF024:;
    cpu->gpr[4] = cpu->gpr[3] + 1u;   /* addi r4,r3,1 */
label_800BF028:;
    mem_write32(cpu, cpu->gpr[5] + cpu->gpr[6], cpu->gpr[4]);   /* stwx r4, r5, r6 */
label_800BF02C:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 3) & 0xFFFFFFF8u;   /* rlwinm r3, r3, 3, 0, 28 */
label_800BF030:;
    { u32 ea = cpu->gpr[3] + cpu->gpr[30]; mem_write32(cpu, ea, cpu->gpr[7]); cpu->gpr[3] = ea; }   /* stwux r7, r3, r30 */
label_800BF034:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)16);   /* lwz r7,16(r29) */
label_800BF038:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r3) */
label_800BF03C:;
    { u32 sh = cpu->gpr[28] & 63u; cpu->gpr[3] = (sh > 31u) ? 0u : (cpu->gpr[7] >> sh); }   /* srw r3, r7, r28 */
label_800BF040:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)20);   /* lwz r0,20(r29) */
label_800BF044:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[3], 2) & 0x000003FCu;   /* rlwinm r6, r3, 2, 22, 29 */
label_800BF048:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + cpu->gpr[6]);   /* lwzx r3, r5, r6 */
label_800BF04C:;
    cpu->gpr[4] = cpu->gpr[3] + 1u;   /* addi r4,r3,1 */
label_800BF050:;
    mem_write32(cpu, cpu->gpr[5] + cpu->gpr[6], cpu->gpr[4]);   /* stwx r4, r5, r6 */
label_800BF054:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 3) & 0xFFFFFFF8u;   /* rlwinm r3, r3, 3, 0, 28 */
label_800BF058:;
    { u32 ea = cpu->gpr[3] + cpu->gpr[30]; mem_write32(cpu, ea, cpu->gpr[7]); cpu->gpr[3] = ea; }   /* stwux r7, r3, r30 */
label_800BF05C:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r7,24(r29) */
label_800BF060:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r3) */
label_800BF064:;
    { u32 sh = cpu->gpr[28] & 63u; cpu->gpr[3] = (sh > 31u) ? 0u : (cpu->gpr[7] >> sh); }   /* srw r3, r7, r28 */
label_800BF068:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)28);   /* lwz r0,28(r29) */
label_800BF06C:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[3], 2) & 0x000003FCu;   /* rlwinm r6, r3, 2, 22, 29 */
label_800BF070:;
    cpu->gpr[29] = cpu->gpr[29] + 32u;   /* addi r29,r29,32 */
label_800BF074:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + cpu->gpr[6]);   /* lwzx r3, r5, r6 */
label_800BF078:;
    cpu->gpr[4] = cpu->gpr[3] + 1u;   /* addi r4,r3,1 */
label_800BF07C:;
    mem_write32(cpu, cpu->gpr[5] + cpu->gpr[6], cpu->gpr[4]);   /* stwx r4, r5, r6 */
label_800BF080:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 3) & 0xFFFFFFF8u;   /* rlwinm r3, r3, 3, 0, 28 */
label_800BF084:;
    { u32 ea = cpu->gpr[3] + cpu->gpr[30]; mem_write32(cpu, ea, cpu->gpr[7]); cpu->gpr[3] = ea; }   /* stwux r7, r3, r30 */
label_800BF088:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r3) */
label_800BF08C:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800BEFE8u;   /* loop yield: hand the head back */
        goto label_800BEFE8;
    }   /* 16, 0, 0x800BEFE8 */
label_800BF090:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] & 0x00000003u;   /* andi. r31, r31, 0x0003 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[31]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800BF094:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800BF0CC;   /* 12, 2, 0x800BF0CC */
label_800BF098:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->ctr = cpu->gpr[31];   /* mtctr r31 */
label_800BF09C:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r7,0(r29) */
label_800BF0A0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)4);   /* lwz r0,4(r29) */
label_800BF0A4:;
    cpu->gpr[29] = cpu->gpr[29] + 8u;   /* addi r29,r29,8 */
label_800BF0A8:;
    { u32 sh = cpu->gpr[28] & 63u; cpu->gpr[3] = (sh > 31u) ? 0u : (cpu->gpr[7] >> sh); }   /* srw r3, r7, r28 */
label_800BF0AC:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[3], 2) & 0x000003FCu;   /* rlwinm r6, r3, 2, 22, 29 */
label_800BF0B0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + cpu->gpr[6]);   /* lwzx r3, r5, r6 */
label_800BF0B4:;
    cpu->gpr[4] = cpu->gpr[3] + 1u;   /* addi r4,r3,1 */
label_800BF0B8:;
    mem_write32(cpu, cpu->gpr[5] + cpu->gpr[6], cpu->gpr[4]);   /* stwx r4, r5, r6 */
label_800BF0BC:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 3) & 0xFFFFFFF8u;   /* rlwinm r3, r3, 3, 0, 28 */
label_800BF0C0:;
    { u32 ea = cpu->gpr[3] + cpu->gpr[30]; mem_write32(cpu, ea, cpu->gpr[7]); cpu->gpr[3] = ea; }   /* stwux r7, r3, r30 */
label_800BF0C4:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r3) */
label_800BF0C8:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800BF09Cu;   /* loop yield: hand the head back */
        goto label_800BF09C;
    }   /* 16, 0, 0x800BF09C */
label_800BF0CC:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)1060);   /* lwz r0,1060(r1) */
label_800BF0D0:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)1052);   /* lwz r31,1052(r1) */
label_800BF0D4:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)1048);   /* lwz r30,1048(r1) */
label_800BF0D8:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)1044);   /* lwz r29,1044(r1) */
label_800BF0DC:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)1040);   /* lwz r28,1040(r1) */
label_800BF0E0:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800BF0E4:;
    cpu->gpr[1] = cpu->gpr[1] + 1056u;   /* addi r1,r1,1056 */
label_800BF0E8:;
    return cpu->lr;   /* blr */
}
