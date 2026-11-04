/* Port of fn_8009C84C (0x8009C84C, game_reticle.c) - 4 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 3 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x8009C84C  tls_native_fn_8009C84C  pc  none  0x80695EA8  0x8009C8B0
// PORT-ROW: 0x8009C9F8  tls_native_fn_8009C9F8  pc  none  0x8068AD58  0x8009CA04
// PORT-ROW: 0x8009CA04  tls_native_fn_8009CA04  pc  none  0x800D5C84  0x8009CA24
// PORT-ROW: 0x8009CC18  tls_native_fn_8009CC18  pc  none  ret:292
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

u32 tls_native_fn_8009C84C(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-288; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -288(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)292, cpu->gpr[0]);   /* stw r0,292(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 128u;   /* addi r11,r1,128 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)272, cpu->fpr[31]);   /* stfd f31,272(r1) */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)280, false, 0u, false, 0x8009C860u);   /* psq_st f31, 280(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)256, cpu->fpr[30]);   /* stfd f30,256(r1) */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)264, false, 0u, false, 0x8009C868u);   /* psq_st f30, 264(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)240, cpu->fpr[29]);   /* stfd f29,240(r1) */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)248, false, 0u, false, 0x8009C870u);   /* psq_st f29, 248(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)224, cpu->fpr[28]);   /* stfd f28,224(r1) */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)232, false, 0u, false, 0x8009C878u);   /* psq_st f28, 232(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)208, cpu->fpr[27]);   /* stfd f27,208(r1) */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)216, false, 0u, false, 0x8009C880u);   /* psq_st f27, 216(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)192, cpu->fpr[26]);   /* stfd f26,192(r1) */
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)200, false, 0u, false, 0x8009C888u);   /* psq_st f26, 200(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)176, cpu->fpr[25]);   /* stfd f25,176(r1) */
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)184, false, 0u, false, 0x8009C890u);   /* psq_st f25, 184(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)160, cpu->fpr[24]);   /* stfd f24,160(r1) */
    ppc_psq_store_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)168, false, 0u, false, 0x8009C898u);   /* psq_st f24, 168(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)144, cpu->fpr[23]);   /* stfd f23,144(r1) */
    ppc_psq_store_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)152, false, 0u, false, 0x8009C8A0u);   /* psq_st f23, 152(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)128, cpu->fpr[22]);   /* stfd f22,128(r1) */
    ppc_psq_store_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x8009C8A8u);   /* psq_st f22, 136(r1), 0, 0 */
    cpu->lr = 0x8009C8B0u;
    return 0x80695EA8u;
}

u32 tls_native_fn_8009C9F8(CPUState* cpu) {
    ppc_frsp(cpu, 22u, 1u);   /* frsp f22, f1 */
    cpu->fpr[1] = cpu->fpr[23];   /* fmr f1, f23 */
    cpu->lr = 0x8009CA04u;
    return 0x8068AD58u;
}

u32 tls_native_fn_8009CA04(CPUState* cpu) {
    ppc_frsp(cpu, 3u, 1u);   /* frsp f3, f1 */
    cpu->gpr[3] = cpu->gpr[1] + 56u;   /* addi r3,r1,56 */
    cpu->fpr[1] = cpu->fpr[27];   /* fmr f1, f27 */
    cpu->fpr[2] = cpu->fpr[26];   /* fmr f2, f26 */
    cpu->fpr[4] = cpu->fpr[22];   /* fmr f4, f22 */
    cpu->fpr[5] = cpu->fpr[25];   /* fmr f5, f25 */
    cpu->fpr[6] = cpu->fpr[24];   /* fmr f6, f24 */
    cpu->lr = 0x8009CA24u;
    return 0x800D5C84u;
}

u32 tls_native_fn_8009CC18(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)292);   /* lwz r0,292(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 288u;   /* addi r1,r1,288 */
    return cpu->lr;   /* blr */
}
