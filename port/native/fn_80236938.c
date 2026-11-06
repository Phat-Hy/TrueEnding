/* Port of msg_drawText (0x80236938, game_res_msg.c) - 6 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80236938  tls_native_fn_80236938  pc  none  0x80695E8C  0x8023694C
// PORT-ROW: 0x802369F4  tls_native_fn_802369F4  pc  none  0x800761A8  0x802369FC
// PORT-ROW: 0x802369FC  tls_native_fn_802369FC  pc  none  0x80614790  0x80236A0C
// PORT-ROW: 0x80236AA0  tls_native_fn_80236AA0  pc  none  0x805F98D0  0x80236AE8
// PORT-ROW: 0x80236AE8  tls_native_fn_80236AE8  pc  none  0x805F98D0  0x80236B30
// PORT-ROW: 0x80236B74  tls_native_fn_80236B74  pc  none  ret:212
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

u32 tls_native_fn_80236938(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-208; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -208(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)212, cpu->gpr[0]);   /* stw r0,212(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 208u;   /* addi r11,r1,208 */
    cpu->lr = 0x8023694Cu;
    return 0x80695E8Cu;
}

u32 tls_native_fn_802369F4(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->lr = 0x802369FCu;
    return 0x800761A8u;
}

u32 tls_native_fn_802369FC(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[28] & 0x0000FFFFu;   /* rlwinm r5,r28,0,16,31 */
    cpu->gpr[3] = 152u;   /* li r3,152 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x80236A0Cu;
    return 0x80614790u;
}

u32 tls_native_fn_80236AA0(CPUState* cpu) {
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)108);   /* lfs f3,108(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[23];   /* or r3, r23, r23 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfs f0,96(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[23];   /* or r4, r23, r23 */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lfs f5,104(r1) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 2u, 3u, 0u);   /* fsubs f2, f3, f0 */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)92);   /* lfs f4,92(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)100);   /* lfs f3,100(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)88);   /* lfs f0,88(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 4u, 5u, 4u);   /* fsubs f4, f5, f4 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[2]);   /* stfs f2,36(r1) */
    ppc_fsubs(cpu, 0u, 3u, 0u);   /* fsubs f0, f3, f0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[4]);   /* stfs f4,32(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[0]);   /* stfs f0,28(r1) */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[22] + (u32)(s32)0, false, 0u, false, 0x80236AD8u);   /* psq_l f1, 0(r22), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[23] + (u32)(s32)0, false, 0u, false, 0x80236ADCu);   /* psq_st f1, 0(r23), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)72, (f32)cpu->fpr[2]);   /* stfs f2,72(r1) */
    cpu->lr = 0x80236AE8u;
    return 0x805F98D0u;
}

u32 tls_native_fn_80236AE8(CPUState* cpu) {
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lfs f3,84(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[21];   /* or r3, r21, r21 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lfs f0,72(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[21];   /* or r4, r21, r21 */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)80);   /* lfs f5,80(r1) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    ppc_fadds(cpu, 2u, 3u, 0u);   /* fadds f2, f3, f0 */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lfs f4,68(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)76);   /* lfs f3,76(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lfs f0,64(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fadds(cpu, 4u, 5u, 4u);   /* fadds f4, f5, f4 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)24, (f32)cpu->fpr[2]);   /* stfs f2,24(r1) */
    ppc_fadds(cpu, 0u, 3u, 0u);   /* fadds f0, f3, f0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)20, (f32)cpu->fpr[4]);   /* stfs f4,20(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[0]);   /* stfs f0,16(r1) */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[20] + (u32)(s32)0, false, 0u, false, 0x80236B20u);   /* psq_l f1, 0(r20), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[21] + (u32)(s32)0, false, 0u, false, 0x80236B24u);   /* psq_st f1, 0(r21), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)60, (f32)cpu->fpr[2]);   /* stfs f2,60(r1) */
    cpu->lr = 0x80236B30u;
    return 0x805F98D0u;
}

u32 tls_native_fn_80236B74(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)212);   /* lwz r0,212(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 208u;   /* addi r1,r1,208 */
    return cpu->lr;   /* blr */
}
