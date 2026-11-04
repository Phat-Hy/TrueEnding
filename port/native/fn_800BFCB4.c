/* Port of fn_800BFCB4 (0x800BFCB4, game_motion.c) - 9 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 14 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x800BFCB4  tls_native_fn_800BFCB4  pc  none  0x80695E9C  0x800BFCD8
// PORT-ROW: 0x800BFCD8  tls_native_fn_800BFCD8  pc  none  0x80076760  0x800BFD20
// PORT-ROW: 0x800BFD20  tls_native_fn_800BFD20  pc  none  0x80076760  0x800BFD30
// PORT-ROW: 0x800BFD30  tls_native_fn_800BFD30  pc  none  0x80076760  0x800BFD40
// PORT-ROW: 0x800BFD40  tls_native_fn_800BFD40  pc  none  0x800761A8  0x800BFD48
// PORT-ROW: 0x800BFD48  tls_native_fn_800BFD48  pc  none  0x806134E0  0x800BFD4C
// PORT-ROW: 0x800BFD4C  tls_native_fn_800BFD4C  pc  none  0x80612E80  0x800BFD58
// PORT-ROW: 0x800BFD58  tls_native_fn_800BFD58  pc  none  0x80612E80  0x800BFD64
// PORT-ROW: 0x800BFD64  tls_native_fn_800BFD64  pc  none  0x80612E80  0x800BFD70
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

u32 tls_native_fn_800BFCB4(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-256; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -256(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)260, cpu->gpr[0]);   /* stw r0,260(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 224u;   /* addi r11,r1,224 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)240, cpu->fpr[31]);   /* stfd f31,240(r1) */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)248, false, 0u, false, 0x800BFCC8u);   /* psq_st f31, 248(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)224, cpu->fpr[30]);   /* stfd f30,224(r1) */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)232, false, 0u, false, 0x800BFCD0u);   /* psq_st f30, 232(r1), 0, 0 */
    cpu->lr = 0x800BFCD8u;
    return 0x80695E9Cu;
}

u32 tls_native_fn_800BFCD8(CPUState* cpu) {
    cpu->gpr[24] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r24,-26592(r13) */
    cpu->gpr[3] = 0x43300000u;   /* lis r3,17200 */
    cpu->gpr[23] = cpu->gpr[4];   /* or r23, r4, r4 */
    cpu->gpr[27] = cpu->gpr[5];   /* or r27, r5, r5 */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)208);   /* lwz r0,208(r24) */
    cpu->fpr[30] = cpu->fpr[1];   /* fmr f30, f1 */
    cpu->fpr[31] = cpu->fpr[2];   /* fmr f31, f2 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)160, cpu->gpr[3]);   /* stw r3,160(r1) */
    cpu->gpr[28] = cpu->gpr[6];   /* or r28, r6, r6 */
    cpu->gpr[29] = cpu->gpr[7];   /* or r29, r7, r7 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)168, cpu->gpr[3]);   /* stw r3,168(r1) */
    cpu->gpr[30] = cpu->gpr[8];   /* or r30, r8, r8 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)40, cpu->gpr[0]);   /* stw r0,40(r1) */
    cpu->gpr[31] = cpu->gpr[9];   /* or r31, r9, r9 */
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
    cpu->gpr[4] = 8u;   /* li r4,8 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800BFD20u;
    return 0x80076760u;
}

u32 tls_native_fn_800BFD20(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
    cpu->gpr[4] = 9u;   /* li r4,9 */
    cpu->gpr[5] = 7u;   /* li r5,7 */
    cpu->lr = 0x800BFD30u;
    return 0x80076760u;
}

u32 tls_native_fn_800BFD30(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
    cpu->gpr[4] = 10u;   /* li r4,10 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800BFD40u;
    return 0x80076760u;
}

u32 tls_native_fn_800BFD40(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->lr = 0x800BFD48u;
    return 0x800761A8u;
}

u32 tls_native_fn_800BFD48(CPUState* cpu) {
    cpu->lr = 0x800BFD4Cu;
    return 0x806134E0u;
}

u32 tls_native_fn_800BFD4C(CPUState* cpu) {
    cpu->gpr[3] = 9u;   /* li r3,9 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->lr = 0x800BFD58u;
    return 0x80612E80u;
}

u32 tls_native_fn_800BFD58(CPUState* cpu) {
    cpu->gpr[3] = 11u;   /* li r3,11 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->lr = 0x800BFD64u;
    return 0x80612E80u;
}

u32 tls_native_fn_800BFD64(CPUState* cpu) {
    cpu->gpr[3] = 13u;   /* li r3,13 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->lr = 0x800BFD70u;
    return 0x80612E80u;
}
