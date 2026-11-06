/* Port of fn_8039B2BC (0x8039B2BC, game_system_net_ghost.c) - 5 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8039B2BC  tls_native_fn_8039B2BC  pc  none  0x80695E78  0x8039B2F8
// PORT-ROW: 0x8039B3FC  tls_native_fn_8039B3FC  pc  none  0x805F8E70  0x8039B43C
// PORT-ROW: 0x8039B43C  tls_native_fn_8039B43C  pc  none  0x805F89F0  0x8039B44C
// PORT-ROW: 0x8039B6C0  tls_native_fn_8039B6C0  pc  none  0x805F9940  0x8039B704
// PORT-ROW: 0x8039B7A0  tls_native_fn_8039B7A0  pc  none  ret:516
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

u32 tls_native_fn_8039B2BC(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-512; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -512(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)516, cpu->gpr[0]);   /* stw r0,516(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 432u;   /* addi r11,r1,432 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)496, cpu->fpr[31]);   /* stfd f31,496(r1) */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)504, false, 0u, false, 0x8039B2D0u);   /* psq_st f31, 504(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)480, cpu->fpr[30]);   /* stfd f30,480(r1) */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)488, false, 0u, false, 0x8039B2D8u);   /* psq_st f30, 488(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)464, cpu->fpr[29]);   /* stfd f29,464(r1) */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)472, false, 0u, false, 0x8039B2E0u);   /* psq_st f29, 472(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)448, cpu->fpr[28]);   /* stfd f28,448(r1) */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)456, false, 0u, false, 0x8039B2E8u);   /* psq_st f28, 456(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)432, cpu->fpr[27]);   /* stfd f27,432(r1) */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)440, false, 0u, false, 0x8039B2F0u);   /* psq_st f27, 440(r1), 0, 0 */
    cpu->lr = 0x8039B2F8u;
    return 0x80695E78u;
}

u32 tls_native_fn_8039B3FC(CPUState* cpu) {
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[27] + (u32)(s32)0, false, 0u, false, 0x8039B3FCu);   /* psq_l f1, 0(r27), 0, 0 */
    cpu->gpr[3] = cpu->gpr[1] + 192u;   /* addi r3,r1,192 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[27] + (u32)(s32)8, false, 0u, false, 0x8039B404u);   /* psq_l f2, 8(r27), 0, 0 */
    cpu->gpr[4] = 121u;   /* li r4,121 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[27] + (u32)(s32)16, false, 0u, false, 0x8039B40Cu);   /* psq_l f3, 16(r27), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[27] + (u32)(s32)24, false, 0u, false, 0x8039B410u);   /* psq_l f4, 24(r27), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[27] + (u32)(s32)32, false, 0u, false, 0x8039B414u);   /* psq_l f5, 32(r27), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[27] + (u32)(s32)40, false, 0u, false, 0x8039B418u);   /* psq_l f6, 40(r27), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x8039B41Cu);   /* psq_st f1, 0(r28), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[28] + (u32)(s32)8, false, 0u, false, 0x8039B420u);   /* psq_st f2, 8(r28), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[28] + (u32)(s32)16, false, 0u, false, 0x8039B424u);   /* psq_st f3, 16(r28), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[28] + (u32)(s32)24, false, 0u, false, 0x8039B428u);   /* psq_st f4, 24(r28), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[28] + (u32)(s32)32, false, 0u, false, 0x8039B42Cu);   /* psq_st f5, 32(r28), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[28] + (u32)(s32)40, false, 0u, false, 0x8039B430u);   /* psq_st f6, 40(r28), 0, 0 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[21] + (u32)(s32)20);   /* lfs f1,20(r21) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->lr = 0x8039B43Cu;
    return 0x805F8E70u;
}

u32 tls_native_fn_8039B43C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->gpr[4] = cpu->gpr[1] + 192u;   /* addi r4,r1,192 */
    cpu->gpr[5] = cpu->gpr[1] + 144u;   /* addi r5,r1,144 */
    cpu->lr = 0x8039B44Cu;
    return 0x805F89F0u;
}

u32 tls_native_fn_8039B6C0(CPUState* cpu) {
    cpu->gpr[0] = cpu->gpr[3] ? (u32)__builtin_clz(cpu->gpr[3]) : 32u;   /* cntlzw r0, r3 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lfs f0,124(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm r0, r0, 27, 5, 31 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)136, cpu->gpr[0]);   /* stw r0,136(r1) */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lfs f8,120(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)1328);   /* lfs f10,1328(r22) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)1324);   /* lfs f9,1324(r22) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 10u, 10u, 0u);   /* fsubs f10, f10, f0 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[22] + (u32)(s32)1320);   /* lfs f7,1320(r22) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lfs f0,116(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 8u, 9u, 8u);   /* fsubs f8, f9, f8 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[10]);   /* stfs f10,16(r1) */
    ppc_fsubs(cpu, 0u, 7u, 0u);   /* fsubs f0, f7, f0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)12, (f32)cpu->fpr[8]);   /* stfs f8,12(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)8, (f32)cpu->fpr[0]);   /* stfs f0,8(r1) */
    cpu->lr = 0x8039B704u;
    return 0x805F9940u;
}

u32 tls_native_fn_8039B7A0(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)516);   /* lwz r0,516(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 512u;   /* addi r1,r1,512 */
    return cpu->lr;   /* blr */
}
