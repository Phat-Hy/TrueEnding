/* Port of fn_80230F3C (0x80230F3C, game_res_motion.c) - 4 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 7 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x8023105C  tls_native_fn_8023105C  pc  none  0x805F9940  0x80231080
// PORT-ROW: 0x80231080  tls_native_fn_80231080  pc  none  0x805F9940  0x802310A4
// PORT-ROW: 0x802311CC  tls_native_fn_802311CC  pc  none  0x805F9940  0x802311F0
// PORT-ROW: 0x802311F0  tls_native_fn_802311F0  pc  none  0x805F9940  0x80231214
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

u32 tls_native_fn_8023105C(CPUState* cpu) {
    cpu->fpr[30] = cpu->fpr[1];   /* fmr f30, f1 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)44);   /* lfs f0,44(r29) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)28);   /* lfs f1,28(r29) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 56u;   /* addi r3,r1,56 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)12);   /* lfs f2,12(r29) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)56, (f32)cpu->fpr[2]);   /* stfs f2,56(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)60, (f32)cpu->fpr[1]);   /* stfs f1,60(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)64, (f32)cpu->fpr[0]);   /* stfs f0,64(r1) */
    cpu->lr = 0x80231080u;
    return 0x805F9940u;
}

u32 tls_native_fn_80231080(CPUState* cpu) {
    cpu->fpr[29] = cpu->fpr[1];   /* fmr f29, f1 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)40);   /* lfs f0,40(r29) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lfs f1,24(r29) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 44u;   /* addi r3,r1,44 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lfs f2,8(r29) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[2]);   /* stfs f2,44(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[1]);   /* stfs f1,48(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[0]);   /* stfs f0,52(r1) */
    cpu->lr = 0x802310A4u;
    return 0x805F9940u;
}

u32 tls_native_fn_802311CC(CPUState* cpu) {
    cpu->fpr[29] = cpu->fpr[1];   /* fmr f29, f1 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)36);   /* lfs f0,36(r29) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)20);   /* lfs f1,20(r29) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 20u;   /* addi r3,r1,20 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)4);   /* lfs f2,4(r29) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)20, (f32)cpu->fpr[2]);   /* stfs f2,20(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)24, (f32)cpu->fpr[1]);   /* stfs f1,24(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[0]);   /* stfs f0,28(r1) */
    cpu->lr = 0x802311F0u;
    return 0x805F9940u;
}

u32 tls_native_fn_802311F0(CPUState* cpu) {
    cpu->fpr[30] = cpu->fpr[1];   /* fmr f30, f1 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)32);   /* lfs f0,32(r29) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)16);   /* lfs f1,16(r29) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lfs f2,0(r29) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)8, (f32)cpu->fpr[2]);   /* stfs f2,8(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)12, (f32)cpu->fpr[1]);   /* stfs f1,12(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[0]);   /* stfs f0,16(r1) */
    cpu->lr = 0x80231214u;
    return 0x805F9940u;
}
