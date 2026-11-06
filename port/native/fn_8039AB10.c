/* Port of fn_8039AB10 (0x8039AB10, game_system_net_ghost.c) - 7 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 4 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x8039AB10  tls_native_fn_8039AB10  pc  none  0x80695E9C  0x8039AB4C
// PORT-ROW: 0x8039AD98  tls_native_fn_8039AD98  pc  none  0x805F93C0  0x8039ADA8
// PORT-ROW: 0x8039ADA8  tls_native_fn_8039ADA8  pc  none  0x805F8E70  0x8039ADC4
// PORT-ROW: 0x8039ADC4  tls_native_fn_8039ADC4  pc  none  0x805F93C0  0x8039ADD4
// PORT-ROW: 0x8039ADD4  tls_native_fn_8039ADD4  pc  none  0x805F9990  0x8039ADE0
// PORT-ROW: 0x8039ADE0  tls_native_fn_8039ADE0  pc  none  0x803ACE18  0x8039AE00
// PORT-ROW: 0x8039AF40  tls_native_fn_8039AF40  pc  none  ret:404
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

u32 tls_native_fn_8039AB10(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-400; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -400(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)404, cpu->gpr[0]);   /* stw r0,404(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 320u;   /* addi r11,r1,320 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)384, cpu->fpr[31]);   /* stfd f31,384(r1) */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)392, false, 0u, false, 0x8039AB24u);   /* psq_st f31, 392(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)368, cpu->fpr[30]);   /* stfd f30,368(r1) */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)376, false, 0u, false, 0x8039AB2Cu);   /* psq_st f30, 376(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)352, cpu->fpr[29]);   /* stfd f29,352(r1) */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)360, false, 0u, false, 0x8039AB34u);   /* psq_st f29, 360(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)336, cpu->fpr[28]);   /* stfd f28,336(r1) */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)344, false, 0u, false, 0x8039AB3Cu);   /* psq_st f28, 344(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)320, cpu->fpr[27]);   /* stfd f27,320(r1) */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)328, false, 0u, false, 0x8039AB44u);   /* psq_st f27, 328(r1), 0, 0 */
    cpu->lr = 0x8039AB4Cu;
    return 0x80695E9Cu;
}

u32 tls_native_fn_8039AD98(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[1] + 68u;   /* addi r4,r1,68 */
    cpu->gpr[3] = cpu->gpr[1] + 144u;   /* addi r3,r1,144 */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    cpu->lr = 0x8039ADA8u;
    return 0x805F93C0u;
}

u32 tls_native_fn_8039ADA8(CPUState* cpu) {
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)56, (f32)cpu->fpr[27]);   /* stfs f27,56(r1) */
    cpu->gpr[3] = cpu->gpr[1] + 96u;   /* addi r3,r1,96 */
    cpu->gpr[4] = 121u;   /* li r4,121 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)60, (f32)cpu->fpr[27]);   /* stfs f27,60(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)64, (f32)cpu->fpr[28]);   /* stfs f28,64(r1) */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)1336);   /* lfs f1,1336(r29) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->lr = 0x8039ADC4u;
    return 0x805F8E70u;
}

u32 tls_native_fn_8039ADC4(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[1] + 56u;   /* addi r4,r1,56 */
    cpu->gpr[3] = cpu->gpr[1] + 96u;   /* addi r3,r1,96 */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    cpu->lr = 0x8039ADD4u;
    return 0x805F93C0u;
}

u32 tls_native_fn_8039ADD4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 68u;   /* addi r3,r1,68 */
    cpu->gpr[4] = cpu->gpr[1] + 56u;   /* addi r4,r1,56 */
    cpu->lr = 0x8039ADE0u;
    return 0x805F9990u;
}

u32 tls_native_fn_8039ADE0(CPUState* cpu) {
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[30], true);   /* fcmpo cr0, f1, f30 */
    cpu->gpr[0] = cpu->cr;   /* mfcr r0 */
    cpu->gpr[23] = tls_rotl32(cpu->gpr[0], 2) & 0x00000001u;   /* rlwinm r23, r0, 2, 31, 31 */
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
    cpu->gpr[4] = cpu->gpr[26];   /* or r4, r26, r26 */
    cpu->gpr[5] = cpu->gpr[1] + 80u;   /* addi r5,r1,80 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->lr = 0x8039AE00u;
    return 0x803ACE18u;
}

u32 tls_native_fn_8039AF40(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)404);   /* lwz r0,404(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 400u;   /* addi r1,r1,400 */
    return cpu->lr;   /* blr */
}
