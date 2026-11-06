/* Port of fn_800A5F18 (0x800A5F18, game_msg.c) - 11 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800A5F18  tls_native_fn_800A5F18  pc  none  yield:0x800A5F54   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x800A5F64  tls_native_fn_800A5F64  pc  none  yield:0x800A5B40   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x800A5F84  tls_native_fn_800A5F84  pc  none  ret:116,yield:0x800A5F54   # piece 2 (returns the caller's lr from r1+116 - 4 columns?)
// PORT-ROW: 0x800A5FA8  tls_native_fn_800A5FA8  pc  none  ret:116,yield:0x800A5F54   # piece 3 (returns the caller's lr from r1+116 - 4 columns?)
// PORT-ROW: 0x800A5FC8  tls_native_fn_800A5FC8  pc  none  ret:116,yield:0x800A5F54   # piece 4 (returns the caller's lr from r1+116 - 4 columns?)
// PORT-ROW: 0x800A5FE8  tls_native_fn_800A5FE8  pc  none  ret:116,yield:0x800A5F54   # piece 5 (returns the caller's lr from r1+116 - 4 columns?)
// PORT-ROW: 0x800A6008  tls_native_fn_800A6008  pc  none  ret:116,yield:0x800A5F54   # piece 6 (returns the caller's lr from r1+116 - 4 columns?)
// PORT-ROW: 0x800A60C4  tls_native_fn_800A60C4  pc  none  ret:116,yield:0x800A5F54   # piece 7 (returns the caller's lr from r1+116 - 4 columns?)
// PORT-ROW: 0x800A60E0  tls_native_fn_800A60E0  pc  none  ret:116,yield:0x800A5F54   # piece 8 (returns the caller's lr from r1+116 - 4 columns?)
// PORT-ROW: 0x800A6100  tls_native_fn_800A6100  pc  none  ret:116,yield:0x800A5F54   # piece 9 (returns the caller's lr from r1+116 - 4 columns?)
// PORT-ROW: 0x800A6144  tls_native_fn_800A6144  pc  none  ret:116   # piece 10 (returns the caller's lr from r1+116 - 4 columns?)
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

u32 tls_native_fn_800A5F18(CPUState* cpu) {
    goto label_800A5F18;   /* the region is a graph: enter at the row's pc */
label_800A5F18:;
    cpu->downcount -= 25u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-112; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -112(r1) */
label_800A5F1C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800A5F20:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)116, cpu->gpr[0]);   /* stw r0,116(r1) */
label_800A5F24:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)72; for (u32 k = 22u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 22u), cpu->gpr[k]); }   /* stmw r22, 72(r1) */
label_800A5F28:;
    cpu->gpr[29] = 0x80730000u;   /* lis r29,-32653 */
label_800A5F2C:;
    cpu->gpr[28] = cpu->gpr[4];   /* or r28, r4, r4 */
label_800A5F30:;
    cpu->gpr[22] = cpu->gpr[5];   /* or r22, r5, r5 */
label_800A5F34:;
    cpu->gpr[23] = cpu->gpr[6];   /* or r23, r6, r6 */
label_800A5F38:;
    cpu->gpr[30] = cpu->gpr[29] + 10728u;   /* addi r30,r29,10728 */
label_800A5F3C:;
    cpu->gpr[27] = 0u;   /* li r27,0 */
label_800A5F40:;
    cpu->gpr[26] = 0u;   /* li r26,0 */
label_800A5F44:;
    cpu->gpr[25] = 0u;   /* li r25,0 */
label_800A5F48:;
    cpu->gpr[24] = 0u;   /* li r24,0 */
label_800A5F4C:;
    cpu->gpr[31] = 1u;   /* li r31,1 */
label_800A5F50:;
    goto label_800A611C;   /* b 0x800A611C */
label_800A5F54:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A5F58:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800A5F5C:;
    cpu->gpr[5] = 64u;   /* li r5,64 */
label_800A5F60:;
    cpu->lr = 0x800A5F64u;   /* continuation of the call at 800A5F60 */
    return 0x80006648u;
label_800A611C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lbz r0,0(r28) */
label_800A6120:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A6124:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A5F54u;   /* loop yield: hand the head back */
        goto label_800A5F54;
    }   /* 4, 2, 0x800A5F54 */
label_800A6128:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r27, 0 */
label_800A612C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A6154;   /* 4, 2, 0x800A6154 */
label_800A6130:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0x80730000u;   /* lis r4,-32653 */
label_800A6134:;
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A6138:;
    cpu->gpr[4] = cpu->gpr[4] + 10728u;   /* addi r4,r4,10728 */
label_800A613C:;
    cpu->gpr[4] = cpu->gpr[4] + 25u;   /* addi r4,r4,25 */
label_800A6140:;
    cpu->lr = 0x800A6144u;   /* continuation of the call at 800A6140 */
    return 0x80682428u;
label_800A6154:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 0 */
label_800A6158:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A6164;   /* 12, 2, 0x800A6164 */
label_800A615C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800A6160:;
    goto label_800A6184;   /* b 0x800A6184 */
label_800A6164:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[25]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r25, 0 */
label_800A6168:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A6174;   /* 12, 2, 0x800A6174 */
label_800A616C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800A6170:;
    goto label_800A6184;   /* b 0x800A6184 */
label_800A6174:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[24] + 1u;   /* addi r0,r24,1 */
label_800A6178:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r22) */
label_800A617C:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800A6180:;
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)0, cpu->gpr[24]);   /* stw r24,0(r23) */
label_800A6184:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)72; for (u32 k = 22u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 22u)); }   /* lmw r22, 72(r1) */
label_800A6188:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r0,116(r1) */
label_800A618C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800A6190:;
    cpu->gpr[1] = cpu->gpr[1] + 112u;   /* addi r1,r1,112 */
label_800A6194:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_800A5F64(CPUState* cpu) {
    goto label_800A5F64;   /* the region is a graph: enter at the row's pc */
label_800A5B40:;
    cpu->downcount -= 15u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
label_800A5B44:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800A5B48:;
    cpu->gpr[5] = 3u;   /* li r5,3 */
label_800A5B4C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
label_800A5B50:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lbz r0,0(r4) */
label_800A5B54:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[31]);   /* stw r31,28(r1) */
label_800A5B58:;
    cpu->gpr[31] = cpu->gpr[4];   /* or r31, r4, r4 */
label_800A5B5C:;
    cpu->gpr[31] = cpu->gpr[31] + 1u;   /* addi r31,r31,1 */
label_800A5B60:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[30]);   /* stw r30,24(r1) */
label_800A5B64:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_800A5B68:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[29]);   /* stw r29,20(r1) */
label_800A5B6C:;
    cpu->gpr[29] = 0x80730000u;   /* lis r29,-32653 */
label_800A5B70:;
    cpu->gpr[4] = cpu->gpr[29] + 10728u;   /* addi r4,r29,10728 */
label_800A5B74:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)0, (u8)cpu->gpr[0]);   /* stb r0,0(r3) */
label_800A5B78:;
    cpu->lr = 0x800A5B7Cu;   /* continuation of the call at 800A5B78 */
    return 0x80682544u;
label_800A5F64:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_800A5F68:;
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A5F6C:;
    cpu->lr = 0x800A5F70u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800A5B40u;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_800A5B40;   /* INLINED: the callee cannot return, so its code is in this region */
}

u32 tls_native_fn_800A5F84(CPUState* cpu) {
    goto label_800A5F84;   /* the region is a graph: enter at the row's pc */
label_800A5F54:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A5F58:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800A5F5C:;
    cpu->gpr[5] = 64u;   /* li r5,64 */
label_800A5F60:;
    cpu->lr = 0x800A5F64u;   /* continuation of the call at 800A5F60 */
    return 0x80006648u;
label_800A5F84:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] ? (u32)__builtin_clz(cpu->gpr[3]) : 32u;   /* cntlzw r0, r3 */
label_800A5F88:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm. r0, r0, 27, 5, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A5F8C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A5F98;   /* 12, 2, 0x800A5F98 */
label_800A5F90:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[24] = cpu->gpr[24] + 1u;   /* addi r24,r24,1 */
label_800A5F94:;
    goto label_800A611C;   /* b 0x800A611C */
label_800A5F98:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A5F9C:;
    cpu->gpr[4] = cpu->gpr[30] + 4u;   /* addi r4,r30,4 */
label_800A5FA0:;
    cpu->gpr[5] = 3u;   /* li r5,3 */
label_800A5FA4:;
    cpu->lr = 0x800A5FA8u;   /* continuation of the call at 800A5FA4 */
    return 0x80682544u;
label_800A611C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lbz r0,0(r28) */
label_800A6120:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A6124:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A5F54u;   /* loop yield: hand the head back */
        goto label_800A5F54;
    }   /* 4, 2, 0x800A5F54 */
label_800A6128:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r27, 0 */
label_800A612C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A6154;   /* 4, 2, 0x800A6154 */
label_800A6130:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0x80730000u;   /* lis r4,-32653 */
label_800A6134:;
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A6138:;
    cpu->gpr[4] = cpu->gpr[4] + 10728u;   /* addi r4,r4,10728 */
label_800A613C:;
    cpu->gpr[4] = cpu->gpr[4] + 25u;   /* addi r4,r4,25 */
label_800A6140:;
    cpu->lr = 0x800A6144u;   /* continuation of the call at 800A6140 */
    return 0x80682428u;
label_800A6154:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 0 */
label_800A6158:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A6164;   /* 12, 2, 0x800A6164 */
label_800A615C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800A6160:;
    goto label_800A6184;   /* b 0x800A6184 */
label_800A6164:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[25]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r25, 0 */
label_800A6168:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A6174;   /* 12, 2, 0x800A6174 */
label_800A616C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800A6170:;
    goto label_800A6184;   /* b 0x800A6184 */
label_800A6174:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[24] + 1u;   /* addi r0,r24,1 */
label_800A6178:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r22) */
label_800A617C:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800A6180:;
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)0, cpu->gpr[24]);   /* stw r24,0(r23) */
label_800A6184:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)72; for (u32 k = 22u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 22u)); }   /* lmw r22, 72(r1) */
label_800A6188:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r0,116(r1) */
label_800A618C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800A6190:;
    cpu->gpr[1] = cpu->gpr[1] + 112u;   /* addi r1,r1,112 */
label_800A6194:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_800A5FA8(CPUState* cpu) {
    goto label_800A5FA8;   /* the region is a graph: enter at the row's pc */
label_800A5F54:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A5F58:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800A5F5C:;
    cpu->gpr[5] = 64u;   /* li r5,64 */
label_800A5F60:;
    cpu->lr = 0x800A5F64u;   /* continuation of the call at 800A5F60 */
    return 0x80006648u;
label_800A5FA8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800A5FAC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A5FB8;   /* 4, 2, 0x800A5FB8 */
label_800A5FB0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800A5FB4:;
    goto label_800A6010;   /* b 0x800A6010 */
label_800A5FB8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A5FBC:;
    cpu->gpr[4] = cpu->gpr[30] + 8u;   /* addi r4,r30,8 */
label_800A5FC0:;
    cpu->gpr[5] = 3u;   /* li r5,3 */
label_800A5FC4:;
    cpu->lr = 0x800A5FC8u;   /* continuation of the call at 800A5FC4 */
    return 0x80682544u;
label_800A6010:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800A6014:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A6024;   /* 12, 2, 0x800A6024 */
label_800A6018:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[24] = cpu->gpr[24] + 1u;   /* addi r24,r24,1 */
label_800A601C:;
    cpu->gpr[25] = cpu->gpr[25] + 1u;   /* addi r25,r25,1 */
label_800A6020:;
    goto label_800A611C;   /* b 0x800A611C */
label_800A6024:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lbz r3,8(r1) */
label_800A6028:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800A602C:;
    cpu->gpr[3] = cpu->gpr[3] + 219u;   /* addi r3,r3,219 */
label_800A6030:;
    cpu->gpr[0] = cpu->gpr[3] & 0x000000FFu;   /* rlwinm r0,r3,0,24,31 */
label_800A6034:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(10u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x000A */
label_800A6038:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800A604C;   /* 12, 1, 0x800A604C */
label_800A603C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 sh = cpu->gpr[3] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[31] << sh); }   /* slw r0, r31, r3 */
label_800A6040:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000561u;   /* andi. r0, r0, 0x0561 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A6044:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A604C;   /* 12, 2, 0x800A604C */
label_800A6048:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_800A604C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_800A6050:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A6060;   /* 12, 2, 0x800A6060 */
label_800A6054:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[27] = 0u;   /* li r27,0 */
label_800A6058:;
    cpu->gpr[24] = cpu->gpr[24] + 1u;   /* addi r24,r24,1 */
label_800A605C:;
    goto label_800A611C;   /* b 0x800A611C */
label_800A6060:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lbz r4,8(r1) */
label_800A6064:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800A6068:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[4];   /* extsb r0, r4 */
label_800A606C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(65u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 65 */
label_800A6070:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_800A607C;   /* 12, 0, 0x800A607C */
label_800A6074:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(122u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 122 */
label_800A6078:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800A60A4;   /* 4, 1, 0x800A60A4 */
label_800A607C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[4];   /* extsb r0, r4 */
label_800A6080:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(48u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 48 */
label_800A6084:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_800A6090;   /* 12, 0, 0x800A6090 */
label_800A6088:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(57u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 57 */
label_800A608C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800A60A4;   /* 4, 1, 0x800A60A4 */
label_800A6090:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[4];   /* extsb r0, r4 */
label_800A6094:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(46u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 46 */
label_800A6098:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A60A4;   /* 12, 2, 0x800A60A4 */
label_800A609C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(95u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 95 */
label_800A60A0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A60A8;   /* 4, 2, 0x800A60A8 */
label_800A60A4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800A60A8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800A60AC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A60B8;   /* 12, 2, 0x800A60B8 */
label_800A60B0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[27] = 1u;   /* li r27,1 */
label_800A60B4:;
    goto label_800A611C;   /* b 0x800A611C */
label_800A60B8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A60BC:;
    cpu->gpr[4] = cpu->gpr[30] + 21u;   /* addi r4,r30,21 */
label_800A60C0:;
    cpu->lr = 0x800A60C4u;   /* continuation of the call at 800A60C0 */
    return 0x80682428u;
label_800A611C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lbz r0,0(r28) */
label_800A6120:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A6124:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A5F54u;   /* loop yield: hand the head back */
        goto label_800A5F54;
    }   /* 4, 2, 0x800A5F54 */
label_800A6128:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r27, 0 */
label_800A612C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A6154;   /* 4, 2, 0x800A6154 */
label_800A6130:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0x80730000u;   /* lis r4,-32653 */
label_800A6134:;
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A6138:;
    cpu->gpr[4] = cpu->gpr[4] + 10728u;   /* addi r4,r4,10728 */
label_800A613C:;
    cpu->gpr[4] = cpu->gpr[4] + 25u;   /* addi r4,r4,25 */
label_800A6140:;
    cpu->lr = 0x800A6144u;   /* continuation of the call at 800A6140 */
    return 0x80682428u;
label_800A6154:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 0 */
label_800A6158:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A6164;   /* 12, 2, 0x800A6164 */
label_800A615C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800A6160:;
    goto label_800A6184;   /* b 0x800A6184 */
label_800A6164:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[25]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r25, 0 */
label_800A6168:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A6174;   /* 12, 2, 0x800A6174 */
label_800A616C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800A6170:;
    goto label_800A6184;   /* b 0x800A6184 */
label_800A6174:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[24] + 1u;   /* addi r0,r24,1 */
label_800A6178:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r22) */
label_800A617C:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800A6180:;
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)0, cpu->gpr[24]);   /* stw r24,0(r23) */
label_800A6184:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)72; for (u32 k = 22u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 22u)); }   /* lmw r22, 72(r1) */
label_800A6188:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r0,116(r1) */
label_800A618C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800A6190:;
    cpu->gpr[1] = cpu->gpr[1] + 112u;   /* addi r1,r1,112 */
label_800A6194:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_800A5FC8(CPUState* cpu) {
    goto label_800A5FC8;   /* the region is a graph: enter at the row's pc */
label_800A5F54:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A5F58:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800A5F5C:;
    cpu->gpr[5] = 64u;   /* li r5,64 */
label_800A5F60:;
    cpu->lr = 0x800A5F64u;   /* continuation of the call at 800A5F60 */
    return 0x80006648u;
label_800A5FC8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800A5FCC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A5FD8;   /* 4, 2, 0x800A5FD8 */
label_800A5FD0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800A5FD4:;
    goto label_800A6010;   /* b 0x800A6010 */
label_800A5FD8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A5FDC:;
    cpu->gpr[4] = cpu->gpr[30] + 12u;   /* addi r4,r30,12 */
label_800A5FE0:;
    cpu->gpr[5] = 3u;   /* li r5,3 */
label_800A5FE4:;
    cpu->lr = 0x800A5FE8u;   /* continuation of the call at 800A5FE4 */
    return 0x80682544u;
label_800A6010:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800A6014:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A6024;   /* 12, 2, 0x800A6024 */
label_800A6018:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[24] = cpu->gpr[24] + 1u;   /* addi r24,r24,1 */
label_800A601C:;
    cpu->gpr[25] = cpu->gpr[25] + 1u;   /* addi r25,r25,1 */
label_800A6020:;
    goto label_800A611C;   /* b 0x800A611C */
label_800A6024:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lbz r3,8(r1) */
label_800A6028:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800A602C:;
    cpu->gpr[3] = cpu->gpr[3] + 219u;   /* addi r3,r3,219 */
label_800A6030:;
    cpu->gpr[0] = cpu->gpr[3] & 0x000000FFu;   /* rlwinm r0,r3,0,24,31 */
label_800A6034:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(10u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x000A */
label_800A6038:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800A604C;   /* 12, 1, 0x800A604C */
label_800A603C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 sh = cpu->gpr[3] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[31] << sh); }   /* slw r0, r31, r3 */
label_800A6040:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000561u;   /* andi. r0, r0, 0x0561 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A6044:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A604C;   /* 12, 2, 0x800A604C */
label_800A6048:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_800A604C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_800A6050:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A6060;   /* 12, 2, 0x800A6060 */
label_800A6054:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[27] = 0u;   /* li r27,0 */
label_800A6058:;
    cpu->gpr[24] = cpu->gpr[24] + 1u;   /* addi r24,r24,1 */
label_800A605C:;
    goto label_800A611C;   /* b 0x800A611C */
label_800A6060:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lbz r4,8(r1) */
label_800A6064:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800A6068:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[4];   /* extsb r0, r4 */
label_800A606C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(65u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 65 */
label_800A6070:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_800A607C;   /* 12, 0, 0x800A607C */
label_800A6074:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(122u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 122 */
label_800A6078:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800A60A4;   /* 4, 1, 0x800A60A4 */
label_800A607C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[4];   /* extsb r0, r4 */
label_800A6080:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(48u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 48 */
label_800A6084:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_800A6090;   /* 12, 0, 0x800A6090 */
label_800A6088:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(57u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 57 */
label_800A608C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800A60A4;   /* 4, 1, 0x800A60A4 */
label_800A6090:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[4];   /* extsb r0, r4 */
label_800A6094:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(46u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 46 */
label_800A6098:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A60A4;   /* 12, 2, 0x800A60A4 */
label_800A609C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(95u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 95 */
label_800A60A0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A60A8;   /* 4, 2, 0x800A60A8 */
label_800A60A4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800A60A8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800A60AC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A60B8;   /* 12, 2, 0x800A60B8 */
label_800A60B0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[27] = 1u;   /* li r27,1 */
label_800A60B4:;
    goto label_800A611C;   /* b 0x800A611C */
label_800A60B8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A60BC:;
    cpu->gpr[4] = cpu->gpr[30] + 21u;   /* addi r4,r30,21 */
label_800A60C0:;
    cpu->lr = 0x800A60C4u;   /* continuation of the call at 800A60C0 */
    return 0x80682428u;
label_800A611C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lbz r0,0(r28) */
label_800A6120:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A6124:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A5F54u;   /* loop yield: hand the head back */
        goto label_800A5F54;
    }   /* 4, 2, 0x800A5F54 */
label_800A6128:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r27, 0 */
label_800A612C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A6154;   /* 4, 2, 0x800A6154 */
label_800A6130:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0x80730000u;   /* lis r4,-32653 */
label_800A6134:;
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A6138:;
    cpu->gpr[4] = cpu->gpr[4] + 10728u;   /* addi r4,r4,10728 */
label_800A613C:;
    cpu->gpr[4] = cpu->gpr[4] + 25u;   /* addi r4,r4,25 */
label_800A6140:;
    cpu->lr = 0x800A6144u;   /* continuation of the call at 800A6140 */
    return 0x80682428u;
label_800A6154:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 0 */
label_800A6158:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A6164;   /* 12, 2, 0x800A6164 */
label_800A615C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800A6160:;
    goto label_800A6184;   /* b 0x800A6184 */
label_800A6164:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[25]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r25, 0 */
label_800A6168:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A6174;   /* 12, 2, 0x800A6174 */
label_800A616C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800A6170:;
    goto label_800A6184;   /* b 0x800A6184 */
label_800A6174:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[24] + 1u;   /* addi r0,r24,1 */
label_800A6178:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r22) */
label_800A617C:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800A6180:;
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)0, cpu->gpr[24]);   /* stw r24,0(r23) */
label_800A6184:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)72; for (u32 k = 22u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 22u)); }   /* lmw r22, 72(r1) */
label_800A6188:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r0,116(r1) */
label_800A618C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800A6190:;
    cpu->gpr[1] = cpu->gpr[1] + 112u;   /* addi r1,r1,112 */
label_800A6194:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_800A5FE8(CPUState* cpu) {
    goto label_800A5FE8;   /* the region is a graph: enter at the row's pc */
label_800A5F54:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A5F58:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800A5F5C:;
    cpu->gpr[5] = 64u;   /* li r5,64 */
label_800A5F60:;
    cpu->lr = 0x800A5F64u;   /* continuation of the call at 800A5F60 */
    return 0x80006648u;
label_800A5FE8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800A5FEC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A5FF8;   /* 4, 2, 0x800A5FF8 */
label_800A5FF0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800A5FF4:;
    goto label_800A6010;   /* b 0x800A6010 */
label_800A5FF8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A5FFC:;
    cpu->gpr[4] = cpu->gpr[30] + 16u;   /* addi r4,r30,16 */
label_800A6000:;
    cpu->gpr[5] = 3u;   /* li r5,3 */
label_800A6004:;
    cpu->lr = 0x800A6008u;   /* continuation of the call at 800A6004 */
    return 0x80682544u;
label_800A6010:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800A6014:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A6024;   /* 12, 2, 0x800A6024 */
label_800A6018:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[24] = cpu->gpr[24] + 1u;   /* addi r24,r24,1 */
label_800A601C:;
    cpu->gpr[25] = cpu->gpr[25] + 1u;   /* addi r25,r25,1 */
label_800A6020:;
    goto label_800A611C;   /* b 0x800A611C */
label_800A6024:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lbz r3,8(r1) */
label_800A6028:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800A602C:;
    cpu->gpr[3] = cpu->gpr[3] + 219u;   /* addi r3,r3,219 */
label_800A6030:;
    cpu->gpr[0] = cpu->gpr[3] & 0x000000FFu;   /* rlwinm r0,r3,0,24,31 */
label_800A6034:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(10u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x000A */
label_800A6038:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800A604C;   /* 12, 1, 0x800A604C */
label_800A603C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 sh = cpu->gpr[3] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[31] << sh); }   /* slw r0, r31, r3 */
label_800A6040:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000561u;   /* andi. r0, r0, 0x0561 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A6044:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A604C;   /* 12, 2, 0x800A604C */
label_800A6048:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_800A604C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_800A6050:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A6060;   /* 12, 2, 0x800A6060 */
label_800A6054:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[27] = 0u;   /* li r27,0 */
label_800A6058:;
    cpu->gpr[24] = cpu->gpr[24] + 1u;   /* addi r24,r24,1 */
label_800A605C:;
    goto label_800A611C;   /* b 0x800A611C */
label_800A6060:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lbz r4,8(r1) */
label_800A6064:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800A6068:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[4];   /* extsb r0, r4 */
label_800A606C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(65u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 65 */
label_800A6070:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_800A607C;   /* 12, 0, 0x800A607C */
label_800A6074:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(122u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 122 */
label_800A6078:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800A60A4;   /* 4, 1, 0x800A60A4 */
label_800A607C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[4];   /* extsb r0, r4 */
label_800A6080:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(48u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 48 */
label_800A6084:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_800A6090;   /* 12, 0, 0x800A6090 */
label_800A6088:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(57u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 57 */
label_800A608C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800A60A4;   /* 4, 1, 0x800A60A4 */
label_800A6090:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[4];   /* extsb r0, r4 */
label_800A6094:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(46u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 46 */
label_800A6098:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A60A4;   /* 12, 2, 0x800A60A4 */
label_800A609C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(95u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 95 */
label_800A60A0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A60A8;   /* 4, 2, 0x800A60A8 */
label_800A60A4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800A60A8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800A60AC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A60B8;   /* 12, 2, 0x800A60B8 */
label_800A60B0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[27] = 1u;   /* li r27,1 */
label_800A60B4:;
    goto label_800A611C;   /* b 0x800A611C */
label_800A60B8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A60BC:;
    cpu->gpr[4] = cpu->gpr[30] + 21u;   /* addi r4,r30,21 */
label_800A60C0:;
    cpu->lr = 0x800A60C4u;   /* continuation of the call at 800A60C0 */
    return 0x80682428u;
label_800A611C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lbz r0,0(r28) */
label_800A6120:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A6124:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A5F54u;   /* loop yield: hand the head back */
        goto label_800A5F54;
    }   /* 4, 2, 0x800A5F54 */
label_800A6128:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r27, 0 */
label_800A612C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A6154;   /* 4, 2, 0x800A6154 */
label_800A6130:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0x80730000u;   /* lis r4,-32653 */
label_800A6134:;
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A6138:;
    cpu->gpr[4] = cpu->gpr[4] + 10728u;   /* addi r4,r4,10728 */
label_800A613C:;
    cpu->gpr[4] = cpu->gpr[4] + 25u;   /* addi r4,r4,25 */
label_800A6140:;
    cpu->lr = 0x800A6144u;   /* continuation of the call at 800A6140 */
    return 0x80682428u;
label_800A6154:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 0 */
label_800A6158:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A6164;   /* 12, 2, 0x800A6164 */
label_800A615C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800A6160:;
    goto label_800A6184;   /* b 0x800A6184 */
label_800A6164:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[25]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r25, 0 */
label_800A6168:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A6174;   /* 12, 2, 0x800A6174 */
label_800A616C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800A6170:;
    goto label_800A6184;   /* b 0x800A6184 */
label_800A6174:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[24] + 1u;   /* addi r0,r24,1 */
label_800A6178:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r22) */
label_800A617C:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800A6180:;
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)0, cpu->gpr[24]);   /* stw r24,0(r23) */
label_800A6184:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)72; for (u32 k = 22u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 22u)); }   /* lmw r22, 72(r1) */
label_800A6188:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r0,116(r1) */
label_800A618C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800A6190:;
    cpu->gpr[1] = cpu->gpr[1] + 112u;   /* addi r1,r1,112 */
label_800A6194:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_800A6008(CPUState* cpu) {
    goto label_800A6008;   /* the region is a graph: enter at the row's pc */
label_800A5F54:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A5F58:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800A5F5C:;
    cpu->gpr[5] = 64u;   /* li r5,64 */
label_800A5F60:;
    cpu->lr = 0x800A5F64u;   /* continuation of the call at 800A5F60 */
    return 0x80006648u;
label_800A6008:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] ? (u32)__builtin_clz(cpu->gpr[3]) : 32u;   /* cntlzw r0, r3 */
label_800A600C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm r0, r0, 27, 5, 31 */
label_800A6010:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800A6014:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A6024;   /* 12, 2, 0x800A6024 */
label_800A6018:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[24] = cpu->gpr[24] + 1u;   /* addi r24,r24,1 */
label_800A601C:;
    cpu->gpr[25] = cpu->gpr[25] + 1u;   /* addi r25,r25,1 */
label_800A6020:;
    goto label_800A611C;   /* b 0x800A611C */
label_800A6024:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lbz r3,8(r1) */
label_800A6028:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800A602C:;
    cpu->gpr[3] = cpu->gpr[3] + 219u;   /* addi r3,r3,219 */
label_800A6030:;
    cpu->gpr[0] = cpu->gpr[3] & 0x000000FFu;   /* rlwinm r0,r3,0,24,31 */
label_800A6034:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(10u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x000A */
label_800A6038:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800A604C;   /* 12, 1, 0x800A604C */
label_800A603C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 sh = cpu->gpr[3] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[31] << sh); }   /* slw r0, r31, r3 */
label_800A6040:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000561u;   /* andi. r0, r0, 0x0561 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A6044:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A604C;   /* 12, 2, 0x800A604C */
label_800A6048:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_800A604C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_800A6050:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A6060;   /* 12, 2, 0x800A6060 */
label_800A6054:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[27] = 0u;   /* li r27,0 */
label_800A6058:;
    cpu->gpr[24] = cpu->gpr[24] + 1u;   /* addi r24,r24,1 */
label_800A605C:;
    goto label_800A611C;   /* b 0x800A611C */
label_800A6060:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lbz r4,8(r1) */
label_800A6064:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800A6068:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[4];   /* extsb r0, r4 */
label_800A606C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(65u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 65 */
label_800A6070:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_800A607C;   /* 12, 0, 0x800A607C */
label_800A6074:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(122u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 122 */
label_800A6078:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800A60A4;   /* 4, 1, 0x800A60A4 */
label_800A607C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[4];   /* extsb r0, r4 */
label_800A6080:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(48u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 48 */
label_800A6084:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_800A6090;   /* 12, 0, 0x800A6090 */
label_800A6088:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(57u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 57 */
label_800A608C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800A60A4;   /* 4, 1, 0x800A60A4 */
label_800A6090:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[4];   /* extsb r0, r4 */
label_800A6094:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(46u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 46 */
label_800A6098:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A60A4;   /* 12, 2, 0x800A60A4 */
label_800A609C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(95u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 95 */
label_800A60A0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A60A8;   /* 4, 2, 0x800A60A8 */
label_800A60A4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800A60A8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800A60AC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A60B8;   /* 12, 2, 0x800A60B8 */
label_800A60B0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[27] = 1u;   /* li r27,1 */
label_800A60B4:;
    goto label_800A611C;   /* b 0x800A611C */
label_800A60B8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A60BC:;
    cpu->gpr[4] = cpu->gpr[30] + 21u;   /* addi r4,r30,21 */
label_800A60C0:;
    cpu->lr = 0x800A60C4u;   /* continuation of the call at 800A60C0 */
    return 0x80682428u;
label_800A611C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lbz r0,0(r28) */
label_800A6120:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A6124:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A5F54u;   /* loop yield: hand the head back */
        goto label_800A5F54;
    }   /* 4, 2, 0x800A5F54 */
label_800A6128:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r27, 0 */
label_800A612C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A6154;   /* 4, 2, 0x800A6154 */
label_800A6130:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0x80730000u;   /* lis r4,-32653 */
label_800A6134:;
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A6138:;
    cpu->gpr[4] = cpu->gpr[4] + 10728u;   /* addi r4,r4,10728 */
label_800A613C:;
    cpu->gpr[4] = cpu->gpr[4] + 25u;   /* addi r4,r4,25 */
label_800A6140:;
    cpu->lr = 0x800A6144u;   /* continuation of the call at 800A6140 */
    return 0x80682428u;
label_800A6154:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 0 */
label_800A6158:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A6164;   /* 12, 2, 0x800A6164 */
label_800A615C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800A6160:;
    goto label_800A6184;   /* b 0x800A6184 */
label_800A6164:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[25]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r25, 0 */
label_800A6168:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A6174;   /* 12, 2, 0x800A6174 */
label_800A616C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800A6170:;
    goto label_800A6184;   /* b 0x800A6184 */
label_800A6174:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[24] + 1u;   /* addi r0,r24,1 */
label_800A6178:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r22) */
label_800A617C:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800A6180:;
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)0, cpu->gpr[24]);   /* stw r24,0(r23) */
label_800A6184:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)72; for (u32 k = 22u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 22u)); }   /* lmw r22, 72(r1) */
label_800A6188:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r0,116(r1) */
label_800A618C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800A6190:;
    cpu->gpr[1] = cpu->gpr[1] + 112u;   /* addi r1,r1,112 */
label_800A6194:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_800A60C4(CPUState* cpu) {
    goto label_800A60C4;   /* the region is a graph: enter at the row's pc */
label_800A5F54:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A5F58:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800A5F5C:;
    cpu->gpr[5] = 64u;   /* li r5,64 */
label_800A5F60:;
    cpu->lr = 0x800A5F64u;   /* continuation of the call at 800A5F60 */
    return 0x80006648u;
label_800A60C4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800A60C8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A60D4;   /* 4, 2, 0x800A60D4 */
label_800A60CC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[25] = cpu->gpr[25] + 4294967295u;   /* addi r25,r25,-1 */
label_800A60D0:;
    goto label_800A611C;   /* b 0x800A611C */
label_800A60D4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A60D8:;
    cpu->gpr[4] = cpu->gpr[30] + 23u;   /* addi r4,r30,23 */
label_800A60DC:;
    cpu->lr = 0x800A60E0u;   /* continuation of the call at 800A60DC */
    return 0x80682428u;
label_800A611C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lbz r0,0(r28) */
label_800A6120:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A6124:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A5F54u;   /* loop yield: hand the head back */
        goto label_800A5F54;
    }   /* 4, 2, 0x800A5F54 */
label_800A6128:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r27, 0 */
label_800A612C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A6154;   /* 4, 2, 0x800A6154 */
label_800A6130:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0x80730000u;   /* lis r4,-32653 */
label_800A6134:;
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A6138:;
    cpu->gpr[4] = cpu->gpr[4] + 10728u;   /* addi r4,r4,10728 */
label_800A613C:;
    cpu->gpr[4] = cpu->gpr[4] + 25u;   /* addi r4,r4,25 */
label_800A6140:;
    cpu->lr = 0x800A6144u;   /* continuation of the call at 800A6140 */
    return 0x80682428u;
label_800A6154:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 0 */
label_800A6158:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A6164;   /* 12, 2, 0x800A6164 */
label_800A615C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800A6160:;
    goto label_800A6184;   /* b 0x800A6184 */
label_800A6164:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[25]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r25, 0 */
label_800A6168:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A6174;   /* 12, 2, 0x800A6174 */
label_800A616C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800A6170:;
    goto label_800A6184;   /* b 0x800A6184 */
label_800A6174:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[24] + 1u;   /* addi r0,r24,1 */
label_800A6178:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r22) */
label_800A617C:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800A6180:;
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)0, cpu->gpr[24]);   /* stw r24,0(r23) */
label_800A6184:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)72; for (u32 k = 22u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 22u)); }   /* lmw r22, 72(r1) */
label_800A6188:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r0,116(r1) */
label_800A618C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800A6190:;
    cpu->gpr[1] = cpu->gpr[1] + 112u;   /* addi r1,r1,112 */
label_800A6194:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_800A60E0(CPUState* cpu) {
    goto label_800A60E0;   /* the region is a graph: enter at the row's pc */
label_800A5F54:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A5F58:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800A5F5C:;
    cpu->gpr[5] = 64u;   /* li r5,64 */
label_800A5F60:;
    cpu->lr = 0x800A5F64u;   /* continuation of the call at 800A5F60 */
    return 0x80006648u;
label_800A60E0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800A60E4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A60F4;   /* 4, 2, 0x800A60F4 */
label_800A60E8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[27] = 0u;   /* li r27,0 */
label_800A60EC:;
    cpu->gpr[26] = cpu->gpr[26] + 1u;   /* addi r26,r26,1 */
label_800A60F0:;
    goto label_800A611C;   /* b 0x800A611C */
label_800A60F4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A60F8:;
    cpu->gpr[4] = cpu->gpr[30] + 25u;   /* addi r4,r30,25 */
label_800A60FC:;
    cpu->lr = 0x800A6100u;   /* continuation of the call at 800A60FC */
    return 0x80682428u;
label_800A611C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lbz r0,0(r28) */
label_800A6120:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A6124:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A5F54u;   /* loop yield: hand the head back */
        goto label_800A5F54;
    }   /* 4, 2, 0x800A5F54 */
label_800A6128:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r27, 0 */
label_800A612C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A6154;   /* 4, 2, 0x800A6154 */
label_800A6130:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0x80730000u;   /* lis r4,-32653 */
label_800A6134:;
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A6138:;
    cpu->gpr[4] = cpu->gpr[4] + 10728u;   /* addi r4,r4,10728 */
label_800A613C:;
    cpu->gpr[4] = cpu->gpr[4] + 25u;   /* addi r4,r4,25 */
label_800A6140:;
    cpu->lr = 0x800A6144u;   /* continuation of the call at 800A6140 */
    return 0x80682428u;
label_800A6154:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 0 */
label_800A6158:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A6164;   /* 12, 2, 0x800A6164 */
label_800A615C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800A6160:;
    goto label_800A6184;   /* b 0x800A6184 */
label_800A6164:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[25]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r25, 0 */
label_800A6168:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A6174;   /* 12, 2, 0x800A6174 */
label_800A616C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800A6170:;
    goto label_800A6184;   /* b 0x800A6184 */
label_800A6174:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[24] + 1u;   /* addi r0,r24,1 */
label_800A6178:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r22) */
label_800A617C:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800A6180:;
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)0, cpu->gpr[24]);   /* stw r24,0(r23) */
label_800A6184:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)72; for (u32 k = 22u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 22u)); }   /* lmw r22, 72(r1) */
label_800A6188:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r0,116(r1) */
label_800A618C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800A6190:;
    cpu->gpr[1] = cpu->gpr[1] + 112u;   /* addi r1,r1,112 */
label_800A6194:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_800A6100(CPUState* cpu) {
    goto label_800A6100;   /* the region is a graph: enter at the row's pc */
label_800A5F54:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A5F58:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800A5F5C:;
    cpu->gpr[5] = 64u;   /* li r5,64 */
label_800A5F60:;
    cpu->lr = 0x800A5F64u;   /* continuation of the call at 800A5F60 */
    return 0x80006648u;
label_800A6100:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800A6104:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A6114;   /* 4, 2, 0x800A6114 */
label_800A6108:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[27] = 0u;   /* li r27,0 */
label_800A610C:;
    cpu->gpr[26] = cpu->gpr[26] + 4294967295u;   /* addi r26,r26,-1 */
label_800A6110:;
    goto label_800A611C;   /* b 0x800A611C */
label_800A6114:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800A6118:;
    goto label_800A6184;   /* b 0x800A6184 */
label_800A611C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lbz r0,0(r28) */
label_800A6120:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A6124:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A5F54u;   /* loop yield: hand the head back */
        goto label_800A5F54;
    }   /* 4, 2, 0x800A5F54 */
label_800A6128:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r27, 0 */
label_800A612C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A6154;   /* 4, 2, 0x800A6154 */
label_800A6130:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0x80730000u;   /* lis r4,-32653 */
label_800A6134:;
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A6138:;
    cpu->gpr[4] = cpu->gpr[4] + 10728u;   /* addi r4,r4,10728 */
label_800A613C:;
    cpu->gpr[4] = cpu->gpr[4] + 25u;   /* addi r4,r4,25 */
label_800A6140:;
    cpu->lr = 0x800A6144u;   /* continuation of the call at 800A6140 */
    return 0x80682428u;
label_800A6154:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 0 */
label_800A6158:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A6164;   /* 12, 2, 0x800A6164 */
label_800A615C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800A6160:;
    goto label_800A6184;   /* b 0x800A6184 */
label_800A6164:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[25]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r25, 0 */
label_800A6168:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A6174;   /* 12, 2, 0x800A6174 */
label_800A616C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800A6170:;
    goto label_800A6184;   /* b 0x800A6184 */
label_800A6174:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[24] + 1u;   /* addi r0,r24,1 */
label_800A6178:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r22) */
label_800A617C:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800A6180:;
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)0, cpu->gpr[24]);   /* stw r24,0(r23) */
label_800A6184:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)72; for (u32 k = 22u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 22u)); }   /* lmw r22, 72(r1) */
label_800A6188:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r0,116(r1) */
label_800A618C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800A6190:;
    cpu->gpr[1] = cpu->gpr[1] + 112u;   /* addi r1,r1,112 */
label_800A6194:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_800A6144(CPUState* cpu) {
    goto label_800A6144;   /* the region is a graph: enter at the row's pc */
label_800A6144:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800A6148:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A6154;   /* 12, 2, 0x800A6154 */
label_800A614C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800A6150:;
    goto label_800A6184;   /* b 0x800A6184 */
label_800A6154:;
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 0 */
label_800A6158:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A6164;   /* 12, 2, 0x800A6164 */
label_800A615C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800A6160:;
    goto label_800A6184;   /* b 0x800A6184 */
label_800A6164:;
    { s32 val_a = (s32)(cpu->gpr[25]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r25, 0 */
label_800A6168:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A6174;   /* 12, 2, 0x800A6174 */
label_800A616C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800A6170:;
    goto label_800A6184;   /* b 0x800A6184 */
label_800A6174:;
    cpu->gpr[0] = cpu->gpr[24] + 1u;   /* addi r0,r24,1 */
label_800A6178:;
    mem_write32(cpu, cpu->gpr[22] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r22) */
label_800A617C:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800A6180:;
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)0, cpu->gpr[24]);   /* stw r24,0(r23) */
label_800A6184:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)72; for (u32 k = 22u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 22u)); }   /* lmw r22, 72(r1) */
label_800A6188:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r0,116(r1) */
label_800A618C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800A6190:;
    cpu->gpr[1] = cpu->gpr[1] + 112u;   /* addi r1,r1,112 */
label_800A6194:;
    return cpu->lr;   /* blr */
}
