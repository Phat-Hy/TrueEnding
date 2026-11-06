/* Port of item_useConsumable (0x8004B378, game_item.c) - 23 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 16 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x8004B460  tls_native_fn_8004B460  pc  none  0x805F98D0  0x8004B4E4
// PORT-ROW: 0x8004B560  tls_native_fn_8004B560  pc  none  0x805F8E70  0x8004B57C
// PORT-ROW: 0x8004B57C  tls_native_fn_8004B57C  pc  none  0x805F9750  0x8004B644
// PORT-ROW: 0x8004B68C  tls_native_fn_8004B68C  pc  none  0x805F9940  0x8004B6E8
// PORT-ROW: 0x8004B888  tls_native_fn_8004B888  pc  none  0x805F98D0  0x8004B894
// PORT-ROW: 0x8004B894  tls_native_fn_8004B894  pc  none  0x805F99B0  0x8004B8A4
// PORT-ROW: 0x8004B8A4  tls_native_fn_8004B8A4  pc  none  0x8068A850  0x8004B8C8
// PORT-ROW: 0x8004B8C8  tls_native_fn_8004B8C8  pc  none  0x8068AD58  0x8004B8D8
// PORT-ROW: 0x8004B8D8  tls_native_fn_8004B8D8  pc  none  0x805F9990  0x8004B93C
// PORT-ROW: 0x8004B93C  tls_native_fn_8004B93C  pc  none  0x805F9990  0x8004B94C
// PORT-ROW: 0x8004B94C  tls_native_fn_8004B94C  pc  none  0x805F9990  0x8004B95C
// PORT-ROW: 0x8004BA54  tls_native_fn_8004BA54  pc  none  0x805F89F0  0x8004BA64
// PORT-ROW: 0x8004BAB4  tls_native_fn_8004BAB4  pc  none  0x805F89F0  0x8004BAC4
// PORT-ROW: 0x8004BB14  tls_native_fn_8004BB14  pc  none  0x805F89F0  0x8004BB24
// PORT-ROW: 0x8004BB24  tls_native_fn_8004BB24  pc  none  0x805F89F0  0x8004BB68
// PORT-ROW: 0x8004BB68  tls_native_fn_8004BB68  pc  none  0x805F8E70  0x8004BB8C
// PORT-ROW: 0x8004BB8C  tls_native_fn_8004BB8C  pc  none  0x805F93C0  0x8004BB9C
// PORT-ROW: 0x8004BC10  tls_native_fn_8004BC10  pc  none  0x805F89F0  0x8004BC20
// PORT-ROW: 0x8004BC70  tls_native_fn_8004BC70  pc  none  0x805F89F0  0x8004BC80
// PORT-ROW: 0x8004BCD0  tls_native_fn_8004BCD0  pc  none  0x805F89F0  0x8004BCE0
// PORT-ROW: 0x8004BCE0  tls_native_fn_8004BCE0  pc  none  0x805F93C0  0x8004BD54
// PORT-ROW: 0x8004BDF4  tls_native_fn_8004BDF4  pc  none  0x805F8CA0  0x8004BE78
// PORT-ROW: 0x8004BF0C  tls_native_fn_8004BF0C  pc  none  ret:1524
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

u32 tls_native_fn_8004B460(CPUState* cpu) {
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)28);   /* lfs f9,28(r31) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[1] + 1088u;   /* addi r5,r1,1088 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)16);   /* lfs f0,16(r31) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 128u;   /* addi r3,r1,128 */
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)24);   /* lfs f11,24(r31) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
    cpu->gpr[6] = cpu->gpr[1] + 92u;   /* addi r6,r1,92 */
    ppc_fsubs(cpu, 12u, 9u, 0u);   /* fsubs f12, f9, f0 */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)12);   /* lfs f10,12(r31) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)20);   /* lfs f9,20(r31) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)8);   /* lfs f0,8(r31) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 10u, 11u, 10u);   /* fsubs f10, f11, f10 */
    ppc_fsubs(cpu, 0u, 9u, 0u);   /* fsubs f0, f9, f0 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x8004B494u);   /* psq_l f1, 0(r5), 0, 0 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[5] + (u32)(s32)8, false, 0u, false, 0x8004B498u);   /* psq_l f2, 8(r5), 0, 0 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[5] + (u32)(s32)16, false, 0u, false, 0x8004B49Cu);   /* psq_l f3, 16(r5), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[5] + (u32)(s32)24, false, 0u, false, 0x8004B4A0u);   /* psq_l f4, 24(r5), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[5] + (u32)(s32)32, false, 0u, false, 0x8004B4A4u);   /* psq_l f5, 32(r5), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[5] + (u32)(s32)40, false, 0u, false, 0x8004B4A8u);   /* psq_l f6, 40(r5), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)92, (f32)cpu->fpr[0]);   /* stfs f0,92(r1) */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[31] + (u32)(s32)96, false, 0u, false, 0x8004B4B0u);   /* psq_st f2, 96(r31), 0, 0 */
    cpu->fpr[2] = cpu->fpr[12];   /* fmr f2, f12 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)96, (f32)cpu->fpr[10]);   /* stfs f10,96(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)88, false, 0u, false, 0x8004B4BCu);   /* psq_st f1, 88(r31), 0, 0 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x8004B4C0u);   /* psq_l f1, 0(r6), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[31] + (u32)(s32)104, false, 0u, false, 0x8004B4C4u);   /* psq_st f3, 104(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[31] + (u32)(s32)112, false, 0u, false, 0x8004B4C8u);   /* psq_st f4, 112(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[31] + (u32)(s32)120, false, 0u, false, 0x8004B4CCu);   /* psq_st f5, 120(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[31] + (u32)(s32)128, false, 0u, false, 0x8004B4D0u);   /* psq_st f6, 128(r31), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)100, (f32)cpu->fpr[12]);   /* stfs f12,100(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8004B4D8u);   /* psq_st f1, 0(r3), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)136, (f32)cpu->fpr[2]);   /* stfs f2,136(r1) */
    cpu->lr = 0x8004B4E4u;
    return 0x805F98D0u;
}

u32 tls_native_fn_8004B560(CPUState* cpu) {
    ppc_frsp(cpu, 0u, 1u);   /* frsp f0, f1 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)24, (f32)cpu->fpr[0]);   /* stfs f0,24(r1) */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lfs f0,24(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 1040u;   /* addi r3,r1,1040 */
    cpu->gpr[4] = 121u;   /* li r4,121 */
    cpu->fpr[1] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[0]) ^ 0x8000000000000000ull);   /* fneg f1, f0 */
    cpu->lr = 0x8004B57Cu;
    return 0x805F8E70u;
}

u32 tls_native_fn_8004B57C(CPUState* cpu) {
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-32004);   /* lfs f9,-32004(r2) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 32u;   /* addi r4,r1,32 */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)1048);   /* lfs f10,1048(r1) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)1044);   /* lfs f11,1044(r1) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 976u;   /* addi r3,r1,976 */
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)1040);   /* lfs f12,1040(r1) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
    cpu->fpr[13] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)1064);   /* lfs f13,1064(r1) */
    cpu->ps1[13] = cpu->fpr[13];   /* lfs writes the paired-single half too */
    cpu->fpr[28] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)1060);   /* lfs f28,1060(r1) */
    cpu->ps1[28] = cpu->fpr[28];   /* lfs writes the paired-single half too */
    cpu->fpr[29] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)1056);   /* lfs f29,1056(r1) */
    cpu->ps1[29] = cpu->fpr[29];   /* lfs writes the paired-single half too */
    cpu->fpr[30] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)1080);   /* lfs f30,1080(r1) */
    cpu->ps1[30] = cpu->fpr[30];   /* lfs writes the paired-single half too */
    cpu->fpr[31] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)1076);   /* lfs f31,1076(r1) */
    cpu->ps1[31] = cpu->fpr[31];   /* lfs writes the paired-single half too */
    cpu->fpr[27] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)1072);   /* lfs f27,1072(r1) */
    cpu->ps1[27] = cpu->fpr[27];   /* lfs writes the paired-single half too */
    cpu->fpr[26] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)1084);   /* lfs f26,1084(r1) */
    cpu->ps1[26] = cpu->fpr[26];   /* lfs writes the paired-single half too */
    cpu->fpr[25] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)1068);   /* lfs f25,1068(r1) */
    cpu->ps1[25] = cpu->fpr[25];   /* lfs writes the paired-single half too */
    cpu->fpr[24] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)1052);   /* lfs f24,1052(r1) */
    cpu->ps1[24] = cpu->fpr[24];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-32008);   /* lfs f0,-32008(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)1024, (f32)cpu->fpr[9]);   /* stfs f9,1024(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)1028, (f32)cpu->fpr[9]);   /* stfs f9,1028(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)1032, (f32)cpu->fpr[9]);   /* stfs f9,1032(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)1036, (f32)cpu->fpr[0]);   /* stfs f0,1036(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)976, (f32)cpu->fpr[12]);   /* stfs f12,976(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)980, (f32)cpu->fpr[11]);   /* stfs f11,980(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)984, (f32)cpu->fpr[10]);   /* stfs f10,984(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)992, (f32)cpu->fpr[29]);   /* stfs f29,992(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)996, (f32)cpu->fpr[28]);   /* stfs f28,996(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)1000, (f32)cpu->fpr[13]);   /* stfs f13,1000(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)1008, (f32)cpu->fpr[27]);   /* stfs f27,1008(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)1012, (f32)cpu->fpr[31]);   /* stfs f31,1012(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)1016, (f32)cpu->fpr[30]);   /* stfs f30,1016(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)988, (f32)cpu->fpr[24]);   /* stfs f24,988(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)1004, (f32)cpu->fpr[25]);   /* stfs f25,1004(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)1020, (f32)cpu->fpr[26]);   /* stfs f26,1020(r1) */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)44, false, 0u, false, 0x8004B600u);   /* psq_l f1, 44(r31), 0, 0 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)52);   /* lfs f2,52(r31) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)80, (f32)cpu->fpr[12]);   /* stfs f12,80(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)84, (f32)cpu->fpr[11]);   /* stfs f11,84(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)88, (f32)cpu->fpr[10]);   /* stfs f10,88(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)68, (f32)cpu->fpr[29]);   /* stfs f29,68(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)72, (f32)cpu->fpr[28]);   /* stfs f28,72(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)76, (f32)cpu->fpr[13]);   /* stfs f13,76(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)56, (f32)cpu->fpr[27]);   /* stfs f27,56(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)60, (f32)cpu->fpr[31]);   /* stfs f31,60(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)64, (f32)cpu->fpr[30]);   /* stfs f30,64(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[24]);   /* stfs f24,44(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[25]);   /* stfs f25,48(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[26]);   /* stfs f26,52(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x8004B638u);   /* psq_st f1, 0(r4), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[2]);   /* stfs f2,40(r1) */
    cpu->lr = 0x8004B644u;
    return 0x805F9750u;
}

u32 tls_native_fn_8004B68C(CPUState* cpu) {
    ppc_frsp(cpu, 0u, 1u);   /* frsp f0, f1 */
    cpu->fpr[0] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[0]) ^ 0x8000000000000000ull);   /* fneg f0, f0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)20, (f32)cpu->fpr[0]);   /* stfs f0,20(r1) */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)28);   /* lfs f9,28(r31) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 20u;   /* addi r3,r1,20 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)16);   /* lfs f0,16(r31) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)24);   /* lfs f11,24(r31) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 12u, 9u, 0u);   /* fsubs f12, f9, f0 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-32004);   /* lfs f2,-32004(r2) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8004B6B0u);   /* psq_l f1, 0(r3), 0, 0 */
    cpu->gpr[3] = cpu->gpr[1] + 116u;   /* addi r3,r1,116 */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)12);   /* lfs f10,12(r31) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)20);   /* lfs f9,20(r31) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)8);   /* lfs f0,8(r31) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 10u, 11u, 10u);   /* fsubs f10, f11, f10 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)44, false, 0u, false, 0x8004B6C8u);   /* psq_st f1, 44(r31), 0, 0 */
    ppc_fsubs(cpu, 0u, 9u, 0u);   /* fsubs f0, f9, f0 */
    tls_stf32(cpu, cpu->gpr[31] + (u32)(s32)52, (f32)cpu->fpr[2]);   /* stfs f2,52(r31) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[2]);   /* stfs f2,28(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)116, (f32)cpu->fpr[0]);   /* stfs f0,116(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)120, (f32)cpu->fpr[10]);   /* stfs f10,120(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)124, (f32)cpu->fpr[12]);   /* stfs f12,124(r1) */
    cpu->lr = 0x8004B6E8u;
    return 0x805F9940u;
}

u32 tls_native_fn_8004B888(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 200u;   /* addi r3,r1,200 */
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
    cpu->lr = 0x8004B894u;
    return 0x805F98D0u;
}

u32 tls_native_fn_8004B894(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 260u;   /* addi r3,r1,260 */
    cpu->gpr[4] = cpu->gpr[1] + 200u;   /* addi r4,r1,200 */
    cpu->gpr[5] = cpu->gpr[1] + 104u;   /* addi r5,r1,104 */
    cpu->lr = 0x8004B8A4u;
    return 0x805F99B0u;
}

u32 tls_native_fn_8004B8A4(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[1] + 104u;   /* addi r4,r1,104 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)56);   /* lfs f0,56(r31) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 188u;   /* addi r3,r1,188 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x8004B8B0u);   /* psq_l f1, 0(r4), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8004B8B4u);   /* psq_st f1, 0(r3), 0, 0 */
    cpu->fpr[1] = cpu->fpr[0];   /* fmr f1, f0 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfs f2,112(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)196, (f32)cpu->fpr[2]);   /* stfs f2,196(r1) */
    cpu->lr = 0x8004B8C8u;
    return 0x8068A850u;
}

u32 tls_native_fn_8004B8C8(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)56);   /* lfs f0,56(r31) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_frsp(cpu, 31u, 1u);   /* frsp f31, f1 */
    cpu->fpr[1] = cpu->fpr[0];   /* fmr f1, f0 */
    cpu->lr = 0x8004B8D8u;
    return 0x8068AD58u;
}

u32 tls_native_fn_8004B8D8(CPUState* cpu) {
    ppc_frsp(cpu, 24u, 1u);   /* frsp f24, f1 */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)200);   /* lfs f9,200(r1) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)208);   /* lfs f0,208(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[31] + 8u;   /* addi r3,r31,8 */
    ppc_fmuls(cpu, 11u, 31u, 9u);   /* fmuls f11, f31, f9 */
    cpu->fpr[30] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)192);   /* lfs f30,192(r1) */
    cpu->ps1[30] = cpu->fpr[30];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 10u, 31u, 0u);   /* fmuls f10, f31, f0 */
    cpu->fpr[28] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)188);   /* lfs f28,188(r1) */
    cpu->ps1[28] = cpu->fpr[28];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 9u, 24u, 9u);   /* fmuls f9, f24, f9 */
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)196);   /* lfs f12,196(r1) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[24], cpu->fpr[28], cpu->fpr[11], true, false, false, &r)) cpu->fpr[29] = cpu->ps1[29] = r; }   /* fmadds f29, f24, f28, f11 */
    cpu->gpr[4] = cpu->gpr[1] + 260u;   /* addi r4,r1,260 */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[24], cpu->fpr[12], cpu->fpr[10], true, false, false, &r)) cpu->fpr[11] = cpu->ps1[11] = r; }   /* fmadds f11, f24, f12, f10 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)176, (f32)cpu->fpr[29]);   /* stfs f29,176(r1) */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[31], cpu->fpr[28], cpu->fpr[9], true, true, false, &r)) cpu->fpr[10] = cpu->ps1[10] = r; }   /* fmsubs f10, f31, f28, f9 */
    ppc_fmuls(cpu, 0u, 24u, 0u);   /* fmuls f0, f24, f0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)184, (f32)cpu->fpr[11]);   /* stfs f11,184(r1) */
    ppc_fmuls(cpu, 13u, 24u, 30u);   /* fmuls f13, f24, f30 */
    ppc_fmuls(cpu, 9u, 31u, 30u);   /* fmuls f9, f31, f30 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)164, (f32)cpu->fpr[10]);   /* stfs f10,164(r1) */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[31], cpu->fpr[12], cpu->fpr[0], true, true, false, &r)) cpu->fpr[0] = cpu->ps1[0] = r; }   /* fmsubs f0, f31, f12, f0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)180, (f32)cpu->fpr[13]);   /* stfs f13,180(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)168, (f32)cpu->fpr[9]);   /* stfs f9,168(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)172, (f32)cpu->fpr[0]);   /* stfs f0,172(r1) */
    cpu->lr = 0x8004B93Cu;
    return 0x805F9990u;
}

u32 tls_native_fn_8004B93C(CPUState* cpu) {
    cpu->fpr[25] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[1]) ^ 0x8000000000000000ull);   /* fneg f25, f1 */
    cpu->gpr[3] = cpu->gpr[31] + 8u;   /* addi r3,r31,8 */
    cpu->gpr[4] = cpu->gpr[1] + 164u;   /* addi r4,r1,164 */
    cpu->lr = 0x8004B94Cu;
    return 0x805F9990u;
}

u32 tls_native_fn_8004B94C(CPUState* cpu) {
    cpu->fpr[24] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[1]) ^ 0x8000000000000000ull);   /* fneg f24, f1 */
    cpu->gpr[3] = cpu->gpr[31] + 8u;   /* addi r3,r31,8 */
    cpu->gpr[4] = cpu->gpr[1] + 176u;   /* addi r4,r1,176 */
    cpu->lr = 0x8004B95Cu;
    return 0x805F9990u;
}

u32 tls_native_fn_8004BA54(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->gpr[4] = cpu->gpr[1] + 736u;   /* addi r4,r1,736 */
    cpu->gpr[5] = cpu->gpr[1] + 688u;   /* addi r5,r1,688 */
    cpu->lr = 0x8004BA64u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8004BAB4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->gpr[4] = cpu->gpr[1] + 832u;   /* addi r4,r1,832 */
    cpu->gpr[5] = cpu->gpr[1] + 784u;   /* addi r5,r1,784 */
    cpu->lr = 0x8004BAC4u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8004BB14(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->gpr[4] = cpu->gpr[1] + 928u;   /* addi r4,r1,928 */
    cpu->gpr[5] = cpu->gpr[1] + 880u;   /* addi r5,r1,880 */
    cpu->lr = 0x8004BB24u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8004BB24(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 880u;   /* addi r3,r1,880 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8004BB28u);   /* psq_l f1, 0(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x8004BB2Cu);   /* psq_l f2, 8(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x8004BB30u);   /* psq_l f3, 16(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x8004BB34u);   /* psq_l f4, 24(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x8004BB38u);   /* psq_l f5, 32(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x8004BB3Cu);   /* psq_l f6, 40(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x8004BB40u);   /* psq_st f1, 0(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[30] + (u32)(s32)8, false, 0u, false, 0x8004BB44u);   /* psq_st f2, 8(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[30] + (u32)(s32)16, false, 0u, false, 0x8004BB48u);   /* psq_st f3, 16(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[30] + (u32)(s32)24, false, 0u, false, 0x8004BB4Cu);   /* psq_st f4, 24(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[30] + (u32)(s32)32, false, 0u, false, 0x8004BB50u);   /* psq_st f5, 32(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[30] + (u32)(s32)40, false, 0u, false, 0x8004BB54u);   /* psq_st f6, 40(r30), 0, 0 */
    cpu->gpr[4] = cpu->gpr[31] + 88u;   /* addi r4,r31,88 */
    cpu->gpr[3] = cpu->gpr[1] + 1232u;   /* addi r3,r1,1232 */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    cpu->lr = 0x8004BB68u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8004BB68(CPUState* cpu) {
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-32004);   /* lfs f9,-32004(r2) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 1328u;   /* addi r3,r1,1328 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-32008);   /* lfs f0,-32008(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = 122u;   /* li r4,122 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[31] + (u32)(s32)52);   /* lfs f1,52(r31) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[31] + (u32)(s32)32, (f32)cpu->fpr[9]);   /* stfs f9,32(r31) */
    tls_stf32(cpu, cpu->gpr[31] + (u32)(s32)36, (f32)cpu->fpr[0]);   /* stfs f0,36(r31) */
    tls_stf32(cpu, cpu->gpr[31] + (u32)(s32)40, (f32)cpu->fpr[9]);   /* stfs f9,40(r31) */
    cpu->lr = 0x8004BB8Cu;
    return 0x805F8E70u;
}

u32 tls_native_fn_8004BB8C(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[31] + 32u;   /* addi r4,r31,32 */
    cpu->gpr[3] = cpu->gpr[1] + 1328u;   /* addi r3,r1,1328 */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    cpu->lr = 0x8004BB9Cu;
    return 0x805F93C0u;
}

u32 tls_native_fn_8004BC10(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->gpr[4] = cpu->gpr[1] + 592u;   /* addi r4,r1,592 */
    cpu->gpr[5] = cpu->gpr[1] + 640u;   /* addi r5,r1,640 */
    cpu->lr = 0x8004BC20u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8004BC70(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->gpr[4] = cpu->gpr[1] + 496u;   /* addi r4,r1,496 */
    cpu->gpr[5] = cpu->gpr[1] + 544u;   /* addi r5,r1,544 */
    cpu->lr = 0x8004BC80u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8004BCD0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->gpr[4] = cpu->gpr[1] + 400u;   /* addi r4,r1,400 */
    cpu->gpr[5] = cpu->gpr[1] + 448u;   /* addi r5,r1,448 */
    cpu->lr = 0x8004BCE0u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8004BCE0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 448u;   /* addi r3,r1,448 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8004BCE4u);   /* psq_l f1, 0(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x8004BCE8u);   /* psq_l f2, 8(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x8004BCECu);   /* psq_l f3, 16(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x8004BCF0u);   /* psq_l f4, 24(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x8004BCF4u);   /* psq_l f5, 32(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x8004BCF8u);   /* psq_l f6, 40(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x8004BCFCu);   /* psq_st f1, 0(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[30] + (u32)(s32)8, false, 0u, false, 0x8004BD00u);   /* psq_st f2, 8(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[30] + (u32)(s32)16, false, 0u, false, 0x8004BD04u);   /* psq_st f3, 16(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[30] + (u32)(s32)24, false, 0u, false, 0x8004BD08u);   /* psq_st f4, 24(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[30] + (u32)(s32)32, false, 0u, false, 0x8004BD0Cu);   /* psq_st f5, 32(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[30] + (u32)(s32)40, false, 0u, false, 0x8004BD10u);   /* psq_st f6, 40(r30), 0, 0 */
    cpu->gpr[3] = cpu->gpr[1] + 1328u;   /* addi r3,r1,1328 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x8004BD18u);   /* psq_l f1, 0(r30), 0, 0 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[30] + (u32)(s32)8, false, 0u, false, 0x8004BD1Cu);   /* psq_l f2, 8(r30), 0, 0 */
    cpu->gpr[4] = cpu->gpr[31] + 20u;   /* addi r4,r31,20 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[30] + (u32)(s32)16, false, 0u, false, 0x8004BD24u);   /* psq_l f3, 16(r30), 0, 0 */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[30] + (u32)(s32)24, false, 0u, false, 0x8004BD2Cu);   /* psq_l f4, 24(r30), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[30] + (u32)(s32)32, false, 0u, false, 0x8004BD30u);   /* psq_l f5, 32(r30), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[30] + (u32)(s32)40, false, 0u, false, 0x8004BD34u);   /* psq_l f6, 40(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8004BD38u);   /* psq_st f1, 0(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x8004BD3Cu);   /* psq_st f2, 8(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x8004BD40u);   /* psq_st f3, 16(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x8004BD44u);   /* psq_st f4, 24(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x8004BD48u);   /* psq_st f5, 32(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x8004BD4Cu);   /* psq_st f6, 40(r3), 0, 0 */
    cpu->lr = 0x8004BD54u;
    return 0x805F93C0u;
}

u32 tls_native_fn_8004BDF4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 272u;   /* addi r3,r1,272 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8004BDF8u);   /* psq_l f1, 0(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x8004BDFCu);   /* psq_l f2, 8(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x8004BE00u);   /* psq_l f3, 16(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x8004BE04u);   /* psq_l f4, 24(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x8004BE08u);   /* psq_l f5, 32(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x8004BE0Cu);   /* psq_l f6, 40(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 7u, cpu->gpr[3] + (u32)(s32)48, false, 0u, false, 0x8004BE10u);   /* psq_l f7, 48(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 8u, cpu->gpr[3] + (u32)(s32)56, false, 0u, false, 0x8004BE14u);   /* psq_l f8, 56(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 8u, cpu->gpr[31] + (u32)(s32)192, false, 0u, false, 0x8004BE18u);   /* psq_st f8, 192(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)136, false, 0u, false, 0x8004BE1Cu);   /* psq_st f1, 136(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[31] + (u32)(s32)144, false, 0u, false, 0x8004BE20u);   /* psq_st f2, 144(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[31] + (u32)(s32)152, false, 0u, false, 0x8004BE24u);   /* psq_st f3, 152(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[31] + (u32)(s32)160, false, 0u, false, 0x8004BE28u);   /* psq_st f4, 160(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[31] + (u32)(s32)168, false, 0u, false, 0x8004BE2Cu);   /* psq_st f5, 168(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[31] + (u32)(s32)176, false, 0u, false, 0x8004BE30u);   /* psq_st f6, 176(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 7u, cpu->gpr[31] + (u32)(s32)184, false, 0u, false, 0x8004BE34u);   /* psq_st f7, 184(r31), 0, 0 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[31] + (u32)(s32)88, false, 0u, false, 0x8004BE38u);   /* psq_l f1, 88(r31), 0, 0 */
    cpu->gpr[30] = cpu->gpr[1] + 1136u;   /* addi r30,r1,1136 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[31] + (u32)(s32)96, false, 0u, false, 0x8004BE40u);   /* psq_l f2, 96(r31), 0, 0 */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[31] + (u32)(s32)104, false, 0u, false, 0x8004BE48u);   /* psq_l f3, 104(r31), 0, 0 */
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[31] + (u32)(s32)112, false, 0u, false, 0x8004BE50u);   /* psq_l f4, 112(r31), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[31] + (u32)(s32)120, false, 0u, false, 0x8004BE54u);   /* psq_l f5, 120(r31), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[31] + (u32)(s32)128, false, 0u, false, 0x8004BE58u);   /* psq_l f6, 128(r31), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[30] + (u32)(s32)40, false, 0u, false, 0x8004BE5Cu);   /* psq_st f6, 40(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x8004BE60u);   /* psq_st f1, 0(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[30] + (u32)(s32)8, false, 0u, false, 0x8004BE64u);   /* psq_st f2, 8(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[30] + (u32)(s32)16, false, 0u, false, 0x8004BE68u);   /* psq_st f3, 16(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[30] + (u32)(s32)24, false, 0u, false, 0x8004BE6Cu);   /* psq_st f4, 24(r30), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[30] + (u32)(s32)32, false, 0u, false, 0x8004BE70u);   /* psq_st f5, 32(r30), 0, 0 */
    cpu->lr = 0x8004BE78u;
    return 0x805F8CA0u;
}

u32 tls_native_fn_8004BF0C(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)1524);   /* lwz r0,1524(r1) */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)1512, false, 0u, false, 0x8004BF10u);   /* psq_l f31, 1512(r1), 0, 0 */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)1504);   /* lfd f31,1504(r1) */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)1496, false, 0u, false, 0x8004BF18u);   /* psq_l f30, 1496(r1), 0, 0 */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)1488);   /* lfd f30,1488(r1) */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)1480, false, 0u, false, 0x8004BF20u);   /* psq_l f29, 1480(r1), 0, 0 */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)1472);   /* lfd f29,1472(r1) */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)1464, false, 0u, false, 0x8004BF28u);   /* psq_l f28, 1464(r1), 0, 0 */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)1456);   /* lfd f28,1456(r1) */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)1448, false, 0u, false, 0x8004BF30u);   /* psq_l f27, 1448(r1), 0, 0 */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)1440);   /* lfd f27,1440(r1) */
    ppc_psq_load_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)1432, false, 0u, false, 0x8004BF38u);   /* psq_l f26, 1432(r1), 0, 0 */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)1424);   /* lfd f26,1424(r1) */
    ppc_psq_load_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)1416, false, 0u, false, 0x8004BF40u);   /* psq_l f25, 1416(r1), 0, 0 */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)1408);   /* lfd f25,1408(r1) */
    ppc_psq_load_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)1400, false, 0u, false, 0x8004BF48u);   /* psq_l f24, 1400(r1), 0, 0 */
    cpu->fpr[24] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)1392);   /* lfd f24,1392(r1) */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)1388);   /* lwz r31,1388(r1) */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)1384);   /* lwz r30,1384(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 1520u;   /* addi r1,r1,1520 */
    return cpu->lr;   /* blr */
}
