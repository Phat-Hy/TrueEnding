/* Port of fn_804914BC (0x804914BC, game_coliseum_enemy.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x804914BC  tls_native_fn_804914BC  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_804914BC(CPUState* cpu) {
    goto label_804914BC;   /* the region is a graph: enter at the row's pc */
label_804914BC:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-48; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -48(r1) */
label_804914C0:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_804914C4:;
    cpu->gpr[7] = cpu->gpr[3];   /* or r7, r3, r3 */
label_804914C8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
label_804914CC:;
    cpu->gpr[5] = cpu->gpr[1] + 24u;   /* addi r5,r1,24 */
label_804914D0:;
    cpu->gpr[6] = cpu->gpr[1] + 8u;   /* addi r6,r1,8 */
label_804914D4:;
    ppc_fp_available_inline(cpu, 0x804914D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lfs f2,8(r3) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_804914D8:;
    cpu->gpr[3] = cpu->gpr[4];   /* or r3, r4, r4 */
label_804914DC:;
    ppc_fp_available_inline(cpu, 0x804914DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[7] + (u32)(s32)0, false, 0u, false, 0x804914DCu);   /* psq_l f1, 0(r7), 0, 0 */
label_804914E0:;
    cpu->gpr[4] = cpu->gpr[6];   /* or r4, r6, r6 */
label_804914E4:;
    ppc_fp_available_inline(cpu, 0x804914E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)12);   /* lfs f0,12(r7) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_804914E8:;
    ppc_fp_available_inline(cpu, 0x804914E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x804914E8u);   /* psq_st f1, 0(r5), 0, 0 */
label_804914EC:;
    ppc_fp_available_inline(cpu, 0x804914EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[2]);   /* stfs f2,32(r1) */
label_804914F0:;
    ppc_fp_available_inline(cpu, 0x804914F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[0]);   /* stfs f0,36(r1) */
label_804914F4:;
    ppc_fp_available_inline(cpu, 0x804914F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x804914F4u);   /* psq_st f1, 0(r6), 0, 0 */
label_804914F8:;
    ppc_fp_available_inline(cpu, 0x804914F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[2]);   /* stfs f2,16(r1) */
label_804914FC:;
    ppc_fp_available_inline(cpu, 0x804914FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)20, (f32)cpu->fpr[0]);   /* stfs f0,20(r1) */
label_80491500:;
    cpu->lr = 0x80491504u;   /* the chunk's bl */
    goto label_804918A4;   /* INLINED: the callee cannot return, so its code is in this region */
label_804918A4:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-112; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -112(r1) */
label_804918A8:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_804918AC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)116, cpu->gpr[0]);   /* stw r0,116(r1) */
label_804918B0:;
    cpu->gpr[11] = cpu->gpr[1] + 80u;   /* addi r11,r1,80 */
label_804918B4:;
    ppc_fp_available_inline(cpu, 0x804918B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->fpr[31]);   /* stfd f31,96(r1) */
label_804918B8:;
    ppc_fp_available_inline(cpu, 0x804918B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x804918B8u);   /* psq_st f31, 104(r1), 0, 0 */
label_804918BC:;
    ppc_fp_available_inline(cpu, 0x804918BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)80, cpu->fpr[30]);   /* stfd f30,80(r1) */
label_804918C0:;
    ppc_fp_available_inline(cpu, 0x804918C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)88, false, 0u, false, 0x804918C0u);   /* psq_st f30, 88(r1), 0, 0 */
label_804918C4:;
    cpu->lr = 0x804918C8u;   /* continuation of the call at 804918C4 */
    return 0x80695E9Cu;
}
