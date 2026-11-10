/* Port of fn_80080048 (0x80080048, game_world.c) - 4 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 8 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x80080048  tls_native_fn_80080048  pc  none  0x80695EAC  0x800800AC
// PORT-ROW: 0x8008014C  tls_native_fn_8008014C  pc  none  0x8068AD58  0x80080164
// PORT-ROW: 0x80080234  tls_native_fn_80080234  pc  none  0x8068AD58  0x8008024C
// PORT-ROW: 0x800804C0  tls_native_fn_800804C0  pc  none  ret:196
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

u32 tls_native_fn_80080048(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-192; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -192(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)196, cpu->gpr[0]);   /* stw r0,196(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 32u;   /* addi r11,r1,32 */
    ppc_fp_available_inline(cpu, 0x80080058);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)176, cpu->fpr[31]);   /* stfd f31,176(r1) */
    ppc_fp_available_inline(cpu, 0x8008005C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)184, false, 0u, false, 0x8008005Cu);   /* psq_st f31, 184(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80080060);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)160, cpu->fpr[30]);   /* stfd f30,160(r1) */
    ppc_fp_available_inline(cpu, 0x80080064);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)168, false, 0u, false, 0x80080064u);   /* psq_st f30, 168(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80080068);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)144, cpu->fpr[29]);   /* stfd f29,144(r1) */
    ppc_fp_available_inline(cpu, 0x8008006C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)152, false, 0u, false, 0x8008006Cu);   /* psq_st f29, 152(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80080070);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)128, cpu->fpr[28]);   /* stfd f28,128(r1) */
    ppc_fp_available_inline(cpu, 0x80080074);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)136, false, 0u, false, 0x80080074u);   /* psq_st f28, 136(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80080078);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)112, cpu->fpr[27]);   /* stfd f27,112(r1) */
    ppc_fp_available_inline(cpu, 0x8008007C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)120, false, 0u, false, 0x8008007Cu);   /* psq_st f27, 120(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80080080);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->fpr[26]);   /* stfd f26,96(r1) */
    ppc_fp_available_inline(cpu, 0x80080084);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)104, false, 0u, false, 0x80080084u);   /* psq_st f26, 104(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80080088);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)80, cpu->fpr[25]);   /* stfd f25,80(r1) */
    ppc_fp_available_inline(cpu, 0x8008008C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)88, false, 0u, false, 0x8008008Cu);   /* psq_st f25, 88(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80080090);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->fpr[24]);   /* stfd f24,64(r1) */
    ppc_fp_available_inline(cpu, 0x80080094);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x80080094u);   /* psq_st f24, 72(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x80080098);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->fpr[23]);   /* stfd f23,48(r1) */
    ppc_fp_available_inline(cpu, 0x8008009C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)56, false, 0u, false, 0x8008009Cu);   /* psq_st f23, 56(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800800A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->fpr[22]);   /* stfd f22,32(r1) */
    ppc_fp_available_inline(cpu, 0x800800A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)40, false, 0u, false, 0x800800A4u);   /* psq_st f22, 40(r1), 0, 0 */
    cpu->lr = 0x800800ACu;
    return 0x80695EACu;
}

u32 tls_native_fn_8008014C(CPUState* cpu) {
    ppc_frsp(cpu, 2u, 1u);   /* frsp f2, f1 */
    tls_stf32(cpu, cpu->gpr[28] + (u32)(s32)72, (f32)cpu->fpr[2]);   /* stfs f2,72(r28) */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)52);   /* lfs f1,52(r28) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)56);   /* lfs f0,56(r28) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[1], cpu->fpr[2], cpu->fpr[0], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f1, f2, f0 */
    cpu->lr = 0x80080164u;
    return 0x8068AD58u;
}

u32 tls_native_fn_80080234(CPUState* cpu) {
    ppc_frsp(cpu, 2u, 1u);   /* frsp f2, f1 */
    tls_stf32(cpu, cpu->gpr[28] + (u32)(s32)76, (f32)cpu->fpr[2]);   /* stfs f2,76(r28) */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)64);   /* lfs f1,64(r28) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[28] + (u32)(s32)68);   /* lfs f0,68(r28) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    { f64 r; if (ppc_fma(cpu, cpu->fpr[1], cpu->fpr[2], cpu->fpr[0], true, false, false, &r)) cpu->fpr[1] = cpu->ps1[1] = r; }   /* fmadds f1, f1, f2, f0 */
    cpu->lr = 0x8008024Cu;
    return 0x8068AD58u;
}

u32 tls_native_fn_800804C0(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)196);   /* lwz r0,196(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 192u;   /* addi r1,r1,192 */
    return cpu->lr;   /* blr */
}
