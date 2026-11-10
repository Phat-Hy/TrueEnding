/* Port of fn_804918A4 (0x804918A4, game_coliseum_enemy.c) - 3 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x804918A4  tls_native_fn_804918A4  pc  none  0x80695E9C  0x804918C8
// PORT-ROW: 0x80491C88  tls_native_fn_80491C88  pc  none  0x805F9920  0x80491CC4
// PORT-ROW: 0x80491D40  tls_native_fn_80491D40  pc  none  ret:116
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

u32 tls_native_fn_804918A4(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-112; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -112(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)116, cpu->gpr[0]);   /* stw r0,116(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 80u;   /* addi r11,r1,80 */
    ppc_fp_available_inline(cpu, 0x804918B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->fpr[31]);   /* stfd f31,96(r1) */
    ppc_fp_available_inline(cpu, 0x804918B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x804918B8u);   /* psq_st f31, 104(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x804918BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)80, cpu->fpr[30]);   /* stfd f30,80(r1) */
    ppc_fp_available_inline(cpu, 0x804918C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)88, false, 0u, false, 0x804918C0u);   /* psq_st f30, 88(r1), 0, 0 */
    cpu->lr = 0x804918C8u;
    return 0x80695E9Cu;
}

u32 tls_native_fn_80491C88(CPUState* cpu) {
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)20);   /* lfs f4,20(r29) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->fpr[30] = cpu->fpr[1];   /* fmr f30, f1 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)8);   /* lfs f0,8(r31) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)16);   /* lfs f3,16(r29) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lfs f2,4(r31) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 4u, 4u, 0u);   /* fsubs f4, f4, f0 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)12);   /* lfs f1,12(r29) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lfs f0,0(r31) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 2u, 3u, 2u);   /* fsubs f2, f3, f2 */
    ppc_fsubs(cpu, 0u, 1u, 0u);   /* fsubs f0, f1, f0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)12, (f32)cpu->fpr[2]);   /* stfs f2,12(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)8, (f32)cpu->fpr[0]);   /* stfs f0,8(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[4]);   /* stfs f4,16(r1) */
    cpu->lr = 0x80491CC4u;
    return 0x805F9920u;
}

u32 tls_native_fn_80491D40(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r0,116(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 112u;   /* addi r1,r1,112 */
    return cpu->lr;   /* blr */
}
