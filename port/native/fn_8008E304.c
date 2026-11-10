/* Port of fn_8008E304 (0x8008E304, game_marker.c) - 8 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8008E304  tls_native_fn_8008E304  pc  none  0x80695EAC	0x8008E388   # piece 0
// PORT-ROW: 0x8008E388  tls_native_fn_8008E388  pc  none   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x8008E5DC  tls_native_fn_8008E5DC  pc  none   # piece 2 (returns cpu->lr)
// PORT-ROW: 0x8008E6B0  tls_native_fn_8008E6B0  pc  none   # piece 3 (returns cpu->lr)
// PORT-ROW: 0x8008E700  tls_native_fn_8008E700  pc  none   # piece 4 (returns cpu->lr)
// PORT-ROW: 0x8008E740  tls_native_fn_8008E740  pc  none  dyn   # piece 5 (indirect exit: the body returns the target it computes)
// PORT-ROW: 0x8008E78C  tls_native_fn_8008E78C  pc  none  0x80695EF8	0x8008E808   # piece 6
// PORT-ROW: 0x8008E808  tls_native_fn_8008E808  pc  none  ret:548   # piece 7 (returns the caller's lr from r1+548 - 4 columns?)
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

u32 tls_native_fn_8008E304(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-544; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -544(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)548, cpu->gpr[0]);   /* stw r0,548(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 320u;   /* addi r11,r1,320 */
    ppc_fp_available_inline(cpu, 0x8008E314);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)528, cpu->fpr[31]);   /* stfd f31,528(r1) */
    ppc_fp_available_inline(cpu, 0x8008E318);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)536, false, 0u, false, 0x8008E318u);   /* psq_st f31, 536(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E31C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)512, cpu->fpr[30]);   /* stfd f30,512(r1) */
    ppc_fp_available_inline(cpu, 0x8008E320);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)520, false, 0u, false, 0x8008E320u);   /* psq_st f30, 520(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E324);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)496, cpu->fpr[29]);   /* stfd f29,496(r1) */
    ppc_fp_available_inline(cpu, 0x8008E328);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)504, false, 0u, false, 0x8008E328u);   /* psq_st f29, 504(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E32C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)480, cpu->fpr[28]);   /* stfd f28,480(r1) */
    ppc_fp_available_inline(cpu, 0x8008E330);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)488, false, 0u, false, 0x8008E330u);   /* psq_st f28, 488(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E334);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)464, cpu->fpr[27]);   /* stfd f27,464(r1) */
    ppc_fp_available_inline(cpu, 0x8008E338);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)472, false, 0u, false, 0x8008E338u);   /* psq_st f27, 472(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E33C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)448, cpu->fpr[26]);   /* stfd f26,448(r1) */
    ppc_fp_available_inline(cpu, 0x8008E340);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)456, false, 0u, false, 0x8008E340u);   /* psq_st f26, 456(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E344);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)432, cpu->fpr[25]);   /* stfd f25,432(r1) */
    ppc_fp_available_inline(cpu, 0x8008E348);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)440, false, 0u, false, 0x8008E348u);   /* psq_st f25, 440(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E34C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)416, cpu->fpr[24]);   /* stfd f24,416(r1) */
    ppc_fp_available_inline(cpu, 0x8008E350);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)424, false, 0u, false, 0x8008E350u);   /* psq_st f24, 424(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E354);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)400, cpu->fpr[23]);   /* stfd f23,400(r1) */
    ppc_fp_available_inline(cpu, 0x8008E358);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)408, false, 0u, false, 0x8008E358u);   /* psq_st f23, 408(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E35C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)384, cpu->fpr[22]);   /* stfd f22,384(r1) */
    ppc_fp_available_inline(cpu, 0x8008E360);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)392, false, 0u, false, 0x8008E360u);   /* psq_st f22, 392(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E364);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)368, cpu->fpr[21]);   /* stfd f21,368(r1) */
    ppc_fp_available_inline(cpu, 0x8008E368);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 21u, cpu->gpr[1] + (u32)(s32)376, false, 0u, false, 0x8008E368u);   /* psq_st f21, 376(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E36C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)352, cpu->fpr[20]);   /* stfd f20,352(r1) */
    ppc_fp_available_inline(cpu, 0x8008E370);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 20u, cpu->gpr[1] + (u32)(s32)360, false, 0u, false, 0x8008E370u);   /* psq_st f20, 360(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E374);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)336, cpu->fpr[19]);   /* stfd f19,336(r1) */
    ppc_fp_available_inline(cpu, 0x8008E378);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 19u, cpu->gpr[1] + (u32)(s32)344, false, 0u, false, 0x8008E378u);   /* psq_st f19, 344(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E37C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)320, cpu->fpr[18]);   /* stfd f18,320(r1) */
    ppc_fp_available_inline(cpu, 0x8008E380);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 18u, cpu->gpr[1] + (u32)(s32)328, false, 0u, false, 0x8008E380u);   /* psq_st f18, 328(r1), 0, 0 */
    cpu->lr = 0x8008E388u;
    return 0x80695EACu;
}

u32 tls_native_fn_8008E388(CPUState* cpu) {
    goto label_8008E388;   /* the region is a graph: enter at the row's pc */
label_8008E388:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)524);   /* lwz r5,524(r3) */
label_8008E38C:;
    cpu->gpr[29] = cpu->gpr[3];   /* or r29, r3, r3 */
label_8008E390:;
    cpu->gpr[30] = cpu->gpr[4];   /* or r30, r4, r4 */
label_8008E394:;
    { u32 value = cpu->gpr[5];
      cpu->gpr[0] = (u32)((s32)value >> 24u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 24u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r5, 24 */
label_8008E398:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 8 */
label_8008E39C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8008E790;   /* 4, 2, 0x8008E790 */
label_8008E3A0:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[5], 25) & 0xC0000000u;   /* rlwinm r0, r5, 25, 0, 1 */
label_8008E3A4:;
    { u32 value = cpu->gpr[0]; bool ca;
      if (31u == 0u) ca = false;
      else ca = (value & 0x80000000u) && ((value << (32u - 31u)) != 0);
      cpu->gpr[0] = (u32)((s32)value >> 31u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8008E3A8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8008E790;   /* 12, 2, 0x8008E790 */
label_8008E3AC:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)80);   /* lwz r31,80(r3) */
label_8008E3B0:;
    cpu->gpr[5] = cpu->gpr[1] + 248u;   /* addi r5,r1,248 */
label_8008E3B4:;
    ppc_fp_available_inline(cpu, 0x8008E3B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x8008E3B4u);   /* psq_l f1, 8(r3), 0, 0 */
label_8008E3B8:;
    cpu->gpr[27] = cpu->gpr[1] + 8u;   /* addi r27,r1,8 */
label_8008E3BC:;
    ppc_fp_available_inline(cpu, 0x8008E3BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x8008E3BCu);   /* psq_l f2, 16(r3), 0, 0 */
label_8008E3C0:;
    ppc_fp_available_inline(cpu, 0x8008E3C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x8008E3C0u);   /* psq_l f3, 24(r3), 0, 0 */
label_8008E3C4:;
    ppc_fp_available_inline(cpu, 0x8008E3C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x8008E3C4u);   /* psq_l f4, 32(r3), 0, 0 */
label_8008E3C8:;
    ppc_fp_available_inline(cpu, 0x8008E3C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x8008E3C8u);   /* psq_l f5, 40(r3), 0, 0 */
label_8008E3CC:;
    ppc_fp_available_inline(cpu, 0x8008E3CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)48, false, 0u, false, 0x8008E3CCu);   /* psq_l f6, 48(r3), 0, 0 */
label_8008E3D0:;
    ppc_fp_available_inline(cpu, 0x8008E3D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[5] + (u32)(s32)40, false, 0u, false, 0x8008E3D0u);   /* psq_st f6, 40(r5), 0, 0 */
label_8008E3D4:;
    ppc_fp_available_inline(cpu, 0x8008E3D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x8008E3D4u);   /* psq_st f1, 0(r5), 0, 0 */
label_8008E3D8:;
    ppc_fp_available_inline(cpu, 0x8008E3D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[5] + (u32)(s32)8, false, 0u, false, 0x8008E3D8u);   /* psq_st f2, 8(r5), 0, 0 */
label_8008E3DC:;
    ppc_fp_available_inline(cpu, 0x8008E3DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[5] + (u32)(s32)16, false, 0u, false, 0x8008E3DCu);   /* psq_st f3, 16(r5), 0, 0 */
label_8008E3E0:;
    ppc_fp_available_inline(cpu, 0x8008E3E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[5] + (u32)(s32)24, false, 0u, false, 0x8008E3E0u);   /* psq_st f4, 24(r5), 0, 0 */
label_8008E3E4:;
    ppc_fp_available_inline(cpu, 0x8008E3E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[5] + (u32)(s32)32, false, 0u, false, 0x8008E3E4u);   /* psq_st f5, 32(r5), 0, 0 */
label_8008E3E8:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)176);   /* lwz r8,176(r3) */
label_8008E3EC:;
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r8, 0 */
label_8008E3F0:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8008E5AC;   /* 12, 0, 0x8008E5AC */
label_8008E3F4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)180);   /* lwz r0,180(r3) */
label_8008E3F8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8008E3FC:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8008E570;   /* 12, 0, 0x8008E570 */
label_8008E400:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 48);   /* mulli r0, r0, 48 */
label_8008E404:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)60);   /* lwz r7,60(r3) */
label_8008E408:;
    ppc_fp_available_inline(cpu, 0x8008E408);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31128);   /* lfs f27,-31128(r2) */
    cpu->ps1[27] = cpu->fpr[27];   /* lfs writes the paired-single half too */
label_8008E40C:;
    cpu->gpr[4] = cpu->gpr[1] + 200u;   /* addi r4,r1,200 */
label_8008E410:;
    cpu->gpr[6] = cpu->gpr[7] + cpu->gpr[0];   /* add r6, r7, r0 */
label_8008E414:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[8] * 48);   /* mulli r0, r8, 48 */
label_8008E418:;
    ppc_fp_available_inline(cpu, 0x8008E418);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)44);   /* lfs f0,44(r6) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8008E41C:;
    ppc_fp_available_inline(cpu, 0x8008E41C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)40);   /* lfs f7,40(r6) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_8008E420:;
    ppc_fp_available_inline(cpu, 0x8008E420);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)36);   /* lfs f8,36(r6) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
label_8008E424:;
    cpu->gpr[7] = cpu->gpr[7] + cpu->gpr[0];   /* add r7, r7, r0 */
label_8008E428:;
    ppc_fp_available_inline(cpu, 0x8008E428);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)32);   /* lfs f9,32(r6) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
label_8008E42C:;
    ppc_fp_available_inline(cpu, 0x8008E42C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)44);   /* lfs f11,44(r7) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
label_8008E430:;
    ppc_fp_available_inline(cpu, 0x8008E430);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)40);   /* lfs f10,40(r7) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
label_8008E434:;
    ppc_fp_available_inline(cpu, 0x8008E434);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 0u, 11u, 0u);   /* fadds f0, f11, f0 */
label_8008E438:;
    ppc_fp_available_inline(cpu, 0x8008E438);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)36);   /* lfs f11,36(r7) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
label_8008E43C:;
    ppc_fp_available_inline(cpu, 0x8008E43C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 7u, 10u, 7u);   /* fadds f7, f10, f7 */
label_8008E440:;
    ppc_fp_available_inline(cpu, 0x8008E440);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)32);   /* lfs f10,32(r7) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
label_8008E444:;
    ppc_fp_available_inline(cpu, 0x8008E444);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 8u, 11u, 8u);   /* fadds f8, f11, f8 */
label_8008E448:;
    ppc_fp_available_inline(cpu, 0x8008E448);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)28);   /* lfs f11,28(r7) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
label_8008E44C:;
    ppc_fp_available_inline(cpu, 0x8008E44C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 9u, 10u, 9u);   /* fadds f9, f10, f9 */
label_8008E450:;
    ppc_fp_available_inline(cpu, 0x8008E450);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)28);   /* lfs f10,28(r6) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
label_8008E454:;
    ppc_fp_available_inline(cpu, 0x8008E454);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)24);   /* lfs f12,24(r7) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
label_8008E458:;
    ppc_fp_available_inline(cpu, 0x8008E458);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 31u, 0u, 27u);   /* fmuls f31, f0, f27 */
label_8008E45C:;
    ppc_fp_available_inline(cpu, 0x8008E45C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 10u, 11u, 10u);   /* fadds f10, f11, f10 */
label_8008E460:;
    ppc_fp_available_inline(cpu, 0x8008E460);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)24);   /* lfs f11,24(r6) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
label_8008E464:;
    ppc_fp_available_inline(cpu, 0x8008E464);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 11u, 12u, 11u);   /* fadds f11, f12, f11 */
label_8008E468:;
    ppc_fp_available_inline(cpu, 0x8008E468);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[13] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)20);   /* lfs f13,20(r7) */
    cpu->ps1[13] = cpu->fpr[13];   /* lfs writes the paired-single half too */
label_8008E46C:;
    ppc_fp_available_inline(cpu, 0x8008E46C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)20);   /* lfs f12,20(r6) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
label_8008E470:;
    ppc_fp_available_inline(cpu, 0x8008E470);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 30u, 7u, 27u);   /* fmuls f30, f7, f27 */
label_8008E474:;
    ppc_fp_available_inline(cpu, 0x8008E474);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[24] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)16);   /* lfs f24,16(r7) */
    cpu->ps1[24] = cpu->fpr[24];   /* lfs writes the paired-single half too */
label_8008E478:;
    ppc_fp_available_inline(cpu, 0x8008E478);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 29u, 8u, 27u);   /* fmuls f29, f8, f27 */
label_8008E47C:;
    ppc_fp_available_inline(cpu, 0x8008E47C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 12u, 13u, 12u);   /* fadds f12, f13, f12 */
label_8008E480:;
    ppc_fp_available_inline(cpu, 0x8008E480);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[13] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)16);   /* lfs f13,16(r6) */
    cpu->ps1[13] = cpu->fpr[13];   /* lfs writes the paired-single half too */
label_8008E484:;
    ppc_fp_available_inline(cpu, 0x8008E484);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)12);   /* lfs f25,12(r7) */
    cpu->ps1[25] = cpu->fpr[25];   /* lfs writes the paired-single half too */
label_8008E488:;
    ppc_fp_available_inline(cpu, 0x8008E488);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 20u, 11u, 27u);   /* fmuls f20, f11, f27 */
label_8008E48C:;
    ppc_fp_available_inline(cpu, 0x8008E48C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 13u, 24u, 13u);   /* fadds f13, f24, f13 */
label_8008E490:;
    ppc_fp_available_inline(cpu, 0x8008E490);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[24] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)12);   /* lfs f24,12(r6) */
    cpu->ps1[24] = cpu->fpr[24];   /* lfs writes the paired-single half too */
label_8008E494:;
    ppc_fp_available_inline(cpu, 0x8008E494);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 23u, 25u, 24u);   /* fadds f23, f25, f24 */
label_8008E498:;
    ppc_fp_available_inline(cpu, 0x8008E498);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)8);   /* lfs f26,8(r7) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8008E49C:;
    ppc_fp_available_inline(cpu, 0x8008E49C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)8);   /* lfs f25,8(r6) */
    cpu->ps1[25] = cpu->fpr[25];   /* lfs writes the paired-single half too */
label_8008E4A0:;
    ppc_fp_available_inline(cpu, 0x8008E4A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 19u, 12u, 27u);   /* fmuls f19, f12, f27 */
label_8008E4A4:;
    ppc_fp_available_inline(cpu, 0x8008E4A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[24] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)4);   /* lfs f24,4(r7) */
    cpu->ps1[24] = cpu->fpr[24];   /* lfs writes the paired-single half too */
label_8008E4A8:;
    ppc_fp_available_inline(cpu, 0x8008E4A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 28u, 9u, 27u);   /* fmuls f28, f9, f27 */
label_8008E4AC:;
    ppc_fp_available_inline(cpu, 0x8008E4AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 22u, 26u, 25u);   /* fadds f22, f26, f25 */
label_8008E4B0:;
    ppc_fp_available_inline(cpu, 0x8008E4B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)4);   /* lfs f26,4(r6) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8008E4B4:;
    ppc_fp_available_inline(cpu, 0x8008E4B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)220, (f32)cpu->fpr[19]);   /* stfs f19,220(r1) */
label_8008E4B8:;
    ppc_fp_available_inline(cpu, 0x8008E4B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 19u, 13u, 27u);   /* fmuls f19, f13, f27 */
label_8008E4BC:;
    ppc_fp_available_inline(cpu, 0x8008E4BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 24u, 24u, 26u);   /* fadds f24, f24, f26 */
label_8008E4C0:;
    ppc_fp_available_inline(cpu, 0x8008E4C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)0);   /* lfs f25,0(r7) */
    cpu->ps1[25] = cpu->fpr[25];   /* lfs writes the paired-single half too */
label_8008E4C4:;
    ppc_fp_available_inline(cpu, 0x8008E4C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)0);   /* lfs f26,0(r6) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
label_8008E4C8:;
    ppc_fp_available_inline(cpu, 0x8008E4C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 21u, 10u, 27u);   /* fmuls f21, f10, f27 */
label_8008E4CC:;
    ppc_fp_available_inline(cpu, 0x8008E4CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)224, (f32)cpu->fpr[20]);   /* stfs f20,224(r1) */
label_8008E4D0:;
    ppc_fp_available_inline(cpu, 0x8008E4D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 20u, 22u, 27u);   /* fmuls f20, f22, f27 */
label_8008E4D4:;
    ppc_fp_available_inline(cpu, 0x8008E4D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 25u, 25u, 26u);   /* fadds f25, f25, f26 */
label_8008E4D8:;
    ppc_fp_available_inline(cpu, 0x8008E4D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)216, (f32)cpu->fpr[19]);   /* stfs f19,216(r1) */
label_8008E4DC:;
    ppc_fp_available_inline(cpu, 0x8008E4DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 26u, 23u, 27u);   /* fmuls f26, f23, f27 */
label_8008E4E0:;
    ppc_fp_available_inline(cpu, 0x8008E4E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 18u, 24u, 27u);   /* fmuls f18, f24, f27 */
label_8008E4E4:;
    ppc_fp_available_inline(cpu, 0x8008E4E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 19u, 25u, 27u);   /* fmuls f19, f25, f27 */
label_8008E4E8:;
    ppc_fp_available_inline(cpu, 0x8008E4E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)228, (f32)cpu->fpr[21]);   /* stfs f21,228(r1) */
label_8008E4EC:;
    ppc_fp_available_inline(cpu, 0x8008E4EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x8008E4ECu);   /* psq_l f3, 16(r4), 0, 0 */
label_8008E4F0:;
    ppc_fp_available_inline(cpu, 0x8008E4F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x8008E4F0u);   /* psq_l f4, 24(r4), 0, 0 */
label_8008E4F4:;
    ppc_fp_available_inline(cpu, 0x8008E4F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)200, (f32)cpu->fpr[19]);   /* stfs f19,200(r1) */
label_8008E4F8:;
    ppc_fp_available_inline(cpu, 0x8008E4F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)204, (f32)cpu->fpr[18]);   /* stfs f18,204(r1) */
label_8008E4FC:;
    ppc_fp_available_inline(cpu, 0x8008E4FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x8008E4FCu);   /* psq_l f1, 0(r4), 0, 0 */
label_8008E500:;
    ppc_fp_available_inline(cpu, 0x8008E500);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)208, (f32)cpu->fpr[20]);   /* stfs f20,208(r1) */
label_8008E504:;
    ppc_fp_available_inline(cpu, 0x8008E504);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)212, (f32)cpu->fpr[26]);   /* stfs f26,212(r1) */
label_8008E508:;
    ppc_fp_available_inline(cpu, 0x8008E508);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x8008E508u);   /* psq_l f2, 8(r4), 0, 0 */
label_8008E50C:;
    ppc_fp_available_inline(cpu, 0x8008E50C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)232, (f32)cpu->fpr[28]);   /* stfs f28,232(r1) */
label_8008E510:;
    ppc_fp_available_inline(cpu, 0x8008E510);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)236, (f32)cpu->fpr[29]);   /* stfs f29,236(r1) */
label_8008E514:;
    ppc_fp_available_inline(cpu, 0x8008E514);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x8008E514u);   /* psq_l f5, 32(r4), 0, 0 */
label_8008E518:;
    ppc_fp_available_inline(cpu, 0x8008E518);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)240, (f32)cpu->fpr[30]);   /* stfs f30,240(r1) */
label_8008E51C:;
    ppc_fp_available_inline(cpu, 0x8008E51C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)244, (f32)cpu->fpr[31]);   /* stfs f31,244(r1) */
label_8008E520:;
    ppc_fp_available_inline(cpu, 0x8008E520);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x8008E520u);   /* psq_l f6, 40(r4), 0, 0 */
label_8008E524:;
    ppc_fp_available_inline(cpu, 0x8008E524);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)152, (f32)cpu->fpr[25]);   /* stfs f25,152(r1) */
label_8008E528:;
    ppc_fp_available_inline(cpu, 0x8008E528);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)156, (f32)cpu->fpr[24]);   /* stfs f24,156(r1) */
label_8008E52C:;
    ppc_fp_available_inline(cpu, 0x8008E52C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)160, (f32)cpu->fpr[22]);   /* stfs f22,160(r1) */
label_8008E530:;
    ppc_fp_available_inline(cpu, 0x8008E530);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)164, (f32)cpu->fpr[23]);   /* stfs f23,164(r1) */
label_8008E534:;
    ppc_fp_available_inline(cpu, 0x8008E534);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)168, (f32)cpu->fpr[13]);   /* stfs f13,168(r1) */
label_8008E538:;
    ppc_fp_available_inline(cpu, 0x8008E538);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)172, (f32)cpu->fpr[12]);   /* stfs f12,172(r1) */
label_8008E53C:;
    ppc_fp_available_inline(cpu, 0x8008E53C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)176, (f32)cpu->fpr[11]);   /* stfs f11,176(r1) */
label_8008E540:;
    ppc_fp_available_inline(cpu, 0x8008E540);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)180, (f32)cpu->fpr[10]);   /* stfs f10,180(r1) */
label_8008E544:;
    ppc_fp_available_inline(cpu, 0x8008E544);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)184, (f32)cpu->fpr[9]);   /* stfs f9,184(r1) */
label_8008E548:;
    ppc_fp_available_inline(cpu, 0x8008E548);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)188, (f32)cpu->fpr[8]);   /* stfs f8,188(r1) */
label_8008E54C:;
    ppc_fp_available_inline(cpu, 0x8008E54C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)192, (f32)cpu->fpr[7]);   /* stfs f7,192(r1) */
label_8008E550:;
    ppc_fp_available_inline(cpu, 0x8008E550);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)196, (f32)cpu->fpr[0]);   /* stfs f0,196(r1) */
label_8008E554:;
    ppc_fp_available_inline(cpu, 0x8008E554);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x8008E554u);   /* psq_st f1, 0(r5), 0, 0 */
label_8008E558:;
    ppc_fp_available_inline(cpu, 0x8008E558);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[5] + (u32)(s32)8, false, 0u, false, 0x8008E558u);   /* psq_st f2, 8(r5), 0, 0 */
label_8008E55C:;
    ppc_fp_available_inline(cpu, 0x8008E55C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[5] + (u32)(s32)16, false, 0u, false, 0x8008E55Cu);   /* psq_st f3, 16(r5), 0, 0 */
label_8008E560:;
    ppc_fp_available_inline(cpu, 0x8008E560);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[5] + (u32)(s32)24, false, 0u, false, 0x8008E560u);   /* psq_st f4, 24(r5), 0, 0 */
label_8008E564:;
    ppc_fp_available_inline(cpu, 0x8008E564);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[5] + (u32)(s32)32, false, 0u, false, 0x8008E564u);   /* psq_st f5, 32(r5), 0, 0 */
label_8008E568:;
    ppc_fp_available_inline(cpu, 0x8008E568);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[5] + (u32)(s32)40, false, 0u, false, 0x8008E568u);   /* psq_st f6, 40(r5), 0, 0 */
label_8008E56C:;
    goto label_8008E5AC;   /* b 0x8008E5AC */
label_8008E570:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[8] * 48);   /* mulli r0, r8, 48 */
label_8008E574:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)60);   /* lwz r4,60(r3) */
label_8008E578:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
label_8008E57C:;
    ppc_fp_available_inline(cpu, 0x8008E57C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x8008E57Cu);   /* psq_l f1, 0(r4), 0, 0 */
label_8008E580:;
    ppc_fp_available_inline(cpu, 0x8008E580);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x8008E580u);   /* psq_l f2, 8(r4), 0, 0 */
label_8008E584:;
    ppc_fp_available_inline(cpu, 0x8008E584);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x8008E584u);   /* psq_l f3, 16(r4), 0, 0 */
label_8008E588:;
    ppc_fp_available_inline(cpu, 0x8008E588);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x8008E588u);   /* psq_l f4, 24(r4), 0, 0 */
label_8008E58C:;
    ppc_fp_available_inline(cpu, 0x8008E58C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x8008E58Cu);   /* psq_l f5, 32(r4), 0, 0 */
label_8008E590:;
    ppc_fp_available_inline(cpu, 0x8008E590);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x8008E590u);   /* psq_l f6, 40(r4), 0, 0 */
label_8008E594:;
    ppc_fp_available_inline(cpu, 0x8008E594);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[5] + (u32)(s32)40, false, 0u, false, 0x8008E594u);   /* psq_st f6, 40(r5), 0, 0 */
label_8008E598:;
    ppc_fp_available_inline(cpu, 0x8008E598);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x8008E598u);   /* psq_st f1, 0(r5), 0, 0 */
label_8008E59C:;
    ppc_fp_available_inline(cpu, 0x8008E59C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[5] + (u32)(s32)8, false, 0u, false, 0x8008E59Cu);   /* psq_st f2, 8(r5), 0, 0 */
label_8008E5A0:;
    ppc_fp_available_inline(cpu, 0x8008E5A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[5] + (u32)(s32)16, false, 0u, false, 0x8008E5A0u);   /* psq_st f3, 16(r5), 0, 0 */
label_8008E5A4:;
    ppc_fp_available_inline(cpu, 0x8008E5A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[5] + (u32)(s32)24, false, 0u, false, 0x8008E5A4u);   /* psq_st f4, 24(r5), 0, 0 */
label_8008E5A8:;
    ppc_fp_available_inline(cpu, 0x8008E5A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[5] + (u32)(s32)32, false, 0u, false, 0x8008E5A8u);   /* psq_st f5, 32(r5), 0, 0 */
label_8008E5AC:;
    ppc_fp_available_inline(cpu, 0x8008E5AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)84);   /* lfs f7,84(r3) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_8008E5B0:;
    cpu->gpr[28] = cpu->gpr[1] + 24u;   /* addi r28,r1,24 */
label_8008E5B4:;
    ppc_fp_available_inline(cpu, 0x8008E5B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)172);   /* lfs f0,172(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8008E5B8:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_8008E5BC:;
    ppc_fp_available_inline(cpu, 0x8008E5BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)156, false, 0u, false, 0x8008E5BCu);   /* psq_l f1, 156(r29), 0, 0 */
label_8008E5C0:;
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
label_8008E5C4:;
    ppc_fp_available_inline(cpu, 0x8008E5C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)164);   /* lfs f2,164(r29) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8008E5C8:;
    ppc_fp_available_inline(cpu, 0x8008E5C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 24u, 7u, 0u);   /* fmuls f24, f7, f0 */
label_8008E5CC:;
    ppc_fp_available_inline(cpu, 0x8008E5CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[2]);   /* stfs f2,32(r1) */
label_8008E5D0:;
    cpu->gpr[3] = cpu->gpr[1] + 248u;   /* addi r3,r1,248 */
label_8008E5D4:;
    ppc_fp_available_inline(cpu, 0x8008E5D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x8008E5D4u);   /* psq_st f1, 0(r28), 0, 0 */
label_8008E5D8:;
    cpu->lr = 0x8008E5DCu;   /* continuation of the call at 8008E5D8 */
    return 0x805F93C0u;
label_8008E790:;
    cpu->gpr[11] = cpu->gpr[1] + 320u;   /* addi r11,r1,320 */
label_8008E794:;
    ppc_fp_available_inline(cpu, 0x8008E794);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)536, false, 0u, false, 0x8008E794u);   /* psq_l f31, 536(r1), 0, 0 */
label_8008E798:;
    ppc_fp_available_inline(cpu, 0x8008E798);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)528);   /* lfd f31,528(r1) */
label_8008E79C:;
    ppc_fp_available_inline(cpu, 0x8008E79C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)520, false, 0u, false, 0x8008E79Cu);   /* psq_l f30, 520(r1), 0, 0 */
label_8008E7A0:;
    ppc_fp_available_inline(cpu, 0x8008E7A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)512);   /* lfd f30,512(r1) */
label_8008E7A4:;
    ppc_fp_available_inline(cpu, 0x8008E7A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)504, false, 0u, false, 0x8008E7A4u);   /* psq_l f29, 504(r1), 0, 0 */
label_8008E7A8:;
    ppc_fp_available_inline(cpu, 0x8008E7A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)496);   /* lfd f29,496(r1) */
label_8008E7AC:;
    ppc_fp_available_inline(cpu, 0x8008E7AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)488, false, 0u, false, 0x8008E7ACu);   /* psq_l f28, 488(r1), 0, 0 */
label_8008E7B0:;
    ppc_fp_available_inline(cpu, 0x8008E7B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)480);   /* lfd f28,480(r1) */
label_8008E7B4:;
    ppc_fp_available_inline(cpu, 0x8008E7B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)472, false, 0u, false, 0x8008E7B4u);   /* psq_l f27, 472(r1), 0, 0 */
label_8008E7B8:;
    ppc_fp_available_inline(cpu, 0x8008E7B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)464);   /* lfd f27,464(r1) */
label_8008E7BC:;
    ppc_fp_available_inline(cpu, 0x8008E7BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)456, false, 0u, false, 0x8008E7BCu);   /* psq_l f26, 456(r1), 0, 0 */
label_8008E7C0:;
    ppc_fp_available_inline(cpu, 0x8008E7C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)448);   /* lfd f26,448(r1) */
label_8008E7C4:;
    ppc_fp_available_inline(cpu, 0x8008E7C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)440, false, 0u, false, 0x8008E7C4u);   /* psq_l f25, 440(r1), 0, 0 */
label_8008E7C8:;
    ppc_fp_available_inline(cpu, 0x8008E7C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)432);   /* lfd f25,432(r1) */
label_8008E7CC:;
    ppc_fp_available_inline(cpu, 0x8008E7CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)424, false, 0u, false, 0x8008E7CCu);   /* psq_l f24, 424(r1), 0, 0 */
label_8008E7D0:;
    ppc_fp_available_inline(cpu, 0x8008E7D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[24] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)416);   /* lfd f24,416(r1) */
label_8008E7D4:;
    ppc_fp_available_inline(cpu, 0x8008E7D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)408, false, 0u, false, 0x8008E7D4u);   /* psq_l f23, 408(r1), 0, 0 */
label_8008E7D8:;
    ppc_fp_available_inline(cpu, 0x8008E7D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[23] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)400);   /* lfd f23,400(r1) */
label_8008E7DC:;
    ppc_fp_available_inline(cpu, 0x8008E7DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)392, false, 0u, false, 0x8008E7DCu);   /* psq_l f22, 392(r1), 0, 0 */
label_8008E7E0:;
    ppc_fp_available_inline(cpu, 0x8008E7E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[22] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)384);   /* lfd f22,384(r1) */
label_8008E7E4:;
    ppc_fp_available_inline(cpu, 0x8008E7E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 21u, cpu->gpr[1] + (u32)(s32)376, false, 0u, false, 0x8008E7E4u);   /* psq_l f21, 376(r1), 0, 0 */
label_8008E7E8:;
    ppc_fp_available_inline(cpu, 0x8008E7E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[21] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)368);   /* lfd f21,368(r1) */
label_8008E7EC:;
    ppc_fp_available_inline(cpu, 0x8008E7EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 20u, cpu->gpr[1] + (u32)(s32)360, false, 0u, false, 0x8008E7ECu);   /* psq_l f20, 360(r1), 0, 0 */
label_8008E7F0:;
    ppc_fp_available_inline(cpu, 0x8008E7F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[20] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)352);   /* lfd f20,352(r1) */
label_8008E7F4:;
    ppc_fp_available_inline(cpu, 0x8008E7F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 19u, cpu->gpr[1] + (u32)(s32)344, false, 0u, false, 0x8008E7F4u);   /* psq_l f19, 344(r1), 0, 0 */
label_8008E7F8:;
    ppc_fp_available_inline(cpu, 0x8008E7F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[19] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)336);   /* lfd f19,336(r1) */
label_8008E7FC:;
    ppc_fp_available_inline(cpu, 0x8008E7FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 18u, cpu->gpr[1] + (u32)(s32)328, false, 0u, false, 0x8008E7FCu);   /* psq_l f18, 328(r1), 0, 0 */
label_8008E800:;
    ppc_fp_available_inline(cpu, 0x8008E800);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[18] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)320);   /* lfd f18,320(r1) */
label_8008E804:;
    cpu->lr = 0x8008E808u;   /* continuation of the call at 8008E804 */
    return 0x80695EF8u;
}

u32 tls_native_fn_8008E5DC(CPUState* cpu) {
    goto label_8008E5DC;   /* the region is a graph: enter at the row's pc */
label_8008E5DC:;
    ppc_fp_available_inline(cpu, 0x8008E5DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)168);   /* lfs f0,168(r29) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8008E5E0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)760);   /* lwz r0,760(r30) */
label_8008E5E4:;
    ppc_fp_available_inline(cpu, 0x8008E5E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 24u);   /* fmuls f0, f0, f24 */
label_8008E5E8:;
    ppc_fp_available_inline(cpu, 0x8008E5E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x8008E5E8u);   /* psq_l f1, 0(r28), 0, 0 */
label_8008E5EC:;
    ppc_fp_available_inline(cpu, 0x8008E5EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)32);   /* lfs f2,32(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8008E5F0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 3 */
label_8008E5F4:;
    ppc_fp_available_inline(cpu, 0x8008E5F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[27] + (u32)(s32)0, false, 0u, false, 0x8008E5F4u);   /* psq_st f1, 0(r27), 0, 0 */
label_8008E5F8:;
    ppc_fp_available_inline(cpu, 0x8008E5F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[2]);   /* stfs f2,16(r1) */
label_8008E5FC:;
    ppc_fp_available_inline(cpu, 0x8008E5FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)20, (f32)cpu->fpr[0]);   /* stfs f0,20(r1) */
label_8008E600:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8008E60C;   /* 12, 2, 0x8008E60C */
label_8008E604:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_8008E608:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8008E63C;   /* 4, 2, 0x8008E63C */
label_8008E60C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_8008E610:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)524);   /* lwz r0,524(r29) */
label_8008E614:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)376);   /* lwz r4,376(r3) */
label_8008E618:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 8) & 0xFF800000u;   /* rlwinm r0, r0, 8, 0, 8 */
label_8008E61C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)80);   /* lwz r3,80(r29) */
label_8008E620:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[5] = (u32)((s32)value >> 24u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 24u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r5, r0, 24 */
label_8008E624:;
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[4];   /* add r0, r3, r4 */
label_8008E628:;
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)80, cpu->gpr[0]);   /* stw r0,80(r29) */
label_8008E62C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r5 */
label_8008E630:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8008E63C;   /* 12, 0, 0x8008E63C */
label_8008E634:;
    cpu->gpr[0] = cpu->gpr[5] + 4294967295u;   /* addi r0,r5,-1 */
label_8008E638:;
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)80, cpu->gpr[0]);   /* stw r0,80(r29) */
label_8008E63C:;
    ppc_fp_available_inline(cpu, 0x8008E63C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)348, false, 0u, false, 0x8008E63Cu);   /* psq_l f1, 348(r30), 0, 0 */
label_8008E640:;
    cpu->gpr[3] = cpu->gpr[1] + 56u;   /* addi r3,r1,56 */
label_8008E644:;
    ppc_fp_available_inline(cpu, 0x8008E644);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[30] + (u32)(s32)356, false, 0u, false, 0x8008E644u);   /* psq_l f2, 356(r30), 0, 0 */
label_8008E648:;
    ppc_fp_available_inline(cpu, 0x8008E648);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[30] + (u32)(s32)364, false, 0u, false, 0x8008E648u);   /* psq_l f3, 364(r30), 0, 0 */
label_8008E64C:;
    ppc_fp_available_inline(cpu, 0x8008E64C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[30] + (u32)(s32)372, false, 0u, false, 0x8008E64Cu);   /* psq_l f4, 372(r30), 0, 0 */
label_8008E650:;
    ppc_fp_available_inline(cpu, 0x8008E650);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[30] + (u32)(s32)380, false, 0u, false, 0x8008E650u);   /* psq_l f5, 380(r30), 0, 0 */
label_8008E654:;
    ppc_fp_available_inline(cpu, 0x8008E654);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[30] + (u32)(s32)388, false, 0u, false, 0x8008E654u);   /* psq_l f6, 388(r30), 0, 0 */
label_8008E658:;
    ppc_fp_available_inline(cpu, 0x8008E658);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x8008E658u);   /* psq_st f6, 40(r3), 0, 0 */
label_8008E65C:;
    ppc_fp_available_inline(cpu, 0x8008E65C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8008E65Cu);   /* psq_st f1, 0(r3), 0, 0 */
label_8008E660:;
    ppc_fp_available_inline(cpu, 0x8008E660);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x8008E660u);   /* psq_st f2, 8(r3), 0, 0 */
label_8008E664:;
    ppc_fp_available_inline(cpu, 0x8008E664);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x8008E664u);   /* psq_st f3, 16(r3), 0, 0 */
label_8008E668:;
    ppc_fp_available_inline(cpu, 0x8008E668);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x8008E668u);   /* psq_st f4, 24(r3), 0, 0 */
label_8008E66C:;
    ppc_fp_available_inline(cpu, 0x8008E66C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x8008E66Cu);   /* psq_st f5, 32(r3), 0, 0 */
label_8008E670:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)4);   /* lwz r0,4(r29) */
label_8008E674:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000400u;   /* rlwinm r0,r0,0,21,21 */
label_8008E678:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1024u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0400 */
label_8008E67C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8008E6E8;   /* 4, 2, 0x8008E6E8 */
label_8008E680:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)760);   /* lwz r0,760(r30) */
label_8008E684:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_8008E688:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8008E6E8;   /* 4, 2, 0x8008E6E8 */
label_8008E68C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)476);   /* lwz r3,476(r29) */
label_8008E690:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8008E694:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8008E6A0;   /* 4, 2, 0x8008E6A0 */
label_8008E698:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_8008E69C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)764);   /* lwz r3,764(r3) */
label_8008E6A0:;
    cpu->gpr[4] = cpu->gpr[3] + 292u;   /* addi r4,r3,292 */
label_8008E6A4:;
    cpu->gpr[3] = cpu->gpr[1] + 56u;   /* addi r3,r1,56 */
label_8008E6A8:;
    cpu->gpr[5] = cpu->gpr[1] + 104u;   /* addi r5,r1,104 */
label_8008E6AC:;
    cpu->lr = 0x8008E6B0u;   /* continuation of the call at 8008E6AC */
    return 0x805F89F0u;
label_8008E6E8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)760);   /* lwz r0,760(r30) */
label_8008E6EC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(10u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 10 */
label_8008E6F0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8008E700;   /* 12, 2, 0x8008E700 */
label_8008E6F4:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_8008E6F8:;
    cpu->gpr[4] = cpu->gpr[1] + 56u;   /* addi r4,r1,56 */
label_8008E6FC:;
    cpu->lr = 0x8008E700u;   /* continuation of the call at 8008E6FC */
    return 0x80091A90u;
label_8008E700:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_8008E704:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_8008E708:;
    cpu->lr = 0x8008E70Cu;   /* the chunk's bl */
    goto label_8008E818;   /* INLINED: the callee cannot return, so its code is in this region */
label_8008E818:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-704; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -704(r1) */
label_8008E81C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8008E820:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)708, cpu->gpr[0]);   /* stw r0,708(r1) */
label_8008E824:;
    cpu->gpr[11] = cpu->gpr[1] + 464u;   /* addi r11,r1,464 */
label_8008E828:;
    ppc_fp_available_inline(cpu, 0x8008E828);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)688, cpu->fpr[31]);   /* stfd f31,688(r1) */
label_8008E82C:;
    ppc_fp_available_inline(cpu, 0x8008E82C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)696, false, 0u, false, 0x8008E82Cu);   /* psq_st f31, 696(r1), 0, 0 */
label_8008E830:;
    ppc_fp_available_inline(cpu, 0x8008E830);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)672, cpu->fpr[30]);   /* stfd f30,672(r1) */
label_8008E834:;
    ppc_fp_available_inline(cpu, 0x8008E834);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)680, false, 0u, false, 0x8008E834u);   /* psq_st f30, 680(r1), 0, 0 */
label_8008E838:;
    ppc_fp_available_inline(cpu, 0x8008E838);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)656, cpu->fpr[29]);   /* stfd f29,656(r1) */
label_8008E83C:;
    ppc_fp_available_inline(cpu, 0x8008E83C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)664, false, 0u, false, 0x8008E83Cu);   /* psq_st f29, 664(r1), 0, 0 */
label_8008E840:;
    ppc_fp_available_inline(cpu, 0x8008E840);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)640, cpu->fpr[28]);   /* stfd f28,640(r1) */
label_8008E844:;
    ppc_fp_available_inline(cpu, 0x8008E844);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)648, false, 0u, false, 0x8008E844u);   /* psq_st f28, 648(r1), 0, 0 */
label_8008E848:;
    ppc_fp_available_inline(cpu, 0x8008E848);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)624, cpu->fpr[27]);   /* stfd f27,624(r1) */
label_8008E84C:;
    ppc_fp_available_inline(cpu, 0x8008E84C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)632, false, 0u, false, 0x8008E84Cu);   /* psq_st f27, 632(r1), 0, 0 */
label_8008E850:;
    ppc_fp_available_inline(cpu, 0x8008E850);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)608, cpu->fpr[26]);   /* stfd f26,608(r1) */
label_8008E854:;
    ppc_fp_available_inline(cpu, 0x8008E854);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)616, false, 0u, false, 0x8008E854u);   /* psq_st f26, 616(r1), 0, 0 */
label_8008E858:;
    ppc_fp_available_inline(cpu, 0x8008E858);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)592, cpu->fpr[25]);   /* stfd f25,592(r1) */
label_8008E85C:;
    ppc_fp_available_inline(cpu, 0x8008E85C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)600, false, 0u, false, 0x8008E85Cu);   /* psq_st f25, 600(r1), 0, 0 */
label_8008E860:;
    ppc_fp_available_inline(cpu, 0x8008E860);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)576, cpu->fpr[24]);   /* stfd f24,576(r1) */
label_8008E864:;
    ppc_fp_available_inline(cpu, 0x8008E864);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)584, false, 0u, false, 0x8008E864u);   /* psq_st f24, 584(r1), 0, 0 */
label_8008E868:;
    ppc_fp_available_inline(cpu, 0x8008E868);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)560, cpu->fpr[23]);   /* stfd f23,560(r1) */
label_8008E86C:;
    ppc_fp_available_inline(cpu, 0x8008E86C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)568, false, 0u, false, 0x8008E86Cu);   /* psq_st f23, 568(r1), 0, 0 */
label_8008E870:;
    ppc_fp_available_inline(cpu, 0x8008E870);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)544, cpu->fpr[22]);   /* stfd f22,544(r1) */
label_8008E874:;
    ppc_fp_available_inline(cpu, 0x8008E874);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)552, false, 0u, false, 0x8008E874u);   /* psq_st f22, 552(r1), 0, 0 */
label_8008E878:;
    ppc_fp_available_inline(cpu, 0x8008E878);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)528, cpu->fpr[21]);   /* stfd f21,528(r1) */
label_8008E87C:;
    ppc_fp_available_inline(cpu, 0x8008E87C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 21u, cpu->gpr[1] + (u32)(s32)536, false, 0u, false, 0x8008E87Cu);   /* psq_st f21, 536(r1), 0, 0 */
label_8008E880:;
    ppc_fp_available_inline(cpu, 0x8008E880);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)512, cpu->fpr[20]);   /* stfd f20,512(r1) */
label_8008E884:;
    ppc_fp_available_inline(cpu, 0x8008E884);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 20u, cpu->gpr[1] + (u32)(s32)520, false, 0u, false, 0x8008E884u);   /* psq_st f20, 520(r1), 0, 0 */
label_8008E888:;
    ppc_fp_available_inline(cpu, 0x8008E888);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)496, cpu->fpr[19]);   /* stfd f19,496(r1) */
label_8008E88C:;
    ppc_fp_available_inline(cpu, 0x8008E88C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 19u, cpu->gpr[1] + (u32)(s32)504, false, 0u, false, 0x8008E88Cu);   /* psq_st f19, 504(r1), 0, 0 */
label_8008E890:;
    ppc_fp_available_inline(cpu, 0x8008E890);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)480, cpu->fpr[18]);   /* stfd f18,480(r1) */
label_8008E894:;
    ppc_fp_available_inline(cpu, 0x8008E894);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 18u, cpu->gpr[1] + (u32)(s32)488, false, 0u, false, 0x8008E894u);   /* psq_st f18, 488(r1), 0, 0 */
label_8008E898:;
    ppc_fp_available_inline(cpu, 0x8008E898);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)464, cpu->fpr[17]);   /* stfd f17,464(r1) */
label_8008E89C:;
    ppc_fp_available_inline(cpu, 0x8008E89C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 17u, cpu->gpr[1] + (u32)(s32)472, false, 0u, false, 0x8008E89Cu);   /* psq_st f17, 472(r1), 0, 0 */
label_8008E8A0:;
    cpu->lr = 0x8008E8A4u;   /* continuation of the call at 8008E8A0 */
    return 0x80695EA0u;
}

u32 tls_native_fn_8008E6B0(CPUState* cpu) {
    goto label_8008E6B0;   /* the region is a graph: enter at the row's pc */
label_8008E6B0:;
    cpu->gpr[3] = cpu->gpr[1] + 104u;   /* addi r3,r1,104 */
label_8008E6B4:;
    cpu->gpr[4] = cpu->gpr[1] + 56u;   /* addi r4,r1,56 */
label_8008E6B8:;
    ppc_fp_available_inline(cpu, 0x8008E6B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8008E6B8u);   /* psq_l f1, 0(r3), 0, 0 */
label_8008E6BC:;
    ppc_fp_available_inline(cpu, 0x8008E6BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x8008E6BCu);   /* psq_l f2, 8(r3), 0, 0 */
label_8008E6C0:;
    ppc_fp_available_inline(cpu, 0x8008E6C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x8008E6C0u);   /* psq_l f3, 16(r3), 0, 0 */
label_8008E6C4:;
    ppc_fp_available_inline(cpu, 0x8008E6C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x8008E6C4u);   /* psq_l f4, 24(r3), 0, 0 */
label_8008E6C8:;
    ppc_fp_available_inline(cpu, 0x8008E6C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x8008E6C8u);   /* psq_l f5, 32(r3), 0, 0 */
label_8008E6CC:;
    ppc_fp_available_inline(cpu, 0x8008E6CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x8008E6CCu);   /* psq_l f6, 40(r3), 0, 0 */
label_8008E6D0:;
    ppc_fp_available_inline(cpu, 0x8008E6D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x8008E6D0u);   /* psq_st f1, 0(r4), 0, 0 */
label_8008E6D4:;
    ppc_fp_available_inline(cpu, 0x8008E6D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x8008E6D4u);   /* psq_st f2, 8(r4), 0, 0 */
label_8008E6D8:;
    ppc_fp_available_inline(cpu, 0x8008E6D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x8008E6D8u);   /* psq_st f3, 16(r4), 0, 0 */
label_8008E6DC:;
    ppc_fp_available_inline(cpu, 0x8008E6DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x8008E6DCu);   /* psq_st f4, 24(r4), 0, 0 */
label_8008E6E0:;
    ppc_fp_available_inline(cpu, 0x8008E6E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x8008E6E0u);   /* psq_st f5, 32(r4), 0, 0 */
label_8008E6E4:;
    ppc_fp_available_inline(cpu, 0x8008E6E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x8008E6E4u);   /* psq_st f6, 40(r4), 0, 0 */
label_8008E6E8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)760);   /* lwz r0,760(r30) */
label_8008E6EC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(10u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 10 */
label_8008E6F0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8008E700;   /* 12, 2, 0x8008E700 */
label_8008E6F4:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_8008E6F8:;
    cpu->gpr[4] = cpu->gpr[1] + 56u;   /* addi r4,r1,56 */
label_8008E6FC:;
    cpu->lr = 0x8008E700u;   /* continuation of the call at 8008E6FC */
    return 0x80091A90u;
label_8008E700:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_8008E704:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_8008E708:;
    cpu->lr = 0x8008E70Cu;   /* the chunk's bl */
    goto label_8008E818;   /* INLINED: the callee cannot return, so its code is in this region */
label_8008E818:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-704; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -704(r1) */
label_8008E81C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8008E820:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)708, cpu->gpr[0]);   /* stw r0,708(r1) */
label_8008E824:;
    cpu->gpr[11] = cpu->gpr[1] + 464u;   /* addi r11,r1,464 */
label_8008E828:;
    ppc_fp_available_inline(cpu, 0x8008E828);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)688, cpu->fpr[31]);   /* stfd f31,688(r1) */
label_8008E82C:;
    ppc_fp_available_inline(cpu, 0x8008E82C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)696, false, 0u, false, 0x8008E82Cu);   /* psq_st f31, 696(r1), 0, 0 */
label_8008E830:;
    ppc_fp_available_inline(cpu, 0x8008E830);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)672, cpu->fpr[30]);   /* stfd f30,672(r1) */
label_8008E834:;
    ppc_fp_available_inline(cpu, 0x8008E834);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)680, false, 0u, false, 0x8008E834u);   /* psq_st f30, 680(r1), 0, 0 */
label_8008E838:;
    ppc_fp_available_inline(cpu, 0x8008E838);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)656, cpu->fpr[29]);   /* stfd f29,656(r1) */
label_8008E83C:;
    ppc_fp_available_inline(cpu, 0x8008E83C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)664, false, 0u, false, 0x8008E83Cu);   /* psq_st f29, 664(r1), 0, 0 */
label_8008E840:;
    ppc_fp_available_inline(cpu, 0x8008E840);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)640, cpu->fpr[28]);   /* stfd f28,640(r1) */
label_8008E844:;
    ppc_fp_available_inline(cpu, 0x8008E844);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)648, false, 0u, false, 0x8008E844u);   /* psq_st f28, 648(r1), 0, 0 */
label_8008E848:;
    ppc_fp_available_inline(cpu, 0x8008E848);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)624, cpu->fpr[27]);   /* stfd f27,624(r1) */
label_8008E84C:;
    ppc_fp_available_inline(cpu, 0x8008E84C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)632, false, 0u, false, 0x8008E84Cu);   /* psq_st f27, 632(r1), 0, 0 */
label_8008E850:;
    ppc_fp_available_inline(cpu, 0x8008E850);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)608, cpu->fpr[26]);   /* stfd f26,608(r1) */
label_8008E854:;
    ppc_fp_available_inline(cpu, 0x8008E854);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)616, false, 0u, false, 0x8008E854u);   /* psq_st f26, 616(r1), 0, 0 */
label_8008E858:;
    ppc_fp_available_inline(cpu, 0x8008E858);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)592, cpu->fpr[25]);   /* stfd f25,592(r1) */
label_8008E85C:;
    ppc_fp_available_inline(cpu, 0x8008E85C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)600, false, 0u, false, 0x8008E85Cu);   /* psq_st f25, 600(r1), 0, 0 */
label_8008E860:;
    ppc_fp_available_inline(cpu, 0x8008E860);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)576, cpu->fpr[24]);   /* stfd f24,576(r1) */
label_8008E864:;
    ppc_fp_available_inline(cpu, 0x8008E864);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)584, false, 0u, false, 0x8008E864u);   /* psq_st f24, 584(r1), 0, 0 */
label_8008E868:;
    ppc_fp_available_inline(cpu, 0x8008E868);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)560, cpu->fpr[23]);   /* stfd f23,560(r1) */
label_8008E86C:;
    ppc_fp_available_inline(cpu, 0x8008E86C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)568, false, 0u, false, 0x8008E86Cu);   /* psq_st f23, 568(r1), 0, 0 */
label_8008E870:;
    ppc_fp_available_inline(cpu, 0x8008E870);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)544, cpu->fpr[22]);   /* stfd f22,544(r1) */
label_8008E874:;
    ppc_fp_available_inline(cpu, 0x8008E874);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)552, false, 0u, false, 0x8008E874u);   /* psq_st f22, 552(r1), 0, 0 */
label_8008E878:;
    ppc_fp_available_inline(cpu, 0x8008E878);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)528, cpu->fpr[21]);   /* stfd f21,528(r1) */
label_8008E87C:;
    ppc_fp_available_inline(cpu, 0x8008E87C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 21u, cpu->gpr[1] + (u32)(s32)536, false, 0u, false, 0x8008E87Cu);   /* psq_st f21, 536(r1), 0, 0 */
label_8008E880:;
    ppc_fp_available_inline(cpu, 0x8008E880);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)512, cpu->fpr[20]);   /* stfd f20,512(r1) */
label_8008E884:;
    ppc_fp_available_inline(cpu, 0x8008E884);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 20u, cpu->gpr[1] + (u32)(s32)520, false, 0u, false, 0x8008E884u);   /* psq_st f20, 520(r1), 0, 0 */
label_8008E888:;
    ppc_fp_available_inline(cpu, 0x8008E888);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)496, cpu->fpr[19]);   /* stfd f19,496(r1) */
label_8008E88C:;
    ppc_fp_available_inline(cpu, 0x8008E88C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 19u, cpu->gpr[1] + (u32)(s32)504, false, 0u, false, 0x8008E88Cu);   /* psq_st f19, 504(r1), 0, 0 */
label_8008E890:;
    ppc_fp_available_inline(cpu, 0x8008E890);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)480, cpu->fpr[18]);   /* stfd f18,480(r1) */
label_8008E894:;
    ppc_fp_available_inline(cpu, 0x8008E894);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 18u, cpu->gpr[1] + (u32)(s32)488, false, 0u, false, 0x8008E894u);   /* psq_st f18, 488(r1), 0, 0 */
label_8008E898:;
    ppc_fp_available_inline(cpu, 0x8008E898);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)464, cpu->fpr[17]);   /* stfd f17,464(r1) */
label_8008E89C:;
    ppc_fp_available_inline(cpu, 0x8008E89C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 17u, cpu->gpr[1] + (u32)(s32)472, false, 0u, false, 0x8008E89Cu);   /* psq_st f17, 472(r1), 0, 0 */
label_8008E8A0:;
    cpu->lr = 0x8008E8A4u;   /* continuation of the call at 8008E8A0 */
    return 0x80695EA0u;
}

u32 tls_native_fn_8008E700(CPUState* cpu) {
    goto label_8008E700;   /* the region is a graph: enter at the row's pc */
label_8008E700:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_8008E704:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_8008E708:;
    cpu->lr = 0x8008E70Cu;   /* the chunk's bl */
    goto label_8008E818;   /* INLINED: the callee cannot return, so its code is in this region */
label_8008E818:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-704; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -704(r1) */
label_8008E81C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8008E820:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)708, cpu->gpr[0]);   /* stw r0,708(r1) */
label_8008E824:;
    cpu->gpr[11] = cpu->gpr[1] + 464u;   /* addi r11,r1,464 */
label_8008E828:;
    ppc_fp_available_inline(cpu, 0x8008E828);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)688, cpu->fpr[31]);   /* stfd f31,688(r1) */
label_8008E82C:;
    ppc_fp_available_inline(cpu, 0x8008E82C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)696, false, 0u, false, 0x8008E82Cu);   /* psq_st f31, 696(r1), 0, 0 */
label_8008E830:;
    ppc_fp_available_inline(cpu, 0x8008E830);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)672, cpu->fpr[30]);   /* stfd f30,672(r1) */
label_8008E834:;
    ppc_fp_available_inline(cpu, 0x8008E834);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)680, false, 0u, false, 0x8008E834u);   /* psq_st f30, 680(r1), 0, 0 */
label_8008E838:;
    ppc_fp_available_inline(cpu, 0x8008E838);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)656, cpu->fpr[29]);   /* stfd f29,656(r1) */
label_8008E83C:;
    ppc_fp_available_inline(cpu, 0x8008E83C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)664, false, 0u, false, 0x8008E83Cu);   /* psq_st f29, 664(r1), 0, 0 */
label_8008E840:;
    ppc_fp_available_inline(cpu, 0x8008E840);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)640, cpu->fpr[28]);   /* stfd f28,640(r1) */
label_8008E844:;
    ppc_fp_available_inline(cpu, 0x8008E844);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)648, false, 0u, false, 0x8008E844u);   /* psq_st f28, 648(r1), 0, 0 */
label_8008E848:;
    ppc_fp_available_inline(cpu, 0x8008E848);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)624, cpu->fpr[27]);   /* stfd f27,624(r1) */
label_8008E84C:;
    ppc_fp_available_inline(cpu, 0x8008E84C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)632, false, 0u, false, 0x8008E84Cu);   /* psq_st f27, 632(r1), 0, 0 */
label_8008E850:;
    ppc_fp_available_inline(cpu, 0x8008E850);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)608, cpu->fpr[26]);   /* stfd f26,608(r1) */
label_8008E854:;
    ppc_fp_available_inline(cpu, 0x8008E854);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)616, false, 0u, false, 0x8008E854u);   /* psq_st f26, 616(r1), 0, 0 */
label_8008E858:;
    ppc_fp_available_inline(cpu, 0x8008E858);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)592, cpu->fpr[25]);   /* stfd f25,592(r1) */
label_8008E85C:;
    ppc_fp_available_inline(cpu, 0x8008E85C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)600, false, 0u, false, 0x8008E85Cu);   /* psq_st f25, 600(r1), 0, 0 */
label_8008E860:;
    ppc_fp_available_inline(cpu, 0x8008E860);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)576, cpu->fpr[24]);   /* stfd f24,576(r1) */
label_8008E864:;
    ppc_fp_available_inline(cpu, 0x8008E864);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)584, false, 0u, false, 0x8008E864u);   /* psq_st f24, 584(r1), 0, 0 */
label_8008E868:;
    ppc_fp_available_inline(cpu, 0x8008E868);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)560, cpu->fpr[23]);   /* stfd f23,560(r1) */
label_8008E86C:;
    ppc_fp_available_inline(cpu, 0x8008E86C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)568, false, 0u, false, 0x8008E86Cu);   /* psq_st f23, 568(r1), 0, 0 */
label_8008E870:;
    ppc_fp_available_inline(cpu, 0x8008E870);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)544, cpu->fpr[22]);   /* stfd f22,544(r1) */
label_8008E874:;
    ppc_fp_available_inline(cpu, 0x8008E874);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)552, false, 0u, false, 0x8008E874u);   /* psq_st f22, 552(r1), 0, 0 */
label_8008E878:;
    ppc_fp_available_inline(cpu, 0x8008E878);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)528, cpu->fpr[21]);   /* stfd f21,528(r1) */
label_8008E87C:;
    ppc_fp_available_inline(cpu, 0x8008E87C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 21u, cpu->gpr[1] + (u32)(s32)536, false, 0u, false, 0x8008E87Cu);   /* psq_st f21, 536(r1), 0, 0 */
label_8008E880:;
    ppc_fp_available_inline(cpu, 0x8008E880);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)512, cpu->fpr[20]);   /* stfd f20,512(r1) */
label_8008E884:;
    ppc_fp_available_inline(cpu, 0x8008E884);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 20u, cpu->gpr[1] + (u32)(s32)520, false, 0u, false, 0x8008E884u);   /* psq_st f20, 520(r1), 0, 0 */
label_8008E888:;
    ppc_fp_available_inline(cpu, 0x8008E888);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)496, cpu->fpr[19]);   /* stfd f19,496(r1) */
label_8008E88C:;
    ppc_fp_available_inline(cpu, 0x8008E88C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 19u, cpu->gpr[1] + (u32)(s32)504, false, 0u, false, 0x8008E88Cu);   /* psq_st f19, 504(r1), 0, 0 */
label_8008E890:;
    ppc_fp_available_inline(cpu, 0x8008E890);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)480, cpu->fpr[18]);   /* stfd f18,480(r1) */
label_8008E894:;
    ppc_fp_available_inline(cpu, 0x8008E894);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 18u, cpu->gpr[1] + (u32)(s32)488, false, 0u, false, 0x8008E894u);   /* psq_st f18, 488(r1), 0, 0 */
label_8008E898:;
    ppc_fp_available_inline(cpu, 0x8008E898);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)464, cpu->fpr[17]);   /* stfd f17,464(r1) */
label_8008E89C:;
    ppc_fp_available_inline(cpu, 0x8008E89C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 17u, cpu->gpr[1] + (u32)(s32)472, false, 0u, false, 0x8008E89Cu);   /* psq_st f17, 472(r1), 0, 0 */
label_8008E8A0:;
    cpu->lr = 0x8008E8A4u;   /* continuation of the call at 8008E8A0 */
    return 0x80695EA0u;
}

u32 tls_native_fn_8008E740(CPUState* cpu) {
    goto label_8008E740;   /* the region is a graph: enter at the row's pc */
label_8008E740:;
    { u64 tls_res = (u64)cpu->gpr[1] + (u64)(u32)(s32)36u;
      cpu->gpr[3] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r3, r1, 36 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[3]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8008E744:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8008E77C;   /* 12, 2, 0x8008E77C */
label_8008E748:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r4,36(r1) */
label_8008E74C:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_8008E750:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8008E77C;   /* 12, 2, 0x8008E77C */
label_8008E754:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r12,0(r4) */
label_8008E758:;
    { s32 val_a = (s32)(cpu->gpr[12]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r12, 0 */
label_8008E75C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8008E774;   /* 12, 2, 0x8008E774 */
label_8008E760:;
    cpu->gpr[3] = cpu->gpr[3] + 4u;   /* addi r3,r3,4 */
label_8008E764:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_8008E768:;
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
label_8008E76C:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_8008E770:;
    cpu->lr = 0x8008E774u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_8008E774:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8008E778:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
label_8008E77C:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_8008E780:;
    cpu->gpr[5] = cpu->gpr[27];   /* or r5, r27, r27 */
label_8008E784:;
    cpu->gpr[4] = cpu->gpr[30] + 348u;   /* addi r4,r30,348 */
label_8008E788:;
    cpu->lr = 0x8008E78Cu;   /* continuation of the call at 8008E788 */
    return 0x80091684u;
}

u32 tls_native_fn_8008E78C(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)80, cpu->gpr[31]);   /* stw r31,80(r29) */
    cpu->gpr[11] = cpu->gpr[1] + 320u;   /* addi r11,r1,320 */
    ppc_fp_available_inline(cpu, 0x8008E794);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)536, false, 0u, false, 0x8008E794u);   /* psq_l f31, 536(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E798);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)528);   /* lfd f31,528(r1) */
    ppc_fp_available_inline(cpu, 0x8008E79C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)520, false, 0u, false, 0x8008E79Cu);   /* psq_l f30, 520(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E7A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)512);   /* lfd f30,512(r1) */
    ppc_fp_available_inline(cpu, 0x8008E7A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)504, false, 0u, false, 0x8008E7A4u);   /* psq_l f29, 504(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E7A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)496);   /* lfd f29,496(r1) */
    ppc_fp_available_inline(cpu, 0x8008E7AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)488, false, 0u, false, 0x8008E7ACu);   /* psq_l f28, 488(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E7B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)480);   /* lfd f28,480(r1) */
    ppc_fp_available_inline(cpu, 0x8008E7B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)472, false, 0u, false, 0x8008E7B4u);   /* psq_l f27, 472(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E7B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)464);   /* lfd f27,464(r1) */
    ppc_fp_available_inline(cpu, 0x8008E7BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)456, false, 0u, false, 0x8008E7BCu);   /* psq_l f26, 456(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E7C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)448);   /* lfd f26,448(r1) */
    ppc_fp_available_inline(cpu, 0x8008E7C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)440, false, 0u, false, 0x8008E7C4u);   /* psq_l f25, 440(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E7C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)432);   /* lfd f25,432(r1) */
    ppc_fp_available_inline(cpu, 0x8008E7CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)424, false, 0u, false, 0x8008E7CCu);   /* psq_l f24, 424(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E7D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[24] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)416);   /* lfd f24,416(r1) */
    ppc_fp_available_inline(cpu, 0x8008E7D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)408, false, 0u, false, 0x8008E7D4u);   /* psq_l f23, 408(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E7D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[23] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)400);   /* lfd f23,400(r1) */
    ppc_fp_available_inline(cpu, 0x8008E7DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)392, false, 0u, false, 0x8008E7DCu);   /* psq_l f22, 392(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E7E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[22] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)384);   /* lfd f22,384(r1) */
    ppc_fp_available_inline(cpu, 0x8008E7E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 21u, cpu->gpr[1] + (u32)(s32)376, false, 0u, false, 0x8008E7E4u);   /* psq_l f21, 376(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E7E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[21] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)368);   /* lfd f21,368(r1) */
    ppc_fp_available_inline(cpu, 0x8008E7EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 20u, cpu->gpr[1] + (u32)(s32)360, false, 0u, false, 0x8008E7ECu);   /* psq_l f20, 360(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E7F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[20] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)352);   /* lfd f20,352(r1) */
    ppc_fp_available_inline(cpu, 0x8008E7F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 19u, cpu->gpr[1] + (u32)(s32)344, false, 0u, false, 0x8008E7F4u);   /* psq_l f19, 344(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E7F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[19] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)336);   /* lfd f19,336(r1) */
    ppc_fp_available_inline(cpu, 0x8008E7FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 18u, cpu->gpr[1] + (u32)(s32)328, false, 0u, false, 0x8008E7FCu);   /* psq_l f18, 328(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E800);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[18] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)320);   /* lfd f18,320(r1) */
    cpu->lr = 0x8008E808u;
    return 0x80695EF8u;
}

u32 tls_native_fn_8008E808(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)548);   /* lwz r0,548(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 544u;   /* addi r1,r1,544 */
    return cpu->lr;   /* blr */
}
