/* Port of fn_8006B0C8 (0x8006B0C8, recomp/native/8006B0C8_fn_8006B0C8.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8006B0C8  tls_native_fn_8006B0C8  pc  none  yield:0x80069BF4,yield:0x8006B0F4,yield:0x8006B1BC   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_8006B0C8(CPUState* cpu) {
    goto label_8006B0C8;   /* the region is a graph: enter at the row's pc */
label_80069BF4:;
    cpu->downcount -= 18u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-48; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -48(r1) */
label_80069BF8:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80069BFC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
label_80069C00:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80069C04:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)44, cpu->gpr[31]);   /* stw r31,44(r1) */
label_80069C08:;
    cpu->gpr[31] = cpu->gpr[5];   /* or r31, r5, r5 */
label_80069C0C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)40, cpu->gpr[30]);   /* stw r30,40(r1) */
label_80069C10:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_80069C14:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[29]);   /* stw r29,36(r1) */
label_80069C18:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->gpr[28]);   /* stw r28,32(r1) */
label_80069C1C:;
    cpu->gpr[28] = cpu->gpr[4];   /* or r28, r4, r4 */
label_80069C20:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[6]);   /* stw r6,28(r1) */
label_80069C24:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r3) */
label_80069C28:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r3) */
label_80069C2C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r3) */
label_80069C30:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r0,0(r4) */
label_80069C34:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm. r0, r0, 1, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80069C38:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80069C48;   /* 4, 2, 0x80069C48 */
label_80069C3C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lbz r0,0(r4) */
label_80069C40:;
    cpu->gpr[3] = cpu->gpr[0] & 0x0000007Fu;   /* rlwinm r3,r0,0,25,31 */
label_80069C44:;
    goto label_80069C4C;   /* b 0x80069C4C */
label_80069C48:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r3,4(r4) */
label_80069C4C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[5]); u32 val_b = (u32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r5, r3 */
label_80069C50:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80069C78;   /* 12, 1, 0x80069C78 */
label_80069C54:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r0,28(r1) */
label_80069C58:;
    cpu->gpr[4] = cpu->gpr[3] - cpu->gpr[5];   /* subf r4, r5, r3 */
label_80069C5C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[4]);   /* stw r4,16(r1) */
label_80069C60:;
    cpu->gpr[3] = cpu->gpr[1] + 28u;   /* addi r3,r1,28 */
label_80069C64:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r0 */
label_80069C68:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80069C70;   /* 4, 0, 0x80069C70 */
label_80069C6C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 16u;   /* addi r3,r1,16 */
label_80069C70:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r4,0(r3) */
label_80069C74:;
    goto label_80069C7C;   /* b 0x80069C7C */
label_80069C78:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80069C7C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_80069C80:;
    cpu->lr = 0x80069C84u;   /* continuation of the call at 80069C80 */
    return 0x80013DC4u;
label_8006B0C8:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r0,0(r4) */
label_8006B0CC:;
    cpu->gpr[9] = cpu->gpr[4] + 1u;   /* addi r9,r4,1 */
label_8006B0D0:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_8006B0D4:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r0, r0, 1, 31, 31 */
label_8006B0D8:;
    cpu->gpr[0] = cpu->gpr[0] ? (u32)__builtin_clz(cpu->gpr[0]) : 32u;   /* cntlzw r0, r0 */
label_8006B0DC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm r0, r0, 27, 5, 31 */
label_8006B0E0:;
    cpu->gpr[0] = cpu->gpr[0] ? (u32)__builtin_clz(cpu->gpr[0]) : 32u;   /* cntlzw r0, r0 */
label_8006B0E4:;
    cpu->gpr[10] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm r10, r0, 27, 5, 31 */
label_8006B0E8:;
    cpu->gpr[0] = cpu->gpr[10] ? (u32)__builtin_clz(cpu->gpr[10]) : 32u;   /* cntlzw r0, r10 */
label_8006B0EC:;
    cpu->gpr[7] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm r7, r0, 27, 5, 31 */
label_8006B0F0:;
    goto label_8006B148;   /* b 0x8006B148 */
label_8006B0F4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_8006B0F8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8006B108;   /* 12, 2, 0x8006B108 */
label_8006B0FC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lbz r0,0(r4) */
label_8006B100:;
    cpu->gpr[5] = cpu->gpr[0] & 0x0000007Fu;   /* rlwinm r5,r0,0,25,31 */
label_8006B104:;
    goto label_8006B10C;   /* b 0x8006B10C */
label_8006B108:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r5,4(r4) */
label_8006B10C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_8006B110:;
    cpu->gpr[0] = cpu->gpr[5] + 4294967295u;   /* addi r0,r5,-1 */
label_8006B114:;
    cpu->gpr[6] = cpu->gpr[0] - cpu->gpr[8];   /* subf r6, r8, r0 */
label_8006B118:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8006B124;   /* 12, 2, 0x8006B124 */
label_8006B11C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[9];   /* or r5, r9, r9 */
label_8006B120:;
    goto label_8006B128;   /* b 0x8006B128 */
label_8006B124:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lwz r5,8(r4) */
label_8006B128:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[5] + cpu->gpr[6]);   /* lbzx r0, r5, r6 */
label_8006B12C:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r0, r0 */
label_8006B130:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(92u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 92 */
label_8006B134:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8006B16C;   /* 12, 2, 0x8006B16C */
label_8006B138:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(47u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 47 */
label_8006B13C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8006B144;   /* 4, 2, 0x8006B144 */
label_8006B140:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8006B16C;   /* b 0x8006B16C */
label_8006B144:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[8] = cpu->gpr[8] + 1u;   /* addi r8,r8,1 */
label_8006B148:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[10]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r10, 0 */
label_8006B14C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8006B158;   /* 12, 2, 0x8006B158 */
label_8006B150:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r0,4(r4) */
label_8006B154:;
    goto label_8006B160;   /* b 0x8006B160 */
label_8006B158:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lbz r0,0(r4) */
label_8006B15C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x0000007Fu;   /* rlwinm r0,r0,0,25,31 */
label_8006B160:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[8]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r8, r0 */
label_8006B164:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8006B0F4u;   /* loop yield: hand the head back */
        goto label_8006B0F4;
    }   /* 12, 0, 0x8006B0F4 */
label_8006B168:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 4294967295u;   /* li r6,-1 */
label_8006B16C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8006B170:;
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x80069BF4u;   /* loop yield: hand the head back */
    goto label_80069BF4;   /* 0x80069BF4 */
label_8006B174:;
    cpu->downcount -= 18u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
label_8006B178:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8006B17C:;
    cpu->gpr[9] = cpu->gpr[4] + 1u;   /* addi r9,r4,1 */
label_8006B180:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_8006B184:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
label_8006B188:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[31]);   /* stw r31,28(r1) */
label_8006B18C:;
    cpu->gpr[31] = cpu->gpr[4];   /* or r31, r4, r4 */
label_8006B190:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[30]);   /* stw r30,24(r1) */
label_8006B194:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_8006B198:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r0,0(r4) */
label_8006B19C:;
    cpu->gpr[10] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r10, r0, 1, 31, 31 */
label_8006B1A0:;
    cpu->gpr[0] = cpu->gpr[10] ? (u32)__builtin_clz(cpu->gpr[10]) : 32u;   /* cntlzw r0, r10 */
label_8006B1A4:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm r0, r0, 27, 5, 31 */
label_8006B1A8:;
    cpu->gpr[0] = cpu->gpr[0] ? (u32)__builtin_clz(cpu->gpr[0]) : 32u;   /* cntlzw r0, r0 */
label_8006B1AC:;
    cpu->gpr[11] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm r11, r0, 27, 5, 31 */
label_8006B1B0:;
    cpu->gpr[0] = cpu->gpr[11] ? (u32)__builtin_clz(cpu->gpr[11]) : 32u;   /* cntlzw r0, r11 */
label_8006B1B4:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm r6, r0, 27, 5, 31 */
label_8006B1B8:;
    goto label_8006B210;   /* b 0x8006B210 */
label_8006B1BC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_8006B1C0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8006B1D0;   /* 12, 2, 0x8006B1D0 */
label_8006B1C4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lbz r0,0(r4) */
label_8006B1C8:;
    cpu->gpr[5] = cpu->gpr[0] & 0x0000007Fu;   /* rlwinm r5,r0,0,25,31 */
label_8006B1CC:;
    goto label_8006B1D4;   /* b 0x8006B1D4 */
label_8006B1D0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r5,4(r4) */
label_8006B1D4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_8006B1D8:;
    cpu->gpr[0] = cpu->gpr[5] + 4294967295u;   /* addi r0,r5,-1 */
label_8006B1DC:;
    cpu->gpr[7] = cpu->gpr[0] - cpu->gpr[8];   /* subf r7, r8, r0 */
label_8006B1E0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8006B1EC;   /* 12, 2, 0x8006B1EC */
label_8006B1E4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[9];   /* or r5, r9, r9 */
label_8006B1E8:;
    goto label_8006B1F0;   /* b 0x8006B1F0 */
label_8006B1EC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lwz r5,8(r4) */
label_8006B1F0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[5] + cpu->gpr[7]);   /* lbzx r0, r5, r7 */
label_8006B1F4:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r0, r0 */
label_8006B1F8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(92u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 92 */
label_8006B1FC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8006B234;   /* 12, 2, 0x8006B234 */
label_8006B200:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(47u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 47 */
label_8006B204:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8006B20C;   /* 4, 2, 0x8006B20C */
label_8006B208:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8006B234;   /* b 0x8006B234 */
label_8006B20C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[8] = cpu->gpr[8] + 1u;   /* addi r8,r8,1 */
label_8006B210:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[11]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r11, 0 */
label_8006B214:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8006B220;   /* 12, 2, 0x8006B220 */
label_8006B218:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r0,4(r4) */
label_8006B21C:;
    goto label_8006B228;   /* b 0x8006B228 */
label_8006B220:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lbz r0,0(r4) */
label_8006B224:;
    cpu->gpr[0] = cpu->gpr[0] & 0x0000007Fu;   /* rlwinm r0,r0,0,25,31 */
label_8006B228:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[8]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r8, r0 */
label_8006B22C:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8006B1BCu;   /* loop yield: hand the head back */
        goto label_8006B1BC;
    }   /* 12, 0, 0x8006B1BC */
label_8006B230:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[7] = 4294967295u;   /* li r7,-1 */
label_8006B234:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[7] + 0x00010000u;   /* addis r0,r7,1 */
label_8006B238:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(65535u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0xFFFF */
label_8006B23C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8006B2AC;   /* 4, 2, 0x8006B2AC */
label_8006B240:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[10]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r10, 0 */
label_8006B244:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8006B264;   /* 4, 2, 0x8006B264 */
label_8006B248:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r5,0(r4) */
label_8006B24C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r0,4(r4) */
label_8006B250:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r3) */
label_8006B254:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[5]);   /* stw r5,0(r3) */
label_8006B258:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lwz r0,8(r4) */
label_8006B25C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r3) */
label_8006B260:;
    goto label_8006B2C0;   /* b 0x8006B2C0 */
label_8006B264:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8006B268:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r3) */
label_8006B26C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r3) */
label_8006B270:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r3) */
label_8006B274:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_8006B278:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r4,4(r4) */
label_8006B27C:;
    cpu->lr = 0x8006B280u;   /* continuation of the call at 8006B27C */
    return 0x80013DC4u;
label_8006B2AC:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_8006B2B0:;
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
label_8006B2B4:;
    cpu->gpr[5] = cpu->gpr[7] + 1u;   /* addi r5,r7,1 */
label_8006B2B8:;
    cpu->gpr[6] = 4294967295u;   /* li r6,-1 */
label_8006B2BC:;
    cpu->lr = 0x8006B2C0u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x80069BF4u;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_80069BF4;   /* INLINED: the callee cannot return, so its code is in this region */
label_8006B2C0:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_8006B2C4:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_8006B2C8:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_8006B2CC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8006B2D0:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_8006B2D4:;
    return cpu->lr;   /* blr */
}
