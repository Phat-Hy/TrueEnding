/* Port of fn_804962B0 (0x804962B0, game_coliseum_ranking.c) - 3 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x804962B0  tls_native_fn_804962B0  pc  none  yield:0x804962D0,yield:0x804962DC,yield:0x80496320   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x804962EC  tls_native_fn_804962EC  pc  none  ret:36,yield:0x804962D0,yield:0x804962DC,yield:0x80496320   # piece 1 (returns the caller's lr from r1+36 - 4 columns?)
// PORT-ROW: 0x80496330  tls_native_fn_80496330  pc  none  ret:36,yield:0x804962D0,yield:0x804962DC,yield:0x80496320   # piece 2 (returns the caller's lr from r1+36 - 4 columns?)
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

u32 tls_native_fn_804962B0(CPUState* cpu) {
    goto label_804962B0;   /* the region is a graph: enter at the row's pc */
label_804962B0:;
    cpu->downcount -= 18u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
label_804962B4:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_804962B8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
label_804962BC:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)12; for (u32 k = 27u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 27u), cpu->gpr[k]); }   /* stmw r27, 12(r1) */
label_804962C0:;
    cpu->gpr[27] = cpu->gpr[3];   /* or r27, r3, r3 */
label_804962C4:;
    cpu->gpr[28] = cpu->gpr[4];   /* or r28, r4, r4 */
label_804962C8:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)88);   /* lwz r31,88(r3) */
label_804962CC:;
    goto label_8049635C;   /* b 0x8049635C */
label_804962D0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_804962D4:;
    cpu->gpr[30] = 0u;   /* li r30,0 */
label_804962D8:;
    goto label_80496304;   /* b 0x80496304 */
label_804962DC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)40);   /* lwz r0,40(r3) */
label_804962E0:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_804962E4:;
    cpu->gpr[3] = cpu->gpr[0] + cpu->gpr[30];   /* add r3, r0, r30 */
label_804962E8:;
    cpu->lr = 0x804962ECu;   /* continuation of the call at 804962E8 */
    return 0x800709F4u;
label_80496304:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r3,0(r31) */
label_80496308:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)44);   /* lwz r0,44(r3) */
label_8049630C:;
    { u32 val_a = (u32)(cpu->gpr[29]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r29, r0 */
label_80496310:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x804962DCu;   /* loop yield: hand the head back */
        goto label_804962DC;
    }   /* 12, 0, 0x804962DC */
label_80496314:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_80496318:;
    cpu->gpr[30] = 0u;   /* li r30,0 */
label_8049631C:;
    goto label_80496348;   /* b 0x80496348 */
label_80496320:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)52);   /* lwz r0,52(r3) */
label_80496324:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_80496328:;
    cpu->gpr[3] = cpu->gpr[0] + cpu->gpr[30];   /* add r3, r0, r30 */
label_8049632C:;
    cpu->lr = 0x80496330u;   /* continuation of the call at 8049632C */
    return 0x80070D04u;
label_80496348:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r3,0(r31) */
label_8049634C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)56);   /* lwz r0,56(r3) */
label_80496350:;
    { u32 val_a = (u32)(cpu->gpr[29]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r29, r0 */
label_80496354:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80496320u;   /* loop yield: hand the head back */
        goto label_80496320;
    }   /* 12, 0, 0x80496320 */
label_80496358:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] + 4u;   /* addi r31,r31,4 */
label_8049635C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)92);   /* lwz r0,92(r27) */
label_80496360:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)88);   /* lwz r3,88(r27) */
label_80496364:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_80496368:;
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[0];   /* add r0, r3, r0 */
label_8049636C:;
    { u32 val_a = (u32)(cpu->gpr[31]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r31, r0 */
label_80496370:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x804962D0u;   /* loop yield: hand the head back */
        goto label_804962D0;
    }   /* 4, 2, 0x804962D0 */
label_80496374:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80496378:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)12; for (u32 k = 27u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 27u)); }   /* lmw r27, 12(r1) */
label_8049637C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_80496380:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80496384:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_80496388:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_804962EC(CPUState* cpu) {
    goto label_804962EC;   /* the region is a graph: enter at the row's pc */
label_804962D0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_804962D4:;
    cpu->gpr[30] = 0u;   /* li r30,0 */
label_804962D8:;
    goto label_80496304;   /* b 0x80496304 */
label_804962DC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)40);   /* lwz r0,40(r3) */
label_804962E0:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_804962E4:;
    cpu->gpr[3] = cpu->gpr[0] + cpu->gpr[30];   /* add r3, r0, r30 */
label_804962E8:;
    cpu->lr = 0x804962ECu;   /* continuation of the call at 804962E8 */
    return 0x800709F4u;
label_804962EC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_804962F0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_804962FC;   /* 12, 2, 0x804962FC */
label_804962F4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r3,0(r31) */
label_804962F8:;
    goto label_80496378;   /* b 0x80496378 */
label_804962FC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 24u;   /* addi r30,r30,24 */
label_80496300:;
    cpu->gpr[29] = cpu->gpr[29] + 1u;   /* addi r29,r29,1 */
label_80496304:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r3,0(r31) */
label_80496308:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)44);   /* lwz r0,44(r3) */
label_8049630C:;
    { u32 val_a = (u32)(cpu->gpr[29]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r29, r0 */
label_80496310:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x804962DCu;   /* loop yield: hand the head back */
        goto label_804962DC;
    }   /* 12, 0, 0x804962DC */
label_80496314:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_80496318:;
    cpu->gpr[30] = 0u;   /* li r30,0 */
label_8049631C:;
    goto label_80496348;   /* b 0x80496348 */
label_80496320:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)52);   /* lwz r0,52(r3) */
label_80496324:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_80496328:;
    cpu->gpr[3] = cpu->gpr[0] + cpu->gpr[30];   /* add r3, r0, r30 */
label_8049632C:;
    cpu->lr = 0x80496330u;   /* continuation of the call at 8049632C */
    return 0x80070D04u;
label_80496348:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r3,0(r31) */
label_8049634C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)56);   /* lwz r0,56(r3) */
label_80496350:;
    { u32 val_a = (u32)(cpu->gpr[29]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r29, r0 */
label_80496354:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80496320u;   /* loop yield: hand the head back */
        goto label_80496320;
    }   /* 12, 0, 0x80496320 */
label_80496358:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] + 4u;   /* addi r31,r31,4 */
label_8049635C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)92);   /* lwz r0,92(r27) */
label_80496360:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)88);   /* lwz r3,88(r27) */
label_80496364:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_80496368:;
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[0];   /* add r0, r3, r0 */
label_8049636C:;
    { u32 val_a = (u32)(cpu->gpr[31]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r31, r0 */
label_80496370:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x804962D0u;   /* loop yield: hand the head back */
        goto label_804962D0;
    }   /* 4, 2, 0x804962D0 */
label_80496374:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80496378:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)12; for (u32 k = 27u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 27u)); }   /* lmw r27, 12(r1) */
label_8049637C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_80496380:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80496384:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_80496388:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80496330(CPUState* cpu) {
    goto label_80496330;   /* the region is a graph: enter at the row's pc */
label_804962D0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_804962D4:;
    cpu->gpr[30] = 0u;   /* li r30,0 */
label_804962D8:;
    goto label_80496304;   /* b 0x80496304 */
label_804962DC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)40);   /* lwz r0,40(r3) */
label_804962E0:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_804962E4:;
    cpu->gpr[3] = cpu->gpr[0] + cpu->gpr[30];   /* add r3, r0, r30 */
label_804962E8:;
    cpu->lr = 0x804962ECu;   /* continuation of the call at 804962E8 */
    return 0x800709F4u;
label_80496304:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r3,0(r31) */
label_80496308:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)44);   /* lwz r0,44(r3) */
label_8049630C:;
    { u32 val_a = (u32)(cpu->gpr[29]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r29, r0 */
label_80496310:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x804962DCu;   /* loop yield: hand the head back */
        goto label_804962DC;
    }   /* 12, 0, 0x804962DC */
label_80496314:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_80496318:;
    cpu->gpr[30] = 0u;   /* li r30,0 */
label_8049631C:;
    goto label_80496348;   /* b 0x80496348 */
label_80496320:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)52);   /* lwz r0,52(r3) */
label_80496324:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_80496328:;
    cpu->gpr[3] = cpu->gpr[0] + cpu->gpr[30];   /* add r3, r0, r30 */
label_8049632C:;
    cpu->lr = 0x80496330u;   /* continuation of the call at 8049632C */
    return 0x80070D04u;
label_80496330:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80496334:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80496340;   /* 12, 2, 0x80496340 */
label_80496338:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r3,0(r31) */
label_8049633C:;
    goto label_80496378;   /* b 0x80496378 */
label_80496340:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 20u;   /* addi r30,r30,20 */
label_80496344:;
    cpu->gpr[29] = cpu->gpr[29] + 1u;   /* addi r29,r29,1 */
label_80496348:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r3,0(r31) */
label_8049634C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)56);   /* lwz r0,56(r3) */
label_80496350:;
    { u32 val_a = (u32)(cpu->gpr[29]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r29, r0 */
label_80496354:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80496320u;   /* loop yield: hand the head back */
        goto label_80496320;
    }   /* 12, 0, 0x80496320 */
label_80496358:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] + 4u;   /* addi r31,r31,4 */
label_8049635C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)92);   /* lwz r0,92(r27) */
label_80496360:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)88);   /* lwz r3,88(r27) */
label_80496364:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_80496368:;
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[0];   /* add r0, r3, r0 */
label_8049636C:;
    { u32 val_a = (u32)(cpu->gpr[31]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r31, r0 */
label_80496370:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x804962D0u;   /* loop yield: hand the head back */
        goto label_804962D0;
    }   /* 4, 2, 0x804962D0 */
label_80496374:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80496378:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)12; for (u32 k = 27u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 27u)); }   /* lmw r27, 12(r1) */
label_8049637C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_80496380:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80496384:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_80496388:;
    return cpu->lr;   /* blr */
}
