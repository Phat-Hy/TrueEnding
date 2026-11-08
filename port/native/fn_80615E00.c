/* Port of fn_80615E00 (0x80615E00, recomp/native/80615E00_fn_80615E00.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80615E00  tls_native_fn_80615E00  pc  none  yield:0x80615E8C   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80615E00(CPUState* cpu) {
    goto label_80615E00;   /* the region is a graph: enter at the row's pc */
label_80615E00:;
    { u32 val_a = (u32)(cpu->gpr[5]); u32 val_b = (u32)(60u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r5, 0x003C */
label_80615E04:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80615E44;   /* 12, 1, 0x80615E44 */
label_80615E08:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[8] = 0x807B0000u;   /* lis r8,-32645 */
label_80615E0C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[5], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r5, 2, 0, 29 */
label_80615E10:;
    cpu->gpr[8] = cpu->gpr[8] + 2968u;   /* addi r8,r8,2968 */
label_80615E14:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[8] + cpu->gpr[0]);   /* lwzx r8, r8, r0 */
label_80615E18:;
    cpu->ctr = cpu->gpr[8];   /* mtctr r8 */
label_80615E1C:;
    return cpu->ctr & ~3u;   /* bctr: the target is DATA-DEPENDENT - the chassis dispatches it, and lr is untouched (no link) */
label_80615E44:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80615E48:;
    cpu->gpr[10] = 0u;   /* li r10,0 */
label_80615E4C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[5]); u32 val_b = (u32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r5, 0x0006 */
label_80615E50:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80615E5C;   /* 12, 2, 0x80615E5C */
label_80615E54:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[5]); u32 val_b = (u32)(22u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r5, 0x0016 */
label_80615E58:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80615E64;   /* 4, 2, 0x80615E64 */
label_80615E5C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[11] = 64u;   /* li r11,64 */
label_80615E60:;
    goto label_80615E68;   /* b 0x80615E68 */
label_80615E64:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[11] = 32u;   /* li r11,32 */
label_80615E68:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[6]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r6, 0x0001 */
label_80615E6C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80615EF0;   /* 4, 2, 0x80615EF0 */
label_80615E70:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_80615E74:;
    cpu->gpr[12] = 0u;   /* li r12,0 */
label_80615E78:;
    { u32 sh = cpu->gpr[10] & 63u; cpu->gpr[8] = (sh > 31u) ? 0u : (cpu->gpr[5] << sh); }   /* slw r8, r5, r10 */
label_80615E7C:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[9] = (sh > 31u) ? 0u : (cpu->gpr[5] << sh); }   /* slw r9, r5, r0 */
label_80615E80:;
    cpu->ctr = cpu->gpr[7];   /* mtctr r7 */
label_80615E84:;
    { u32 val_a = (u32)(cpu->gpr[7]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r7, 0x0000 */
label_80615E88:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80615F1C;   /* 4, 1, 0x80615F1C */
label_80615E8C:;
    cpu->downcount -= 19u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[3] + cpu->gpr[8];   /* add r6, r3, r8 */
label_80615E90:;
    cpu->gpr[5] = cpu->gpr[4] + cpu->gpr[9];   /* add r5, r4, r9 */
label_80615E94:;
    cpu->gpr[6] = cpu->gpr[6] + 4294967295u;   /* addi r6,r6,-1 */
label_80615E98:;
    { u32 val_a = (u32)(cpu->gpr[3]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r3, 0x0001 */
label_80615E9C:;
    { u32 sh = cpu->gpr[10] & 63u; u32 value = cpu->gpr[6]; bool ca = false;
      if (sh > 31u) { cpu->gpr[6] = (value & 0x80000000u) ? 0xFFFFFFFFu : 0u; ca = (value & 0x80000000u) != 0; }
      else { cpu->gpr[6] = (u32)((s32)value >> sh); ca = sh == 0u ? false : ((value & 0x80000000u) && ((value << (32u - sh)) != 0)); }
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }   /* sraw r6, r6, r10 */
label_80615EA0:;
    cpu->gpr[5] = cpu->gpr[5] + 4294967295u;   /* addi r5,r5,-1 */
label_80615EA4:;
    cpu->gpr[6] = (u32)((s32)cpu->gpr[11] * (s32)cpu->gpr[6]);   /* mullw r6, r11, r6 */
label_80615EA8:;
    { u32 sh = cpu->gpr[0] & 63u; u32 value = cpu->gpr[5]; bool ca = false;
      if (sh > 31u) { cpu->gpr[5] = (value & 0x80000000u) ? 0xFFFFFFFFu : 0u; ca = (value & 0x80000000u) != 0; }
      else { cpu->gpr[5] = (u32)((s32)value >> sh); ca = sh == 0u ? false : ((value & 0x80000000u) && ((value << (32u - sh)) != 0)); }
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }   /* sraw r5, r5, r0 */
label_80615EAC:;
    cpu->gpr[5] = (u32)((s32)cpu->gpr[6] * (s32)cpu->gpr[5]);   /* mullw r5, r6, r5 */
label_80615EB0:;
    cpu->gpr[12] = cpu->gpr[12] + cpu->gpr[5];   /* add r12, r12, r5 */
label_80615EB4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80615EC0;   /* 4, 2, 0x80615EC0 */
label_80615EB8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r4, 0x0001 */
label_80615EBC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80615F1C;   /* 12, 2, 0x80615F1C */
label_80615EC0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[3]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r3, 0x0001 */
label_80615EC4:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_80615EC8:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80615ED0;   /* 4, 1, 0x80615ED0 */
label_80615ECC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[5] = tls_rotl32(cpu->gpr[3], 31) & 0x00007FFFu;   /* rlwinm r5, r3, 31, 17, 31 */
label_80615ED0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r4, 0x0001 */
label_80615ED4:;
    cpu->gpr[3] = cpu->gpr[5] & 0x0000FFFFu;   /* rlwinm r3,r5,0,16,31 */
label_80615ED8:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_80615EDC:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80615EE4;   /* 4, 1, 0x80615EE4 */
label_80615EE0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[5] = tls_rotl32(cpu->gpr[4], 31) & 0x00007FFFu;   /* rlwinm r5, r4, 31, 17, 31 */
label_80615EE4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[5] & 0x0000FFFFu;   /* rlwinm r4,r5,0,16,31 */
label_80615EE8:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80615E8Cu;   /* loop yield: hand the head back */
        goto label_80615E8C;
    }   /* 16, 0, 0x80615E8C */
label_80615EEC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80615F1C;   /* b 0x80615F1C */
label_80615EF0:;
    cpu->downcount -= 19u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 1u;   /* li r6,1 */
label_80615EF4:;
    { u32 sh = cpu->gpr[10] & 63u; cpu->gpr[5] = (sh > 31u) ? 0u : (cpu->gpr[6] << sh); }   /* slw r5, r6, r10 */
label_80615EF8:;
    cpu->gpr[5] = cpu->gpr[3] + cpu->gpr[5];   /* add r5, r3, r5 */
label_80615EFC:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[3] = (sh > 31u) ? 0u : (cpu->gpr[6] << sh); }   /* slw r3, r6, r0 */
label_80615F00:;
    cpu->gpr[5] = cpu->gpr[5] + 4294967295u;   /* addi r5,r5,-1 */
label_80615F04:;
    { u32 sh = cpu->gpr[10] & 63u; u32 value = cpu->gpr[5]; bool ca = false;
      if (sh > 31u) { cpu->gpr[5] = (value & 0x80000000u) ? 0xFFFFFFFFu : 0u; ca = (value & 0x80000000u) != 0; }
      else { cpu->gpr[5] = (u32)((s32)value >> sh); ca = sh == 0u ? false : ((value & 0x80000000u) && ((value << (32u - sh)) != 0)); }
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }   /* sraw r5, r5, r10 */
label_80615F08:;
    cpu->gpr[3] = cpu->gpr[4] + cpu->gpr[3];   /* add r3, r4, r3 */
label_80615F0C:;
    cpu->gpr[4] = (u32)((s32)cpu->gpr[11] * (s32)cpu->gpr[5]);   /* mullw r4, r11, r5 */
label_80615F10:;
    cpu->gpr[3] = cpu->gpr[3] + 4294967295u;   /* addi r3,r3,-1 */
label_80615F14:;
    { u32 sh = cpu->gpr[0] & 63u; u32 value = cpu->gpr[3]; bool ca = false;
      if (sh > 31u) { cpu->gpr[0] = (value & 0x80000000u) ? 0xFFFFFFFFu : 0u; ca = (value & 0x80000000u) != 0; }
      else { cpu->gpr[0] = (u32)((s32)value >> sh); ca = sh == 0u ? false : ((value & 0x80000000u) && ((value << (32u - sh)) != 0)); }
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }   /* sraw r0, r3, r0 */
label_80615F18:;
    cpu->gpr[12] = (u32)((s32)cpu->gpr[4] * (s32)cpu->gpr[0]);   /* mullw r12, r4, r0 */
label_80615F1C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[12];   /* or r3, r12, r12 */
label_80615F20:;
    return cpu->lr;   /* blr */
}
