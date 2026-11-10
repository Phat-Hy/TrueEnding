/* Port of fn_801F72D4 (0x801F72D4, game_save_crc.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x801F72D4  tls_native_fn_801F72D4  pc  none  0x800DC6B4  0x801F731C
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

u32 tls_native_fn_801F72D4(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-80; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -80(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    cpu->gpr[6] = 1u;   /* li r6,1 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[0]);   /* stw r0,84(r1) */
    cpu->gpr[0] = 0u;   /* li r0,0 */
    ppc_fp_available_inline(cpu, 0x801F72E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->fpr[31]);   /* stfd f31,64(r1) */
    ppc_fp_available_inline(cpu, 0x801F72EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)72, false, 0u, false, 0x801F72ECu);   /* psq_st f31, 72(r1), 0, 0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)60, cpu->gpr[31]);   /* stw r31,60(r1) */
    cpu->gpr[31] = cpu->gpr[5];   /* or r31, r5, r5 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)56, cpu->gpr[30]);   /* stw r30,56(r1) */
    cpu->gpr[30] = cpu->gpr[4];   /* or r30, r4, r4 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[29]);   /* stw r29,52(r1) */
    cpu->gpr[29] = cpu->gpr[3];   /* or r29, r3, r3 */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)32, (u8)cpu->gpr[6]);   /* stb r6,32(r1) */
    ppc_fp_available_inline(cpu, 0x801F7310);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lfs f31,0(r5) */
    cpu->ps1[31] = cpu->fpr[31];   /* lfs writes the paired-single half too */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)33, (u8)cpu->gpr[0]);   /* stb r0,33(r1) */
    cpu->lr = 0x801F731Cu;
    return 0x800DC6B4u;
}
