/* Port of runtime_clampDouble (0x80695D84, recomp/native/80695D84_runtime_clampDouble.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80695D84  tls_native_fn_80695D84  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80695D84(CPUState* cpu) {
    goto label_80695D84;   /* the region is a graph: enter at the row's pc */
label_80695D84:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
label_80695D88:;
    cpu->gpr[4] = 0x80760000u;   /* lis r4,-32650 */
label_80695D8C:;
    cpu->gpr[4] = cpu->gpr[4] + 26560u;   /* addi r4,r4,26560 */
label_80695D90:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80695D94:;
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lfd f0,0(r4) */
label_80695D98:;
    cpu->fpr[3] = tls_ldf64(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lfd f3,8(r4) */
label_80695D9C:;
    cpu->fpr[4] = tls_ldf64(cpu, cpu->gpr[4] + (u32)(s32)16);   /* lfd f4,16(r4) */
label_80695DA0:;
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], false);   /* fcmpu cr0, f1, f0 */
label_80695DA4:;
    ppc_fcmp(cpu, 6u, cpu->fpr[1], cpu->fpr[3], false);   /* fcmpu cr6, f1, f3 */
label_80695DA8:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_80695DD8;   /* 12, 0, 0x80695DD8 */
label_80695DAC:;
    cpu->gpr[3] = cpu->gpr[3] + 4294967295u;   /* addi r3,r3,-1 */
label_80695DB0:;
    if ((cpu->cr & 0x00000080u) == 0u) goto label_80695DD8;   /* 4, 24, 0x80695DD8 */
label_80695DB4:;
    ppc_fcmp(cpu, 7u, cpu->fpr[1], cpu->fpr[4], false);   /* fcmpu cr7, f1, f4 */
label_80695DB8:;
    cpu->fpr[2] = cpu->fpr[1];   /* fmr f2, f1 */
label_80695DBC:;
    if ((cpu->cr & 0x00000008u) != 0u) goto label_80695DC4;   /* 12, 28, 0x80695DC4 */
label_80695DC0:;
    ppc_fsub(cpu, 2u, 1u, 4u);   /* fsub f2, f1, f4 */
label_80695DC4:;
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[2], true, &r)) cpu->fpr[2] = tls_f64_from_bits(r); }   /* fctiwz f2, f2 */
label_80695DC8:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->fpr[2]);   /* stfd f2,8(r1) */
label_80695DCC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r3,12(r1) */
label_80695DD0:;
    if ((cpu->cr & 0x00000008u) != 0u) goto label_80695DD8;   /* 12, 28, 0x80695DD8 */
label_80695DD4:;
    cpu->gpr[3] = cpu->gpr[3] + 0x80000000u;   /* addis r3,r3,-32768 */
label_80695DD8:;
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
label_80695DDC:;
    return cpu->lr;   /* blr */
}
