/* Port of hud_updateTargetReticle (0x8009E6EC, game_hud.c) - 3 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 11 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x8009E758  tls_native_fn_8009E758  pc  none  0x8004FF58  0x8009E7AC
// PORT-ROW: 0x8009E890  tls_native_fn_8009E890  pc  none  0x8004FF58  0x8009E8B8
// PORT-ROW: 0x8009EB04  tls_native_fn_8009EB04  pc  none  ret:84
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

u32 tls_native_fn_8009E758(CPUState* cpu) {
    cpu->gpr[0] = cpu->gpr[3];   /* or r0, r3, r3 */
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)100, cpu->gpr[3]);   /* stw r3,100(r30) */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)492, cpu->gpr[0]);   /* stw r0,492(r29) */
    cpu->gpr[3] = 0x00040000u;   /* lis r3,4 */
    cpu->gpr[0] = cpu->gpr[3] + 8240u;   /* addi r0,r3,8240 */
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)4);   /* lwz r5,4(r30) */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)20);   /* lwz r3,20(r5) */
    cpu->gpr[0] = cpu->gpr[3] & cpu->gpr[0];   /* and r0, r3, r0 */
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r5) */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)4);   /* lwz r5,4(r30) */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)108);   /* lwz r3,108(r30) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)20);   /* lwz r0,20(r5) */
    cpu->gpr[0] = cpu->gpr[0] | cpu->gpr[3];   /* or r0, r0, r3 */
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r5) */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[30] + (u32)(s32)132);   /* lbz r0,132(r30) */
    cpu->gpr[0] = cpu->gpr[0] | 0x00000080u;   /* ori r0, r0, 0x0080 */
    mem_write8(cpu, cpu->gpr[30] + (u32)(s32)132, (u8)cpu->gpr[0]);   /* stb r0,132(r30) */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
    cpu->gpr[3] = cpu->gpr[3] + 516u;   /* addi r3,r3,516 */
    cpu->lr = 0x8009E7ACu;
    return 0x8004FF58u;
}

u32 tls_native_fn_8009E890(CPUState* cpu) {
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)32);   /* lfs f2,32(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 40u;   /* addi r4,r1,40 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)0, false, 0u, false, 0x8009E898u);   /* psq_l f1, 0(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x8009E89Cu);   /* psq_st f1, 0(r4), 0, 0 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[2]);   /* stfs f2,48(r1) */
    cpu->gpr[3] = cpu->gpr[3] + 516u;   /* addi r3,r3,516 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)12);   /* lfs f0,12(r31) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[0]);   /* stfs f0,52(r1) */
    cpu->lr = 0x8009E8B8u;
    return 0x8004FF58u;
}

u32 tls_native_fn_8009EB04(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lwz r0,84(r1) */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)76);   /* lwz r31,76(r1) */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lwz r30,72(r1) */
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r29,68(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 80u;   /* addi r1,r1,80 */
    return cpu->lr;   /* blr */
}
