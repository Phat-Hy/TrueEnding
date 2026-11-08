/* Port of fn_8007FAF0 (0x8007FAF0, recomp/native/8007FAF0_fn_8007FAF0.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8007FAF0  tls_native_fn_8007FAF0  pc  none  yield:0x8007FDC8,yield:0x8007FE18   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_8007FAF0(CPUState* cpu) {
    goto label_8007FAF0;   /* the region is a graph: enter at the row's pc */
label_8007FAF0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(13u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r4, 0x000D */
label_8007FAF4:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_8007FD90;   /* 12, 1, 0x8007FD90 */
label_8007FAF8:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[5] = 0x80780000u;   /* lis r5,-32648 */
label_8007FAFC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r4, 2, 0, 29 */
label_8007FB00:;
    cpu->gpr[5] = cpu->gpr[5] + 4294935732u;   /* addi r5,r5,-31564 */
label_8007FB04:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[5] + cpu->gpr[0]);   /* lwzx r5, r5, r0 */
label_8007FB08:;
    cpu->ctr = cpu->gpr[5];   /* mtctr r5 */
label_8007FB0C:;
    return cpu->ctr & ~3u;   /* bctr: the target is DATA-DEPENDENT - the chassis dispatches it, and lr is untouched (no link) */
label_8007FD90:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)20);   /* lwz r0,20(r3) */
label_8007FD94:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_8007FD98:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)77, (u8)cpu->gpr[4]);   /* stb r4,77(r3) */
label_8007FD9C:;
    cpu->gpr[5] = cpu->gpr[7] | 0x00000001u;   /* ori r5, r7, 0x0001 */
label_8007FDA0:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 13) & 0x00000001u;   /* rlwinm. r0, r0, 13, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8007FDA4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007FDAC;   /* 12, 2, 0x8007FDAC */
label_8007FDA8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[7] | 0x00000002u;   /* ori r5, r7, 0x0002 */
label_8007FDAC:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[10] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)74);   /* lbz r10,74(r3) */
label_8007FDB0:;
    cpu->gpr[7] = cpu->gpr[5];   /* or r7, r5, r5 */
label_8007FDB4:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_8007FDB8:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_8007FDBC:;
    cpu->ctr = cpu->gpr[10];   /* mtctr r10 */
label_8007FDC0:;
    { s32 val_a = (s32)(cpu->gpr[10]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r10, 0 */
label_8007FDC4:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8007FDF4;   /* 4, 1, 0x8007FDF4 */
label_8007FDC8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r9,12(r3) */
label_8007FDCC:;
    cpu->gpr[4] = cpu->gpr[9] + cpu->gpr[8];   /* add r4, r9, r8 */
label_8007FDD0:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)16);   /* lbz r0,16(r4) */
label_8007FDD4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(21u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 21 */
label_8007FDD8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8007FDE8;   /* 4, 2, 0x8007FDE8 */
label_8007FDDC:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[6] * 24);   /* mulli r0, r6, 24 */
label_8007FDE0:;
    cpu->gpr[0] = cpu->gpr[9] + cpu->gpr[0];   /* add r0, r9, r0 */
label_8007FDE4:;
    goto label_8007FDF8;   /* b 0x8007FDF8 */
label_8007FDE8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[8] = cpu->gpr[8] + 24u;   /* addi r8,r8,24 */
label_8007FDEC:;
    cpu->gpr[6] = cpu->gpr[6] + 1u;   /* addi r6,r6,1 */
label_8007FDF0:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8007FDC8u;   /* loop yield: hand the head back */
        goto label_8007FDC8;
    }   /* 16, 0, 0x8007FDC8 */
label_8007FDF4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8007FDF8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8007FDFC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007FE04;   /* 12, 2, 0x8007FE04 */
label_8007FE00:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[5] | 0x00000004u;   /* ori r7, r5, 0x0004 */
label_8007FE04:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8007FE08:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_8007FE0C:;
    cpu->ctr = cpu->gpr[10];   /* mtctr r10 */
label_8007FE10:;
    { s32 val_a = (s32)(cpu->gpr[10]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r10, 0 */
label_8007FE14:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8007FE44;   /* 4, 1, 0x8007FE44 */
label_8007FE18:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r8,12(r3) */
label_8007FE1C:;
    cpu->gpr[4] = cpu->gpr[8] + cpu->gpr[6];   /* add r4, r8, r6 */
label_8007FE20:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)16);   /* lbz r0,16(r4) */
label_8007FE24:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(20u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 20 */
label_8007FE28:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8007FE38;   /* 4, 2, 0x8007FE38 */
label_8007FE2C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[5] * 24);   /* mulli r0, r5, 24 */
label_8007FE30:;
    cpu->gpr[0] = cpu->gpr[8] + cpu->gpr[0];   /* add r0, r8, r0 */
label_8007FE34:;
    goto label_8007FE48;   /* b 0x8007FE48 */
label_8007FE38:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[6] + 24u;   /* addi r6,r6,24 */
label_8007FE3C:;
    cpu->gpr[5] = cpu->gpr[5] + 1u;   /* addi r5,r5,1 */
label_8007FE40:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8007FE18u;   /* loop yield: hand the head back */
        goto label_8007FE18;
    }   /* 16, 0, 0x8007FE18 */
label_8007FE44:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8007FE48:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8007FE4C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007FE54;   /* 12, 2, 0x8007FE54 */
label_8007FE50:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[7] | 0x00000008u;   /* ori r7, r7, 0x0008 */
label_8007FE54:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)73, (u8)cpu->gpr[7]);   /* stb r7,73(r3) */
label_8007FE58:;
    return cpu->lr;   /* blr */
}
