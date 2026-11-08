/* Port of fn_8023193C (0x8023193C, game_?.c) - 5 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 5 pieces are REFUSED rather than approximated. A piece that contains a branch is emitted as a
 * REGION (5c.46 AP-DH): the whole instruction set every path reaches, rendered as C control flow,
 * with each exit the body's own hand-over - so one row covers a piece that can end at any one of
 * several calls, or at a call on one path and its own return on another.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x8023193C  tls_native_fn_8023193C  pc  none  0x80695E9C	0x80231968   # piece 0
// PORT-ROW: 0x802322F4  tls_native_fn_802322F4  pc  none  0x805F99B0	0x80232334   # piece 5
// PORT-ROW: 0x80232334  tls_native_fn_80232334  pc  none  0x805F98D0	0x80232354   # piece 6
// PORT-ROW: 0x802328A8  tls_native_fn_802328A8  pc  none  0x80695EE8	0x802328CC   # piece 8
// PORT-ROW: 0x802328CC  tls_native_fn_802328CC  pc  none  ret:260   # piece 9 (returns the caller's lr from r1+260 - 4 columns?)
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

u32 tls_native_fn_8023193C(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-256; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -256(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)260, cpu->gpr[0]);   /* stw r0,260(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 208u;   /* addi r11,r1,208 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)240, cpu->fpr[31]);   /* stfd f31,240(r1) */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)248, false, 0u, false, 0x80231950u);   /* psq_st f31, 248(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)224, cpu->fpr[30]);   /* stfd f30,224(r1) */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)232, false, 0u, false, 0x80231958u);   /* psq_st f30, 232(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)208, cpu->fpr[29]);   /* stfd f29,208(r1) */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)216, false, 0u, false, 0x80231960u);   /* psq_st f29, 216(r1), 0, 0 */
    cpu->lr = 0x80231968u;
    return 0x80695E9Cu;
}

u32 tls_native_fn_802322F4(CPUState* cpu) {
    ppc_fdivs(cpu, 3u, 1u, 29u);   /* fdivs f3, f1, f29 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21656);   /* lfs f0,-21656(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[25] + (u32)(s32)596);   /* lfs f5,596(r25) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 92u;   /* addi r3,r1,92 */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[26] + (u32)(s32)384);   /* lfs f4,384(r26) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 20u;   /* addi r4,r1,20 */
    ppc_fmuls(cpu, 6u, 0u, 3u);   /* fmuls f6, f0, f3 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21712);   /* lfs f3,-21712(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-21652);   /* lfs f0,-21652(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[1] + 32u;   /* addi r5,r1,32 */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[5], cpu->fpr[6], cpu->fpr[4], true, false, false, &r)) cpu->fpr[4] = cpu->ps1[4] = r; }   /* fmadds f4, f5, f6, f4 */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)384, (f32)cpu->fpr[4]);   /* stfs f4,384(r26) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)20, (f32)cpu->fpr[3]);   /* stfs f3,20(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)24, (f32)cpu->fpr[0]);   /* stfs f0,24(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[3]);   /* stfs f3,28(r1) */
    cpu->lr = 0x80232334u;
    return 0x805F99B0u;
}

u32 tls_native_fn_80232334(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[1] + 32u;   /* addi r4,r1,32 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lfs f2,40(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x8023233Cu);   /* psq_l f1, 0(r4), 0, 0 */
    cpu->gpr[3] = cpu->gpr[26] + 388u;   /* addi r3,r26,388 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)0, false, 0u, false, 0x80232344u);   /* psq_st f1, 0(r3), 0, 0 */
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
    tls_stf32(cpu, cpu->gpr[26] + (u32)(s32)396, (f32)cpu->fpr[2]);   /* stfs f2,396(r26) */
    cpu->lr = 0x80232354u;
    return 0x805F98D0u;
}

u32 tls_native_fn_802328A8(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[11] = cpu->gpr[1] + 208u;   /* addi r11,r1,208 */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)248, false, 0u, false, 0x802328B0u);   /* psq_l f31, 248(r1), 0, 0 */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)240);   /* lfd f31,240(r1) */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)232, false, 0u, false, 0x802328B8u);   /* psq_l f30, 232(r1), 0, 0 */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)224);   /* lfd f30,224(r1) */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)216, false, 0u, false, 0x802328C0u);   /* psq_l f29, 216(r1), 0, 0 */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)208);   /* lfd f29,208(r1) */
    cpu->lr = 0x802328CCu;
    return 0x80695EE8u;
}

u32 tls_native_fn_802328CC(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)260);   /* lwz r0,260(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 256u;   /* addi r1,r1,256 */
    return cpu->lr;   /* blr */
}
