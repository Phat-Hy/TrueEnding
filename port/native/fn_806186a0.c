/* Port of GXSetIndTexCoordScale (0x806186a0, recomp/native/806186a0_GXSetIndTexCoordScale.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x806186A0  tls_native_fn_806186A0  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_806186A0(CPUState* cpu) {
    goto label_806186A0;   /* the region is a graph: enter at the row's pc */
label_806186A0:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(5u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 5 */
label_806186A4:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_806186E4;   /* 4, 0, 0x806186E4 */
label_806186A8:;
    cpu->gpr[5] = 0xCC010000u;   /* lis r5,-13311 */
label_806186AC:;
    cpu->gpr[0] = 8u;   /* li r0,8 */
label_806186B0:;
    mem_write8(cpu, cpu->gpr[5] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r5) */
label_806186B4:;
    cpu->gpr[0] = 48u;   /* li r0,48 */
label_806186B8:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r6,376(r2) */
label_806186BC:;
    cpu->gpr[3] = 16u;   /* li r3,16 */
label_806186C0:;
    mem_write8(cpu, cpu->gpr[5] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r5) */
label_806186C4:;
    cpu->gpr[0] = 4120u;   /* li r0,4120 */
label_806186C8:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)128);   /* lwz r4,128(r6) */
label_806186CC:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)-32768, cpu->gpr[4]);   /* stw r4,-32768(r5) */
label_806186D0:;
    mem_write8(cpu, cpu->gpr[5] + (u32)(s32)-32768, (u8)cpu->gpr[3]);   /* stb r3,-32768(r5) */
label_806186D4:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r5) */
label_806186D8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)128);   /* lwz r0,128(r6) */
label_806186DC:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r5) */
label_806186E0:;
    goto label_8061871C;   /* b 0x8061871C */
label_806186E4:;
    cpu->gpr[5] = 0xCC010000u;   /* lis r5,-13311 */
label_806186E8:;
    cpu->gpr[0] = 8u;   /* li r0,8 */
label_806186EC:;
    mem_write8(cpu, cpu->gpr[5] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r5) */
label_806186F0:;
    cpu->gpr[0] = 64u;   /* li r0,64 */
label_806186F4:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r6,376(r2) */
label_806186F8:;
    cpu->gpr[3] = 16u;   /* li r3,16 */
label_806186FC:;
    mem_write8(cpu, cpu->gpr[5] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r5) */
label_80618700:;
    cpu->gpr[0] = 4121u;   /* li r0,4121 */
label_80618704:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)132);   /* lwz r4,132(r6) */
label_80618708:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)-32768, cpu->gpr[4]);   /* stw r4,-32768(r5) */
label_8061870C:;
    mem_write8(cpu, cpu->gpr[5] + (u32)(s32)-32768, (u8)cpu->gpr[3]);   /* stb r3,-32768(r5) */
label_80618710:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r5) */
label_80618714:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)132);   /* lwz r0,132(r6) */
label_80618718:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r5) */
label_8061871C:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_80618720:;
    mem_write16(cpu, cpu->gpr[6] + (u32)(s32)2, (u16)cpu->gpr[0]);   /* sth r0,2(r6) */
label_80618724:;
    return cpu->lr;   /* blr */
}
