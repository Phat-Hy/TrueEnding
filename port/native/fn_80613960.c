/* Port of __GXSetVtxDesc (0x80613960, recomp/native/80613960___GXSetVtxDesc.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80613960  tls_native_fn_80613960  pc  none  dyn   # piece 0 (indirect exit: the body returns the target it computes)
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

u32 tls_native_fn_80613960(CPUState* cpu) {
    goto label_80613960;   /* the region is a graph: enter at the row's pc */
label_80613960:;
    { u32 val_a = (u32)(cpu->gpr[5]); u32 val_b = (u32)(20u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r5, 0x0014 */
label_80613964:;
    cpu->gpr[10] = 0u;   /* li r10,0 */
label_80613968:;
    cpu->gpr[12] = 0u;   /* li r12,0 */
label_8061396C:;
    cpu->gpr[11] = 5u;   /* li r11,5 */
label_80613970:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80613A08;   /* 12, 1, 0x80613A08 */
label_80613974:;
    cpu->gpr[9] = 0x807B0000u;   /* lis r9,-32645 */
label_80613978:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[5], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r5, 2, 0, 29 */
label_8061397C:;
    cpu->gpr[9] = cpu->gpr[9] + 2216u;   /* addi r9,r9,2216 */
label_80613980:;
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[9] + cpu->gpr[0]);   /* lwzx r9, r9, r0 */
label_80613984:;
    cpu->ctr = cpu->gpr[9];   /* mtctr r9 */
label_80613988:;
    return cpu->ctr & ~3u;   /* bctr: the target is DATA-DEPENDENT - the chassis dispatches it, and lr is untouched (no link) */
label_80613A08:;
    cpu->gpr[9] = cpu->gpr[4] + 4294967294u;   /* addi r9,r4,-2 */
label_80613A0C:;
    { u32 val_a = (u32)(cpu->gpr[9]); u32 val_b = (u32)(7u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r9, 0x0007 */
label_80613A10:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80613A54;   /* 4, 1, 0x80613A54 */
label_80613A14:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 1 */
label_80613A18:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80613A30;   /* 12, 2, 0x80613A30 */
label_80613A1C:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80613A20:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80613A40;   /* 12, 2, 0x80613A40 */
label_80613A24:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(10u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 10 */
label_80613A28:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80613A78;   /* 12, 2, 0x80613A78 */
label_80613A2C:;
    goto label_80613AA4;   /* b 0x80613AA4 */
label_80613A30:;
    cpu->gpr[10] = 0u;   /* li r10,0 */
label_80613A34:;
    { u32 rot = tls_rotl32(cpu->gpr[12], 2u);
      cpu->gpr[10] = (cpu->gpr[10] & 0xFFFFFFFBu) | (rot & 0x00000004u); }   /* rlwimi r10, r12, 2, 29, 29 */
label_80613A38:;
    { u32 rot = tls_rotl32(cpu->gpr[11], 7u);
      cpu->gpr[10] = (cpu->gpr[10] & 0xFFFFF07Fu) | (rot & 0x00000F80u); }   /* rlwimi r10, r11, 7, 20, 24 */
label_80613A3C:;
    goto label_80613AA4;   /* b 0x80613AA4 */
label_80613A40:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80613A44:;
    cpu->gpr[10] = cpu->gpr[0] | 0x00000002u;   /* ori r10, r0, 0x0002 */
label_80613A48:;
    { u32 rot = tls_rotl32(cpu->gpr[12], 2u);
      cpu->gpr[10] = (cpu->gpr[10] & 0xFFFFFFFBu) | (rot & 0x00000004u); }   /* rlwimi r10, r12, 2, 29, 29 */
label_80613A4C:;
    { u32 rot = tls_rotl32(cpu->gpr[11], 7u);
      cpu->gpr[10] = (cpu->gpr[10] & 0xFFFFF07Fu) | (rot & 0x00000F80u); }   /* rlwimi r10, r11, 7, 20, 24 */
label_80613A50:;
    goto label_80613AA4;   /* b 0x80613AA4 */
label_80613A54:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_80613A58:;
    cpu->gpr[0] = cpu->gpr[5] + 4294967284u;   /* addi r0,r5,-12 */
label_80613A5C:;
    cpu->gpr[10] = 0u;   /* li r10,0 */
label_80613A60:;
    { u32 rot = tls_rotl32(cpu->gpr[12], 2u);
      cpu->gpr[10] = (cpu->gpr[10] & 0xFFFFFFFBu) | (rot & 0x00000004u); }   /* rlwimi r10, r12, 2, 29, 29 */
label_80613A64:;
    { u32 rot = tls_rotl32(cpu->gpr[4], 4u);
      cpu->gpr[10] = (cpu->gpr[10] & 0xFFFFFF8Fu) | (rot & 0x00000070u); }   /* rlwimi r10, r4, 4, 25, 27 */
label_80613A68:;
    { u32 rot = tls_rotl32(cpu->gpr[11], 7u);
      cpu->gpr[10] = (cpu->gpr[10] & 0xFFFFF07Fu) | (rot & 0x00000F80u); }   /* rlwimi r10, r11, 7, 20, 24 */
label_80613A6C:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 12u);
      cpu->gpr[10] = (cpu->gpr[10] & 0xFFFF8FFFu) | (rot & 0x00007000u); }   /* rlwimi r10, r0, 12, 17, 19 */
label_80613A70:;
    { u32 rot = tls_rotl32(cpu->gpr[9], 15u);
      cpu->gpr[10] = (cpu->gpr[10] & 0xFFFC7FFFu) | (rot & 0x00038000u); }   /* rlwimi r10, r9, 15, 14, 16 */
label_80613A74:;
    goto label_80613AA4;   /* b 0x80613AA4 */
label_80613A78:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(19u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 19 */
label_80613A7C:;
    cpu->gpr[10] = 0u;   /* li r10,0 */
label_80613A80:;
    { u32 rot = tls_rotl32(cpu->gpr[12], 2u);
      cpu->gpr[10] = (cpu->gpr[10] & 0xFFFFFFFBu) | (rot & 0x00000004u); }   /* rlwimi r10, r12, 2, 29, 29 */
label_80613A84:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80613A94;   /* 4, 2, 0x80613A94 */
label_80613A88:;
    cpu->gpr[0] = 2u;   /* li r0,2 */
label_80613A8C:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 4u);
      cpu->gpr[10] = (cpu->gpr[10] & 0xFFFFFF8Fu) | (rot & 0x00000070u); }   /* rlwimi r10, r0, 4, 25, 27 */
label_80613A90:;
    goto label_80613A9C;   /* b 0x80613A9C */
label_80613A94:;
    cpu->gpr[0] = 3u;   /* li r0,3 */
label_80613A98:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 4u);
      cpu->gpr[10] = (cpu->gpr[10] & 0xFFFFFF8Fu) | (rot & 0x00000070u); }   /* rlwimi r10, r0, 4, 25, 27 */
label_80613A9C:;
    cpu->gpr[0] = 2u;   /* li r0,2 */
label_80613AA0:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 7u);
      cpu->gpr[10] = (cpu->gpr[10] & 0xFFFFF07Fu) | (rot & 0x00000F80u); }   /* rlwimi r10, r0, 7, 20, 24 */
label_80613AA4:;
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r9,376(r2) */
label_80613AA8:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[3], 2) & 0xFFFFFFFCu;   /* rlwinm r4, r3, 2, 0, 29 */
label_80613AAC:;
    cpu->gpr[0] = cpu->gpr[8] + 4294967232u;   /* addi r0,r8,-64 */
label_80613AB0:;
    cpu->gpr[5] = 0x00010000u;   /* lis r5,1 */
label_80613AB4:;
    cpu->gpr[8] = cpu->gpr[9] + cpu->gpr[4];   /* add r8, r9, r4 */
label_80613AB8:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80613ABC:;
    mem_write32(cpu, cpu->gpr[8] + (u32)(s32)200, cpu->gpr[10]);   /* stw r10,200(r8) */
label_80613AC0:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 0u);
      cpu->gpr[4] = (cpu->gpr[4] & 0xFFFFFFC0u) | (rot & 0x0000003Fu); }   /* rlwimi r4, r0, 0, 26, 31 */
label_80613AC4:;
    { u32 sh = cpu->gpr[3] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[5] << sh); }   /* slw r0, r5, r3 */
label_80613AC8:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80613ACC:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[9] + (u32)(s32)1532);   /* lwz r5,1532(r9) */
label_80613AD0:;
    { u32 rot = tls_rotl32(cpu->gpr[7], 8u);
      cpu->gpr[4] = (cpu->gpr[4] & 0xFFFFFEFFu) | (rot & 0x00000100u); }   /* rlwimi r4, r7, 8, 23, 23 */
label_80613AD4:;
    cpu->gpr[0] = cpu->gpr[5] | cpu->gpr[0];   /* or r0, r5, r0 */
label_80613AD8:;
    mem_write32(cpu, cpu->gpr[9] + (u32)(s32)1532, cpu->gpr[0]);   /* stw r0,1532(r9) */
label_80613ADC:;
    mem_write32(cpu, cpu->gpr[8] + (u32)(s32)232, cpu->gpr[4]);   /* stw r4,232(r8) */
label_80613AE0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80613B18;   /* 12, 2, 0x80613B18 */
label_80613AE4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 1 */
label_80613AE8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80613B28;   /* 12, 2, 0x80613B28 */
label_80613AEC:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 2 */
label_80613AF0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80613B38;   /* 12, 2, 0x80613B38 */
label_80613AF4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 3 */
label_80613AF8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80613B48;   /* 12, 2, 0x80613B48 */
label_80613AFC:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 4 */
label_80613B00:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80613B58;   /* 12, 2, 0x80613B58 */
label_80613B04:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(5u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 5 */
label_80613B08:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80613B68;   /* 12, 2, 0x80613B68 */
label_80613B0C:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 6 */
label_80613B10:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80613B78;   /* 12, 2, 0x80613B78 */
label_80613B14:;
    goto label_80613B88;   /* b 0x80613B88 */
label_80613B18:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[9] + (u32)(s32)128);   /* lwz r0,128(r9) */
label_80613B1C:;
    { u32 rot = tls_rotl32(cpu->gpr[6], 6u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xFFFFF03Fu) | (rot & 0x00000FC0u); }   /* rlwimi r0, r6, 6, 20, 25 */
label_80613B20:;
    mem_write32(cpu, cpu->gpr[9] + (u32)(s32)128, cpu->gpr[0]);   /* stw r0,128(r9) */
label_80613B24:;
    goto label_80613B94;   /* b 0x80613B94 */
label_80613B28:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[9] + (u32)(s32)128);   /* lwz r0,128(r9) */
label_80613B2C:;
    { u32 rot = tls_rotl32(cpu->gpr[6], 12u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xFFFC0FFFu) | (rot & 0x0003F000u); }   /* rlwimi r0, r6, 12, 14, 19 */
label_80613B30:;
    mem_write32(cpu, cpu->gpr[9] + (u32)(s32)128, cpu->gpr[0]);   /* stw r0,128(r9) */
label_80613B34:;
    goto label_80613B94;   /* b 0x80613B94 */
label_80613B38:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[9] + (u32)(s32)128);   /* lwz r0,128(r9) */
label_80613B3C:;
    { u32 rot = tls_rotl32(cpu->gpr[6], 18u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xFF03FFFFu) | (rot & 0x00FC0000u); }   /* rlwimi r0, r6, 18, 8, 13 */
label_80613B40:;
    mem_write32(cpu, cpu->gpr[9] + (u32)(s32)128, cpu->gpr[0]);   /* stw r0,128(r9) */
label_80613B44:;
    goto label_80613B94;   /* b 0x80613B94 */
label_80613B48:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[9] + (u32)(s32)128);   /* lwz r0,128(r9) */
label_80613B4C:;
    { u32 rot = tls_rotl32(cpu->gpr[6], 24u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xC0FFFFFFu) | (rot & 0x3F000000u); }   /* rlwimi r0, r6, 24, 2, 7 */
label_80613B50:;
    mem_write32(cpu, cpu->gpr[9] + (u32)(s32)128, cpu->gpr[0]);   /* stw r0,128(r9) */
label_80613B54:;
    goto label_80613B94;   /* b 0x80613B94 */
label_80613B58:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[9] + (u32)(s32)132);   /* lwz r0,132(r9) */
label_80613B5C:;
    { u32 rot = tls_rotl32(cpu->gpr[6], 0u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xFFFFFFC0u) | (rot & 0x0000003Fu); }   /* rlwimi r0, r6, 0, 26, 31 */
label_80613B60:;
    mem_write32(cpu, cpu->gpr[9] + (u32)(s32)132, cpu->gpr[0]);   /* stw r0,132(r9) */
label_80613B64:;
    goto label_80613B94;   /* b 0x80613B94 */
label_80613B68:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[9] + (u32)(s32)132);   /* lwz r0,132(r9) */
label_80613B6C:;
    { u32 rot = tls_rotl32(cpu->gpr[6], 6u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xFFFFF03Fu) | (rot & 0x00000FC0u); }   /* rlwimi r0, r6, 6, 20, 25 */
label_80613B70:;
    mem_write32(cpu, cpu->gpr[9] + (u32)(s32)132, cpu->gpr[0]);   /* stw r0,132(r9) */
label_80613B74:;
    goto label_80613B94;   /* b 0x80613B94 */
label_80613B78:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[9] + (u32)(s32)132);   /* lwz r0,132(r9) */
label_80613B7C:;
    { u32 rot = tls_rotl32(cpu->gpr[6], 12u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xFFFC0FFFu) | (rot & 0x0003F000u); }   /* rlwimi r0, r6, 12, 14, 19 */
label_80613B80:;
    mem_write32(cpu, cpu->gpr[9] + (u32)(s32)132, cpu->gpr[0]);   /* stw r0,132(r9) */
label_80613B84:;
    goto label_80613B94;   /* b 0x80613B94 */
label_80613B88:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[9] + (u32)(s32)132);   /* lwz r0,132(r9) */
label_80613B8C:;
    { u32 rot = tls_rotl32(cpu->gpr[6], 18u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xFF03FFFFu) | (rot & 0x00FC0000u); }   /* rlwimi r0, r6, 18, 8, 13 */
label_80613B90:;
    mem_write32(cpu, cpu->gpr[9] + (u32)(s32)132, cpu->gpr[0]);   /* stw r0,132(r9) */
label_80613B94:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[9] + (u32)(s32)1532);   /* lwz r0,1532(r9) */
label_80613B98:;
    cpu->gpr[0] = cpu->gpr[0] | 0x04000000u;   /* oris r0, r0, 0x0400 */
label_80613B9C:;
    mem_write32(cpu, cpu->gpr[9] + (u32)(s32)1532, cpu->gpr[0]);   /* stw r0,1532(r9) */
label_80613BA0:;
    return cpu->lr;   /* blr */
}
