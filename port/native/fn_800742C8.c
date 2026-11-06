/* Port of fn_800742C8 (0x800742C8, game_sequence.c) - 32 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800742C8  tls_native_fn_800742C8  pc  none  0x80695E8C  0x800742DC
// PORT-ROW: 0x800744F8  tls_native_fn_800744F8  pc  none  0x80613960  0x80074514
// PORT-ROW: 0x80074580  tls_native_fn_80074580  pc  none  0x800D5E18  0x800745E4
// PORT-ROW: 0x80074604  tls_native_fn_80074604  pc  none  0x805F8DA0  0x80074670
// PORT-ROW: 0x80074670  tls_native_fn_80074670  pc  none  0x805F89F0  0x80074690
// PORT-ROW: 0x80074690  tls_native_fn_80074690  pc  none  0x805F89F0  0x800746A0
// PORT-ROW: 0x800746A0  tls_native_fn_800746A0  pc  none  0x805F89F0  0x800746B0
// PORT-ROW: 0x800746B0  tls_native_fn_800746B0  pc  none  0x805F89F0  0x800746C0
// PORT-ROW: 0x800746C0  tls_native_fn_800746C0  pc  none  0x80618420  0x800746D0
// PORT-ROW: 0x800746D0  tls_native_fn_800746D0  pc  none  0x80618420  0x800746E0
// PORT-ROW: 0x800746E0  tls_native_fn_800746E0  pc  none  0x80617880  0x800746F4
// PORT-ROW: 0x800746F4  tls_native_fn_800746F4  pc  none  0x806173E0  0x8007470C
// PORT-ROW: 0x8007470C  tls_native_fn_8007470C  pc  none  0x80617460  0x80074728
// PORT-ROW: 0x80074728  tls_native_fn_80074728  pc  none  0x806176F0  0x80074738
// PORT-ROW: 0x80074738  tls_native_fn_80074738  pc  none  0x80617220  0x80074740
// PORT-ROW: 0x80074740  tls_native_fn_80074740  pc  none  0x80617420  0x80074758
// PORT-ROW: 0x80074758  tls_native_fn_80074758  pc  none  0x806174C0  0x80074774
// PORT-ROW: 0x80074774  tls_native_fn_80074774  pc  none  0x80617880  0x80074788
// PORT-ROW: 0x80074788  tls_native_fn_80074788  pc  none  0x806173E0  0x800747A0
// PORT-ROW: 0x800747A0  tls_native_fn_800747A0  pc  none  0x80617460  0x800747BC
// PORT-ROW: 0x800747BC  tls_native_fn_800747BC  pc  none  0x806176F0  0x800747CC
// PORT-ROW: 0x800747CC  tls_native_fn_800747CC  pc  none  0x80617220  0x800747D4
// PORT-ROW: 0x800747D4  tls_native_fn_800747D4  pc  none  0x80617420  0x800747EC
// PORT-ROW: 0x800747EC  tls_native_fn_800747EC  pc  none  0x806174C0  0x80074808
// PORT-ROW: 0x80074808  tls_native_fn_80074808  pc  none  0x80617880  0x8007481C
// PORT-ROW: 0x80074858  tls_native_fn_80074858  pc  none  0x80617460  0x80074874
// PORT-ROW: 0x80074874  tls_native_fn_80074874  pc  none  0x806176F0  0x80074884
// PORT-ROW: 0x80074884  tls_native_fn_80074884  pc  none  0x80617220  0x8007488C
// PORT-ROW: 0x8007488C  tls_native_fn_8007488C  pc  none  0x80617420  0x800748A4
// PORT-ROW: 0x800748A4  tls_native_fn_800748A4  pc  none  0x806174C0  0x800748C0
// PORT-ROW: 0x800748C0  tls_native_fn_800748C0  pc  none  0x80695ED8  0x800748C8
// PORT-ROW: 0x800748C8  tls_native_fn_800748C8  pc  none  ret:500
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

u32 tls_native_fn_800742C8(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-496; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -496(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)500, cpu->gpr[0]);   /* stw r0,500(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 496u;   /* addi r11,r1,496 */
    cpu->lr = 0x800742DCu;
    return 0x80695E8Cu;
}

u32 tls_native_fn_800744F8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
    cpu->gpr[8] = cpu->gpr[23];   /* or r8, r23, r23 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 3u;   /* li r6,3 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x80074514u;
    return 0x80613960u;
}

u32 tls_native_fn_80074580(CPUState* cpu) {
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31536);   /* lfs f9,-31536(r2) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 360u;   /* addi r3,r1,360 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31532);   /* lfs f0,-31532(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31504);   /* lfs f5,-31504(r2) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)404, (f32)cpu->fpr[9]);   /* stfs f9,404(r1) */
    cpu->gpr[19] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r19,-26380(r13) */
    cpu->fpr[7] = cpu->fpr[5];   /* fmr f7, f5 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)396, (f32)cpu->fpr[9]);   /* stfs f9,396(r1) */
    cpu->fpr[8] = cpu->fpr[5];   /* fmr f8, f5 */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31492);   /* lfs f6,-31492(r2) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)392, (f32)cpu->fpr[9]);   /* stfs f9,392(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)388, (f32)cpu->fpr[9]);   /* stfs f9,388(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)384, (f32)cpu->fpr[9]);   /* stfs f9,384(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)376, (f32)cpu->fpr[9]);   /* stfs f9,376(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)372, (f32)cpu->fpr[9]);   /* stfs f9,372(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)368, (f32)cpu->fpr[9]);   /* stfs f9,368(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)364, (f32)cpu->fpr[9]);   /* stfs f9,364(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)400, (f32)cpu->fpr[0]);   /* stfs f0,400(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)380, (f32)cpu->fpr[0]);   /* stfs f0,380(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)360, (f32)cpu->fpr[0]);   /* stfs f0,360(r1) */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[19] + (u32)(s32)864);   /* lfs f4,864(r19) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[19] + (u32)(s32)860);   /* lfs f3,860(r19) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[19] + (u32)(s32)856);   /* lfs f2,856(r19) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[19] + (u32)(s32)852);   /* lfs f1,852(r19) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->lr = 0x800745E4u;
    return 0x800D5E18u;
}

u32 tls_native_fn_80074604(CPUState* cpu) {
    cpu->gpr[0] = 1u;   /* li r0,1 */
    mem_write8(cpu, cpu->gpr[13] + (u32)(s32)-26588, (u8)cpu->gpr[0]);   /* stb r0,-26588(r13) */
    cpu->gpr[21] = 0x807C0000u;   /* lis r21,-32644 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31532);   /* lfs f7,-31532(r2) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[21] = cpu->gpr[21] + 28616u;   /* addi r21,r21,28616 */
    cpu->gpr[20] = cpu->gpr[1] + 312u;   /* addi r20,r1,312 */
    tls_stf32(cpu, cpu->gpr[21] + (u32)(s32)8, (f32)cpu->fpr[7]);   /* stfs f7,8(r21) */
    cpu->gpr[3] = cpu->gpr[19] + 880u;   /* addi r3,r19,880 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31536);   /* lfs f0,-31536(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 264u;   /* addi r4,r1,264 */
    tls_stf32(cpu, cpu->gpr[21] + (u32)(s32)12, (f32)cpu->fpr[7]);   /* stfs f7,12(r21) */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[19] + (u32)(s32)468, false, 0u, false, 0x80074630u);   /* psq_l f1, 468(r19), 0, 0 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[19] + (u32)(s32)476, false, 0u, false, 0x80074634u);   /* psq_l f2, 476(r19), 0, 0 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[19] + (u32)(s32)484, false, 0u, false, 0x80074638u);   /* psq_l f3, 484(r19), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[19] + (u32)(s32)492, false, 0u, false, 0x8007463Cu);   /* psq_l f4, 492(r19), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[19] + (u32)(s32)500, false, 0u, false, 0x80074640u);   /* psq_l f5, 500(r19), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[19] + (u32)(s32)508, false, 0u, false, 0x80074644u);   /* psq_l f6, 508(r19), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[20] + (u32)(s32)40, false, 0u, false, 0x80074648u);   /* psq_st f6, 40(r20), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[20] + (u32)(s32)8, false, 0u, false, 0x8007464Cu);   /* psq_st f2, 8(r20), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[20] + (u32)(s32)24, false, 0u, false, 0x80074650u);   /* psq_st f4, 24(r20), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[20] + (u32)(s32)0, false, 0u, false, 0x80074654u);   /* psq_st f1, 0(r20), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[20] + (u32)(s32)16, false, 0u, false, 0x80074658u);   /* psq_st f3, 16(r20), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[20] + (u32)(s32)32, false, 0u, false, 0x8007465Cu);   /* psq_st f5, 32(r20), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)324, (f32)cpu->fpr[0]);   /* stfs f0,324(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)340, (f32)cpu->fpr[0]);   /* stfs f0,340(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)356, (f32)cpu->fpr[0]);   /* stfs f0,356(r1) */
    cpu->lr = 0x80074670u;
    return 0x805F8DA0u;
}

u32 tls_native_fn_80074670(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31536);   /* lfs f0,-31536(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[20];   /* or r4, r20, r20 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)276, (f32)cpu->fpr[0]);   /* stfs f0,276(r1) */
    cpu->gpr[3] = cpu->gpr[1] + 264u;   /* addi r3,r1,264 */
    cpu->gpr[5] = cpu->gpr[1] + 120u;   /* addi r5,r1,120 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)292, (f32)cpu->fpr[0]);   /* stfs f0,292(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)308, (f32)cpu->fpr[0]);   /* stfs f0,308(r1) */
    cpu->lr = 0x80074690u;
    return 0x805F89F0u;
}

u32 tls_native_fn_80074690(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[21];   /* or r3, r21, r21 */
    cpu->gpr[4] = cpu->gpr[1] + 120u;   /* addi r4,r1,120 */
    cpu->gpr[5] = cpu->gpr[1] + 216u;   /* addi r5,r1,216 */
    cpu->lr = 0x800746A0u;
    return 0x805F89F0u;
}

u32 tls_native_fn_800746A0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[19] + 880u;   /* addi r3,r19,880 */
    cpu->gpr[4] = cpu->gpr[19] + 468u;   /* addi r4,r19,468 */
    cpu->gpr[5] = cpu->gpr[1] + 72u;   /* addi r5,r1,72 */
    cpu->lr = 0x800746B0u;
    return 0x805F89F0u;
}

u32 tls_native_fn_800746B0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 360u;   /* addi r3,r1,360 */
    cpu->gpr[4] = cpu->gpr[1] + 72u;   /* addi r4,r1,72 */
    cpu->gpr[5] = cpu->gpr[1] + 168u;   /* addi r5,r1,168 */
    cpu->lr = 0x800746C0u;
    return 0x805F89F0u;
}

u32 tls_native_fn_800746C0(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[24];   /* or r4, r24, r24 */
    cpu->gpr[3] = cpu->gpr[1] + 168u;   /* addi r3,r1,168 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800746D0u;
    return 0x80618420u;
}

u32 tls_native_fn_800746D0(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[23];   /* or r4, r23, r23 */
    cpu->gpr[3] = cpu->gpr[1] + 216u;   /* addi r3,r1,216 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800746E0u;
    return 0x80618420u;
}

u32 tls_native_fn_800746E0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = cpu->gpr[26];   /* or r4, r26, r26 */
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800746F4u;
    return 0x80617880u;
}

u32 tls_native_fn_800746F4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = 15u;   /* li r4,15 */
    cpu->gpr[5] = 15u;   /* li r5,15 */
    cpu->gpr[6] = 15u;   /* li r6,15 */
    cpu->gpr[7] = 8u;   /* li r7,8 */
    cpu->lr = 0x8007470Cu;
    return 0x806173E0u;
}

u32 tls_native_fn_8007470C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 1u;   /* li r8,1 */
    cpu->lr = 0x80074728u;
    return 0x80617460u;
}

u32 tls_native_fn_80074728(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80074738u;
    return 0x806176F0u;
}

u32 tls_native_fn_80074738(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->lr = 0x80074740u;
    return 0x80617220u;
}

u32 tls_native_fn_80074740(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = 7u;   /* li r4,7 */
    cpu->gpr[5] = 7u;   /* li r5,7 */
    cpu->gpr[6] = 7u;   /* li r6,7 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x80074758u;
    return 0x80617420u;
}

u32 tls_native_fn_80074758(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x80074774u;
    return 0x806174C0u;
}

u32 tls_native_fn_80074774(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->gpr[4] = cpu->gpr[25];   /* or r4, r25, r25 */
    cpu->gpr[5] = cpu->gpr[27];   /* or r5, r27, r27 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x80074788u;
    return 0x80617880u;
}

u32 tls_native_fn_80074788(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->gpr[4] = 15u;   /* li r4,15 */
    cpu->gpr[5] = 8u;   /* li r5,8 */
    cpu->gpr[6] = 2u;   /* li r6,2 */
    cpu->gpr[7] = 15u;   /* li r7,15 */
    cpu->lr = 0x800747A0u;
    return 0x806173E0u;
}

u32 tls_native_fn_800747A0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 1u;   /* li r8,1 */
    cpu->lr = 0x800747BCu;
    return 0x80617460u;
}

u32 tls_native_fn_800747BC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800747CCu;
    return 0x806176F0u;
}

u32 tls_native_fn_800747CC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->lr = 0x800747D4u;
    return 0x80617220u;
}

u32 tls_native_fn_800747D4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->gpr[4] = 7u;   /* li r4,7 */
    cpu->gpr[5] = 7u;   /* li r5,7 */
    cpu->gpr[6] = 7u;   /* li r6,7 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x800747ECu;
    return 0x80617420u;
}

u32 tls_native_fn_800747EC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x80074808u;
    return 0x806174C0u;
}

u32 tls_native_fn_80074808(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = 255u;   /* li r4,255 */
    cpu->gpr[5] = 255u;   /* li r5,255 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x8007481Cu;
    return 0x80617880u;
}

u32 tls_native_fn_80074858(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x80074874u;
    return 0x80617460u;
}

u32 tls_native_fn_80074874(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80074884u;
    return 0x806176F0u;
}

u32 tls_native_fn_80074884(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->lr = 0x8007488Cu;
    return 0x80617220u;
}

u32 tls_native_fn_8007488C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = 7u;   /* li r4,7 */
    cpu->gpr[5] = 7u;   /* li r5,7 */
    cpu->gpr[6] = 7u;   /* li r6,7 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x800748A4u;
    return 0x80617420u;
}

u32 tls_native_fn_800748A4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800748C0u;
    return 0x806174C0u;
}

u32 tls_native_fn_800748C0(CPUState* cpu) {
    cpu->gpr[11] = cpu->gpr[1] + 496u;   /* addi r11,r1,496 */
    cpu->lr = 0x800748C8u;
    return 0x80695ED8u;
}

u32 tls_native_fn_800748C8(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)500);   /* lwz r0,500(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 496u;   /* addi r1,r1,496 */
    return cpu->lr;   /* blr */
}
