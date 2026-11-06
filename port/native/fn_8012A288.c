/* Port of fn_8012A288 (0x8012A288, game_enemy_path.c) - 23 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 18 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x8012A288  tls_native_fn_8012A288  pc  none  0x80695EA8  0x8012A29C
// PORT-ROW: 0x8012A324  tls_native_fn_8012A324  pc  none  0x805F89F0  0x8012A334
// PORT-ROW: 0x8012A38C  tls_native_fn_8012A38C  pc  none  0x805F89F0  0x8012A39C
// PORT-ROW: 0x8012A39C  tls_native_fn_8012A39C  pc  none  0x805F8E70  0x8012A444
// PORT-ROW: 0x8012A444  tls_native_fn_8012A444  pc  none  0x805F89F0  0x8012A454
// PORT-ROW: 0x8012A4E4  tls_native_fn_8012A4E4  pc  none  0x805F89F0  0x8012A4F4
// PORT-ROW: 0x8012A54C  tls_native_fn_8012A54C  pc  none  0x805F89F0  0x8012A55C
// PORT-ROW: 0x8012A55C  tls_native_fn_8012A55C  pc  none  0x805F8E70  0x8012A604
// PORT-ROW: 0x8012A604  tls_native_fn_8012A604  pc  none  0x805F89F0  0x8012A614
// PORT-ROW: 0x8012A6A8  tls_native_fn_8012A6A8  pc  none  0x805F89F0  0x8012A6B8
// PORT-ROW: 0x8012A6B8  tls_native_fn_8012A6B8  pc  none  0x805F8E70  0x8012A744
// PORT-ROW: 0x8012A744  tls_native_fn_8012A744  pc  none  0x805F89F0  0x8012A754
// PORT-ROW: 0x8012A7E8  tls_native_fn_8012A7E8  pc  none  0x805F89F0  0x8012A7F8
// PORT-ROW: 0x8012A7F8  tls_native_fn_8012A7F8  pc  none  0x805F8E70  0x8012A884
// PORT-ROW: 0x8012A884  tls_native_fn_8012A884  pc  none  0x805F89F0  0x8012A894
// PORT-ROW: 0x8012A924  tls_native_fn_8012A924  pc  none  0x805F89F0  0x8012A934
// PORT-ROW: 0x8012A984  tls_native_fn_8012A984  pc  none  0x805F89F0  0x8012A994
// PORT-ROW: 0x8012A994  tls_native_fn_8012A994  pc  none  0x805F8E70  0x8012A9D8
// PORT-ROW: 0x8012A9D8  tls_native_fn_8012A9D8  pc  none  0x805F89F0  0x8012A9E8
// PORT-ROW: 0x8012AA98  tls_native_fn_8012AA98  pc  none  0x805F89F0  0x8012AAA8
// PORT-ROW: 0x8012AAF8  tls_native_fn_8012AAF8  pc  none  0x805F89F0  0x8012AB08
// PORT-ROW: 0x8012AB08  tls_native_fn_8012AB08  pc  none  0x805F8E70  0x8012AB4C
// PORT-ROW: 0x8012AB4C  tls_native_fn_8012AB4C  pc  none  0x805F89F0  0x8012AB5C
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

u32 tls_native_fn_8012A288(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-1712; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -1712(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)1716, cpu->gpr[0]);   /* stw r0,1716(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 1712u;   /* addi r11,r1,1712 */
    cpu->lr = 0x8012A29Cu;
    return 0x80695EA8u;
}

u32 tls_native_fn_8012A324(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = cpu->gpr[1] + 1160u;   /* addi r4,r1,1160 */
    cpu->gpr[5] = cpu->gpr[1] + 1112u;   /* addi r5,r1,1112 */
    cpu->lr = 0x8012A334u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8012A38C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = cpu->gpr[1] + 1064u;   /* addi r4,r1,1064 */
    cpu->gpr[5] = cpu->gpr[1] + 1016u;   /* addi r5,r1,1016 */
    cpu->lr = 0x8012A39Cu;
    return 0x805F89F0u;
}

u32 tls_native_fn_8012A39C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 1016u;   /* addi r3,r1,1016 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8012A3A0u);   /* psq_l f1, 0(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x8012A3A4u);   /* psq_l f2, 8(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x8012A3A8u);   /* psq_l f3, 16(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x8012A3ACu);   /* psq_l f4, 24(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x8012A3B0u);   /* psq_l f5, 32(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x8012A3B4u);   /* psq_l f6, 40(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)0, false, 0u, false, 0x8012A3B8u);   /* psq_st f1, 0(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[29] + (u32)(s32)8, false, 0u, false, 0x8012A3BCu);   /* psq_st f2, 8(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[29] + (u32)(s32)16, false, 0u, false, 0x8012A3C0u);   /* psq_st f3, 16(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[29] + (u32)(s32)24, false, 0u, false, 0x8012A3C4u);   /* psq_st f4, 24(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[29] + (u32)(s32)32, false, 0u, false, 0x8012A3C8u);   /* psq_st f5, 32(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[29] + (u32)(s32)40, false, 0u, false, 0x8012A3CCu);   /* psq_st f6, 40(r29), 0, 0 */
    cpu->gpr[5] = cpu->gpr[1] + 1640u;   /* addi r5,r1,1640 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-27896);   /* lfs f0,-27896(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x8012A3D8u);   /* psq_l f1, 0(r5), 0, 0 */
    cpu->gpr[3] = cpu->gpr[1] + 1352u;   /* addi r3,r1,1352 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[5] + (u32)(s32)8, false, 0u, false, 0x8012A3E0u);   /* psq_l f2, 8(r5), 0, 0 */
    cpu->gpr[4] = 121u;   /* li r4,121 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[5] + (u32)(s32)16, false, 0u, false, 0x8012A3E8u);   /* psq_l f3, 16(r5), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[5] + (u32)(s32)24, false, 0u, false, 0x8012A3ECu);   /* psq_l f4, 24(r5), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[5] + (u32)(s32)32, false, 0u, false, 0x8012A3F0u);   /* psq_l f5, 32(r5), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[5] + (u32)(s32)40, false, 0u, false, 0x8012A3F4u);   /* psq_l f6, 40(r5), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[31] + (u32)(s32)40, false, 0u, false, 0x8012A3F8u);   /* psq_st f6, 40(r31), 0, 0 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)44);   /* lfs f8,44(r31) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[31] + (u32)(s32)8, false, 0u, false, 0x8012A400u);   /* psq_st f2, 8(r31), 0, 0 */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)12);   /* lfs f10,12(r31) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[31] + (u32)(s32)24, false, 0u, false, 0x8012A408u);   /* psq_st f4, 24(r31), 0, 0 */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)28);   /* lfs f9,28(r31) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)0, false, 0u, false, 0x8012A410u);   /* psq_st f1, 0(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[31] + (u32)(s32)16, false, 0u, false, 0x8012A414u);   /* psq_st f3, 16(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[31] + (u32)(s32)32, false, 0u, false, 0x8012A418u);   /* psq_st f5, 32(r31), 0, 0 */
    tls_stf32(cpu, cpu->gpr[31] + (u32)(s32)12, (f32)cpu->fpr[0]);   /* stfs f0,12(r31) */
    tls_stf32(cpu, cpu->gpr[31] + (u32)(s32)28, (f32)cpu->fpr[0]);   /* stfs f0,28(r31) */
    tls_stf32(cpu, cpu->gpr[31] + (u32)(s32)44, (f32)cpu->fpr[0]);   /* stfs f0,44(r31) */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)28);   /* lfs f7,28(r30) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)60);   /* lfs f0,60(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[10]);   /* stfs f10,44(r1) */
    ppc_fmuls(cpu, 1u, 7u, 0u);   /* fmuls f1, f7, f0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[9]);   /* stfs f9,48(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[8]);   /* stfs f8,52(r1) */
    cpu->lr = 0x8012A444u;
    return 0x805F8E70u;
}

u32 tls_native_fn_8012A444(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
    cpu->gpr[5] = cpu->gpr[31];   /* or r5, r31, r31 */
    cpu->gpr[3] = cpu->gpr[1] + 1352u;   /* addi r3,r1,1352 */
    cpu->lr = 0x8012A454u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8012A4E4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = cpu->gpr[1] + 968u;   /* addi r4,r1,968 */
    cpu->gpr[5] = cpu->gpr[1] + 920u;   /* addi r5,r1,920 */
    cpu->lr = 0x8012A4F4u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8012A54C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = cpu->gpr[1] + 872u;   /* addi r4,r1,872 */
    cpu->gpr[5] = cpu->gpr[1] + 824u;   /* addi r5,r1,824 */
    cpu->lr = 0x8012A55Cu;
    return 0x805F89F0u;
}

u32 tls_native_fn_8012A55C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 824u;   /* addi r3,r1,824 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8012A560u);   /* psq_l f1, 0(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x8012A564u);   /* psq_l f2, 8(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x8012A568u);   /* psq_l f3, 16(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x8012A56Cu);   /* psq_l f4, 24(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x8012A570u);   /* psq_l f5, 32(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x8012A574u);   /* psq_l f6, 40(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)0, false, 0u, false, 0x8012A578u);   /* psq_st f1, 0(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[29] + (u32)(s32)8, false, 0u, false, 0x8012A57Cu);   /* psq_st f2, 8(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[29] + (u32)(s32)16, false, 0u, false, 0x8012A580u);   /* psq_st f3, 16(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[29] + (u32)(s32)24, false, 0u, false, 0x8012A584u);   /* psq_st f4, 24(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[29] + (u32)(s32)32, false, 0u, false, 0x8012A588u);   /* psq_st f5, 32(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[29] + (u32)(s32)40, false, 0u, false, 0x8012A58Cu);   /* psq_st f6, 40(r29), 0, 0 */
    cpu->gpr[5] = cpu->gpr[1] + 1592u;   /* addi r5,r1,1592 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-27896);   /* lfs f0,-27896(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x8012A598u);   /* psq_l f1, 0(r5), 0, 0 */
    cpu->gpr[3] = cpu->gpr[1] + 1304u;   /* addi r3,r1,1304 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[5] + (u32)(s32)8, false, 0u, false, 0x8012A5A0u);   /* psq_l f2, 8(r5), 0, 0 */
    cpu->gpr[4] = 121u;   /* li r4,121 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[5] + (u32)(s32)16, false, 0u, false, 0x8012A5A8u);   /* psq_l f3, 16(r5), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[5] + (u32)(s32)24, false, 0u, false, 0x8012A5ACu);   /* psq_l f4, 24(r5), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[5] + (u32)(s32)32, false, 0u, false, 0x8012A5B0u);   /* psq_l f5, 32(r5), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[5] + (u32)(s32)40, false, 0u, false, 0x8012A5B4u);   /* psq_l f6, 40(r5), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[31] + (u32)(s32)40, false, 0u, false, 0x8012A5B8u);   /* psq_st f6, 40(r31), 0, 0 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)44);   /* lfs f8,44(r31) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[31] + (u32)(s32)8, false, 0u, false, 0x8012A5C0u);   /* psq_st f2, 8(r31), 0, 0 */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)12);   /* lfs f10,12(r31) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[31] + (u32)(s32)24, false, 0u, false, 0x8012A5C8u);   /* psq_st f4, 24(r31), 0, 0 */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)28);   /* lfs f9,28(r31) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)0, false, 0u, false, 0x8012A5D0u);   /* psq_st f1, 0(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[31] + (u32)(s32)16, false, 0u, false, 0x8012A5D4u);   /* psq_st f3, 16(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[31] + (u32)(s32)32, false, 0u, false, 0x8012A5D8u);   /* psq_st f5, 32(r31), 0, 0 */
    tls_stf32(cpu, cpu->gpr[31] + (u32)(s32)12, (f32)cpu->fpr[0]);   /* stfs f0,12(r31) */
    tls_stf32(cpu, cpu->gpr[31] + (u32)(s32)28, (f32)cpu->fpr[0]);   /* stfs f0,28(r31) */
    tls_stf32(cpu, cpu->gpr[31] + (u32)(s32)44, (f32)cpu->fpr[0]);   /* stfs f0,44(r31) */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)28);   /* lfs f7,28(r30) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)64);   /* lfs f0,64(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[10]);   /* stfs f10,32(r1) */
    ppc_fmuls(cpu, 1u, 7u, 0u);   /* fmuls f1, f7, f0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[9]);   /* stfs f9,36(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[8]);   /* stfs f8,40(r1) */
    cpu->lr = 0x8012A604u;
    return 0x805F8E70u;
}

u32 tls_native_fn_8012A604(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
    cpu->gpr[5] = cpu->gpr[31];   /* or r5, r31, r31 */
    cpu->gpr[3] = cpu->gpr[1] + 1304u;   /* addi r3,r1,1304 */
    cpu->lr = 0x8012A614u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8012A6A8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = cpu->gpr[1] + 776u;   /* addi r4,r1,776 */
    cpu->gpr[5] = cpu->gpr[1] + 728u;   /* addi r5,r1,728 */
    cpu->lr = 0x8012A6B8u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8012A6B8(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[1] + 728u;   /* addi r5,r1,728 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-27896);   /* lfs f0,-27896(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x8012A6C0u);   /* psq_l f1, 0(r5), 0, 0 */
    cpu->gpr[3] = cpu->gpr[1] + 1256u;   /* addi r3,r1,1256 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[5] + (u32)(s32)8, false, 0u, false, 0x8012A6C8u);   /* psq_l f2, 8(r5), 0, 0 */
    cpu->gpr[4] = 121u;   /* li r4,121 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[5] + (u32)(s32)16, false, 0u, false, 0x8012A6D0u);   /* psq_l f3, 16(r5), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[5] + (u32)(s32)24, false, 0u, false, 0x8012A6D4u);   /* psq_l f4, 24(r5), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[5] + (u32)(s32)32, false, 0u, false, 0x8012A6D8u);   /* psq_l f5, 32(r5), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[5] + (u32)(s32)40, false, 0u, false, 0x8012A6DCu);   /* psq_l f6, 40(r5), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)0, false, 0u, false, 0x8012A6E0u);   /* psq_st f1, 0(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[29] + (u32)(s32)8, false, 0u, false, 0x8012A6E4u);   /* psq_st f2, 8(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[29] + (u32)(s32)16, false, 0u, false, 0x8012A6E8u);   /* psq_st f3, 16(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[29] + (u32)(s32)24, false, 0u, false, 0x8012A6ECu);   /* psq_st f4, 24(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[29] + (u32)(s32)32, false, 0u, false, 0x8012A6F0u);   /* psq_st f5, 32(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[29] + (u32)(s32)40, false, 0u, false, 0x8012A6F4u);   /* psq_st f6, 40(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[31] + (u32)(s32)8, false, 0u, false, 0x8012A6F8u);   /* psq_st f2, 8(r31), 0, 0 */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)12);   /* lfs f10,12(r31) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[31] + (u32)(s32)24, false, 0u, false, 0x8012A700u);   /* psq_st f4, 24(r31), 0, 0 */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)28);   /* lfs f9,28(r31) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[31] + (u32)(s32)40, false, 0u, false, 0x8012A708u);   /* psq_st f6, 40(r31), 0, 0 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)44);   /* lfs f8,44(r31) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)0, false, 0u, false, 0x8012A710u);   /* psq_st f1, 0(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[31] + (u32)(s32)16, false, 0u, false, 0x8012A714u);   /* psq_st f3, 16(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[31] + (u32)(s32)32, false, 0u, false, 0x8012A718u);   /* psq_st f5, 32(r31), 0, 0 */
    tls_stf32(cpu, cpu->gpr[31] + (u32)(s32)12, (f32)cpu->fpr[0]);   /* stfs f0,12(r31) */
    tls_stf32(cpu, cpu->gpr[31] + (u32)(s32)28, (f32)cpu->fpr[0]);   /* stfs f0,28(r31) */
    tls_stf32(cpu, cpu->gpr[31] + (u32)(s32)44, (f32)cpu->fpr[0]);   /* stfs f0,44(r31) */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)28);   /* lfs f7,28(r30) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)68);   /* lfs f0,68(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)20, (f32)cpu->fpr[10]);   /* stfs f10,20(r1) */
    ppc_fmuls(cpu, 1u, 7u, 0u);   /* fmuls f1, f7, f0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)24, (f32)cpu->fpr[9]);   /* stfs f9,24(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[8]);   /* stfs f8,28(r1) */
    cpu->lr = 0x8012A744u;
    return 0x805F8E70u;
}

u32 tls_native_fn_8012A744(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
    cpu->gpr[5] = cpu->gpr[31];   /* or r5, r31, r31 */
    cpu->gpr[3] = cpu->gpr[1] + 1256u;   /* addi r3,r1,1256 */
    cpu->lr = 0x8012A754u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8012A7E8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = cpu->gpr[1] + 680u;   /* addi r4,r1,680 */
    cpu->gpr[5] = cpu->gpr[1] + 632u;   /* addi r5,r1,632 */
    cpu->lr = 0x8012A7F8u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8012A7F8(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[1] + 632u;   /* addi r5,r1,632 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-27896);   /* lfs f0,-27896(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x8012A800u);   /* psq_l f1, 0(r5), 0, 0 */
    cpu->gpr[3] = cpu->gpr[1] + 1208u;   /* addi r3,r1,1208 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[5] + (u32)(s32)8, false, 0u, false, 0x8012A808u);   /* psq_l f2, 8(r5), 0, 0 */
    cpu->gpr[4] = 121u;   /* li r4,121 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[5] + (u32)(s32)16, false, 0u, false, 0x8012A810u);   /* psq_l f3, 16(r5), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[5] + (u32)(s32)24, false, 0u, false, 0x8012A814u);   /* psq_l f4, 24(r5), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[5] + (u32)(s32)32, false, 0u, false, 0x8012A818u);   /* psq_l f5, 32(r5), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[5] + (u32)(s32)40, false, 0u, false, 0x8012A81Cu);   /* psq_l f6, 40(r5), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)0, false, 0u, false, 0x8012A820u);   /* psq_st f1, 0(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[29] + (u32)(s32)8, false, 0u, false, 0x8012A824u);   /* psq_st f2, 8(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[29] + (u32)(s32)16, false, 0u, false, 0x8012A828u);   /* psq_st f3, 16(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[29] + (u32)(s32)24, false, 0u, false, 0x8012A82Cu);   /* psq_st f4, 24(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[29] + (u32)(s32)32, false, 0u, false, 0x8012A830u);   /* psq_st f5, 32(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[29] + (u32)(s32)40, false, 0u, false, 0x8012A834u);   /* psq_st f6, 40(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[31] + (u32)(s32)8, false, 0u, false, 0x8012A838u);   /* psq_st f2, 8(r31), 0, 0 */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)12);   /* lfs f10,12(r31) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[31] + (u32)(s32)24, false, 0u, false, 0x8012A840u);   /* psq_st f4, 24(r31), 0, 0 */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)28);   /* lfs f9,28(r31) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[31] + (u32)(s32)40, false, 0u, false, 0x8012A848u);   /* psq_st f6, 40(r31), 0, 0 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)44);   /* lfs f8,44(r31) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)0, false, 0u, false, 0x8012A850u);   /* psq_st f1, 0(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[31] + (u32)(s32)16, false, 0u, false, 0x8012A854u);   /* psq_st f3, 16(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[31] + (u32)(s32)32, false, 0u, false, 0x8012A858u);   /* psq_st f5, 32(r31), 0, 0 */
    tls_stf32(cpu, cpu->gpr[31] + (u32)(s32)12, (f32)cpu->fpr[0]);   /* stfs f0,12(r31) */
    tls_stf32(cpu, cpu->gpr[31] + (u32)(s32)28, (f32)cpu->fpr[0]);   /* stfs f0,28(r31) */
    tls_stf32(cpu, cpu->gpr[31] + (u32)(s32)44, (f32)cpu->fpr[0]);   /* stfs f0,44(r31) */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)28);   /* lfs f7,28(r30) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)72);   /* lfs f0,72(r30) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)8, (f32)cpu->fpr[10]);   /* stfs f10,8(r1) */
    ppc_fmuls(cpu, 1u, 7u, 0u);   /* fmuls f1, f7, f0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)12, (f32)cpu->fpr[9]);   /* stfs f9,12(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[8]);   /* stfs f8,16(r1) */
    cpu->lr = 0x8012A884u;
    return 0x805F8E70u;
}

u32 tls_native_fn_8012A884(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
    cpu->gpr[5] = cpu->gpr[31];   /* or r5, r31, r31 */
    cpu->gpr[3] = cpu->gpr[1] + 1208u;   /* addi r3,r1,1208 */
    cpu->lr = 0x8012A894u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8012A924(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = cpu->gpr[1] + 584u;   /* addi r4,r1,584 */
    cpu->gpr[5] = cpu->gpr[1] + 536u;   /* addi r5,r1,536 */
    cpu->lr = 0x8012A934u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8012A984(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = cpu->gpr[1] + 488u;   /* addi r4,r1,488 */
    cpu->gpr[5] = cpu->gpr[1] + 440u;   /* addi r5,r1,440 */
    cpu->lr = 0x8012A994u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8012A994(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 440u;   /* addi r3,r1,440 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8012A998u);   /* psq_l f1, 0(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x8012A99Cu);   /* psq_l f2, 8(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x8012A9A0u);   /* psq_l f3, 16(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x8012A9A4u);   /* psq_l f4, 24(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x8012A9A8u);   /* psq_l f5, 32(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x8012A9ACu);   /* psq_l f6, 40(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)0, false, 0u, false, 0x8012A9B0u);   /* psq_st f1, 0(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[29] + (u32)(s32)8, false, 0u, false, 0x8012A9B4u);   /* psq_st f2, 8(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[29] + (u32)(s32)16, false, 0u, false, 0x8012A9B8u);   /* psq_st f3, 16(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[29] + (u32)(s32)24, false, 0u, false, 0x8012A9BCu);   /* psq_st f4, 24(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[29] + (u32)(s32)32, false, 0u, false, 0x8012A9C0u);   /* psq_st f5, 32(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[29] + (u32)(s32)40, false, 0u, false, 0x8012A9C4u);   /* psq_st f6, 40(r29), 0, 0 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)100);   /* lfs f1,100(r30) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 392u;   /* addi r3,r1,392 */
    cpu->gpr[4] = 121u;   /* li r4,121 */
    cpu->lr = 0x8012A9D8u;
    return 0x805F8E70u;
}

u32 tls_native_fn_8012A9D8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 1448u;   /* addi r3,r1,1448 */
    cpu->gpr[4] = cpu->gpr[1] + 392u;   /* addi r4,r1,392 */
    cpu->gpr[5] = cpu->gpr[1] + 344u;   /* addi r5,r1,344 */
    cpu->lr = 0x8012A9E8u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8012AA98(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = cpu->gpr[1] + 296u;   /* addi r4,r1,296 */
    cpu->gpr[5] = cpu->gpr[1] + 248u;   /* addi r5,r1,248 */
    cpu->lr = 0x8012AAA8u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8012AAF8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[4] = cpu->gpr[1] + 200u;   /* addi r4,r1,200 */
    cpu->gpr[5] = cpu->gpr[1] + 152u;   /* addi r5,r1,152 */
    cpu->lr = 0x8012AB08u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8012AB08(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 152u;   /* addi r3,r1,152 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8012AB0Cu);   /* psq_l f1, 0(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x8012AB10u);   /* psq_l f2, 8(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x8012AB14u);   /* psq_l f3, 16(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x8012AB18u);   /* psq_l f4, 24(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x8012AB1Cu);   /* psq_l f5, 32(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x8012AB20u);   /* psq_l f6, 40(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[29] + (u32)(s32)0, false, 0u, false, 0x8012AB24u);   /* psq_st f1, 0(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[29] + (u32)(s32)8, false, 0u, false, 0x8012AB28u);   /* psq_st f2, 8(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[29] + (u32)(s32)16, false, 0u, false, 0x8012AB2Cu);   /* psq_st f3, 16(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[29] + (u32)(s32)24, false, 0u, false, 0x8012AB30u);   /* psq_st f4, 24(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[29] + (u32)(s32)32, false, 0u, false, 0x8012AB34u);   /* psq_st f5, 32(r29), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[29] + (u32)(s32)40, false, 0u, false, 0x8012AB38u);   /* psq_st f6, 40(r29), 0, 0 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)112);   /* lfs f1,112(r30) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 104u;   /* addi r3,r1,104 */
    cpu->gpr[4] = 121u;   /* li r4,121 */
    cpu->lr = 0x8012AB4Cu;
    return 0x805F8E70u;
}

u32 tls_native_fn_8012AB4C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 1400u;   /* addi r3,r1,1400 */
    cpu->gpr[4] = cpu->gpr[1] + 104u;   /* addi r4,r1,104 */
    cpu->gpr[5] = cpu->gpr[1] + 56u;   /* addi r5,r1,56 */
    cpu->lr = 0x8012AB5Cu;
    return 0x805F89F0u;
}
