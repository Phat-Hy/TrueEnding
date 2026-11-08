/* Port of fn_80615F30 (0x80615F30, recomp/native/80615F30_fn_80615F30.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80615F30  tls_native_fn_80615F30  pc  none  dyn   # piece 0 (indirect exit: the body returns the target it computes)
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

u32 tls_native_fn_80615F30(CPUState* cpu) {
    goto label_80615F30;   /* the region is a graph: enter at the row's pc */
label_80615F30:;
    { u32 val_a = (u32)(cpu->gpr[3]); u32 val_b = (u32)(60u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r3, 0x003C */
label_80615F34:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80615F74;   /* 12, 1, 0x80615F74 */
label_80615F38:;
    cpu->gpr[9] = 0x807B0000u;   /* lis r9,-32645 */
label_80615F3C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r3, 2, 0, 29 */
label_80615F40:;
    cpu->gpr[9] = cpu->gpr[9] + 3212u;   /* addi r9,r9,3212 */
label_80615F44:;
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[9] + cpu->gpr[0]);   /* lwzx r9, r9, r0 */
label_80615F48:;
    cpu->ctr = cpu->gpr[9];   /* mtctr r9 */
label_80615F4C:;
    return cpu->ctr & ~3u;   /* bctr: the target is DATA-DEPENDENT - the chassis dispatches it, and lr is untouched (no link) */
label_80615F74:;
    cpu->gpr[12] = 0u;   /* li r12,0 */
label_80615F78:;
    cpu->gpr[11] = 0u;   /* li r11,0 */
label_80615F7C:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80615F80:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80615F88;   /* 4, 2, 0x80615F88 */
label_80615F84:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_80615F88:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_80615F8C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80615F94;   /* 4, 2, 0x80615F94 */
label_80615F90:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_80615F94:;
    cpu->gpr[10] = 1u;   /* li r10,1 */
label_80615F98:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 6 */
label_80615F9C:;
    { u32 sh = cpu->gpr[11] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[10] << sh); }   /* slw r0, r10, r11 */
label_80615FA0:;
    cpu->gpr[9] = 0u;   /* li r9,0 */
label_80615FA4:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
label_80615FA8:;
    { u32 sh = cpu->gpr[12] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[10] << sh); }   /* slw r0, r10, r12 */
label_80615FAC:;
    cpu->gpr[4] = cpu->gpr[4] + 4294967295u;   /* addi r4,r4,-1 */
label_80615FB0:;
    { u32 sh = cpu->gpr[11] & 63u; u32 value = cpu->gpr[4]; bool ca = false;
      if (sh > 31u) { cpu->gpr[10] = (value & 0x80000000u) ? 0xFFFFFFFFu : 0u; ca = (value & 0x80000000u) != 0; }
      else { cpu->gpr[10] = (u32)((s32)value >> sh); ca = sh == 0u ? false : ((value & 0x80000000u) && ((value << (32u - sh)) != 0)); }
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }   /* sraw r10, r4, r11 */
label_80615FB4:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)0, cpu->gpr[10]);   /* stw r10,0(r6) */
label_80615FB8:;
    cpu->gpr[4] = cpu->gpr[5] + cpu->gpr[0];   /* add r4, r5, r0 */
label_80615FBC:;
    cpu->gpr[0] = cpu->gpr[4] + 4294967295u;   /* addi r0,r4,-1 */
label_80615FC0:;
    { u32 sh = cpu->gpr[12] & 63u; u32 value = cpu->gpr[0]; bool ca = false;
      if (sh > 31u) { cpu->gpr[0] = (value & 0x80000000u) ? 0xFFFFFFFFu : 0u; ca = (value & 0x80000000u) != 0; }
      else { cpu->gpr[0] = (u32)((s32)value >> sh); ca = sh == 0u ? false : ((value & 0x80000000u) && ((value << (32u - sh)) != 0)); }
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }   /* sraw r0, r0, r12 */
label_80615FC4:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r7) */
label_80615FC8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80615FD4;   /* 12, 2, 0x80615FD4 */
label_80615FCC:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(22u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 22 */
label_80615FD0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80615FD8;   /* 4, 2, 0x80615FD8 */
label_80615FD4:;
    cpu->gpr[9] = 1u;   /* li r9,1 */
label_80615FD8:;
    cpu->gpr[0] = 0u - cpu->gpr[9];   /* neg r0, r9 */
label_80615FDC:;
    cpu->gpr[0] = cpu->gpr[0] | cpu->gpr[9];   /* or r0, r0, r9 */
label_80615FE0:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r3, r0, 1, 31, 31 */
label_80615FE4:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_80615FE8:;
    mem_write32(cpu, cpu->gpr[8] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r8) */
label_80615FEC:;
    return cpu->lr;   /* blr */
}
