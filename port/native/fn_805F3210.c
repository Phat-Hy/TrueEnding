/* Port of OSUnlockMutex (0x805F3210, OS.c) - 4 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x805F3210  tls_native_fn_805F3210  pc  none  0x805F4BD0	0x805F3238   # piece 0
// PORT-ROW: 0x805F3238  tls_native_fn_805F3238  pc  none  ret:36   # piece 1 (returns the caller's lr from r1+36 - 4 columns?)
// PORT-ROW: 0x805F32A8  tls_native_fn_805F32A8  pc  none  0x805F5D60	0x805F32B4   # piece 2
// PORT-ROW: 0x805F32B4  tls_native_fn_805F32B4  pc  none  ret:36   # piece 3 (returns the caller's lr from r1+36 - 4 columns?)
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

u32 tls_native_fn_805F3210(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[31]);   /* stw r31,28(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[30]);   /* stw r30,24(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[29]);   /* stw r29,20(r1) */
    cpu->gpr[29] = cpu->gpr[3];   /* or r29, r3, r3 */
    tls_native_guest_call(cpu, 0x805F1E80u);   /* in-block call 0x805F1E80 */
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
    cpu->lr = 0x805F3238u;
    return 0x805F4BD0u;
}

u32 tls_native_fn_805F3238(CPUState* cpu) {
    goto label_805F3238;   /* the region is a graph: enter at the row's pc */
label_805F3238:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r0,8(r29) */
label_805F323C:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_805F3240:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r3 */
label_805F3244:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_805F32B4;   /* 4, 2, 0x805F32B4 */
label_805F3248:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)12);   /* lwz r0,12(r29) */
label_805F324C:;
    { u64 tls_res = (u64)cpu->gpr[0] + (u64)(u32)(s32)-1u;
      cpu->gpr[0] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r0, r0, -1 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_805F3250:;
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r29) */
label_805F3254:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_805F32B4;   /* 4, 2, 0x805F32B4 */
label_805F3258:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)16);   /* lwz r4,16(r29) */
label_805F325C:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)20);   /* lwz r5,20(r29) */
label_805F3260:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_805F3264:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_805F3270;   /* 4, 2, 0x805F3270 */
label_805F3268:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)760, cpu->gpr[5]);   /* stw r5,760(r3) */
label_805F326C:;
    goto label_805F3274;   /* b 0x805F3274 */
label_805F3270:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)20, cpu->gpr[5]);   /* stw r5,20(r4) */
label_805F3274:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_805F3278:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_805F3284;   /* 4, 2, 0x805F3284 */
label_805F327C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)756, cpu->gpr[4]);   /* stw r4,756(r3) */
label_805F3280:;
    goto label_805F3288;   /* b 0x805F3288 */
label_805F3284:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)16, cpu->gpr[4]);   /* stw r4,16(r5) */
label_805F3288:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_805F328C:;
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r29) */
label_805F3290:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)720);   /* lwz r4,720(r3) */
label_805F3294:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)724);   /* lwz r0,724(r3) */
label_805F3298:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r0 */
label_805F329C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_805F32AC;   /* 4, 0, 0x805F32AC */
label_805F32A0:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_805F32A4:;
    cpu->lr = 0x805F32A8u;   /* continuation of the call at 805F32A4 */
    return 0x805F4D20u;
label_805F32AC:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_805F32B0:;
    cpu->lr = 0x805F32B4u;   /* continuation of the call at 805F32B0 */
    return 0x805F5D60u;
label_805F32B4:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_805F32B8:;
    tls_native_guest_call(cpu, 0x805F1EC0u);   /* in-block call 0x805F1EC0 */
label_805F32BC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_805F32C0:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_805F32C4:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_805F32C8:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_805F32CC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_805F32D0:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_805F32D4:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_805F32A8(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)720, cpu->gpr[3]);   /* stw r3,720(r30) */
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->lr = 0x805F32B4u;
    return 0x805F5D60u;
}

u32 tls_native_fn_805F32B4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    tls_native_guest_call(cpu, 0x805F1EC0u);   /* in-block call 0x805F1EC0 */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
    return cpu->lr;   /* blr */
}
