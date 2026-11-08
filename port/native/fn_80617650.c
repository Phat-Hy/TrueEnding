/* Port of GXSetTevKColorSel (0x80617650, recomp/native/80617650_GXSetTevKColorSel.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80617650  tls_native_fn_80617650  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80617650(CPUState* cpu) {
    goto label_80617650;   /* the region is a graph: enter at the row's pc */
label_80617650:;
    cpu->gpr[0] = cpu->gpr[3] & 0x00000001u;   /* rlwinm. r0,r3,0,31,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80617654:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r5,376(r2) */
label_80617658:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 1) & 0xFFFFFFFCu;   /* rlwinm r0, r3, 1, 0, 29 */
label_8061765C:;
    cpu->gpr[3] = cpu->gpr[5] + cpu->gpr[0];   /* add r3, r5, r0 */
label_80617660:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80617674;   /* 12, 2, 0x80617674 */
label_80617664:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)512);   /* lwz r0,512(r3) */
label_80617668:;
    { u32 rot = tls_rotl32(cpu->gpr[4], 14u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xFFF83FFFu) | (rot & 0x0007C000u); }   /* rlwimi r0, r4, 14, 13, 17 */
label_8061766C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)512, cpu->gpr[0]);   /* stw r0,512(r3) */
label_80617670:;
    goto label_80617680;   /* b 0x80617680 */
label_80617674:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)512);   /* lwz r0,512(r3) */
label_80617678:;
    { u32 rot = tls_rotl32(cpu->gpr[4], 4u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xFFFFFE0Fu) | (rot & 0x000001F0u); }   /* rlwimi r0, r4, 4, 23, 27 */
label_8061767C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)512, cpu->gpr[0]);   /* stw r0,512(r3) */
label_80617680:;
    cpu->gpr[4] = 0xCC010000u;   /* lis r4,-13311 */
label_80617684:;
    cpu->gpr[0] = 97u;   /* li r0,97 */
label_80617688:;
    mem_write8(cpu, cpu->gpr[4] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r4) */
label_8061768C:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80617690:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)512);   /* lwz r3,512(r3) */
label_80617694:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)-32768, cpu->gpr[3]);   /* stw r3,-32768(r4) */
label_80617698:;
    mem_write16(cpu, cpu->gpr[5] + (u32)(s32)2, (u16)cpu->gpr[0]);   /* sth r0,2(r5) */
label_8061769C:;
    return cpu->lr;   /* blr */
}
