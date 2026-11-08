/* Port of str_findChar (0x800DC6B4, game_sky.c) - 2 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800DC6B4  tls_native_fn_800DC6B4  pc  none  0x8069533C	0x800DC6D4   # piece 0
// PORT-ROW: 0x800DC6D4  tls_native_fn_800DC6D4  pc  none  ret:36,yield:0x800DC70C,yield:0x800DC834   # piece 1 (returns the caller's lr from r1+36 - 4 columns?)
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

u32 tls_native_fn_800DC6B4(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[31]);   /* stw r31,28(r1) */
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[30]);   /* stw r30,24(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[29]);   /* stw r29,20(r1) */
    cpu->lr = 0x800DC6D4u;
    return 0x8069533Cu;
}

u32 tls_native_fn_800DC6D4(CPUState* cpu) {
    goto label_800DC6D4;   /* the region is a graph: enter at the row's pc */
label_800DC6D4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800DC6D8:;
    cpu->gpr[0] = 4294967295u;   /* li r0,-1 */
label_800DC6DC:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_800DC6E0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800DC85C;   /* 12, 2, 0x800DC85C */
label_800DC6E4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[3]); u32 val_b = (u32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r3, 0x0008 */
label_800DC6E8:;
    cpu->gpr[7] = cpu->gpr[3] + 4294967288u;   /* addi r7,r3,-8 */
label_800DC6EC:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800DC818;   /* 4, 1, 0x800DC818 */
label_800DC6F0:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[7] + 7u;   /* addi r6,r7,7 */
label_800DC6F4:;
    cpu->gpr[4] = 0x80730000u;   /* lis r4,-32653 */
label_800DC6F8:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[6], 29) & 0x1FFFFFFFu;   /* rlwinm r6, r6, 29, 3, 31 */
label_800DC6FC:;
    cpu->gpr[4] = cpu->gpr[4] + 18592u;   /* addi r4,r4,18592 */
label_800DC700:;
    cpu->ctr = cpu->gpr[6];   /* mtctr r6 */
label_800DC704:;
    { u32 val_a = (u32)(cpu->gpr[7]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r7, 0x0000 */
label_800DC708:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800DC818;   /* 4, 1, 0x800DC818 */
label_800DC70C:;
    cpu->downcount -= 67u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[31] + cpu->gpr[5]);   /* lbzx r6, r31, r5 */
label_800DC710:;
    cpu->gpr[29] = cpu->gpr[31] + cpu->gpr[5];   /* add r29, r31, r5 */
label_800DC714:;
    cpu->gpr[9] = tls_rotl32(cpu->gpr[0], 8) & 0x000000FFu;   /* rlwinm r9, r0, 8, 24, 31 */
label_800DC718:;
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[29] + (u32)(s32)1);   /* lbz r7,1(r29) */
label_800DC71C:;
    cpu->gpr[8] = (u32)(s32)(s8)cpu->gpr[6];   /* extsb r8, r6 */
label_800DC720:;
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[29] + (u32)(s32)2);   /* lbz r6,2(r29) */
label_800DC724:;
    cpu->gpr[8] = cpu->gpr[9] ^ cpu->gpr[8];   /* xor r8, r9, r8 */
label_800DC728:;
    cpu->gpr[12] = (u32)(s32)(s8)cpu->gpr[7];   /* extsb r12, r7 */
label_800DC72C:;
    cpu->gpr[8] = tls_rotl32(cpu->gpr[8], 2) & 0x000003FCu;   /* rlwinm r8, r8, 2, 22, 29 */
label_800DC730:;
    cpu->gpr[11] = (u32)(s32)(s8)cpu->gpr[6];   /* extsb r11, r6 */
label_800DC734:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[8]);   /* lwzx r30, r4, r8 */
label_800DC738:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 8) & 0xFFFFFF00u;   /* rlwinm r0, r0, 8, 0, 23 */
label_800DC73C:;
    cpu->gpr[10] = mem_read8(cpu, cpu->gpr[29] + (u32)(s32)3);   /* lbz r10,3(r29) */
label_800DC740:;
    cpu->gpr[5] = cpu->gpr[5] + 8u;   /* addi r5,r5,8 */
label_800DC744:;
    cpu->gpr[0] = cpu->gpr[0] ^ cpu->gpr[30];   /* xor r0, r0, r30 */
label_800DC748:;
    cpu->gpr[9] = mem_read8(cpu, cpu->gpr[29] + (u32)(s32)4);   /* lbz r9,4(r29) */
label_800DC74C:;
    cpu->gpr[30] = tls_rotl32(cpu->gpr[0], 8) & 0x000000FFu;   /* rlwinm r30, r0, 8, 24, 31 */
label_800DC750:;
    cpu->gpr[8] = mem_read8(cpu, cpu->gpr[29] + (u32)(s32)5);   /* lbz r8,5(r29) */
label_800DC754:;
    cpu->gpr[12] = cpu->gpr[30] ^ cpu->gpr[12];   /* xor r12, r30, r12 */
label_800DC758:;
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[29] + (u32)(s32)6);   /* lbz r7,6(r29) */
label_800DC75C:;
    cpu->gpr[12] = tls_rotl32(cpu->gpr[12], 2) & 0x000003FCu;   /* rlwinm r12, r12, 2, 22, 29 */
label_800DC760:;
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[29] + (u32)(s32)7);   /* lbz r6,7(r29) */
label_800DC764:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[12]);   /* lwzx r12, r4, r12 */
label_800DC768:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 8) & 0xFFFFFF00u;   /* rlwinm r0, r0, 8, 0, 23 */
label_800DC76C:;
    cpu->gpr[10] = (u32)(s32)(s8)cpu->gpr[10];   /* extsb r10, r10 */
label_800DC770:;
    cpu->gpr[9] = (u32)(s32)(s8)cpu->gpr[9];   /* extsb r9, r9 */
label_800DC774:;
    cpu->gpr[0] = cpu->gpr[0] ^ cpu->gpr[12];   /* xor r0, r0, r12 */
label_800DC778:;
    cpu->gpr[8] = (u32)(s32)(s8)cpu->gpr[8];   /* extsb r8, r8 */
label_800DC77C:;
    cpu->gpr[12] = tls_rotl32(cpu->gpr[0], 8) & 0x000000FFu;   /* rlwinm r12, r0, 8, 24, 31 */
label_800DC780:;
    cpu->gpr[7] = (u32)(s32)(s8)cpu->gpr[7];   /* extsb r7, r7 */
label_800DC784:;
    cpu->gpr[11] = cpu->gpr[12] ^ cpu->gpr[11];   /* xor r11, r12, r11 */
label_800DC788:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 8) & 0xFFFFFF00u;   /* rlwinm r0, r0, 8, 0, 23 */
label_800DC78C:;
    cpu->gpr[11] = tls_rotl32(cpu->gpr[11], 2) & 0x000003FCu;   /* rlwinm r11, r11, 2, 22, 29 */
label_800DC790:;
    cpu->gpr[6] = (u32)(s32)(s8)cpu->gpr[6];   /* extsb r6, r6 */
label_800DC794:;
    cpu->gpr[11] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[11]);   /* lwzx r11, r4, r11 */
label_800DC798:;
    cpu->gpr[0] = cpu->gpr[0] ^ cpu->gpr[11];   /* xor r0, r0, r11 */
label_800DC79C:;
    cpu->gpr[11] = tls_rotl32(cpu->gpr[0], 8) & 0x000000FFu;   /* rlwinm r11, r0, 8, 24, 31 */
label_800DC7A0:;
    cpu->gpr[10] = cpu->gpr[11] ^ cpu->gpr[10];   /* xor r10, r11, r10 */
label_800DC7A4:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 8) & 0xFFFFFF00u;   /* rlwinm r0, r0, 8, 0, 23 */
label_800DC7A8:;
    cpu->gpr[10] = tls_rotl32(cpu->gpr[10], 2) & 0x000003FCu;   /* rlwinm r10, r10, 2, 22, 29 */
label_800DC7AC:;
    cpu->gpr[10] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[10]);   /* lwzx r10, r4, r10 */
label_800DC7B0:;
    cpu->gpr[0] = cpu->gpr[0] ^ cpu->gpr[10];   /* xor r0, r0, r10 */
label_800DC7B4:;
    cpu->gpr[10] = tls_rotl32(cpu->gpr[0], 8) & 0x000000FFu;   /* rlwinm r10, r0, 8, 24, 31 */
label_800DC7B8:;
    cpu->gpr[9] = cpu->gpr[10] ^ cpu->gpr[9];   /* xor r9, r10, r9 */
label_800DC7BC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 8) & 0xFFFFFF00u;   /* rlwinm r0, r0, 8, 0, 23 */
label_800DC7C0:;
    cpu->gpr[9] = tls_rotl32(cpu->gpr[9], 2) & 0x000003FCu;   /* rlwinm r9, r9, 2, 22, 29 */
label_800DC7C4:;
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[9]);   /* lwzx r9, r4, r9 */
label_800DC7C8:;
    cpu->gpr[0] = cpu->gpr[0] ^ cpu->gpr[9];   /* xor r0, r0, r9 */
label_800DC7CC:;
    cpu->gpr[9] = tls_rotl32(cpu->gpr[0], 8) & 0x000000FFu;   /* rlwinm r9, r0, 8, 24, 31 */
label_800DC7D0:;
    cpu->gpr[8] = cpu->gpr[9] ^ cpu->gpr[8];   /* xor r8, r9, r8 */
label_800DC7D4:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 8) & 0xFFFFFF00u;   /* rlwinm r0, r0, 8, 0, 23 */
label_800DC7D8:;
    cpu->gpr[8] = tls_rotl32(cpu->gpr[8], 2) & 0x000003FCu;   /* rlwinm r8, r8, 2, 22, 29 */
label_800DC7DC:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[8]);   /* lwzx r8, r4, r8 */
label_800DC7E0:;
    cpu->gpr[0] = cpu->gpr[0] ^ cpu->gpr[8];   /* xor r0, r0, r8 */
label_800DC7E4:;
    cpu->gpr[8] = tls_rotl32(cpu->gpr[0], 8) & 0x000000FFu;   /* rlwinm r8, r0, 8, 24, 31 */
label_800DC7E8:;
    cpu->gpr[7] = cpu->gpr[8] ^ cpu->gpr[7];   /* xor r7, r8, r7 */
label_800DC7EC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 8) & 0xFFFFFF00u;   /* rlwinm r0, r0, 8, 0, 23 */
label_800DC7F0:;
    cpu->gpr[7] = tls_rotl32(cpu->gpr[7], 2) & 0x000003FCu;   /* rlwinm r7, r7, 2, 22, 29 */
label_800DC7F4:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[7]);   /* lwzx r7, r4, r7 */
label_800DC7F8:;
    cpu->gpr[0] = cpu->gpr[0] ^ cpu->gpr[7];   /* xor r0, r0, r7 */
label_800DC7FC:;
    cpu->gpr[7] = tls_rotl32(cpu->gpr[0], 8) & 0x000000FFu;   /* rlwinm r7, r0, 8, 24, 31 */
label_800DC800:;
    cpu->gpr[6] = cpu->gpr[7] ^ cpu->gpr[6];   /* xor r6, r7, r6 */
label_800DC804:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 8) & 0xFFFFFF00u;   /* rlwinm r0, r0, 8, 0, 23 */
label_800DC808:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[6], 2) & 0x000003FCu;   /* rlwinm r6, r6, 2, 22, 29 */
label_800DC80C:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[6]);   /* lwzx r6, r4, r6 */
label_800DC810:;
    cpu->gpr[0] = cpu->gpr[0] ^ cpu->gpr[6];   /* xor r0, r0, r6 */
label_800DC814:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800DC70Cu;   /* loop yield: hand the head back */
        goto label_800DC70C;
    }   /* 16, 0, 0x800DC70C */
label_800DC818:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[7] = 0x80730000u;   /* lis r7,-32653 */
label_800DC81C:;
    cpu->gpr[4] = cpu->gpr[3] - cpu->gpr[5];   /* subf r4, r5, r3 */
label_800DC820:;
    cpu->gpr[7] = cpu->gpr[7] + 18592u;   /* addi r7,r7,18592 */
label_800DC824:;
    cpu->gpr[6] = cpu->gpr[31] + cpu->gpr[5];   /* add r6, r31, r5 */
label_800DC828:;
    cpu->ctr = cpu->gpr[4];   /* mtctr r4 */
label_800DC82C:;
    { u32 val_a = (u32)(cpu->gpr[5]); u32 val_b = (u32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r5, r3 */
label_800DC830:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800DC85C;   /* 4, 0, 0x800DC85C */
label_800DC834:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[6] + (u32)(s32)0);   /* lbz r3,0(r6) */
label_800DC838:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[0], 8) & 0x000000FFu;   /* rlwinm r4, r0, 8, 24, 31 */
label_800DC83C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 8) & 0xFFFFFF00u;   /* rlwinm r0, r0, 8, 0, 23 */
label_800DC840:;
    cpu->gpr[6] = cpu->gpr[6] + 1u;   /* addi r6,r6,1 */
label_800DC844:;
    cpu->gpr[3] = (u32)(s32)(s8)cpu->gpr[3];   /* extsb r3, r3 */
label_800DC848:;
    cpu->gpr[3] = cpu->gpr[4] ^ cpu->gpr[3];   /* xor r3, r4, r3 */
label_800DC84C:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 2) & 0x000003FCu;   /* rlwinm r3, r3, 2, 22, 29 */
label_800DC850:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[7] + cpu->gpr[3]);   /* lwzx r3, r7, r3 */
label_800DC854:;
    cpu->gpr[0] = cpu->gpr[0] ^ cpu->gpr[3];   /* xor r0, r0, r3 */
label_800DC858:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800DC834u;   /* loop yield: hand the head back */
        goto label_800DC834;
    }   /* 16, 0, 0x800DC834 */
label_800DC85C:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 4294967295u;   /* li r3,-1 */
label_800DC860:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_800DC864:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_800DC868:;
    cpu->gpr[3] = cpu->gpr[0] ^ cpu->gpr[3];   /* xor r3, r0, r3 */
label_800DC86C:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_800DC870:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_800DC874:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800DC878:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_800DC87C:;
    return cpu->lr;   /* blr */
}
