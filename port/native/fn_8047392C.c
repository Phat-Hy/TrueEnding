/* Port of fn_8047392C (0x8047392C, game_?.c) - 14 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8047392C  tls_native_fn_8047392C  pc  none  0x8046D1EC	0x80473958   # piece 0
// PORT-ROW: 0x80473958  tls_native_fn_80473958  pc  none  0x8006A950	0x80473960   # piece 1
// PORT-ROW: 0x80473960  tls_native_fn_80473960  pc  none  0x8006B404	0x80473968   # piece 2
// PORT-ROW: 0x80473968  tls_native_fn_80473968  pc  none  0x800DC6B4	0x80473970   # piece 3
// PORT-ROW: 0x80473970  tls_native_fn_80473970  pc  none  ret:292,yield:0x804730D4,yield:0x8047398C   # piece 4 (returns the caller's lr from r1+292 - 4 columns?)
// PORT-ROW: 0x804739D4  tls_native_fn_804739D4  pc  none  ret:292   # piece 5 (returns the caller's lr from r1+292 - 4 columns?)
// PORT-ROW: 0x80473A00  tls_native_fn_80473A00  pc  none  yield:0x80472FAC   # piece 6 (returns cpu->lr)
// PORT-ROW: 0x80473A38  tls_native_fn_80473A38  pc  none  0x8046C3FC	0x80473A44   # piece 7
// PORT-ROW: 0x80473A44  tls_native_fn_80473A44  pc  none  yield:0x80473104,selfdc   # piece 8 (returns cpu->lr)
// PORT-ROW: 0x80473A58  tls_native_fn_80473A58  pc  none  ret:292   # piece 9 (returns the caller's lr from r1+292 - 4 columns?)
// PORT-ROW: 0x80473A80  tls_native_fn_80473A80  pc  none  0x80686EA4	0x80473A84   # piece 10
// PORT-ROW: 0x80473A84  tls_native_fn_80473A84  pc  none  ret:292   # piece 11 (returns the caller's lr from r1+292 - 4 columns?)
// PORT-ROW: 0x80473AD4  tls_native_fn_80473AD4  pc  none  ret:292   # piece 12 (returns the caller's lr from r1+292 - 4 columns?)
// PORT-ROW: 0x80473AF0  tls_native_fn_80473AF0  pc  none  ret:292   # piece 13 (returns the caller's lr from r1+292 - 4 columns?)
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

u32 tls_native_fn_8047392C(CPUState* cpu) {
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
    cpu->lr = 0x80473958u;
    return 0x8046D1ECu;
}

u32 tls_native_fn_80473958(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 16u;   /* addi r3,r1,16 */
    cpu->lr = 0x80473960u;
    return 0x8006A950u;
}

u32 tls_native_fn_80473960(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 16u;   /* addi r3,r1,16 */
    cpu->lr = 0x80473968u;
    return 0x8006B404u;
}

u32 tls_native_fn_80473968(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 16u;   /* addi r3,r1,16 */
    cpu->lr = 0x80473970u;
    return 0x800DC6B4u;
}

u32 tls_native_fn_80473970(CPUState* cpu) {
    goto label_80473970;   /* the region is a graph: enter at the row's pc */
label_80473970:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 0 */
label_80473974:;
    cpu->gpr[5] = cpu->gpr[3];   /* or r5, r3, r3 */
label_80473978:;
    cpu->gpr[30] = 0u;   /* li r30,0 */
label_8047397C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_804739D8;   /* 12, 2, 0x804739D8 */
label_80473980:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)16084);   /* lwz r4,16084(r31) */
label_80473984:;
    cpu->gpr[0] = cpu->gpr[31] + 16080u;   /* addi r0,r31,16080 */
label_80473988:;
    goto label_80473990;   /* b 0x80473990 */
label_8047398C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r4,4(r4) */
label_80473990:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r0 */
label_80473994:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_804739A8;   /* 12, 2, 0x804739A8 */
label_80473998:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lwz r6,8(r4) */
label_8047399C:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)72);   /* lwz r6,72(r6) */
label_804739A0:;
    { u32 val_a = (u32)(cpu->gpr[3]); u32 val_b = (u32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r3, r6 */
label_804739A4:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8047398Cu;   /* loop yield: hand the head back */
        goto label_8047398C;
    }   /* 4, 2, 0x8047398C */
label_804739A8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[31] + 16080u;   /* addi r0,r31,16080 */
label_804739AC:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r0 */
label_804739B0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_804739C8;   /* 12, 2, 0x804739C8 */
label_804739B4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lwz r30,8(r4) */
label_804739B8:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[30] + (u32)(s32)5);   /* lbz r0,5(r30) */
label_804739BC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_804739C0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_804739C8;   /* 4, 2, 0x804739C8 */
label_804739C4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_804739D8;   /* b 0x804739D8 */
label_804739C8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_804739CC:;
    cpu->gpr[4] = cpu->gpr[31] + 72u;   /* addi r4,r31,72 */
label_804739D0:;
    cpu->lr = 0x804739D4u;   /* continuation of the call at 804739D0 */
    return 0x8046F834u;
label_804739D8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 0 */
label_804739DC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80473AF4;   /* 4, 2, 0x80473AF4 */
label_804739E0:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[5] = 0x80750000u;   /* lis r5,-32651 */
label_804739E4:;
    cpu->gpr[3] = 164u;   /* li r3,164 */
label_804739E8:;
    cpu->gpr[5] = cpu->gpr[5] + 23736u;   /* addi r5,r5,23736 */
label_804739EC:;
    cpu->gpr[4] = 2u;   /* li r4,2 */
label_804739F0:;
    cpu->gpr[5] = cpu->gpr[5] + 2u;   /* addi r5,r5,2 */
label_804739F4:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_804739F8:;
    cpu->gpr[6] = cpu->gpr[5];   /* or r6, r5, r5 */
label_804739FC:;
    cpu->lr = 0x80473A00u;   /* continuation of the call at 804739FC */
    return 0x80084320u;
label_80473AF4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_80473AF8:;
    cpu->lr = 0x80473AFCu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x804730D4u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x804730D4u, &tls_cyc);   /* in-block call 0x804730D4 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80473AFCu))
        return 0x80473AFCu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80473AFC:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_80473B00:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)284);   /* lwz r31,284(r1) */
label_80473B04:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)280);   /* lwz r30,280(r1) */
label_80473B08:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)276);   /* lwz r29,276(r1) */
label_80473B0C:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)272);   /* lwz r28,272(r1) */
label_80473B10:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)292);   /* lwz r0,292(r1) */
label_80473B14:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80473B18:;
    cpu->gpr[1] = cpu->gpr[1] + 288u;   /* addi r1,r1,288 */
label_80473B1C:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_804739D4(CPUState* cpu) {
    goto label_804739D4;   /* the region is a graph: enter at the row's pc */
label_804739D4:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_804739D8:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 0 */
label_804739DC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80473AF4;   /* 4, 2, 0x80473AF4 */
label_804739E0:;
    cpu->gpr[5] = 0x80750000u;   /* lis r5,-32651 */
label_804739E4:;
    cpu->gpr[3] = 164u;   /* li r3,164 */
label_804739E8:;
    cpu->gpr[5] = cpu->gpr[5] + 23736u;   /* addi r5,r5,23736 */
label_804739EC:;
    cpu->gpr[4] = 2u;   /* li r4,2 */
label_804739F0:;
    cpu->gpr[5] = cpu->gpr[5] + 2u;   /* addi r5,r5,2 */
label_804739F4:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_804739F8:;
    cpu->gpr[6] = cpu->gpr[5];   /* or r6, r5, r5 */
label_804739FC:;
    cpu->lr = 0x80473A00u;   /* continuation of the call at 804739FC */
    return 0x80084320u;
label_80473AF4:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_80473AF8:;
    tls_native_guest_call(cpu, 0x804730D4u);   /* in-block call 0x804730D4 */
label_80473AFC:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_80473B00:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)284);   /* lwz r31,284(r1) */
label_80473B04:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)280);   /* lwz r30,280(r1) */
label_80473B08:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)276);   /* lwz r29,276(r1) */
label_80473B0C:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)272);   /* lwz r28,272(r1) */
label_80473B10:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)292);   /* lwz r0,292(r1) */
label_80473B14:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80473B18:;
    cpu->gpr[1] = cpu->gpr[1] + 288u;   /* addi r1,r1,288 */
label_80473B1C:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80473A00(CPUState* cpu) {
    goto label_80473A00;   /* the region is a graph: enter at the row's pc */
label_80472FAC:;
    cpu->downcount -= 17u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
label_80472FB0:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80472FB4:;
    cpu->gpr[6] = 0x80790000u;   /* lis r6,-32647 */
label_80472FB8:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_80472FBC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
label_80472FC0:;
    cpu->gpr[0] = cpu->gpr[3] + 6u;   /* addi r0,r3,6 */
label_80472FC4:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r0 */
label_80472FC8:;
    cpu->gpr[6] = cpu->gpr[6] + 4294966456u;   /* addi r6,r6,-840 */
label_80472FCC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
label_80472FD0:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80472FD4:;
    cpu->gpr[31] = cpu->gpr[4];   /* or r31, r4, r4 */
label_80472FD8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[30]);   /* stw r30,8(r1) */
label_80472FDC:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_80472FE0:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)4, (u8)cpu->gpr[5]);   /* stb r5,4(r3) */
label_80472FE4:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[6]);   /* stw r6,0(r3) */
label_80472FE8:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)5, (u8)cpu->gpr[0]);   /* stb r0,5(r3) */
label_80472FEC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8047300C;   /* 12, 2, 0x8047300C */
label_80472FF0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_80472FF4:;
    cpu->lr = 0x80472FF8u;   /* continuation of the call at 80472FF4 */
    return 0x8069533Cu;
label_8047300C:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80473010:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_80473014:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)76, cpu->gpr[3]);   /* stw r3,76(r30) */
label_80473018:;
    cpu->gpr[3] = cpu->gpr[30] + 6u;   /* addi r3,r30,6 */
label_8047301C:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)80, cpu->gpr[0]);   /* stw r0,80(r30) */
label_80473020:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)84, cpu->gpr[0]);   /* stw r0,84(r30) */
label_80473024:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)88, cpu->gpr[0]);   /* stw r0,88(r30) */
label_80473028:;
    cpu->lr = 0x8047302Cu;   /* continuation of the call at 80473028 */
    return 0x800DC6B4u;
label_80473A00:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80473A04:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_80473A08:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80473A38;   /* 12, 2, 0x80473A38 */
label_80473A0C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[1] + 16u;   /* addi r4,r1,16 */
label_80473A10:;
    cpu->lr = 0x80473A14u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x80472FACu;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_80472FAC;   /* INLINED: the callee cannot return, so its code is in this region */
label_80473A38:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_80473A3C:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80473A40:;
    cpu->lr = 0x80473A44u;   /* continuation of the call at 80473A40 */
    return 0x8046C3FCu;
}

u32 tls_native_fn_80473A38(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
    cpu->lr = 0x80473A44u;
    return 0x8046C3FCu;
}

u32 tls_native_fn_80473A44(CPUState* cpu) {
    goto label_80473A44;   /* the region is a graph: enter at the row's pc */
label_80473A44:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80473A48:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80473AD8;   /* 12, 2, 0x80473AD8 */
label_80473A4C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[28] = cpu->gpr[31] + 16080u;   /* addi r28,r31,16080 */
label_80473A50:;
    cpu->gpr[3] = 12u;   /* li r3,12 */
label_80473A54:;
    cpu->lr = 0x80473A58u;   /* continuation of the call at 80473A54 */
    return 0x800844D8u;
label_80473AD8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_80473ADC:;
    cpu->gpr[4] = 4u;   /* li r4,4 */
label_80473AE0:;
    cpu->lr = 0x80473AE4u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x80473104u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x80473104u, &tls_cyc);   /* in-block call 0x80473104 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80473AE4u))
        return 0x80473AE4u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80473AE4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_80473AE8:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_80473AEC:;
    cpu->lr = 0x80473AF0u;   /* continuation of the call at 80473AEC */
    return 0x8046F5CCu;
}

u32 tls_native_fn_80473A58(CPUState* cpu) {
    goto label_80473A58;   /* the region is a graph: enter at the row's pc */
label_80473A58:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80473A5C:;
    cpu->gpr[29] = cpu->gpr[3];   /* or r29, r3, r3 */
label_80473A60:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80473A84;   /* 4, 2, 0x80473A84 */
label_80473A64:;
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_80473A68:;
    cpu->gpr[4] = 0x80780000u;   /* lis r4,-32648 */
label_80473A6C:;
    cpu->gpr[3] = cpu->gpr[3] + 4294946600u;   /* addi r3,r3,-20696 */
label_80473A70:;
    cpu->gpr[3] = cpu->gpr[3] + 160u;   /* addi r3,r3,160 */
label_80473A74:;
    cpu->gpr[4] = cpu->gpr[4] + 4294940688u;   /* addi r4,r4,-26608 */
label_80473A78:;
    { u32 a = (cpu->cr >> (31u - 6u)) & 1u;
      u32 b = (cpu->cr >> (31u - 6u)) & 1u;
      u32 mask = 0x02000000u;
      u32 value = (a ^ b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* crxor 6, 6, 6 */
label_80473A7C:;
    cpu->lr = 0x80473A80u;   /* continuation of the call at 80473A7C */
    return 0x80680770u;
label_80473A84:;
    { u64 tls_res = (u64)cpu->gpr[29] + (u64)(u32)(s32)8u;
      cpu->gpr[3] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r3, r29, 8 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[3]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80473A88:;
    cpu->gpr[0] = cpu->gpr[31] + 16080u;   /* addi r0,r31,16080 */
label_80473A8C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
label_80473A90:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[29]);   /* stw r29,12(r1) */
label_80473A94:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80473A9C;   /* 12, 2, 0x80473A9C */
label_80473A98:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[30]);   /* stw r30,0(r3) */
label_80473A9C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lwz r3,0(r28) */
label_80473AA0:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80473AA4:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r5,12(r1) */
label_80473AA8:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[5]);   /* stw r5,4(r3) */
label_80473AAC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lwz r0,0(r28) */
label_80473AB0:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r5) */
label_80473AB4:;
    mem_write32(cpu, cpu->gpr[28] + (u32)(s32)0, cpu->gpr[5]);   /* stw r5,0(r28) */
label_80473AB8:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)4, cpu->gpr[28]);   /* stw r28,4(r5) */
label_80473ABC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)16076);   /* lwz r3,16076(r31) */
label_80473AC0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[4]);   /* stw r4,12(r1) */
label_80473AC4:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_80473AC8:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)16076, cpu->gpr[0]);   /* stw r0,16076(r31) */
label_80473ACC:;
    goto label_80473AFC;   /* b 0x80473AFC */
label_80473AFC:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_80473B00:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)284);   /* lwz r31,284(r1) */
label_80473B04:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)280);   /* lwz r30,280(r1) */
label_80473B08:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)276);   /* lwz r29,276(r1) */
label_80473B0C:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)272);   /* lwz r28,272(r1) */
label_80473B10:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)292);   /* lwz r0,292(r1) */
label_80473B14:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80473B18:;
    cpu->gpr[1] = cpu->gpr[1] + 288u;   /* addi r1,r1,288 */
label_80473B1C:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80473A80(CPUState* cpu) {
    cpu->lr = 0x80473A84u;
    return 0x80686EA4u;
}

u32 tls_native_fn_80473A84(CPUState* cpu) {
    goto label_80473A84;   /* the region is a graph: enter at the row's pc */
label_80473A84:;
    { u64 tls_res = (u64)cpu->gpr[29] + (u64)(u32)(s32)8u;
      cpu->gpr[3] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r3, r29, 8 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[3]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80473A88:;
    cpu->gpr[0] = cpu->gpr[31] + 16080u;   /* addi r0,r31,16080 */
label_80473A8C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
label_80473A90:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[29]);   /* stw r29,12(r1) */
label_80473A94:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80473A9C;   /* 12, 2, 0x80473A9C */
label_80473A98:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[30]);   /* stw r30,0(r3) */
label_80473A9C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lwz r3,0(r28) */
label_80473AA0:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80473AA4:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r5,12(r1) */
label_80473AA8:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[5]);   /* stw r5,4(r3) */
label_80473AAC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lwz r0,0(r28) */
label_80473AB0:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r5) */
label_80473AB4:;
    mem_write32(cpu, cpu->gpr[28] + (u32)(s32)0, cpu->gpr[5]);   /* stw r5,0(r28) */
label_80473AB8:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)4, cpu->gpr[28]);   /* stw r28,4(r5) */
label_80473ABC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)16076);   /* lwz r3,16076(r31) */
label_80473AC0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[4]);   /* stw r4,12(r1) */
label_80473AC4:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_80473AC8:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)16076, cpu->gpr[0]);   /* stw r0,16076(r31) */
label_80473ACC:;
    goto label_80473AFC;   /* b 0x80473AFC */
label_80473AFC:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_80473B00:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)284);   /* lwz r31,284(r1) */
label_80473B04:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)280);   /* lwz r30,280(r1) */
label_80473B08:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)276);   /* lwz r29,276(r1) */
label_80473B0C:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)272);   /* lwz r28,272(r1) */
label_80473B10:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)292);   /* lwz r0,292(r1) */
label_80473B14:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80473B18:;
    cpu->gpr[1] = cpu->gpr[1] + 288u;   /* addi r1,r1,288 */
label_80473B1C:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80473AD4(CPUState* cpu) {
    goto label_80473AD4;   /* the region is a graph: enter at the row's pc */
label_80473AD4:;
    goto label_80473AFC;   /* b 0x80473AFC */
label_80473AFC:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_80473B00:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)284);   /* lwz r31,284(r1) */
label_80473B04:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)280);   /* lwz r30,280(r1) */
label_80473B08:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)276);   /* lwz r29,276(r1) */
label_80473B0C:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)272);   /* lwz r28,272(r1) */
label_80473B10:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)292);   /* lwz r0,292(r1) */
label_80473B14:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80473B18:;
    cpu->gpr[1] = cpu->gpr[1] + 288u;   /* addi r1,r1,288 */
label_80473B1C:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80473AF0(CPUState* cpu) {
    goto label_80473AF0;   /* the region is a graph: enter at the row's pc */
label_80473AF0:;
    goto label_80473AFC;   /* b 0x80473AFC */
label_80473AFC:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_80473B00:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)284);   /* lwz r31,284(r1) */
label_80473B04:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)280);   /* lwz r30,280(r1) */
label_80473B08:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)276);   /* lwz r29,276(r1) */
label_80473B0C:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)272);   /* lwz r28,272(r1) */
label_80473B10:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)292);   /* lwz r0,292(r1) */
label_80473B14:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80473B18:;
    cpu->gpr[1] = cpu->gpr[1] + 288u;   /* addi r1,r1,288 */
label_80473B1C:;
    return cpu->lr;   /* blr */
}
