/* Port of bloom_renderExtractPass (0x800D4280, recomp/native/800D4280_bloom_renderExtractPass.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800D4280  tls_native_fn_800D4280  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_800D4280(CPUState* cpu) {
    goto label_800D4280;   /* the region is a graph: enter at the row's pc */
label_800D4280:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
label_800D4284:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800D4288:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_800D428C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
label_800D4290:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[31]);   /* stw r31,28(r1) */
label_800D4294:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[30]);   /* stw r30,24(r1) */
label_800D4298:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[29]);   /* stw r29,20(r1) */
label_800D429C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[28]);   /* stw r28,16(r1) */
label_800D42A0:;
    cpu->gpr[28] = cpu->gpr[3];   /* or r28, r3, r3 */
label_800D42A4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)56);   /* lwz r0,56(r3) */
label_800D42A8:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm r0,r0,0,30,30 */
label_800D42AC:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_800D42B0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D42BC;   /* 12, 2, 0x800D42BC */
label_800D42B4:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800D42B8:;
    goto label_800D4538;   /* b 0x800D4538 */
label_800D42BC:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)24);   /* lwz r31,24(r3) */
label_800D42C0:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 0 */
label_800D42C4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D43F4;   /* 12, 2, 0x800D43F4 */
label_800D42C8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D42D4;   /* 12, 2, 0x800D42D4 */
label_800D42CC:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_800D42D0:;
    tls_native_guest_call(cpu, 0x800D56C4u);   /* in-block call 0x800D56C4 */
label_800D42D4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)56);   /* lwz r0,56(r31) */
label_800D42D8:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800D42DC:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm r0,r0,0,30,30 */
label_800D42E0:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_800D42E4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D42F0;   /* 12, 2, 0x800D42F0 */
label_800D42E8:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800D42EC:;
    goto label_800D43F0;   /* b 0x800D43F0 */
label_800D42F0:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)24);   /* lwz r30,24(r31) */
label_800D42F4:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 0 */
label_800D42F8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D436C;   /* 12, 2, 0x800D436C */
label_800D42FC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D4308;   /* 12, 2, 0x800D4308 */
label_800D4300:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_800D4304:;
    tls_native_guest_call(cpu, 0x800D56C4u);   /* in-block call 0x800D56C4 */
label_800D4308:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)56);   /* lwz r0,56(r30) */
label_800D430C:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800D4310:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm r0,r0,0,30,30 */
label_800D4314:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_800D4318:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D4324;   /* 12, 2, 0x800D4324 */
label_800D431C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800D4320:;
    goto label_800D436C;   /* b 0x800D436C */
label_800D4324:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)24);   /* lwz r29,24(r30) */
label_800D4328:;
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_800D432C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D4344;   /* 12, 2, 0x800D4344 */
label_800D4330:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D433C;   /* 12, 2, 0x800D433C */
label_800D4334:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_800D4338:;
    tls_native_guest_call(cpu, 0x800D56C4u);   /* in-block call 0x800D56C4 */
label_800D433C:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_800D4340:;
    tls_native_guest_call(cpu, 0x800D4280u);   /* in-block call 0x800D4280 */
label_800D4344:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800D4348:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D436C;   /* 12, 2, 0x800D436C */
label_800D434C:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)28);   /* lwz r29,28(r30) */
label_800D4350:;
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_800D4354:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D436C;   /* 12, 2, 0x800D436C */
label_800D4358:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D4364;   /* 12, 2, 0x800D4364 */
label_800D435C:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_800D4360:;
    tls_native_guest_call(cpu, 0x800D56C4u);   /* in-block call 0x800D56C4 */
label_800D4364:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_800D4368:;
    tls_native_guest_call(cpu, 0x800D4280u);   /* in-block call 0x800D4280 */
label_800D436C:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800D4370:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D43F0;   /* 12, 2, 0x800D43F0 */
label_800D4374:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)28);   /* lwz r29,28(r31) */
label_800D4378:;
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_800D437C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D43F0;   /* 12, 2, 0x800D43F0 */
label_800D4380:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D438C;   /* 12, 2, 0x800D438C */
label_800D4384:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_800D4388:;
    tls_native_guest_call(cpu, 0x800D56C4u);   /* in-block call 0x800D56C4 */
label_800D438C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)56);   /* lwz r0,56(r29) */
label_800D4390:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800D4394:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm r0,r0,0,30,30 */
label_800D4398:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_800D439C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D43A8;   /* 12, 2, 0x800D43A8 */
label_800D43A0:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800D43A4:;
    goto label_800D43F0;   /* b 0x800D43F0 */
label_800D43A8:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r30,24(r29) */
label_800D43AC:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 0 */
label_800D43B0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D43C8;   /* 12, 2, 0x800D43C8 */
label_800D43B4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D43C0;   /* 12, 2, 0x800D43C0 */
label_800D43B8:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_800D43BC:;
    tls_native_guest_call(cpu, 0x800D56C4u);   /* in-block call 0x800D56C4 */
label_800D43C0:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_800D43C4:;
    tls_native_guest_call(cpu, 0x800D4280u);   /* in-block call 0x800D4280 */
label_800D43C8:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800D43CC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D43F0;   /* 12, 2, 0x800D43F0 */
label_800D43D0:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)28);   /* lwz r29,28(r29) */
label_800D43D4:;
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_800D43D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D43F0;   /* 12, 2, 0x800D43F0 */
label_800D43DC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D43E8;   /* 12, 2, 0x800D43E8 */
label_800D43E0:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_800D43E4:;
    tls_native_guest_call(cpu, 0x800D56C4u);   /* in-block call 0x800D56C4 */
label_800D43E8:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_800D43EC:;
    tls_native_guest_call(cpu, 0x800D4280u);   /* in-block call 0x800D4280 */
label_800D43F0:;
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
label_800D43F4:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_800D43F8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D4534;   /* 12, 2, 0x800D4534 */
label_800D43FC:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)28);   /* lwz r29,28(r28) */
label_800D4400:;
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_800D4404:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D4534;   /* 12, 2, 0x800D4534 */
label_800D4408:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D4414;   /* 12, 2, 0x800D4414 */
label_800D440C:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_800D4410:;
    tls_native_guest_call(cpu, 0x800D56C4u);   /* in-block call 0x800D56C4 */
label_800D4414:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)56);   /* lwz r0,56(r29) */
label_800D4418:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800D441C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm r0,r0,0,30,30 */
label_800D4420:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_800D4424:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D4430;   /* 12, 2, 0x800D4430 */
label_800D4428:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800D442C:;
    goto label_800D4530;   /* b 0x800D4530 */
label_800D4430:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r30,24(r29) */
label_800D4434:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 0 */
label_800D4438:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D44AC;   /* 12, 2, 0x800D44AC */
label_800D443C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D4448;   /* 12, 2, 0x800D4448 */
label_800D4440:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_800D4444:;
    tls_native_guest_call(cpu, 0x800D56C4u);   /* in-block call 0x800D56C4 */
label_800D4448:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)56);   /* lwz r0,56(r30) */
label_800D444C:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800D4450:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm r0,r0,0,30,30 */
label_800D4454:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_800D4458:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D4464;   /* 12, 2, 0x800D4464 */
label_800D445C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800D4460:;
    goto label_800D44AC;   /* b 0x800D44AC */
label_800D4464:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)24);   /* lwz r31,24(r30) */
label_800D4468:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 0 */
label_800D446C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D4484;   /* 12, 2, 0x800D4484 */
label_800D4470:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D447C;   /* 12, 2, 0x800D447C */
label_800D4474:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_800D4478:;
    tls_native_guest_call(cpu, 0x800D56C4u);   /* in-block call 0x800D56C4 */
label_800D447C:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_800D4480:;
    tls_native_guest_call(cpu, 0x800D4280u);   /* in-block call 0x800D4280 */
label_800D4484:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800D4488:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D44AC;   /* 12, 2, 0x800D44AC */
label_800D448C:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)28);   /* lwz r30,28(r30) */
label_800D4490:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 0 */
label_800D4494:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D44AC;   /* 12, 2, 0x800D44AC */
label_800D4498:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D44A4;   /* 12, 2, 0x800D44A4 */
label_800D449C:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_800D44A0:;
    tls_native_guest_call(cpu, 0x800D56C4u);   /* in-block call 0x800D56C4 */
label_800D44A4:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_800D44A8:;
    tls_native_guest_call(cpu, 0x800D4280u);   /* in-block call 0x800D4280 */
label_800D44AC:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800D44B0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D4530;   /* 12, 2, 0x800D4530 */
label_800D44B4:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)28);   /* lwz r29,28(r29) */
label_800D44B8:;
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_800D44BC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D4530;   /* 12, 2, 0x800D4530 */
label_800D44C0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D44CC;   /* 12, 2, 0x800D44CC */
label_800D44C4:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_800D44C8:;
    tls_native_guest_call(cpu, 0x800D56C4u);   /* in-block call 0x800D56C4 */
label_800D44CC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)56);   /* lwz r0,56(r29) */
label_800D44D0:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800D44D4:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm r0,r0,0,30,30 */
label_800D44D8:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_800D44DC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D44E8;   /* 12, 2, 0x800D44E8 */
label_800D44E0:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800D44E4:;
    goto label_800D4530;   /* b 0x800D4530 */
label_800D44E8:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r30,24(r29) */
label_800D44EC:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 0 */
label_800D44F0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D4508;   /* 12, 2, 0x800D4508 */
label_800D44F4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D4500;   /* 12, 2, 0x800D4500 */
label_800D44F8:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_800D44FC:;
    tls_native_guest_call(cpu, 0x800D56C4u);   /* in-block call 0x800D56C4 */
label_800D4500:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_800D4504:;
    tls_native_guest_call(cpu, 0x800D4280u);   /* in-block call 0x800D4280 */
label_800D4508:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800D450C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D4530;   /* 12, 2, 0x800D4530 */
label_800D4510:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)28);   /* lwz r29,28(r29) */
label_800D4514:;
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_800D4518:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D4530;   /* 12, 2, 0x800D4530 */
label_800D451C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800D4528;   /* 12, 2, 0x800D4528 */
label_800D4520:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_800D4524:;
    tls_native_guest_call(cpu, 0x800D56C4u);   /* in-block call 0x800D56C4 */
label_800D4528:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_800D452C:;
    tls_native_guest_call(cpu, 0x800D4280u);   /* in-block call 0x800D4280 */
label_800D4530:;
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
label_800D4534:;
    cpu->gpr[3] = cpu->gpr[4];   /* or r3, r4, r4 */
label_800D4538:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_800D453C:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_800D4540:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_800D4544:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_800D4548:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r28,16(r1) */
label_800D454C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800D4550:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_800D4554:;
    return cpu->lr;   /* blr */
}
