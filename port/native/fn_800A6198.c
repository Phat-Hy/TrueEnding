/* Port of fn_800A6198 (0x800A6198, game_?.c) - 7 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 5 pieces are REFUSED rather than approximated. A piece that contains a branch is emitted as a
 * REGION (5c.46 AP-DH): the whole instruction set every path reaches, rendered as C control flow,
 * with each exit the body's own hand-over - so one row covers a piece that can end at any one of
 * several calls, or at a call on one path and its own return on another.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x800A6198  tls_native_fn_800A6198  pc  none  yield:0x800A61EC   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x800A61FC  tls_native_fn_800A61FC  pc  none  0x80682544	0x800A620C   # piece 1
// PORT-ROW: 0x800A620C  tls_native_fn_800A620C  pc  none  yield:0x800A5B40   # piece 2 (returns cpu->lr)
// PORT-ROW: 0x800A63E0  tls_native_fn_800A63E0  pc  none  ret:148,yield:0x800A6198,yield:0x800A61EC,yield:0x800A646C,selfdc   # piece 8 (returns the caller's lr from r1+148 - 4 columns?)
// PORT-ROW: 0x800A6400  tls_native_fn_800A6400  pc  none  ret:148,yield:0x800A6198,yield:0x800A61EC,yield:0x800A646C,selfdc   # piece 9 (returns the caller's lr from r1+148 - 4 columns?)
// PORT-ROW: 0x800A6420  tls_native_fn_800A6420  pc  none  ret:148,yield:0x800A6198,yield:0x800A61EC,yield:0x800A646C,selfdc   # piece 10 (returns the caller's lr from r1+148 - 4 columns?)
// PORT-ROW: 0x800A6440  tls_native_fn_800A6440  pc  none  ret:148,yield:0x800A6198,yield:0x800A61EC,yield:0x800A646C,selfdc   # piece 11 (returns the caller's lr from r1+148 - 4 columns?)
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

u32 tls_native_fn_800A6198(CPUState* cpu) {
    goto label_800A6198;   /* the region is a graph: enter at the row's pc */
label_800A6198:;
    cpu->downcount -= 31u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-144; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -144(r1) */
label_800A619C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800A61A0:;
    cpu->gpr[6] = 0x80780000u;   /* lis r6,-32648 */
label_800A61A4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)148, cpu->gpr[0]);   /* stw r0,148(r1) */
label_800A61A8:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)80; for (u32 k = 16u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 16u), cpu->gpr[k]); }   /* stmw r16, 80(r1) */
label_800A61AC:;
    cpu->gpr[25] = 0x80730000u;   /* lis r25,-32653 */
label_800A61B0:;
    cpu->gpr[16] = cpu->gpr[3];   /* or r16, r3, r3 */
label_800A61B4:;
    cpu->gpr[20] = cpu->gpr[4];   /* or r20, r4, r4 */
label_800A61B8:;
    cpu->gpr[17] = cpu->gpr[5];   /* or r17, r5, r5 */
label_800A61BC:;
    cpu->gpr[22] = cpu->gpr[6] + 4294937400u;   /* addi r22,r6,-29896 */
label_800A61C0:;
    cpu->gpr[26] = cpu->gpr[25] + 10728u;   /* addi r26,r25,10728 */
label_800A61C4:;
    cpu->gpr[19] = 0u;   /* li r19,0 */
label_800A61C8:;
    cpu->gpr[18] = 0u;   /* li r18,0 */
label_800A61CC:;
    cpu->gpr[23] = 0u;   /* li r23,0 */
label_800A61D0:;
    cpu->gpr[24] = 105u;   /* li r24,105 */
label_800A61D4:;
    cpu->gpr[30] = 109u;   /* li r30,109 */
label_800A61D8:;
    cpu->gpr[29] = 112u;   /* li r29,112 */
label_800A61DC:;
    cpu->gpr[28] = 110u;   /* li r28,110 */
label_800A61E0:;
    cpu->gpr[27] = 120u;   /* li r27,120 */
label_800A61E4:;
    cpu->gpr[31] = 1u;   /* li r31,1 */
label_800A61E8:;
    goto label_800A67B0;   /* b 0x800A67B0 */
label_800A61EC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A61F0:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800A61F4:;
    cpu->gpr[5] = 64u;   /* li r5,64 */
label_800A61F8:;
    cpu->lr = 0x800A61FCu;   /* continuation of the call at 800A61F8 */
    return 0x80006648u;
label_800A67B0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[20] + (u32)(s32)0);   /* lbz r0,0(r20) */
label_800A67B4:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A67B8:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A61ECu;   /* loop yield: hand the head back */
        goto label_800A61EC;
    }   /* 4, 2, 0x800A61EC */
label_800A67BC:;
    cpu->downcount -= 17u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[19];   /* or r3, r19, r19 */
label_800A67C0:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)80; for (u32 k = 16u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 16u)); }   /* lmw r16, 80(r1) */
label_800A67C4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)148);   /* lwz r0,148(r1) */
label_800A67C8:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800A67CC:;
    cpu->gpr[1] = cpu->gpr[1] + 144u;   /* addi r1,r1,144 */
label_800A67D0:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_800A61FC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[20];   /* or r3, r20, r20 */
    cpu->gpr[4] = cpu->gpr[25] + 10728u;   /* addi r4,r25,10728 */
    cpu->gpr[5] = 3u;   /* li r5,3 */
    cpu->lr = 0x800A620Cu;
    return 0x80682544u;
}

u32 tls_native_fn_800A620C(CPUState* cpu) {
    goto label_800A620C;   /* the region is a graph: enter at the row's pc */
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
label_800A620C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] ? (u32)__builtin_clz(cpu->gpr[3]) : 32u;   /* cntlzw r0, r3 */
label_800A6210:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm. r0, r0, 27, 5, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A6214:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A6340;   /* 12, 2, 0x800A6340 */
label_800A6218:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[20];   /* or r4, r20, r20 */
label_800A621C:;
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A6220:;
    cpu->lr = 0x800A6224u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800A5B40u;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_800A5B40;   /* INLINED: the callee cannot return, so its code is in this region */
label_800A6340:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[20];   /* or r3, r20, r20 */
label_800A6344:;
    cpu->gpr[4] = cpu->gpr[26] + 4u;   /* addi r4,r26,4 */
label_800A6348:;
    cpu->gpr[5] = 3u;   /* li r5,3 */
label_800A634C:;
    cpu->lr = 0x800A6350u;   /* continuation of the call at 800A634C */
    return 0x80682544u;
}

u32 tls_native_fn_800A63E0(CPUState* cpu) {
    goto label_800A63E0;   /* the region is a graph: enter at the row's pc */
label_800A61EC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A61F0:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800A61F4:;
    cpu->gpr[5] = 64u;   /* li r5,64 */
label_800A61F8:;
    cpu->lr = 0x800A61FCu;   /* continuation of the call at 800A61F8 */
    return 0x80006648u;
label_800A63E0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800A63E4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A63F0;   /* 4, 2, 0x800A63F0 */
label_800A63E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_800A63EC:;
    goto label_800A6450;   /* b 0x800A6450 */
label_800A63F0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A63F4:;
    cpu->gpr[4] = cpu->gpr[26] + 8u;   /* addi r4,r26,8 */
label_800A63F8:;
    cpu->gpr[5] = 3u;   /* li r5,3 */
label_800A63FC:;
    cpu->lr = 0x800A6400u;   /* continuation of the call at 800A63FC */
    return 0x80682544u;
label_800A6450:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[20] + (u32)(s32)0);   /* lbz r0,0(r20) */
label_800A6454:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(40u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 40 */
label_800A6458:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A67B0;   /* 4, 2, 0x800A67B0 */
label_800A645C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A6460:;
    cpu->gpr[4] = cpu->gpr[20] + 1u;   /* addi r4,r20,1 */
label_800A6464:;
    cpu->gpr[6] = 1u;   /* li r6,1 */
label_800A6468:;
    goto label_800A64A8;   /* b 0x800A64A8 */
label_800A646C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[7];   /* extsb r0, r7 */
label_800A6470:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(40u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 40 */
label_800A6474:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A6480;   /* 4, 2, 0x800A6480 */
label_800A6478:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[6] + 1u;   /* addi r6,r6,1 */
label_800A647C:;
    goto label_800A6498;   /* b 0x800A6498 */
label_800A6480:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(41u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 41 */
label_800A6484:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A6498;   /* 4, 2, 0x800A6498 */
label_800A6488:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 tls_res = (u64)cpu->gpr[6] + (u64)(u32)(s32)-1u;
      cpu->gpr[6] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r6, r6, -1 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[6]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A648C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A6498;   /* 4, 2, 0x800A6498 */
label_800A6490:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[20] = cpu->gpr[4] + 1u;   /* addi r20,r4,1 */
label_800A6494:;
    goto label_800A64B8;   /* b 0x800A64B8 */
label_800A6498:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lbz r0,0(r4) */
label_800A649C:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_800A64A0:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)0, (u8)cpu->gpr[0]);   /* stb r0,0(r3) */
label_800A64A4:;
    cpu->gpr[3] = cpu->gpr[3] + 1u;   /* addi r3,r3,1 */
label_800A64A8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lbz r7,0(r4) */
label_800A64AC:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[7];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A64B0:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A646Cu;   /* loop yield: hand the head back */
        goto label_800A646C;
    }   /* 4, 2, 0x800A646C */
label_800A64B4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[20] = 0u;   /* li r20,0 */
label_800A64B8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[16];   /* or r3, r16, r16 */
label_800A64BC:;
    cpu->gpr[4] = cpu->gpr[1] + 8u;   /* addi r4,r1,8 */
label_800A64C0:;
    cpu->lr = 0x800A64C4u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800A6198u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x800A6198u, &tls_cyc);   /* in-block call 0x800A6198 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x800A64C4u))
        return 0x800A64C4u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_800A64C4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[18]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r18, 0 */
label_800A64C8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A64E0;   /* 12, 2, 0x800A64E0 */
label_800A64CC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[18] + (u32)(s32)12);   /* lwz r0,12(r18) */
label_800A64D0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800A64D4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A64E0;   /* 4, 2, 0x800A64E0 */
label_800A64D8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[18] + (u32)(s32)12, cpu->gpr[3]);   /* stw r3,12(r18) */
label_800A64DC:;
    goto label_800A67B0;   /* b 0x800A67B0 */
label_800A64E0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[19]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r19, 0 */
label_800A64E4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A67B0;   /* 4, 2, 0x800A67B0 */
label_800A64E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[19] = cpu->gpr[3];   /* or r19, r3, r3 */
label_800A64EC:;
    goto label_800A67B0;   /* b 0x800A67B0 */
label_800A67B0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[20] + (u32)(s32)0);   /* lbz r0,0(r20) */
label_800A67B4:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A67B8:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A61ECu;   /* loop yield: hand the head back */
        goto label_800A61EC;
    }   /* 4, 2, 0x800A61EC */
label_800A67BC:;
    cpu->downcount -= 17u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[19];   /* or r3, r19, r19 */
label_800A67C0:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)80; for (u32 k = 16u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 16u)); }   /* lmw r16, 80(r1) */
label_800A67C4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)148);   /* lwz r0,148(r1) */
label_800A67C8:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800A67CC:;
    cpu->gpr[1] = cpu->gpr[1] + 144u;   /* addi r1,r1,144 */
label_800A67D0:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_800A6400(CPUState* cpu) {
    goto label_800A6400;   /* the region is a graph: enter at the row's pc */
label_800A61EC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A61F0:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800A61F4:;
    cpu->gpr[5] = 64u;   /* li r5,64 */
label_800A61F8:;
    cpu->lr = 0x800A61FCu;   /* continuation of the call at 800A61F8 */
    return 0x80006648u;
label_800A6400:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800A6404:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A6410;   /* 4, 2, 0x800A6410 */
label_800A6408:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_800A640C:;
    goto label_800A6450;   /* b 0x800A6450 */
label_800A6410:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A6414:;
    cpu->gpr[4] = cpu->gpr[26] + 12u;   /* addi r4,r26,12 */
label_800A6418:;
    cpu->gpr[5] = 3u;   /* li r5,3 */
label_800A641C:;
    cpu->lr = 0x800A6420u;   /* continuation of the call at 800A641C */
    return 0x80682544u;
label_800A6450:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[20] + (u32)(s32)0);   /* lbz r0,0(r20) */
label_800A6454:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(40u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 40 */
label_800A6458:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A67B0;   /* 4, 2, 0x800A67B0 */
label_800A645C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A6460:;
    cpu->gpr[4] = cpu->gpr[20] + 1u;   /* addi r4,r20,1 */
label_800A6464:;
    cpu->gpr[6] = 1u;   /* li r6,1 */
label_800A6468:;
    goto label_800A64A8;   /* b 0x800A64A8 */
label_800A646C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[7];   /* extsb r0, r7 */
label_800A6470:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(40u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 40 */
label_800A6474:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A6480;   /* 4, 2, 0x800A6480 */
label_800A6478:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[6] + 1u;   /* addi r6,r6,1 */
label_800A647C:;
    goto label_800A6498;   /* b 0x800A6498 */
label_800A6480:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(41u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 41 */
label_800A6484:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A6498;   /* 4, 2, 0x800A6498 */
label_800A6488:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 tls_res = (u64)cpu->gpr[6] + (u64)(u32)(s32)-1u;
      cpu->gpr[6] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r6, r6, -1 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[6]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A648C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A6498;   /* 4, 2, 0x800A6498 */
label_800A6490:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[20] = cpu->gpr[4] + 1u;   /* addi r20,r4,1 */
label_800A6494:;
    goto label_800A64B8;   /* b 0x800A64B8 */
label_800A6498:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lbz r0,0(r4) */
label_800A649C:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_800A64A0:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)0, (u8)cpu->gpr[0]);   /* stb r0,0(r3) */
label_800A64A4:;
    cpu->gpr[3] = cpu->gpr[3] + 1u;   /* addi r3,r3,1 */
label_800A64A8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lbz r7,0(r4) */
label_800A64AC:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[7];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A64B0:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A646Cu;   /* loop yield: hand the head back */
        goto label_800A646C;
    }   /* 4, 2, 0x800A646C */
label_800A64B4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[20] = 0u;   /* li r20,0 */
label_800A64B8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[16];   /* or r3, r16, r16 */
label_800A64BC:;
    cpu->gpr[4] = cpu->gpr[1] + 8u;   /* addi r4,r1,8 */
label_800A64C0:;
    cpu->lr = 0x800A64C4u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800A6198u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x800A6198u, &tls_cyc);   /* in-block call 0x800A6198 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x800A64C4u))
        return 0x800A64C4u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_800A64C4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[18]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r18, 0 */
label_800A64C8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A64E0;   /* 12, 2, 0x800A64E0 */
label_800A64CC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[18] + (u32)(s32)12);   /* lwz r0,12(r18) */
label_800A64D0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800A64D4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A64E0;   /* 4, 2, 0x800A64E0 */
label_800A64D8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[18] + (u32)(s32)12, cpu->gpr[3]);   /* stw r3,12(r18) */
label_800A64DC:;
    goto label_800A67B0;   /* b 0x800A67B0 */
label_800A64E0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[19]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r19, 0 */
label_800A64E4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A67B0;   /* 4, 2, 0x800A67B0 */
label_800A64E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[19] = cpu->gpr[3];   /* or r19, r3, r3 */
label_800A64EC:;
    goto label_800A67B0;   /* b 0x800A67B0 */
label_800A67B0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[20] + (u32)(s32)0);   /* lbz r0,0(r20) */
label_800A67B4:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A67B8:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A61ECu;   /* loop yield: hand the head back */
        goto label_800A61EC;
    }   /* 4, 2, 0x800A61EC */
label_800A67BC:;
    cpu->downcount -= 17u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[19];   /* or r3, r19, r19 */
label_800A67C0:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)80; for (u32 k = 16u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 16u)); }   /* lmw r16, 80(r1) */
label_800A67C4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)148);   /* lwz r0,148(r1) */
label_800A67C8:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800A67CC:;
    cpu->gpr[1] = cpu->gpr[1] + 144u;   /* addi r1,r1,144 */
label_800A67D0:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_800A6420(CPUState* cpu) {
    goto label_800A6420;   /* the region is a graph: enter at the row's pc */
label_800A61EC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A61F0:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800A61F4:;
    cpu->gpr[5] = 64u;   /* li r5,64 */
label_800A61F8:;
    cpu->lr = 0x800A61FCu;   /* continuation of the call at 800A61F8 */
    return 0x80006648u;
label_800A6420:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800A6424:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A6430;   /* 4, 2, 0x800A6430 */
label_800A6428:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[5] = 2u;   /* li r5,2 */
label_800A642C:;
    goto label_800A6450;   /* b 0x800A6450 */
label_800A6430:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A6434:;
    cpu->gpr[4] = cpu->gpr[26] + 16u;   /* addi r4,r26,16 */
label_800A6438:;
    cpu->gpr[5] = 3u;   /* li r5,3 */
label_800A643C:;
    cpu->lr = 0x800A6440u;   /* continuation of the call at 800A643C */
    return 0x80682544u;
label_800A6450:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[20] + (u32)(s32)0);   /* lbz r0,0(r20) */
label_800A6454:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(40u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 40 */
label_800A6458:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A67B0;   /* 4, 2, 0x800A67B0 */
label_800A645C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A6460:;
    cpu->gpr[4] = cpu->gpr[20] + 1u;   /* addi r4,r20,1 */
label_800A6464:;
    cpu->gpr[6] = 1u;   /* li r6,1 */
label_800A6468:;
    goto label_800A64A8;   /* b 0x800A64A8 */
label_800A646C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[7];   /* extsb r0, r7 */
label_800A6470:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(40u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 40 */
label_800A6474:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A6480;   /* 4, 2, 0x800A6480 */
label_800A6478:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[6] + 1u;   /* addi r6,r6,1 */
label_800A647C:;
    goto label_800A6498;   /* b 0x800A6498 */
label_800A6480:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(41u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 41 */
label_800A6484:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A6498;   /* 4, 2, 0x800A6498 */
label_800A6488:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 tls_res = (u64)cpu->gpr[6] + (u64)(u32)(s32)-1u;
      cpu->gpr[6] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r6, r6, -1 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[6]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A648C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A6498;   /* 4, 2, 0x800A6498 */
label_800A6490:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[20] = cpu->gpr[4] + 1u;   /* addi r20,r4,1 */
label_800A6494:;
    goto label_800A64B8;   /* b 0x800A64B8 */
label_800A6498:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lbz r0,0(r4) */
label_800A649C:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_800A64A0:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)0, (u8)cpu->gpr[0]);   /* stb r0,0(r3) */
label_800A64A4:;
    cpu->gpr[3] = cpu->gpr[3] + 1u;   /* addi r3,r3,1 */
label_800A64A8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lbz r7,0(r4) */
label_800A64AC:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[7];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A64B0:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A646Cu;   /* loop yield: hand the head back */
        goto label_800A646C;
    }   /* 4, 2, 0x800A646C */
label_800A64B4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[20] = 0u;   /* li r20,0 */
label_800A64B8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[16];   /* or r3, r16, r16 */
label_800A64BC:;
    cpu->gpr[4] = cpu->gpr[1] + 8u;   /* addi r4,r1,8 */
label_800A64C0:;
    cpu->lr = 0x800A64C4u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800A6198u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x800A6198u, &tls_cyc);   /* in-block call 0x800A6198 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x800A64C4u))
        return 0x800A64C4u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_800A64C4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[18]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r18, 0 */
label_800A64C8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A64E0;   /* 12, 2, 0x800A64E0 */
label_800A64CC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[18] + (u32)(s32)12);   /* lwz r0,12(r18) */
label_800A64D0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800A64D4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A64E0;   /* 4, 2, 0x800A64E0 */
label_800A64D8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[18] + (u32)(s32)12, cpu->gpr[3]);   /* stw r3,12(r18) */
label_800A64DC:;
    goto label_800A67B0;   /* b 0x800A67B0 */
label_800A64E0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[19]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r19, 0 */
label_800A64E4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A67B0;   /* 4, 2, 0x800A67B0 */
label_800A64E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[19] = cpu->gpr[3];   /* or r19, r3, r3 */
label_800A64EC:;
    goto label_800A67B0;   /* b 0x800A67B0 */
label_800A67B0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[20] + (u32)(s32)0);   /* lbz r0,0(r20) */
label_800A67B4:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A67B8:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A61ECu;   /* loop yield: hand the head back */
        goto label_800A61EC;
    }   /* 4, 2, 0x800A61EC */
label_800A67BC:;
    cpu->downcount -= 17u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[19];   /* or r3, r19, r19 */
label_800A67C0:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)80; for (u32 k = 16u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 16u)); }   /* lmw r16, 80(r1) */
label_800A67C4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)148);   /* lwz r0,148(r1) */
label_800A67C8:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800A67CC:;
    cpu->gpr[1] = cpu->gpr[1] + 144u;   /* addi r1,r1,144 */
label_800A67D0:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_800A6440(CPUState* cpu) {
    goto label_800A6440;   /* the region is a graph: enter at the row's pc */
label_800A61EC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A61F0:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800A61F4:;
    cpu->gpr[5] = 64u;   /* li r5,64 */
label_800A61F8:;
    cpu->lr = 0x800A61FCu;   /* continuation of the call at 800A61F8 */
    return 0x80006648u;
label_800A6440:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800A6444:;
    cpu->gpr[5] = 3u;   /* li r5,3 */
label_800A6448:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A6450;   /* 12, 2, 0x800A6450 */
label_800A644C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[5] = 4294967295u;   /* li r5,-1 */
label_800A6450:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[20] + (u32)(s32)0);   /* lbz r0,0(r20) */
label_800A6454:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(40u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 40 */
label_800A6458:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A67B0;   /* 4, 2, 0x800A67B0 */
label_800A645C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A6460:;
    cpu->gpr[4] = cpu->gpr[20] + 1u;   /* addi r4,r20,1 */
label_800A6464:;
    cpu->gpr[6] = 1u;   /* li r6,1 */
label_800A6468:;
    goto label_800A64A8;   /* b 0x800A64A8 */
label_800A646C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[7];   /* extsb r0, r7 */
label_800A6470:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(40u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 40 */
label_800A6474:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A6480;   /* 4, 2, 0x800A6480 */
label_800A6478:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[6] + 1u;   /* addi r6,r6,1 */
label_800A647C:;
    goto label_800A6498;   /* b 0x800A6498 */
label_800A6480:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(41u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 41 */
label_800A6484:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A6498;   /* 4, 2, 0x800A6498 */
label_800A6488:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 tls_res = (u64)cpu->gpr[6] + (u64)(u32)(s32)-1u;
      cpu->gpr[6] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r6, r6, -1 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[6]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A648C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A6498;   /* 4, 2, 0x800A6498 */
label_800A6490:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[20] = cpu->gpr[4] + 1u;   /* addi r20,r4,1 */
label_800A6494:;
    goto label_800A64B8;   /* b 0x800A64B8 */
label_800A6498:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lbz r0,0(r4) */
label_800A649C:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_800A64A0:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)0, (u8)cpu->gpr[0]);   /* stb r0,0(r3) */
label_800A64A4:;
    cpu->gpr[3] = cpu->gpr[3] + 1u;   /* addi r3,r3,1 */
label_800A64A8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lbz r7,0(r4) */
label_800A64AC:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[7];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A64B0:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A646Cu;   /* loop yield: hand the head back */
        goto label_800A646C;
    }   /* 4, 2, 0x800A646C */
label_800A64B4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[20] = 0u;   /* li r20,0 */
label_800A64B8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[16];   /* or r3, r16, r16 */
label_800A64BC:;
    cpu->gpr[4] = cpu->gpr[1] + 8u;   /* addi r4,r1,8 */
label_800A64C0:;
    cpu->lr = 0x800A64C4u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800A6198u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x800A6198u, &tls_cyc);   /* in-block call 0x800A6198 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x800A64C4u))
        return 0x800A64C4u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_800A64C4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[18]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r18, 0 */
label_800A64C8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A64E0;   /* 12, 2, 0x800A64E0 */
label_800A64CC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[18] + (u32)(s32)12);   /* lwz r0,12(r18) */
label_800A64D0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800A64D4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A64E0;   /* 4, 2, 0x800A64E0 */
label_800A64D8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[18] + (u32)(s32)12, cpu->gpr[3]);   /* stw r3,12(r18) */
label_800A64DC:;
    goto label_800A67B0;   /* b 0x800A67B0 */
label_800A64E0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[19]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r19, 0 */
label_800A64E4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A67B0;   /* 4, 2, 0x800A67B0 */
label_800A64E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[19] = cpu->gpr[3];   /* or r19, r3, r3 */
label_800A64EC:;
    goto label_800A67B0;   /* b 0x800A67B0 */
label_800A67B0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[20] + (u32)(s32)0);   /* lbz r0,0(r20) */
label_800A67B4:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A67B8:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A61ECu;   /* loop yield: hand the head back */
        goto label_800A61EC;
    }   /* 4, 2, 0x800A61EC */
label_800A67BC:;
    cpu->downcount -= 17u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[19];   /* or r3, r19, r19 */
label_800A67C0:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)80; for (u32 k = 16u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 16u)); }   /* lmw r16, 80(r1) */
label_800A67C4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)148);   /* lwz r0,148(r1) */
label_800A67C8:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800A67CC:;
    cpu->gpr[1] = cpu->gpr[1] + 144u;   /* addi r1,r1,144 */
label_800A67D0:;
    return cpu->lr;   /* blr */
}
