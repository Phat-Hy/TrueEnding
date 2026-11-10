/* Port of atn_Model_loadTexMatrices (0x8009BB9C, game_reticle.c) - 13 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8009BB9C  tls_native_fn_8009BB9C  pc  none  0x80695E98	0x8009BBF0   # piece 0
// PORT-ROW: 0x8009BBF0  tls_native_fn_8009BBF0  pc  none  yield:0x8009BC20,yield:0x8009BC5C   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x8009BD28  tls_native_fn_8009BD28  pc  none  0x8068AD58	0x8009BD34   # piece 2
// PORT-ROW: 0x8009BD34  tls_native_fn_8009BD34  pc  none  0x800D5C84	0x8009BD54   # piece 3
// PORT-ROW: 0x8009BD54  tls_native_fn_8009BD54  pc  none  yield:0x8009BC20,yield:0x8009BC5C   # piece 4 (returns cpu->lr)
// PORT-ROW: 0x8009BDD8  tls_native_fn_8009BDD8  pc  none  yield:0x8009BC20,yield:0x8009BC5C   # piece 5 (returns cpu->lr)
// PORT-ROW: 0x8009BDEC  tls_native_fn_8009BDEC  pc  none  yield:0x8009BC20,yield:0x8009BC5C   # piece 6 (returns cpu->lr)
// PORT-ROW: 0x8009BE58  tls_native_fn_8009BE58  pc  none   # piece 7 (returns cpu->lr)
// PORT-ROW: 0x8009BE70  tls_native_fn_8009BE70  pc  none  0x800C0900	0x8009BE8C   # piece 8
// PORT-ROW: 0x8009BE8C  tls_native_fn_8009BE8C  pc  none  0x805F89F0	0x8009BEBC   # piece 9
// PORT-ROW: 0x8009BEBC  tls_native_fn_8009BEBC  pc  none  0x80618420	0x8009BECC   # piece 10
// PORT-ROW: 0x8009BECC  tls_native_fn_8009BECC  pc  none  yield:0x8009BC20,yield:0x8009BC5C   # piece 11 (returns cpu->lr)
// PORT-ROW: 0x8009BF2C  tls_native_fn_8009BF2C  pc  none  ret:372   # piece 12 (returns the caller's lr from r1+372 - 4 columns?)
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

u32 tls_native_fn_8009BB9C(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-368; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -368(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)372, cpu->gpr[0]);   /* stw r0,372(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 240u;   /* addi r11,r1,240 */
    ppc_fp_available_inline(cpu, 0x8009BBAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)352, cpu->fpr[31]);   /* stfd f31,352(r1) */
    ppc_fp_available_inline(cpu, 0x8009BBB0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)360, false, 0u, false, 0x8009BBB0u);   /* psq_st f31, 360(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009BBB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)336, cpu->fpr[30]);   /* stfd f30,336(r1) */
    ppc_fp_available_inline(cpu, 0x8009BBB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)344, false, 0u, false, 0x8009BBB8u);   /* psq_st f30, 344(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009BBBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)320, cpu->fpr[29]);   /* stfd f29,320(r1) */
    ppc_fp_available_inline(cpu, 0x8009BBC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)328, false, 0u, false, 0x8009BBC0u);   /* psq_st f29, 328(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009BBC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)304, cpu->fpr[28]);   /* stfd f28,304(r1) */
    ppc_fp_available_inline(cpu, 0x8009BBC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)312, false, 0u, false, 0x8009BBC8u);   /* psq_st f28, 312(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009BBCC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)288, cpu->fpr[27]);   /* stfd f27,288(r1) */
    ppc_fp_available_inline(cpu, 0x8009BBD0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)296, false, 0u, false, 0x8009BBD0u);   /* psq_st f27, 296(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009BBD4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)272, cpu->fpr[26]);   /* stfd f26,272(r1) */
    ppc_fp_available_inline(cpu, 0x8009BBD8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)280, false, 0u, false, 0x8009BBD8u);   /* psq_st f26, 280(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009BBDC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)256, cpu->fpr[25]);   /* stfd f25,256(r1) */
    ppc_fp_available_inline(cpu, 0x8009BBE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)264, false, 0u, false, 0x8009BBE0u);   /* psq_st f25, 264(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009BBE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)240, cpu->fpr[24]);   /* stfd f24,240(r1) */
    ppc_fp_available_inline(cpu, 0x8009BBE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)248, false, 0u, false, 0x8009BBE8u);   /* psq_st f24, 248(r1), 0, 0 */
    cpu->lr = 0x8009BBF0u;
    return 0x80695E98u;
}

u32 tls_native_fn_8009BBF0(CPUState* cpu) {
    goto label_8009BBF0;   /* the region is a graph: enter at the row's pc */
label_8009BBF0:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r6,8(r3) */
label_8009BBF4:;
    cpu->gpr[25] = cpu->gpr[3];   /* or r25, r3, r3 */
label_8009BBF8:;
    ppc_fp_available_inline(cpu, 0x8009BBF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31064);   /* lfs f30,-31064(r2) */
    cpu->ps1[30] = cpu->fpr[30];   /* lfs writes the paired-single half too */
label_8009BBFC:;
    cpu->gpr[26] = cpu->gpr[4];   /* or r26, r4, r4 */
label_8009BC00:;
    cpu->gpr[22] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)16);   /* lwz r22,16(r6) */
label_8009BC04:;
    cpu->gpr[27] = cpu->gpr[5];   /* or r27, r5, r5 */
label_8009BC08:;
    ppc_fp_available_inline(cpu, 0x8009BC08);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31060);   /* lfs f31,-31060(r2) */
    cpu->ps1[31] = cpu->fpr[31];   /* lfs writes the paired-single half too */
label_8009BC0C:;
    cpu->gpr[23] = cpu->gpr[1] + 104u;   /* addi r23,r1,104 */
label_8009BC10:;
    cpu->gpr[31] = 64u;   /* li r31,64 */
label_8009BC14:;
    cpu->gpr[30] = 0u;   /* li r30,0 */
label_8009BC18:;
    cpu->gpr[24] = 0u;   /* li r24,0 */
label_8009BC1C:;
    goto label_8009BED8;   /* b 0x8009BED8 */
label_8009BC20:;
    cpu->downcount -= 17u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)8);   /* lwz r6,8(r25) */
label_8009BC24:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_8009BC28:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)248);   /* lwz r4,248(r22) */
label_8009BC2C:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8009BC30:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)12);   /* lwz r7,12(r6) */
label_8009BC34:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)240);   /* lwz r3,240(r22) */
label_8009BC38:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[7] + cpu->gpr[24]);   /* lwzx r0, r7, r24 */
label_8009BC3C:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[24]);   /* lwzx r28, r3, r24 */
label_8009BC40:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 12);   /* mulli r0, r0, 12 */
label_8009BC44:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)4);   /* lwz r6,4(r6) */
label_8009BC48:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[24]);   /* lwzx r29, r4, r24 */
label_8009BC4C:;
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[25] + (u32)(s32)74);   /* lbz r3,74(r25) */
label_8009BC50:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[6] + cpu->gpr[0]);   /* lwzx r4, r6, r0 */
label_8009BC54:;
    cpu->gpr[7] = cpu->gpr[6] + cpu->gpr[0];   /* add r7, r6, r0 */
label_8009BC58:;
    goto label_8009BC64;   /* b 0x8009BC64 */
label_8009BC5C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[5] + 24u;   /* addi r5,r5,24 */
label_8009BC60:;
    cpu->gpr[8] = cpu->gpr[8] + 1u;   /* addi r8,r8,1 */
label_8009BC64:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r8, r3 */
label_8009BC68:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8009BC84;   /* 4, 0, 0x8009BC84 */
label_8009BC6C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)12);   /* lwz r0,12(r25) */
label_8009BC70:;
    cpu->gpr[6] = cpu->gpr[0] + cpu->gpr[5];   /* add r6, r0, r5 */
label_8009BC74:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[6] + (u32)(s32)16);   /* lbz r0,16(r6) */
label_8009BC78:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r0, r0 */
label_8009BC7C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r4 */
label_8009BC80:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009BC5Cu;   /* loop yield: hand the head back */
        goto label_8009BC5C;
    }   /* 12, 0, 0x8009BC5C */
label_8009BC84:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r8, r3 */
label_8009BC88:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8009BCAC;   /* 4, 0, 0x8009BCAC */
label_8009BC8C:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[8] * 24);   /* mulli r0, r8, 24 */
label_8009BC90:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)12);   /* lwz r3,12(r25) */
label_8009BC94:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
label_8009BC98:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lbz r0,16(r3) */
label_8009BC9C:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r0, r0 */
label_8009BCA0:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r0 */
label_8009BCA4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009BCAC;   /* 4, 2, 0x8009BCAC */
label_8009BCA8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8009BCB0;   /* b 0x8009BCB0 */
label_8009BCAC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)8);   /* lwz r3,8(r7) */
label_8009BCB0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r3,8(r3) */
label_8009BCB4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009BCB8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BCC4;   /* 12, 2, 0x8009BCC4 */
label_8009BCBC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lfs f29,0(r3) */
    cpu->ps1[29] = cpu->fpr[29];   /* lfs writes the paired-single half too */
label_8009BCC0:;
    goto label_8009BCC8;   /* b 0x8009BCC8 */
label_8009BCC4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31256);   /* lfs f29,-31256(r2) */
    cpu->ps1[29] = cpu->fpr[29];   /* lfs writes the paired-single half too */
label_8009BCC8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009BCCC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BCD8;   /* 12, 2, 0x8009BCD8 */
label_8009BCD0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCD0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lfs f28,4(r3) */
    cpu->ps1[28] = cpu->fpr[28];   /* lfs writes the paired-single half too */
label_8009BCD4:;
    goto label_8009BCDC;   /* b 0x8009BCDC */
label_8009BCD8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCD8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31252);   /* lfs f28,-31252(r2) */
    cpu->ps1[28] = cpu->fpr[28];   /* lfs writes the paired-single half too */
label_8009BCDC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009BCE0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BCEC;   /* 12, 2, 0x8009BCEC */
label_8009BCE4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lfs f27,12(r3) */
    cpu->ps1[27] = cpu->fpr[27];   /* lfs writes the paired-single half too */
label_8009BCE8:;
    goto label_8009BCF0;   /* b 0x8009BCF0 */
label_8009BCEC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31244);   /* lfs f27,-31244(r2) */
    cpu->ps1[27] = cpu->fpr[27];   /* lfs writes the paired-single half too */
label_8009BCF0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009BCF4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BD00;   /* 12, 2, 0x8009BD00 */
label_8009BCF8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lfs f26,16(r3) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009BCFC:;
    goto label_8009BD04;   /* b 0x8009BD04 */
label_8009BD00:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BD00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31240);   /* lfs f26,-31240(r2) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009BD04:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009BD08:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BD14;   /* 12, 2, 0x8009BD14 */
label_8009BD0C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BD0C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lfs f25,8(r3) */
    cpu->ps1[25] = cpu->fpr[25];   /* lfs writes the paired-single half too */
label_8009BD10:;
    goto label_8009BD18;   /* b 0x8009BD18 */
label_8009BD14:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BD14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31248);   /* lfs f25,-31248(r2) */
    cpu->ps1[25] = cpu->fpr[25];   /* lfs writes the paired-single half too */
label_8009BD18:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BD18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[30], cpu->fpr[25], false);   /* fcmpu cr0, f30, f25 */
label_8009BD1C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BD58;   /* 12, 2, 0x8009BD58 */
label_8009BD20:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BD20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[25];   /* fmr f1, f25 */
label_8009BD24:;
    cpu->lr = 0x8009BD28u;   /* continuation of the call at 8009BD24 */
    return 0x8068A850u;
label_8009BD58:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BD58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[27]) ^ 0x8000000000000000ull);   /* fneg f7, f27 */
label_8009BD5C:;
    ppc_fp_available_inline(cpu, 0x8009BD5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)152, (f32)cpu->fpr[29]);   /* stfs f29,152(r1) */
label_8009BD60:;
    ppc_fp_available_inline(cpu, 0x8009BD60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 26u, 31u);   /* fsubs f0, f26, f31 */
label_8009BD64:;
    ppc_fp_available_inline(cpu, 0x8009BD64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)156, (f32)cpu->fpr[30]);   /* stfs f30,156(r1) */
label_8009BD68:;
    ppc_fp_available_inline(cpu, 0x8009BD68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 7u, 29u, 7u);   /* fmuls f7, f29, f7 */
label_8009BD6C:;
    ppc_fp_available_inline(cpu, 0x8009BD6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[28], cpu->fpr[0], cpu->fpr[31], true, false, false, &r)) cpu->fpr[0] = cpu->ps1[0] = r; }   /* fmadds f0, f28, f0, f31 */
label_8009BD70:;
    ppc_fp_available_inline(cpu, 0x8009BD70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)160, (f32)cpu->fpr[30]);   /* stfs f30,160(r1) */
label_8009BD74:;
    ppc_fp_available_inline(cpu, 0x8009BD74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)164, (f32)cpu->fpr[7]);   /* stfs f7,164(r1) */
label_8009BD78:;
    ppc_fp_available_inline(cpu, 0x8009BD78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)168, (f32)cpu->fpr[30]);   /* stfs f30,168(r1) */
label_8009BD7C:;
    ppc_fp_available_inline(cpu, 0x8009BD7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)172, (f32)cpu->fpr[28]);   /* stfs f28,172(r1) */
label_8009BD80:;
    ppc_fp_available_inline(cpu, 0x8009BD80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)176, (f32)cpu->fpr[30]);   /* stfs f30,176(r1) */
label_8009BD84:;
    ppc_fp_available_inline(cpu, 0x8009BD84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)180, (f32)cpu->fpr[0]);   /* stfs f0,180(r1) */
label_8009BD88:;
    ppc_fp_available_inline(cpu, 0x8009BD88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)184, (f32)cpu->fpr[30]);   /* stfs f30,184(r1) */
label_8009BD8C:;
    ppc_fp_available_inline(cpu, 0x8009BD8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)188, (f32)cpu->fpr[30]);   /* stfs f30,188(r1) */
label_8009BD90:;
    ppc_fp_available_inline(cpu, 0x8009BD90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)192, (f32)cpu->fpr[31]);   /* stfs f31,192(r1) */
label_8009BD94:;
    ppc_fp_available_inline(cpu, 0x8009BD94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)196, (f32)cpu->fpr[30]);   /* stfs f30,196(r1) */
label_8009BD98:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)16);   /* lwz r5,16(r29) */
label_8009BD9C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)20);   /* lwz r4,20(r26) */
label_8009BDA0:;
    cpu->gpr[0] = cpu->gpr[5] + 4294967295u;   /* addi r0,r5,-1 */
label_8009BDA4:;
    cpu->gpr[3] = cpu->gpr[4] + 1u;   /* addi r3,r4,1 */
label_8009BDA8:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0003 */
label_8009BDAC:;
    cpu->gpr[3] = cpu->gpr[3] ? (u32)__builtin_clz(cpu->gpr[3]) : 32u;   /* cntlzw r3, r3 */
label_8009BDB0:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 27) & 0x07FFFFFFu;   /* rlwinm r0, r3, 27, 5, 31 */
label_8009BDB4:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8009BDF4;   /* 4, 1, 0x8009BDF4 */
label_8009BDB8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_8009BDBC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009BED0;   /* 4, 2, 0x8009BED0 */
label_8009BDC0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009BDC4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009BDDC;   /* 4, 2, 0x8009BDDC */
label_8009BDC8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lwz r4,24(r28) */
label_8009BDCC:;
    cpu->gpr[3] = cpu->gpr[1] + 152u;   /* addi r3,r1,152 */
label_8009BDD0:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_8009BDD4:;
    cpu->lr = 0x8009BDD8u;   /* continuation of the call at 8009BDD4 */
    return 0x80618420u;
label_8009BDDC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
label_8009BDE0:;
    cpu->gpr[3] = cpu->gpr[1] + 152u;   /* addi r3,r1,152 */
label_8009BDE4:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8009BDE8:;
    cpu->lr = 0x8009BDECu;   /* continuation of the call at 8009BDE8 */
    return 0x80618420u;
label_8009BDF4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009BDF8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009BE70;   /* 4, 2, 0x8009BE70 */
label_8009BDFC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 4 */
label_8009BE00:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BE5C;   /* 12, 2, 0x8009BE5C */
label_8009BE04:;
    cpu->downcount -= 23u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[4] * 48);   /* mulli r0, r4, 48 */
label_8009BE08:;
    cpu->gpr[3] = cpu->gpr[23];   /* or r3, r23, r23 */
label_8009BE0C:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8009BE10:;
    cpu->gpr[4] = cpu->gpr[27] + cpu->gpr[0];   /* add r4, r27, r0 */
label_8009BE14:;
    ppc_fp_available_inline(cpu, 0x8009BE14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x8009BE14u);   /* psq_l f1, 0(r4), 0, 0 */
label_8009BE18:;
    ppc_fp_available_inline(cpu, 0x8009BE18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x8009BE18u);   /* psq_l f2, 8(r4), 0, 0 */
label_8009BE1C:;
    ppc_fp_available_inline(cpu, 0x8009BE1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x8009BE1Cu);   /* psq_l f3, 16(r4), 0, 0 */
label_8009BE20:;
    ppc_fp_available_inline(cpu, 0x8009BE20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x8009BE20u);   /* psq_l f4, 24(r4), 0, 0 */
label_8009BE24:;
    ppc_fp_available_inline(cpu, 0x8009BE24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x8009BE24u);   /* psq_l f5, 32(r4), 0, 0 */
label_8009BE28:;
    ppc_fp_available_inline(cpu, 0x8009BE28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x8009BE28u);   /* psq_l f6, 40(r4), 0, 0 */
label_8009BE2C:;
    ppc_fp_available_inline(cpu, 0x8009BE2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[23] + (u32)(s32)40, false, 0u, false, 0x8009BE2Cu);   /* psq_st f6, 40(r23), 0, 0 */
label_8009BE30:;
    ppc_fp_available_inline(cpu, 0x8009BE30);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[23] + (u32)(s32)8, false, 0u, false, 0x8009BE30u);   /* psq_st f2, 8(r23), 0, 0 */
label_8009BE34:;
    ppc_fp_available_inline(cpu, 0x8009BE34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[23] + (u32)(s32)24, false, 0u, false, 0x8009BE34u);   /* psq_st f4, 24(r23), 0, 0 */
label_8009BE38:;
    ppc_fp_available_inline(cpu, 0x8009BE38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[23] + (u32)(s32)0, false, 0u, false, 0x8009BE38u);   /* psq_st f1, 0(r23), 0, 0 */
label_8009BE3C:;
    ppc_fp_available_inline(cpu, 0x8009BE3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[23] + (u32)(s32)16, false, 0u, false, 0x8009BE3Cu);   /* psq_st f3, 16(r23), 0, 0 */
label_8009BE40:;
    ppc_fp_available_inline(cpu, 0x8009BE40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[23] + (u32)(s32)32, false, 0u, false, 0x8009BE40u);   /* psq_st f5, 32(r23), 0, 0 */
label_8009BE44:;
    ppc_fp_available_inline(cpu, 0x8009BE44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)116, (f32)cpu->fpr[30]);   /* stfs f30,116(r1) */
label_8009BE48:;
    ppc_fp_available_inline(cpu, 0x8009BE48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)132, (f32)cpu->fpr[30]);   /* stfs f30,132(r1) */
label_8009BE4C:;
    ppc_fp_available_inline(cpu, 0x8009BE4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)148, (f32)cpu->fpr[30]);   /* stfs f30,148(r1) */
label_8009BE50:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lwz r4,24(r28) */
label_8009BE54:;
    cpu->lr = 0x8009BE58u;   /* continuation of the call at 8009BE54 */
    return 0x80618420u;
label_8009BE5C:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[4] * 48);   /* mulli r0, r4, 48 */
label_8009BE60:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lwz r4,24(r28) */
label_8009BE64:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8009BE68:;
    cpu->gpr[3] = cpu->gpr[27] + cpu->gpr[0];   /* add r3, r27, r0 */
label_8009BE6C:;
    cpu->lr = 0x8009BE70u;   /* continuation of the call at 8009BE6C */
    return 0x80618420u;
label_8009BE70:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
label_8009BE74:;
    cpu->gpr[3] = cpu->gpr[1] + 56u;   /* addi r3,r1,56 */
label_8009BE78:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)16);   /* lwz r5,16(r29) */
label_8009BE7C:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_8009BE80:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)20);   /* lwz r6,20(r29) */
label_8009BE84:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r7,24(r29) */
label_8009BE88:;
    cpu->lr = 0x8009BE8Cu;   /* continuation of the call at 8009BE88 */
    return 0x800C0900u;
label_8009BED0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 1u;   /* addi r30,r30,1 */
label_8009BED4:;
    cpu->gpr[24] = cpu->gpr[24] + 4u;   /* addi r24,r24,4 */
label_8009BED8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)236);   /* lwz r0,236(r22) */
label_8009BEDC:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r30, r0 */
label_8009BEE0:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009BC20u;   /* loop yield: hand the head back */
        goto label_8009BC20;
    }   /* 12, 0, 0x8009BC20 */
label_8009BEE4:;
    cpu->downcount -= 18u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 240u;   /* addi r11,r1,240 */
label_8009BEE8:;
    ppc_fp_available_inline(cpu, 0x8009BEE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)360, false, 0u, false, 0x8009BEE8u);   /* psq_l f31, 360(r1), 0, 0 */
label_8009BEEC:;
    ppc_fp_available_inline(cpu, 0x8009BEEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)352);   /* lfd f31,352(r1) */
label_8009BEF0:;
    ppc_fp_available_inline(cpu, 0x8009BEF0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)344, false, 0u, false, 0x8009BEF0u);   /* psq_l f30, 344(r1), 0, 0 */
label_8009BEF4:;
    ppc_fp_available_inline(cpu, 0x8009BEF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)336);   /* lfd f30,336(r1) */
label_8009BEF8:;
    ppc_fp_available_inline(cpu, 0x8009BEF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)328, false, 0u, false, 0x8009BEF8u);   /* psq_l f29, 328(r1), 0, 0 */
label_8009BEFC:;
    ppc_fp_available_inline(cpu, 0x8009BEFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)320);   /* lfd f29,320(r1) */
label_8009BF00:;
    ppc_fp_available_inline(cpu, 0x8009BF00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)312, false, 0u, false, 0x8009BF00u);   /* psq_l f28, 312(r1), 0, 0 */
label_8009BF04:;
    ppc_fp_available_inline(cpu, 0x8009BF04);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)304);   /* lfd f28,304(r1) */
label_8009BF08:;
    ppc_fp_available_inline(cpu, 0x8009BF08);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)296, false, 0u, false, 0x8009BF08u);   /* psq_l f27, 296(r1), 0, 0 */
label_8009BF0C:;
    ppc_fp_available_inline(cpu, 0x8009BF0C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)288);   /* lfd f27,288(r1) */
label_8009BF10:;
    ppc_fp_available_inline(cpu, 0x8009BF10);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)280, false, 0u, false, 0x8009BF10u);   /* psq_l f26, 280(r1), 0, 0 */
label_8009BF14:;
    ppc_fp_available_inline(cpu, 0x8009BF14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)272);   /* lfd f26,272(r1) */
label_8009BF18:;
    ppc_fp_available_inline(cpu, 0x8009BF18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)264, false, 0u, false, 0x8009BF18u);   /* psq_l f25, 264(r1), 0, 0 */
label_8009BF1C:;
    ppc_fp_available_inline(cpu, 0x8009BF1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)256);   /* lfd f25,256(r1) */
label_8009BF20:;
    ppc_fp_available_inline(cpu, 0x8009BF20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)248, false, 0u, false, 0x8009BF20u);   /* psq_l f24, 248(r1), 0, 0 */
label_8009BF24:;
    ppc_fp_available_inline(cpu, 0x8009BF24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[24] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)240);   /* lfd f24,240(r1) */
label_8009BF28:;
    cpu->lr = 0x8009BF2Cu;   /* continuation of the call at 8009BF28 */
    return 0x80695EE4u;
}

u32 tls_native_fn_8009BD28(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x8009BD28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 24u, 1u);   /* frsp f24, f1 */
    ppc_fp_available_inline(cpu, 0x8009BD2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[25];   /* fmr f1, f25 */
    cpu->lr = 0x8009BD34u;
    return 0x8068AD58u;
}

u32 tls_native_fn_8009BD34(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x8009BD34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 3u, 1u);   /* frsp f3, f1 */
    cpu->gpr[3] = cpu->gpr[1] + 152u;   /* addi r3,r1,152 */
    ppc_fp_available_inline(cpu, 0x8009BD3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[29];   /* fmr f1, f29 */
    ppc_fp_available_inline(cpu, 0x8009BD40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = cpu->fpr[28];   /* fmr f2, f28 */
    ppc_fp_available_inline(cpu, 0x8009BD44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = cpu->fpr[24];   /* fmr f4, f24 */
    ppc_fp_available_inline(cpu, 0x8009BD48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[5] = cpu->fpr[27];   /* fmr f5, f27 */
    ppc_fp_available_inline(cpu, 0x8009BD4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[6] = cpu->fpr[26];   /* fmr f6, f26 */
    cpu->lr = 0x8009BD54u;
    return 0x800D5C84u;
}

u32 tls_native_fn_8009BD54(CPUState* cpu) {
    goto label_8009BD54;   /* the region is a graph: enter at the row's pc */
label_8009BC20:;
    cpu->downcount -= 17u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)8);   /* lwz r6,8(r25) */
label_8009BC24:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_8009BC28:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)248);   /* lwz r4,248(r22) */
label_8009BC2C:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8009BC30:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)12);   /* lwz r7,12(r6) */
label_8009BC34:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)240);   /* lwz r3,240(r22) */
label_8009BC38:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[7] + cpu->gpr[24]);   /* lwzx r0, r7, r24 */
label_8009BC3C:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[24]);   /* lwzx r28, r3, r24 */
label_8009BC40:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 12);   /* mulli r0, r0, 12 */
label_8009BC44:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)4);   /* lwz r6,4(r6) */
label_8009BC48:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[24]);   /* lwzx r29, r4, r24 */
label_8009BC4C:;
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[25] + (u32)(s32)74);   /* lbz r3,74(r25) */
label_8009BC50:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[6] + cpu->gpr[0]);   /* lwzx r4, r6, r0 */
label_8009BC54:;
    cpu->gpr[7] = cpu->gpr[6] + cpu->gpr[0];   /* add r7, r6, r0 */
label_8009BC58:;
    goto label_8009BC64;   /* b 0x8009BC64 */
label_8009BC5C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[5] + 24u;   /* addi r5,r5,24 */
label_8009BC60:;
    cpu->gpr[8] = cpu->gpr[8] + 1u;   /* addi r8,r8,1 */
label_8009BC64:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r8, r3 */
label_8009BC68:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8009BC84;   /* 4, 0, 0x8009BC84 */
label_8009BC6C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)12);   /* lwz r0,12(r25) */
label_8009BC70:;
    cpu->gpr[6] = cpu->gpr[0] + cpu->gpr[5];   /* add r6, r0, r5 */
label_8009BC74:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[6] + (u32)(s32)16);   /* lbz r0,16(r6) */
label_8009BC78:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r0, r0 */
label_8009BC7C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r4 */
label_8009BC80:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009BC5Cu;   /* loop yield: hand the head back */
        goto label_8009BC5C;
    }   /* 12, 0, 0x8009BC5C */
label_8009BC84:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r8, r3 */
label_8009BC88:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8009BCAC;   /* 4, 0, 0x8009BCAC */
label_8009BC8C:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[8] * 24);   /* mulli r0, r8, 24 */
label_8009BC90:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)12);   /* lwz r3,12(r25) */
label_8009BC94:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
label_8009BC98:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lbz r0,16(r3) */
label_8009BC9C:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r0, r0 */
label_8009BCA0:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r0 */
label_8009BCA4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009BCAC;   /* 4, 2, 0x8009BCAC */
label_8009BCA8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8009BCB0;   /* b 0x8009BCB0 */
label_8009BCAC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)8);   /* lwz r3,8(r7) */
label_8009BCB0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r3,8(r3) */
label_8009BCB4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009BCB8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BCC4;   /* 12, 2, 0x8009BCC4 */
label_8009BCBC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lfs f29,0(r3) */
    cpu->ps1[29] = cpu->fpr[29];   /* lfs writes the paired-single half too */
label_8009BCC0:;
    goto label_8009BCC8;   /* b 0x8009BCC8 */
label_8009BCC4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31256);   /* lfs f29,-31256(r2) */
    cpu->ps1[29] = cpu->fpr[29];   /* lfs writes the paired-single half too */
label_8009BCC8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009BCCC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BCD8;   /* 12, 2, 0x8009BCD8 */
label_8009BCD0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCD0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lfs f28,4(r3) */
    cpu->ps1[28] = cpu->fpr[28];   /* lfs writes the paired-single half too */
label_8009BCD4:;
    goto label_8009BCDC;   /* b 0x8009BCDC */
label_8009BCD8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCD8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31252);   /* lfs f28,-31252(r2) */
    cpu->ps1[28] = cpu->fpr[28];   /* lfs writes the paired-single half too */
label_8009BCDC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009BCE0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BCEC;   /* 12, 2, 0x8009BCEC */
label_8009BCE4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lfs f27,12(r3) */
    cpu->ps1[27] = cpu->fpr[27];   /* lfs writes the paired-single half too */
label_8009BCE8:;
    goto label_8009BCF0;   /* b 0x8009BCF0 */
label_8009BCEC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31244);   /* lfs f27,-31244(r2) */
    cpu->ps1[27] = cpu->fpr[27];   /* lfs writes the paired-single half too */
label_8009BCF0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009BCF4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BD00;   /* 12, 2, 0x8009BD00 */
label_8009BCF8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lfs f26,16(r3) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009BCFC:;
    goto label_8009BD04;   /* b 0x8009BD04 */
label_8009BD00:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BD00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31240);   /* lfs f26,-31240(r2) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009BD04:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009BD08:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BD14;   /* 12, 2, 0x8009BD14 */
label_8009BD0C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BD0C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lfs f25,8(r3) */
    cpu->ps1[25] = cpu->fpr[25];   /* lfs writes the paired-single half too */
label_8009BD10:;
    goto label_8009BD18;   /* b 0x8009BD18 */
label_8009BD14:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BD14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31248);   /* lfs f25,-31248(r2) */
    cpu->ps1[25] = cpu->fpr[25];   /* lfs writes the paired-single half too */
label_8009BD18:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BD18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[30], cpu->fpr[25], false);   /* fcmpu cr0, f30, f25 */
label_8009BD1C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BD58;   /* 12, 2, 0x8009BD58 */
label_8009BD20:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BD20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[25];   /* fmr f1, f25 */
label_8009BD24:;
    cpu->lr = 0x8009BD28u;   /* continuation of the call at 8009BD24 */
    return 0x8068A850u;
label_8009BD54:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8009BD98;   /* b 0x8009BD98 */
label_8009BD58:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BD58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[27]) ^ 0x8000000000000000ull);   /* fneg f7, f27 */
label_8009BD5C:;
    ppc_fp_available_inline(cpu, 0x8009BD5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)152, (f32)cpu->fpr[29]);   /* stfs f29,152(r1) */
label_8009BD60:;
    ppc_fp_available_inline(cpu, 0x8009BD60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 26u, 31u);   /* fsubs f0, f26, f31 */
label_8009BD64:;
    ppc_fp_available_inline(cpu, 0x8009BD64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)156, (f32)cpu->fpr[30]);   /* stfs f30,156(r1) */
label_8009BD68:;
    ppc_fp_available_inline(cpu, 0x8009BD68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 7u, 29u, 7u);   /* fmuls f7, f29, f7 */
label_8009BD6C:;
    ppc_fp_available_inline(cpu, 0x8009BD6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[28], cpu->fpr[0], cpu->fpr[31], true, false, false, &r)) cpu->fpr[0] = cpu->ps1[0] = r; }   /* fmadds f0, f28, f0, f31 */
label_8009BD70:;
    ppc_fp_available_inline(cpu, 0x8009BD70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)160, (f32)cpu->fpr[30]);   /* stfs f30,160(r1) */
label_8009BD74:;
    ppc_fp_available_inline(cpu, 0x8009BD74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)164, (f32)cpu->fpr[7]);   /* stfs f7,164(r1) */
label_8009BD78:;
    ppc_fp_available_inline(cpu, 0x8009BD78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)168, (f32)cpu->fpr[30]);   /* stfs f30,168(r1) */
label_8009BD7C:;
    ppc_fp_available_inline(cpu, 0x8009BD7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)172, (f32)cpu->fpr[28]);   /* stfs f28,172(r1) */
label_8009BD80:;
    ppc_fp_available_inline(cpu, 0x8009BD80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)176, (f32)cpu->fpr[30]);   /* stfs f30,176(r1) */
label_8009BD84:;
    ppc_fp_available_inline(cpu, 0x8009BD84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)180, (f32)cpu->fpr[0]);   /* stfs f0,180(r1) */
label_8009BD88:;
    ppc_fp_available_inline(cpu, 0x8009BD88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)184, (f32)cpu->fpr[30]);   /* stfs f30,184(r1) */
label_8009BD8C:;
    ppc_fp_available_inline(cpu, 0x8009BD8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)188, (f32)cpu->fpr[30]);   /* stfs f30,188(r1) */
label_8009BD90:;
    ppc_fp_available_inline(cpu, 0x8009BD90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)192, (f32)cpu->fpr[31]);   /* stfs f31,192(r1) */
label_8009BD94:;
    ppc_fp_available_inline(cpu, 0x8009BD94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)196, (f32)cpu->fpr[30]);   /* stfs f30,196(r1) */
label_8009BD98:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)16);   /* lwz r5,16(r29) */
label_8009BD9C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)20);   /* lwz r4,20(r26) */
label_8009BDA0:;
    cpu->gpr[0] = cpu->gpr[5] + 4294967295u;   /* addi r0,r5,-1 */
label_8009BDA4:;
    cpu->gpr[3] = cpu->gpr[4] + 1u;   /* addi r3,r4,1 */
label_8009BDA8:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0003 */
label_8009BDAC:;
    cpu->gpr[3] = cpu->gpr[3] ? (u32)__builtin_clz(cpu->gpr[3]) : 32u;   /* cntlzw r3, r3 */
label_8009BDB0:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 27) & 0x07FFFFFFu;   /* rlwinm r0, r3, 27, 5, 31 */
label_8009BDB4:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8009BDF4;   /* 4, 1, 0x8009BDF4 */
label_8009BDB8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_8009BDBC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009BED0;   /* 4, 2, 0x8009BED0 */
label_8009BDC0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009BDC4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009BDDC;   /* 4, 2, 0x8009BDDC */
label_8009BDC8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lwz r4,24(r28) */
label_8009BDCC:;
    cpu->gpr[3] = cpu->gpr[1] + 152u;   /* addi r3,r1,152 */
label_8009BDD0:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_8009BDD4:;
    cpu->lr = 0x8009BDD8u;   /* continuation of the call at 8009BDD4 */
    return 0x80618420u;
label_8009BDDC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
label_8009BDE0:;
    cpu->gpr[3] = cpu->gpr[1] + 152u;   /* addi r3,r1,152 */
label_8009BDE4:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8009BDE8:;
    cpu->lr = 0x8009BDECu;   /* continuation of the call at 8009BDE8 */
    return 0x80618420u;
label_8009BDF4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009BDF8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009BE70;   /* 4, 2, 0x8009BE70 */
label_8009BDFC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 4 */
label_8009BE00:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BE5C;   /* 12, 2, 0x8009BE5C */
label_8009BE04:;
    cpu->downcount -= 23u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[4] * 48);   /* mulli r0, r4, 48 */
label_8009BE08:;
    cpu->gpr[3] = cpu->gpr[23];   /* or r3, r23, r23 */
label_8009BE0C:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8009BE10:;
    cpu->gpr[4] = cpu->gpr[27] + cpu->gpr[0];   /* add r4, r27, r0 */
label_8009BE14:;
    ppc_fp_available_inline(cpu, 0x8009BE14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x8009BE14u);   /* psq_l f1, 0(r4), 0, 0 */
label_8009BE18:;
    ppc_fp_available_inline(cpu, 0x8009BE18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x8009BE18u);   /* psq_l f2, 8(r4), 0, 0 */
label_8009BE1C:;
    ppc_fp_available_inline(cpu, 0x8009BE1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x8009BE1Cu);   /* psq_l f3, 16(r4), 0, 0 */
label_8009BE20:;
    ppc_fp_available_inline(cpu, 0x8009BE20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x8009BE20u);   /* psq_l f4, 24(r4), 0, 0 */
label_8009BE24:;
    ppc_fp_available_inline(cpu, 0x8009BE24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x8009BE24u);   /* psq_l f5, 32(r4), 0, 0 */
label_8009BE28:;
    ppc_fp_available_inline(cpu, 0x8009BE28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x8009BE28u);   /* psq_l f6, 40(r4), 0, 0 */
label_8009BE2C:;
    ppc_fp_available_inline(cpu, 0x8009BE2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[23] + (u32)(s32)40, false, 0u, false, 0x8009BE2Cu);   /* psq_st f6, 40(r23), 0, 0 */
label_8009BE30:;
    ppc_fp_available_inline(cpu, 0x8009BE30);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[23] + (u32)(s32)8, false, 0u, false, 0x8009BE30u);   /* psq_st f2, 8(r23), 0, 0 */
label_8009BE34:;
    ppc_fp_available_inline(cpu, 0x8009BE34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[23] + (u32)(s32)24, false, 0u, false, 0x8009BE34u);   /* psq_st f4, 24(r23), 0, 0 */
label_8009BE38:;
    ppc_fp_available_inline(cpu, 0x8009BE38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[23] + (u32)(s32)0, false, 0u, false, 0x8009BE38u);   /* psq_st f1, 0(r23), 0, 0 */
label_8009BE3C:;
    ppc_fp_available_inline(cpu, 0x8009BE3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[23] + (u32)(s32)16, false, 0u, false, 0x8009BE3Cu);   /* psq_st f3, 16(r23), 0, 0 */
label_8009BE40:;
    ppc_fp_available_inline(cpu, 0x8009BE40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[23] + (u32)(s32)32, false, 0u, false, 0x8009BE40u);   /* psq_st f5, 32(r23), 0, 0 */
label_8009BE44:;
    ppc_fp_available_inline(cpu, 0x8009BE44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)116, (f32)cpu->fpr[30]);   /* stfs f30,116(r1) */
label_8009BE48:;
    ppc_fp_available_inline(cpu, 0x8009BE48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)132, (f32)cpu->fpr[30]);   /* stfs f30,132(r1) */
label_8009BE4C:;
    ppc_fp_available_inline(cpu, 0x8009BE4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)148, (f32)cpu->fpr[30]);   /* stfs f30,148(r1) */
label_8009BE50:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lwz r4,24(r28) */
label_8009BE54:;
    cpu->lr = 0x8009BE58u;   /* continuation of the call at 8009BE54 */
    return 0x80618420u;
label_8009BE5C:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[4] * 48);   /* mulli r0, r4, 48 */
label_8009BE60:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lwz r4,24(r28) */
label_8009BE64:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8009BE68:;
    cpu->gpr[3] = cpu->gpr[27] + cpu->gpr[0];   /* add r3, r27, r0 */
label_8009BE6C:;
    cpu->lr = 0x8009BE70u;   /* continuation of the call at 8009BE6C */
    return 0x80618420u;
label_8009BE70:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
label_8009BE74:;
    cpu->gpr[3] = cpu->gpr[1] + 56u;   /* addi r3,r1,56 */
label_8009BE78:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)16);   /* lwz r5,16(r29) */
label_8009BE7C:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_8009BE80:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)20);   /* lwz r6,20(r29) */
label_8009BE84:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r7,24(r29) */
label_8009BE88:;
    cpu->lr = 0x8009BE8Cu;   /* continuation of the call at 8009BE88 */
    return 0x800C0900u;
label_8009BED0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 1u;   /* addi r30,r30,1 */
label_8009BED4:;
    cpu->gpr[24] = cpu->gpr[24] + 4u;   /* addi r24,r24,4 */
label_8009BED8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)236);   /* lwz r0,236(r22) */
label_8009BEDC:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r30, r0 */
label_8009BEE0:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009BC20u;   /* loop yield: hand the head back */
        goto label_8009BC20;
    }   /* 12, 0, 0x8009BC20 */
label_8009BEE4:;
    cpu->downcount -= 18u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 240u;   /* addi r11,r1,240 */
label_8009BEE8:;
    ppc_fp_available_inline(cpu, 0x8009BEE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)360, false, 0u, false, 0x8009BEE8u);   /* psq_l f31, 360(r1), 0, 0 */
label_8009BEEC:;
    ppc_fp_available_inline(cpu, 0x8009BEEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)352);   /* lfd f31,352(r1) */
label_8009BEF0:;
    ppc_fp_available_inline(cpu, 0x8009BEF0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)344, false, 0u, false, 0x8009BEF0u);   /* psq_l f30, 344(r1), 0, 0 */
label_8009BEF4:;
    ppc_fp_available_inline(cpu, 0x8009BEF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)336);   /* lfd f30,336(r1) */
label_8009BEF8:;
    ppc_fp_available_inline(cpu, 0x8009BEF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)328, false, 0u, false, 0x8009BEF8u);   /* psq_l f29, 328(r1), 0, 0 */
label_8009BEFC:;
    ppc_fp_available_inline(cpu, 0x8009BEFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)320);   /* lfd f29,320(r1) */
label_8009BF00:;
    ppc_fp_available_inline(cpu, 0x8009BF00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)312, false, 0u, false, 0x8009BF00u);   /* psq_l f28, 312(r1), 0, 0 */
label_8009BF04:;
    ppc_fp_available_inline(cpu, 0x8009BF04);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)304);   /* lfd f28,304(r1) */
label_8009BF08:;
    ppc_fp_available_inline(cpu, 0x8009BF08);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)296, false, 0u, false, 0x8009BF08u);   /* psq_l f27, 296(r1), 0, 0 */
label_8009BF0C:;
    ppc_fp_available_inline(cpu, 0x8009BF0C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)288);   /* lfd f27,288(r1) */
label_8009BF10:;
    ppc_fp_available_inline(cpu, 0x8009BF10);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)280, false, 0u, false, 0x8009BF10u);   /* psq_l f26, 280(r1), 0, 0 */
label_8009BF14:;
    ppc_fp_available_inline(cpu, 0x8009BF14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)272);   /* lfd f26,272(r1) */
label_8009BF18:;
    ppc_fp_available_inline(cpu, 0x8009BF18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)264, false, 0u, false, 0x8009BF18u);   /* psq_l f25, 264(r1), 0, 0 */
label_8009BF1C:;
    ppc_fp_available_inline(cpu, 0x8009BF1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)256);   /* lfd f25,256(r1) */
label_8009BF20:;
    ppc_fp_available_inline(cpu, 0x8009BF20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)248, false, 0u, false, 0x8009BF20u);   /* psq_l f24, 248(r1), 0, 0 */
label_8009BF24:;
    ppc_fp_available_inline(cpu, 0x8009BF24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[24] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)240);   /* lfd f24,240(r1) */
label_8009BF28:;
    cpu->lr = 0x8009BF2Cu;   /* continuation of the call at 8009BF28 */
    return 0x80695EE4u;
}

u32 tls_native_fn_8009BDD8(CPUState* cpu) {
    goto label_8009BDD8;   /* the region is a graph: enter at the row's pc */
label_8009BC20:;
    cpu->downcount -= 17u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)8);   /* lwz r6,8(r25) */
label_8009BC24:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_8009BC28:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)248);   /* lwz r4,248(r22) */
label_8009BC2C:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8009BC30:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)12);   /* lwz r7,12(r6) */
label_8009BC34:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)240);   /* lwz r3,240(r22) */
label_8009BC38:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[7] + cpu->gpr[24]);   /* lwzx r0, r7, r24 */
label_8009BC3C:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[24]);   /* lwzx r28, r3, r24 */
label_8009BC40:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 12);   /* mulli r0, r0, 12 */
label_8009BC44:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)4);   /* lwz r6,4(r6) */
label_8009BC48:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[24]);   /* lwzx r29, r4, r24 */
label_8009BC4C:;
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[25] + (u32)(s32)74);   /* lbz r3,74(r25) */
label_8009BC50:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[6] + cpu->gpr[0]);   /* lwzx r4, r6, r0 */
label_8009BC54:;
    cpu->gpr[7] = cpu->gpr[6] + cpu->gpr[0];   /* add r7, r6, r0 */
label_8009BC58:;
    goto label_8009BC64;   /* b 0x8009BC64 */
label_8009BC5C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[5] + 24u;   /* addi r5,r5,24 */
label_8009BC60:;
    cpu->gpr[8] = cpu->gpr[8] + 1u;   /* addi r8,r8,1 */
label_8009BC64:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r8, r3 */
label_8009BC68:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8009BC84;   /* 4, 0, 0x8009BC84 */
label_8009BC6C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)12);   /* lwz r0,12(r25) */
label_8009BC70:;
    cpu->gpr[6] = cpu->gpr[0] + cpu->gpr[5];   /* add r6, r0, r5 */
label_8009BC74:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[6] + (u32)(s32)16);   /* lbz r0,16(r6) */
label_8009BC78:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r0, r0 */
label_8009BC7C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r4 */
label_8009BC80:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009BC5Cu;   /* loop yield: hand the head back */
        goto label_8009BC5C;
    }   /* 12, 0, 0x8009BC5C */
label_8009BC84:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r8, r3 */
label_8009BC88:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8009BCAC;   /* 4, 0, 0x8009BCAC */
label_8009BC8C:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[8] * 24);   /* mulli r0, r8, 24 */
label_8009BC90:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)12);   /* lwz r3,12(r25) */
label_8009BC94:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
label_8009BC98:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lbz r0,16(r3) */
label_8009BC9C:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r0, r0 */
label_8009BCA0:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r0 */
label_8009BCA4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009BCAC;   /* 4, 2, 0x8009BCAC */
label_8009BCA8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8009BCB0;   /* b 0x8009BCB0 */
label_8009BCAC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)8);   /* lwz r3,8(r7) */
label_8009BCB0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r3,8(r3) */
label_8009BCB4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009BCB8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BCC4;   /* 12, 2, 0x8009BCC4 */
label_8009BCBC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lfs f29,0(r3) */
    cpu->ps1[29] = cpu->fpr[29];   /* lfs writes the paired-single half too */
label_8009BCC0:;
    goto label_8009BCC8;   /* b 0x8009BCC8 */
label_8009BCC4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31256);   /* lfs f29,-31256(r2) */
    cpu->ps1[29] = cpu->fpr[29];   /* lfs writes the paired-single half too */
label_8009BCC8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009BCCC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BCD8;   /* 12, 2, 0x8009BCD8 */
label_8009BCD0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCD0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lfs f28,4(r3) */
    cpu->ps1[28] = cpu->fpr[28];   /* lfs writes the paired-single half too */
label_8009BCD4:;
    goto label_8009BCDC;   /* b 0x8009BCDC */
label_8009BCD8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCD8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31252);   /* lfs f28,-31252(r2) */
    cpu->ps1[28] = cpu->fpr[28];   /* lfs writes the paired-single half too */
label_8009BCDC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009BCE0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BCEC;   /* 12, 2, 0x8009BCEC */
label_8009BCE4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lfs f27,12(r3) */
    cpu->ps1[27] = cpu->fpr[27];   /* lfs writes the paired-single half too */
label_8009BCE8:;
    goto label_8009BCF0;   /* b 0x8009BCF0 */
label_8009BCEC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31244);   /* lfs f27,-31244(r2) */
    cpu->ps1[27] = cpu->fpr[27];   /* lfs writes the paired-single half too */
label_8009BCF0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009BCF4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BD00;   /* 12, 2, 0x8009BD00 */
label_8009BCF8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lfs f26,16(r3) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009BCFC:;
    goto label_8009BD04;   /* b 0x8009BD04 */
label_8009BD00:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BD00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31240);   /* lfs f26,-31240(r2) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009BD04:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009BD08:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BD14;   /* 12, 2, 0x8009BD14 */
label_8009BD0C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BD0C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lfs f25,8(r3) */
    cpu->ps1[25] = cpu->fpr[25];   /* lfs writes the paired-single half too */
label_8009BD10:;
    goto label_8009BD18;   /* b 0x8009BD18 */
label_8009BD14:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BD14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31248);   /* lfs f25,-31248(r2) */
    cpu->ps1[25] = cpu->fpr[25];   /* lfs writes the paired-single half too */
label_8009BD18:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BD18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[30], cpu->fpr[25], false);   /* fcmpu cr0, f30, f25 */
label_8009BD1C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BD58;   /* 12, 2, 0x8009BD58 */
label_8009BD20:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BD20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[25];   /* fmr f1, f25 */
label_8009BD24:;
    cpu->lr = 0x8009BD28u;   /* continuation of the call at 8009BD24 */
    return 0x8068A850u;
label_8009BD58:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BD58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[27]) ^ 0x8000000000000000ull);   /* fneg f7, f27 */
label_8009BD5C:;
    ppc_fp_available_inline(cpu, 0x8009BD5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)152, (f32)cpu->fpr[29]);   /* stfs f29,152(r1) */
label_8009BD60:;
    ppc_fp_available_inline(cpu, 0x8009BD60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 26u, 31u);   /* fsubs f0, f26, f31 */
label_8009BD64:;
    ppc_fp_available_inline(cpu, 0x8009BD64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)156, (f32)cpu->fpr[30]);   /* stfs f30,156(r1) */
label_8009BD68:;
    ppc_fp_available_inline(cpu, 0x8009BD68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 7u, 29u, 7u);   /* fmuls f7, f29, f7 */
label_8009BD6C:;
    ppc_fp_available_inline(cpu, 0x8009BD6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[28], cpu->fpr[0], cpu->fpr[31], true, false, false, &r)) cpu->fpr[0] = cpu->ps1[0] = r; }   /* fmadds f0, f28, f0, f31 */
label_8009BD70:;
    ppc_fp_available_inline(cpu, 0x8009BD70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)160, (f32)cpu->fpr[30]);   /* stfs f30,160(r1) */
label_8009BD74:;
    ppc_fp_available_inline(cpu, 0x8009BD74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)164, (f32)cpu->fpr[7]);   /* stfs f7,164(r1) */
label_8009BD78:;
    ppc_fp_available_inline(cpu, 0x8009BD78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)168, (f32)cpu->fpr[30]);   /* stfs f30,168(r1) */
label_8009BD7C:;
    ppc_fp_available_inline(cpu, 0x8009BD7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)172, (f32)cpu->fpr[28]);   /* stfs f28,172(r1) */
label_8009BD80:;
    ppc_fp_available_inline(cpu, 0x8009BD80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)176, (f32)cpu->fpr[30]);   /* stfs f30,176(r1) */
label_8009BD84:;
    ppc_fp_available_inline(cpu, 0x8009BD84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)180, (f32)cpu->fpr[0]);   /* stfs f0,180(r1) */
label_8009BD88:;
    ppc_fp_available_inline(cpu, 0x8009BD88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)184, (f32)cpu->fpr[30]);   /* stfs f30,184(r1) */
label_8009BD8C:;
    ppc_fp_available_inline(cpu, 0x8009BD8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)188, (f32)cpu->fpr[30]);   /* stfs f30,188(r1) */
label_8009BD90:;
    ppc_fp_available_inline(cpu, 0x8009BD90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)192, (f32)cpu->fpr[31]);   /* stfs f31,192(r1) */
label_8009BD94:;
    ppc_fp_available_inline(cpu, 0x8009BD94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)196, (f32)cpu->fpr[30]);   /* stfs f30,196(r1) */
label_8009BD98:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)16);   /* lwz r5,16(r29) */
label_8009BD9C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)20);   /* lwz r4,20(r26) */
label_8009BDA0:;
    cpu->gpr[0] = cpu->gpr[5] + 4294967295u;   /* addi r0,r5,-1 */
label_8009BDA4:;
    cpu->gpr[3] = cpu->gpr[4] + 1u;   /* addi r3,r4,1 */
label_8009BDA8:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0003 */
label_8009BDAC:;
    cpu->gpr[3] = cpu->gpr[3] ? (u32)__builtin_clz(cpu->gpr[3]) : 32u;   /* cntlzw r3, r3 */
label_8009BDB0:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 27) & 0x07FFFFFFu;   /* rlwinm r0, r3, 27, 5, 31 */
label_8009BDB4:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8009BDF4;   /* 4, 1, 0x8009BDF4 */
label_8009BDB8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_8009BDBC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009BED0;   /* 4, 2, 0x8009BED0 */
label_8009BDC0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009BDC4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009BDDC;   /* 4, 2, 0x8009BDDC */
label_8009BDC8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lwz r4,24(r28) */
label_8009BDCC:;
    cpu->gpr[3] = cpu->gpr[1] + 152u;   /* addi r3,r1,152 */
label_8009BDD0:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_8009BDD4:;
    cpu->lr = 0x8009BDD8u;   /* continuation of the call at 8009BDD4 */
    return 0x80618420u;
label_8009BDD8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8009BED0;   /* b 0x8009BED0 */
label_8009BDDC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
label_8009BDE0:;
    cpu->gpr[3] = cpu->gpr[1] + 152u;   /* addi r3,r1,152 */
label_8009BDE4:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8009BDE8:;
    cpu->lr = 0x8009BDECu;   /* continuation of the call at 8009BDE8 */
    return 0x80618420u;
label_8009BDF4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009BDF8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009BE70;   /* 4, 2, 0x8009BE70 */
label_8009BDFC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 4 */
label_8009BE00:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BE5C;   /* 12, 2, 0x8009BE5C */
label_8009BE04:;
    cpu->downcount -= 23u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[4] * 48);   /* mulli r0, r4, 48 */
label_8009BE08:;
    cpu->gpr[3] = cpu->gpr[23];   /* or r3, r23, r23 */
label_8009BE0C:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8009BE10:;
    cpu->gpr[4] = cpu->gpr[27] + cpu->gpr[0];   /* add r4, r27, r0 */
label_8009BE14:;
    ppc_fp_available_inline(cpu, 0x8009BE14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x8009BE14u);   /* psq_l f1, 0(r4), 0, 0 */
label_8009BE18:;
    ppc_fp_available_inline(cpu, 0x8009BE18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x8009BE18u);   /* psq_l f2, 8(r4), 0, 0 */
label_8009BE1C:;
    ppc_fp_available_inline(cpu, 0x8009BE1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x8009BE1Cu);   /* psq_l f3, 16(r4), 0, 0 */
label_8009BE20:;
    ppc_fp_available_inline(cpu, 0x8009BE20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x8009BE20u);   /* psq_l f4, 24(r4), 0, 0 */
label_8009BE24:;
    ppc_fp_available_inline(cpu, 0x8009BE24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x8009BE24u);   /* psq_l f5, 32(r4), 0, 0 */
label_8009BE28:;
    ppc_fp_available_inline(cpu, 0x8009BE28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x8009BE28u);   /* psq_l f6, 40(r4), 0, 0 */
label_8009BE2C:;
    ppc_fp_available_inline(cpu, 0x8009BE2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[23] + (u32)(s32)40, false, 0u, false, 0x8009BE2Cu);   /* psq_st f6, 40(r23), 0, 0 */
label_8009BE30:;
    ppc_fp_available_inline(cpu, 0x8009BE30);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[23] + (u32)(s32)8, false, 0u, false, 0x8009BE30u);   /* psq_st f2, 8(r23), 0, 0 */
label_8009BE34:;
    ppc_fp_available_inline(cpu, 0x8009BE34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[23] + (u32)(s32)24, false, 0u, false, 0x8009BE34u);   /* psq_st f4, 24(r23), 0, 0 */
label_8009BE38:;
    ppc_fp_available_inline(cpu, 0x8009BE38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[23] + (u32)(s32)0, false, 0u, false, 0x8009BE38u);   /* psq_st f1, 0(r23), 0, 0 */
label_8009BE3C:;
    ppc_fp_available_inline(cpu, 0x8009BE3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[23] + (u32)(s32)16, false, 0u, false, 0x8009BE3Cu);   /* psq_st f3, 16(r23), 0, 0 */
label_8009BE40:;
    ppc_fp_available_inline(cpu, 0x8009BE40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[23] + (u32)(s32)32, false, 0u, false, 0x8009BE40u);   /* psq_st f5, 32(r23), 0, 0 */
label_8009BE44:;
    ppc_fp_available_inline(cpu, 0x8009BE44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)116, (f32)cpu->fpr[30]);   /* stfs f30,116(r1) */
label_8009BE48:;
    ppc_fp_available_inline(cpu, 0x8009BE48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)132, (f32)cpu->fpr[30]);   /* stfs f30,132(r1) */
label_8009BE4C:;
    ppc_fp_available_inline(cpu, 0x8009BE4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)148, (f32)cpu->fpr[30]);   /* stfs f30,148(r1) */
label_8009BE50:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lwz r4,24(r28) */
label_8009BE54:;
    cpu->lr = 0x8009BE58u;   /* continuation of the call at 8009BE54 */
    return 0x80618420u;
label_8009BE5C:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[4] * 48);   /* mulli r0, r4, 48 */
label_8009BE60:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lwz r4,24(r28) */
label_8009BE64:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8009BE68:;
    cpu->gpr[3] = cpu->gpr[27] + cpu->gpr[0];   /* add r3, r27, r0 */
label_8009BE6C:;
    cpu->lr = 0x8009BE70u;   /* continuation of the call at 8009BE6C */
    return 0x80618420u;
label_8009BE70:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
label_8009BE74:;
    cpu->gpr[3] = cpu->gpr[1] + 56u;   /* addi r3,r1,56 */
label_8009BE78:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)16);   /* lwz r5,16(r29) */
label_8009BE7C:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_8009BE80:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)20);   /* lwz r6,20(r29) */
label_8009BE84:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r7,24(r29) */
label_8009BE88:;
    cpu->lr = 0x8009BE8Cu;   /* continuation of the call at 8009BE88 */
    return 0x800C0900u;
label_8009BED0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 1u;   /* addi r30,r30,1 */
label_8009BED4:;
    cpu->gpr[24] = cpu->gpr[24] + 4u;   /* addi r24,r24,4 */
label_8009BED8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)236);   /* lwz r0,236(r22) */
label_8009BEDC:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r30, r0 */
label_8009BEE0:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009BC20u;   /* loop yield: hand the head back */
        goto label_8009BC20;
    }   /* 12, 0, 0x8009BC20 */
label_8009BEE4:;
    cpu->downcount -= 18u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 240u;   /* addi r11,r1,240 */
label_8009BEE8:;
    ppc_fp_available_inline(cpu, 0x8009BEE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)360, false, 0u, false, 0x8009BEE8u);   /* psq_l f31, 360(r1), 0, 0 */
label_8009BEEC:;
    ppc_fp_available_inline(cpu, 0x8009BEEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)352);   /* lfd f31,352(r1) */
label_8009BEF0:;
    ppc_fp_available_inline(cpu, 0x8009BEF0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)344, false, 0u, false, 0x8009BEF0u);   /* psq_l f30, 344(r1), 0, 0 */
label_8009BEF4:;
    ppc_fp_available_inline(cpu, 0x8009BEF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)336);   /* lfd f30,336(r1) */
label_8009BEF8:;
    ppc_fp_available_inline(cpu, 0x8009BEF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)328, false, 0u, false, 0x8009BEF8u);   /* psq_l f29, 328(r1), 0, 0 */
label_8009BEFC:;
    ppc_fp_available_inline(cpu, 0x8009BEFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)320);   /* lfd f29,320(r1) */
label_8009BF00:;
    ppc_fp_available_inline(cpu, 0x8009BF00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)312, false, 0u, false, 0x8009BF00u);   /* psq_l f28, 312(r1), 0, 0 */
label_8009BF04:;
    ppc_fp_available_inline(cpu, 0x8009BF04);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)304);   /* lfd f28,304(r1) */
label_8009BF08:;
    ppc_fp_available_inline(cpu, 0x8009BF08);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)296, false, 0u, false, 0x8009BF08u);   /* psq_l f27, 296(r1), 0, 0 */
label_8009BF0C:;
    ppc_fp_available_inline(cpu, 0x8009BF0C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)288);   /* lfd f27,288(r1) */
label_8009BF10:;
    ppc_fp_available_inline(cpu, 0x8009BF10);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)280, false, 0u, false, 0x8009BF10u);   /* psq_l f26, 280(r1), 0, 0 */
label_8009BF14:;
    ppc_fp_available_inline(cpu, 0x8009BF14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)272);   /* lfd f26,272(r1) */
label_8009BF18:;
    ppc_fp_available_inline(cpu, 0x8009BF18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)264, false, 0u, false, 0x8009BF18u);   /* psq_l f25, 264(r1), 0, 0 */
label_8009BF1C:;
    ppc_fp_available_inline(cpu, 0x8009BF1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)256);   /* lfd f25,256(r1) */
label_8009BF20:;
    ppc_fp_available_inline(cpu, 0x8009BF20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)248, false, 0u, false, 0x8009BF20u);   /* psq_l f24, 248(r1), 0, 0 */
label_8009BF24:;
    ppc_fp_available_inline(cpu, 0x8009BF24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[24] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)240);   /* lfd f24,240(r1) */
label_8009BF28:;
    cpu->lr = 0x8009BF2Cu;   /* continuation of the call at 8009BF28 */
    return 0x80695EE4u;
}

u32 tls_native_fn_8009BDEC(CPUState* cpu) {
    goto label_8009BDEC;   /* the region is a graph: enter at the row's pc */
label_8009BC20:;
    cpu->downcount -= 17u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)8);   /* lwz r6,8(r25) */
label_8009BC24:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_8009BC28:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)248);   /* lwz r4,248(r22) */
label_8009BC2C:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8009BC30:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)12);   /* lwz r7,12(r6) */
label_8009BC34:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)240);   /* lwz r3,240(r22) */
label_8009BC38:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[7] + cpu->gpr[24]);   /* lwzx r0, r7, r24 */
label_8009BC3C:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[24]);   /* lwzx r28, r3, r24 */
label_8009BC40:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 12);   /* mulli r0, r0, 12 */
label_8009BC44:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)4);   /* lwz r6,4(r6) */
label_8009BC48:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[24]);   /* lwzx r29, r4, r24 */
label_8009BC4C:;
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[25] + (u32)(s32)74);   /* lbz r3,74(r25) */
label_8009BC50:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[6] + cpu->gpr[0]);   /* lwzx r4, r6, r0 */
label_8009BC54:;
    cpu->gpr[7] = cpu->gpr[6] + cpu->gpr[0];   /* add r7, r6, r0 */
label_8009BC58:;
    goto label_8009BC64;   /* b 0x8009BC64 */
label_8009BC5C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[5] + 24u;   /* addi r5,r5,24 */
label_8009BC60:;
    cpu->gpr[8] = cpu->gpr[8] + 1u;   /* addi r8,r8,1 */
label_8009BC64:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r8, r3 */
label_8009BC68:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8009BC84;   /* 4, 0, 0x8009BC84 */
label_8009BC6C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)12);   /* lwz r0,12(r25) */
label_8009BC70:;
    cpu->gpr[6] = cpu->gpr[0] + cpu->gpr[5];   /* add r6, r0, r5 */
label_8009BC74:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[6] + (u32)(s32)16);   /* lbz r0,16(r6) */
label_8009BC78:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r0, r0 */
label_8009BC7C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r4 */
label_8009BC80:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009BC5Cu;   /* loop yield: hand the head back */
        goto label_8009BC5C;
    }   /* 12, 0, 0x8009BC5C */
label_8009BC84:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r8, r3 */
label_8009BC88:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8009BCAC;   /* 4, 0, 0x8009BCAC */
label_8009BC8C:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[8] * 24);   /* mulli r0, r8, 24 */
label_8009BC90:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)12);   /* lwz r3,12(r25) */
label_8009BC94:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
label_8009BC98:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lbz r0,16(r3) */
label_8009BC9C:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r0, r0 */
label_8009BCA0:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r0 */
label_8009BCA4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009BCAC;   /* 4, 2, 0x8009BCAC */
label_8009BCA8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8009BCB0;   /* b 0x8009BCB0 */
label_8009BCAC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)8);   /* lwz r3,8(r7) */
label_8009BCB0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r3,8(r3) */
label_8009BCB4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009BCB8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BCC4;   /* 12, 2, 0x8009BCC4 */
label_8009BCBC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lfs f29,0(r3) */
    cpu->ps1[29] = cpu->fpr[29];   /* lfs writes the paired-single half too */
label_8009BCC0:;
    goto label_8009BCC8;   /* b 0x8009BCC8 */
label_8009BCC4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31256);   /* lfs f29,-31256(r2) */
    cpu->ps1[29] = cpu->fpr[29];   /* lfs writes the paired-single half too */
label_8009BCC8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009BCCC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BCD8;   /* 12, 2, 0x8009BCD8 */
label_8009BCD0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCD0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lfs f28,4(r3) */
    cpu->ps1[28] = cpu->fpr[28];   /* lfs writes the paired-single half too */
label_8009BCD4:;
    goto label_8009BCDC;   /* b 0x8009BCDC */
label_8009BCD8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCD8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31252);   /* lfs f28,-31252(r2) */
    cpu->ps1[28] = cpu->fpr[28];   /* lfs writes the paired-single half too */
label_8009BCDC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009BCE0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BCEC;   /* 12, 2, 0x8009BCEC */
label_8009BCE4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lfs f27,12(r3) */
    cpu->ps1[27] = cpu->fpr[27];   /* lfs writes the paired-single half too */
label_8009BCE8:;
    goto label_8009BCF0;   /* b 0x8009BCF0 */
label_8009BCEC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31244);   /* lfs f27,-31244(r2) */
    cpu->ps1[27] = cpu->fpr[27];   /* lfs writes the paired-single half too */
label_8009BCF0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009BCF4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BD00;   /* 12, 2, 0x8009BD00 */
label_8009BCF8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lfs f26,16(r3) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009BCFC:;
    goto label_8009BD04;   /* b 0x8009BD04 */
label_8009BD00:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BD00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31240);   /* lfs f26,-31240(r2) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009BD04:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009BD08:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BD14;   /* 12, 2, 0x8009BD14 */
label_8009BD0C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BD0C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lfs f25,8(r3) */
    cpu->ps1[25] = cpu->fpr[25];   /* lfs writes the paired-single half too */
label_8009BD10:;
    goto label_8009BD18;   /* b 0x8009BD18 */
label_8009BD14:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BD14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31248);   /* lfs f25,-31248(r2) */
    cpu->ps1[25] = cpu->fpr[25];   /* lfs writes the paired-single half too */
label_8009BD18:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BD18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[30], cpu->fpr[25], false);   /* fcmpu cr0, f30, f25 */
label_8009BD1C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BD58;   /* 12, 2, 0x8009BD58 */
label_8009BD20:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BD20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[25];   /* fmr f1, f25 */
label_8009BD24:;
    cpu->lr = 0x8009BD28u;   /* continuation of the call at 8009BD24 */
    return 0x8068A850u;
label_8009BD58:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BD58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[27]) ^ 0x8000000000000000ull);   /* fneg f7, f27 */
label_8009BD5C:;
    ppc_fp_available_inline(cpu, 0x8009BD5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)152, (f32)cpu->fpr[29]);   /* stfs f29,152(r1) */
label_8009BD60:;
    ppc_fp_available_inline(cpu, 0x8009BD60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 26u, 31u);   /* fsubs f0, f26, f31 */
label_8009BD64:;
    ppc_fp_available_inline(cpu, 0x8009BD64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)156, (f32)cpu->fpr[30]);   /* stfs f30,156(r1) */
label_8009BD68:;
    ppc_fp_available_inline(cpu, 0x8009BD68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 7u, 29u, 7u);   /* fmuls f7, f29, f7 */
label_8009BD6C:;
    ppc_fp_available_inline(cpu, 0x8009BD6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[28], cpu->fpr[0], cpu->fpr[31], true, false, false, &r)) cpu->fpr[0] = cpu->ps1[0] = r; }   /* fmadds f0, f28, f0, f31 */
label_8009BD70:;
    ppc_fp_available_inline(cpu, 0x8009BD70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)160, (f32)cpu->fpr[30]);   /* stfs f30,160(r1) */
label_8009BD74:;
    ppc_fp_available_inline(cpu, 0x8009BD74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)164, (f32)cpu->fpr[7]);   /* stfs f7,164(r1) */
label_8009BD78:;
    ppc_fp_available_inline(cpu, 0x8009BD78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)168, (f32)cpu->fpr[30]);   /* stfs f30,168(r1) */
label_8009BD7C:;
    ppc_fp_available_inline(cpu, 0x8009BD7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)172, (f32)cpu->fpr[28]);   /* stfs f28,172(r1) */
label_8009BD80:;
    ppc_fp_available_inline(cpu, 0x8009BD80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)176, (f32)cpu->fpr[30]);   /* stfs f30,176(r1) */
label_8009BD84:;
    ppc_fp_available_inline(cpu, 0x8009BD84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)180, (f32)cpu->fpr[0]);   /* stfs f0,180(r1) */
label_8009BD88:;
    ppc_fp_available_inline(cpu, 0x8009BD88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)184, (f32)cpu->fpr[30]);   /* stfs f30,184(r1) */
label_8009BD8C:;
    ppc_fp_available_inline(cpu, 0x8009BD8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)188, (f32)cpu->fpr[30]);   /* stfs f30,188(r1) */
label_8009BD90:;
    ppc_fp_available_inline(cpu, 0x8009BD90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)192, (f32)cpu->fpr[31]);   /* stfs f31,192(r1) */
label_8009BD94:;
    ppc_fp_available_inline(cpu, 0x8009BD94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)196, (f32)cpu->fpr[30]);   /* stfs f30,196(r1) */
label_8009BD98:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)16);   /* lwz r5,16(r29) */
label_8009BD9C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)20);   /* lwz r4,20(r26) */
label_8009BDA0:;
    cpu->gpr[0] = cpu->gpr[5] + 4294967295u;   /* addi r0,r5,-1 */
label_8009BDA4:;
    cpu->gpr[3] = cpu->gpr[4] + 1u;   /* addi r3,r4,1 */
label_8009BDA8:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0003 */
label_8009BDAC:;
    cpu->gpr[3] = cpu->gpr[3] ? (u32)__builtin_clz(cpu->gpr[3]) : 32u;   /* cntlzw r3, r3 */
label_8009BDB0:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 27) & 0x07FFFFFFu;   /* rlwinm r0, r3, 27, 5, 31 */
label_8009BDB4:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8009BDF4;   /* 4, 1, 0x8009BDF4 */
label_8009BDB8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_8009BDBC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009BED0;   /* 4, 2, 0x8009BED0 */
label_8009BDC0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009BDC4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009BDDC;   /* 4, 2, 0x8009BDDC */
label_8009BDC8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lwz r4,24(r28) */
label_8009BDCC:;
    cpu->gpr[3] = cpu->gpr[1] + 152u;   /* addi r3,r1,152 */
label_8009BDD0:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_8009BDD4:;
    cpu->lr = 0x8009BDD8u;   /* continuation of the call at 8009BDD4 */
    return 0x80618420u;
label_8009BDDC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
label_8009BDE0:;
    cpu->gpr[3] = cpu->gpr[1] + 152u;   /* addi r3,r1,152 */
label_8009BDE4:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8009BDE8:;
    cpu->lr = 0x8009BDECu;   /* continuation of the call at 8009BDE8 */
    return 0x80618420u;
label_8009BDEC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] + 3u;   /* addi r31,r31,3 */
label_8009BDF0:;
    goto label_8009BED0;   /* b 0x8009BED0 */
label_8009BDF4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009BDF8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009BE70;   /* 4, 2, 0x8009BE70 */
label_8009BDFC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 4 */
label_8009BE00:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BE5C;   /* 12, 2, 0x8009BE5C */
label_8009BE04:;
    cpu->downcount -= 23u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[4] * 48);   /* mulli r0, r4, 48 */
label_8009BE08:;
    cpu->gpr[3] = cpu->gpr[23];   /* or r3, r23, r23 */
label_8009BE0C:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8009BE10:;
    cpu->gpr[4] = cpu->gpr[27] + cpu->gpr[0];   /* add r4, r27, r0 */
label_8009BE14:;
    ppc_fp_available_inline(cpu, 0x8009BE14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x8009BE14u);   /* psq_l f1, 0(r4), 0, 0 */
label_8009BE18:;
    ppc_fp_available_inline(cpu, 0x8009BE18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x8009BE18u);   /* psq_l f2, 8(r4), 0, 0 */
label_8009BE1C:;
    ppc_fp_available_inline(cpu, 0x8009BE1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x8009BE1Cu);   /* psq_l f3, 16(r4), 0, 0 */
label_8009BE20:;
    ppc_fp_available_inline(cpu, 0x8009BE20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x8009BE20u);   /* psq_l f4, 24(r4), 0, 0 */
label_8009BE24:;
    ppc_fp_available_inline(cpu, 0x8009BE24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x8009BE24u);   /* psq_l f5, 32(r4), 0, 0 */
label_8009BE28:;
    ppc_fp_available_inline(cpu, 0x8009BE28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x8009BE28u);   /* psq_l f6, 40(r4), 0, 0 */
label_8009BE2C:;
    ppc_fp_available_inline(cpu, 0x8009BE2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[23] + (u32)(s32)40, false, 0u, false, 0x8009BE2Cu);   /* psq_st f6, 40(r23), 0, 0 */
label_8009BE30:;
    ppc_fp_available_inline(cpu, 0x8009BE30);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[23] + (u32)(s32)8, false, 0u, false, 0x8009BE30u);   /* psq_st f2, 8(r23), 0, 0 */
label_8009BE34:;
    ppc_fp_available_inline(cpu, 0x8009BE34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[23] + (u32)(s32)24, false, 0u, false, 0x8009BE34u);   /* psq_st f4, 24(r23), 0, 0 */
label_8009BE38:;
    ppc_fp_available_inline(cpu, 0x8009BE38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[23] + (u32)(s32)0, false, 0u, false, 0x8009BE38u);   /* psq_st f1, 0(r23), 0, 0 */
label_8009BE3C:;
    ppc_fp_available_inline(cpu, 0x8009BE3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[23] + (u32)(s32)16, false, 0u, false, 0x8009BE3Cu);   /* psq_st f3, 16(r23), 0, 0 */
label_8009BE40:;
    ppc_fp_available_inline(cpu, 0x8009BE40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[23] + (u32)(s32)32, false, 0u, false, 0x8009BE40u);   /* psq_st f5, 32(r23), 0, 0 */
label_8009BE44:;
    ppc_fp_available_inline(cpu, 0x8009BE44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)116, (f32)cpu->fpr[30]);   /* stfs f30,116(r1) */
label_8009BE48:;
    ppc_fp_available_inline(cpu, 0x8009BE48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)132, (f32)cpu->fpr[30]);   /* stfs f30,132(r1) */
label_8009BE4C:;
    ppc_fp_available_inline(cpu, 0x8009BE4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)148, (f32)cpu->fpr[30]);   /* stfs f30,148(r1) */
label_8009BE50:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lwz r4,24(r28) */
label_8009BE54:;
    cpu->lr = 0x8009BE58u;   /* continuation of the call at 8009BE54 */
    return 0x80618420u;
label_8009BE5C:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[4] * 48);   /* mulli r0, r4, 48 */
label_8009BE60:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lwz r4,24(r28) */
label_8009BE64:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8009BE68:;
    cpu->gpr[3] = cpu->gpr[27] + cpu->gpr[0];   /* add r3, r27, r0 */
label_8009BE6C:;
    cpu->lr = 0x8009BE70u;   /* continuation of the call at 8009BE6C */
    return 0x80618420u;
label_8009BE70:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
label_8009BE74:;
    cpu->gpr[3] = cpu->gpr[1] + 56u;   /* addi r3,r1,56 */
label_8009BE78:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)16);   /* lwz r5,16(r29) */
label_8009BE7C:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_8009BE80:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)20);   /* lwz r6,20(r29) */
label_8009BE84:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r7,24(r29) */
label_8009BE88:;
    cpu->lr = 0x8009BE8Cu;   /* continuation of the call at 8009BE88 */
    return 0x800C0900u;
label_8009BED0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 1u;   /* addi r30,r30,1 */
label_8009BED4:;
    cpu->gpr[24] = cpu->gpr[24] + 4u;   /* addi r24,r24,4 */
label_8009BED8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)236);   /* lwz r0,236(r22) */
label_8009BEDC:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r30, r0 */
label_8009BEE0:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009BC20u;   /* loop yield: hand the head back */
        goto label_8009BC20;
    }   /* 12, 0, 0x8009BC20 */
label_8009BEE4:;
    cpu->downcount -= 18u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 240u;   /* addi r11,r1,240 */
label_8009BEE8:;
    ppc_fp_available_inline(cpu, 0x8009BEE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)360, false, 0u, false, 0x8009BEE8u);   /* psq_l f31, 360(r1), 0, 0 */
label_8009BEEC:;
    ppc_fp_available_inline(cpu, 0x8009BEEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)352);   /* lfd f31,352(r1) */
label_8009BEF0:;
    ppc_fp_available_inline(cpu, 0x8009BEF0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)344, false, 0u, false, 0x8009BEF0u);   /* psq_l f30, 344(r1), 0, 0 */
label_8009BEF4:;
    ppc_fp_available_inline(cpu, 0x8009BEF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)336);   /* lfd f30,336(r1) */
label_8009BEF8:;
    ppc_fp_available_inline(cpu, 0x8009BEF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)328, false, 0u, false, 0x8009BEF8u);   /* psq_l f29, 328(r1), 0, 0 */
label_8009BEFC:;
    ppc_fp_available_inline(cpu, 0x8009BEFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)320);   /* lfd f29,320(r1) */
label_8009BF00:;
    ppc_fp_available_inline(cpu, 0x8009BF00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)312, false, 0u, false, 0x8009BF00u);   /* psq_l f28, 312(r1), 0, 0 */
label_8009BF04:;
    ppc_fp_available_inline(cpu, 0x8009BF04);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)304);   /* lfd f28,304(r1) */
label_8009BF08:;
    ppc_fp_available_inline(cpu, 0x8009BF08);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)296, false, 0u, false, 0x8009BF08u);   /* psq_l f27, 296(r1), 0, 0 */
label_8009BF0C:;
    ppc_fp_available_inline(cpu, 0x8009BF0C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)288);   /* lfd f27,288(r1) */
label_8009BF10:;
    ppc_fp_available_inline(cpu, 0x8009BF10);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)280, false, 0u, false, 0x8009BF10u);   /* psq_l f26, 280(r1), 0, 0 */
label_8009BF14:;
    ppc_fp_available_inline(cpu, 0x8009BF14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)272);   /* lfd f26,272(r1) */
label_8009BF18:;
    ppc_fp_available_inline(cpu, 0x8009BF18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)264, false, 0u, false, 0x8009BF18u);   /* psq_l f25, 264(r1), 0, 0 */
label_8009BF1C:;
    ppc_fp_available_inline(cpu, 0x8009BF1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)256);   /* lfd f25,256(r1) */
label_8009BF20:;
    ppc_fp_available_inline(cpu, 0x8009BF20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)248, false, 0u, false, 0x8009BF20u);   /* psq_l f24, 248(r1), 0, 0 */
label_8009BF24:;
    ppc_fp_available_inline(cpu, 0x8009BF24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[24] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)240);   /* lfd f24,240(r1) */
label_8009BF28:;
    cpu->lr = 0x8009BF2Cu;   /* continuation of the call at 8009BF28 */
    return 0x80695EE4u;
}

u32 tls_native_fn_8009BE58(CPUState* cpu) {
    goto label_8009BE58;   /* the region is a graph: enter at the row's pc */
label_8009BE58:;
    goto label_8009BE70;   /* b 0x8009BE70 */
label_8009BE70:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
label_8009BE74:;
    cpu->gpr[3] = cpu->gpr[1] + 56u;   /* addi r3,r1,56 */
label_8009BE78:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)16);   /* lwz r5,16(r29) */
label_8009BE7C:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_8009BE80:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)20);   /* lwz r6,20(r29) */
label_8009BE84:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r7,24(r29) */
label_8009BE88:;
    cpu->lr = 0x8009BE8Cu;   /* continuation of the call at 8009BE88 */
    return 0x800C0900u;
}

u32 tls_native_fn_8009BE70(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
    cpu->gpr[3] = cpu->gpr[1] + 56u;   /* addi r3,r1,56 */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)16);   /* lwz r5,16(r29) */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)20);   /* lwz r6,20(r29) */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r7,24(r29) */
    cpu->lr = 0x8009BE8Cu;
    return 0x800C0900u;
}

u32 tls_native_fn_8009BE8C(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x8009BE8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)160);   /* lfs f8,160(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 152u;   /* addi r3,r1,152 */
    ppc_fp_available_inline(cpu, 0x8009BE94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)164);   /* lfs f7,164(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 56u;   /* addi r4,r1,56 */
    ppc_fp_available_inline(cpu, 0x8009BE9C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)176);   /* lfs f9,176(r1) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[1] + 8u;   /* addi r5,r1,8 */
    ppc_fp_available_inline(cpu, 0x8009BEA4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)180);   /* lfs f0,180(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8009BEA8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)160, (f32)cpu->fpr[7]);   /* stfs f7,160(r1) */
    ppc_fp_available_inline(cpu, 0x8009BEAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)164, (f32)cpu->fpr[8]);   /* stfs f8,164(r1) */
    ppc_fp_available_inline(cpu, 0x8009BEB0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)176, (f32)cpu->fpr[0]);   /* stfs f0,176(r1) */
    ppc_fp_available_inline(cpu, 0x8009BEB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)180, (f32)cpu->fpr[9]);   /* stfs f9,180(r1) */
    cpu->lr = 0x8009BEBCu;
    return 0x805F89F0u;
}

u32 tls_native_fn_8009BEBC(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x8009BECCu;
    return 0x80618420u;
}

u32 tls_native_fn_8009BECC(CPUState* cpu) {
    goto label_8009BECC;   /* the region is a graph: enter at the row's pc */
label_8009BC20:;
    cpu->downcount -= 17u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)8);   /* lwz r6,8(r25) */
label_8009BC24:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_8009BC28:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)248);   /* lwz r4,248(r22) */
label_8009BC2C:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8009BC30:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)12);   /* lwz r7,12(r6) */
label_8009BC34:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)240);   /* lwz r3,240(r22) */
label_8009BC38:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[7] + cpu->gpr[24]);   /* lwzx r0, r7, r24 */
label_8009BC3C:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[24]);   /* lwzx r28, r3, r24 */
label_8009BC40:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 12);   /* mulli r0, r0, 12 */
label_8009BC44:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)4);   /* lwz r6,4(r6) */
label_8009BC48:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[24]);   /* lwzx r29, r4, r24 */
label_8009BC4C:;
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[25] + (u32)(s32)74);   /* lbz r3,74(r25) */
label_8009BC50:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[6] + cpu->gpr[0]);   /* lwzx r4, r6, r0 */
label_8009BC54:;
    cpu->gpr[7] = cpu->gpr[6] + cpu->gpr[0];   /* add r7, r6, r0 */
label_8009BC58:;
    goto label_8009BC64;   /* b 0x8009BC64 */
label_8009BC5C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[5] + 24u;   /* addi r5,r5,24 */
label_8009BC60:;
    cpu->gpr[8] = cpu->gpr[8] + 1u;   /* addi r8,r8,1 */
label_8009BC64:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r8, r3 */
label_8009BC68:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8009BC84;   /* 4, 0, 0x8009BC84 */
label_8009BC6C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)12);   /* lwz r0,12(r25) */
label_8009BC70:;
    cpu->gpr[6] = cpu->gpr[0] + cpu->gpr[5];   /* add r6, r0, r5 */
label_8009BC74:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[6] + (u32)(s32)16);   /* lbz r0,16(r6) */
label_8009BC78:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r0, r0 */
label_8009BC7C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r4 */
label_8009BC80:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009BC5Cu;   /* loop yield: hand the head back */
        goto label_8009BC5C;
    }   /* 12, 0, 0x8009BC5C */
label_8009BC84:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r8, r3 */
label_8009BC88:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8009BCAC;   /* 4, 0, 0x8009BCAC */
label_8009BC8C:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[8] * 24);   /* mulli r0, r8, 24 */
label_8009BC90:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)12);   /* lwz r3,12(r25) */
label_8009BC94:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
label_8009BC98:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lbz r0,16(r3) */
label_8009BC9C:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r0, r0 */
label_8009BCA0:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r0 */
label_8009BCA4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009BCAC;   /* 4, 2, 0x8009BCAC */
label_8009BCA8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8009BCB0;   /* b 0x8009BCB0 */
label_8009BCAC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)8);   /* lwz r3,8(r7) */
label_8009BCB0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r3,8(r3) */
label_8009BCB4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009BCB8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BCC4;   /* 12, 2, 0x8009BCC4 */
label_8009BCBC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lfs f29,0(r3) */
    cpu->ps1[29] = cpu->fpr[29];   /* lfs writes the paired-single half too */
label_8009BCC0:;
    goto label_8009BCC8;   /* b 0x8009BCC8 */
label_8009BCC4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31256);   /* lfs f29,-31256(r2) */
    cpu->ps1[29] = cpu->fpr[29];   /* lfs writes the paired-single half too */
label_8009BCC8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009BCCC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BCD8;   /* 12, 2, 0x8009BCD8 */
label_8009BCD0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCD0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lfs f28,4(r3) */
    cpu->ps1[28] = cpu->fpr[28];   /* lfs writes the paired-single half too */
label_8009BCD4:;
    goto label_8009BCDC;   /* b 0x8009BCDC */
label_8009BCD8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCD8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31252);   /* lfs f28,-31252(r2) */
    cpu->ps1[28] = cpu->fpr[28];   /* lfs writes the paired-single half too */
label_8009BCDC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009BCE0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BCEC;   /* 12, 2, 0x8009BCEC */
label_8009BCE4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lfs f27,12(r3) */
    cpu->ps1[27] = cpu->fpr[27];   /* lfs writes the paired-single half too */
label_8009BCE8:;
    goto label_8009BCF0;   /* b 0x8009BCF0 */
label_8009BCEC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31244);   /* lfs f27,-31244(r2) */
    cpu->ps1[27] = cpu->fpr[27];   /* lfs writes the paired-single half too */
label_8009BCF0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009BCF4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BD00;   /* 12, 2, 0x8009BD00 */
label_8009BCF8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BCF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lfs f26,16(r3) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009BCFC:;
    goto label_8009BD04;   /* b 0x8009BD04 */
label_8009BD00:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BD00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31240);   /* lfs f26,-31240(r2) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8009BD04:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009BD08:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BD14;   /* 12, 2, 0x8009BD14 */
label_8009BD0C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BD0C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lfs f25,8(r3) */
    cpu->ps1[25] = cpu->fpr[25];   /* lfs writes the paired-single half too */
label_8009BD10:;
    goto label_8009BD18;   /* b 0x8009BD18 */
label_8009BD14:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BD14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31248);   /* lfs f25,-31248(r2) */
    cpu->ps1[25] = cpu->fpr[25];   /* lfs writes the paired-single half too */
label_8009BD18:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BD18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[30], cpu->fpr[25], false);   /* fcmpu cr0, f30, f25 */
label_8009BD1C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BD58;   /* 12, 2, 0x8009BD58 */
label_8009BD20:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BD20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[25];   /* fmr f1, f25 */
label_8009BD24:;
    cpu->lr = 0x8009BD28u;   /* continuation of the call at 8009BD24 */
    return 0x8068A850u;
label_8009BD58:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BD58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[27]) ^ 0x8000000000000000ull);   /* fneg f7, f27 */
label_8009BD5C:;
    ppc_fp_available_inline(cpu, 0x8009BD5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)152, (f32)cpu->fpr[29]);   /* stfs f29,152(r1) */
label_8009BD60:;
    ppc_fp_available_inline(cpu, 0x8009BD60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 26u, 31u);   /* fsubs f0, f26, f31 */
label_8009BD64:;
    ppc_fp_available_inline(cpu, 0x8009BD64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)156, (f32)cpu->fpr[30]);   /* stfs f30,156(r1) */
label_8009BD68:;
    ppc_fp_available_inline(cpu, 0x8009BD68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 7u, 29u, 7u);   /* fmuls f7, f29, f7 */
label_8009BD6C:;
    ppc_fp_available_inline(cpu, 0x8009BD6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[28], cpu->fpr[0], cpu->fpr[31], true, false, false, &r)) cpu->fpr[0] = cpu->ps1[0] = r; }   /* fmadds f0, f28, f0, f31 */
label_8009BD70:;
    ppc_fp_available_inline(cpu, 0x8009BD70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)160, (f32)cpu->fpr[30]);   /* stfs f30,160(r1) */
label_8009BD74:;
    ppc_fp_available_inline(cpu, 0x8009BD74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)164, (f32)cpu->fpr[7]);   /* stfs f7,164(r1) */
label_8009BD78:;
    ppc_fp_available_inline(cpu, 0x8009BD78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)168, (f32)cpu->fpr[30]);   /* stfs f30,168(r1) */
label_8009BD7C:;
    ppc_fp_available_inline(cpu, 0x8009BD7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)172, (f32)cpu->fpr[28]);   /* stfs f28,172(r1) */
label_8009BD80:;
    ppc_fp_available_inline(cpu, 0x8009BD80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)176, (f32)cpu->fpr[30]);   /* stfs f30,176(r1) */
label_8009BD84:;
    ppc_fp_available_inline(cpu, 0x8009BD84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)180, (f32)cpu->fpr[0]);   /* stfs f0,180(r1) */
label_8009BD88:;
    ppc_fp_available_inline(cpu, 0x8009BD88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)184, (f32)cpu->fpr[30]);   /* stfs f30,184(r1) */
label_8009BD8C:;
    ppc_fp_available_inline(cpu, 0x8009BD8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)188, (f32)cpu->fpr[30]);   /* stfs f30,188(r1) */
label_8009BD90:;
    ppc_fp_available_inline(cpu, 0x8009BD90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)192, (f32)cpu->fpr[31]);   /* stfs f31,192(r1) */
label_8009BD94:;
    ppc_fp_available_inline(cpu, 0x8009BD94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)196, (f32)cpu->fpr[30]);   /* stfs f30,196(r1) */
label_8009BD98:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)16);   /* lwz r5,16(r29) */
label_8009BD9C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)20);   /* lwz r4,20(r26) */
label_8009BDA0:;
    cpu->gpr[0] = cpu->gpr[5] + 4294967295u;   /* addi r0,r5,-1 */
label_8009BDA4:;
    cpu->gpr[3] = cpu->gpr[4] + 1u;   /* addi r3,r4,1 */
label_8009BDA8:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0003 */
label_8009BDAC:;
    cpu->gpr[3] = cpu->gpr[3] ? (u32)__builtin_clz(cpu->gpr[3]) : 32u;   /* cntlzw r3, r3 */
label_8009BDB0:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 27) & 0x07FFFFFFu;   /* rlwinm r0, r3, 27, 5, 31 */
label_8009BDB4:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8009BDF4;   /* 4, 1, 0x8009BDF4 */
label_8009BDB8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_8009BDBC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009BED0;   /* 4, 2, 0x8009BED0 */
label_8009BDC0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009BDC4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009BDDC;   /* 4, 2, 0x8009BDDC */
label_8009BDC8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lwz r4,24(r28) */
label_8009BDCC:;
    cpu->gpr[3] = cpu->gpr[1] + 152u;   /* addi r3,r1,152 */
label_8009BDD0:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_8009BDD4:;
    cpu->lr = 0x8009BDD8u;   /* continuation of the call at 8009BDD4 */
    return 0x80618420u;
label_8009BDDC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
label_8009BDE0:;
    cpu->gpr[3] = cpu->gpr[1] + 152u;   /* addi r3,r1,152 */
label_8009BDE4:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8009BDE8:;
    cpu->lr = 0x8009BDECu;   /* continuation of the call at 8009BDE8 */
    return 0x80618420u;
label_8009BDF4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009BDF8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009BE70;   /* 4, 2, 0x8009BE70 */
label_8009BDFC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 4 */
label_8009BE00:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BE5C;   /* 12, 2, 0x8009BE5C */
label_8009BE04:;
    cpu->downcount -= 23u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[4] * 48);   /* mulli r0, r4, 48 */
label_8009BE08:;
    cpu->gpr[3] = cpu->gpr[23];   /* or r3, r23, r23 */
label_8009BE0C:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8009BE10:;
    cpu->gpr[4] = cpu->gpr[27] + cpu->gpr[0];   /* add r4, r27, r0 */
label_8009BE14:;
    ppc_fp_available_inline(cpu, 0x8009BE14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x8009BE14u);   /* psq_l f1, 0(r4), 0, 0 */
label_8009BE18:;
    ppc_fp_available_inline(cpu, 0x8009BE18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x8009BE18u);   /* psq_l f2, 8(r4), 0, 0 */
label_8009BE1C:;
    ppc_fp_available_inline(cpu, 0x8009BE1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x8009BE1Cu);   /* psq_l f3, 16(r4), 0, 0 */
label_8009BE20:;
    ppc_fp_available_inline(cpu, 0x8009BE20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x8009BE20u);   /* psq_l f4, 24(r4), 0, 0 */
label_8009BE24:;
    ppc_fp_available_inline(cpu, 0x8009BE24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x8009BE24u);   /* psq_l f5, 32(r4), 0, 0 */
label_8009BE28:;
    ppc_fp_available_inline(cpu, 0x8009BE28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x8009BE28u);   /* psq_l f6, 40(r4), 0, 0 */
label_8009BE2C:;
    ppc_fp_available_inline(cpu, 0x8009BE2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[23] + (u32)(s32)40, false, 0u, false, 0x8009BE2Cu);   /* psq_st f6, 40(r23), 0, 0 */
label_8009BE30:;
    ppc_fp_available_inline(cpu, 0x8009BE30);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[23] + (u32)(s32)8, false, 0u, false, 0x8009BE30u);   /* psq_st f2, 8(r23), 0, 0 */
label_8009BE34:;
    ppc_fp_available_inline(cpu, 0x8009BE34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[23] + (u32)(s32)24, false, 0u, false, 0x8009BE34u);   /* psq_st f4, 24(r23), 0, 0 */
label_8009BE38:;
    ppc_fp_available_inline(cpu, 0x8009BE38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[23] + (u32)(s32)0, false, 0u, false, 0x8009BE38u);   /* psq_st f1, 0(r23), 0, 0 */
label_8009BE3C:;
    ppc_fp_available_inline(cpu, 0x8009BE3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[23] + (u32)(s32)16, false, 0u, false, 0x8009BE3Cu);   /* psq_st f3, 16(r23), 0, 0 */
label_8009BE40:;
    ppc_fp_available_inline(cpu, 0x8009BE40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[23] + (u32)(s32)32, false, 0u, false, 0x8009BE40u);   /* psq_st f5, 32(r23), 0, 0 */
label_8009BE44:;
    ppc_fp_available_inline(cpu, 0x8009BE44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)116, (f32)cpu->fpr[30]);   /* stfs f30,116(r1) */
label_8009BE48:;
    ppc_fp_available_inline(cpu, 0x8009BE48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)132, (f32)cpu->fpr[30]);   /* stfs f30,132(r1) */
label_8009BE4C:;
    ppc_fp_available_inline(cpu, 0x8009BE4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)148, (f32)cpu->fpr[30]);   /* stfs f30,148(r1) */
label_8009BE50:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lwz r4,24(r28) */
label_8009BE54:;
    cpu->lr = 0x8009BE58u;   /* continuation of the call at 8009BE54 */
    return 0x80618420u;
label_8009BE5C:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[4] * 48);   /* mulli r0, r4, 48 */
label_8009BE60:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lwz r4,24(r28) */
label_8009BE64:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8009BE68:;
    cpu->gpr[3] = cpu->gpr[27] + cpu->gpr[0];   /* add r3, r27, r0 */
label_8009BE6C:;
    cpu->lr = 0x8009BE70u;   /* continuation of the call at 8009BE6C */
    return 0x80618420u;
label_8009BE70:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
label_8009BE74:;
    cpu->gpr[3] = cpu->gpr[1] + 56u;   /* addi r3,r1,56 */
label_8009BE78:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)16);   /* lwz r5,16(r29) */
label_8009BE7C:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_8009BE80:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)20);   /* lwz r6,20(r29) */
label_8009BE84:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r7,24(r29) */
label_8009BE88:;
    cpu->lr = 0x8009BE8Cu;   /* continuation of the call at 8009BE88 */
    return 0x800C0900u;
label_8009BECC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] + 3u;   /* addi r31,r31,3 */
label_8009BED0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 1u;   /* addi r30,r30,1 */
label_8009BED4:;
    cpu->gpr[24] = cpu->gpr[24] + 4u;   /* addi r24,r24,4 */
label_8009BED8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)236);   /* lwz r0,236(r22) */
label_8009BEDC:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r30, r0 */
label_8009BEE0:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009BC20u;   /* loop yield: hand the head back */
        goto label_8009BC20;
    }   /* 12, 0, 0x8009BC20 */
label_8009BEE4:;
    cpu->downcount -= 18u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 240u;   /* addi r11,r1,240 */
label_8009BEE8:;
    ppc_fp_available_inline(cpu, 0x8009BEE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)360, false, 0u, false, 0x8009BEE8u);   /* psq_l f31, 360(r1), 0, 0 */
label_8009BEEC:;
    ppc_fp_available_inline(cpu, 0x8009BEEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)352);   /* lfd f31,352(r1) */
label_8009BEF0:;
    ppc_fp_available_inline(cpu, 0x8009BEF0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)344, false, 0u, false, 0x8009BEF0u);   /* psq_l f30, 344(r1), 0, 0 */
label_8009BEF4:;
    ppc_fp_available_inline(cpu, 0x8009BEF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)336);   /* lfd f30,336(r1) */
label_8009BEF8:;
    ppc_fp_available_inline(cpu, 0x8009BEF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)328, false, 0u, false, 0x8009BEF8u);   /* psq_l f29, 328(r1), 0, 0 */
label_8009BEFC:;
    ppc_fp_available_inline(cpu, 0x8009BEFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)320);   /* lfd f29,320(r1) */
label_8009BF00:;
    ppc_fp_available_inline(cpu, 0x8009BF00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)312, false, 0u, false, 0x8009BF00u);   /* psq_l f28, 312(r1), 0, 0 */
label_8009BF04:;
    ppc_fp_available_inline(cpu, 0x8009BF04);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)304);   /* lfd f28,304(r1) */
label_8009BF08:;
    ppc_fp_available_inline(cpu, 0x8009BF08);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)296, false, 0u, false, 0x8009BF08u);   /* psq_l f27, 296(r1), 0, 0 */
label_8009BF0C:;
    ppc_fp_available_inline(cpu, 0x8009BF0C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)288);   /* lfd f27,288(r1) */
label_8009BF10:;
    ppc_fp_available_inline(cpu, 0x8009BF10);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)280, false, 0u, false, 0x8009BF10u);   /* psq_l f26, 280(r1), 0, 0 */
label_8009BF14:;
    ppc_fp_available_inline(cpu, 0x8009BF14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)272);   /* lfd f26,272(r1) */
label_8009BF18:;
    ppc_fp_available_inline(cpu, 0x8009BF18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)264, false, 0u, false, 0x8009BF18u);   /* psq_l f25, 264(r1), 0, 0 */
label_8009BF1C:;
    ppc_fp_available_inline(cpu, 0x8009BF1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)256);   /* lfd f25,256(r1) */
label_8009BF20:;
    ppc_fp_available_inline(cpu, 0x8009BF20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)248, false, 0u, false, 0x8009BF20u);   /* psq_l f24, 248(r1), 0, 0 */
label_8009BF24:;
    ppc_fp_available_inline(cpu, 0x8009BF24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[24] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)240);   /* lfd f24,240(r1) */
label_8009BF28:;
    cpu->lr = 0x8009BF2Cu;   /* continuation of the call at 8009BF28 */
    return 0x80695EE4u;
}

u32 tls_native_fn_8009BF2C(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)372);   /* lwz r0,372(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 368u;   /* addi r1,r1,368 */
    return cpu->lr;   /* blr */
}
