/* Port of fn_80008210 (0x80008210, recomp/native/80008210_fn_80008210.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80008210  tls_native_fn_80008210  pc  none  yield:0x8000822C   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80008210(CPUState* cpu) {
    goto label_80008210;   /* the region is a graph: enter at the row's pc */
label_80008210:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-32768);   /* lwz r0,-32768(r13) */
label_80008214:;
    cpu->gpr[6] = 0x80770000u;   /* lis r6,-32649 */
label_80008218:;
    cpu->gpr[6] = cpu->gpr[6] + 21000u;   /* addi r6,r6,21000 */
label_8000821C:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80008220:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_80008224:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80008228:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800082A4;   /* 4, 1, 0x800082A4 */
label_8000822C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)0);   /* lwz r0,0(r6) */
label_80008230:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r3, r0 */
label_80008234:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80008298;   /* 4, 2, 0x80008298 */
label_80008238:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_8000823C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80008258;   /* 12, 2, 0x80008258 */
label_80008240:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[7] * 40);   /* mulli r0, r7, 40 */
label_80008244:;
    cpu->gpr[3] = 0x80770000u;   /* lis r3,-32649 */
label_80008248:;
    cpu->gpr[3] = cpu->gpr[3] + 21000u;   /* addi r3,r3,21000 */
label_8000824C:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
label_80008250:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)20);   /* lwz r0,20(r3) */
label_80008254:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r4) */
label_80008258:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_8000825C:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_80008280;   /* 12, 0, 0x80008280 */
label_80008260:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[3] = (u32)((s32)cpu->gpr[7] * 40);   /* mulli r3, r7, 40 */
label_80008264:;
    cpu->gpr[4] = 0x80770000u;   /* lis r4,-32649 */
label_80008268:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[5], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r5, 2, 0, 29 */
label_8000826C:;
    cpu->gpr[4] = cpu->gpr[4] + 21000u;   /* addi r4,r4,21000 */
label_80008270:;
    cpu->gpr[3] = cpu->gpr[4] + cpu->gpr[3];   /* add r3, r4, r3 */
label_80008274:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)36);   /* lwz r3,36(r3) */
label_80008278:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lwzx r3, r3, r0 */
label_8000827C:;
    return cpu->lr;   /* blr */
label_80008280:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[7] * 40);   /* mulli r0, r7, 40 */
label_80008284:;
    cpu->gpr[3] = 0x80770000u;   /* lis r3,-32649 */
label_80008288:;
    cpu->gpr[3] = cpu->gpr[3] + 21000u;   /* addi r3,r3,21000 */
label_8000828C:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
label_80008290:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)24);   /* lwz r3,24(r3) */
label_80008294:;
    return cpu->lr;   /* blr */
label_80008298:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[6] + 40u;   /* addi r6,r6,40 */
label_8000829C:;
    cpu->gpr[7] = cpu->gpr[7] + 1u;   /* addi r7,r7,1 */
label_800082A0:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8000822Cu;   /* loop yield: hand the head back */
        goto label_8000822C;
    }   /* 16, 0, 0x8000822C */
label_800082A4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800082A8:;
    return cpu->lr;   /* blr */
}
