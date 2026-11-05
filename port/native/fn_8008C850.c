/* Port of fn_8008C850 (0x8008C850, game_minimap.c) - 2 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 2 pieces are REFUSED rather than approximated. A piece that contains a branch is emitted as a
 * REGION (5c.46 AP-DH): the whole instruction set every path reaches, rendered as C control flow,
 * with each exit the body's own hand-over - so one row covers a piece that can end at any one of
 * several calls, or at a call on one path and its own return on another.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x8008C89C  tls_native_fn_8008C89C  pc  none   # region, 4 columns
// PORT-ROW: 0x8008C8CC  tls_native_fn_8008C8CC  pc  none   # region, 4 columns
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

u32 tls_native_fn_8008C89C(CPUState* cpu) {
label_8008C89C:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8008C8A0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8008C8B4;   /* 12, 2, 0x8008C8B4 */
label_8008C8A4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lwz r0,4(r27) */
label_8008C8A8:;
    cpu->gpr[0] = cpu->gpr[0] | 0x00000010u;   /* ori r0, r0, 0x0010 */
label_8008C8AC:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r27) */
label_8008C8B0:;
    goto label_8008C8C0;   /* b 0x8008C8C0 */
label_8008C8B4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lwz r0,4(r27) */
label_8008C8B8:;
    cpu->gpr[0] = cpu->gpr[0] | 0x00000020u;   /* ori r0, r0, 0x0020 */
label_8008C8BC:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r27) */
label_8008C8C0:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_8008C8C4:;
    cpu->gpr[4] = 21u;   /* li r4,21 */
label_8008C8C8:;
    cpu->lr = 0x8008C8CCu;   /* continuation of the call at 8008C8C8 */
    return 0x80080528u;
}

u32 tls_native_fn_8008C8CC(CPUState* cpu) {
label_8008C8CC:;
    cpu->gpr[0] = 0u - cpu->gpr[3];   /* neg r0, r3 */
label_8008C8D0:;
    cpu->gpr[0] = cpu->gpr[0] | cpu->gpr[3];   /* or r0, r0, r3 */
label_8008C8D4:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm. r0, r0, 1, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8008C8D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8008C8E8;   /* 12, 2, 0x8008C8E8 */
label_8008C8DC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)4);   /* lwz r0,4(r27) */
label_8008C8E0:;
    cpu->gpr[0] = cpu->gpr[0] | 0x00002000u;   /* ori r0, r0, 0x2000 */
label_8008C8E4:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r27) */
label_8008C8E8:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_8008C8EC:;
    cpu->gpr[4] = 20u;   /* li r4,20 */
label_8008C8F0:;
    cpu->lr = 0x8008C8F4u;   /* continuation of the call at 8008C8F0 */
    return 0x80080528u;
}
