/* Port of fn_8022D078 (0x8022D078, game_res_model.c) - 6 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8022D078  tls_native_fn_8022D078  pc  none  0x80695E94	0x8022D0B4   # piece 0
// PORT-ROW: 0x8022D0B4  tls_native_fn_8022D0B4  pc  none  yield:0x8022C9C8,yield:0x8022D104,yield:0x8022D160   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x8022D140  tls_native_fn_8022D140  pc  none  yield:0x8022C9C8,yield:0x8022D104,yield:0x8022D160   # piece 2 (returns cpu->lr)
// PORT-ROW: 0x8022D224  tls_native_fn_8022D224  pc  none  0x80231754	0x8022D234   # piece 3
// PORT-ROW: 0x8022D234  tls_native_fn_8022D234  pc  none  yield:0x8022C9C8,yield:0x8022D104,yield:0x8022D160   # piece 4 (returns cpu->lr)
// PORT-ROW: 0x8022D318  tls_native_fn_8022D318  pc  none  ret:180   # piece 5 (returns the caller's lr from r1+180 - 4 columns?)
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

u32 tls_native_fn_8022D078(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-176; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -176(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)180, cpu->gpr[0]);   /* stw r0,180(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 96u;   /* addi r11,r1,96 */
    ppc_fp_available_inline(cpu, 0x8022D088);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)160, cpu->fpr[31]);   /* stfd f31,160(r1) */
    ppc_fp_available_inline(cpu, 0x8022D08C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)168, false, 0u, false, 0x8022D08Cu);   /* psq_st f31, 168(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8022D090);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)144, cpu->fpr[30]);   /* stfd f30,144(r1) */
    ppc_fp_available_inline(cpu, 0x8022D094);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)152, false, 0u, false, 0x8022D094u);   /* psq_st f30, 152(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8022D098);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)128, cpu->fpr[29]);   /* stfd f29,128(r1) */
    ppc_fp_available_inline(cpu, 0x8022D09C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x8022D09Cu);   /* psq_st f29, 136(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8022D0A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)112, cpu->fpr[28]);   /* stfd f28,112(r1) */
    ppc_fp_available_inline(cpu, 0x8022D0A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)120, false, 0u, false, 0x8022D0A4u);   /* psq_st f28, 120(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8022D0A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->fpr[27]);   /* stfd f27,96(r1) */
    ppc_fp_available_inline(cpu, 0x8022D0AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x8022D0ACu);   /* psq_st f27, 104(r1), 0, 0 */
    cpu->lr = 0x8022D0B4u;
    return 0x80695E94u;
}

u32 tls_native_fn_8022D0B4(CPUState* cpu) {
    goto label_8022D0B4;   /* the region is a graph: enter at the row's pc */
label_8022C9C8:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-1328; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -1328(r1) */
label_8022C9CC:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8022C9D0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)1332, cpu->gpr[0]);   /* stw r0,1332(r1) */
label_8022C9D4:;
    cpu->gpr[11] = cpu->gpr[1] + 1296u;   /* addi r11,r1,1296 */
label_8022C9D8:;
    ppc_fp_available_inline(cpu, 0x8022C9D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1312, cpu->fpr[31]);   /* stfd f31,1312(r1) */
label_8022C9DC:;
    ppc_fp_available_inline(cpu, 0x8022C9DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)1320, false, 0u, false, 0x8022C9DCu);   /* psq_st f31, 1320(r1), 0, 0 */
label_8022C9E0:;
    ppc_fp_available_inline(cpu, 0x8022C9E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1296, cpu->fpr[30]);   /* stfd f30,1296(r1) */
label_8022C9E4:;
    ppc_fp_available_inline(cpu, 0x8022C9E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)1304, false, 0u, false, 0x8022C9E4u);   /* psq_st f30, 1304(r1), 0, 0 */
label_8022C9E8:;
    cpu->lr = 0x8022C9ECu;   /* continuation of the call at 8022C9E8 */
    return 0x80695EA4u;
label_8022D0B4:;
    cpu->downcount -= 20u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r5,-26392(r13) */
label_8022D0B8:;
    cpu->gpr[4] = 0x80740000u;   /* lis r4,-32652 */
label_8022D0BC:;
    cpu->gpr[21] = 0x807D0000u;   /* lis r21,-32643 */
label_8022D0C0:;
    ppc_fp_available_inline(cpu, 0x8022D0C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21708);   /* lfs f31,-21708(r2) */
    cpu->ps1[31] = cpu->fpr[31];   /* lfs writes the paired-single half too */
label_8022D0C4:;
    ppc_fp_available_inline(cpu, 0x8022D0C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)932);   /* lfs f0,932(r5) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8022D0C8:;
    cpu->gpr[30] = 1u;   /* li r30,1 */
label_8022D0CC:;
    ppc_fp_available_inline(cpu, 0x8022D0CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[4] + (u32)(s32)12152);   /* lfd f27,12152(r4) */
label_8022D0D0:;
    cpu->gpr[25] = cpu->gpr[3];   /* or r25, r3, r3 */
label_8022D0D4:;
    ppc_fp_available_inline(cpu, 0x8022D0D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 29u, 1u, 0u);   /* fmuls f29, f1, f0 */
label_8022D0D8:;
    ppc_fp_available_inline(cpu, 0x8022D0D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[13] + (u32)(s32)-31456, (f32)cpu->fpr[31]);   /* stfs f31,-31456(r13) */
label_8022D0DC:;
    ppc_fp_available_inline(cpu, 0x8022D0DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f28,-21712(r2) */
    cpu->ps1[28] = cpu->fpr[28];   /* lfs writes the paired-single half too */
label_8022D0E0:;
    cpu->gpr[29] = cpu->gpr[1] + 20u;   /* addi r29,r1,20 */
label_8022D0E4:;
    mem_write32(cpu, cpu->gpr[13] + (u32)(s32)-31452, cpu->gpr[30]);   /* stw r30,-31452(r13) */
label_8022D0E8:;
    cpu->gpr[28] = cpu->gpr[1] + 8u;   /* addi r28,r1,8 */
label_8022D0EC:;
    cpu->gpr[27] = cpu->gpr[21] + 4294935184u;   /* addi r27,r21,-32112 */
label_8022D0F0:;
    cpu->gpr[23] = 0u;   /* li r23,0 */
label_8022D0F4:;
    cpu->gpr[24] = 4294967295u;   /* li r24,-1 */
label_8022D0F8:;
    cpu->gpr[22] = 0x43300000u;   /* lis r22,17200 */
label_8022D0FC:;
    cpu->gpr[31] = 0x80740000u;   /* lis r31,-32652 */
label_8022D100:;
    goto label_8022D2E0;   /* b 0x8022D2E0 */
label_8022D104:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)104);   /* lwz r3,104(r25) */
label_8022D108:;
    ppc_fp_available_inline(cpu, 0x8022D108);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[29], cpu->fpr[31], true);   /* fcmpo cr0, f29, f31 */
label_8022D10C:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_8022D110:;
    mem_write32(cpu, cpu->gpr[25] + (u32)(s32)104, cpu->gpr[0]);   /* stw r0,104(r25) */
label_8022D114:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8022D150;   /* 4, 0, 0x8022D150 */
label_8022D118:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8022D118);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[13] + (u32)(s32)-31456, (f32)cpu->fpr[29]);   /* stfs f29,-31456(r13) */
label_8022D11C:;
    ppc_fp_available_inline(cpu, 0x8022D11C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)72);   /* lfs f0,72(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8022D120:;
    ppc_fp_available_inline(cpu, 0x8022D120);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 0u, 29u);   /* fadds f0, f0, f29 */
label_8022D124:;
    ppc_fp_available_inline(cpu, 0x8022D124);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[25] + (u32)(s32)72, (f32)cpu->fpr[0]);   /* stfs f0,72(r25) */
label_8022D128:;
    ppc_fp_available_inline(cpu, 0x8022D128);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_8022D12C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8022D134;   /* 4, 0, 0x8022D134 */
label_8022D130:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[13] + (u32)(s32)-31452, cpu->gpr[23]);   /* stw r23,-31452(r13) */
label_8022D134:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8022D134);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)72);   /* lfs f1,72(r25) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8022D138:;
    ppc_fp_available_inline(cpu, 0x8022D138);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[31] + (u32)(s32)12144);   /* lfd f2,12144(r31) */
label_8022D13C:;
    cpu->lr = 0x8022D140u;   /* continuation of the call at 8022D13C */
    return 0x8068AEA8u;
label_8022D150:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8022D150);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 29u, 29u, 31u);   /* fsubs f29, f29, f31 */
label_8022D154:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)12);   /* lwz r26,12(r25) */
label_8022D158:;
    ppc_fp_available_inline(cpu, 0x8022D158);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f30,-31456(r13) */
    cpu->ps1[30] = cpu->fpr[30];   /* lfs writes the paired-single half too */
label_8022D15C:;
    goto label_8022D2D8;   /* b 0x8022D2D8 */
label_8022D160:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8022D160);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)220);   /* lfs f0,220(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8022D164:;
    ppc_fp_available_inline(cpu, 0x8022D164);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 30u, 0u);   /* fmuls f0, f30, f0 */
label_8022D168:;
    ppc_fp_available_inline(cpu, 0x8022D168);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[13] + (u32)(s32)-31456, (f32)cpu->fpr[0]);   /* stfs f0,-31456(r13) */
label_8022D16C:;
    cpu->gpr[3] = mem_read16(cpu, cpu->gpr[26] + (u32)(s32)24);   /* lhz r3,24(r26) */
label_8022D170:;
    cpu->gpr[0] = cpu->gpr[3] & 0x00000002u;   /* rlwinm r0,r3,0,30,30 */
label_8022D174:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_8022D178:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022D1A0;   /* 12, 2, 0x8022D1A0 */
label_8022D17C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[26] + (u32)(s32)27);   /* lbz r0,27(r26) */
label_8022D180:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8022D184:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8022D1A0;   /* 4, 2, 0x8022D1A0 */
label_8022D188:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] & 0x00000080u;   /* rlwinm r0,r3,0,24,24 */
label_8022D18C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(128u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 128 */
label_8022D190:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8022D1A8;   /* 4, 2, 0x8022D1A8 */
label_8022D194:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] & 0x00004000u;   /* rlwinm r0,r3,0,17,17 */
label_8022D198:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(16384u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 16384 */
label_8022D19C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022D1A8;   /* 12, 2, 0x8022D1A8 */
label_8022D1A0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)4);   /* lwz r26,4(r26) */
label_8022D1A4:;
    goto label_8022D2D8;   /* b 0x8022D2D8 */
label_8022D1A8:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[26] + 156u;   /* addi r6,r26,156 */
label_8022D1AC:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)192);   /* lwz r5,192(r26) */
label_8022D1B0:;
    ppc_fp_available_inline(cpu, 0x8022D1B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x8022D1B0u);   /* psq_l f1, 0(r6), 0, 0 */
label_8022D1B4:;
    cpu->gpr[3] = cpu->gpr[26] + 8u;   /* addi r3,r26,8 */
label_8022D1B8:;
    ppc_fp_available_inline(cpu, 0x8022D1B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)164);   /* lfs f2,164(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8022D1BC:;
    cpu->gpr[4] = cpu->gpr[26] + 60u;   /* addi r4,r26,60 */
label_8022D1C0:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)76);   /* lwz r7,76(r5) */
label_8022D1C4:;
    cpu->gpr[5] = cpu->gpr[21] + 4294935184u;   /* addi r5,r21,-32112 */
label_8022D1C8:;
    ppc_fp_available_inline(cpu, 0x8022D1C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)0, false, 0u, false, 0x8022D1C8u);   /* psq_st f1, 0(r29), 0, 0 */
label_8022D1CC:;
    ppc_fp_available_inline(cpu, 0x8022D1CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[2]);   /* stfs f2,28(r1) */
label_8022D1D0:;
    cpu->lr = 0x8022D1D4u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8022C9C8u;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_8022C9C8;   /* INLINED: the callee cannot return, so its code is in this region */
label_8022D2D8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 0 */
label_8022D2DC:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8022D160u;   /* loop yield: hand the head back */
        goto label_8022D160;
    }   /* 4, 2, 0x8022D160 */
label_8022D2E0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8022D2E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[29], cpu->fpr[28], true);   /* fcmpo cr0, f29, f28 */
label_8022D2E4:;
    if ((cpu->cr & 0x40000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8022D104u;   /* loop yield: hand the head back */
        goto label_8022D104;
    }   /* 12, 1, 0x8022D104 */
label_8022D2E8:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 96u;   /* addi r11,r1,96 */
label_8022D2EC:;
    ppc_fp_available_inline(cpu, 0x8022D2EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)168, false, 0u, false, 0x8022D2ECu);   /* psq_l f31, 168(r1), 0, 0 */
label_8022D2F0:;
    ppc_fp_available_inline(cpu, 0x8022D2F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)160);   /* lfd f31,160(r1) */
label_8022D2F4:;
    ppc_fp_available_inline(cpu, 0x8022D2F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)152, false, 0u, false, 0x8022D2F4u);   /* psq_l f30, 152(r1), 0, 0 */
label_8022D2F8:;
    ppc_fp_available_inline(cpu, 0x8022D2F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lfd f30,144(r1) */
label_8022D2FC:;
    ppc_fp_available_inline(cpu, 0x8022D2FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x8022D2FCu);   /* psq_l f29, 136(r1), 0, 0 */
label_8022D300:;
    ppc_fp_available_inline(cpu, 0x8022D300);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lfd f29,128(r1) */
label_8022D304:;
    ppc_fp_available_inline(cpu, 0x8022D304);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)120, false, 0u, false, 0x8022D304u);   /* psq_l f28, 120(r1), 0, 0 */
label_8022D308:;
    ppc_fp_available_inline(cpu, 0x8022D308);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfd f28,112(r1) */
label_8022D30C:;
    ppc_fp_available_inline(cpu, 0x8022D30C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x8022D30Cu);   /* psq_l f27, 104(r1), 0, 0 */
label_8022D310:;
    ppc_fp_available_inline(cpu, 0x8022D310);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfd f27,96(r1) */
label_8022D314:;
    cpu->lr = 0x8022D318u;   /* continuation of the call at 8022D314 */
    return 0x80695EE0u;
}

u32 tls_native_fn_8022D140(CPUState* cpu) {
    goto label_8022D140;   /* the region is a graph: enter at the row's pc */
label_8022C9C8:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-1328; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -1328(r1) */
label_8022C9CC:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8022C9D0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)1332, cpu->gpr[0]);   /* stw r0,1332(r1) */
label_8022C9D4:;
    cpu->gpr[11] = cpu->gpr[1] + 1296u;   /* addi r11,r1,1296 */
label_8022C9D8:;
    ppc_fp_available_inline(cpu, 0x8022C9D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1312, cpu->fpr[31]);   /* stfd f31,1312(r1) */
label_8022C9DC:;
    ppc_fp_available_inline(cpu, 0x8022C9DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)1320, false, 0u, false, 0x8022C9DCu);   /* psq_st f31, 1320(r1), 0, 0 */
label_8022C9E0:;
    ppc_fp_available_inline(cpu, 0x8022C9E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1296, cpu->fpr[30]);   /* stfd f30,1296(r1) */
label_8022C9E4:;
    ppc_fp_available_inline(cpu, 0x8022C9E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)1304, false, 0u, false, 0x8022C9E4u);   /* psq_st f30, 1304(r1), 0, 0 */
label_8022C9E8:;
    cpu->lr = 0x8022C9ECu;   /* continuation of the call at 8022C9E8 */
    return 0x80695EA4u;
label_8022D104:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)104);   /* lwz r3,104(r25) */
label_8022D108:;
    ppc_fp_available_inline(cpu, 0x8022D108);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[29], cpu->fpr[31], true);   /* fcmpo cr0, f29, f31 */
label_8022D10C:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_8022D110:;
    mem_write32(cpu, cpu->gpr[25] + (u32)(s32)104, cpu->gpr[0]);   /* stw r0,104(r25) */
label_8022D114:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8022D150;   /* 4, 0, 0x8022D150 */
label_8022D118:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8022D118);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[13] + (u32)(s32)-31456, (f32)cpu->fpr[29]);   /* stfs f29,-31456(r13) */
label_8022D11C:;
    ppc_fp_available_inline(cpu, 0x8022D11C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)72);   /* lfs f0,72(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8022D120:;
    ppc_fp_available_inline(cpu, 0x8022D120);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 0u, 29u);   /* fadds f0, f0, f29 */
label_8022D124:;
    ppc_fp_available_inline(cpu, 0x8022D124);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[25] + (u32)(s32)72, (f32)cpu->fpr[0]);   /* stfs f0,72(r25) */
label_8022D128:;
    ppc_fp_available_inline(cpu, 0x8022D128);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_8022D12C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8022D134;   /* 4, 0, 0x8022D134 */
label_8022D130:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[13] + (u32)(s32)-31452, cpu->gpr[23]);   /* stw r23,-31452(r13) */
label_8022D134:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8022D134);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)72);   /* lfs f1,72(r25) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8022D138:;
    ppc_fp_available_inline(cpu, 0x8022D138);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[31] + (u32)(s32)12144);   /* lfd f2,12144(r31) */
label_8022D13C:;
    cpu->lr = 0x8022D140u;   /* continuation of the call at 8022D13C */
    return 0x8068AEA8u;
label_8022D140:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8022D140);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 0u, 1u);   /* frsp f0, f1 */
label_8022D144:;
    ppc_fp_available_inline(cpu, 0x8022D144);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f29,-21712(r2) */
    cpu->ps1[29] = cpu->fpr[29];   /* lfs writes the paired-single half too */
label_8022D148:;
    ppc_fp_available_inline(cpu, 0x8022D148);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[25] + (u32)(s32)72, (f32)cpu->fpr[0]);   /* stfs f0,72(r25) */
label_8022D14C:;
    goto label_8022D154;   /* b 0x8022D154 */
label_8022D150:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8022D150);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 29u, 29u, 31u);   /* fsubs f29, f29, f31 */
label_8022D154:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)12);   /* lwz r26,12(r25) */
label_8022D158:;
    ppc_fp_available_inline(cpu, 0x8022D158);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f30,-31456(r13) */
    cpu->ps1[30] = cpu->fpr[30];   /* lfs writes the paired-single half too */
label_8022D15C:;
    goto label_8022D2D8;   /* b 0x8022D2D8 */
label_8022D160:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8022D160);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)220);   /* lfs f0,220(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8022D164:;
    ppc_fp_available_inline(cpu, 0x8022D164);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 30u, 0u);   /* fmuls f0, f30, f0 */
label_8022D168:;
    ppc_fp_available_inline(cpu, 0x8022D168);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[13] + (u32)(s32)-31456, (f32)cpu->fpr[0]);   /* stfs f0,-31456(r13) */
label_8022D16C:;
    cpu->gpr[3] = mem_read16(cpu, cpu->gpr[26] + (u32)(s32)24);   /* lhz r3,24(r26) */
label_8022D170:;
    cpu->gpr[0] = cpu->gpr[3] & 0x00000002u;   /* rlwinm r0,r3,0,30,30 */
label_8022D174:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_8022D178:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022D1A0;   /* 12, 2, 0x8022D1A0 */
label_8022D17C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[26] + (u32)(s32)27);   /* lbz r0,27(r26) */
label_8022D180:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8022D184:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8022D1A0;   /* 4, 2, 0x8022D1A0 */
label_8022D188:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] & 0x00000080u;   /* rlwinm r0,r3,0,24,24 */
label_8022D18C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(128u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 128 */
label_8022D190:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8022D1A8;   /* 4, 2, 0x8022D1A8 */
label_8022D194:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] & 0x00004000u;   /* rlwinm r0,r3,0,17,17 */
label_8022D198:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(16384u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 16384 */
label_8022D19C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022D1A8;   /* 12, 2, 0x8022D1A8 */
label_8022D1A0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)4);   /* lwz r26,4(r26) */
label_8022D1A4:;
    goto label_8022D2D8;   /* b 0x8022D2D8 */
label_8022D1A8:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[26] + 156u;   /* addi r6,r26,156 */
label_8022D1AC:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)192);   /* lwz r5,192(r26) */
label_8022D1B0:;
    ppc_fp_available_inline(cpu, 0x8022D1B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x8022D1B0u);   /* psq_l f1, 0(r6), 0, 0 */
label_8022D1B4:;
    cpu->gpr[3] = cpu->gpr[26] + 8u;   /* addi r3,r26,8 */
label_8022D1B8:;
    ppc_fp_available_inline(cpu, 0x8022D1B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)164);   /* lfs f2,164(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8022D1BC:;
    cpu->gpr[4] = cpu->gpr[26] + 60u;   /* addi r4,r26,60 */
label_8022D1C0:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)76);   /* lwz r7,76(r5) */
label_8022D1C4:;
    cpu->gpr[5] = cpu->gpr[21] + 4294935184u;   /* addi r5,r21,-32112 */
label_8022D1C8:;
    ppc_fp_available_inline(cpu, 0x8022D1C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)0, false, 0u, false, 0x8022D1C8u);   /* psq_st f1, 0(r29), 0, 0 */
label_8022D1CC:;
    ppc_fp_available_inline(cpu, 0x8022D1CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[2]);   /* stfs f2,28(r1) */
label_8022D1D0:;
    cpu->lr = 0x8022D1D4u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8022C9C8u;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_8022C9C8;   /* INLINED: the callee cannot return, so its code is in this region */
label_8022D2D8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 0 */
label_8022D2DC:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8022D160u;   /* loop yield: hand the head back */
        goto label_8022D160;
    }   /* 4, 2, 0x8022D160 */
label_8022D2E0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8022D2E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[29], cpu->fpr[28], true);   /* fcmpo cr0, f29, f28 */
label_8022D2E4:;
    if ((cpu->cr & 0x40000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8022D104u;   /* loop yield: hand the head back */
        goto label_8022D104;
    }   /* 12, 1, 0x8022D104 */
label_8022D2E8:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 96u;   /* addi r11,r1,96 */
label_8022D2EC:;
    ppc_fp_available_inline(cpu, 0x8022D2EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)168, false, 0u, false, 0x8022D2ECu);   /* psq_l f31, 168(r1), 0, 0 */
label_8022D2F0:;
    ppc_fp_available_inline(cpu, 0x8022D2F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)160);   /* lfd f31,160(r1) */
label_8022D2F4:;
    ppc_fp_available_inline(cpu, 0x8022D2F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)152, false, 0u, false, 0x8022D2F4u);   /* psq_l f30, 152(r1), 0, 0 */
label_8022D2F8:;
    ppc_fp_available_inline(cpu, 0x8022D2F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lfd f30,144(r1) */
label_8022D2FC:;
    ppc_fp_available_inline(cpu, 0x8022D2FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x8022D2FCu);   /* psq_l f29, 136(r1), 0, 0 */
label_8022D300:;
    ppc_fp_available_inline(cpu, 0x8022D300);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lfd f29,128(r1) */
label_8022D304:;
    ppc_fp_available_inline(cpu, 0x8022D304);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)120, false, 0u, false, 0x8022D304u);   /* psq_l f28, 120(r1), 0, 0 */
label_8022D308:;
    ppc_fp_available_inline(cpu, 0x8022D308);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfd f28,112(r1) */
label_8022D30C:;
    ppc_fp_available_inline(cpu, 0x8022D30C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x8022D30Cu);   /* psq_l f27, 104(r1), 0, 0 */
label_8022D310:;
    ppc_fp_available_inline(cpu, 0x8022D310);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfd f27,96(r1) */
label_8022D314:;
    cpu->lr = 0x8022D318u;   /* continuation of the call at 8022D314 */
    return 0x80695EE0u;
}

u32 tls_native_fn_8022D224(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)196);   /* lwz r4,196(r26) */
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[5] = cpu->gpr[21] + 4294935184u;   /* addi r5,r21,-32112 */
    cpu->lr = 0x8022D234u;
    return 0x80231754u;
}

u32 tls_native_fn_8022D234(CPUState* cpu) {
    goto label_8022D234;   /* the region is a graph: enter at the row's pc */
label_8022C9C8:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-1328; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -1328(r1) */
label_8022C9CC:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8022C9D0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)1332, cpu->gpr[0]);   /* stw r0,1332(r1) */
label_8022C9D4:;
    cpu->gpr[11] = cpu->gpr[1] + 1296u;   /* addi r11,r1,1296 */
label_8022C9D8:;
    ppc_fp_available_inline(cpu, 0x8022C9D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1312, cpu->fpr[31]);   /* stfd f31,1312(r1) */
label_8022C9DC:;
    ppc_fp_available_inline(cpu, 0x8022C9DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)1320, false, 0u, false, 0x8022C9DCu);   /* psq_st f31, 1320(r1), 0, 0 */
label_8022C9E0:;
    ppc_fp_available_inline(cpu, 0x8022C9E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)1296, cpu->fpr[30]);   /* stfd f30,1296(r1) */
label_8022C9E4:;
    ppc_fp_available_inline(cpu, 0x8022C9E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)1304, false, 0u, false, 0x8022C9E4u);   /* psq_st f30, 1304(r1), 0, 0 */
label_8022C9E8:;
    cpu->lr = 0x8022C9ECu;   /* continuation of the call at 8022C9E8 */
    return 0x80695EA4u;
label_8022D104:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)104);   /* lwz r3,104(r25) */
label_8022D108:;
    ppc_fp_available_inline(cpu, 0x8022D108);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[29], cpu->fpr[31], true);   /* fcmpo cr0, f29, f31 */
label_8022D10C:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_8022D110:;
    mem_write32(cpu, cpu->gpr[25] + (u32)(s32)104, cpu->gpr[0]);   /* stw r0,104(r25) */
label_8022D114:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8022D150;   /* 4, 0, 0x8022D150 */
label_8022D118:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8022D118);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[13] + (u32)(s32)-31456, (f32)cpu->fpr[29]);   /* stfs f29,-31456(r13) */
label_8022D11C:;
    ppc_fp_available_inline(cpu, 0x8022D11C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)72);   /* lfs f0,72(r25) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8022D120:;
    ppc_fp_available_inline(cpu, 0x8022D120);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 0u, 29u);   /* fadds f0, f0, f29 */
label_8022D124:;
    ppc_fp_available_inline(cpu, 0x8022D124);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[25] + (u32)(s32)72, (f32)cpu->fpr[0]);   /* stfs f0,72(r25) */
label_8022D128:;
    ppc_fp_available_inline(cpu, 0x8022D128);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[31], true);   /* fcmpo cr0, f0, f31 */
label_8022D12C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8022D134;   /* 4, 0, 0x8022D134 */
label_8022D130:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[13] + (u32)(s32)-31452, cpu->gpr[23]);   /* stw r23,-31452(r13) */
label_8022D134:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8022D134);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)72);   /* lfs f1,72(r25) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8022D138:;
    ppc_fp_available_inline(cpu, 0x8022D138);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[31] + (u32)(s32)12144);   /* lfd f2,12144(r31) */
label_8022D13C:;
    cpu->lr = 0x8022D140u;   /* continuation of the call at 8022D13C */
    return 0x8068AEA8u;
label_8022D150:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8022D150);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 29u, 29u, 31u);   /* fsubs f29, f29, f31 */
label_8022D154:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)12);   /* lwz r26,12(r25) */
label_8022D158:;
    ppc_fp_available_inline(cpu, 0x8022D158);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f30,-31456(r13) */
    cpu->ps1[30] = cpu->fpr[30];   /* lfs writes the paired-single half too */
label_8022D15C:;
    goto label_8022D2D8;   /* b 0x8022D2D8 */
label_8022D160:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8022D160);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)220);   /* lfs f0,220(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8022D164:;
    ppc_fp_available_inline(cpu, 0x8022D164);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 30u, 0u);   /* fmuls f0, f30, f0 */
label_8022D168:;
    ppc_fp_available_inline(cpu, 0x8022D168);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[13] + (u32)(s32)-31456, (f32)cpu->fpr[0]);   /* stfs f0,-31456(r13) */
label_8022D16C:;
    cpu->gpr[3] = mem_read16(cpu, cpu->gpr[26] + (u32)(s32)24);   /* lhz r3,24(r26) */
label_8022D170:;
    cpu->gpr[0] = cpu->gpr[3] & 0x00000002u;   /* rlwinm r0,r3,0,30,30 */
label_8022D174:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_8022D178:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022D1A0;   /* 12, 2, 0x8022D1A0 */
label_8022D17C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[26] + (u32)(s32)27);   /* lbz r0,27(r26) */
label_8022D180:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8022D184:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8022D1A0;   /* 4, 2, 0x8022D1A0 */
label_8022D188:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] & 0x00000080u;   /* rlwinm r0,r3,0,24,24 */
label_8022D18C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(128u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 128 */
label_8022D190:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8022D1A8;   /* 4, 2, 0x8022D1A8 */
label_8022D194:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] & 0x00004000u;   /* rlwinm r0,r3,0,17,17 */
label_8022D198:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(16384u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 16384 */
label_8022D19C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022D1A8;   /* 12, 2, 0x8022D1A8 */
label_8022D1A0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)4);   /* lwz r26,4(r26) */
label_8022D1A4:;
    goto label_8022D2D8;   /* b 0x8022D2D8 */
label_8022D1A8:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[26] + 156u;   /* addi r6,r26,156 */
label_8022D1AC:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)192);   /* lwz r5,192(r26) */
label_8022D1B0:;
    ppc_fp_available_inline(cpu, 0x8022D1B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x8022D1B0u);   /* psq_l f1, 0(r6), 0, 0 */
label_8022D1B4:;
    cpu->gpr[3] = cpu->gpr[26] + 8u;   /* addi r3,r26,8 */
label_8022D1B8:;
    ppc_fp_available_inline(cpu, 0x8022D1B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)164);   /* lfs f2,164(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8022D1BC:;
    cpu->gpr[4] = cpu->gpr[26] + 60u;   /* addi r4,r26,60 */
label_8022D1C0:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)76);   /* lwz r7,76(r5) */
label_8022D1C4:;
    cpu->gpr[5] = cpu->gpr[21] + 4294935184u;   /* addi r5,r21,-32112 */
label_8022D1C8:;
    ppc_fp_available_inline(cpu, 0x8022D1C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)0, false, 0u, false, 0x8022D1C8u);   /* psq_st f1, 0(r29), 0, 0 */
label_8022D1CC:;
    ppc_fp_available_inline(cpu, 0x8022D1CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[2]);   /* stfs f2,28(r1) */
label_8022D1D0:;
    cpu->lr = 0x8022D1D4u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8022C9C8u;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_8022C9C8;   /* INLINED: the callee cannot return, so its code is in this region */
label_8022D234:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[26] + (u32)(s32)26);   /* lbz r0,26(r26) */
label_8022D238:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)4);   /* lwz r4,4(r26) */
label_8022D23C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x0000007Fu;   /* rlwinm. r0,r0,0,25,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8022D240:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8022D260;   /* 4, 2, 0x8022D260 */
label_8022D244:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)196);   /* lwz r0,196(r26) */
label_8022D248:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8022D24C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8022D260;   /* 4, 2, 0x8022D260 */
label_8022D250:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 0 */
label_8022D254:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022D2D4;   /* 12, 2, 0x8022D2D4 */
label_8022D258:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write8(cpu, cpu->gpr[26] + (u32)(s32)27, (u8)cpu->gpr[30]);   /* stb r30,27(r26) */
label_8022D25C:;
    goto label_8022D2D4;   /* b 0x8022D2D4 */
label_8022D260:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8022D260);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)28);   /* lfs f7,28(r26) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_8022D264:;
    ppc_fp_available_inline(cpu, 0x8022D264);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-31456);   /* lfs f0,-31456(r13) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8022D268:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->gpr[22]);   /* stw r22,32(r1) */
label_8022D26C:;
    ppc_fp_available_inline(cpu, 0x8022D26C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 7u, 7u, 0u);   /* fadds f7, f7, f0 */
label_8022D270:;
    ppc_fp_available_inline(cpu, 0x8022D270);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)28, (f32)cpu->fpr[7]);   /* stfs f7,28(r26) */
label_8022D274:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)20);   /* lwz r3,20(r26) */
label_8022D278:;
    cpu->gpr[0] = cpu->gpr[3] ^ 0x80000000u;   /* xoris r0, r3, 0x8000 */
label_8022D27C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
label_8022D280:;
    ppc_fp_available_inline(cpu, 0x8022D280);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)32);   /* lfd f0,32(r1) */
label_8022D284:;
    ppc_fp_available_inline(cpu, 0x8022D284);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 0u, 27u);   /* fsubs f0, f0, f27 */
label_8022D288:;
    ppc_fp_available_inline(cpu, 0x8022D288);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[7], cpu->fpr[0], true);   /* fcmpo cr0, f7, f0 */
label_8022D28C:;
    { u32 a = (cpu->cr >> (31u - 1u)) & 1u;
      u32 b = (cpu->cr >> (31u - 2u)) & 1u;
      u32 mask = 0x20000000u;
      u32 value = (a | b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* cror 2, 1, 2 */
label_8022D290:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8022D2D4;   /* 4, 2, 0x8022D2D4 */
label_8022D294:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8022D298:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8022D2D4;   /* 12, 0, 0x8022D2D4 */
label_8022D29C:;
    cpu->downcount -= 14u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[26] + (u32)(s32)8, cpu->gpr[23]);   /* stw r23,8(r26) */
label_8022D2A0:;
    ppc_fp_available_inline(cpu, 0x8022D2A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[27] + (u32)(s32)8, false, 0u, false, 0x8022D2A0u);   /* psq_l f2, 8(r27), 0, 0 */
label_8022D2A4:;
    ppc_fp_available_inline(cpu, 0x8022D2A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[27] + (u32)(s32)16, false, 0u, false, 0x8022D2A4u);   /* psq_l f3, 16(r27), 0, 0 */
label_8022D2A8:;
    ppc_fp_available_inline(cpu, 0x8022D2A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[27] + (u32)(s32)24, false, 0u, false, 0x8022D2A8u);   /* psq_l f4, 24(r27), 0, 0 */
label_8022D2AC:;
    ppc_fp_available_inline(cpu, 0x8022D2AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[27] + (u32)(s32)32, false, 0u, false, 0x8022D2ACu);   /* psq_l f5, 32(r27), 0, 0 */
label_8022D2B0:;
    ppc_fp_available_inline(cpu, 0x8022D2B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[27] + (u32)(s32)40, false, 0u, false, 0x8022D2B0u);   /* psq_l f6, 40(r27), 0, 0 */
label_8022D2B4:;
    ppc_fp_available_inline(cpu, 0x8022D2B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[27] + (u32)(s32)0, false, 0u, false, 0x8022D2B4u);   /* psq_l f1, 0(r27), 0, 0 */
label_8022D2B8:;
    ppc_fp_available_inline(cpu, 0x8022D2B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)60, false, 0u, false, 0x8022D2B8u);   /* psq_st f1, 60(r26), 0, 0 */
label_8022D2BC:;
    ppc_fp_available_inline(cpu, 0x8022D2BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[26] + (u32)(s32)68, false, 0u, false, 0x8022D2BCu);   /* psq_st f2, 68(r26), 0, 0 */
label_8022D2C0:;
    ppc_fp_available_inline(cpu, 0x8022D2C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[26] + (u32)(s32)76, false, 0u, false, 0x8022D2C0u);   /* psq_st f3, 76(r26), 0, 0 */
label_8022D2C4:;
    ppc_fp_available_inline(cpu, 0x8022D2C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[26] + (u32)(s32)84, false, 0u, false, 0x8022D2C4u);   /* psq_st f4, 84(r26), 0, 0 */
label_8022D2C8:;
    ppc_fp_available_inline(cpu, 0x8022D2C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[26] + (u32)(s32)92, false, 0u, false, 0x8022D2C8u);   /* psq_st f5, 92(r26), 0, 0 */
label_8022D2CC:;
    ppc_fp_available_inline(cpu, 0x8022D2CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[26] + (u32)(s32)100, false, 0u, false, 0x8022D2CCu);   /* psq_st f6, 100(r26), 0, 0 */
label_8022D2D0:;
    mem_write32(cpu, cpu->gpr[26] + (u32)(s32)20, cpu->gpr[24]);   /* stw r24,20(r26) */
label_8022D2D4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[26] = cpu->gpr[4];   /* or r26, r4, r4 */
label_8022D2D8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 0 */
label_8022D2DC:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8022D160u;   /* loop yield: hand the head back */
        goto label_8022D160;
    }   /* 4, 2, 0x8022D160 */
label_8022D2E0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8022D2E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[29], cpu->fpr[28], true);   /* fcmpo cr0, f29, f28 */
label_8022D2E4:;
    if ((cpu->cr & 0x40000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8022D104u;   /* loop yield: hand the head back */
        goto label_8022D104;
    }   /* 12, 1, 0x8022D104 */
label_8022D2E8:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 96u;   /* addi r11,r1,96 */
label_8022D2EC:;
    ppc_fp_available_inline(cpu, 0x8022D2EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)168, false, 0u, false, 0x8022D2ECu);   /* psq_l f31, 168(r1), 0, 0 */
label_8022D2F0:;
    ppc_fp_available_inline(cpu, 0x8022D2F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)160);   /* lfd f31,160(r1) */
label_8022D2F4:;
    ppc_fp_available_inline(cpu, 0x8022D2F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)152, false, 0u, false, 0x8022D2F4u);   /* psq_l f30, 152(r1), 0, 0 */
label_8022D2F8:;
    ppc_fp_available_inline(cpu, 0x8022D2F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lfd f30,144(r1) */
label_8022D2FC:;
    ppc_fp_available_inline(cpu, 0x8022D2FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x8022D2FCu);   /* psq_l f29, 136(r1), 0, 0 */
label_8022D300:;
    ppc_fp_available_inline(cpu, 0x8022D300);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lfd f29,128(r1) */
label_8022D304:;
    ppc_fp_available_inline(cpu, 0x8022D304);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)120, false, 0u, false, 0x8022D304u);   /* psq_l f28, 120(r1), 0, 0 */
label_8022D308:;
    ppc_fp_available_inline(cpu, 0x8022D308);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfd f28,112(r1) */
label_8022D30C:;
    ppc_fp_available_inline(cpu, 0x8022D30C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x8022D30Cu);   /* psq_l f27, 104(r1), 0, 0 */
label_8022D310:;
    ppc_fp_available_inline(cpu, 0x8022D310);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfd f27,96(r1) */
label_8022D314:;
    cpu->lr = 0x8022D318u;   /* continuation of the call at 8022D314 */
    return 0x80695EE0u;
}

u32 tls_native_fn_8022D318(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)180);   /* lwz r0,180(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 176u;   /* addi r1,r1,176 */
    return cpu->lr;   /* blr */
}
