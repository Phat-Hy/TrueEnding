/* Port of fn_804766B0 (0x804766B0, game_event_cutscene_mgr.c) - 15 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x804766B0  tls_native_fn_804766B0  pc  none  0x8046D1EC	0x804766DC   # piece 0
// PORT-ROW: 0x804766DC  tls_native_fn_804766DC  pc  none  0x8006A950	0x804766E4   # piece 1
// PORT-ROW: 0x804766E4  tls_native_fn_804766E4  pc  none  0x8006B404	0x804766EC   # piece 2
// PORT-ROW: 0x804766EC  tls_native_fn_804766EC  pc  none  0x800DC6B4	0x804766F4   # piece 3
// PORT-ROW: 0x804766F4  tls_native_fn_804766F4  pc  none  yield:0x80476710   # piece 4 (returns cpu->lr)
// PORT-ROW: 0x80476758  tls_native_fn_80476758  pc  none   # piece 5 (returns cpu->lr)
// PORT-ROW: 0x80476784  tls_native_fn_80476784  pc  none  yield:0x80476220   # piece 6 (returns cpu->lr)
// PORT-ROW: 0x804767A8  tls_native_fn_804767A8  pc  none   # piece 7 (returns cpu->lr)
// PORT-ROW: 0x804767BC  tls_native_fn_804767BC  pc  none  ret:292   # piece 8 (returns the caller's lr from r1+292 - 4 columns?)
// PORT-ROW: 0x804767E4  tls_native_fn_804767E4  pc  none  0x80686EA4	0x804767E8   # piece 9
// PORT-ROW: 0x804767E8  tls_native_fn_804767E8  pc  none  ret:292   # piece 10 (returns the caller's lr from r1+292 - 4 columns?)
// PORT-ROW: 0x80476838  tls_native_fn_80476838  pc  none  ret:292   # piece 11 (returns the caller's lr from r1+292 - 4 columns?)
// PORT-ROW: 0x80476848  tls_native_fn_80476848  pc  none  0x8046F5CC	0x80476854   # piece 12
// PORT-ROW: 0x80476854  tls_native_fn_80476854  pc  none  ret:292   # piece 13 (returns the caller's lr from r1+292 - 4 columns?)
// PORT-ROW: 0x80476860  tls_native_fn_80476860  pc  none  ret:292   # piece 14 (returns the caller's lr from r1+292 - 4 columns?)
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

u32 tls_native_fn_804766B0(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-288; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -288(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)292, cpu->gpr[0]);   /* stw r0,292(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)284, cpu->gpr[31]);   /* stw r31,284(r1) */
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
    cpu->gpr[3] = cpu->gpr[1] + 16u;   /* addi r3,r1,16 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)280, cpu->gpr[30]);   /* stw r30,280(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)276, cpu->gpr[29]);   /* stw r29,276(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)272, cpu->gpr[28]);   /* stw r28,272(r1) */
    cpu->gpr[28] = cpu->gpr[5];   /* or r28, r5, r5 */
    cpu->lr = 0x804766DCu;
    return 0x8046D1ECu;
}

u32 tls_native_fn_804766DC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 16u;   /* addi r3,r1,16 */
    cpu->lr = 0x804766E4u;
    return 0x8006A950u;
}

u32 tls_native_fn_804766E4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 16u;   /* addi r3,r1,16 */
    cpu->lr = 0x804766ECu;
    return 0x8006B404u;
}

u32 tls_native_fn_804766EC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 16u;   /* addi r3,r1,16 */
    cpu->lr = 0x804766F4u;
    return 0x800DC6B4u;
}

u32 tls_native_fn_804766F4(CPUState* cpu) {
    goto label_804766F4;   /* the region is a graph: enter at the row's pc */
label_804766F4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 0 */
label_804766F8:;
    cpu->gpr[5] = cpu->gpr[3];   /* or r5, r3, r3 */
label_804766FC:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_80476700:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8047675C;   /* 12, 2, 0x8047675C */
label_80476704:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)16084);   /* lwz r4,16084(r31) */
label_80476708:;
    cpu->gpr[0] = cpu->gpr[31] + 16080u;   /* addi r0,r31,16080 */
label_8047670C:;
    goto label_80476714;   /* b 0x80476714 */
label_80476710:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r4,4(r4) */
label_80476714:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r0 */
label_80476718:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8047672C;   /* 12, 2, 0x8047672C */
label_8047671C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lwz r6,8(r4) */
label_80476720:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)72);   /* lwz r6,72(r6) */
label_80476724:;
    { u32 val_a = (u32)(cpu->gpr[3]); u32 val_b = (u32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r3, r6 */
label_80476728:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80476710u;   /* loop yield: hand the head back */
        goto label_80476710;
    }   /* 4, 2, 0x80476710 */
label_8047672C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[31] + 16080u;   /* addi r0,r31,16080 */
label_80476730:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r0 */
label_80476734:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8047674C;   /* 12, 2, 0x8047674C */
label_80476738:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lwz r29,8(r4) */
label_8047673C:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[29] + (u32)(s32)5);   /* lbz r0,5(r29) */
label_80476740:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80476744:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8047674C;   /* 4, 2, 0x8047674C */
label_80476748:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8047675C;   /* b 0x8047675C */
label_8047674C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_80476750:;
    cpu->gpr[4] = cpu->gpr[31] + 72u;   /* addi r4,r31,72 */
label_80476754:;
    cpu->lr = 0x80476758u;   /* continuation of the call at 80476754 */
    return 0x8046F834u;
label_8047675C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_80476760:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80476858;   /* 4, 2, 0x80476858 */
label_80476764:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[5] = 0x80750000u;   /* lis r5,-32651 */
label_80476768:;
    cpu->gpr[3] = 100u;   /* li r3,100 */
label_8047676C:;
    cpu->gpr[5] = cpu->gpr[5] + 24424u;   /* addi r5,r5,24424 */
label_80476770:;
    cpu->gpr[4] = 2u;   /* li r4,2 */
label_80476774:;
    cpu->gpr[5] = cpu->gpr[5] + 27u;   /* addi r5,r5,27 */
label_80476778:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_8047677C:;
    cpu->gpr[6] = cpu->gpr[5];   /* or r6, r5, r5 */
label_80476780:;
    cpu->lr = 0x80476784u;   /* continuation of the call at 80476780 */
    return 0x80084320u;
label_80476858:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_8047685C:;
    cpu->lr = 0x80476860u;   /* continuation of the call at 8047685C */
    return 0x804730D4u;
}

u32 tls_native_fn_80476758(CPUState* cpu) {
    goto label_80476758;   /* the region is a graph: enter at the row's pc */
label_80476758:;
    cpu->gpr[29] = cpu->gpr[3];   /* or r29, r3, r3 */
label_8047675C:;
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_80476760:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80476858;   /* 4, 2, 0x80476858 */
label_80476764:;
    cpu->gpr[5] = 0x80750000u;   /* lis r5,-32651 */
label_80476768:;
    cpu->gpr[3] = 100u;   /* li r3,100 */
label_8047676C:;
    cpu->gpr[5] = cpu->gpr[5] + 24424u;   /* addi r5,r5,24424 */
label_80476770:;
    cpu->gpr[4] = 2u;   /* li r4,2 */
label_80476774:;
    cpu->gpr[5] = cpu->gpr[5] + 27u;   /* addi r5,r5,27 */
label_80476778:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_8047677C:;
    cpu->gpr[6] = cpu->gpr[5];   /* or r6, r5, r5 */
label_80476780:;
    cpu->lr = 0x80476784u;   /* continuation of the call at 80476780 */
    return 0x80084320u;
label_80476858:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_8047685C:;
    cpu->lr = 0x80476860u;   /* continuation of the call at 8047685C */
    return 0x804730D4u;
}

u32 tls_native_fn_80476784(CPUState* cpu) {
    goto label_80476784;   /* the region is a graph: enter at the row's pc */
label_80476220:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-80; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -80(r1) */
label_80476224:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80476228:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[0]);   /* stw r0,84(r1) */
label_8047622C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)76, cpu->gpr[31]);   /* stw r31,76(r1) */
label_80476230:;
    cpu->gpr[31] = cpu->gpr[4];   /* or r31, r4, r4 */
label_80476234:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)72, cpu->gpr[30]);   /* stw r30,72(r1) */
label_80476238:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_8047623C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[29]);   /* stw r29,68(r1) */
label_80476240:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->gpr[28]);   /* stw r28,64(r1) */
label_80476244:;
    cpu->lr = 0x80476248u;   /* continuation of the call at 80476244 */
    return 0x80472FACu;
label_80476784:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80476788:;
    cpu->gpr[29] = cpu->gpr[3];   /* or r29, r3, r3 */
label_8047678C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8047679C;   /* 12, 2, 0x8047679C */
label_80476790:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[1] + 16u;   /* addi r4,r1,16 */
label_80476794:;
    cpu->lr = 0x80476798u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x80476220u;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_80476220;   /* INLINED: the callee cannot return, so its code is in this region */
label_8047679C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_804767A0:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_804767A4:;
    cpu->lr = 0x804767A8u;   /* continuation of the call at 804767A4 */
    return 0x8046C3FCu;
}

u32 tls_native_fn_804767A8(CPUState* cpu) {
    goto label_804767A8;   /* the region is a graph: enter at the row's pc */
label_804767A8:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_804767AC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8047683C;   /* 12, 2, 0x8047683C */
label_804767B0:;
    cpu->gpr[28] = cpu->gpr[31] + 16080u;   /* addi r28,r31,16080 */
label_804767B4:;
    cpu->gpr[3] = 12u;   /* li r3,12 */
label_804767B8:;
    cpu->lr = 0x804767BCu;   /* continuation of the call at 804767B8 */
    return 0x800844D8u;
label_8047683C:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_80476840:;
    cpu->gpr[4] = 4u;   /* li r4,4 */
label_80476844:;
    cpu->lr = 0x80476848u;   /* continuation of the call at 80476844 */
    return 0x80473104u;
}

u32 tls_native_fn_804767BC(CPUState* cpu) {
    goto label_804767BC;   /* the region is a graph: enter at the row's pc */
label_804767BC:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_804767C0:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_804767C4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_804767E8;   /* 4, 2, 0x804767E8 */
label_804767C8:;
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_804767CC:;
    cpu->gpr[4] = 0x80780000u;   /* lis r4,-32648 */
label_804767D0:;
    cpu->gpr[3] = cpu->gpr[3] + 4294946600u;   /* addi r3,r3,-20696 */
label_804767D4:;
    cpu->gpr[3] = cpu->gpr[3] + 160u;   /* addi r3,r3,160 */
label_804767D8:;
    cpu->gpr[4] = cpu->gpr[4] + 4294940688u;   /* addi r4,r4,-26608 */
label_804767DC:;
    { u32 a = (cpu->cr >> (31u - 6u)) & 1u;
      u32 b = (cpu->cr >> (31u - 6u)) & 1u;
      u32 mask = 0x02000000u;
      u32 value = (a ^ b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* crxor 6, 6, 6 */
label_804767E0:;
    cpu->lr = 0x804767E4u;   /* continuation of the call at 804767E0 */
    return 0x80680770u;
label_804767E8:;
    { u64 tls_res = (u64)cpu->gpr[30] + (u64)(u32)(s32)8u;
      cpu->gpr[3] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r3, r30, 8 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[3]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_804767EC:;
    cpu->gpr[0] = cpu->gpr[31] + 16080u;   /* addi r0,r31,16080 */
label_804767F0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
label_804767F4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[30]);   /* stw r30,12(r1) */
label_804767F8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80476800;   /* 12, 2, 0x80476800 */
label_804767FC:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[29]);   /* stw r29,0(r3) */
label_80476800:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lwz r3,0(r28) */
label_80476804:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80476808:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r5,12(r1) */
label_8047680C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[5]);   /* stw r5,4(r3) */
label_80476810:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lwz r0,0(r28) */
label_80476814:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r5) */
label_80476818:;
    mem_write32(cpu, cpu->gpr[28] + (u32)(s32)0, cpu->gpr[5]);   /* stw r5,0(r28) */
label_8047681C:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)4, cpu->gpr[28]);   /* stw r28,4(r5) */
label_80476820:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)16076);   /* lwz r3,16076(r31) */
label_80476824:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[4]);   /* stw r4,12(r1) */
label_80476828:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_8047682C:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)16076, cpu->gpr[0]);   /* stw r0,16076(r31) */
label_80476830:;
    goto label_80476860;   /* b 0x80476860 */
label_80476860:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)284);   /* lwz r31,284(r1) */
label_80476864:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_80476868:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)280);   /* lwz r30,280(r1) */
label_8047686C:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)276);   /* lwz r29,276(r1) */
label_80476870:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)272);   /* lwz r28,272(r1) */
label_80476874:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)292);   /* lwz r0,292(r1) */
label_80476878:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8047687C:;
    cpu->gpr[1] = cpu->gpr[1] + 288u;   /* addi r1,r1,288 */
label_80476880:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_804767E4(CPUState* cpu) {
    cpu->lr = 0x804767E8u;
    return 0x80686EA4u;
}

u32 tls_native_fn_804767E8(CPUState* cpu) {
    goto label_804767E8;   /* the region is a graph: enter at the row's pc */
label_804767E8:;
    { u64 tls_res = (u64)cpu->gpr[30] + (u64)(u32)(s32)8u;
      cpu->gpr[3] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r3, r30, 8 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[3]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_804767EC:;
    cpu->gpr[0] = cpu->gpr[31] + 16080u;   /* addi r0,r31,16080 */
label_804767F0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
label_804767F4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[30]);   /* stw r30,12(r1) */
label_804767F8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80476800;   /* 12, 2, 0x80476800 */
label_804767FC:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[29]);   /* stw r29,0(r3) */
label_80476800:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lwz r3,0(r28) */
label_80476804:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80476808:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r5,12(r1) */
label_8047680C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[5]);   /* stw r5,4(r3) */
label_80476810:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lwz r0,0(r28) */
label_80476814:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r5) */
label_80476818:;
    mem_write32(cpu, cpu->gpr[28] + (u32)(s32)0, cpu->gpr[5]);   /* stw r5,0(r28) */
label_8047681C:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)4, cpu->gpr[28]);   /* stw r28,4(r5) */
label_80476820:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)16076);   /* lwz r3,16076(r31) */
label_80476824:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[4]);   /* stw r4,12(r1) */
label_80476828:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_8047682C:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)16076, cpu->gpr[0]);   /* stw r0,16076(r31) */
label_80476830:;
    goto label_80476860;   /* b 0x80476860 */
label_80476860:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)284);   /* lwz r31,284(r1) */
label_80476864:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_80476868:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)280);   /* lwz r30,280(r1) */
label_8047686C:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)276);   /* lwz r29,276(r1) */
label_80476870:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)272);   /* lwz r28,272(r1) */
label_80476874:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)292);   /* lwz r0,292(r1) */
label_80476878:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8047687C:;
    cpu->gpr[1] = cpu->gpr[1] + 288u;   /* addi r1,r1,288 */
label_80476880:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80476838(CPUState* cpu) {
    goto label_80476838;   /* the region is a graph: enter at the row's pc */
label_80476838:;
    goto label_80476860;   /* b 0x80476860 */
label_80476860:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)284);   /* lwz r31,284(r1) */
label_80476864:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_80476868:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)280);   /* lwz r30,280(r1) */
label_8047686C:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)276);   /* lwz r29,276(r1) */
label_80476870:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)272);   /* lwz r28,272(r1) */
label_80476874:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)292);   /* lwz r0,292(r1) */
label_80476878:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8047687C:;
    cpu->gpr[1] = cpu->gpr[1] + 288u;   /* addi r1,r1,288 */
label_80476880:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80476848(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
    cpu->lr = 0x80476854u;
    return 0x8046F5CCu;
}

u32 tls_native_fn_80476854(CPUState* cpu) {
    goto label_80476854;   /* the region is a graph: enter at the row's pc */
label_80476854:;
    goto label_80476860;   /* b 0x80476860 */
label_80476860:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)284);   /* lwz r31,284(r1) */
label_80476864:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_80476868:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)280);   /* lwz r30,280(r1) */
label_8047686C:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)276);   /* lwz r29,276(r1) */
label_80476870:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)272);   /* lwz r28,272(r1) */
label_80476874:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)292);   /* lwz r0,292(r1) */
label_80476878:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8047687C:;
    cpu->gpr[1] = cpu->gpr[1] + 288u;   /* addi r1,r1,288 */
label_80476880:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80476860(CPUState* cpu) {
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)284);   /* lwz r31,284(r1) */
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)280);   /* lwz r30,280(r1) */
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)276);   /* lwz r29,276(r1) */
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)272);   /* lwz r28,272(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)292);   /* lwz r0,292(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 288u;   /* addi r1,r1,288 */
    return cpu->lr;   /* blr */
}
