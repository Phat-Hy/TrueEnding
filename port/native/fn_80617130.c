/* Port of fn_80617130 (0x80617130, recomp/native/80617130_fn_80617130.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80617130  tls_native_fn_80617130  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80617130(CPUState* cpu) {
    goto label_80617130;   /* the region is a graph: enter at the row's pc */
label_80617130:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(255u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 255 */
label_80617134:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8061713C;   /* 4, 2, 0x8061713C */
label_80617138:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8061713C:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(255u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 255 */
label_80617140:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80617148;   /* 4, 2, 0x80617148 */
label_80617144:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80617148:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8061714C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8061716C;   /* 12, 2, 0x8061716C */
label_80617150:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 1 */
label_80617154:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80617184;   /* 12, 2, 0x80617184 */
label_80617158:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 2 */
label_8061715C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8061719C;   /* 12, 2, 0x8061719C */
label_80617160:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 3 */
label_80617164:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806171B4;   /* 12, 2, 0x806171B4 */
label_80617168:;
    goto label_806171C8;   /* b 0x806171C8 */
label_8061716C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r3,376(r2) */
label_80617170:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)368);   /* lwz r0,368(r3) */
label_80617174:;
    { u32 rot = tls_rotl32(cpu->gpr[5], 0u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xFFFFFFF8u) | (rot & 0x00000007u); }   /* rlwimi r0, r5, 0, 29, 31 */
label_80617178:;
    { u32 rot = tls_rotl32(cpu->gpr[4], 3u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xFFFFFFC7u) | (rot & 0x00000038u); }   /* rlwimi r0, r4, 3, 26, 28 */
label_8061717C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)368, cpu->gpr[0]);   /* stw r0,368(r3) */
label_80617180:;
    goto label_806171C8;   /* b 0x806171C8 */
label_80617184:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r3,376(r2) */
label_80617188:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)368);   /* lwz r0,368(r3) */
label_8061718C:;
    { u32 rot = tls_rotl32(cpu->gpr[5], 6u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xFFFFFE3Fu) | (rot & 0x000001C0u); }   /* rlwimi r0, r5, 6, 23, 25 */
label_80617190:;
    { u32 rot = tls_rotl32(cpu->gpr[4], 9u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xFFFFF1FFu) | (rot & 0x00000E00u); }   /* rlwimi r0, r4, 9, 20, 22 */
label_80617194:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)368, cpu->gpr[0]);   /* stw r0,368(r3) */
label_80617198:;
    goto label_806171C8;   /* b 0x806171C8 */
label_8061719C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r3,376(r2) */
label_806171A0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)368);   /* lwz r0,368(r3) */
label_806171A4:;
    { u32 rot = tls_rotl32(cpu->gpr[5], 12u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xFFFF8FFFu) | (rot & 0x00007000u); }   /* rlwimi r0, r5, 12, 17, 19 */
label_806171A8:;
    { u32 rot = tls_rotl32(cpu->gpr[4], 15u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xFFFC7FFFu) | (rot & 0x00038000u); }   /* rlwimi r0, r4, 15, 14, 16 */
label_806171AC:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)368, cpu->gpr[0]);   /* stw r0,368(r3) */
label_806171B0:;
    goto label_806171C8;   /* b 0x806171C8 */
label_806171B4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r3,376(r2) */
label_806171B8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)368);   /* lwz r0,368(r3) */
label_806171BC:;
    { u32 rot = tls_rotl32(cpu->gpr[5], 18u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xFFE3FFFFu) | (rot & 0x001C0000u); }   /* rlwimi r0, r5, 18, 11, 13 */
label_806171C0:;
    { u32 rot = tls_rotl32(cpu->gpr[4], 21u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xFF1FFFFFu) | (rot & 0x00E00000u); }   /* rlwimi r0, r4, 21, 8, 10 */
label_806171C4:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)368, cpu->gpr[0]);   /* stw r0,368(r3) */
label_806171C8:;
    cpu->gpr[4] = 0xCC010000u;   /* lis r4,-13311 */
label_806171CC:;
    cpu->gpr[0] = 97u;   /* li r0,97 */
label_806171D0:;
    mem_write8(cpu, cpu->gpr[4] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r4) */
label_806171D4:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_806171D8:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r5,376(r2) */
label_806171DC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)368);   /* lwz r3,368(r5) */
label_806171E0:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)-32768, cpu->gpr[3]);   /* stw r3,-32768(r4) */
label_806171E4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)1532);   /* lwz r3,1532(r5) */
label_806171E8:;
    cpu->gpr[3] = cpu->gpr[3] | 0x00000003u;   /* ori r3, r3, 0x0003 */
label_806171EC:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)1532, cpu->gpr[3]);   /* stw r3,1532(r5) */
label_806171F0:;
    mem_write16(cpu, cpu->gpr[5] + (u32)(s32)2, (u16)cpu->gpr[0]);   /* sth r0,2(r5) */
label_806171F4:;
    return cpu->lr;   /* blr */
}
