/* Port of atn_Model_drawNodes (0x8009E448, game_hud.c) - 2 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8009E448  tls_native_fn_8009E448  pc  none  yield:0x8009D58C,yield:0x8009E4C4,yield:0x8009E54C   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x8009E4AC  tls_native_fn_8009E4AC  pc  none  ret:-156,yield:0x8009D58C,yield:0x8009E4C4,yield:0x8009E54C   # piece 1 (returns the caller's lr from r1+-156 - 4 columns?)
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

u32 tls_native_fn_8009E448(CPUState* cpu) {
    goto label_8009E448;   /* the region is a graph: enter at the row's pc */
label_8009D58C:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-208; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -208(r1) */
label_8009D590:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8009D594:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)212, cpu->gpr[0]);   /* stw r0,212(r1) */
label_8009D598:;
    cpu->gpr[11] = cpu->gpr[1] + 192u;   /* addi r11,r1,192 */
label_8009D59C:;
    ppc_fp_available_inline(cpu, 0x8009D59C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)192, cpu->fpr[31]);   /* stfd f31,192(r1) */
label_8009D5A0:;
    ppc_fp_available_inline(cpu, 0x8009D5A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)200, false, 0u, false, 0x8009D5A0u);   /* psq_st f31, 200(r1), 0, 0 */
label_8009D5A4:;
    cpu->lr = 0x8009D5A8u;   /* continuation of the call at 8009D5A4 */
    return 0x80695EA0u;
label_8009E448:;
    cpu->downcount -= 20u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-48; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -48(r1) */
label_8009E44C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8009E450:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
label_8009E454:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)20; for (u32 k = 25u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 25u), cpu->gpr[k]); }   /* stmw r25, 20(r1) */
label_8009E458:;
    cpu->gpr[27] = cpu->gpr[3];   /* or r27, r3, r3 */
label_8009E45C:;
    cpu->gpr[30] = 1u;   /* li r30,1 */
label_8009E460:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r0,4(r3) */
label_8009E464:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000008u;   /* rlwinm r0,r0,0,28,28 */
label_8009E468:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 8 */
label_8009E46C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009E480;   /* 4, 2, 0x8009E480 */
label_8009E470:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_8009E474:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)260);   /* lwz r0,260(r3) */
label_8009E478:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009E47C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009E490;   /* 4, 2, 0x8009E490 */
label_8009E480:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_8009E484:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)316);   /* lwz r0,316(r3) */
label_8009E488:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009E48C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009E4B8;   /* 12, 2, 0x8009E4B8 */
label_8009E490:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)336);   /* lwz r0,336(r3) */
label_8009E494:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009E498:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009E4B8;   /* 12, 2, 0x8009E4B8 */
label_8009E49C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_8009E4A0:;
    cpu->gpr[4] = cpu->gpr[27] + 48u;   /* addi r4,r27,48 */
label_8009E4A4:;
    cpu->gpr[3] = cpu->gpr[3] + 1048u;   /* addi r3,r3,1048 */
label_8009E4A8:;
    cpu->lr = 0x8009E4ACu;   /* continuation of the call at 8009E4A8 */
    return 0x8004FF58u;
label_8009E4B8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_8009E4BC:;
    cpu->gpr[31] = 0u;   /* li r31,0 */
label_8009E4C0:;
    goto label_8009E580;   /* b 0x8009E580 */
label_8009E4C4:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)80);   /* lwz r3,80(r27) */
label_8009E4C8:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)12);   /* lwz r4,12(r27) */
label_8009E4CC:;
    cpu->gpr[0] = (u32)(s32)(s16)mem_read16(cpu, cpu->gpr[3] + cpu->gpr[31]);   /* lhax r0, r3, r31 */
label_8009E4D0:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)64);   /* lwz r5,64(r27) */
label_8009E4D4:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)72);   /* lwz r4,72(r4) */
label_8009E4D8:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_8009E4DC:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_8009E4E0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)68);   /* lwz r3,68(r27) */
label_8009E4E4:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[0]);   /* lwzx r28, r4, r0 */
label_8009E4E8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009E4FC;   /* 12, 2, 0x8009E4FC */
label_8009E4EC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lwz r0,24(r28) */
label_8009E4F0:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_8009E4F4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + cpu->gpr[0]);   /* lwzx r0, r5, r0 */
label_8009E4F8:;
    goto label_8009E500;   /* b 0x8009E500 */
label_8009E4FC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lwz r0,24(r28) */
label_8009E500:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lbzx r0, r3, r0 */
label_8009E504:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009E508:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009E578;   /* 12, 2, 0x8009E578 */
label_8009E50C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)72);   /* lwz r0,72(r27) */
label_8009E510:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009E514:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009E540;   /* 12, 2, 0x8009E540 */
label_8009E518:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)16);   /* lwz r3,16(r28) */
label_8009E51C:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lbz r0,0(r3) */
label_8009E520:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(111u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 111 */
label_8009E524:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009E578;   /* 4, 2, 0x8009E578 */
label_8009E528:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)1);   /* lbz r0,1(r3) */
label_8009E52C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(112u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 112 */
label_8009E530:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009E578;   /* 4, 2, 0x8009E578 */
label_8009E534:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)2);   /* lbz r0,2(r3) */
label_8009E538:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(95u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 95 */
label_8009E53C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009E578;   /* 4, 2, 0x8009E578 */
label_8009E540:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[25] = 0u;   /* li r25,0 */
label_8009E544:;
    cpu->gpr[26] = 0u;   /* li r26,0 */
label_8009E548:;
    goto label_8009E56C;   /* b 0x8009E56C */
label_8009E54C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)116);   /* lwz r0,116(r28) */
label_8009E550:;
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
label_8009E554:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_8009E558:;
    cpu->gpr[6] = cpu->gpr[30];   /* or r6, r30, r30 */
label_8009E55C:;
    cpu->gpr[5] = cpu->gpr[0] + cpu->gpr[26];   /* add r5, r0, r26 */
label_8009E560:;
    cpu->lr = 0x8009E564u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8009D58Cu;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_8009D58C;   /* INLINED: the callee cannot return, so its code is in this region */
label_8009E56C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)112);   /* lwz r0,112(r28) */
label_8009E570:;
    { s32 val_a = (s32)(cpu->gpr[25]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r25, r0 */
label_8009E574:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009E54Cu;   /* loop yield: hand the head back */
        goto label_8009E54C;
    }   /* 12, 0, 0x8009E54C */
label_8009E578:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] + 2u;   /* addi r31,r31,2 */
label_8009E57C:;
    cpu->gpr[29] = cpu->gpr[29] + 1u;   /* addi r29,r29,1 */
label_8009E580:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)84);   /* lwz r0,84(r27) */
label_8009E584:;
    { u32 val_a = (u32)(cpu->gpr[29]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r29, r0 */
label_8009E588:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009E4C4u;   /* loop yield: hand the head back */
        goto label_8009E4C4;
    }   /* 12, 0, 0x8009E4C4 */
label_8009E58C:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)20; for (u32 k = 25u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 25u)); }   /* lmw r25, 20(r1) */
label_8009E590:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_8009E594:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8009E598:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_8009E59C:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8009E4AC(CPUState* cpu) {
    goto label_8009E4AC;   /* the region is a graph: enter at the row's pc */
label_8009D58C:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-208; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -208(r1) */
label_8009D590:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8009D594:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)212, cpu->gpr[0]);   /* stw r0,212(r1) */
label_8009D598:;
    cpu->gpr[11] = cpu->gpr[1] + 192u;   /* addi r11,r1,192 */
label_8009D59C:;
    ppc_fp_available_inline(cpu, 0x8009D59C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)192, cpu->fpr[31]);   /* stfd f31,192(r1) */
label_8009D5A0:;
    ppc_fp_available_inline(cpu, 0x8009D5A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)200, false, 0u, false, 0x8009D5A0u);   /* psq_st f31, 200(r1), 0, 0 */
label_8009D5A4:;
    cpu->lr = 0x8009D5A8u;   /* continuation of the call at 8009D5A4 */
    return 0x80695EA0u;
label_8009E4AC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009E4B0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009E4B8;   /* 4, 2, 0x8009E4B8 */
label_8009E4B4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = 0u;   /* li r30,0 */
label_8009E4B8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_8009E4BC:;
    cpu->gpr[31] = 0u;   /* li r31,0 */
label_8009E4C0:;
    goto label_8009E580;   /* b 0x8009E580 */
label_8009E4C4:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)80);   /* lwz r3,80(r27) */
label_8009E4C8:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)12);   /* lwz r4,12(r27) */
label_8009E4CC:;
    cpu->gpr[0] = (u32)(s32)(s16)mem_read16(cpu, cpu->gpr[3] + cpu->gpr[31]);   /* lhax r0, r3, r31 */
label_8009E4D0:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)64);   /* lwz r5,64(r27) */
label_8009E4D4:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)72);   /* lwz r4,72(r4) */
label_8009E4D8:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_8009E4DC:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_8009E4E0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)68);   /* lwz r3,68(r27) */
label_8009E4E4:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[0]);   /* lwzx r28, r4, r0 */
label_8009E4E8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009E4FC;   /* 12, 2, 0x8009E4FC */
label_8009E4EC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lwz r0,24(r28) */
label_8009E4F0:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_8009E4F4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + cpu->gpr[0]);   /* lwzx r0, r5, r0 */
label_8009E4F8:;
    goto label_8009E500;   /* b 0x8009E500 */
label_8009E4FC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)24);   /* lwz r0,24(r28) */
label_8009E500:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lbzx r0, r3, r0 */
label_8009E504:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009E508:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009E578;   /* 12, 2, 0x8009E578 */
label_8009E50C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)72);   /* lwz r0,72(r27) */
label_8009E510:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009E514:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009E540;   /* 12, 2, 0x8009E540 */
label_8009E518:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)16);   /* lwz r3,16(r28) */
label_8009E51C:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lbz r0,0(r3) */
label_8009E520:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(111u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 111 */
label_8009E524:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009E578;   /* 4, 2, 0x8009E578 */
label_8009E528:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)1);   /* lbz r0,1(r3) */
label_8009E52C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(112u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 112 */
label_8009E530:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009E578;   /* 4, 2, 0x8009E578 */
label_8009E534:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)2);   /* lbz r0,2(r3) */
label_8009E538:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(95u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 95 */
label_8009E53C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009E578;   /* 4, 2, 0x8009E578 */
label_8009E540:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[25] = 0u;   /* li r25,0 */
label_8009E544:;
    cpu->gpr[26] = 0u;   /* li r26,0 */
label_8009E548:;
    goto label_8009E56C;   /* b 0x8009E56C */
label_8009E54C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)116);   /* lwz r0,116(r28) */
label_8009E550:;
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
label_8009E554:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_8009E558:;
    cpu->gpr[6] = cpu->gpr[30];   /* or r6, r30, r30 */
label_8009E55C:;
    cpu->gpr[5] = cpu->gpr[0] + cpu->gpr[26];   /* add r5, r0, r26 */
label_8009E560:;
    cpu->lr = 0x8009E564u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x8009D58Cu;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_8009D58C;   /* INLINED: the callee cannot return, so its code is in this region */
label_8009E56C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)112);   /* lwz r0,112(r28) */
label_8009E570:;
    { s32 val_a = (s32)(cpu->gpr[25]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r25, r0 */
label_8009E574:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009E54Cu;   /* loop yield: hand the head back */
        goto label_8009E54C;
    }   /* 12, 0, 0x8009E54C */
label_8009E578:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] + 2u;   /* addi r31,r31,2 */
label_8009E57C:;
    cpu->gpr[29] = cpu->gpr[29] + 1u;   /* addi r29,r29,1 */
label_8009E580:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)84);   /* lwz r0,84(r27) */
label_8009E584:;
    { u32 val_a = (u32)(cpu->gpr[29]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r29, r0 */
label_8009E588:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009E4C4u;   /* loop yield: hand the head back */
        goto label_8009E4C4;
    }   /* 12, 0, 0x8009E4C4 */
label_8009E58C:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)20; for (u32 k = 25u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 25u)); }   /* lmw r25, 20(r1) */
label_8009E590:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_8009E594:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8009E598:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_8009E59C:;
    return cpu->lr;   /* blr */
}
