/* Port of radar_addBlipEntry (0x800902C0, radar.c) - 3 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800902C0  tls_native_fn_800902C0  pc  none  selfdc   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x80090438  tls_native_fn_80090438  pc  none  ret:164,dyn   # piece 1 (returns the caller's lr from r1+164 - 4 columns?)
// PORT-ROW: 0x8009044C  tls_native_fn_8009044C  pc  none  ret:164,dyn   # piece 2 (returns the caller's lr from r1+164 - 4 columns?)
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

u32 tls_native_fn_800902C0(CPUState* cpu) {
    goto label_800902C0;   /* the region is a graph: enter at the row's pc */
label_800902C0:;
    cpu->downcount -= 27u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-160; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -160(r1) */
label_800902C4:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800902C8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)164, cpu->gpr[0]);   /* stw r0,164(r1) */
label_800902CC:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)136; for (u32 k = 26u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 26u), cpu->gpr[k]); }   /* stmw r26, 136(r1) */
label_800902D0:;
    cpu->gpr[31] = cpu->gpr[4];   /* or r31, r4, r4 */
label_800902D4:;
    cpu->gpr[29] = cpu->gpr[3] + 8u;   /* addi r29,r3,8 */
label_800902D8:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_800902DC:;
    cpu->gpr[26] = cpu->gpr[5];   /* or r26, r5, r5 */
label_800902E0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)80);   /* lwz r0,80(r3) */
label_800902E4:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 24);   /* mulli r0, r0, 24 */
label_800902E8:;
    cpu->gpr[4] = cpu->gpr[3] + cpu->gpr[0];   /* add r4, r3, r0 */
label_800902EC:;
    cpu->gpr[27] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)364);   /* lwz r27,364(r4) */
label_800902F0:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)376);   /* lwz r28,376(r4) */
label_800902F4:;
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r27, 0 */
label_800902F8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800904CC;   /* 12, 2, 0x800904CC */
label_800902FC:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80090300:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[0]);   /* stw r0,28(r1) */
label_80090304:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)184);   /* lwz r6,184(r3) */
label_80090308:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_8009030C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009032C;   /* 12, 2, 0x8009032C */
label_80090310:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[6]);   /* stw r6,28(r1) */
label_80090314:;
    cpu->gpr[4] = cpu->gpr[1] + 32u;   /* addi r4,r1,32 */
label_80090318:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8009031C:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)0);   /* lwz r12,0(r6) */
label_80090320:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80090324:;
    cpu->gpr[3] = cpu->gpr[3] + 188u;   /* addi r3,r3,188 */
label_80090328:;
    cpu->lr = 0x8009032Cu;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_8009032C:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)52);   /* lwz r5,52(r29) */
label_80090330:;
    cpu->gpr[4] = cpu->gpr[27];   /* or r4, r27, r27 */
label_80090334:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)212);   /* lwz r8,212(r30) */
label_80090338:;
    cpu->gpr[6] = cpu->gpr[28];   /* or r6, r28, r28 */
label_8009033C:;
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)204);   /* lwz r9,204(r30) */
label_80090340:;
    cpu->gpr[3] = cpu->gpr[1] + 48u;   /* addi r3,r1,48 */
label_80090344:;
    cpu->gpr[7] = cpu->gpr[1] + 28u;   /* addi r7,r1,28 */
label_80090348:;
    cpu->lr = 0x8009034Cu;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x800904E0u, &tls_cyc);   /* in-block call 0x800904E0 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8009034Cu))
        return 0x8009034Cu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8009034C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 tls_res = (u64)cpu->gpr[1] + (u64)(u32)(s32)28u;
      cpu->gpr[3] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r3, r1, 28 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[3]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80090350:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80090388;   /* 12, 2, 0x80090388 */
label_80090354:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r4,28(r1) */
label_80090358:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_8009035C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80090388;   /* 12, 2, 0x80090388 */
label_80090360:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r12,0(r4) */
label_80090364:;
    { s32 val_a = (s32)(cpu->gpr[12]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r12, 0 */
label_80090368:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80090380;   /* 12, 2, 0x80090380 */
label_8009036C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[3] + 4u;   /* addi r3,r3,4 */
label_80090370:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_80090374:;
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
label_80090378:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_8009037C:;
    cpu->lr = 0x80090380u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_80090380:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80090384:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[0]);   /* stw r0,28(r1) */
label_80090388:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)0);   /* lwz r6,0(r26) */
label_8009038C:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_80090390:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80090404;   /* 12, 2, 0x80090404 */
label_80090394:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80090398:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
label_8009039C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800903BC;   /* 12, 2, 0x800903BC */
label_800903A0:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[6]);   /* stw r6,8(r1) */
label_800903A4:;
    cpu->gpr[3] = cpu->gpr[26] + 4u;   /* addi r3,r26,4 */
label_800903A8:;
    cpu->gpr[4] = cpu->gpr[1] + 12u;   /* addi r4,r1,12 */
label_800903AC:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_800903B0:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)0);   /* lwz r12,0(r6) */
label_800903B4:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_800903B8:;
    cpu->lr = 0x800903BCu;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_800903BC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[1] + 48u;   /* addi r3,r1,48 */
label_800903C0:;
    cpu->gpr[4] = cpu->gpr[1] + 8u;   /* addi r4,r1,8 */
label_800903C4:;
    cpu->lr = 0x800903C8u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x80090584u, &tls_cyc);   /* in-block call 0x80090584 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x800903C8u))
        return 0x800903C8u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_800903C8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u64 tls_res = (u64)cpu->gpr[1] + (u64)(u32)(s32)8u;
      cpu->gpr[3] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r3, r1, 8 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[3]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800903CC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80090404;   /* 12, 2, 0x80090404 */
label_800903D0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r4,8(r1) */
label_800903D4:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_800903D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80090404;   /* 12, 2, 0x80090404 */
label_800903DC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r12,0(r4) */
label_800903E0:;
    { s32 val_a = (s32)(cpu->gpr[12]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r12, 0 */
label_800903E4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800903FC;   /* 12, 2, 0x800903FC */
label_800903E8:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[3] + 4u;   /* addi r3,r3,4 */
label_800903EC:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_800903F0:;
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
label_800903F4:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_800903F8:;
    cpu->lr = 0x800903FCu;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_800903FC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80090400:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
label_80090404:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)216);   /* lwz r4,216(r30) */
label_80090408:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_8009040C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80090424;   /* 12, 2, 0x80090424 */
label_80090410:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)232);   /* lwz r3,232(r30) */
label_80090414:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)224);   /* lwz r0,224(r30) */
label_80090418:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->gpr[0]);   /* stw r0,64(r1) */
label_8009041C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[4]);   /* stw r4,68(r1) */
label_80090420:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)60, cpu->gpr[3]);   /* stw r3,60(r1) */
label_80090424:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 0 */
label_80090428:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009043C;   /* 4, 2, 0x8009043C */
label_8009042C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_80090430:;
    cpu->gpr[3] = cpu->gpr[1] + 48u;   /* addi r3,r1,48 */
label_80090434:;
    cpu->lr = 0x80090438u;   /* continuation of the call at 80090434 */
    return 0x8009A584u;
label_8009043C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_80090440:;
    cpu->gpr[5] = cpu->gpr[31];   /* or r5, r31, r31 */
label_80090444:;
    cpu->gpr[3] = cpu->gpr[1] + 48u;   /* addi r3,r1,48 */
label_80090448:;
    cpu->lr = 0x8009044Cu;   /* continuation of the call at 80090448 */
    return 0x8009A5A8u;
label_800904CC:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)136; for (u32 k = 26u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 26u)); }   /* lmw r26, 136(r1) */
label_800904D0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)164);   /* lwz r0,164(r1) */
label_800904D4:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800904D8:;
    cpu->gpr[1] = cpu->gpr[1] + 160u;   /* addi r1,r1,160 */
label_800904DC:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80090438(CPUState* cpu) {
    goto label_80090438;   /* the region is a graph: enter at the row's pc */
label_80090438:;
    goto label_8009044C;   /* b 0x8009044C */
label_8009044C:;
    { u64 tls_res = (u64)cpu->gpr[1] + (u64)(u32)(s32)92u;
      cpu->gpr[3] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r3, r1, 92 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[3]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80090450:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009048C;   /* 12, 2, 0x8009048C */
label_80090454:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009048C;   /* 12, 2, 0x8009048C */
label_80090458:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)92);   /* lwz r4,92(r1) */
label_8009045C:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80090460:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009048C;   /* 12, 2, 0x8009048C */
label_80090464:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r12,0(r4) */
label_80090468:;
    { s32 val_a = (s32)(cpu->gpr[12]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r12, 0 */
label_8009046C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80090484;   /* 12, 2, 0x80090484 */
label_80090470:;
    cpu->gpr[3] = cpu->gpr[3] + 4u;   /* addi r3,r3,4 */
label_80090474:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_80090478:;
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
label_8009047C:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80090480:;
    cpu->lr = 0x80090484u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_80090484:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80090488:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)92, cpu->gpr[0]);   /* stw r0,92(r1) */
label_8009048C:;
    { u64 tls_res = (u64)cpu->gpr[1] + (u64)(u32)(s32)72u;
      cpu->gpr[3] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r3, r1, 72 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[3]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80090490:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800904CC;   /* 12, 2, 0x800904CC */
label_80090494:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800904CC;   /* 12, 2, 0x800904CC */
label_80090498:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lwz r4,72(r1) */
label_8009049C:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_800904A0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800904CC;   /* 12, 2, 0x800904CC */
label_800904A4:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r12,0(r4) */
label_800904A8:;
    { s32 val_a = (s32)(cpu->gpr[12]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r12, 0 */
label_800904AC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800904C4;   /* 12, 2, 0x800904C4 */
label_800904B0:;
    cpu->gpr[3] = cpu->gpr[3] + 4u;   /* addi r3,r3,4 */
label_800904B4:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_800904B8:;
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
label_800904BC:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_800904C0:;
    cpu->lr = 0x800904C4u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_800904C4:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800904C8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)72, cpu->gpr[0]);   /* stw r0,72(r1) */
label_800904CC:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)136; for (u32 k = 26u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 26u)); }   /* lmw r26, 136(r1) */
label_800904D0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)164);   /* lwz r0,164(r1) */
label_800904D4:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800904D8:;
    cpu->gpr[1] = cpu->gpr[1] + 160u;   /* addi r1,r1,160 */
label_800904DC:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8009044C(CPUState* cpu) {
    goto label_8009044C;   /* the region is a graph: enter at the row's pc */
label_8009044C:;
    { u64 tls_res = (u64)cpu->gpr[1] + (u64)(u32)(s32)92u;
      cpu->gpr[3] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r3, r1, 92 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[3]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80090450:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009048C;   /* 12, 2, 0x8009048C */
label_80090454:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009048C;   /* 12, 2, 0x8009048C */
label_80090458:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)92);   /* lwz r4,92(r1) */
label_8009045C:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80090460:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009048C;   /* 12, 2, 0x8009048C */
label_80090464:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r12,0(r4) */
label_80090468:;
    { s32 val_a = (s32)(cpu->gpr[12]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r12, 0 */
label_8009046C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80090484;   /* 12, 2, 0x80090484 */
label_80090470:;
    cpu->gpr[3] = cpu->gpr[3] + 4u;   /* addi r3,r3,4 */
label_80090474:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_80090478:;
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
label_8009047C:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80090480:;
    cpu->lr = 0x80090484u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_80090484:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80090488:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)92, cpu->gpr[0]);   /* stw r0,92(r1) */
label_8009048C:;
    { u64 tls_res = (u64)cpu->gpr[1] + (u64)(u32)(s32)72u;
      cpu->gpr[3] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r3, r1, 72 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[3]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80090490:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800904CC;   /* 12, 2, 0x800904CC */
label_80090494:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800904CC;   /* 12, 2, 0x800904CC */
label_80090498:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lwz r4,72(r1) */
label_8009049C:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_800904A0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800904CC;   /* 12, 2, 0x800904CC */
label_800904A4:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r12,0(r4) */
label_800904A8:;
    { s32 val_a = (s32)(cpu->gpr[12]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r12, 0 */
label_800904AC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800904C4;   /* 12, 2, 0x800904C4 */
label_800904B0:;
    cpu->gpr[3] = cpu->gpr[3] + 4u;   /* addi r3,r3,4 */
label_800904B4:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_800904B8:;
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
label_800904BC:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_800904C0:;
    cpu->lr = 0x800904C4u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_800904C4:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800904C8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)72, cpu->gpr[0]);   /* stw r0,72(r1) */
label_800904CC:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)136; for (u32 k = 26u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 26u)); }   /* lmw r26, 136(r1) */
label_800904D0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)164);   /* lwz r0,164(r1) */
label_800904D4:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800904D8:;
    cpu->gpr[1] = cpu->gpr[1] + 160u;   /* addi r1,r1,160 */
label_800904DC:;
    return cpu->lr;   /* blr */
}
