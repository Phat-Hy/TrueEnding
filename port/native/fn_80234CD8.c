/* Port of font_renderString (0x80234CD8, game_res_font.c) - 91 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80234CD8  tls_native_fn_80234CD8  pc  none  0x80695E94	0x80234CFC   # piece 0
// PORT-ROW: 0x80234CFC  tls_native_fn_80234CFC  pc  none   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x80234D40  tls_native_fn_80234D40  pc  none  yield:0x80234D94,yield:0x80234DA0   # piece 2 (returns cpu->lr)
// PORT-ROW: 0x80234DBC  tls_native_fn_80234DBC  pc  none  0x805F9940	0x80234E0C   # piece 3
// PORT-ROW: 0x80234E0C  tls_native_fn_80234E0C  pc  none  0x805F9940	0x80234E30   # piece 4
// PORT-ROW: 0x80234E30  tls_native_fn_80234E30  pc  none  0x805F9940	0x80234E54   # piece 5
// PORT-ROW: 0x80234E54  tls_native_fn_80234E54  pc  none   # piece 6 (returns cpu->lr)
// PORT-ROW: 0x80234EB8  tls_native_fn_80234EB8  pc  none  dyn   # piece 7 (indirect exit: the body returns the target it computes)
// PORT-ROW: 0x80234F8C  tls_native_fn_80234F8C  pc  none  dyn   # piece 8 (indirect exit: the body returns the target it computes)
// PORT-ROW: 0x8023506C  tls_native_fn_8023506C  pc  none  0x80076760	0x8023507C   # piece 9
// PORT-ROW: 0x8023507C  tls_native_fn_8023507C  pc  none  0x80076760	0x80235090   # piece 10
// PORT-ROW: 0x80235090  tls_native_fn_80235090  pc  none  0x80076760	0x802350A0   # piece 11
// PORT-ROW: 0x802350A0  tls_native_fn_802350A0  pc  none  0x80615D20	0x802350A8   # piece 12
// PORT-ROW: 0x802350A8  tls_native_fn_802350A8  pc  none  0x80613BB0	0x802350B0   # piece 13
// PORT-ROW: 0x802350B0  tls_native_fn_802350B0  pc  none  0x806179E0	0x802350B8   # piece 14
// PORT-ROW: 0x802350B8  tls_native_fn_802350B8  pc  none  0x80617880	0x802350CC   # piece 15
// PORT-ROW: 0x802350CC  tls_native_fn_802350CC  pc  none  0x806173E0	0x802350E4   # piece 16
// PORT-ROW: 0x802350E4  tls_native_fn_802350E4  pc  none  0x80617420	0x802350FC   # piece 17
// PORT-ROW: 0x802350FC  tls_native_fn_802350FC  pc  none  0x80617460	0x80235118   # piece 18
// PORT-ROW: 0x80235118  tls_native_fn_80235118  pc  none  0x806174C0	0x80235134   # piece 19
// PORT-ROW: 0x80235134  tls_native_fn_80235134  pc  none  0x80617650	0x80235140   # piece 20
// PORT-ROW: 0x80235140  tls_native_fn_80235140  pc  none  0x806176A0	0x8023514C   # piece 21
// PORT-ROW: 0x8023514C  tls_native_fn_8023514C  pc  none  0x80617220	0x80235154   # piece 22
// PORT-ROW: 0x80235154  tls_native_fn_80235154  pc  none  0x80617880	0x80235168   # piece 23
// PORT-ROW: 0x80235168  tls_native_fn_80235168  pc  none  0x806173E0	0x80235180   # piece 24
// PORT-ROW: 0x80235180  tls_native_fn_80235180  pc  none  0x80617420	0x80235198   # piece 25
// PORT-ROW: 0x80235198  tls_native_fn_80235198  pc  none  0x80617460	0x802351B4   # piece 26
// PORT-ROW: 0x802351B4  tls_native_fn_802351B4  pc  none  0x806174C0	0x802351D0   # piece 27
// PORT-ROW: 0x802351D0  tls_native_fn_802351D0  pc  none  0x80617650	0x802351DC   # piece 28
// PORT-ROW: 0x802351DC  tls_native_fn_802351DC  pc  none  0x806176A0	0x802351E8   # piece 29
// PORT-ROW: 0x802351E8  tls_native_fn_802351E8  pc  none  0x80617220	0x802351F0   # piece 30
// PORT-ROW: 0x802351F0  tls_native_fn_802351F0  pc  none  0x80617730	0x80235208   # piece 31
// PORT-ROW: 0x80235208  tls_native_fn_80235208  pc  none  0x806176F0	0x80235218   # piece 32
// PORT-ROW: 0x80235218  tls_native_fn_80235218  pc  none  0x80615B60	0x80235240   # piece 33
// PORT-ROW: 0x80235240  tls_native_fn_80235240  pc  none  0x80615D50	0x80235260   # piece 34
// PORT-ROW: 0x80235260  tls_native_fn_80235260  pc  none  0x80613960	0x8023527C   # piece 35
// PORT-ROW: 0x8023527C  tls_native_fn_8023527C  pc  none  0x80613960	0x80235298   # piece 36
// PORT-ROW: 0x80235298  tls_native_fn_80235298  pc  none  0x80618350	0x802352DC   # piece 37
// PORT-ROW: 0x802352DC  tls_native_fn_802352DC  pc  none  0x80618400	0x802352E4   # piece 38
// PORT-ROW: 0x802352E4  tls_native_fn_802352E4  pc  none  0x806134E0	0x802352E8   # piece 39
// PORT-ROW: 0x802352E8  tls_native_fn_802352E8  pc  none  0x80612E80	0x802352F4   # piece 40
// PORT-ROW: 0x802352F4  tls_native_fn_802352F4  pc  none  0x80612E80	0x80235300   # piece 41
// PORT-ROW: 0x80235300  tls_native_fn_80235300  pc  none  0x80613520	0x80235318   # piece 42
// PORT-ROW: 0x80235318  tls_native_fn_80235318  pc  none  0x80613520	0x80235330   # piece 43
// PORT-ROW: 0x80235330  tls_native_fn_80235330  pc  none  0x800C2448	0x80235340   # piece 44
// PORT-ROW: 0x80235340  tls_native_fn_80235340  pc  none  0x80079994	0x8023534C   # piece 45
// PORT-ROW: 0x8023534C  tls_native_fn_8023534C  pc  none  0x80615AE0	0x80235358   # piece 46
// PORT-ROW: 0x80235358  tls_native_fn_80235358  pc  none  0x805F8CA0	0x80235398   # piece 47
// PORT-ROW: 0x80235398  tls_native_fn_80235398  pc  none  0x805F8C50	0x802353D8   # piece 48
// PORT-ROW: 0x802353D8  tls_native_fn_802353D8  pc  none  0x806183A0	0x802353E4   # piece 49
// PORT-ROW: 0x802353E4  tls_native_fn_802353E4  pc  none   # piece 50 (returns cpu->lr)
// PORT-ROW: 0x802354B0  tls_native_fn_802354B0  pc  none  0x806134E0	0x802354B4   # piece 51
// PORT-ROW: 0x802354B4  tls_native_fn_802354B4  pc  none  0x80612E80	0x802354C0   # piece 52
// PORT-ROW: 0x802354C0  tls_native_fn_802354C0  pc  none  0x80612E80	0x802354CC   # piece 53
// PORT-ROW: 0x802354CC  tls_native_fn_802354CC  pc  none  0x80613520	0x802354E4   # piece 54
// PORT-ROW: 0x802354E4  tls_native_fn_802354E4  pc  none  0x80613520	0x802354FC   # piece 55
// PORT-ROW: 0x802354FC  tls_native_fn_802354FC  pc  none   # piece 56 (returns cpu->lr)
// PORT-ROW: 0x80235524  tls_native_fn_80235524  pc  none  0x80613BB0	0x8023552C   # piece 57
// PORT-ROW: 0x8023552C  tls_native_fn_8023552C  pc  none   # piece 58 (returns cpu->lr)
// PORT-ROW: 0x80235544  tls_native_fn_80235544  pc  none  0x80613BB0	0x8023554C   # piece 59
// PORT-ROW: 0x8023554C  tls_native_fn_8023554C  pc  none  0x80076760	0x8023556C   # piece 60
// PORT-ROW: 0x8023556C  tls_native_fn_8023556C  pc  none  0x80076760	0x8023557C   # piece 61
// PORT-ROW: 0x8023557C  tls_native_fn_8023557C  pc  none  0x80076760	0x80235590   # piece 62
// PORT-ROW: 0x80235590  tls_native_fn_80235590  pc  none   # piece 63 (returns cpu->lr)
// PORT-ROW: 0x802355F8  tls_native_fn_802355F8  pc  none  0x800763C0	0x80235608   # piece 64
// PORT-ROW: 0x80235608  tls_native_fn_80235608  pc  none   # piece 65 (returns cpu->lr)
// PORT-ROW: 0x80235634  tls_native_fn_80235634  pc  none   # piece 66 (returns cpu->lr)
// PORT-ROW: 0x80235650  tls_native_fn_80235650  pc  none   # piece 67 (returns cpu->lr)
// PORT-ROW: 0x80235694  tls_native_fn_80235694  pc  none  0x80615D50	0x802356B4   # piece 68
// PORT-ROW: 0x802356B4  tls_native_fn_802356B4  pc  none  0x806134E0	0x802356B8   # piece 69
// PORT-ROW: 0x802356B8  tls_native_fn_802356B8  pc  none  0x80612E80	0x802356C4   # piece 70
// PORT-ROW: 0x802356C4  tls_native_fn_802356C4  pc  none  0x80612E80	0x802356D0   # piece 71
// PORT-ROW: 0x802356D0  tls_native_fn_802356D0  pc  none  0x80612E80	0x802356DC   # piece 72
// PORT-ROW: 0x802356DC  tls_native_fn_802356DC  pc  none  0x80613520	0x802356F4   # piece 73
// PORT-ROW: 0x802356F4  tls_native_fn_802356F4  pc  none  0x80613520	0x8023570C   # piece 74
// PORT-ROW: 0x8023570C  tls_native_fn_8023570C  pc  none  0x80613520	0x80235724   # piece 75
// PORT-ROW: 0x80235724  tls_native_fn_80235724  pc  none  0x80076760	0x80235744   # piece 76
// PORT-ROW: 0x80235744  tls_native_fn_80235744  pc  none  0x80076760	0x80235754   # piece 77
// PORT-ROW: 0x80235754  tls_native_fn_80235754  pc  none  0x80076760	0x80235768   # piece 78
// PORT-ROW: 0x80235768  tls_native_fn_80235768  pc  none   # piece 79 (returns cpu->lr)
// PORT-ROW: 0x802357D0  tls_native_fn_802357D0  pc  none  0x800763C0	0x802357E0   # piece 80
// PORT-ROW: 0x802357E0  tls_native_fn_802357E0  pc  none   # piece 81 (returns cpu->lr)
// PORT-ROW: 0x8023580C  tls_native_fn_8023580C  pc  none   # piece 82 (returns cpu->lr)
// PORT-ROW: 0x80235828  tls_native_fn_80235828  pc  none  0x805F8CA0	0x80235864   # piece 83
// PORT-ROW: 0x80235864  tls_native_fn_80235864  pc  none  0x805F8C50	0x802358A0   # piece 84
// PORT-ROW: 0x802358A0  tls_native_fn_802358A0  pc  none  0x806183A0	0x802358AC   # piece 85
// PORT-ROW: 0x802358AC  tls_native_fn_802358AC  pc  none   # piece 86 (returns cpu->lr)
// PORT-ROW: 0x8023590C  tls_native_fn_8023590C  pc  none  yield:0x80235420,yield:0x8023542C   # piece 87 (returns cpu->lr)
// PORT-ROW: 0x80235918  tls_native_fn_80235918  pc  none  yield:0x80235420,yield:0x8023542C   # piece 88 (returns cpu->lr)
// PORT-ROW: 0x80235940  tls_native_fn_80235940  pc  none  0x80695EE0	0x80235958   # piece 89
// PORT-ROW: 0x80235958  tls_native_fn_80235958  pc  none  ret:484   # piece 90 (returns the caller's lr from r1+484 - 4 columns?)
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

u32 tls_native_fn_80234CD8(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-480; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -480(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)484, cpu->gpr[0]);   /* stw r0,484(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 448u;   /* addi r11,r1,448 */
    ppc_fp_available_inline(cpu, 0x80234CE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)464, cpu->fpr[31]);   /* stfd f31,464(r1) */
    ppc_fp_available_inline(cpu, 0x80234CEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)472, false, 0u, false, 0x80234CECu);   /* psq_st f31, 472(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80234CF0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)448, cpu->fpr[30]);   /* stfd f30,448(r1) */
    ppc_fp_available_inline(cpu, 0x80234CF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)456, false, 0u, false, 0x80234CF4u);   /* psq_st f30, 456(r1), 0, 0 */
    cpu->lr = 0x80234CFCu;
    return 0x80695E94u;
}

u32 tls_native_fn_80234CFC(CPUState* cpu) {
    goto label_80234CFC;   /* the region is a graph: enter at the row's pc */
label_80234CFC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25396);   /* lwz r0,-25396(r13) */
label_80234D00:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80234D04:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80234D14;   /* 4, 2, 0x80234D14 */
label_80234D08:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25380);   /* lwz r0,-25380(r13) */
label_80234D0C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80234D10:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80235940;   /* 12, 2, 0x80235940 */
label_80234D14:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25380);   /* lwz r5,-25380(r13) */
label_80234D18:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_80234D1C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80235014;   /* 12, 2, 0x80235014 */
label_80234D20:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25412);   /* lwz r3,-25412(r13) */
label_80234D24:;
    cpu->gpr[6] = 1024u;   /* li r6,1024 */
label_80234D28:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25384);   /* lwz r4,-25384(r13) */
label_80234D2C:;
    ppc_fp_available_inline(cpu, 0x80234D2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-25388);   /* lfs f1,-25388(r13) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_80234D30:;
    ppc_fp_available_inline(cpu, 0x80234D30);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-25392);   /* lfs f2,-25392(r13) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80234D34:;
    cpu->lr = 0x80234D38u;   /* the chunk's bl */
    goto label_80235AB0;   /* INLINED: the callee cannot return, so its code is in this region */
label_80235014:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25396);   /* lwz r0,-25396(r13) */
label_80235018:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8023501C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80235940;   /* 12, 2, 0x80235940 */
label_80235020:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r3,16(r1) */
label_80235024:;
    cpu->gpr[7] = 4u;   /* li r7,4 */
label_80235028:;
    cpu->gpr[0] = 5u;   /* li r0,5 */
label_8023502C:;
    cpu->gpr[5] = 2u;   /* li r5,2 */
label_80235030:;
    cpu->gpr[6] = cpu->gpr[3] & 0x7FFFFFFFu;   /* rlwinm r6,r3,0,1,31 */
label_80235034:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
label_80235038:;
    cpu->gpr[6] = cpu->gpr[6] | 0x70000000u;   /* oris r6, r6, 0x7000 */
label_8023503C:;
    cpu->gpr[4] = cpu->gpr[1] + 16u;   /* addi r4,r1,16 */
label_80235040:;
    cpu->gpr[6] = cpu->gpr[6] & 0xF00FFFFFu;   /* rlwinm r6,r6,0,12,3 */
label_80235044:;
    cpu->gpr[6] = cpu->gpr[6] | 0x00080000u;   /* oris r6, r6, 0x0008 */
label_80235048:;
    { u32 rot = tls_rotl32(cpu->gpr[7], 16u);
      cpu->gpr[6] = (cpu->gpr[6] & 0xFFF8FFFFu) | (rot & 0x00070000u); }   /* rlwimi r6, r7, 16, 13, 15 */
label_8023504C:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 13u);
      cpu->gpr[6] = (cpu->gpr[6] & 0xFFFF1FFFu) | (rot & 0x0000E000u); }   /* rlwimi r6, r0, 13, 16, 18 */
label_80235050:;
    cpu->gpr[0] = cpu->gpr[6] | 0x00001000u;   /* ori r0, r6, 0x1000 */
label_80235054:;
    cpu->gpr[0] = cpu->gpr[0] & 0xFFFFF7FFu;   /* rlwinm r0,r0,0,21,19 */
label_80235058:;
    cpu->gpr[0] = cpu->gpr[0] | 0x00000400u;   /* ori r0, r0, 0x0400 */
label_8023505C:;
    { u32 rot = tls_rotl32(cpu->gpr[5], 7u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xFFFFFC7Fu) | (rot & 0x00000380u); }   /* rlwimi r0, r5, 7, 22, 24 */
label_80235060:;
    cpu->gpr[0] = cpu->gpr[0] | 0x00000070u;   /* ori r0, r0, 0x0070 */
label_80235064:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[0]);   /* stw r0,16(r1) */
label_80235068:;
    cpu->lr = 0x8023506Cu;   /* continuation of the call at 80235068 */
    return 0x80076A28u;
label_80235940:;
    cpu->gpr[11] = cpu->gpr[1] + 448u;   /* addi r11,r1,448 */
label_80235944:;
    ppc_fp_available_inline(cpu, 0x80235944);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)472, false, 0u, false, 0x80235944u);   /* psq_l f31, 472(r1), 0, 0 */
label_80235948:;
    ppc_fp_available_inline(cpu, 0x80235948);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)464);   /* lfd f31,464(r1) */
label_8023594C:;
    ppc_fp_available_inline(cpu, 0x8023594C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)456, false, 0u, false, 0x8023594Cu);   /* psq_l f30, 456(r1), 0, 0 */
label_80235950:;
    ppc_fp_available_inline(cpu, 0x80235950);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)448);   /* lfd f30,448(r1) */
label_80235954:;
    cpu->lr = 0x80235958u;   /* continuation of the call at 80235954 */
    return 0x80695EE0u;
label_80235AB0:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-80; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -80(r1) */
label_80235AB4:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80235AB8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[0]);   /* stw r0,84(r1) */
label_80235ABC:;
    ppc_fp_available_inline(cpu, 0x80235ABC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->fpr[31]);   /* stfd f31,64(r1) */
label_80235AC0:;
    ppc_fp_available_inline(cpu, 0x80235AC0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x80235AC0u);   /* psq_st f31, 72(r1), 0, 0 */
label_80235AC4:;
    ppc_fp_available_inline(cpu, 0x80235AC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = cpu->fpr[2];   /* fmr f31, f2 */
label_80235AC8:;
    ppc_fp_available_inline(cpu, 0x80235AC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->fpr[30]);   /* stfd f30,48(r1) */
label_80235ACC:;
    ppc_fp_available_inline(cpu, 0x80235ACC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)56, false, 0u, false, 0x80235ACCu);   /* psq_st f30, 56(r1), 0, 0 */
label_80235AD0:;
    ppc_fp_available_inline(cpu, 0x80235AD0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = cpu->fpr[1];   /* fmr f30, f1 */
label_80235AD4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)44, cpu->gpr[31]);   /* stw r31,44(r1) */
label_80235AD8:;
    cpu->gpr[31] = cpu->gpr[6];   /* or r31, r6, r6 */
label_80235ADC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)40, cpu->gpr[30]);   /* stw r30,40(r1) */
label_80235AE0:;
    cpu->gpr[30] = cpu->gpr[5];   /* or r30, r5, r5 */
label_80235AE4:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[6], 2) & 0xFFFFFFFCu;   /* rlwinm r5, r6, 2, 0, 29 */
label_80235AE8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[29]);   /* stw r29,36(r1) */
label_80235AEC:;
    cpu->gpr[29] = cpu->gpr[4];   /* or r29, r4, r4 */
label_80235AF0:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80235AF4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->gpr[28]);   /* stw r28,32(r1) */
label_80235AF8:;
    cpu->gpr[28] = cpu->gpr[3];   /* or r28, r3, r3 */
label_80235AFC:;
    cpu->lr = 0x80235B00u;   /* continuation of the call at 80235AFC */
    return 0x80006648u;
}

u32 tls_native_fn_80234D40(CPUState* cpu) {
    goto label_80234D40;   /* the region is a graph: enter at the row's pc */
label_80234D40:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_80234D44:;
    cpu->gpr[28] = 0u;   /* li r28,0 */
label_80234D48:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)2388);   /* lwz r0,2388(r3) */
label_80234D4C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80234D50:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80234D7C;   /* 12, 2, 0x80234D7C */
label_80234D54:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[3] + 0x00010000u;   /* addis r4,r3,1 */
label_80234D58:;
    cpu->gpr[3] = 4096u;   /* li r3,4096 */
label_80234D5C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-30372);   /* lwz r4,-30372(r4) */
label_80234D60:;
    cpu->gpr[0] = cpu->gpr[4] + 4294963200u;   /* addi r0,r4,-4096 */
label_80234D64:;
    cpu->gpr[3] = cpu->gpr[4] | ~cpu->gpr[3];   /* orc r3, r4, r3 */
label_80234D68:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 31) & 0x7FFFFFFFu;   /* rlwinm r0, r0, 31, 1, 31 */
label_80234D6C:;
    cpu->gpr[0] = cpu->gpr[3] - cpu->gpr[0];   /* subf r0, r0, r3 */
label_80234D70:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm. r0, r0, 1, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80234D74:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80234D7C;   /* 4, 2, 0x80234D7C */
label_80234D78:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[28] = 1u;   /* li r28,1 */
label_80234D7C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_80234D80:;
    cpu->gpr[24] = 0u;   /* li r24,0 */
label_80234D84:;
    cpu->gpr[25] = cpu->gpr[1] + 68u;   /* addi r25,r1,68 */
label_80234D88:;
    cpu->gpr[30] = 1023u;   /* li r30,1023 */
label_80234D8C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)2388, cpu->gpr[24]);   /* stw r24,2388(r3) */
label_80234D90:;
    cpu->gpr[23] = 4092u;   /* li r23,4092 */
label_80234D94:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25412);   /* lwz r3,-25412(r13) */
label_80234D98:;
    cpu->gpr[27] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[23]);   /* lwzx r27, r3, r23 */
label_80234D9C:;
    goto label_80234FF8;   /* b 0x80234FF8 */
label_80234DA0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)12);   /* lwz r29,12(r27) */
label_80234DA4:;
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_80234DA8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80234FF4;   /* 12, 2, 0x80234FF4 */
label_80234DAC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x80234DAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)80);   /* lfs f1,80(r27) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_80234DB0:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_80234DB4:;
    ppc_fp_available_inline(cpu, 0x80234DB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)84);   /* lfs f2,84(r27) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_80234DB8:;
    cpu->lr = 0x80234DBCu;   /* continuation of the call at 80234DB8 */
    return 0x80094F14u;
label_80234FF4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[27] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lwz r27,4(r27) */
label_80234FF8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r27, 0 */
label_80234FFC:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80234DA0u;   /* loop yield: hand the head back */
        goto label_80234DA0;
    }   /* 4, 2, 0x80234DA0 */
label_80235000:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u64 tls_res = (u64)cpu->gpr[30] + (u64)(u32)(s32)-1u;
      cpu->gpr[30] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r30, r30, -1 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[30]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80235004:;
    cpu->gpr[23] = cpu->gpr[23] + 4294967292u;   /* addi r23,r23,-4 */
label_80235008:;
    if ((cpu->cr & 0x80000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80234D94u;   /* loop yield: hand the head back */
        goto label_80234D94;
    }   /* 4, 0, 0x80234D94 */
label_8023500C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_80235010:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)2388, cpu->gpr[28]);   /* stw r28,2388(r3) */
label_80235014:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25396);   /* lwz r0,-25396(r13) */
label_80235018:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8023501C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80235940;   /* 12, 2, 0x80235940 */
label_80235020:;
    cpu->downcount -= 19u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r3,16(r1) */
label_80235024:;
    cpu->gpr[7] = 4u;   /* li r7,4 */
label_80235028:;
    cpu->gpr[0] = 5u;   /* li r0,5 */
label_8023502C:;
    cpu->gpr[5] = 2u;   /* li r5,2 */
label_80235030:;
    cpu->gpr[6] = cpu->gpr[3] & 0x7FFFFFFFu;   /* rlwinm r6,r3,0,1,31 */
label_80235034:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
label_80235038:;
    cpu->gpr[6] = cpu->gpr[6] | 0x70000000u;   /* oris r6, r6, 0x7000 */
label_8023503C:;
    cpu->gpr[4] = cpu->gpr[1] + 16u;   /* addi r4,r1,16 */
label_80235040:;
    cpu->gpr[6] = cpu->gpr[6] & 0xF00FFFFFu;   /* rlwinm r6,r6,0,12,3 */
label_80235044:;
    cpu->gpr[6] = cpu->gpr[6] | 0x00080000u;   /* oris r6, r6, 0x0008 */
label_80235048:;
    { u32 rot = tls_rotl32(cpu->gpr[7], 16u);
      cpu->gpr[6] = (cpu->gpr[6] & 0xFFF8FFFFu) | (rot & 0x00070000u); }   /* rlwimi r6, r7, 16, 13, 15 */
label_8023504C:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 13u);
      cpu->gpr[6] = (cpu->gpr[6] & 0xFFFF1FFFu) | (rot & 0x0000E000u); }   /* rlwimi r6, r0, 13, 16, 18 */
label_80235050:;
    cpu->gpr[0] = cpu->gpr[6] | 0x00001000u;   /* ori r0, r6, 0x1000 */
label_80235054:;
    cpu->gpr[0] = cpu->gpr[0] & 0xFFFFF7FFu;   /* rlwinm r0,r0,0,21,19 */
label_80235058:;
    cpu->gpr[0] = cpu->gpr[0] | 0x00000400u;   /* ori r0, r0, 0x0400 */
label_8023505C:;
    { u32 rot = tls_rotl32(cpu->gpr[5], 7u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xFFFFFC7Fu) | (rot & 0x00000380u); }   /* rlwimi r0, r5, 7, 22, 24 */
label_80235060:;
    cpu->gpr[0] = cpu->gpr[0] | 0x00000070u;   /* ori r0, r0, 0x0070 */
label_80235064:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[0]);   /* stw r0,16(r1) */
label_80235068:;
    cpu->lr = 0x8023506Cu;   /* continuation of the call at 80235068 */
    return 0x80076A28u;
label_80235940:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 448u;   /* addi r11,r1,448 */
label_80235944:;
    ppc_fp_available_inline(cpu, 0x80235944);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)472, false, 0u, false, 0x80235944u);   /* psq_l f31, 472(r1), 0, 0 */
label_80235948:;
    ppc_fp_available_inline(cpu, 0x80235948);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)464);   /* lfd f31,464(r1) */
label_8023594C:;
    ppc_fp_available_inline(cpu, 0x8023594C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)456, false, 0u, false, 0x8023594Cu);   /* psq_l f30, 456(r1), 0, 0 */
label_80235950:;
    ppc_fp_available_inline(cpu, 0x80235950);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)448);   /* lfd f30,448(r1) */
label_80235954:;
    cpu->lr = 0x80235958u;   /* continuation of the call at 80235954 */
    return 0x80695EE0u;
}

u32 tls_native_fn_80234DBC(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x80234DBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[27] + (u32)(s32)24, false, 0u, false, 0x80234DBCu);   /* psq_l f2, 24(r27), 0, 0 */
    cpu->gpr[3] = cpu->gpr[1] + 32u;   /* addi r3,r1,32 */
    ppc_fp_available_inline(cpu, 0x80234DC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[27] + (u32)(s32)32, false, 0u, false, 0x80234DC4u);   /* psq_l f3, 32(r27), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80234DC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[27] + (u32)(s32)40, false, 0u, false, 0x80234DC8u);   /* psq_l f4, 40(r27), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80234DCC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[27] + (u32)(s32)48, false, 0u, false, 0x80234DCCu);   /* psq_l f5, 48(r27), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80234DD0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[27] + (u32)(s32)56, false, 0u, false, 0x80234DD0u);   /* psq_l f6, 56(r27), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80234DD4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[27] + (u32)(s32)16, false, 0u, false, 0x80234DD4u);   /* psq_l f1, 16(r27), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80234DD8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)8, false, 0u, false, 0x80234DD8u);   /* psq_st f1, 8(r29), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80234DDC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[29] + (u32)(s32)16, false, 0u, false, 0x80234DDCu);   /* psq_st f2, 16(r29), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80234DE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[29] + (u32)(s32)24, false, 0u, false, 0x80234DE0u);   /* psq_st f3, 24(r29), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80234DE4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[29] + (u32)(s32)32, false, 0u, false, 0x80234DE4u);   /* psq_st f4, 32(r29), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80234DE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[29] + (u32)(s32)40, false, 0u, false, 0x80234DE8u);   /* psq_st f5, 40(r29), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80234DEC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[29] + (u32)(s32)48, false, 0u, false, 0x80234DECu);   /* psq_st f6, 48(r29), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80234DF0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)56);   /* lfs f8,56(r27) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x80234DF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)40);   /* lfs f7,40(r27) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x80234DF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)24);   /* lfs f0,24(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x80234DFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[0]);   /* stfs f0,32(r1) */
    ppc_fp_available_inline(cpu, 0x80234E00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[7]);   /* stfs f7,36(r1) */
    ppc_fp_available_inline(cpu, 0x80234E04);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[8]);   /* stfs f8,40(r1) */
    cpu->lr = 0x80234E0Cu;
    return 0x805F9940u;
}

u32 tls_native_fn_80234E0C(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x80234E0C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)52);   /* lfs f8,52(r27) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x80234E10);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = cpu->fpr[1];   /* fmr f30, f1 */
    ppc_fp_available_inline(cpu, 0x80234E14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)36);   /* lfs f7,36(r27) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 44u;   /* addi r3,r1,44 */
    ppc_fp_available_inline(cpu, 0x80234E1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)20);   /* lfs f0,20(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x80234E20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[0]);   /* stfs f0,44(r1) */
    ppc_fp_available_inline(cpu, 0x80234E24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[7]);   /* stfs f7,48(r1) */
    ppc_fp_available_inline(cpu, 0x80234E28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[8]);   /* stfs f8,52(r1) */
    cpu->lr = 0x80234E30u;
    return 0x805F9940u;
}

u32 tls_native_fn_80234E30(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x80234E30);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)48);   /* lfs f8,48(r27) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x80234E34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = cpu->fpr[1];   /* fmr f31, f1 */
    ppc_fp_available_inline(cpu, 0x80234E38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)32);   /* lfs f7,32(r27) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 56u;   /* addi r3,r1,56 */
    ppc_fp_available_inline(cpu, 0x80234E40);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)16);   /* lfs f0,16(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x80234E44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)56, (f32)cpu->fpr[0]);   /* stfs f0,56(r1) */
    ppc_fp_available_inline(cpu, 0x80234E48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)60, (f32)cpu->fpr[7]);   /* stfs f7,60(r1) */
    ppc_fp_available_inline(cpu, 0x80234E4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)64, (f32)cpu->fpr[8]);   /* stfs f8,64(r1) */
    cpu->lr = 0x80234E54u;
    return 0x805F9940u;
}

u32 tls_native_fn_80234E54(CPUState* cpu) {
    goto label_80234E54;   /* the region is a graph: enter at the row's pc */
label_80234E54:;
    ppc_fp_available_inline(cpu, 0x80234E54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 7u, 31u);   /* frsp f7, f31 */
label_80234E58:;
    ppc_fp_available_inline(cpu, 0x80234E58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)20, (f32)cpu->fpr[1]);   /* stfs f1,20(r1) */
label_80234E5C:;
    ppc_fp_available_inline(cpu, 0x80234E5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 0u, 30u);   /* frsp f0, f30 */
label_80234E60:;
    ppc_fp_available_inline(cpu, 0x80234E60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)24, (f32)cpu->fpr[31]);   /* stfs f31,24(r1) */
label_80234E64:;
    ppc_fp_available_inline(cpu, 0x80234E64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[7], cpu->fpr[0], true);   /* fcmpo cr0, f7, f0 */
label_80234E68:;
    ppc_fp_available_inline(cpu, 0x80234E68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[30]);   /* stfs f30,28(r1) */
label_80234E6C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80234E74;   /* 4, 1, 0x80234E74 */
label_80234E70:;
    goto label_80234E78;   /* b 0x80234E78 */
label_80234E74:;
    ppc_fp_available_inline(cpu, 0x80234E74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[7] = cpu->fpr[0];   /* fmr f7, f0 */
label_80234E78:;
    ppc_fp_available_inline(cpu, 0x80234E78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lfs f8,20(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
label_80234E7C:;
    ppc_fp_available_inline(cpu, 0x80234E7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[8], cpu->fpr[7], true);   /* fcmpo cr0, f8, f7 */
label_80234E80:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80234E88;   /* 4, 1, 0x80234E88 */
label_80234E84:;
    goto label_80234EA0;   /* b 0x80234EA0 */
label_80234E88:;
    ppc_fp_available_inline(cpu, 0x80234E88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lfs f8,24(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
label_80234E8C:;
    ppc_fp_available_inline(cpu, 0x80234E8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lfs f0,28(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80234E90:;
    ppc_fp_available_inline(cpu, 0x80234E90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[8], cpu->fpr[0], true);   /* fcmpo cr0, f8, f0 */
label_80234E94:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80234E9C;   /* 4, 1, 0x80234E9C */
label_80234E98:;
    goto label_80234EA0;   /* b 0x80234EA0 */
label_80234E9C:;
    ppc_fp_available_inline(cpu, 0x80234E9C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[8] = cpu->fpr[0];   /* fmr f8, f0 */
label_80234EA0:;
    ppc_fp_available_inline(cpu, 0x80234EA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[29] + (u32)(s32)84, (f32)cpu->fpr[8]);   /* stfs f8,84(r29) */
label_80234EA4:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_80234EA8:;
    cpu->gpr[5] = cpu->gpr[1] + 68u;   /* addi r5,r1,68 */
label_80234EAC:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80234EB0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[24]);   /* stw r24,68(r1) */
label_80234EB4:;
    cpu->lr = 0x80234EB8u;   /* continuation of the call at 80234EB4 */
    return 0x800902C0u;
}

u32 tls_native_fn_80234EB8(CPUState* cpu) {
    goto label_80234EB8;   /* the region is a graph: enter at the row's pc */
label_80234EB8:;
    { s32 val_a = (s32)(cpu->gpr[25]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r25, 0 */
label_80234EBC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80234EF0;   /* 12, 2, 0x80234EF0 */
label_80234EC0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r3,68(r1) */
label_80234EC4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80234EC8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80234EF0;   /* 12, 2, 0x80234EF0 */
label_80234ECC:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r12,0(r3) */
label_80234ED0:;
    { s32 val_a = (s32)(cpu->gpr[12]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r12, 0 */
label_80234ED4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80234EEC;   /* 12, 2, 0x80234EEC */
label_80234ED8:;
    cpu->gpr[3] = cpu->gpr[25] + 4u;   /* addi r3,r25,4 */
label_80234EDC:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_80234EE0:;
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
label_80234EE4:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80234EE8:;
    cpu->lr = 0x80234EECu;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_80234EEC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[24]);   /* stw r24,68(r1) */
label_80234EF0:;
    ppc_fp_available_inline(cpu, 0x80234EF0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)64);   /* lfs f0,64(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80234EF4:;
    ppc_fp_available_inline(cpu, 0x80234EF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[29] + (u32)(s32)64, (f32)cpu->fpr[0]);   /* stfs f0,64(r29) */
label_80234EF8:;
    ppc_fp_available_inline(cpu, 0x80234EF8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)68);   /* lfs f0,68(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80234EFC:;
    ppc_fp_available_inline(cpu, 0x80234EFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[29] + (u32)(s32)68, (f32)cpu->fpr[0]);   /* stfs f0,68(r29) */
label_80234F00:;
    ppc_fp_available_inline(cpu, 0x80234F00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)72);   /* lfs f0,72(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80234F04:;
    ppc_fp_available_inline(cpu, 0x80234F04);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[29] + (u32)(s32)72, (f32)cpu->fpr[0]);   /* stfs f0,72(r29) */
label_80234F08:;
    ppc_fp_available_inline(cpu, 0x80234F08);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)76);   /* lfs f0,76(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_80234F0C:;
    ppc_fp_available_inline(cpu, 0x80234F0C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[29] + (u32)(s32)76, (f32)cpu->fpr[0]);   /* stfs f0,76(r29) */
label_80234F10:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lwz r8,8(r27) */
label_80234F14:;
    cpu->gpr[0] = cpu->gpr[8] & 0x00001F00u;   /* rlwinm r0,r8,0,19,23 */
label_80234F18:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(256u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0100 */
label_80234F1C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80234F44;   /* 12, 2, 0x80234F44 */
label_80234F20:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(512u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0200 */
label_80234F24:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80234F4C;   /* 12, 2, 0x80234F4C */
label_80234F28:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2048u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0800 */
label_80234F2C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80234F54;   /* 12, 2, 0x80234F54 */
label_80234F30:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1024u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0400 */
label_80234F34:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80234F5C;   /* 12, 2, 0x80234F5C */
label_80234F38:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4096u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x1000 */
label_80234F3C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80234F64;   /* 12, 2, 0x80234F64 */
label_80234F40:;
    goto label_80234F6C;   /* b 0x80234F6C */
label_80234F44:;
    cpu->gpr[4] = 13u;   /* li r4,13 */
label_80234F48:;
    goto label_80234F70;   /* b 0x80234F70 */
label_80234F4C:;
    cpu->gpr[4] = 9u;   /* li r4,9 */
label_80234F50:;
    goto label_80234F70;   /* b 0x80234F70 */
label_80234F54:;
    cpu->gpr[4] = 10u;   /* li r4,10 */
label_80234F58:;
    goto label_80234F70;   /* b 0x80234F70 */
label_80234F5C:;
    cpu->gpr[4] = 11u;   /* li r4,11 */
label_80234F60:;
    goto label_80234F70;   /* b 0x80234F70 */
label_80234F64:;
    cpu->gpr[4] = 12u;   /* li r4,12 */
label_80234F68:;
    goto label_80234F70;   /* b 0x80234F70 */
label_80234F6C:;
    cpu->gpr[4] = 3u;   /* li r4,3 */
label_80234F70:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[8], 28) & 0x00000001u;   /* rlwinm r0, r8, 28, 31, 31 */
label_80234F74:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_80234F78:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[8], 30) & 0x00000001u;   /* rlwinm r5, r8, 30, 31, 31 */
label_80234F7C:;
    cpu->gpr[7] = tls_rotl32(cpu->gpr[8], 25) & 0x00000001u;   /* rlwinm r7, r8, 25, 31, 31 */
label_80234F80:;
    cpu->gpr[6] = cpu->gpr[0] ^ 0x00000001u;   /* xori r6, r0, 0x0001 */
label_80234F84:;
    cpu->gpr[8] = tls_rotl32(cpu->gpr[8], 29) & 0x00000001u;   /* rlwinm r8, r8, 29, 31, 31 */
label_80234F88:;
    cpu->lr = 0x80234F8Cu;   /* continuation of the call at 80234F88 */
    return 0x80094D88u;
}

u32 tls_native_fn_80234F8C(CPUState* cpu) {
    goto label_80234F8C;   /* the region is a graph: enter at the row's pc */
label_80234F8C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_80234F90:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)760);   /* lwz r0,760(r3) */
label_80234F94:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_80234F98:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80234FAC;   /* 4, 2, 0x80234FAC */
label_80234F9C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)4);   /* lwz r0,4(r29) */
label_80234FA0:;
    cpu->gpr[0] = cpu->gpr[0] | 0x00001400u;   /* ori r0, r0, 0x1400 */
label_80234FA4:;
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r29) */
label_80234FA8:;
    goto label_80234FBC;   /* b 0x80234FBC */
label_80234FAC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)4);   /* lwz r0,4(r29) */
label_80234FB0:;
    cpu->gpr[0] = cpu->gpr[0] & 0xFFFFFBFFu;   /* rlwinm r0,r0,0,22,20 */
label_80234FB4:;
    cpu->gpr[0] = cpu->gpr[0] & 0xFFFFEFFFu;   /* rlwinm r0,r0,0,20,18 */
label_80234FB8:;
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r29) */
label_80234FBC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)88);   /* lwz r0,88(r27) */
label_80234FC0:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_80234FC4:;
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)476, cpu->gpr[0]);   /* stw r0,476(r29) */
label_80234FC8:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r12,0(r29) */
label_80234FCC:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
label_80234FD0:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[12] + (u32)(s32)24);   /* lwz r12,24(r12) */
label_80234FD4:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80234FD8:;
    cpu->lr = 0x80234FDCu;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
}

u32 tls_native_fn_8023506C(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->gpr[4] = 6u;   /* li r4,6 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x8023507Cu;
    return 0x80076760u;
}

u32 tls_native_fn_8023507C(CPUState* cpu) {
    cpu->gpr[22] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r22,-26592(r13) */
    cpu->gpr[4] = 4u;   /* li r4,4 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[3] = cpu->gpr[22];   /* or r3, r22, r22 */
    cpu->lr = 0x80235090u;
    return 0x80076760u;
}

u32 tls_native_fn_80235090(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[22];   /* or r3, r22, r22 */
    cpu->gpr[4] = 5u;   /* li r4,5 */
    cpu->gpr[5] = 5u;   /* li r5,5 */
    cpu->lr = 0x802350A0u;
    return 0x80076760u;
}

u32 tls_native_fn_802350A0(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x802350A8u;
    return 0x80615D20u;
}

u32 tls_native_fn_802350A8(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x802350B0u;
    return 0x80613BB0u;
}

u32 tls_native_fn_802350B0(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x802350B8u;
    return 0x806179E0u;
}

u32 tls_native_fn_802350B8(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->lr = 0x802350CCu;
    return 0x80617880u;
}

u32 tls_native_fn_802350CC(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 15u;   /* li r4,15 */
    cpu->gpr[5] = 8u;   /* li r5,8 */
    cpu->gpr[6] = 10u;   /* li r6,10 */
    cpu->gpr[7] = 15u;   /* li r7,15 */
    cpu->lr = 0x802350E4u;
    return 0x806173E0u;
}

u32 tls_native_fn_802350E4(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 7u;   /* li r4,7 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 5u;   /* li r6,5 */
    cpu->gpr[7] = 7u;   /* li r7,7 */
    cpu->lr = 0x802350FCu;
    return 0x80617420u;
}

u32 tls_native_fn_802350FC(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x80235118u;
    return 0x80617460u;
}

u32 tls_native_fn_80235118(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x80235134u;
    return 0x806174C0u;
}

u32 tls_native_fn_80235134(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 12u;   /* li r4,12 */
    cpu->lr = 0x80235140u;
    return 0x80617650u;
}

u32 tls_native_fn_80235140(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 28u;   /* li r4,28 */
    cpu->lr = 0x8023514Cu;
    return 0x806176A0u;
}

u32 tls_native_fn_8023514C(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x80235154u;
    return 0x80617220u;
}

u32 tls_native_fn_80235154(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->lr = 0x80235168u;
    return 0x80617880u;
}

u32 tls_native_fn_80235168(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 15u;   /* li r4,15 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 12u;   /* li r6,12 */
    cpu->gpr[7] = 15u;   /* li r7,15 */
    cpu->lr = 0x80235180u;
    return 0x806173E0u;
}

u32 tls_native_fn_80235180(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 7u;   /* li r4,7 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->gpr[7] = 7u;   /* li r7,7 */
    cpu->lr = 0x80235198u;
    return 0x80617420u;
}

u32 tls_native_fn_80235198(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x802351B4u;
    return 0x80617460u;
}

u32 tls_native_fn_802351B4(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x802351D0u;
    return 0x806174C0u;
}

u32 tls_native_fn_802351D0(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 12u;   /* li r4,12 */
    cpu->lr = 0x802351DCu;
    return 0x80617650u;
}

u32 tls_native_fn_802351DC(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 28u;   /* li r4,28 */
    cpu->lr = 0x802351E8u;
    return 0x806176A0u;
}

u32 tls_native_fn_802351E8(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x802351F0u;
    return 0x80617220u;
}

u32 tls_native_fn_802351F0(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x80235208u;
    return 0x80617730u;
}

u32 tls_native_fn_80235208(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x80235218u;
    return 0x806176F0u;
}

u32 tls_native_fn_80235218(CPUState* cpu) {
    cpu->gpr[0] = 0u;   /* li r0,0 */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)8, (u8)cpu->gpr[0]);   /* stb r0,8(r1) */
    cpu->gpr[4] = cpu->gpr[1] + 12u;   /* addi r4,r1,12 */
    cpu->gpr[3] = 4u;   /* li r3,4 */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)9, (u8)cpu->gpr[0]);   /* stb r0,9(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)10, (u8)cpu->gpr[0]);   /* stb r0,10(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)11, (u8)cpu->gpr[0]);   /* stb r0,11(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r0,8(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r1) */
    cpu->lr = 0x80235240u;
    return 0x80615B60u;
}

u32 tls_native_fn_80235240(CPUState* cpu) {
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[9] = 2u;   /* li r9,2 */
    cpu->lr = 0x80235260u;
    return 0x80615D50u;
}

u32 tls_native_fn_80235260(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x8023527Cu;
    return 0x80613960u;
}

u32 tls_native_fn_8023527C(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x80235298u;
    return 0x80613960u;
}

u32 tls_native_fn_80235298(CPUState* cpu) {
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r5,-26380(r13) */
    cpu->gpr[23] = cpu->gpr[1] + 344u;   /* addi r23,r1,344 */
    cpu->gpr[3] = cpu->gpr[23];   /* or r3, r23, r23 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    ppc_fp_available_inline(cpu, 0x802352A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[5] + (u32)(s32)348, false, 0u, false, 0x802352A8u);   /* psq_l f1, 348(r5), 0, 0 */
    ppc_fp_available_inline(cpu, 0x802352AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[5] + (u32)(s32)356, false, 0u, false, 0x802352ACu);   /* psq_l f2, 356(r5), 0, 0 */
    ppc_fp_available_inline(cpu, 0x802352B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[5] + (u32)(s32)364, false, 0u, false, 0x802352B0u);   /* psq_l f3, 364(r5), 0, 0 */
    ppc_fp_available_inline(cpu, 0x802352B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[5] + (u32)(s32)372, false, 0u, false, 0x802352B4u);   /* psq_l f4, 372(r5), 0, 0 */
    ppc_fp_available_inline(cpu, 0x802352B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[5] + (u32)(s32)380, false, 0u, false, 0x802352B8u);   /* psq_l f5, 380(r5), 0, 0 */
    ppc_fp_available_inline(cpu, 0x802352BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[5] + (u32)(s32)388, false, 0u, false, 0x802352BCu);   /* psq_l f6, 388(r5), 0, 0 */
    ppc_fp_available_inline(cpu, 0x802352C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[23] + (u32)(s32)40, false, 0u, false, 0x802352C0u);   /* psq_st f6, 40(r23), 0, 0 */
    ppc_fp_available_inline(cpu, 0x802352C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[23] + (u32)(s32)0, false, 0u, false, 0x802352C4u);   /* psq_st f1, 0(r23), 0, 0 */
    ppc_fp_available_inline(cpu, 0x802352C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[23] + (u32)(s32)8, false, 0u, false, 0x802352C8u);   /* psq_st f2, 8(r23), 0, 0 */
    ppc_fp_available_inline(cpu, 0x802352CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[23] + (u32)(s32)16, false, 0u, false, 0x802352CCu);   /* psq_st f3, 16(r23), 0, 0 */
    ppc_fp_available_inline(cpu, 0x802352D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[23] + (u32)(s32)24, false, 0u, false, 0x802352D0u);   /* psq_st f4, 24(r23), 0, 0 */
    ppc_fp_available_inline(cpu, 0x802352D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[23] + (u32)(s32)32, false, 0u, false, 0x802352D4u);   /* psq_st f5, 32(r23), 0, 0 */
    cpu->lr = 0x802352DCu;
    return 0x80618350u;
}

u32 tls_native_fn_802352DC(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x802352E4u;
    return 0x80618400u;
}

u32 tls_native_fn_802352E4(CPUState* cpu) {
    cpu->lr = 0x802352E8u;
    return 0x806134E0u;
}

u32 tls_native_fn_802352E8(CPUState* cpu) {
    cpu->gpr[3] = 9u;   /* li r3,9 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->lr = 0x802352F4u;
    return 0x80612E80u;
}

u32 tls_native_fn_802352F4(CPUState* cpu) {
    cpu->gpr[3] = 13u;   /* li r3,13 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->lr = 0x80235300u;
    return 0x80612E80u;
}

u32 tls_native_fn_80235300(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 9u;   /* li r4,9 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x80235318u;
    return 0x80613520u;
}

u32 tls_native_fn_80235318(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 13u;   /* li r4,13 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x80235330u;
    return 0x80613520u;
}

u32 tls_native_fn_80235330(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)764);   /* lwz r3,764(r3) */
    cpu->lr = 0x80235340u;
    return 0x800C2448u;
}

u32 tls_native_fn_80235340(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[23];   /* or r5, r23, r23 */
    cpu->gpr[4] = cpu->gpr[1] + 280u;   /* addi r4,r1,280 */
    cpu->lr = 0x8023534Cu;
    return 0x80079994u;
}

u32 tls_native_fn_8023534C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 280u;   /* addi r3,r1,280 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->lr = 0x80235358u;
    return 0x80615AE0u;
}

u32 tls_native_fn_80235358(CPUState* cpu) {
    cpu->gpr[24] = cpu->gpr[1] + 184u;   /* addi r24,r1,184 */
    ppc_fp_available_inline(cpu, 0x8023535C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[23] + (u32)(s32)0, false, 0u, false, 0x8023535Cu);   /* psq_l f1, 0(r23), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80235360);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[23] + (u32)(s32)8, false, 0u, false, 0x80235360u);   /* psq_l f2, 8(r23), 0, 0 */
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
    ppc_fp_available_inline(cpu, 0x80235368);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[23] + (u32)(s32)16, false, 0u, false, 0x80235368u);   /* psq_l f3, 16(r23), 0, 0 */
    cpu->gpr[4] = cpu->gpr[24];   /* or r4, r24, r24 */
    ppc_fp_available_inline(cpu, 0x80235370);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[23] + (u32)(s32)24, false, 0u, false, 0x80235370u);   /* psq_l f4, 24(r23), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80235374);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[23] + (u32)(s32)32, false, 0u, false, 0x80235374u);   /* psq_l f5, 32(r23), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80235378);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[23] + (u32)(s32)40, false, 0u, false, 0x80235378u);   /* psq_l f6, 40(r23), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8023537C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[24] + (u32)(s32)0, false, 0u, false, 0x8023537Cu);   /* psq_st f1, 0(r24), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80235380);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[24] + (u32)(s32)8, false, 0u, false, 0x80235380u);   /* psq_st f2, 8(r24), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80235384);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[24] + (u32)(s32)16, false, 0u, false, 0x80235384u);   /* psq_st f3, 16(r24), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80235388);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[24] + (u32)(s32)24, false, 0u, false, 0x80235388u);   /* psq_st f4, 24(r24), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8023538C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[24] + (u32)(s32)32, false, 0u, false, 0x8023538Cu);   /* psq_st f5, 32(r24), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80235390);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[24] + (u32)(s32)40, false, 0u, false, 0x80235390u);   /* psq_st f6, 40(r24), 0, 0 */
    cpu->lr = 0x80235398u;
    return 0x805F8CA0u;
}

u32 tls_native_fn_80235398(CPUState* cpu) {
    cpu->gpr[23] = cpu->gpr[1] + 232u;   /* addi r23,r1,232 */
    ppc_fp_available_inline(cpu, 0x8023539C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[24] + (u32)(s32)0, false, 0u, false, 0x8023539Cu);   /* psq_l f1, 0(r24), 0, 0 */
    ppc_fp_available_inline(cpu, 0x802353A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[24] + (u32)(s32)8, false, 0u, false, 0x802353A0u);   /* psq_l f2, 8(r24), 0, 0 */
    cpu->gpr[3] = cpu->gpr[23];   /* or r3, r23, r23 */
    ppc_fp_available_inline(cpu, 0x802353A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[24] + (u32)(s32)16, false, 0u, false, 0x802353A8u);   /* psq_l f3, 16(r24), 0, 0 */
    cpu->gpr[4] = cpu->gpr[23];   /* or r4, r23, r23 */
    ppc_fp_available_inline(cpu, 0x802353B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[24] + (u32)(s32)24, false, 0u, false, 0x802353B0u);   /* psq_l f4, 24(r24), 0, 0 */
    ppc_fp_available_inline(cpu, 0x802353B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[24] + (u32)(s32)32, false, 0u, false, 0x802353B4u);   /* psq_l f5, 32(r24), 0, 0 */
    ppc_fp_available_inline(cpu, 0x802353B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[24] + (u32)(s32)40, false, 0u, false, 0x802353B8u);   /* psq_l f6, 40(r24), 0, 0 */
    ppc_fp_available_inline(cpu, 0x802353BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[23] + (u32)(s32)0, false, 0u, false, 0x802353BCu);   /* psq_st f1, 0(r23), 0, 0 */
    ppc_fp_available_inline(cpu, 0x802353C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[23] + (u32)(s32)8, false, 0u, false, 0x802353C0u);   /* psq_st f2, 8(r23), 0, 0 */
    ppc_fp_available_inline(cpu, 0x802353C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[23] + (u32)(s32)16, false, 0u, false, 0x802353C4u);   /* psq_st f3, 16(r23), 0, 0 */
    ppc_fp_available_inline(cpu, 0x802353C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[23] + (u32)(s32)24, false, 0u, false, 0x802353C8u);   /* psq_st f4, 24(r23), 0, 0 */
    ppc_fp_available_inline(cpu, 0x802353CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[23] + (u32)(s32)32, false, 0u, false, 0x802353CCu);   /* psq_st f5, 32(r23), 0, 0 */
    ppc_fp_available_inline(cpu, 0x802353D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[23] + (u32)(s32)40, false, 0u, false, 0x802353D0u);   /* psq_st f6, 40(r23), 0, 0 */
    cpu->lr = 0x802353D8u;
    return 0x805F8C50u;
}

u32 tls_native_fn_802353D8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[23];   /* or r3, r23, r23 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x802353E4u;
    return 0x806183A0u;
}

u32 tls_native_fn_802353E4(CPUState* cpu) {
    goto label_802353E4;   /* the region is a graph: enter at the row's pc */
label_802353E4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25412);   /* lwz r3,-25412(r13) */
label_802353E8:;
    cpu->gpr[6] = 1024u;   /* li r6,1024 */
label_802353EC:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25400);   /* lwz r4,-25400(r13) */
label_802353F0:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25396);   /* lwz r5,-25396(r13) */
label_802353F4:;
    ppc_fp_available_inline(cpu, 0x802353F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-25404);   /* lfs f1,-25404(r13) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_802353F8:;
    ppc_fp_available_inline(cpu, 0x802353F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-25408);   /* lfs f2,-25408(r13) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_802353FC:;
    cpu->lr = 0x80235400u;   /* the chunk's bl */
    goto label_80235968;   /* INLINED: the callee cannot return, so its code is in this region */
label_80235968:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-80; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -80(r1) */
label_8023596C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80235970:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[0]);   /* stw r0,84(r1) */
label_80235974:;
    ppc_fp_available_inline(cpu, 0x80235974);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->fpr[31]);   /* stfd f31,64(r1) */
label_80235978:;
    ppc_fp_available_inline(cpu, 0x80235978);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x80235978u);   /* psq_st f31, 72(r1), 0, 0 */
label_8023597C:;
    ppc_fp_available_inline(cpu, 0x8023597C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = cpu->fpr[2];   /* fmr f31, f2 */
label_80235980:;
    ppc_fp_available_inline(cpu, 0x80235980);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->fpr[30]);   /* stfd f30,48(r1) */
label_80235984:;
    ppc_fp_available_inline(cpu, 0x80235984);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)56, false, 0u, false, 0x80235984u);   /* psq_st f30, 56(r1), 0, 0 */
label_80235988:;
    ppc_fp_available_inline(cpu, 0x80235988);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = cpu->fpr[1];   /* fmr f30, f1 */
label_8023598C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)44, cpu->gpr[31]);   /* stw r31,44(r1) */
label_80235990:;
    cpu->gpr[31] = cpu->gpr[6];   /* or r31, r6, r6 */
label_80235994:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)40, cpu->gpr[30]);   /* stw r30,40(r1) */
label_80235998:;
    cpu->gpr[30] = cpu->gpr[5];   /* or r30, r5, r5 */
label_8023599C:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[6], 2) & 0xFFFFFFFCu;   /* rlwinm r5, r6, 2, 0, 29 */
label_802359A0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[29]);   /* stw r29,36(r1) */
label_802359A4:;
    cpu->gpr[29] = cpu->gpr[4];   /* or r29, r4, r4 */
label_802359A8:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_802359AC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->gpr[28]);   /* stw r28,32(r1) */
label_802359B0:;
    cpu->gpr[28] = cpu->gpr[3];   /* or r28, r3, r3 */
label_802359B4:;
    cpu->lr = 0x802359B8u;   /* continuation of the call at 802359B4 */
    return 0x80006648u;
}

u32 tls_native_fn_802354B0(CPUState* cpu) {
    cpu->lr = 0x802354B4u;
    return 0x806134E0u;
}

u32 tls_native_fn_802354B4(CPUState* cpu) {
    cpu->gpr[3] = 9u;   /* li r3,9 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->lr = 0x802354C0u;
    return 0x80612E80u;
}

u32 tls_native_fn_802354C0(CPUState* cpu) {
    cpu->gpr[3] = 13u;   /* li r3,13 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->lr = 0x802354CCu;
    return 0x80612E80u;
}

u32 tls_native_fn_802354CC(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 9u;   /* li r4,9 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x802354E4u;
    return 0x80613520u;
}

u32 tls_native_fn_802354E4(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 13u;   /* li r4,13 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x802354FCu;
    return 0x80613520u;
}

u32 tls_native_fn_802354FC(CPUState* cpu) {
    goto label_802354FC;   /* the region is a graph: enter at the row's pc */
label_802354FC:;
    cpu->gpr[26] = 0u;   /* li r26,0 */
label_80235500:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lwz r0,8(r27) */
label_80235504:;
    cpu->gpr[3] = cpu->gpr[0] & 0x00200000u;   /* rlwinm r3,r0,0,10,10 */
label_80235508:;
    cpu->gpr[0] = cpu->gpr[3] + 0xFFE00000u;   /* addis r0,r3,-32 */
label_8023550C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_80235510:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80235534;   /* 4, 2, 0x80235534 */
label_80235514:;
    { s32 val_a = (s32)(cpu->gpr[25]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r25, 0 */
label_80235518:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80235550;   /* 4, 2, 0x80235550 */
label_8023551C:;
    cpu->gpr[3] = 2u;   /* li r3,2 */
label_80235520:;
    cpu->lr = 0x80235524u;   /* continuation of the call at 80235520 */
    return 0x806179E0u;
label_80235534:;
    { s32 val_a = (s32)(cpu->gpr[25]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r25, 0 */
label_80235538:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80235550;   /* 12, 2, 0x80235550 */
label_8023553C:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_80235540:;
    cpu->lr = 0x80235544u;   /* continuation of the call at 80235540 */
    return 0x806179E0u;
label_80235550:;
    cpu->gpr[22] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lwz r22,8(r27) */
label_80235554:;
    cpu->gpr[4] = 8u;   /* li r4,8 */
label_80235558:;
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r21,-26592(r13) */
label_8023555C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[22], 25) & 0x00000001u;   /* rlwinm r0, r22, 25, 31, 31 */
label_80235560:;
    cpu->gpr[3] = cpu->gpr[21];   /* or r3, r21, r21 */
label_80235564:;
    cpu->gpr[5] = cpu->gpr[0] ^ 0x00000001u;   /* xori r5, r0, 0x0001 */
label_80235568:;
    cpu->lr = 0x8023556Cu;   /* continuation of the call at 80235568 */
    return 0x80076760u;
}

u32 tls_native_fn_80235524(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->lr = 0x8023552Cu;
    return 0x80613BB0u;
}

u32 tls_native_fn_8023552C(CPUState* cpu) {
    goto label_8023552C;   /* the region is a graph: enter at the row's pc */
label_8023552C:;
    cpu->gpr[25] = 1u;   /* li r25,1 */
label_80235530:;
    goto label_80235550;   /* b 0x80235550 */
label_80235550:;
    cpu->gpr[22] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lwz r22,8(r27) */
label_80235554:;
    cpu->gpr[4] = 8u;   /* li r4,8 */
label_80235558:;
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r21,-26592(r13) */
label_8023555C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[22], 25) & 0x00000001u;   /* rlwinm r0, r22, 25, 31, 31 */
label_80235560:;
    cpu->gpr[3] = cpu->gpr[21];   /* or r3, r21, r21 */
label_80235564:;
    cpu->gpr[5] = cpu->gpr[0] ^ 0x00000001u;   /* xori r5, r0, 0x0001 */
label_80235568:;
    cpu->lr = 0x8023556Cu;   /* continuation of the call at 80235568 */
    return 0x80076760u;
}

u32 tls_native_fn_80235544(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x8023554Cu;
    return 0x80613BB0u;
}

u32 tls_native_fn_8023554C(CPUState* cpu) {
    cpu->gpr[25] = 0u;   /* li r25,0 */
    cpu->gpr[22] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lwz r22,8(r27) */
    cpu->gpr[4] = 8u;   /* li r4,8 */
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r21,-26592(r13) */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[22], 25) & 0x00000001u;   /* rlwinm r0, r22, 25, 31, 31 */
    cpu->gpr[3] = cpu->gpr[21];   /* or r3, r21, r21 */
    cpu->gpr[5] = cpu->gpr[0] ^ 0x00000001u;   /* xori r5, r0, 0x0001 */
    cpu->lr = 0x8023556Cu;
    return 0x80076760u;
}

u32 tls_native_fn_8023556C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[21];   /* or r3, r21, r21 */
    cpu->gpr[4] = 9u;   /* li r4,9 */
    cpu->gpr[5] = 2u;   /* li r5,2 */
    cpu->lr = 0x8023557Cu;
    return 0x80076760u;
}

u32 tls_native_fn_8023557C(CPUState* cpu) {
    cpu->gpr[0] = tls_rotl32(cpu->gpr[22], 29) & 0x00000001u;   /* rlwinm r0, r22, 29, 31, 31 */
    cpu->gpr[3] = cpu->gpr[21];   /* or r3, r21, r21 */
    cpu->gpr[5] = cpu->gpr[0] ^ 0x00000001u;   /* xori r5, r0, 0x0001 */
    cpu->gpr[4] = 10u;   /* li r4,10 */
    cpu->lr = 0x80235590u;
    return 0x80076760u;
}

u32 tls_native_fn_80235590(CPUState* cpu) {
    goto label_80235590;   /* the region is a graph: enter at the row's pc */
label_80235590:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lwz r0,8(r27) */
label_80235594:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00001F00u;   /* rlwinm r0,r0,0,19,23 */
label_80235598:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(256u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0100 */
label_8023559C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802355C4;   /* 12, 2, 0x802355C4 */
label_802355A0:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(512u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0200 */
label_802355A4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802355CC;   /* 12, 2, 0x802355CC */
label_802355A8:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2048u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0800 */
label_802355AC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802355D4;   /* 12, 2, 0x802355D4 */
label_802355B0:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1024u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0400 */
label_802355B4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802355DC;   /* 12, 2, 0x802355DC */
label_802355B8:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4096u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x1000 */
label_802355BC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802355E4;   /* 12, 2, 0x802355E4 */
label_802355C0:;
    goto label_802355EC;   /* b 0x802355EC */
label_802355C4:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_802355C8:;
    goto label_802355F0;   /* b 0x802355F0 */
label_802355CC:;
    cpu->gpr[4] = 2u;   /* li r4,2 */
label_802355D0:;
    goto label_802355F0;   /* b 0x802355F0 */
label_802355D4:;
    cpu->gpr[4] = 3u;   /* li r4,3 */
label_802355D8:;
    goto label_802355F0;   /* b 0x802355F0 */
label_802355DC:;
    cpu->gpr[4] = 4u;   /* li r4,4 */
label_802355E0:;
    goto label_802355F0;   /* b 0x802355F0 */
label_802355E4:;
    cpu->gpr[4] = 5u;   /* li r4,5 */
label_802355E8:;
    goto label_802355F0;   /* b 0x802355F0 */
label_802355EC:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_802355F0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
label_802355F4:;
    cpu->lr = 0x802355F8u;   /* continuation of the call at 802355F4 */
    return 0x80072914u;
}

u32 tls_native_fn_802355F8(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)12);   /* lwz r5,12(r27) */
    cpu->lr = 0x80235608u;
    return 0x800763C0u;
}

u32 tls_native_fn_80235608(CPUState* cpu) {
    goto label_80235608;   /* the region is a graph: enter at the row's pc */
label_80235608:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lwz r0,8(r27) */
label_8023560C:;
    cpu->gpr[3] = cpu->gpr[0] & 0x00200000u;   /* rlwinm r3,r0,0,10,10 */
label_80235610:;
    cpu->gpr[0] = cpu->gpr[3] + 0xFFE00000u;   /* addis r0,r3,-32 */
label_80235614:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_80235618:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80235634;   /* 4, 2, 0x80235634 */
label_8023561C:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)16);   /* lwz r5,16(r27) */
label_80235620:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_80235624:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80235634;   /* 12, 2, 0x80235634 */
label_80235628:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
label_8023562C:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_80235630:;
    cpu->lr = 0x80235634u;   /* continuation of the call at 80235630 */
    return 0x800763C0u;
label_80235634:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_80235638:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)760);   /* lwz r0,760(r3) */
label_8023563C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_80235640:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80235650;   /* 4, 2, 0x80235650 */
label_80235644:;
    cpu->gpr[3] = cpu->gpr[27] + 60u;   /* addi r3,r27,60 */
label_80235648:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_8023564C:;
    cpu->lr = 0x80235650u;   /* continuation of the call at 8023564C */
    return 0x80618350u;
label_80235650:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)24);   /* lwz r3,24(r27) */
label_80235654:;
    cpu->gpr[5] = cpu->gpr[27] + 28u;   /* addi r5,r27,28 */
label_80235658:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)20);   /* lwz r4,20(r27) */
label_8023565C:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_80235660:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80235664:;
    cpu->lr = 0x80235668u;   /* the chunk's bl */
    goto label_80236938;   /* INLINED: the callee cannot return, so its code is in this region */
label_80236938:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-208; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -208(r1) */
label_8023693C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80236940:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)212, cpu->gpr[0]);   /* stw r0,212(r1) */
label_80236944:;
    cpu->gpr[11] = cpu->gpr[1] + 208u;   /* addi r11,r1,208 */
label_80236948:;
    cpu->lr = 0x8023694Cu;   /* continuation of the call at 80236948 */
    return 0x80695E8Cu;
}

u32 tls_native_fn_80235634(CPUState* cpu) {
    goto label_80235634;   /* the region is a graph: enter at the row's pc */
label_80235634:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_80235638:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)760);   /* lwz r0,760(r3) */
label_8023563C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_80235640:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80235650;   /* 4, 2, 0x80235650 */
label_80235644:;
    cpu->gpr[3] = cpu->gpr[27] + 60u;   /* addi r3,r27,60 */
label_80235648:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_8023564C:;
    cpu->lr = 0x80235650u;   /* continuation of the call at 8023564C */
    return 0x80618350u;
label_80235650:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)24);   /* lwz r3,24(r27) */
label_80235654:;
    cpu->gpr[5] = cpu->gpr[27] + 28u;   /* addi r5,r27,28 */
label_80235658:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)20);   /* lwz r4,20(r27) */
label_8023565C:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_80235660:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80235664:;
    cpu->lr = 0x80235668u;   /* the chunk's bl */
    goto label_80236938;   /* INLINED: the callee cannot return, so its code is in this region */
label_80236938:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-208; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -208(r1) */
label_8023693C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80236940:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)212, cpu->gpr[0]);   /* stw r0,212(r1) */
label_80236944:;
    cpu->gpr[11] = cpu->gpr[1] + 208u;   /* addi r11,r1,208 */
label_80236948:;
    cpu->lr = 0x8023694Cu;   /* continuation of the call at 80236948 */
    return 0x80695E8Cu;
}

u32 tls_native_fn_80235650(CPUState* cpu) {
    goto label_80235650;   /* the region is a graph: enter at the row's pc */
label_80235650:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)24);   /* lwz r3,24(r27) */
label_80235654:;
    cpu->gpr[5] = cpu->gpr[27] + 28u;   /* addi r5,r27,28 */
label_80235658:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)20);   /* lwz r4,20(r27) */
label_8023565C:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_80235660:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80235664:;
    cpu->lr = 0x80235668u;   /* the chunk's bl */
    goto label_80236938;   /* INLINED: the callee cannot return, so its code is in this region */
label_80236938:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-208; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -208(r1) */
label_8023693C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80236940:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)212, cpu->gpr[0]);   /* stw r0,212(r1) */
label_80236944:;
    cpu->gpr[11] = cpu->gpr[1] + 208u;   /* addi r11,r1,208 */
label_80236948:;
    cpu->lr = 0x8023694Cu;   /* continuation of the call at 80236948 */
    return 0x80695E8Cu;
}

u32 tls_native_fn_80235694(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[9] = 2u;   /* li r9,2 */
    cpu->lr = 0x802356B4u;
    return 0x80615D50u;
}

u32 tls_native_fn_802356B4(CPUState* cpu) {
    cpu->lr = 0x802356B8u;
    return 0x806134E0u;
}

u32 tls_native_fn_802356B8(CPUState* cpu) {
    cpu->gpr[3] = 9u;   /* li r3,9 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->lr = 0x802356C4u;
    return 0x80612E80u;
}

u32 tls_native_fn_802356C4(CPUState* cpu) {
    cpu->gpr[3] = 10u;   /* li r3,10 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->lr = 0x802356D0u;
    return 0x80612E80u;
}

u32 tls_native_fn_802356D0(CPUState* cpu) {
    cpu->gpr[3] = 13u;   /* li r3,13 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->lr = 0x802356DCu;
    return 0x80612E80u;
}

u32 tls_native_fn_802356DC(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 9u;   /* li r4,9 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x802356F4u;
    return 0x80613520u;
}

u32 tls_native_fn_802356F4(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 10u;   /* li r4,10 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x8023570Cu;
    return 0x80613520u;
}

u32 tls_native_fn_8023570C(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 13u;   /* li r4,13 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x80235724u;
    return 0x80613520u;
}

u32 tls_native_fn_80235724(CPUState* cpu) {
    cpu->gpr[26] = 1u;   /* li r26,1 */
    cpu->gpr[22] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lwz r22,8(r27) */
    cpu->gpr[4] = 8u;   /* li r4,8 */
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r21,-26592(r13) */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[22], 25) & 0x00000001u;   /* rlwinm r0, r22, 25, 31, 31 */
    cpu->gpr[3] = cpu->gpr[21];   /* or r3, r21, r21 */
    cpu->gpr[5] = cpu->gpr[0] ^ 0x00000001u;   /* xori r5, r0, 0x0001 */
    cpu->lr = 0x80235744u;
    return 0x80076760u;
}

u32 tls_native_fn_80235744(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[21];   /* or r3, r21, r21 */
    cpu->gpr[4] = 9u;   /* li r4,9 */
    cpu->gpr[5] = 2u;   /* li r5,2 */
    cpu->lr = 0x80235754u;
    return 0x80076760u;
}

u32 tls_native_fn_80235754(CPUState* cpu) {
    cpu->gpr[0] = tls_rotl32(cpu->gpr[22], 29) & 0x00000001u;   /* rlwinm r0, r22, 29, 31, 31 */
    cpu->gpr[3] = cpu->gpr[21];   /* or r3, r21, r21 */
    cpu->gpr[5] = cpu->gpr[0] ^ 0x00000001u;   /* xori r5, r0, 0x0001 */
    cpu->gpr[4] = 10u;   /* li r4,10 */
    cpu->lr = 0x80235768u;
    return 0x80076760u;
}

u32 tls_native_fn_80235768(CPUState* cpu) {
    goto label_80235768;   /* the region is a graph: enter at the row's pc */
label_80235768:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lwz r0,8(r27) */
label_8023576C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00001F00u;   /* rlwinm r0,r0,0,19,23 */
label_80235770:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(256u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0100 */
label_80235774:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8023579C;   /* 12, 2, 0x8023579C */
label_80235778:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(512u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0200 */
label_8023577C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802357A4;   /* 12, 2, 0x802357A4 */
label_80235780:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2048u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0800 */
label_80235784:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802357AC;   /* 12, 2, 0x802357AC */
label_80235788:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1024u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0400 */
label_8023578C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802357B4;   /* 12, 2, 0x802357B4 */
label_80235790:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4096u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x1000 */
label_80235794:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802357BC;   /* 12, 2, 0x802357BC */
label_80235798:;
    goto label_802357C4;   /* b 0x802357C4 */
label_8023579C:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_802357A0:;
    goto label_802357C8;   /* b 0x802357C8 */
label_802357A4:;
    cpu->gpr[4] = 2u;   /* li r4,2 */
label_802357A8:;
    goto label_802357C8;   /* b 0x802357C8 */
label_802357AC:;
    cpu->gpr[4] = 3u;   /* li r4,3 */
label_802357B0:;
    goto label_802357C8;   /* b 0x802357C8 */
label_802357B4:;
    cpu->gpr[4] = 4u;   /* li r4,4 */
label_802357B8:;
    goto label_802357C8;   /* b 0x802357C8 */
label_802357BC:;
    cpu->gpr[4] = 5u;   /* li r4,5 */
label_802357C0:;
    goto label_802357C8;   /* b 0x802357C8 */
label_802357C4:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_802357C8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
label_802357CC:;
    cpu->lr = 0x802357D0u;   /* continuation of the call at 802357CC */
    return 0x80072914u;
}

u32 tls_native_fn_802357D0(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)12);   /* lwz r5,12(r27) */
    cpu->lr = 0x802357E0u;
    return 0x800763C0u;
}

u32 tls_native_fn_802357E0(CPUState* cpu) {
    goto label_802357E0;   /* the region is a graph: enter at the row's pc */
label_802357E0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lwz r0,8(r27) */
label_802357E4:;
    cpu->gpr[3] = cpu->gpr[0] & 0x00200000u;   /* rlwinm r3,r0,0,10,10 */
label_802357E8:;
    cpu->gpr[0] = cpu->gpr[3] + 0xFFE00000u;   /* addis r0,r3,-32 */
label_802357EC:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_802357F0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8023580C;   /* 4, 2, 0x8023580C */
label_802357F4:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)16);   /* lwz r5,16(r27) */
label_802357F8:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_802357FC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8023580C;   /* 12, 2, 0x8023580C */
label_80235800:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
label_80235804:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_80235808:;
    cpu->lr = 0x8023580Cu;   /* continuation of the call at 80235808 */
    return 0x800763C0u;
label_8023580C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_80235810:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)760);   /* lwz r0,760(r3) */
label_80235814:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_80235818:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_802358AC;   /* 4, 2, 0x802358AC */
label_8023581C:;
    cpu->gpr[3] = cpu->gpr[27] + 60u;   /* addi r3,r27,60 */
label_80235820:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80235824:;
    cpu->lr = 0x80235828u;   /* continuation of the call at 80235824 */
    return 0x80618350u;
label_802358AC:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 0 */
label_802358B0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)24);   /* lwz r3,24(r27) */
label_802358B4:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)20);   /* lwz r4,20(r27) */
label_802358B8:;
    cpu->gpr[5] = cpu->gpr[27] + 28u;   /* addi r5,r27,28 */
label_802358BC:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_802358C0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_802358CC;   /* 4, 2, 0x802358CC */
label_802358C4:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 0 */
label_802358C8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802358D0;   /* 12, 2, 0x802358D0 */
label_802358CC:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_802358D0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_802358D4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802358E0;   /* 12, 2, 0x802358E0 */
label_802358D8:;
    cpu->gpr[6] = cpu->gpr[27] + 44u;   /* addi r6,r27,44 */
label_802358DC:;
    goto label_802358E4;   /* b 0x802358E4 */
label_802358E0:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_802358E4:;
    cpu->gpr[7] = 1u;   /* li r7,1 */
label_802358E8:;
    cpu->lr = 0x802358ECu;   /* the chunk's bl */
    goto label_80236938;   /* INLINED: the callee cannot return, so its code is in this region */
label_80236938:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-208; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -208(r1) */
label_8023693C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80236940:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)212, cpu->gpr[0]);   /* stw r0,212(r1) */
label_80236944:;
    cpu->gpr[11] = cpu->gpr[1] + 208u;   /* addi r11,r1,208 */
label_80236948:;
    cpu->lr = 0x8023694Cu;   /* continuation of the call at 80236948 */
    return 0x80695E8Cu;
}

u32 tls_native_fn_8023580C(CPUState* cpu) {
    goto label_8023580C;   /* the region is a graph: enter at the row's pc */
label_8023580C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_80235810:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)760);   /* lwz r0,760(r3) */
label_80235814:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_80235818:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_802358AC;   /* 4, 2, 0x802358AC */
label_8023581C:;
    cpu->gpr[3] = cpu->gpr[27] + 60u;   /* addi r3,r27,60 */
label_80235820:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80235824:;
    cpu->lr = 0x80235828u;   /* continuation of the call at 80235824 */
    return 0x80618350u;
label_802358AC:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 0 */
label_802358B0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)24);   /* lwz r3,24(r27) */
label_802358B4:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)20);   /* lwz r4,20(r27) */
label_802358B8:;
    cpu->gpr[5] = cpu->gpr[27] + 28u;   /* addi r5,r27,28 */
label_802358BC:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_802358C0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_802358CC;   /* 4, 2, 0x802358CC */
label_802358C4:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 0 */
label_802358C8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802358D0;   /* 12, 2, 0x802358D0 */
label_802358CC:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_802358D0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_802358D4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802358E0;   /* 12, 2, 0x802358E0 */
label_802358D8:;
    cpu->gpr[6] = cpu->gpr[27] + 44u;   /* addi r6,r27,44 */
label_802358DC:;
    goto label_802358E4;   /* b 0x802358E4 */
label_802358E0:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_802358E4:;
    cpu->gpr[7] = 1u;   /* li r7,1 */
label_802358E8:;
    cpu->lr = 0x802358ECu;   /* the chunk's bl */
    goto label_80236938;   /* INLINED: the callee cannot return, so its code is in this region */
label_80236938:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-208; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -208(r1) */
label_8023693C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80236940:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)212, cpu->gpr[0]);   /* stw r0,212(r1) */
label_80236944:;
    cpu->gpr[11] = cpu->gpr[1] + 208u;   /* addi r11,r1,208 */
label_80236948:;
    cpu->lr = 0x8023694Cu;   /* continuation of the call at 80236948 */
    return 0x80695E8Cu;
}

u32 tls_native_fn_80235828(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x80235828);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[27] + (u32)(s32)60, false, 0u, false, 0x80235828u);   /* psq_l f1, 60(r27), 0, 0 */
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    ppc_fp_available_inline(cpu, 0x80235830);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[27] + (u32)(s32)68, false, 0u, false, 0x80235830u);   /* psq_l f2, 68(r27), 0, 0 */
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
    ppc_fp_available_inline(cpu, 0x80235838);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[27] + (u32)(s32)76, false, 0u, false, 0x80235838u);   /* psq_l f3, 76(r27), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8023583C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[27] + (u32)(s32)84, false, 0u, false, 0x8023583Cu);   /* psq_l f4, 84(r27), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80235840);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[27] + (u32)(s32)92, false, 0u, false, 0x80235840u);   /* psq_l f5, 92(r27), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80235844);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[27] + (u32)(s32)100, false, 0u, false, 0x80235844u);   /* psq_l f6, 100(r27), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80235848);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[28] + (u32)(s32)40, false, 0u, false, 0x80235848u);   /* psq_st f6, 40(r28), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8023584C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x8023584Cu);   /* psq_st f1, 0(r28), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80235850);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[28] + (u32)(s32)8, false, 0u, false, 0x80235850u);   /* psq_st f2, 8(r28), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80235854);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[28] + (u32)(s32)16, false, 0u, false, 0x80235854u);   /* psq_st f3, 16(r28), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80235858);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[28] + (u32)(s32)24, false, 0u, false, 0x80235858u);   /* psq_st f4, 24(r28), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8023585C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[28] + (u32)(s32)32, false, 0u, false, 0x8023585Cu);   /* psq_st f5, 32(r28), 0, 0 */
    cpu->lr = 0x80235864u;
    return 0x805F8CA0u;
}

u32 tls_native_fn_80235864(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x80235864);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x80235864u);   /* psq_l f1, 0(r28), 0, 0 */
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    ppc_fp_available_inline(cpu, 0x8023586C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[28] + (u32)(s32)8, false, 0u, false, 0x8023586Cu);   /* psq_l f2, 8(r28), 0, 0 */
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
    ppc_fp_available_inline(cpu, 0x80235874);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[28] + (u32)(s32)16, false, 0u, false, 0x80235874u);   /* psq_l f3, 16(r28), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80235878);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[28] + (u32)(s32)24, false, 0u, false, 0x80235878u);   /* psq_l f4, 24(r28), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8023587C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[28] + (u32)(s32)32, false, 0u, false, 0x8023587Cu);   /* psq_l f5, 32(r28), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80235880);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[28] + (u32)(s32)40, false, 0u, false, 0x80235880u);   /* psq_l f6, 40(r28), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80235884);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)0, false, 0u, false, 0x80235884u);   /* psq_st f1, 0(r29), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80235888);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[29] + (u32)(s32)8, false, 0u, false, 0x80235888u);   /* psq_st f2, 8(r29), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8023588C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[29] + (u32)(s32)16, false, 0u, false, 0x8023588Cu);   /* psq_st f3, 16(r29), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80235890);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[29] + (u32)(s32)24, false, 0u, false, 0x80235890u);   /* psq_st f4, 24(r29), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80235894);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[29] + (u32)(s32)32, false, 0u, false, 0x80235894u);   /* psq_st f5, 32(r29), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80235898);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[29] + (u32)(s32)40, false, 0u, false, 0x80235898u);   /* psq_st f6, 40(r29), 0, 0 */
    cpu->lr = 0x802358A0u;
    return 0x805F8C50u;
}

u32 tls_native_fn_802358A0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x802358ACu;
    return 0x806183A0u;
}

u32 tls_native_fn_802358AC(CPUState* cpu) {
    goto label_802358AC;   /* the region is a graph: enter at the row's pc */
label_802358AC:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 0 */
label_802358B0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)24);   /* lwz r3,24(r27) */
label_802358B4:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)20);   /* lwz r4,20(r27) */
label_802358B8:;
    cpu->gpr[5] = cpu->gpr[27] + 28u;   /* addi r5,r27,28 */
label_802358BC:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_802358C0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_802358CC;   /* 4, 2, 0x802358CC */
label_802358C4:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 0 */
label_802358C8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802358D0;   /* 12, 2, 0x802358D0 */
label_802358CC:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_802358D0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_802358D4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_802358E0;   /* 12, 2, 0x802358E0 */
label_802358D8:;
    cpu->gpr[6] = cpu->gpr[27] + 44u;   /* addi r6,r27,44 */
label_802358DC:;
    goto label_802358E4;   /* b 0x802358E4 */
label_802358E0:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_802358E4:;
    cpu->gpr[7] = 1u;   /* li r7,1 */
label_802358E8:;
    cpu->lr = 0x802358ECu;   /* the chunk's bl */
    goto label_80236938;   /* INLINED: the callee cannot return, so its code is in this region */
label_80236938:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-208; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -208(r1) */
label_8023693C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80236940:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)212, cpu->gpr[0]);   /* stw r0,212(r1) */
label_80236944:;
    cpu->gpr[11] = cpu->gpr[1] + 208u;   /* addi r11,r1,208 */
label_80236948:;
    cpu->lr = 0x8023694Cu;   /* continuation of the call at 80236948 */
    return 0x80695E8Cu;
}

u32 tls_native_fn_8023590C(CPUState* cpu) {
    goto label_8023590C;   /* the region is a graph: enter at the row's pc */
label_80235420:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25412);   /* lwz r3,-25412(r13) */
label_80235424:;
    cpu->gpr[27] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[23]);   /* lwzx r27, r3, r23 */
label_80235428:;
    goto label_8023591C;   /* b 0x8023591C */
label_8023542C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lwz r4,8(r27) */
label_80235430:;
    cpu->gpr[3] = cpu->gpr[4] & 0x00040000u;   /* rlwinm r3,r4,0,13,13 */
label_80235434:;
    cpu->gpr[0] = cpu->gpr[3] + 0xFFFC0000u;   /* addis r0,r3,-4 */
label_80235438:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_8023543C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80235450;   /* 12, 2, 0x80235450 */
label_80235440:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[4] & 0x00080000u;   /* rlwinm r3,r4,0,12,12 */
label_80235444:;
    cpu->gpr[0] = cpu->gpr[3] + 0xFFF80000u;   /* addis r0,r3,-8 */
label_80235448:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_8023544C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8023547C;   /* 4, 2, 0x8023547C */
label_80235450:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25372);   /* lwz r4,-25372(r13) */
label_80235454:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-31424);   /* lwz r0,-31424(r13) */
label_80235458:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r0 */
label_8023545C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80235918;   /* 4, 0, 0x80235918 */
label_80235460:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25376);   /* lwz r3,-25376(r13) */
label_80235464:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r4, 2, 0, 29 */
label_80235468:;
    mem_write32(cpu, cpu->gpr[3] + cpu->gpr[0], cpu->gpr[27]);   /* stwx r27, r3, r0 */
label_8023546C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25372);   /* lwz r3,-25372(r13) */
label_80235470:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_80235474:;
    mem_write32(cpu, cpu->gpr[13] + (u32)(s32)-25372, cpu->gpr[0]);   /* stw r0,-25372(r13) */
label_80235478:;
    goto label_80235918;   /* b 0x80235918 */
label_8023547C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[4] & 0x00000004u;   /* rlwinm r0,r4,0,29,29 */
label_80235480:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_80235484:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8023566C;   /* 4, 2, 0x8023566C */
label_80235488:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 0 */
label_8023548C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80235500;   /* 12, 2, 0x80235500 */
label_80235490:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 4u;   /* li r3,4 */
label_80235494:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80235498:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8023549C:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_802354A0:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_802354A4:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_802354A8:;
    cpu->gpr[9] = 2u;   /* li r9,2 */
label_802354AC:;
    cpu->lr = 0x802354B0u;   /* continuation of the call at 802354AC */
    return 0x80615D50u;
label_80235500:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lwz r0,8(r27) */
label_80235504:;
    cpu->gpr[3] = cpu->gpr[0] & 0x00200000u;   /* rlwinm r3,r0,0,10,10 */
label_80235508:;
    cpu->gpr[0] = cpu->gpr[3] + 0xFFE00000u;   /* addis r0,r3,-32 */
label_8023550C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_80235510:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80235534;   /* 4, 2, 0x80235534 */
label_80235514:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[25]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r25, 0 */
label_80235518:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80235550;   /* 4, 2, 0x80235550 */
label_8023551C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 2u;   /* li r3,2 */
label_80235520:;
    cpu->lr = 0x80235524u;   /* continuation of the call at 80235520 */
    return 0x806179E0u;
label_80235534:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[25]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r25, 0 */
label_80235538:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80235550;   /* 12, 2, 0x80235550 */
label_8023553C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_80235540:;
    cpu->lr = 0x80235544u;   /* continuation of the call at 80235540 */
    return 0x806179E0u;
label_80235550:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[22] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lwz r22,8(r27) */
label_80235554:;
    cpu->gpr[4] = 8u;   /* li r4,8 */
label_80235558:;
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r21,-26592(r13) */
label_8023555C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[22], 25) & 0x00000001u;   /* rlwinm r0, r22, 25, 31, 31 */
label_80235560:;
    cpu->gpr[3] = cpu->gpr[21];   /* or r3, r21, r21 */
label_80235564:;
    cpu->gpr[5] = cpu->gpr[0] ^ 0x00000001u;   /* xori r5, r0, 0x0001 */
label_80235568:;
    cpu->lr = 0x8023556Cu;   /* continuation of the call at 80235568 */
    return 0x80076760u;
label_8023566C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 0 */
label_80235670:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80235728;   /* 4, 2, 0x80235728 */
label_80235674:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80235678:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_8023567C:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80235680:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_80235684:;
    cpu->gpr[7] = 1u;   /* li r7,1 */
label_80235688:;
    cpu->gpr[8] = 2u;   /* li r8,2 */
label_8023568C:;
    cpu->gpr[9] = 2u;   /* li r9,2 */
label_80235690:;
    cpu->lr = 0x80235694u;   /* continuation of the call at 80235690 */
    return 0x80615D50u;
label_80235728:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[22] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lwz r22,8(r27) */
label_8023572C:;
    cpu->gpr[4] = 8u;   /* li r4,8 */
label_80235730:;
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r21,-26592(r13) */
label_80235734:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[22], 25) & 0x00000001u;   /* rlwinm r0, r22, 25, 31, 31 */
label_80235738:;
    cpu->gpr[3] = cpu->gpr[21];   /* or r3, r21, r21 */
label_8023573C:;
    cpu->gpr[5] = cpu->gpr[0] ^ 0x00000001u;   /* xori r5, r0, 0x0001 */
label_80235740:;
    cpu->lr = 0x80235744u;   /* continuation of the call at 80235740 */
    return 0x80076760u;
label_8023590C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80235918;   /* b 0x80235918 */
label_80235918:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[27] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lwz r27,4(r27) */
label_8023591C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r27, 0 */
label_80235920:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8023542Cu;   /* loop yield: hand the head back */
        goto label_8023542C;
    }   /* 4, 2, 0x8023542C */
label_80235924:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u64 tls_res = (u64)cpu->gpr[24] + (u64)(u32)(s32)-1u;
      cpu->gpr[24] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r24, r24, -1 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[24]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80235928:;
    cpu->gpr[23] = cpu->gpr[23] + 4294967292u;   /* addi r23,r23,-4 */
label_8023592C:;
    if ((cpu->cr & 0x80000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80235420u;   /* loop yield: hand the head back */
        goto label_80235420;
    }   /* 4, 0, 0x80235420 */
label_80235930:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_80235934:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80235938:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8023593C:;
    cpu->lr = 0x80235940u;   /* continuation of the call at 8023593C */
    return 0x806176F0u;
}

u32 tls_native_fn_80235918(CPUState* cpu) {
    goto label_80235918;   /* the region is a graph: enter at the row's pc */
label_80235420:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25412);   /* lwz r3,-25412(r13) */
label_80235424:;
    cpu->gpr[27] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[23]);   /* lwzx r27, r3, r23 */
label_80235428:;
    goto label_8023591C;   /* b 0x8023591C */
label_8023542C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lwz r4,8(r27) */
label_80235430:;
    cpu->gpr[3] = cpu->gpr[4] & 0x00040000u;   /* rlwinm r3,r4,0,13,13 */
label_80235434:;
    cpu->gpr[0] = cpu->gpr[3] + 0xFFFC0000u;   /* addis r0,r3,-4 */
label_80235438:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_8023543C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80235450;   /* 12, 2, 0x80235450 */
label_80235440:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[4] & 0x00080000u;   /* rlwinm r3,r4,0,12,12 */
label_80235444:;
    cpu->gpr[0] = cpu->gpr[3] + 0xFFF80000u;   /* addis r0,r3,-8 */
label_80235448:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_8023544C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8023547C;   /* 4, 2, 0x8023547C */
label_80235450:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25372);   /* lwz r4,-25372(r13) */
label_80235454:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-31424);   /* lwz r0,-31424(r13) */
label_80235458:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r0 */
label_8023545C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80235918;   /* 4, 0, 0x80235918 */
label_80235460:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25376);   /* lwz r3,-25376(r13) */
label_80235464:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r4, 2, 0, 29 */
label_80235468:;
    mem_write32(cpu, cpu->gpr[3] + cpu->gpr[0], cpu->gpr[27]);   /* stwx r27, r3, r0 */
label_8023546C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25372);   /* lwz r3,-25372(r13) */
label_80235470:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_80235474:;
    mem_write32(cpu, cpu->gpr[13] + (u32)(s32)-25372, cpu->gpr[0]);   /* stw r0,-25372(r13) */
label_80235478:;
    goto label_80235918;   /* b 0x80235918 */
label_8023547C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[4] & 0x00000004u;   /* rlwinm r0,r4,0,29,29 */
label_80235480:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_80235484:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8023566C;   /* 4, 2, 0x8023566C */
label_80235488:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 0 */
label_8023548C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80235500;   /* 12, 2, 0x80235500 */
label_80235490:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 4u;   /* li r3,4 */
label_80235494:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80235498:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8023549C:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_802354A0:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_802354A4:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_802354A8:;
    cpu->gpr[9] = 2u;   /* li r9,2 */
label_802354AC:;
    cpu->lr = 0x802354B0u;   /* continuation of the call at 802354AC */
    return 0x80615D50u;
label_80235500:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lwz r0,8(r27) */
label_80235504:;
    cpu->gpr[3] = cpu->gpr[0] & 0x00200000u;   /* rlwinm r3,r0,0,10,10 */
label_80235508:;
    cpu->gpr[0] = cpu->gpr[3] + 0xFFE00000u;   /* addis r0,r3,-32 */
label_8023550C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_80235510:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80235534;   /* 4, 2, 0x80235534 */
label_80235514:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[25]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r25, 0 */
label_80235518:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80235550;   /* 4, 2, 0x80235550 */
label_8023551C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 2u;   /* li r3,2 */
label_80235520:;
    cpu->lr = 0x80235524u;   /* continuation of the call at 80235520 */
    return 0x806179E0u;
label_80235534:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[25]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r25, 0 */
label_80235538:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80235550;   /* 12, 2, 0x80235550 */
label_8023553C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_80235540:;
    cpu->lr = 0x80235544u;   /* continuation of the call at 80235540 */
    return 0x806179E0u;
label_80235550:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[22] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lwz r22,8(r27) */
label_80235554:;
    cpu->gpr[4] = 8u;   /* li r4,8 */
label_80235558:;
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r21,-26592(r13) */
label_8023555C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[22], 25) & 0x00000001u;   /* rlwinm r0, r22, 25, 31, 31 */
label_80235560:;
    cpu->gpr[3] = cpu->gpr[21];   /* or r3, r21, r21 */
label_80235564:;
    cpu->gpr[5] = cpu->gpr[0] ^ 0x00000001u;   /* xori r5, r0, 0x0001 */
label_80235568:;
    cpu->lr = 0x8023556Cu;   /* continuation of the call at 80235568 */
    return 0x80076760u;
label_8023566C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 0 */
label_80235670:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80235728;   /* 4, 2, 0x80235728 */
label_80235674:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80235678:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_8023567C:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80235680:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_80235684:;
    cpu->gpr[7] = 1u;   /* li r7,1 */
label_80235688:;
    cpu->gpr[8] = 2u;   /* li r8,2 */
label_8023568C:;
    cpu->gpr[9] = 2u;   /* li r9,2 */
label_80235690:;
    cpu->lr = 0x80235694u;   /* continuation of the call at 80235690 */
    return 0x80615D50u;
label_80235728:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[22] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lwz r22,8(r27) */
label_8023572C:;
    cpu->gpr[4] = 8u;   /* li r4,8 */
label_80235730:;
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r21,-26592(r13) */
label_80235734:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[22], 25) & 0x00000001u;   /* rlwinm r0, r22, 25, 31, 31 */
label_80235738:;
    cpu->gpr[3] = cpu->gpr[21];   /* or r3, r21, r21 */
label_8023573C:;
    cpu->gpr[5] = cpu->gpr[0] ^ 0x00000001u;   /* xori r5, r0, 0x0001 */
label_80235740:;
    cpu->lr = 0x80235744u;   /* continuation of the call at 80235740 */
    return 0x80076760u;
label_80235918:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[27] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lwz r27,4(r27) */
label_8023591C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r27, 0 */
label_80235920:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8023542Cu;   /* loop yield: hand the head back */
        goto label_8023542C;
    }   /* 4, 2, 0x8023542C */
label_80235924:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u64 tls_res = (u64)cpu->gpr[24] + (u64)(u32)(s32)-1u;
      cpu->gpr[24] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r24, r24, -1 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[24]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80235928:;
    cpu->gpr[23] = cpu->gpr[23] + 4294967292u;   /* addi r23,r23,-4 */
label_8023592C:;
    if ((cpu->cr & 0x80000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80235420u;   /* loop yield: hand the head back */
        goto label_80235420;
    }   /* 4, 0, 0x80235420 */
label_80235930:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_80235934:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80235938:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8023593C:;
    cpu->lr = 0x80235940u;   /* continuation of the call at 8023593C */
    return 0x806176F0u;
}

u32 tls_native_fn_80235940(CPUState* cpu) {
    cpu->gpr[11] = cpu->gpr[1] + 448u;   /* addi r11,r1,448 */
    ppc_fp_available_inline(cpu, 0x80235944);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)472, false, 0u, false, 0x80235944u);   /* psq_l f31, 472(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80235948);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)464);   /* lfd f31,464(r1) */
    ppc_fp_available_inline(cpu, 0x8023594C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)456, false, 0u, false, 0x8023594Cu);   /* psq_l f30, 456(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80235950);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)448);   /* lfd f30,448(r1) */
    cpu->lr = 0x80235958u;
    return 0x80695EE0u;
}

u32 tls_native_fn_80235958(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)484);   /* lwz r0,484(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 480u;   /* addi r1,r1,480 */
    return cpu->lr;   /* blr */
}
