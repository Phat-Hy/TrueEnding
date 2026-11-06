/* Port of fn_80231508 (0x80231508, game_res_sound.c) - 5 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8023158C  tls_native_fn_8023158C  pc  none  0x805F8E70  0x8023159C
// PORT-ROW: 0x8023159C  tls_native_fn_8023159C  pc  none  0x805F89F0  0x802315AC
// PORT-ROW: 0x80231684  tls_native_fn_80231684  pc  none  0x805F89F0  0x80231694
// PORT-ROW: 0x80231694  tls_native_fn_80231694  pc  none  0x805F89F0  0x802316A4
// PORT-ROW: 0x80231710  tls_native_fn_80231710  pc  none  ret:340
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

u32 tls_native_fn_8023158C(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)208);   /* lfs f1,208(r31) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 176u;   /* addi r3,r1,176 */
    cpu->gpr[4] = 120u;   /* li r4,120 */
    cpu->lr = 0x8023159Cu;
    return 0x805F8E70u;
}

u32 tls_native_fn_8023159C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 128u;   /* addi r3,r1,128 */
    cpu->gpr[4] = cpu->gpr[1] + 176u;   /* addi r4,r1,176 */
    cpu->gpr[5] = cpu->gpr[1] + 224u;   /* addi r5,r1,224 */
    cpu->lr = 0x802315ACu;
    return 0x805F89F0u;
}

u32 tls_native_fn_80231684(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[1] + 272u;   /* addi r4,r1,272 */
    cpu->gpr[3] = cpu->gpr[1] + 32u;   /* addi r3,r1,32 */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    cpu->lr = 0x80231694u;
    return 0x805F89F0u;
}

u32 tls_native_fn_80231694(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[1] + 272u;   /* addi r4,r1,272 */
    cpu->gpr[3] = cpu->gpr[31] + 56u;   /* addi r3,r31,56 */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    cpu->lr = 0x802316A4u;
    return 0x805F89F0u;
}

u32 tls_native_fn_80231710(CPUState* cpu) {
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)128);   /* lfs f7,128(r31) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lfs f0,20(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)132);   /* lfs f8,132(r31) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    ppc_fadds(cpu, 0u, 7u, 0u);   /* fadds f0, f7, f0 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)136);   /* lfs f7,136(r31) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[31] + (u32)(s32)128, (f32)cpu->fpr[0]);   /* stfs f0,128(r31) */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lfs f0,24(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fadds(cpu, 0u, 8u, 0u);   /* fadds f0, f8, f0 */
    tls_stf32(cpu, cpu->gpr[31] + (u32)(s32)132, (f32)cpu->fpr[0]);   /* stfs f0,132(r31) */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lfs f0,28(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fadds(cpu, 0u, 7u, 0u);   /* fadds f0, f7, f0 */
    tls_stf32(cpu, cpu->gpr[31] + (u32)(s32)136, (f32)cpu->fpr[0]);   /* stfs f0,136(r31) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)340);   /* lwz r0,340(r1) */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)332);   /* lwz r31,332(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 336u;   /* addi r1,r1,336 */
    return cpu->lr;   /* blr */
}
