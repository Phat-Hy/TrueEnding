/* Port of fn_8008E818 (0x8008E818, game_reticle.c) - 10 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8008E818  tls_native_fn_8008E818  pc  none  0x80695EA0	0x8008E8A4   # piece 0
// PORT-ROW: 0x8008E8A4  tls_native_fn_8008E8A4  pc  none   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x8008EC7C  tls_native_fn_8008EC7C  pc  none   # piece 2 (returns cpu->lr)
// PORT-ROW: 0x8008ED14  tls_native_fn_8008ED14  pc  none   # piece 3 (returns cpu->lr)
// PORT-ROW: 0x8008ED70  tls_native_fn_8008ED70  pc  none  0x804761CC	0x8008ED7C   # piece 4
// PORT-ROW: 0x8008ED7C  tls_native_fn_8008ED7C  pc  none   # piece 5 (returns cpu->lr)
// PORT-ROW: 0x8008EE20  tls_native_fn_8008EE20  pc  none   # piece 6 (returns cpu->lr)
// PORT-ROW: 0x8008EE34  tls_native_fn_8008EE34  pc  none  0x8009B93C	0x8008EE3C   # piece 7
// PORT-ROW: 0x8008EE3C  tls_native_fn_8008EE3C  pc  none  0x80695EEC	0x8008EEBC   # piece 8
// PORT-ROW: 0x8008EEBC  tls_native_fn_8008EEBC  pc  none  ret:708   # piece 9 (returns the caller's lr from r1+708 - 4 columns?)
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

u32 tls_native_fn_8008E818(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-704; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -704(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)708, cpu->gpr[0]);   /* stw r0,708(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 464u;   /* addi r11,r1,464 */
    ppc_fp_available_inline(cpu, 0x8008E828);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)688, cpu->fpr[31]);   /* stfd f31,688(r1) */
    ppc_fp_available_inline(cpu, 0x8008E82C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)696, false, 0u, false, 0x8008E82Cu);   /* psq_st f31, 696(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E830);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)672, cpu->fpr[30]);   /* stfd f30,672(r1) */
    ppc_fp_available_inline(cpu, 0x8008E834);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)680, false, 0u, false, 0x8008E834u);   /* psq_st f30, 680(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E838);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)656, cpu->fpr[29]);   /* stfd f29,656(r1) */
    ppc_fp_available_inline(cpu, 0x8008E83C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)664, false, 0u, false, 0x8008E83Cu);   /* psq_st f29, 664(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E840);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)640, cpu->fpr[28]);   /* stfd f28,640(r1) */
    ppc_fp_available_inline(cpu, 0x8008E844);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)648, false, 0u, false, 0x8008E844u);   /* psq_st f28, 648(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E848);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)624, cpu->fpr[27]);   /* stfd f27,624(r1) */
    ppc_fp_available_inline(cpu, 0x8008E84C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)632, false, 0u, false, 0x8008E84Cu);   /* psq_st f27, 632(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E850);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)608, cpu->fpr[26]);   /* stfd f26,608(r1) */
    ppc_fp_available_inline(cpu, 0x8008E854);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)616, false, 0u, false, 0x8008E854u);   /* psq_st f26, 616(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E858);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)592, cpu->fpr[25]);   /* stfd f25,592(r1) */
    ppc_fp_available_inline(cpu, 0x8008E85C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)600, false, 0u, false, 0x8008E85Cu);   /* psq_st f25, 600(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E860);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)576, cpu->fpr[24]);   /* stfd f24,576(r1) */
    ppc_fp_available_inline(cpu, 0x8008E864);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)584, false, 0u, false, 0x8008E864u);   /* psq_st f24, 584(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E868);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)560, cpu->fpr[23]);   /* stfd f23,560(r1) */
    ppc_fp_available_inline(cpu, 0x8008E86C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)568, false, 0u, false, 0x8008E86Cu);   /* psq_st f23, 568(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E870);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)544, cpu->fpr[22]);   /* stfd f22,544(r1) */
    ppc_fp_available_inline(cpu, 0x8008E874);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)552, false, 0u, false, 0x8008E874u);   /* psq_st f22, 552(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E878);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)528, cpu->fpr[21]);   /* stfd f21,528(r1) */
    ppc_fp_available_inline(cpu, 0x8008E87C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 21u, cpu->gpr[1] + (u32)(s32)536, false, 0u, false, 0x8008E87Cu);   /* psq_st f21, 536(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E880);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)512, cpu->fpr[20]);   /* stfd f20,512(r1) */
    ppc_fp_available_inline(cpu, 0x8008E884);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 20u, cpu->gpr[1] + (u32)(s32)520, false, 0u, false, 0x8008E884u);   /* psq_st f20, 520(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E888);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)496, cpu->fpr[19]);   /* stfd f19,496(r1) */
    ppc_fp_available_inline(cpu, 0x8008E88C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 19u, cpu->gpr[1] + (u32)(s32)504, false, 0u, false, 0x8008E88Cu);   /* psq_st f19, 504(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E890);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)480, cpu->fpr[18]);   /* stfd f18,480(r1) */
    ppc_fp_available_inline(cpu, 0x8008E894);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 18u, cpu->gpr[1] + (u32)(s32)488, false, 0u, false, 0x8008E894u);   /* psq_st f18, 488(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008E898);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)464, cpu->fpr[17]);   /* stfd f17,464(r1) */
    ppc_fp_available_inline(cpu, 0x8008E89C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 17u, cpu->gpr[1] + (u32)(s32)472, false, 0u, false, 0x8008E89Cu);   /* psq_st f17, 472(r1), 0, 0 */
    cpu->lr = 0x8008E8A4u;
    return 0x80695EA0u;
}

u32 tls_native_fn_8008E8A4(CPUState* cpu) {
    goto label_8008E8A4;   /* the region is a graph: enter at the row's pc */
label_8008E8A4:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)80);   /* lwz r6,80(r3) */
label_8008E8A8:;
    cpu->gpr[30] = cpu->gpr[3] + 8u;   /* addi r30,r3,8 */
label_8008E8AC:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)524);   /* lwz r5,524(r3) */
label_8008E8B0:;
    cpu->gpr[26] = cpu->gpr[3];   /* or r26, r3, r3 */
label_8008E8B4:;
    cpu->gpr[6] = (u32)((s32)cpu->gpr[6] * 24);   /* mulli r6, r6, 24 */
label_8008E8B8:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[5], 26) & 0xC0000000u;   /* rlwinm r0, r5, 26, 0, 1 */
label_8008E8BC:;
    cpu->gpr[6] = cpu->gpr[3] + cpu->gpr[6];   /* add r6, r3, r6 */
label_8008E8C0:;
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
label_8008E8C4:;
    cpu->gpr[29] = cpu->gpr[6] + 356u;   /* addi r29,r6,356 */
label_8008E8C8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8008E8EC;   /* 12, 2, 0x8008E8EC */
label_8008E8CC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[5], 27) & 0xC0000000u;   /* rlwinm r0, r5, 27, 0, 1 */
label_8008E8D0:;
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
label_8008E8D4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8008E8EC;   /* 12, 2, 0x8008E8EC */
label_8008E8D8:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r5,-26380(r13) */
label_8008E8DC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)760);   /* lwz r0,760(r5) */
label_8008E8E0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 3 */
label_8008E8E4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8008E8EC;   /* 4, 2, 0x8008E8EC */
label_8008E8E8:;
    cpu->gpr[29] = cpu->gpr[3] + 452u;   /* addi r29,r3,452 */
label_8008E8EC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)760);   /* lwz r0,760(r4) */
label_8008E8F0:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)20);   /* lwz r31,20(r29) */
label_8008E8F4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(10u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 10 */
label_8008E8F8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8008E9F4;   /* 4, 2, 0x8008E9F4 */
label_8008E8FC:;
    ppc_fp_available_inline(cpu, 0x8008E8FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-32552);   /* lfs f9,-32552(r13) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
label_8008E900:;
    ppc_fp_available_inline(cpu, 0x8008E900);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-32548);   /* lfs f8,-32548(r13) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
label_8008E904:;
    ppc_fp_available_inline(cpu, 0x8008E904);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-26528);   /* lfs f7,-26528(r13) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_8008E908:;
    ppc_fp_available_inline(cpu, 0x8008E908);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31136);   /* lfs f0,-31136(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8008E90C:;
    ppc_fp_available_inline(cpu, 0x8008E90C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[9], cpu->fpr[8], cpu->fpr[7], true, false, false, &r)) cpu->fpr[8] = cpu->ps1[8] = r; }   /* fmadds f8, f9, f8, f7 */
label_8008E910:;
    ppc_fp_available_inline(cpu, 0x8008E910);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[8], cpu->fpr[0], true);   /* fcmpo cr0, f8, f0 */
label_8008E914:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_8008E924;   /* 12, 1, 0x8008E924 */
label_8008E918:;
    ppc_fp_available_inline(cpu, 0x8008E918);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31144);   /* lfs f0,-31144(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8008E91C:;
    ppc_fp_available_inline(cpu, 0x8008E91C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[8], cpu->fpr[0], true);   /* fcmpo cr0, f8, f0 */
label_8008E920:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8008E934;   /* 4, 0, 0x8008E934 */
label_8008E924:;
    ppc_fp_available_inline(cpu, 0x8008E924);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-32548);   /* lfs f7,-32548(r13) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_8008E928:;
    ppc_fp_available_inline(cpu, 0x8008E928);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31120);   /* lfs f0,-31120(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8008E92C:;
    ppc_fp_available_inline(cpu, 0x8008E92C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 7u, 0u);   /* fmuls f0, f7, f0 */
label_8008E930:;
    ppc_fp_available_inline(cpu, 0x8008E930);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[13] + (u32)(s32)-32548, (f32)cpu->fpr[0]);   /* stfs f0,-32548(r13) */
label_8008E934:;
    ppc_fp_available_inline(cpu, 0x8008E934);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-32544);   /* lfs f11,-32544(r13) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
label_8008E938:;
    ppc_fp_available_inline(cpu, 0x8008E938);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[8], cpu->fpr[11], true);   /* fcmpo cr0, f8, f11 */
label_8008E93C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8008E944;   /* 4, 0, 0x8008E944 */
label_8008E940:;
    goto label_8008E958;   /* b 0x8008E958 */
label_8008E944:;
    ppc_fp_available_inline(cpu, 0x8008E944);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-32540);   /* lfs f11,-32540(r13) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
label_8008E948:;
    ppc_fp_available_inline(cpu, 0x8008E948);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[8], cpu->fpr[11], true);   /* fcmpo cr0, f8, f11 */
label_8008E94C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8008E954;   /* 4, 1, 0x8008E954 */
label_8008E950:;
    goto label_8008E958;   /* b 0x8008E958 */
label_8008E954:;
    ppc_fp_available_inline(cpu, 0x8008E954);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[11] = cpu->fpr[8];   /* fmr f11, f8 */
label_8008E958:;
    ppc_fp_available_inline(cpu, 0x8008E958);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31116);   /* lfs f10,-31116(r2) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
label_8008E95C:;
    ppc_fp_available_inline(cpu, 0x8008E95C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)332);   /* lfs f0,332(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8008E960:;
    ppc_fp_available_inline(cpu, 0x8008E960);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)336);   /* lfs f8,336(r3) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
label_8008E964:;
    ppc_fp_available_inline(cpu, 0x8008E964);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 9u, 10u, 0u);   /* fmuls f9, f10, f0 */
label_8008E968:;
    ppc_fp_available_inline(cpu, 0x8008E968);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)340);   /* lfs f7,340(r3) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_8008E96C:;
    ppc_fp_available_inline(cpu, 0x8008E96C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)344);   /* lfs f0,344(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8008E970:;
    ppc_fp_available_inline(cpu, 0x8008E970);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 8u, 10u, 8u);   /* fmuls f8, f10, f8 */
label_8008E974:;
    ppc_fp_available_inline(cpu, 0x8008E974);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 7u, 10u, 7u);   /* fmuls f7, f10, f7 */
label_8008E978:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)348);   /* lwz r5,348(r3) */
label_8008E97C:;
    ppc_fp_available_inline(cpu, 0x8008E97C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 10u, 0u);   /* fmuls f0, f10, f0 */
label_8008E980:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)4);   /* lwz r8,4(r5) */
label_8008E984:;
    ppc_fp_available_inline(cpu, 0x8008E984);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[9], true, &r)) cpu->fpr[9] = tls_f64_from_bits(r); }   /* fctiwz f9, f9 */
label_8008E988:;
    ppc_fp_available_inline(cpu, 0x8008E988);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[13] + (u32)(s32)-26528, (f32)cpu->fpr[11]);   /* stfs f11,-26528(r13) */
label_8008E98C:;
    ppc_fp_available_inline(cpu, 0x8008E98C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[8], true, &r)) cpu->fpr[8] = tls_f64_from_bits(r); }   /* fctiwz f8, f8 */
label_8008E990:;
    ppc_fp_available_inline(cpu, 0x8008E990);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[7], true, &r)) cpu->fpr[7] = tls_f64_from_bits(r); }   /* fctiwz f7, f7 */
label_8008E994:;
    ppc_fp_available_inline(cpu, 0x8008E994);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[0], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f0 */
label_8008E998:;
    ppc_fp_available_inline(cpu, 0x8008E998);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)392, cpu->fpr[9]);   /* stfd f9,392(r1) */
label_8008E99C:;
    ppc_fp_available_inline(cpu, 0x8008E99C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)400, cpu->fpr[8]);   /* stfd f8,400(r1) */
label_8008E9A0:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)396);   /* lwz r7,396(r1) */
label_8008E9A4:;
    ppc_fp_available_inline(cpu, 0x8008E9A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)408, cpu->fpr[7]);   /* stfd f7,408(r1) */
label_8008E9A8:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)404);   /* lwz r6,404(r1) */
label_8008E9AC:;
    ppc_fp_available_inline(cpu, 0x8008E9AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)416, cpu->fpr[0]);   /* stfd f0,416(r1) */
label_8008E9B0:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)412);   /* lwz r5,412(r1) */
label_8008E9B4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)420);   /* lwz r0,420(r1) */
label_8008E9B8:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)32, (u8)cpu->gpr[7]);   /* stb r7,32(r1) */
label_8008E9BC:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)0);   /* lwz r7,0(r8) */
label_8008E9C0:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)33, (u8)cpu->gpr[6]);   /* stb r6,33(r1) */
label_8008E9C4:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)34, (u8)cpu->gpr[5]);   /* stb r5,34(r1) */
label_8008E9C8:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)35, (u8)cpu->gpr[0]);   /* stb r0,35(r1) */
label_8008E9CC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)32);   /* lwz r0,32(r1) */
label_8008E9D0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
label_8008E9D4:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lbz r0,36(r1) */
label_8008E9D8:;
    mem_write8(cpu, cpu->gpr[7] + (u32)(s32)24, (u8)cpu->gpr[0]);   /* stb r0,24(r7) */
label_8008E9DC:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)37);   /* lbz r0,37(r1) */
label_8008E9E0:;
    mem_write8(cpu, cpu->gpr[7] + (u32)(s32)25, (u8)cpu->gpr[0]);   /* stb r0,25(r7) */
label_8008E9E4:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)38);   /* lbz r0,38(r1) */
label_8008E9E8:;
    mem_write8(cpu, cpu->gpr[7] + (u32)(s32)26, (u8)cpu->gpr[0]);   /* stb r0,26(r7) */
label_8008E9EC:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)39);   /* lbz r0,39(r1) */
label_8008E9F0:;
    mem_write8(cpu, cpu->gpr[7] + (u32)(s32)27, (u8)cpu->gpr[0]);   /* stb r0,27(r7) */
label_8008E9F4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)72);   /* lwz r0,72(r30) */
label_8008E9F8:;
    cpu->gpr[28] = cpu->gpr[3] + 260u;   /* addi r28,r3,260 */
label_8008E9FC:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)312);   /* lwz r6,312(r3) */
label_8008EA00:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 3) & 0xFFFFFFF8u;   /* rlwinm r0, r0, 3, 0, 28 */
label_8008EA04:;
    cpu->gpr[5] = cpu->gpr[3] + cpu->gpr[0];   /* add r5, r3, r0 */
label_8008EA08:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_8008EA0C:;
    cpu->gpr[27] = cpu->gpr[5] + 268u;   /* addi r27,r5,268 */
label_8008EA10:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8008EA20;   /* 12, 2, 0x8008EA20 */
label_8008EA14:;
    cpu->gpr[5] = cpu->gpr[6] + cpu->gpr[0];   /* add r5, r6, r0 */
label_8008EA18:;
    cpu->gpr[28] = cpu->gpr[6];   /* or r28, r6, r6 */
label_8008EA1C:;
    cpu->gpr[27] = cpu->gpr[5] + 8u;   /* addi r27,r5,8 */
label_8008EA20:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)760);   /* lwz r4,760(r4) */
label_8008EA24:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(5u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 5 */
label_8008EA28:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8008EA3C;   /* 4, 2, 0x8008EA3C */
label_8008EA2C:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)352);   /* lwz r28,352(r3) */
label_8008EA30:;
    cpu->gpr[4] = cpu->gpr[28] + cpu->gpr[0];   /* add r4, r28, r0 */
label_8008EA34:;
    cpu->gpr[27] = cpu->gpr[4] + 8u;   /* addi r27,r4,8 */
label_8008EA38:;
    goto label_8008EA50;   /* b 0x8008EA50 */
label_8008EA3C:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(10u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 10 */
label_8008EA40:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8008EA50;   /* 4, 2, 0x8008EA50 */
label_8008EA44:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)348);   /* lwz r28,348(r3) */
label_8008EA48:;
    cpu->gpr[4] = cpu->gpr[28] + cpu->gpr[0];   /* add r4, r28, r0 */
label_8008EA4C:;
    cpu->gpr[27] = cpu->gpr[4] + 8u;   /* addi r27,r4,8 */
label_8008EA50:;
    ppc_fp_available_inline(cpu, 0x8008EA50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x8008EA50u);   /* psq_l f1, 8(r3), 0, 0 */
label_8008EA54:;
    cpu->gpr[5] = cpu->gpr[1] + 88u;   /* addi r5,r1,88 */
label_8008EA58:;
    ppc_fp_available_inline(cpu, 0x8008EA58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x8008EA58u);   /* psq_l f2, 16(r3), 0, 0 */
label_8008EA5C:;
    cpu->gpr[25] = cpu->gpr[1] + 72u;   /* addi r25,r1,72 */
label_8008EA60:;
    ppc_fp_available_inline(cpu, 0x8008EA60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x8008EA60u);   /* psq_l f3, 24(r3), 0, 0 */
label_8008EA64:;
    ppc_fp_available_inline(cpu, 0x8008EA64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x8008EA64u);   /* psq_l f4, 32(r3), 0, 0 */
label_8008EA68:;
    ppc_fp_available_inline(cpu, 0x8008EA68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x8008EA68u);   /* psq_l f5, 40(r3), 0, 0 */
label_8008EA6C:;
    ppc_fp_available_inline(cpu, 0x8008EA6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)48, false, 0u, false, 0x8008EA6Cu);   /* psq_l f6, 48(r3), 0, 0 */
label_8008EA70:;
    ppc_fp_available_inline(cpu, 0x8008EA70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[5] + (u32)(s32)40, false, 0u, false, 0x8008EA70u);   /* psq_st f6, 40(r5), 0, 0 */
label_8008EA74:;
    ppc_fp_available_inline(cpu, 0x8008EA74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x8008EA74u);   /* psq_st f1, 0(r5), 0, 0 */
label_8008EA78:;
    ppc_fp_available_inline(cpu, 0x8008EA78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[5] + (u32)(s32)8, false, 0u, false, 0x8008EA78u);   /* psq_st f2, 8(r5), 0, 0 */
label_8008EA7C:;
    ppc_fp_available_inline(cpu, 0x8008EA7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[5] + (u32)(s32)16, false, 0u, false, 0x8008EA7Cu);   /* psq_st f3, 16(r5), 0, 0 */
label_8008EA80:;
    ppc_fp_available_inline(cpu, 0x8008EA80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[5] + (u32)(s32)24, false, 0u, false, 0x8008EA80u);   /* psq_st f4, 24(r5), 0, 0 */
label_8008EA84:;
    ppc_fp_available_inline(cpu, 0x8008EA84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[5] + (u32)(s32)32, false, 0u, false, 0x8008EA84u);   /* psq_st f5, 32(r5), 0, 0 */
label_8008EA88:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)176);   /* lwz r8,176(r3) */
label_8008EA8C:;
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r8, 0 */
label_8008EA90:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8008EC4C;   /* 12, 0, 0x8008EC4C */
label_8008EA94:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)180);   /* lwz r0,180(r3) */
label_8008EA98:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8008EA9C:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8008EC10;   /* 12, 0, 0x8008EC10 */
label_8008EAA0:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 48);   /* mulli r0, r0, 48 */
label_8008EAA4:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)60);   /* lwz r7,60(r3) */
label_8008EAA8:;
    ppc_fp_available_inline(cpu, 0x8008EAA8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[21] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31128);   /* lfs f21,-31128(r2) */
    cpu->ps1[21] = cpu->fpr[21];   /* lfs writes the paired-single half too */
label_8008EAAC:;
    cpu->gpr[4] = cpu->gpr[1] + 136u;   /* addi r4,r1,136 */
label_8008EAB0:;
    cpu->gpr[6] = cpu->gpr[7] + cpu->gpr[0];   /* add r6, r7, r0 */
label_8008EAB4:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[8] * 48);   /* mulli r0, r8, 48 */
label_8008EAB8:;
    ppc_fp_available_inline(cpu, 0x8008EAB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)44);   /* lfs f9,44(r6) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
label_8008EABC:;
    ppc_fp_available_inline(cpu, 0x8008EABC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)40);   /* lfs f7,40(r6) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_8008EAC0:;
    ppc_fp_available_inline(cpu, 0x8008EAC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)36);   /* lfs f8,36(r6) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
label_8008EAC4:;
    cpu->gpr[7] = cpu->gpr[7] + cpu->gpr[0];   /* add r7, r7, r0 */
label_8008EAC8:;
    ppc_fp_available_inline(cpu, 0x8008EAC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)32);   /* lfs f0,32(r6) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8008EACC:;
    ppc_fp_available_inline(cpu, 0x8008EACC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)44);   /* lfs f11,44(r7) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
label_8008EAD0:;
    ppc_fp_available_inline(cpu, 0x8008EAD0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)40);   /* lfs f10,40(r7) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
label_8008EAD4:;
    ppc_fp_available_inline(cpu, 0x8008EAD4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 22u, 11u, 9u);   /* fadds f22, f11, f9 */
label_8008EAD8:;
    ppc_fp_available_inline(cpu, 0x8008EAD8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)36);   /* lfs f9,36(r7) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
label_8008EADC:;
    ppc_fp_available_inline(cpu, 0x8008EADC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 23u, 10u, 7u);   /* fadds f23, f10, f7 */
label_8008EAE0:;
    ppc_fp_available_inline(cpu, 0x8008EAE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)32);   /* lfs f7,32(r7) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_8008EAE4:;
    ppc_fp_available_inline(cpu, 0x8008EAE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 24u, 9u, 8u);   /* fadds f24, f9, f8 */
label_8008EAE8:;
    ppc_fp_available_inline(cpu, 0x8008EAE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)28);   /* lfs f8,28(r7) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
label_8008EAEC:;
    ppc_fp_available_inline(cpu, 0x8008EAEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 25u, 7u, 0u);   /* fadds f25, f7, f0 */
label_8008EAF0:;
    ppc_fp_available_inline(cpu, 0x8008EAF0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)28);   /* lfs f0,28(r6) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8008EAF4:;
    ppc_fp_available_inline(cpu, 0x8008EAF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)24);   /* lfs f7,24(r7) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_8008EAF8:;
    ppc_fp_available_inline(cpu, 0x8008EAF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 11u, 22u, 21u);   /* fmuls f11, f22, f21 */
label_8008EAFC:;
    ppc_fp_available_inline(cpu, 0x8008EAFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 26u, 8u, 0u);   /* fadds f26, f8, f0 */
label_8008EB00:;
    ppc_fp_available_inline(cpu, 0x8008EB00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)24);   /* lfs f0,24(r6) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8008EB04:;
    ppc_fp_available_inline(cpu, 0x8008EB04);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 27u, 7u, 0u);   /* fadds f27, f7, f0 */
label_8008EB08:;
    ppc_fp_available_inline(cpu, 0x8008EB08);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)20);   /* lfs f7,20(r7) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_8008EB0C:;
    ppc_fp_available_inline(cpu, 0x8008EB0C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)20);   /* lfs f0,20(r6) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8008EB10:;
    ppc_fp_available_inline(cpu, 0x8008EB10);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 10u, 23u, 21u);   /* fmuls f10, f23, f21 */
label_8008EB14:;
    ppc_fp_available_inline(cpu, 0x8008EB14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)16);   /* lfs f12,16(r7) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
label_8008EB18:;
    ppc_fp_available_inline(cpu, 0x8008EB18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 9u, 24u, 21u);   /* fmuls f9, f24, f21 */
label_8008EB1C:;
    ppc_fp_available_inline(cpu, 0x8008EB1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 28u, 7u, 0u);   /* fadds f28, f7, f0 */
label_8008EB20:;
    ppc_fp_available_inline(cpu, 0x8008EB20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)16);   /* lfs f0,16(r6) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8008EB24:;
    ppc_fp_available_inline(cpu, 0x8008EB24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[20] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)8);   /* lfs f20,8(r7) */
    cpu->ps1[20] = cpu->fpr[20];   /* lfs writes the paired-single half too */
label_8008EB28:;
    ppc_fp_available_inline(cpu, 0x8008EB28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 8u, 25u, 21u);   /* fmuls f8, f25, f21 */
label_8008EB2C:;
    ppc_fp_available_inline(cpu, 0x8008EB2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 29u, 12u, 0u);   /* fadds f29, f12, f0 */
label_8008EB30:;
    ppc_fp_available_inline(cpu, 0x8008EB30);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)8);   /* lfs f12,8(r6) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
label_8008EB34:;
    ppc_fp_available_inline(cpu, 0x8008EB34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 31u, 20u, 12u);   /* fadds f31, f20, f12 */
label_8008EB38:;
    ppc_fp_available_inline(cpu, 0x8008EB38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[13] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)4);   /* lfs f13,4(r7) */
    cpu->ps1[13] = cpu->fpr[13];   /* lfs writes the paired-single half too */
label_8008EB3C:;
    ppc_fp_available_inline(cpu, 0x8008EB3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)4);   /* lfs f12,4(r6) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
label_8008EB40:;
    ppc_fp_available_inline(cpu, 0x8008EB40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 17u, 28u, 21u);   /* fmuls f17, f28, f21 */
label_8008EB44:;
    ppc_fp_available_inline(cpu, 0x8008EB44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)12);   /* lfs f7,12(r7) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_8008EB48:;
    ppc_fp_available_inline(cpu, 0x8008EB48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 13u, 13u, 12u);   /* fadds f13, f13, f12 */
label_8008EB4C:;
    ppc_fp_available_inline(cpu, 0x8008EB4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)12);   /* lfs f0,12(r6) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8008EB50:;
    ppc_fp_available_inline(cpu, 0x8008EB50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 19u, 31u, 21u);   /* fmuls f19, f31, f21 */
label_8008EB54:;
    ppc_fp_available_inline(cpu, 0x8008EB54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)156, (f32)cpu->fpr[17]);   /* stfs f17,156(r1) */
label_8008EB58:;
    ppc_fp_available_inline(cpu, 0x8008EB58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 17u, 29u, 21u);   /* fmuls f17, f29, f21 */
label_8008EB5C:;
    ppc_fp_available_inline(cpu, 0x8008EB5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 30u, 7u, 0u);   /* fadds f30, f7, f0 */
label_8008EB60:;
    ppc_fp_available_inline(cpu, 0x8008EB60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 27u, 21u);   /* fmuls f0, f27, f21 */
label_8008EB64:;
    ppc_fp_available_inline(cpu, 0x8008EB64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)152, (f32)cpu->fpr[17]);   /* stfs f17,152(r1) */
label_8008EB68:;
    ppc_fp_available_inline(cpu, 0x8008EB68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 7u, 26u, 21u);   /* fmuls f7, f26, f21 */
label_8008EB6C:;
    ppc_fp_available_inline(cpu, 0x8008EB6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[20] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)0);   /* lfs f20,0(r7) */
    cpu->ps1[20] = cpu->fpr[20];   /* lfs writes the paired-single half too */
label_8008EB70:;
    ppc_fp_available_inline(cpu, 0x8008EB70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)0);   /* lfs f12,0(r6) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
label_8008EB74:;
    ppc_fp_available_inline(cpu, 0x8008EB74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 18u, 30u, 21u);   /* fmuls f18, f30, f21 */
label_8008EB78:;
    ppc_fp_available_inline(cpu, 0x8008EB78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fadds(cpu, 12u, 20u, 12u);   /* fadds f12, f20, f12 */
label_8008EB7C:;
    ppc_fp_available_inline(cpu, 0x8008EB7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)160, (f32)cpu->fpr[0]);   /* stfs f0,160(r1) */
label_8008EB80:;
    ppc_fp_available_inline(cpu, 0x8008EB80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 20u, 13u, 21u);   /* fmuls f20, f13, f21 */
label_8008EB84:;
    ppc_fp_available_inline(cpu, 0x8008EB84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x8008EB84u);   /* psq_l f3, 16(r4), 0, 0 */
label_8008EB88:;
    ppc_fp_available_inline(cpu, 0x8008EB88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)164, (f32)cpu->fpr[7]);   /* stfs f7,164(r1) */
label_8008EB8C:;
    ppc_fp_available_inline(cpu, 0x8008EB8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 12u, 21u);   /* fmuls f0, f12, f21 */
label_8008EB90:;
    ppc_fp_available_inline(cpu, 0x8008EB90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x8008EB90u);   /* psq_l f4, 24(r4), 0, 0 */
label_8008EB94:;
    ppc_fp_available_inline(cpu, 0x8008EB94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)136, (f32)cpu->fpr[0]);   /* stfs f0,136(r1) */
label_8008EB98:;
    ppc_fp_available_inline(cpu, 0x8008EB98);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)140, (f32)cpu->fpr[20]);   /* stfs f20,140(r1) */
label_8008EB9C:;
    ppc_fp_available_inline(cpu, 0x8008EB9C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x8008EB9Cu);   /* psq_l f1, 0(r4), 0, 0 */
label_8008EBA0:;
    ppc_fp_available_inline(cpu, 0x8008EBA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)144, (f32)cpu->fpr[19]);   /* stfs f19,144(r1) */
label_8008EBA4:;
    ppc_fp_available_inline(cpu, 0x8008EBA4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)148, (f32)cpu->fpr[18]);   /* stfs f18,148(r1) */
label_8008EBA8:;
    ppc_fp_available_inline(cpu, 0x8008EBA8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x8008EBA8u);   /* psq_l f2, 8(r4), 0, 0 */
label_8008EBAC:;
    ppc_fp_available_inline(cpu, 0x8008EBAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)168, (f32)cpu->fpr[8]);   /* stfs f8,168(r1) */
label_8008EBB0:;
    ppc_fp_available_inline(cpu, 0x8008EBB0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)172, (f32)cpu->fpr[9]);   /* stfs f9,172(r1) */
label_8008EBB4:;
    ppc_fp_available_inline(cpu, 0x8008EBB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x8008EBB4u);   /* psq_l f5, 32(r4), 0, 0 */
label_8008EBB8:;
    ppc_fp_available_inline(cpu, 0x8008EBB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)176, (f32)cpu->fpr[10]);   /* stfs f10,176(r1) */
label_8008EBBC:;
    ppc_fp_available_inline(cpu, 0x8008EBBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)180, (f32)cpu->fpr[11]);   /* stfs f11,180(r1) */
label_8008EBC0:;
    ppc_fp_available_inline(cpu, 0x8008EBC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x8008EBC0u);   /* psq_l f6, 40(r4), 0, 0 */
label_8008EBC4:;
    ppc_fp_available_inline(cpu, 0x8008EBC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)184, (f32)cpu->fpr[12]);   /* stfs f12,184(r1) */
label_8008EBC8:;
    ppc_fp_available_inline(cpu, 0x8008EBC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)188, (f32)cpu->fpr[13]);   /* stfs f13,188(r1) */
label_8008EBCC:;
    ppc_fp_available_inline(cpu, 0x8008EBCC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)192, (f32)cpu->fpr[31]);   /* stfs f31,192(r1) */
label_8008EBD0:;
    ppc_fp_available_inline(cpu, 0x8008EBD0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)196, (f32)cpu->fpr[30]);   /* stfs f30,196(r1) */
label_8008EBD4:;
    ppc_fp_available_inline(cpu, 0x8008EBD4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)200, (f32)cpu->fpr[29]);   /* stfs f29,200(r1) */
label_8008EBD8:;
    ppc_fp_available_inline(cpu, 0x8008EBD8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)204, (f32)cpu->fpr[28]);   /* stfs f28,204(r1) */
label_8008EBDC:;
    ppc_fp_available_inline(cpu, 0x8008EBDC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)208, (f32)cpu->fpr[27]);   /* stfs f27,208(r1) */
label_8008EBE0:;
    ppc_fp_available_inline(cpu, 0x8008EBE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)212, (f32)cpu->fpr[26]);   /* stfs f26,212(r1) */
label_8008EBE4:;
    ppc_fp_available_inline(cpu, 0x8008EBE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)216, (f32)cpu->fpr[25]);   /* stfs f25,216(r1) */
label_8008EBE8:;
    ppc_fp_available_inline(cpu, 0x8008EBE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)220, (f32)cpu->fpr[24]);   /* stfs f24,220(r1) */
label_8008EBEC:;
    ppc_fp_available_inline(cpu, 0x8008EBEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)224, (f32)cpu->fpr[23]);   /* stfs f23,224(r1) */
label_8008EBF0:;
    ppc_fp_available_inline(cpu, 0x8008EBF0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)228, (f32)cpu->fpr[22]);   /* stfs f22,228(r1) */
label_8008EBF4:;
    ppc_fp_available_inline(cpu, 0x8008EBF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x8008EBF4u);   /* psq_st f1, 0(r5), 0, 0 */
label_8008EBF8:;
    ppc_fp_available_inline(cpu, 0x8008EBF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[5] + (u32)(s32)8, false, 0u, false, 0x8008EBF8u);   /* psq_st f2, 8(r5), 0, 0 */
label_8008EBFC:;
    ppc_fp_available_inline(cpu, 0x8008EBFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[5] + (u32)(s32)16, false, 0u, false, 0x8008EBFCu);   /* psq_st f3, 16(r5), 0, 0 */
label_8008EC00:;
    ppc_fp_available_inline(cpu, 0x8008EC00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[5] + (u32)(s32)24, false, 0u, false, 0x8008EC00u);   /* psq_st f4, 24(r5), 0, 0 */
label_8008EC04:;
    ppc_fp_available_inline(cpu, 0x8008EC04);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[5] + (u32)(s32)32, false, 0u, false, 0x8008EC04u);   /* psq_st f5, 32(r5), 0, 0 */
label_8008EC08:;
    ppc_fp_available_inline(cpu, 0x8008EC08);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[5] + (u32)(s32)40, false, 0u, false, 0x8008EC08u);   /* psq_st f6, 40(r5), 0, 0 */
label_8008EC0C:;
    goto label_8008EC4C;   /* b 0x8008EC4C */
label_8008EC10:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[8] * 48);   /* mulli r0, r8, 48 */
label_8008EC14:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)60);   /* lwz r4,60(r3) */
label_8008EC18:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
label_8008EC1C:;
    ppc_fp_available_inline(cpu, 0x8008EC1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x8008EC1Cu);   /* psq_l f1, 0(r4), 0, 0 */
label_8008EC20:;
    ppc_fp_available_inline(cpu, 0x8008EC20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x8008EC20u);   /* psq_l f2, 8(r4), 0, 0 */
label_8008EC24:;
    ppc_fp_available_inline(cpu, 0x8008EC24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x8008EC24u);   /* psq_l f3, 16(r4), 0, 0 */
label_8008EC28:;
    ppc_fp_available_inline(cpu, 0x8008EC28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x8008EC28u);   /* psq_l f4, 24(r4), 0, 0 */
label_8008EC2C:;
    ppc_fp_available_inline(cpu, 0x8008EC2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x8008EC2Cu);   /* psq_l f5, 32(r4), 0, 0 */
label_8008EC30:;
    ppc_fp_available_inline(cpu, 0x8008EC30);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x8008EC30u);   /* psq_l f6, 40(r4), 0, 0 */
label_8008EC34:;
    ppc_fp_available_inline(cpu, 0x8008EC34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[5] + (u32)(s32)40, false, 0u, false, 0x8008EC34u);   /* psq_st f6, 40(r5), 0, 0 */
label_8008EC38:;
    ppc_fp_available_inline(cpu, 0x8008EC38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x8008EC38u);   /* psq_st f1, 0(r5), 0, 0 */
label_8008EC3C:;
    ppc_fp_available_inline(cpu, 0x8008EC3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[5] + (u32)(s32)8, false, 0u, false, 0x8008EC3Cu);   /* psq_st f2, 8(r5), 0, 0 */
label_8008EC40:;
    ppc_fp_available_inline(cpu, 0x8008EC40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[5] + (u32)(s32)16, false, 0u, false, 0x8008EC40u);   /* psq_st f3, 16(r5), 0, 0 */
label_8008EC44:;
    ppc_fp_available_inline(cpu, 0x8008EC44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[5] + (u32)(s32)24, false, 0u, false, 0x8008EC44u);   /* psq_st f4, 24(r5), 0, 0 */
label_8008EC48:;
    ppc_fp_available_inline(cpu, 0x8008EC48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[5] + (u32)(s32)32, false, 0u, false, 0x8008EC48u);   /* psq_st f5, 32(r5), 0, 0 */
label_8008EC4C:;
    ppc_fp_available_inline(cpu, 0x8008EC4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)84);   /* lfs f7,84(r3) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_8008EC50:;
    cpu->gpr[24] = cpu->gpr[1] + 40u;   /* addi r24,r1,40 */
label_8008EC54:;
    ppc_fp_available_inline(cpu, 0x8008EC54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)172);   /* lfs f0,172(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8008EC58:;
    cpu->gpr[4] = cpu->gpr[24];   /* or r4, r24, r24 */
label_8008EC5C:;
    ppc_fp_available_inline(cpu, 0x8008EC5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)156, false, 0u, false, 0x8008EC5Cu);   /* psq_l f1, 156(r26), 0, 0 */
label_8008EC60:;
    cpu->gpr[5] = cpu->gpr[24];   /* or r5, r24, r24 */
label_8008EC64:;
    ppc_fp_available_inline(cpu, 0x8008EC64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)164);   /* lfs f2,164(r26) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8008EC68:;
    ppc_fp_available_inline(cpu, 0x8008EC68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 17u, 7u, 0u);   /* fmuls f17, f7, f0 */
label_8008EC6C:;
    ppc_fp_available_inline(cpu, 0x8008EC6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[2]);   /* stfs f2,48(r1) */
label_8008EC70:;
    cpu->gpr[3] = cpu->gpr[1] + 88u;   /* addi r3,r1,88 */
label_8008EC74:;
    ppc_fp_available_inline(cpu, 0x8008EC74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[24] + (u32)(s32)0, false, 0u, false, 0x8008EC74u);   /* psq_st f1, 0(r24), 0, 0 */
label_8008EC78:;
    cpu->lr = 0x8008EC7Cu;   /* continuation of the call at 8008EC78 */
    return 0x805F93C0u;
}

u32 tls_native_fn_8008EC7C(CPUState* cpu) {
    goto label_8008EC7C;   /* the region is a graph: enter at the row's pc */
label_8008EC7C:;
    ppc_fp_available_inline(cpu, 0x8008EC7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[24] + (u32)(s32)0, false, 0u, false, 0x8008EC7Cu);   /* psq_l f1, 0(r24), 0, 0 */
label_8008EC80:;
    cpu->gpr[6] = cpu->gpr[1] + 56u;   /* addi r6,r1,56 */
label_8008EC84:;
    ppc_fp_available_inline(cpu, 0x8008EC84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfs f2,48(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8008EC88:;
    ppc_fp_available_inline(cpu, 0x8008EC88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[25] + (u32)(s32)0, false, 0u, false, 0x8008EC88u);   /* psq_st f1, 0(r25), 0, 0 */
label_8008EC8C:;
    ppc_fp_available_inline(cpu, 0x8008EC8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)80, (f32)cpu->fpr[2]);   /* stfs f2,80(r1) */
label_8008EC90:;
    ppc_fp_available_inline(cpu, 0x8008EC90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)168);   /* lfs f0,168(r26) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8008EC94:;
    ppc_fp_available_inline(cpu, 0x8008EC94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fmuls(cpu, 0u, 0u, 17u);   /* fmuls f0, f0, f17 */
label_8008EC98:;
    ppc_fp_available_inline(cpu, 0x8008EC98);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)84, (f32)cpu->fpr[0]);   /* stfs f0,84(r1) */
label_8008EC9C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)496);   /* lwz r3,496(r26) */
label_8008ECA0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)500);   /* lwz r0,500(r26) */
label_8008ECA4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)60, cpu->gpr[0]);   /* stw r0,60(r1) */
label_8008ECA8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)56, cpu->gpr[3]);   /* stw r3,56(r1) */
label_8008ECAC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)504);   /* lwz r3,504(r26) */
label_8008ECB0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)508);   /* lwz r0,508(r26) */
label_8008ECB4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r1) */
label_8008ECB8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->gpr[3]);   /* stw r3,64(r1) */
label_8008ECBC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)476);   /* lwz r3,476(r26) */
label_8008ECC0:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)520);   /* lwz r7,520(r26) */
label_8008ECC4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8008ECC8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[25]);   /* stw r25,8(r1) */
label_8008ECCC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
label_8008ECD0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)4);   /* lwz r0,4(r26) */
label_8008ECD4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[0]);   /* stw r0,16(r1) */
label_8008ECD8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8008ECE4;   /* 4, 2, 0x8008ECE4 */
label_8008ECDC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_8008ECE0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)764);   /* lwz r3,764(r3) */
label_8008ECE4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[3]);   /* stw r3,20(r1) */
label_8008ECE8:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_8008ECEC:;
    cpu->gpr[5] = cpu->gpr[30];   /* or r5, r30, r30 */
label_8008ECF0:;
    cpu->gpr[9] = cpu->gpr[28];   /* or r9, r28, r28 */
label_8008ECF4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[7]);   /* stw r7,24(r1) */
label_8008ECF8:;
    cpu->gpr[10] = cpu->gpr[27];   /* or r10, r27, r27 */
label_8008ECFC:;
    cpu->gpr[3] = cpu->gpr[1] + 232u;   /* addi r3,r1,232 */
label_8008ED00:;
    cpu->gpr[8] = cpu->gpr[30] + 56u;   /* addi r8,r30,56 */
label_8008ED04:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[6]);   /* stw r6,28(r1) */
label_8008ED08:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)88);   /* lwz r6,88(r26) */
label_8008ED0C:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)52);   /* lwz r7,52(r30) */
label_8008ED10:;
    cpu->lr = 0x8008ED14u;   /* continuation of the call at 8008ED10 */
    return 0x8009E1E4u;
}

u32 tls_native_fn_8008ED14(CPUState* cpu) {
    goto label_8008ED14;   /* the region is a graph: enter at the row's pc */
label_8008ED14:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)524);   /* lwz r5,524(r26) */
label_8008ED18:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)240);   /* lwz r3,240(r26) */
label_8008ED1C:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[5], 24) & 0xC0000000u;   /* rlwinm r4, r5, 24, 0, 1 */
label_8008ED20:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[5], 26) & 0xC0000000u;   /* rlwinm r0, r5, 26, 0, 1 */
label_8008ED24:;
    { u32 value = cpu->gpr[4];
      cpu->gpr[4] = (u32)((s32)value >> 31u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 31u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r4, r4, 31 */
label_8008ED28:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)300, cpu->gpr[3]);   /* stw r3,300(r1) */
label_8008ED2C:;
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
label_8008ED30:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)304, cpu->gpr[4]);   /* stw r4,304(r1) */
label_8008ED34:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8008ED60;   /* 12, 2, 0x8008ED60 */
label_8008ED38:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[5], 27) & 0xC0000000u;   /* rlwinm r0, r5, 27, 0, 1 */
label_8008ED3C:;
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
label_8008ED40:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8008ED60;   /* 12, 2, 0x8008ED60 */
label_8008ED44:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_8008ED48:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)760);   /* lwz r0,760(r3) */
label_8008ED4C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 3 */
label_8008ED50:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8008ED60;   /* 4, 2, 0x8008ED60 */
label_8008ED54:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8008ED58:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)308, cpu->gpr[0]);   /* stw r0,308(r1) */
label_8008ED5C:;
    goto label_8008ED68;   /* b 0x8008ED68 */
label_8008ED60:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)248);   /* lwz r0,248(r26) */
label_8008ED64:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)308, cpu->gpr[0]);   /* stw r0,308(r1) */
label_8008ED68:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_8008ED6C:;
    cpu->lr = 0x8008ED70u;   /* continuation of the call at 8008ED6C */
    return 0x804761E8u;
}

u32 tls_native_fn_8008ED70(CPUState* cpu) {
    cpu->gpr[27] = cpu->gpr[3];   /* or r27, r3, r3 */
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->lr = 0x8008ED7Cu;
    return 0x804761CCu;
}

u32 tls_native_fn_8008ED7C(CPUState* cpu) {
    goto label_8008ED7C;   /* the region is a graph: enter at the row's pc */
label_8008ED7C:;
    cpu->gpr[0] = cpu->gpr[26] + 452u;   /* addi r0,r26,452 */
label_8008ED80:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)312, cpu->gpr[3]);   /* stw r3,312(r1) */
label_8008ED84:;
    { u32 val_a = (u32)(cpu->gpr[29]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r29, r0 */
label_8008ED88:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)316, cpu->gpr[27]);   /* stw r27,316(r1) */
label_8008ED8C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8008ED98;   /* 4, 2, 0x8008ED98 */
label_8008ED90:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8008ED94:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)320, cpu->gpr[0]);   /* stw r0,320(r1) */
label_8008ED98:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)480);   /* lwz r0,480(r26) */
label_8008ED9C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)324, cpu->gpr[0]);   /* stw r0,324(r1) */
label_8008EDA0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_8008EDA4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)760);   /* lwz r0,760(r3) */
label_8008EDA8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 8 */
label_8008EDAC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8008EDBC;   /* 4, 2, 0x8008EDBC */
label_8008EDB0:;
    cpu->gpr[0] = 2u;   /* li r0,2 */
label_8008EDB4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)232, cpu->gpr[0]);   /* stw r0,232(r1) */
label_8008EDB8:;
    goto label_8008EE34;   /* b 0x8008EE34 */
label_8008EDBC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(10u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 10 */
label_8008EDC0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8008EDD0;   /* 4, 2, 0x8008EDD0 */
label_8008EDC4:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8008EDC8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)232, cpu->gpr[0]);   /* stw r0,232(r1) */
label_8008EDCC:;
    goto label_8008EE34;   /* b 0x8008EE34 */
label_8008EDD0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 6 */
label_8008EDD4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8008EDE4;   /* 4, 2, 0x8008EDE4 */
label_8008EDD8:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8008EDDC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)232, cpu->gpr[0]);   /* stw r0,232(r1) */
label_8008EDE0:;
    goto label_8008EE34;   /* b 0x8008EE34 */
label_8008EDE4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(9u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 9 */
label_8008EDE8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8008EDF8;   /* 4, 2, 0x8008EDF8 */
label_8008EDEC:;
    cpu->gpr[0] = 4u;   /* li r0,4 */
label_8008EDF0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)232, cpu->gpr[0]);   /* stw r0,232(r1) */
label_8008EDF4:;
    goto label_8008EE34;   /* b 0x8008EE34 */
label_8008EDF8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8008EDFC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8008EE34;   /* 4, 2, 0x8008EE34 */
label_8008EE00:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)4);   /* lwz r0,4(r26) */
label_8008EE04:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000080u;   /* rlwinm r0,r0,0,24,24 */
label_8008EE08:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(128u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0080 */
label_8008EE0C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8008EE24;   /* 4, 2, 0x8008EE24 */
label_8008EE10:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
label_8008EE14:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_8008EE18:;
    cpu->gpr[5] = 2u;   /* li r5,2 */
label_8008EE1C:;
    cpu->lr = 0x8008EE20u;   /* continuation of the call at 8008EE1C */
    return 0x80076760u;
label_8008EE24:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
label_8008EE28:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_8008EE2C:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_8008EE30:;
    cpu->lr = 0x8008EE34u;   /* continuation of the call at 8008EE30 */
    return 0x80076760u;
label_8008EE34:;
    cpu->gpr[3] = cpu->gpr[1] + 232u;   /* addi r3,r1,232 */
label_8008EE38:;
    cpu->lr = 0x8008EE3Cu;   /* continuation of the call at 8008EE38 */
    return 0x8009B93Cu;
}

u32 tls_native_fn_8008EE20(CPUState* cpu) {
    goto label_8008EE20;   /* the region is a graph: enter at the row's pc */
label_8008EE20:;
    goto label_8008EE34;   /* b 0x8008EE34 */
label_8008EE34:;
    cpu->gpr[3] = cpu->gpr[1] + 232u;   /* addi r3,r1,232 */
label_8008EE38:;
    cpu->lr = 0x8008EE3Cu;   /* continuation of the call at 8008EE38 */
    return 0x8009B93Cu;
}

u32 tls_native_fn_8008EE34(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 232u;   /* addi r3,r1,232 */
    cpu->lr = 0x8008EE3Cu;
    return 0x8009B93Cu;
}

u32 tls_native_fn_8008EE3C(CPUState* cpu) {
    cpu->gpr[11] = cpu->gpr[1] + 464u;   /* addi r11,r1,464 */
    ppc_fp_available_inline(cpu, 0x8008EE40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)696, false, 0u, false, 0x8008EE40u);   /* psq_l f31, 696(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008EE44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)688);   /* lfd f31,688(r1) */
    ppc_fp_available_inline(cpu, 0x8008EE48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)680, false, 0u, false, 0x8008EE48u);   /* psq_l f30, 680(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008EE4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)672);   /* lfd f30,672(r1) */
    ppc_fp_available_inline(cpu, 0x8008EE50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)664, false, 0u, false, 0x8008EE50u);   /* psq_l f29, 664(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008EE54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)656);   /* lfd f29,656(r1) */
    ppc_fp_available_inline(cpu, 0x8008EE58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)648, false, 0u, false, 0x8008EE58u);   /* psq_l f28, 648(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008EE5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)640);   /* lfd f28,640(r1) */
    ppc_fp_available_inline(cpu, 0x8008EE60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)632, false, 0u, false, 0x8008EE60u);   /* psq_l f27, 632(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008EE64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)624);   /* lfd f27,624(r1) */
    ppc_fp_available_inline(cpu, 0x8008EE68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)616, false, 0u, false, 0x8008EE68u);   /* psq_l f26, 616(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008EE6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)608);   /* lfd f26,608(r1) */
    ppc_fp_available_inline(cpu, 0x8008EE70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)600, false, 0u, false, 0x8008EE70u);   /* psq_l f25, 600(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008EE74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)592);   /* lfd f25,592(r1) */
    ppc_fp_available_inline(cpu, 0x8008EE78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)584, false, 0u, false, 0x8008EE78u);   /* psq_l f24, 584(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008EE7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[24] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)576);   /* lfd f24,576(r1) */
    ppc_fp_available_inline(cpu, 0x8008EE80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)568, false, 0u, false, 0x8008EE80u);   /* psq_l f23, 568(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008EE84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[23] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)560);   /* lfd f23,560(r1) */
    ppc_fp_available_inline(cpu, 0x8008EE88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)552, false, 0u, false, 0x8008EE88u);   /* psq_l f22, 552(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008EE8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[22] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)544);   /* lfd f22,544(r1) */
    ppc_fp_available_inline(cpu, 0x8008EE90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 21u, cpu->gpr[1] + (u32)(s32)536, false, 0u, false, 0x8008EE90u);   /* psq_l f21, 536(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008EE94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[21] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)528);   /* lfd f21,528(r1) */
    ppc_fp_available_inline(cpu, 0x8008EE98);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 20u, cpu->gpr[1] + (u32)(s32)520, false, 0u, false, 0x8008EE98u);   /* psq_l f20, 520(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008EE9C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[20] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)512);   /* lfd f20,512(r1) */
    ppc_fp_available_inline(cpu, 0x8008EEA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 19u, cpu->gpr[1] + (u32)(s32)504, false, 0u, false, 0x8008EEA0u);   /* psq_l f19, 504(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008EEA4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[19] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)496);   /* lfd f19,496(r1) */
    ppc_fp_available_inline(cpu, 0x8008EEA8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 18u, cpu->gpr[1] + (u32)(s32)488, false, 0u, false, 0x8008EEA8u);   /* psq_l f18, 488(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008EEAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[18] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)480);   /* lfd f18,480(r1) */
    ppc_fp_available_inline(cpu, 0x8008EEB0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 17u, cpu->gpr[1] + (u32)(s32)472, false, 0u, false, 0x8008EEB0u);   /* psq_l f17, 472(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8008EEB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[17] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)464);   /* lfd f17,464(r1) */
    cpu->lr = 0x8008EEBCu;
    return 0x80695EECu;
}

u32 tls_native_fn_8008EEBC(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)708);   /* lwz r0,708(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 704u;   /* addi r1,r1,704 */
    return cpu->lr;   /* blr */
}
