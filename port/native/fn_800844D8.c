/* Port of mem_free (0x800844D8, mem.c) - 4 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800844D8  tls_native_fn_800844D8  pc  none  yield:0x8008456C,yield:0x800845E0   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x80084630  tls_native_fn_80084630  pc  none  0x80695420	0x8008464C   # piece 1
// PORT-ROW: 0x8008464C  tls_native_fn_8008464C  pc  none  0x800832AC	0x8008466C   # piece 2
// PORT-ROW: 0x8008466C  tls_native_fn_8008466C  pc  none  ret:20   # piece 3 (returns the caller's lr from r1+20 - 4 columns?)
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
static f64 tls_ps_from_bits(u32 bits) { u64 x = bits; u64 exp = (x >> 23) & 0xFFu; u64 frac = x & 0x007FFFFFu; u64 result; if (exp > 0 && exp < 255) {  u64 y = !(exp >> 7); u64 z = (y << 61) | (y << 60) | (y << 59);  result = ((x & 0xC0000000u) << 32) | z | ((x & 0x3FFFFFFFu) << 29); } else if (exp == 0 && frac != 0) {  exp = 1023 - 126;  do { frac <<= 1; exp -= 1; } while ((frac & 0x00800000u) == 0);  result = ((x & 0x80000000u) << 32) | (exp << 52) | ((frac & 0x007FFFFFu) << 29); } else {  u64 y = exp >> 7; u64 z = (y << 61) | (y << 60) | (y << 59);  result = ((x & 0xC0000000u) << 32) | z | ((x & 0x3FFFFFFFu) << 29); } f64 value; memcpy(&value, &result, sizeof(value)); return value; }
static u32 tls_ps_to_bits(f64 value) { u64 bits; memcpy(&bits, &value, sizeof(bits)); u32 exp = (u32)((bits >> 52) & 0x7FFu); if (exp > 896 || (bits & 0x7FFFFFFFFFFFFFFFull) == 0)  return (u32)(((bits >> 32) & 0xC0000000u) | ((bits >> 29) & 0x3FFFFFFFu)); if (exp >= 874) {  u32 result = (u32)(0x80000000u | ((bits & 0x000FFFFFFFFFFFFFull) >> 21));  result >>= 905 - exp; result |= (u32)((bits >> 32) & 0x80000000u); return result; } return (u32)(((bits >> 32) & 0xC0000000u) | ((bits >> 29) & 0x3FFFFFFFu)); }

u32 tls_native_fn_800844D8(CPUState* cpu) {
    goto label_800844D8;   /* the region is a graph: enter at the row's pc */
label_800844D8:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
label_800844DC:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800844E0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
label_800844E4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
label_800844E8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[30]);   /* stw r30,8(r1) */
label_800844EC:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_800844F0:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[13] + (u32)(s32)-26552);   /* lbz r0,-26552(r13) */
label_800844F4:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800844F8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80084654;   /* 4, 2, 0x80084654 */
label_800844FC:;
    cpu->downcount -= 23u;   /* the chunk pays this on entry */
    cpu->gpr[8] = 0x807C0000u;   /* lis r8,-32644 */
label_80084500:;
    cpu->gpr[5] = 0x80780000u;   /* lis r5,-32648 */
label_80084504:;
    cpu->gpr[31] = cpu->gpr[8] + 28828u;   /* addi r31,r8,28828 */
label_80084508:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_8008450C:;
    cpu->gpr[9] = cpu->gpr[31] + 88u;   /* addi r9,r31,88 */
label_80084510:;
    cpu->gpr[4] = 0x80730000u;   /* lis r4,-32653 */
label_80084514:;
    cpu->gpr[3] = cpu->gpr[31] + 200u;   /* addi r3,r31,200 */
label_80084518:;
    cpu->gpr[5] = cpu->gpr[5] + 4294935960u;   /* addi r5,r5,-31336 */
label_8008451C:;
    cpu->gpr[4] = cpu->gpr[4] + 8264u;   /* addi r4,r4,8264 */
label_80084520:;
    cpu->gpr[6] = 32u;   /* li r6,32 */
label_80084524:;
    cpu->gpr[0] = 8u;   /* li r0,8 */
label_80084528:;
    { u32 val_a = (u32)(cpu->gpr[9]); u32 val_b = (u32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r9, r3 */
label_8008452C:;
    mem_write32(cpu, cpu->gpr[8] + (u32)(s32)28828, cpu->gpr[7]);   /* stw r7,28828(r8) */
label_80084530:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)4, cpu->gpr[6]);   /* stw r6,4(r31) */
label_80084534:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)56, cpu->gpr[5]);   /* stw r5,56(r31) */
label_80084538:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)60, cpu->gpr[7]);   /* stw r7,60(r31) */
label_8008453C:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)64, cpu->gpr[4]);   /* stw r4,64(r31) */
label_80084540:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r31) */
label_80084544:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)80, cpu->gpr[7]);   /* stw r7,80(r31) */
label_80084548:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)84, cpu->gpr[7]);   /* stw r7,84(r31) */
label_8008454C:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)72, cpu->gpr[7]);   /* stw r7,72(r31) */
label_80084550:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)76, cpu->gpr[7]);   /* stw r7,76(r31) */
label_80084554:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80084584;   /* 4, 0, 0x80084584 */
label_80084558:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] + 15u;   /* addi r0,r3,15 */
label_8008455C:;
    cpu->gpr[0] = cpu->gpr[0] - cpu->gpr[9];   /* subf r0, r9, r0 */
label_80084560:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 28) & 0x0FFFFFFFu;   /* rlwinm r0, r0, 28, 4, 31 */
label_80084564:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_80084568:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80084584;   /* 4, 0, 0x80084584 */
label_8008456C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[9] + (u32)(s32)8, cpu->gpr[7]);   /* stw r7,8(r9) */
label_80084570:;
    mem_write32(cpu, cpu->gpr[9] + (u32)(s32)12, cpu->gpr[7]);   /* stw r7,12(r9) */
label_80084574:;
    mem_write32(cpu, cpu->gpr[9] + (u32)(s32)0, cpu->gpr[7]);   /* stw r7,0(r9) */
label_80084578:;
    mem_write32(cpu, cpu->gpr[9] + (u32)(s32)4, cpu->gpr[7]);   /* stw r7,4(r9) */
label_8008457C:;
    cpu->gpr[9] = cpu->gpr[9] + 16u;   /* addi r9,r9,16 */
label_80084580:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8008456Cu;   /* loop yield: hand the head back */
        goto label_8008456C;
    }   /* 16, 0, 0x8008456C */
label_80084584:;
    cpu->downcount -= 18u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[31] + 232u;   /* addi r7,r31,232 */
label_80084588:;
    cpu->gpr[3] = cpu->gpr[31] + 312u;   /* addi r3,r31,312 */
label_8008458C:;
    cpu->gpr[6] = 0x80780000u;   /* lis r6,-32648 */
label_80084590:;
    cpu->gpr[4] = 0x80730000u;   /* lis r4,-32653 */
label_80084594:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80084598:;
    cpu->gpr[0] = 6u;   /* li r0,6 */
label_8008459C:;
    cpu->gpr[6] = cpu->gpr[6] + 4294935904u;   /* addi r6,r6,-31392 */
label_800845A0:;
    cpu->gpr[4] = cpu->gpr[4] + 8328u;   /* addi r4,r4,8328 */
label_800845A4:;
    { u32 val_a = (u32)(cpu->gpr[7]); u32 val_b = (u32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r7, r3 */
label_800845A8:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)200, cpu->gpr[6]);   /* stw r6,200(r31) */
label_800845AC:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)204, cpu->gpr[5]);   /* stw r5,204(r31) */
label_800845B0:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)208, cpu->gpr[4]);   /* stw r4,208(r31) */
label_800845B4:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)212, cpu->gpr[0]);   /* stw r0,212(r31) */
label_800845B8:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)224, cpu->gpr[5]);   /* stw r5,224(r31) */
label_800845BC:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)228, cpu->gpr[5]);   /* stw r5,228(r31) */
label_800845C0:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)216, cpu->gpr[5]);   /* stw r5,216(r31) */
label_800845C4:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)220, cpu->gpr[5]);   /* stw r5,220(r31) */
label_800845C8:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800845F8;   /* 4, 0, 0x800845F8 */
label_800845CC:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] + 15u;   /* addi r0,r3,15 */
label_800845D0:;
    cpu->gpr[0] = cpu->gpr[0] - cpu->gpr[7];   /* subf r0, r7, r0 */
label_800845D4:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 28) & 0x0FFFFFFFu;   /* rlwinm r0, r0, 28, 4, 31 */
label_800845D8:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_800845DC:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800845F8;   /* 4, 0, 0x800845F8 */
label_800845E0:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)8, cpu->gpr[5]);   /* stw r5,8(r7) */
label_800845E4:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)12, cpu->gpr[5]);   /* stw r5,12(r7) */
label_800845E8:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)0, cpu->gpr[5]);   /* stw r5,0(r7) */
label_800845EC:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)4, cpu->gpr[5]);   /* stw r5,4(r7) */
label_800845F0:;
    cpu->gpr[7] = cpu->gpr[7] + 16u;   /* addi r7,r7,16 */
label_800845F4:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800845E0u;   /* loop yield: hand the head back */
        goto label_800845E0;
    }   /* 16, 0, 0x800845E0 */
label_800845F8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31] + 312u;   /* addi r3,r31,312 */
label_800845FC:;
    cpu->lr = 0x80084600u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x80084E50u, &tls_cyc);   /* in-block call 0x80084E50 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80084600u))
        return 0x80084600u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80084600:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31] + 336u;   /* addi r3,r31,336 */
label_80084604:;
    cpu->lr = 0x80084608u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x80084E50u, &tls_cyc);   /* in-block call 0x80084E50 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80084608u))
        return 0x80084608u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80084608:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31] + 360u;   /* addi r3,r31,360 */
label_8008460C:;
    cpu->lr = 0x80084610u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x80084E50u, &tls_cyc);   /* in-block call 0x80084E50 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80084610u))
        return 0x80084610u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80084610:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31] + 384u;   /* addi r3,r31,384 */
label_80084614:;
    cpu->lr = 0x80084618u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x80084E50u, &tls_cyc);   /* in-block call 0x80084E50 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80084618u))
        return 0x80084618u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80084618:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31] + 408u;   /* addi r3,r31,408 */
label_8008461C:;
    cpu->lr = 0x80084620u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x80084E50u, &tls_cyc);   /* in-block call 0x80084E50 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80084620u))
        return 0x80084620u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80084620:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80084624:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)432, cpu->gpr[0]);   /* stw r0,432(r31) */
label_80084628:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_8008462C:;
    cpu->lr = 0x80084630u;   /* continuation of the call at 8008462C */
    return 0x80082CACu;
label_80084654:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_80084658:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_8008465C:;
    cpu->gpr[3] = cpu->gpr[3] + 28828u;   /* addi r3,r3,28828 */
label_80084660:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_80084664:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r5,4(r3) */
label_80084668:;
    cpu->lr = 0x8008466Cu;   /* continuation of the call at 80084668 */
    return 0x800832ACu;
}

u32 tls_native_fn_80084630(CPUState* cpu) {
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
    cpu->gpr[4] = 0x80080000u;   /* lis r4,-32760 */
    cpu->gpr[5] = 0x807C0000u;   /* lis r5,-32644 */
    cpu->gpr[3] = cpu->gpr[3] + 28828u;   /* addi r3,r3,28828 */
    cpu->gpr[4] = cpu->gpr[4] + 11232u;   /* addi r4,r4,11232 */
    cpu->gpr[5] = cpu->gpr[5] + 28816u;   /* addi r5,r5,28816 */
    cpu->lr = 0x8008464Cu;
    return 0x80695420u;
}

u32 tls_native_fn_8008464C(CPUState* cpu) {
    cpu->gpr[0] = 1u;   /* li r0,1 */
    mem_write8(cpu, cpu->gpr[13] + (u32)(s32)-26552, (u8)cpu->gpr[0]);   /* stb r0,-26552(r13) */
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
    cpu->gpr[3] = cpu->gpr[3] + 28828u;   /* addi r3,r3,28828 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r5,4(r3) */
    cpu->lr = 0x8008466Cu;
    return 0x800832ACu;
}

u32 tls_native_fn_8008466C(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r30,8(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
    return cpu->lr;   /* blr */
}
