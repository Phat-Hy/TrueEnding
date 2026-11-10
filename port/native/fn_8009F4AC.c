/* Port of atn_HUD_projectWorldPoints (0x8009F4AC, game_reticle.c) - 7 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8009F4AC  tls_native_fn_8009F4AC  pc  none  0x80695EAC	0x8009F4C0   # piece 0
// PORT-ROW: 0x8009F4C0  tls_native_fn_8009F4C0  pc  none  yield:0x8009F574   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x8009F530  tls_native_fn_8009F530  pc  none  yield:0x8009F574   # piece 2 (returns cpu->lr)
// PORT-ROW: 0x8009F5D0  tls_native_fn_8009F5D0  pc  none  yield:0x8009F574   # piece 3 (returns cpu->lr)
// PORT-ROW: 0x8009F63C  tls_native_fn_8009F63C  pc  none   # piece 4 (returns cpu->lr)
// PORT-ROW: 0x8009F670  tls_native_fn_8009F670  pc  none  0x80695EF8	0x8009F678   # piece 5
// PORT-ROW: 0x8009F678  tls_native_fn_8009F678  pc  none  ret:196   # piece 6 (returns the caller's lr from r1+196 - 4 columns?)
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

u32 tls_native_fn_8009F4AC(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-192; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -192(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)196, cpu->gpr[0]);   /* stw r0,196(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 192u;   /* addi r11,r1,192 */
    cpu->lr = 0x8009F4C0u;
    return 0x80695EACu;
}

u32 tls_native_fn_8009F4C0(CPUState* cpu) {
    goto label_8009F4C0;   /* the region is a graph: enter at the row's pc */
label_8009F4C0:;
    cpu->downcount -= 19u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009F4C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)48, false, 0u, false, 0x8009F4C0u);   /* psq_l f1, 48(r3), 0, 0 */
label_8009F4C4:;
    cpu->gpr[29] = cpu->gpr[1] + 112u;   /* addi r29,r1,112 */
label_8009F4C8:;
    ppc_fp_available_inline(cpu, 0x8009F4C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)56, false, 0u, false, 0x8009F4C8u);   /* psq_l f2, 56(r3), 0, 0 */
label_8009F4CC:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_8009F4D0:;
    ppc_fp_available_inline(cpu, 0x8009F4D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)64, false, 0u, false, 0x8009F4D0u);   /* psq_l f3, 64(r3), 0, 0 */
label_8009F4D4:;
    cpu->gpr[31] = cpu->gpr[4];   /* or r31, r4, r4 */
label_8009F4D8:;
    ppc_fp_available_inline(cpu, 0x8009F4D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)72, false, 0u, false, 0x8009F4D8u);   /* psq_l f4, 72(r3), 0, 0 */
label_8009F4DC:;
    ppc_fp_available_inline(cpu, 0x8009F4DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)80, false, 0u, false, 0x8009F4DCu);   /* psq_l f5, 80(r3), 0, 0 */
label_8009F4E0:;
    ppc_fp_available_inline(cpu, 0x8009F4E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)88, false, 0u, false, 0x8009F4E0u);   /* psq_l f6, 88(r3), 0, 0 */
label_8009F4E4:;
    ppc_fp_available_inline(cpu, 0x8009F4E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[29] + (u32)(s32)40, false, 0u, false, 0x8009F4E4u);   /* psq_st f6, 40(r29), 0, 0 */
label_8009F4E8:;
    ppc_fp_available_inline(cpu, 0x8009F4E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)0, false, 0u, false, 0x8009F4E8u);   /* psq_st f1, 0(r29), 0, 0 */
label_8009F4EC:;
    ppc_fp_available_inline(cpu, 0x8009F4EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[29] + (u32)(s32)8, false, 0u, false, 0x8009F4ECu);   /* psq_st f2, 8(r29), 0, 0 */
label_8009F4F0:;
    ppc_fp_available_inline(cpu, 0x8009F4F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[29] + (u32)(s32)16, false, 0u, false, 0x8009F4F0u);   /* psq_st f3, 16(r29), 0, 0 */
label_8009F4F4:;
    ppc_fp_available_inline(cpu, 0x8009F4F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[29] + (u32)(s32)24, false, 0u, false, 0x8009F4F4u);   /* psq_st f4, 24(r29), 0, 0 */
label_8009F4F8:;
    ppc_fp_available_inline(cpu, 0x8009F4F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[29] + (u32)(s32)32, false, 0u, false, 0x8009F4F8u);   /* psq_st f5, 32(r29), 0, 0 */
label_8009F4FC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)108);   /* lwz r0,108(r3) */
label_8009F500:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000400u;   /* rlwinm r0,r0,0,21,21 */
label_8009F504:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1024u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1024 */
label_8009F508:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009F564;   /* 4, 2, 0x8009F564 */
label_8009F50C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_8009F510:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)760);   /* lwz r0,760(r3) */
label_8009F514:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_8009F518:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009F564;   /* 4, 2, 0x8009F564 */
label_8009F51C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)764);   /* lwz r3,764(r3) */
label_8009F520:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_8009F524:;
    cpu->gpr[5] = cpu->gpr[1] + 64u;   /* addi r5,r1,64 */
label_8009F528:;
    cpu->gpr[3] = cpu->gpr[3] + 292u;   /* addi r3,r3,292 */
label_8009F52C:;
    cpu->lr = 0x8009F530u;   /* continuation of the call at 8009F52C */
    return 0x805F89F0u;
label_8009F564:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)60);   /* lwz r29,60(r31) */
label_8009F568:;
    cpu->gpr[27] = 0u;   /* li r27,0 */
label_8009F56C:;
    cpu->gpr[28] = 0u;   /* li r28,0 */
label_8009F570:;
    goto label_8009F610;   /* b 0x8009F610 */
label_8009F574:;
    cpu->downcount -= 18u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[29] + cpu->gpr[28];   /* add r4, r29, r28 */
label_8009F578:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26496);   /* lwz r0,-26496(r13) */
label_8009F57C:;
    ppc_fp_available_inline(cpu, 0x8009F57C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x8009F57Cu);   /* psq_l f2, 8(r4), 0, 0 */
label_8009F580:;
    ppc_fp_available_inline(cpu, 0x8009F580);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x8009F580u);   /* psq_l f3, 16(r4), 0, 0 */
label_8009F584:;
    cpu->gpr[3] = cpu->gpr[0] + cpu->gpr[28];   /* add r3, r0, r28 */
label_8009F588:;
    ppc_fp_available_inline(cpu, 0x8009F588);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x8009F588u);   /* psq_l f4, 24(r4), 0, 0 */
label_8009F58C:;
    ppc_fp_available_inline(cpu, 0x8009F58C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x8009F58Cu);   /* psq_l f5, 32(r4), 0, 0 */
label_8009F590:;
    ppc_fp_available_inline(cpu, 0x8009F590);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x8009F590u);   /* psq_l f6, 40(r4), 0, 0 */
label_8009F594:;
    ppc_fp_available_inline(cpu, 0x8009F594);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x8009F594u);   /* psq_l f1, 0(r4), 0, 0 */
label_8009F598:;
    ppc_fp_available_inline(cpu, 0x8009F598);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8009F598u);   /* psq_st f1, 0(r3), 0, 0 */
label_8009F59C:;
    ppc_fp_available_inline(cpu, 0x8009F59C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x8009F59Cu);   /* psq_st f2, 8(r3), 0, 0 */
label_8009F5A0:;
    ppc_fp_available_inline(cpu, 0x8009F5A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x8009F5A0u);   /* psq_st f3, 16(r3), 0, 0 */
label_8009F5A4:;
    ppc_fp_available_inline(cpu, 0x8009F5A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x8009F5A4u);   /* psq_st f4, 24(r3), 0, 0 */
label_8009F5A8:;
    ppc_fp_available_inline(cpu, 0x8009F5A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x8009F5A8u);   /* psq_st f5, 32(r3), 0, 0 */
label_8009F5AC:;
    ppc_fp_available_inline(cpu, 0x8009F5AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x8009F5ACu);   /* psq_st f6, 40(r3), 0, 0 */
label_8009F5B0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)128);   /* lwz r0,128(r30) */
label_8009F5B4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009F5B8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009F5C4;   /* 12, 2, 0x8009F5C4 */
label_8009F5BC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[28];   /* add r4, r0, r28 */
label_8009F5C0:;
    goto label_8009F5D4;   /* b 0x8009F5D4 */
label_8009F5C4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 112u;   /* addi r3,r1,112 */
label_8009F5C8:;
    cpu->gpr[5] = cpu->gpr[1] + 16u;   /* addi r5,r1,16 */
label_8009F5CC:;
    cpu->lr = 0x8009F5D0u;   /* continuation of the call at 8009F5CC */
    return 0x805F89F0u;
label_8009F5D4:;
    cpu->downcount -= 15u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009F5D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x8009F5D4u);   /* psq_l f2, 8(r4), 0, 0 */
label_8009F5D8:;
    cpu->gpr[3] = cpu->gpr[29] + cpu->gpr[28];   /* add r3, r29, r28 */
label_8009F5DC:;
    ppc_fp_available_inline(cpu, 0x8009F5DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x8009F5DCu);   /* psq_l f3, 16(r4), 0, 0 */
label_8009F5E0:;
    cpu->gpr[27] = cpu->gpr[27] + 1u;   /* addi r27,r27,1 */
label_8009F5E4:;
    ppc_fp_available_inline(cpu, 0x8009F5E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x8009F5E4u);   /* psq_l f4, 24(r4), 0, 0 */
label_8009F5E8:;
    cpu->gpr[28] = cpu->gpr[28] + 48u;   /* addi r28,r28,48 */
label_8009F5EC:;
    ppc_fp_available_inline(cpu, 0x8009F5EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x8009F5ECu);   /* psq_l f5, 32(r4), 0, 0 */
label_8009F5F0:;
    ppc_fp_available_inline(cpu, 0x8009F5F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x8009F5F0u);   /* psq_l f6, 40(r4), 0, 0 */
label_8009F5F4:;
    ppc_fp_available_inline(cpu, 0x8009F5F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x8009F5F4u);   /* psq_l f1, 0(r4), 0, 0 */
label_8009F5F8:;
    ppc_fp_available_inline(cpu, 0x8009F5F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8009F5F8u);   /* psq_st f1, 0(r3), 0, 0 */
label_8009F5FC:;
    ppc_fp_available_inline(cpu, 0x8009F5FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x8009F5FCu);   /* psq_st f2, 8(r3), 0, 0 */
label_8009F600:;
    ppc_fp_available_inline(cpu, 0x8009F600);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x8009F600u);   /* psq_st f3, 16(r3), 0, 0 */
label_8009F604:;
    ppc_fp_available_inline(cpu, 0x8009F604);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x8009F604u);   /* psq_st f4, 24(r3), 0, 0 */
label_8009F608:;
    ppc_fp_available_inline(cpu, 0x8009F608);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x8009F608u);   /* psq_st f5, 32(r3), 0, 0 */
label_8009F60C:;
    ppc_fp_available_inline(cpu, 0x8009F60C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x8009F60Cu);   /* psq_st f6, 40(r3), 0, 0 */
label_8009F610:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)56);   /* lwz r0,56(r31) */
label_8009F614:;
    { u32 val_a = (u32)(cpu->gpr[27]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r27, r0 */
label_8009F618:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009F574u;   /* loop yield: hand the head back */
        goto label_8009F574;
    }   /* 12, 0, 0x8009F574 */
label_8009F61C:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)80);   /* lwz r0,80(r31) */
label_8009F620:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_8009F624:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
label_8009F628:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 24);   /* mulli r0, r0, 24 */
label_8009F62C:;
    cpu->gpr[4] = cpu->gpr[4] + 348u;   /* addi r4,r4,348 */
label_8009F630:;
    cpu->gpr[5] = cpu->gpr[31] + cpu->gpr[0];   /* add r5, r31, r0 */
label_8009F634:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)376);   /* lwz r5,376(r5) */
label_8009F638:;
    cpu->lr = 0x8009F63Cu;   /* continuation of the call at 8009F638 */
    return 0x80091684u;
}

u32 tls_native_fn_8009F530(CPUState* cpu) {
    goto label_8009F530;   /* the region is a graph: enter at the row's pc */
label_8009F530:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 64u;   /* addi r3,r1,64 */
label_8009F534:;
    ppc_fp_available_inline(cpu, 0x8009F534);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8009F534u);   /* psq_l f1, 0(r3), 0, 0 */
label_8009F538:;
    ppc_fp_available_inline(cpu, 0x8009F538);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x8009F538u);   /* psq_l f2, 8(r3), 0, 0 */
label_8009F53C:;
    ppc_fp_available_inline(cpu, 0x8009F53C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x8009F53Cu);   /* psq_l f3, 16(r3), 0, 0 */
label_8009F540:;
    ppc_fp_available_inline(cpu, 0x8009F540);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x8009F540u);   /* psq_l f4, 24(r3), 0, 0 */
label_8009F544:;
    ppc_fp_available_inline(cpu, 0x8009F544);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x8009F544u);   /* psq_l f5, 32(r3), 0, 0 */
label_8009F548:;
    ppc_fp_available_inline(cpu, 0x8009F548);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x8009F548u);   /* psq_l f6, 40(r3), 0, 0 */
label_8009F54C:;
    ppc_fp_available_inline(cpu, 0x8009F54C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)0, false, 0u, false, 0x8009F54Cu);   /* psq_st f1, 0(r29), 0, 0 */
label_8009F550:;
    ppc_fp_available_inline(cpu, 0x8009F550);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[29] + (u32)(s32)8, false, 0u, false, 0x8009F550u);   /* psq_st f2, 8(r29), 0, 0 */
label_8009F554:;
    ppc_fp_available_inline(cpu, 0x8009F554);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[29] + (u32)(s32)16, false, 0u, false, 0x8009F554u);   /* psq_st f3, 16(r29), 0, 0 */
label_8009F558:;
    ppc_fp_available_inline(cpu, 0x8009F558);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[29] + (u32)(s32)24, false, 0u, false, 0x8009F558u);   /* psq_st f4, 24(r29), 0, 0 */
label_8009F55C:;
    ppc_fp_available_inline(cpu, 0x8009F55C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[29] + (u32)(s32)32, false, 0u, false, 0x8009F55Cu);   /* psq_st f5, 32(r29), 0, 0 */
label_8009F560:;
    ppc_fp_available_inline(cpu, 0x8009F560);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[29] + (u32)(s32)40, false, 0u, false, 0x8009F560u);   /* psq_st f6, 40(r29), 0, 0 */
label_8009F564:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)60);   /* lwz r29,60(r31) */
label_8009F568:;
    cpu->gpr[27] = 0u;   /* li r27,0 */
label_8009F56C:;
    cpu->gpr[28] = 0u;   /* li r28,0 */
label_8009F570:;
    goto label_8009F610;   /* b 0x8009F610 */
label_8009F574:;
    cpu->downcount -= 18u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[29] + cpu->gpr[28];   /* add r4, r29, r28 */
label_8009F578:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26496);   /* lwz r0,-26496(r13) */
label_8009F57C:;
    ppc_fp_available_inline(cpu, 0x8009F57C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x8009F57Cu);   /* psq_l f2, 8(r4), 0, 0 */
label_8009F580:;
    ppc_fp_available_inline(cpu, 0x8009F580);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x8009F580u);   /* psq_l f3, 16(r4), 0, 0 */
label_8009F584:;
    cpu->gpr[3] = cpu->gpr[0] + cpu->gpr[28];   /* add r3, r0, r28 */
label_8009F588:;
    ppc_fp_available_inline(cpu, 0x8009F588);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x8009F588u);   /* psq_l f4, 24(r4), 0, 0 */
label_8009F58C:;
    ppc_fp_available_inline(cpu, 0x8009F58C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x8009F58Cu);   /* psq_l f5, 32(r4), 0, 0 */
label_8009F590:;
    ppc_fp_available_inline(cpu, 0x8009F590);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x8009F590u);   /* psq_l f6, 40(r4), 0, 0 */
label_8009F594:;
    ppc_fp_available_inline(cpu, 0x8009F594);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x8009F594u);   /* psq_l f1, 0(r4), 0, 0 */
label_8009F598:;
    ppc_fp_available_inline(cpu, 0x8009F598);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8009F598u);   /* psq_st f1, 0(r3), 0, 0 */
label_8009F59C:;
    ppc_fp_available_inline(cpu, 0x8009F59C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x8009F59Cu);   /* psq_st f2, 8(r3), 0, 0 */
label_8009F5A0:;
    ppc_fp_available_inline(cpu, 0x8009F5A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x8009F5A0u);   /* psq_st f3, 16(r3), 0, 0 */
label_8009F5A4:;
    ppc_fp_available_inline(cpu, 0x8009F5A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x8009F5A4u);   /* psq_st f4, 24(r3), 0, 0 */
label_8009F5A8:;
    ppc_fp_available_inline(cpu, 0x8009F5A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x8009F5A8u);   /* psq_st f5, 32(r3), 0, 0 */
label_8009F5AC:;
    ppc_fp_available_inline(cpu, 0x8009F5AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x8009F5ACu);   /* psq_st f6, 40(r3), 0, 0 */
label_8009F5B0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)128);   /* lwz r0,128(r30) */
label_8009F5B4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009F5B8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009F5C4;   /* 12, 2, 0x8009F5C4 */
label_8009F5BC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[28];   /* add r4, r0, r28 */
label_8009F5C0:;
    goto label_8009F5D4;   /* b 0x8009F5D4 */
label_8009F5C4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 112u;   /* addi r3,r1,112 */
label_8009F5C8:;
    cpu->gpr[5] = cpu->gpr[1] + 16u;   /* addi r5,r1,16 */
label_8009F5CC:;
    cpu->lr = 0x8009F5D0u;   /* continuation of the call at 8009F5CC */
    return 0x805F89F0u;
label_8009F5D4:;
    cpu->downcount -= 15u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009F5D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x8009F5D4u);   /* psq_l f2, 8(r4), 0, 0 */
label_8009F5D8:;
    cpu->gpr[3] = cpu->gpr[29] + cpu->gpr[28];   /* add r3, r29, r28 */
label_8009F5DC:;
    ppc_fp_available_inline(cpu, 0x8009F5DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x8009F5DCu);   /* psq_l f3, 16(r4), 0, 0 */
label_8009F5E0:;
    cpu->gpr[27] = cpu->gpr[27] + 1u;   /* addi r27,r27,1 */
label_8009F5E4:;
    ppc_fp_available_inline(cpu, 0x8009F5E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x8009F5E4u);   /* psq_l f4, 24(r4), 0, 0 */
label_8009F5E8:;
    cpu->gpr[28] = cpu->gpr[28] + 48u;   /* addi r28,r28,48 */
label_8009F5EC:;
    ppc_fp_available_inline(cpu, 0x8009F5EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x8009F5ECu);   /* psq_l f5, 32(r4), 0, 0 */
label_8009F5F0:;
    ppc_fp_available_inline(cpu, 0x8009F5F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x8009F5F0u);   /* psq_l f6, 40(r4), 0, 0 */
label_8009F5F4:;
    ppc_fp_available_inline(cpu, 0x8009F5F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x8009F5F4u);   /* psq_l f1, 0(r4), 0, 0 */
label_8009F5F8:;
    ppc_fp_available_inline(cpu, 0x8009F5F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8009F5F8u);   /* psq_st f1, 0(r3), 0, 0 */
label_8009F5FC:;
    ppc_fp_available_inline(cpu, 0x8009F5FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x8009F5FCu);   /* psq_st f2, 8(r3), 0, 0 */
label_8009F600:;
    ppc_fp_available_inline(cpu, 0x8009F600);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x8009F600u);   /* psq_st f3, 16(r3), 0, 0 */
label_8009F604:;
    ppc_fp_available_inline(cpu, 0x8009F604);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x8009F604u);   /* psq_st f4, 24(r3), 0, 0 */
label_8009F608:;
    ppc_fp_available_inline(cpu, 0x8009F608);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x8009F608u);   /* psq_st f5, 32(r3), 0, 0 */
label_8009F60C:;
    ppc_fp_available_inline(cpu, 0x8009F60C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x8009F60Cu);   /* psq_st f6, 40(r3), 0, 0 */
label_8009F610:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)56);   /* lwz r0,56(r31) */
label_8009F614:;
    { u32 val_a = (u32)(cpu->gpr[27]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r27, r0 */
label_8009F618:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009F574u;   /* loop yield: hand the head back */
        goto label_8009F574;
    }   /* 12, 0, 0x8009F574 */
label_8009F61C:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)80);   /* lwz r0,80(r31) */
label_8009F620:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_8009F624:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
label_8009F628:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 24);   /* mulli r0, r0, 24 */
label_8009F62C:;
    cpu->gpr[4] = cpu->gpr[4] + 348u;   /* addi r4,r4,348 */
label_8009F630:;
    cpu->gpr[5] = cpu->gpr[31] + cpu->gpr[0];   /* add r5, r31, r0 */
label_8009F634:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)376);   /* lwz r5,376(r5) */
label_8009F638:;
    cpu->lr = 0x8009F63Cu;   /* continuation of the call at 8009F638 */
    return 0x80091684u;
}

u32 tls_native_fn_8009F5D0(CPUState* cpu) {
    goto label_8009F5D0;   /* the region is a graph: enter at the row's pc */
label_8009F574:;
    cpu->downcount -= 18u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[29] + cpu->gpr[28];   /* add r4, r29, r28 */
label_8009F578:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26496);   /* lwz r0,-26496(r13) */
label_8009F57C:;
    ppc_fp_available_inline(cpu, 0x8009F57C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x8009F57Cu);   /* psq_l f2, 8(r4), 0, 0 */
label_8009F580:;
    ppc_fp_available_inline(cpu, 0x8009F580);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x8009F580u);   /* psq_l f3, 16(r4), 0, 0 */
label_8009F584:;
    cpu->gpr[3] = cpu->gpr[0] + cpu->gpr[28];   /* add r3, r0, r28 */
label_8009F588:;
    ppc_fp_available_inline(cpu, 0x8009F588);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x8009F588u);   /* psq_l f4, 24(r4), 0, 0 */
label_8009F58C:;
    ppc_fp_available_inline(cpu, 0x8009F58C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x8009F58Cu);   /* psq_l f5, 32(r4), 0, 0 */
label_8009F590:;
    ppc_fp_available_inline(cpu, 0x8009F590);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x8009F590u);   /* psq_l f6, 40(r4), 0, 0 */
label_8009F594:;
    ppc_fp_available_inline(cpu, 0x8009F594);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x8009F594u);   /* psq_l f1, 0(r4), 0, 0 */
label_8009F598:;
    ppc_fp_available_inline(cpu, 0x8009F598);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8009F598u);   /* psq_st f1, 0(r3), 0, 0 */
label_8009F59C:;
    ppc_fp_available_inline(cpu, 0x8009F59C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x8009F59Cu);   /* psq_st f2, 8(r3), 0, 0 */
label_8009F5A0:;
    ppc_fp_available_inline(cpu, 0x8009F5A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x8009F5A0u);   /* psq_st f3, 16(r3), 0, 0 */
label_8009F5A4:;
    ppc_fp_available_inline(cpu, 0x8009F5A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x8009F5A4u);   /* psq_st f4, 24(r3), 0, 0 */
label_8009F5A8:;
    ppc_fp_available_inline(cpu, 0x8009F5A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x8009F5A8u);   /* psq_st f5, 32(r3), 0, 0 */
label_8009F5AC:;
    ppc_fp_available_inline(cpu, 0x8009F5AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x8009F5ACu);   /* psq_st f6, 40(r3), 0, 0 */
label_8009F5B0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)128);   /* lwz r0,128(r30) */
label_8009F5B4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009F5B8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009F5C4;   /* 12, 2, 0x8009F5C4 */
label_8009F5BC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[28];   /* add r4, r0, r28 */
label_8009F5C0:;
    goto label_8009F5D4;   /* b 0x8009F5D4 */
label_8009F5C4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 112u;   /* addi r3,r1,112 */
label_8009F5C8:;
    cpu->gpr[5] = cpu->gpr[1] + 16u;   /* addi r5,r1,16 */
label_8009F5CC:;
    cpu->lr = 0x8009F5D0u;   /* continuation of the call at 8009F5CC */
    return 0x805F89F0u;
label_8009F5D0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[1] + 16u;   /* addi r4,r1,16 */
label_8009F5D4:;
    cpu->downcount -= 15u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009F5D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x8009F5D4u);   /* psq_l f2, 8(r4), 0, 0 */
label_8009F5D8:;
    cpu->gpr[3] = cpu->gpr[29] + cpu->gpr[28];   /* add r3, r29, r28 */
label_8009F5DC:;
    ppc_fp_available_inline(cpu, 0x8009F5DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x8009F5DCu);   /* psq_l f3, 16(r4), 0, 0 */
label_8009F5E0:;
    cpu->gpr[27] = cpu->gpr[27] + 1u;   /* addi r27,r27,1 */
label_8009F5E4:;
    ppc_fp_available_inline(cpu, 0x8009F5E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x8009F5E4u);   /* psq_l f4, 24(r4), 0, 0 */
label_8009F5E8:;
    cpu->gpr[28] = cpu->gpr[28] + 48u;   /* addi r28,r28,48 */
label_8009F5EC:;
    ppc_fp_available_inline(cpu, 0x8009F5EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x8009F5ECu);   /* psq_l f5, 32(r4), 0, 0 */
label_8009F5F0:;
    ppc_fp_available_inline(cpu, 0x8009F5F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x8009F5F0u);   /* psq_l f6, 40(r4), 0, 0 */
label_8009F5F4:;
    ppc_fp_available_inline(cpu, 0x8009F5F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x8009F5F4u);   /* psq_l f1, 0(r4), 0, 0 */
label_8009F5F8:;
    ppc_fp_available_inline(cpu, 0x8009F5F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8009F5F8u);   /* psq_st f1, 0(r3), 0, 0 */
label_8009F5FC:;
    ppc_fp_available_inline(cpu, 0x8009F5FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x8009F5FCu);   /* psq_st f2, 8(r3), 0, 0 */
label_8009F600:;
    ppc_fp_available_inline(cpu, 0x8009F600);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x8009F600u);   /* psq_st f3, 16(r3), 0, 0 */
label_8009F604:;
    ppc_fp_available_inline(cpu, 0x8009F604);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x8009F604u);   /* psq_st f4, 24(r3), 0, 0 */
label_8009F608:;
    ppc_fp_available_inline(cpu, 0x8009F608);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x8009F608u);   /* psq_st f5, 32(r3), 0, 0 */
label_8009F60C:;
    ppc_fp_available_inline(cpu, 0x8009F60C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x8009F60Cu);   /* psq_st f6, 40(r3), 0, 0 */
label_8009F610:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)56);   /* lwz r0,56(r31) */
label_8009F614:;
    { u32 val_a = (u32)(cpu->gpr[27]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r27, r0 */
label_8009F618:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009F574u;   /* loop yield: hand the head back */
        goto label_8009F574;
    }   /* 12, 0, 0x8009F574 */
label_8009F61C:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)80);   /* lwz r0,80(r31) */
label_8009F620:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_8009F624:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
label_8009F628:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 24);   /* mulli r0, r0, 24 */
label_8009F62C:;
    cpu->gpr[4] = cpu->gpr[4] + 348u;   /* addi r4,r4,348 */
label_8009F630:;
    cpu->gpr[5] = cpu->gpr[31] + cpu->gpr[0];   /* add r5, r31, r0 */
label_8009F634:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)376);   /* lwz r5,376(r5) */
label_8009F638:;
    cpu->lr = 0x8009F63Cu;   /* continuation of the call at 8009F638 */
    return 0x80091684u;
}

u32 tls_native_fn_8009F63C(CPUState* cpu) {
    goto label_8009F63C;   /* the region is a graph: enter at the row's pc */
label_8009F63C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)4);   /* lwz r3,4(r30) */
label_8009F640:;
    cpu->gpr[0] = cpu->gpr[3] + 16u;   /* addi r0,r3,16 */
label_8009F644:;
    { u32 val_a = (u32)(cpu->gpr[31]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r31, r0 */
label_8009F648:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009F670;   /* 4, 2, 0x8009F670 */
label_8009F64C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)124);   /* lwz r4,124(r30) */
label_8009F650:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_8009F654:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009F670;   /* 12, 2, 0x8009F670 */
label_8009F658:;
    cpu->gpr[5] = cpu->gpr[1] + 8u;   /* addi r5,r1,8 */
label_8009F65C:;
    ppc_fp_available_inline(cpu, 0x8009F65C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)116, false, 0u, false, 0x8009F65Cu);   /* psq_l f1, 116(r30), 0, 0 */
label_8009F660:;
    ppc_fp_available_inline(cpu, 0x8009F660);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x8009F660u);   /* psq_st f1, 0(r5), 0, 0 */
label_8009F664:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_8009F668:;
    ppc_fp_available_inline(cpu, 0x8009F668);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)112);   /* lfs f1,112(r30) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8009F66C:;
    cpu->lr = 0x8009F670u;   /* continuation of the call at 8009F66C */
    return 0x800954DCu;
label_8009F670:;
    cpu->gpr[11] = cpu->gpr[1] + 192u;   /* addi r11,r1,192 */
label_8009F674:;
    cpu->lr = 0x8009F678u;   /* continuation of the call at 8009F674 */
    return 0x80695EF8u;
}

u32 tls_native_fn_8009F670(CPUState* cpu) {
    cpu->gpr[11] = cpu->gpr[1] + 192u;   /* addi r11,r1,192 */
    cpu->lr = 0x8009F678u;
    return 0x80695EF8u;
}

u32 tls_native_fn_8009F678(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)196);   /* lwz r0,196(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 192u;   /* addi r1,r1,192 */
    return cpu->lr;   /* blr */
}
