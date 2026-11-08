/* Port of GXSetTevIndTile (0x806174C0, recomp/native/806174C0_GXSetTevIndTile.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x806174C0  tls_native_fn_806174C0  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_806174C0(CPUState* cpu) {
    goto label_806174C0;   /* the region is a graph: enter at the row's pc */
label_806174C0:;
    cpu->gpr[10] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r10,376(r2) */
label_806174C4:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r3, 2, 0, 29 */
label_806174C8:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 1 */
label_806174CC:;
    cpu->gpr[9] = cpu->gpr[10] + cpu->gpr[0];   /* add r9, r10, r0 */
label_806174D0:;
    cpu->gpr[11] = mem_read32(cpu, cpu->gpr[9] + (u32)(s32)448);   /* lwz r11,448(r9) */
label_806174D4:;
    { u32 rot = tls_rotl32(cpu->gpr[4], 18u);
      cpu->gpr[11] = (cpu->gpr[11] & 0xFFFBFFFFu) | (rot & 0x00040000u); }   /* rlwimi r11, r4, 18, 13, 13 */
label_806174D8:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_806174E8;   /* 12, 1, 0x806174E8 */
label_806174DC:;
    { u32 rot = tls_rotl32(cpu->gpr[6], 20u);
      cpu->gpr[11] = (cpu->gpr[11] & 0xFFCFFFFFu) | (rot & 0x00300000u); }   /* rlwimi r11, r6, 20, 10, 11 */
label_806174E0:;
    { u32 rot = tls_rotl32(cpu->gpr[5], 16u);
      cpu->gpr[11] = (cpu->gpr[11] & 0xFFFCFFFFu) | (rot & 0x00030000u); }   /* rlwimi r11, r5, 16, 14, 15 */
label_806174E4:;
    goto label_806174F0;   /* b 0x806174F0 */
label_806174E8:;
    { u32 rot = tls_rotl32(cpu->gpr[4], 19u);
      cpu->gpr[11] = (cpu->gpr[11] & 0xFFCFFFFFu) | (rot & 0x00300000u); }   /* rlwimi r11, r4, 19, 10, 11 */
label_806174EC:;
    cpu->gpr[11] = cpu->gpr[11] | 0x00030000u;   /* oris r11, r11, 0x0003 */
label_806174F0:;
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_806174F4:;
    cpu->gpr[0] = 97u;   /* li r0,97 */
label_806174F8:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r3) */
label_806174FC:;
    { u32 rot = tls_rotl32(cpu->gpr[7], 19u);
      cpu->gpr[11] = (cpu->gpr[11] & 0xFFF7FFFFu) | (rot & 0x00080000u); }   /* rlwimi r11, r7, 19, 12, 12 */
label_80617500:;
    { u32 rot = tls_rotl32(cpu->gpr[8], 22u);
      cpu->gpr[11] = (cpu->gpr[11] & 0xFF3FFFFFu) | (rot & 0x00C00000u); }   /* rlwimi r11, r8, 22, 8, 9 */
label_80617504:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80617508:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[11]);   /* stw r11,-32768(r3) */
label_8061750C:;
    mem_write32(cpu, cpu->gpr[9] + (u32)(s32)448, cpu->gpr[11]);   /* stw r11,448(r9) */
label_80617510:;
    mem_write16(cpu, cpu->gpr[10] + (u32)(s32)2, (u16)cpu->gpr[0]);   /* sth r0,2(r10) */
label_80617514:;
    return cpu->lr;   /* blr */
}
