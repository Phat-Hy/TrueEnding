/* Port of fn_806876F0 (0x806876F0, recomp/native/806876F0_fn_806876F0.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x806876F0  tls_native_fn_806876F0  pc  none  yield:0x806877A0,yield:0x806877C0,yield:0x806877FC,yield:0x8068781C,yield:0x806878D4,yield:0x806879C4   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_806876F0(CPUState* cpu) {
    goto label_806876F0;   /* the region is a graph: enter at the row's pc */
label_806876F0:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
label_806876F4:;
    ppc_fp_available_inline(cpu, 0x806876F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->fpr[2]);   /* stfd f2,16(r1) */
label_806876F8:;
    ppc_fp_available_inline(cpu, 0x806876F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->fpr[1]);   /* stfd f1,8(r1) */
label_806876FC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r0,16(r1) */
label_80687700:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r7,8(r1) */
label_80687704:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r6,20(r1) */
label_80687708:;
    cpu->gpr[0] = cpu->gpr[0] & 0x7FFFFFFFu;   /* rlwinm r0,r0,0,1,31 */
label_8068770C:;
    cpu->gpr[4] = cpu->gpr[7] & 0x80000000u;   /* rlwinm r4,r7,0,0,0 */
label_80687710:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r5,12(r1) */
label_80687714:;
    cpu->gpr[3] = cpu->gpr[0] | cpu->gpr[6];   /* or. r3, r0, r6 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[3]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80687718:;
    cpu->gpr[8] = cpu->gpr[7] ^ cpu->gpr[4];   /* xor r8, r7, r4 */
label_8068771C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80687744;   /* 12, 2, 0x80687744 */
label_80687720:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = 0x7FF00000u;   /* lis r7,32752 */
label_80687724:;
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(cpu->gpr[7]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r8, r7 */
label_80687728:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80687744;   /* 4, 0, 0x80687744 */
label_8068772C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u - cpu->gpr[6];   /* neg r3, r6 */
label_80687730:;
    cpu->gpr[3] = cpu->gpr[6] | cpu->gpr[3];   /* or r3, r6, r3 */
label_80687734:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 1) & 0x00000001u;   /* rlwinm r3, r3, 1, 31, 31 */
label_80687738:;
    cpu->gpr[3] = cpu->gpr[0] | cpu->gpr[3];   /* or r3, r0, r3 */
label_8068773C:;
    { u32 val_a = (u32)(cpu->gpr[3]); u32 val_b = (u32)(cpu->gpr[7]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r3, r7 */
label_80687740:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80687750;   /* 4, 1, 0x80687750 */
label_80687744:;
    cpu->downcount -= 33u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80687744);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 0u, 1u, 2u);   /* fmul f0, f1, f2 */
label_80687748:;
    ppc_fp_available_inline(cpu, 0x80687748);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fdiv(cpu, 1u, 0u, 0u);   /* fdiv f1, f0, f0 */
label_8068774C:;
    goto label_80687A68;   /* b 0x80687A68 */
label_80687750:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r8, r0 */
label_80687754:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80687780;   /* 12, 1, 0x80687780 */
label_80687758:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x80000000u) != 0u) goto label_80687A68;   /* 12, 0, 0x80687A68 */
label_8068775C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[5]); u32 val_b = (u32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r5, r6 */
label_80687760:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80687768;   /* 4, 0, 0x80687768 */
label_80687764:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80687A68;   /* b 0x80687A68 */
label_80687768:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80687780;   /* 4, 2, 0x80687780 */
label_8068776C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0x80760000u;   /* lis r3,-32650 */
label_80687770:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 4) & 0x00000008u;   /* rlwinm r0, r4, 4, 28, 28 */
label_80687774:;
    cpu->gpr[3] = cpu->gpr[3] + 24232u;   /* addi r3,r3,24232 */
label_80687778:;
    ppc_fp_available_inline(cpu, 0x80687778);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lfdx f1, r3, r0 */
label_8068777C:;
    goto label_80687A68;   /* b 0x80687A68 */
label_80687780:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0x00100000u;   /* lis r3,16 */
label_80687784:;
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r8, r3 */
label_80687788:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_806877D4;   /* 4, 0, 0x806877D4 */
label_8068778C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r8, 0 */
label_80687790:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806877B4;   /* 4, 2, 0x806877B4 */
label_80687794:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[5];   /* or r3, r5, r5 */
label_80687798:;
    cpu->gpr[11] = 4294966253u;   /* li r11,-1043 */
label_8068779C:;
    cpu->downcount -= 2u; goto label_806877A8;   /* b 0x806877A8 */
label_806877A0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 1) & 0xFFFFFFFEu;   /* rlwinm r3, r3, 1, 0, 30 */
label_806877A4:;
    cpu->gpr[11] = cpu->gpr[11] + 4294967295u;   /* addi r11,r11,-1 */
label_806877A8:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_806877AC:;
    if ((cpu->cr & 0x40000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x806877A0u;   /* loop yield: hand the head back */
        goto label_806877A0;
    }   /* 12, 1, 0x806877A0 */
label_806877B0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_806877DC;   /* b 0x806877DC */
label_806877B4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = tls_rotl32(cpu->gpr[8], 11) & 0xFFFFF800u;   /* rlwinm r3, r8, 11, 0, 20 */
label_806877B8:;
    cpu->gpr[11] = 4294966274u;   /* li r11,-1022 */
label_806877BC:;
    cpu->downcount -= 2u; goto label_806877C8;   /* b 0x806877C8 */
label_806877C0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 1) & 0xFFFFFFFEu;   /* rlwinm r3, r3, 1, 0, 30 */
label_806877C4:;
    cpu->gpr[11] = cpu->gpr[11] + 4294967295u;   /* addi r11,r11,-1 */
label_806877C8:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_806877CC:;
    if ((cpu->cr & 0x40000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x806877C0u;   /* loop yield: hand the head back */
        goto label_806877C0;
    }   /* 12, 1, 0x806877C0 */
label_806877D0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_806877DC;   /* b 0x806877DC */
label_806877D4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 value = cpu->gpr[8];
      cpu->gpr[3] = (u32)((s32)value >> 20u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 20u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r3, r8, 20 */
label_806877D8:;
    cpu->gpr[11] = cpu->gpr[3] + 4294966273u;   /* addi r11,r3,-1023 */
label_806877DC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0x00100000u;   /* lis r3,16 */
label_806877E0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r3 */
label_806877E4:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80687830;   /* 4, 0, 0x80687830 */
label_806877E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_806877EC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80687810;   /* 4, 2, 0x80687810 */
label_806877F0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[6];   /* or r7, r6, r6 */
label_806877F4:;
    cpu->gpr[3] = 4294966253u;   /* li r3,-1043 */
label_806877F8:;
    cpu->downcount -= 2u; goto label_80687804;   /* b 0x80687804 */
label_806877FC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[7] = tls_rotl32(cpu->gpr[7], 1) & 0xFFFFFFFEu;   /* rlwinm r7, r7, 1, 0, 30 */
label_80687800:;
    cpu->gpr[3] = cpu->gpr[3] + 4294967295u;   /* addi r3,r3,-1 */
label_80687804:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_80687808:;
    if ((cpu->cr & 0x40000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x806877FCu;   /* loop yield: hand the head back */
        goto label_806877FC;
    }   /* 12, 1, 0x806877FC */
label_8068780C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80687838;   /* b 0x80687838 */
label_80687810:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = tls_rotl32(cpu->gpr[0], 11) & 0xFFFFF800u;   /* rlwinm r7, r0, 11, 0, 20 */
label_80687814:;
    cpu->gpr[3] = 4294966274u;   /* li r3,-1022 */
label_80687818:;
    cpu->downcount -= 2u; goto label_80687824;   /* b 0x80687824 */
label_8068781C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[7] = tls_rotl32(cpu->gpr[7], 1) & 0xFFFFFFFEu;   /* rlwinm r7, r7, 1, 0, 30 */
label_80687820:;
    cpu->gpr[3] = cpu->gpr[3] + 4294967295u;   /* addi r3,r3,-1 */
label_80687824:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_80687828:;
    if ((cpu->cr & 0x40000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8068781Cu;   /* loop yield: hand the head back */
        goto label_8068781C;
    }   /* 12, 1, 0x8068781C */
label_8068782C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80687838;   /* b 0x80687838 */
label_80687830:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 value = cpu->gpr[0];
      cpu->gpr[3] = (u32)((s32)value >> 20u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 20u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r3, r0, 20 */
label_80687834:;
    cpu->gpr[3] = cpu->gpr[3] + 4294966273u;   /* addi r3,r3,-1023 */
label_80687838:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[11]); s32 val_b = (s32)(4294966274u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r11, -1022 */
label_8068783C:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8068784C;   /* 12, 0, 0x8068784C */
label_80687840:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[8] & 0x000FFFFFu;   /* rlwinm r7,r8,0,12,31 */
label_80687844:;
    cpu->gpr[9] = cpu->gpr[7] | 0x00100000u;   /* oris r9, r7, 0x0010 */
label_80687848:;
    goto label_8068787C;   /* b 0x8068787C */
label_8068784C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4294966274u + (u64)(~cpu->gpr[11]) + 1u;
      cpu->gpr[9] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r9, r11, -1022 */
label_80687850:;
    { s32 val_a = (s32)(cpu->gpr[9]); s32 val_b = (s32)(31u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r9, 31 */
label_80687854:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80687870;   /* 12, 1, 0x80687870 */
label_80687858:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)32u + (u64)(~cpu->gpr[9]) + 1u;
      cpu->gpr[7] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r7, r9, 32 */
label_8068785C:;
    { u32 sh = cpu->gpr[9] & 63u; cpu->gpr[8] = (sh > 31u) ? 0u : (cpu->gpr[8] << sh); }   /* slw r8, r8, r9 */
label_80687860:;
    { u32 sh = cpu->gpr[7] & 63u; cpu->gpr[7] = (sh > 31u) ? 0u : (cpu->gpr[5] >> sh); }   /* srw r7, r5, r7 */
label_80687864:;
    { u32 sh = cpu->gpr[9] & 63u; cpu->gpr[5] = (sh > 31u) ? 0u : (cpu->gpr[5] << sh); }   /* slw r5, r5, r9 */
label_80687868:;
    cpu->gpr[9] = cpu->gpr[8] | cpu->gpr[7];   /* or r9, r8, r7 */
label_8068786C:;
    goto label_8068787C;   /* b 0x8068787C */
label_80687870:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[9] + 4294967264u;   /* addi r7,r9,-32 */
label_80687874:;
    { u32 sh = cpu->gpr[7] & 63u; cpu->gpr[9] = (sh > 31u) ? 0u : (cpu->gpr[5] << sh); }   /* slw r9, r5, r7 */
label_80687878:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8068787C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(4294966274u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, -1022 */
label_80687880:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_80687890;   /* 12, 0, 0x80687890 */
label_80687884:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[0] & 0x000FFFFFu;   /* rlwinm r0,r0,0,12,31 */
label_80687888:;
    cpu->gpr[10] = cpu->gpr[0] | 0x00100000u;   /* oris r10, r0, 0x0010 */
label_8068788C:;
    goto label_806878C0;   /* b 0x806878C0 */
label_80687890:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4294966274u + (u64)(~cpu->gpr[3]) + 1u;
      cpu->gpr[10] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r10, r3, -1022 */
label_80687894:;
    { s32 val_a = (s32)(cpu->gpr[10]); s32 val_b = (s32)(31u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r10, 31 */
label_80687898:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_806878B4;   /* 12, 1, 0x806878B4 */
label_8068789C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)32u + (u64)(~cpu->gpr[10]) + 1u;
      cpu->gpr[7] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r7, r10, 32 */
label_806878A0:;
    { u32 sh = cpu->gpr[10] & 63u; cpu->gpr[8] = (sh > 31u) ? 0u : (cpu->gpr[0] << sh); }   /* slw r8, r0, r10 */
label_806878A4:;
    { u32 sh = cpu->gpr[7] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[6] >> sh); }   /* srw r0, r6, r7 */
label_806878A8:;
    { u32 sh = cpu->gpr[10] & 63u; cpu->gpr[6] = (sh > 31u) ? 0u : (cpu->gpr[6] << sh); }   /* slw r6, r6, r10 */
label_806878AC:;
    cpu->gpr[10] = cpu->gpr[8] | cpu->gpr[0];   /* or r10, r8, r0 */
label_806878B0:;
    goto label_806878C0;   /* b 0x806878C0 */
label_806878B4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[10] + 4294967264u;   /* addi r0,r10,-32 */
label_806878B8:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[10] = (sh > 31u) ? 0u : (cpu->gpr[6] << sh); }   /* slw r10, r6, r0 */
label_806878BC:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_806878C0:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[11] - cpu->gpr[3];   /* subf. r7, r3, r11 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[7]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806878C4:;
    cpu->gpr[11] = cpu->gpr[7] + 2u;   /* addi r11,r7,2 */
label_806878C8:;
    { u32 sh = cpu->gpr[11] & 63u; cpu->gpr[8] = (sh > 31u) ? 0u : (cpu->gpr[6] >> sh); }   /* srw r8, r6, r11 */
label_806878CC:;
    cpu->ctr = cpu->gpr[7];   /* mtctr r7 */
label_806878D0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80687958;   /* 12, 2, 0x80687958 */
label_806878D4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[9] - cpu->gpr[10];   /* subf. r7, r10, r9 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[7]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806878D8:;
    cpu->gpr[12] = cpu->gpr[5] - cpu->gpr[6];   /* subf r12, r6, r5 */
label_806878DC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80687900;   /* 4, 2, 0x80687900 */
label_806878E0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 sh = cpu->gpr[11] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[5] >> sh); }   /* srw r0, r5, r11 */
label_806878E4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[8]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r8 */
label_806878E8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80687900;   /* 4, 2, 0x80687900 */
label_806878EC:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0x80760000u;   /* lis r3,-32650 */
label_806878F0:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 4) & 0x00000008u;   /* rlwinm r0, r4, 4, 28, 28 */
label_806878F4:;
    cpu->gpr[3] = cpu->gpr[3] + 24232u;   /* addi r3,r3,24232 */
label_806878F8:;
    ppc_fp_available_inline(cpu, 0x806878F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lfdx f1, r3, r0 */
label_806878FC:;
    goto label_80687A68;   /* b 0x80687A68 */
label_80687900:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[5]); u32 val_b = (u32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r5, r6 */
label_80687904:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8068790C;   /* 4, 0, 0x8068790C */
label_80687908:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[7] + 4294967295u;   /* addi r7,r7,-1 */
label_8068790C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_80687910:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80687928;   /* 4, 0, 0x80687928 */
label_80687914:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[7] = tls_rotl32(cpu->gpr[5], 1) & 0x00000001u;   /* rlwinm r7, r5, 1, 31, 31 */
label_80687918:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[9], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r9, 1, 0, 30 */
label_8068791C:;
    cpu->gpr[9] = cpu->gpr[7] + cpu->gpr[0];   /* add r9, r7, r0 */
label_80687920:;
    cpu->gpr[5] = cpu->gpr[5] + cpu->gpr[5];   /* add r5, r5, r5 */
label_80687924:;
    goto label_80687954;   /* b 0x80687954 */
label_80687928:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[7] | cpu->gpr[12];   /* or. r0, r7, r12 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8068792C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80687944;   /* 4, 2, 0x80687944 */
label_80687930:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0x80760000u;   /* lis r3,-32650 */
label_80687934:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 4) & 0x00000008u;   /* rlwinm r0, r4, 4, 28, 28 */
label_80687938:;
    cpu->gpr[3] = cpu->gpr[3] + 24232u;   /* addi r3,r3,24232 */
label_8068793C:;
    ppc_fp_available_inline(cpu, 0x8068793C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lfdx f1, r3, r0 */
label_80687940:;
    goto label_80687A68;   /* b 0x80687A68 */
label_80687944:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[5] = tls_rotl32(cpu->gpr[12], 1) & 0x00000001u;   /* rlwinm r5, r12, 1, 31, 31 */
label_80687948:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[7], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r7, 1, 0, 30 */
label_8068794C:;
    cpu->gpr[9] = cpu->gpr[5] + cpu->gpr[0];   /* add r9, r5, r0 */
label_80687950:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[12], 1) & 0xFFFFFFFEu;   /* rlwinm r5, r12, 1, 0, 30 */
label_80687954:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x806878D4u;   /* loop yield: hand the head back */
        goto label_806878D4;
    }   /* 16, 0, 0x806878D4 */
label_80687958:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[9] - cpu->gpr[10];   /* subf. r7, r10, r9 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[7]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8068795C:;
    cpu->gpr[10] = cpu->gpr[5] - cpu->gpr[6];   /* subf r10, r6, r5 */
label_80687960:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80687984;   /* 4, 2, 0x80687984 */
label_80687964:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 sh = cpu->gpr[11] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[5] >> sh); }   /* srw r0, r5, r11 */
label_80687968:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[8]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r8 */
label_8068796C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80687984;   /* 4, 2, 0x80687984 */
label_80687970:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0x80760000u;   /* lis r3,-32650 */
label_80687974:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 4) & 0x00000008u;   /* rlwinm r0, r4, 4, 28, 28 */
label_80687978:;
    cpu->gpr[3] = cpu->gpr[3] + 24232u;   /* addi r3,r3,24232 */
label_8068797C:;
    ppc_fp_available_inline(cpu, 0x8068797C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lfdx f1, r3, r0 */
label_80687980:;
    goto label_80687A68;   /* b 0x80687A68 */
label_80687984:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[5]); u32 val_b = (u32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r5, r6 */
label_80687988:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80687990;   /* 4, 0, 0x80687990 */
label_8068798C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[7] + 4294967295u;   /* addi r7,r7,-1 */
label_80687990:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_80687994:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_806879A0;   /* 12, 0, 0x806879A0 */
label_80687998:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[9] = cpu->gpr[7];   /* or r9, r7, r7 */
label_8068799C:;
    cpu->gpr[5] = cpu->gpr[10];   /* or r5, r10, r10 */
label_806879A0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[9] | cpu->gpr[5];   /* or. r0, r9, r5 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806879A4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806879BC;   /* 4, 2, 0x806879BC */
label_806879A8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0x80760000u;   /* lis r3,-32650 */
label_806879AC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 4) & 0x00000008u;   /* rlwinm r0, r4, 4, 28, 28 */
label_806879B0:;
    cpu->gpr[3] = cpu->gpr[3] + 24232u;   /* addi r3,r3,24232 */
label_806879B4:;
    ppc_fp_available_inline(cpu, 0x806879B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lfdx f1, r3, r0 */
label_806879B8:;
    goto label_80687A68;   /* b 0x80687A68 */
label_806879BC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0x00100000u;   /* lis r0,16 */
label_806879C0:;
    cpu->downcount -= 2u; goto label_806879D8;   /* b 0x806879D8 */
label_806879C4:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[7] = tls_rotl32(cpu->gpr[5], 1) & 0x00000001u;   /* rlwinm r7, r5, 1, 31, 31 */
label_806879C8:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[9], 1) & 0xFFFFFFFEu;   /* rlwinm r6, r9, 1, 0, 30 */
label_806879CC:;
    cpu->gpr[9] = cpu->gpr[7] + cpu->gpr[6];   /* add r9, r7, r6 */
label_806879D0:;
    cpu->gpr[5] = cpu->gpr[5] + cpu->gpr[5];   /* add r5, r5, r5 */
label_806879D4:;
    cpu->gpr[3] = cpu->gpr[3] + 4294967295u;   /* addi r3,r3,-1 */
label_806879D8:;
    { s32 val_a = (s32)(cpu->gpr[9]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r9, r0 */
label_806879DC:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x806879C4u;   /* loop yield: hand the head back */
        goto label_806879C4;
    }   /* 12, 0, 0x806879C4 */
label_806879E0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(4294966274u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, -1022 */
label_806879E4:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_80687A08;   /* 12, 0, 0x80687A08 */
label_806879E8:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] + 1023u;   /* addi r0,r3,1023 */
label_806879EC:;
    cpu->gpr[3] = cpu->gpr[9] + 0xFFF00000u;   /* addis r3,r9,-16 */
label_806879F0:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 20) & 0xFFF00000u;   /* rlwinm r0, r0, 20, 0, 11 */
label_806879F4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[5]);   /* stw r5,12(r1) */
label_806879F8:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_806879FC:;
    cpu->gpr[0] = cpu->gpr[0] | cpu->gpr[4];   /* or r0, r0, r4 */
label_80687A00:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
label_80687A04:;
    goto label_80687A64;   /* b 0x80687A64 */
label_80687A08:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4294966274u + (u64)(~cpu->gpr[3]) + 1u;
      cpu->gpr[6] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r6, r3, -1022 */
label_80687A0C:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(20u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 20 */
label_80687A10:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80687A2C;   /* 12, 1, 0x80687A2C */
label_80687A14:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)32u + (u64)(~cpu->gpr[6]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r6, 32 */
label_80687A18:;
    { u32 sh = cpu->gpr[6] & 63u; cpu->gpr[3] = (sh > 31u) ? 0u : (cpu->gpr[5] >> sh); }   /* srw r3, r5, r6 */
label_80687A1C:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[9] << sh); }   /* slw r0, r9, r0 */
label_80687A20:;
    { u32 sh = cpu->gpr[6] & 63u; u32 value = cpu->gpr[9]; bool ca = false;
      if (sh > 31u) { cpu->gpr[9] = (value & 0x80000000u) ? 0xFFFFFFFFu : 0u; ca = (value & 0x80000000u) != 0; }
      else { cpu->gpr[9] = (u32)((s32)value >> sh); ca = sh == 0u ? false : ((value & 0x80000000u) && ((value << (32u - sh)) != 0)); }
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }   /* sraw r9, r9, r6 */
label_80687A24:;
    cpu->gpr[3] = cpu->gpr[3] | cpu->gpr[0];   /* or r3, r3, r0 */
label_80687A28:;
    goto label_80687A58;   /* b 0x80687A58 */
label_80687A2C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(31u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 31 */
label_80687A30:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80687A4C;   /* 12, 1, 0x80687A4C */
label_80687A34:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)32u + (u64)(~cpu->gpr[6]) + 1u;
      cpu->gpr[3] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r3, r6, 32 */
label_80687A38:;
    { u32 sh = cpu->gpr[6] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[5] >> sh); }   /* srw r0, r5, r6 */
label_80687A3C:;
    { u32 sh = cpu->gpr[3] & 63u; cpu->gpr[3] = (sh > 31u) ? 0u : (cpu->gpr[9] << sh); }   /* slw r3, r9, r3 */
label_80687A40:;
    cpu->gpr[9] = cpu->gpr[4];   /* or r9, r4, r4 */
label_80687A44:;
    cpu->gpr[3] = cpu->gpr[3] | cpu->gpr[0];   /* or r3, r3, r0 */
label_80687A48:;
    goto label_80687A58;   /* b 0x80687A58 */
label_80687A4C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[6] + 4294967264u;   /* addi r0,r6,-32 */
label_80687A50:;
    { u32 sh = cpu->gpr[0] & 63u; u32 value = cpu->gpr[9]; bool ca = false;
      if (sh > 31u) { cpu->gpr[3] = (value & 0x80000000u) ? 0xFFFFFFFFu : 0u; ca = (value & 0x80000000u) != 0; }
      else { cpu->gpr[3] = (u32)((s32)value >> sh); ca = sh == 0u ? false : ((value & 0x80000000u) && ((value << (32u - sh)) != 0)); }
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }   /* sraw r3, r9, r0 */
label_80687A54:;
    cpu->gpr[9] = cpu->gpr[4];   /* or r9, r4, r4 */
label_80687A58:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[9] | cpu->gpr[4];   /* or r0, r9, r4 */
label_80687A5C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
label_80687A60:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[3]);   /* stw r3,12(r1) */
label_80687A64:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80687A64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lfd f1,8(r1) */
label_80687A68:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_80687A6C:;
    return cpu->lr;   /* blr */
}
