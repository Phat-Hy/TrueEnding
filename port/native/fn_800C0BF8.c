/* Port of fn_800C0BF8 (0x800C0BF8, game_motion.c) - 2 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800C0BF8  tls_native_fn_800C0BF8  pc  none  yield:0x800C0C34,yield:0x800C0C44,yield:0x800C0C50,yield:0x800C0C7C,yield:0x800C0CE4   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x800C0D2C  tls_native_fn_800C0D2C  pc  none  ret:52,yield:0x800C0C34,yield:0x800C0C44,yield:0x800C0C50,yield:0x800C0C7C,yield:0x800C0CE4   # piece 1 (returns the caller's lr from r1+52 - 4 columns?)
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

u32 tls_native_fn_800C0BF8(CPUState* cpu) {
    goto label_800C0BF8;   /* the region is a graph: enter at the row's pc */
label_800C0BF8:;
    cpu->downcount -= 25u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-48; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -48(r1) */
label_800C0BFC:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800C0C00:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
label_800C0C04:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800C0C08:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)12; for (u32 k = 23u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 23u), cpu->gpr[k]); }   /* stmw r23, 12(r1) */
label_800C0C0C:;
    cpu->gpr[26] = cpu->gpr[3];   /* or r26, r3, r3 */
label_800C0C10:;
    cpu->gpr[23] = cpu->gpr[8];   /* or r23, r8, r8 */
label_800C0C14:;
    cpu->gpr[24] = cpu->gpr[9];   /* or r24, r9, r9 */
label_800C0C18:;
    cpu->gpr[25] = cpu->gpr[10];   /* or r25, r10, r10 */
label_800C0C1C:;
    { u32 sh = cpu->gpr[6] & 63u; cpu->gpr[30] = (sh > 31u) ? 0u : (cpu->gpr[4] >> sh); }   /* srw r30, r4, r6 */
label_800C0C20:;
    { u32 sh = cpu->gpr[7] & 63u; cpu->gpr[29] = (sh > 31u) ? 0u : (cpu->gpr[5] >> sh); }   /* srw r29, r5, r7 */
label_800C0C24:;
    { u32 sh = cpu->gpr[7] & 63u; cpu->gpr[28] = (sh > 31u) ? 0u : (cpu->gpr[9] << sh); }   /* slw r28, r9, r7 */
label_800C0C28:;
    { u32 sh = cpu->gpr[7] & 63u; cpu->gpr[31] = (sh > 31u) ? 0u : (cpu->gpr[0] << sh); }   /* slw r31, r0, r7 */
label_800C0C2C:;
    cpu->gpr[27] = 0u;   /* li r27,0 */
label_800C0C30:;
    goto label_800C0D30;   /* b 0x800C0D30 */
label_800C0C34:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_800C0C38:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800C0C3C:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800C0C40:;
    goto label_800C0D18;   /* b 0x800C0D18 */
label_800C0C44:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[25] + cpu->gpr[0];   /* add r7, r25, r0 */
label_800C0C48:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_800C0C4C:;
    goto label_800C0D08;   /* b 0x800C0D08 */
label_800C0C50:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[23]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r23, 0 */
label_800C0C54:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_800C0C58:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800C0CFC;   /* 12, 2, 0x800C0CFC */
label_800C0C5C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[23]); u32 val_b = (u32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r23, 0x0008 */
label_800C0C60:;
    cpu->gpr[9] = cpu->gpr[23] + 4294967288u;   /* addi r9,r23,-8 */
label_800C0C64:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800C0CCC;   /* 4, 1, 0x800C0CCC */
label_800C0C68:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[8] = cpu->gpr[9] + 7u;   /* addi r8,r9,7 */
label_800C0C6C:;
    cpu->gpr[8] = tls_rotl32(cpu->gpr[8], 29) & 0x1FFFFFFFu;   /* rlwinm r8, r8, 29, 3, 31 */
label_800C0C70:;
    cpu->ctr = cpu->gpr[8];   /* mtctr r8 */
label_800C0C74:;
    { u32 val_a = (u32)(cpu->gpr[9]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r9, 0x0000 */
label_800C0C78:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800C0CCC;   /* 4, 1, 0x800C0CCC */
label_800C0C7C:;
    cpu->downcount -= 20u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read8(cpu, cpu->gpr[26] + cpu->gpr[6]);   /* lbzx r8, r26, r6 */
label_800C0C80:;
    cpu->gpr[9] = cpu->gpr[26] + cpu->gpr[6];   /* add r9, r26, r6 */
label_800C0C84:;
    mem_write8(cpu, cpu->gpr[7] + cpu->gpr[6], (u8)cpu->gpr[8]);   /* stbx r8, r7, r6 */
label_800C0C88:;
    cpu->gpr[10] = cpu->gpr[7] + cpu->gpr[6];   /* add r10, r7, r6 */
label_800C0C8C:;
    cpu->gpr[6] = cpu->gpr[6] + 8u;   /* addi r6,r6,8 */
label_800C0C90:;
    cpu->gpr[8] = mem_read8(cpu, cpu->gpr[9] + (u32)(s32)1);   /* lbz r8,1(r9) */
label_800C0C94:;
    mem_write8(cpu, cpu->gpr[10] + (u32)(s32)1, (u8)cpu->gpr[8]);   /* stb r8,1(r10) */
label_800C0C98:;
    cpu->gpr[8] = mem_read8(cpu, cpu->gpr[9] + (u32)(s32)2);   /* lbz r8,2(r9) */
label_800C0C9C:;
    mem_write8(cpu, cpu->gpr[10] + (u32)(s32)2, (u8)cpu->gpr[8]);   /* stb r8,2(r10) */
label_800C0CA0:;
    cpu->gpr[8] = mem_read8(cpu, cpu->gpr[9] + (u32)(s32)3);   /* lbz r8,3(r9) */
label_800C0CA4:;
    mem_write8(cpu, cpu->gpr[10] + (u32)(s32)3, (u8)cpu->gpr[8]);   /* stb r8,3(r10) */
label_800C0CA8:;
    cpu->gpr[8] = mem_read8(cpu, cpu->gpr[9] + (u32)(s32)4);   /* lbz r8,4(r9) */
label_800C0CAC:;
    mem_write8(cpu, cpu->gpr[10] + (u32)(s32)4, (u8)cpu->gpr[8]);   /* stb r8,4(r10) */
label_800C0CB0:;
    cpu->gpr[8] = mem_read8(cpu, cpu->gpr[9] + (u32)(s32)5);   /* lbz r8,5(r9) */
label_800C0CB4:;
    mem_write8(cpu, cpu->gpr[10] + (u32)(s32)5, (u8)cpu->gpr[8]);   /* stb r8,5(r10) */
label_800C0CB8:;
    cpu->gpr[8] = mem_read8(cpu, cpu->gpr[9] + (u32)(s32)6);   /* lbz r8,6(r9) */
label_800C0CBC:;
    mem_write8(cpu, cpu->gpr[10] + (u32)(s32)6, (u8)cpu->gpr[8]);   /* stb r8,6(r10) */
label_800C0CC0:;
    cpu->gpr[8] = mem_read8(cpu, cpu->gpr[9] + (u32)(s32)7);   /* lbz r8,7(r9) */
label_800C0CC4:;
    mem_write8(cpu, cpu->gpr[10] + (u32)(s32)7, (u8)cpu->gpr[8]);   /* stb r8,7(r10) */
label_800C0CC8:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800C0C7Cu;   /* loop yield: hand the head back */
        goto label_800C0C7C;
    }   /* 16, 0, 0x800C0C7C */
label_800C0CCC:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[8] = cpu->gpr[23] - cpu->gpr[6];   /* subf r8, r6, r23 */
label_800C0CD0:;
    cpu->gpr[10] = cpu->gpr[26] + cpu->gpr[6];   /* add r10, r26, r6 */
label_800C0CD4:;
    cpu->gpr[9] = cpu->gpr[7] + cpu->gpr[6];   /* add r9, r7, r6 */
label_800C0CD8:;
    cpu->ctr = cpu->gpr[8];   /* mtctr r8 */
label_800C0CDC:;
    { u32 val_a = (u32)(cpu->gpr[6]); u32 val_b = (u32)(cpu->gpr[23]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r6, r23 */
label_800C0CE0:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800C0CFC;   /* 4, 0, 0x800C0CFC */
label_800C0CE4:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read8(cpu, cpu->gpr[10] + (u32)(s32)0);   /* lbz r8,0(r10) */
label_800C0CE8:;
    cpu->gpr[10] = cpu->gpr[10] + 1u;   /* addi r10,r10,1 */
label_800C0CEC:;
    mem_write8(cpu, cpu->gpr[9] + (u32)(s32)0, (u8)cpu->gpr[8]);   /* stb r8,0(r9) */
label_800C0CF0:;
    cpu->gpr[9] = cpu->gpr[9] + 1u;   /* addi r9,r9,1 */
label_800C0CF4:;
    cpu->gpr[6] = cpu->gpr[6] + 1u;   /* addi r6,r6,1 */
label_800C0CF8:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800C0CE4u;   /* loop yield: hand the head back */
        goto label_800C0CE4;
    }   /* 16, 0, 0x800C0CE4 */
label_800C0CFC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[7] + cpu->gpr[24];   /* add r7, r7, r24 */
label_800C0D00:;
    cpu->gpr[26] = cpu->gpr[26] + cpu->gpr[23];   /* add r26, r26, r23 */
label_800C0D04:;
    cpu->gpr[5] = cpu->gpr[5] + 1u;   /* addi r5,r5,1 */
label_800C0D08:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[5]); u32 val_b = (u32)(cpu->gpr[31]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r5, r31 */
label_800C0D0C:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800C0C50u;   /* loop yield: hand the head back */
        goto label_800C0C50;
    }   /* 12, 0, 0x800C0C50 */
label_800C0D10:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[23];   /* add r0, r0, r23 */
label_800C0D14:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_800C0D18:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[30]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r30 */
label_800C0D1C:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800C0C44u;   /* loop yield: hand the head back */
        goto label_800C0C44;
    }   /* 12, 0, 0x800C0C44 */
label_800C0D20:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[25];   /* or r4, r25, r25 */
label_800C0D24:;
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
label_800C0D28:;
    cpu->lr = 0x800C0D2Cu;   /* continuation of the call at 800C0D28 */
    return 0x800062F8u;
label_800C0D30:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[27]); u32 val_b = (u32)(cpu->gpr[29]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r27, r29 */
label_800C0D34:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800C0C34u;   /* loop yield: hand the head back */
        goto label_800C0C34;
    }   /* 12, 0, 0x800C0C34 */
label_800C0D38:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)12; for (u32 k = 23u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 23u)); }   /* lmw r23, 12(r1) */
label_800C0D3C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_800C0D40:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800C0D44:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_800C0D48:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_800C0D2C(CPUState* cpu) {
    goto label_800C0D2C;   /* the region is a graph: enter at the row's pc */
label_800C0C34:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_800C0C38:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800C0C3C:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800C0C40:;
    goto label_800C0D18;   /* b 0x800C0D18 */
label_800C0C44:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[25] + cpu->gpr[0];   /* add r7, r25, r0 */
label_800C0C48:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_800C0C4C:;
    goto label_800C0D08;   /* b 0x800C0D08 */
label_800C0C50:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[23]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r23, 0 */
label_800C0C54:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_800C0C58:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800C0CFC;   /* 12, 2, 0x800C0CFC */
label_800C0C5C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[23]); u32 val_b = (u32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r23, 0x0008 */
label_800C0C60:;
    cpu->gpr[9] = cpu->gpr[23] + 4294967288u;   /* addi r9,r23,-8 */
label_800C0C64:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800C0CCC;   /* 4, 1, 0x800C0CCC */
label_800C0C68:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[8] = cpu->gpr[9] + 7u;   /* addi r8,r9,7 */
label_800C0C6C:;
    cpu->gpr[8] = tls_rotl32(cpu->gpr[8], 29) & 0x1FFFFFFFu;   /* rlwinm r8, r8, 29, 3, 31 */
label_800C0C70:;
    cpu->ctr = cpu->gpr[8];   /* mtctr r8 */
label_800C0C74:;
    { u32 val_a = (u32)(cpu->gpr[9]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r9, 0x0000 */
label_800C0C78:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800C0CCC;   /* 4, 1, 0x800C0CCC */
label_800C0C7C:;
    cpu->downcount -= 20u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read8(cpu, cpu->gpr[26] + cpu->gpr[6]);   /* lbzx r8, r26, r6 */
label_800C0C80:;
    cpu->gpr[9] = cpu->gpr[26] + cpu->gpr[6];   /* add r9, r26, r6 */
label_800C0C84:;
    mem_write8(cpu, cpu->gpr[7] + cpu->gpr[6], (u8)cpu->gpr[8]);   /* stbx r8, r7, r6 */
label_800C0C88:;
    cpu->gpr[10] = cpu->gpr[7] + cpu->gpr[6];   /* add r10, r7, r6 */
label_800C0C8C:;
    cpu->gpr[6] = cpu->gpr[6] + 8u;   /* addi r6,r6,8 */
label_800C0C90:;
    cpu->gpr[8] = mem_read8(cpu, cpu->gpr[9] + (u32)(s32)1);   /* lbz r8,1(r9) */
label_800C0C94:;
    mem_write8(cpu, cpu->gpr[10] + (u32)(s32)1, (u8)cpu->gpr[8]);   /* stb r8,1(r10) */
label_800C0C98:;
    cpu->gpr[8] = mem_read8(cpu, cpu->gpr[9] + (u32)(s32)2);   /* lbz r8,2(r9) */
label_800C0C9C:;
    mem_write8(cpu, cpu->gpr[10] + (u32)(s32)2, (u8)cpu->gpr[8]);   /* stb r8,2(r10) */
label_800C0CA0:;
    cpu->gpr[8] = mem_read8(cpu, cpu->gpr[9] + (u32)(s32)3);   /* lbz r8,3(r9) */
label_800C0CA4:;
    mem_write8(cpu, cpu->gpr[10] + (u32)(s32)3, (u8)cpu->gpr[8]);   /* stb r8,3(r10) */
label_800C0CA8:;
    cpu->gpr[8] = mem_read8(cpu, cpu->gpr[9] + (u32)(s32)4);   /* lbz r8,4(r9) */
label_800C0CAC:;
    mem_write8(cpu, cpu->gpr[10] + (u32)(s32)4, (u8)cpu->gpr[8]);   /* stb r8,4(r10) */
label_800C0CB0:;
    cpu->gpr[8] = mem_read8(cpu, cpu->gpr[9] + (u32)(s32)5);   /* lbz r8,5(r9) */
label_800C0CB4:;
    mem_write8(cpu, cpu->gpr[10] + (u32)(s32)5, (u8)cpu->gpr[8]);   /* stb r8,5(r10) */
label_800C0CB8:;
    cpu->gpr[8] = mem_read8(cpu, cpu->gpr[9] + (u32)(s32)6);   /* lbz r8,6(r9) */
label_800C0CBC:;
    mem_write8(cpu, cpu->gpr[10] + (u32)(s32)6, (u8)cpu->gpr[8]);   /* stb r8,6(r10) */
label_800C0CC0:;
    cpu->gpr[8] = mem_read8(cpu, cpu->gpr[9] + (u32)(s32)7);   /* lbz r8,7(r9) */
label_800C0CC4:;
    mem_write8(cpu, cpu->gpr[10] + (u32)(s32)7, (u8)cpu->gpr[8]);   /* stb r8,7(r10) */
label_800C0CC8:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800C0C7Cu;   /* loop yield: hand the head back */
        goto label_800C0C7C;
    }   /* 16, 0, 0x800C0C7C */
label_800C0CCC:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[8] = cpu->gpr[23] - cpu->gpr[6];   /* subf r8, r6, r23 */
label_800C0CD0:;
    cpu->gpr[10] = cpu->gpr[26] + cpu->gpr[6];   /* add r10, r26, r6 */
label_800C0CD4:;
    cpu->gpr[9] = cpu->gpr[7] + cpu->gpr[6];   /* add r9, r7, r6 */
label_800C0CD8:;
    cpu->ctr = cpu->gpr[8];   /* mtctr r8 */
label_800C0CDC:;
    { u32 val_a = (u32)(cpu->gpr[6]); u32 val_b = (u32)(cpu->gpr[23]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r6, r23 */
label_800C0CE0:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800C0CFC;   /* 4, 0, 0x800C0CFC */
label_800C0CE4:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read8(cpu, cpu->gpr[10] + (u32)(s32)0);   /* lbz r8,0(r10) */
label_800C0CE8:;
    cpu->gpr[10] = cpu->gpr[10] + 1u;   /* addi r10,r10,1 */
label_800C0CEC:;
    mem_write8(cpu, cpu->gpr[9] + (u32)(s32)0, (u8)cpu->gpr[8]);   /* stb r8,0(r9) */
label_800C0CF0:;
    cpu->gpr[9] = cpu->gpr[9] + 1u;   /* addi r9,r9,1 */
label_800C0CF4:;
    cpu->gpr[6] = cpu->gpr[6] + 1u;   /* addi r6,r6,1 */
label_800C0CF8:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800C0CE4u;   /* loop yield: hand the head back */
        goto label_800C0CE4;
    }   /* 16, 0, 0x800C0CE4 */
label_800C0CFC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[7] + cpu->gpr[24];   /* add r7, r7, r24 */
label_800C0D00:;
    cpu->gpr[26] = cpu->gpr[26] + cpu->gpr[23];   /* add r26, r26, r23 */
label_800C0D04:;
    cpu->gpr[5] = cpu->gpr[5] + 1u;   /* addi r5,r5,1 */
label_800C0D08:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[5]); u32 val_b = (u32)(cpu->gpr[31]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r5, r31 */
label_800C0D0C:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800C0C50u;   /* loop yield: hand the head back */
        goto label_800C0C50;
    }   /* 12, 0, 0x800C0C50 */
label_800C0D10:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[23];   /* add r0, r0, r23 */
label_800C0D14:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_800C0D18:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[30]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r30 */
label_800C0D1C:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800C0C44u;   /* loop yield: hand the head back */
        goto label_800C0C44;
    }   /* 12, 0, 0x800C0C44 */
label_800C0D20:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[25];   /* or r4, r25, r25 */
label_800C0D24:;
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
label_800C0D28:;
    cpu->lr = 0x800C0D2Cu;   /* continuation of the call at 800C0D28 */
    return 0x800062F8u;
label_800C0D2C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[27] = cpu->gpr[27] + 1u;   /* addi r27,r27,1 */
label_800C0D30:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[27]); u32 val_b = (u32)(cpu->gpr[29]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r27, r29 */
label_800C0D34:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800C0C34u;   /* loop yield: hand the head back */
        goto label_800C0C34;
    }   /* 12, 0, 0x800C0C34 */
label_800C0D38:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)12; for (u32 k = 23u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 23u)); }   /* lmw r23, 12(r1) */
label_800C0D3C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_800C0D40:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800C0D44:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_800C0D48:;
    return cpu->lr;   /* blr */
}
