/* Port of player_transformBoundingSphe (0x80051CD8, game_player.c) - 2 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 1 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x80051CD8  tls_native_fn_80051CD8  pc  none  0x805F8CA0  0x80051D44
// PORT-ROW: 0x80051D44  tls_native_fn_80051D44  pc  none  0x805F93C0  0x80051D68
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

u32 tls_native_fn_80051CD8(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-144; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -144(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    ppc_fp_available_inline(cpu, 0x80051CE0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lfs f0,12(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)148, cpu->gpr[0]);   /* stw r0,148(r1) */
    ppc_fp_available_inline(cpu, 0x80051CE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)12, false, 0u, false, 0x80051CE8u);   /* psq_l f1, 12(r4), 0, 0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)140, cpu->gpr[31]);   /* stw r31,140(r1) */
    cpu->gpr[31] = cpu->gpr[1] + 72u;   /* addi r31,r1,72 */
    ppc_fp_available_inline(cpu, 0x80051CF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)20, false, 0u, false, 0x80051CF4u);   /* psq_l f2, 20(r4), 0, 0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)136, cpu->gpr[30]);   /* stw r30,136(r1) */
    ppc_fp_available_inline(cpu, 0x80051CFC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)28, false, 0u, false, 0x80051CFCu);   /* psq_l f3, 28(r4), 0, 0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)132, cpu->gpr[29]);   /* stw r29,132(r1) */
    cpu->gpr[29] = cpu->gpr[4];   /* or r29, r4, r4 */
    ppc_fp_available_inline(cpu, 0x80051D08);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)36, false, 0u, false, 0x80051D08u);   /* psq_l f4, 36(r4), 0, 0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)128, cpu->gpr[28]);   /* stw r28,128(r1) */
    cpu->gpr[28] = cpu->gpr[3];   /* or r28, r3, r3 */
    ppc_fp_available_inline(cpu, 0x80051D14);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)44, false, 0u, false, 0x80051D14u);   /* psq_l f5, 44(r4), 0, 0 */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    ppc_fp_available_inline(cpu, 0x80051D1C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)52, false, 0u, false, 0x80051D1Cu);   /* psq_l f6, 52(r4), 0, 0 */
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
    ppc_fp_available_inline(cpu, 0x80051D24);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[0]);   /* stfs f0,44(r1) */
    ppc_fp_available_inline(cpu, 0x80051D28);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)0, false, 0u, false, 0x80051D28u);   /* psq_st f1, 0(r31), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80051D2C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[31] + (u32)(s32)8, false, 0u, false, 0x80051D2Cu);   /* psq_st f2, 8(r31), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80051D30);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[31] + (u32)(s32)16, false, 0u, false, 0x80051D30u);   /* psq_st f3, 16(r31), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80051D34);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[31] + (u32)(s32)24, false, 0u, false, 0x80051D34u);   /* psq_st f4, 24(r31), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80051D38);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[31] + (u32)(s32)32, false, 0u, false, 0x80051D38u);   /* psq_st f5, 32(r31), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80051D3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[31] + (u32)(s32)40, false, 0u, false, 0x80051D3Cu);   /* psq_st f6, 40(r31), 0, 0 */
    cpu->lr = 0x80051D44u;
    return 0x805F8CA0u;
}

u32 tls_native_fn_80051D44(CPUState* cpu) {
    cpu->gpr[30] = cpu->gpr[1] + 20u;   /* addi r30,r1,20 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x80051D48u);   /* psq_l f1, 0(r28), 0, 0 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)8);   /* lfs f2,8(r28) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x80051D54u);   /* psq_st f1, 0(r30), 0, 0 */
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
    cpu->gpr[5] = cpu->gpr[30];   /* or r5, r30, r30 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[2]);   /* stfs f2,28(r1) */
    cpu->lr = 0x80051D68u;
    return 0x805F93C0u;
}
