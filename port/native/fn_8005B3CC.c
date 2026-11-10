/* Port of talk_parseQuotedString (0x8005B3CC, game_talk.c) - 2 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8005B3CC  tls_native_fn_8005B3CC  pc  none  0x80006648	0x8005B3F0   # piece 0
// PORT-ROW: 0x8005B3F0  tls_native_fn_8005B3F0  pc  none  ret:20,yield:0x8005B404,yield:0x8005B54C,yield:0x8005B558,yield:0x8005B5B8   # piece 1 (returns the caller's lr from r1+20 - 4 columns?)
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

u32 tls_native_fn_8005B3CC(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1536u;   /* li r5,1536 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
    cpu->gpr[3] = cpu->gpr[3] + 16u;   /* addi r3,r3,16 */
    cpu->lr = 0x8005B3F0u;
    return 0x80006648u;
}

u32 tls_native_fn_8005B3F0(CPUState* cpu) {
    goto label_8005B3F0;   /* the region is a graph: enter at the row's pc */
label_8005B3F0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)12);   /* lwz r5,12(r31) */
label_8005B3F4:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8005B3F8:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_8005B3FC:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_8005B400:;
    goto label_8005B508;   /* b 0x8005B508 */
label_8005B404:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8005B408:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8005B484;   /* 12, 2, 0x8005B484 */
label_8005B40C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r6,4(r31) */
label_8005B410:;
    cpu->gpr[8] = mem_read8(cpu, cpu->gpr[6] + cpu->gpr[5]);   /* lbzx r8, r6, r5 */
label_8005B414:;
    cpu->gpr[7] = cpu->gpr[6] + cpu->gpr[5];   /* add r7, r6, r5 */
label_8005B418:;
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(34u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r8, 34 */
label_8005B41C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8005B448;   /* 4, 2, 0x8005B448 */
label_8005B420:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[7] + (u32)(s32)1);   /* lbz r6,1(r7) */
label_8005B424:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(34u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 34 */
label_8005B428:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8005B440;   /* 4, 2, 0x8005B440 */
label_8005B42C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[31] + cpu->gpr[4];   /* add r6, r31, r4 */
label_8005B430:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_8005B434:;
    mem_write8(cpu, cpu->gpr[6] + (u32)(s32)16, (u8)cpu->gpr[8]);   /* stb r8,16(r6) */
label_8005B438:;
    cpu->gpr[5] = cpu->gpr[5] + 1u;   /* addi r5,r5,1 */
label_8005B43C:;
    goto label_8005B504;   /* b 0x8005B504 */
label_8005B440:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8005B444:;
    goto label_8005B504;   /* b 0x8005B504 */
label_8005B448:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[31] + cpu->gpr[4];   /* add r6, r31, r4 */
label_8005B44C:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_8005B450:;
    mem_write8(cpu, cpu->gpr[6] + (u32)(s32)16, (u8)cpu->gpr[8]);   /* stb r8,16(r6) */
label_8005B454:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r7,4(r31) */
label_8005B458:;
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[7] + cpu->gpr[5]);   /* lbzx r6, r7, r5 */
label_8005B45C:;
    cpu->gpr[6] = cpu->gpr[6] + 128u;   /* addi r6,r6,128 */
label_8005B460:;
    cpu->gpr[6] = cpu->gpr[6] & 0x000000FFu;   /* rlwinm r6,r6,0,24,31 */
label_8005B464:;
    { u32 val_a = (u32)(cpu->gpr[6]); u32 val_b = (u32)(31u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r6, 0x001F */
label_8005B468:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_8005B504;   /* 12, 1, 0x8005B504 */
label_8005B46C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[5] + 1u;   /* addi r5,r5,1 */
label_8005B470:;
    cpu->gpr[6] = cpu->gpr[31] + cpu->gpr[4];   /* add r6, r31, r4 */
label_8005B474:;
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[7] + cpu->gpr[5]);   /* lbzx r7, r7, r5 */
label_8005B478:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_8005B47C:;
    mem_write8(cpu, cpu->gpr[6] + (u32)(s32)16, (u8)cpu->gpr[7]);   /* stb r7,16(r6) */
label_8005B480:;
    goto label_8005B504;   /* b 0x8005B504 */
label_8005B484:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r6,4(r31) */
label_8005B488:;
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[6] + cpu->gpr[5]);   /* lbzx r7, r6, r5 */
label_8005B48C:;
    cpu->gpr[6] = (u32)(s32)(s8)cpu->gpr[7];   /* extsb r6, r7 */
label_8005B490:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(34u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 34 */
label_8005B494:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8005B4A0;   /* 4, 2, 0x8005B4A0 */
label_8005B498:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8005B49C:;
    goto label_8005B504;   /* b 0x8005B504 */
label_8005B4A0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(44u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 44 */
label_8005B4A4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8005B4B8;   /* 4, 2, 0x8005B4B8 */
label_8005B4A8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[5] + 1u;   /* addi r0,r5,1 */
label_8005B4AC:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r31) */
label_8005B4B0:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8005B4B4:;
    goto label_8005B514;   /* b 0x8005B514 */
label_8005B4B8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(13u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 13 */
label_8005B4BC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8005B4CC;   /* 4, 2, 0x8005B4CC */
label_8005B4C0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)12, cpu->gpr[5]);   /* stw r5,12(r31) */
label_8005B4C4:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8005B4C8:;
    goto label_8005B514;   /* b 0x8005B514 */
label_8005B4CC:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[31] + cpu->gpr[4];   /* add r6, r31, r4 */
label_8005B4D0:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_8005B4D4:;
    mem_write8(cpu, cpu->gpr[6] + (u32)(s32)16, (u8)cpu->gpr[7]);   /* stb r7,16(r6) */
label_8005B4D8:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r7,4(r31) */
label_8005B4DC:;
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[7] + cpu->gpr[5]);   /* lbzx r6, r7, r5 */
label_8005B4E0:;
    cpu->gpr[6] = cpu->gpr[6] + 128u;   /* addi r6,r6,128 */
label_8005B4E4:;
    cpu->gpr[6] = cpu->gpr[6] & 0x000000FFu;   /* rlwinm r6,r6,0,24,31 */
label_8005B4E8:;
    { u32 val_a = (u32)(cpu->gpr[6]); u32 val_b = (u32)(31u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r6, 0x001F */
label_8005B4EC:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_8005B504;   /* 12, 1, 0x8005B504 */
label_8005B4F0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[5] + 1u;   /* addi r5,r5,1 */
label_8005B4F4:;
    cpu->gpr[6] = cpu->gpr[31] + cpu->gpr[4];   /* add r6, r31, r4 */
label_8005B4F8:;
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[7] + cpu->gpr[5]);   /* lbzx r7, r7, r5 */
label_8005B4FC:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_8005B500:;
    mem_write8(cpu, cpu->gpr[6] + (u32)(s32)16, (u8)cpu->gpr[7]);   /* stb r7,16(r6) */
label_8005B504:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[5] + 1u;   /* addi r5,r5,1 */
label_8005B508:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)8);   /* lwz r6,8(r31) */
label_8005B50C:;
    { u32 val_a = (u32)(cpu->gpr[5]); u32 val_b = (u32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r5, r6 */
label_8005B510:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8005B404u;   /* loop yield: hand the head back */
        goto label_8005B404;
    }   /* 12, 0, 0x8005B404 */
label_8005B514:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8005B518:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8005B534;   /* 12, 2, 0x8005B534 */
label_8005B51C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)12);   /* lwz r0,12(r31) */
label_8005B520:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)8);   /* lwz r3,8(r31) */
label_8005B524:;
    cpu->gpr[0] = cpu->gpr[4] + cpu->gpr[0];   /* add r0, r4, r0 */
label_8005B528:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r3 */
label_8005B52C:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8005B534;   /* 12, 0, 0x8005B534 */
label_8005B530:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)12, cpu->gpr[3]);   /* stw r3,12(r31) */
label_8005B534:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)1584);   /* lwz r0,1584(r31) */
label_8005B538:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8005B53C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8005B5E0;   /* 12, 2, 0x8005B5E0 */
label_8005B540:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_8005B544:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_8005B548:;
    goto label_8005B594;   /* b 0x8005B594 */
label_8005B54C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = (u32)(s32)(s8)cpu->gpr[3];   /* extsb r4, r3 */
label_8005B550:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8005B554:;
    goto label_8005B570;   /* b 0x8005B570 */
label_8005B558:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[3];   /* extsb r0, r3 */
label_8005B55C:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r0 */
label_8005B560:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8005B56C;   /* 4, 2, 0x8005B56C */
label_8005B564:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8005B568:;
    goto label_8005B584;   /* b 0x8005B584 */
label_8005B56C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[5] + 1u;   /* addi r5,r5,1 */
label_8005B570:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31] + cpu->gpr[5];   /* add r3, r31, r5 */
label_8005B574:;
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)1552);   /* lbz r3,1552(r3) */
label_8005B578:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[3];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8005B57C:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8005B558u;   /* loop yield: hand the head back */
        goto label_8005B558;
    }   /* 4, 2, 0x8005B558 */
label_8005B580:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8005B584:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8005B588:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8005B5A4;   /* 12, 2, 0x8005B5A4 */
label_8005B58C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[7] + 1u;   /* addi r7,r7,1 */
label_8005B590:;
    cpu->gpr[6] = cpu->gpr[6] + 1u;   /* addi r6,r6,1 */
label_8005B594:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31] + cpu->gpr[6];   /* add r3, r31, r6 */
label_8005B598:;
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lbz r3,16(r3) */
label_8005B59C:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[3];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8005B5A0:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8005B54Cu;   /* loop yield: hand the head back */
        goto label_8005B54C;
    }   /* 4, 2, 0x8005B54C */
label_8005B5A4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_8005B5A8:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8005B5E0;   /* 4, 1, 0x8005B5E0 */
label_8005B5AC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[31] + cpu->gpr[7];   /* add r5, r31, r7 */
label_8005B5B0:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_8005B5B4:;
    cpu->downcount -= 3u; goto label_8005B5C8;   /* b 0x8005B5C8 */
label_8005B5B8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31] + cpu->gpr[4];   /* add r3, r31, r4 */
label_8005B5BC:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_8005B5C0:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)16, (u8)cpu->gpr[6]);   /* stb r6,16(r3) */
label_8005B5C4:;
    cpu->gpr[5] = cpu->gpr[5] + 1u;   /* addi r5,r5,1 */
label_8005B5C8:;
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[5] + (u32)(s32)16);   /* lbz r6,16(r5) */
label_8005B5CC:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[6];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8005B5D0:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8005B5B8u;   /* loop yield: hand the head back */
        goto label_8005B5B8;
    }   /* 4, 2, 0x8005B5B8 */
label_8005B5D4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31] + cpu->gpr[4];   /* add r3, r31, r4 */
label_8005B5D8:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8005B5DC:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)16, (u8)cpu->gpr[0]);   /* stb r0,16(r3) */
label_8005B5E0:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31] + 16u;   /* addi r3,r31,16 */
label_8005B5E4:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
label_8005B5E8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
label_8005B5EC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8005B5F0:;
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
label_8005B5F4:;
    return cpu->lr;   /* blr */
}
