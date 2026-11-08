/* Port of CXUncompressLZ (0x806255E0, scapi.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x806255E0  tls_native_fn_806255E0  pc  none  yield:0x80625640,yield:0x80625650,yield:0x806256F8   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_806255E0(CPUState* cpu) {
    goto label_806255E0;   /* the region is a graph: enter at the row's pc */
label_806255E0:;
    cpu->downcount -= 14u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r7,0(r3) */
label_806255E4:;
    cpu->gpr[8] = cpu->gpr[3] + 4u;   /* addi r8,r3,4 */
label_806255E8:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lbz r0,0(r3) */
label_806255EC:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[7], 8) & 0x00FF0000u;   /* rlwinm r6, r7, 8, 8, 15 */
label_806255F0:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[7], 24) & 0x0000FF00u;   /* rlwinm r5, r7, 24, 16, 23 */
label_806255F4:;
    cpu->gpr[3] = cpu->gpr[0] & 0x0000000Fu;   /* rlwinm r3,r0,0,28,31 */
label_806255F8:;
    cpu->gpr[0] = 0u - cpu->gpr[3];   /* neg r0, r3 */
label_806255FC:;
    { u32 rot = tls_rotl32(cpu->gpr[7], 24u);
      cpu->gpr[6] = (cpu->gpr[6] & 0x00FFFFFFu) | (rot & 0xFF000000u); }   /* rlwimi r6, r7, 24, 0, 7 */
label_80625600:;
    { u32 rot = tls_rotl32(cpu->gpr[7], 8u);
      cpu->gpr[5] = (cpu->gpr[5] & 0xFFFFFF00u) | (rot & 0x000000FFu); }   /* rlwimi r5, r7, 8, 24, 31 */
label_80625604:;
    cpu->gpr[5] = cpu->gpr[6] | cpu->gpr[5];   /* or r5, r6, r5 */
label_80625608:;
    cpu->gpr[0] = cpu->gpr[0] | cpu->gpr[3];   /* or r0, r0, r3 */
label_8062560C:;
    cpu->gpr[9] = tls_rotl32(cpu->gpr[5], 24) & 0x00FFFFFFu;   /* rlwinm. r9, r5, 24, 8, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[9]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80625610:;
    cpu->gpr[7] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r7, r0, 1, 31, 31 */
label_80625614:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80625634;   /* 4, 2, 0x80625634 */
label_80625618:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)0);   /* lwz r5,0(r8) */
label_8062561C:;
    cpu->gpr[8] = cpu->gpr[8] + 4u;   /* addi r8,r8,4 */
label_80625620:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[5], 8) & 0x00FF0000u;   /* rlwinm r3, r5, 8, 8, 15 */
label_80625624:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[5], 24) & 0x0000FF00u;   /* rlwinm r0, r5, 24, 16, 23 */
label_80625628:;
    { u32 rot = tls_rotl32(cpu->gpr[5], 24u);
      cpu->gpr[3] = (cpu->gpr[3] & 0x00FFFFFFu) | (rot & 0xFF000000u); }   /* rlwimi r3, r5, 24, 0, 7 */
label_8062562C:;
    { u32 rot = tls_rotl32(cpu->gpr[5], 8u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xFFFFFF00u) | (rot & 0x000000FFu); }   /* rlwimi r0, r5, 8, 24, 31 */
label_80625630:;
    cpu->gpr[9] = cpu->gpr[3] | cpu->gpr[0];   /* or r9, r3, r0 */
label_80625634:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 8u;   /* li r0,8 */
label_80625638:;
    goto label_80625720;   /* b 0x80625720 */
label_80625640:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[10] = mem_read8(cpu, cpu->gpr[8] + (u32)(s32)0);   /* lbz r10,0(r8) */
label_80625644:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_80625648:;
    cpu->gpr[8] = cpu->gpr[8] + 1u;   /* addi r8,r8,1 */
label_8062564C:;
    /* nop */
label_80625650:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[10] & 0x00000080u;   /* rlwinm. r3,r10,0,24,24 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[3]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80625654:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80625670;   /* 4, 2, 0x80625670 */
label_80625658:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[8] + (u32)(s32)0);   /* lbz r3,0(r8) */
label_8062565C:;
    cpu->gpr[8] = cpu->gpr[8] + 1u;   /* addi r8,r8,1 */
label_80625660:;
    mem_write8(cpu, cpu->gpr[4] + (u32)(s32)0, (u8)cpu->gpr[3]);   /* stb r3,0(r4) */
label_80625664:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80625668:;
    cpu->gpr[9] = cpu->gpr[9] + 4294967295u;   /* addi r9,r9,-1 */
label_8062566C:;
    goto label_80625710;   /* b 0x80625710 */
label_80625670:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[8] + (u32)(s32)0);   /* lbz r6,0(r8) */
label_80625674:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_80625678:;
    { u32 value = cpu->gpr[6];
      cpu->gpr[11] = (u32)((s32)value >> 4u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 4u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r11, r6, 4 */
label_8062567C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80625688;   /* 4, 2, 0x80625688 */
label_80625680:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[11] + 3u;   /* addi r11,r11,3 */
label_80625684:;
    goto label_806256D0;   /* b 0x806256D0 */
label_80625688:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[11]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r11, 1 */
label_8062568C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806256B0;   /* 4, 2, 0x806256B0 */
label_80625690:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read8(cpu, cpu->gpr[8] + (u32)(s32)1);   /* lbz r5,1(r8) */
label_80625694:;
    { u32 ea = cpu->gpr[8] + (u32)(s32)2; cpu->gpr[3] = mem_read8(cpu, ea); cpu->gpr[8] = ea; }   /* lbzu r3, 2(r8) */
label_80625698:;
    cpu->gpr[11] = tls_rotl32(cpu->gpr[5], 4) & 0xFFFFFFF0u;   /* rlwinm r11, r5, 4, 0, 27 */
label_8062569C:;
    { u32 rot = tls_rotl32(cpu->gpr[6], 12u);
      cpu->gpr[11] = (cpu->gpr[11] & 0xFFFF0FFFu) | (rot & 0x0000F000u); }   /* rlwimi r11, r6, 12, 16, 19 */
label_806256A0:;
    { u32 value = cpu->gpr[3];
      cpu->gpr[3] = (u32)((s32)value >> 4u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 4u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r3, r3, 4 */
label_806256A4:;
    cpu->gpr[11] = cpu->gpr[11] | cpu->gpr[3];   /* or r11, r11, r3 */
label_806256A8:;
    cpu->gpr[11] = cpu->gpr[11] + 273u;   /* addi r11,r11,273 */
label_806256AC:;
    goto label_806256D0;   /* b 0x806256D0 */
label_806256B0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[11]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r11, 0 */
label_806256B4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806256CC;   /* 4, 2, 0x806256CC */
label_806256B8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[8] + (u32)(s32)1; cpu->gpr[3] = mem_read8(cpu, ea); cpu->gpr[8] = ea; }   /* lbzu r3, 1(r8) */
label_806256BC:;
    { u32 value = cpu->gpr[3];
      cpu->gpr[11] = (u32)((s32)value >> 4u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 4u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r11, r3, 4 */
label_806256C0:;
    { u32 rot = tls_rotl32(cpu->gpr[6], 4u);
      cpu->gpr[11] = (cpu->gpr[11] & 0xFFFFFF0Fu) | (rot & 0x000000F0u); }   /* rlwimi r11, r6, 4, 24, 27 */
label_806256C4:;
    cpu->gpr[11] = cpu->gpr[11] + 17u;   /* addi r11,r11,17 */
label_806256C8:;
    goto label_806256D0;   /* b 0x806256D0 */
label_806256CC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[11] + 1u;   /* addi r11,r11,1 */
label_806256D0:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read8(cpu, cpu->gpr[8] + (u32)(s32)0);   /* lbz r5,0(r8) */
label_806256D4:;
    { u32 val_a = (u32)(cpu->gpr[11]); u32 val_b = (u32)(cpu->gpr[9]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r11, r9 */
label_806256D8:;
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[8] + (u32)(s32)1);   /* lbz r3,1(r8) */
label_806256DC:;
    cpu->gpr[8] = cpu->gpr[8] + 2u;   /* addi r8,r8,2 */
label_806256E0:;
    { u32 rot = tls_rotl32(cpu->gpr[5], 8u);
      cpu->gpr[3] = (cpu->gpr[3] & 0xFFFFF0FFu) | (rot & 0x00000F00u); }   /* rlwimi r3, r5, 8, 20, 23 */
label_806256E4:;
    cpu->gpr[5] = cpu->gpr[3] + 1u;   /* addi r5,r3,1 */
label_806256E8:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_806256F0;   /* 4, 1, 0x806256F0 */
label_806256EC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[9];   /* or r11, r9, r9 */
label_806256F0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[9] = cpu->gpr[9] - cpu->gpr[11];   /* subf r9, r11, r9 */
label_806256F4:;
    /* nop */
label_806256F8:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[4] - cpu->gpr[5];   /* subf r3, r5, r4 */
label_806256FC:;
    { u64 tls_res = (u64)cpu->gpr[11] + (u64)(u32)(s32)-1u;
      cpu->gpr[11] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r11, r11, -1 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[11]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80625700:;
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lbz r3,0(r3) */
label_80625704:;
    mem_write8(cpu, cpu->gpr[4] + (u32)(s32)0, (u8)cpu->gpr[3]);   /* stb r3,0(r4) */
label_80625708:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_8062570C:;
    if ((cpu->cr & 0x40000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x806256F8u;   /* loop yield: hand the head back */
        goto label_806256F8;
    }   /* 12, 1, 0x806256F8 */
label_80625710:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[9]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r9, 0 */
label_80625714:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80625720;   /* 12, 2, 0x80625720 */
label_80625718:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[10] = tls_rotl32(cpu->gpr[10], 1) & 0xFFFFFFFEu;   /* rlwinm r10, r10, 1, 0, 30 */
label_8062571C:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80625650u;   /* loop yield: hand the head back */
        goto label_80625650;
    }   /* 16, 0, 0x80625650 */
label_80625720:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[9]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r9, 0 */
label_80625724:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80625640u;   /* loop yield: hand the head back */
        goto label_80625640;
    }   /* 4, 2, 0x80625640 */
label_80625728:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    return cpu->lr;   /* blr */
}
