/* Port of fn_806168C0 (0x806168C0, recomp/native/806168C0_fn_806168C0.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x806168C0  tls_native_fn_806168C0  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_806168C0(CPUState* cpu) {
    goto label_806168C0;   /* the region is a graph: enter at the row's pc */
label_806168C0:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r8,376(r2) */
label_806168C4:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[3], 2) & 0xFFFFFFFCu;   /* rlwinm r6, r3, 2, 0, 29 */
label_806168C8:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_806168CC:;
    cpu->gpr[7] = cpu->gpr[8] + cpu->gpr[6];   /* add r7, r8, r6 */
label_806168D0:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)264);   /* lwz r6,264(r7) */
label_806168D4:;
    { u32 rot = tls_rotl32(cpu->gpr[4], 17u);
      cpu->gpr[6] = (cpu->gpr[6] & 0xFFFDFFFFu) | (rot & 0x00020000u); }   /* rlwimi r6, r4, 17, 14, 14 */
label_806168D8:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)264, cpu->gpr[6]);   /* stw r6,264(r7) */
label_806168DC:;
    { u32 sh = cpu->gpr[3] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[0] << sh); }   /* slw r0, r0, r3 */
label_806168E0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)296);   /* lwz r3,296(r7) */
label_806168E4:;
    { u32 rot = tls_rotl32(cpu->gpr[5], 17u);
      cpu->gpr[3] = (cpu->gpr[3] & 0xFFFDFFFFu) | (rot & 0x00020000u); }   /* rlwimi r3, r5, 17, 14, 14 */
label_806168E8:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)296, cpu->gpr[3]);   /* stw r3,296(r7) */
label_806168EC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)1508);   /* lwz r3,1508(r8) */
label_806168F0:;
    cpu->gpr[0] = cpu->gpr[3] & cpu->gpr[0];   /* and. r0, r3, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806168F4:;
    if ((cpu->cr & 0x20000000u) != 0u) return cpu->lr;   /* 12, 2 */
label_806168F8:;
    cpu->gpr[4] = 0xCC010000u;   /* lis r4,-13311 */
label_806168FC:;
    cpu->gpr[5] = 97u;   /* li r5,97 */
label_80616900:;
    mem_write8(cpu, cpu->gpr[4] + (u32)(s32)-32768, (u8)cpu->gpr[5]);   /* stb r5,-32768(r4) */
label_80616904:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80616908:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)264);   /* lwz r3,264(r7) */
label_8061690C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)-32768, cpu->gpr[3]);   /* stw r3,-32768(r4) */
label_80616910:;
    mem_write8(cpu, cpu->gpr[4] + (u32)(s32)-32768, (u8)cpu->gpr[5]);   /* stb r5,-32768(r4) */
label_80616914:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)296);   /* lwz r3,296(r7) */
label_80616918:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)-32768, cpu->gpr[3]);   /* stw r3,-32768(r4) */
label_8061691C:;
    mem_write16(cpu, cpu->gpr[8] + (u32)(s32)2, (u16)cpu->gpr[0]);   /* sth r0,2(r8) */
label_80616920:;
    return cpu->lr;   /* blr */
}
