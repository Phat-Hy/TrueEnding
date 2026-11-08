/* Port of fn_806169C0 (0x806169C0, GXTexture.c) - 3 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x806169C0  tls_native_fn_806169C0  pc  none  0x80695E9C	0x806169D4   # piece 0
// PORT-ROW: 0x806169D4  tls_native_fn_806169D4  pc  none  yield:0x80616930,yield:0x80616A00,yield:0x80616AA0   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x80616B14  tls_native_fn_80616B14  pc  none  ret:52   # piece 2 (returns the caller's lr from r1+52 - 4 columns?)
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

u32 tls_native_fn_806169C0(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-48; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -48(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 48u;   /* addi r11,r1,48 */
    cpu->lr = 0x806169D4u;
    return 0x80695E9Cu;
}

u32 tls_native_fn_806169D4(CPUState* cpu) {
    goto label_806169D4;   /* the region is a graph: enter at the row's pc */
label_806169D4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r29,376(r2) */
label_806169D8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)1508);   /* lwz r0,1508(r29) */
label_806169DC:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(255u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x00FF */
label_806169E0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80616B0C;   /* 12, 2, 0x80616B0C */
label_806169E4:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)596);   /* lwz r0,596(r29) */
label_806169E8:;
    cpu->gpr[28] = 0u;   /* li r28,0 */
label_806169EC:;
    cpu->gpr[23] = 1u;   /* li r23,1 */
label_806169F0:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[0], 22) & 0x0000000Fu;   /* rlwinm r3, r0, 22, 28, 31 */
label_806169F4:;
    cpu->gpr[27] = tls_rotl32(cpu->gpr[0], 16) & 0x00000007u;   /* rlwinm r27, r0, 16, 29, 31 */
label_806169F8:;
    cpu->gpr[26] = cpu->gpr[3] + 1u;   /* addi r26,r3,1 */
label_806169FC:;
    goto label_80616A80;   /* b 0x80616A80 */
label_80616A00:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 0 */
label_80616A04:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80616A24;   /* 12, 2, 0x80616A24 */
label_80616A08:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[28]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r28, 0x0001 */
label_80616A0C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80616A34;   /* 12, 2, 0x80616A34 */
label_80616A10:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[28]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r28, 0x0002 */
label_80616A14:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80616A44;   /* 12, 2, 0x80616A44 */
label_80616A18:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[28]); u32 val_b = (u32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r28, 0x0003 */
label_80616A1C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80616A54;   /* 12, 2, 0x80616A54 */
label_80616A20:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80616A60;   /* b 0x80616A60 */
label_80616A24:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)368);   /* lwz r0,368(r29) */
label_80616A28:;
    cpu->gpr[25] = cpu->gpr[0] & 0x00000007u;   /* rlwinm r25,r0,0,29,31 */
label_80616A2C:;
    cpu->gpr[24] = tls_rotl32(cpu->gpr[0], 29) & 0x00000007u;   /* rlwinm r24, r0, 29, 29, 31 */
label_80616A30:;
    goto label_80616A60;   /* b 0x80616A60 */
label_80616A34:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)368);   /* lwz r0,368(r29) */
label_80616A38:;
    cpu->gpr[25] = tls_rotl32(cpu->gpr[0], 26) & 0x00000007u;   /* rlwinm r25, r0, 26, 29, 31 */
label_80616A3C:;
    cpu->gpr[24] = tls_rotl32(cpu->gpr[0], 23) & 0x00000007u;   /* rlwinm r24, r0, 23, 29, 31 */
label_80616A40:;
    goto label_80616A60;   /* b 0x80616A60 */
label_80616A44:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)368);   /* lwz r0,368(r29) */
label_80616A48:;
    cpu->gpr[25] = tls_rotl32(cpu->gpr[0], 20) & 0x00000007u;   /* rlwinm r25, r0, 20, 29, 31 */
label_80616A4C:;
    cpu->gpr[24] = tls_rotl32(cpu->gpr[0], 17) & 0x00000007u;   /* rlwinm r24, r0, 17, 29, 31 */
label_80616A50:;
    goto label_80616A60;   /* b 0x80616A60 */
label_80616A54:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)368);   /* lwz r0,368(r29) */
label_80616A58:;
    cpu->gpr[25] = tls_rotl32(cpu->gpr[0], 14) & 0x00000007u;   /* rlwinm r25, r0, 14, 29, 31 */
label_80616A5C:;
    cpu->gpr[24] = tls_rotl32(cpu->gpr[0], 11) & 0x00000007u;   /* rlwinm r24, r0, 11, 29, 31 */
label_80616A60:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)1508);   /* lwz r3,1508(r29) */
label_80616A64:;
    { u32 sh = cpu->gpr[24] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[23] << sh); }   /* slw r0, r23, r24 */
label_80616A68:;
    cpu->gpr[0] = cpu->gpr[3] & cpu->gpr[0];   /* and. r0, r3, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80616A6C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80616A7C;   /* 4, 2, 0x80616A7C */
label_80616A70:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
label_80616A74:;
    cpu->gpr[4] = cpu->gpr[24];   /* or r4, r24, r24 */
label_80616A78:;
    cpu->lr = 0x80616A7Cu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x80616930u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x80616930u, &tls_cyc);   /* in-block call 0x80616930 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80616A7Cu))
        return 0x80616A7Cu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80616A7C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[28] = cpu->gpr[28] + 1u;   /* addi r28,r28,1 */
label_80616A80:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[28]); u32 val_b = (u32)(cpu->gpr[27]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r28, r27 */
label_80616A84:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80616A00u;   /* loop yield: hand the head back */
        goto label_80616A00;
    }   /* 12, 0, 0x80616A00 */
label_80616A88:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r28,376(r2) */
label_80616A8C:;
    cpu->gpr[27] = 0u;   /* li r27,0 */
label_80616A90:;
    cpu->gpr[23] = 1u;   /* li r23,1 */
label_80616A94:;
    cpu->gpr[31] = cpu->gpr[28];   /* or r31, r28, r28 */
label_80616A98:;
    cpu->gpr[30] = cpu->gpr[28] + 336u;   /* addi r30,r28,336 */
label_80616A9C:;
    goto label_80616B04;   /* b 0x80616B04 */
label_80616AA0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[27] & 0x00000001u;   /* rlwinm. r0,r27,0,31,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80616AA4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)1444);   /* lwz r0,1444(r31) */
label_80616AA8:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[27], 1) & 0xFFFFFFFCu;   /* rlwinm r3, r27, 1, 0, 29 */
label_80616AAC:;
    cpu->gpr[25] = cpu->gpr[0] & 0xFFFFFEFFu;   /* rlwinm r25,r0,0,24,22 */
label_80616AB0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80616AC0;   /* 12, 2, 0x80616AC0 */
label_80616AB4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + cpu->gpr[3]);   /* lwzx r0, r30, r3 */
label_80616AB8:;
    cpu->gpr[24] = tls_rotl32(cpu->gpr[0], 17) & 0x00000007u;   /* rlwinm r24, r0, 17, 29, 31 */
label_80616ABC:;
    goto label_80616AC8;   /* b 0x80616AC8 */
label_80616AC0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + cpu->gpr[3]);   /* lwzx r0, r30, r3 */
label_80616AC4:;
    cpu->gpr[24] = tls_rotl32(cpu->gpr[0], 29) & 0x00000007u;   /* rlwinm r24, r0, 29, 29, 31 */
label_80616AC8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[25]); u32 val_b = (u32)(255u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r25, 0x00FF */
label_80616ACC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80616AFC;   /* 12, 2, 0x80616AFC */
label_80616AD0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)1508);   /* lwz r3,1508(r29) */
label_80616AD4:;
    { u32 sh = cpu->gpr[24] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[23] << sh); }   /* slw r0, r23, r24 */
label_80616AD8:;
    cpu->gpr[0] = cpu->gpr[3] & cpu->gpr[0];   /* and. r0, r3, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80616ADC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80616AFC;   /* 4, 2, 0x80616AFC */
label_80616AE0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)1512);   /* lwz r3,1512(r28) */
label_80616AE4:;
    { u32 sh = cpu->gpr[27] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[23] << sh); }   /* slw r0, r23, r27 */
label_80616AE8:;
    cpu->gpr[0] = cpu->gpr[3] & cpu->gpr[0];   /* and. r0, r3, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80616AEC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80616AFC;   /* 12, 2, 0x80616AFC */
label_80616AF0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
label_80616AF4:;
    cpu->gpr[4] = cpu->gpr[24];   /* or r4, r24, r24 */
label_80616AF8:;
    cpu->lr = 0x80616AFCu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x80616930u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x80616930u, &tls_cyc);   /* in-block call 0x80616930 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80616AFCu))
        return 0x80616AFCu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80616AFC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] + 4u;   /* addi r31,r31,4 */
label_80616B00:;
    cpu->gpr[27] = cpu->gpr[27] + 1u;   /* addi r27,r27,1 */
label_80616B04:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[27]); u32 val_b = (u32)(cpu->gpr[26]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r27, r26 */
label_80616B08:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80616AA0u;   /* loop yield: hand the head back */
        goto label_80616AA0;
    }   /* 12, 0, 0x80616AA0 */
label_80616B0C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 48u;   /* addi r11,r1,48 */
label_80616B10:;
    cpu->lr = 0x80616B14u;   /* continuation of the call at 80616B10 */
    return 0x80695EE8u;
}

u32 tls_native_fn_80616B14(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
    return cpu->lr;   /* blr */
}
