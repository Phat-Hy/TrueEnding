/* Port of fn_801055A8 (0x801055A8, game_collision_query.c) - 13 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x801055A8  tls_native_fn_801055A8  pc  none  yield:0x801055E4,yield:0x80105888   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x8010570C  tls_native_fn_8010570C  pc  none  0x8036554C	0x80105714   # piece 1
// PORT-ROW: 0x80105714  tls_native_fn_80105714  pc  none  ret:36,yield:0x80105720,yield:0x80105760,yield:0x80105888   # piece 2 (returns the caller's lr from r1+36 - 4 columns?)
// PORT-ROW: 0x80105748  tls_native_fn_80105748  pc  none  ret:36,yield:0x80105720,yield:0x80105760,yield:0x80105888   # piece 3 (returns the caller's lr from r1+36 - 4 columns?)
// PORT-ROW: 0x80105770  tls_native_fn_80105770  pc  none  ret:36,yield:0x80105760,yield:0x80105888   # piece 4 (returns the caller's lr from r1+36 - 4 columns?)
// PORT-ROW: 0x801057A4  tls_native_fn_801057A4  pc  none  0x8036554C	0x801057AC   # piece 5
// PORT-ROW: 0x801057AC  tls_native_fn_801057AC  pc  none  ret:36,yield:0x801057B8,yield:0x801057F8,yield:0x80105888   # piece 6 (returns the caller's lr from r1+36 - 4 columns?)
// PORT-ROW: 0x801057E0  tls_native_fn_801057E0  pc  none  ret:36,yield:0x801057B8,yield:0x801057F8,yield:0x80105888   # piece 7 (returns the caller's lr from r1+36 - 4 columns?)
// PORT-ROW: 0x80105808  tls_native_fn_80105808  pc  none  ret:36,yield:0x801057F8,yield:0x80105888   # piece 8 (returns the caller's lr from r1+36 - 4 columns?)
// PORT-ROW: 0x80105828  tls_native_fn_80105828  pc  none  ret:36,yield:0x80105830,yield:0x80105858,yield:0x80105888   # piece 9 (returns the caller's lr from r1+36 - 4 columns?)
// PORT-ROW: 0x80105840  tls_native_fn_80105840  pc  none  ret:36,yield:0x80105830,yield:0x80105858,yield:0x80105888   # piece 10 (returns the caller's lr from r1+36 - 4 columns?)
// PORT-ROW: 0x80105868  tls_native_fn_80105868  pc  none  ret:36,yield:0x80105858,yield:0x80105888   # piece 11 (returns the caller's lr from r1+36 - 4 columns?)
// PORT-ROW: 0x801058C0  tls_native_fn_801058C0  pc  none  ret:36,yield:0x80105888   # piece 12 (returns the caller's lr from r1+36 - 4 columns?)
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

u32 tls_native_fn_801055A8(CPUState* cpu) {
    goto label_801055A8;   /* the region is a graph: enter at the row's pc */
label_801055A8:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
label_801055AC:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_801055B0:;
    cpu->gpr[5] = cpu->gpr[3] + 0x00040000u;   /* addis r5,r3,4 */
label_801055B4:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_801055B8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
label_801055BC:;
    cpu->gpr[0] = 18u;   /* li r0,18 */
label_801055C0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[31]);   /* stw r31,28(r1) */
label_801055C4:;
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
label_801055C8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[30]);   /* stw r30,24(r1) */
label_801055CC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[29]);   /* stw r29,20(r1) */
label_801055D0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[28]);   /* stw r28,16(r1) */
label_801055D4:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)-30272, cpu->gpr[4]);   /* stw r4,-30272(r5) */
label_801055D8:;
    cpu->gpr[5] = cpu->gpr[3] + 0x00030000u;   /* addis r5,r3,3 */
label_801055DC:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_801055E0:;
    cpu->gpr[5] = cpu->gpr[5] + 26552u;   /* addi r5,r5,26552 */
label_801055E4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read16(cpu, cpu->gpr[5] + (u32)(s32)118);   /* lhz r4,118(r5) */
label_801055E8:;
    cpu->gpr[0] = cpu->gpr[4] & 0x00000001u;   /* rlwinm r0,r4,0,31,31 */
label_801055EC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_801055F0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80105600;   /* 4, 2, 0x80105600 */
label_801055F4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[4] | 0x00000002u;   /* ori r0, r4, 0x0002 */
label_801055F8:;
    mem_write16(cpu, cpu->gpr[5] + (u32)(s32)118, (u16)cpu->gpr[0]);   /* sth r0,118(r5) */
label_801055FC:;
    goto label_80105608;   /* b 0x80105608 */
label_80105600:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[4] & 0x0000FFFDu;   /* andi. r0, r4, 0xFFFD */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80105604:;
    mem_write16(cpu, cpu->gpr[5] + (u32)(s32)118, (u16)cpu->gpr[0]);   /* sth r0,118(r5) */
label_80105608:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read16(cpu, cpu->gpr[5] + (u32)(s32)118);   /* lhz r0,118(r5) */
label_8010560C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x0000FFFEu;   /* rlwinm r0,r0,0,16,30 */
label_80105610:;
    mem_write16(cpu, cpu->gpr[5] + (u32)(s32)118, (u16)cpu->gpr[0]);   /* sth r0,118(r5) */
label_80105614:;
    cpu->gpr[4] = mem_read16(cpu, cpu->gpr[5] + (u32)(s32)238);   /* lhz r4,238(r5) */
label_80105618:;
    cpu->gpr[0] = cpu->gpr[4] & 0x00000001u;   /* rlwinm r0,r4,0,31,31 */
label_8010561C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_80105620:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80105630;   /* 4, 2, 0x80105630 */
label_80105624:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[4] | 0x00000002u;   /* ori r0, r4, 0x0002 */
label_80105628:;
    mem_write16(cpu, cpu->gpr[5] + (u32)(s32)238, (u16)cpu->gpr[0]);   /* sth r0,238(r5) */
label_8010562C:;
    goto label_80105638;   /* b 0x80105638 */
label_80105630:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[4] & 0x0000FFFDu;   /* andi. r0, r4, 0xFFFD */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80105634:;
    mem_write16(cpu, cpu->gpr[5] + (u32)(s32)238, (u16)cpu->gpr[0]);   /* sth r0,238(r5) */
label_80105638:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read16(cpu, cpu->gpr[5] + (u32)(s32)238);   /* lhz r0,238(r5) */
label_8010563C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x0000FFFEu;   /* rlwinm r0,r0,0,16,30 */
label_80105640:;
    mem_write16(cpu, cpu->gpr[5] + (u32)(s32)238, (u16)cpu->gpr[0]);   /* sth r0,238(r5) */
label_80105644:;
    cpu->gpr[4] = mem_read16(cpu, cpu->gpr[5] + (u32)(s32)358);   /* lhz r4,358(r5) */
label_80105648:;
    cpu->gpr[0] = cpu->gpr[4] & 0x00000001u;   /* rlwinm r0,r4,0,31,31 */
label_8010564C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_80105650:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80105660;   /* 4, 2, 0x80105660 */
label_80105654:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[4] | 0x00000002u;   /* ori r0, r4, 0x0002 */
label_80105658:;
    mem_write16(cpu, cpu->gpr[5] + (u32)(s32)358, (u16)cpu->gpr[0]);   /* sth r0,358(r5) */
label_8010565C:;
    goto label_80105668;   /* b 0x80105668 */
label_80105660:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[4] & 0x0000FFFDu;   /* andi. r0, r4, 0xFFFD */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80105664:;
    mem_write16(cpu, cpu->gpr[5] + (u32)(s32)358, (u16)cpu->gpr[0]);   /* sth r0,358(r5) */
label_80105668:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read16(cpu, cpu->gpr[5] + (u32)(s32)358);   /* lhz r0,358(r5) */
label_8010566C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x0000FFFEu;   /* rlwinm r0,r0,0,16,30 */
label_80105670:;
    mem_write16(cpu, cpu->gpr[5] + (u32)(s32)358, (u16)cpu->gpr[0]);   /* sth r0,358(r5) */
label_80105674:;
    cpu->gpr[4] = mem_read16(cpu, cpu->gpr[5] + (u32)(s32)478);   /* lhz r4,478(r5) */
label_80105678:;
    cpu->gpr[0] = cpu->gpr[4] & 0x00000001u;   /* rlwinm r0,r4,0,31,31 */
label_8010567C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_80105680:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80105690;   /* 4, 2, 0x80105690 */
label_80105684:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[4] | 0x00000002u;   /* ori r0, r4, 0x0002 */
label_80105688:;
    mem_write16(cpu, cpu->gpr[5] + (u32)(s32)478, (u16)cpu->gpr[0]);   /* sth r0,478(r5) */
label_8010568C:;
    goto label_80105698;   /* b 0x80105698 */
label_80105690:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[4] & 0x0000FFFDu;   /* andi. r0, r4, 0xFFFD */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80105694:;
    mem_write16(cpu, cpu->gpr[5] + (u32)(s32)478, (u16)cpu->gpr[0]);   /* sth r0,478(r5) */
label_80105698:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read16(cpu, cpu->gpr[5] + (u32)(s32)478);   /* lhz r0,478(r5) */
label_8010569C:;
    cpu->gpr[6] = cpu->gpr[6] + 3u;   /* addi r6,r6,3 */
label_801056A0:;
    cpu->gpr[0] = cpu->gpr[0] & 0x0000FFFEu;   /* rlwinm r0,r0,0,16,30 */
label_801056A4:;
    mem_write16(cpu, cpu->gpr[5] + (u32)(s32)478, (u16)cpu->gpr[0]);   /* sth r0,478(r5) */
label_801056A8:;
    cpu->gpr[5] = cpu->gpr[5] + 480u;   /* addi r5,r5,480 */
label_801056AC:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801055E4u;   /* loop yield: hand the head back */
        goto label_801055E4;
    }   /* 16, 0, 0x801055E4 */
label_801056B0:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[3] + 0x00030000u;   /* addis r3,r3,3 */
label_801056B4:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-24096);   /* lwz r4,-24096(r13) */
label_801056B8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)26544);   /* lwz r0,26544(r3) */
label_801056BC:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)72);   /* lwz r4,72(r4) */
label_801056C0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_801056C4:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80105874;   /* 4, 1, 0x80105874 */
label_801056C8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-23808);   /* lwz r3,-23808(r13) */
label_801056CC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)24);   /* lwz r0,24(r3) */
label_801056D0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_801056D4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80105874;   /* 12, 2, 0x80105874 */
label_801056D8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)88);   /* lwz r0,88(r3) */
label_801056DC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_801056E0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80105780;   /* 4, 2, 0x80105780 */
label_801056E4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4772);   /* lwz r0,4772(r4) */
label_801056E8:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 4) & 0x00000001u;   /* rlwinm. r0, r0, 4, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_801056EC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80105874;   /* 12, 2, 0x80105874 */
label_801056F0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)2016);   /* lwz r0,2016(r4) */
label_801056F4:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000100u;   /* rlwinm r0,r0,0,23,23 */
label_801056F8:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(256u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0100 */
label_801056FC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8010570C;   /* 4, 2, 0x8010570C */
label_80105700:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_80105704:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80105708:;
    cpu->lr = 0x8010570Cu;   /* continuation of the call at 80105708 */
    return 0x800F72F4u;
label_8010570C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25240);   /* lwz r3,-25240(r13) */
label_80105710:;
    cpu->lr = 0x80105714u;   /* continuation of the call at 80105710 */
    return 0x8036554Cu;
label_80105780:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_80105784:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80105818;   /* 4, 2, 0x80105818 */
label_80105788:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)2016);   /* lwz r0,2016(r4) */
label_8010578C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000100u;   /* rlwinm r0,r0,0,23,23 */
label_80105790:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(256u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0100 */
label_80105794:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_801057A4;   /* 4, 2, 0x801057A4 */
label_80105798:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_8010579C:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_801057A0:;
    cpu->lr = 0x801057A4u;   /* continuation of the call at 801057A0 */
    return 0x800F72F4u;
label_801057A4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25240);   /* lwz r3,-25240(r13) */
label_801057A8:;
    cpu->lr = 0x801057ACu;   /* continuation of the call at 801057A8 */
    return 0x8036554Cu;
label_80105818:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 3 */
label_8010581C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80105874;   /* 4, 2, 0x80105874 */
label_80105820:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25240);   /* lwz r3,-25240(r13) */
label_80105824:;
    cpu->lr = 0x80105828u;   /* continuation of the call at 80105824 */
    return 0x8036554Cu;
label_80105874:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[31] + 0x00030000u;   /* addis r29,r31,3 */
label_80105878:;
    cpu->gpr[28] = 0u;   /* li r28,0 */
label_8010587C:;
    cpu->gpr[30] = 1u;   /* li r30,1 */
label_80105880:;
    cpu->gpr[31] = 0u;   /* li r31,0 */
label_80105884:;
    cpu->gpr[29] = cpu->gpr[29] + 26552u;   /* addi r29,r29,26552 */
label_80105888:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read16(cpu, cpu->gpr[29] + (u32)(s32)118);   /* lhz r3,118(r29) */
label_8010588C:;
    cpu->gpr[0] = cpu->gpr[3] & 0x00000002u;   /* rlwinm r0,r3,0,30,30 */
label_80105890:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_80105894:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_801058C8;   /* 4, 2, 0x801058C8 */
label_80105898:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] & 0x00000001u;   /* rlwinm r0,r3,0,31,31 */
label_8010589C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_801058A0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_801058C8;   /* 12, 2, 0x801058C8 */
label_801058A4:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25344);   /* lwz r3,-25344(r13) */
label_801058A8:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_801058AC:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_801058B0:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_801058B4:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)208, cpu->gpr[30]);   /* stw r30,208(r3) */
label_801058B8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25344);   /* lwz r3,-25344(r13) */
label_801058BC:;
    cpu->lr = 0x801058C0u;   /* continuation of the call at 801058BC */
    return 0x80239DACu;
label_801058C8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[28] = cpu->gpr[28] + 1u;   /* addi r28,r28,1 */
label_801058CC:;
    cpu->gpr[29] = cpu->gpr[29] + 120u;   /* addi r29,r29,120 */
label_801058D0:;
    { u32 val_a = (u32)(cpu->gpr[28]); u32 val_b = (u32)(72u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r28, 0x0048 */
label_801058D4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80105888u;   /* loop yield: hand the head back */
        goto label_80105888;
    }   /* 12, 0, 0x80105888 */
label_801058D8:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_801058DC:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_801058E0:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_801058E4:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_801058E8:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r28,16(r1) */
label_801058EC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_801058F0:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_801058F4:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8010570C(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25240);   /* lwz r3,-25240(r13) */
    cpu->lr = 0x80105714u;
    return 0x8036554Cu;
}

u32 tls_native_fn_80105714(CPUState* cpu) {
    goto label_80105714;   /* the region is a graph: enter at the row's pc */
label_80105714:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[3];   /* or r29, r3, r3 */
label_80105718:;
    cpu->gpr[30] = cpu->gpr[31] + 0x00040000u;   /* addis r30,r31,4 */
label_8010571C:;
    goto label_8010574C;   /* b 0x8010574C */
label_80105720:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)3860);   /* lwz r0,3860(r29) */
label_80105724:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80105728:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80105738;   /* 4, 2, 0x80105738 */
label_8010572C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)-30208);   /* lwz r0,-30208(r30) */
label_80105730:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80105734:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80105748;   /* 12, 2, 0x80105748 */
label_80105738:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_8010573C:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_80105740:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80105744:;
    cpu->lr = 0x80105748u;   /* continuation of the call at 80105744 */
    return 0x800F72F4u;
label_80105748:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)5292);   /* lwz r29,5292(r29) */
label_8010574C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_80105750:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80105720u;   /* loop yield: hand the head back */
        goto label_80105720;
    }   /* 4, 2, 0x80105720 */
label_80105754:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25272);   /* lwz r3,-25272(r13) */
label_80105758:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r29,72(r3) */
label_8010575C:;
    goto label_80105774;   /* b 0x80105774 */
label_80105760:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_80105764:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_80105768:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8010576C:;
    cpu->lr = 0x80105770u;   /* continuation of the call at 8010576C */
    return 0x800F72F4u;
label_80105774:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_80105778:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80105760u;   /* loop yield: hand the head back */
        goto label_80105760;
    }   /* 4, 2, 0x80105760 */
label_8010577C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80105874;   /* b 0x80105874 */
label_80105874:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[31] + 0x00030000u;   /* addis r29,r31,3 */
label_80105878:;
    cpu->gpr[28] = 0u;   /* li r28,0 */
label_8010587C:;
    cpu->gpr[30] = 1u;   /* li r30,1 */
label_80105880:;
    cpu->gpr[31] = 0u;   /* li r31,0 */
label_80105884:;
    cpu->gpr[29] = cpu->gpr[29] + 26552u;   /* addi r29,r29,26552 */
label_80105888:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read16(cpu, cpu->gpr[29] + (u32)(s32)118);   /* lhz r3,118(r29) */
label_8010588C:;
    cpu->gpr[0] = cpu->gpr[3] & 0x00000002u;   /* rlwinm r0,r3,0,30,30 */
label_80105890:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_80105894:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_801058C8;   /* 4, 2, 0x801058C8 */
label_80105898:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] & 0x00000001u;   /* rlwinm r0,r3,0,31,31 */
label_8010589C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_801058A0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_801058C8;   /* 12, 2, 0x801058C8 */
label_801058A4:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25344);   /* lwz r3,-25344(r13) */
label_801058A8:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_801058AC:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_801058B0:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_801058B4:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)208, cpu->gpr[30]);   /* stw r30,208(r3) */
label_801058B8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25344);   /* lwz r3,-25344(r13) */
label_801058BC:;
    cpu->lr = 0x801058C0u;   /* continuation of the call at 801058BC */
    return 0x80239DACu;
label_801058C8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[28] = cpu->gpr[28] + 1u;   /* addi r28,r28,1 */
label_801058CC:;
    cpu->gpr[29] = cpu->gpr[29] + 120u;   /* addi r29,r29,120 */
label_801058D0:;
    { u32 val_a = (u32)(cpu->gpr[28]); u32 val_b = (u32)(72u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r28, 0x0048 */
label_801058D4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80105888u;   /* loop yield: hand the head back */
        goto label_80105888;
    }   /* 12, 0, 0x80105888 */
label_801058D8:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_801058DC:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_801058E0:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_801058E4:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_801058E8:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r28,16(r1) */
label_801058EC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_801058F0:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_801058F4:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80105748(CPUState* cpu) {
    goto label_80105748;   /* the region is a graph: enter at the row's pc */
label_80105720:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)3860);   /* lwz r0,3860(r29) */
label_80105724:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80105728:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80105738;   /* 4, 2, 0x80105738 */
label_8010572C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)-30208);   /* lwz r0,-30208(r30) */
label_80105730:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80105734:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80105748;   /* 12, 2, 0x80105748 */
label_80105738:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_8010573C:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_80105740:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80105744:;
    cpu->lr = 0x80105748u;   /* continuation of the call at 80105744 */
    return 0x800F72F4u;
label_80105748:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)5292);   /* lwz r29,5292(r29) */
label_8010574C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_80105750:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80105720u;   /* loop yield: hand the head back */
        goto label_80105720;
    }   /* 4, 2, 0x80105720 */
label_80105754:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25272);   /* lwz r3,-25272(r13) */
label_80105758:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r29,72(r3) */
label_8010575C:;
    goto label_80105774;   /* b 0x80105774 */
label_80105760:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_80105764:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_80105768:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8010576C:;
    cpu->lr = 0x80105770u;   /* continuation of the call at 8010576C */
    return 0x800F72F4u;
label_80105774:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_80105778:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80105760u;   /* loop yield: hand the head back */
        goto label_80105760;
    }   /* 4, 2, 0x80105760 */
label_8010577C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80105874;   /* b 0x80105874 */
label_80105874:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[31] + 0x00030000u;   /* addis r29,r31,3 */
label_80105878:;
    cpu->gpr[28] = 0u;   /* li r28,0 */
label_8010587C:;
    cpu->gpr[30] = 1u;   /* li r30,1 */
label_80105880:;
    cpu->gpr[31] = 0u;   /* li r31,0 */
label_80105884:;
    cpu->gpr[29] = cpu->gpr[29] + 26552u;   /* addi r29,r29,26552 */
label_80105888:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read16(cpu, cpu->gpr[29] + (u32)(s32)118);   /* lhz r3,118(r29) */
label_8010588C:;
    cpu->gpr[0] = cpu->gpr[3] & 0x00000002u;   /* rlwinm r0,r3,0,30,30 */
label_80105890:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_80105894:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_801058C8;   /* 4, 2, 0x801058C8 */
label_80105898:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] & 0x00000001u;   /* rlwinm r0,r3,0,31,31 */
label_8010589C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_801058A0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_801058C8;   /* 12, 2, 0x801058C8 */
label_801058A4:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25344);   /* lwz r3,-25344(r13) */
label_801058A8:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_801058AC:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_801058B0:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_801058B4:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)208, cpu->gpr[30]);   /* stw r30,208(r3) */
label_801058B8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25344);   /* lwz r3,-25344(r13) */
label_801058BC:;
    cpu->lr = 0x801058C0u;   /* continuation of the call at 801058BC */
    return 0x80239DACu;
label_801058C8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[28] = cpu->gpr[28] + 1u;   /* addi r28,r28,1 */
label_801058CC:;
    cpu->gpr[29] = cpu->gpr[29] + 120u;   /* addi r29,r29,120 */
label_801058D0:;
    { u32 val_a = (u32)(cpu->gpr[28]); u32 val_b = (u32)(72u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r28, 0x0048 */
label_801058D4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80105888u;   /* loop yield: hand the head back */
        goto label_80105888;
    }   /* 12, 0, 0x80105888 */
label_801058D8:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_801058DC:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_801058E0:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_801058E4:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_801058E8:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r28,16(r1) */
label_801058EC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_801058F0:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_801058F4:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80105770(CPUState* cpu) {
    goto label_80105770;   /* the region is a graph: enter at the row's pc */
label_80105760:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_80105764:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_80105768:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8010576C:;
    cpu->lr = 0x80105770u;   /* continuation of the call at 8010576C */
    return 0x800F72F4u;
label_80105770:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)5292);   /* lwz r29,5292(r29) */
label_80105774:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_80105778:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80105760u;   /* loop yield: hand the head back */
        goto label_80105760;
    }   /* 4, 2, 0x80105760 */
label_8010577C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80105874;   /* b 0x80105874 */
label_80105874:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[31] + 0x00030000u;   /* addis r29,r31,3 */
label_80105878:;
    cpu->gpr[28] = 0u;   /* li r28,0 */
label_8010587C:;
    cpu->gpr[30] = 1u;   /* li r30,1 */
label_80105880:;
    cpu->gpr[31] = 0u;   /* li r31,0 */
label_80105884:;
    cpu->gpr[29] = cpu->gpr[29] + 26552u;   /* addi r29,r29,26552 */
label_80105888:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read16(cpu, cpu->gpr[29] + (u32)(s32)118);   /* lhz r3,118(r29) */
label_8010588C:;
    cpu->gpr[0] = cpu->gpr[3] & 0x00000002u;   /* rlwinm r0,r3,0,30,30 */
label_80105890:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_80105894:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_801058C8;   /* 4, 2, 0x801058C8 */
label_80105898:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] & 0x00000001u;   /* rlwinm r0,r3,0,31,31 */
label_8010589C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_801058A0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_801058C8;   /* 12, 2, 0x801058C8 */
label_801058A4:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25344);   /* lwz r3,-25344(r13) */
label_801058A8:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_801058AC:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_801058B0:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_801058B4:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)208, cpu->gpr[30]);   /* stw r30,208(r3) */
label_801058B8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25344);   /* lwz r3,-25344(r13) */
label_801058BC:;
    cpu->lr = 0x801058C0u;   /* continuation of the call at 801058BC */
    return 0x80239DACu;
label_801058C8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[28] = cpu->gpr[28] + 1u;   /* addi r28,r28,1 */
label_801058CC:;
    cpu->gpr[29] = cpu->gpr[29] + 120u;   /* addi r29,r29,120 */
label_801058D0:;
    { u32 val_a = (u32)(cpu->gpr[28]); u32 val_b = (u32)(72u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r28, 0x0048 */
label_801058D4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80105888u;   /* loop yield: hand the head back */
        goto label_80105888;
    }   /* 12, 0, 0x80105888 */
label_801058D8:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_801058DC:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_801058E0:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_801058E4:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_801058E8:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r28,16(r1) */
label_801058EC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_801058F0:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_801058F4:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_801057A4(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25240);   /* lwz r3,-25240(r13) */
    cpu->lr = 0x801057ACu;
    return 0x8036554Cu;
}

u32 tls_native_fn_801057AC(CPUState* cpu) {
    goto label_801057AC;   /* the region is a graph: enter at the row's pc */
label_801057AC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[3];   /* or r29, r3, r3 */
label_801057B0:;
    cpu->gpr[30] = cpu->gpr[31] + 0x00040000u;   /* addis r30,r31,4 */
label_801057B4:;
    goto label_801057E4;   /* b 0x801057E4 */
label_801057B8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)3860);   /* lwz r0,3860(r29) */
label_801057BC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_801057C0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_801057D0;   /* 4, 2, 0x801057D0 */
label_801057C4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)-30208);   /* lwz r0,-30208(r30) */
label_801057C8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_801057CC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_801057E0;   /* 12, 2, 0x801057E0 */
label_801057D0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_801057D4:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_801057D8:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_801057DC:;
    cpu->lr = 0x801057E0u;   /* continuation of the call at 801057DC */
    return 0x800F72F4u;
label_801057E0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)5292);   /* lwz r29,5292(r29) */
label_801057E4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_801057E8:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801057B8u;   /* loop yield: hand the head back */
        goto label_801057B8;
    }   /* 4, 2, 0x801057B8 */
label_801057EC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25272);   /* lwz r3,-25272(r13) */
label_801057F0:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r29,72(r3) */
label_801057F4:;
    goto label_8010580C;   /* b 0x8010580C */
label_801057F8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_801057FC:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_80105800:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80105804:;
    cpu->lr = 0x80105808u;   /* continuation of the call at 80105804 */
    return 0x800F72F4u;
label_8010580C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_80105810:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801057F8u;   /* loop yield: hand the head back */
        goto label_801057F8;
    }   /* 4, 2, 0x801057F8 */
label_80105814:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80105874;   /* b 0x80105874 */
label_80105874:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[31] + 0x00030000u;   /* addis r29,r31,3 */
label_80105878:;
    cpu->gpr[28] = 0u;   /* li r28,0 */
label_8010587C:;
    cpu->gpr[30] = 1u;   /* li r30,1 */
label_80105880:;
    cpu->gpr[31] = 0u;   /* li r31,0 */
label_80105884:;
    cpu->gpr[29] = cpu->gpr[29] + 26552u;   /* addi r29,r29,26552 */
label_80105888:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read16(cpu, cpu->gpr[29] + (u32)(s32)118);   /* lhz r3,118(r29) */
label_8010588C:;
    cpu->gpr[0] = cpu->gpr[3] & 0x00000002u;   /* rlwinm r0,r3,0,30,30 */
label_80105890:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_80105894:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_801058C8;   /* 4, 2, 0x801058C8 */
label_80105898:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] & 0x00000001u;   /* rlwinm r0,r3,0,31,31 */
label_8010589C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_801058A0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_801058C8;   /* 12, 2, 0x801058C8 */
label_801058A4:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25344);   /* lwz r3,-25344(r13) */
label_801058A8:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_801058AC:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_801058B0:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_801058B4:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)208, cpu->gpr[30]);   /* stw r30,208(r3) */
label_801058B8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25344);   /* lwz r3,-25344(r13) */
label_801058BC:;
    cpu->lr = 0x801058C0u;   /* continuation of the call at 801058BC */
    return 0x80239DACu;
label_801058C8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[28] = cpu->gpr[28] + 1u;   /* addi r28,r28,1 */
label_801058CC:;
    cpu->gpr[29] = cpu->gpr[29] + 120u;   /* addi r29,r29,120 */
label_801058D0:;
    { u32 val_a = (u32)(cpu->gpr[28]); u32 val_b = (u32)(72u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r28, 0x0048 */
label_801058D4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80105888u;   /* loop yield: hand the head back */
        goto label_80105888;
    }   /* 12, 0, 0x80105888 */
label_801058D8:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_801058DC:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_801058E0:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_801058E4:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_801058E8:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r28,16(r1) */
label_801058EC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_801058F0:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_801058F4:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_801057E0(CPUState* cpu) {
    goto label_801057E0;   /* the region is a graph: enter at the row's pc */
label_801057B8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)3860);   /* lwz r0,3860(r29) */
label_801057BC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_801057C0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_801057D0;   /* 4, 2, 0x801057D0 */
label_801057C4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)-30208);   /* lwz r0,-30208(r30) */
label_801057C8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_801057CC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_801057E0;   /* 12, 2, 0x801057E0 */
label_801057D0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_801057D4:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_801057D8:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_801057DC:;
    cpu->lr = 0x801057E0u;   /* continuation of the call at 801057DC */
    return 0x800F72F4u;
label_801057E0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)5292);   /* lwz r29,5292(r29) */
label_801057E4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_801057E8:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801057B8u;   /* loop yield: hand the head back */
        goto label_801057B8;
    }   /* 4, 2, 0x801057B8 */
label_801057EC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25272);   /* lwz r3,-25272(r13) */
label_801057F0:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r29,72(r3) */
label_801057F4:;
    goto label_8010580C;   /* b 0x8010580C */
label_801057F8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_801057FC:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_80105800:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80105804:;
    cpu->lr = 0x80105808u;   /* continuation of the call at 80105804 */
    return 0x800F72F4u;
label_8010580C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_80105810:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801057F8u;   /* loop yield: hand the head back */
        goto label_801057F8;
    }   /* 4, 2, 0x801057F8 */
label_80105814:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80105874;   /* b 0x80105874 */
label_80105874:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[31] + 0x00030000u;   /* addis r29,r31,3 */
label_80105878:;
    cpu->gpr[28] = 0u;   /* li r28,0 */
label_8010587C:;
    cpu->gpr[30] = 1u;   /* li r30,1 */
label_80105880:;
    cpu->gpr[31] = 0u;   /* li r31,0 */
label_80105884:;
    cpu->gpr[29] = cpu->gpr[29] + 26552u;   /* addi r29,r29,26552 */
label_80105888:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read16(cpu, cpu->gpr[29] + (u32)(s32)118);   /* lhz r3,118(r29) */
label_8010588C:;
    cpu->gpr[0] = cpu->gpr[3] & 0x00000002u;   /* rlwinm r0,r3,0,30,30 */
label_80105890:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_80105894:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_801058C8;   /* 4, 2, 0x801058C8 */
label_80105898:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] & 0x00000001u;   /* rlwinm r0,r3,0,31,31 */
label_8010589C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_801058A0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_801058C8;   /* 12, 2, 0x801058C8 */
label_801058A4:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25344);   /* lwz r3,-25344(r13) */
label_801058A8:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_801058AC:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_801058B0:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_801058B4:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)208, cpu->gpr[30]);   /* stw r30,208(r3) */
label_801058B8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25344);   /* lwz r3,-25344(r13) */
label_801058BC:;
    cpu->lr = 0x801058C0u;   /* continuation of the call at 801058BC */
    return 0x80239DACu;
label_801058C8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[28] = cpu->gpr[28] + 1u;   /* addi r28,r28,1 */
label_801058CC:;
    cpu->gpr[29] = cpu->gpr[29] + 120u;   /* addi r29,r29,120 */
label_801058D0:;
    { u32 val_a = (u32)(cpu->gpr[28]); u32 val_b = (u32)(72u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r28, 0x0048 */
label_801058D4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80105888u;   /* loop yield: hand the head back */
        goto label_80105888;
    }   /* 12, 0, 0x80105888 */
label_801058D8:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_801058DC:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_801058E0:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_801058E4:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_801058E8:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r28,16(r1) */
label_801058EC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_801058F0:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_801058F4:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80105808(CPUState* cpu) {
    goto label_80105808;   /* the region is a graph: enter at the row's pc */
label_801057F8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_801057FC:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_80105800:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80105804:;
    cpu->lr = 0x80105808u;   /* continuation of the call at 80105804 */
    return 0x800F72F4u;
label_80105808:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)5292);   /* lwz r29,5292(r29) */
label_8010580C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_80105810:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x801057F8u;   /* loop yield: hand the head back */
        goto label_801057F8;
    }   /* 4, 2, 0x801057F8 */
label_80105814:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80105874;   /* b 0x80105874 */
label_80105874:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[31] + 0x00030000u;   /* addis r29,r31,3 */
label_80105878:;
    cpu->gpr[28] = 0u;   /* li r28,0 */
label_8010587C:;
    cpu->gpr[30] = 1u;   /* li r30,1 */
label_80105880:;
    cpu->gpr[31] = 0u;   /* li r31,0 */
label_80105884:;
    cpu->gpr[29] = cpu->gpr[29] + 26552u;   /* addi r29,r29,26552 */
label_80105888:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read16(cpu, cpu->gpr[29] + (u32)(s32)118);   /* lhz r3,118(r29) */
label_8010588C:;
    cpu->gpr[0] = cpu->gpr[3] & 0x00000002u;   /* rlwinm r0,r3,0,30,30 */
label_80105890:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_80105894:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_801058C8;   /* 4, 2, 0x801058C8 */
label_80105898:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] & 0x00000001u;   /* rlwinm r0,r3,0,31,31 */
label_8010589C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_801058A0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_801058C8;   /* 12, 2, 0x801058C8 */
label_801058A4:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25344);   /* lwz r3,-25344(r13) */
label_801058A8:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_801058AC:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_801058B0:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_801058B4:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)208, cpu->gpr[30]);   /* stw r30,208(r3) */
label_801058B8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25344);   /* lwz r3,-25344(r13) */
label_801058BC:;
    cpu->lr = 0x801058C0u;   /* continuation of the call at 801058BC */
    return 0x80239DACu;
label_801058C8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[28] = cpu->gpr[28] + 1u;   /* addi r28,r28,1 */
label_801058CC:;
    cpu->gpr[29] = cpu->gpr[29] + 120u;   /* addi r29,r29,120 */
label_801058D0:;
    { u32 val_a = (u32)(cpu->gpr[28]); u32 val_b = (u32)(72u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r28, 0x0048 */
label_801058D4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80105888u;   /* loop yield: hand the head back */
        goto label_80105888;
    }   /* 12, 0, 0x80105888 */
label_801058D8:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_801058DC:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_801058E0:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_801058E4:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_801058E8:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r28,16(r1) */
label_801058EC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_801058F0:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_801058F4:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80105828(CPUState* cpu) {
    goto label_80105828;   /* the region is a graph: enter at the row's pc */
label_80105828:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[3];   /* or r29, r3, r3 */
label_8010582C:;
    goto label_80105844;   /* b 0x80105844 */
label_80105830:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_80105834:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_80105838:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8010583C:;
    cpu->lr = 0x80105840u;   /* continuation of the call at 8010583C */
    return 0x800F72F4u;
label_80105844:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_80105848:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80105830u;   /* loop yield: hand the head back */
        goto label_80105830;
    }   /* 4, 2, 0x80105830 */
label_8010584C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25272);   /* lwz r3,-25272(r13) */
label_80105850:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r29,72(r3) */
label_80105854:;
    goto label_8010586C;   /* b 0x8010586C */
label_80105858:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_8010585C:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_80105860:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80105864:;
    cpu->lr = 0x80105868u;   /* continuation of the call at 80105864 */
    return 0x800F72F4u;
label_8010586C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_80105870:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80105858u;   /* loop yield: hand the head back */
        goto label_80105858;
    }   /* 4, 2, 0x80105858 */
label_80105874:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[31] + 0x00030000u;   /* addis r29,r31,3 */
label_80105878:;
    cpu->gpr[28] = 0u;   /* li r28,0 */
label_8010587C:;
    cpu->gpr[30] = 1u;   /* li r30,1 */
label_80105880:;
    cpu->gpr[31] = 0u;   /* li r31,0 */
label_80105884:;
    cpu->gpr[29] = cpu->gpr[29] + 26552u;   /* addi r29,r29,26552 */
label_80105888:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read16(cpu, cpu->gpr[29] + (u32)(s32)118);   /* lhz r3,118(r29) */
label_8010588C:;
    cpu->gpr[0] = cpu->gpr[3] & 0x00000002u;   /* rlwinm r0,r3,0,30,30 */
label_80105890:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_80105894:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_801058C8;   /* 4, 2, 0x801058C8 */
label_80105898:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] & 0x00000001u;   /* rlwinm r0,r3,0,31,31 */
label_8010589C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_801058A0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_801058C8;   /* 12, 2, 0x801058C8 */
label_801058A4:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25344);   /* lwz r3,-25344(r13) */
label_801058A8:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_801058AC:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_801058B0:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_801058B4:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)208, cpu->gpr[30]);   /* stw r30,208(r3) */
label_801058B8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25344);   /* lwz r3,-25344(r13) */
label_801058BC:;
    cpu->lr = 0x801058C0u;   /* continuation of the call at 801058BC */
    return 0x80239DACu;
label_801058C8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[28] = cpu->gpr[28] + 1u;   /* addi r28,r28,1 */
label_801058CC:;
    cpu->gpr[29] = cpu->gpr[29] + 120u;   /* addi r29,r29,120 */
label_801058D0:;
    { u32 val_a = (u32)(cpu->gpr[28]); u32 val_b = (u32)(72u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r28, 0x0048 */
label_801058D4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80105888u;   /* loop yield: hand the head back */
        goto label_80105888;
    }   /* 12, 0, 0x80105888 */
label_801058D8:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_801058DC:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_801058E0:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_801058E4:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_801058E8:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r28,16(r1) */
label_801058EC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_801058F0:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_801058F4:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80105840(CPUState* cpu) {
    goto label_80105840;   /* the region is a graph: enter at the row's pc */
label_80105830:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_80105834:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_80105838:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8010583C:;
    cpu->lr = 0x80105840u;   /* continuation of the call at 8010583C */
    return 0x800F72F4u;
label_80105840:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)5292);   /* lwz r29,5292(r29) */
label_80105844:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_80105848:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80105830u;   /* loop yield: hand the head back */
        goto label_80105830;
    }   /* 4, 2, 0x80105830 */
label_8010584C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25272);   /* lwz r3,-25272(r13) */
label_80105850:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r29,72(r3) */
label_80105854:;
    goto label_8010586C;   /* b 0x8010586C */
label_80105858:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_8010585C:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_80105860:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80105864:;
    cpu->lr = 0x80105868u;   /* continuation of the call at 80105864 */
    return 0x800F72F4u;
label_8010586C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_80105870:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80105858u;   /* loop yield: hand the head back */
        goto label_80105858;
    }   /* 4, 2, 0x80105858 */
label_80105874:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[31] + 0x00030000u;   /* addis r29,r31,3 */
label_80105878:;
    cpu->gpr[28] = 0u;   /* li r28,0 */
label_8010587C:;
    cpu->gpr[30] = 1u;   /* li r30,1 */
label_80105880:;
    cpu->gpr[31] = 0u;   /* li r31,0 */
label_80105884:;
    cpu->gpr[29] = cpu->gpr[29] + 26552u;   /* addi r29,r29,26552 */
label_80105888:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read16(cpu, cpu->gpr[29] + (u32)(s32)118);   /* lhz r3,118(r29) */
label_8010588C:;
    cpu->gpr[0] = cpu->gpr[3] & 0x00000002u;   /* rlwinm r0,r3,0,30,30 */
label_80105890:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_80105894:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_801058C8;   /* 4, 2, 0x801058C8 */
label_80105898:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] & 0x00000001u;   /* rlwinm r0,r3,0,31,31 */
label_8010589C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_801058A0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_801058C8;   /* 12, 2, 0x801058C8 */
label_801058A4:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25344);   /* lwz r3,-25344(r13) */
label_801058A8:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_801058AC:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_801058B0:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_801058B4:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)208, cpu->gpr[30]);   /* stw r30,208(r3) */
label_801058B8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25344);   /* lwz r3,-25344(r13) */
label_801058BC:;
    cpu->lr = 0x801058C0u;   /* continuation of the call at 801058BC */
    return 0x80239DACu;
label_801058C8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[28] = cpu->gpr[28] + 1u;   /* addi r28,r28,1 */
label_801058CC:;
    cpu->gpr[29] = cpu->gpr[29] + 120u;   /* addi r29,r29,120 */
label_801058D0:;
    { u32 val_a = (u32)(cpu->gpr[28]); u32 val_b = (u32)(72u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r28, 0x0048 */
label_801058D4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80105888u;   /* loop yield: hand the head back */
        goto label_80105888;
    }   /* 12, 0, 0x80105888 */
label_801058D8:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_801058DC:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_801058E0:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_801058E4:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_801058E8:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r28,16(r1) */
label_801058EC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_801058F0:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_801058F4:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80105868(CPUState* cpu) {
    goto label_80105868;   /* the region is a graph: enter at the row's pc */
label_80105858:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_8010585C:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_80105860:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80105864:;
    cpu->lr = 0x80105868u;   /* continuation of the call at 80105864 */
    return 0x800F72F4u;
label_80105868:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)5292);   /* lwz r29,5292(r29) */
label_8010586C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_80105870:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80105858u;   /* loop yield: hand the head back */
        goto label_80105858;
    }   /* 4, 2, 0x80105858 */
label_80105874:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[31] + 0x00030000u;   /* addis r29,r31,3 */
label_80105878:;
    cpu->gpr[28] = 0u;   /* li r28,0 */
label_8010587C:;
    cpu->gpr[30] = 1u;   /* li r30,1 */
label_80105880:;
    cpu->gpr[31] = 0u;   /* li r31,0 */
label_80105884:;
    cpu->gpr[29] = cpu->gpr[29] + 26552u;   /* addi r29,r29,26552 */
label_80105888:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read16(cpu, cpu->gpr[29] + (u32)(s32)118);   /* lhz r3,118(r29) */
label_8010588C:;
    cpu->gpr[0] = cpu->gpr[3] & 0x00000002u;   /* rlwinm r0,r3,0,30,30 */
label_80105890:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_80105894:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_801058C8;   /* 4, 2, 0x801058C8 */
label_80105898:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] & 0x00000001u;   /* rlwinm r0,r3,0,31,31 */
label_8010589C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_801058A0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_801058C8;   /* 12, 2, 0x801058C8 */
label_801058A4:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25344);   /* lwz r3,-25344(r13) */
label_801058A8:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_801058AC:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_801058B0:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_801058B4:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)208, cpu->gpr[30]);   /* stw r30,208(r3) */
label_801058B8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25344);   /* lwz r3,-25344(r13) */
label_801058BC:;
    cpu->lr = 0x801058C0u;   /* continuation of the call at 801058BC */
    return 0x80239DACu;
label_801058C8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[28] = cpu->gpr[28] + 1u;   /* addi r28,r28,1 */
label_801058CC:;
    cpu->gpr[29] = cpu->gpr[29] + 120u;   /* addi r29,r29,120 */
label_801058D0:;
    { u32 val_a = (u32)(cpu->gpr[28]); u32 val_b = (u32)(72u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r28, 0x0048 */
label_801058D4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80105888u;   /* loop yield: hand the head back */
        goto label_80105888;
    }   /* 12, 0, 0x80105888 */
label_801058D8:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_801058DC:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_801058E0:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_801058E4:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_801058E8:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r28,16(r1) */
label_801058EC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_801058F0:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_801058F4:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_801058C0(CPUState* cpu) {
    goto label_801058C0;   /* the region is a graph: enter at the row's pc */
label_80105888:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read16(cpu, cpu->gpr[29] + (u32)(s32)118);   /* lhz r3,118(r29) */
label_8010588C:;
    cpu->gpr[0] = cpu->gpr[3] & 0x00000002u;   /* rlwinm r0,r3,0,30,30 */
label_80105890:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_80105894:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_801058C8;   /* 4, 2, 0x801058C8 */
label_80105898:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] & 0x00000001u;   /* rlwinm r0,r3,0,31,31 */
label_8010589C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_801058A0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_801058C8;   /* 12, 2, 0x801058C8 */
label_801058A4:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25344);   /* lwz r3,-25344(r13) */
label_801058A8:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_801058AC:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_801058B0:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_801058B4:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)208, cpu->gpr[30]);   /* stw r30,208(r3) */
label_801058B8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25344);   /* lwz r3,-25344(r13) */
label_801058BC:;
    cpu->lr = 0x801058C0u;   /* continuation of the call at 801058BC */
    return 0x80239DACu;
label_801058C0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25344);   /* lwz r3,-25344(r13) */
label_801058C4:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)208, cpu->gpr[31]);   /* stw r31,208(r3) */
label_801058C8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[28] = cpu->gpr[28] + 1u;   /* addi r28,r28,1 */
label_801058CC:;
    cpu->gpr[29] = cpu->gpr[29] + 120u;   /* addi r29,r29,120 */
label_801058D0:;
    { u32 val_a = (u32)(cpu->gpr[28]); u32 val_b = (u32)(72u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r28, 0x0048 */
label_801058D4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80105888u;   /* loop yield: hand the head back */
        goto label_80105888;
    }   /* 12, 0, 0x80105888 */
label_801058D8:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_801058DC:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_801058E0:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_801058E4:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_801058E8:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r28,16(r1) */
label_801058EC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_801058F0:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_801058F4:;
    return cpu->lr;   /* blr */
}
