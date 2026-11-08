/* Port of fn_80617030 (0x80617030, recomp/native/80617030_fn_80617030.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80617030  tls_native_fn_80617030  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80617030(CPUState* cpu) {
    goto label_80617030;   /* the region is a graph: enter at the row's pc */
label_80617030:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80617034:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80617054;   /* 12, 2, 0x80617054 */
label_80617038:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 1 */
label_8061703C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80617088;   /* 12, 2, 0x80617088 */
label_80617040:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 2 */
label_80617044:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806170BC;   /* 12, 2, 0x806170BC */
label_80617048:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 3 */
label_8061704C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806170F0;   /* 12, 2, 0x806170F0 */
label_80617050:;
    goto label_80617120;   /* b 0x80617120 */
label_80617054:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r8,376(r2) */
label_80617058:;
    cpu->gpr[6] = 37u;   /* li r6,37 */
label_8061705C:;
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_80617060:;
    cpu->gpr[0] = 97u;   /* li r0,97 */
label_80617064:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)376);   /* lwz r7,376(r8) */
label_80617068:;
    { u32 rot = tls_rotl32(cpu->gpr[4], 0u);
      cpu->gpr[7] = (cpu->gpr[7] & 0xFFFFFFF0u) | (rot & 0x0000000Fu); }   /* rlwimi r7, r4, 0, 28, 31 */
label_8061706C:;
    { u32 rot = tls_rotl32(cpu->gpr[5], 4u);
      cpu->gpr[7] = (cpu->gpr[7] & 0xFFFFFF0Fu) | (rot & 0x000000F0u); }   /* rlwimi r7, r5, 4, 24, 27 */
label_80617070:;
    { u32 rot = tls_rotl32(cpu->gpr[6], 24u);
      cpu->gpr[7] = (cpu->gpr[7] & 0x00FFFFFFu) | (rot & 0xFF000000u); }   /* rlwimi r7, r6, 24, 0, 7 */
label_80617074:;
    mem_write32(cpu, cpu->gpr[8] + (u32)(s32)376, cpu->gpr[7]);   /* stw r7,376(r8) */
label_80617078:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r3) */
label_8061707C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)376);   /* lwz r0,376(r8) */
label_80617080:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_80617084:;
    goto label_80617120;   /* b 0x80617120 */
label_80617088:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r8,376(r2) */
label_8061708C:;
    cpu->gpr[6] = 37u;   /* li r6,37 */
label_80617090:;
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_80617094:;
    cpu->gpr[0] = 97u;   /* li r0,97 */
label_80617098:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)376);   /* lwz r7,376(r8) */
label_8061709C:;
    { u32 rot = tls_rotl32(cpu->gpr[4], 8u);
      cpu->gpr[7] = (cpu->gpr[7] & 0xFFFFF0FFu) | (rot & 0x00000F00u); }   /* rlwimi r7, r4, 8, 20, 23 */
label_806170A0:;
    { u32 rot = tls_rotl32(cpu->gpr[5], 12u);
      cpu->gpr[7] = (cpu->gpr[7] & 0xFFFF0FFFu) | (rot & 0x0000F000u); }   /* rlwimi r7, r5, 12, 16, 19 */
label_806170A4:;
    { u32 rot = tls_rotl32(cpu->gpr[6], 24u);
      cpu->gpr[7] = (cpu->gpr[7] & 0x00FFFFFFu) | (rot & 0xFF000000u); }   /* rlwimi r7, r6, 24, 0, 7 */
label_806170A8:;
    mem_write32(cpu, cpu->gpr[8] + (u32)(s32)376, cpu->gpr[7]);   /* stw r7,376(r8) */
label_806170AC:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r3) */
label_806170B0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)376);   /* lwz r0,376(r8) */
label_806170B4:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_806170B8:;
    goto label_80617120;   /* b 0x80617120 */
label_806170BC:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r8,376(r2) */
label_806170C0:;
    cpu->gpr[6] = 38u;   /* li r6,38 */
label_806170C4:;
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_806170C8:;
    cpu->gpr[0] = 97u;   /* li r0,97 */
label_806170CC:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)380);   /* lwz r7,380(r8) */
label_806170D0:;
    { u32 rot = tls_rotl32(cpu->gpr[4], 0u);
      cpu->gpr[7] = (cpu->gpr[7] & 0xFFFFFFF0u) | (rot & 0x0000000Fu); }   /* rlwimi r7, r4, 0, 28, 31 */
label_806170D4:;
    { u32 rot = tls_rotl32(cpu->gpr[5], 4u);
      cpu->gpr[7] = (cpu->gpr[7] & 0xFFFFFF0Fu) | (rot & 0x000000F0u); }   /* rlwimi r7, r5, 4, 24, 27 */
label_806170D8:;
    { u32 rot = tls_rotl32(cpu->gpr[6], 24u);
      cpu->gpr[7] = (cpu->gpr[7] & 0x00FFFFFFu) | (rot & 0xFF000000u); }   /* rlwimi r7, r6, 24, 0, 7 */
label_806170DC:;
    mem_write32(cpu, cpu->gpr[8] + (u32)(s32)380, cpu->gpr[7]);   /* stw r7,380(r8) */
label_806170E0:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r3) */
label_806170E4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)380);   /* lwz r0,380(r8) */
label_806170E8:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_806170EC:;
    goto label_80617120;   /* b 0x80617120 */
label_806170F0:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r8,376(r2) */
label_806170F4:;
    cpu->gpr[6] = 38u;   /* li r6,38 */
label_806170F8:;
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_806170FC:;
    cpu->gpr[0] = 97u;   /* li r0,97 */
label_80617100:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)380);   /* lwz r7,380(r8) */
label_80617104:;
    { u32 rot = tls_rotl32(cpu->gpr[4], 8u);
      cpu->gpr[7] = (cpu->gpr[7] & 0xFFFFF0FFu) | (rot & 0x00000F00u); }   /* rlwimi r7, r4, 8, 20, 23 */
label_80617108:;
    { u32 rot = tls_rotl32(cpu->gpr[5], 12u);
      cpu->gpr[7] = (cpu->gpr[7] & 0xFFFF0FFFu) | (rot & 0x0000F000u); }   /* rlwimi r7, r5, 12, 16, 19 */
label_8061710C:;
    { u32 rot = tls_rotl32(cpu->gpr[6], 24u);
      cpu->gpr[7] = (cpu->gpr[7] & 0x00FFFFFFu) | (rot & 0xFF000000u); }   /* rlwimi r7, r6, 24, 0, 7 */
label_80617110:;
    mem_write32(cpu, cpu->gpr[8] + (u32)(s32)380, cpu->gpr[7]);   /* stw r7,380(r8) */
label_80617114:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r3) */
label_80617118:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)380);   /* lwz r0,380(r8) */
label_8061711C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_80617120:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r3,376(r2) */
label_80617124:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80617128:;
    mem_write16(cpu, cpu->gpr[3] + (u32)(s32)2, (u16)cpu->gpr[0]);   /* sth r0,2(r3) */
label_8061712C:;
    return cpu->lr;   /* blr */
}
