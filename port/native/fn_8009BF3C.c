/* Port of atn_Model_setupMeshMaterial (0x8009BF3C, game_reticle.c) - 28 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8009BF3C  tls_native_fn_8009BF3C  pc  none   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x8009BF9C  tls_native_fn_8009BF9C  pc  none   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x8009BFA8  tls_native_fn_8009BFA8  pc  none   # piece 2 (returns cpu->lr)
// PORT-ROW: 0x8009BFCC  tls_native_fn_8009BFCC  pc  none  0x80615C40	0x8009C0D0   # piece 3
// PORT-ROW: 0x8009C0D0  tls_native_fn_8009C0D0  pc  none   # piece 4 (returns cpu->lr)
// PORT-ROW: 0x8009C0F0  tls_native_fn_8009C0F0  pc  none   # piece 5 (returns cpu->lr)
// PORT-ROW: 0x8009C108  tls_native_fn_8009C108  pc  none  0x806175F0	0x8009C180   # piece 6
// PORT-ROW: 0x8009C180  tls_native_fn_8009C180  pc  none  0x80615B60	0x8009C194   # piece 7
// PORT-ROW: 0x8009C194  tls_native_fn_8009C194  pc  none   # piece 8 (returns cpu->lr)
// PORT-ROW: 0x8009C1B0  tls_native_fn_8009C1B0  pc  none  0x8007642C	0x8009C1C0   # piece 9
// PORT-ROW: 0x8009C1C0  tls_native_fn_8009C1C0  pc  none  ret:228   # piece 10 (returns the caller's lr from r1+228 - 4 columns?)
// PORT-ROW: 0x8009C1E4  tls_native_fn_8009C1E4  pc  none  0x80615B60	0x8009C1F8   # piece 11
// PORT-ROW: 0x8009C1F8  tls_native_fn_8009C1F8  pc  none  0x806175F0	0x8009C22C   # piece 12
// PORT-ROW: 0x8009C22C  tls_native_fn_8009C22C  pc  none  0x80617520	0x8009C240   # piece 13
// PORT-ROW: 0x8009C240  tls_native_fn_8009C240  pc  none  0x80617520	0x8009C254   # piece 14
// PORT-ROW: 0x8009C254  tls_native_fn_8009C254  pc  none  0x80617520	0x8009C268   # piece 15
// PORT-ROW: 0x8009C268  tls_native_fn_8009C268  pc  none  0x80615C40	0x8009C36C   # piece 16
// PORT-ROW: 0x8009C36C  tls_native_fn_8009C36C  pc  none   # piece 17 (returns cpu->lr)
// PORT-ROW: 0x8009C38C  tls_native_fn_8009C38C  pc  none   # piece 18 (returns cpu->lr)
// PORT-ROW: 0x8009C3A4  tls_native_fn_8009C3A4  pc  none  0x806175F0	0x8009C41C   # piece 19
// PORT-ROW: 0x8009C41C  tls_native_fn_8009C41C  pc  none  0x80615B60	0x8009C430   # piece 20
// PORT-ROW: 0x8009C430  tls_native_fn_8009C430  pc  none  selfdc   # piece 21 (returns cpu->lr)
// PORT-ROW: 0x8009C44C  tls_native_fn_8009C44C  pc  none  0x8007642C	0x8009C45C   # piece 22
// PORT-ROW: 0x8009C45C  tls_native_fn_8009C45C  pc  none  selfdc   # piece 23 (returns cpu->lr)
// PORT-ROW: 0x8009C484  tls_native_fn_8009C484  pc  none  0x80617730	0x8009C4B0   # piece 24
// PORT-ROW: 0x8009C4B0  tls_native_fn_8009C4B0  pc  none   # piece 25 (returns cpu->lr)
// PORT-ROW: 0x8009C4E0  tls_native_fn_8009C4E0  pc  none  0x800761A8	0x8009C4E8   # piece 26
// PORT-ROW: 0x8009C4E8  tls_native_fn_8009C4E8  pc  none  ret:228   # piece 27 (returns the caller's lr from r1+228 - 4 columns?)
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

u32 tls_native_fn_8009BF3C(CPUState* cpu) {
    goto label_8009BF3C;   /* the region is a graph: enter at the row's pc */
label_8009BF3C:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-224; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -224(r1) */
label_8009BF40:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8009BF44:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_8009BF48:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)228, cpu->gpr[0]);   /* stw r0,228(r1) */
label_8009BF4C:;
    cpu->gpr[0] = 0x43300000u;   /* lis r0,17200 */
label_8009BF50:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)220, cpu->gpr[31]);   /* stw r31,220(r1) */
label_8009BF54:;
    cpu->gpr[31] = cpu->gpr[6];   /* or r31, r6, r6 */
label_8009BF58:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)216, cpu->gpr[30]);   /* stw r30,216(r1) */
label_8009BF5C:;
    cpu->gpr[30] = cpu->gpr[5];   /* or r30, r5, r5 */
label_8009BF60:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)212, cpu->gpr[29]);   /* stw r29,212(r1) */
label_8009BF64:;
    cpu->gpr[29] = cpu->gpr[4];   /* or r29, r4, r4 */
label_8009BF68:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)208, cpu->gpr[28]);   /* stw r28,208(r1) */
label_8009BF6C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)160, cpu->gpr[0]);   /* stw r0,160(r1) */
label_8009BF70:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)168, cpu->gpr[0]);   /* stw r0,168(r1) */
label_8009BF74:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009BF84;   /* 4, 2, 0x8009BF84 */
label_8009BF78:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8009BF7C:;
    mem_write32(cpu, cpu->gpr[13] + (u32)(s32)-26516, cpu->gpr[0]);   /* stw r0,-26516(r13) */
label_8009BF80:;
    return 0x8009C4E8u;   /* b 0x8009C4E8 */
label_8009BF84:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)20);   /* lwz r0,20(r4) */
label_8009BF88:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 21) & 0x00000001u;   /* rlwinm. r0, r0, 21, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009BF8C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BFA0;   /* 12, 2, 0x8009BFA0 */
label_8009BF90:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_8009BF94:;
    cpu->gpr[4] = cpu->gpr[5] + 60u;   /* addi r4,r5,60 */
label_8009BF98:;
    cpu->lr = 0x8009BF9Cu;   /* continuation of the call at 8009BF98 */
    return 0x800C06B0u;
label_8009BFA0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_8009BFA4:;
    cpu->lr = 0x8009BFA8u;   /* continuation of the call at 8009BFA4 */
    return 0x800C08B0u;
}

u32 tls_native_fn_8009BF9C(CPUState* cpu) {
    goto label_8009BF9C;   /* the region is a graph: enter at the row's pc */
label_8009BF9C:;
    goto label_8009BFA8;   /* b 0x8009BFA8 */
label_8009BFA8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26516);   /* lwz r0,-26516(r13) */
label_8009BFAC:;
    { u32 val_a = (u32)(cpu->gpr[29]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r29, r0 */
label_8009BFB0:;
    if ((cpu->cr & 0x20000000u) == 0u) return 0x8009C1C4u;   /* 4, 2, 0x8009C1C4 */
label_8009BFB4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_8009BFB8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)928);   /* lwz r0,928(r3) */
label_8009BFBC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009BFC0:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x8009C1C4u;   /* 12, 2, 0x8009C1C4 */
label_8009BFC4:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_8009BFC8:;
    cpu->lr = 0x8009BFCCu;   /* continuation of the call at 8009BFC8 */
    return 0x8009DCE0u;
}

u32 tls_native_fn_8009BFA8(CPUState* cpu) {
    goto label_8009BFA8;   /* the region is a graph: enter at the row's pc */
label_8009BFA8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26516);   /* lwz r0,-26516(r13) */
label_8009BFAC:;
    { u32 val_a = (u32)(cpu->gpr[29]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r29, r0 */
label_8009BFB0:;
    if ((cpu->cr & 0x20000000u) == 0u) return 0x8009C1C4u;   /* 4, 2, 0x8009C1C4 */
label_8009BFB4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_8009BFB8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)928);   /* lwz r0,928(r3) */
label_8009BFBC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009BFC0:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x8009C1C4u;   /* 12, 2, 0x8009C1C4 */
label_8009BFC4:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_8009BFC8:;
    cpu->lr = 0x8009BFCCu;   /* continuation of the call at 8009BFC8 */
    return 0x8009DCE0u;
}

u32 tls_native_fn_8009BFCC(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r0,24(r29) */
    cpu->gpr[4] = 0x80730000u;   /* lis r4,-32653 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)72, cpu->gpr[0]);   /* stw r0,72(r1) */
    cpu->gpr[3] = 0x00040000u;   /* lis r3,4 */
    ppc_fp_available_inline(cpu, 0x8009BFDC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[13] = tls_ldf64(cpu, cpu->gpr[4] + (u32)(s32)9784);   /* lfd f13,9784(r4) */
    cpu->gpr[4] = cpu->gpr[3] + 4u;   /* addi r4,r3,4 */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)28);   /* lwz r0,28(r29) */
    cpu->gpr[6] = cpu->gpr[1] + 72u;   /* addi r6,r1,72 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)80, cpu->gpr[0]);   /* stw r0,80(r1) */
    cpu->gpr[7] = cpu->gpr[1] + 144u;   /* addi r7,r1,144 */
    ppc_fp_available_inline(cpu, 0x8009BFF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31048);   /* lfs f12,-31048(r2) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[1] + 76u;   /* addi r5,r1,76 */
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)80);   /* lbz r3,80(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)164, cpu->gpr[3]);   /* stw r3,164(r1) */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)81);   /* lbz r0,81(r1) */
    ppc_fp_available_inline(cpu, 0x8009C008);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)160);   /* lfd f0,160(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)172, cpu->gpr[0]);   /* stw r0,172(r1) */
    ppc_fp_available_inline(cpu, 0x8009C010);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 1u, 0u, 13u);   /* fsubs f1, f0, f13 */
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)82);   /* lbz r3,82(r1) */
    ppc_fp_available_inline(cpu, 0x8009C018);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)168);   /* lfd f0,168(r1) */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)83);   /* lbz r0,83(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)164, cpu->gpr[3]);   /* stw r3,164(r1) */
    ppc_fp_available_inline(cpu, 0x8009C024);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 11u, 1u, 12u);   /* fdivs f11, f1, f12 */
    ppc_fp_available_inline(cpu, 0x8009C028);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)160);   /* lfd f1,160(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)172, cpu->gpr[0]);   /* stw r0,172(r1) */
    ppc_fp_available_inline(cpu, 0x8009C030);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)144, (f32)cpu->fpr[11]);   /* stfs f11,144(r1) */
    ppc_fp_available_inline(cpu, 0x8009C034);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 10u, 0u, 13u);   /* fsubs f10, f0, f13 */
    ppc_fp_available_inline(cpu, 0x8009C038);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)168);   /* lfd f0,168(r1) */
    ppc_fp_available_inline(cpu, 0x8009C03C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 1u, 1u, 13u);   /* fsubs f1, f1, f13 */
    ppc_fp_available_inline(cpu, 0x8009C040);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 0u, 13u);   /* fsubs f0, f0, f13 */
    ppc_fp_available_inline(cpu, 0x8009C044);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 10u, 10u, 12u);   /* fdivs f10, f10, f12 */
    ppc_fp_available_inline(cpu, 0x8009C048);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)148, (f32)cpu->fpr[10]);   /* stfs f10,148(r1) */
    ppc_fp_available_inline(cpu, 0x8009C04C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 1u, 1u, 12u);   /* fdivs f1, f1, f12 */
    ppc_fp_available_inline(cpu, 0x8009C050);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)152, (f32)cpu->fpr[1]);   /* stfs f1,152(r1) */
    ppc_fp_available_inline(cpu, 0x8009C054);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 0u, 0u, 12u);   /* fdivs f0, f0, f12 */
    ppc_fp_available_inline(cpu, 0x8009C058);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)156, (f32)cpu->fpr[0]);   /* stfs f0,156(r1) */
    cpu->gqr[6] = cpu->gpr[4];   /* mtgqr6 */
    ppc_fp_available_inline(cpu, 0x8009C060);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31044);   /* lfs f0,-31044(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8009C064);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[6] + (u32)(s32)0, false, 6u, false, 0x8009C064u);   /* psq_l f2, 0(r6), 0, 6 */
    ppc_fp_available_inline(cpu, 0x8009C068);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[6] + (u32)(s32)2, false, 6u, false, 0x8009C068u);   /* psq_l f3, 2(r6), 0, 6 */
    ppc_fp_available_inline(cpu, 0x8009C06C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_muls0(cpu, 2u, 2u, 0u);   /* ps_muls0 f2, f2, f0 */
    ppc_fp_available_inline(cpu, 0x8009C070);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[31] + (u32)(s32)0, false, 0u, false, 0x8009C070u);   /* psq_l f4, 0(r31), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009C074);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_muls0(cpu, 3u, 3u, 0u);   /* ps_muls0 f3, f3, f0 */
    ppc_fp_available_inline(cpu, 0x8009C078);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[31] + (u32)(s32)8, false, 0u, false, 0x8009C078u);   /* psq_l f5, 8(r31), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009C07C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[30] + (u32)(s32)12, false, 0u, false, 0x8009C07Cu);   /* psq_l f6, 12(r30), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009C080);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 2u, 2u, 4u);   /* ps_mul f2, f2, f4 */
    ppc_fp_available_inline(cpu, 0x8009C084);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 8u, cpu->gpr[7] + (u32)(s32)0, false, 0u, false, 0x8009C084u);   /* psq_l f8, 0(r7), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009C088);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 3u, 3u, 5u);   /* ps_mul f3, f3, f5 */
    ppc_fp_available_inline(cpu, 0x8009C08C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 7u, cpu->gpr[30] + (u32)(s32)20, false, 0u, false, 0x8009C08Cu);   /* psq_l f7, 20(r30), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009C090);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 9u, cpu->gpr[7] + (u32)(s32)8, false, 0u, false, 0x8009C090u);   /* psq_l f9, 8(r7), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009C094);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 6u, 6u, 8u);   /* ps_mul f6, f6, f8 */
    ppc_fp_available_inline(cpu, 0x8009C098);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_muls0(cpu, 2u, 2u, 12u);   /* ps_muls0 f2, f2, f12 */
    ppc_fp_available_inline(cpu, 0x8009C09C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 7u, 7u, 9u);   /* ps_mul f7, f7, f9 */
    ppc_fp_available_inline(cpu, 0x8009C0A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_muls0(cpu, 3u, 3u, 12u);   /* ps_muls0 f3, f3, f12 */
    ppc_fp_available_inline(cpu, 0x8009C0A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_muls0(cpu, 6u, 6u, 12u);   /* ps_muls0 f6, f6, f12 */
    ppc_fp_available_inline(cpu, 0x8009C0A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_muls0(cpu, 7u, 7u, 12u);   /* ps_muls0 f7, f7, f12 */
    ppc_fp_available_inline(cpu, 0x8009C0AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[6] + (u32)(s32)0, false, 6u, false, 0x8009C0ACu);   /* psq_st f2, 0(r6), 0, 6 */
    ppc_fp_available_inline(cpu, 0x8009C0B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[6] + (u32)(s32)2, false, 6u, false, 0x8009C0B0u);   /* psq_st f3, 2(r6), 0, 6 */
    ppc_fp_available_inline(cpu, 0x8009C0B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[5] + (u32)(s32)0, false, 6u, false, 0x8009C0B4u);   /* psq_st f6, 0(r5), 0, 6 */
    ppc_fp_available_inline(cpu, 0x8009C0B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 7u, cpu->gpr[5] + (u32)(s32)2, false, 6u, false, 0x8009C0B8u);   /* psq_st f7, 2(r5), 0, 6 */
    cpu->gpr[4] = cpu->gpr[1] + 84u;   /* addi r4,r1,84 */
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lwz r0,72(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[0]);   /* stw r0,84(r1) */
    cpu->lr = 0x8009C0D0u;
    return 0x80615C40u;
}

u32 tls_native_fn_8009C0D0(CPUState* cpu) {
    goto label_8009C0D0;   /* the region is a graph: enter at the row's pc */
label_8009C0D0:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[29] + (u32)(s32)78);   /* lbz r0,78(r29) */
label_8009C0D4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_8009C0D8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009C0F4;   /* 4, 2, 0x8009C0F4 */
label_8009C0DC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lwz r0,72(r1) */
label_8009C0E0:;
    cpu->gpr[4] = cpu->gpr[1] + 88u;   /* addi r4,r1,88 */
label_8009C0E4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)88, cpu->gpr[0]);   /* stw r0,88(r1) */
label_8009C0E8:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_8009C0EC:;
    cpu->lr = 0x8009C0F0u;   /* continuation of the call at 8009C0EC */
    return 0x806175F0u;
label_8009C0F4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)-31056);   /* lwz r0,-31056(r2) */
label_8009C0F8:;
    cpu->gpr[4] = cpu->gpr[1] + 92u;   /* addi r4,r1,92 */
label_8009C0FC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)92, cpu->gpr[0]);   /* stw r0,92(r1) */
label_8009C100:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_8009C104:;
    cpu->lr = 0x8009C108u;   /* continuation of the call at 8009C104 */
    return 0x806175F0u;
}

u32 tls_native_fn_8009C0F0(CPUState* cpu) {
    goto label_8009C0F0;   /* the region is a graph: enter at the row's pc */
label_8009C0F0:;
    goto label_8009C108;   /* b 0x8009C108 */
label_8009C108:;
    ppc_fp_available_inline(cpu, 0x8009C108);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31048);   /* lfs f12,-31048(r2) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
label_8009C10C:;
    cpu->gpr[4] = cpu->gpr[1] + 96u;   /* addi r4,r1,96 */
label_8009C110:;
    ppc_fp_available_inline(cpu, 0x8009C110);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)28);   /* lfs f0,28(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009C114:;
    cpu->gpr[3] = 2u;   /* li r3,2 */
label_8009C118:;
    ppc_fp_available_inline(cpu, 0x8009C118);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)32);   /* lfs f10,32(r30) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
label_8009C11C:;
    ppc_fp_available_inline(cpu, 0x8009C11C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 11u, 12u, 0u);   /* fmuls f11, f12, f0 */
label_8009C120:;
    ppc_fp_available_inline(cpu, 0x8009C120);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)36);   /* lfs f1,36(r30) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8009C124:;
    ppc_fp_available_inline(cpu, 0x8009C124);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)40);   /* lfs f0,40(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009C128:;
    ppc_fp_available_inline(cpu, 0x8009C128);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 10u, 12u, 10u);   /* fmuls f10, f12, f10 */
label_8009C12C:;
    ppc_fp_available_inline(cpu, 0x8009C12C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 12u, 1u);   /* fmuls f1, f12, f1 */
label_8009C130:;
    ppc_fp_available_inline(cpu, 0x8009C130);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 12u, 0u);   /* fmuls f0, f12, f0 */
label_8009C134:;
    ppc_fp_available_inline(cpu, 0x8009C134);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[11], true, &r)) cpu->fpr[11] = tls_f64_from_bits(r); }   /* fctiwz f11, f11 */
label_8009C138:;
    ppc_fp_available_inline(cpu, 0x8009C138);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[10], true, &r)) cpu->fpr[10] = tls_f64_from_bits(r); }   /* fctiwz f10, f10 */
label_8009C13C:;
    ppc_fp_available_inline(cpu, 0x8009C13C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[1], true, &r)) cpu->fpr[1] = tls_f64_from_bits(r); }   /* fctiwz f1, f1 */
label_8009C140:;
    ppc_fp_available_inline(cpu, 0x8009C140);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)176, cpu->fpr[11]);   /* stfd f11,176(r1) */
label_8009C144:;
    ppc_fp_available_inline(cpu, 0x8009C144);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[0], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f0 */
label_8009C148:;
    ppc_fp_available_inline(cpu, 0x8009C148);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)184, cpu->fpr[10]);   /* stfd f10,184(r1) */
label_8009C14C:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)180);   /* lwz r7,180(r1) */
label_8009C150:;
    ppc_fp_available_inline(cpu, 0x8009C150);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)192, cpu->fpr[1]);   /* stfd f1,192(r1) */
label_8009C154:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)188);   /* lwz r6,188(r1) */
label_8009C158:;
    ppc_fp_available_inline(cpu, 0x8009C158);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)200, cpu->fpr[0]);   /* stfd f0,200(r1) */
label_8009C15C:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)196);   /* lwz r5,196(r1) */
label_8009C160:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)204);   /* lwz r0,204(r1) */
label_8009C164:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)104, (u8)cpu->gpr[7]);   /* stb r7,104(r1) */
label_8009C168:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)105, (u8)cpu->gpr[6]);   /* stb r6,105(r1) */
label_8009C16C:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)106, (u8)cpu->gpr[5]);   /* stb r5,106(r1) */
label_8009C170:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)107, (u8)cpu->gpr[0]);   /* stb r0,107(r1) */
label_8009C174:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lwz r0,104(r1) */
label_8009C178:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->gpr[0]);   /* stw r0,96(r1) */
label_8009C17C:;
    cpu->lr = 0x8009C180u;   /* continuation of the call at 8009C17C */
    return 0x806175F0u;
}

u32 tls_native_fn_8009C108(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x8009C108);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31048);   /* lfs f12,-31048(r2) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 96u;   /* addi r4,r1,96 */
    ppc_fp_available_inline(cpu, 0x8009C110);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)28);   /* lfs f0,28(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = 2u;   /* li r3,2 */
    ppc_fp_available_inline(cpu, 0x8009C118);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)32);   /* lfs f10,32(r30) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8009C11C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 11u, 12u, 0u);   /* fmuls f11, f12, f0 */
    ppc_fp_available_inline(cpu, 0x8009C120);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)36);   /* lfs f1,36(r30) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8009C124);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)40);   /* lfs f0,40(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8009C128);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 10u, 12u, 10u);   /* fmuls f10, f12, f10 */
    ppc_fp_available_inline(cpu, 0x8009C12C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 12u, 1u);   /* fmuls f1, f12, f1 */
    ppc_fp_available_inline(cpu, 0x8009C130);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 12u, 0u);   /* fmuls f0, f12, f0 */
    ppc_fp_available_inline(cpu, 0x8009C134);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[11], true, &r)) cpu->fpr[11] = tls_f64_from_bits(r); }   /* fctiwz f11, f11 */
    ppc_fp_available_inline(cpu, 0x8009C138);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[10], true, &r)) cpu->fpr[10] = tls_f64_from_bits(r); }   /* fctiwz f10, f10 */
    ppc_fp_available_inline(cpu, 0x8009C13C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[1], true, &r)) cpu->fpr[1] = tls_f64_from_bits(r); }   /* fctiwz f1, f1 */
    ppc_fp_available_inline(cpu, 0x8009C140);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)176, cpu->fpr[11]);   /* stfd f11,176(r1) */
    ppc_fp_available_inline(cpu, 0x8009C144);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[0], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f0 */
    ppc_fp_available_inline(cpu, 0x8009C148);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)184, cpu->fpr[10]);   /* stfd f10,184(r1) */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)180);   /* lwz r7,180(r1) */
    ppc_fp_available_inline(cpu, 0x8009C150);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)192, cpu->fpr[1]);   /* stfd f1,192(r1) */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)188);   /* lwz r6,188(r1) */
    ppc_fp_available_inline(cpu, 0x8009C158);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)200, cpu->fpr[0]);   /* stfd f0,200(r1) */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)196);   /* lwz r5,196(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)204);   /* lwz r0,204(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)104, (u8)cpu->gpr[7]);   /* stb r7,104(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)105, (u8)cpu->gpr[6]);   /* stb r6,105(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)106, (u8)cpu->gpr[5]);   /* stb r5,106(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)107, (u8)cpu->gpr[0]);   /* stb r0,107(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lwz r0,104(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->gpr[0]);   /* stw r0,96(r1) */
    cpu->lr = 0x8009C180u;
    return 0x806175F0u;
}

u32 tls_native_fn_8009C180(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)76);   /* lwz r0,76(r1) */
    cpu->gpr[4] = cpu->gpr[1] + 100u;   /* addi r4,r1,100 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)100, cpu->gpr[0]);   /* stw r0,100(r1) */
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->lr = 0x8009C194u;
    return 0x80615B60u;
}

u32 tls_native_fn_8009C194(CPUState* cpu) {
    goto label_8009C194;   /* the region is a graph: enter at the row's pc */
label_8009C194:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[29] + (u32)(s32)76);   /* lbz r0,76(r29) */
label_8009C198:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009C19C:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x8009C4E8u;   /* 12, 2, 0x8009C4E8 */
label_8009C1A0:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r29,-26592(r13) */
label_8009C1A4:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_8009C1A8:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_8009C1AC:;
    cpu->lr = 0x8009C1B0u;   /* continuation of the call at 8009C1AC */
    return 0x800C24B4u;
}

u32 tls_native_fn_8009C1B0(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[3];   /* or r5, r3, r3 */
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x8009C1C0u;
    return 0x8007642Cu;
}

u32 tls_native_fn_8009C1C0(CPUState* cpu) {
    goto label_8009C1C0;   /* the region is a graph: enter at the row's pc */
label_8009C1C0:;
    goto label_8009C4E8;   /* b 0x8009C4E8 */
label_8009C4E8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)228);   /* lwz r0,228(r1) */
label_8009C4EC:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)220);   /* lwz r31,220(r1) */
label_8009C4F0:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)216);   /* lwz r30,216(r1) */
label_8009C4F4:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)212);   /* lwz r29,212(r1) */
label_8009C4F8:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)208);   /* lwz r28,208(r1) */
label_8009C4FC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8009C500:;
    cpu->gpr[1] = cpu->gpr[1] + 224u;   /* addi r1,r1,224 */
label_8009C504:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8009C1E4(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)32);   /* lwz r0,32(r28) */
    cpu->gpr[4] = cpu->gpr[1] + 52u;   /* addi r4,r1,52 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
    cpu->gpr[3] = 5u;   /* li r3,5 */
    cpu->lr = 0x8009C1F8u;
    return 0x80615B60u;
}

u32 tls_native_fn_8009C1F8(CPUState* cpu) {
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r5,8(r29) */
    cpu->gpr[4] = cpu->gpr[1] + 56u;   /* addi r4,r1,56 */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)60);   /* lwz r6,60(r29) */
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)16);   /* lwz r5,16(r5) */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)64);   /* lwz r7,64(r29) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)84);   /* lwz r0,84(r5) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)44, cpu->gpr[0]);   /* stw r0,44(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)44, (u8)cpu->gpr[6]);   /* stb r6,44(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)45, (u8)cpu->gpr[7]);   /* stb r7,45(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)44);   /* lwz r0,44(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)56, cpu->gpr[0]);   /* stw r0,56(r1) */
    cpu->lr = 0x8009C22Cu;
    return 0x806175F0u;
}

u32 tls_native_fn_8009C22C(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)36);   /* lwz r0,36(r29) */
    cpu->gpr[4] = cpu->gpr[1] + 60u;   /* addi r4,r1,60 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)60, cpu->gpr[0]);   /* stw r0,60(r1) */
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x8009C240u;
    return 0x80617520u;
}

u32 tls_native_fn_8009C240(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)40);   /* lwz r0,40(r29) */
    cpu->gpr[4] = cpu->gpr[1] + 64u;   /* addi r4,r1,64 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->gpr[0]);   /* stw r0,64(r1) */
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->lr = 0x8009C254u;
    return 0x80617520u;
}

u32 tls_native_fn_8009C254(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)44);   /* lwz r0,44(r29) */
    cpu->gpr[4] = cpu->gpr[1] + 68u;   /* addi r4,r1,68 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r1) */
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->lr = 0x8009C268u;
    return 0x80617520u;
}

u32 tls_native_fn_8009C268(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r0,24(r29) */
    cpu->gpr[4] = 0x80730000u;   /* lis r4,-32653 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
    cpu->gpr[3] = 0x00040000u;   /* lis r3,4 */
    ppc_fp_available_inline(cpu, 0x8009C278);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[13] = tls_ldf64(cpu, cpu->gpr[4] + (u32)(s32)9784);   /* lfd f13,9784(r4) */
    cpu->gpr[4] = cpu->gpr[3] + 4u;   /* addi r4,r3,4 */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)28);   /* lwz r0,28(r29) */
    cpu->gpr[6] = cpu->gpr[1] + 8u;   /* addi r6,r1,8 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[0]);   /* stw r0,16(r1) */
    cpu->gpr[7] = cpu->gpr[1] + 128u;   /* addi r7,r1,128 */
    ppc_fp_available_inline(cpu, 0x8009C290);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31048);   /* lfs f12,-31048(r2) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[1] + 12u;   /* addi r5,r1,12 */
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lbz r3,16(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)164, cpu->gpr[3]);   /* stw r3,164(r1) */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)17);   /* lbz r0,17(r1) */
    ppc_fp_available_inline(cpu, 0x8009C2A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)160);   /* lfd f0,160(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)172, cpu->gpr[0]);   /* stw r0,172(r1) */
    ppc_fp_available_inline(cpu, 0x8009C2AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 1u, 0u, 13u);   /* fsubs f1, f0, f13 */
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)18);   /* lbz r3,18(r1) */
    ppc_fp_available_inline(cpu, 0x8009C2B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)168);   /* lfd f0,168(r1) */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)19);   /* lbz r0,19(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)164, cpu->gpr[3]);   /* stw r3,164(r1) */
    ppc_fp_available_inline(cpu, 0x8009C2C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 11u, 1u, 12u);   /* fdivs f11, f1, f12 */
    ppc_fp_available_inline(cpu, 0x8009C2C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)160);   /* lfd f1,160(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)172, cpu->gpr[0]);   /* stw r0,172(r1) */
    ppc_fp_available_inline(cpu, 0x8009C2CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)128, (f32)cpu->fpr[11]);   /* stfs f11,128(r1) */
    ppc_fp_available_inline(cpu, 0x8009C2D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 10u, 0u, 13u);   /* fsubs f10, f0, f13 */
    ppc_fp_available_inline(cpu, 0x8009C2D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)168);   /* lfd f0,168(r1) */
    ppc_fp_available_inline(cpu, 0x8009C2D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 1u, 1u, 13u);   /* fsubs f1, f1, f13 */
    ppc_fp_available_inline(cpu, 0x8009C2DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 0u, 13u);   /* fsubs f0, f0, f13 */
    ppc_fp_available_inline(cpu, 0x8009C2E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 10u, 10u, 12u);   /* fdivs f10, f10, f12 */
    ppc_fp_available_inline(cpu, 0x8009C2E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)132, (f32)cpu->fpr[10]);   /* stfs f10,132(r1) */
    ppc_fp_available_inline(cpu, 0x8009C2E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 1u, 1u, 12u);   /* fdivs f1, f1, f12 */
    ppc_fp_available_inline(cpu, 0x8009C2EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)136, (f32)cpu->fpr[1]);   /* stfs f1,136(r1) */
    ppc_fp_available_inline(cpu, 0x8009C2F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdivs(cpu, 0u, 0u, 12u);   /* fdivs f0, f0, f12 */
    ppc_fp_available_inline(cpu, 0x8009C2F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)140, (f32)cpu->fpr[0]);   /* stfs f0,140(r1) */
    cpu->gqr[6] = cpu->gpr[4];   /* mtgqr6 */
    ppc_fp_available_inline(cpu, 0x8009C2FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31044);   /* lfs f0,-31044(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8009C300);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[6] + (u32)(s32)0, false, 6u, false, 0x8009C300u);   /* psq_l f2, 0(r6), 0, 6 */
    ppc_fp_available_inline(cpu, 0x8009C304);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[6] + (u32)(s32)2, false, 6u, false, 0x8009C304u);   /* psq_l f3, 2(r6), 0, 6 */
    ppc_fp_available_inline(cpu, 0x8009C308);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_muls0(cpu, 2u, 2u, 0u);   /* ps_muls0 f2, f2, f0 */
    ppc_fp_available_inline(cpu, 0x8009C30C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[31] + (u32)(s32)0, false, 0u, false, 0x8009C30Cu);   /* psq_l f4, 0(r31), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009C310);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_muls0(cpu, 3u, 3u, 0u);   /* ps_muls0 f3, f3, f0 */
    ppc_fp_available_inline(cpu, 0x8009C314);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[31] + (u32)(s32)8, false, 0u, false, 0x8009C314u);   /* psq_l f5, 8(r31), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009C318);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[30] + (u32)(s32)12, false, 0u, false, 0x8009C318u);   /* psq_l f6, 12(r30), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009C31C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 2u, 2u, 4u);   /* ps_mul f2, f2, f4 */
    ppc_fp_available_inline(cpu, 0x8009C320);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 8u, cpu->gpr[7] + (u32)(s32)0, false, 0u, false, 0x8009C320u);   /* psq_l f8, 0(r7), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009C324);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 3u, 3u, 5u);   /* ps_mul f3, f3, f5 */
    ppc_fp_available_inline(cpu, 0x8009C328);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 7u, cpu->gpr[30] + (u32)(s32)20, false, 0u, false, 0x8009C328u);   /* psq_l f7, 20(r30), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009C32C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 9u, cpu->gpr[7] + (u32)(s32)8, false, 0u, false, 0x8009C32Cu);   /* psq_l f9, 8(r7), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009C330);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 6u, 6u, 8u);   /* ps_mul f6, f6, f8 */
    ppc_fp_available_inline(cpu, 0x8009C334);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_muls0(cpu, 2u, 2u, 12u);   /* ps_muls0 f2, f2, f12 */
    ppc_fp_available_inline(cpu, 0x8009C338);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_mul_op(cpu, 7u, 7u, 9u);   /* ps_mul f7, f7, f9 */
    ppc_fp_available_inline(cpu, 0x8009C33C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_muls0(cpu, 3u, 3u, 12u);   /* ps_muls0 f3, f3, f12 */
    ppc_fp_available_inline(cpu, 0x8009C340);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_muls0(cpu, 6u, 6u, 12u);   /* ps_muls0 f6, f6, f12 */
    ppc_fp_available_inline(cpu, 0x8009C344);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_ps_muls0(cpu, 7u, 7u, 12u);   /* ps_muls0 f7, f7, f12 */
    ppc_fp_available_inline(cpu, 0x8009C348);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[6] + (u32)(s32)0, false, 6u, false, 0x8009C348u);   /* psq_st f2, 0(r6), 0, 6 */
    ppc_fp_available_inline(cpu, 0x8009C34C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[6] + (u32)(s32)2, false, 6u, false, 0x8009C34Cu);   /* psq_st f3, 2(r6), 0, 6 */
    ppc_fp_available_inline(cpu, 0x8009C350);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[5] + (u32)(s32)0, false, 6u, false, 0x8009C350u);   /* psq_st f6, 0(r5), 0, 6 */
    ppc_fp_available_inline(cpu, 0x8009C354);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 7u, cpu->gpr[5] + (u32)(s32)2, false, 6u, false, 0x8009C354u);   /* psq_st f7, 2(r5), 0, 6 */
    cpu->gpr[4] = cpu->gpr[1] + 20u;   /* addi r4,r1,20 */
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r0,8(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
    cpu->lr = 0x8009C36Cu;
    return 0x80615C40u;
}

u32 tls_native_fn_8009C36C(CPUState* cpu) {
    goto label_8009C36C;   /* the region is a graph: enter at the row's pc */
label_8009C36C:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[29] + (u32)(s32)78);   /* lbz r0,78(r29) */
label_8009C370:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_8009C374:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009C390;   /* 4, 2, 0x8009C390 */
label_8009C378:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r0,8(r1) */
label_8009C37C:;
    cpu->gpr[4] = cpu->gpr[1] + 24u;   /* addi r4,r1,24 */
label_8009C380:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[0]);   /* stw r0,24(r1) */
label_8009C384:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_8009C388:;
    cpu->lr = 0x8009C38Cu;   /* continuation of the call at 8009C388 */
    return 0x806175F0u;
label_8009C390:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)-31052);   /* lwz r0,-31052(r2) */
label_8009C394:;
    cpu->gpr[4] = cpu->gpr[1] + 28u;   /* addi r4,r1,28 */
label_8009C398:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[0]);   /* stw r0,28(r1) */
label_8009C39C:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_8009C3A0:;
    cpu->lr = 0x8009C3A4u;   /* continuation of the call at 8009C3A0 */
    return 0x806175F0u;
}

u32 tls_native_fn_8009C38C(CPUState* cpu) {
    goto label_8009C38C;   /* the region is a graph: enter at the row's pc */
label_8009C38C:;
    goto label_8009C3A4;   /* b 0x8009C3A4 */
label_8009C3A4:;
    ppc_fp_available_inline(cpu, 0x8009C3A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31048);   /* lfs f12,-31048(r2) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
label_8009C3A8:;
    cpu->gpr[4] = cpu->gpr[1] + 32u;   /* addi r4,r1,32 */
label_8009C3AC:;
    ppc_fp_available_inline(cpu, 0x8009C3AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)28);   /* lfs f0,28(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009C3B0:;
    cpu->gpr[3] = 2u;   /* li r3,2 */
label_8009C3B4:;
    ppc_fp_available_inline(cpu, 0x8009C3B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)32);   /* lfs f10,32(r30) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
label_8009C3B8:;
    ppc_fp_available_inline(cpu, 0x8009C3B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 11u, 12u, 0u);   /* fmuls f11, f12, f0 */
label_8009C3BC:;
    ppc_fp_available_inline(cpu, 0x8009C3BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)36);   /* lfs f1,36(r30) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8009C3C0:;
    ppc_fp_available_inline(cpu, 0x8009C3C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)40);   /* lfs f0,40(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009C3C4:;
    ppc_fp_available_inline(cpu, 0x8009C3C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 10u, 12u, 10u);   /* fmuls f10, f12, f10 */
label_8009C3C8:;
    ppc_fp_available_inline(cpu, 0x8009C3C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 12u, 1u);   /* fmuls f1, f12, f1 */
label_8009C3CC:;
    ppc_fp_available_inline(cpu, 0x8009C3CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 12u, 0u);   /* fmuls f0, f12, f0 */
label_8009C3D0:;
    ppc_fp_available_inline(cpu, 0x8009C3D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[11], true, &r)) cpu->fpr[11] = tls_f64_from_bits(r); }   /* fctiwz f11, f11 */
label_8009C3D4:;
    ppc_fp_available_inline(cpu, 0x8009C3D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[10], true, &r)) cpu->fpr[10] = tls_f64_from_bits(r); }   /* fctiwz f10, f10 */
label_8009C3D8:;
    ppc_fp_available_inline(cpu, 0x8009C3D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[1], true, &r)) cpu->fpr[1] = tls_f64_from_bits(r); }   /* fctiwz f1, f1 */
label_8009C3DC:;
    ppc_fp_available_inline(cpu, 0x8009C3DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)200, cpu->fpr[11]);   /* stfd f11,200(r1) */
label_8009C3E0:;
    ppc_fp_available_inline(cpu, 0x8009C3E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[0], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f0 */
label_8009C3E4:;
    ppc_fp_available_inline(cpu, 0x8009C3E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)192, cpu->fpr[10]);   /* stfd f10,192(r1) */
label_8009C3E8:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)204);   /* lwz r7,204(r1) */
label_8009C3EC:;
    ppc_fp_available_inline(cpu, 0x8009C3EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)184, cpu->fpr[1]);   /* stfd f1,184(r1) */
label_8009C3F0:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)196);   /* lwz r6,196(r1) */
label_8009C3F4:;
    ppc_fp_available_inline(cpu, 0x8009C3F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)176, cpu->fpr[0]);   /* stfd f0,176(r1) */
label_8009C3F8:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)188);   /* lwz r5,188(r1) */
label_8009C3FC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)180);   /* lwz r0,180(r1) */
label_8009C400:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)40, (u8)cpu->gpr[7]);   /* stb r7,40(r1) */
label_8009C404:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)41, (u8)cpu->gpr[6]);   /* stb r6,41(r1) */
label_8009C408:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)42, (u8)cpu->gpr[5]);   /* stb r5,42(r1) */
label_8009C40C:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)43, (u8)cpu->gpr[0]);   /* stb r0,43(r1) */
label_8009C410:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lwz r0,40(r1) */
label_8009C414:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->gpr[0]);   /* stw r0,32(r1) */
label_8009C418:;
    cpu->lr = 0x8009C41Cu;   /* continuation of the call at 8009C418 */
    return 0x806175F0u;
}

u32 tls_native_fn_8009C3A4(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x8009C3A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31048);   /* lfs f12,-31048(r2) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 32u;   /* addi r4,r1,32 */
    ppc_fp_available_inline(cpu, 0x8009C3AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)28);   /* lfs f0,28(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = 2u;   /* li r3,2 */
    ppc_fp_available_inline(cpu, 0x8009C3B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)32);   /* lfs f10,32(r30) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8009C3B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 11u, 12u, 0u);   /* fmuls f11, f12, f0 */
    ppc_fp_available_inline(cpu, 0x8009C3BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)36);   /* lfs f1,36(r30) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8009C3C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)40);   /* lfs f0,40(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8009C3C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 10u, 12u, 10u);   /* fmuls f10, f12, f10 */
    ppc_fp_available_inline(cpu, 0x8009C3C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 12u, 1u);   /* fmuls f1, f12, f1 */
    ppc_fp_available_inline(cpu, 0x8009C3CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 12u, 0u);   /* fmuls f0, f12, f0 */
    ppc_fp_available_inline(cpu, 0x8009C3D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[11], true, &r)) cpu->fpr[11] = tls_f64_from_bits(r); }   /* fctiwz f11, f11 */
    ppc_fp_available_inline(cpu, 0x8009C3D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[10], true, &r)) cpu->fpr[10] = tls_f64_from_bits(r); }   /* fctiwz f10, f10 */
    ppc_fp_available_inline(cpu, 0x8009C3D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[1], true, &r)) cpu->fpr[1] = tls_f64_from_bits(r); }   /* fctiwz f1, f1 */
    ppc_fp_available_inline(cpu, 0x8009C3DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)200, cpu->fpr[11]);   /* stfd f11,200(r1) */
    ppc_fp_available_inline(cpu, 0x8009C3E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[0], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f0 */
    ppc_fp_available_inline(cpu, 0x8009C3E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)192, cpu->fpr[10]);   /* stfd f10,192(r1) */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)204);   /* lwz r7,204(r1) */
    ppc_fp_available_inline(cpu, 0x8009C3EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)184, cpu->fpr[1]);   /* stfd f1,184(r1) */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)196);   /* lwz r6,196(r1) */
    ppc_fp_available_inline(cpu, 0x8009C3F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)176, cpu->fpr[0]);   /* stfd f0,176(r1) */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)188);   /* lwz r5,188(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)180);   /* lwz r0,180(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)40, (u8)cpu->gpr[7]);   /* stb r7,40(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)41, (u8)cpu->gpr[6]);   /* stb r6,41(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)42, (u8)cpu->gpr[5]);   /* stb r5,42(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)43, (u8)cpu->gpr[0]);   /* stb r0,43(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lwz r0,40(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->gpr[0]);   /* stw r0,32(r1) */
    cpu->lr = 0x8009C41Cu;
    return 0x806175F0u;
}

u32 tls_native_fn_8009C41C(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r0,12(r1) */
    cpu->gpr[4] = cpu->gpr[1] + 36u;   /* addi r4,r1,36 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->lr = 0x8009C430u;
    return 0x80615B60u;
}

u32 tls_native_fn_8009C430(CPUState* cpu) {
    goto label_8009C430;   /* the region is a graph: enter at the row's pc */
label_8009C430:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[29] + (u32)(s32)76);   /* lbz r0,76(r29) */
label_8009C434:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009C438:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009C45C;   /* 12, 2, 0x8009C45C */
label_8009C43C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r28,-26592(r13) */
label_8009C440:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_8009C444:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_8009C448:;
    cpu->lr = 0x8009C44Cu;   /* continuation of the call at 8009C448 */
    return 0x800C24B4u;
label_8009C45C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_8009C460:;
    cpu->lr = 0x8009C464u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8009C508u, &tls_cyc);   /* in-block call 0x8009C508 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8009C464u))
        return 0x8009C464u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8009C464:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_8009C468:;
    cpu->lr = 0x8009C46Cu;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8009C688u, &tls_cyc);   /* in-block call 0x8009C688 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8009C46Cu))
        return 0x8009C46Cu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8009C46C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_8009C470:;
    cpu->lr = 0x8009C474u;   /* the chunk's bl */
    goto label_8009C84C;   /* INLINED: the callee cannot return, so its code is in this region */
label_8009C84C:;
    cpu->downcount -= 25u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-288; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -288(r1) */
label_8009C850:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8009C854:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)292, cpu->gpr[0]);   /* stw r0,292(r1) */
label_8009C858:;
    cpu->gpr[11] = cpu->gpr[1] + 128u;   /* addi r11,r1,128 */
label_8009C85C:;
    ppc_fp_available_inline(cpu, 0x8009C85C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)272, cpu->fpr[31]);   /* stfd f31,272(r1) */
label_8009C860:;
    ppc_fp_available_inline(cpu, 0x8009C860);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)280, false, 0u, false, 0x8009C860u);   /* psq_st f31, 280(r1), 0, 0 */
label_8009C864:;
    ppc_fp_available_inline(cpu, 0x8009C864);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)256, cpu->fpr[30]);   /* stfd f30,256(r1) */
label_8009C868:;
    ppc_fp_available_inline(cpu, 0x8009C868);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)264, false, 0u, false, 0x8009C868u);   /* psq_st f30, 264(r1), 0, 0 */
label_8009C86C:;
    ppc_fp_available_inline(cpu, 0x8009C86C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)240, cpu->fpr[29]);   /* stfd f29,240(r1) */
label_8009C870:;
    ppc_fp_available_inline(cpu, 0x8009C870);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)248, false, 0u, false, 0x8009C870u);   /* psq_st f29, 248(r1), 0, 0 */
label_8009C874:;
    ppc_fp_available_inline(cpu, 0x8009C874);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)224, cpu->fpr[28]);   /* stfd f28,224(r1) */
label_8009C878:;
    ppc_fp_available_inline(cpu, 0x8009C878);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)232, false, 0u, false, 0x8009C878u);   /* psq_st f28, 232(r1), 0, 0 */
label_8009C87C:;
    ppc_fp_available_inline(cpu, 0x8009C87C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)208, cpu->fpr[27]);   /* stfd f27,208(r1) */
label_8009C880:;
    ppc_fp_available_inline(cpu, 0x8009C880);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)216, false, 0u, false, 0x8009C880u);   /* psq_st f27, 216(r1), 0, 0 */
label_8009C884:;
    ppc_fp_available_inline(cpu, 0x8009C884);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)192, cpu->fpr[26]);   /* stfd f26,192(r1) */
label_8009C888:;
    ppc_fp_available_inline(cpu, 0x8009C888);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)200, false, 0u, false, 0x8009C888u);   /* psq_st f26, 200(r1), 0, 0 */
label_8009C88C:;
    ppc_fp_available_inline(cpu, 0x8009C88C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)176, cpu->fpr[25]);   /* stfd f25,176(r1) */
label_8009C890:;
    ppc_fp_available_inline(cpu, 0x8009C890);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)184, false, 0u, false, 0x8009C890u);   /* psq_st f25, 184(r1), 0, 0 */
label_8009C894:;
    ppc_fp_available_inline(cpu, 0x8009C894);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)160, cpu->fpr[24]);   /* stfd f24,160(r1) */
label_8009C898:;
    ppc_fp_available_inline(cpu, 0x8009C898);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)168, false, 0u, false, 0x8009C898u);   /* psq_st f24, 168(r1), 0, 0 */
label_8009C89C:;
    ppc_fp_available_inline(cpu, 0x8009C89C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)144, cpu->fpr[23]);   /* stfd f23,144(r1) */
label_8009C8A0:;
    ppc_fp_available_inline(cpu, 0x8009C8A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)152, false, 0u, false, 0x8009C8A0u);   /* psq_st f23, 152(r1), 0, 0 */
label_8009C8A4:;
    ppc_fp_available_inline(cpu, 0x8009C8A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)128, cpu->fpr[22]);   /* stfd f22,128(r1) */
label_8009C8A8:;
    ppc_fp_available_inline(cpu, 0x8009C8A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x8009C8A8u);   /* psq_st f22, 136(r1), 0, 0 */
label_8009C8AC:;
    cpu->lr = 0x8009C8B0u;   /* continuation of the call at 8009C8AC */
    return 0x80695EA8u;
}

u32 tls_native_fn_8009C44C(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[3];   /* or r5, r3, r3 */
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x8009C45Cu;
    return 0x8007642Cu;
}

u32 tls_native_fn_8009C45C(CPUState* cpu) {
    goto label_8009C45C;   /* the region is a graph: enter at the row's pc */
label_8009C45C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_8009C460:;
    cpu->lr = 0x8009C464u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8009C508u, &tls_cyc);   /* in-block call 0x8009C508 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8009C464u))
        return 0x8009C464u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8009C464:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_8009C468:;
    cpu->lr = 0x8009C46Cu;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8009C688u, &tls_cyc);   /* in-block call 0x8009C688 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8009C46Cu))
        return 0x8009C46Cu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8009C46C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_8009C470:;
    cpu->lr = 0x8009C474u;   /* the chunk's bl */
    goto label_8009C84C;   /* INLINED: the callee cannot return, so its code is in this region */
label_8009C84C:;
    cpu->downcount -= 25u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-288; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -288(r1) */
label_8009C850:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8009C854:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)292, cpu->gpr[0]);   /* stw r0,292(r1) */
label_8009C858:;
    cpu->gpr[11] = cpu->gpr[1] + 128u;   /* addi r11,r1,128 */
label_8009C85C:;
    ppc_fp_available_inline(cpu, 0x8009C85C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)272, cpu->fpr[31]);   /* stfd f31,272(r1) */
label_8009C860:;
    ppc_fp_available_inline(cpu, 0x8009C860);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)280, false, 0u, false, 0x8009C860u);   /* psq_st f31, 280(r1), 0, 0 */
label_8009C864:;
    ppc_fp_available_inline(cpu, 0x8009C864);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)256, cpu->fpr[30]);   /* stfd f30,256(r1) */
label_8009C868:;
    ppc_fp_available_inline(cpu, 0x8009C868);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)264, false, 0u, false, 0x8009C868u);   /* psq_st f30, 264(r1), 0, 0 */
label_8009C86C:;
    ppc_fp_available_inline(cpu, 0x8009C86C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)240, cpu->fpr[29]);   /* stfd f29,240(r1) */
label_8009C870:;
    ppc_fp_available_inline(cpu, 0x8009C870);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)248, false, 0u, false, 0x8009C870u);   /* psq_st f29, 248(r1), 0, 0 */
label_8009C874:;
    ppc_fp_available_inline(cpu, 0x8009C874);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)224, cpu->fpr[28]);   /* stfd f28,224(r1) */
label_8009C878:;
    ppc_fp_available_inline(cpu, 0x8009C878);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)232, false, 0u, false, 0x8009C878u);   /* psq_st f28, 232(r1), 0, 0 */
label_8009C87C:;
    ppc_fp_available_inline(cpu, 0x8009C87C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)208, cpu->fpr[27]);   /* stfd f27,208(r1) */
label_8009C880:;
    ppc_fp_available_inline(cpu, 0x8009C880);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)216, false, 0u, false, 0x8009C880u);   /* psq_st f27, 216(r1), 0, 0 */
label_8009C884:;
    ppc_fp_available_inline(cpu, 0x8009C884);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)192, cpu->fpr[26]);   /* stfd f26,192(r1) */
label_8009C888:;
    ppc_fp_available_inline(cpu, 0x8009C888);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)200, false, 0u, false, 0x8009C888u);   /* psq_st f26, 200(r1), 0, 0 */
label_8009C88C:;
    ppc_fp_available_inline(cpu, 0x8009C88C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)176, cpu->fpr[25]);   /* stfd f25,176(r1) */
label_8009C890:;
    ppc_fp_available_inline(cpu, 0x8009C890);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)184, false, 0u, false, 0x8009C890u);   /* psq_st f25, 184(r1), 0, 0 */
label_8009C894:;
    ppc_fp_available_inline(cpu, 0x8009C894);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)160, cpu->fpr[24]);   /* stfd f24,160(r1) */
label_8009C898:;
    ppc_fp_available_inline(cpu, 0x8009C898);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)168, false, 0u, false, 0x8009C898u);   /* psq_st f24, 168(r1), 0, 0 */
label_8009C89C:;
    ppc_fp_available_inline(cpu, 0x8009C89C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)144, cpu->fpr[23]);   /* stfd f23,144(r1) */
label_8009C8A0:;
    ppc_fp_available_inline(cpu, 0x8009C8A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)152, false, 0u, false, 0x8009C8A0u);   /* psq_st f23, 152(r1), 0, 0 */
label_8009C8A4:;
    ppc_fp_available_inline(cpu, 0x8009C8A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)128, cpu->fpr[22]);   /* stfd f22,128(r1) */
label_8009C8A8:;
    ppc_fp_available_inline(cpu, 0x8009C8A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x8009C8A8u);   /* psq_st f22, 136(r1), 0, 0 */
label_8009C8AC:;
    cpu->lr = 0x8009C8B0u;   /* continuation of the call at 8009C8AC */
    return 0x80695EA8u;
}

u32 tls_native_fn_8009C484(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)56);   /* lwz r0,56(r29) */
    cpu->gpr[3] = 3u;   /* li r3,3 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)108, cpu->gpr[0]);   /* stw r0,108(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)112, cpu->gpr[0]);   /* stw r0,112(r1) */
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)111);   /* lbz r7,111(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)116, cpu->gpr[0]);   /* stw r0,116(r1) */
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)114);   /* lbz r6,114(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)120, cpu->gpr[0]);   /* stw r0,120(r1) */
    cpu->gpr[5] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)117);   /* lbz r5,117(r1) */
    cpu->gpr[4] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lbz r4,120(r1) */
    cpu->lr = 0x8009C4B0u;
    return 0x80617730u;
}

u32 tls_native_fn_8009C4B0(CPUState* cpu) {
    goto label_8009C4B0;   /* the region is a graph: enter at the row's pc */
label_8009C4B0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_8009C4B4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)760);   /* lwz r0,760(r3) */
label_8009C4B8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_8009C4BC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009C4E0;   /* 4, 2, 0x8009C4E0 */
label_8009C4C0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)20);   /* lwz r0,20(r29) */
label_8009C4C4:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 20) & 0x00000001u;   /* rlwinm r0, r0, 20, 31, 31 */
label_8009C4C8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_8009C4CC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009C4E0;   /* 4, 2, 0x8009C4E0 */
label_8009C4D0:;
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
label_8009C4D4:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_8009C4D8:;
    cpu->gpr[5] = 2u;   /* li r5,2 */
label_8009C4DC:;
    cpu->lr = 0x8009C4E0u;   /* continuation of the call at 8009C4DC */
    return 0x80076760u;
label_8009C4E0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
label_8009C4E4:;
    cpu->lr = 0x8009C4E8u;   /* continuation of the call at 8009C4E4 */
    return 0x800761A8u;
}

u32 tls_native_fn_8009C4E0(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->lr = 0x8009C4E8u;
    return 0x800761A8u;
}

u32 tls_native_fn_8009C4E8(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)228);   /* lwz r0,228(r1) */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)220);   /* lwz r31,220(r1) */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)216);   /* lwz r30,216(r1) */
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)212);   /* lwz r29,212(r1) */
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)208);   /* lwz r28,208(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 224u;   /* addi r1,r1,224 */
    return cpu->lr;   /* blr */
}
