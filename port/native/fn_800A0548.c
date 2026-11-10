/* Port of fn_800A0548 (0x800A0548, game_gauge.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800A0548  tls_native_fn_800A0548  pc  none  yield:0x800A056C   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_800A0548(CPUState* cpu) {
    goto label_800A0548;   /* the region is a graph: enter at the row's pc */
label_800A0548:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
label_800A054C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800A0550:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_800A0554:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
label_800A0558:;
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r9,8(r3) */
label_800A055C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[9] + (u32)(s32)20);   /* lwz r0,20(r9) */
label_800A0560:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_800A0564:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800A0568:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800A0598;   /* 4, 1, 0x800A0598 */
label_800A056C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[9] + (u32)(s32)24);   /* lwz r7,24(r9) */
label_800A0570:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[7] + cpu->gpr[8]);   /* lwzx r7, r7, r8 */
label_800A0574:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)20);   /* lwz r0,20(r7) */
label_800A0578:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r5 */
label_800A057C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A0590;   /* 4, 2, 0x800A0590 */
label_800A0580:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[7];   /* or r5, r7, r7 */
label_800A0584:;
    cpu->lr = 0x800A0588u;   /* the chunk's bl */
    goto label_800A0610;   /* INLINED: the callee cannot return, so its code is in this region */
label_800A0590:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[8] = cpu->gpr[8] + 4u;   /* addi r8,r8,4 */
label_800A0594:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A056Cu;   /* loop yield: hand the head back */
        goto label_800A056C;
    }   /* 16, 0, 0x800A056C */
label_800A0598:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800A059C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
label_800A05A0:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800A05A4:;
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
label_800A05A8:;
    return cpu->lr;   /* blr */
label_800A0610:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-144; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -144(r1) */
label_800A0614:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800A0618:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)148, cpu->gpr[0]);   /* stw r0,148(r1) */
label_800A061C:;
    cpu->gpr[11] = cpu->gpr[1] + 96u;   /* addi r11,r1,96 */
label_800A0620:;
    ppc_fp_available_inline(cpu, 0x800A0620);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)128, cpu->fpr[31]);   /* stfd f31,128(r1) */
label_800A0624:;
    ppc_fp_available_inline(cpu, 0x800A0624);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x800A0624u);   /* psq_st f31, 136(r1), 0, 0 */
label_800A0628:;
    ppc_fp_available_inline(cpu, 0x800A0628);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)112, cpu->fpr[30]);   /* stfd f30,112(r1) */
label_800A062C:;
    ppc_fp_available_inline(cpu, 0x800A062C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)120, false, 0u, false, 0x800A062Cu);   /* psq_st f30, 120(r1), 0, 0 */
label_800A0630:;
    ppc_fp_available_inline(cpu, 0x800A0630);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->fpr[29]);   /* stfd f29,96(r1) */
label_800A0634:;
    ppc_fp_available_inline(cpu, 0x800A0634);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x800A0634u);   /* psq_st f29, 104(r1), 0, 0 */
label_800A0638:;
    cpu->lr = 0x800A063Cu;   /* continuation of the call at 800A0638 */
    return 0x80695EACu;
}
