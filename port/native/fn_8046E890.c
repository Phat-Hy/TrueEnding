/* Port of fn_8046E890 (0x8046E890, game_boss_cocoon_weak.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8046E890  tls_native_fn_8046E890  pc  none  yield:0x8046E890,yield:0x8046E8B4,yield:0x8046E8E0,yield:0x8046E8F4,yield:0x8046E9F4,yield:0x8046EA08,yield:0x8046EA44,yield:0x8046EA48,yield:0x8046EA60,yield:0x8046EACC,yield:0x8046EB0C,yield:0x8046EB10,yield:0x8046EB28   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_8046E890(CPUState* cpu) {
    goto label_8046E890;   /* the region is a graph: enter at the row's pc */
label_8046E890:;
    cpu->downcount -= 19u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
label_8046E894:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8046E898:;
    cpu->gpr[6] = 0x66660000u;   /* lis r6,26214 */
label_8046E89C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
label_8046E8A0:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)8; for (u32 k = 26u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 26u), cpu->gpr[k]); }   /* stmw r26, 8(r1) */
label_8046E8A4:;
    cpu->gpr[26] = cpu->gpr[3];   /* or r26, r3, r3 */
label_8046E8A8:;
    cpu->gpr[27] = cpu->gpr[4];   /* or r27, r4, r4 */
label_8046E8AC:;
    cpu->gpr[28] = cpu->gpr[5];   /* or r28, r5, r5 */
label_8046E8B0:;
    cpu->gpr[31] = cpu->gpr[6] + 26215u;   /* addi r31,r6,26215 */
label_8046E8B4:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[27] - cpu->gpr[26];   /* subf r0, r26, r27 */
label_8046E8B8:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[0] = (u32)((s32)value >> 2u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 2)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r0, 2 */
label_8046E8BC:;
    { u32 a = cpu->gpr[0];
      u64 wide = (u64)a + ((cpu->xer >> 29) & 1u);
      u32 res = (u32)wide;
      cpu->gpr[7] = res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* addze r7, r0 */
label_8046E8C0:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 1 */
label_8046E8C4:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8046EBB0;   /* 4, 1, 0x8046EBB0 */
label_8046E8C8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(20u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 20 */
label_8046E8CC:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_8046E944;   /* 12, 1, 0x8046E944 */
label_8046E8D0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[26]); u32 val_b = (u32)(cpu->gpr[27]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r26, r27 */
label_8046E8D4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8046EBB0;   /* 12, 2, 0x8046EBB0 */
label_8046E8D8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[27] + 4294967292u;   /* addi r0,r27,-4 */
label_8046E8DC:;
    goto label_8046E938;   /* b 0x8046E938 */
label_8046E8E0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[26]); u32 val_b = (u32)(cpu->gpr[27]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r26, r27 */
label_8046E8E4:;
    cpu->gpr[5] = cpu->gpr[26];   /* or r5, r26, r26 */
label_8046E8E8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8046E91C;   /* 12, 2, 0x8046E91C */
label_8046E8EC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[26] + 4u;   /* addi r6,r26,4 */
label_8046E8F0:;
    goto label_8046E914;   /* b 0x8046E914 */
label_8046E8F4:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)0);   /* lwz r4,0(r6) */
label_8046E8F8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r3,0(r5) */
label_8046E8FC:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)72);   /* lwz r4,72(r4) */
label_8046E900:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r3,72(r3) */
label_8046E904:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r3 */
label_8046E908:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8046E910;   /* 4, 0, 0x8046E910 */
label_8046E90C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[6];   /* or r5, r6, r6 */
label_8046E910:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[6] + 4u;   /* addi r6,r6,4 */
label_8046E914:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[6]); u32 val_b = (u32)(cpu->gpr[27]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r6, r27 */
label_8046E918:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8046E8F4u;   /* loop yield: hand the head back */
        goto label_8046E8F4;
    }   /* 4, 2, 0x8046E8F4 */
label_8046E91C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[5]); u32 val_b = (u32)(cpu->gpr[26]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r5, r26 */
label_8046E920:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8046E934;   /* 12, 2, 0x8046E934 */
label_8046E924:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r4,0(r5) */
label_8046E928:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)0);   /* lwz r3,0(r26) */
label_8046E92C:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r5) */
label_8046E930:;
    mem_write32(cpu, cpu->gpr[26] + (u32)(s32)0, cpu->gpr[4]);   /* stw r4,0(r26) */
label_8046E934:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[26] = cpu->gpr[26] + 4u;   /* addi r26,r26,4 */
label_8046E938:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[26]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r26, r0 */
label_8046E93C:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8046E8E0u;   /* loop yield: hand the head back */
        goto label_8046E8E0;
    }   /* 4, 2, 0x8046E8E0 */
label_8046E940:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8046EBB0;   /* b 0x8046EBB0 */
label_8046E944:;
    cpu->downcount -= 21u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-30316);   /* lwz r4,-30316(r13) */
label_8046E948:;
    { u32 value = cpu->gpr[7];
      cpu->gpr[0] = (u32)((s32)value >> 2u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 2)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r7, 2 */
label_8046E94C:;
    { u32 a = cpu->gpr[0];
      u64 wide = (u64)a + ((cpu->xer >> 29) & 1u);
      u32 res = (u32)wide;
      cpu->gpr[5] = res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* addze r5, r0 */
label_8046E950:;
    cpu->gpr[0] = (u32)(((s64)(s32)cpu->gpr[31] * (s64)(s32)cpu->gpr[4]) >> 32);   /* mulhw r0, r31, r4 */
label_8046E954:;
    cpu->gpr[6] = cpu->gpr[4] + 1u;   /* addi r6,r4,1 */
label_8046E958:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(5u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 5 */
label_8046E95C:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[0] = (u32)((s32)value >> 1u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 1)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r0, 1 */
label_8046E960:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r3, r0, 1, 31, 31 */
label_8046E964:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[3];   /* add r0, r0, r3 */
label_8046E968:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 5);   /* mulli r0, r0, 5 */
label_8046E96C:;
    cpu->gpr[0] = cpu->gpr[4] - cpu->gpr[0];   /* subf r0, r0, r4 */
label_8046E970:;
    cpu->gpr[0] = cpu->gpr[5] + cpu->gpr[0];   /* add r0, r5, r0 */
label_8046E974:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_8046E978:;
    cpu->gpr[3] = cpu->gpr[26] + cpu->gpr[0];   /* add r3, r26, r0 */
label_8046E97C:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8046E984;   /* 12, 0, 0x8046E984 */
label_8046E980:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 4294967292u;   /* li r6,-4 */
label_8046E984:;
    cpu->downcount -= 23u;   /* the chunk pays this on entry */
    cpu->gpr[4] = (u32)(((s64)(s32)cpu->gpr[31] * (s64)(s32)cpu->gpr[6]) >> 32);   /* mulhw r4, r31, r6 */
label_8046E988:;
    cpu->gpr[0] = cpu->gpr[6] + 1u;   /* addi r0,r6,1 */
label_8046E98C:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[7], 2) & 0xFFFFFFFCu;   /* rlwinm r5, r7, 2, 0, 29 */
label_8046E990:;
    mem_write32(cpu, cpu->gpr[13] + (u32)(s32)-30316, cpu->gpr[0]);   /* stw r0,-30316(r13) */
label_8046E994:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(5u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 5 */
label_8046E998:;
    cpu->gpr[0] = cpu->gpr[5] - cpu->gpr[7];   /* subf r0, r7, r5 */
label_8046E99C:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[0] = (u32)((s32)value >> 2u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 2)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r0, 2 */
label_8046E9A0:;
    { u32 a = cpu->gpr[0];
      u64 wide = (u64)a + ((cpu->xer >> 29) & 1u);
      u32 res = (u32)wide;
      cpu->gpr[5] = res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* addze r5, r0 */
label_8046E9A4:;
    { u32 value = cpu->gpr[4];
      cpu->gpr[0] = (u32)((s32)value >> 1u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 1)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r4, 1 */
label_8046E9A8:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r4, r0, 1, 31, 31 */
label_8046E9AC:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[4];   /* add r0, r0, r4 */
label_8046E9B0:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 5);   /* mulli r0, r0, 5 */
label_8046E9B4:;
    cpu->gpr[0] = cpu->gpr[6] - cpu->gpr[0];   /* subf r0, r0, r6 */
label_8046E9B8:;
    cpu->gpr[0] = cpu->gpr[5] + cpu->gpr[0];   /* add r0, r5, r0 */
label_8046E9BC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_8046E9C0:;
    cpu->gpr[4] = cpu->gpr[26] + cpu->gpr[0];   /* add r4, r26, r0 */
label_8046E9C4:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8046E9D0;   /* 12, 0, 0x8046E9D0 */
label_8046E9C8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 4294967292u;   /* li r6,-4 */
label_8046E9CC:;
    mem_write32(cpu, cpu->gpr[13] + (u32)(s32)-30316, cpu->gpr[6]);   /* stw r6,-30316(r13) */
label_8046E9D0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[27] + 4294967292u;   /* addi r29,r27,-4 */
label_8046E9D4:;
    cpu->gpr[6] = cpu->gpr[28];   /* or r6, r28, r28 */
label_8046E9D8:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_8046E9DC:;
    cpu->lr = 0x8046E9E0u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8046EBC4u, &tls_cyc);   /* in-block call 0x8046EBC4 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED: hand it over */ }
    if (tls_native_call_continuation(cpu, 0x8046E9E0u))
        return 0x8046E9E0u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8046E9E0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r3,0(r29) */
label_8046E9E4:;
    cpu->gpr[30] = cpu->gpr[26];   /* or r30, r26, r26 */
label_8046E9E8:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_8046E9EC:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r4,72(r3) */
label_8046E9F0:;
    goto label_8046E9F8;   /* b 0x8046E9F8 */
label_8046E9F4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_8046E9F8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_8046E9FC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r0,72(r3) */
label_8046EA00:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r4 */
label_8046EA04:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8046E9F4u;   /* loop yield: hand the head back */
        goto label_8046E9F4;
    }   /* 12, 0, 0x8046E9F4 */
label_8046EA08:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[5] + 4294967292u;   /* addi r5,r5,-4 */
label_8046EA0C:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r5 */
label_8046EA10:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8046EA24;   /* 12, 2, 0x8046EA24 */
label_8046EA14:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r3,0(r5) */
label_8046EA18:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r0,72(r3) */
label_8046EA1C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r4 */
label_8046EA20:;
    if ((cpu->cr & 0x80000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8046EA08u;   /* loop yield: hand the head back */
        goto label_8046EA08;
    }   /* 4, 0, 0x8046EA08 */
label_8046EA24:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r5 */
label_8046EA28:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8046EA90;   /* 4, 0, 0x8046EA90 */
label_8046EA2C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_8046EA30:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r0,0(r5) */
label_8046EA34:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r30) */
label_8046EA38:;
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_8046EA3C:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r5) */
label_8046EA40:;
    goto label_8046EA48;   /* b 0x8046EA48 */
label_8046EA44:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_8046EA48:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r4,0(r29) */
label_8046EA4C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_8046EA50:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)72);   /* lwz r4,72(r4) */
label_8046EA54:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r0,72(r3) */
label_8046EA58:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r4 */
label_8046EA5C:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8046EA44u;   /* loop yield: hand the head back */
        goto label_8046EA44;
    }   /* 12, 0, 0x8046EA44 */
label_8046EA60:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[5] + (u32)(s32)-4; cpu->gpr[3] = mem_read32(cpu, ea); cpu->gpr[5] = ea; }   /* lwzu r3, -4(r5) */
label_8046EA64:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r0,72(r3) */
label_8046EA68:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r4 */
label_8046EA6C:;
    if ((cpu->cr & 0x80000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8046EA60u;   /* loop yield: hand the head back */
        goto label_8046EA60;
    }   /* 4, 0, 0x8046EA60 */
label_8046EA70:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r5 */
label_8046EA74:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8046EA90;   /* 4, 0, 0x8046EA90 */
label_8046EA78:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_8046EA7C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r0,0(r5) */
label_8046EA80:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r30) */
label_8046EA84:;
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_8046EA88:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r5) */
label_8046EA8C:;
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8046EA48u;   /* loop yield: hand the head back */
    goto label_8046EA48;   /* 0x8046EA48 */
label_8046EA90:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[26]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r26 */
label_8046EA94:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8046EB60;   /* 4, 2, 0x8046EB60 */
label_8046EA98:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_8046EA9C:;
    cpu->gpr[5] = cpu->gpr[27] + 4294967292u;   /* addi r5,r27,-4 */
label_8046EAA0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r0,0(r29) */
label_8046EAA4:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r30) */
label_8046EAA8:;
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_8046EAAC:;
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r29) */
label_8046EAB0:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)-4);   /* lwz r4,-4(r27) */
label_8046EAB4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)0);   /* lwz r3,0(r26) */
label_8046EAB8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)72);   /* lwz r0,72(r4) */
label_8046EABC:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r4,72(r3) */
label_8046EAC0:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r0 */
label_8046EAC4:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8046EB00;   /* 12, 0, 0x8046EB00 */
label_8046EAC8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8046EAD0;   /* b 0x8046EAD0 */
label_8046EACC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_8046EAD0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[27]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r27 */
label_8046EAD4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8046EAE8;   /* 12, 2, 0x8046EAE8 */
label_8046EAD8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_8046EADC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r0,72(r3) */
label_8046EAE0:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r0 */
label_8046EAE4:;
    if ((cpu->cr & 0x80000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8046EACCu;   /* loop yield: hand the head back */
        goto label_8046EACC;
    }   /* 4, 0, 0x8046EACC */
label_8046EAE8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r5 */
label_8046EAEC:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8046EB00;   /* 4, 0, 0x8046EB00 */
label_8046EAF0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_8046EAF4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r0,0(r5) */
label_8046EAF8:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r30) */
label_8046EAFC:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r5) */
label_8046EB00:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r5 */
label_8046EB04:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8046EB58;   /* 4, 0, 0x8046EB58 */
label_8046EB08:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8046EB10;   /* b 0x8046EB10 */
label_8046EB0C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_8046EB10:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)0);   /* lwz r4,0(r26) */
label_8046EB14:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_8046EB18:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)72);   /* lwz r4,72(r4) */
label_8046EB1C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r0,72(r3) */
label_8046EB20:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r0 */
label_8046EB24:;
    if ((cpu->cr & 0x80000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8046EB0Cu;   /* loop yield: hand the head back */
        goto label_8046EB0C;
    }   /* 4, 0, 0x8046EB0C */
label_8046EB28:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[5] + (u32)(s32)-4; cpu->gpr[3] = mem_read32(cpu, ea); cpu->gpr[5] = ea; }   /* lwzu r3, -4(r5) */
label_8046EB2C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r0,72(r3) */
label_8046EB30:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r0 */
label_8046EB34:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8046EB28u;   /* loop yield: hand the head back */
        goto label_8046EB28;
    }   /* 12, 0, 0x8046EB28 */
label_8046EB38:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r5 */
label_8046EB3C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8046EB58;   /* 4, 0, 0x8046EB58 */
label_8046EB40:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_8046EB44:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r0,0(r5) */
label_8046EB48:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r30) */
label_8046EB4C:;
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_8046EB50:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r5) */
label_8046EB54:;
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8046EB10u;   /* loop yield: hand the head back */
    goto label_8046EB10;   /* 0x8046EB10 */
label_8046EB58:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[26] = cpu->gpr[30];   /* or r26, r30, r30 */
label_8046EB5C:;
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8046E8B4u;   /* loop yield: hand the head back */
    goto label_8046E8B4;   /* 0x8046E8B4 */
label_8046EB60:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30] - cpu->gpr[26];   /* subf r3, r26, r30 */
label_8046EB64:;
    cpu->gpr[0] = cpu->gpr[27] - cpu->gpr[30];   /* subf r0, r30, r27 */
label_8046EB68:;
    { u32 value = cpu->gpr[3];
      cpu->gpr[3] = (u32)((s32)value >> 2u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 2)) != 0)) ? 0x20000000u : 0u); }   /* srawi r3, r3, 2 */
label_8046EB6C:;
    { u32 a = cpu->gpr[3];
      u64 wide = (u64)a + ((cpu->xer >> 29) & 1u);
      u32 res = (u32)wide;
      cpu->gpr[3] = res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* addze r3, r3 */
label_8046EB70:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[0] = (u32)((s32)value >> 2u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 2)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r0, 2 */
label_8046EB74:;
    { u32 a = cpu->gpr[0];
      u64 wide = (u64)a + ((cpu->xer >> 29) & 1u);
      u32 res = (u32)wide;
      cpu->gpr[0] = res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* addze r0, r0 */
label_8046EB78:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r3, r0 */
label_8046EB7C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8046EB98;   /* 4, 0, 0x8046EB98 */
label_8046EB80:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_8046EB84:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_8046EB88:;
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
label_8046EB8C:;
    cpu->lr = 0x8046EB90u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8046E890u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8046E890u, &tls_cyc);   /* in-block call 0x8046E890 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED: hand it over */ }
    if (tls_native_call_continuation(cpu, 0x8046EB90u))
        return 0x8046EB90u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8046EB90:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[26] = cpu->gpr[30];   /* or r26, r30, r30 */
label_8046EB94:;
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8046E8B4u;   /* loop yield: hand the head back */
    goto label_8046E8B4;   /* 0x8046E8B4 */
label_8046EB98:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_8046EB9C:;
    cpu->gpr[4] = cpu->gpr[27];   /* or r4, r27, r27 */
label_8046EBA0:;
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
label_8046EBA4:;
    cpu->lr = 0x8046EBA8u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8046E890u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8046E890u, &tls_cyc);   /* in-block call 0x8046E890 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED: hand it over */ }
    if (tls_native_call_continuation(cpu, 0x8046EBA8u))
        return 0x8046EBA8u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8046EBA8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[27] = cpu->gpr[30];   /* or r27, r30, r30 */
label_8046EBAC:;
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8046E8B4u;   /* loop yield: hand the head back */
    goto label_8046E8B4;   /* 0x8046E8B4 */
label_8046EBB0:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)8; for (u32 k = 26u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 26u)); }   /* lmw r26, 8(r1) */
label_8046EBB4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_8046EBB8:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8046EBBC:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_8046EBC0:;
    return cpu->lr;   /* blr */
}
