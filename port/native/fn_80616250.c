/* Port of GXClampLightAngle (0x80616250, recomp/native/80616250_GXClampLightAngle.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80616250  tls_native_fn_80616250  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80616250(CPUState* cpu) {
    goto label_80616250;   /* the region is a graph: enter at the row's pc */
label_80616250:;
    ppc_fp_available_inline(cpu, 0x80616250);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)504);   /* lfs f0,504(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80616254:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
label_80616258:;
    ppc_fp_available_inline(cpu, 0x80616258);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_8061625C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80616268;   /* 4, 0, 0x80616268 */
label_80616260:;
    ppc_fp_available_inline(cpu, 0x80616260);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = cpu->fpr[0];   /* fmr f3, f0 */
label_80616264:;
    goto label_8061627C;   /* b 0x8061627C */
label_80616268:;
    ppc_fp_available_inline(cpu, 0x80616268);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)512);   /* lfs f0,512(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8061626C:;
    ppc_fp_available_inline(cpu, 0x8061626C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_80616270:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_80616274:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8061627C;   /* 4, 2, 0x8061627C */
label_80616278:;
    ppc_fp_available_inline(cpu, 0x80616278);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)508);   /* lfs f3,508(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8061627C:;
    ppc_fp_available_inline(cpu, 0x8061627C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)516);   /* lfs f4,516(r2) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_80616280:;
    cpu->gpr[0] = cpu->gpr[5] + 4294967295u;   /* addi r0,r5,-1 */
label_80616284:;
    cpu->gpr[9] = cpu->gpr[0] ? (u32)__builtin_clz(cpu->gpr[0]) : 32u;   /* cntlzw r9, r0 */
label_80616288:;
    ppc_fp_available_inline(cpu, 0x80616288);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)520);   /* lfs f0,520(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8061628C:;
    ppc_fp_available_inline(cpu, 0x8061628C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 3u, 4u, 3u);   /* fmuls f3, f4, f3 */
label_80616290:;
    cpu->gpr[0] = cpu->gpr[7] ? (u32)__builtin_clz(cpu->gpr[7]) : 32u;   /* cntlzw r0, r7 */
label_80616294:;
    cpu->gpr[10] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r10,0(r3) */
label_80616298:;
    cpu->gpr[5] = cpu->gpr[13] + 4294939128u;   /* addi r5,r13,-28168 */
label_8061629C:;
    ppc_fp_available_inline(cpu, 0x8061629C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_806162A0:;
    ppc_fp_available_inline(cpu, 0x806162A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[3], true, &r)) cpu->fpr[3] = tls_f64_from_bits(r); }   /* fctiwz f3, f3 */
label_806162A4:;
    ppc_fp_available_inline(cpu, 0x806162A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->fpr[3]);   /* stfd f3,8(r1) */
label_806162A8:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r7,12(r1) */
label_806162AC:;
    { u32 rot = tls_rotl32(cpu->gpr[7], 9u);
      cpu->gpr[10] = (cpu->gpr[10] & 0xFFFE01FFu) | (rot & 0x0001FE00u); }   /* rlwimi r10, r7, 9, 15, 22 */
label_806162B0:;
    { u32 rot = tls_rotl32(cpu->gpr[9], 31u);
      cpu->gpr[10] = (cpu->gpr[10] & 0xFFFFFFEFu) | (rot & 0x00000010u); }   /* rlwimi r10, r9, 31, 27, 27 */
label_806162B4:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[10]);   /* stw r10,0(r3) */
label_806162B8:;
    cpu->gpr[4] = mem_read8(cpu, cpu->gpr[5] + cpu->gpr[4]);   /* lbzx r4, r5, r4 */
label_806162BC:;
    { u32 rot = tls_rotl32(cpu->gpr[4], 5u);
      cpu->gpr[10] = (cpu->gpr[10] & 0xFFFFFF1Fu) | (rot & 0x000000E0u); }   /* rlwimi r10, r4, 5, 24, 26 */
label_806162C0:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 3u);
      cpu->gpr[10] = (cpu->gpr[10] & 0xFFFFFEFFu) | (rot & 0x00000100u); }   /* rlwimi r10, r0, 3, 23, 23 */
label_806162C4:;
    cpu->gpr[0] = cpu->gpr[10] & 0xFFF9FFFFu;   /* rlwinm r0,r10,0,15,12 */
label_806162C8:;
    { u32 rot = tls_rotl32(cpu->gpr[8], 19u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xFFE7FFFFu) | (rot & 0x00180000u); }   /* rlwimi r0, r8, 19, 11, 12 */
label_806162CC:;
    { u32 rot = tls_rotl32(cpu->gpr[6], 21u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xFFDFFFFFu) | (rot & 0x00200000u); }   /* rlwimi r0, r6, 21, 10, 10 */
label_806162D0:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r3) */
label_806162D4:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_806162E0;   /* 4, 0, 0x806162E0 */
label_806162D8:;
    ppc_fp_available_inline(cpu, 0x806162D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[0];   /* fmr f1, f0 */
label_806162DC:;
    goto label_806162F0;   /* b 0x806162F0 */
label_806162E0:;
    ppc_fp_available_inline(cpu, 0x806162E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)524);   /* lfs f0,524(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_806162E4:;
    ppc_fp_available_inline(cpu, 0x806162E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_806162E8:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_806162F0;   /* 4, 1, 0x806162F0 */
label_806162EC:;
    ppc_fp_available_inline(cpu, 0x806162EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[0];   /* fmr f1, f0 */
label_806162F0:;
    ppc_fp_available_inline(cpu, 0x806162F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)488);   /* lfs f3,488(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_806162F4:;
    ppc_fp_available_inline(cpu, 0x806162F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)520);   /* lfs f0,520(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_806162F8:;
    ppc_fp_available_inline(cpu, 0x806162F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 1u, 3u, 1u);   /* fmuls f1, f3, f1 */
label_806162FC:;
    ppc_fp_available_inline(cpu, 0x806162FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[2], cpu->fpr[0], true);   /* fcmpo cr0, f2, f0 */
label_80616300:;
    ppc_fp_available_inline(cpu, 0x80616300);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[1], true, &r)) cpu->fpr[1] = tls_f64_from_bits(r); }   /* fctiwz f1, f1 */
label_80616304:;
    ppc_fp_available_inline(cpu, 0x80616304);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->fpr[1]);   /* stfd f1,8(r1) */
label_80616308:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r4,12(r1) */
label_8061630C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80616318;   /* 4, 0, 0x80616318 */
label_80616310:;
    ppc_fp_available_inline(cpu, 0x80616310);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = cpu->fpr[0];   /* fmr f2, f0 */
label_80616314:;
    goto label_80616328;   /* b 0x80616328 */
label_80616318:;
    ppc_fp_available_inline(cpu, 0x80616318);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)524);   /* lfs f0,524(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8061631C:;
    ppc_fp_available_inline(cpu, 0x8061631C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[2], cpu->fpr[0], true);   /* fcmpo cr0, f2, f0 */
label_80616320:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80616328;   /* 4, 1, 0x80616328 */
label_80616324:;
    ppc_fp_available_inline(cpu, 0x80616324);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = cpu->fpr[0];   /* fmr f2, f0 */
label_80616328:;
    ppc_fp_available_inline(cpu, 0x80616328);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)488);   /* lfs f0,488(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8061632C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r0,4(r3) */
label_80616330:;
    { u32 rot = tls_rotl32(cpu->gpr[4], 0u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xFFFFFF00u) | (rot & 0x000000FFu); }   /* rlwimi r0, r4, 0, 24, 31 */
label_80616334:;
    ppc_fp_available_inline(cpu, 0x80616334);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 2u);   /* fmuls f0, f0, f2 */
label_80616338:;
    ppc_fp_available_inline(cpu, 0x80616338);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[0], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f0 */
label_8061633C:;
    ppc_fp_available_inline(cpu, 0x8061633C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->fpr[0]);   /* stfd f0,8(r1) */
label_80616340:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r4,12(r1) */
label_80616344:;
    { u32 rot = tls_rotl32(cpu->gpr[4], 8u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xFFFF00FFu) | (rot & 0x0000FF00u); }   /* rlwimi r0, r4, 8, 16, 23 */
label_80616348:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r3) */
label_8061634C:;
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
label_80616350:;
    return cpu->lr;   /* blr */
}
