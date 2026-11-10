/* Port of fn_80094F14 (0x80094F14, game_target.c) - 2 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80094F14  tls_native_fn_80094F14  pc  none  yield:0x80094F4C   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x80094F60  tls_native_fn_80094F60  pc  none  ret:52,yield:0x80094F4C   # piece 1 (returns the caller's lr from r1+52 - 4 columns?)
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

u32 tls_native_fn_80094F14(CPUState* cpu) {
    goto label_80094F14;   /* the region is a graph: enter at the row's pc */
label_80094F14:;
    cpu->downcount -= 14u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-48; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -48(r1) */
label_80094F18:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80094F1C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
label_80094F20:;
    ppc_fp_available_inline(cpu, 0x80094F20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)40, cpu->fpr[31]);   /* stfd f31,40(r1) */
label_80094F24:;
    ppc_fp_available_inline(cpu, 0x80094F24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = cpu->fpr[2];   /* fmr f31, f2 */
label_80094F28:;
    ppc_fp_available_inline(cpu, 0x80094F28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->fpr[30]);   /* stfd f30,32(r1) */
label_80094F2C:;
    ppc_fp_available_inline(cpu, 0x80094F2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = cpu->fpr[1];   /* fmr f30, f1 */
label_80094F30:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[31]);   /* stw r31,28(r1) */
label_80094F34:;
    cpu->gpr[31] = 0u;   /* li r31,0 */
label_80094F38:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[30]);   /* stw r30,24(r1) */
label_80094F3C:;
    cpu->gpr[30] = 0u;   /* li r30,0 */
label_80094F40:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[29]);   /* stw r29,20(r1) */
label_80094F44:;
    cpu->gpr[29] = cpu->gpr[3];   /* or r29, r3, r3 */
label_80094F48:;
    goto label_80094F68;   /* b 0x80094F68 */
label_80094F4C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)264);   /* lwz r3,264(r29) */
label_80094F50:;
    ppc_fp_available_inline(cpu, 0x80094F50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80094F54:;
    ppc_fp_available_inline(cpu, 0x80094F54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = cpu->fpr[31];   /* fmr f2, f31 */
label_80094F58:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[31]);   /* lwzx r3, r3, r31 */
label_80094F5C:;
    cpu->lr = 0x80094F60u;   /* continuation of the call at 80094F5C */
    return 0x80081514u;
label_80094F68:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)260);   /* lwz r0,260(r29) */
label_80094F6C:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_80094F70:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80094F4Cu;   /* loop yield: hand the head back */
        goto label_80094F4C;
    }   /* 12, 0, 0x80094F4C */
label_80094F74:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_80094F78:;
    ppc_fp_available_inline(cpu, 0x80094F78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lfd f31,40(r1) */
label_80094F7C:;
    ppc_fp_available_inline(cpu, 0x80094F7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)32);   /* lfd f30,32(r1) */
label_80094F80:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_80094F84:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_80094F88:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_80094F8C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80094F90:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_80094F94:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80094F60(CPUState* cpu) {
    goto label_80094F60;   /* the region is a graph: enter at the row's pc */
label_80094F4C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)264);   /* lwz r3,264(r29) */
label_80094F50:;
    ppc_fp_available_inline(cpu, 0x80094F50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
label_80094F54:;
    ppc_fp_available_inline(cpu, 0x80094F54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = cpu->fpr[31];   /* fmr f2, f31 */
label_80094F58:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[31]);   /* lwzx r3, r3, r31 */
label_80094F5C:;
    cpu->lr = 0x80094F60u;   /* continuation of the call at 80094F5C */
    return 0x80081514u;
label_80094F60:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] + 4u;   /* addi r31,r31,4 */
label_80094F64:;
    cpu->gpr[30] = cpu->gpr[30] + 1u;   /* addi r30,r30,1 */
label_80094F68:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)260);   /* lwz r0,260(r29) */
label_80094F6C:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_80094F70:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80094F4Cu;   /* loop yield: hand the head back */
        goto label_80094F4C;
    }   /* 12, 0, 0x80094F4C */
label_80094F74:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_80094F78:;
    ppc_fp_available_inline(cpu, 0x80094F78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lfd f31,40(r1) */
label_80094F7C:;
    ppc_fp_available_inline(cpu, 0x80094F7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)32);   /* lfd f30,32(r1) */
label_80094F80:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_80094F84:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_80094F88:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_80094F8C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80094F90:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_80094F94:;
    return cpu->lr;   /* blr */
}
