/* Port of fn_8010C3E4 (0x8010C3E4, game_phys_spring.c) - 3 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 6 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x8010C3E4  tls_native_fn_8010C3E4  pc  none  0x80695E88  0x8010C428
// PORT-ROW: 0x8010C830  tls_native_fn_8010C830  pc  none  0x80219558  0x8010C83C
// PORT-ROW: 0x8010C938  tls_native_fn_8010C938  pc  none  ret:212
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

u32 tls_native_fn_8010C3E4(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-208; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -208(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)212, cpu->gpr[0]);   /* stw r0,212(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 112u;   /* addi r11,r1,112 */
    ppc_fp_available_inline(cpu, 0x8010C3F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)192, cpu->fpr[31]);   /* stfd f31,192(r1) */
    ppc_fp_available_inline(cpu, 0x8010C3F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)200, false, 0u, false, 0x8010C3F8u);   /* psq_st f31, 200(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8010C3FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)176, cpu->fpr[30]);   /* stfd f30,176(r1) */
    ppc_fp_available_inline(cpu, 0x8010C400);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)184, false, 0u, false, 0x8010C400u);   /* psq_st f30, 184(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8010C404);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)160, cpu->fpr[29]);   /* stfd f29,160(r1) */
    ppc_fp_available_inline(cpu, 0x8010C408);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)168, false, 0u, false, 0x8010C408u);   /* psq_st f29, 168(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8010C40C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)144, cpu->fpr[28]);   /* stfd f28,144(r1) */
    ppc_fp_available_inline(cpu, 0x8010C410);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)152, false, 0u, false, 0x8010C410u);   /* psq_st f28, 152(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8010C414);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)128, cpu->fpr[27]);   /* stfd f27,128(r1) */
    ppc_fp_available_inline(cpu, 0x8010C418);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x8010C418u);   /* psq_st f27, 136(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8010C41C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)112, cpu->fpr[26]);   /* stfd f26,112(r1) */
    ppc_fp_available_inline(cpu, 0x8010C420);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)120, false, 0u, false, 0x8010C420u);   /* psq_st f26, 120(r1), 0, 0 */
    cpu->lr = 0x8010C428u;
    return 0x80695E88u;
}

u32 tls_native_fn_8010C830(CPUState* cpu) {
    cpu->gpr[18] = cpu->gpr[3];   /* or r18, r3, r3 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)80);   /* lwz r3,80(r30) */
    cpu->lr = 0x8010C83Cu;
    return 0x80219558u;
}

u32 tls_native_fn_8010C938(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)212);   /* lwz r0,212(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 208u;   /* addi r1,r1,208 */
    return cpu->lr;   /* blr */
}
