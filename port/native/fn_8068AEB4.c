/* Port of fn_8068AEB4 (0x8068AEB4, recomp/native/8068AEB4_fn_8068AEB4.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8068AEB4  tls_native_fn_8068AEB4  pc  none  yield:0x8068AF24,yield:0x8068AF44,yield:0x8068AFB8,yield:0x8068AFF4   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_8068AEB4(CPUState* cpu) {
    goto label_8068AEB4;   /* the region is a graph: enter at the row's pc */
label_8068AEB4:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
label_8068AEB8:;
    ppc_fp_available_inline(cpu, 0x8068AEB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->fpr[1]);   /* stfd f1,8(r1) */
label_8068AEBC:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r6,8(r1) */
label_8068AEC0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r0,12(r1) */
label_8068AEC4:;
    cpu->gpr[3] = cpu->gpr[6] & 0x7FF00000u;   /* rlwinm r3,r6,0,1,11 */
label_8068AEC8:;
    cpu->gpr[3] = cpu->gpr[3] + 0x80100000u;   /* addis r3,r3,-32752 */
label_8068AECC:;
    { u32 val_a = (u32)(cpu->gpr[3]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r3, 0x0000 */
label_8068AED0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8068AEE8;   /* 4, 2, 0x8068AEE8 */
label_8068AED4:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8068AED4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmul(cpu, 0u, 1u, 1u);   /* fmul f0, f1, f1 */
label_8068AED8:;
    cpu->gpr[0] = 33u;   /* li r0,33 */
label_8068AEDC:;
    mem_write32(cpu, cpu->gpr[13] + (u32)(s32)-21368, cpu->gpr[0]);   /* stw r0,-21368(r13) */
label_8068AEE0:;
    ppc_fp_available_inline(cpu, 0x8068AEE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadd(cpu, 1u, 1u, 0u);   /* fadd f1, f1, f0 */
label_8068AEE4:;
    goto label_8068B0F4;   /* b 0x8068B0F4 */
label_8068AEE8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0xF0FFFFFFu) | (cr_bits << 24u); }   /* cmpwi cr1, r6, 0 */
label_8068AEEC:;
    if ((cpu->cr & 0x04000000u) != 0u) goto label_8068AF18;   /* 12, 5, 0x8068AF18 */
label_8068AEF0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[6] & 0x7FFFFFFFu;   /* rlwinm r3,r6,0,1,31 */
label_8068AEF4:;
    cpu->gpr[3] = cpu->gpr[0] | cpu->gpr[3];   /* or. r3, r0, r3 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[3]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8068AEF8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8068AF00;   /* 4, 2, 0x8068AF00 */
label_8068AEFC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8068B0F4;   /* b 0x8068B0F4 */
label_8068AF00:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x08000000u) == 0u) goto label_8068AF18;   /* 4, 4, 0x8068AF18 */
label_8068AF04:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0x80880000u;   /* lis r3,-32632 */
label_8068AF08:;
    cpu->gpr[0] = 33u;   /* li r0,33 */
label_8068AF0C:;
    mem_write32(cpu, cpu->gpr[13] + (u32)(s32)-21368, cpu->gpr[0]);   /* stw r0,-21368(r13) */
label_8068AF10:;
    ppc_fp_available_inline(cpu, 0x8068AF10);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)-5120);   /* lfs f1,-5120(r3) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8068AF14:;
    goto label_8068B0F4;   /* b 0x8068B0F4 */
label_8068AF18:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 value = cpu->gpr[6]; bool ca;
      if (20u == 0u) ca = false;
      else ca = (value & 0x80000000u) && ((value << (32u - 20u)) != 0);
      cpu->gpr[3] = (u32)((s32)value >> 20u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[3]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8068AF1C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8068AF6C;   /* 4, 2, 0x8068AF6C */
label_8068AF20:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->downcount -= 2u; goto label_8068AF34;   /* b 0x8068AF34 */
label_8068AF24:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = tls_rotl32(cpu->gpr[0], 21) & 0x001FFFFFu;   /* rlwinm r4, r0, 21, 11, 31 */
label_8068AF28:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 21) & 0xFFE00000u;   /* rlwinm r0, r0, 21, 0, 10 */
label_8068AF2C:;
    cpu->gpr[6] = cpu->gpr[6] | cpu->gpr[4];   /* or r6, r6, r4 */
label_8068AF30:;
    cpu->gpr[3] = cpu->gpr[3] + 4294967275u;   /* addi r3,r3,-21 */
label_8068AF34:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_8068AF38:;
    if ((cpu->cr & 0x20000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8068AF24u;   /* loop yield: hand the head back */
        goto label_8068AF24;
    }   /* 12, 2, 0x8068AF24 */
label_8068AF3C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_8068AF40:;
    cpu->downcount -= 2u; goto label_8068AF4C;   /* b 0x8068AF4C */
label_8068AF44:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[6] = tls_rotl32(cpu->gpr[6], 1) & 0xFFFFFFFEu;   /* rlwinm r6, r6, 1, 0, 30 */
label_8068AF48:;
    cpu->gpr[7] = cpu->gpr[7] + 1u;   /* addi r7,r7,1 */
label_8068AF4C:;
    cpu->gpr[4] = cpu->gpr[6] & 0x00100000u;   /* rlwinm. r4,r6,0,11,11 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[4]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8068AF50:;
    if ((cpu->cr & 0x20000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8068AF44u;   /* loop yield: hand the head back */
        goto label_8068AF44;
    }   /* 12, 2, 0x8068AF44 */
label_8068AF54:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)32u + (u64)(~cpu->gpr[7]) + 1u;
      cpu->gpr[4] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r4, r7, 32 */
label_8068AF58:;
    cpu->gpr[5] = cpu->gpr[7] + 4294967295u;   /* addi r5,r7,-1 */
label_8068AF5C:;
    { u32 sh = cpu->gpr[4] & 63u; cpu->gpr[4] = (sh > 31u) ? 0u : (cpu->gpr[0] >> sh); }   /* srw r4, r0, r4 */
label_8068AF60:;
    { u32 sh = cpu->gpr[7] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[0] << sh); }   /* slw r0, r0, r7 */
label_8068AF64:;
    cpu->gpr[3] = cpu->gpr[3] - cpu->gpr[5];   /* subf r3, r5, r3 */
label_8068AF68:;
    cpu->gpr[6] = cpu->gpr[6] | cpu->gpr[4];   /* or r6, r6, r4 */
label_8068AF6C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[3] + 4294966273u;   /* addi r4,r3,-1023 */
label_8068AF70:;
    cpu->gpr[5] = cpu->gpr[6] & 0x000FFFFFu;   /* rlwinm r5,r6,0,12,31 */
label_8068AF74:;
    cpu->gpr[4] = cpu->gpr[4] & 0x00000001u;   /* rlwinm. r4,r4,0,31,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[4]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8068AF78:;
    cpu->gpr[6] = cpu->gpr[5] | 0x00100000u;   /* oris r6, r5, 0x0010 */
label_8068AF7C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8068AF90;   /* 12, 2, 0x8068AF90 */
label_8068AF80:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[5] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r5, r0, 1, 31, 31 */
label_8068AF84:;
    cpu->gpr[4] = cpu->gpr[6] + cpu->gpr[6];   /* add r4, r6, r6 */
label_8068AF88:;
    cpu->gpr[6] = cpu->gpr[5] + cpu->gpr[4];   /* add r6, r5, r4 */
label_8068AF8C:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[0];   /* add r0, r0, r0 */
label_8068AF90:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[5] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r5, r0, 1, 31, 31 */
label_8068AF94:;
    cpu->gpr[4] = cpu->gpr[6] + cpu->gpr[6];   /* add r4, r6, r6 */
label_8068AF98:;
    cpu->gpr[6] = cpu->gpr[5] + cpu->gpr[4];   /* add r6, r5, r4 */
label_8068AF9C:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[0];   /* add r0, r0, r0 */
label_8068AFA0:;
    cpu->gpr[9] = 0u;   /* li r9,0 */
label_8068AFA4:;
    cpu->gpr[11] = 0u;   /* li r11,0 */
label_8068AFA8:;
    cpu->gpr[10] = 0u;   /* li r10,0 */
label_8068AFAC:;
    cpu->gpr[12] = 0u;   /* li r12,0 */
label_8068AFB0:;
    cpu->gpr[7] = 0x00200000u;   /* lis r7,32 */
label_8068AFB4:;
    goto label_8068AFE4;   /* b 0x8068AFE4 */
label_8068AFB8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[11] + cpu->gpr[7];   /* add r4, r11, r7 */
label_8068AFBC:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r6 */
label_8068AFC0:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_8068AFD0;   /* 12, 1, 0x8068AFD0 */
label_8068AFC4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[4] + cpu->gpr[7];   /* add r11, r4, r7 */
label_8068AFC8:;
    cpu->gpr[6] = cpu->gpr[6] - cpu->gpr[4];   /* subf r6, r4, r6 */
label_8068AFCC:;
    cpu->gpr[12] = cpu->gpr[12] + cpu->gpr[7];   /* add r12, r12, r7 */
label_8068AFD0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[5] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r5, r0, 1, 31, 31 */
label_8068AFD4:;
    cpu->gpr[4] = cpu->gpr[6] + cpu->gpr[6];   /* add r4, r6, r6 */
label_8068AFD8:;
    cpu->gpr[6] = cpu->gpr[5] + cpu->gpr[4];   /* add r6, r5, r4 */
label_8068AFDC:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[0];   /* add r0, r0, r0 */
label_8068AFE0:;
    cpu->gpr[7] = tls_rotl32(cpu->gpr[7], 31) & 0x7FFFFFFFu;   /* rlwinm r7, r7, 31, 1, 31 */
label_8068AFE4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_8068AFE8:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8068AFB8u;   /* loop yield: hand the head back */
        goto label_8068AFB8;
    }   /* 4, 2, 0x8068AFB8 */
label_8068AFEC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[7] = 0x80000000u;   /* lis r7,-32768 */
label_8068AFF0:;
    goto label_8068B05C;   /* b 0x8068B05C */
label_8068AFF4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[11]); s32 val_b = (s32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r11, r6 */
label_8068AFF8:;
    cpu->gpr[5] = cpu->gpr[11];   /* or r5, r11, r11 */
label_8068AFFC:;
    cpu->gpr[8] = cpu->gpr[9] + cpu->gpr[7];   /* add r8, r9, r7 */
label_8068B000:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8068B010;   /* 12, 0, 0x8068B010 */
label_8068B004:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8068B048;   /* 4, 2, 0x8068B048 */
label_8068B008:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[8]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r8, r0 */
label_8068B00C:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_8068B048;   /* 12, 1, 0x8068B048 */
label_8068B010:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[8] & 0x80000000u;   /* rlwinm r4,r8,0,0,0 */
label_8068B014:;
    cpu->gpr[9] = cpu->gpr[8] + cpu->gpr[7];   /* add r9, r8, r7 */
label_8068B018:;
    cpu->gpr[4] = cpu->gpr[4] + 0x80000000u;   /* addis r4,r4,-32768 */
label_8068B01C:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r4, 0x0000 */
label_8068B020:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8068B030;   /* 4, 2, 0x8068B030 */
label_8068B024:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[9] & 0x80000000u;   /* rlwinm. r4,r9,0,0,0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[4]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8068B028:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8068B030;   /* 4, 2, 0x8068B030 */
label_8068B02C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[11] + 1u;   /* addi r11,r11,1 */
label_8068B030:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[8]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r8 */
label_8068B034:;
    cpu->gpr[6] = cpu->gpr[6] - cpu->gpr[5];   /* subf r6, r5, r6 */
label_8068B038:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8068B040;   /* 4, 0, 0x8068B040 */
label_8068B03C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[6] + 4294967295u;   /* addi r6,r6,-1 */
label_8068B040:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[0] - cpu->gpr[8];   /* subf r0, r8, r0 */
label_8068B044:;
    cpu->gpr[10] = cpu->gpr[10] + cpu->gpr[7];   /* add r10, r10, r7 */
label_8068B048:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[5] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r5, r0, 1, 31, 31 */
label_8068B04C:;
    cpu->gpr[4] = cpu->gpr[6] + cpu->gpr[6];   /* add r4, r6, r6 */
label_8068B050:;
    cpu->gpr[6] = cpu->gpr[5] + cpu->gpr[4];   /* add r6, r5, r4 */
label_8068B054:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[0];   /* add r0, r0, r0 */
label_8068B058:;
    cpu->gpr[7] = tls_rotl32(cpu->gpr[7], 31) & 0x7FFFFFFFu;   /* rlwinm r7, r7, 31, 1, 31 */
label_8068B05C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_8068B060:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8068AFF4u;   /* loop yield: hand the head back */
        goto label_8068AFF4;
    }   /* 4, 2, 0x8068AFF4 */
label_8068B064:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[6] | cpu->gpr[0];   /* or. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8068B068:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8068B0C0;   /* 12, 2, 0x8068B0C0 */
label_8068B06C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8068B06C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[2] + (u32)(s32)2648);   /* lfd f0,2648(r2) */
label_8068B070:;
    ppc_fp_available_inline(cpu, 0x8068B070);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->fpr[0]);   /* stfd f0,16(r1) */
label_8068B074:;
    ppc_fp_available_inline(cpu, 0x8068B074);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[0], true);   /* fcmpo cr0, f0, f0 */
label_8068B078:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_8068B07C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8068B0C0;   /* 4, 2, 0x8068B0C0 */
label_8068B080:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[10] + 0x00010000u;   /* addis r0,r10,1 */
label_8068B084:;
    ppc_fp_available_inline(cpu, 0x8068B084);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->fpr[0]);   /* stfd f0,16(r1) */
label_8068B088:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(65535u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0xFFFF */
label_8068B08C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8068B09C;   /* 4, 2, 0x8068B09C */
label_8068B090:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[10] = 0u;   /* li r10,0 */
label_8068B094:;
    cpu->gpr[12] = cpu->gpr[12] + 1u;   /* addi r12,r12,1 */
label_8068B098:;
    goto label_8068B0C0;   /* b 0x8068B0C0 */
label_8068B09C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8068B09C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[0], true);   /* fcmpo cr0, f0, f0 */
label_8068B0A0:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8068B0B8;   /* 4, 1, 0x8068B0B8 */
label_8068B0A4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(65534u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0xFFFE */
label_8068B0A8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8068B0B0;   /* 4, 2, 0x8068B0B0 */
label_8068B0AC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[12] + 1u;   /* addi r12,r12,1 */
label_8068B0B0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[10] = cpu->gpr[10] + 2u;   /* addi r10,r10,2 */
label_8068B0B4:;
    goto label_8068B0C0;   /* b 0x8068B0C0 */
label_8068B0B8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[10] & 0x00000001u;   /* rlwinm r0,r10,0,31,31 */
label_8068B0BC:;
    cpu->gpr[10] = cpu->gpr[10] + cpu->gpr[0];   /* add r10, r10, r0 */
label_8068B0C0:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[12] & 0x00000001u;   /* rlwinm r0,r12,0,31,31 */
label_8068B0C4:;
    { u32 value = cpu->gpr[12];
      cpu->gpr[4] = (u32)((s32)value >> 1u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 1u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r4, r12, 1 */
label_8068B0C8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_8068B0CC:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[10], 31) & 0x7FFFFFFFu;   /* rlwinm r5, r10, 31, 1, 31 */
label_8068B0D0:;
    cpu->gpr[4] = cpu->gpr[4] + 0x3FE00000u;   /* addis r4,r4,16352 */
label_8068B0D4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8068B0DC;   /* 4, 2, 0x8068B0DC */
label_8068B0D8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[5] | 0x80000000u;   /* oris r5, r5, 0x8000 */
label_8068B0DC:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] + 4294966273u;   /* addi r0,r3,-1023 */
label_8068B0E0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[5]);   /* stw r5,20(r1) */
label_8068B0E4:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 19) & 0xFFF00000u;   /* rlwinm r0, r0, 19, 0, 11 */
label_8068B0E8:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
label_8068B0EC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[4]);   /* stw r4,16(r1) */
label_8068B0F0:;
    ppc_fp_available_inline(cpu, 0x8068B0F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lfd f1,16(r1) */
label_8068B0F4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_8068B0F8:;
    return cpu->lr;   /* blr */
}
