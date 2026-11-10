/* Port of fn_8004F5B8 (0x8004F5B8, game_item.c) - 33 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8004F5B8  tls_native_fn_8004F5B8  pc  none  0x80695EAC  0x8004F604
// PORT-ROW: 0x8004F604  tls_native_fn_8004F604  pc  none  0x805F8CA0  0x8004F66C
// PORT-ROW: 0x8004F83C  tls_native_fn_8004F83C  pc  none  0x805F98D0  0x8004F860
// PORT-ROW: 0x8004F860  tls_native_fn_8004F860  pc  none  0x805F9990  0x8004F87C
// PORT-ROW: 0x8004F87C  tls_native_fn_8004F87C  pc  none  0x805F99B0  0x8004F8EC
// PORT-ROW: 0x8004F8EC  tls_native_fn_8004F8EC  pc  none  0x805F98D0  0x8004F910
// PORT-ROW: 0x8004F910  tls_native_fn_8004F910  pc  none  0x805F9990  0x8004F92C
// PORT-ROW: 0x8004F92C  tls_native_fn_8004F92C  pc  none  0x805F99B0  0x8004F99C
// PORT-ROW: 0x8004F99C  tls_native_fn_8004F99C  pc  none  0x805F98D0  0x8004F9C0
// PORT-ROW: 0x8004F9C0  tls_native_fn_8004F9C0  pc  none  0x805F9990  0x8004F9DC
// PORT-ROW: 0x8004F9DC  tls_native_fn_8004F9DC  pc  none  0x805F99B0  0x8004FA4C
// PORT-ROW: 0x8004FA4C  tls_native_fn_8004FA4C  pc  none  0x805F98D0  0x8004FA70
// PORT-ROW: 0x8004FA70  tls_native_fn_8004FA70  pc  none  0x805F9990  0x8004FA8C
// PORT-ROW: 0x8004FA8C  tls_native_fn_8004FA8C  pc  none  0x805F93C0  0x8004FAAC
// PORT-ROW: 0x8004FACC  tls_native_fn_8004FACC  pc  none  0x805F99B0  0x8004FB48
// PORT-ROW: 0x8004FB48  tls_native_fn_8004FB48  pc  none  0x805F98D0  0x8004FB6C
// PORT-ROW: 0x8004FB6C  tls_native_fn_8004FB6C  pc  none  0x805F9990  0x8004FB88
// PORT-ROW: 0x8004FB88  tls_native_fn_8004FB88  pc  none  0x805F99B0  0x8004FBF8
// PORT-ROW: 0x8004FBF8  tls_native_fn_8004FBF8  pc  none  0x805F98D0  0x8004FC1C
// PORT-ROW: 0x8004FC1C  tls_native_fn_8004FC1C  pc  none  0x805F9990  0x8004FC38
// PORT-ROW: 0x8004FC38  tls_native_fn_8004FC38  pc  none  0x805F99B0  0x8004FCAC
// PORT-ROW: 0x8004FCAC  tls_native_fn_8004FCAC  pc  none  0x805F98D0  0x8004FCD0
// PORT-ROW: 0x8004FCD0  tls_native_fn_8004FCD0  pc  none  0x805F9990  0x8004FCEC
// PORT-ROW: 0x8004FCEC  tls_native_fn_8004FCEC  pc  none  0x805F99B0  0x8004FD60
// PORT-ROW: 0x8004FD60  tls_native_fn_8004FD60  pc  none  0x805F98D0  0x8004FD84
// PORT-ROW: 0x8004FD84  tls_native_fn_8004FD84  pc  none  0x805F9990  0x8004FDA0
// PORT-ROW: 0x8004FDA0  tls_native_fn_8004FDA0  pc  none  0x805F99B0  0x8004FE10
// PORT-ROW: 0x8004FE10  tls_native_fn_8004FE10  pc  none  0x805F98D0  0x8004FE34
// PORT-ROW: 0x8004FE34  tls_native_fn_8004FE34  pc  none  0x805F9990  0x8004FE50
// PORT-ROW: 0x8004FE50  tls_native_fn_8004FE50  pc  none  0x805F99B0  0x8004FEC0
// PORT-ROW: 0x8004FEC0  tls_native_fn_8004FEC0  pc  none  0x805F98D0  0x8004FEE4
// PORT-ROW: 0x8004FEE4  tls_native_fn_8004FEE4  pc  none  0x805F9990  0x8004FF00
// PORT-ROW: 0x8004FF00  tls_native_fn_8004FF00  pc  none  0x80695EF8  0x8004FF48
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

u32 tls_native_fn_8004F5B8(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-832; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -832(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)836, cpu->gpr[0]);   /* stw r0,836(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 720u;   /* addi r11,r1,720 */
    ppc_fp_available_inline(cpu, 0x8004F5C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)816, cpu->fpr[31]);   /* stfd f31,816(r1) */
    ppc_fp_available_inline(cpu, 0x8004F5CC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)824, false, 0u, false, 0x8004F5CCu);   /* psq_st f31, 824(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8004F5D0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)800, cpu->fpr[30]);   /* stfd f30,800(r1) */
    ppc_fp_available_inline(cpu, 0x8004F5D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)808, false, 0u, false, 0x8004F5D4u);   /* psq_st f30, 808(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8004F5D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)784, cpu->fpr[29]);   /* stfd f29,784(r1) */
    ppc_fp_available_inline(cpu, 0x8004F5DC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)792, false, 0u, false, 0x8004F5DCu);   /* psq_st f29, 792(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8004F5E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)768, cpu->fpr[28]);   /* stfd f28,768(r1) */
    ppc_fp_available_inline(cpu, 0x8004F5E4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)776, false, 0u, false, 0x8004F5E4u);   /* psq_st f28, 776(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8004F5E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)752, cpu->fpr[27]);   /* stfd f27,752(r1) */
    ppc_fp_available_inline(cpu, 0x8004F5EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)760, false, 0u, false, 0x8004F5ECu);   /* psq_st f27, 760(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8004F5F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)736, cpu->fpr[26]);   /* stfd f26,736(r1) */
    ppc_fp_available_inline(cpu, 0x8004F5F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)744, false, 0u, false, 0x8004F5F4u);   /* psq_st f26, 744(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x8004F5F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)720, cpu->fpr[25]);   /* stfd f25,720(r1) */
    ppc_fp_available_inline(cpu, 0x8004F5FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)728, false, 0u, false, 0x8004F5FCu);   /* psq_st f25, 728(r1), 0, 0 */
    cpu->lr = 0x8004F604u;
    return 0x80695EACu;
}

u32 tls_native_fn_8004F604(CPUState* cpu) {
    cpu->fpr[28] = cpu->fpr[1];   /* fmr f28, f1 */
    cpu->gpr[6] = cpu->gpr[1] + 552u;   /* addi r6,r1,552 */
    cpu->fpr[29] = cpu->fpr[2];   /* fmr f29, f2 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x8004F610u);   /* psq_l f1, 0(r4), 0, 0 */
    cpu->fpr[30] = cpu->fpr[3];   /* fmr f30, f3 */
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x8004F618u);   /* psq_l f2, 8(r4), 0, 0 */
    cpu->fpr[31] = cpu->fpr[4];   /* fmr f31, f4 */
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x8004F620u);   /* psq_l f3, 16(r4), 0, 0 */
    cpu->fpr[25] = cpu->fpr[5];   /* fmr f25, f5 */
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x8004F628u);   /* psq_l f4, 24(r4), 0, 0 */
    cpu->fpr[26] = cpu->fpr[6];   /* fmr f26, f6 */
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x8004F630u);   /* psq_l f5, 32(r4), 0, 0 */
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x8004F634u);   /* psq_l f6, 40(r4), 0, 0 */
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
    cpu->gpr[28] = cpu->gpr[4];   /* or r28, r4, r4 */
    cpu->fpr[27] = cpu->fpr[7];   /* fmr f27, f7 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[6] + (u32)(s32)0, false, 0u, false, 0x8004F644u);   /* psq_st f1, 0(r6), 0, 0 */
    cpu->gpr[27] = cpu->gpr[5];   /* or r27, r5, r5 */
    cpu->gpr[3] = cpu->gpr[6];   /* or r3, r6, r6 */
    cpu->gpr[4] = cpu->gpr[6];   /* or r4, r6, r6 */
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[6] + (u32)(s32)8, false, 0u, false, 0x8004F654u);   /* psq_st f2, 8(r6), 0, 0 */
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[6] + (u32)(s32)16, false, 0u, false, 0x8004F658u);   /* psq_st f3, 16(r6), 0, 0 */
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[6] + (u32)(s32)24, false, 0u, false, 0x8004F65Cu);   /* psq_st f4, 24(r6), 0, 0 */
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[6] + (u32)(s32)32, false, 0u, false, 0x8004F660u);   /* psq_st f5, 32(r6), 0, 0 */
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[6] + (u32)(s32)40, false, 0u, false, 0x8004F664u);   /* psq_st f6, 40(r6), 0, 0 */
    cpu->lr = 0x8004F66Cu;
    return 0x805F8CA0u;
}

u32 tls_native_fn_8004F83C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 464u;   /* addi r3,r1,464 */
    cpu->gpr[28] = cpu->gpr[1] + 476u;   /* addi r28,r1,476 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8004F844u);   /* psq_l f1, 0(r3), 0, 0 */
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)472);   /* lfs f2,472(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x8004F854u);   /* psq_st f1, 0(r28), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)484, (f32)cpu->fpr[2]);   /* stfs f2,484(r1) */
    cpu->lr = 0x8004F860u;
    return 0x805F98D0u;
}

u32 tls_native_fn_8004F860(CPUState* cpu) {
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x8004F860u);   /* psq_l f1, 0(r28), 0, 0 */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)484);   /* lfs f2,484(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
    tls_stf32(cpu, cpu->gpr[30] + (u32)(s32)8, (f32)cpu->fpr[2]);   /* stfs f2,8(r30) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x8004F874u);   /* psq_st f1, 0(r30), 0, 0 */
    cpu->lr = 0x8004F87Cu;
    return 0x805F9990u;
}

u32 tls_native_fn_8004F87C(CPUState* cpu) {
    cpu->fpr[0] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[1]) ^ 0x8000000000000000ull);   /* fneg f0, f1 */
    cpu->gpr[28] = cpu->gpr[31] + 76u;   /* addi r28,r31,76 */
    cpu->gpr[3] = cpu->gpr[1] + 392u;   /* addi r3,r1,392 */
    cpu->gpr[4] = cpu->gpr[1] + 404u;   /* addi r4,r1,404 */
    tls_stf32(cpu, cpu->gpr[30] + (u32)(s32)12, (f32)cpu->fpr[0]);   /* stfs f0,12(r30) */
    cpu->gpr[5] = cpu->gpr[1] + 416u;   /* addi r5,r1,416 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)632);   /* lfs f7,632(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)544);   /* lfs f9,544(r1) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)620);   /* lfs f0,620(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 12u, 7u, 9u);   /* fsubs f12, f7, f9 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)628);   /* lfs f8,628(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 10u, 0u, 9u);   /* fsubs f10, f0, f9 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)540);   /* lfs f7,540(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)616);   /* lfs f0,616(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 11u, 8u, 7u);   /* fsubs f11, f8, f7 */
    ppc_fsubs(cpu, 9u, 0u, 7u);   /* fsubs f9, f0, f7 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)624);   /* lfs f8,624(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)536);   /* lfs f7,536(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)612);   /* lfs f0,612(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 8u, 8u, 7u);   /* fsubs f8, f8, f7 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)396, (f32)cpu->fpr[11]);   /* stfs f11,396(r1) */
    ppc_fsubs(cpu, 0u, 0u, 7u);   /* fsubs f0, f0, f7 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)392, (f32)cpu->fpr[8]);   /* stfs f8,392(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)400, (f32)cpu->fpr[12]);   /* stfs f12,400(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)404, (f32)cpu->fpr[0]);   /* stfs f0,404(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)408, (f32)cpu->fpr[9]);   /* stfs f9,408(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)412, (f32)cpu->fpr[10]);   /* stfs f10,412(r1) */
    cpu->lr = 0x8004F8ECu;
    return 0x805F99B0u;
}

u32 tls_native_fn_8004F8EC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 416u;   /* addi r3,r1,416 */
    cpu->gpr[30] = cpu->gpr[1] + 428u;   /* addi r30,r1,428 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8004F8F4u);   /* psq_l f1, 0(r3), 0, 0 */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)424);   /* lfs f2,424(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x8004F904u);   /* psq_st f1, 0(r30), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)436, (f32)cpu->fpr[2]);   /* stfs f2,436(r1) */
    cpu->lr = 0x8004F910u;
    return 0x805F98D0u;
}

u32 tls_native_fn_8004F910(CPUState* cpu) {
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x8004F910u);   /* psq_l f1, 0(r30), 0, 0 */
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)436);   /* lfs f2,436(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
    tls_stf32(cpu, cpu->gpr[28] + (u32)(s32)8, (f32)cpu->fpr[2]);   /* stfs f2,8(r28) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x8004F924u);   /* psq_st f1, 0(r28), 0, 0 */
    cpu->lr = 0x8004F92Cu;
    return 0x805F9990u;
}

u32 tls_native_fn_8004F92C(CPUState* cpu) {
    cpu->fpr[0] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[1]) ^ 0x8000000000000000ull);   /* fneg f0, f1 */
    cpu->gpr[30] = cpu->gpr[31] + 92u;   /* addi r30,r31,92 */
    cpu->gpr[3] = cpu->gpr[1] + 344u;   /* addi r3,r1,344 */
    cpu->gpr[4] = cpu->gpr[1] + 356u;   /* addi r4,r1,356 */
    tls_stf32(cpu, cpu->gpr[28] + (u32)(s32)12, (f32)cpu->fpr[0]);   /* stfs f0,12(r28) */
    cpu->gpr[5] = cpu->gpr[1] + 368u;   /* addi r5,r1,368 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)620);   /* lfs f7,620(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)544);   /* lfs f9,544(r1) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)608);   /* lfs f0,608(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 12u, 7u, 9u);   /* fsubs f12, f7, f9 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)616);   /* lfs f8,616(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 10u, 0u, 9u);   /* fsubs f10, f0, f9 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)540);   /* lfs f7,540(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)604);   /* lfs f0,604(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 11u, 8u, 7u);   /* fsubs f11, f8, f7 */
    ppc_fsubs(cpu, 9u, 0u, 7u);   /* fsubs f9, f0, f7 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)612);   /* lfs f8,612(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)536);   /* lfs f7,536(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)600);   /* lfs f0,600(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 8u, 8u, 7u);   /* fsubs f8, f8, f7 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)348, (f32)cpu->fpr[11]);   /* stfs f11,348(r1) */
    ppc_fsubs(cpu, 0u, 0u, 7u);   /* fsubs f0, f0, f7 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)344, (f32)cpu->fpr[8]);   /* stfs f8,344(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)352, (f32)cpu->fpr[12]);   /* stfs f12,352(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)356, (f32)cpu->fpr[0]);   /* stfs f0,356(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)360, (f32)cpu->fpr[9]);   /* stfs f9,360(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)364, (f32)cpu->fpr[10]);   /* stfs f10,364(r1) */
    cpu->lr = 0x8004F99Cu;
    return 0x805F99B0u;
}

u32 tls_native_fn_8004F99C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 368u;   /* addi r3,r1,368 */
    cpu->gpr[28] = cpu->gpr[1] + 380u;   /* addi r28,r1,380 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8004F9A4u);   /* psq_l f1, 0(r3), 0, 0 */
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)376);   /* lfs f2,376(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x8004F9B4u);   /* psq_st f1, 0(r28), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)388, (f32)cpu->fpr[2]);   /* stfs f2,388(r1) */
    cpu->lr = 0x8004F9C0u;
    return 0x805F98D0u;
}

u32 tls_native_fn_8004F9C0(CPUState* cpu) {
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x8004F9C0u);   /* psq_l f1, 0(r28), 0, 0 */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)388);   /* lfs f2,388(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
    tls_stf32(cpu, cpu->gpr[30] + (u32)(s32)8, (f32)cpu->fpr[2]);   /* stfs f2,8(r30) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x8004F9D4u);   /* psq_st f1, 0(r30), 0, 0 */
    cpu->lr = 0x8004F9DCu;
    return 0x805F9990u;
}

u32 tls_native_fn_8004F9DC(CPUState* cpu) {
    cpu->fpr[0] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[1]) ^ 0x8000000000000000ull);   /* fneg f0, f1 */
    cpu->gpr[28] = cpu->gpr[31] + 108u;   /* addi r28,r31,108 */
    cpu->gpr[3] = cpu->gpr[1] + 296u;   /* addi r3,r1,296 */
    cpu->gpr[4] = cpu->gpr[1] + 308u;   /* addi r4,r1,308 */
    tls_stf32(cpu, cpu->gpr[30] + (u32)(s32)12, (f32)cpu->fpr[0]);   /* stfs f0,12(r30) */
    cpu->gpr[5] = cpu->gpr[1] + 320u;   /* addi r5,r1,320 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)644);   /* lfs f7,644(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)544);   /* lfs f9,544(r1) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)632);   /* lfs f0,632(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 12u, 7u, 9u);   /* fsubs f12, f7, f9 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)640);   /* lfs f8,640(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 10u, 0u, 9u);   /* fsubs f10, f0, f9 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)540);   /* lfs f7,540(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)628);   /* lfs f0,628(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 11u, 8u, 7u);   /* fsubs f11, f8, f7 */
    ppc_fsubs(cpu, 9u, 0u, 7u);   /* fsubs f9, f0, f7 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)636);   /* lfs f8,636(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)536);   /* lfs f7,536(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)624);   /* lfs f0,624(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 8u, 8u, 7u);   /* fsubs f8, f8, f7 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)300, (f32)cpu->fpr[11]);   /* stfs f11,300(r1) */
    ppc_fsubs(cpu, 0u, 0u, 7u);   /* fsubs f0, f0, f7 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)296, (f32)cpu->fpr[8]);   /* stfs f8,296(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)304, (f32)cpu->fpr[12]);   /* stfs f12,304(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)308, (f32)cpu->fpr[0]);   /* stfs f0,308(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)312, (f32)cpu->fpr[9]);   /* stfs f9,312(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)316, (f32)cpu->fpr[10]);   /* stfs f10,316(r1) */
    cpu->lr = 0x8004FA4Cu;
    return 0x805F99B0u;
}

u32 tls_native_fn_8004FA4C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 320u;   /* addi r3,r1,320 */
    cpu->gpr[30] = cpu->gpr[1] + 332u;   /* addi r30,r1,332 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8004FA54u);   /* psq_l f1, 0(r3), 0, 0 */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)328);   /* lfs f2,328(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x8004FA64u);   /* psq_st f1, 0(r30), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)340, (f32)cpu->fpr[2]);   /* stfs f2,340(r1) */
    cpu->lr = 0x8004FA70u;
    return 0x805F98D0u;
}

u32 tls_native_fn_8004FA70(CPUState* cpu) {
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x8004FA70u);   /* psq_l f1, 0(r30), 0, 0 */
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)340);   /* lfs f2,340(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
    tls_stf32(cpu, cpu->gpr[28] + (u32)(s32)8, (f32)cpu->fpr[2]);   /* stfs f2,8(r28) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x8004FA84u);   /* psq_st f1, 0(r28), 0, 0 */
    cpu->lr = 0x8004FA8Cu;
    return 0x805F9990u;
}

u32 tls_native_fn_8004FA8C(CPUState* cpu) {
    cpu->fpr[0] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[1]) ^ 0x8000000000000000ull);   /* fneg f0, f1 */
    tls_stf32(cpu, cpu->gpr[28] + (u32)(s32)12, (f32)cpu->fpr[0]);   /* stfs f0,12(r28) */
    cpu->gpr[27] = cpu->gpr[1] + 600u;   /* addi r27,r1,600 */
    cpu->gpr[28] = 0u;   /* li r28,0 */
    cpu->gpr[4] = cpu->gpr[27];   /* or r4, r27, r27 */
    cpu->gpr[5] = cpu->gpr[27];   /* or r5, r27, r27 */
    cpu->gpr[3] = cpu->gpr[1] + 552u;   /* addi r3,r1,552 */
    cpu->lr = 0x8004FAACu;
    return 0x805F93C0u;
}

u32 tls_native_fn_8004FACC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31] + 124u;   /* addi r3,r31,124 */
    cpu->gpr[4] = cpu->gpr[1] + 600u;   /* addi r4,r1,600 */
    cpu->gpr[5] = 8u;   /* li r5,8 */
    tls_native_guest_call(cpu, 0x8004F45Cu);   /* in-block call 0x8004F45C */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)608);   /* lfs f7,608(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[29] = cpu->gpr[1] + 536u;   /* addi r29,r1,536 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)544);   /* lfs f8,544(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    cpu->gpr[28] = cpu->gpr[31] + 148u;   /* addi r28,r31,148 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)644);   /* lfs f0,644(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 248u;   /* addi r3,r1,248 */
    ppc_fsubs(cpu, 12u, 7u, 8u);   /* fsubs f12, f7, f8 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)604);   /* lfs f7,604(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 10u, 0u, 8u);   /* fsubs f10, f0, f8 */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)540);   /* lfs f9,540(r1) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)640);   /* lfs f0,640(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 260u;   /* addi r4,r1,260 */
    ppc_fsubs(cpu, 11u, 7u, 9u);   /* fsubs f11, f7, f9 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)600);   /* lfs f8,600(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 9u, 0u, 9u);   /* fsubs f9, f0, f9 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)536);   /* lfs f7,536(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)636);   /* lfs f0,636(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[1] + 272u;   /* addi r5,r1,272 */
    ppc_fsubs(cpu, 8u, 8u, 7u);   /* fsubs f8, f8, f7 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)252, (f32)cpu->fpr[11]);   /* stfs f11,252(r1) */
    ppc_fsubs(cpu, 0u, 0u, 7u);   /* fsubs f0, f0, f7 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)248, (f32)cpu->fpr[8]);   /* stfs f8,248(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)256, (f32)cpu->fpr[12]);   /* stfs f12,256(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)260, (f32)cpu->fpr[0]);   /* stfs f0,260(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)264, (f32)cpu->fpr[9]);   /* stfs f9,264(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)268, (f32)cpu->fpr[10]);   /* stfs f10,268(r1) */
    cpu->lr = 0x8004FB48u;
    return 0x805F99B0u;
}

u32 tls_native_fn_8004FB48(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 272u;   /* addi r3,r1,272 */
    cpu->gpr[30] = cpu->gpr[1] + 284u;   /* addi r30,r1,284 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8004FB50u);   /* psq_l f1, 0(r3), 0, 0 */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)280);   /* lfs f2,280(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x8004FB60u);   /* psq_st f1, 0(r30), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)292, (f32)cpu->fpr[2]);   /* stfs f2,292(r1) */
    cpu->lr = 0x8004FB6Cu;
    return 0x805F98D0u;
}

u32 tls_native_fn_8004FB6C(CPUState* cpu) {
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x8004FB6Cu);   /* psq_l f1, 0(r30), 0, 0 */
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)292);   /* lfs f2,292(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
    tls_stf32(cpu, cpu->gpr[28] + (u32)(s32)8, (f32)cpu->fpr[2]);   /* stfs f2,8(r28) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x8004FB80u);   /* psq_st f1, 0(r28), 0, 0 */
    cpu->lr = 0x8004FB88u;
    return 0x805F9990u;
}

u32 tls_native_fn_8004FB88(CPUState* cpu) {
    cpu->fpr[0] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[1]) ^ 0x8000000000000000ull);   /* fneg f0, f1 */
    cpu->gpr[30] = cpu->gpr[31] + 164u;   /* addi r30,r31,164 */
    cpu->gpr[3] = cpu->gpr[1] + 200u;   /* addi r3,r1,200 */
    cpu->gpr[4] = cpu->gpr[1] + 212u;   /* addi r4,r1,212 */
    tls_stf32(cpu, cpu->gpr[28] + (u32)(s32)12, (f32)cpu->fpr[0]);   /* stfs f0,12(r28) */
    cpu->gpr[5] = cpu->gpr[1] + 224u;   /* addi r5,r1,224 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)632);   /* lfs f7,632(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)544);   /* lfs f9,544(r1) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)620);   /* lfs f0,620(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 12u, 7u, 9u);   /* fsubs f12, f7, f9 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)628);   /* lfs f8,628(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 10u, 0u, 9u);   /* fsubs f10, f0, f9 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)540);   /* lfs f7,540(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)616);   /* lfs f0,616(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 11u, 8u, 7u);   /* fsubs f11, f8, f7 */
    ppc_fsubs(cpu, 9u, 0u, 7u);   /* fsubs f9, f0, f7 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)624);   /* lfs f8,624(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)536);   /* lfs f7,536(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)612);   /* lfs f0,612(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 8u, 8u, 7u);   /* fsubs f8, f8, f7 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)204, (f32)cpu->fpr[11]);   /* stfs f11,204(r1) */
    ppc_fsubs(cpu, 0u, 0u, 7u);   /* fsubs f0, f0, f7 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)200, (f32)cpu->fpr[8]);   /* stfs f8,200(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)208, (f32)cpu->fpr[12]);   /* stfs f12,208(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)212, (f32)cpu->fpr[0]);   /* stfs f0,212(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)216, (f32)cpu->fpr[9]);   /* stfs f9,216(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)220, (f32)cpu->fpr[10]);   /* stfs f10,220(r1) */
    cpu->lr = 0x8004FBF8u;
    return 0x805F99B0u;
}

u32 tls_native_fn_8004FBF8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 224u;   /* addi r3,r1,224 */
    cpu->gpr[28] = cpu->gpr[1] + 236u;   /* addi r28,r1,236 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8004FC00u);   /* psq_l f1, 0(r3), 0, 0 */
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)232);   /* lfs f2,232(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x8004FC10u);   /* psq_st f1, 0(r28), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)244, (f32)cpu->fpr[2]);   /* stfs f2,244(r1) */
    cpu->lr = 0x8004FC1Cu;
    return 0x805F98D0u;
}

u32 tls_native_fn_8004FC1C(CPUState* cpu) {
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x8004FC1Cu);   /* psq_l f1, 0(r28), 0, 0 */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)244);   /* lfs f2,244(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
    tls_stf32(cpu, cpu->gpr[30] + (u32)(s32)8, (f32)cpu->fpr[2]);   /* stfs f2,8(r30) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x8004FC30u);   /* psq_st f1, 0(r30), 0, 0 */
    cpu->lr = 0x8004FC38u;
    return 0x805F9990u;
}

u32 tls_native_fn_8004FC38(CPUState* cpu) {
    cpu->fpr[0] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[1]) ^ 0x8000000000000000ull);   /* fneg f0, f1 */
    cpu->gpr[27] = cpu->gpr[1] + 600u;   /* addi r27,r1,600 */
    cpu->gpr[28] = cpu->gpr[31] + 180u;   /* addi r28,r31,180 */
    cpu->gpr[3] = cpu->gpr[1] + 152u;   /* addi r3,r1,152 */
    tls_stf32(cpu, cpu->gpr[30] + (u32)(s32)12, (f32)cpu->fpr[0]);   /* stfs f0,12(r30) */
    cpu->gpr[4] = cpu->gpr[1] + 164u;   /* addi r4,r1,164 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)632);   /* lfs f7,632(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[1] + 176u;   /* addi r5,r1,176 */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)608);   /* lfs f9,608(r1) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)620);   /* lfs f0,620(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 12u, 7u, 9u);   /* fsubs f12, f7, f9 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)628);   /* lfs f8,628(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 10u, 0u, 9u);   /* fsubs f10, f0, f9 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)604);   /* lfs f7,604(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)616);   /* lfs f0,616(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 11u, 8u, 7u);   /* fsubs f11, f8, f7 */
    ppc_fsubs(cpu, 9u, 0u, 7u);   /* fsubs f9, f0, f7 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)624);   /* lfs f8,624(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)600);   /* lfs f7,600(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)612);   /* lfs f0,612(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 8u, 8u, 7u);   /* fsubs f8, f8, f7 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)156, (f32)cpu->fpr[11]);   /* stfs f11,156(r1) */
    ppc_fsubs(cpu, 0u, 0u, 7u);   /* fsubs f0, f0, f7 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)152, (f32)cpu->fpr[8]);   /* stfs f8,152(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)160, (f32)cpu->fpr[12]);   /* stfs f12,160(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)164, (f32)cpu->fpr[0]);   /* stfs f0,164(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)168, (f32)cpu->fpr[9]);   /* stfs f9,168(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)172, (f32)cpu->fpr[10]);   /* stfs f10,172(r1) */
    cpu->lr = 0x8004FCACu;
    return 0x805F99B0u;
}

u32 tls_native_fn_8004FCAC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 176u;   /* addi r3,r1,176 */
    cpu->gpr[30] = cpu->gpr[1] + 188u;   /* addi r30,r1,188 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8004FCB4u);   /* psq_l f1, 0(r3), 0, 0 */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)184);   /* lfs f2,184(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x8004FCC4u);   /* psq_st f1, 0(r30), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)196, (f32)cpu->fpr[2]);   /* stfs f2,196(r1) */
    cpu->lr = 0x8004FCD0u;
    return 0x805F98D0u;
}

u32 tls_native_fn_8004FCD0(CPUState* cpu) {
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)0, false, 0u, false, 0x8004FCD0u);   /* psq_l f1, 0(r30), 0, 0 */
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)196);   /* lfs f2,196(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[27];   /* or r4, r27, r27 */
    tls_stf32(cpu, cpu->gpr[28] + (u32)(s32)8, (f32)cpu->fpr[2]);   /* stfs f2,8(r28) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x8004FCE4u);   /* psq_st f1, 0(r28), 0, 0 */
    cpu->lr = 0x8004FCECu;
    return 0x805F9990u;
}

u32 tls_native_fn_8004FCEC(CPUState* cpu) {
    cpu->fpr[0] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[1]) ^ 0x8000000000000000ull);   /* fneg f0, f1 */
    cpu->gpr[30] = cpu->gpr[1] + 648u;   /* addi r30,r1,648 */
    cpu->gpr[27] = cpu->gpr[31] + 196u;   /* addi r27,r31,196 */
    cpu->gpr[3] = cpu->gpr[1] + 104u;   /* addi r3,r1,104 */
    tls_stf32(cpu, cpu->gpr[28] + (u32)(s32)12, (f32)cpu->fpr[0]);   /* stfs f0,12(r28) */
    cpu->gpr[4] = cpu->gpr[1] + 116u;   /* addi r4,r1,116 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)680);   /* lfs f7,680(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[1] + 128u;   /* addi r5,r1,128 */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)656);   /* lfs f9,656(r1) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)692);   /* lfs f0,692(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 12u, 7u, 9u);   /* fsubs f12, f7, f9 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)676);   /* lfs f8,676(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 10u, 0u, 9u);   /* fsubs f10, f0, f9 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)652);   /* lfs f7,652(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)688);   /* lfs f0,688(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 11u, 8u, 7u);   /* fsubs f11, f8, f7 */
    ppc_fsubs(cpu, 9u, 0u, 7u);   /* fsubs f9, f0, f7 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)672);   /* lfs f8,672(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)648);   /* lfs f7,648(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)684);   /* lfs f0,684(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 8u, 8u, 7u);   /* fsubs f8, f8, f7 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)108, (f32)cpu->fpr[11]);   /* stfs f11,108(r1) */
    ppc_fsubs(cpu, 0u, 0u, 7u);   /* fsubs f0, f0, f7 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)104, (f32)cpu->fpr[8]);   /* stfs f8,104(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)112, (f32)cpu->fpr[12]);   /* stfs f12,112(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)116, (f32)cpu->fpr[0]);   /* stfs f0,116(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)120, (f32)cpu->fpr[9]);   /* stfs f9,120(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)124, (f32)cpu->fpr[10]);   /* stfs f10,124(r1) */
    cpu->lr = 0x8004FD60u;
    return 0x805F99B0u;
}

u32 tls_native_fn_8004FD60(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 128u;   /* addi r3,r1,128 */
    cpu->gpr[28] = cpu->gpr[1] + 140u;   /* addi r28,r1,140 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8004FD68u);   /* psq_l f1, 0(r3), 0, 0 */
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)136);   /* lfs f2,136(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x8004FD78u);   /* psq_st f1, 0(r28), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)148, (f32)cpu->fpr[2]);   /* stfs f2,148(r1) */
    cpu->lr = 0x8004FD84u;
    return 0x805F98D0u;
}

u32 tls_native_fn_8004FD84(CPUState* cpu) {
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x8004FD84u);   /* psq_l f1, 0(r28), 0, 0 */
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)148);   /* lfs f2,148(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
    tls_stf32(cpu, cpu->gpr[27] + (u32)(s32)8, (f32)cpu->fpr[2]);   /* stfs f2,8(r27) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[27] + (u32)(s32)0, false, 0u, false, 0x8004FD98u);   /* psq_st f1, 0(r27), 0, 0 */
    cpu->lr = 0x8004FDA0u;
    return 0x805F9990u;
}

u32 tls_native_fn_8004FDA0(CPUState* cpu) {
    cpu->fpr[0] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[1]) ^ 0x8000000000000000ull);   /* fneg f0, f1 */
    cpu->gpr[28] = cpu->gpr[31] + 212u;   /* addi r28,r31,212 */
    cpu->gpr[3] = cpu->gpr[1] + 56u;   /* addi r3,r1,56 */
    cpu->gpr[4] = cpu->gpr[1] + 68u;   /* addi r4,r1,68 */
    tls_stf32(cpu, cpu->gpr[27] + (u32)(s32)12, (f32)cpu->fpr[0]);   /* stfs f0,12(r27) */
    cpu->gpr[5] = cpu->gpr[1] + 80u;   /* addi r5,r1,80 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)620);   /* lfs f7,620(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)544);   /* lfs f9,544(r1) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)608);   /* lfs f0,608(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 12u, 7u, 9u);   /* fsubs f12, f7, f9 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)616);   /* lfs f8,616(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 10u, 0u, 9u);   /* fsubs f10, f0, f9 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)540);   /* lfs f7,540(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)604);   /* lfs f0,604(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 11u, 8u, 7u);   /* fsubs f11, f8, f7 */
    ppc_fsubs(cpu, 9u, 0u, 7u);   /* fsubs f9, f0, f7 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)612);   /* lfs f8,612(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)536);   /* lfs f7,536(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)600);   /* lfs f0,600(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 8u, 8u, 7u);   /* fsubs f8, f8, f7 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)60, (f32)cpu->fpr[11]);   /* stfs f11,60(r1) */
    ppc_fsubs(cpu, 0u, 0u, 7u);   /* fsubs f0, f0, f7 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)56, (f32)cpu->fpr[8]);   /* stfs f8,56(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)64, (f32)cpu->fpr[12]);   /* stfs f12,64(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)68, (f32)cpu->fpr[0]);   /* stfs f0,68(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)72, (f32)cpu->fpr[9]);   /* stfs f9,72(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)76, (f32)cpu->fpr[10]);   /* stfs f10,76(r1) */
    cpu->lr = 0x8004FE10u;
    return 0x805F99B0u;
}

u32 tls_native_fn_8004FE10(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 80u;   /* addi r3,r1,80 */
    cpu->gpr[27] = cpu->gpr[1] + 92u;   /* addi r27,r1,92 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8004FE18u);   /* psq_l f1, 0(r3), 0, 0 */
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)88);   /* lfs f2,88(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[27];   /* or r4, r27, r27 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[27] + (u32)(s32)0, false, 0u, false, 0x8004FE28u);   /* psq_st f1, 0(r27), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)100, (f32)cpu->fpr[2]);   /* stfs f2,100(r1) */
    cpu->lr = 0x8004FE34u;
    return 0x805F98D0u;
}

u32 tls_native_fn_8004FE34(CPUState* cpu) {
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[27] + (u32)(s32)0, false, 0u, false, 0x8004FE34u);   /* psq_l f1, 0(r27), 0, 0 */
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)100);   /* lfs f2,100(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
    tls_stf32(cpu, cpu->gpr[28] + (u32)(s32)8, (f32)cpu->fpr[2]);   /* stfs f2,8(r28) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x8004FE48u);   /* psq_st f1, 0(r28), 0, 0 */
    cpu->lr = 0x8004FE50u;
    return 0x805F9990u;
}

u32 tls_native_fn_8004FE50(CPUState* cpu) {
    cpu->fpr[0] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[1]) ^ 0x8000000000000000ull);   /* fneg f0, f1 */
    cpu->gpr[27] = cpu->gpr[31] + 228u;   /* addi r27,r31,228 */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
    cpu->gpr[4] = cpu->gpr[1] + 20u;   /* addi r4,r1,20 */
    tls_stf32(cpu, cpu->gpr[28] + (u32)(s32)12, (f32)cpu->fpr[0]);   /* stfs f0,12(r28) */
    cpu->gpr[5] = cpu->gpr[1] + 32u;   /* addi r5,r1,32 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)644);   /* lfs f7,644(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)544);   /* lfs f9,544(r1) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)632);   /* lfs f0,632(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 12u, 7u, 9u);   /* fsubs f12, f7, f9 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)640);   /* lfs f8,640(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 10u, 0u, 9u);   /* fsubs f10, f0, f9 */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)540);   /* lfs f7,540(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)628);   /* lfs f0,628(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 11u, 8u, 7u);   /* fsubs f11, f8, f7 */
    ppc_fsubs(cpu, 9u, 0u, 7u);   /* fsubs f9, f0, f7 */
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)636);   /* lfs f8,636(r1) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)536);   /* lfs f7,536(r1) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)624);   /* lfs f0,624(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 8u, 8u, 7u);   /* fsubs f8, f8, f7 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)12, (f32)cpu->fpr[11]);   /* stfs f11,12(r1) */
    ppc_fsubs(cpu, 0u, 0u, 7u);   /* fsubs f0, f0, f7 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)8, (f32)cpu->fpr[8]);   /* stfs f8,8(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[12]);   /* stfs f12,16(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)20, (f32)cpu->fpr[0]);   /* stfs f0,20(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)24, (f32)cpu->fpr[9]);   /* stfs f9,24(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[10]);   /* stfs f10,28(r1) */
    cpu->lr = 0x8004FEC0u;
    return 0x805F99B0u;
}

u32 tls_native_fn_8004FEC0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 32u;   /* addi r3,r1,32 */
    cpu->gpr[28] = cpu->gpr[1] + 44u;   /* addi r28,r1,44 */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x8004FEC8u);   /* psq_l f1, 0(r3), 0, 0 */
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lfs f2,40(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x8004FED8u);   /* psq_st f1, 0(r28), 0, 0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[2]);   /* stfs f2,52(r1) */
    cpu->lr = 0x8004FEE4u;
    return 0x805F98D0u;
}

u32 tls_native_fn_8004FEE4(CPUState* cpu) {
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x8004FEE4u);   /* psq_l f1, 0(r28), 0, 0 */
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lfs f2,52(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
    tls_stf32(cpu, cpu->gpr[27] + (u32)(s32)8, (f32)cpu->fpr[2]);   /* stfs f2,8(r27) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[27] + (u32)(s32)0, false, 0u, false, 0x8004FEF8u);   /* psq_st f1, 0(r27), 0, 0 */
    cpu->lr = 0x8004FF00u;
    return 0x805F9990u;
}

u32 tls_native_fn_8004FF00(CPUState* cpu) {
    cpu->fpr[0] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[1]) ^ 0x8000000000000000ull);   /* fneg f0, f1 */
    tls_stf32(cpu, cpu->gpr[27] + (u32)(s32)12, (f32)cpu->fpr[0]);   /* stfs f0,12(r27) */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)824, false, 0u, false, 0x8004FF08u);   /* psq_l f31, 824(r1), 0, 0 */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)816);   /* lfd f31,816(r1) */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)808, false, 0u, false, 0x8004FF10u);   /* psq_l f30, 808(r1), 0, 0 */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)800);   /* lfd f30,800(r1) */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)792, false, 0u, false, 0x8004FF18u);   /* psq_l f29, 792(r1), 0, 0 */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)784);   /* lfd f29,784(r1) */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)776, false, 0u, false, 0x8004FF20u);   /* psq_l f28, 776(r1), 0, 0 */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)768);   /* lfd f28,768(r1) */
    ppc_psq_load_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)760, false, 0u, false, 0x8004FF28u);   /* psq_l f27, 760(r1), 0, 0 */
    cpu->fpr[27] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)752);   /* lfd f27,752(r1) */
    ppc_psq_load_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)744, false, 0u, false, 0x8004FF30u);   /* psq_l f26, 744(r1), 0, 0 */
    cpu->fpr[26] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)736);   /* lfd f26,736(r1) */
    ppc_psq_load_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)728, false, 0u, false, 0x8004FF38u);   /* psq_l f25, 728(r1), 0, 0 */
    cpu->fpr[25] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)720);   /* lfd f25,720(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 720u;   /* addi r11,r1,720 */
    cpu->lr = 0x8004FF48u;
    return 0x80695EF8u;
}
