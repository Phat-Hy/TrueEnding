/* Port of cursor_applyAnimationTrack (0x80097E80, game_cursor.c) - 7 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 10 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x80097E80  tls_native_fn_80097E80  pc  none  0x80695E78  0x80097EB4
// PORT-ROW: 0x80097F0C  tls_native_fn_80097F0C  pc  none  0x800DC6B4  0x80097F18
// PORT-ROW: 0x800980B4  tls_native_fn_800980B4  pc  none  0x8069533C  0x800980C8
// PORT-ROW: 0x800980C8  tls_native_fn_800980C8  pc  none  0x80013DC4  0x800980D8
// PORT-ROW: 0x800980D8  tls_native_fn_800980D8  pc  none  0x80013F78  0x800980FC
// PORT-ROW: 0x800980FC  tls_native_fn_800980FC  pc  none  0x8006B174  0x80098108
// PORT-ROW: 0x80098108  tls_native_fn_80098108  pc  none  0x8069533C  0x80098110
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

u32 tls_native_fn_80097E80(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-272; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -272(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)276, cpu->gpr[0]);   /* stw r0,276(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 208u;   /* addi r11,r1,208 */
    ppc_fp_available_inline(cpu, 0x80097E90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)256, cpu->fpr[31]);   /* stfd f31,256(r1) */
    ppc_fp_available_inline(cpu, 0x80097E94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)264, false, 0u, false, 0x80097E94u);   /* psq_st f31, 264(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80097E98);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)240, cpu->fpr[30]);   /* stfd f30,240(r1) */
    ppc_fp_available_inline(cpu, 0x80097E9C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)248, false, 0u, false, 0x80097E9Cu);   /* psq_st f30, 248(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80097EA0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)224, cpu->fpr[29]);   /* stfd f29,224(r1) */
    ppc_fp_available_inline(cpu, 0x80097EA4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)232, false, 0u, false, 0x80097EA4u);   /* psq_st f29, 232(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80097EA8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)208, cpu->fpr[28]);   /* stfd f28,208(r1) */
    ppc_fp_available_inline(cpu, 0x80097EAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)216, false, 0u, false, 0x80097EACu);   /* psq_st f28, 216(r1), 0, 0 */
    cpu->lr = 0x80097EB4u;
    return 0x80695E78u;
}

u32 tls_native_fn_80097F0C(CPUState* cpu) {
    cpu->gpr[19] = cpu->gpr[3];   /* or r19, r3, r3 */
    cpu->gpr[3] = cpu->gpr[14] + 614u;   /* addi r3,r14,614 */
    cpu->lr = 0x80097F18u;
    return 0x800DC6B4u;
}

u32 tls_native_fn_800980B4(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)100, cpu->gpr[21]);   /* stw r21,100(r1) */
    cpu->gpr[16] = cpu->gpr[3];   /* or r16, r3, r3 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)104, cpu->gpr[21]);   /* stw r21,104(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)108, cpu->gpr[21]);   /* stw r21,108(r1) */
    cpu->lr = 0x800980C8u;
    return 0x8069533Cu;
}

u32 tls_native_fn_800980C8(CPUState* cpu) {
    cpu->gpr[17] = cpu->gpr[3];   /* or r17, r3, r3 */
    cpu->gpr[3] = cpu->gpr[1] + 100u;   /* addi r3,r1,100 */
    cpu->gpr[4] = cpu->gpr[17];   /* or r4, r17, r17 */
    cpu->lr = 0x800980D8u;
    return 0x80013DC4u;
}

u32 tls_native_fn_800980D8(CPUState* cpu) {
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lbz r0,24(r1) */
    cpu->gpr[3] = cpu->gpr[1] + 100u;   /* addi r3,r1,100 */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)20, (u8)cpu->gpr[0]);   /* stb r0,20(r1) */
    cpu->gpr[6] = cpu->gpr[16];   /* or r6, r16, r16 */
    cpu->gpr[7] = cpu->gpr[16] + cpu->gpr[17];   /* add r7, r16, r17 */
    cpu->gpr[8] = cpu->gpr[1] + 20u;   /* addi r8,r1,20 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800980FCu;
    return 0x80013F78u;
}

u32 tls_native_fn_800980FC(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[1] + 100u;   /* addi r4,r1,100 */
    cpu->gpr[3] = cpu->gpr[1] + 88u;   /* addi r3,r1,88 */
    cpu->lr = 0x80098108u;
    return 0x8006B174u;
}

u32 tls_native_fn_80098108(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[24] + 968u;   /* addi r3,r24,968 */
    cpu->lr = 0x80098110u;
    return 0x8069533Cu;
}
