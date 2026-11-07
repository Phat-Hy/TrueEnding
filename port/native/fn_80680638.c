/* Port of __StringWrite (0x80680638, msl_c.c) - 2 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80680638  tls_native_fn_80680638  pc  none   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x8068067C  tls_native_fn_8068067C  pc  none  ret:20   # piece 1 (returns the caller's lr from r1+20 - 4 columns?)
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

u32 tls_native_fn_80680638(CPUState* cpu) {
    goto label_80680638;   /* the region is a graph: enter at the row's pc */
label_80680638:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
label_8068063C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80680640:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
label_80680644:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
label_80680648:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[30]);   /* stw r30,8(r1) */
label_8068064C:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_80680650:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r6,8(r3) */
label_80680654:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r7,4(r3) */
label_80680658:;
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[5];   /* add r0, r6, r5 */
label_8068065C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[7]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r7 */
label_80680660:;
    cpu->gpr[31] = cpu->gpr[7] - cpu->gpr[6];   /* subf r31, r6, r7 */
label_80680664:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_8068066C;   /* 12, 1, 0x8068066C */
label_80680668:;
    cpu->gpr[31] = cpu->gpr[5];   /* or r31, r5, r5 */
label_8068066C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r0,0(r3) */
label_80680670:;
    cpu->gpr[5] = cpu->gpr[31];   /* or r5, r31, r31 */
label_80680674:;
    cpu->gpr[3] = cpu->gpr[0] + cpu->gpr[6];   /* add r3, r0, r6 */
label_80680678:;
    cpu->lr = 0x8068067Cu;   /* continuation of the call at 80680678 */
    return 0x800062F8u;
}

u32 tls_native_fn_8068067C(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)8);   /* lwz r0,8(r30) */
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[31];   /* add r0, r0, r31 */
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r30) */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r30,8(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
    return cpu->lr;   /* blr */
}
