/* Port of fn_8046E410 (0x8046E410, recomp/native/8046E410_fn_8046E410.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8046E410  tls_native_fn_8046E410  pc  none  yield:0x8046E450,yield:0x8046E4EC   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_8046E410(CPUState* cpu) {
    goto label_8046E410;   /* the region is a graph: enter at the row's pc */
label_8046E410:;
    cpu->downcount -= 18u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-48; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -48(r1) */
label_8046E414:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8046E418:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
label_8046E41C:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)24; for (u32 k = 26u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 26u), cpu->gpr[k]); }   /* stmw r26, 24(r1) */
label_8046E420:;
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
label_8046E424:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r4,72(r3) */
label_8046E428:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_8046E42C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8046E548;   /* 12, 2, 0x8046E548 */
label_8046E430:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[27] = cpu->gpr[4] + 4294967295u;   /* addi r27,r4,-1 */
label_8046E434:;
    cpu->gpr[29] = cpu->gpr[3] + 76u;   /* addi r29,r3,76 */
label_8046E438:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[27], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r27, 2, 0, 29 */
label_8046E43C:;
    cpu->gpr[30] = cpu->gpr[31];   /* or r30, r31, r31 */
label_8046E440:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
label_8046E444:;
    cpu->gpr[26] = 0u;   /* li r26,0 */
label_8046E448:;
    cpu->gpr[28] = cpu->gpr[3] + 76u;   /* addi r28,r3,76 */
label_8046E44C:;
    goto label_8046E4A4;   /* b 0x8046E4A4 */
label_8046E450:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)76);   /* lwz r3,76(r30) */
label_8046E454:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)76);   /* lwz r0,76(r3) */
label_8046E458:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8046E45C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8046E498;   /* 4, 2, 0x8046E498 */
label_8046E460:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lwz r4,0(r28) */
label_8046E464:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8046E468:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r0,0(r29) */
label_8046E46C:;
    mem_write32(cpu, cpu->gpr[28] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r28) */
label_8046E470:;
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)0, cpu->gpr[4]);   /* stw r4,0(r29) */
label_8046E474:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8046E48C;   /* 12, 2, 0x8046E48C */
label_8046E478:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r12,0(r3) */
label_8046E47C:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_8046E480:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[12] + (u32)(s32)8);   /* lwz r12,8(r12) */
label_8046E484:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_8046E488:;
    cpu->lr = 0x8046E48Cu;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_8046E48C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[28] = cpu->gpr[28] + 4294967292u;   /* addi r28,r28,-4 */
label_8046E490:;
    cpu->gpr[27] = cpu->gpr[27] + 4294967295u;   /* addi r27,r27,-1 */
label_8046E494:;
    goto label_8046E4A4;   /* b 0x8046E4A4 */
label_8046E498:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_8046E49C:;
    cpu->gpr[29] = cpu->gpr[29] + 4u;   /* addi r29,r29,4 */
label_8046E4A0:;
    cpu->gpr[26] = cpu->gpr[26] + 1u;   /* addi r26,r26,1 */
label_8046E4A4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[26]); u32 val_b = (u32)(cpu->gpr[27]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r26, r27 */
label_8046E4A8:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8046E450u;   /* loop yield: hand the head back */
        goto label_8046E450;
    }   /* 12, 0, 0x8046E450 */
label_8046E4AC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)72);   /* lwz r3,72(r31) */
label_8046E4B0:;
    cpu->gpr[0] = cpu->gpr[3] + 4294967295u;   /* addi r0,r3,-1 */
label_8046E4B4:;
    { u32 val_a = (u32)(cpu->gpr[27]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r27, r0 */
label_8046E4B8:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8046E524;   /* 4, 0, 0x8046E524 */
label_8046E4BC:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[27] + 1u;   /* addi r3,r27,1 */
label_8046E4C0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)72);   /* lwz r0,72(r31) */
label_8046E4C4:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 2) & 0xFFFFFFFCu;   /* rlwinm r3, r3, 2, 0, 29 */
label_8046E4C8:;
    { u32 value = cpu->gpr[3];
      cpu->gpr[3] = (u32)((s32)value >> 2u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 2u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r3, r3, 2 */
label_8046E4CC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_8046E4D0:;
    { u32 a = cpu->gpr[3];
      u64 wide = (u64)a + ((cpu->xer >> 29) & 1u);
      u32 res = (u32)wide;
      cpu->gpr[4] = res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* addze r4, r3 */
label_8046E4D4:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[0] = (u32)((s32)value >> 2u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 2u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r0, 2 */
label_8046E4D8:;
    { u32 a = cpu->gpr[0];
      u64 wide = (u64)a + ((cpu->xer >> 29) & 1u);
      u32 res = (u32)wide;
      cpu->gpr[3] = res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* addze r3, r0 */
label_8046E4DC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r4, 2, 0, 29 */
label_8046E4E0:;
    cpu->gpr[6] = cpu->gpr[3] - cpu->gpr[4];   /* subf r6, r4, r3 */
label_8046E4E4:;
    cpu->gpr[3] = cpu->gpr[31] + cpu->gpr[0];   /* add r3, r31, r0 */
label_8046E4E8:;
    goto label_8046E508;   /* b 0x8046E508 */
label_8046E4EC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[4] + cpu->gpr[6];   /* add r0, r4, r6 */
label_8046E4F0:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r5 */
label_8046E4F4:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_8046E518;   /* 12, 1, 0x8046E518 */
label_8046E4F8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)80);   /* lwz r0,80(r3) */
label_8046E4FC:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_8046E500:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)76, cpu->gpr[0]);   /* stw r0,76(r3) */
label_8046E504:;
    cpu->gpr[3] = cpu->gpr[3] + 4u;   /* addi r3,r3,4 */
label_8046E508:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)72);   /* lwz r5,72(r31) */
label_8046E50C:;
    cpu->gpr[0] = cpu->gpr[5] + 4294967295u;   /* addi r0,r5,-1 */
label_8046E510:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r0 */
label_8046E514:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8046E4ECu;   /* loop yield: hand the head back */
        goto label_8046E4EC;
    }   /* 12, 0, 0x8046E4EC */
label_8046E518:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)72);   /* lwz r0,72(r31) */
label_8046E51C:;
    cpu->gpr[0] = cpu->gpr[0] - cpu->gpr[6];   /* subf r0, r6, r0 */
label_8046E520:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)72, cpu->gpr[0]);   /* stw r0,72(r31) */
label_8046E524:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8046E528:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)8, (u8)cpu->gpr[0]);   /* stb r0,8(r1) */
label_8046E52C:;
    cpu->gpr[3] = cpu->gpr[31] + 76u;   /* addi r3,r31,76 */
label_8046E530:;
    cpu->gpr[5] = cpu->gpr[1] + 8u;   /* addi r5,r1,8 */
label_8046E534:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)72);   /* lwz r0,72(r31) */
label_8046E538:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_8046E53C:;
    cpu->gpr[4] = cpu->gpr[31] + cpu->gpr[0];   /* add r4, r31, r0 */
label_8046E540:;
    cpu->gpr[4] = cpu->gpr[4] + 76u;   /* addi r4,r4,76 */
label_8046E544:;
    cpu->lr = 0x8046E548u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8046E55Cu, &tls_cyc);   /* in-block call 0x8046E55C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8046E548u))
        return 0x8046E548u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8046E548:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)24; for (u32 k = 26u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 26u)); }   /* lmw r26, 24(r1) */
label_8046E54C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_8046E550:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8046E554:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_8046E558:;
    return cpu->lr;   /* blr */
}
