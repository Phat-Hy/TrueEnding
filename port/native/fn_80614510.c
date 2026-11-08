/* Port of __GXSetDirtyState (0x80614510, recomp/native/80614510___GXSetDirtyState.c) - 8 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80614510  tls_native_fn_80614510  pc  none  yield:0x80614680,yield:0x806146F8   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x80614578  tls_native_fn_80614578  pc  none  ret:20,yield:0x80614680,yield:0x806146F8   # piece 1 (returns the caller's lr from r1+20 - 4 columns?)
// PORT-ROW: 0x80614584  tls_native_fn_80614584  pc  none  ret:20,yield:0x80614680,yield:0x806146F8   # piece 2 (returns the caller's lr from r1+20 - 4 columns?)
// PORT-ROW: 0x80614590  tls_native_fn_80614590  pc  none  ret:20,yield:0x80614680,yield:0x806146F8   # piece 3 (returns the caller's lr from r1+20 - 4 columns?)
// PORT-ROW: 0x80614748  tls_native_fn_80614748  pc  none  0x806186A0	0x80614750   # piece 4
// PORT-ROW: 0x80614750  tls_native_fn_80614750  pc  none  ret:20   # piece 5 (returns the caller's lr from r1+20 - 4 columns?)
// PORT-ROW: 0x8061475C  tls_native_fn_8061475C  pc  none  ret:20   # piece 6 (returns the caller's lr from r1+20 - 4 columns?)
// PORT-ROW: 0x80614768  tls_native_fn_80614768  pc  none  ret:20   # piece 7 (returns the caller's lr from r1+20 - 4 columns?)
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

u32 tls_native_fn_80614510(CPUState* cpu) {
    goto label_80614510;   /* the region is a graph: enter at the row's pc */
label_80614510:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
label_80614514:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80614518:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
label_8061451C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
label_80614520:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r31,376(r2) */
label_80614524:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[30]);   /* stw r30,8(r1) */
label_80614528:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)1532);   /* lwz r30,1532(r31) */
label_8061452C:;
    cpu->gpr[0] = cpu->gpr[30] & 0x00000001u;   /* rlwinm. r0,r30,0,31,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614530:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614538;   /* 12, 2, 0x80614538 */
label_80614534:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x80614538u;   /* the chunk's bl */
    goto label_806169C0;   /* INLINED: the callee cannot return, so its code is in this region */
label_80614538:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[30] & 0x00000002u;   /* rlwinm. r0,r30,0,30,30 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8061453C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614544;   /* 12, 2, 0x80614544 */
label_80614540:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x80614544u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x806172D0u, &tls_cyc);   /* in-block call 0x806172D0 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80614544u))
        return 0x80614544u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80614544:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[30] & 0x00000004u;   /* rlwinm. r0,r30,0,29,29 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614548:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8061456C;   /* 12, 2, 0x8061456C */
label_8061454C:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0xCC010000u;   /* lis r4,-13311 */
label_80614550:;
    cpu->gpr[0] = 97u;   /* li r0,97 */
label_80614554:;
    mem_write8(cpu, cpu->gpr[4] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r4) */
label_80614558:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8061455C:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r5,376(r2) */
label_80614560:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)596);   /* lwz r3,596(r5) */
label_80614564:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)-32768, cpu->gpr[3]);   /* stw r3,-32768(r4) */
label_80614568:;
    mem_write16(cpu, cpu->gpr[5] + (u32)(s32)2, (u16)cpu->gpr[0]);   /* sth r0,2(r5) */
label_8061456C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[30] & 0x00000008u;   /* rlwinm. r0,r30,0,28,28 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614570:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614578;   /* 12, 2, 0x80614578 */
label_80614574:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x80614578u;   /* continuation of the call at 80614574 */
    return 0x80613300u;
label_80614578:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[30] & 0x00000010u;   /* rlwinm. r0,r30,0,27,27 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8061457C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614584;   /* 12, 2, 0x80614584 */
label_80614580:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x80614584u;   /* continuation of the call at 80614580 */
    return 0x80613890u;
label_80614584:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[30] & 0x00000018u;   /* rlwinm. r0,r30,0,27,28 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614588:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614590;   /* 12, 2, 0x80614590 */
label_8061458C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x80614590u;   /* continuation of the call at 8061458C */
    return 0x806133B0u;
label_80614590:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] & 0xFFFFFF00u;   /* rlwinm. r30,r30,0,0,23 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[30]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614594:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614770;   /* 12, 2, 0x80614770 */
label_80614598:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[30] & 0x00000F00u;   /* rlwinm. r4,r30,0,20,23 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[4]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8061459C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614630;   /* 12, 2, 0x80614630 */
label_806145A0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[4] & 0x00000100u;   /* rlwinm. r0,r4,0,23,23 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806145A4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806145C4;   /* 12, 2, 0x806145C4 */
label_806145A8:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_806145AC:;
    cpu->gpr[0] = 16u;   /* li r0,16 */
label_806145B0:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r3) */
label_806145B4:;
    cpu->gpr[0] = 4106u;   /* li r0,4106 */
label_806145B8:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_806145BC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)168);   /* lwz r0,168(r31) */
label_806145C0:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_806145C4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[4] & 0x00000200u;   /* rlwinm. r0,r4,0,22,22 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806145C8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806145E8;   /* 12, 2, 0x806145E8 */
label_806145CC:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_806145D0:;
    cpu->gpr[0] = 16u;   /* li r0,16 */
label_806145D4:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r3) */
label_806145D8:;
    cpu->gpr[0] = 4107u;   /* li r0,4107 */
label_806145DC:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_806145E0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)172);   /* lwz r0,172(r31) */
label_806145E4:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_806145E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[4] & 0x00000400u;   /* rlwinm. r0,r4,0,21,21 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806145EC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8061460C;   /* 12, 2, 0x8061460C */
label_806145F0:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_806145F4:;
    cpu->gpr[0] = 16u;   /* li r0,16 */
label_806145F8:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r3) */
label_806145FC:;
    cpu->gpr[0] = 4108u;   /* li r0,4108 */
label_80614600:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_80614604:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)176);   /* lwz r0,176(r31) */
label_80614608:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_8061460C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[4] & 0x00000800u;   /* rlwinm. r0,r4,0,20,20 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614610:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614630;   /* 12, 2, 0x80614630 */
label_80614614:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_80614618:;
    cpu->gpr[0] = 16u;   /* li r0,16 */
label_8061461C:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r3) */
label_80614620:;
    cpu->gpr[0] = 4109u;   /* li r0,4109 */
label_80614624:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_80614628:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)180);   /* lwz r0,180(r31) */
label_8061462C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_80614630:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[30] & 0x01000000u;   /* rlwinm r7,r30,0,7,7 */
label_80614634:;
    { u32 rot = tls_rotl32(cpu->gpr[30], 0u);
      cpu->gpr[7] = (cpu->gpr[7] & 0xFFFF0FFFu) | (rot & 0x0000F000u); }   /* rlwimi. r7, r30, 0, 16, 19 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[7]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614638:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806146AC;   /* 12, 2, 0x806146AC */
label_8061463C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[7] & 0x01000000u;   /* rlwinm. r0,r7,0,7,7 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614640:;
    cpu->gpr[6] = 4110u;   /* li r6,4110 */
label_80614644:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614668;   /* 12, 2, 0x80614668 */
label_80614648:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)596);   /* lwz r5,596(r31) */
label_8061464C:;
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_80614650:;
    cpu->gpr[4] = 16u;   /* li r4,16 */
label_80614654:;
    cpu->gpr[0] = 4105u;   /* li r0,4105 */
label_80614658:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[4]);   /* stb r4,-32768(r3) */
label_8061465C:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[5], 28) & 0x00000007u;   /* rlwinm r4, r5, 28, 29, 31 */
label_80614660:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_80614664:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[4]);   /* stw r4,-32768(r3) */
label_80614668:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[31];   /* or r5, r31, r31 */
label_8061466C:;
    cpu->gpr[7] = tls_rotl32(cpu->gpr[7], 20) & 0x0000000Fu;   /* rlwinm r7, r7, 20, 28, 31 */
label_80614670:;
    cpu->gpr[4] = 16u;   /* li r4,16 */
label_80614674:;
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_80614678:;
    goto label_806146A4;   /* b 0x806146A4 */
label_80614680:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[7] & 0x00000001u;   /* rlwinm. r0,r7,0,31,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614684:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614698;   /* 12, 2, 0x80614698 */
label_80614688:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[4]);   /* stb r4,-32768(r3) */
label_8061468C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[6]);   /* stw r6,-32768(r3) */
label_80614690:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)184);   /* lwz r0,184(r5) */
label_80614694:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_80614698:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = tls_rotl32(cpu->gpr[7], 31) & 0x7FFFFFFFu;   /* rlwinm r7, r7, 31, 1, 31 */
label_8061469C:;
    cpu->gpr[5] = cpu->gpr[5] + 4u;   /* addi r5,r5,4 */
label_806146A0:;
    cpu->gpr[6] = cpu->gpr[6] + 1u;   /* addi r6,r6,1 */
label_806146A4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_806146A8:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80614680u;   /* loop yield: hand the head back */
        goto label_80614680;
    }   /* 4, 2, 0x80614680 */
label_806146AC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[8] = cpu->gpr[30] & 0x02FF0000u;   /* andis. r8, r30, 0x02FF */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[8]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806146B0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614738;   /* 12, 2, 0x80614738 */
label_806146B4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[8] & 0x02000000u;   /* rlwinm. r0,r8,0,6,6 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806146B8:;
    cpu->gpr[6] = 4160u;   /* li r6,4160 */
label_806146BC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806146E0;   /* 12, 2, 0x806146E0 */
label_806146C0:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)596);   /* lwz r5,596(r31) */
label_806146C4:;
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_806146C8:;
    cpu->gpr[4] = 16u;   /* li r4,16 */
label_806146CC:;
    cpu->gpr[0] = 4159u;   /* li r0,4159 */
label_806146D0:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[4]);   /* stb r4,-32768(r3) */
label_806146D4:;
    cpu->gpr[4] = cpu->gpr[5] & 0x0000000Fu;   /* rlwinm r4,r5,0,28,31 */
label_806146D8:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_806146DC:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[4]);   /* stw r4,-32768(r3) */
label_806146E0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[31];   /* or r7, r31, r31 */
label_806146E4:;
    cpu->gpr[8] = tls_rotl32(cpu->gpr[8], 16) & 0x000000FFu;   /* rlwinm r8, r8, 16, 24, 31 */
label_806146E8:;
    cpu->gpr[4] = 16u;   /* li r4,16 */
label_806146EC:;
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_806146F0:;
    goto label_80614730;   /* b 0x80614730 */
label_806146F8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[8] & 0x00000001u;   /* rlwinm. r0,r8,0,31,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806146FC:;
    cpu->gpr[5] = cpu->gpr[6] + 16u;   /* addi r5,r6,16 */
label_80614700:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614724;   /* 12, 2, 0x80614724 */
label_80614704:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[4]);   /* stb r4,-32768(r3) */
label_80614708:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[6]);   /* stw r6,-32768(r3) */
label_8061470C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)200);   /* lwz r0,200(r7) */
label_80614710:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_80614714:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[4]);   /* stb r4,-32768(r3) */
label_80614718:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[5]);   /* stw r5,-32768(r3) */
label_8061471C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)232);   /* lwz r0,232(r7) */
label_80614720:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_80614724:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[8] = tls_rotl32(cpu->gpr[8], 31) & 0x7FFFFFFFu;   /* rlwinm r8, r8, 31, 1, 31 */
label_80614728:;
    cpu->gpr[6] = cpu->gpr[6] + 1u;   /* addi r6,r6,1 */
label_8061472C:;
    cpu->gpr[7] = cpu->gpr[7] + 4u;   /* addi r7,r7,4 */
label_80614730:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r8, 0 */
label_80614734:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x806146F8u;   /* loop yield: hand the head back */
        goto label_806146F8;
    }   /* 4, 2, 0x806146F8 */
label_80614738:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[30] & 0x04000000u;   /* rlwinm. r0,r30,0,5,5 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8061473C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614750;   /* 12, 2, 0x80614750 */
label_80614740:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80614744:;
    cpu->lr = 0x80614748u;   /* continuation of the call at 80614744 */
    return 0x806186A0u;
label_80614750:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[30] & 0x10000000u;   /* rlwinm. r0,r30,0,3,3 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614754:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8061475C;   /* 12, 2, 0x8061475C */
label_80614758:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x8061475Cu;   /* continuation of the call at 80614758 */
    return 0x806184E0u;
label_8061475C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[30] & 0x08000000u;   /* rlwinm. r0,r30,0,4,4 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614760:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614768;   /* 12, 2, 0x80614768 */
label_80614764:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x80614768u;   /* continuation of the call at 80614764 */
    return 0x80618240u;
label_80614768:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8061476C:;
    mem_write16(cpu, cpu->gpr[31] + (u32)(s32)2, (u16)cpu->gpr[0]);   /* sth r0,2(r31) */
label_80614770:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80614774:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)1532, cpu->gpr[0]);   /* stw r0,1532(r31) */
label_80614778:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
label_8061477C:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r30,8(r1) */
label_80614780:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
label_80614784:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80614788:;
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
label_8061478C:;
    return cpu->lr;   /* blr */
label_806169C0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-48; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -48(r1) */
label_806169C4:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_806169C8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
label_806169CC:;
    cpu->gpr[11] = cpu->gpr[1] + 48u;   /* addi r11,r1,48 */
label_806169D0:;
    cpu->lr = 0x806169D4u;   /* continuation of the call at 806169D0 */
    return 0x80695E9Cu;
}

u32 tls_native_fn_80614578(CPUState* cpu) {
    goto label_80614578;   /* the region is a graph: enter at the row's pc */
label_80614578:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[30] & 0x00000010u;   /* rlwinm. r0,r30,0,27,27 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8061457C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614584;   /* 12, 2, 0x80614584 */
label_80614580:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x80614584u;   /* continuation of the call at 80614580 */
    return 0x80613890u;
label_80614584:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[30] & 0x00000018u;   /* rlwinm. r0,r30,0,27,28 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614588:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614590;   /* 12, 2, 0x80614590 */
label_8061458C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x80614590u;   /* continuation of the call at 8061458C */
    return 0x806133B0u;
label_80614590:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] & 0xFFFFFF00u;   /* rlwinm. r30,r30,0,0,23 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[30]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614594:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614770;   /* 12, 2, 0x80614770 */
label_80614598:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[30] & 0x00000F00u;   /* rlwinm. r4,r30,0,20,23 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[4]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8061459C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614630;   /* 12, 2, 0x80614630 */
label_806145A0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[4] & 0x00000100u;   /* rlwinm. r0,r4,0,23,23 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806145A4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806145C4;   /* 12, 2, 0x806145C4 */
label_806145A8:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_806145AC:;
    cpu->gpr[0] = 16u;   /* li r0,16 */
label_806145B0:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r3) */
label_806145B4:;
    cpu->gpr[0] = 4106u;   /* li r0,4106 */
label_806145B8:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_806145BC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)168);   /* lwz r0,168(r31) */
label_806145C0:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_806145C4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[4] & 0x00000200u;   /* rlwinm. r0,r4,0,22,22 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806145C8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806145E8;   /* 12, 2, 0x806145E8 */
label_806145CC:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_806145D0:;
    cpu->gpr[0] = 16u;   /* li r0,16 */
label_806145D4:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r3) */
label_806145D8:;
    cpu->gpr[0] = 4107u;   /* li r0,4107 */
label_806145DC:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_806145E0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)172);   /* lwz r0,172(r31) */
label_806145E4:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_806145E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[4] & 0x00000400u;   /* rlwinm. r0,r4,0,21,21 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806145EC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8061460C;   /* 12, 2, 0x8061460C */
label_806145F0:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_806145F4:;
    cpu->gpr[0] = 16u;   /* li r0,16 */
label_806145F8:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r3) */
label_806145FC:;
    cpu->gpr[0] = 4108u;   /* li r0,4108 */
label_80614600:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_80614604:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)176);   /* lwz r0,176(r31) */
label_80614608:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_8061460C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[4] & 0x00000800u;   /* rlwinm. r0,r4,0,20,20 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614610:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614630;   /* 12, 2, 0x80614630 */
label_80614614:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_80614618:;
    cpu->gpr[0] = 16u;   /* li r0,16 */
label_8061461C:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r3) */
label_80614620:;
    cpu->gpr[0] = 4109u;   /* li r0,4109 */
label_80614624:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_80614628:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)180);   /* lwz r0,180(r31) */
label_8061462C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_80614630:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[30] & 0x01000000u;   /* rlwinm r7,r30,0,7,7 */
label_80614634:;
    { u32 rot = tls_rotl32(cpu->gpr[30], 0u);
      cpu->gpr[7] = (cpu->gpr[7] & 0xFFFF0FFFu) | (rot & 0x0000F000u); }   /* rlwimi. r7, r30, 0, 16, 19 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[7]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614638:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806146AC;   /* 12, 2, 0x806146AC */
label_8061463C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[7] & 0x01000000u;   /* rlwinm. r0,r7,0,7,7 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614640:;
    cpu->gpr[6] = 4110u;   /* li r6,4110 */
label_80614644:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614668;   /* 12, 2, 0x80614668 */
label_80614648:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)596);   /* lwz r5,596(r31) */
label_8061464C:;
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_80614650:;
    cpu->gpr[4] = 16u;   /* li r4,16 */
label_80614654:;
    cpu->gpr[0] = 4105u;   /* li r0,4105 */
label_80614658:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[4]);   /* stb r4,-32768(r3) */
label_8061465C:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[5], 28) & 0x00000007u;   /* rlwinm r4, r5, 28, 29, 31 */
label_80614660:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_80614664:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[4]);   /* stw r4,-32768(r3) */
label_80614668:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[31];   /* or r5, r31, r31 */
label_8061466C:;
    cpu->gpr[7] = tls_rotl32(cpu->gpr[7], 20) & 0x0000000Fu;   /* rlwinm r7, r7, 20, 28, 31 */
label_80614670:;
    cpu->gpr[4] = 16u;   /* li r4,16 */
label_80614674:;
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_80614678:;
    goto label_806146A4;   /* b 0x806146A4 */
label_80614680:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[7] & 0x00000001u;   /* rlwinm. r0,r7,0,31,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614684:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614698;   /* 12, 2, 0x80614698 */
label_80614688:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[4]);   /* stb r4,-32768(r3) */
label_8061468C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[6]);   /* stw r6,-32768(r3) */
label_80614690:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)184);   /* lwz r0,184(r5) */
label_80614694:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_80614698:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = tls_rotl32(cpu->gpr[7], 31) & 0x7FFFFFFFu;   /* rlwinm r7, r7, 31, 1, 31 */
label_8061469C:;
    cpu->gpr[5] = cpu->gpr[5] + 4u;   /* addi r5,r5,4 */
label_806146A0:;
    cpu->gpr[6] = cpu->gpr[6] + 1u;   /* addi r6,r6,1 */
label_806146A4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_806146A8:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80614680u;   /* loop yield: hand the head back */
        goto label_80614680;
    }   /* 4, 2, 0x80614680 */
label_806146AC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[8] = cpu->gpr[30] & 0x02FF0000u;   /* andis. r8, r30, 0x02FF */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[8]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806146B0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614738;   /* 12, 2, 0x80614738 */
label_806146B4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[8] & 0x02000000u;   /* rlwinm. r0,r8,0,6,6 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806146B8:;
    cpu->gpr[6] = 4160u;   /* li r6,4160 */
label_806146BC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806146E0;   /* 12, 2, 0x806146E0 */
label_806146C0:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)596);   /* lwz r5,596(r31) */
label_806146C4:;
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_806146C8:;
    cpu->gpr[4] = 16u;   /* li r4,16 */
label_806146CC:;
    cpu->gpr[0] = 4159u;   /* li r0,4159 */
label_806146D0:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[4]);   /* stb r4,-32768(r3) */
label_806146D4:;
    cpu->gpr[4] = cpu->gpr[5] & 0x0000000Fu;   /* rlwinm r4,r5,0,28,31 */
label_806146D8:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_806146DC:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[4]);   /* stw r4,-32768(r3) */
label_806146E0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[31];   /* or r7, r31, r31 */
label_806146E4:;
    cpu->gpr[8] = tls_rotl32(cpu->gpr[8], 16) & 0x000000FFu;   /* rlwinm r8, r8, 16, 24, 31 */
label_806146E8:;
    cpu->gpr[4] = 16u;   /* li r4,16 */
label_806146EC:;
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_806146F0:;
    goto label_80614730;   /* b 0x80614730 */
label_806146F8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[8] & 0x00000001u;   /* rlwinm. r0,r8,0,31,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806146FC:;
    cpu->gpr[5] = cpu->gpr[6] + 16u;   /* addi r5,r6,16 */
label_80614700:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614724;   /* 12, 2, 0x80614724 */
label_80614704:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[4]);   /* stb r4,-32768(r3) */
label_80614708:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[6]);   /* stw r6,-32768(r3) */
label_8061470C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)200);   /* lwz r0,200(r7) */
label_80614710:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_80614714:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[4]);   /* stb r4,-32768(r3) */
label_80614718:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[5]);   /* stw r5,-32768(r3) */
label_8061471C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)232);   /* lwz r0,232(r7) */
label_80614720:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_80614724:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[8] = tls_rotl32(cpu->gpr[8], 31) & 0x7FFFFFFFu;   /* rlwinm r8, r8, 31, 1, 31 */
label_80614728:;
    cpu->gpr[6] = cpu->gpr[6] + 1u;   /* addi r6,r6,1 */
label_8061472C:;
    cpu->gpr[7] = cpu->gpr[7] + 4u;   /* addi r7,r7,4 */
label_80614730:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r8, 0 */
label_80614734:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x806146F8u;   /* loop yield: hand the head back */
        goto label_806146F8;
    }   /* 4, 2, 0x806146F8 */
label_80614738:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[30] & 0x04000000u;   /* rlwinm. r0,r30,0,5,5 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8061473C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614750;   /* 12, 2, 0x80614750 */
label_80614740:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80614744:;
    cpu->lr = 0x80614748u;   /* continuation of the call at 80614744 */
    return 0x806186A0u;
label_80614750:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[30] & 0x10000000u;   /* rlwinm. r0,r30,0,3,3 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614754:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8061475C;   /* 12, 2, 0x8061475C */
label_80614758:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x8061475Cu;   /* continuation of the call at 80614758 */
    return 0x806184E0u;
label_8061475C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[30] & 0x08000000u;   /* rlwinm. r0,r30,0,4,4 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614760:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614768;   /* 12, 2, 0x80614768 */
label_80614764:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x80614768u;   /* continuation of the call at 80614764 */
    return 0x80618240u;
label_80614768:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8061476C:;
    mem_write16(cpu, cpu->gpr[31] + (u32)(s32)2, (u16)cpu->gpr[0]);   /* sth r0,2(r31) */
label_80614770:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80614774:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)1532, cpu->gpr[0]);   /* stw r0,1532(r31) */
label_80614778:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
label_8061477C:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r30,8(r1) */
label_80614780:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
label_80614784:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80614788:;
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
label_8061478C:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80614584(CPUState* cpu) {
    goto label_80614584;   /* the region is a graph: enter at the row's pc */
label_80614584:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[30] & 0x00000018u;   /* rlwinm. r0,r30,0,27,28 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614588:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614590;   /* 12, 2, 0x80614590 */
label_8061458C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x80614590u;   /* continuation of the call at 8061458C */
    return 0x806133B0u;
label_80614590:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] & 0xFFFFFF00u;   /* rlwinm. r30,r30,0,0,23 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[30]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614594:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614770;   /* 12, 2, 0x80614770 */
label_80614598:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[30] & 0x00000F00u;   /* rlwinm. r4,r30,0,20,23 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[4]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8061459C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614630;   /* 12, 2, 0x80614630 */
label_806145A0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[4] & 0x00000100u;   /* rlwinm. r0,r4,0,23,23 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806145A4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806145C4;   /* 12, 2, 0x806145C4 */
label_806145A8:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_806145AC:;
    cpu->gpr[0] = 16u;   /* li r0,16 */
label_806145B0:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r3) */
label_806145B4:;
    cpu->gpr[0] = 4106u;   /* li r0,4106 */
label_806145B8:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_806145BC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)168);   /* lwz r0,168(r31) */
label_806145C0:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_806145C4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[4] & 0x00000200u;   /* rlwinm. r0,r4,0,22,22 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806145C8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806145E8;   /* 12, 2, 0x806145E8 */
label_806145CC:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_806145D0:;
    cpu->gpr[0] = 16u;   /* li r0,16 */
label_806145D4:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r3) */
label_806145D8:;
    cpu->gpr[0] = 4107u;   /* li r0,4107 */
label_806145DC:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_806145E0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)172);   /* lwz r0,172(r31) */
label_806145E4:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_806145E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[4] & 0x00000400u;   /* rlwinm. r0,r4,0,21,21 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806145EC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8061460C;   /* 12, 2, 0x8061460C */
label_806145F0:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_806145F4:;
    cpu->gpr[0] = 16u;   /* li r0,16 */
label_806145F8:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r3) */
label_806145FC:;
    cpu->gpr[0] = 4108u;   /* li r0,4108 */
label_80614600:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_80614604:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)176);   /* lwz r0,176(r31) */
label_80614608:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_8061460C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[4] & 0x00000800u;   /* rlwinm. r0,r4,0,20,20 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614610:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614630;   /* 12, 2, 0x80614630 */
label_80614614:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_80614618:;
    cpu->gpr[0] = 16u;   /* li r0,16 */
label_8061461C:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r3) */
label_80614620:;
    cpu->gpr[0] = 4109u;   /* li r0,4109 */
label_80614624:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_80614628:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)180);   /* lwz r0,180(r31) */
label_8061462C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_80614630:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[30] & 0x01000000u;   /* rlwinm r7,r30,0,7,7 */
label_80614634:;
    { u32 rot = tls_rotl32(cpu->gpr[30], 0u);
      cpu->gpr[7] = (cpu->gpr[7] & 0xFFFF0FFFu) | (rot & 0x0000F000u); }   /* rlwimi. r7, r30, 0, 16, 19 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[7]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614638:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806146AC;   /* 12, 2, 0x806146AC */
label_8061463C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[7] & 0x01000000u;   /* rlwinm. r0,r7,0,7,7 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614640:;
    cpu->gpr[6] = 4110u;   /* li r6,4110 */
label_80614644:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614668;   /* 12, 2, 0x80614668 */
label_80614648:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)596);   /* lwz r5,596(r31) */
label_8061464C:;
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_80614650:;
    cpu->gpr[4] = 16u;   /* li r4,16 */
label_80614654:;
    cpu->gpr[0] = 4105u;   /* li r0,4105 */
label_80614658:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[4]);   /* stb r4,-32768(r3) */
label_8061465C:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[5], 28) & 0x00000007u;   /* rlwinm r4, r5, 28, 29, 31 */
label_80614660:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_80614664:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[4]);   /* stw r4,-32768(r3) */
label_80614668:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[31];   /* or r5, r31, r31 */
label_8061466C:;
    cpu->gpr[7] = tls_rotl32(cpu->gpr[7], 20) & 0x0000000Fu;   /* rlwinm r7, r7, 20, 28, 31 */
label_80614670:;
    cpu->gpr[4] = 16u;   /* li r4,16 */
label_80614674:;
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_80614678:;
    goto label_806146A4;   /* b 0x806146A4 */
label_80614680:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[7] & 0x00000001u;   /* rlwinm. r0,r7,0,31,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614684:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614698;   /* 12, 2, 0x80614698 */
label_80614688:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[4]);   /* stb r4,-32768(r3) */
label_8061468C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[6]);   /* stw r6,-32768(r3) */
label_80614690:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)184);   /* lwz r0,184(r5) */
label_80614694:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_80614698:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = tls_rotl32(cpu->gpr[7], 31) & 0x7FFFFFFFu;   /* rlwinm r7, r7, 31, 1, 31 */
label_8061469C:;
    cpu->gpr[5] = cpu->gpr[5] + 4u;   /* addi r5,r5,4 */
label_806146A0:;
    cpu->gpr[6] = cpu->gpr[6] + 1u;   /* addi r6,r6,1 */
label_806146A4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_806146A8:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80614680u;   /* loop yield: hand the head back */
        goto label_80614680;
    }   /* 4, 2, 0x80614680 */
label_806146AC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[8] = cpu->gpr[30] & 0x02FF0000u;   /* andis. r8, r30, 0x02FF */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[8]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806146B0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614738;   /* 12, 2, 0x80614738 */
label_806146B4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[8] & 0x02000000u;   /* rlwinm. r0,r8,0,6,6 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806146B8:;
    cpu->gpr[6] = 4160u;   /* li r6,4160 */
label_806146BC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806146E0;   /* 12, 2, 0x806146E0 */
label_806146C0:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)596);   /* lwz r5,596(r31) */
label_806146C4:;
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_806146C8:;
    cpu->gpr[4] = 16u;   /* li r4,16 */
label_806146CC:;
    cpu->gpr[0] = 4159u;   /* li r0,4159 */
label_806146D0:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[4]);   /* stb r4,-32768(r3) */
label_806146D4:;
    cpu->gpr[4] = cpu->gpr[5] & 0x0000000Fu;   /* rlwinm r4,r5,0,28,31 */
label_806146D8:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_806146DC:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[4]);   /* stw r4,-32768(r3) */
label_806146E0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[31];   /* or r7, r31, r31 */
label_806146E4:;
    cpu->gpr[8] = tls_rotl32(cpu->gpr[8], 16) & 0x000000FFu;   /* rlwinm r8, r8, 16, 24, 31 */
label_806146E8:;
    cpu->gpr[4] = 16u;   /* li r4,16 */
label_806146EC:;
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_806146F0:;
    goto label_80614730;   /* b 0x80614730 */
label_806146F8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[8] & 0x00000001u;   /* rlwinm. r0,r8,0,31,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806146FC:;
    cpu->gpr[5] = cpu->gpr[6] + 16u;   /* addi r5,r6,16 */
label_80614700:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614724;   /* 12, 2, 0x80614724 */
label_80614704:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[4]);   /* stb r4,-32768(r3) */
label_80614708:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[6]);   /* stw r6,-32768(r3) */
label_8061470C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)200);   /* lwz r0,200(r7) */
label_80614710:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_80614714:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[4]);   /* stb r4,-32768(r3) */
label_80614718:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[5]);   /* stw r5,-32768(r3) */
label_8061471C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)232);   /* lwz r0,232(r7) */
label_80614720:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_80614724:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[8] = tls_rotl32(cpu->gpr[8], 31) & 0x7FFFFFFFu;   /* rlwinm r8, r8, 31, 1, 31 */
label_80614728:;
    cpu->gpr[6] = cpu->gpr[6] + 1u;   /* addi r6,r6,1 */
label_8061472C:;
    cpu->gpr[7] = cpu->gpr[7] + 4u;   /* addi r7,r7,4 */
label_80614730:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r8, 0 */
label_80614734:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x806146F8u;   /* loop yield: hand the head back */
        goto label_806146F8;
    }   /* 4, 2, 0x806146F8 */
label_80614738:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[30] & 0x04000000u;   /* rlwinm. r0,r30,0,5,5 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8061473C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614750;   /* 12, 2, 0x80614750 */
label_80614740:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80614744:;
    cpu->lr = 0x80614748u;   /* continuation of the call at 80614744 */
    return 0x806186A0u;
label_80614750:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[30] & 0x10000000u;   /* rlwinm. r0,r30,0,3,3 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614754:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8061475C;   /* 12, 2, 0x8061475C */
label_80614758:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x8061475Cu;   /* continuation of the call at 80614758 */
    return 0x806184E0u;
label_8061475C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[30] & 0x08000000u;   /* rlwinm. r0,r30,0,4,4 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614760:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614768;   /* 12, 2, 0x80614768 */
label_80614764:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x80614768u;   /* continuation of the call at 80614764 */
    return 0x80618240u;
label_80614768:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8061476C:;
    mem_write16(cpu, cpu->gpr[31] + (u32)(s32)2, (u16)cpu->gpr[0]);   /* sth r0,2(r31) */
label_80614770:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80614774:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)1532, cpu->gpr[0]);   /* stw r0,1532(r31) */
label_80614778:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
label_8061477C:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r30,8(r1) */
label_80614780:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
label_80614784:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80614788:;
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
label_8061478C:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80614590(CPUState* cpu) {
    goto label_80614590;   /* the region is a graph: enter at the row's pc */
label_80614590:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] & 0xFFFFFF00u;   /* rlwinm. r30,r30,0,0,23 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[30]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614594:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614770;   /* 12, 2, 0x80614770 */
label_80614598:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[30] & 0x00000F00u;   /* rlwinm. r4,r30,0,20,23 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[4]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8061459C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614630;   /* 12, 2, 0x80614630 */
label_806145A0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[4] & 0x00000100u;   /* rlwinm. r0,r4,0,23,23 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806145A4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806145C4;   /* 12, 2, 0x806145C4 */
label_806145A8:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_806145AC:;
    cpu->gpr[0] = 16u;   /* li r0,16 */
label_806145B0:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r3) */
label_806145B4:;
    cpu->gpr[0] = 4106u;   /* li r0,4106 */
label_806145B8:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_806145BC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)168);   /* lwz r0,168(r31) */
label_806145C0:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_806145C4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[4] & 0x00000200u;   /* rlwinm. r0,r4,0,22,22 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806145C8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806145E8;   /* 12, 2, 0x806145E8 */
label_806145CC:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_806145D0:;
    cpu->gpr[0] = 16u;   /* li r0,16 */
label_806145D4:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r3) */
label_806145D8:;
    cpu->gpr[0] = 4107u;   /* li r0,4107 */
label_806145DC:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_806145E0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)172);   /* lwz r0,172(r31) */
label_806145E4:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_806145E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[4] & 0x00000400u;   /* rlwinm. r0,r4,0,21,21 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806145EC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8061460C;   /* 12, 2, 0x8061460C */
label_806145F0:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_806145F4:;
    cpu->gpr[0] = 16u;   /* li r0,16 */
label_806145F8:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r3) */
label_806145FC:;
    cpu->gpr[0] = 4108u;   /* li r0,4108 */
label_80614600:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_80614604:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)176);   /* lwz r0,176(r31) */
label_80614608:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_8061460C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[4] & 0x00000800u;   /* rlwinm. r0,r4,0,20,20 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614610:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614630;   /* 12, 2, 0x80614630 */
label_80614614:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_80614618:;
    cpu->gpr[0] = 16u;   /* li r0,16 */
label_8061461C:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r3) */
label_80614620:;
    cpu->gpr[0] = 4109u;   /* li r0,4109 */
label_80614624:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_80614628:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)180);   /* lwz r0,180(r31) */
label_8061462C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_80614630:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[30] & 0x01000000u;   /* rlwinm r7,r30,0,7,7 */
label_80614634:;
    { u32 rot = tls_rotl32(cpu->gpr[30], 0u);
      cpu->gpr[7] = (cpu->gpr[7] & 0xFFFF0FFFu) | (rot & 0x0000F000u); }   /* rlwimi. r7, r30, 0, 16, 19 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[7]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614638:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806146AC;   /* 12, 2, 0x806146AC */
label_8061463C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[7] & 0x01000000u;   /* rlwinm. r0,r7,0,7,7 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614640:;
    cpu->gpr[6] = 4110u;   /* li r6,4110 */
label_80614644:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614668;   /* 12, 2, 0x80614668 */
label_80614648:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)596);   /* lwz r5,596(r31) */
label_8061464C:;
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_80614650:;
    cpu->gpr[4] = 16u;   /* li r4,16 */
label_80614654:;
    cpu->gpr[0] = 4105u;   /* li r0,4105 */
label_80614658:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[4]);   /* stb r4,-32768(r3) */
label_8061465C:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[5], 28) & 0x00000007u;   /* rlwinm r4, r5, 28, 29, 31 */
label_80614660:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_80614664:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[4]);   /* stw r4,-32768(r3) */
label_80614668:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[31];   /* or r5, r31, r31 */
label_8061466C:;
    cpu->gpr[7] = tls_rotl32(cpu->gpr[7], 20) & 0x0000000Fu;   /* rlwinm r7, r7, 20, 28, 31 */
label_80614670:;
    cpu->gpr[4] = 16u;   /* li r4,16 */
label_80614674:;
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_80614678:;
    goto label_806146A4;   /* b 0x806146A4 */
label_80614680:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[7] & 0x00000001u;   /* rlwinm. r0,r7,0,31,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614684:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614698;   /* 12, 2, 0x80614698 */
label_80614688:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[4]);   /* stb r4,-32768(r3) */
label_8061468C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[6]);   /* stw r6,-32768(r3) */
label_80614690:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)184);   /* lwz r0,184(r5) */
label_80614694:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_80614698:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = tls_rotl32(cpu->gpr[7], 31) & 0x7FFFFFFFu;   /* rlwinm r7, r7, 31, 1, 31 */
label_8061469C:;
    cpu->gpr[5] = cpu->gpr[5] + 4u;   /* addi r5,r5,4 */
label_806146A0:;
    cpu->gpr[6] = cpu->gpr[6] + 1u;   /* addi r6,r6,1 */
label_806146A4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_806146A8:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80614680u;   /* loop yield: hand the head back */
        goto label_80614680;
    }   /* 4, 2, 0x80614680 */
label_806146AC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[8] = cpu->gpr[30] & 0x02FF0000u;   /* andis. r8, r30, 0x02FF */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[8]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806146B0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614738;   /* 12, 2, 0x80614738 */
label_806146B4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[8] & 0x02000000u;   /* rlwinm. r0,r8,0,6,6 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806146B8:;
    cpu->gpr[6] = 4160u;   /* li r6,4160 */
label_806146BC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806146E0;   /* 12, 2, 0x806146E0 */
label_806146C0:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)596);   /* lwz r5,596(r31) */
label_806146C4:;
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_806146C8:;
    cpu->gpr[4] = 16u;   /* li r4,16 */
label_806146CC:;
    cpu->gpr[0] = 4159u;   /* li r0,4159 */
label_806146D0:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[4]);   /* stb r4,-32768(r3) */
label_806146D4:;
    cpu->gpr[4] = cpu->gpr[5] & 0x0000000Fu;   /* rlwinm r4,r5,0,28,31 */
label_806146D8:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_806146DC:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[4]);   /* stw r4,-32768(r3) */
label_806146E0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[31];   /* or r7, r31, r31 */
label_806146E4:;
    cpu->gpr[8] = tls_rotl32(cpu->gpr[8], 16) & 0x000000FFu;   /* rlwinm r8, r8, 16, 24, 31 */
label_806146E8:;
    cpu->gpr[4] = 16u;   /* li r4,16 */
label_806146EC:;
    cpu->gpr[3] = 0xCC010000u;   /* lis r3,-13311 */
label_806146F0:;
    goto label_80614730;   /* b 0x80614730 */
label_806146F8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[8] & 0x00000001u;   /* rlwinm. r0,r8,0,31,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806146FC:;
    cpu->gpr[5] = cpu->gpr[6] + 16u;   /* addi r5,r6,16 */
label_80614700:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614724;   /* 12, 2, 0x80614724 */
label_80614704:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[4]);   /* stb r4,-32768(r3) */
label_80614708:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[6]);   /* stw r6,-32768(r3) */
label_8061470C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)200);   /* lwz r0,200(r7) */
label_80614710:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_80614714:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)-32768, (u8)cpu->gpr[4]);   /* stb r4,-32768(r3) */
label_80614718:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[5]);   /* stw r5,-32768(r3) */
label_8061471C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)232);   /* lwz r0,232(r7) */
label_80614720:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r3) */
label_80614724:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[8] = tls_rotl32(cpu->gpr[8], 31) & 0x7FFFFFFFu;   /* rlwinm r8, r8, 31, 1, 31 */
label_80614728:;
    cpu->gpr[6] = cpu->gpr[6] + 1u;   /* addi r6,r6,1 */
label_8061472C:;
    cpu->gpr[7] = cpu->gpr[7] + 4u;   /* addi r7,r7,4 */
label_80614730:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r8, 0 */
label_80614734:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x806146F8u;   /* loop yield: hand the head back */
        goto label_806146F8;
    }   /* 4, 2, 0x806146F8 */
label_80614738:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[30] & 0x04000000u;   /* rlwinm. r0,r30,0,5,5 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8061473C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614750;   /* 12, 2, 0x80614750 */
label_80614740:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80614744:;
    cpu->lr = 0x80614748u;   /* continuation of the call at 80614744 */
    return 0x806186A0u;
label_80614750:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[30] & 0x10000000u;   /* rlwinm. r0,r30,0,3,3 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614754:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8061475C;   /* 12, 2, 0x8061475C */
label_80614758:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x8061475Cu;   /* continuation of the call at 80614758 */
    return 0x806184E0u;
label_8061475C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[30] & 0x08000000u;   /* rlwinm. r0,r30,0,4,4 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614760:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614768;   /* 12, 2, 0x80614768 */
label_80614764:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x80614768u;   /* continuation of the call at 80614764 */
    return 0x80618240u;
label_80614768:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8061476C:;
    mem_write16(cpu, cpu->gpr[31] + (u32)(s32)2, (u16)cpu->gpr[0]);   /* sth r0,2(r31) */
label_80614770:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80614774:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)1532, cpu->gpr[0]);   /* stw r0,1532(r31) */
label_80614778:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
label_8061477C:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r30,8(r1) */
label_80614780:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
label_80614784:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80614788:;
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
label_8061478C:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80614748(CPUState* cpu) {
    cpu->gpr[3] = 5u;   /* li r3,5 */
    cpu->lr = 0x80614750u;
    return 0x806186A0u;
}

u32 tls_native_fn_80614750(CPUState* cpu) {
    goto label_80614750;   /* the region is a graph: enter at the row's pc */
label_80614750:;
    cpu->gpr[0] = cpu->gpr[30] & 0x10000000u;   /* rlwinm. r0,r30,0,3,3 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614754:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8061475C;   /* 12, 2, 0x8061475C */
label_80614758:;
    cpu->lr = 0x8061475Cu;   /* continuation of the call at 80614758 */
    return 0x806184E0u;
label_8061475C:;
    cpu->gpr[0] = cpu->gpr[30] & 0x08000000u;   /* rlwinm. r0,r30,0,4,4 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614760:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614768;   /* 12, 2, 0x80614768 */
label_80614764:;
    cpu->lr = 0x80614768u;   /* continuation of the call at 80614764 */
    return 0x80618240u;
label_80614768:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8061476C:;
    mem_write16(cpu, cpu->gpr[31] + (u32)(s32)2, (u16)cpu->gpr[0]);   /* sth r0,2(r31) */
label_80614770:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80614774:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)1532, cpu->gpr[0]);   /* stw r0,1532(r31) */
label_80614778:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
label_8061477C:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r30,8(r1) */
label_80614780:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
label_80614784:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80614788:;
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
label_8061478C:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8061475C(CPUState* cpu) {
    goto label_8061475C;   /* the region is a graph: enter at the row's pc */
label_8061475C:;
    cpu->gpr[0] = cpu->gpr[30] & 0x08000000u;   /* rlwinm. r0,r30,0,4,4 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80614760:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80614768;   /* 12, 2, 0x80614768 */
label_80614764:;
    cpu->lr = 0x80614768u;   /* continuation of the call at 80614764 */
    return 0x80618240u;
label_80614768:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8061476C:;
    mem_write16(cpu, cpu->gpr[31] + (u32)(s32)2, (u16)cpu->gpr[0]);   /* sth r0,2(r31) */
label_80614770:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80614774:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)1532, cpu->gpr[0]);   /* stw r0,1532(r31) */
label_80614778:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
label_8061477C:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r30,8(r1) */
label_80614780:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
label_80614784:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80614788:;
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
label_8061478C:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80614768(CPUState* cpu) {
    cpu->gpr[0] = 1u;   /* li r0,1 */
    mem_write16(cpu, cpu->gpr[31] + (u32)(s32)2, (u16)cpu->gpr[0]);   /* sth r0,2(r31) */
    cpu->gpr[0] = 0u;   /* li r0,0 */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)1532, cpu->gpr[0]);   /* stw r0,1532(r31) */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r30,8(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
    return cpu->lr;   /* blr */
}
