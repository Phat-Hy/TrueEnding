/* Port of fn_80396F44 (0x80396F44, game_system_net_login.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80396F44  tls_native_fn_80396F44  pc  none   # returns cpu->lr (4 columns)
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

u32 tls_native_fn_80396F44(CPUState* cpu) {
label_80396F44:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-64; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -64(r1) */
label_80396F48:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80396F4C:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)316);   /* lwz r5,316(r4) */
label_80396F50:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r1) */
label_80396F54:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_80396F58:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)16; for (u32 k = 20u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 20u), cpu->gpr[k]); }   /* stmw r20, 16(r1) */
label_80396F5C:;
    cpu->gpr[21] = cpu->gpr[3];   /* or r21, r3, r3 */
label_80396F60:;
    cpu->gpr[22] = cpu->gpr[4];   /* or r22, r4, r4 */
label_80396F64:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80396F9C;   /* 12, 2, 0x80396F9C */
label_80396F68:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25232);   /* lwz r3,-25232(r13) */
label_80396F6C:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80396F70:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80396F9C;   /* 12, 2, 0x80396F9C */
label_80396F74:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)22164);   /* lwz r0,22164(r3) */
label_80396F78:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80396F7C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80396F88;   /* 12, 2, 0x80396F88 */
label_80396F80:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[5], 31) & 0x00000001u;   /* rlwinm r0, r5, 31, 31, 31 */
label_80396F84:;
    goto label_80396F8C;   /* b 0x80396F8C */
label_80396F88:;
    cpu->gpr[0] = cpu->gpr[5] & 0x00000001u;   /* rlwinm r0,r5,0,31,31 */
label_80396F8C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80396F90:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80396F9C;   /* 4, 2, 0x80396F9C */
label_80396F94:;
    cpu->gpr[3] = 4294967295u;   /* li r3,-1 */
label_80396F98:;
    goto label_80397294;   /* b 0x80397294 */
label_80396F9C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25232);   /* lwz r3,-25232(r13) */
label_80396FA0:;
    cpu->gpr[4] = 27u;   /* li r4,27 */
label_80396FA4:;
    cpu->lr = 0x80396FA8u;   /* continuation of the call at 80396FA4 */
    return 0x80370174u;
label_80397294:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)16; for (u32 k = 20u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 20u)); }   /* lmw r20, 16(r1) */
label_80397298:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r0,68(r1) */
label_8039729C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_803972A0:;
    cpu->gpr[1] = cpu->gpr[1] + 64u;   /* addi r1,r1,64 */
label_803972A4:;
    return cpu->lr;   /* blr */
}
