/* Port of fn_80233D74 (0x80233D74, game_res_effect.c) - 2 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 20 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x802341C0  tls_native_fn_802341C0  pc  none  0x80680CF8  0x802341C4
// PORT-ROW: 0x80234624  tls_native_fn_80234624  pc  none  ret:100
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

u32 tls_native_fn_802341C0(CPUState* cpu) {
    cpu->lr = 0x802341C4u;
    return 0x80680CF8u;
}

u32 tls_native_fn_80234624(CPUState* cpu) {
    cpu->gpr[5] = 0x41780000u;   /* lis r5,16760 */
    cpu->gpr[4] = 0x80740000u;   /* lis r4,-32652 */
    cpu->gpr[0] = cpu->gpr[5] + 29855u;   /* addi r0,r5,29855 */
    cpu->fpr[3] = tls_ldf64(cpu, cpu->gpr[4] + (u32)(s32)12152);   /* lfd f3,12152(r4) */
    cpu->gpr[0] = (u32)(((s64)(s32)cpu->gpr[0] * (s64)(s32)cpu->gpr[3]) >> 32);   /* mulhw r0, r0, r3 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21644);   /* lfs f1,-21644(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 0u, 30u, 29u);   /* fsubs f0, f30, f29 */
    { u32 value = cpu->gpr[0];
      cpu->gpr[0] = (u32)((s32)value >> 8u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 8)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r0, 8 */
    cpu->gpr[4] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r4, r0, 1, 31, 31 */
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[4];   /* add r0, r0, r4 */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 1001);   /* mulli r0, r0, 1001 */
    cpu->gpr[0] = cpu->gpr[3] - cpu->gpr[0];   /* subf r0, r0, r3 */
    cpu->gpr[0] = cpu->gpr[0] ^ 0x80000000u;   /* xoris r0, r0, 0x8000 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
    cpu->fpr[2] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lfd f2,16(r1) */
    ppc_fsubs(cpu, 2u, 2u, 3u);   /* fsubs f2, f2, f3 */
    ppc_fdivs(cpu, 1u, 2u, 1u);   /* fdivs f1, f2, f1 */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[0], cpu->fpr[1], cpu->fpr[29], true, false, false, &r)) cpu->fpr[2] = cpu->ps1[2] = r; }   /* fmadds f2, f0, f1, f29 */
    ppc_fadds(cpu, 0u, 31u, 2u);   /* fadds f0, f31, f2 */
    tls_stf32(cpu, cpu->gpr[30] + (u32)(s32)312, (f32)cpu->fpr[0]);   /* stfs f0,312(r30) */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)88, false, 0u, false, 0x80234674u);   /* psq_l f31, 88(r1), 0, 0 */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)80);   /* lfd f31,80(r1) */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x8023467Cu);   /* psq_l f30, 72(r1), 0, 0 */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lfd f30,64(r1) */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)56, false, 0u, false, 0x80234684u);   /* psq_l f29, 56(r1), 0, 0 */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfd f29,48(r1) */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)40, false, 0u, false, 0x8023468Cu);   /* psq_l f28, 40(r1), 0, 0 */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)32);   /* lfd f28,32(r1) */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)100);   /* lwz r0,100(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 96u;   /* addi r1,r1,96 */
    return cpu->lr;   /* blr */
}
