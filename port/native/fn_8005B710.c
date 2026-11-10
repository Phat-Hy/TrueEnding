/* Port of talk_parseDialogue (0x8005B710, game_talk.c) - 2 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8005B710  tls_native_fn_8005B710  pc  none  0x80006648	0x8005B734   # piece 0
// PORT-ROW: 0x8005B734  tls_native_fn_8005B734  pc  none  ret:20,yield:0x8005B750,yield:0x8005B850,yield:0x8005B858,yield:0x8005B8B4   # piece 1 (returns the caller's lr from r1+20 - 4 columns?)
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

u32 tls_native_fn_8005B710(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 3072u;   /* li r5,3072 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
    cpu->gpr[3] = cpu->gpr[3] + 16u;   /* addi r3,r3,16 */
    cpu->lr = 0x8005B734u;
    return 0x80006648u;
}

u32 tls_native_fn_8005B734(CPUState* cpu) {
    goto label_8005B734;   /* the region is a graph: enter at the row's pc */
label_8005B734:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[10] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)12);   /* lwz r10,12(r31) */
label_8005B738:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_8005B73C:;
    cpu->gpr[8] = 1u;   /* li r8,1 */
label_8005B740:;
    cpu->gpr[9] = 0u;   /* li r9,0 */
label_8005B744:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[10], 1) & 0xFFFFFFFEu;   /* rlwinm r4, r10, 1, 0, 30 */
label_8005B748:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8005B74C:;
    goto label_8005B80C;   /* b 0x8005B80C */
label_8005B750:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_8005B754:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8005B7B0;   /* 12, 2, 0x8005B7B0 */
label_8005B758:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r0,4(r31) */
label_8005B75C:;
    cpu->gpr[6] = mem_read16(cpu, cpu->gpr[4] + cpu->gpr[0]);   /* lhzx r6, r4, r0 */
label_8005B760:;
    cpu->gpr[5] = cpu->gpr[0] + cpu->gpr[4];   /* add r5, r0, r4 */
label_8005B764:;
    { u32 val_a = (u32)(cpu->gpr[6]); u32 val_b = (u32)(34u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r6, 0x0022 */
label_8005B768:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8005B79C;   /* 4, 2, 0x8005B79C */
label_8005B76C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read16(cpu, cpu->gpr[5] + (u32)(s32)2);   /* lhz r0,2(r5) */
label_8005B770:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(34u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0022 */
label_8005B774:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8005B794;   /* 4, 2, 0x8005B794 */
label_8005B778:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[31] + cpu->gpr[3];   /* add r5, r31, r3 */
label_8005B77C:;
    cpu->gpr[4] = cpu->gpr[4] + 2u;   /* addi r4,r4,2 */
label_8005B780:;
    mem_write16(cpu, cpu->gpr[5] + (u32)(s32)16, (u16)cpu->gpr[6]);   /* sth r6,16(r5) */
label_8005B784:;
    cpu->gpr[9] = cpu->gpr[9] + 1u;   /* addi r9,r9,1 */
label_8005B788:;
    cpu->gpr[3] = cpu->gpr[3] + 2u;   /* addi r3,r3,2 */
label_8005B78C:;
    cpu->gpr[10] = cpu->gpr[10] + 1u;   /* addi r10,r10,1 */
label_8005B790:;
    goto label_8005B804;   /* b 0x8005B804 */
label_8005B794:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_8005B798:;
    goto label_8005B804;   /* b 0x8005B804 */
label_8005B79C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[31] + cpu->gpr[3];   /* add r5, r31, r3 */
label_8005B7A0:;
    cpu->gpr[3] = cpu->gpr[3] + 2u;   /* addi r3,r3,2 */
label_8005B7A4:;
    mem_write16(cpu, cpu->gpr[5] + (u32)(s32)16, (u16)cpu->gpr[6]);   /* sth r6,16(r5) */
label_8005B7A8:;
    cpu->gpr[9] = cpu->gpr[9] + 1u;   /* addi r9,r9,1 */
label_8005B7AC:;
    goto label_8005B804;   /* b 0x8005B804 */
label_8005B7B0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r5,4(r31) */
label_8005B7B4:;
    cpu->gpr[0] = mem_read16(cpu, cpu->gpr[5] + cpu->gpr[4]);   /* lhzx r0, r5, r4 */
label_8005B7B8:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(34u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0022 */
label_8005B7BC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8005B7C8;   /* 4, 2, 0x8005B7C8 */
label_8005B7C0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[7] = 1u;   /* li r7,1 */
label_8005B7C4:;
    goto label_8005B804;   /* b 0x8005B804 */
label_8005B7C8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(44u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x002C */
label_8005B7CC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8005B7E0;   /* 4, 2, 0x8005B7E0 */
label_8005B7D0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[10] + 1u;   /* addi r0,r10,1 */
label_8005B7D4:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r31) */
label_8005B7D8:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_8005B7DC:;
    goto label_8005B818;   /* b 0x8005B818 */
label_8005B7E0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(13u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x000D */
label_8005B7E4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8005B7F4;   /* 4, 2, 0x8005B7F4 */
label_8005B7E8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)12, cpu->gpr[10]);   /* stw r10,12(r31) */
label_8005B7EC:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_8005B7F0:;
    goto label_8005B818;   /* b 0x8005B818 */
label_8005B7F4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[31] + cpu->gpr[3];   /* add r5, r31, r3 */
label_8005B7F8:;
    cpu->gpr[3] = cpu->gpr[3] + 2u;   /* addi r3,r3,2 */
label_8005B7FC:;
    mem_write16(cpu, cpu->gpr[5] + (u32)(s32)16, (u16)cpu->gpr[0]);   /* sth r0,16(r5) */
label_8005B800:;
    cpu->gpr[9] = cpu->gpr[9] + 1u;   /* addi r9,r9,1 */
label_8005B804:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[10] = cpu->gpr[10] + 1u;   /* addi r10,r10,1 */
label_8005B808:;
    cpu->gpr[4] = cpu->gpr[4] + 2u;   /* addi r4,r4,2 */
label_8005B80C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)8);   /* lwz r0,8(r31) */
label_8005B810:;
    { u32 val_a = (u32)(cpu->gpr[10]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r10, r0 */
label_8005B814:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8005B750u;   /* loop yield: hand the head back */
        goto label_8005B750;
    }   /* 12, 0, 0x8005B750 */
label_8005B818:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r8, 0 */
label_8005B81C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8005B838;   /* 12, 2, 0x8005B838 */
label_8005B820:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)12);   /* lwz r0,12(r31) */
label_8005B824:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)8);   /* lwz r3,8(r31) */
label_8005B828:;
    cpu->gpr[0] = cpu->gpr[9] + cpu->gpr[0];   /* add r0, r9, r0 */
label_8005B82C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r3 */
label_8005B830:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8005B838;   /* 12, 0, 0x8005B838 */
label_8005B834:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)12, cpu->gpr[3]);   /* stw r3,12(r31) */
label_8005B838:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)3152);   /* lwz r0,3152(r31) */
label_8005B83C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8005B840:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8005B8E0;   /* 12, 2, 0x8005B8E0 */
label_8005B844:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
label_8005B848:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8005B84C:;
    goto label_8005B88C;   /* b 0x8005B88C */
label_8005B850:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[31];   /* or r5, r31, r31 */
label_8005B854:;
    goto label_8005B86C;   /* b 0x8005B86C */
label_8005B858:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r6 */
label_8005B85C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8005B868;   /* 4, 2, 0x8005B868 */
label_8005B860:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8005B864:;
    goto label_8005B87C;   /* b 0x8005B87C */
label_8005B868:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[5] + 2u;   /* addi r5,r5,2 */
label_8005B86C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read16(cpu, cpu->gpr[5] + (u32)(s32)3088);   /* lhz r6,3088(r5) */
label_8005B870:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_8005B874:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8005B858u;   /* loop yield: hand the head back */
        goto label_8005B858;
    }   /* 4, 2, 0x8005B858 */
label_8005B878:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8005B87C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8005B880:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8005B898;   /* 12, 2, 0x8005B898 */
label_8005B884:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[3] + 1u;   /* addi r3,r3,1 */
label_8005B888:;
    cpu->gpr[4] = cpu->gpr[4] + 2u;   /* addi r4,r4,2 */
label_8005B88C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read16(cpu, cpu->gpr[4] + (u32)(s32)16);   /* lhz r0,16(r4) */
label_8005B890:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8005B894:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8005B850u;   /* loop yield: hand the head back */
        goto label_8005B850;
    }   /* 4, 2, 0x8005B850 */
label_8005B898:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8005B89C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8005B8E0;   /* 4, 1, 0x8005B8E0 */
label_8005B8A0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r3, 1, 0, 30 */
label_8005B8A4:;
    cpu->gpr[5] = cpu->gpr[31];   /* or r5, r31, r31 */
label_8005B8A8:;
    cpu->gpr[4] = cpu->gpr[31] + cpu->gpr[0];   /* add r4, r31, r0 */
label_8005B8AC:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8005B8B0:;
    cpu->downcount -= 3u; goto label_8005B8C4;   /* b 0x8005B8C4 */
label_8005B8B4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    mem_write16(cpu, cpu->gpr[5] + (u32)(s32)16, (u16)cpu->gpr[0]);   /* sth r0,16(r5) */
label_8005B8B8:;
    cpu->gpr[4] = cpu->gpr[4] + 2u;   /* addi r4,r4,2 */
label_8005B8BC:;
    cpu->gpr[5] = cpu->gpr[5] + 2u;   /* addi r5,r5,2 */
label_8005B8C0:;
    cpu->gpr[3] = cpu->gpr[3] + 1u;   /* addi r3,r3,1 */
label_8005B8C4:;
    cpu->gpr[0] = mem_read16(cpu, cpu->gpr[4] + (u32)(s32)16);   /* lhz r0,16(r4) */
label_8005B8C8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8005B8CC:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8005B8B4u;   /* loop yield: hand the head back */
        goto label_8005B8B4;
    }   /* 4, 2, 0x8005B8B4 */
label_8005B8D0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r3, 1, 0, 30 */
label_8005B8D4:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_8005B8D8:;
    cpu->gpr[3] = cpu->gpr[31] + cpu->gpr[0];   /* add r3, r31, r0 */
label_8005B8DC:;
    mem_write16(cpu, cpu->gpr[3] + (u32)(s32)16, (u16)cpu->gpr[4]);   /* sth r4,16(r3) */
label_8005B8E0:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31] + 16u;   /* addi r3,r31,16 */
label_8005B8E4:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
label_8005B8E8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
label_8005B8EC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8005B8F0:;
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
label_8005B8F4:;
    return cpu->lr;   /* blr */
}
