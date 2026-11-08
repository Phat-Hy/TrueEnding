/* Port of fn_80613890 (0x80613890, recomp/native/80613890_fn_80613890.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80613890  tls_native_fn_80613890  pc  none  yield:0x806138A8   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80613890(CPUState* cpu) {
    goto label_80613890;   /* the region is a graph: enter at the row's pc */
label_80613890:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r8,376(r2) */
label_80613894:;
    cpu->gpr[9] = 0u;   /* li r9,0 */
label_80613898:;
    cpu->gpr[6] = 8u;   /* li r6,8 */
label_8061389C:;
    cpu->gpr[5] = 0xCC010000u;   /* lis r5,-13311 */
label_806138A0:;
    cpu->gpr[10] = mem_read8(cpu, cpu->gpr[8] + (u32)(s32)1531);   /* lbz r10,1531(r8) */
label_806138A4:;
    cpu->gpr[7] = cpu->gpr[8];   /* or r7, r8, r8 */
label_806138A8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[10] & 0x00000001u;   /* rlwinm. r0,r10,0,31,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806138AC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806138EC;   /* 12, 2, 0x806138EC */
label_806138B0:;
    cpu->downcount -= 15u;   /* the chunk pays this on entry */
    mem_write8(cpu, cpu->gpr[5] + (u32)(s32)-32768, (u8)cpu->gpr[6]);   /* stb r6,-32768(r5) */
label_806138B4:;
    cpu->gpr[4] = cpu->gpr[9] | 0x00000070u;   /* ori r4, r9, 0x0070 */
label_806138B8:;
    cpu->gpr[3] = cpu->gpr[9] | 0x00000080u;   /* ori r3, r9, 0x0080 */
label_806138BC:;
    cpu->gpr[0] = cpu->gpr[9] | 0x00000090u;   /* ori r0, r9, 0x0090 */
label_806138C0:;
    mem_write8(cpu, cpu->gpr[5] + (u32)(s32)-32768, (u8)cpu->gpr[4]);   /* stb r4,-32768(r5) */
label_806138C4:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)28);   /* lwz r4,28(r7) */
label_806138C8:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)-32768, cpu->gpr[4]);   /* stw r4,-32768(r5) */
label_806138CC:;
    mem_write8(cpu, cpu->gpr[5] + (u32)(s32)-32768, (u8)cpu->gpr[6]);   /* stb r6,-32768(r5) */
label_806138D0:;
    mem_write8(cpu, cpu->gpr[5] + (u32)(s32)-32768, (u8)cpu->gpr[3]);   /* stb r3,-32768(r5) */
label_806138D4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)60);   /* lwz r3,60(r7) */
label_806138D8:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)-32768, cpu->gpr[3]);   /* stw r3,-32768(r5) */
label_806138DC:;
    mem_write8(cpu, cpu->gpr[5] + (u32)(s32)-32768, (u8)cpu->gpr[6]);   /* stb r6,-32768(r5) */
label_806138E0:;
    mem_write8(cpu, cpu->gpr[5] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r5) */
label_806138E4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)92);   /* lwz r0,92(r7) */
label_806138E8:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r5) */
label_806138EC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[10] = tls_rotl32(cpu->gpr[10], 31) & 0x7FFFFFFFu;   /* rlwinm. r10, r10, 31, 1, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[10]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806138F0:;
    cpu->gpr[9] = cpu->gpr[9] + 1u;   /* addi r9,r9,1 */
label_806138F4:;
    cpu->gpr[7] = cpu->gpr[7] + 4u;   /* addi r7,r7,4 */
label_806138F8:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x806138A8u;   /* loop yield: hand the head back */
        goto label_806138A8;
    }   /* 4, 2, 0x806138A8 */
label_806138FC:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_80613900:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80613904:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r3) */
label_80613908:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)1531, (u8)cpu->gpr[0]);   /* stb r0,1531(r8) */
label_8061390C:;
    return cpu->lr;   /* blr */
}
