/* Port of actor_validateIndex (0x80013DC4, game_actor.c) - 11 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80013DC4  tls_native_fn_80013DC4  pc  none   # returns cpu->lr (4 columns)
// PORT-ROW: 0x80013E0C  tls_native_fn_80013E0C  pc  none  0x80686EA4  0x80013E10
// PORT-ROW: 0x80013E10  tls_native_fn_80013E10  pc  none  ret:52
// PORT-ROW: 0x80013E84  tls_native_fn_80013E84  pc  none   # region, 4 columns
// PORT-ROW: 0x80013EAC  tls_native_fn_80013EAC  pc  none  0x80686EA4  0x80013EB0
// PORT-ROW: 0x80013EB0  tls_native_fn_80013EB0  pc  none   # region, 4 columns
// PORT-ROW: 0x80013EBC  tls_native_fn_80013EBC  pc  none  ret:52
// PORT-ROW: 0x80013EE4  tls_native_fn_80013EE4  pc  none  0x80686EA4  0x80013EE8
// PORT-ROW: 0x80013EE8  tls_native_fn_80013EE8  pc  none  ret:52
// PORT-ROW: 0x80013F18  tls_native_fn_80013F18  pc  none  ret:52
// PORT-ROW: 0x80013F30  tls_native_fn_80013F30  pc  none  ret:52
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

u32 tls_native_fn_80013DC4(CPUState* cpu) {
label_80013DC4:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-48; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -48(r1) */
label_80013DC8:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80013DCC:;
    cpu->gpr[5] = 0x80000000u;   /* lis r5,-32768 */
label_80013DD0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
label_80013DD4:;
    cpu->gpr[0] = cpu->gpr[5] + 4294967294u;   /* addi r0,r5,-2 */
label_80013DD8:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r0 */
label_80013DDC:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)20; for (u32 k = 25u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 25u), cpu->gpr[k]); }   /* stmw r25, 20(r1) */
label_80013DE0:;
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
label_80013DE4:;
    cpu->gpr[25] = cpu->gpr[4];   /* or r25, r4, r4 */
label_80013DE8:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80013E10;   /* 4, 1, 0x80013E10 */
label_80013DEC:;
    cpu->gpr[4] = 0x80730000u;   /* lis r4,-32653 */
label_80013DF0:;
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_80013DF4:;
    cpu->gpr[4] = cpu->gpr[4] + 4294965540u;   /* addi r4,r4,-1756 */
label_80013DF8:;
    cpu->gpr[3] = cpu->gpr[3] + 4294946600u;   /* addi r3,r3,-20696 */
label_80013DFC:;
    cpu->gpr[4] = cpu->gpr[4] + 130u;   /* addi r4,r4,130 */
label_80013E00:;
    cpu->gpr[3] = cpu->gpr[3] + 160u;   /* addi r3,r3,160 */
label_80013E04:;
    { u32 a = (cpu->cr >> (31u - 6u)) & 1u;
      u32 b = (cpu->cr >> (31u - 6u)) & 1u;
      u32 mask = 0x02000000u;
      u32 value = (a ^ b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* crxor 6, 6, 6 */
label_80013E08:;
    cpu->lr = 0x80013E0Cu;   /* continuation of the call at 80013E08 */
    return 0x80680770u;
label_80013E10:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r0,0(r31) */
label_80013E14:;
    cpu->gpr[29] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm. r29, r0, 1, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[29]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80013E18:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80013E2C;   /* 4, 2, 0x80013E2C */
label_80013E1C:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lbz r0,0(r31) */
label_80013E20:;
    cpu->gpr[3] = 11u;   /* li r3,11 */
label_80013E24:;
    cpu->gpr[28] = cpu->gpr[0] & 0x0000007Fu;   /* rlwinm r28,r0,0,25,31 */
label_80013E28:;
    goto label_80013E34;   /* b 0x80013E34 */
label_80013E2C:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r28,4(r31) */
label_80013E30:;
    cpu->gpr[3] = cpu->gpr[0] & 0x7FFFFFFFu;   /* rlwinm r3,r0,0,1,31 */
label_80013E34:;
    { u32 val_a = (u32)(cpu->gpr[25]); u32 val_b = (u32)(cpu->gpr[28]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r25, r28 */
label_80013E38:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80013E40;   /* 4, 0, 0x80013E40 */
label_80013E3C:;
    cpu->gpr[25] = cpu->gpr[28];   /* or r25, r28, r28 */
label_80013E40:;
    cpu->gpr[0] = cpu->gpr[25] + 1u;   /* addi r0,r25,1 */
label_80013E44:;
    cpu->gpr[30] = 11u;   /* li r30,11 */
label_80013E48:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(11u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x000B */
label_80013E4C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80013E58;   /* 4, 1, 0x80013E58 */
label_80013E50:;
    cpu->gpr[0] = cpu->gpr[25] + 16u;   /* addi r0,r25,16 */
label_80013E54:;
    cpu->gpr[30] = cpu->gpr[0] & 0xFFFFFFF0u;   /* rlwinm r30,r0,0,0,27 */
label_80013E58:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0xF0FFFFFFu) | (cr_bits << 24u); }   /* cmplw cr1, r30, r3 */
label_80013E5C:;
    if ((cpu->cr & 0x02000000u) != 0u) goto label_80013F64;   /* 12, 6, 0x80013F64 */
label_80013E60:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(11u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r30, 0x000B */
label_80013E64:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80013E78;   /* 4, 2, 0x80013E78 */
label_80013E68:;
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)8);   /* lwz r26,8(r31) */
label_80013E6C:;
    cpu->gpr[27] = cpu->gpr[31] + 1u;   /* addi r27,r31,1 */
label_80013E70:;
    cpu->gpr[25] = 0u;   /* li r25,0 */
label_80013E74:;
    goto label_80013F08;   /* b 0x80013F08 */
label_80013E78:;
    if ((cpu->cr & 0x04000000u) == 0u) goto label_80013EB4;   /* 4, 5, 0x80013EB4 */
label_80013E7C:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_80013E80:;
    cpu->lr = 0x80013E84u;   /* continuation of the call at 80013E80 */
    return 0x800844D8u;
label_80013EB4:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_80013EB8:;
    cpu->lr = 0x80013EBCu;   /* continuation of the call at 80013EB8 */
    return 0x800844D8u;
label_80013F08:;
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
label_80013F0C:;
    cpu->gpr[4] = cpu->gpr[26];   /* or r4, r26, r26 */
label_80013F10:;
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
label_80013F14:;
    cpu->lr = 0x80013F18u;   /* continuation of the call at 80013F14 */
    return 0x8067E118u;
label_80013F64:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)20; for (u32 k = 25u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 25u)); }   /* lmw r25, 20(r1) */
label_80013F68:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_80013F6C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80013F70:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_80013F74:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80013E0C(CPUState* cpu) {
    cpu->lr = 0x80013E10u;
    return 0x80686EA4u;
}

u32 tls_native_fn_80013E10(CPUState* cpu) {
label_80013E10:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r0,0(r31) */
label_80013E14:;
    cpu->gpr[29] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm. r29, r0, 1, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[29]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80013E18:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80013E2C;   /* 4, 2, 0x80013E2C */
label_80013E1C:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lbz r0,0(r31) */
label_80013E20:;
    cpu->gpr[3] = 11u;   /* li r3,11 */
label_80013E24:;
    cpu->gpr[28] = cpu->gpr[0] & 0x0000007Fu;   /* rlwinm r28,r0,0,25,31 */
label_80013E28:;
    goto label_80013E34;   /* b 0x80013E34 */
label_80013E2C:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r28,4(r31) */
label_80013E30:;
    cpu->gpr[3] = cpu->gpr[0] & 0x7FFFFFFFu;   /* rlwinm r3,r0,0,1,31 */
label_80013E34:;
    { u32 val_a = (u32)(cpu->gpr[25]); u32 val_b = (u32)(cpu->gpr[28]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r25, r28 */
label_80013E38:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80013E40;   /* 4, 0, 0x80013E40 */
label_80013E3C:;
    cpu->gpr[25] = cpu->gpr[28];   /* or r25, r28, r28 */
label_80013E40:;
    cpu->gpr[0] = cpu->gpr[25] + 1u;   /* addi r0,r25,1 */
label_80013E44:;
    cpu->gpr[30] = 11u;   /* li r30,11 */
label_80013E48:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(11u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x000B */
label_80013E4C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80013E58;   /* 4, 1, 0x80013E58 */
label_80013E50:;
    cpu->gpr[0] = cpu->gpr[25] + 16u;   /* addi r0,r25,16 */
label_80013E54:;
    cpu->gpr[30] = cpu->gpr[0] & 0xFFFFFFF0u;   /* rlwinm r30,r0,0,0,27 */
label_80013E58:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0xF0FFFFFFu) | (cr_bits << 24u); }   /* cmplw cr1, r30, r3 */
label_80013E5C:;
    if ((cpu->cr & 0x02000000u) != 0u) goto label_80013F64;   /* 12, 6, 0x80013F64 */
label_80013E60:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(11u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r30, 0x000B */
label_80013E64:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80013E78;   /* 4, 2, 0x80013E78 */
label_80013E68:;
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)8);   /* lwz r26,8(r31) */
label_80013E6C:;
    cpu->gpr[27] = cpu->gpr[31] + 1u;   /* addi r27,r31,1 */
label_80013E70:;
    cpu->gpr[25] = 0u;   /* li r25,0 */
label_80013E74:;
    goto label_80013F08;   /* b 0x80013F08 */
label_80013E78:;
    if ((cpu->cr & 0x04000000u) == 0u) goto label_80013EB4;   /* 4, 5, 0x80013EB4 */
label_80013E7C:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_80013E80:;
    cpu->lr = 0x80013E84u;   /* continuation of the call at 80013E80 */
    return 0x800844D8u;
label_80013EB4:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_80013EB8:;
    cpu->lr = 0x80013EBCu;   /* continuation of the call at 80013EB8 */
    return 0x800844D8u;
label_80013F08:;
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
label_80013F0C:;
    cpu->gpr[4] = cpu->gpr[26];   /* or r4, r26, r26 */
label_80013F10:;
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
label_80013F14:;
    cpu->lr = 0x80013F18u;   /* continuation of the call at 80013F14 */
    return 0x8067E118u;
label_80013F64:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)20; for (u32 k = 25u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 25u)); }   /* lmw r25, 20(r1) */
label_80013F68:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_80013F6C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80013F70:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_80013F74:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80013E84(CPUState* cpu) {
label_80013E84:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80013E88:;
    cpu->gpr[27] = cpu->gpr[3];   /* or r27, r3, r3 */
label_80013E8C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80013EF0;   /* 4, 2, 0x80013EF0 */
label_80013E90:;
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_80013E94:;
    cpu->gpr[4] = 0x80770000u;   /* lis r4,-32649 */
label_80013E98:;
    cpu->gpr[3] = cpu->gpr[3] + 4294946600u;   /* addi r3,r3,-20696 */
label_80013E9C:;
    cpu->gpr[3] = cpu->gpr[3] + 160u;   /* addi r3,r3,160 */
label_80013EA0:;
    cpu->gpr[4] = cpu->gpr[4] + 23232u;   /* addi r4,r4,23232 */
label_80013EA4:;
    { u32 a = (cpu->cr >> (31u - 6u)) & 1u;
      u32 b = (cpu->cr >> (31u - 6u)) & 1u;
      u32 mask = 0x02000000u;
      u32 value = (a ^ b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* crxor 6, 6, 6 */
label_80013EA8:;
    cpu->lr = 0x80013EACu;   /* continuation of the call at 80013EA8 */
    return 0x80680770u;
label_80013EF0:;
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_80013EF4:;
    cpu->gpr[25] = 1u;   /* li r25,1 */
label_80013EF8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80013F04;   /* 12, 2, 0x80013F04 */
label_80013EFC:;
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)8);   /* lwz r26,8(r31) */
label_80013F00:;
    goto label_80013F08;   /* b 0x80013F08 */
label_80013F04:;
    cpu->gpr[26] = cpu->gpr[31] + 1u;   /* addi r26,r31,1 */
label_80013F08:;
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
label_80013F0C:;
    cpu->gpr[4] = cpu->gpr[26];   /* or r4, r26, r26 */
label_80013F10:;
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
label_80013F14:;
    cpu->lr = 0x80013F18u;   /* continuation of the call at 80013F14 */
    return 0x8067E118u;
}

u32 tls_native_fn_80013EAC(CPUState* cpu) {
    cpu->lr = 0x80013EB0u;
    return 0x80686EA4u;
}

u32 tls_native_fn_80013EB0(CPUState* cpu) {
label_80013EB0:;
    goto label_80013EF0;   /* b 0x80013EF0 */
label_80013EF0:;
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_80013EF4:;
    cpu->gpr[25] = 1u;   /* li r25,1 */
label_80013EF8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80013F04;   /* 12, 2, 0x80013F04 */
label_80013EFC:;
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)8);   /* lwz r26,8(r31) */
label_80013F00:;
    goto label_80013F08;   /* b 0x80013F08 */
label_80013F04:;
    cpu->gpr[26] = cpu->gpr[31] + 1u;   /* addi r26,r31,1 */
label_80013F08:;
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
label_80013F0C:;
    cpu->gpr[4] = cpu->gpr[26];   /* or r4, r26, r26 */
label_80013F10:;
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
label_80013F14:;
    cpu->lr = 0x80013F18u;   /* continuation of the call at 80013F14 */
    return 0x8067E118u;
}

u32 tls_native_fn_80013EBC(CPUState* cpu) {
label_80013EBC:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80013EC0:;
    cpu->gpr[27] = cpu->gpr[3];   /* or r27, r3, r3 */
label_80013EC4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80013EE8;   /* 4, 2, 0x80013EE8 */
label_80013EC8:;
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_80013ECC:;
    cpu->gpr[4] = 0x80770000u;   /* lis r4,-32649 */
label_80013ED0:;
    cpu->gpr[3] = cpu->gpr[3] + 4294946600u;   /* addi r3,r3,-20696 */
label_80013ED4:;
    cpu->gpr[3] = cpu->gpr[3] + 160u;   /* addi r3,r3,160 */
label_80013ED8:;
    cpu->gpr[4] = cpu->gpr[4] + 23232u;   /* addi r4,r4,23232 */
label_80013EDC:;
    { u32 a = (cpu->cr >> (31u - 6u)) & 1u;
      u32 b = (cpu->cr >> (31u - 6u)) & 1u;
      u32 mask = 0x02000000u;
      u32 value = (a ^ b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* crxor 6, 6, 6 */
label_80013EE0:;
    cpu->lr = 0x80013EE4u;   /* continuation of the call at 80013EE0 */
    return 0x80680770u;
label_80013EE8:;
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r27, 0 */
label_80013EEC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80013F64;   /* 12, 2, 0x80013F64 */
label_80013EF0:;
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_80013EF4:;
    cpu->gpr[25] = 1u;   /* li r25,1 */
label_80013EF8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80013F04;   /* 12, 2, 0x80013F04 */
label_80013EFC:;
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)8);   /* lwz r26,8(r31) */
label_80013F00:;
    goto label_80013F08;   /* b 0x80013F08 */
label_80013F04:;
    cpu->gpr[26] = cpu->gpr[31] + 1u;   /* addi r26,r31,1 */
label_80013F08:;
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
label_80013F0C:;
    cpu->gpr[4] = cpu->gpr[26];   /* or r4, r26, r26 */
label_80013F10:;
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
label_80013F14:;
    cpu->lr = 0x80013F18u;   /* continuation of the call at 80013F14 */
    return 0x8067E118u;
label_80013F64:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)20; for (u32 k = 25u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 25u)); }   /* lmw r25, 20(r1) */
label_80013F68:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_80013F6C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80013F70:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_80013F74:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80013EE4(CPUState* cpu) {
    cpu->lr = 0x80013EE8u;
    return 0x80686EA4u;
}

u32 tls_native_fn_80013EE8(CPUState* cpu) {
label_80013EE8:;
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r27, 0 */
label_80013EEC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80013F64;   /* 12, 2, 0x80013F64 */
label_80013EF0:;
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_80013EF4:;
    cpu->gpr[25] = 1u;   /* li r25,1 */
label_80013EF8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80013F04;   /* 12, 2, 0x80013F04 */
label_80013EFC:;
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)8);   /* lwz r26,8(r31) */
label_80013F00:;
    goto label_80013F08;   /* b 0x80013F08 */
label_80013F04:;
    cpu->gpr[26] = cpu->gpr[31] + 1u;   /* addi r26,r31,1 */
label_80013F08:;
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
label_80013F0C:;
    cpu->gpr[4] = cpu->gpr[26];   /* or r4, r26, r26 */
label_80013F10:;
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
label_80013F14:;
    cpu->lr = 0x80013F18u;   /* continuation of the call at 80013F14 */
    return 0x8067E118u;
label_80013F64:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)20; for (u32 k = 25u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 25u)); }   /* lmw r25, 20(r1) */
label_80013F68:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_80013F6C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80013F70:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_80013F74:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80013F18(CPUState* cpu) {
label_80013F18:;
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_80013F1C:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80013F20:;
    mem_write8(cpu, cpu->gpr[27] + cpu->gpr[28], (u8)cpu->gpr[0]);   /* stbx r0, r27, r28 */
label_80013F24:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80013F30;   /* 12, 2, 0x80013F30 */
label_80013F28:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_80013F2C:;
    cpu->lr = 0x80013F30u;   /* continuation of the call at 80013F2C */
    return 0x80084684u;
label_80013F30:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r0,0(r31) */
label_80013F34:;
    { s32 val_a = (s32)(cpu->gpr[25]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r25, 0 */
label_80013F38:;
    { u32 rot = tls_rotl32(cpu->gpr[25], 31u);
      cpu->gpr[0] = (cpu->gpr[0] & 0x7FFFFFFFu) | (rot & 0x80000000u); }   /* rlwimi r0, r25, 31, 0, 0 */
label_80013F3C:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r31) */
label_80013F40:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80013F54;   /* 4, 2, 0x80013F54 */
label_80013F44:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lbz r0,0(r31) */
label_80013F48:;
    { u32 rot = tls_rotl32(cpu->gpr[28], 0u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xFFFFFF80u) | (rot & 0x0000007Fu); }   /* rlwimi r0, r28, 0, 25, 31 */
label_80013F4C:;
    mem_write8(cpu, cpu->gpr[31] + (u32)(s32)0, (u8)cpu->gpr[0]);   /* stb r0,0(r31) */
label_80013F50:;
    goto label_80013F64;   /* b 0x80013F64 */
label_80013F54:;
    { u32 rot = tls_rotl32(cpu->gpr[30], 0u);
      cpu->gpr[0] = (cpu->gpr[0] & 0x80000000u) | (rot & 0x7FFFFFFFu); }   /* rlwimi r0, r30, 0, 1, 31 */
label_80013F58:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)8, cpu->gpr[27]);   /* stw r27,8(r31) */
label_80013F5C:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)4, cpu->gpr[28]);   /* stw r28,4(r31) */
label_80013F60:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r31) */
label_80013F64:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)20; for (u32 k = 25u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 25u)); }   /* lmw r25, 20(r1) */
label_80013F68:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_80013F6C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80013F70:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_80013F74:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80013F30(CPUState* cpu) {
label_80013F30:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r0,0(r31) */
label_80013F34:;
    { s32 val_a = (s32)(cpu->gpr[25]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r25, 0 */
label_80013F38:;
    { u32 rot = tls_rotl32(cpu->gpr[25], 31u);
      cpu->gpr[0] = (cpu->gpr[0] & 0x7FFFFFFFu) | (rot & 0x80000000u); }   /* rlwimi r0, r25, 31, 0, 0 */
label_80013F3C:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r31) */
label_80013F40:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80013F54;   /* 4, 2, 0x80013F54 */
label_80013F44:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lbz r0,0(r31) */
label_80013F48:;
    { u32 rot = tls_rotl32(cpu->gpr[28], 0u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xFFFFFF80u) | (rot & 0x0000007Fu); }   /* rlwimi r0, r28, 0, 25, 31 */
label_80013F4C:;
    mem_write8(cpu, cpu->gpr[31] + (u32)(s32)0, (u8)cpu->gpr[0]);   /* stb r0,0(r31) */
label_80013F50:;
    goto label_80013F64;   /* b 0x80013F64 */
label_80013F54:;
    { u32 rot = tls_rotl32(cpu->gpr[30], 0u);
      cpu->gpr[0] = (cpu->gpr[0] & 0x80000000u) | (rot & 0x7FFFFFFFu); }   /* rlwimi r0, r30, 0, 1, 31 */
label_80013F58:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)8, cpu->gpr[27]);   /* stw r27,8(r31) */
label_80013F5C:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)4, cpu->gpr[28]);   /* stw r28,4(r31) */
label_80013F60:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r31) */
label_80013F64:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)20; for (u32 k = 25u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 25u)); }   /* lmw r25, 20(r1) */
label_80013F68:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_80013F6C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80013F70:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_80013F74:;
    return cpu->lr;   /* blr */
}
