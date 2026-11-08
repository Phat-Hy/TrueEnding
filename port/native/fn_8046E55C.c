/* Port of fn_8046E55C (0x8046E55C, recomp/native/8046E55C_fn_8046E55C.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8046E55C  tls_native_fn_8046E55C  pc  none  yield:0x8046E580,yield:0x8046E5AC,yield:0x8046E5C0,yield:0x8046E6C0,yield:0x8046E6D4,yield:0x8046E710,yield:0x8046E714,yield:0x8046E72C,yield:0x8046E798,yield:0x8046E7D8,yield:0x8046E7DC,yield:0x8046E7F4   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_8046E55C(CPUState* cpu) {
    goto label_8046E55C;   /* the region is a graph: enter at the row's pc */
label_8046E55C:;
    cpu->downcount -= 19u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
label_8046E560:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8046E564:;
    cpu->gpr[6] = 0x66660000u;   /* lis r6,26214 */
label_8046E568:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
label_8046E56C:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)8; for (u32 k = 26u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 26u), cpu->gpr[k]); }   /* stmw r26, 8(r1) */
label_8046E570:;
    cpu->gpr[26] = cpu->gpr[3];   /* or r26, r3, r3 */
label_8046E574:;
    cpu->gpr[27] = cpu->gpr[4];   /* or r27, r4, r4 */
label_8046E578:;
    cpu->gpr[28] = cpu->gpr[5];   /* or r28, r5, r5 */
label_8046E57C:;
    cpu->gpr[31] = cpu->gpr[6] + 26215u;   /* addi r31,r6,26215 */
label_8046E580:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[27] - cpu->gpr[26];   /* subf r0, r26, r27 */
label_8046E584:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[0] = (u32)((s32)value >> 2u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 2u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r0, 2 */
label_8046E588:;
    { u32 a = cpu->gpr[0];
      u64 wide = (u64)a + ((cpu->xer >> 29) & 1u);
      u32 res = (u32)wide;
      cpu->gpr[7] = res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* addze r7, r0 */
label_8046E58C:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 1 */
label_8046E590:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8046E87C;   /* 4, 1, 0x8046E87C */
label_8046E594:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(20u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 20 */
label_8046E598:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_8046E610;   /* 12, 1, 0x8046E610 */
label_8046E59C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[26]); u32 val_b = (u32)(cpu->gpr[27]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r26, r27 */
label_8046E5A0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8046E87C;   /* 12, 2, 0x8046E87C */
label_8046E5A4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[27] + 4294967292u;   /* addi r0,r27,-4 */
label_8046E5A8:;
    goto label_8046E604;   /* b 0x8046E604 */
label_8046E5AC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[26]); u32 val_b = (u32)(cpu->gpr[27]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r26, r27 */
label_8046E5B0:;
    cpu->gpr[5] = cpu->gpr[26];   /* or r5, r26, r26 */
label_8046E5B4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8046E5E8;   /* 12, 2, 0x8046E5E8 */
label_8046E5B8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[26] + 4u;   /* addi r6,r26,4 */
label_8046E5BC:;
    goto label_8046E5E0;   /* b 0x8046E5E0 */
label_8046E5C0:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)0);   /* lwz r4,0(r6) */
label_8046E5C4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r3,0(r5) */
label_8046E5C8:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)72);   /* lwz r4,72(r4) */
label_8046E5CC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r3,72(r3) */
label_8046E5D0:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r3 */
label_8046E5D4:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8046E5DC;   /* 4, 0, 0x8046E5DC */
label_8046E5D8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[6];   /* or r5, r6, r6 */
label_8046E5DC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[6] + 4u;   /* addi r6,r6,4 */
label_8046E5E0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[6]); u32 val_b = (u32)(cpu->gpr[27]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r6, r27 */
label_8046E5E4:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8046E5C0u;   /* loop yield: hand the head back */
        goto label_8046E5C0;
    }   /* 4, 2, 0x8046E5C0 */
label_8046E5E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[5]); u32 val_b = (u32)(cpu->gpr[26]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r5, r26 */
label_8046E5EC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8046E600;   /* 12, 2, 0x8046E600 */
label_8046E5F0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r4,0(r5) */
label_8046E5F4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)0);   /* lwz r3,0(r26) */
label_8046E5F8:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r5) */
label_8046E5FC:;
    mem_write32(cpu, cpu->gpr[26] + (u32)(s32)0, cpu->gpr[4]);   /* stw r4,0(r26) */
label_8046E600:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[26] = cpu->gpr[26] + 4u;   /* addi r26,r26,4 */
label_8046E604:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[26]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r26, r0 */
label_8046E608:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8046E5ACu;   /* loop yield: hand the head back */
        goto label_8046E5AC;
    }   /* 4, 2, 0x8046E5AC */
label_8046E60C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8046E87C;   /* b 0x8046E87C */
label_8046E610:;
    cpu->downcount -= 21u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-30320);   /* lwz r4,-30320(r13) */
label_8046E614:;
    { u32 value = cpu->gpr[7];
      cpu->gpr[0] = (u32)((s32)value >> 2u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 2u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r7, 2 */
label_8046E618:;
    { u32 a = cpu->gpr[0];
      u64 wide = (u64)a + ((cpu->xer >> 29) & 1u);
      u32 res = (u32)wide;
      cpu->gpr[5] = res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* addze r5, r0 */
label_8046E61C:;
    cpu->gpr[0] = (u32)(((s64)(s32)cpu->gpr[31] * (s64)(s32)cpu->gpr[4]) >> 32);   /* mulhw r0, r31, r4 */
label_8046E620:;
    cpu->gpr[6] = cpu->gpr[4] + 1u;   /* addi r6,r4,1 */
label_8046E624:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(5u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 5 */
label_8046E628:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[0] = (u32)((s32)value >> 1u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 1u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r0, 1 */
label_8046E62C:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r3, r0, 1, 31, 31 */
label_8046E630:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[3];   /* add r0, r0, r3 */
label_8046E634:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 5);   /* mulli r0, r0, 5 */
label_8046E638:;
    cpu->gpr[0] = cpu->gpr[4] - cpu->gpr[0];   /* subf r0, r0, r4 */
label_8046E63C:;
    cpu->gpr[0] = cpu->gpr[5] + cpu->gpr[0];   /* add r0, r5, r0 */
label_8046E640:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_8046E644:;
    cpu->gpr[3] = cpu->gpr[26] + cpu->gpr[0];   /* add r3, r26, r0 */
label_8046E648:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8046E650;   /* 12, 0, 0x8046E650 */
label_8046E64C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 4294967292u;   /* li r6,-4 */
label_8046E650:;
    cpu->downcount -= 23u;   /* the chunk pays this on entry */
    cpu->gpr[4] = (u32)(((s64)(s32)cpu->gpr[31] * (s64)(s32)cpu->gpr[6]) >> 32);   /* mulhw r4, r31, r6 */
label_8046E654:;
    cpu->gpr[0] = cpu->gpr[6] + 1u;   /* addi r0,r6,1 */
label_8046E658:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[7], 2) & 0xFFFFFFFCu;   /* rlwinm r5, r7, 2, 0, 29 */
label_8046E65C:;
    mem_write32(cpu, cpu->gpr[13] + (u32)(s32)-30320, cpu->gpr[0]);   /* stw r0,-30320(r13) */
label_8046E660:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(5u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 5 */
label_8046E664:;
    cpu->gpr[0] = cpu->gpr[5] - cpu->gpr[7];   /* subf r0, r7, r5 */
label_8046E668:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[0] = (u32)((s32)value >> 2u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 2u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r0, 2 */
label_8046E66C:;
    { u32 a = cpu->gpr[0];
      u64 wide = (u64)a + ((cpu->xer >> 29) & 1u);
      u32 res = (u32)wide;
      cpu->gpr[5] = res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* addze r5, r0 */
label_8046E670:;
    { u32 value = cpu->gpr[4];
      cpu->gpr[0] = (u32)((s32)value >> 1u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 1u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r4, 1 */
label_8046E674:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r4, r0, 1, 31, 31 */
label_8046E678:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[4];   /* add r0, r0, r4 */
label_8046E67C:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 5);   /* mulli r0, r0, 5 */
label_8046E680:;
    cpu->gpr[0] = cpu->gpr[6] - cpu->gpr[0];   /* subf r0, r0, r6 */
label_8046E684:;
    cpu->gpr[0] = cpu->gpr[5] + cpu->gpr[0];   /* add r0, r5, r0 */
label_8046E688:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_8046E68C:;
    cpu->gpr[4] = cpu->gpr[26] + cpu->gpr[0];   /* add r4, r26, r0 */
label_8046E690:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8046E69C;   /* 12, 0, 0x8046E69C */
label_8046E694:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 4294967292u;   /* li r6,-4 */
label_8046E698:;
    mem_write32(cpu, cpu->gpr[13] + (u32)(s32)-30320, cpu->gpr[6]);   /* stw r6,-30320(r13) */
label_8046E69C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[27] + 4294967292u;   /* addi r29,r27,-4 */
label_8046E6A0:;
    cpu->gpr[6] = cpu->gpr[28];   /* or r6, r28, r28 */
label_8046E6A4:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_8046E6A8:;
    cpu->lr = 0x8046E6ACu;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8046EBC4u, &tls_cyc);   /* in-block call 0x8046EBC4 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8046E6ACu))
        return 0x8046E6ACu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8046E6AC:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r3,0(r29) */
label_8046E6B0:;
    cpu->gpr[30] = cpu->gpr[26];   /* or r30, r26, r26 */
label_8046E6B4:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_8046E6B8:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r4,72(r3) */
label_8046E6BC:;
    cpu->downcount -= 4u; goto label_8046E6C4;   /* b 0x8046E6C4 */
label_8046E6C0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_8046E6C4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_8046E6C8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r0,72(r3) */
label_8046E6CC:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r4 */
label_8046E6D0:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8046E6C0u;   /* loop yield: hand the head back */
        goto label_8046E6C0;
    }   /* 12, 0, 0x8046E6C0 */
label_8046E6D4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[5] + 4294967292u;   /* addi r5,r5,-4 */
label_8046E6D8:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r5 */
label_8046E6DC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8046E6F0;   /* 12, 2, 0x8046E6F0 */
label_8046E6E0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r3,0(r5) */
label_8046E6E4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r0,72(r3) */
label_8046E6E8:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r4 */
label_8046E6EC:;
    if ((cpu->cr & 0x80000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8046E6D4u;   /* loop yield: hand the head back */
        goto label_8046E6D4;
    }   /* 4, 0, 0x8046E6D4 */
label_8046E6F0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r5 */
label_8046E6F4:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8046E75C;   /* 4, 0, 0x8046E75C */
label_8046E6F8:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_8046E6FC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r0,0(r5) */
label_8046E700:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r30) */
label_8046E704:;
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_8046E708:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r5) */
label_8046E70C:;
    cpu->downcount -= 6u; goto label_8046E714;   /* b 0x8046E714 */
label_8046E710:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_8046E714:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r4,0(r29) */
label_8046E718:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_8046E71C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)72);   /* lwz r4,72(r4) */
label_8046E720:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r0,72(r3) */
label_8046E724:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r4 */
label_8046E728:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8046E710u;   /* loop yield: hand the head back */
        goto label_8046E710;
    }   /* 12, 0, 0x8046E710 */
label_8046E72C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[5] + (u32)(s32)-4; cpu->gpr[3] = mem_read32(cpu, ea); cpu->gpr[5] = ea; }   /* lwzu r3, -4(r5) */
label_8046E730:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r0,72(r3) */
label_8046E734:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r4 */
label_8046E738:;
    if ((cpu->cr & 0x80000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8046E72Cu;   /* loop yield: hand the head back */
        goto label_8046E72C;
    }   /* 4, 0, 0x8046E72C */
label_8046E73C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r5 */
label_8046E740:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8046E75C;   /* 4, 0, 0x8046E75C */
label_8046E744:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_8046E748:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r0,0(r5) */
label_8046E74C:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r30) */
label_8046E750:;
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_8046E754:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r5) */
label_8046E758:;
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8046E714u;   /* loop yield: hand the head back */
    goto label_8046E714;   /* 0x8046E714 */
label_8046E75C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[26]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r26 */
label_8046E760:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8046E82C;   /* 4, 2, 0x8046E82C */
label_8046E764:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_8046E768:;
    cpu->gpr[5] = cpu->gpr[27] + 4294967292u;   /* addi r5,r27,-4 */
label_8046E76C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r0,0(r29) */
label_8046E770:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r30) */
label_8046E774:;
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_8046E778:;
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r29) */
label_8046E77C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)-4);   /* lwz r4,-4(r27) */
label_8046E780:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)0);   /* lwz r3,0(r26) */
label_8046E784:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)72);   /* lwz r0,72(r4) */
label_8046E788:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r4,72(r3) */
label_8046E78C:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r0 */
label_8046E790:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8046E7CC;   /* 12, 0, 0x8046E7CC */
label_8046E794:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8046E79C;   /* b 0x8046E79C */
label_8046E798:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_8046E79C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[27]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r27 */
label_8046E7A0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8046E7B4;   /* 12, 2, 0x8046E7B4 */
label_8046E7A4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_8046E7A8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r0,72(r3) */
label_8046E7AC:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r0 */
label_8046E7B0:;
    if ((cpu->cr & 0x80000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8046E798u;   /* loop yield: hand the head back */
        goto label_8046E798;
    }   /* 4, 0, 0x8046E798 */
label_8046E7B4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r5 */
label_8046E7B8:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8046E7CC;   /* 4, 0, 0x8046E7CC */
label_8046E7BC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_8046E7C0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r0,0(r5) */
label_8046E7C4:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r30) */
label_8046E7C8:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r5) */
label_8046E7CC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r5 */
label_8046E7D0:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8046E824;   /* 4, 0, 0x8046E824 */
label_8046E7D4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->downcount -= 6u; goto label_8046E7DC;   /* b 0x8046E7DC */
label_8046E7D8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_8046E7DC:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)0);   /* lwz r4,0(r26) */
label_8046E7E0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_8046E7E4:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)72);   /* lwz r4,72(r4) */
label_8046E7E8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r0,72(r3) */
label_8046E7EC:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r0 */
label_8046E7F0:;
    if ((cpu->cr & 0x80000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8046E7D8u;   /* loop yield: hand the head back */
        goto label_8046E7D8;
    }   /* 4, 0, 0x8046E7D8 */
label_8046E7F4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[5] + (u32)(s32)-4; cpu->gpr[3] = mem_read32(cpu, ea); cpu->gpr[5] = ea; }   /* lwzu r3, -4(r5) */
label_8046E7F8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r0,72(r3) */
label_8046E7FC:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r0 */
label_8046E800:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8046E7F4u;   /* loop yield: hand the head back */
        goto label_8046E7F4;
    }   /* 12, 0, 0x8046E7F4 */
label_8046E804:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r5 */
label_8046E808:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8046E824;   /* 4, 0, 0x8046E824 */
label_8046E80C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_8046E810:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r0,0(r5) */
label_8046E814:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r30) */
label_8046E818:;
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_8046E81C:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r5) */
label_8046E820:;
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8046E7DCu;   /* loop yield: hand the head back */
    goto label_8046E7DC;   /* 0x8046E7DC */
label_8046E824:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[26] = cpu->gpr[30];   /* or r26, r30, r30 */
label_8046E828:;
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8046E580u;   /* loop yield: hand the head back */
    goto label_8046E580;   /* 0x8046E580 */
label_8046E82C:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30] - cpu->gpr[26];   /* subf r3, r26, r30 */
label_8046E830:;
    cpu->gpr[0] = cpu->gpr[27] - cpu->gpr[30];   /* subf r0, r30, r27 */
label_8046E834:;
    { u32 value = cpu->gpr[3];
      cpu->gpr[3] = (u32)((s32)value >> 2u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 2u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r3, r3, 2 */
label_8046E838:;
    { u32 a = cpu->gpr[3];
      u64 wide = (u64)a + ((cpu->xer >> 29) & 1u);
      u32 res = (u32)wide;
      cpu->gpr[3] = res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* addze r3, r3 */
label_8046E83C:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[0] = (u32)((s32)value >> 2u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 2u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r0, 2 */
label_8046E840:;
    { u32 a = cpu->gpr[0];
      u64 wide = (u64)a + ((cpu->xer >> 29) & 1u);
      u32 res = (u32)wide;
      cpu->gpr[0] = res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* addze r0, r0 */
label_8046E844:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r3, r0 */
label_8046E848:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8046E864;   /* 4, 0, 0x8046E864 */
label_8046E84C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_8046E850:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_8046E854:;
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
label_8046E858:;
    cpu->lr = 0x8046E85Cu;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8046E890u, &tls_cyc);   /* in-block call 0x8046E890 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8046E85Cu))
        return 0x8046E85Cu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8046E85C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[26] = cpu->gpr[30];   /* or r26, r30, r30 */
label_8046E860:;
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8046E580u;   /* loop yield: hand the head back */
    goto label_8046E580;   /* 0x8046E580 */
label_8046E864:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_8046E868:;
    cpu->gpr[4] = cpu->gpr[27];   /* or r4, r27, r27 */
label_8046E86C:;
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
label_8046E870:;
    cpu->lr = 0x8046E874u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8046E890u, &tls_cyc);   /* in-block call 0x8046E890 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8046E874u))
        return 0x8046E874u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8046E874:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[27] = cpu->gpr[30];   /* or r27, r30, r30 */
label_8046E878:;
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8046E580u;   /* loop yield: hand the head back */
    goto label_8046E580;   /* 0x8046E580 */
label_8046E87C:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)8; for (u32 k = 26u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 26u)); }   /* lmw r26, 8(r1) */
label_8046E880:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_8046E884:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8046E888:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_8046E88C:;
    return cpu->lr;   /* blr */
}
