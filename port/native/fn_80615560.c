/* Port of GXCopyTex (0x80615560, recomp/native/80615560_GXCopyTex.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80615560  tls_native_fn_80615560  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80615560(CPUState* cpu) {
    goto label_80615560;   /* the region is a graph: enter at the row's pc */
label_80615560:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80615564:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80615594;   /* 12, 2, 0x80615594 */
label_80615568:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r7,376(r2) */
label_8061556C:;
    cpu->gpr[5] = 0xCC010000u;   /* lis r5,-13311 */
label_80615570:;
    cpu->gpr[0] = 97u;   /* li r0,97 */
label_80615574:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)552);   /* lwz r6,552(r7) */
label_80615578:;
    mem_write8(cpu, cpu->gpr[5] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r5) */
label_8061557C:;
    cpu->gpr[6] = cpu->gpr[6] | 0x0000000Fu;   /* ori r6, r6, 0x000F */
label_80615580:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)-32768, cpu->gpr[6]);   /* stw r6,-32768(r5) */
label_80615584:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)544);   /* lwz r6,544(r7) */
label_80615588:;
    mem_write8(cpu, cpu->gpr[5] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r5) */
label_8061558C:;
    cpu->gpr[0] = cpu->gpr[6] & 0xFFFFFFFCu;   /* rlwinm r0,r6,0,0,29 */
label_80615590:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r5) */
label_80615594:;
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r9,376(r2) */
label_80615598:;
    cpu->gpr[11] = 0u;   /* li r11,0 */
label_8061559C:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[9] + (u32)(s32)592);   /* lbz r0,592(r9) */
label_806155A0:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[9] + (u32)(s32)556);   /* lwz r6,556(r9) */
label_806155A4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_806155A8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806155C4;   /* 12, 2, 0x806155C4 */
label_806155AC:;
    cpu->gpr[0] = cpu->gpr[6] & 0x00000007u;   /* rlwinm r0,r6,0,29,31 */
label_806155B0:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0003 */
label_806155B4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806155C4;   /* 12, 2, 0x806155C4 */
label_806155B8:;
    cpu->gpr[0] = 3u;   /* li r0,3 */
label_806155BC:;
    cpu->gpr[11] = 1u;   /* li r11,1 */
label_806155C0:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 0u);
      cpu->gpr[6] = (cpu->gpr[6] & 0xFFFFFFF8u) | (rot & 0x00000007u); }   /* rlwimi r6, r0, 0, 29, 31 */
label_806155C4:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_806155C8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806155D8;   /* 4, 2, 0x806155D8 */
label_806155CC:;
    cpu->gpr[0] = cpu->gpr[6] & 0x00000007u;   /* rlwinm r0,r6,0,29,31 */
label_806155D0:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0003 */
label_806155D4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806155EC;   /* 4, 2, 0x806155EC */
label_806155D8:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[6], 26) & 0x00000001u;   /* rlwinm r0, r6, 26, 31, 31 */
label_806155DC:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0001 */
label_806155E0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806155EC;   /* 4, 2, 0x806155EC */
label_806155E4:;
    cpu->gpr[11] = 1u;   /* li r11,1 */
label_806155E8:;
    cpu->gpr[6] = cpu->gpr[6] & 0xFFFFFFBFu;   /* rlwinm r6,r6,0,26,24 */
label_806155EC:;
    { s32 val_a = (s32)(cpu->gpr[11]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r11, 0 */
label_806155F0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80615604;   /* 12, 2, 0x80615604 */
label_806155F4:;
    cpu->gpr[5] = 0xCC010000u;   /* lis r5,-13311 */
label_806155F8:;
    cpu->gpr[0] = 97u;   /* li r0,97 */
label_806155FC:;
    mem_write8(cpu, cpu->gpr[5] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r5) */
label_80615600:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)-32768, cpu->gpr[6]);   /* stw r6,-32768(r5) */
label_80615604:;
    cpu->gpr[7] = 0xCC010000u;   /* lis r7,-13311 */
label_80615608:;
    cpu->gpr[8] = 97u;   /* li r8,97 */
label_8061560C:;
    mem_write8(cpu, cpu->gpr[7] + (u32)(s32)-32768, (u8)cpu->gpr[8]);   /* stb r8,-32768(r7) */
label_80615610:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80615614:;
    cpu->gpr[10] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r10,376(r2) */
label_80615618:;
    { u32 rot = tls_rotl32(cpu->gpr[3], 27u);
      cpu->gpr[5] = (cpu->gpr[5] & 0xFF000000u) | (rot & 0x00FFFFFFu); }   /* rlwimi r5, r3, 27, 8, 31 */
label_8061561C:;
    cpu->gpr[3] = 75u;   /* li r3,75 */
label_80615620:;
    cpu->gpr[0] = 82u;   /* li r0,82 */
label_80615624:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[10] + (u32)(s32)576);   /* lwz r6,576(r10) */
label_80615628:;
    { u32 rot = tls_rotl32(cpu->gpr[3], 24u);
      cpu->gpr[5] = (cpu->gpr[5] & 0x00FFFFFFu) | (rot & 0xFF000000u); }   /* rlwimi r5, r3, 24, 0, 7 */
label_8061562C:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)-32768, cpu->gpr[6]);   /* stw r6,-32768(r7) */
label_80615630:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80615634:;
    mem_write8(cpu, cpu->gpr[7] + (u32)(s32)-32768, (u8)cpu->gpr[8]);   /* stb r8,-32768(r7) */
label_80615638:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[10] + (u32)(s32)580);   /* lwz r3,580(r10) */
label_8061563C:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)-32768, cpu->gpr[3]);   /* stw r3,-32768(r7) */
label_80615640:;
    mem_write8(cpu, cpu->gpr[7] + (u32)(s32)-32768, (u8)cpu->gpr[8]);   /* stb r8,-32768(r7) */
label_80615644:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[10] + (u32)(s32)584);   /* lwz r3,584(r10) */
label_80615648:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)-32768, cpu->gpr[3]);   /* stw r3,-32768(r7) */
label_8061564C:;
    mem_write8(cpu, cpu->gpr[7] + (u32)(s32)-32768, (u8)cpu->gpr[8]);   /* stb r8,-32768(r7) */
label_80615650:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)-32768, cpu->gpr[5]);   /* stw r5,-32768(r7) */
label_80615654:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[10] + (u32)(s32)588);   /* lwz r3,588(r10) */
label_80615658:;
    { u32 rot = tls_rotl32(cpu->gpr[4], 11u);
      cpu->gpr[3] = (cpu->gpr[3] & 0xFFFFF7FFu) | (rot & 0x00000800u); }   /* rlwimi r3, r4, 11, 20, 20 */
label_8061565C:;
    cpu->gpr[3] = cpu->gpr[3] & 0xFFFFBFFFu;   /* rlwinm r3,r3,0,18,16 */
label_80615660:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 24u);
      cpu->gpr[3] = (cpu->gpr[3] & 0x00FFFFFFu) | (rot & 0xFF000000u); }   /* rlwimi r3, r0, 24, 0, 7 */
label_80615664:;
    mem_write32(cpu, cpu->gpr[10] + (u32)(s32)588, cpu->gpr[3]);   /* stw r3,588(r10) */
label_80615668:;
    mem_write8(cpu, cpu->gpr[7] + (u32)(s32)-32768, (u8)cpu->gpr[8]);   /* stb r8,-32768(r7) */
label_8061566C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[10] + (u32)(s32)588);   /* lwz r0,588(r10) */
label_80615670:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r7) */
label_80615674:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80615690;   /* 12, 2, 0x80615690 */
label_80615678:;
    mem_write8(cpu, cpu->gpr[7] + (u32)(s32)-32768, (u8)cpu->gpr[8]);   /* stb r8,-32768(r7) */
label_8061567C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[10] + (u32)(s32)552);   /* lwz r0,552(r10) */
label_80615680:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r7) */
label_80615684:;
    mem_write8(cpu, cpu->gpr[7] + (u32)(s32)-32768, (u8)cpu->gpr[8]);   /* stb r8,-32768(r7) */
label_80615688:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[10] + (u32)(s32)544);   /* lwz r0,544(r10) */
label_8061568C:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r7) */
label_80615690:;
    { s32 val_a = (s32)(cpu->gpr[11]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r11, 0 */
label_80615694:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806156AC;   /* 12, 2, 0x806156AC */
label_80615698:;
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_8061569C:;
    cpu->gpr[0] = 97u;   /* li r0,97 */
label_806156A0:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r3) */
label_806156A4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[9] + (u32)(s32)556);   /* lwz r0,556(r9) */
label_806156A8:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_806156AC:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_806156B0:;
    mem_write16(cpu, cpu->gpr[9] + (u32)(s32)2, (u16)cpu->gpr[0]);   /* sth r0,2(r9) */
label_806156B4:;
    return cpu->lr;   /* blr */
}
