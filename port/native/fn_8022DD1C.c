/* Port of fn_8022DD1C (0x8022DD1C, game_res_model.c) - 44 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 38 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x8022DD1C  tls_native_fn_8022DD1C  pc  none  0x80695E78  0x8022DE08
// PORT-ROW: 0x8022E0CC  tls_native_fn_8022E0CC  pc  none  0x805F89F0  0x8022E0DC
// PORT-ROW: 0x8022E12C  tls_native_fn_8022E12C  pc  none  0x805F89F0  0x8022E13C
// PORT-ROW: 0x8022E18C  tls_native_fn_8022E18C  pc  none  0x805F89F0  0x8022E19C
// PORT-ROW: 0x8022E264  tls_native_fn_8022E264  pc  none  0x805F89F0  0x8022E274
// PORT-ROW: 0x8022E2C4  tls_native_fn_8022E2C4  pc  none  0x805F89F0  0x8022E2D4
// PORT-ROW: 0x8022E324  tls_native_fn_8022E324  pc  none  0x805F89F0  0x8022E334
// PORT-ROW: 0x8022E3F4  tls_native_fn_8022E3F4  pc  none  0x805F89F0  0x8022E404
// PORT-ROW: 0x8022E454  tls_native_fn_8022E454  pc  none  0x805F89F0  0x8022E464
// PORT-ROW: 0x8022E4B4  tls_native_fn_8022E4B4  pc  none  0x805F89F0  0x8022E4C4
// PORT-ROW: 0x8022E590  tls_native_fn_8022E590  pc  none  0x805F8E70  0x8022E5AC
// PORT-ROW: 0x8022E5AC  tls_native_fn_8022E5AC  pc  none  0x805F9750  0x8022E674
// PORT-ROW: 0x8022E730  tls_native_fn_8022E730  pc  none  0x805F89F0  0x8022E740
// PORT-ROW: 0x8022E790  tls_native_fn_8022E790  pc  none  0x805F89F0  0x8022E7A0
// PORT-ROW: 0x8022E7F0  tls_native_fn_8022E7F0  pc  none  0x805F89F0  0x8022E800
// PORT-ROW: 0x8022E800  tls_native_fn_8022E800  pc  none  0x805F89F0  0x8022E844
// PORT-ROW: 0x8022E860  tls_native_fn_8022E860  pc  none  0x805F89F0  0x8022E870
// PORT-ROW: 0x8022E870  tls_native_fn_8022E870  pc  none  0x805F89F0  0x8022E880
// PORT-ROW: 0x8022E950  tls_native_fn_8022E950  pc  none  0x805F89F0  0x8022E960
// PORT-ROW: 0x8022E9B0  tls_native_fn_8022E9B0  pc  none  0x805F89F0  0x8022E9C0
// PORT-ROW: 0x8022EA10  tls_native_fn_8022EA10  pc  none  0x805F89F0  0x8022EA20
// PORT-ROW: 0x8022EAE4  tls_native_fn_8022EAE4  pc  none  0x805F9940  0x8022EB08
// PORT-ROW: 0x8022EB08  tls_native_fn_8022EB08  pc  none  0x805F9940  0x8022EB2C
// PORT-ROW: 0x8022EB98  tls_native_fn_8022EB98  pc  none  0x805F89F0  0x8022EBA8
// PORT-ROW: 0x8022EC58  tls_native_fn_8022EC58  pc  none  0x805F89F0  0x8022EC68
// PORT-ROW: 0x8022ECB8  tls_native_fn_8022ECB8  pc  none  0x805F89F0  0x8022ECC8
// PORT-ROW: 0x8022ED18  tls_native_fn_8022ED18  pc  none  0x805F89F0  0x8022ED28
// PORT-ROW: 0x8022ED28  tls_native_fn_8022ED28  pc  none  0x805F89F0  0x8022ED84
// PORT-ROW: 0x8022EE40  tls_native_fn_8022EE40  pc  none  0x805F9940  0x8022EE64
// PORT-ROW: 0x8022EE64  tls_native_fn_8022EE64  pc  none  0x805F9940  0x8022EE88
// PORT-ROW: 0x8022EEF4  tls_native_fn_8022EEF4  pc  none  0x805F89F0  0x8022EF04
// PORT-ROW: 0x8022EF70  tls_native_fn_8022EF70  pc  none  0x805F89F0  0x8022EF80
// PORT-ROW: 0x8022F010  tls_native_fn_8022F010  pc  none  0x805F89F0  0x8022F020
// PORT-ROW: 0x8022F020  tls_native_fn_8022F020  pc  none  0x80236FFC  0x8022F08C
// PORT-ROW: 0x8022F168  tls_native_fn_8022F168  pc  none  0x805F9940  0x8022F18C
// PORT-ROW: 0x8022F18C  tls_native_fn_8022F18C  pc  none  0x805F9940  0x8022F1B0
// PORT-ROW: 0x8022F6E4  tls_native_fn_8022F6E4  pc  none  0x805F93C0  0x8022F6F4
// PORT-ROW: 0x8022F750  tls_native_fn_8022F750  pc  none  0x805F9920  0x8022F768
// PORT-ROW: 0x8022F974  tls_native_fn_8022F974  pc  none  0x805F93C0  0x8022F984
// PORT-ROW: 0x8022F984  tls_native_fn_8022F984  pc  none  0x805F93C0  0x8022F994
// PORT-ROW: 0x8022F994  tls_native_fn_8022F994  pc  none  0x805F93C0  0x8022F9A4
// PORT-ROW: 0x8022F9A4  tls_native_fn_8022F9A4  pc  none  0x80236B84  0x8022F9D4
// PORT-ROW: 0x8022F9D4  tls_native_fn_8022F9D4  pc  none  0x80695EC4  0x8022FAB4
// PORT-ROW: 0x8022FAB4  tls_native_fn_8022FAB4  pc  none  ret:3924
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

u32 tls_native_fn_8022DD1C(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-3920; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -3920(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)3924, cpu->gpr[0]);   /* stw r0,3924(r1) */
    cpu->gpr[0] = 3912u;   /* li r0,3912 */
    cpu->gpr[11] = cpu->gpr[1] + 3632u;   /* addi r11,r1,3632 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3904, cpu->fpr[31]);   /* stfd f31,3904(r1) */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD34u);   /* psq_stx f31, r1, r0, 0, 0 */
    cpu->gpr[0] = 3896u;   /* li r0,3896 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3888, cpu->fpr[30]);   /* stfd f30,3888(r1) */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD40u);   /* psq_stx f30, r1, r0, 0, 0 */
    cpu->gpr[0] = 3880u;   /* li r0,3880 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3872, cpu->fpr[29]);   /* stfd f29,3872(r1) */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD4Cu);   /* psq_stx f29, r1, r0, 0, 0 */
    cpu->gpr[0] = 3864u;   /* li r0,3864 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3856, cpu->fpr[28]);   /* stfd f28,3856(r1) */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD58u);   /* psq_stx f28, r1, r0, 0, 0 */
    cpu->gpr[0] = 3848u;   /* li r0,3848 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3840, cpu->fpr[27]);   /* stfd f27,3840(r1) */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD64u);   /* psq_stx f27, r1, r0, 0, 0 */
    cpu->gpr[0] = 3832u;   /* li r0,3832 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3824, cpu->fpr[26]);   /* stfd f26,3824(r1) */
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD70u);   /* psq_stx f26, r1, r0, 0, 0 */
    cpu->gpr[0] = 3816u;   /* li r0,3816 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3808, cpu->fpr[25]);   /* stfd f25,3808(r1) */
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD7Cu);   /* psq_stx f25, r1, r0, 0, 0 */
    cpu->gpr[0] = 3800u;   /* li r0,3800 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3792, cpu->fpr[24]);   /* stfd f24,3792(r1) */
    ppc_psq_store_inline(cpu, 24u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD88u);   /* psq_stx f24, r1, r0, 0, 0 */
    cpu->gpr[0] = 3784u;   /* li r0,3784 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3776, cpu->fpr[23]);   /* stfd f23,3776(r1) */
    ppc_psq_store_inline(cpu, 23u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DD94u);   /* psq_stx f23, r1, r0, 0, 0 */
    cpu->gpr[0] = 3768u;   /* li r0,3768 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3760, cpu->fpr[22]);   /* stfd f22,3760(r1) */
    ppc_psq_store_inline(cpu, 22u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DDA0u);   /* psq_stx f22, r1, r0, 0, 0 */
    cpu->gpr[0] = 3752u;   /* li r0,3752 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3744, cpu->fpr[21]);   /* stfd f21,3744(r1) */
    ppc_psq_store_inline(cpu, 21u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DDACu);   /* psq_stx f21, r1, r0, 0, 0 */
    cpu->gpr[0] = 3736u;   /* li r0,3736 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3728, cpu->fpr[20]);   /* stfd f20,3728(r1) */
    ppc_psq_store_inline(cpu, 20u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DDB8u);   /* psq_stx f20, r1, r0, 0, 0 */
    cpu->gpr[0] = 3720u;   /* li r0,3720 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3712, cpu->fpr[19]);   /* stfd f19,3712(r1) */
    ppc_psq_store_inline(cpu, 19u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DDC4u);   /* psq_stx f19, r1, r0, 0, 0 */
    cpu->gpr[0] = 3704u;   /* li r0,3704 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3696, cpu->fpr[18]);   /* stfd f18,3696(r1) */
    ppc_psq_store_inline(cpu, 18u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DDD0u);   /* psq_stx f18, r1, r0, 0, 0 */
    cpu->gpr[0] = 3688u;   /* li r0,3688 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3680, cpu->fpr[17]);   /* stfd f17,3680(r1) */
    ppc_psq_store_inline(cpu, 17u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DDDCu);   /* psq_stx f17, r1, r0, 0, 0 */
    cpu->gpr[0] = 3672u;   /* li r0,3672 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3664, cpu->fpr[16]);   /* stfd f16,3664(r1) */
    ppc_psq_store_inline(cpu, 16u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DDE8u);   /* psq_stx f16, r1, r0, 0, 0 */
    cpu->gpr[0] = 3656u;   /* li r0,3656 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3648, cpu->fpr[15]);   /* stfd f15,3648(r1) */
    ppc_psq_store_inline(cpu, 15u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DDF4u);   /* psq_stx f15, r1, r0, 0, 0 */
    cpu->gpr[0] = 3640u;   /* li r0,3640 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)3632, cpu->fpr[14]);   /* stfd f14,3632(r1) */
    ppc_psq_store_inline(cpu, 14u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022DE00u);   /* psq_stx f14, r1, r0, 0, 0 */
    cpu->lr = 0x8022DE08u;
    return 0x80695E78u;
}

u32 tls_native_fn_8022E0CC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
    cpu->gpr[4] = cpu->gpr[1] + 2552u;   /* addi r4,r1,2552 */
    cpu->gpr[5] = cpu->gpr[1] + 2504u;   /* addi r5,r1,2504 */
    cpu->lr = 0x8022E0DCu;
    return 0x805F89F0u;
}

u32 tls_native_fn_8022E12C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
    cpu->gpr[4] = cpu->gpr[1] + 2648u;   /* addi r4,r1,2648 */
    cpu->gpr[5] = cpu->gpr[1] + 2600u;   /* addi r5,r1,2600 */
    cpu->lr = 0x8022E13Cu;
    return 0x805F89F0u;
}

u32 tls_native_fn_8022E18C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
    cpu->gpr[4] = cpu->gpr[1] + 2744u;   /* addi r4,r1,2744 */
    cpu->gpr[5] = cpu->gpr[1] + 2696u;   /* addi r5,r1,2696 */
    cpu->lr = 0x8022E19Cu;
    return 0x805F89F0u;
}

u32 tls_native_fn_8022E264(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
    cpu->gpr[4] = cpu->gpr[1] + 2264u;   /* addi r4,r1,2264 */
    cpu->gpr[5] = cpu->gpr[1] + 2216u;   /* addi r5,r1,2216 */
    cpu->lr = 0x8022E274u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8022E2C4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
    cpu->gpr[4] = cpu->gpr[1] + 2360u;   /* addi r4,r1,2360 */
    cpu->gpr[5] = cpu->gpr[1] + 2312u;   /* addi r5,r1,2312 */
    cpu->lr = 0x8022E2D4u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8022E324(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
    cpu->gpr[4] = cpu->gpr[1] + 2456u;   /* addi r4,r1,2456 */
    cpu->gpr[5] = cpu->gpr[1] + 2408u;   /* addi r5,r1,2408 */
    cpu->lr = 0x8022E334u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8022E3F4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
    cpu->gpr[4] = cpu->gpr[1] + 1976u;   /* addi r4,r1,1976 */
    cpu->gpr[5] = cpu->gpr[1] + 1928u;   /* addi r5,r1,1928 */
    cpu->lr = 0x8022E404u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8022E454(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
    cpu->gpr[4] = cpu->gpr[1] + 2072u;   /* addi r4,r1,2072 */
    cpu->gpr[5] = cpu->gpr[1] + 2024u;   /* addi r5,r1,2024 */
    cpu->lr = 0x8022E464u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8022E4B4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
    cpu->gpr[4] = cpu->gpr[1] + 2168u;   /* addi r4,r1,2168 */
    cpu->gpr[5] = cpu->gpr[1] + 2120u;   /* addi r5,r1,2120 */
    cpu->lr = 0x8022E4C4u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8022E590(CPUState* cpu) {
    ppc_frsp(cpu, 0u, 1u);   /* frsp f0, f1 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)328, (f32)cpu->fpr[0]);   /* stfs f0,328(r1) */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)328);   /* lfs f0,328(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 1816u;   /* addi r3,r1,1816 */
    cpu->gpr[4] = 121u;   /* li r4,121 */
    cpu->fpr[1] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[0]) ^ 0x8000000000000000ull);   /* fneg f1, f0 */
    cpu->lr = 0x8022E5ACu;
    return 0x805F8E70u;
}

u32 tls_native_fn_8022E5AC(CPUState* cpu) {
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f7,-21712(r2) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 312u;   /* addi r4,r1,312 */
    cpu->fpr[21] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)1824);   /* lfs f21,1824(r1) */
    cpu->ps1[21] = cpu->fpr[21];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    cpu->fpr[20] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)1820);   /* lfs f20,1820(r1) */
    cpu->ps1[20] = cpu->fpr[20];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 1864u;   /* addi r3,r1,1864 */
    cpu->fpr[19] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)1816);   /* lfs f19,1816(r1) */
    cpu->ps1[19] = cpu->fpr[19];   /* lfs writes the paired-single half too */
    cpu->fpr[18] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)1840);   /* lfs f18,1840(r1) */
    cpu->ps1[18] = cpu->fpr[18];   /* lfs writes the paired-single half too */
    cpu->fpr[17] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)1836);   /* lfs f17,1836(r1) */
    cpu->ps1[17] = cpu->fpr[17];   /* lfs writes the paired-single half too */
    cpu->fpr[16] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)1832);   /* lfs f16,1832(r1) */
    cpu->ps1[16] = cpu->fpr[16];   /* lfs writes the paired-single half too */
    cpu->fpr[13] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)1856);   /* lfs f13,1856(r1) */
    cpu->ps1[13] = cpu->fpr[13];   /* lfs writes the paired-single half too */
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)1852);   /* lfs f12,1852(r1) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)1848);   /* lfs f11,1848(r1) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)1860);   /* lfs f10,1860(r1) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)1844);   /* lfs f9,1844(r1) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)1828);   /* lfs f8,1828(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21708);   /* lfs f0,-21708(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[18] + (u32)(s32)0, false, 0u, false, 0x8022E5F0u);   /* psq_l f1, 0(r18), 0, 0 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)588);   /* lfs f2,588(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)1912, (f32)cpu->fpr[7]);   /* stfs f7,1912(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)1916, (f32)cpu->fpr[7]);   /* stfs f7,1916(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)1920, (f32)cpu->fpr[7]);   /* stfs f7,1920(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)1924, (f32)cpu->fpr[0]);   /* stfs f0,1924(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)264, (f32)cpu->fpr[19]);   /* stfs f19,264(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)268, (f32)cpu->fpr[20]);   /* stfs f20,268(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)272, (f32)cpu->fpr[21]);   /* stfs f21,272(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)1864, (f32)cpu->fpr[19]);   /* stfs f19,1864(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)1868, (f32)cpu->fpr[20]);   /* stfs f20,1868(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)1872, (f32)cpu->fpr[21]);   /* stfs f21,1872(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)276, (f32)cpu->fpr[16]);   /* stfs f16,276(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)280, (f32)cpu->fpr[17]);   /* stfs f17,280(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)284, (f32)cpu->fpr[18]);   /* stfs f18,284(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)1880, (f32)cpu->fpr[16]);   /* stfs f16,1880(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)1884, (f32)cpu->fpr[17]);   /* stfs f17,1884(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)1888, (f32)cpu->fpr[18]);   /* stfs f18,1888(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)288, (f32)cpu->fpr[11]);   /* stfs f11,288(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)292, (f32)cpu->fpr[12]);   /* stfs f12,292(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)296, (f32)cpu->fpr[13]);   /* stfs f13,296(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)1896, (f32)cpu->fpr[11]);   /* stfs f11,1896(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)1900, (f32)cpu->fpr[12]);   /* stfs f12,1900(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)1904, (f32)cpu->fpr[13]);   /* stfs f13,1904(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)300, (f32)cpu->fpr[8]);   /* stfs f8,300(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)304, (f32)cpu->fpr[9]);   /* stfs f9,304(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)308, (f32)cpu->fpr[10]);   /* stfs f10,308(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)1876, (f32)cpu->fpr[8]);   /* stfs f8,1876(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)1892, (f32)cpu->fpr[9]);   /* stfs f9,1892(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)1908, (f32)cpu->fpr[10]);   /* stfs f10,1908(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x8022E668u);   /* psq_st f1, 0(r4), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)320, (f32)cpu->fpr[2]);   /* stfs f2,320(r1) */
    cpu->lr = 0x8022E674u;
    return 0x805F9750u;
}

u32 tls_native_fn_8022E730(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[19];   /* or r3, r19, r19 */
    cpu->gpr[4] = cpu->gpr[1] + 1576u;   /* addi r4,r1,1576 */
    cpu->gpr[5] = cpu->gpr[1] + 1528u;   /* addi r5,r1,1528 */
    cpu->lr = 0x8022E740u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8022E790(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[19];   /* or r3, r19, r19 */
    cpu->gpr[4] = cpu->gpr[1] + 1672u;   /* addi r4,r1,1672 */
    cpu->gpr[5] = cpu->gpr[1] + 1624u;   /* addi r5,r1,1624 */
    cpu->lr = 0x8022E7A0u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8022E7F0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[19];   /* or r3, r19, r19 */
    cpu->gpr[4] = cpu->gpr[1] + 1768u;   /* addi r4,r1,1768 */
    cpu->gpr[5] = cpu->gpr[1] + 1720u;   /* addi r5,r1,1720 */
    cpu->lr = 0x8022E800u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8022E800(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 1720u;   /* addi r3,r1,1720 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8022E804u);   /* psq_l f1, 0(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x8022E808u);   /* psq_l f2, 8(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x8022E80Cu);   /* psq_l f3, 16(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x8022E810u);   /* psq_l f4, 24(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x8022E814u);   /* psq_l f5, 32(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x8022E818u);   /* psq_l f6, 40(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[19] + (u32)(s32)0, false, 0u, false, 0x8022E81Cu);   /* psq_st f1, 0(r19), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[19] + (u32)(s32)8, false, 0u, false, 0x8022E820u);   /* psq_st f2, 8(r19), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[19] + (u32)(s32)16, false, 0u, false, 0x8022E824u);   /* psq_st f3, 16(r19), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[19] + (u32)(s32)24, false, 0u, false, 0x8022E828u);   /* psq_st f4, 24(r19), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[19] + (u32)(s32)32, false, 0u, false, 0x8022E82Cu);   /* psq_st f5, 32(r19), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[19] + (u32)(s32)40, false, 0u, false, 0x8022E830u);   /* psq_st f6, 40(r19), 0, 0 */
    cpu->gpr[4] = cpu->gpr[1] + 3368u;   /* addi r4,r1,3368 */
    cpu->gpr[3] = cpu->gpr[1] + 3320u;   /* addi r3,r1,3320 */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    cpu->lr = 0x8022E844u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8022E860(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[1] + 3368u;   /* addi r4,r1,3368 */
    cpu->gpr[3] = cpu->gpr[1] + 3272u;   /* addi r3,r1,3272 */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    cpu->lr = 0x8022E870u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8022E870(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[15] + 56u;   /* addi r3,r15,56 */
    cpu->gpr[4] = cpu->gpr[1] + 3368u;   /* addi r4,r1,3368 */
    cpu->gpr[5] = cpu->gpr[1] + 2984u;   /* addi r5,r1,2984 */
    cpu->lr = 0x8022E880u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8022E950(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
    cpu->gpr[4] = cpu->gpr[1] + 1432u;   /* addi r4,r1,1432 */
    cpu->gpr[5] = cpu->gpr[1] + 1480u;   /* addi r5,r1,1480 */
    cpu->lr = 0x8022E960u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8022E9B0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
    cpu->gpr[4] = cpu->gpr[1] + 1336u;   /* addi r4,r1,1336 */
    cpu->gpr[5] = cpu->gpr[1] + 1384u;   /* addi r5,r1,1384 */
    cpu->lr = 0x8022E9C0u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8022EA10(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
    cpu->gpr[4] = cpu->gpr[1] + 1240u;   /* addi r4,r1,1240 */
    cpu->gpr[5] = cpu->gpr[1] + 1288u;   /* addi r5,r1,1288 */
    cpu->lr = 0x8022EA20u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8022EAE4(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[15] + (u32)(s32)92);   /* lfs f0,92(r15) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[17] = cpu->fpr[1];   /* fmr f17, f1 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[15] + (u32)(s32)76);   /* lfs f7,76(r15) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 228u;   /* addi r3,r1,228 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[15] + (u32)(s32)60);   /* lfs f8,60(r15) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)228, (f32)cpu->fpr[8]);   /* stfs f8,228(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)232, (f32)cpu->fpr[7]);   /* stfs f7,232(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)236, (f32)cpu->fpr[0]);   /* stfs f0,236(r1) */
    cpu->lr = 0x8022EB08u;
    return 0x805F9940u;
}

u32 tls_native_fn_8022EB08(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[15] + (u32)(s32)88);   /* lfs f0,88(r15) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[16] = cpu->fpr[1];   /* fmr f16, f1 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[15] + (u32)(s32)72);   /* lfs f7,72(r15) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 216u;   /* addi r3,r1,216 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[15] + (u32)(s32)56);   /* lfs f8,56(r15) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)216, (f32)cpu->fpr[8]);   /* stfs f8,216(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)220, (f32)cpu->fpr[7]);   /* stfs f7,220(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)224, (f32)cpu->fpr[0]);   /* stfs f0,224(r1) */
    cpu->lr = 0x8022EB2Cu;
    return 0x805F9940u;
}

u32 tls_native_fn_8022EB98(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 3416u;   /* addi r3,r1,3416 */
    cpu->gpr[4] = cpu->gpr[1] + 1144u;   /* addi r4,r1,1144 */
    cpu->gpr[5] = cpu->gpr[1] + 1192u;   /* addi r5,r1,1192 */
    cpu->lr = 0x8022EBA8u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8022EC58(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
    cpu->gpr[4] = cpu->gpr[1] + 1048u;   /* addi r4,r1,1048 */
    cpu->gpr[5] = cpu->gpr[1] + 1096u;   /* addi r5,r1,1096 */
    cpu->lr = 0x8022EC68u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8022ECB8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
    cpu->gpr[4] = cpu->gpr[1] + 952u;   /* addi r4,r1,952 */
    cpu->gpr[5] = cpu->gpr[1] + 1000u;   /* addi r5,r1,1000 */
    cpu->lr = 0x8022ECC8u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8022ED18(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
    cpu->gpr[4] = cpu->gpr[1] + 856u;   /* addi r4,r1,856 */
    cpu->gpr[5] = cpu->gpr[1] + 904u;   /* addi r5,r1,904 */
    cpu->lr = 0x8022ED28u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8022ED28(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 904u;   /* addi r3,r1,904 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8022ED2Cu);   /* psq_l f1, 0(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x8022ED30u);   /* psq_l f2, 8(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x8022ED34u);   /* psq_l f3, 16(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x8022ED38u);   /* psq_l f4, 24(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x8022ED3Cu);   /* psq_l f5, 32(r3), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x8022ED40u);   /* psq_l f6, 40(r3), 0, 0 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[18] + (u32)(s32)0, false, 0u, false, 0x8022ED44u);   /* psq_st f1, 0(r18), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[18] + (u32)(s32)8, false, 0u, false, 0x8022ED48u);   /* psq_st f2, 8(r18), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[18] + (u32)(s32)16, false, 0u, false, 0x8022ED4Cu);   /* psq_st f3, 16(r18), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[18] + (u32)(s32)24, false, 0u, false, 0x8022ED50u);   /* psq_st f4, 24(r18), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[18] + (u32)(s32)32, false, 0u, false, 0x8022ED54u);   /* psq_st f5, 32(r18), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[18] + (u32)(s32)40, false, 0u, false, 0x8022ED58u);   /* psq_st f6, 40(r18), 0, 0 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)640);   /* lfs f7,640(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[15] + 56u;   /* addi r3,r15,56 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)632);   /* lfs f8,632(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 3224u;   /* addi r4,r1,3224 */
    cpu->fpr[0] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[7]) ^ 0x8000000000000000ull);   /* fneg f0, f7 */
    cpu->gpr[5] = cpu->gpr[1] + 2888u;   /* addi r5,r1,2888 */
    ppc_fadds(cpu, 7u, 8u, 7u);   /* fadds f7, f8, f7 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)640, (f32)cpu->fpr[0]);   /* stfs f0,640(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)632, (f32)cpu->fpr[7]);   /* stfs f7,632(r1) */
    cpu->lr = 0x8022ED84u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8022EE40(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[15] + (u32)(s32)92);   /* lfs f0,92(r15) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[17] = cpu->fpr[1];   /* fmr f17, f1 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[15] + (u32)(s32)76);   /* lfs f7,76(r15) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 168u;   /* addi r3,r1,168 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[15] + (u32)(s32)60);   /* lfs f8,60(r15) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)168, (f32)cpu->fpr[8]);   /* stfs f8,168(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)172, (f32)cpu->fpr[7]);   /* stfs f7,172(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)176, (f32)cpu->fpr[0]);   /* stfs f0,176(r1) */
    cpu->lr = 0x8022EE64u;
    return 0x805F9940u;
}

u32 tls_native_fn_8022EE64(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[15] + (u32)(s32)88);   /* lfs f0,88(r15) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[16] = cpu->fpr[1];   /* fmr f16, f1 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[15] + (u32)(s32)72);   /* lfs f7,72(r15) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 156u;   /* addi r3,r1,156 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[15] + (u32)(s32)56);   /* lfs f8,56(r15) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)156, (f32)cpu->fpr[8]);   /* stfs f8,156(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)160, (f32)cpu->fpr[7]);   /* stfs f7,160(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)164, (f32)cpu->fpr[0]);   /* stfs f0,164(r1) */
    cpu->lr = 0x8022EE88u;
    return 0x805F9940u;
}

u32 tls_native_fn_8022EEF4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 3416u;   /* addi r3,r1,3416 */
    cpu->gpr[4] = cpu->gpr[1] + 760u;   /* addi r4,r1,760 */
    cpu->gpr[5] = cpu->gpr[1] + 808u;   /* addi r5,r1,808 */
    cpu->lr = 0x8022EF04u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8022EF70(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 3416u;   /* addi r3,r1,3416 */
    cpu->gpr[4] = cpu->gpr[1] + 3176u;   /* addi r4,r1,3176 */
    cpu->gpr[5] = cpu->gpr[1] + 2840u;   /* addi r5,r1,2840 */
    cpu->lr = 0x8022EF80u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8022F010(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 3416u;   /* addi r3,r1,3416 */
    cpu->gpr[4] = cpu->gpr[1] + 712u;   /* addi r4,r1,712 */
    cpu->gpr[5] = cpu->gpr[1] + 664u;   /* addi r5,r1,664 */
    cpu->lr = 0x8022F020u;
    return 0x805F89F0u;
}

u32 tls_native_fn_8022F020(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[1] + 664u;   /* addi r4,r1,664 */
    cpu->gpr[3] = cpu->gpr[1] + 3416u;   /* addi r3,r1,3416 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x8022F028u);   /* psq_l f2, 8(r4), 0, 0 */
    cpu->gpr[5] = cpu->gpr[1] + 616u;   /* addi r5,r1,616 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x8022F030u);   /* psq_l f4, 24(r4), 0, 0 */
    cpu->gpr[7] = cpu->gpr[15] + 220u;   /* addi r7,r15,220 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x8022F038u);   /* psq_l f6, 40(r4), 0, 0 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x8022F03Cu);   /* psq_l f1, 0(r4), 0, 0 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x8022F040u);   /* psq_l f3, 16(r4), 0, 0 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x8022F044u);   /* psq_l f5, 32(r4), 0, 0 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x8022F048u);   /* psq_st f2, 8(r3), 0, 0 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)604);   /* lfs f0,604(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x8022F050u);   /* psq_st f4, 24(r3), 0, 0 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)608);   /* lfs f7,608(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x8022F058u);   /* psq_st f6, 40(r3), 0, 0 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)612);   /* lfs f8,612(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8022F060u);   /* psq_st f1, 0(r3), 0, 0 */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r8,16(r1) */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x8022F068u);   /* psq_st f3, 16(r3), 0, 0 */
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r9,20(r1) */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x8022F070u);   /* psq_st f5, 32(r3), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)3428, (f32)cpu->fpr[0]);   /* stfs f0,3428(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)3444, (f32)cpu->fpr[7]);   /* stfs f7,3444(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)3460, (f32)cpu->fpr[8]);   /* stfs f8,3460(r1) */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)8);   /* lwz r4,8(r15) */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)16);   /* lwz r6,16(r15) */
    cpu->lr = 0x8022F08Cu;
    return 0x80236FFCu;
}

u32 tls_native_fn_8022F168(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[15] + (u32)(s32)92);   /* lfs f0,92(r15) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[15] = cpu->fpr[1];   /* fmr f15, f1 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[15] + (u32)(s32)76);   /* lfs f7,76(r15) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 120u;   /* addi r3,r1,120 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[15] + (u32)(s32)60);   /* lfs f8,60(r15) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)120, (f32)cpu->fpr[8]);   /* stfs f8,120(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)124, (f32)cpu->fpr[7]);   /* stfs f7,124(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)128, (f32)cpu->fpr[0]);   /* stfs f0,128(r1) */
    cpu->lr = 0x8022F18Cu;
    return 0x805F9940u;
}

u32 tls_native_fn_8022F18C(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[15] + (u32)(s32)88);   /* lfs f0,88(r15) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[14] = cpu->fpr[1];   /* fmr f14, f1 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[15] + (u32)(s32)72);   /* lfs f7,72(r15) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 108u;   /* addi r3,r1,108 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[15] + (u32)(s32)56);   /* lfs f8,56(r15) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)108, (f32)cpu->fpr[8]);   /* stfs f8,108(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)112, (f32)cpu->fpr[7]);   /* stfs f7,112(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)116, (f32)cpu->fpr[0]);   /* stfs f0,116(r1) */
    cpu->lr = 0x8022F1B0u;
    return 0x805F9940u;
}

u32 tls_native_fn_8022F6E4(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[1] + 544u;   /* addi r4,r1,544 */
    cpu->gpr[3] = cpu->gpr[1] + 2792u;   /* addi r3,r1,2792 */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    cpu->lr = 0x8022F6F4u;
    return 0x805F93C0u;
}

u32 tls_native_fn_8022F750(CPUState* cpu) {
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[23] + (u32)(s32)0, false, 0u, false, 0x8022F750u);   /* psq_l f1, 0(r23), 0, 0 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)344);   /* lfs f2,344(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)0, false, 0u, false, 0x8022F758u);   /* psq_st f1, 0(r26), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)552, (f32)cpu->fpr[2]);   /* stfs f2,552(r1) */
    cpu->gpr[3] = cpu->gpr[1] + 544u;   /* addi r3,r1,544 */
    cpu->lr = 0x8022F768u;
    return 0x805F9920u;
}

u32 tls_native_fn_8022F974(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[16] + 20u;   /* addi r4,r16,20 */
    cpu->gpr[3] = cpu->gpr[1] + 3416u;   /* addi r3,r1,3416 */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    cpu->lr = 0x8022F984u;
    return 0x805F93C0u;
}

u32 tls_native_fn_8022F984(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[16] + 40u;   /* addi r4,r16,40 */
    cpu->gpr[3] = cpu->gpr[1] + 3416u;   /* addi r3,r1,3416 */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    cpu->lr = 0x8022F994u;
    return 0x805F93C0u;
}

u32 tls_native_fn_8022F994(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[16] + 60u;   /* addi r4,r16,60 */
    cpu->gpr[3] = cpu->gpr[1] + 3416u;   /* addi r3,r1,3416 */
    cpu->gpr[5] = cpu->gpr[4];   /* or r5, r4, r4 */
    cpu->lr = 0x8022F9A4u;
    return 0x805F93C0u;
}

u32 tls_native_fn_8022F9A4(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
    cpu->gpr[4] = cpu->gpr[16];   /* or r4, r16, r16 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
    cpu->gpr[9] = cpu->gpr[17];   /* or r9, r17, r17 */
    cpu->gpr[10] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r10,16(r1) */
    cpu->gpr[7] = cpu->gpr[1] + 616u;   /* addi r7,r1,616 */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)8);   /* lwz r5,8(r15) */
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)12);   /* lwz r6,12(r15) */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)16);   /* lwz r8,16(r15) */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[21] + (u32)(s32)104);   /* lfs f1,104(r21) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->lr = 0x8022F9D4u;
    return 0x80236B84u;
}

u32 tls_native_fn_8022F9D4(CPUState* cpu) {
    cpu->gpr[0] = 3912u;   /* li r0,3912 */
    cpu->gpr[11] = cpu->gpr[1] + 3632u;   /* addi r11,r1,3632 */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022F9DCu);   /* psq_lx f31, r1, r0, 0, 0 */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)3904);   /* lfd f31,3904(r1) */
    cpu->gpr[0] = 3896u;   /* li r0,3896 */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022F9E8u);   /* psq_lx f30, r1, r0, 0, 0 */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)3888);   /* lfd f30,3888(r1) */
    cpu->gpr[0] = 3880u;   /* li r0,3880 */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022F9F4u);   /* psq_lx f29, r1, r0, 0, 0 */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)3872);   /* lfd f29,3872(r1) */
    cpu->gpr[0] = 3864u;   /* li r0,3864 */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022FA00u);   /* psq_lx f28, r1, r0, 0, 0 */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)3856);   /* lfd f28,3856(r1) */
    cpu->gpr[0] = 3848u;   /* li r0,3848 */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022FA0Cu);   /* psq_lx f27, r1, r0, 0, 0 */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)3840);   /* lfd f27,3840(r1) */
    cpu->gpr[0] = 3832u;   /* li r0,3832 */
    ppc_psq_load_inline(cpu, 26u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022FA18u);   /* psq_lx f26, r1, r0, 0, 0 */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)3824);   /* lfd f26,3824(r1) */
    cpu->gpr[0] = 3816u;   /* li r0,3816 */
    ppc_psq_load_inline(cpu, 25u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022FA24u);   /* psq_lx f25, r1, r0, 0, 0 */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)3808);   /* lfd f25,3808(r1) */
    cpu->gpr[0] = 3800u;   /* li r0,3800 */
    ppc_psq_load_inline(cpu, 24u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022FA30u);   /* psq_lx f24, r1, r0, 0, 0 */
    cpu->fpr[24] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)3792);   /* lfd f24,3792(r1) */
    cpu->gpr[0] = 3784u;   /* li r0,3784 */
    ppc_psq_load_inline(cpu, 23u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022FA3Cu);   /* psq_lx f23, r1, r0, 0, 0 */
    cpu->fpr[23] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)3776);   /* lfd f23,3776(r1) */
    cpu->gpr[0] = 3768u;   /* li r0,3768 */
    ppc_psq_load_inline(cpu, 22u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022FA48u);   /* psq_lx f22, r1, r0, 0, 0 */
    cpu->fpr[22] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)3760);   /* lfd f22,3760(r1) */
    cpu->gpr[0] = 3752u;   /* li r0,3752 */
    ppc_psq_load_inline(cpu, 21u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022FA54u);   /* psq_lx f21, r1, r0, 0, 0 */
    cpu->fpr[21] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)3744);   /* lfd f21,3744(r1) */
    cpu->gpr[0] = 3736u;   /* li r0,3736 */
    ppc_psq_load_inline(cpu, 20u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022FA60u);   /* psq_lx f20, r1, r0, 0, 0 */
    cpu->fpr[20] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)3728);   /* lfd f20,3728(r1) */
    cpu->gpr[0] = 3720u;   /* li r0,3720 */
    ppc_psq_load_inline(cpu, 19u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022FA6Cu);   /* psq_lx f19, r1, r0, 0, 0 */
    cpu->fpr[19] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)3712);   /* lfd f19,3712(r1) */
    cpu->gpr[0] = 3704u;   /* li r0,3704 */
    ppc_psq_load_inline(cpu, 18u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022FA78u);   /* psq_lx f18, r1, r0, 0, 0 */
    cpu->fpr[18] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)3696);   /* lfd f18,3696(r1) */
    cpu->gpr[0] = 3688u;   /* li r0,3688 */
    ppc_psq_load_inline(cpu, 17u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022FA84u);   /* psq_lx f17, r1, r0, 0, 0 */
    cpu->fpr[17] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)3680);   /* lfd f17,3680(r1) */
    cpu->gpr[0] = 3672u;   /* li r0,3672 */
    ppc_psq_load_inline(cpu, 16u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022FA90u);   /* psq_lx f16, r1, r0, 0, 0 */
    cpu->fpr[16] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)3664);   /* lfd f16,3664(r1) */
    cpu->gpr[0] = 3656u;   /* li r0,3656 */
    ppc_psq_load_inline(cpu, 15u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022FA9Cu);   /* psq_lx f15, r1, r0, 0, 0 */
    cpu->fpr[15] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)3648);   /* lfd f15,3648(r1) */
    cpu->gpr[0] = 3640u;   /* li r0,3640 */
    ppc_psq_load_inline(cpu, 14u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x8022FAA8u);   /* psq_lx f14, r1, r0, 0, 0 */
    cpu->fpr[14] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)3632);   /* lfd f14,3632(r1) */
    cpu->lr = 0x8022FAB4u;
    return 0x80695EC4u;
}

u32 tls_native_fn_8022FAB4(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)3924);   /* lwz r0,3924(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 3920u;   /* addi r1,r1,3920 */
    return cpu->lr;   /* blr */
}
