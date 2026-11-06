/* Port of quest_evaluateConditions (0x80144710, game_quest_flow.c) - 12 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 9 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x8014486C  tls_native_fn_8014486C  pc  none  0x805F8E70  0x80144888
// PORT-ROW: 0x80144888  tls_native_fn_80144888  pc  none  0x805F9750  0x80144950
// PORT-ROW: 0x80144B84  tls_native_fn_80144B84  pc  none  0x805F89F0  0x80144B94
// PORT-ROW: 0x80144BE4  tls_native_fn_80144BE4  pc  none  0x805F89F0  0x80144BF4
// PORT-ROW: 0x80144C44  tls_native_fn_80144C44  pc  none  0x805F89F0  0x80144C54
// PORT-ROW: 0x80144C54  tls_native_fn_80144C54  pc  none  0x805F89F0  0x80144C98
// PORT-ROW: 0x80144CF8  tls_native_fn_80144CF8  pc  none  0x805F89F0  0x80144D08
// PORT-ROW: 0x80144D08  tls_native_fn_80144D08  pc  none  0x805F9160  0x80144D54
// PORT-ROW: 0x80144D54  tls_native_fn_80144D54  pc  none  0x805F89F0  0x80144D64
// PORT-ROW: 0x80144D64  tls_native_fn_80144D64  pc  none  0x805F9940  0x80144DF0
// PORT-ROW: 0x80144DF0  tls_native_fn_80144DF0  pc  none  0x805F9940  0x80144E14
// PORT-ROW: 0x80144E14  tls_native_fn_80144E14  pc  none  0x805F9940  0x80144E38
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

u32 tls_native_fn_8014486C(CPUState* cpu) {
    ppc_frsp(cpu, 0u, 1u);   /* frsp f0, f1 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)144, (f32)cpu->fpr[0]);   /* stfs f0,144(r1) */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lfs f0,144(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 776u;   /* addi r3,r1,776 */
    cpu->gpr[4] = 121u;   /* li r4,121 */
    cpu->fpr[1] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[0]) ^ 0x8000000000000000ull);   /* fneg f1, f0 */
    cpu->lr = 0x80144888u;
    return 0x805F8E70u;
}

u32 tls_native_fn_80144888(CPUState* cpu) {
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-27700);   /* lfs f7,-27700(r2) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 128u;   /* addi r4,r1,128 */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)784);   /* lfs f26,784(r1) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    cpu->fpr[27] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)780);   /* lfs f27,780(r1) */
    cpu->ps1[27] = cpu->fpr[27];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 824u;   /* addi r3,r1,824 */
    cpu->fpr[28] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)776);   /* lfs f28,776(r1) */
    cpu->ps1[28] = cpu->fpr[28];   /* lfs writes the paired-single half too */
    cpu->fpr[29] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)800);   /* lfs f29,800(r1) */
    cpu->ps1[29] = cpu->fpr[29];   /* lfs writes the paired-single half too */
    cpu->fpr[31] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)796);   /* lfs f31,796(r1) */
    cpu->ps1[31] = cpu->fpr[31];   /* lfs writes the paired-single half too */
    cpu->fpr[30] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)792);   /* lfs f30,792(r1) */
    cpu->ps1[30] = cpu->fpr[30];   /* lfs writes the paired-single half too */
    cpu->fpr[13] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)816);   /* lfs f13,816(r1) */
    cpu->ps1[13] = cpu->fpr[13];   /* lfs writes the paired-single half too */
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)812);   /* lfs f12,812(r1) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)808);   /* lfs f11,808(r1) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)820);   /* lfs f10,820(r1) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)804);   /* lfs f9,804(r1) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)788);   /* lfs f8,788(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-27708);   /* lfs f0,-27708(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)0, false, 0u, false, 0x801448CCu);   /* psq_l f1, 0(r29), 0, 0 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)160);   /* lfs f2,160(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)872, (f32)cpu->fpr[7]);   /* stfs f7,872(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)876, (f32)cpu->fpr[7]);   /* stfs f7,876(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)880, (f32)cpu->fpr[7]);   /* stfs f7,880(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)884, (f32)cpu->fpr[0]);   /* stfs f0,884(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)80, (f32)cpu->fpr[28]);   /* stfs f28,80(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)84, (f32)cpu->fpr[27]);   /* stfs f27,84(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)88, (f32)cpu->fpr[26]);   /* stfs f26,88(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)824, (f32)cpu->fpr[28]);   /* stfs f28,824(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)828, (f32)cpu->fpr[27]);   /* stfs f27,828(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)832, (f32)cpu->fpr[26]);   /* stfs f26,832(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)92, (f32)cpu->fpr[30]);   /* stfs f30,92(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)96, (f32)cpu->fpr[31]);   /* stfs f31,96(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)100, (f32)cpu->fpr[29]);   /* stfs f29,100(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)840, (f32)cpu->fpr[30]);   /* stfs f30,840(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)844, (f32)cpu->fpr[31]);   /* stfs f31,844(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)848, (f32)cpu->fpr[29]);   /* stfs f29,848(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)104, (f32)cpu->fpr[11]);   /* stfs f11,104(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)108, (f32)cpu->fpr[12]);   /* stfs f12,108(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)112, (f32)cpu->fpr[13]);   /* stfs f13,112(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)856, (f32)cpu->fpr[11]);   /* stfs f11,856(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)860, (f32)cpu->fpr[12]);   /* stfs f12,860(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)864, (f32)cpu->fpr[13]);   /* stfs f13,864(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)116, (f32)cpu->fpr[8]);   /* stfs f8,116(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)120, (f32)cpu->fpr[9]);   /* stfs f9,120(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)124, (f32)cpu->fpr[10]);   /* stfs f10,124(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)836, (f32)cpu->fpr[8]);   /* stfs f8,836(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)852, (f32)cpu->fpr[9]);   /* stfs f9,852(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)868, (f32)cpu->fpr[10]);   /* stfs f10,868(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x80144944u);   /* psq_st f1, 0(r4), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)136, (f32)cpu->fpr[2]);   /* stfs f2,136(r1) */
    cpu->lr = 0x80144950u;
    return 0x805F9750u;
}

u32 tls_native_fn_80144B84(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->gpr[4] = cpu->gpr[1] + 680u;   /* addi r4,r1,680 */
    cpu->gpr[5] = cpu->gpr[1] + 728u;   /* addi r5,r1,728 */
    cpu->lr = 0x80144B94u;
    return 0x805F89F0u;
}

u32 tls_native_fn_80144BE4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->gpr[4] = cpu->gpr[1] + 584u;   /* addi r4,r1,584 */
    cpu->gpr[5] = cpu->gpr[1] + 632u;   /* addi r5,r1,632 */
    cpu->lr = 0x80144BF4u;
    return 0x805F89F0u;
}

u32 tls_native_fn_80144C44(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->gpr[4] = cpu->gpr[1] + 488u;   /* addi r4,r1,488 */
    cpu->gpr[5] = cpu->gpr[1] + 536u;   /* addi r5,r1,536 */
    cpu->lr = 0x80144C54u;
    return 0x805F89F0u;
}

u32 tls_native_fn_80144C54(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 536u;   /* addi r3,r1,536 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x80144C58u);   /* psq_l f1, 0(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x80144C5Cu);   /* psq_l f2, 8(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x80144C60u);   /* psq_l f3, 16(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x80144C64u);   /* psq_l f4, 24(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x80144C68u);   /* psq_l f5, 32(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x80144C6Cu);   /* psq_l f6, 40(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x80144C70u);   /* psq_st f1, 0(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[30] + (u32)(s32)8, false, 0u, false, 0x80144C74u);   /* psq_st f2, 8(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[30] + (u32)(s32)16, false, 0u, false, 0x80144C78u);   /* psq_st f3, 16(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[30] + (u32)(s32)24, false, 0u, false, 0x80144C7Cu);   /* psq_st f4, 24(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[30] + (u32)(s32)32, false, 0u, false, 0x80144C80u);   /* psq_st f5, 32(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[30] + (u32)(s32)40, false, 0u, false, 0x80144C84u);   /* psq_st f6, 40(r30), 0, 0 */
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
    cpu->gpr[5] = cpu->gpr[1] + 392u;   /* addi r5,r1,392 */
    cpu->lr = 0x80144C98u;
    return 0x805F89F0u;
}

u32 tls_native_fn_80144CF8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 936u;   /* addi r3,r1,936 */
    cpu->gpr[4] = cpu->gpr[1] + 344u;   /* addi r4,r1,344 */
    cpu->gpr[5] = cpu->gpr[1] + 296u;   /* addi r5,r1,296 */
    cpu->lr = 0x80144D08u;
    return 0x805F89F0u;
}

u32 tls_native_fn_80144D08(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 296u;   /* addi r3,r1,296 */
    cpu->gpr[4] = cpu->gpr[1] + 936u;   /* addi r4,r1,936 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x80144D10u);   /* psq_l f1, 0(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x80144D14u);   /* psq_l f2, 8(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x80144D18u);   /* psq_l f3, 16(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x80144D1Cu);   /* psq_l f4, 24(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x80144D20u);   /* psq_l f5, 32(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x80144D24u);   /* psq_l f6, 40(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x80144D28u);   /* psq_st f1, 0(r4), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x80144D2Cu);   /* psq_st f2, 8(r4), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x80144D30u);   /* psq_st f3, 16(r4), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x80144D34u);   /* psq_st f4, 24(r4), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x80144D38u);   /* psq_st f5, 32(r4), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x80144D3Cu);   /* psq_st f6, 40(r4), 0, 0 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)1344);   /* lfs f1,1344(r31) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 248u;   /* addi r3,r1,248 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)1348);   /* lfs f2,1348(r31) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)1352);   /* lfs f3,1352(r31) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->lr = 0x80144D54u;
    return 0x805F9160u;
}

u32 tls_native_fn_80144D54(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 936u;   /* addi r3,r1,936 */
    cpu->gpr[4] = cpu->gpr[1] + 248u;   /* addi r4,r1,248 */
    cpu->gpr[5] = cpu->gpr[1] + 200u;   /* addi r5,r1,200 */
    cpu->lr = 0x80144D64u;
    return 0x805F89F0u;
}

u32 tls_native_fn_80144D64(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 200u;   /* addi r3,r1,200 */
    cpu->gpr[4] = cpu->gpr[1] + 936u;   /* addi r4,r1,936 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x80144D6Cu);   /* psq_l f1, 0(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x80144D70u);   /* psq_l f2, 8(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x80144D74u);   /* psq_l f3, 16(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x80144D78u);   /* psq_l f4, 24(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x80144D7Cu);   /* psq_l f5, 32(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x80144D80u);   /* psq_l f6, 40(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x80144D84u);   /* psq_st f1, 0(r4), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x80144D88u);   /* psq_st f2, 8(r4), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x80144D8Cu);   /* psq_st f3, 16(r4), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x80144D90u);   /* psq_st f4, 24(r4), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x80144D94u);   /* psq_st f5, 32(r4), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x80144D98u);   /* psq_st f6, 40(r4), 0, 0 */
    cpu->gpr[4] = cpu->gpr[1] + 936u;   /* addi r4,r1,936 */
    cpu->gpr[3] = cpu->gpr[1] + 44u;   /* addi r3,r1,44 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x80144DA4u);   /* psq_l f1, 0(r4), 0, 0 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x80144DA8u);   /* psq_l f2, 8(r4), 0, 0 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x80144DACu);   /* psq_l f3, 16(r4), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x80144DB0u);   /* psq_l f4, 24(r4), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x80144DB4u);   /* psq_l f5, 32(r4), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x80144DB8u);   /* psq_l f6, 40(r4), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[31] + (u32)(s32)224, false, 0u, false, 0x80144DBCu);   /* psq_st f6, 224(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)184, false, 0u, false, 0x80144DC0u);   /* psq_st f1, 184(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[31] + (u32)(s32)192, false, 0u, false, 0x80144DC4u);   /* psq_st f2, 192(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[31] + (u32)(s32)200, false, 0u, false, 0x80144DC8u);   /* psq_st f3, 200(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[31] + (u32)(s32)208, false, 0u, false, 0x80144DCCu);   /* psq_st f4, 208(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[31] + (u32)(s32)216, false, 0u, false, 0x80144DD0u);   /* psq_st f5, 216(r31), 0, 0 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)976);   /* lfs f8,976(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)960);   /* lfs f7,960(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)944);   /* lfs f0,944(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[0]);   /* stfs f0,44(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[7]);   /* stfs f7,48(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[8]);   /* stfs f8,52(r1) */
    cpu->lr = 0x80144DF0u;
    return 0x805F9940u;
}

u32 tls_native_fn_80144DF0(CPUState* cpu) {
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)972);   /* lfs f8,972(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    cpu->fpr[30] = cpu->fpr[1];   /* fmr f30, f1 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)956);   /* lfs f7,956(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 56u;   /* addi r3,r1,56 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)940);   /* lfs f0,940(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)56, (f32)cpu->fpr[0]);   /* stfs f0,56(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)60, (f32)cpu->fpr[7]);   /* stfs f7,60(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)64, (f32)cpu->fpr[8]);   /* stfs f8,64(r1) */
    cpu->lr = 0x80144E14u;
    return 0x805F9940u;
}

u32 tls_native_fn_80144E14(CPUState* cpu) {
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)968);   /* lfs f8,968(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    cpu->fpr[31] = cpu->fpr[1];   /* fmr f31, f1 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)952);   /* lfs f7,952(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 68u;   /* addi r3,r1,68 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)936);   /* lfs f0,936(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)68, (f32)cpu->fpr[0]);   /* stfs f0,68(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)72, (f32)cpu->fpr[7]);   /* stfs f7,72(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)76, (f32)cpu->fpr[8]);   /* stfs f8,76(r1) */
    cpu->lr = 0x80144E38u;
    return 0x805F9940u;
}
