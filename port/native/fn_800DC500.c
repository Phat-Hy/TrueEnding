/* Port of fn_800DC500 (0x800DC500, recomp/native/800DC500_fn_800DC500.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800DC500  tls_native_fn_800DC500  pc  none  yield:0x800DC548,yield:0x800DC670   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_800DC500(CPUState* cpu) {
    goto label_800DC500;   /* the region is a graph: enter at the row's pc */
label_800DC500:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
label_800DC504:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_800DC508:;
    cpu->gpr[0] = 4294967295u;   /* li r0,-1 */
label_800DC50C:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_800DC510:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[31]);   /* stw r31,28(r1) */
label_800DC514:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[30]);   /* stw r30,24(r1) */
label_800DC518:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[29]);   /* stw r29,20(r1) */
label_800DC51C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800DC698;   /* 12, 2, 0x800DC698 */
label_800DC520:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r4, 0x0008 */
label_800DC524:;
    cpu->gpr[8] = cpu->gpr[4] + 4294967288u;   /* addi r8,r4,-8 */
label_800DC528:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800DC654;   /* 4, 1, 0x800DC654 */
label_800DC52C:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[8] + 7u;   /* addi r7,r8,7 */
label_800DC530:;
    cpu->gpr[5] = 0x80730000u;   /* lis r5,-32653 */
label_800DC534:;
    cpu->gpr[7] = tls_rotl32(cpu->gpr[7], 29) & 0x1FFFFFFFu;   /* rlwinm r7, r7, 29, 3, 31 */
label_800DC538:;
    cpu->gpr[5] = cpu->gpr[5] + 18592u;   /* addi r5,r5,18592 */
label_800DC53C:;
    cpu->ctr = cpu->gpr[7];   /* mtctr r7 */
label_800DC540:;
    { u32 val_a = (u32)(cpu->gpr[8]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r8, 0x0000 */
label_800DC544:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800DC654;   /* 4, 1, 0x800DC654 */
label_800DC548:;
    cpu->downcount -= 67u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[3] + cpu->gpr[6]);   /* lbzx r7, r3, r6 */
label_800DC54C:;
    cpu->gpr[29] = cpu->gpr[3] + cpu->gpr[6];   /* add r29, r3, r6 */
label_800DC550:;
    cpu->gpr[10] = tls_rotl32(cpu->gpr[0], 8) & 0x000000FFu;   /* rlwinm r10, r0, 8, 24, 31 */
label_800DC554:;
    cpu->gpr[8] = mem_read8(cpu, cpu->gpr[29] + (u32)(s32)1);   /* lbz r8,1(r29) */
label_800DC558:;
    cpu->gpr[9] = (u32)(s32)(s8)cpu->gpr[7];   /* extsb r9, r7 */
label_800DC55C:;
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[29] + (u32)(s32)2);   /* lbz r7,2(r29) */
label_800DC560:;
    cpu->gpr[9] = cpu->gpr[10] ^ cpu->gpr[9];   /* xor r9, r10, r9 */
label_800DC564:;
    cpu->gpr[31] = (u32)(s32)(s8)cpu->gpr[8];   /* extsb r31, r8 */
label_800DC568:;
    cpu->gpr[9] = tls_rotl32(cpu->gpr[9], 2) & 0x000003FCu;   /* rlwinm r9, r9, 2, 22, 29 */
label_800DC56C:;
    cpu->gpr[12] = (u32)(s32)(s8)cpu->gpr[7];   /* extsb r12, r7 */
label_800DC570:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[5] + cpu->gpr[9]);   /* lwzx r30, r5, r9 */
label_800DC574:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 8) & 0xFFFFFF00u;   /* rlwinm r0, r0, 8, 0, 23 */
label_800DC578:;
    cpu->gpr[11] = mem_read8(cpu, cpu->gpr[29] + (u32)(s32)3);   /* lbz r11,3(r29) */
label_800DC57C:;
    cpu->gpr[6] = cpu->gpr[6] + 8u;   /* addi r6,r6,8 */
label_800DC580:;
    cpu->gpr[0] = cpu->gpr[0] ^ cpu->gpr[30];   /* xor r0, r0, r30 */
label_800DC584:;
    cpu->gpr[10] = mem_read8(cpu, cpu->gpr[29] + (u32)(s32)4);   /* lbz r10,4(r29) */
label_800DC588:;
    cpu->gpr[30] = tls_rotl32(cpu->gpr[0], 8) & 0x000000FFu;   /* rlwinm r30, r0, 8, 24, 31 */
label_800DC58C:;
    cpu->gpr[9] = mem_read8(cpu, cpu->gpr[29] + (u32)(s32)5);   /* lbz r9,5(r29) */
label_800DC590:;
    cpu->gpr[31] = cpu->gpr[30] ^ cpu->gpr[31];   /* xor r31, r30, r31 */
label_800DC594:;
    cpu->gpr[8] = mem_read8(cpu, cpu->gpr[29] + (u32)(s32)6);   /* lbz r8,6(r29) */
label_800DC598:;
    cpu->gpr[31] = tls_rotl32(cpu->gpr[31], 2) & 0x000003FCu;   /* rlwinm r31, r31, 2, 22, 29 */
label_800DC59C:;
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[29] + (u32)(s32)7);   /* lbz r7,7(r29) */
label_800DC5A0:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[5] + cpu->gpr[31]);   /* lwzx r31, r5, r31 */
label_800DC5A4:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 8) & 0xFFFFFF00u;   /* rlwinm r0, r0, 8, 0, 23 */
label_800DC5A8:;
    cpu->gpr[11] = (u32)(s32)(s8)cpu->gpr[11];   /* extsb r11, r11 */
label_800DC5AC:;
    cpu->gpr[10] = (u32)(s32)(s8)cpu->gpr[10];   /* extsb r10, r10 */
label_800DC5B0:;
    cpu->gpr[0] = cpu->gpr[0] ^ cpu->gpr[31];   /* xor r0, r0, r31 */
label_800DC5B4:;
    cpu->gpr[9] = (u32)(s32)(s8)cpu->gpr[9];   /* extsb r9, r9 */
label_800DC5B8:;
    cpu->gpr[31] = tls_rotl32(cpu->gpr[0], 8) & 0x000000FFu;   /* rlwinm r31, r0, 8, 24, 31 */
label_800DC5BC:;
    cpu->gpr[8] = (u32)(s32)(s8)cpu->gpr[8];   /* extsb r8, r8 */
label_800DC5C0:;
    cpu->gpr[12] = cpu->gpr[31] ^ cpu->gpr[12];   /* xor r12, r31, r12 */
label_800DC5C4:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 8) & 0xFFFFFF00u;   /* rlwinm r0, r0, 8, 0, 23 */
label_800DC5C8:;
    cpu->gpr[12] = tls_rotl32(cpu->gpr[12], 2) & 0x000003FCu;   /* rlwinm r12, r12, 2, 22, 29 */
label_800DC5CC:;
    cpu->gpr[7] = (u32)(s32)(s8)cpu->gpr[7];   /* extsb r7, r7 */
label_800DC5D0:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[5] + cpu->gpr[12]);   /* lwzx r12, r5, r12 */
label_800DC5D4:;
    cpu->gpr[0] = cpu->gpr[0] ^ cpu->gpr[12];   /* xor r0, r0, r12 */
label_800DC5D8:;
    cpu->gpr[12] = tls_rotl32(cpu->gpr[0], 8) & 0x000000FFu;   /* rlwinm r12, r0, 8, 24, 31 */
label_800DC5DC:;
    cpu->gpr[11] = cpu->gpr[12] ^ cpu->gpr[11];   /* xor r11, r12, r11 */
label_800DC5E0:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 8) & 0xFFFFFF00u;   /* rlwinm r0, r0, 8, 0, 23 */
label_800DC5E4:;
    cpu->gpr[11] = tls_rotl32(cpu->gpr[11], 2) & 0x000003FCu;   /* rlwinm r11, r11, 2, 22, 29 */
label_800DC5E8:;
    cpu->gpr[11] = mem_read32(cpu, cpu->gpr[5] + cpu->gpr[11]);   /* lwzx r11, r5, r11 */
label_800DC5EC:;
    cpu->gpr[0] = cpu->gpr[0] ^ cpu->gpr[11];   /* xor r0, r0, r11 */
label_800DC5F0:;
    cpu->gpr[11] = tls_rotl32(cpu->gpr[0], 8) & 0x000000FFu;   /* rlwinm r11, r0, 8, 24, 31 */
label_800DC5F4:;
    cpu->gpr[10] = cpu->gpr[11] ^ cpu->gpr[10];   /* xor r10, r11, r10 */
label_800DC5F8:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 8) & 0xFFFFFF00u;   /* rlwinm r0, r0, 8, 0, 23 */
label_800DC5FC:;
    cpu->gpr[10] = tls_rotl32(cpu->gpr[10], 2) & 0x000003FCu;   /* rlwinm r10, r10, 2, 22, 29 */
label_800DC600:;
    cpu->gpr[10] = mem_read32(cpu, cpu->gpr[5] + cpu->gpr[10]);   /* lwzx r10, r5, r10 */
label_800DC604:;
    cpu->gpr[0] = cpu->gpr[0] ^ cpu->gpr[10];   /* xor r0, r0, r10 */
label_800DC608:;
    cpu->gpr[10] = tls_rotl32(cpu->gpr[0], 8) & 0x000000FFu;   /* rlwinm r10, r0, 8, 24, 31 */
label_800DC60C:;
    cpu->gpr[9] = cpu->gpr[10] ^ cpu->gpr[9];   /* xor r9, r10, r9 */
label_800DC610:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 8) & 0xFFFFFF00u;   /* rlwinm r0, r0, 8, 0, 23 */
label_800DC614:;
    cpu->gpr[9] = tls_rotl32(cpu->gpr[9], 2) & 0x000003FCu;   /* rlwinm r9, r9, 2, 22, 29 */
label_800DC618:;
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[5] + cpu->gpr[9]);   /* lwzx r9, r5, r9 */
label_800DC61C:;
    cpu->gpr[0] = cpu->gpr[0] ^ cpu->gpr[9];   /* xor r0, r0, r9 */
label_800DC620:;
    cpu->gpr[9] = tls_rotl32(cpu->gpr[0], 8) & 0x000000FFu;   /* rlwinm r9, r0, 8, 24, 31 */
label_800DC624:;
    cpu->gpr[8] = cpu->gpr[9] ^ cpu->gpr[8];   /* xor r8, r9, r8 */
label_800DC628:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 8) & 0xFFFFFF00u;   /* rlwinm r0, r0, 8, 0, 23 */
label_800DC62C:;
    cpu->gpr[8] = tls_rotl32(cpu->gpr[8], 2) & 0x000003FCu;   /* rlwinm r8, r8, 2, 22, 29 */
label_800DC630:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[5] + cpu->gpr[8]);   /* lwzx r8, r5, r8 */
label_800DC634:;
    cpu->gpr[0] = cpu->gpr[0] ^ cpu->gpr[8];   /* xor r0, r0, r8 */
label_800DC638:;
    cpu->gpr[8] = tls_rotl32(cpu->gpr[0], 8) & 0x000000FFu;   /* rlwinm r8, r0, 8, 24, 31 */
label_800DC63C:;
    cpu->gpr[7] = cpu->gpr[8] ^ cpu->gpr[7];   /* xor r7, r8, r7 */
label_800DC640:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 8) & 0xFFFFFF00u;   /* rlwinm r0, r0, 8, 0, 23 */
label_800DC644:;
    cpu->gpr[7] = tls_rotl32(cpu->gpr[7], 2) & 0x000003FCu;   /* rlwinm r7, r7, 2, 22, 29 */
label_800DC648:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[5] + cpu->gpr[7]);   /* lwzx r7, r5, r7 */
label_800DC64C:;
    cpu->gpr[0] = cpu->gpr[0] ^ cpu->gpr[7];   /* xor r0, r0, r7 */
label_800DC650:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800DC548u;   /* loop yield: hand the head back */
        goto label_800DC548;
    }   /* 16, 0, 0x800DC548 */
label_800DC654:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[7] = 0x80730000u;   /* lis r7,-32653 */
label_800DC658:;
    cpu->gpr[5] = cpu->gpr[4] - cpu->gpr[6];   /* subf r5, r6, r4 */
label_800DC65C:;
    cpu->gpr[7] = cpu->gpr[7] + 18592u;   /* addi r7,r7,18592 */
label_800DC660:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[6];   /* add r3, r3, r6 */
label_800DC664:;
    cpu->ctr = cpu->gpr[5];   /* mtctr r5 */
label_800DC668:;
    { u32 val_a = (u32)(cpu->gpr[6]); u32 val_b = (u32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r6, r4 */
label_800DC66C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800DC698;   /* 4, 0, 0x800DC698 */
label_800DC670:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lbz r4,0(r3) */
label_800DC674:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[0], 8) & 0x000000FFu;   /* rlwinm r5, r0, 8, 24, 31 */
label_800DC678:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 8) & 0xFFFFFF00u;   /* rlwinm r0, r0, 8, 0, 23 */
label_800DC67C:;
    cpu->gpr[3] = cpu->gpr[3] + 1u;   /* addi r3,r3,1 */
label_800DC680:;
    cpu->gpr[4] = (u32)(s32)(s8)cpu->gpr[4];   /* extsb r4, r4 */
label_800DC684:;
    cpu->gpr[4] = cpu->gpr[5] ^ cpu->gpr[4];   /* xor r4, r5, r4 */
label_800DC688:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[4], 2) & 0x000003FCu;   /* rlwinm r4, r4, 2, 22, 29 */
label_800DC68C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[7] + cpu->gpr[4]);   /* lwzx r4, r7, r4 */
label_800DC690:;
    cpu->gpr[0] = cpu->gpr[0] ^ cpu->gpr[4];   /* xor r0, r0, r4 */
label_800DC694:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800DC670u;   /* loop yield: hand the head back */
        goto label_800DC670;
    }   /* 16, 0, 0x800DC670 */
label_800DC698:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 4294967295u;   /* li r3,-1 */
label_800DC69C:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_800DC6A0:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_800DC6A4:;
    cpu->gpr[3] = cpu->gpr[0] ^ cpu->gpr[3];   /* xor r3, r0, r3 */
label_800DC6A8:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_800DC6AC:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_800DC6B0:;
    return cpu->lr;   /* blr */
}
