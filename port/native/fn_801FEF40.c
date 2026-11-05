/* Port of fn_801FEF40 (0x801FEF40, game_system_clock.c) - 9 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x801FEF40  tls_native_fn_801FEF40  pc  none  yield:0x801FEF64,yield:0x801FEF9C,yield:0x801FEFF0,yield:0x801FF044,yield:0x801FF09C,yield:0x801FF178   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x801FEF78  tls_native_fn_801FEF78  pc  none  ret:68,yield:0x801FEF64,yield:0x801FEF9C,yield:0x801FEFF0,yield:0x801FF044,yield:0x801FF09C,yield:0x801FF178   # piece 1 (returns the caller's lr from r1+68 - 4 columns?)
// PORT-ROW: 0x801FEFB8  tls_native_fn_801FEFB8  pc  none  ret:68,yield:0x801FEF9C,yield:0x801FEFAC,yield:0x801FEFF0,yield:0x801FF044,yield:0x801FF09C,yield:0x801FF178   # piece 2 (returns the caller's lr from r1+68 - 4 columns?)
// PORT-ROW: 0x801FF00C  tls_native_fn_801FF00C  pc  none  ret:68,yield:0x801FEFF0,yield:0x801FF000,yield:0x801FF044,yield:0x801FF09C,yield:0x801FF178   # piece 3 (returns the caller's lr from r1+68 - 4 columns?)
// PORT-ROW: 0x801FF060  tls_native_fn_801FF060  pc  none  ret:68,yield:0x801FF044,yield:0x801FF054,yield:0x801FF09C,yield:0x801FF178   # piece 4 (returns the caller's lr from r1+68 - 4 columns?)
// PORT-ROW: 0x801FF0B8  tls_native_fn_801FF0B8  pc  none  ret:68,yield:0x801FF09C,yield:0x801FF178   # piece 5 (returns the caller's lr from r1+68 - 4 columns?)
// PORT-ROW: 0x801FF144  tls_native_fn_801FF144  pc  none  ret:68,yield:0x801FF09C,yield:0x801FF178   # piece 6 (returns the caller's lr from r1+68 - 4 columns?)
// PORT-ROW: 0x801FF158  tls_native_fn_801FF158  pc  none  ret:68,yield:0x801FF09C,yield:0x801FF178   # piece 7 (returns the caller's lr from r1+68 - 4 columns?)
// PORT-ROW: 0x801FF18C  tls_native_fn_801FF18C  pc  none  ret:68,yield:0x801FF178   # piece 8 (returns the caller's lr from r1+68 - 4 columns?)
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

u32 tls_native_fn_801FEF40(CPUState* cpu) {
    goto label_801FEF40;   /* the region is a graph: enter at the row's pc */
label_801FEF40:;
    cpu->downcount -= 19u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-64; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -64(r1) */
label_801FEF44:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_801FEF48:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r1) */
label_801FEF4C:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)36; for (u32 k = 25u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 25u), cpu->gpr[k]); }   /* stmw r25, 36(r1) */
label_801FEF50:;
    cpu->gpr[27] = cpu->gpr[3];   /* or r27, r3, r3 */
label_801FEF54:;
    cpu->gpr[28] = cpu->gpr[4];   /* or r28, r4, r4 */
label_801FEF58:;
    cpu->gpr[30] = 0u;   /* li r30,0 */
label_801FEF5C:;
    cpu->gpr[26] = 0u;   /* li r26,0 */
label_801FEF60:;
    goto label_801FEF84;   /* b 0x801FEF84 */
label_801FEF64:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lwz r3,8(r27) */
label_801FEF68:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_801FEF6C:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[26]);   /* lwzx r29, r3, r26 */
label_801FEF70:;
    cpu->gpr[3] = cpu->gpr[29] + 4u;   /* addi r3,r29,4 */
label_801FEF74:;
    cpu->lr = 0x801FEF78u;   /* continuation of the call at 801FEF74 */
    return 0x801F0544u;
label_801FEF84:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)0);   /* lwz r0,0(r27) */
label_801FEF88:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_801FEF8C:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FEF64u;   /* loop yield: hand the head back */
        goto label_801FEF64;
    }   /* 12, 0, 0x801FEF64 */
label_801FEF90:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[25] = 0u;   /* li r25,0 */
label_801FEF94:;
    cpu->gpr[26] = 0u;   /* li r26,0 */
label_801FEF98:;
    goto label_801FEFD8;   /* b 0x801FEFD8 */
label_801FEF9C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)20);   /* lwz r3,20(r27) */
label_801FEFA0:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_801FEFA4:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[26]);   /* lwzx r31, r3, r26 */
label_801FEFA8:;
    cpu->gpr[30] = cpu->gpr[31] + 4u;   /* addi r30,r31,4 */
label_801FEFAC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_801FEFB0:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_801FEFB4:;
    cpu->lr = 0x801FEFB8u;   /* continuation of the call at 801FEFB4 */
    return 0x801F0544u;
label_801FEFD8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)12);   /* lwz r0,12(r27) */
label_801FEFDC:;
    { u32 val_a = (u32)(cpu->gpr[25]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r25, r0 */
label_801FEFE0:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FEF9Cu;   /* loop yield: hand the head back */
        goto label_801FEF9C;
    }   /* 12, 0, 0x801FEF9C */
label_801FEFE4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[25] = 0u;   /* li r25,0 */
label_801FEFE8:;
    cpu->gpr[26] = 0u;   /* li r26,0 */
label_801FEFEC:;
    goto label_801FF02C;   /* b 0x801FF02C */
label_801FEFF0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)32);   /* lwz r3,32(r27) */
label_801FEFF4:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_801FEFF8:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[26]);   /* lwzx r31, r3, r26 */
label_801FEFFC:;
    cpu->gpr[30] = cpu->gpr[31] + 4u;   /* addi r30,r31,4 */
label_801FF000:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_801FF004:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_801FF008:;
    cpu->lr = 0x801FF00Cu;   /* continuation of the call at 801FF008 */
    return 0x801F0544u;
label_801FF02C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)24);   /* lwz r0,24(r27) */
label_801FF030:;
    { u32 val_a = (u32)(cpu->gpr[25]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r25, r0 */
label_801FF034:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FEFF0u;   /* loop yield: hand the head back */
        goto label_801FEFF0;
    }   /* 12, 0, 0x801FEFF0 */
label_801FF038:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[25] = 0u;   /* li r25,0 */
label_801FF03C:;
    cpu->gpr[26] = 0u;   /* li r26,0 */
label_801FF040:;
    goto label_801FF080;   /* b 0x801FF080 */
label_801FF044:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)44);   /* lwz r3,44(r27) */
label_801FF048:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_801FF04C:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[26]);   /* lwzx r31, r3, r26 */
label_801FF050:;
    cpu->gpr[30] = cpu->gpr[31] + 4u;   /* addi r30,r31,4 */
label_801FF054:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_801FF058:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_801FF05C:;
    cpu->lr = 0x801FF060u;   /* continuation of the call at 801FF05C */
    return 0x801F0544u;
label_801FF080:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)36);   /* lwz r0,36(r27) */
label_801FF084:;
    { u32 val_a = (u32)(cpu->gpr[25]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r25, r0 */
label_801FF088:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FF044u;   /* loop yield: hand the head back */
        goto label_801FF044;
    }   /* 12, 0, 0x801FF044 */
label_801FF08C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[1] + 18u;   /* addi r31,r1,18 */
label_801FF090:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_801FF094:;
    cpu->gpr[26] = 0u;   /* li r26,0 */
label_801FF098:;
    goto label_801FF160;   /* b 0x801FF160 */
label_801FF09C:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)56);   /* lwz r4,56(r27) */
label_801FF0A0:;
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
label_801FF0A4:;
    cpu->gpr[3] = cpu->gpr[1] + 16u;   /* addi r3,r1,16 */
label_801FF0A8:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[26]);   /* lwzx r6, r4, r26 */
label_801FF0AC:;
    cpu->gpr[4] = cpu->gpr[6] + 4u;   /* addi r4,r6,4 */
label_801FF0B0:;
    cpu->gpr[30] = cpu->gpr[6] + 12u;   /* addi r30,r6,12 */
label_801FF0B4:;
    cpu->lr = 0x801FF0B8u;   /* continuation of the call at 801FF0B4 */
    return 0x801F0758u;
label_801FF160:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)48);   /* lwz r0,48(r27) */
label_801FF164:;
    { u32 val_a = (u32)(cpu->gpr[29]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r29, r0 */
label_801FF168:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FF09Cu;   /* loop yield: hand the head back */
        goto label_801FF09C;
    }   /* 12, 0, 0x801FF09C */
label_801FF16C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[25] = 0u;   /* li r25,0 */
label_801FF170:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_801FF174:;
    goto label_801FF198;   /* b 0x801FF198 */
label_801FF178:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)68);   /* lwz r3,68(r27) */
label_801FF17C:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_801FF180:;
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[29]);   /* lwzx r26, r3, r29 */
label_801FF184:;
    cpu->gpr[3] = cpu->gpr[26] + 4u;   /* addi r3,r26,4 */
label_801FF188:;
    cpu->lr = 0x801FF18Cu;   /* continuation of the call at 801FF188 */
    return 0x801F03ACu;
label_801FF198:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)60);   /* lwz r0,60(r27) */
label_801FF19C:;
    { u32 val_a = (u32)(cpu->gpr[25]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r25, r0 */
label_801FF1A0:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FF178u;   /* loop yield: hand the head back */
        goto label_801FF178;
    }   /* 12, 0, 0x801FF178 */
label_801FF1A4:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)36; for (u32 k = 25u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 25u)); }   /* lmw r25, 36(r1) */
label_801FF1A8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r0,68(r1) */
label_801FF1AC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_801FF1B0:;
    cpu->gpr[1] = cpu->gpr[1] + 64u;   /* addi r1,r1,64 */
label_801FF1B4:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_801FEF78(CPUState* cpu) {
    goto label_801FEF78;   /* the region is a graph: enter at the row's pc */
label_801FEF64:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)8);   /* lwz r3,8(r27) */
label_801FEF68:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_801FEF6C:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[26]);   /* lwzx r29, r3, r26 */
label_801FEF70:;
    cpu->gpr[3] = cpu->gpr[29] + 4u;   /* addi r3,r29,4 */
label_801FEF74:;
    cpu->lr = 0x801FEF78u;   /* continuation of the call at 801FEF74 */
    return 0x801F0544u;
label_801FEF78:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    tls_stf32(cpu, cpu->gpr[29] + (u32)(s32)12, (f32)cpu->fpr[1]);   /* stfs f1,12(r29) */
label_801FEF7C:;
    cpu->gpr[30] = cpu->gpr[30] + 1u;   /* addi r30,r30,1 */
label_801FEF80:;
    cpu->gpr[26] = cpu->gpr[26] + 4u;   /* addi r26,r26,4 */
label_801FEF84:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)0);   /* lwz r0,0(r27) */
label_801FEF88:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_801FEF8C:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FEF64u;   /* loop yield: hand the head back */
        goto label_801FEF64;
    }   /* 12, 0, 0x801FEF64 */
label_801FEF90:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[25] = 0u;   /* li r25,0 */
label_801FEF94:;
    cpu->gpr[26] = 0u;   /* li r26,0 */
label_801FEF98:;
    goto label_801FEFD8;   /* b 0x801FEFD8 */
label_801FEF9C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)20);   /* lwz r3,20(r27) */
label_801FEFA0:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_801FEFA4:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[26]);   /* lwzx r31, r3, r26 */
label_801FEFA8:;
    cpu->gpr[30] = cpu->gpr[31] + 4u;   /* addi r30,r31,4 */
label_801FEFAC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_801FEFB0:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_801FEFB4:;
    cpu->lr = 0x801FEFB8u;   /* continuation of the call at 801FEFB4 */
    return 0x801F0544u;
label_801FEFD8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)12);   /* lwz r0,12(r27) */
label_801FEFDC:;
    { u32 val_a = (u32)(cpu->gpr[25]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r25, r0 */
label_801FEFE0:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FEF9Cu;   /* loop yield: hand the head back */
        goto label_801FEF9C;
    }   /* 12, 0, 0x801FEF9C */
label_801FEFE4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[25] = 0u;   /* li r25,0 */
label_801FEFE8:;
    cpu->gpr[26] = 0u;   /* li r26,0 */
label_801FEFEC:;
    goto label_801FF02C;   /* b 0x801FF02C */
label_801FEFF0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)32);   /* lwz r3,32(r27) */
label_801FEFF4:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_801FEFF8:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[26]);   /* lwzx r31, r3, r26 */
label_801FEFFC:;
    cpu->gpr[30] = cpu->gpr[31] + 4u;   /* addi r30,r31,4 */
label_801FF000:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_801FF004:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_801FF008:;
    cpu->lr = 0x801FF00Cu;   /* continuation of the call at 801FF008 */
    return 0x801F0544u;
label_801FF02C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)24);   /* lwz r0,24(r27) */
label_801FF030:;
    { u32 val_a = (u32)(cpu->gpr[25]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r25, r0 */
label_801FF034:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FEFF0u;   /* loop yield: hand the head back */
        goto label_801FEFF0;
    }   /* 12, 0, 0x801FEFF0 */
label_801FF038:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[25] = 0u;   /* li r25,0 */
label_801FF03C:;
    cpu->gpr[26] = 0u;   /* li r26,0 */
label_801FF040:;
    goto label_801FF080;   /* b 0x801FF080 */
label_801FF044:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)44);   /* lwz r3,44(r27) */
label_801FF048:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_801FF04C:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[26]);   /* lwzx r31, r3, r26 */
label_801FF050:;
    cpu->gpr[30] = cpu->gpr[31] + 4u;   /* addi r30,r31,4 */
label_801FF054:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_801FF058:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_801FF05C:;
    cpu->lr = 0x801FF060u;   /* continuation of the call at 801FF05C */
    return 0x801F0544u;
label_801FF080:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)36);   /* lwz r0,36(r27) */
label_801FF084:;
    { u32 val_a = (u32)(cpu->gpr[25]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r25, r0 */
label_801FF088:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FF044u;   /* loop yield: hand the head back */
        goto label_801FF044;
    }   /* 12, 0, 0x801FF044 */
label_801FF08C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[1] + 18u;   /* addi r31,r1,18 */
label_801FF090:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_801FF094:;
    cpu->gpr[26] = 0u;   /* li r26,0 */
label_801FF098:;
    goto label_801FF160;   /* b 0x801FF160 */
label_801FF09C:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)56);   /* lwz r4,56(r27) */
label_801FF0A0:;
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
label_801FF0A4:;
    cpu->gpr[3] = cpu->gpr[1] + 16u;   /* addi r3,r1,16 */
label_801FF0A8:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[26]);   /* lwzx r6, r4, r26 */
label_801FF0AC:;
    cpu->gpr[4] = cpu->gpr[6] + 4u;   /* addi r4,r6,4 */
label_801FF0B0:;
    cpu->gpr[30] = cpu->gpr[6] + 12u;   /* addi r30,r6,12 */
label_801FF0B4:;
    cpu->lr = 0x801FF0B8u;   /* continuation of the call at 801FF0B4 */
    return 0x801F0758u;
label_801FF160:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)48);   /* lwz r0,48(r27) */
label_801FF164:;
    { u32 val_a = (u32)(cpu->gpr[29]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r29, r0 */
label_801FF168:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FF09Cu;   /* loop yield: hand the head back */
        goto label_801FF09C;
    }   /* 12, 0, 0x801FF09C */
label_801FF16C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[25] = 0u;   /* li r25,0 */
label_801FF170:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_801FF174:;
    goto label_801FF198;   /* b 0x801FF198 */
label_801FF178:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)68);   /* lwz r3,68(r27) */
label_801FF17C:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_801FF180:;
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[29]);   /* lwzx r26, r3, r29 */
label_801FF184:;
    cpu->gpr[3] = cpu->gpr[26] + 4u;   /* addi r3,r26,4 */
label_801FF188:;
    cpu->lr = 0x801FF18Cu;   /* continuation of the call at 801FF188 */
    return 0x801F03ACu;
label_801FF198:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)60);   /* lwz r0,60(r27) */
label_801FF19C:;
    { u32 val_a = (u32)(cpu->gpr[25]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r25, r0 */
label_801FF1A0:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FF178u;   /* loop yield: hand the head back */
        goto label_801FF178;
    }   /* 12, 0, 0x801FF178 */
label_801FF1A4:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)36; for (u32 k = 25u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 25u)); }   /* lmw r25, 36(r1) */
label_801FF1A8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r0,68(r1) */
label_801FF1AC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_801FF1B0:;
    cpu->gpr[1] = cpu->gpr[1] + 64u;   /* addi r1,r1,64 */
label_801FF1B4:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_801FEFB8(CPUState* cpu) {
    goto label_801FEFB8;   /* the region is a graph: enter at the row's pc */
label_801FEF9C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)20);   /* lwz r3,20(r27) */
label_801FEFA0:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_801FEFA4:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[26]);   /* lwzx r31, r3, r26 */
label_801FEFA8:;
    cpu->gpr[30] = cpu->gpr[31] + 4u;   /* addi r30,r31,4 */
label_801FEFAC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_801FEFB0:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_801FEFB4:;
    cpu->lr = 0x801FEFB8u;   /* continuation of the call at 801FEFB4 */
    return 0x801F0544u;
label_801FEFB8:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[29] + 1u;   /* addi r29,r29,1 */
label_801FEFBC:;
    tls_stf32(cpu, cpu->gpr[31] + (u32)(s32)44, (f32)cpu->fpr[1]);   /* stfs f1,44(r31) */
label_801FEFC0:;
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(5u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 5 */
label_801FEFC4:;
    cpu->gpr[30] = cpu->gpr[30] + 8u;   /* addi r30,r30,8 */
label_801FEFC8:;
    cpu->gpr[31] = cpu->gpr[31] + 4u;   /* addi r31,r31,4 */
label_801FEFCC:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FEFACu;   /* loop yield: hand the head back */
        goto label_801FEFAC;
    }   /* 12, 0, 0x801FEFAC */
label_801FEFD0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[25] = cpu->gpr[25] + 1u;   /* addi r25,r25,1 */
label_801FEFD4:;
    cpu->gpr[26] = cpu->gpr[26] + 4u;   /* addi r26,r26,4 */
label_801FEFD8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)12);   /* lwz r0,12(r27) */
label_801FEFDC:;
    { u32 val_a = (u32)(cpu->gpr[25]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r25, r0 */
label_801FEFE0:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FEF9Cu;   /* loop yield: hand the head back */
        goto label_801FEF9C;
    }   /* 12, 0, 0x801FEF9C */
label_801FEFE4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[25] = 0u;   /* li r25,0 */
label_801FEFE8:;
    cpu->gpr[26] = 0u;   /* li r26,0 */
label_801FEFEC:;
    goto label_801FF02C;   /* b 0x801FF02C */
label_801FEFF0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)32);   /* lwz r3,32(r27) */
label_801FEFF4:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_801FEFF8:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[26]);   /* lwzx r31, r3, r26 */
label_801FEFFC:;
    cpu->gpr[30] = cpu->gpr[31] + 4u;   /* addi r30,r31,4 */
label_801FF000:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_801FF004:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_801FF008:;
    cpu->lr = 0x801FF00Cu;   /* continuation of the call at 801FF008 */
    return 0x801F0544u;
label_801FF02C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)24);   /* lwz r0,24(r27) */
label_801FF030:;
    { u32 val_a = (u32)(cpu->gpr[25]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r25, r0 */
label_801FF034:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FEFF0u;   /* loop yield: hand the head back */
        goto label_801FEFF0;
    }   /* 12, 0, 0x801FEFF0 */
label_801FF038:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[25] = 0u;   /* li r25,0 */
label_801FF03C:;
    cpu->gpr[26] = 0u;   /* li r26,0 */
label_801FF040:;
    goto label_801FF080;   /* b 0x801FF080 */
label_801FF044:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)44);   /* lwz r3,44(r27) */
label_801FF048:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_801FF04C:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[26]);   /* lwzx r31, r3, r26 */
label_801FF050:;
    cpu->gpr[30] = cpu->gpr[31] + 4u;   /* addi r30,r31,4 */
label_801FF054:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_801FF058:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_801FF05C:;
    cpu->lr = 0x801FF060u;   /* continuation of the call at 801FF05C */
    return 0x801F0544u;
label_801FF080:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)36);   /* lwz r0,36(r27) */
label_801FF084:;
    { u32 val_a = (u32)(cpu->gpr[25]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r25, r0 */
label_801FF088:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FF044u;   /* loop yield: hand the head back */
        goto label_801FF044;
    }   /* 12, 0, 0x801FF044 */
label_801FF08C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[1] + 18u;   /* addi r31,r1,18 */
label_801FF090:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_801FF094:;
    cpu->gpr[26] = 0u;   /* li r26,0 */
label_801FF098:;
    goto label_801FF160;   /* b 0x801FF160 */
label_801FF09C:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)56);   /* lwz r4,56(r27) */
label_801FF0A0:;
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
label_801FF0A4:;
    cpu->gpr[3] = cpu->gpr[1] + 16u;   /* addi r3,r1,16 */
label_801FF0A8:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[26]);   /* lwzx r6, r4, r26 */
label_801FF0AC:;
    cpu->gpr[4] = cpu->gpr[6] + 4u;   /* addi r4,r6,4 */
label_801FF0B0:;
    cpu->gpr[30] = cpu->gpr[6] + 12u;   /* addi r30,r6,12 */
label_801FF0B4:;
    cpu->lr = 0x801FF0B8u;   /* continuation of the call at 801FF0B4 */
    return 0x801F0758u;
label_801FF160:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)48);   /* lwz r0,48(r27) */
label_801FF164:;
    { u32 val_a = (u32)(cpu->gpr[29]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r29, r0 */
label_801FF168:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FF09Cu;   /* loop yield: hand the head back */
        goto label_801FF09C;
    }   /* 12, 0, 0x801FF09C */
label_801FF16C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[25] = 0u;   /* li r25,0 */
label_801FF170:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_801FF174:;
    goto label_801FF198;   /* b 0x801FF198 */
label_801FF178:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)68);   /* lwz r3,68(r27) */
label_801FF17C:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_801FF180:;
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[29]);   /* lwzx r26, r3, r29 */
label_801FF184:;
    cpu->gpr[3] = cpu->gpr[26] + 4u;   /* addi r3,r26,4 */
label_801FF188:;
    cpu->lr = 0x801FF18Cu;   /* continuation of the call at 801FF188 */
    return 0x801F03ACu;
label_801FF198:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)60);   /* lwz r0,60(r27) */
label_801FF19C:;
    { u32 val_a = (u32)(cpu->gpr[25]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r25, r0 */
label_801FF1A0:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FF178u;   /* loop yield: hand the head back */
        goto label_801FF178;
    }   /* 12, 0, 0x801FF178 */
label_801FF1A4:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)36; for (u32 k = 25u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 25u)); }   /* lmw r25, 36(r1) */
label_801FF1A8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r0,68(r1) */
label_801FF1AC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_801FF1B0:;
    cpu->gpr[1] = cpu->gpr[1] + 64u;   /* addi r1,r1,64 */
label_801FF1B4:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_801FF00C(CPUState* cpu) {
    goto label_801FF00C;   /* the region is a graph: enter at the row's pc */
label_801FEFF0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)32);   /* lwz r3,32(r27) */
label_801FEFF4:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_801FEFF8:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[26]);   /* lwzx r31, r3, r26 */
label_801FEFFC:;
    cpu->gpr[30] = cpu->gpr[31] + 4u;   /* addi r30,r31,4 */
label_801FF000:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_801FF004:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_801FF008:;
    cpu->lr = 0x801FF00Cu;   /* continuation of the call at 801FF008 */
    return 0x801F0544u;
label_801FF00C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[29] + 1u;   /* addi r29,r29,1 */
label_801FF010:;
    tls_stf32(cpu, cpu->gpr[31] + (u32)(s32)36, (f32)cpu->fpr[1]);   /* stfs f1,36(r31) */
label_801FF014:;
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 4 */
label_801FF018:;
    cpu->gpr[30] = cpu->gpr[30] + 8u;   /* addi r30,r30,8 */
label_801FF01C:;
    cpu->gpr[31] = cpu->gpr[31] + 4u;   /* addi r31,r31,4 */
label_801FF020:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FF000u;   /* loop yield: hand the head back */
        goto label_801FF000;
    }   /* 12, 0, 0x801FF000 */
label_801FF024:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[25] = cpu->gpr[25] + 1u;   /* addi r25,r25,1 */
label_801FF028:;
    cpu->gpr[26] = cpu->gpr[26] + 4u;   /* addi r26,r26,4 */
label_801FF02C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)24);   /* lwz r0,24(r27) */
label_801FF030:;
    { u32 val_a = (u32)(cpu->gpr[25]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r25, r0 */
label_801FF034:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FEFF0u;   /* loop yield: hand the head back */
        goto label_801FEFF0;
    }   /* 12, 0, 0x801FEFF0 */
label_801FF038:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[25] = 0u;   /* li r25,0 */
label_801FF03C:;
    cpu->gpr[26] = 0u;   /* li r26,0 */
label_801FF040:;
    goto label_801FF080;   /* b 0x801FF080 */
label_801FF044:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)44);   /* lwz r3,44(r27) */
label_801FF048:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_801FF04C:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[26]);   /* lwzx r31, r3, r26 */
label_801FF050:;
    cpu->gpr[30] = cpu->gpr[31] + 4u;   /* addi r30,r31,4 */
label_801FF054:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_801FF058:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_801FF05C:;
    cpu->lr = 0x801FF060u;   /* continuation of the call at 801FF05C */
    return 0x801F0544u;
label_801FF080:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)36);   /* lwz r0,36(r27) */
label_801FF084:;
    { u32 val_a = (u32)(cpu->gpr[25]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r25, r0 */
label_801FF088:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FF044u;   /* loop yield: hand the head back */
        goto label_801FF044;
    }   /* 12, 0, 0x801FF044 */
label_801FF08C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[1] + 18u;   /* addi r31,r1,18 */
label_801FF090:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_801FF094:;
    cpu->gpr[26] = 0u;   /* li r26,0 */
label_801FF098:;
    goto label_801FF160;   /* b 0x801FF160 */
label_801FF09C:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)56);   /* lwz r4,56(r27) */
label_801FF0A0:;
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
label_801FF0A4:;
    cpu->gpr[3] = cpu->gpr[1] + 16u;   /* addi r3,r1,16 */
label_801FF0A8:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[26]);   /* lwzx r6, r4, r26 */
label_801FF0AC:;
    cpu->gpr[4] = cpu->gpr[6] + 4u;   /* addi r4,r6,4 */
label_801FF0B0:;
    cpu->gpr[30] = cpu->gpr[6] + 12u;   /* addi r30,r6,12 */
label_801FF0B4:;
    cpu->lr = 0x801FF0B8u;   /* continuation of the call at 801FF0B4 */
    return 0x801F0758u;
label_801FF160:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)48);   /* lwz r0,48(r27) */
label_801FF164:;
    { u32 val_a = (u32)(cpu->gpr[29]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r29, r0 */
label_801FF168:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FF09Cu;   /* loop yield: hand the head back */
        goto label_801FF09C;
    }   /* 12, 0, 0x801FF09C */
label_801FF16C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[25] = 0u;   /* li r25,0 */
label_801FF170:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_801FF174:;
    goto label_801FF198;   /* b 0x801FF198 */
label_801FF178:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)68);   /* lwz r3,68(r27) */
label_801FF17C:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_801FF180:;
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[29]);   /* lwzx r26, r3, r29 */
label_801FF184:;
    cpu->gpr[3] = cpu->gpr[26] + 4u;   /* addi r3,r26,4 */
label_801FF188:;
    cpu->lr = 0x801FF18Cu;   /* continuation of the call at 801FF188 */
    return 0x801F03ACu;
label_801FF198:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)60);   /* lwz r0,60(r27) */
label_801FF19C:;
    { u32 val_a = (u32)(cpu->gpr[25]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r25, r0 */
label_801FF1A0:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FF178u;   /* loop yield: hand the head back */
        goto label_801FF178;
    }   /* 12, 0, 0x801FF178 */
label_801FF1A4:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)36; for (u32 k = 25u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 25u)); }   /* lmw r25, 36(r1) */
label_801FF1A8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r0,68(r1) */
label_801FF1AC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_801FF1B0:;
    cpu->gpr[1] = cpu->gpr[1] + 64u;   /* addi r1,r1,64 */
label_801FF1B4:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_801FF060(CPUState* cpu) {
    goto label_801FF060;   /* the region is a graph: enter at the row's pc */
label_801FF044:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)44);   /* lwz r3,44(r27) */
label_801FF048:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_801FF04C:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[26]);   /* lwzx r31, r3, r26 */
label_801FF050:;
    cpu->gpr[30] = cpu->gpr[31] + 4u;   /* addi r30,r31,4 */
label_801FF054:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_801FF058:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_801FF05C:;
    cpu->lr = 0x801FF060u;   /* continuation of the call at 801FF05C */
    return 0x801F0544u;
label_801FF060:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[29] + 1u;   /* addi r29,r29,1 */
label_801FF064:;
    tls_stf32(cpu, cpu->gpr[31] + (u32)(s32)36, (f32)cpu->fpr[1]);   /* stfs f1,36(r31) */
label_801FF068:;
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 4 */
label_801FF06C:;
    cpu->gpr[30] = cpu->gpr[30] + 8u;   /* addi r30,r30,8 */
label_801FF070:;
    cpu->gpr[31] = cpu->gpr[31] + 4u;   /* addi r31,r31,4 */
label_801FF074:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FF054u;   /* loop yield: hand the head back */
        goto label_801FF054;
    }   /* 12, 0, 0x801FF054 */
label_801FF078:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[25] = cpu->gpr[25] + 1u;   /* addi r25,r25,1 */
label_801FF07C:;
    cpu->gpr[26] = cpu->gpr[26] + 4u;   /* addi r26,r26,4 */
label_801FF080:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)36);   /* lwz r0,36(r27) */
label_801FF084:;
    { u32 val_a = (u32)(cpu->gpr[25]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r25, r0 */
label_801FF088:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FF044u;   /* loop yield: hand the head back */
        goto label_801FF044;
    }   /* 12, 0, 0x801FF044 */
label_801FF08C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[1] + 18u;   /* addi r31,r1,18 */
label_801FF090:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_801FF094:;
    cpu->gpr[26] = 0u;   /* li r26,0 */
label_801FF098:;
    goto label_801FF160;   /* b 0x801FF160 */
label_801FF09C:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)56);   /* lwz r4,56(r27) */
label_801FF0A0:;
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
label_801FF0A4:;
    cpu->gpr[3] = cpu->gpr[1] + 16u;   /* addi r3,r1,16 */
label_801FF0A8:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[26]);   /* lwzx r6, r4, r26 */
label_801FF0AC:;
    cpu->gpr[4] = cpu->gpr[6] + 4u;   /* addi r4,r6,4 */
label_801FF0B0:;
    cpu->gpr[30] = cpu->gpr[6] + 12u;   /* addi r30,r6,12 */
label_801FF0B4:;
    cpu->lr = 0x801FF0B8u;   /* continuation of the call at 801FF0B4 */
    return 0x801F0758u;
label_801FF160:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)48);   /* lwz r0,48(r27) */
label_801FF164:;
    { u32 val_a = (u32)(cpu->gpr[29]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r29, r0 */
label_801FF168:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FF09Cu;   /* loop yield: hand the head back */
        goto label_801FF09C;
    }   /* 12, 0, 0x801FF09C */
label_801FF16C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[25] = 0u;   /* li r25,0 */
label_801FF170:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_801FF174:;
    goto label_801FF198;   /* b 0x801FF198 */
label_801FF178:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)68);   /* lwz r3,68(r27) */
label_801FF17C:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_801FF180:;
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[29]);   /* lwzx r26, r3, r29 */
label_801FF184:;
    cpu->gpr[3] = cpu->gpr[26] + 4u;   /* addi r3,r26,4 */
label_801FF188:;
    cpu->lr = 0x801FF18Cu;   /* continuation of the call at 801FF188 */
    return 0x801F03ACu;
label_801FF198:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)60);   /* lwz r0,60(r27) */
label_801FF19C:;
    { u32 val_a = (u32)(cpu->gpr[25]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r25, r0 */
label_801FF1A0:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FF178u;   /* loop yield: hand the head back */
        goto label_801FF178;
    }   /* 12, 0, 0x801FF178 */
label_801FF1A4:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)36; for (u32 k = 25u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 25u)); }   /* lmw r25, 36(r1) */
label_801FF1A8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r0,68(r1) */
label_801FF1AC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_801FF1B0:;
    cpu->gpr[1] = cpu->gpr[1] + 64u;   /* addi r1,r1,64 */
label_801FF1B4:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_801FF0B8(CPUState* cpu) {
    goto label_801FF0B8;   /* the region is a graph: enter at the row's pc */
label_801FF09C:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)56);   /* lwz r4,56(r27) */
label_801FF0A0:;
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
label_801FF0A4:;
    cpu->gpr[3] = cpu->gpr[1] + 16u;   /* addi r3,r1,16 */
label_801FF0A8:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[26]);   /* lwzx r6, r4, r26 */
label_801FF0AC:;
    cpu->gpr[4] = cpu->gpr[6] + 4u;   /* addi r4,r6,4 */
label_801FF0B0:;
    cpu->gpr[30] = cpu->gpr[6] + 12u;   /* addi r30,r6,12 */
label_801FF0B4:;
    cpu->lr = 0x801FF0B8u;   /* continuation of the call at 801FF0B4 */
    return 0x801F0758u;
label_801FF0B8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r0,0(r30) */
label_801FF0BC:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm. r4, r0, 1, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[4]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_801FF0C0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_801FF0E8;   /* 4, 2, 0x801FF0E8 */
label_801FF0C4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r3,16(r1) */
label_801FF0C8:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 1) & 0x00000001u;   /* rlwinm. r0, r3, 1, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_801FF0CC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_801FF0E8;   /* 4, 2, 0x801FF0E8 */
label_801FF0D0:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
label_801FF0D4:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r30) */
label_801FF0D8:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r30) */
label_801FF0DC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r0,24(r1) */
label_801FF0E0:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r30) */
label_801FF0E4:;
    goto label_801FF144;   /* b 0x801FF144 */
label_801FF0E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_801FF0EC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_801FF0F8;   /* 12, 2, 0x801FF0F8 */
label_801FF0F0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)4);   /* lwz r5,4(r30) */
label_801FF0F4:;
    goto label_801FF100;   /* b 0x801FF100 */
label_801FF0F8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lbz r0,0(r30) */
label_801FF0FC:;
    cpu->gpr[5] = cpu->gpr[0] & 0x0000007Fu;   /* rlwinm r5,r0,0,25,31 */
label_801FF100:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r0,16(r1) */
label_801FF104:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm. r0, r0, 1, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_801FF108:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_801FF11C;   /* 4, 2, 0x801FF11C */
label_801FF10C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lbz r0,16(r1) */
label_801FF110:;
    cpu->gpr[6] = cpu->gpr[31];   /* or r6, r31, r31 */
label_801FF114:;
    cpu->gpr[0] = cpu->gpr[0] & 0x0000007Fu;   /* rlwinm r0,r0,0,25,31 */
label_801FF118:;
    goto label_801FF124;   /* b 0x801FF124 */
label_801FF11C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r6,24(r1) */
label_801FF120:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
label_801FF124:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lbz r3,8(r1) */
label_801FF128:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r0, 1, 0, 30 */
label_801FF12C:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)12, (u8)cpu->gpr[3]);   /* stb r3,12(r1) */
label_801FF130:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_801FF134:;
    cpu->gpr[7] = cpu->gpr[6] + cpu->gpr[0];   /* add r7, r6, r0 */
label_801FF138:;
    cpu->gpr[8] = cpu->gpr[1] + 12u;   /* addi r8,r1,12 */
label_801FF13C:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_801FF140:;
    cpu->lr = 0x801FF144u;   /* continuation of the call at 801FF140 */
    return 0x8006F72Cu;
label_801FF144:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r0,16(r1) */
label_801FF148:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm. r0, r0, 1, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_801FF14C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_801FF158;   /* 12, 2, 0x801FF158 */
label_801FF150:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r3,24(r1) */
label_801FF154:;
    cpu->lr = 0x801FF158u;   /* continuation of the call at 801FF154 */
    return 0x80084684u;
label_801FF158:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[29] + 1u;   /* addi r29,r29,1 */
label_801FF15C:;
    cpu->gpr[26] = cpu->gpr[26] + 4u;   /* addi r26,r26,4 */
label_801FF160:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)48);   /* lwz r0,48(r27) */
label_801FF164:;
    { u32 val_a = (u32)(cpu->gpr[29]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r29, r0 */
label_801FF168:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FF09Cu;   /* loop yield: hand the head back */
        goto label_801FF09C;
    }   /* 12, 0, 0x801FF09C */
label_801FF16C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[25] = 0u;   /* li r25,0 */
label_801FF170:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_801FF174:;
    goto label_801FF198;   /* b 0x801FF198 */
label_801FF178:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)68);   /* lwz r3,68(r27) */
label_801FF17C:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_801FF180:;
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[29]);   /* lwzx r26, r3, r29 */
label_801FF184:;
    cpu->gpr[3] = cpu->gpr[26] + 4u;   /* addi r3,r26,4 */
label_801FF188:;
    cpu->lr = 0x801FF18Cu;   /* continuation of the call at 801FF188 */
    return 0x801F03ACu;
label_801FF198:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)60);   /* lwz r0,60(r27) */
label_801FF19C:;
    { u32 val_a = (u32)(cpu->gpr[25]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r25, r0 */
label_801FF1A0:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FF178u;   /* loop yield: hand the head back */
        goto label_801FF178;
    }   /* 12, 0, 0x801FF178 */
label_801FF1A4:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)36; for (u32 k = 25u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 25u)); }   /* lmw r25, 36(r1) */
label_801FF1A8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r0,68(r1) */
label_801FF1AC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_801FF1B0:;
    cpu->gpr[1] = cpu->gpr[1] + 64u;   /* addi r1,r1,64 */
label_801FF1B4:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_801FF144(CPUState* cpu) {
    goto label_801FF144;   /* the region is a graph: enter at the row's pc */
label_801FF09C:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)56);   /* lwz r4,56(r27) */
label_801FF0A0:;
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
label_801FF0A4:;
    cpu->gpr[3] = cpu->gpr[1] + 16u;   /* addi r3,r1,16 */
label_801FF0A8:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[26]);   /* lwzx r6, r4, r26 */
label_801FF0AC:;
    cpu->gpr[4] = cpu->gpr[6] + 4u;   /* addi r4,r6,4 */
label_801FF0B0:;
    cpu->gpr[30] = cpu->gpr[6] + 12u;   /* addi r30,r6,12 */
label_801FF0B4:;
    cpu->lr = 0x801FF0B8u;   /* continuation of the call at 801FF0B4 */
    return 0x801F0758u;
label_801FF144:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r0,16(r1) */
label_801FF148:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm. r0, r0, 1, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_801FF14C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_801FF158;   /* 12, 2, 0x801FF158 */
label_801FF150:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r3,24(r1) */
label_801FF154:;
    cpu->lr = 0x801FF158u;   /* continuation of the call at 801FF154 */
    return 0x80084684u;
label_801FF158:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[29] + 1u;   /* addi r29,r29,1 */
label_801FF15C:;
    cpu->gpr[26] = cpu->gpr[26] + 4u;   /* addi r26,r26,4 */
label_801FF160:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)48);   /* lwz r0,48(r27) */
label_801FF164:;
    { u32 val_a = (u32)(cpu->gpr[29]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r29, r0 */
label_801FF168:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FF09Cu;   /* loop yield: hand the head back */
        goto label_801FF09C;
    }   /* 12, 0, 0x801FF09C */
label_801FF16C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[25] = 0u;   /* li r25,0 */
label_801FF170:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_801FF174:;
    goto label_801FF198;   /* b 0x801FF198 */
label_801FF178:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)68);   /* lwz r3,68(r27) */
label_801FF17C:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_801FF180:;
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[29]);   /* lwzx r26, r3, r29 */
label_801FF184:;
    cpu->gpr[3] = cpu->gpr[26] + 4u;   /* addi r3,r26,4 */
label_801FF188:;
    cpu->lr = 0x801FF18Cu;   /* continuation of the call at 801FF188 */
    return 0x801F03ACu;
label_801FF198:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)60);   /* lwz r0,60(r27) */
label_801FF19C:;
    { u32 val_a = (u32)(cpu->gpr[25]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r25, r0 */
label_801FF1A0:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FF178u;   /* loop yield: hand the head back */
        goto label_801FF178;
    }   /* 12, 0, 0x801FF178 */
label_801FF1A4:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)36; for (u32 k = 25u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 25u)); }   /* lmw r25, 36(r1) */
label_801FF1A8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r0,68(r1) */
label_801FF1AC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_801FF1B0:;
    cpu->gpr[1] = cpu->gpr[1] + 64u;   /* addi r1,r1,64 */
label_801FF1B4:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_801FF158(CPUState* cpu) {
    goto label_801FF158;   /* the region is a graph: enter at the row's pc */
label_801FF09C:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)56);   /* lwz r4,56(r27) */
label_801FF0A0:;
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
label_801FF0A4:;
    cpu->gpr[3] = cpu->gpr[1] + 16u;   /* addi r3,r1,16 */
label_801FF0A8:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[26]);   /* lwzx r6, r4, r26 */
label_801FF0AC:;
    cpu->gpr[4] = cpu->gpr[6] + 4u;   /* addi r4,r6,4 */
label_801FF0B0:;
    cpu->gpr[30] = cpu->gpr[6] + 12u;   /* addi r30,r6,12 */
label_801FF0B4:;
    cpu->lr = 0x801FF0B8u;   /* continuation of the call at 801FF0B4 */
    return 0x801F0758u;
label_801FF158:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[29] + 1u;   /* addi r29,r29,1 */
label_801FF15C:;
    cpu->gpr[26] = cpu->gpr[26] + 4u;   /* addi r26,r26,4 */
label_801FF160:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)48);   /* lwz r0,48(r27) */
label_801FF164:;
    { u32 val_a = (u32)(cpu->gpr[29]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r29, r0 */
label_801FF168:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FF09Cu;   /* loop yield: hand the head back */
        goto label_801FF09C;
    }   /* 12, 0, 0x801FF09C */
label_801FF16C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[25] = 0u;   /* li r25,0 */
label_801FF170:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_801FF174:;
    goto label_801FF198;   /* b 0x801FF198 */
label_801FF178:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)68);   /* lwz r3,68(r27) */
label_801FF17C:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_801FF180:;
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[29]);   /* lwzx r26, r3, r29 */
label_801FF184:;
    cpu->gpr[3] = cpu->gpr[26] + 4u;   /* addi r3,r26,4 */
label_801FF188:;
    cpu->lr = 0x801FF18Cu;   /* continuation of the call at 801FF188 */
    return 0x801F03ACu;
label_801FF198:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)60);   /* lwz r0,60(r27) */
label_801FF19C:;
    { u32 val_a = (u32)(cpu->gpr[25]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r25, r0 */
label_801FF1A0:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FF178u;   /* loop yield: hand the head back */
        goto label_801FF178;
    }   /* 12, 0, 0x801FF178 */
label_801FF1A4:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)36; for (u32 k = 25u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 25u)); }   /* lmw r25, 36(r1) */
label_801FF1A8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r0,68(r1) */
label_801FF1AC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_801FF1B0:;
    cpu->gpr[1] = cpu->gpr[1] + 64u;   /* addi r1,r1,64 */
label_801FF1B4:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_801FF18C(CPUState* cpu) {
    goto label_801FF18C;   /* the region is a graph: enter at the row's pc */
label_801FF178:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)68);   /* lwz r3,68(r27) */
label_801FF17C:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_801FF180:;
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[29]);   /* lwzx r26, r3, r29 */
label_801FF184:;
    cpu->gpr[3] = cpu->gpr[26] + 4u;   /* addi r3,r26,4 */
label_801FF188:;
    cpu->lr = 0x801FF18Cu;   /* continuation of the call at 801FF188 */
    return 0x801F03ACu;
label_801FF18C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[26] + (u32)(s32)12, cpu->gpr[3]);   /* stw r3,12(r26) */
label_801FF190:;
    cpu->gpr[25] = cpu->gpr[25] + 1u;   /* addi r25,r25,1 */
label_801FF194:;
    cpu->gpr[29] = cpu->gpr[29] + 4u;   /* addi r29,r29,4 */
label_801FF198:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)60);   /* lwz r0,60(r27) */
label_801FF19C:;
    { u32 val_a = (u32)(cpu->gpr[25]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r25, r0 */
label_801FF1A0:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801FF178u;   /* loop yield: hand the head back */
        goto label_801FF178;
    }   /* 12, 0, 0x801FF178 */
label_801FF1A4:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)36; for (u32 k = 25u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 25u)); }   /* lmw r25, 36(r1) */
label_801FF1A8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r0,68(r1) */
label_801FF1AC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_801FF1B0:;
    cpu->gpr[1] = cpu->gpr[1] + 64u;   /* addi r1,r1,64 */
label_801FF1B4:;
    return cpu->lr;   /* blr */
}
