/* Port of fn_800BF558 (0x800BF558, game_motion.c) - 3 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800BF558  tls_native_fn_800BF558  pc  none  0x80695EA8	0x800BF56C   # piece 0
// PORT-ROW: 0x800BF56C  tls_native_fn_800BF56C  pc  none  yield:0x800BF558,yield:0x800BF580,yield:0x800BF5AC,yield:0x800BF5C0,yield:0x800BF6DC,yield:0x800BF714,yield:0x800BF774,yield:0x800BF778,yield:0x800BF7B0,yield:0x800BF860,yield:0x800BF8C4,yield:0x800BF8C8,yield:0x800BF900   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x800BF9B4  tls_native_fn_800BF9B4  pc  none  ret:36   # piece 2 (returns the caller's lr from r1+36 - 4 columns?)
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

u32 tls_native_fn_800BF558(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 32u;   /* addi r11,r1,32 */
    cpu->lr = 0x800BF56Cu;
    return 0x80695EA8u;
}

u32 tls_native_fn_800BF56C(CPUState* cpu) {
    goto label_800BF56C;   /* the region is a graph: enter at the row's pc */
label_800BF558:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
label_800BF55C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800BF560:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
label_800BF564:;
    cpu->gpr[11] = cpu->gpr[1] + 32u;   /* addi r11,r1,32 */
label_800BF568:;
    cpu->lr = 0x800BF56Cu;   /* continuation of the call at 800BF568 */
    return 0x80695EA8u;
label_800BF56C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 0x66660000u;   /* lis r6,26214 */
label_800BF570:;
    cpu->gpr[26] = cpu->gpr[3];   /* or r26, r3, r3 */
label_800BF574:;
    cpu->gpr[27] = cpu->gpr[4];   /* or r27, r4, r4 */
label_800BF578:;
    cpu->gpr[28] = cpu->gpr[5];   /* or r28, r5, r5 */
label_800BF57C:;
    cpu->gpr[31] = cpu->gpr[6] + 26215u;   /* addi r31,r6,26215 */
label_800BF580:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[27] - cpu->gpr[26];   /* subf r0, r26, r27 */
label_800BF584:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[0] = (u32)((s32)value >> 2u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 2)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r0, 2 */
label_800BF588:;
    { u32 a = cpu->gpr[0];
      u64 wide = (u64)a + ((cpu->xer >> 29) & 1u);
      u32 res = (u32)wide;
      cpu->gpr[7] = res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* addze r7, r0 */
label_800BF58C:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 1 */
label_800BF590:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800BF9AC;   /* 4, 1, 0x800BF9AC */
label_800BF594:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(20u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 20 */
label_800BF598:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800BF630;   /* 12, 1, 0x800BF630 */
label_800BF59C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[26]); u32 val_b = (u32)(cpu->gpr[27]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r26, r27 */
label_800BF5A0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800BF9AC;   /* 12, 2, 0x800BF9AC */
label_800BF5A4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[27] + 4294967292u;   /* addi r0,r27,-4 */
label_800BF5A8:;
    goto label_800BF624;   /* b 0x800BF624 */
label_800BF5AC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[26]); u32 val_b = (u32)(cpu->gpr[27]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r26, r27 */
label_800BF5B0:;
    cpu->gpr[5] = cpu->gpr[26];   /* or r5, r26, r26 */
label_800BF5B4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800BF608;   /* 12, 2, 0x800BF608 */
label_800BF5B8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[26] + 4u;   /* addi r7,r26,4 */
label_800BF5BC:;
    goto label_800BF600;   /* b 0x800BF600 */
label_800BF5C0:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r6,0(r5) */
label_800BF5C4:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800BF5C8:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)0);   /* lwz r4,0(r7) */
label_800BF5CC:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)4);   /* lfs f0,4(r6) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800BF5D0:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lfs f1,4(r4) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800BF5D4:;
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_800BF5D8:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800BF5EC;   /* 12, 1, 0x800BF5EC */
label_800BF5DC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], false);   /* fcmpu cr0, f1, f0 */
label_800BF5E0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800BF5F0;   /* 4, 2, 0x800BF5F0 */
label_800BF5E4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r6 */
label_800BF5E8:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800BF5F0;   /* 4, 0, 0x800BF5F0 */
label_800BF5EC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800BF5F0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800BF5F4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800BF5FC;   /* 12, 2, 0x800BF5FC */
label_800BF5F8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[7];   /* or r5, r7, r7 */
label_800BF5FC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[7] + 4u;   /* addi r7,r7,4 */
label_800BF600:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[7]); u32 val_b = (u32)(cpu->gpr[27]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r7, r27 */
label_800BF604:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800BF5C0u;   /* loop yield: hand the head back */
        goto label_800BF5C0;
    }   /* 4, 2, 0x800BF5C0 */
label_800BF608:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[5]); u32 val_b = (u32)(cpu->gpr[26]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r5, r26 */
label_800BF60C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800BF620;   /* 12, 2, 0x800BF620 */
label_800BF610:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r4,0(r5) */
label_800BF614:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)0);   /* lwz r3,0(r26) */
label_800BF618:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r5) */
label_800BF61C:;
    mem_write32(cpu, cpu->gpr[26] + (u32)(s32)0, cpu->gpr[4]);   /* stw r4,0(r26) */
label_800BF620:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[26] = cpu->gpr[26] + 4u;   /* addi r26,r26,4 */
label_800BF624:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[26]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r26, r0 */
label_800BF628:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800BF5ACu;   /* loop yield: hand the head back */
        goto label_800BF5AC;
    }   /* 4, 2, 0x800BF5AC */
label_800BF62C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_800BF9AC;   /* b 0x800BF9AC */
label_800BF630:;
    cpu->downcount -= 21u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-32188);   /* lwz r4,-32188(r13) */
label_800BF634:;
    { u32 value = cpu->gpr[7];
      cpu->gpr[0] = (u32)((s32)value >> 2u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 2)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r7, 2 */
label_800BF638:;
    { u32 a = cpu->gpr[0];
      u64 wide = (u64)a + ((cpu->xer >> 29) & 1u);
      u32 res = (u32)wide;
      cpu->gpr[5] = res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* addze r5, r0 */
label_800BF63C:;
    cpu->gpr[0] = (u32)(((s64)(s32)cpu->gpr[31] * (s64)(s32)cpu->gpr[4]) >> 32);   /* mulhw r0, r31, r4 */
label_800BF640:;
    cpu->gpr[6] = cpu->gpr[4] + 1u;   /* addi r6,r4,1 */
label_800BF644:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(5u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 5 */
label_800BF648:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[0] = (u32)((s32)value >> 1u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 1)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r0, 1 */
label_800BF64C:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r3, r0, 1, 31, 31 */
label_800BF650:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[3];   /* add r0, r0, r3 */
label_800BF654:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 5);   /* mulli r0, r0, 5 */
label_800BF658:;
    cpu->gpr[0] = cpu->gpr[4] - cpu->gpr[0];   /* subf r0, r0, r4 */
label_800BF65C:;
    cpu->gpr[0] = cpu->gpr[5] + cpu->gpr[0];   /* add r0, r5, r0 */
label_800BF660:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_800BF664:;
    cpu->gpr[3] = cpu->gpr[26] + cpu->gpr[0];   /* add r3, r26, r0 */
label_800BF668:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_800BF670;   /* 12, 0, 0x800BF670 */
label_800BF66C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 4294967292u;   /* li r6,-4 */
label_800BF670:;
    cpu->downcount -= 23u;   /* the chunk pays this on entry */
    cpu->gpr[4] = (u32)(((s64)(s32)cpu->gpr[31] * (s64)(s32)cpu->gpr[6]) >> 32);   /* mulhw r4, r31, r6 */
label_800BF674:;
    cpu->gpr[0] = cpu->gpr[6] + 1u;   /* addi r0,r6,1 */
label_800BF678:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[7], 2) & 0xFFFFFFFCu;   /* rlwinm r5, r7, 2, 0, 29 */
label_800BF67C:;
    mem_write32(cpu, cpu->gpr[13] + (u32)(s32)-32188, cpu->gpr[0]);   /* stw r0,-32188(r13) */
label_800BF680:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(5u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 5 */
label_800BF684:;
    cpu->gpr[0] = cpu->gpr[5] - cpu->gpr[7];   /* subf r0, r7, r5 */
label_800BF688:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[0] = (u32)((s32)value >> 2u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 2)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r0, 2 */
label_800BF68C:;
    { u32 a = cpu->gpr[0];
      u64 wide = (u64)a + ((cpu->xer >> 29) & 1u);
      u32 res = (u32)wide;
      cpu->gpr[5] = res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* addze r5, r0 */
label_800BF690:;
    { u32 value = cpu->gpr[4];
      cpu->gpr[0] = (u32)((s32)value >> 1u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 1)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r4, 1 */
label_800BF694:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r4, r0, 1, 31, 31 */
label_800BF698:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[4];   /* add r0, r0, r4 */
label_800BF69C:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 5);   /* mulli r0, r0, 5 */
label_800BF6A0:;
    cpu->gpr[0] = cpu->gpr[6] - cpu->gpr[0];   /* subf r0, r0, r6 */
label_800BF6A4:;
    cpu->gpr[0] = cpu->gpr[5] + cpu->gpr[0];   /* add r0, r5, r0 */
label_800BF6A8:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_800BF6AC:;
    cpu->gpr[4] = cpu->gpr[26] + cpu->gpr[0];   /* add r4, r26, r0 */
label_800BF6B0:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_800BF6BC;   /* 12, 0, 0x800BF6BC */
label_800BF6B4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 4294967292u;   /* li r6,-4 */
label_800BF6B8:;
    mem_write32(cpu, cpu->gpr[13] + (u32)(s32)-32188, cpu->gpr[6]);   /* stw r6,-32188(r13) */
label_800BF6BC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[27] + 4294967292u;   /* addi r29,r27,-4 */
label_800BF6C0:;
    cpu->gpr[6] = cpu->gpr[28];   /* or r6, r28, r28 */
label_800BF6C4:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_800BF6C8:;
    cpu->lr = 0x800BF6CCu;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x800BF9C4u, &tls_cyc);   /* in-block call 0x800BF9C4 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED: hand it over */ }
    if (tls_native_call_continuation(cpu, 0x800BF6CCu))
        return 0x800BF6CCu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_800BF6CC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r4,0(r29) */
label_800BF6D0:;
    cpu->gpr[30] = cpu->gpr[26];   /* or r30, r26, r26 */
label_800BF6D4:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_800BF6D8:;
    goto label_800BF6E0;   /* b 0x800BF6E0 */
label_800BF6DC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_800BF6E0:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_800BF6E4:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800BF6E8:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lfs f0,4(r4) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800BF6EC:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lfs f1,4(r3) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800BF6F0:;
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_800BF6F4:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800BF708;   /* 12, 1, 0x800BF708 */
label_800BF6F8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], false);   /* fcmpu cr0, f1, f0 */
label_800BF6FC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800BF70C;   /* 4, 2, 0x800BF70C */
label_800BF700:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[3]); u32 val_b = (u32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r3, r4 */
label_800BF704:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800BF70C;   /* 4, 0, 0x800BF70C */
label_800BF708:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800BF70C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800BF710:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800BF6DCu;   /* loop yield: hand the head back */
        goto label_800BF6DC;
    }   /* 4, 2, 0x800BF6DC */
label_800BF714:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[5] + 4294967292u;   /* addi r5,r5,-4 */
label_800BF718:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r5 */
label_800BF71C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800BF754;   /* 12, 2, 0x800BF754 */
label_800BF720:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r3,0(r5) */
label_800BF724:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800BF728:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lfs f0,4(r4) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800BF72C:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lfs f1,4(r3) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800BF730:;
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_800BF734:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800BF748;   /* 12, 1, 0x800BF748 */
label_800BF738:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], false);   /* fcmpu cr0, f1, f0 */
label_800BF73C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800BF74C;   /* 4, 2, 0x800BF74C */
label_800BF740:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[3]); u32 val_b = (u32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r3, r4 */
label_800BF744:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800BF74C;   /* 4, 0, 0x800BF74C */
label_800BF748:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800BF74C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800BF750:;
    if ((cpu->cr & 0x20000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800BF714u;   /* loop yield: hand the head back */
        goto label_800BF714;
    }   /* 12, 2, 0x800BF714 */
label_800BF754:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r5 */
label_800BF758:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800BF804;   /* 4, 0, 0x800BF804 */
label_800BF75C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_800BF760:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r0,0(r5) */
label_800BF764:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r30) */
label_800BF768:;
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_800BF76C:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r5) */
label_800BF770:;
    goto label_800BF778;   /* b 0x800BF778 */
label_800BF774:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_800BF778:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r4,0(r29) */
label_800BF77C:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800BF780:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_800BF784:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lfs f0,4(r4) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800BF788:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lfs f1,4(r3) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800BF78C:;
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_800BF790:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800BF7A4;   /* 12, 1, 0x800BF7A4 */
label_800BF794:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], false);   /* fcmpu cr0, f1, f0 */
label_800BF798:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800BF7A8;   /* 4, 2, 0x800BF7A8 */
label_800BF79C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[3]); u32 val_b = (u32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r3, r4 */
label_800BF7A0:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800BF7A8;   /* 4, 0, 0x800BF7A8 */
label_800BF7A4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800BF7A8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800BF7AC:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800BF774u;   /* loop yield: hand the head back */
        goto label_800BF774;
    }   /* 4, 2, 0x800BF774 */
label_800BF7B0:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[5] + (u32)(s32)-4; cpu->gpr[3] = mem_read32(cpu, ea); cpu->gpr[5] = ea; }   /* lwzu r3, -4(r5) */
label_800BF7B4:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800BF7B8:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lfs f0,4(r4) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800BF7BC:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lfs f1,4(r3) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800BF7C0:;
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_800BF7C4:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800BF7D8;   /* 12, 1, 0x800BF7D8 */
label_800BF7C8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], false);   /* fcmpu cr0, f1, f0 */
label_800BF7CC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800BF7DC;   /* 4, 2, 0x800BF7DC */
label_800BF7D0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[3]); u32 val_b = (u32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r3, r4 */
label_800BF7D4:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800BF7DC;   /* 4, 0, 0x800BF7DC */
label_800BF7D8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800BF7DC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800BF7E0:;
    if ((cpu->cr & 0x20000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800BF7B0u;   /* loop yield: hand the head back */
        goto label_800BF7B0;
    }   /* 12, 2, 0x800BF7B0 */
label_800BF7E4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r5 */
label_800BF7E8:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800BF804;   /* 4, 0, 0x800BF804 */
label_800BF7EC:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_800BF7F0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r0,0(r5) */
label_800BF7F4:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r30) */
label_800BF7F8:;
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_800BF7FC:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r5) */
label_800BF800:;
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800BF778u;   /* loop yield: hand the head back */
    goto label_800BF778;   /* 0x800BF778 */
label_800BF804:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[26]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r26 */
label_800BF808:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800BF95C;   /* 4, 2, 0x800BF95C */
label_800BF80C:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r4,0(r30) */
label_800BF810:;
    cpu->gpr[5] = cpu->gpr[27] + 4294967292u;   /* addi r5,r27,-4 */
label_800BF814:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r3,0(r29) */
label_800BF818:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800BF81C:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r30) */
label_800BF820:;
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_800BF824:;
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)0, cpu->gpr[4]);   /* stw r4,0(r29) */
label_800BF828:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)-4);   /* lwz r3,-4(r27) */
label_800BF82C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)0);   /* lwz r4,0(r26) */
label_800BF830:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lfs f0,4(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800BF834:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lfs f1,4(r4) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800BF838:;
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_800BF83C:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800BF850;   /* 12, 1, 0x800BF850 */
label_800BF840:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], false);   /* fcmpu cr0, f1, f0 */
label_800BF844:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800BF854;   /* 4, 2, 0x800BF854 */
label_800BF848:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r3 */
label_800BF84C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800BF854;   /* 4, 0, 0x800BF854 */
label_800BF850:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800BF854:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800BF858:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800BF8B8;   /* 4, 2, 0x800BF8B8 */
label_800BF85C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_800BF864;   /* b 0x800BF864 */
label_800BF860:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_800BF864:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[27]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r27 */
label_800BF868:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800BF8A0;   /* 12, 2, 0x800BF8A0 */
label_800BF86C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_800BF870:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800BF874:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lfs f1,4(r4) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800BF878:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lfs f0,4(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800BF87C:;
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_800BF880:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800BF894;   /* 12, 1, 0x800BF894 */
label_800BF884:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], false);   /* fcmpu cr0, f1, f0 */
label_800BF888:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800BF898;   /* 4, 2, 0x800BF898 */
label_800BF88C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r3 */
label_800BF890:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800BF898;   /* 4, 0, 0x800BF898 */
label_800BF894:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800BF898:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800BF89C:;
    if ((cpu->cr & 0x20000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800BF860u;   /* loop yield: hand the head back */
        goto label_800BF860;
    }   /* 12, 2, 0x800BF860 */
label_800BF8A0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r5 */
label_800BF8A4:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800BF8B8;   /* 4, 0, 0x800BF8B8 */
label_800BF8A8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_800BF8AC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r0,0(r5) */
label_800BF8B0:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r30) */
label_800BF8B4:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r5) */
label_800BF8B8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r5 */
label_800BF8BC:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800BF954;   /* 4, 0, 0x800BF954 */
label_800BF8C0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_800BF8C8;   /* b 0x800BF8C8 */
label_800BF8C4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_800BF8C8:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_800BF8CC:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800BF8D0:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)0);   /* lwz r4,0(r26) */
label_800BF8D4:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lfs f0,4(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800BF8D8:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lfs f1,4(r4) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800BF8DC:;
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_800BF8E0:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800BF8F4;   /* 12, 1, 0x800BF8F4 */
label_800BF8E4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], false);   /* fcmpu cr0, f1, f0 */
label_800BF8E8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800BF8F8;   /* 4, 2, 0x800BF8F8 */
label_800BF8EC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r3 */
label_800BF8F0:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800BF8F8;   /* 4, 0, 0x800BF8F8 */
label_800BF8F4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800BF8F8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800BF8FC:;
    if ((cpu->cr & 0x20000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800BF8C4u;   /* loop yield: hand the head back */
        goto label_800BF8C4;
    }   /* 12, 2, 0x800BF8C4 */
label_800BF900:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[5] + (u32)(s32)-4; cpu->gpr[3] = mem_read32(cpu, ea); cpu->gpr[5] = ea; }   /* lwzu r3, -4(r5) */
label_800BF904:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800BF908:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lfs f1,4(r4) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800BF90C:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lfs f0,4(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800BF910:;
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_800BF914:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800BF928;   /* 12, 1, 0x800BF928 */
label_800BF918:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], false);   /* fcmpu cr0, f1, f0 */
label_800BF91C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800BF92C;   /* 4, 2, 0x800BF92C */
label_800BF920:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r3 */
label_800BF924:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800BF92C;   /* 4, 0, 0x800BF92C */
label_800BF928:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800BF92C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800BF930:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800BF900u;   /* loop yield: hand the head back */
        goto label_800BF900;
    }   /* 4, 2, 0x800BF900 */
label_800BF934:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r5 */
label_800BF938:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800BF954;   /* 4, 0, 0x800BF954 */
label_800BF93C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_800BF940:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r0,0(r5) */
label_800BF944:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r30) */
label_800BF948:;
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_800BF94C:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r5) */
label_800BF950:;
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800BF8C8u;   /* loop yield: hand the head back */
    goto label_800BF8C8;   /* 0x800BF8C8 */
label_800BF954:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[26] = cpu->gpr[30];   /* or r26, r30, r30 */
label_800BF958:;
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800BF580u;   /* loop yield: hand the head back */
    goto label_800BF580;   /* 0x800BF580 */
label_800BF95C:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30] - cpu->gpr[26];   /* subf r3, r26, r30 */
label_800BF960:;
    cpu->gpr[0] = cpu->gpr[27] - cpu->gpr[30];   /* subf r0, r30, r27 */
label_800BF964:;
    { u32 value = cpu->gpr[3];
      cpu->gpr[3] = (u32)((s32)value >> 2u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 2)) != 0)) ? 0x20000000u : 0u); }   /* srawi r3, r3, 2 */
label_800BF968:;
    { u32 a = cpu->gpr[3];
      u64 wide = (u64)a + ((cpu->xer >> 29) & 1u);
      u32 res = (u32)wide;
      cpu->gpr[3] = res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* addze r3, r3 */
label_800BF96C:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[0] = (u32)((s32)value >> 2u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 2)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r0, 2 */
label_800BF970:;
    { u32 a = cpu->gpr[0];
      u64 wide = (u64)a + ((cpu->xer >> 29) & 1u);
      u32 res = (u32)wide;
      cpu->gpr[0] = res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* addze r0, r0 */
label_800BF974:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r3, r0 */
label_800BF978:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800BF994;   /* 4, 0, 0x800BF994 */
label_800BF97C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_800BF980:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_800BF984:;
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
label_800BF988:;
    cpu->lr = 0x800BF98Cu;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800BF558u;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_800BF558;   /* INLINED: the callee cannot return, so its code is in this region */
label_800BF994:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_800BF998:;
    cpu->gpr[4] = cpu->gpr[27];   /* or r4, r27, r27 */
label_800BF99C:;
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
label_800BF9A0:;
    cpu->lr = 0x800BF9A4u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800BF558u;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_800BF558;   /* INLINED: the callee cannot return, so its code is in this region */
label_800BF9AC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 32u;   /* addi r11,r1,32 */
label_800BF9B0:;
    cpu->lr = 0x800BF9B4u;   /* continuation of the call at 800BF9B0 */
    return 0x80695EF4u;
}

u32 tls_native_fn_800BF9B4(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
    return cpu->lr;   /* blr */
}
