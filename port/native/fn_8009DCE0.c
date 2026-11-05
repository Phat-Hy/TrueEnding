/* Port of reticle_updateTargetNodes (0x8009DCE0, game_reticle.c) - 2 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8009DDB4  tls_native_fn_8009DDB4  pc  none   # region, 4 columns
// PORT-ROW: 0x8009DDC4  tls_native_fn_8009DDC4  pc  none   # region, 4 columns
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

u32 tls_native_fn_8009DDB4(CPUState* cpu) {
label_8009DDB4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009DDB8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DDD0;   /* 4, 2, 0x8009DDD0 */
label_8009DDBC:;
    cpu->gpr[3] = cpu->gpr[22] + 32u;   /* addi r3,r22,32 */
label_8009DDC0:;
    cpu->lr = 0x8009DDC4u;   /* continuation of the call at 8009DDC0 */
    return 0x80473EFCu;
label_8009DDD0:;
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r24, 0 */
label_8009DDD4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DDE0;   /* 12, 2, 0x8009DDE0 */
label_8009DDD8:;
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[23] + (u32)(s32)4);   /* lwz r21,4(r23) */
label_8009DDDC:;
    goto label_8009DDF8;   /* b 0x8009DDF8 */
label_8009DDE0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)4);   /* lwz r0,4(r29) */
label_8009DDE4:;
    cpu->gpr[3] = cpu->gpr[0] + cpu->gpr[25];   /* add r3, r0, r25 */
label_8009DDE8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r3,8(r3) */
label_8009DDEC:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009DDF0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DDF8;   /* 12, 2, 0x8009DDF8 */
label_8009DDF4:;
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r21,4(r3) */
label_8009DDF8:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(11u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 11 */
label_8009DDFC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DE18;   /* 4, 2, 0x8009DE18 */
label_8009DE00:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_8009DE04:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)40);   /* lwz r0,40(r3) */
label_8009DE08:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009DE0C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DE18;   /* 12, 2, 0x8009DE18 */
label_8009DE10:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_8009DE14:;
    cpu->gpr[21] = cpu->gpr[3] + 64u;   /* addi r21,r3,64 */
label_8009DE18:;
    { s32 val_a = (s32)(cpu->gpr[21]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r21, 0 */
label_8009DE1C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DE28;   /* 4, 2, 0x8009DE28 */
label_8009DE20:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_8009DE24:;
    cpu->gpr[21] = cpu->gpr[3] + 16u;   /* addi r21,r3,16 */
label_8009DE28:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
label_8009DE2C:;
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
label_8009DE30:;
    cpu->gpr[5] = cpu->gpr[21];   /* or r5, r21, r21 */
label_8009DE34:;
    cpu->lr = 0x8009DE38u;   /* continuation of the call at 8009DE34 */
    return 0x800763C0u;
}

u32 tls_native_fn_8009DDC4(CPUState* cpu) {
label_8009DDC4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 3 */
label_8009DDC8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DDD0;   /* 4, 2, 0x8009DDD0 */
label_8009DDCC:;
    cpu->gpr[24] = 1u;   /* li r24,1 */
label_8009DDD0:;
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r24, 0 */
label_8009DDD4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DDE0;   /* 12, 2, 0x8009DDE0 */
label_8009DDD8:;
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[23] + (u32)(s32)4);   /* lwz r21,4(r23) */
label_8009DDDC:;
    goto label_8009DDF8;   /* b 0x8009DDF8 */
label_8009DDE0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)4);   /* lwz r0,4(r29) */
label_8009DDE4:;
    cpu->gpr[3] = cpu->gpr[0] + cpu->gpr[25];   /* add r3, r0, r25 */
label_8009DDE8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r3,8(r3) */
label_8009DDEC:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009DDF0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DDF8;   /* 12, 2, 0x8009DDF8 */
label_8009DDF4:;
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r21,4(r3) */
label_8009DDF8:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(11u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 11 */
label_8009DDFC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DE18;   /* 4, 2, 0x8009DE18 */
label_8009DE00:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_8009DE04:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)40);   /* lwz r0,40(r3) */
label_8009DE08:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009DE0C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DE18;   /* 12, 2, 0x8009DE18 */
label_8009DE10:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_8009DE14:;
    cpu->gpr[21] = cpu->gpr[3] + 64u;   /* addi r21,r3,64 */
label_8009DE18:;
    { s32 val_a = (s32)(cpu->gpr[21]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r21, 0 */
label_8009DE1C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DE28;   /* 4, 2, 0x8009DE28 */
label_8009DE20:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_8009DE24:;
    cpu->gpr[21] = cpu->gpr[3] + 16u;   /* addi r21,r3,16 */
label_8009DE28:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
label_8009DE2C:;
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
label_8009DE30:;
    cpu->gpr[5] = cpu->gpr[21];   /* or r5, r21, r21 */
label_8009DE34:;
    cpu->lr = 0x8009DE38u;   /* continuation of the call at 8009DE34 */
    return 0x800763C0u;
}
