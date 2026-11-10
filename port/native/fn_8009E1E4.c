/* Port of fn_8009E1E4 (0x8009E1E4, game_reticle.c) - 9 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8009E1E4  tls_native_fn_8009E1E4  pc  none  0x80695EAC	0x8009E208   # piece 0
// PORT-ROW: 0x8009E208  tls_native_fn_8009E208  pc  none  0x80079ECC	0x8009E294   # piece 1
// PORT-ROW: 0x8009E294  tls_native_fn_8009E294  pc  none  0x80475DF8	0x8009E2C4   # piece 2
// PORT-ROW: 0x8009E2C4  tls_native_fn_8009E2C4  pc  none  0x805F9940	0x8009E2EC   # piece 3
// PORT-ROW: 0x8009E2EC  tls_native_fn_8009E2EC  pc  none  0x805F9940	0x8009E310   # piece 4
// PORT-ROW: 0x8009E310  tls_native_fn_8009E310  pc  none  0x805F9940	0x8009E334   # piece 5
// PORT-ROW: 0x8009E334  tls_native_fn_8009E334  pc  none   # piece 6 (returns cpu->lr)
// PORT-ROW: 0x8009E3D4  tls_native_fn_8009E3D4  pc  none  0x80695EF8	0x8009E438   # piece 7
// PORT-ROW: 0x8009E438  tls_native_fn_8009E438  pc  none  ret:164   # piece 8 (returns the caller's lr from r1+164 - 4 columns?)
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

u32 tls_native_fn_8009E1E4(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-160; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -160(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)164, cpu->gpr[0]);   /* stw r0,164(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 128u;   /* addi r11,r1,128 */
    ppc_fp_available_inline(cpu, 0x8009E1F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)144, cpu->fpr[31]);   /* stfd f31,144(r1) */
    ppc_fp_available_inline(cpu, 0x8009E1F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)152, false, 0u, false, 0x8009E1F8u);   /* psq_st f31, 152(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009E1FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)128, cpu->fpr[30]);   /* stfd f30,128(r1) */
    ppc_fp_available_inline(cpu, 0x8009E200);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x8009E200u);   /* psq_st f30, 136(r1), 0, 0 */
    cpu->lr = 0x8009E208u;
    return 0x80695EACu;
}

u32 tls_native_fn_8009E208(CPUState* cpu) {
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)176);   /* lwz r12,176(r1) */
    cpu->gpr[11] = 4294967295u;   /* li r11,-1 */
    cpu->gpr[0] = 0u;   /* li r0,0 */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[11]);   /* stw r11,0(r3) */
    cpu->gpr[27] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)168);   /* lwz r27,168(r1) */
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[12]);   /* stw r12,4(r3) */
    cpu->gpr[11] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)172);   /* lwz r11,172(r1) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)8, cpu->gpr[4]);   /* stw r4,8(r3) */
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)180);   /* lwz r28,180(r1) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)16, cpu->gpr[5]);   /* stw r5,16(r3) */
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)184);   /* lwz r29,184(r1) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)20, cpu->gpr[6]);   /* stw r6,20(r3) */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)188);   /* lwz r30,188(r1) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)24, cpu->gpr[7]);   /* stw r7,24(r3) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)28, cpu->gpr[8]);   /* stw r8,28(r3) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)32, cpu->gpr[9]);   /* stw r9,32(r3) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)36, cpu->gpr[10]);   /* stw r10,36(r3) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)40, cpu->gpr[0]);   /* stw r0,40(r3) */
    ppc_fp_available_inline(cpu, 0x8009E254);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[27] + (u32)(s32)0, false, 0u, false, 0x8009E254u);   /* psq_l f1, 0(r27), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009E258);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lfs f2,8(r27) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8009E25C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)56, (f32)cpu->fpr[2]);   /* stfs f2,56(r3) */
    ppc_fp_available_inline(cpu, 0x8009E260);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)48, false, 0u, false, 0x8009E260u);   /* psq_st f1, 48(r3), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009E264);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[27] + (u32)(s32)12);   /* lfs f0,12(r27) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8009E268);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[3] + (u32)(s32)60, (f32)cpu->fpr[0]);   /* stfs f0,60(r3) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)64, cpu->gpr[11]);   /* stw r11,64(r3) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r3) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)72, cpu->gpr[0]);   /* stw r0,72(r3) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)76, cpu->gpr[0]);   /* stw r0,76(r3) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)80, cpu->gpr[0]);   /* stw r0,80(r3) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)84, cpu->gpr[0]);   /* stw r0,84(r3) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)88, cpu->gpr[0]);   /* stw r0,88(r3) */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)92, cpu->gpr[0]);   /* stw r0,92(r3) */
    cpu->gpr[3] = cpu->gpr[3] + 96u;   /* addi r3,r3,96 */
    cpu->lr = 0x8009E294u;
    return 0x80079ECCu;
}

u32 tls_native_fn_8009E294(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)132, cpu->gpr[28]);   /* stw r28,132(r31) */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)8);   /* lwz r3,8(r31) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r0,0(r30) */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)136, cpu->gpr[0]);   /* stw r0,136(r31) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)4);   /* lwz r0,4(r30) */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)140, cpu->gpr[0]);   /* stw r0,140(r31) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)8);   /* lwz r0,8(r30) */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)144, cpu->gpr[0]);   /* stw r0,144(r31) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)12);   /* lwz r0,12(r30) */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)148, cpu->gpr[0]);   /* stw r0,148(r31) */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)152, cpu->gpr[29]);   /* stw r29,152(r31) */
    cpu->lr = 0x8009E2C4u;
    return 0x80475DF8u;
}

u32 tls_native_fn_8009E2C4(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)12, cpu->gpr[3]);   /* stw r3,12(r31) */
    cpu->gpr[3] = cpu->gpr[1] + 32u;   /* addi r3,r1,32 */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)16);   /* lwz r30,16(r31) */
    ppc_fp_available_inline(cpu, 0x8009E2D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)40);   /* lfs f0,40(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8009E2D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)24);   /* lfs f3,24(r30) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8009E2D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)8);   /* lfs f4,8(r30) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8009E2DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[4]);   /* stfs f4,32(r1) */
    ppc_fp_available_inline(cpu, 0x8009E2E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[3]);   /* stfs f3,36(r1) */
    ppc_fp_available_inline(cpu, 0x8009E2E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[0]);   /* stfs f0,40(r1) */
    cpu->lr = 0x8009E2ECu;
    return 0x805F9940u;
}

u32 tls_native_fn_8009E2EC(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x8009E2EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)36);   /* lfs f0,36(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8009E2F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = cpu->fpr[1];   /* fmr f30, f1 */
    ppc_fp_available_inline(cpu, 0x8009E2F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)20);   /* lfs f3,20(r30) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 20u;   /* addi r3,r1,20 */
    ppc_fp_available_inline(cpu, 0x8009E2FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)4);   /* lfs f4,4(r30) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8009E300);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)20, (f32)cpu->fpr[4]);   /* stfs f4,20(r1) */
    ppc_fp_available_inline(cpu, 0x8009E304);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)24, (f32)cpu->fpr[3]);   /* stfs f3,24(r1) */
    ppc_fp_available_inline(cpu, 0x8009E308);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[0]);   /* stfs f0,28(r1) */
    cpu->lr = 0x8009E310u;
    return 0x805F9940u;
}

u32 tls_native_fn_8009E310(CPUState* cpu) {
    ppc_fp_available_inline(cpu, 0x8009E310);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)32);   /* lfs f0,32(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8009E314);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = cpu->fpr[1];   /* fmr f31, f1 */
    ppc_fp_available_inline(cpu, 0x8009E318);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)16);   /* lfs f3,16(r30) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
    ppc_fp_available_inline(cpu, 0x8009E320);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lfs f4,0(r30) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8009E324);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)8, (f32)cpu->fpr[4]);   /* stfs f4,8(r1) */
    ppc_fp_available_inline(cpu, 0x8009E328);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)12, (f32)cpu->fpr[3]);   /* stfs f3,12(r1) */
    ppc_fp_available_inline(cpu, 0x8009E32C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[0]);   /* stfs f0,16(r1) */
    cpu->lr = 0x8009E334u;
    return 0x805F9940u;
}

u32 tls_native_fn_8009E334(CPUState* cpu) {
    goto label_8009E334;   /* the region is a graph: enter at the row's pc */
label_8009E334:;
    ppc_fp_available_inline(cpu, 0x8009E334);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 3u, 31u);   /* frsp f3, f31 */
label_8009E338:;
    ppc_fp_available_inline(cpu, 0x8009E338);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)56, (f32)cpu->fpr[1]);   /* stfs f1,56(r1) */
label_8009E33C:;
    ppc_fp_available_inline(cpu, 0x8009E33C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_frsp(cpu, 0u, 30u);   /* frsp f0, f30 */
label_8009E340:;
    ppc_fp_available_inline(cpu, 0x8009E340);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)60, (f32)cpu->fpr[31]);   /* stfs f31,60(r1) */
label_8009E344:;
    ppc_fp_available_inline(cpu, 0x8009E344);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_8009E348:;
    ppc_fp_available_inline(cpu, 0x8009E348);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)64, (f32)cpu->fpr[30]);   /* stfs f30,64(r1) */
label_8009E34C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8009E354;   /* 4, 1, 0x8009E354 */
label_8009E350:;
    goto label_8009E358;   /* b 0x8009E358 */
label_8009E354:;
    ppc_fp_available_inline(cpu, 0x8009E354);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = cpu->fpr[0];   /* fmr f3, f0 */
label_8009E358:;
    ppc_fp_available_inline(cpu, 0x8009E358);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)56);   /* lfs f4,56(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_8009E35C:;
    ppc_fp_available_inline(cpu, 0x8009E35C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[4], cpu->fpr[3], true);   /* fcmpo cr0, f4, f3 */
label_8009E360:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8009E368;   /* 4, 1, 0x8009E368 */
label_8009E364:;
    goto label_8009E380;   /* b 0x8009E380 */
label_8009E368:;
    ppc_fp_available_inline(cpu, 0x8009E368);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)60);   /* lfs f4,60(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_8009E36C:;
    ppc_fp_available_inline(cpu, 0x8009E36C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lfs f0,64(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009E370:;
    ppc_fp_available_inline(cpu, 0x8009E370);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[4], cpu->fpr[0], true);   /* fcmpo cr0, f4, f0 */
label_8009E374:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8009E37C;   /* 4, 1, 0x8009E37C */
label_8009E378:;
    goto label_8009E380;   /* b 0x8009E380 */
label_8009E37C:;
    ppc_fp_available_inline(cpu, 0x8009E37C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = cpu->fpr[0];   /* fmr f4, f0 */
label_8009E380:;
    ppc_fp_available_inline(cpu, 0x8009E380);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)60);   /* lfs f3,60(r31) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8009E384:;
    ppc_fp_available_inline(cpu, 0x8009E384);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31024);   /* lfs f0,-31024(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009E388:;
    ppc_fp_available_inline(cpu, 0x8009E388);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[31] + (u32)(s32)44, (f32)cpu->fpr[4]);   /* stfs f4,44(r31) */
label_8009E38C:;
    ppc_fp_available_inline(cpu, 0x8009E38C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fcmp(cpu, 0u, cpu->fpr[3], cpu->fpr[0], true);   /* fcmpo cr0, f3, f0 */
label_8009E390:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8009E3A4;   /* 12, 0, 0x8009E3A4 */
label_8009E394:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r0,4(r31) */
label_8009E398:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000004u;   /* rlwinm r0,r0,0,29,29 */
label_8009E39C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_8009E3A0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009E3AC;   /* 4, 2, 0x8009E3AC */
label_8009E3A4:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8009E3A8:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)40, cpu->gpr[0]);   /* stw r0,40(r31) */
label_8009E3AC:;
    ppc_fp_available_inline(cpu, 0x8009E3AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)48, false, 0u, false, 0x8009E3ACu);   /* psq_l f1, 48(r31), 0, 0 */
label_8009E3B0:;
    cpu->gpr[5] = cpu->gpr[1] + 44u;   /* addi r5,r1,44 */
label_8009E3B4:;
    ppc_fp_available_inline(cpu, 0x8009E3B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)56);   /* lfs f2,56(r31) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8009E3B8:;
    cpu->gpr[3] = cpu->gpr[1] + 68u;   /* addi r3,r1,68 */
label_8009E3BC:;
    ppc_fp_available_inline(cpu, 0x8009E3BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[2]);   /* stfs f2,52(r1) */
label_8009E3C0:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26568);   /* lwz r4,-26568(r13) */
label_8009E3C4:;
    ppc_fp_available_inline(cpu, 0x8009E3C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x8009E3C4u);   /* psq_st f1, 0(r5), 0, 0 */
label_8009E3C8:;
    ppc_fp_available_inline(cpu, 0x8009E3C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)60);   /* lfs f1,60(r31) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8009E3CC:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)132);   /* lwz r6,132(r31) */
label_8009E3D0:;
    cpu->lr = 0x8009E3D4u;   /* continuation of the call at 8009E3D0 */
    return 0x8007A36Cu;
}

u32 tls_native_fn_8009E3D4(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r0,68(r1) */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)96, cpu->gpr[0]);   /* stw r0,96(r31) */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lwz r4,72(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)76);   /* lwz r0,76(r1) */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)104, cpu->gpr[0]);   /* stw r0,104(r31) */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)100, cpu->gpr[4]);   /* stw r4,100(r31) */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)80);   /* lwz r4,80(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lwz r0,84(r1) */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)112, cpu->gpr[0]);   /* stw r0,112(r31) */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)108, cpu->gpr[4]);   /* stw r4,108(r31) */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)88);   /* lwz r4,88(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)92);   /* lwz r0,92(r1) */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)120, cpu->gpr[0]);   /* stw r0,120(r31) */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)116, cpu->gpr[4]);   /* stw r4,116(r31) */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lwz r4,96(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)100);   /* lwz r0,100(r1) */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)128, cpu->gpr[0]);   /* stw r0,128(r31) */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)124, cpu->gpr[4]);   /* stw r4,124(r31) */
    ppc_fp_available_inline(cpu, 0x8009E420);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)152, false, 0u, false, 0x8009E420u);   /* psq_l f31, 152(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009E424);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lfd f31,144(r1) */
    ppc_fp_available_inline(cpu, 0x8009E428);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x8009E428u);   /* psq_l f30, 136(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8009E42C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lfd f30,128(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 128u;   /* addi r11,r1,128 */
    cpu->lr = 0x8009E438u;
    return 0x80695EF8u;
}

u32 tls_native_fn_8009E438(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)164);   /* lwz r0,164(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 160u;   /* addi r1,r1,160 */
    return cpu->lr;   /* blr */
}
