/* Port of motion_initTransform (0x800BFB70, game_motion.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 0 pieces are REFUSED rather than approximated. A piece that contains a branch is emitted as a
 * REGION (5c.46 AP-DH): the whole instruction set every path reaches, rendered as C control flow,
 * with each exit the body's own hand-over - so one row covers a piece that can end at any one of
 * several calls, or at a call on one path and its own return on another.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x800BFB70  tls_native_fn_800BFB70  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_800BFB70(CPUState* cpu) {
    goto label_800BFB70;   /* the region is a graph: enter at the row's pc */
label_800BFB70:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-112; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -112(r1) */
label_800BFB74:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800BFB78:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29960);   /* lfs f0,-29960(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800BFB7C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)116, cpu->gpr[0]);   /* stw r0,116(r1) */
label_800BFB80:;
    cpu->gpr[4] = cpu->gpr[1] + 72u;   /* addi r4,r1,72 */
label_800BFB84:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-29976);   /* lfs f1,-29976(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800BFB88:;
    cpu->gpr[5] = cpu->gpr[1] + 56u;   /* addi r5,r1,56 */
label_800BFB8C:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r7,-26592(r13) */
label_800BFB90:;
    cpu->gpr[6] = cpu->gpr[1] + 40u;   /* addi r6,r1,40 */
label_800BFB94:;
    cpu->fpr[2] = cpu->fpr[1];   /* fmr f2, f1 */
label_800BFB98:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)88, (f32)cpu->fpr[0]);   /* stfs f0,88(r1) */
label_800BFB9C:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)60);   /* lwz r8,60(r7) */
label_800BFBA0:;
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)64);   /* lwz r9,64(r7) */
label_800BFBA4:;
    cpu->gpr[7] = cpu->gpr[1] + 24u;   /* addi r7,r1,24 */
label_800BFBA8:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)92, (f32)cpu->fpr[0]);   /* stfs f0,92(r1) */
label_800BFBAC:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)96, (f32)cpu->fpr[0]);   /* stfs f0,96(r1) */
label_800BFBB0:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)100, (f32)cpu->fpr[0]);   /* stfs f0,100(r1) */
label_800BFBB4:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)8, (f32)cpu->fpr[0]);   /* stfs f0,8(r1) */
label_800BFBB8:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)12, (f32)cpu->fpr[0]);   /* stfs f0,12(r1) */
label_800BFBBC:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[0]);   /* stfs f0,16(r1) */
label_800BFBC0:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)20, (f32)cpu->fpr[0]);   /* stfs f0,20(r1) */
label_800BFBC4:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)24, (f32)cpu->fpr[0]);   /* stfs f0,24(r1) */
label_800BFBC8:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[0]);   /* stfs f0,28(r1) */
label_800BFBCC:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[0]);   /* stfs f0,32(r1) */
label_800BFBD0:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[0]);   /* stfs f0,36(r1) */
label_800BFBD4:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[0]);   /* stfs f0,40(r1) */
label_800BFBD8:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[0]);   /* stfs f0,44(r1) */
label_800BFBDC:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[0]);   /* stfs f0,48(r1) */
label_800BFBE0:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[0]);   /* stfs f0,52(r1) */
label_800BFBE4:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)56, (f32)cpu->fpr[0]);   /* stfs f0,56(r1) */
label_800BFBE8:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)60, (f32)cpu->fpr[0]);   /* stfs f0,60(r1) */
label_800BFBEC:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)64, (f32)cpu->fpr[0]);   /* stfs f0,64(r1) */
label_800BFBF0:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)68, (f32)cpu->fpr[0]);   /* stfs f0,68(r1) */
label_800BFBF4:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)72, (f32)cpu->fpr[0]);   /* stfs f0,72(r1) */
label_800BFBF8:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)76, (f32)cpu->fpr[0]);   /* stfs f0,76(r1) */
label_800BFBFC:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)80, (f32)cpu->fpr[0]);   /* stfs f0,80(r1) */
label_800BFC00:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)84, (f32)cpu->fpr[0]);   /* stfs f0,84(r1) */
label_800BFC04:;
    cpu->lr = 0x800BFC08u;   /* the chunk's bl */
    goto label_800BFCB4;   /* INLINED: the callee cannot return, so its code is in this region */
label_800BFCB4:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-256; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -256(r1) */
label_800BFCB8:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800BFCBC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)260, cpu->gpr[0]);   /* stw r0,260(r1) */
label_800BFCC0:;
    cpu->gpr[11] = cpu->gpr[1] + 224u;   /* addi r11,r1,224 */
label_800BFCC4:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)240, cpu->fpr[31]);   /* stfd f31,240(r1) */
label_800BFCC8:;
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)248, false, 0u, false, 0x800BFCC8u);   /* psq_st f31, 248(r1), 0, 0 */
label_800BFCCC:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)224, cpu->fpr[30]);   /* stfd f30,224(r1) */
label_800BFCD0:;
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)232, false, 0u, false, 0x800BFCD0u);   /* psq_st f30, 232(r1), 0, 0 */
label_800BFCD4:;
    cpu->lr = 0x800BFCD8u;   /* continuation of the call at 800BFCD4 */
    return 0x80695E9Cu;
}
