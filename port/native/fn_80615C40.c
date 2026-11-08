/* Port of fn_80615C40 (0x80615C40, recomp/native/80615C40_fn_80615C40.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80615C40  tls_native_fn_80615C40  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80615C40(CPUState* cpu) {
    goto label_80615C40;   /* the region is a graph: enter at the row's pc */
label_80615C40:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80615C44:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80615C74;   /* 12, 2, 0x80615C74 */
label_80615C48:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 1 */
label_80615C4C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80615C8C;   /* 12, 2, 0x80615C8C */
label_80615C50:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 2 */
label_80615C54:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80615CA4;   /* 12, 2, 0x80615CA4 */
label_80615C58:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 3 */
label_80615C5C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80615CBC;   /* 12, 2, 0x80615CBC */
label_80615C60:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 4 */
label_80615C64:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80615CD4;   /* 12, 2, 0x80615CD4 */
label_80615C68:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(5u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 5 */
label_80615C6C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80615CE0;   /* 12, 2, 0x80615CE0 */
label_80615C70:;
    return cpu->lr;   /* blr */
label_80615C74:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r3,376(r2) */
label_80615C78:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_80615C7C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r0,0(r4) */
label_80615C80:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)176);   /* lwz r7,176(r3) */
label_80615C84:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 0u);
      cpu->gpr[7] = (cpu->gpr[7] & 0x000000FFu) | (rot & 0xFFFFFF00u); }   /* rlwimi r7, r0, 0, 0, 23 */
label_80615C88:;
    goto label_80615CF0;   /* b 0x80615CF0 */
label_80615C8C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r3,376(r2) */
label_80615C90:;
    cpu->gpr[8] = 1u;   /* li r8,1 */
label_80615C94:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r0,0(r4) */
label_80615C98:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)180);   /* lwz r7,180(r3) */
label_80615C9C:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 0u);
      cpu->gpr[7] = (cpu->gpr[7] & 0x000000FFu) | (rot & 0xFFFFFF00u); }   /* rlwimi r7, r0, 0, 0, 23 */
label_80615CA0:;
    goto label_80615CF0;   /* b 0x80615CF0 */
label_80615CA4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r3,376(r2) */
label_80615CA8:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_80615CAC:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)3);   /* lbz r0,3(r4) */
label_80615CB0:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)176);   /* lwz r7,176(r3) */
label_80615CB4:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 0u);
      cpu->gpr[7] = (cpu->gpr[7] & 0xFFFFFF00u) | (rot & 0x000000FFu); }   /* rlwimi r7, r0, 0, 24, 31 */
label_80615CB8:;
    goto label_80615CF0;   /* b 0x80615CF0 */
label_80615CBC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r3,376(r2) */
label_80615CC0:;
    cpu->gpr[8] = 1u;   /* li r8,1 */
label_80615CC4:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)3);   /* lbz r0,3(r4) */
label_80615CC8:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)180);   /* lwz r7,180(r3) */
label_80615CCC:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 0u);
      cpu->gpr[7] = (cpu->gpr[7] & 0xFFFFFF00u) | (rot & 0x000000FFu); }   /* rlwimi r7, r0, 0, 24, 31 */
label_80615CD0:;
    goto label_80615CF0;   /* b 0x80615CF0 */
label_80615CD4:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r7,0(r4) */
label_80615CD8:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_80615CDC:;
    goto label_80615CF0;   /* b 0x80615CF0 */
label_80615CE0:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r7,0(r4) */
label_80615CE4:;
    cpu->gpr[8] = 1u;   /* li r8,1 */
label_80615CE8:;
    goto label_80615CF0;   /* b 0x80615CF0 */
label_80615CF0:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r6,376(r2) */
label_80615CF4:;
    cpu->gpr[3] = 1024u;   /* li r3,1024 */
label_80615CF8:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[8], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r8, 2, 0, 29 */
label_80615CFC:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)1532);   /* lwz r5,1532(r6) */
label_80615D00:;
    { u32 sh = cpu->gpr[8] & 63u; cpu->gpr[4] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r4, r3, r8 */
label_80615D04:;
    cpu->gpr[3] = cpu->gpr[6] + cpu->gpr[0];   /* add r3, r6, r0 */
label_80615D08:;
    cpu->gpr[0] = cpu->gpr[5] | cpu->gpr[4];   /* or r0, r5, r4 */
label_80615D0C:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)1532, cpu->gpr[0]);   /* stw r0,1532(r6) */
label_80615D10:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)176, cpu->gpr[7]);   /* stw r7,176(r3) */
label_80615D14:;
    return cpu->lr;   /* blr */
}
