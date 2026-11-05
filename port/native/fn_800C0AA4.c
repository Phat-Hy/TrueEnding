/* Port of fn_800C0AA4 (0x800C0AA4, game_motion.c) - 2 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800C0AA4  tls_native_fn_800C0AA4  pc  none  yield:0x800C0AE0   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x800C0AF0  tls_native_fn_800C0AF0  pc  none  ret:52,yield:0x800C0AE0,yield:0x800C0AFC,yield:0x800C0B08,yield:0x800C0B34,yield:0x800C0B9C   # piece 1 (returns the caller's lr from r1+52 - 4 columns?)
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

u32 tls_native_fn_800C0AA4(CPUState* cpu) {
    goto label_800C0AA4;   /* the region is a graph: enter at the row's pc */
label_800C0AA4:;
    cpu->downcount -= 25u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-48; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -48(r1) */
label_800C0AA8:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800C0AAC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
label_800C0AB0:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800C0AB4:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)12; for (u32 k = 23u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 23u), cpu->gpr[k]); }   /* stmw r23, 12(r1) */
label_800C0AB8:;
    cpu->gpr[26] = cpu->gpr[3];   /* or r26, r3, r3 */
label_800C0ABC:;
    cpu->gpr[23] = cpu->gpr[8];   /* or r23, r8, r8 */
label_800C0AC0:;
    cpu->gpr[24] = cpu->gpr[9];   /* or r24, r9, r9 */
label_800C0AC4:;
    cpu->gpr[25] = cpu->gpr[10];   /* or r25, r10, r10 */
label_800C0AC8:;
    { u32 sh = cpu->gpr[6] & 63u; cpu->gpr[30] = (sh > 31u) ? 0u : (cpu->gpr[4] >> sh); }   /* srw r30, r4, r6 */
label_800C0ACC:;
    { u32 sh = cpu->gpr[7] & 63u; cpu->gpr[29] = (sh > 31u) ? 0u : (cpu->gpr[5] >> sh); }   /* srw r29, r5, r7 */
label_800C0AD0:;
    { u32 sh = cpu->gpr[7] & 63u; cpu->gpr[28] = (sh > 31u) ? 0u : (cpu->gpr[9] << sh); }   /* slw r28, r9, r7 */
label_800C0AD4:;
    { u32 sh = cpu->gpr[7] & 63u; cpu->gpr[31] = (sh > 31u) ? 0u : (cpu->gpr[0] << sh); }   /* slw r31, r0, r7 */
label_800C0AD8:;
    cpu->gpr[27] = 0u;   /* li r27,0 */
label_800C0ADC:;
    goto label_800C0BDC;   /* b 0x800C0BDC */
label_800C0AE0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
label_800C0AE4:;
    cpu->gpr[4] = cpu->gpr[26];   /* or r4, r26, r26 */
label_800C0AE8:;
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
label_800C0AEC:;
    cpu->lr = 0x800C0AF0u;   /* continuation of the call at 800C0AEC */
    return 0x800062F8u;
label_800C0BDC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[27]); u32 val_b = (u32)(cpu->gpr[29]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r27, r29 */
label_800C0BE0:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800C0AE0u;   /* loop yield: hand the head back */
        goto label_800C0AE0;
    }   /* 12, 0, 0x800C0AE0 */
label_800C0BE4:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)12; for (u32 k = 23u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 23u)); }   /* lmw r23, 12(r1) */
label_800C0BE8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_800C0BEC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800C0BF0:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_800C0BF4:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_800C0AF0(CPUState* cpu) {
    goto label_800C0AF0;   /* the region is a graph: enter at the row's pc */
label_800C0AE0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
label_800C0AE4:;
    cpu->gpr[4] = cpu->gpr[26];   /* or r4, r26, r26 */
label_800C0AE8:;
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
label_800C0AEC:;
    cpu->lr = 0x800C0AF0u;   /* continuation of the call at 800C0AEC */
    return 0x800062F8u;
label_800C0AF0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800C0AF4:;
    cpu->gpr[9] = 0u;   /* li r9,0 */
label_800C0AF8:;
    goto label_800C0BD0;   /* b 0x800C0BD0 */
label_800C0AFC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[25] + cpu->gpr[9];   /* add r0, r25, r9 */
label_800C0B00:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800C0B04:;
    goto label_800C0BC0;   /* b 0x800C0BC0 */
label_800C0B08:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[23]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r23, 0 */
label_800C0B0C:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_800C0B10:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800C0BB4;   /* 12, 2, 0x800C0BB4 */
label_800C0B14:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[23]); u32 val_b = (u32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r23, 0x0008 */
label_800C0B18:;
    cpu->gpr[7] = cpu->gpr[23] + 4294967288u;   /* addi r7,r23,-8 */
label_800C0B1C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800C0B84;   /* 4, 1, 0x800C0B84 */
label_800C0B20:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[7] + 7u;   /* addi r6,r7,7 */
label_800C0B24:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[6], 29) & 0x1FFFFFFFu;   /* rlwinm r6, r6, 29, 3, 31 */
label_800C0B28:;
    cpu->ctr = cpu->gpr[6];   /* mtctr r6 */
label_800C0B2C:;
    { u32 val_a = (u32)(cpu->gpr[7]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r7, 0x0000 */
label_800C0B30:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800C0B84;   /* 4, 1, 0x800C0B84 */
label_800C0B34:;
    cpu->downcount -= 20u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[5] + cpu->gpr[0]);   /* lbzx r6, r5, r0 */
label_800C0B38:;
    cpu->gpr[7] = cpu->gpr[0] + cpu->gpr[5];   /* add r7, r0, r5 */
label_800C0B3C:;
    mem_write8(cpu, cpu->gpr[26] + cpu->gpr[5], (u8)cpu->gpr[6]);   /* stbx r6, r26, r5 */
label_800C0B40:;
    cpu->gpr[8] = cpu->gpr[26] + cpu->gpr[5];   /* add r8, r26, r5 */
label_800C0B44:;
    cpu->gpr[5] = cpu->gpr[5] + 8u;   /* addi r5,r5,8 */
label_800C0B48:;
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[7] + (u32)(s32)1);   /* lbz r6,1(r7) */
label_800C0B4C:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)1, (u8)cpu->gpr[6]);   /* stb r6,1(r8) */
label_800C0B50:;
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[7] + (u32)(s32)2);   /* lbz r6,2(r7) */
label_800C0B54:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)2, (u8)cpu->gpr[6]);   /* stb r6,2(r8) */
label_800C0B58:;
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[7] + (u32)(s32)3);   /* lbz r6,3(r7) */
label_800C0B5C:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)3, (u8)cpu->gpr[6]);   /* stb r6,3(r8) */
label_800C0B60:;
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[7] + (u32)(s32)4);   /* lbz r6,4(r7) */
label_800C0B64:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)4, (u8)cpu->gpr[6]);   /* stb r6,4(r8) */
label_800C0B68:;
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[7] + (u32)(s32)5);   /* lbz r6,5(r7) */
label_800C0B6C:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)5, (u8)cpu->gpr[6]);   /* stb r6,5(r8) */
label_800C0B70:;
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[7] + (u32)(s32)6);   /* lbz r6,6(r7) */
label_800C0B74:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)6, (u8)cpu->gpr[6]);   /* stb r6,6(r8) */
label_800C0B78:;
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[7] + (u32)(s32)7);   /* lbz r6,7(r7) */
label_800C0B7C:;
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)7, (u8)cpu->gpr[6]);   /* stb r6,7(r8) */
label_800C0B80:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800C0B34u;   /* loop yield: hand the head back */
        goto label_800C0B34;
    }   /* 16, 0, 0x800C0B34 */
label_800C0B84:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[23] - cpu->gpr[5];   /* subf r6, r5, r23 */
label_800C0B88:;
    cpu->gpr[8] = cpu->gpr[0] + cpu->gpr[5];   /* add r8, r0, r5 */
label_800C0B8C:;
    cpu->gpr[7] = cpu->gpr[26] + cpu->gpr[5];   /* add r7, r26, r5 */
label_800C0B90:;
    cpu->ctr = cpu->gpr[6];   /* mtctr r6 */
label_800C0B94:;
    { u32 val_a = (u32)(cpu->gpr[5]); u32 val_b = (u32)(cpu->gpr[23]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r5, r23 */
label_800C0B98:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800C0BB4;   /* 4, 0, 0x800C0BB4 */
label_800C0B9C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[8] + (u32)(s32)0);   /* lbz r6,0(r8) */
label_800C0BA0:;
    cpu->gpr[8] = cpu->gpr[8] + 1u;   /* addi r8,r8,1 */
label_800C0BA4:;
    mem_write8(cpu, cpu->gpr[7] + (u32)(s32)0, (u8)cpu->gpr[6]);   /* stb r6,0(r7) */
label_800C0BA8:;
    cpu->gpr[7] = cpu->gpr[7] + 1u;   /* addi r7,r7,1 */
label_800C0BAC:;
    cpu->gpr[5] = cpu->gpr[5] + 1u;   /* addi r5,r5,1 */
label_800C0BB0:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800C0B9Cu;   /* loop yield: hand the head back */
        goto label_800C0B9C;
    }   /* 16, 0, 0x800C0B9C */
label_800C0BB4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[26] = cpu->gpr[26] + cpu->gpr[23];   /* add r26, r26, r23 */
label_800C0BB8:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[24];   /* add r0, r0, r24 */
label_800C0BBC:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_800C0BC0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[31]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r31 */
label_800C0BC4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800C0B08u;   /* loop yield: hand the head back */
        goto label_800C0B08;
    }   /* 12, 0, 0x800C0B08 */
label_800C0BC8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[9] = cpu->gpr[9] + cpu->gpr[23];   /* add r9, r9, r23 */
label_800C0BCC:;
    cpu->gpr[3] = cpu->gpr[3] + 1u;   /* addi r3,r3,1 */
label_800C0BD0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[3]); u32 val_b = (u32)(cpu->gpr[30]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r3, r30 */
label_800C0BD4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800C0AFCu;   /* loop yield: hand the head back */
        goto label_800C0AFC;
    }   /* 12, 0, 0x800C0AFC */
label_800C0BD8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[27] = cpu->gpr[27] + 1u;   /* addi r27,r27,1 */
label_800C0BDC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[27]); u32 val_b = (u32)(cpu->gpr[29]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r27, r29 */
label_800C0BE0:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800C0AE0u;   /* loop yield: hand the head back */
        goto label_800C0AE0;
    }   /* 12, 0, 0x800C0AE0 */
label_800C0BE4:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)12; for (u32 k = 23u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 23u)); }   /* lmw r23, 12(r1) */
label_800C0BE8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_800C0BEC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800C0BF0:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_800C0BF4:;
    return cpu->lr;   /* blr */
}
