/* Port of fn_804716B8 (0x804716B8, recomp/native/804716B8_fn_804716B8.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x804716B8  tls_native_fn_804716B8  pc  none  yield:0x804707D4,yield:0x804708AC,yield:0x80470A54,yield:0x80470C20,yield:0x80470CC0,yield:0x80470FA4,yield:0x80471078,yield:0x804711B0,yield:0x8047123C,yield:0x80471B64,yield:0x80471C00,yield:0x80471DF4,yield:0x80471EF0   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_804716B8(CPUState* cpu) {
    goto label_804716B8;   /* the region is a graph: enter at the row's pc */
label_804716B8:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
label_804716BC:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_804716C0:;
    cpu->gpr[6] = 0x6D740000u;   /* lis r6,28020 */
label_804716C4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
label_804716C8:;
    cpu->gpr[6] = cpu->gpr[6] + 29304u;   /* addi r6,r6,29304 */
label_804716CC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r0,0(r4) */
label_804716D0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
label_804716D4:;
    cpu->gpr[31] = cpu->gpr[5];   /* or r31, r5, r5 */
label_804716D8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r6 */
label_804716DC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[30]);   /* stw r30,8(r1) */
label_804716E0:;
    cpu->gpr[30] = cpu->gpr[4];   /* or r30, r4, r4 */
label_804716E4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471984;   /* 12, 2, 0x80471984 */
label_804716E8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x80000000u) == 0u) goto label_804717CC;   /* 4, 0, 0x804717CC */
label_804716EC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[8] = 0x6C690000u;   /* lis r8,27753 */
label_804716F0:;
    cpu->gpr[6] = cpu->gpr[8] + 29793u;   /* addi r6,r8,29793 */
label_804716F4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r6 */
label_804716F8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471CAC;   /* 12, 2, 0x80471CAC */
label_804716FC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80471760;   /* 4, 0, 0x80471760 */
label_80471700:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 0x63610000u;   /* lis r6,25441 */
label_80471704:;
    cpu->gpr[6] = cpu->gpr[6] + 28018u;   /* addi r6,r6,28018 */
label_80471708:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r6 */
label_8047170C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471BBC;   /* 12, 2, 0x80471BBC */
label_80471710:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80471738;   /* 4, 0, 0x80471738 */
label_80471714:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 0x616E0000u;   /* lis r6,24942 */
label_80471718:;
    cpu->gpr[7] = cpu->gpr[6] + 28014u;   /* addi r7,r6,28014 */
label_8047171C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[7]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r7 */
label_80471720:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471BB4;   /* 12, 2, 0x80471BB4 */
label_80471724:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80471FB0;   /* 4, 0, 0x80471FB0 */
label_80471728:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[6] + 26989u;   /* addi r4,r6,26989 */
label_8047172C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r4 */
label_80471730:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471B24;   /* 12, 2, 0x80471B24 */
label_80471734:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80471FB0;   /* b 0x80471FB0 */
label_80471738:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 0x646C0000u;   /* lis r6,25708 */
label_8047173C:;
    cpu->gpr[6] = cpu->gpr[6] + 29556u;   /* addi r6,r6,29556 */
label_80471740:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r6 */
label_80471744:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471AEC;   /* 12, 2, 0x80471AEC */
label_80471748:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80471FB0;   /* 4, 0, 0x80471FB0 */
label_8047174C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 0x64610000u;   /* lis r6,25697 */
label_80471750:;
    cpu->gpr[6] = cpu->gpr[6] + 29793u;   /* addi r6,r6,29793 */
label_80471754:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r6 */
label_80471758:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471AA4;   /* 12, 2, 0x80471AA4 */
label_8047175C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80471FB0;   /* b 0x80471FB0 */
label_80471760:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 0x6D610000u;   /* lis r6,28001 */
label_80471764:;
    cpu->gpr[6] = cpu->gpr[6] + 29810u;   /* addi r6,r6,29810 */
label_80471768:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r6 */
label_8047176C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471AAC;   /* 12, 2, 0x80471AAC */
label_80471770:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x80000000u) == 0u) goto label_804717A4;   /* 4, 0, 0x804717A4 */
label_80471774:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 0x6C6F0000u;   /* lis r6,27759 */
label_80471778:;
    cpu->gpr[7] = cpu->gpr[6] + 25459u;   /* addi r7,r6,25459 */
label_8047177C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[7]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r7 */
label_80471780:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80471794;   /* 4, 0, 0x80471794 */
label_80471784:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[8] + 29797u;   /* addi r4,r8,29797 */
label_80471788:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r4 */
label_8047178C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471DB4;   /* 12, 2, 0x80471DB4 */
label_80471790:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80471FB0;   /* b 0x80471FB0 */
label_80471794:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[6] + 25461u;   /* addi r6,r6,25461 */
label_80471798:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r6 */
label_8047179C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80471FB0;   /* 4, 0, 0x80471FB0 */
label_804717A0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80471EA8;   /* b 0x80471EA8 */
label_804717A4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 0x6D6F0000u;   /* lis r6,28015 */
label_804717A8:;
    cpu->gpr[6] = cpu->gpr[6] + 25708u;   /* addi r6,r6,25708 */
label_804717AC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r6 */
label_804717B0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_804718A4;   /* 12, 2, 0x804718A4 */
label_804717B4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80471FB0;   /* 4, 0, 0x80471FB0 */
label_804717B8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 0x6D650000u;   /* lis r6,28005 */
label_804717BC:;
    cpu->gpr[6] = cpu->gpr[6] + 29544u;   /* addi r6,r6,29544 */
label_804717C0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r6 */
label_804717C4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8047198C;   /* 12, 2, 0x8047198C */
label_804717C8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80471FB0;   /* b 0x80471FB0 */
label_804717CC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 0x73630000u;   /* lis r6,29539 */
label_804717D0:;
    cpu->gpr[6] = cpu->gpr[6] + 25966u;   /* addi r6,r6,25966 */
label_804717D4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r6 */
label_804717D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471E34;   /* 12, 2, 0x80471E34 */
label_804717DC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80471840;   /* 4, 0, 0x80471840 */
label_804717E0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 0x6F630000u;   /* lis r6,28515 */
label_804717E4:;
    cpu->gpr[7] = cpu->gpr[6] + 25460u;   /* addi r7,r6,25460 */
label_804717E8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[7]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r7 */
label_804717EC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471FAC;   /* 12, 2, 0x80471FAC */
label_804717F0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80471818;   /* 4, 0, 0x80471818 */
label_804717F4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[6] + 25452u;   /* addi r4,r6,25452 */
label_804717F8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r4 */
label_804717FC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471F40;   /* 12, 2, 0x80471F40 */
label_80471800:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80471FB0;   /* 4, 0, 0x80471FB0 */
label_80471804:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0x6E6F0000u;   /* lis r4,28271 */
label_80471808:;
    cpu->gpr[4] = cpu->gpr[4] + 25701u;   /* addi r4,r4,25701 */
label_8047180C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r4 */
label_80471810:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471A04;   /* 12, 2, 0x80471A04 */
label_80471814:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80471FB0;   /* b 0x80471FB0 */
label_80471818:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0x70720000u;   /* lis r4,28786 */
label_8047181C:;
    cpu->gpr[4] = cpu->gpr[4] + 26989u;   /* addi r4,r4,26989 */
label_80471820:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r4 */
label_80471824:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_804719CC;   /* 12, 2, 0x804719CC */
label_80471828:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80471FB0;   /* 4, 0, 0x80471FB0 */
label_8047182C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0x6F6D0000u;   /* lis r4,28525 */
label_80471830:;
    cpu->gpr[4] = cpu->gpr[4] + 25708u;   /* addi r4,r4,25708 */
label_80471834:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r4 */
label_80471838:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471EB0;   /* 12, 2, 0x80471EB0 */
label_8047183C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80471FB0;   /* b 0x80471FB0 */
label_80471840:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0x73750000u;   /* lis r4,29557 */
label_80471844:;
    cpu->gpr[4] = cpu->gpr[4] + 25197u;   /* addi r4,r4,25197 */
label_80471848:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r4 */
label_8047184C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471994;   /* 12, 2, 0x80471994 */
label_80471850:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8047187C;   /* 4, 0, 0x8047187C */
label_80471854:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0x73740000u;   /* lis r4,29556 */
label_80471858:;
    cpu->gpr[4] = cpu->gpr[4] + 29293u;   /* addi r4,r4,29293 */
label_8047185C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r4 */
label_80471860:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_804718AC;   /* 12, 2, 0x804718AC */
label_80471864:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80471FB0;   /* 4, 0, 0x80471FB0 */
label_80471868:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0x73640000u;   /* lis r4,29540 */
label_8047186C:;
    cpu->gpr[4] = cpu->gpr[4] + 29539u;   /* addi r4,r4,29539 */
label_80471870:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r4 */
label_80471874:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8047194C;   /* 12, 2, 0x8047194C */
label_80471878:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80471FB0;   /* b 0x80471FB0 */
label_8047187C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0x746D0000u;   /* lis r4,29805 */
label_80471880:;
    cpu->gpr[4] = cpu->gpr[4] + 24944u;   /* addi r4,r4,24944 */
label_80471884:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r4 */
label_80471888:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471AB4;   /* 12, 2, 0x80471AB4 */
label_8047188C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80471FB0;   /* 4, 0, 0x80471FB0 */
label_80471890:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0x74650000u;   /* lis r4,29797 */
label_80471894:;
    cpu->gpr[4] = cpu->gpr[4] + 30836u;   /* addi r4,r4,30836 */
label_80471898:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r4 */
label_8047189C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471E3C;   /* 12, 2, 0x80471E3C */
label_804718A0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80471FB0;   /* b 0x80471FB0 */
label_804718A4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x804718A8u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x80470CC0u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x80470CC0u, &tls_cyc);   /* in-block call 0x80470CC0 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x804718A8u))
        return 0x804718A8u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_804718A8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80471FB0;   /* b 0x80471FB0 */
label_804718AC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)16);   /* lwz r4,16(r5) */
label_804718B0:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_804718B4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_804718C0;   /* 4, 2, 0x804718C0 */
label_804718B8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_804718BC:;
    goto label_804718DC;   /* b 0x804718DC */
label_804718C0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r6,0(r3) */
label_804718C4:;
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[4];   /* add r0, r6, r4 */
label_804718C8:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000003u;   /* rlwinm. r0,r0,0,30,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_804718CC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_804718D8;   /* 12, 2, 0x804718D8 */
label_804718D0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r0, 4 */
label_804718D4:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
label_804718D8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[4];   /* add r0, r6, r4 */
label_804718DC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)20);   /* lwz r4,20(r5) */
label_804718E0:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)16, cpu->gpr[0]);   /* stw r0,16(r5) */
label_804718E4:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_804718E8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_804718F4;   /* 4, 2, 0x804718F4 */
label_804718EC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_804718F0:;
    goto label_80471910;   /* b 0x80471910 */
label_804718F4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r6,0(r3) */
label_804718F8:;
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[4];   /* add r0, r6, r4 */
label_804718FC:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000003u;   /* rlwinm. r0,r0,0,30,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80471900:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8047190C;   /* 12, 2, 0x8047190C */
label_80471904:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r0, 4 */
label_80471908:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
label_8047190C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[4];   /* add r0, r6, r4 */
label_80471910:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)28);   /* lwz r4,28(r5) */
label_80471914:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r5) */
label_80471918:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_8047191C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80471928;   /* 4, 2, 0x80471928 */
label_80471920:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80471924:;
    goto label_80471944;   /* b 0x80471944 */
label_80471928:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r3,0(r3) */
label_8047192C:;
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[4];   /* add r0, r3, r4 */
label_80471930:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000003u;   /* rlwinm. r0,r0,0,30,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80471934:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471940;   /* 12, 2, 0x80471940 */
label_80471938:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r0, 4 */
label_8047193C:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
label_80471940:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[4];   /* add r0, r3, r4 */
label_80471944:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)28, cpu->gpr[0]);   /* stw r0,28(r5) */
label_80471948:;
    goto label_80471FB0;   /* b 0x80471FB0 */
label_8047194C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)28);   /* lwz r4,28(r5) */
label_80471950:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80471954:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80471960;   /* 4, 2, 0x80471960 */
label_80471958:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8047195C:;
    goto label_8047197C;   /* b 0x8047197C */
label_80471960:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r3,0(r3) */
label_80471964:;
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[4];   /* add r0, r3, r4 */
label_80471968:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000003u;   /* rlwinm. r0,r0,0,30,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8047196C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471978;   /* 12, 2, 0x80471978 */
label_80471970:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r0, 4 */
label_80471974:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
label_80471978:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[4];   /* add r0, r3, r4 */
label_8047197C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)28, cpu->gpr[0]);   /* stw r0,28(r5) */
label_80471980:;
    goto label_80471FB0;   /* b 0x80471FB0 */
label_80471984:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x80471988u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x80470FA4u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x80470FA4u, &tls_cyc);   /* in-block call 0x80470FA4 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80471988u))
        return 0x80471988u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80471988:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80471FB0;   /* b 0x80471FB0 */
label_8047198C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x80471990u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x80471078u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x80471078u, &tls_cyc);   /* in-block call 0x80471078 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80471990u))
        return 0x80471990u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80471990:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80471FB0;   /* b 0x80471FB0 */
label_80471994:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)56);   /* lwz r4,56(r5) */
label_80471998:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_8047199C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_804719A8;   /* 4, 2, 0x804719A8 */
label_804719A0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_804719A4:;
    goto label_804719C4;   /* b 0x804719C4 */
label_804719A8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r3,0(r3) */
label_804719AC:;
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[4];   /* add r0, r3, r4 */
label_804719B0:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000003u;   /* rlwinm. r0,r0,0,30,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_804719B4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_804719C0;   /* 12, 2, 0x804719C0 */
label_804719B8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r0, 4 */
label_804719BC:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
label_804719C0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[4];   /* add r0, r3, r4 */
label_804719C4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)56, cpu->gpr[0]);   /* stw r0,56(r5) */
label_804719C8:;
    goto label_80471FB0;   /* b 0x80471FB0 */
label_804719CC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)24);   /* lwz r4,24(r5) */
label_804719D0:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_804719D4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_804719E0;   /* 4, 2, 0x804719E0 */
label_804719D8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_804719DC:;
    goto label_804719FC;   /* b 0x804719FC */
label_804719E0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r3,0(r3) */
label_804719E4:;
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[4];   /* add r0, r3, r4 */
label_804719E8:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000003u;   /* rlwinm. r0,r0,0,30,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_804719EC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_804719F8;   /* 12, 2, 0x804719F8 */
label_804719F0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r0, 4 */
label_804719F4:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
label_804719F8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[4];   /* add r0, r3, r4 */
label_804719FC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)24, cpu->gpr[0]);   /* stw r0,24(r5) */
label_80471A00:;
    goto label_80471FB0;   /* b 0x80471FB0 */
label_80471A04:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)16);   /* lwz r4,16(r5) */
label_80471A08:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80471A0C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80471A18;   /* 4, 2, 0x80471A18 */
label_80471A10:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80471A14:;
    goto label_80471A34;   /* b 0x80471A34 */
label_80471A18:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r6,0(r3) */
label_80471A1C:;
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[4];   /* add r0, r6, r4 */
label_80471A20:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000003u;   /* rlwinm. r0,r0,0,30,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80471A24:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471A30;   /* 12, 2, 0x80471A30 */
label_80471A28:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r0, 4 */
label_80471A2C:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
label_80471A30:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[4];   /* add r0, r6, r4 */
label_80471A34:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)116);   /* lwz r4,116(r5) */
label_80471A38:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)16, cpu->gpr[0]);   /* stw r0,16(r5) */
label_80471A3C:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80471A40:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80471A4C;   /* 4, 2, 0x80471A4C */
label_80471A44:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80471A48:;
    goto label_80471A68;   /* b 0x80471A68 */
label_80471A4C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r6,0(r3) */
label_80471A50:;
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[4];   /* add r0, r6, r4 */
label_80471A54:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000003u;   /* rlwinm. r0,r0,0,30,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80471A58:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471A64;   /* 12, 2, 0x80471A64 */
label_80471A5C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r0, 4 */
label_80471A60:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
label_80471A64:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[4];   /* add r0, r6, r4 */
label_80471A68:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)120);   /* lwz r4,120(r5) */
label_80471A6C:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)116, cpu->gpr[0]);   /* stw r0,116(r5) */
label_80471A70:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80471A74:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80471A80;   /* 4, 2, 0x80471A80 */
label_80471A78:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80471A7C:;
    goto label_80471A9C;   /* b 0x80471A9C */
label_80471A80:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r3,0(r3) */
label_80471A84:;
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[4];   /* add r0, r3, r4 */
label_80471A88:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000003u;   /* rlwinm. r0,r0,0,30,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80471A8C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471A98;   /* 12, 2, 0x80471A98 */
label_80471A90:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r0, 4 */
label_80471A94:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
label_80471A98:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[4];   /* add r0, r3, r4 */
label_80471A9C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)120, cpu->gpr[0]);   /* stw r0,120(r5) */
label_80471AA0:;
    goto label_80471FB0;   /* b 0x80471FB0 */
label_80471AA4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x80471AA8u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x804711B0u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x804711B0u, &tls_cyc);   /* in-block call 0x804711B0 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80471AA8u))
        return 0x80471AA8u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80471AA8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80471FB0;   /* b 0x80471FB0 */
label_80471AAC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x80471AB0u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8047123Cu;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8047123Cu, &tls_cyc);   /* in-block call 0x8047123C */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80471AB0u))
        return 0x80471AB0u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80471AB0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80471FB0;   /* b 0x80471FB0 */
label_80471AB4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)20);   /* lwz r4,20(r5) */
label_80471AB8:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80471ABC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80471AC8;   /* 4, 2, 0x80471AC8 */
label_80471AC0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80471AC4:;
    goto label_80471AE4;   /* b 0x80471AE4 */
label_80471AC8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r3,0(r3) */
label_80471ACC:;
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[4];   /* add r0, r3, r4 */
label_80471AD0:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000003u;   /* rlwinm. r0,r0,0,30,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80471AD4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471AE0;   /* 12, 2, 0x80471AE0 */
label_80471AD8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r0, 4 */
label_80471ADC:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
label_80471AE0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[4];   /* add r0, r3, r4 */
label_80471AE4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r5) */
label_80471AE8:;
    goto label_80471FB0;   /* b 0x80471FB0 */
label_80471AEC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)20);   /* lwz r4,20(r5) */
label_80471AF0:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80471AF4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80471B00;   /* 4, 2, 0x80471B00 */
label_80471AF8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80471AFC:;
    goto label_80471B1C;   /* b 0x80471B1C */
label_80471B00:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r3,0(r3) */
label_80471B04:;
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[4];   /* add r0, r3, r4 */
label_80471B08:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000003u;   /* rlwinm. r0,r0,0,30,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80471B0C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471B18;   /* 12, 2, 0x80471B18 */
label_80471B10:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r0, 4 */
label_80471B14:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
label_80471B18:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[4];   /* add r0, r3, r4 */
label_80471B1C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r5) */
label_80471B20:;
    goto label_80471FB0;   /* b 0x80471FB0 */
label_80471B24:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)24);   /* lwz r4,24(r5) */
label_80471B28:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80471B2C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80471B38;   /* 4, 2, 0x80471B38 */
label_80471B30:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80471B34:;
    goto label_80471B54;   /* b 0x80471B54 */
label_80471B38:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r6,0(r3) */
label_80471B3C:;
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[4];   /* add r0, r6, r4 */
label_80471B40:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000003u;   /* rlwinm. r0,r0,0,30,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80471B44:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471B50;   /* 12, 2, 0x80471B50 */
label_80471B48:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r0, 4 */
label_80471B4C:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
label_80471B50:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[4];   /* add r0, r6, r4 */
label_80471B54:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)24, cpu->gpr[0]);   /* stw r0,24(r5) */
label_80471B58:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80471B5C:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_80471B60:;
    goto label_80471BA4;   /* b 0x80471BA4 */
label_80471B64:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)24);   /* lwz r4,24(r5) */
label_80471B68:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[8]);   /* lwzx r6, r4, r8 */
label_80471B6C:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_80471B70:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80471B7C;   /* 4, 2, 0x80471B7C */
label_80471B74:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80471B78:;
    goto label_80471B98;   /* b 0x80471B98 */
label_80471B7C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r9,0(r3) */
label_80471B80:;
    cpu->gpr[0] = cpu->gpr[9] + cpu->gpr[6];   /* add r0, r9, r6 */
label_80471B84:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000003u;   /* rlwinm. r0,r0,0,30,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80471B88:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471B94;   /* 12, 2, 0x80471B94 */
label_80471B8C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r0, 4 */
label_80471B90:;
    cpu->gpr[6] = cpu->gpr[6] + cpu->gpr[0];   /* add r6, r6, r0 */
label_80471B94:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[9] + cpu->gpr[6];   /* add r0, r9, r6 */
label_80471B98:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[4] + cpu->gpr[8], cpu->gpr[0]);   /* stwx r0, r4, r8 */
label_80471B9C:;
    cpu->gpr[8] = cpu->gpr[8] + 4u;   /* addi r8,r8,4 */
label_80471BA0:;
    cpu->gpr[7] = cpu->gpr[7] + 1u;   /* addi r7,r7,1 */
label_80471BA4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)20);   /* lwz r0,20(r5) */
label_80471BA8:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r7, r0 */
label_80471BAC:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80471B64u;   /* loop yield: hand the head back */
        goto label_80471B64;
    }   /* 12, 0, 0x80471B64 */
label_80471BB0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80471FB0;   /* b 0x80471FB0 */
label_80471BB4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x80471BB8u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x804707D4u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x804707D4u, &tls_cyc);   /* in-block call 0x804707D4 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80471BB8u))
        return 0x80471BB8u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80471BB8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80471FB0;   /* b 0x80471FB0 */
label_80471BBC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)16);   /* lwz r4,16(r5) */
label_80471BC0:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80471BC4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80471BD0;   /* 4, 2, 0x80471BD0 */
label_80471BC8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80471BCC:;
    goto label_80471BEC;   /* b 0x80471BEC */
label_80471BD0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r6,0(r3) */
label_80471BD4:;
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[4];   /* add r0, r6, r4 */
label_80471BD8:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000003u;   /* rlwinm. r0,r0,0,30,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80471BDC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471BE8;   /* 12, 2, 0x80471BE8 */
label_80471BE0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r0, 4 */
label_80471BE4:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
label_80471BE8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[6] + cpu->gpr[4];   /* add r4, r6, r4 */
label_80471BEC:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 5u;   /* li r0,5 */
label_80471BF0:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)16, cpu->gpr[4]);   /* stw r4,16(r5) */
label_80471BF4:;
    cpu->gpr[6] = cpu->gpr[5] + 32u;   /* addi r6,r5,32 */
label_80471BF8:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80471BFC:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_80471C00:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)8);   /* lwz r4,8(r6) */
label_80471C04:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80471C08:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80471C14;   /* 4, 2, 0x80471C14 */
label_80471C0C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80471C10:;
    goto label_80471C30;   /* b 0x80471C30 */
label_80471C14:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r7,0(r3) */
label_80471C18:;
    cpu->gpr[0] = cpu->gpr[7] + cpu->gpr[4];   /* add r0, r7, r4 */
label_80471C1C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000003u;   /* rlwinm. r0,r0,0,30,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80471C20:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471C2C;   /* 12, 2, 0x80471C2C */
label_80471C24:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r0, 4 */
label_80471C28:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
label_80471C2C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[7] + cpu->gpr[4];   /* add r0, r7, r4 */
label_80471C30:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r6) */
label_80471C34:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)20);   /* lwz r4,20(r6) */
label_80471C38:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80471C3C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80471C48;   /* 4, 2, 0x80471C48 */
label_80471C40:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80471C44:;
    goto label_80471C64;   /* b 0x80471C64 */
label_80471C48:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r7,0(r3) */
label_80471C4C:;
    cpu->gpr[0] = cpu->gpr[7] + cpu->gpr[4];   /* add r0, r7, r4 */
label_80471C50:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000003u;   /* rlwinm. r0,r0,0,30,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80471C54:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471C60;   /* 12, 2, 0x80471C60 */
label_80471C58:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r0, 4 */
label_80471C5C:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
label_80471C60:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[7] + cpu->gpr[4];   /* add r0, r7, r4 */
label_80471C64:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r6) */
label_80471C68:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)32);   /* lwz r4,32(r6) */
label_80471C6C:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80471C70:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80471C7C;   /* 4, 2, 0x80471C7C */
label_80471C74:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80471C78:;
    goto label_80471C98;   /* b 0x80471C98 */
label_80471C7C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r7,0(r3) */
label_80471C80:;
    cpu->gpr[0] = cpu->gpr[7] + cpu->gpr[4];   /* add r0, r7, r4 */
label_80471C84:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000003u;   /* rlwinm. r0,r0,0,30,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80471C88:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471C94;   /* 12, 2, 0x80471C94 */
label_80471C8C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r0, 4 */
label_80471C90:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
label_80471C94:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[7] + cpu->gpr[4];   /* add r0, r7, r4 */
label_80471C98:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)32, cpu->gpr[0]);   /* stw r0,32(r6) */
label_80471C9C:;
    cpu->gpr[6] = cpu->gpr[6] + 36u;   /* addi r6,r6,36 */
label_80471CA0:;
    cpu->gpr[5] = cpu->gpr[5] + 2u;   /* addi r5,r5,2 */
label_80471CA4:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80471C00u;   /* loop yield: hand the head back */
        goto label_80471C00;
    }   /* 16, 0, 0x80471C00 */
label_80471CA8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80471FB0;   /* b 0x80471FB0 */
label_80471CAC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)16);   /* lwz r4,16(r5) */
label_80471CB0:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80471CB4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80471CC0;   /* 4, 2, 0x80471CC0 */
label_80471CB8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80471CBC:;
    goto label_80471CDC;   /* b 0x80471CDC */
label_80471CC0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r6,0(r3) */
label_80471CC4:;
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[4];   /* add r0, r6, r4 */
label_80471CC8:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000003u;   /* rlwinm. r0,r0,0,30,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80471CCC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471CD8;   /* 12, 2, 0x80471CD8 */
label_80471CD0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r0, 4 */
label_80471CD4:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
label_80471CD8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[4];   /* add r0, r6, r4 */
label_80471CDC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)16, cpu->gpr[0]);   /* stw r0,16(r5) */
label_80471CE0:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)32);   /* lwz r4,32(r5) */
label_80471CE4:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80471CE8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80471CF4;   /* 4, 2, 0x80471CF4 */
label_80471CEC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80471CF0:;
    goto label_80471D10;   /* b 0x80471D10 */
label_80471CF4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r6,0(r3) */
label_80471CF8:;
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[4];   /* add r0, r6, r4 */
label_80471CFC:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000003u;   /* rlwinm. r0,r0,0,30,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80471D00:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471D0C;   /* 12, 2, 0x80471D0C */
label_80471D04:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r0, 4 */
label_80471D08:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
label_80471D0C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[4];   /* add r0, r6, r4 */
label_80471D10:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)32, cpu->gpr[0]);   /* stw r0,32(r5) */
label_80471D14:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)44);   /* lwz r4,44(r5) */
label_80471D18:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80471D1C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80471D28;   /* 4, 2, 0x80471D28 */
label_80471D20:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80471D24:;
    goto label_80471D44;   /* b 0x80471D44 */
label_80471D28:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r6,0(r3) */
label_80471D2C:;
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[4];   /* add r0, r6, r4 */
label_80471D30:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000003u;   /* rlwinm. r0,r0,0,30,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80471D34:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471D40;   /* 12, 2, 0x80471D40 */
label_80471D38:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r0, 4 */
label_80471D3C:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
label_80471D40:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[4];   /* add r0, r6, r4 */
label_80471D44:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)44, cpu->gpr[0]);   /* stw r0,44(r5) */
label_80471D48:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)56);   /* lwz r4,56(r5) */
label_80471D4C:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80471D50:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80471D5C;   /* 4, 2, 0x80471D5C */
label_80471D54:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80471D58:;
    goto label_80471D78;   /* b 0x80471D78 */
label_80471D5C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r6,0(r3) */
label_80471D60:;
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[4];   /* add r0, r6, r4 */
label_80471D64:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000003u;   /* rlwinm. r0,r0,0,30,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80471D68:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471D74;   /* 12, 2, 0x80471D74 */
label_80471D6C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r0, 4 */
label_80471D70:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
label_80471D74:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[4];   /* add r0, r6, r4 */
label_80471D78:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)56, cpu->gpr[0]);   /* stw r0,56(r5) */
label_80471D7C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)68);   /* lwz r4,68(r5) */
label_80471D80:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80471D84:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80471D90;   /* 4, 2, 0x80471D90 */
label_80471D88:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80471D8C:;
    goto label_80471DAC;   /* b 0x80471DAC */
label_80471D90:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r6,0(r3) */
label_80471D94:;
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[4];   /* add r0, r6, r4 */
label_80471D98:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000003u;   /* rlwinm. r0,r0,0,30,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80471D9C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471DA8;   /* 12, 2, 0x80471DA8 */
label_80471DA0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r0, 4 */
label_80471DA4:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
label_80471DA8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[4];   /* add r0, r6, r4 */
label_80471DAC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r5) */
label_80471DB0:;
    goto label_80471FB0;   /* b 0x80471FB0 */
label_80471DB4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)16);   /* lwz r4,16(r5) */
label_80471DB8:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80471DBC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80471DC8;   /* 4, 2, 0x80471DC8 */
label_80471DC0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80471DC4:;
    goto label_80471DE4;   /* b 0x80471DE4 */
label_80471DC8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r6,0(r3) */
label_80471DCC:;
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[4];   /* add r0, r6, r4 */
label_80471DD0:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000003u;   /* rlwinm. r0,r0,0,30,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80471DD4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471DE0;   /* 12, 2, 0x80471DE0 */
label_80471DD8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r0, 4 */
label_80471DDC:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
label_80471DE0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[6] + cpu->gpr[4];   /* add r4, r6, r4 */
label_80471DE4:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 17u;   /* li r0,17 */
label_80471DE8:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)16, cpu->gpr[4]);   /* stw r4,16(r5) */
label_80471DEC:;
    cpu->gpr[5] = cpu->gpr[5] + 40u;   /* addi r5,r5,40 */
label_80471DF0:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_80471DF4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)8);   /* lwz r4,8(r5) */
label_80471DF8:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80471DFC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80471E08;   /* 4, 2, 0x80471E08 */
label_80471E00:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80471E04:;
    goto label_80471E24;   /* b 0x80471E24 */
label_80471E08:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r6,0(r3) */
label_80471E0C:;
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[4];   /* add r0, r6, r4 */
label_80471E10:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000003u;   /* rlwinm. r0,r0,0,30,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80471E14:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471E20;   /* 12, 2, 0x80471E20 */
label_80471E18:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r0, 4 */
label_80471E1C:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
label_80471E20:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[4];   /* add r0, r6, r4 */
label_80471E24:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r5) */
label_80471E28:;
    cpu->gpr[5] = cpu->gpr[5] + 12u;   /* addi r5,r5,12 */
label_80471E2C:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80471DF4u;   /* loop yield: hand the head back */
        goto label_80471DF4;
    }   /* 16, 0, 0x80471DF4 */
label_80471E30:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80471FB0;   /* b 0x80471FB0 */
label_80471E34:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x80471E38u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x804708ACu;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x804708ACu, &tls_cyc);   /* in-block call 0x804708AC */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80471E38u))
        return 0x80471E38u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80471E38:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80471FB0;   /* b 0x80471FB0 */
label_80471E3C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)32);   /* lwz r4,32(r5) */
label_80471E40:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80471E44:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80471E50;   /* 4, 2, 0x80471E50 */
label_80471E48:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80471E4C:;
    goto label_80471E6C;   /* b 0x80471E6C */
label_80471E50:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r6,0(r3) */
label_80471E54:;
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[4];   /* add r0, r6, r4 */
label_80471E58:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000003u;   /* rlwinm. r0,r0,0,30,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80471E5C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471E68;   /* 12, 2, 0x80471E68 */
label_80471E60:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r0, 4 */
label_80471E64:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
label_80471E68:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[4];   /* add r0, r6, r4 */
label_80471E6C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)36);   /* lwz r4,36(r5) */
label_80471E70:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)32, cpu->gpr[0]);   /* stw r0,32(r5) */
label_80471E74:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80471E78:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80471E84;   /* 4, 2, 0x80471E84 */
label_80471E7C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80471E80:;
    goto label_80471EA0;   /* b 0x80471EA0 */
label_80471E84:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r3,0(r3) */
label_80471E88:;
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[4];   /* add r0, r3, r4 */
label_80471E8C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000003u;   /* rlwinm. r0,r0,0,30,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80471E90:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471E9C;   /* 12, 2, 0x80471E9C */
label_80471E94:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r0, 4 */
label_80471E98:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
label_80471E9C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[4];   /* add r0, r3, r4 */
label_80471EA0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r5) */
label_80471EA4:;
    goto label_80471FB0;   /* b 0x80471FB0 */
label_80471EA8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x80471EACu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x80470A54u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x80470A54u, &tls_cyc);   /* in-block call 0x80470A54 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80471EACu))
        return 0x80471EACu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80471EAC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80471FB0;   /* b 0x80471FB0 */
label_80471EB0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)20);   /* lwz r4,20(r5) */
label_80471EB4:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80471EB8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80471EC4;   /* 4, 2, 0x80471EC4 */
label_80471EBC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80471EC0:;
    goto label_80471EE0;   /* b 0x80471EE0 */
label_80471EC4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r6,0(r3) */
label_80471EC8:;
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[4];   /* add r0, r6, r4 */
label_80471ECC:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000003u;   /* rlwinm. r0,r0,0,30,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80471ED0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471EDC;   /* 12, 2, 0x80471EDC */
label_80471ED4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r0, 4 */
label_80471ED8:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
label_80471EDC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[4];   /* add r0, r6, r4 */
label_80471EE0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r5) */
label_80471EE4:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80471EE8:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_80471EEC:;
    goto label_80471F30;   /* b 0x80471F30 */
label_80471EF0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)20);   /* lwz r4,20(r5) */
label_80471EF4:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[8]);   /* lwzx r6, r4, r8 */
label_80471EF8:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_80471EFC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80471F08;   /* 4, 2, 0x80471F08 */
label_80471F00:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80471F04:;
    goto label_80471F24;   /* b 0x80471F24 */
label_80471F08:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r9,0(r3) */
label_80471F0C:;
    cpu->gpr[0] = cpu->gpr[9] + cpu->gpr[6];   /* add r0, r9, r6 */
label_80471F10:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000003u;   /* rlwinm. r0,r0,0,30,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80471F14:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471F20;   /* 12, 2, 0x80471F20 */
label_80471F18:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r0, 4 */
label_80471F1C:;
    cpu->gpr[6] = cpu->gpr[6] + cpu->gpr[0];   /* add r6, r6, r0 */
label_80471F20:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[9] + cpu->gpr[6];   /* add r0, r9, r6 */
label_80471F24:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[4] + cpu->gpr[8], cpu->gpr[0]);   /* stwx r0, r4, r8 */
label_80471F28:;
    cpu->gpr[8] = cpu->gpr[8] + 4u;   /* addi r8,r8,4 */
label_80471F2C:;
    cpu->gpr[7] = cpu->gpr[7] + 1u;   /* addi r7,r7,1 */
label_80471F30:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)16);   /* lwz r0,16(r5) */
label_80471F34:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r7, r0 */
label_80471F38:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80471EF0u;   /* loop yield: hand the head back */
        goto label_80471EF0;
    }   /* 12, 0, 0x80471EF0 */
label_80471F3C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80471FB0;   /* b 0x80471FB0 */
label_80471F40:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)16);   /* lwz r4,16(r5) */
label_80471F44:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80471F48:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80471F54;   /* 4, 2, 0x80471F54 */
label_80471F4C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80471F50:;
    goto label_80471F70;   /* b 0x80471F70 */
label_80471F54:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r6,0(r3) */
label_80471F58:;
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[4];   /* add r0, r6, r4 */
label_80471F5C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000003u;   /* rlwinm. r0,r0,0,30,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80471F60:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471F6C;   /* 12, 2, 0x80471F6C */
label_80471F64:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r0, 4 */
label_80471F68:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
label_80471F6C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[6] + cpu->gpr[4];   /* add r0, r6, r4 */
label_80471F70:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)32);   /* lwz r4,32(r5) */
label_80471F74:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)16, cpu->gpr[0]);   /* stw r0,16(r5) */
label_80471F78:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80471F7C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80471F88;   /* 4, 2, 0x80471F88 */
label_80471F80:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80471F84:;
    goto label_80471FA4;   /* b 0x80471FA4 */
label_80471F88:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r3,0(r3) */
label_80471F8C:;
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[4];   /* add r0, r3, r4 */
label_80471F90:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000003u;   /* rlwinm. r0,r0,0,30,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80471F94:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80471FA0;   /* 12, 2, 0x80471FA0 */
label_80471F98:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r0, 4 */
label_80471F9C:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
label_80471FA0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[4];   /* add r0, r3, r4 */
label_80471FA4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)32, cpu->gpr[0]);   /* stw r0,32(r5) */
label_80471FA8:;
    goto label_80471FB0;   /* b 0x80471FB0 */
label_80471FAC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x80471FB0u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x80470C20u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x80470C20u, &tls_cyc);   /* in-block call 0x80470C20 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80471FB0u))
        return 0x80471FB0u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80471FB0:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)12);   /* lwz r0,12(r30) */
label_80471FB4:;
    cpu->gpr[3] = cpu->gpr[31] + cpu->gpr[0];   /* add r3, r31, r0 */
label_80471FB8:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
label_80471FBC:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r30,8(r1) */
label_80471FC0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
label_80471FC4:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80471FC8:;
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
label_80471FCC:;
    return cpu->lr;   /* blr */
}
