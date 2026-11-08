/* Port of fn_8022B848 (0x8022B848, recomp/native/8022B848_fn_8022B848.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8022B848  tls_native_fn_8022B848  pc  none  yield:0x80229DF0,yield:0x80229E44,yield:0x80229E70,yield:0x8022A930,yield:0x8022A97C,selfdc   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_8022B848(CPUState* cpu) {
    goto label_8022B848;   /* the region is a graph: enter at the row's pc */
label_80229DF0:;
    cpu->downcount -= 15u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-48; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -48(r1) */
label_80229DF4:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80229DF8:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)24);   /* lwz r7,24(r4) */
label_80229DFC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
label_80229E00:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_80229E04:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r1) */
label_80229E08:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[0]);   /* stw r0,16(r1) */
label_80229E0C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
label_80229E10:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[0]);   /* stw r0,24(r1) */
label_80229E14:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[0]);   /* stw r0,28(r1) */
label_80229E18:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->gpr[0]);   /* stw r0,32(r1) */
label_80229E1C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
label_80229E20:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)40, cpu->gpr[0]);   /* stw r0,40(r1) */
label_80229E24:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)44, cpu->gpr[0]);   /* stw r0,44(r1) */
label_80229E28:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80229EF4;   /* 12, 2, 0x80229EF4 */
label_80229E2C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)12);   /* lwz r5,12(r4) */
label_80229E30:;
    cpu->gpr[12] = cpu->gpr[4] + 440u;   /* addi r12,r4,440 */
label_80229E34:;
    cpu->gpr[9] = 1u;   /* li r9,1 */
label_80229E38:;
    cpu->gpr[10] = cpu->gpr[5] + 40u;   /* addi r10,r5,40 */
label_80229E3C:;
    cpu->gpr[11] = cpu->gpr[10];   /* or r11, r10, r10 */
label_80229E40:;
    goto label_80229EBC;   /* b 0x80229EBC */
label_80229E44:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[12] + (u32)(s32)0);   /* lwz r8,0(r12) */
label_80229E48:;
    cpu->gpr[0] = cpu->gpr[8] + 8u;   /* addi r0,r8,8 */
label_80229E4C:;
    cpu->gpr[6] = cpu->gpr[0] & 0x00000007u;   /* rlwinm r6,r0,0,29,31 */
label_80229E50:;
    cpu->gpr[0] = cpu->gpr[6] ? (u32)__builtin_clz(cpu->gpr[6]) : 32u;   /* cntlzw r0, r6 */
label_80229E54:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[0], 27) & 0x00000001u;   /* rlwinm r5, r0, 27, 31, 31 */
label_80229E58:;
    { u64 res = (u64)(u32)8u + (u64)(~cpu->gpr[6]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r6, 8 */
label_80229E5C:;
    cpu->gpr[5] = 0u - cpu->gpr[5];   /* neg r5, r5 */
label_80229E60:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000007u;   /* rlwinm r0,r0,0,29,31 */
label_80229E64:;
    cpu->gpr[0] = cpu->gpr[0] & ~cpu->gpr[5];   /* andc r0, r0, r5 */
label_80229E68:;
    cpu->gpr[6] = cpu->gpr[8] + cpu->gpr[0];   /* add r6, r8, r0 */
label_80229E6C:;
    goto label_80229E8C;   /* b 0x80229E8C */
label_80229E70:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[5] & 0x00000002u;   /* rlwinm. r0,r5,0,30,30 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80229E74:;
    cpu->gpr[0] = cpu->gpr[5] & 0xFFFFFFFCu;   /* rlwinm r0,r5,0,0,29 */
label_80229E78:;
    cpu->gpr[11] = cpu->gpr[11] + cpu->gpr[0];   /* add r11, r11, r0 */
label_80229E7C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80229E88;   /* 4, 2, 0x80229E88 */
label_80229E80:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[10] = cpu->gpr[10] + cpu->gpr[0];   /* add r10, r10, r0 */
label_80229E84:;
    cpu->gpr[9] = cpu->gpr[9] + 1u;   /* addi r9,r9,1 */
label_80229E88:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[6] + cpu->gpr[0];   /* add r6, r6, r0 */
label_80229E8C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[6]); u32 val_b = (u32)(cpu->gpr[8]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r6, r8 */
label_80229E90:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_80229EB8;   /* 12, 0, 0x80229EB8 */
label_80229E94:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[12] + (u32)(s32)4);   /* lwz r0,4(r12) */
label_80229E98:;
    cpu->gpr[0] = cpu->gpr[8] + cpu->gpr[0];   /* add r0, r8, r0 */
label_80229E9C:;
    { u32 val_a = (u32)(cpu->gpr[6]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r6, r0 */
label_80229EA0:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80229EB8;   /* 4, 0, 0x80229EB8 */
label_80229EA4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[6]); u32 val_b = (u32)(cpu->gpr[7]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r6, r7 */
label_80229EA8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80229EB8;   /* 12, 2, 0x80229EB8 */
label_80229EAC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)4);   /* lwz r5,4(r6) */
label_80229EB0:;
    { u32 val_a = (u32)(cpu->gpr[5]); u32 val_b = (u32)(7u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r5, 0x0007 */
label_80229EB4:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80229E70u;   /* loop yield: hand the head back */
        goto label_80229E70;
    }   /* 4, 2, 0x80229E70 */
label_80229EB8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[12] + (u32)(s32)8);   /* lwz r12,8(r12) */
label_80229EBC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[12]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r12, 0 */
label_80229EC0:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80229E44u;   /* loop yield: hand the head back */
        goto label_80229E44;
    }   /* 4, 2, 0x80229E44 */
label_80229EC4:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)428);   /* lwz r7,428(r4) */
label_80229EC8:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)432);   /* lwz r5,432(r4) */
label_80229ECC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)12);   /* lwz r0,12(r4) */
label_80229ED0:;
    cpu->gpr[6] = cpu->gpr[7] - cpu->gpr[11];   /* subf r6, r11, r7 */
label_80229ED4:;
    cpu->gpr[4] = cpu->gpr[7] - cpu->gpr[10];   /* subf r4, r10, r7 */
label_80229ED8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[11]);   /* stw r11,8(r1) */
label_80229EDC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[9]);   /* stw r9,12(r1) */
label_80229EE0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[6]);   /* stw r6,24(r1) */
label_80229EE4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[5]);   /* stw r5,28(r1) */
label_80229EE8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[4]);   /* stw r4,36(r1) */
label_80229EEC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)40, cpu->gpr[10]);   /* stw r10,40(r1) */
label_80229EF0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)44, cpu->gpr[0]);   /* stw r0,44(r1) */
label_80229EF4:;
    cpu->downcount -= 22u;   /* the chunk pays this on entry */
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r12,8(r1) */
label_80229EF8:;
    cpu->gpr[11] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r11,12(r1) */
label_80229EFC:;
    cpu->gpr[10] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r10,16(r1) */
label_80229F00:;
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r9,20(r1) */
label_80229F04:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r8,24(r1) */
label_80229F08:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r7,28(r1) */
label_80229F0C:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)32);   /* lwz r6,32(r1) */
label_80229F10:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r5,36(r1) */
label_80229F14:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lwz r4,40(r1) */
label_80229F18:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)44);   /* lwz r0,44(r1) */
label_80229F1C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[12]);   /* stw r12,0(r3) */
label_80229F20:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[11]);   /* stw r11,4(r3) */
label_80229F24:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)8, cpu->gpr[10]);   /* stw r10,8(r3) */
label_80229F28:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)12, cpu->gpr[9]);   /* stw r9,12(r3) */
label_80229F2C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)16, cpu->gpr[8]);   /* stw r8,16(r3) */
label_80229F30:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)20, cpu->gpr[7]);   /* stw r7,20(r3) */
label_80229F34:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)24, cpu->gpr[6]);   /* stw r6,24(r3) */
label_80229F38:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)28, cpu->gpr[5]);   /* stw r5,28(r3) */
label_80229F3C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)32, cpu->gpr[4]);   /* stw r4,32(r3) */
label_80229F40:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r3) */
label_80229F44:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_80229F48:;
    return cpu->lr;   /* blr */
label_8022A930:;
    cpu->downcount -= 18u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
label_8022A934:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8022A938:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r4, 0x0008 */
label_8022A93C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
label_8022A940:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)12; for (u32 k = 27u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 27u), cpu->gpr[k]); }   /* stmw r27, 12(r1) */
label_8022A944:;
    cpu->gpr[27] = cpu->gpr[3];   /* or r27, r3, r3 */
label_8022A948:;
    cpu->gpr[28] = cpu->gpr[4];   /* or r28, r4, r4 */
label_8022A94C:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_8022A95C;   /* 12, 1, 0x8022A95C */
label_8022A950:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[5];   /* or r4, r5, r5 */
label_8022A954:;
    cpu->lr = 0x8022A958u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8022ADD4u, &tls_cyc);   /* in-block call 0x8022ADD4 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8022A958u))
        return 0x8022A958u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8022A958:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8022AB04;   /* b 0x8022AB04 */
label_8022A95C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r4, 0x0010 */
label_8022A960:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8022A968;   /* 4, 0, 0x8022A968 */
label_8022A964:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[28] = 16u;   /* li r28,16 */
label_8022A968:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[28] + 4294967295u;   /* addi r0,r28,-1 */
label_8022A96C:;
    cpu->gpr[0] = cpu->gpr[28] & cpu->gpr[0];   /* and. r0, r28, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8022A970:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022A98C;   /* 12, 2, 0x8022A98C */
label_8022A974:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 16u;   /* li r0,16 */
label_8022A978:;
    cpu->downcount -= 2u; goto label_8022A980;   /* b 0x8022A980 */
label_8022A97C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r0, 1, 0, 30 */
label_8022A980:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[28]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r28 */
label_8022A984:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8022A97Cu;   /* loop yield: hand the head back */
        goto label_8022A97C;
    }   /* 12, 0, 0x8022A97C */
label_8022A988:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[28] = cpu->gpr[0];   /* or r28, r0, r0 */
label_8022A98C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4294967232u + (u64)(~cpu->gpr[28]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r28, -64 */
label_8022A990:;
    { u32 val_a = (u32)(cpu->gpr[5]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r5, r0 */
label_8022A994:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8022A9AC;   /* 12, 0, 0x8022A9AC */
label_8022A998:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8022A99C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022AB00;   /* 12, 2, 0x8022AB00 */
label_8022A9A0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 12u;   /* li r0,12 */
label_8022A9A4:;
    mem_write32(cpu, cpu->gpr[13] + (u32)(s32)-21368, cpu->gpr[0]);   /* stw r0,-21368(r13) */
label_8022A9A8:;
    goto label_8022AB00;   /* b 0x8022AB00 */
label_8022A9AC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[5]); u32 val_b = (u32)(11u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r5, 0x000B */
label_8022A9B0:;
    cpu->gpr[31] = 16u;   /* li r31,16 */
label_8022A9B4:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8022A9C0;   /* 12, 0, 0x8022A9C0 */
label_8022A9B8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[5] + 11u;   /* addi r0,r5,11 */
label_8022A9BC:;
    cpu->gpr[31] = cpu->gpr[0] & 0xFFFFFFF8u;   /* rlwinm r31,r0,0,0,28 */
label_8022A9C0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[31] + cpu->gpr[28];   /* add r4, r31, r28 */
label_8022A9C4:;
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
label_8022A9C8:;
    cpu->gpr[4] = cpu->gpr[4] + 12u;   /* addi r4,r4,12 */
label_8022A9CC:;
    cpu->lr = 0x8022A9D0u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8022ADD4u, &tls_cyc);   /* in-block call 0x8022ADD4 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8022A9D0u))
        return 0x8022A9D0u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8022A9D0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8022A9D4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022AB00;   /* 12, 2, 0x8022AB00 */
label_8022A9D8:;
    cpu->downcount -= 50u;   /* the chunk pays this on entry */
    { u32 divisor = cpu->gpr[28]; cpu->gpr[0] = divisor == 0 ? 0u : cpu->gpr[3] / divisor; }   /* divwu r0, r3, r28 */
label_8022A9DC:;
    cpu->gpr[29] = cpu->gpr[3] + 4294967288u;   /* addi r29,r3,-8 */
label_8022A9E0:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_8022A9E4:;
    cpu->gpr[30] = 0u;   /* li r30,0 */
label_8022A9E8:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * (s32)cpu->gpr[28]);   /* mullw r0, r0, r28 */
label_8022A9EC:;
    cpu->gpr[0] = cpu->gpr[3] - cpu->gpr[0];   /* subf. r0, r0, r3 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8022A9F0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022AA7C;   /* 12, 2, 0x8022AA7C */
label_8022A9F4:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[28];   /* add r3, r3, r28 */
label_8022A9F8:;
    cpu->gpr[4] = 0u - cpu->gpr[28];   /* neg r4, r28 */
label_8022A9FC:;
    cpu->gpr[0] = cpu->gpr[3] + 4294967295u;   /* addi r0,r3,-1 */
label_8022AA00:;
    cpu->gpr[3] = cpu->gpr[4] & cpu->gpr[0];   /* and r3, r4, r0 */
label_8022AA04:;
    cpu->gpr[7] = cpu->gpr[3] + 4294967288u;   /* addi r7,r3,-8 */
label_8022AA08:;
    cpu->gpr[0] = cpu->gpr[7] - cpu->gpr[29];   /* subf r0, r29, r7 */
label_8022AA0C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0010 */
label_8022AA10:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8022AA18;   /* 12, 0, 0x8022AA18 */
label_8022AA14:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8022AA1C;   /* b 0x8022AA1C */
label_8022AA18:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[7] + cpu->gpr[28];   /* add r7, r7, r28 */
label_8022AA1C:;
    cpu->downcount -= 24u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)4);   /* lwz r3,4(r29) */
label_8022AA20:;
    cpu->gpr[6] = cpu->gpr[7] - cpu->gpr[29];   /* subf r6, r29, r7 */
label_8022AA24:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)4);   /* lwz r4,4(r7) */
label_8022AA28:;
    cpu->gpr[0] = cpu->gpr[6] | 0x00000002u;   /* ori r0, r6, 0x0002 */
label_8022AA2C:;
    cpu->gpr[5] = cpu->gpr[3] & 0xFFFFFFFCu;   /* rlwinm r5,r3,0,0,29 */
label_8022AA30:;
    cpu->gpr[3] = cpu->gpr[29] + cpu->gpr[6];   /* add r3, r29, r6 */
label_8022AA34:;
    cpu->gpr[8] = cpu->gpr[5] - cpu->gpr[6];   /* subf r8, r6, r5 */
label_8022AA38:;
    cpu->gpr[6] = cpu->gpr[4] & 0x00000001u;   /* rlwinm r6,r4,0,31,31 */
label_8022AA3C:;
    cpu->gpr[5] = cpu->gpr[8] | 0x00000002u;   /* ori r5, r8, 0x0002 */
label_8022AA40:;
    cpu->gpr[4] = cpu->gpr[29] + 8u;   /* addi r4,r29,8 */
label_8022AA44:;
    cpu->gpr[5] = cpu->gpr[6] | cpu->gpr[5];   /* or r5, r6, r5 */
label_8022AA48:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)4, cpu->gpr[5]);   /* stw r5,4(r7) */
label_8022AA4C:;
    cpu->gpr[6] = cpu->gpr[7] + cpu->gpr[8];   /* add r6, r7, r8 */
label_8022AA50:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)4);   /* lwz r5,4(r6) */
label_8022AA54:;
    cpu->gpr[5] = cpu->gpr[5] | 0x00000001u;   /* ori r5, r5, 0x0001 */
label_8022AA58:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)4, cpu->gpr[5]);   /* stw r5,4(r6) */
label_8022AA5C:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)4);   /* lwz r5,4(r29) */
label_8022AA60:;
    cpu->gpr[5] = cpu->gpr[5] & 0x00000001u;   /* rlwinm r5,r5,0,31,31 */
label_8022AA64:;
    cpu->gpr[0] = cpu->gpr[5] | cpu->gpr[0];   /* or r0, r5, r0 */
label_8022AA68:;
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r29) */
label_8022AA6C:;
    cpu->gpr[29] = cpu->gpr[7];   /* or r29, r7, r7 */
label_8022AA70:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r0,4(r3) */
label_8022AA74:;
    cpu->gpr[0] = cpu->gpr[0] | 0x00000001u;   /* ori r0, r0, 0x0001 */
label_8022AA78:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r3) */
label_8022AA7C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)4);   /* lwz r3,4(r29) */
label_8022AA80:;
    cpu->gpr[0] = cpu->gpr[31] + 16u;   /* addi r0,r31,16 */
label_8022AA84:;
    cpu->gpr[5] = cpu->gpr[3] & 0xFFFFFFFCu;   /* rlwinm r5,r3,0,0,29 */
label_8022AA88:;
    { u32 val_a = (u32)(cpu->gpr[5]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r5, r0 */
label_8022AA8C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8022AAD4;   /* 4, 1, 0x8022AAD4 */
label_8022AA90:;
    cpu->downcount -= 17u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[3] & 0x00000001u;   /* rlwinm r3,r3,0,31,31 */
label_8022AA94:;
    cpu->gpr[0] = cpu->gpr[31] | 0x00000002u;   /* ori r0, r31, 0x0002 */
label_8022AA98:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_8022AA9C:;
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r29) */
label_8022AAA0:;
    cpu->gpr[6] = cpu->gpr[29] + cpu->gpr[31];   /* add r6, r29, r31 */
label_8022AAA4:;
    cpu->gpr[3] = cpu->gpr[5] - cpu->gpr[31];   /* subf r3, r31, r5 */
label_8022AAA8:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)4);   /* lwz r5,4(r6) */
label_8022AAAC:;
    cpu->gpr[0] = cpu->gpr[3] | 0x00000002u;   /* ori r0, r3, 0x0002 */
label_8022AAB0:;
    cpu->gpr[3] = cpu->gpr[6] + cpu->gpr[3];   /* add r3, r6, r3 */
label_8022AAB4:;
    cpu->gpr[30] = cpu->gpr[6] + 8u;   /* addi r30,r6,8 */
label_8022AAB8:;
    cpu->gpr[5] = cpu->gpr[5] | 0x00000001u;   /* ori r5, r5, 0x0001 */
label_8022AABC:;
    cpu->gpr[5] = cpu->gpr[5] & 0x00000001u;   /* rlwinm r5,r5,0,31,31 */
label_8022AAC0:;
    cpu->gpr[0] = cpu->gpr[5] | cpu->gpr[0];   /* or r0, r5, r0 */
label_8022AAC4:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r6) */
label_8022AAC8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r0,4(r3) */
label_8022AACC:;
    cpu->gpr[0] = cpu->gpr[0] | 0x00000001u;   /* ori r0, r0, 0x0001 */
label_8022AAD0:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r3) */
label_8022AAD4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_8022AAD8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022AAE4;   /* 12, 2, 0x8022AAE4 */
label_8022AADC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
label_8022AAE0:;
    cpu->lr = 0x8022AAE4u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8022B114u, &tls_cyc);   /* in-block call 0x8022B114 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8022AAE4u))
        return 0x8022AAE4u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8022AAE4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 0 */
label_8022AAE8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8022AAF8;   /* 12, 2, 0x8022AAF8 */
label_8022AAEC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
label_8022AAF0:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_8022AAF4:;
    cpu->lr = 0x8022AAF8u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8022B114u, &tls_cyc);   /* in-block call 0x8022B114 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8022AAF8u))
        return 0x8022AAF8u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8022AAF8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[29] + 8u;   /* addi r3,r29,8 */
label_8022AAFC:;
    goto label_8022AB04;   /* b 0x8022AB04 */
label_8022AB00:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8022AB04:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)12; for (u32 k = 27u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 27u)); }   /* lmw r27, 12(r1) */
label_8022AB08:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_8022AB0C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8022AB10:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_8022AB14:;
    return cpu->lr;   /* blr */
label_8022B848:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8022A930u;   /* loop yield: hand the head back */
    goto label_8022A930;   /* 0x8022A930 */
label_8022B84C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x80229DF0u;   /* loop yield: hand the head back */
    goto label_80229DF0;   /* 0x80229DF0 */
label_8022B850:;
    cpu->downcount -= 29u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-64; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -64(r1) */
label_8022B854:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8022B858:;
    cpu->gpr[7] = (u32)((s32)cpu->gpr[4] * 224);   /* mulli r7, r4, 224 */
label_8022B85C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r1) */
label_8022B860:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)44; for (u32 k = 27u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 27u), cpu->gpr[k]); }   /* stmw r27, 44(r1) */
label_8022B864:;
    cpu->gpr[30] = 0x80740000u;   /* lis r30,-32652 */
label_8022B868:;
    cpu->gpr[27] = cpu->gpr[5];   /* or r27, r5, r5 */
label_8022B86C:;
    cpu->gpr[31] = cpu->gpr[4];   /* or r31, r4, r4 */
label_8022B870:;
    cpu->gpr[5] = cpu->gpr[30] + 12160u;   /* addi r5,r30,12160 */
label_8022B874:;
    cpu->gpr[28] = cpu->gpr[6];   /* or r28, r6, r6 */
label_8022B878:;
    cpu->gpr[29] = cpu->gpr[3];   /* or r29, r3, r3 */
label_8022B87C:;
    cpu->gpr[6] = cpu->gpr[5];   /* or r6, r5, r5 */
label_8022B880:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[4]);   /* stw r4,0(r3) */
label_8022B884:;
    cpu->gpr[3] = cpu->gpr[7] + 16u;   /* addi r3,r7,16 */
label_8022B888:;
    cpu->gpr[4] = 7u;   /* li r4,7 */
label_8022B88C:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_8022B890:;
    cpu->lr = 0x8022B894u;   /* continuation of the call at 8022B890 */
    return 0x800846FCu;
}
