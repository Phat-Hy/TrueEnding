/* Port of atn_Model_drawMeshNode (0x8009D58C, game_reticle.c) - 9 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8009D58C  tls_native_fn_8009D58C  pc  none  0x80695EA0	0x8009D5A8   # piece 0
// PORT-ROW: 0x8009D5A8  tls_native_fn_8009D5A8  pc  none   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x8009D62C  tls_native_fn_8009D62C  pc  none   # piece 2 (returns cpu->lr)
// PORT-ROW: 0x8009D8C0  tls_native_fn_8009D8C0  pc  none   # piece 3 (returns cpu->lr)
// PORT-ROW: 0x8009D930  tls_native_fn_8009D930  pc  none  0x800BC438	0x8009D9B0   # piece 4
// PORT-ROW: 0x8009D9B0  tls_native_fn_8009D9B0  pc  none   # piece 5 (returns cpu->lr)
// PORT-ROW: 0x8009DA18  tls_native_fn_8009DA18  pc  none   # piece 6 (returns cpu->lr)
// PORT-ROW: 0x8009DA40  tls_native_fn_8009DA40  pc  none   # piece 7 (returns cpu->lr)
// PORT-ROW: 0x8009DCD0  tls_native_fn_8009DCD0  pc  none  ret:212   # piece 8 (returns the caller's lr from r1+212 - 4 columns?)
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

u32 tls_native_fn_8009D58C(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-208; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -208(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)212, cpu->gpr[0]);   /* stw r0,212(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 192u;   /* addi r11,r1,192 */
    ppc_fp_available_inline(cpu, 0x8009D59C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)192, cpu->fpr[31]);   /* stfd f31,192(r1) */
    ppc_fp_available_inline(cpu, 0x8009D5A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)200, false, 0u, false, 0x8009D5A0u);   /* psq_st f31, 200(r1), 0, 0 */
    cpu->lr = 0x8009D5A8u;
    return 0x80695EA0u;
}

u32 tls_native_fn_8009D5A8(CPUState* cpu) {
    goto label_8009D5A8;   /* the region is a graph: enter at the row's pc */
label_8009D5A8:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)36);   /* lwz r4,36(r3) */
label_8009D5AC:;
    cpu->gpr[24] = cpu->gpr[3];   /* or r24, r3, r3 */
label_8009D5B0:;
    cpu->gpr[25] = cpu->gpr[5];   /* or r25, r5, r5 */
label_8009D5B4:;
    cpu->gpr[29] = cpu->gpr[6];   /* or r29, r6, r6 */
label_8009D5B8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r0,0(r4) */
label_8009D5BC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009D5C0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D5D8;   /* 12, 2, 0x8009D5D8 */
label_8009D5C4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r0,0(r5) */
label_8009D5C8:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r4,4(r4) */
label_8009D5CC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_8009D5D0:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[0]);   /* lwzx r4, r4, r0 */
label_8009D5D4:;
    goto label_8009D5DC;   /* b 0x8009D5DC */
label_8009D5D8:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r4,0(r5) */
label_8009D5DC:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r6,12(r3) */
label_8009D5E0:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_8009D5E4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)4);   /* lwz r0,4(r5) */
label_8009D5E8:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)64);   /* lwz r5,64(r6) */
label_8009D5EC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_8009D5F0:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[5] + cpu->gpr[0]);   /* lwzx r28, r5, r0 */
label_8009D5F4:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8009D624;   /* 12, 0, 0x8009D624 */
label_8009D5F8:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)76);   /* lwz r5,76(r3) */
label_8009D5FC:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_8009D600:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D610;   /* 12, 2, 0x8009D610 */
label_8009D604:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[5] + cpu->gpr[4]);   /* lbzx r0, r5, r4 */
label_8009D608:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009D60C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DCC0;   /* 12, 2, 0x8009DCC0 */
label_8009D610:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)32);   /* lwz r3,32(r3) */
label_8009D614:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r4, 2, 0, 29 */
label_8009D618:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r3,4(r3) */
label_8009D61C:;
    cpu->gpr[27] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lwzx r27, r3, r0 */
label_8009D620:;
    goto label_8009D630;   /* b 0x8009D630 */
label_8009D624:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26336);   /* lwz r3,-26336(r13) */
label_8009D628:;
    cpu->lr = 0x8009D62Cu;   /* continuation of the call at 8009D628 */
    return 0x800C607Cu;
label_8009D630:;
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r27, 0 */
label_8009D634:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DCC0;   /* 12, 2, 0x8009DCC0 */
label_8009D638:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[13] + (u32)(s32)-26519);   /* lbz r0,-26519(r13) */
label_8009D63C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009D640:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D654;   /* 12, 2, 0x8009D654 */
label_8009D644:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[27] + (u32)(s32)72);   /* lbz r0,72(r27) */
label_8009D648:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm r0,r0,0,30,30 */
label_8009D64C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_8009D650:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DCC0;   /* 4, 2, 0x8009DCC0 */
label_8009D654:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r5,-26380(r13) */
label_8009D658:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[13] + (u32)(s32)-26384);   /* lbz r0,-26384(r13) */
label_8009D65C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)760);   /* lwz r3,760(r5) */
label_8009D660:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009D664:;
    cpu->gpr[4] = mem_read8(cpu, cpu->gpr[27] + (u32)(s32)73);   /* lbz r4,73(r27) */
label_8009D668:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r3, 2, 0, 29 */
label_8009D66C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + cpu->gpr[0]);   /* lwzx r3, r5, r0 */
label_8009D670:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009D684;   /* 4, 2, 0x8009D684 */
label_8009D674:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r0,12(r3) */
label_8009D678:;
    cpu->gpr[0] = cpu->gpr[4] & cpu->gpr[0];   /* and r0, r4, r0 */
label_8009D67C:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r0 */
label_8009D680:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DCC0;   /* 4, 2, 0x8009DCC0 */
label_8009D684:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)20);   /* lwz r0,20(r28) */
label_8009D688:;
    cpu->gpr[26] = 0u;   /* li r26,0 */
label_8009D68C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4294967295u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, -1 */
label_8009D690:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009D698;   /* 4, 2, 0x8009D698 */
label_8009D694:;
    cpu->gpr[26] = cpu->gpr[26] | 0x00000001u;   /* ori r26, r26, 0x0001 */
label_8009D698:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r5,-26392(r13) */
label_8009D69C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)328);   /* lwz r0,328(r5) */
label_8009D6A0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009D6A4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D6B0;   /* 12, 2, 0x8009D6B0 */
label_8009D6A8:;
    cpu->gpr[26] = cpu->gpr[26] | 0x00000004u;   /* ori r26, r26, 0x0004 */
label_8009D6AC:;
    goto label_8009D764;   /* b 0x8009D764 */
label_8009D6B0:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)4);   /* lwz r4,4(r24) */
label_8009D6B4:;
    cpu->gpr[0] = cpu->gpr[4] & 0x00000008u;   /* rlwinm r0,r4,0,28,28 */
label_8009D6B8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 8 */
label_8009D6BC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009D6CC;   /* 4, 2, 0x8009D6CC */
label_8009D6C0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)260);   /* lwz r0,260(r5) */
label_8009D6C4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009D6C8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009D6D8;   /* 4, 2, 0x8009D6D8 */
label_8009D6CC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)316);   /* lwz r0,316(r5) */
label_8009D6D0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009D6D4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D748;   /* 12, 2, 0x8009D748 */
label_8009D6D8:;
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_8009D6DC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D734;   /* 12, 2, 0x8009D734 */
label_8009D6E0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)388);   /* lwz r0,388(r5) */
label_8009D6E4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009D6E8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D6F4;   /* 12, 2, 0x8009D6F4 */
label_8009D6EC:;
    cpu->gpr[26] = cpu->gpr[26] | 0x00000002u;   /* ori r26, r26, 0x0002 */
label_8009D6F0:;
    goto label_8009D734;   /* b 0x8009D734 */
label_8009D6F4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)392);   /* lwz r0,392(r5) */
label_8009D6F8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009D6FC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D708;   /* 12, 2, 0x8009D708 */
label_8009D700:;
    cpu->gpr[26] = cpu->gpr[26] | 0x00000010u;   /* ori r26, r26, 0x0010 */
label_8009D704:;
    goto label_8009D734;   /* b 0x8009D734 */
label_8009D708:;
    cpu->gpr[4] = cpu->gpr[4] & 0x00008000u;   /* rlwinm r4,r4,0,16,16 */
label_8009D70C:;
    cpu->gpr[0] = cpu->gpr[4] + 0x00000000u;   /* addis r0,r4,0 */
label_8009D710:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(32768u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x8000 */
label_8009D714:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D728;   /* 12, 2, 0x8009D728 */
label_8009D718:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[27] + (u32)(s32)72);   /* lbz r0,72(r27) */
label_8009D71C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000001u;   /* rlwinm r0,r0,0,31,31 */
label_8009D720:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0001 */
label_8009D724:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009D730;   /* 4, 2, 0x8009D730 */
label_8009D728:;
    cpu->gpr[26] = cpu->gpr[26] | 0x00000010u;   /* ori r26, r26, 0x0010 */
label_8009D72C:;
    goto label_8009D734;   /* b 0x8009D734 */
label_8009D730:;
    cpu->gpr[26] = cpu->gpr[26] | 0x00000002u;   /* ori r26, r26, 0x0002 */
label_8009D734:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)308);   /* lwz r0,308(r5) */
label_8009D738:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009D73C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D764;   /* 12, 2, 0x8009D764 */
label_8009D740:;
    cpu->gpr[26] = cpu->gpr[26] & 0xFFFFFFFDu;   /* rlwinm r26,r26,0,31,29 */
label_8009D744:;
    goto label_8009D764;   /* b 0x8009D764 */
label_8009D748:;
    cpu->gpr[0] = cpu->gpr[4] & 0x00000100u;   /* rlwinm r0,r4,0,23,23 */
label_8009D74C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(256u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 256 */
label_8009D750:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009D764;   /* 4, 2, 0x8009D764 */
label_8009D754:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)324);   /* lwz r0,324(r5) */
label_8009D758:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009D75C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D764;   /* 12, 2, 0x8009D764 */
label_8009D760:;
    cpu->gpr[26] = cpu->gpr[26] | 0x00000004u;   /* ori r26, r26, 0x0004 */
label_8009D764:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)760);   /* lwz r0,760(r5) */
label_8009D768:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009D76C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D85C;   /* 12, 2, 0x8009D85C */
label_8009D770:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)132);   /* lwz r7,132(r24) */
label_8009D774:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_8009D778:;
    cpu->gpr[6] = 1u;   /* li r6,1 */
label_8009D77C:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_8009D780:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)200);   /* lwz r8,200(r7) */
label_8009D784:;
    cpu->gpr[0] = cpu->gpr[8] & 0x00000001u;   /* rlwinm r0,r8,0,31,31 */
label_8009D788:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0001 */
label_8009D78C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009D7A4;   /* 4, 2, 0x8009D7A4 */
label_8009D790:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)4);   /* lwz r0,4(r24) */
label_8009D794:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000100u;   /* rlwinm r0,r0,0,23,23 */
label_8009D798:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(256u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 256 */
label_8009D79C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009D7A4;   /* 4, 2, 0x8009D7A4 */
label_8009D7A0:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_8009D7A4:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_8009D7A8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009D7DC;   /* 4, 2, 0x8009D7DC */
label_8009D7AC:;
    cpu->gpr[0] = cpu->gpr[8] & 0x00000002u;   /* rlwinm r0,r8,0,30,30 */
label_8009D7B0:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_8009D7B4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_8009D7B8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009D7D0;   /* 4, 2, 0x8009D7D0 */
label_8009D7BC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)4);   /* lwz r0,4(r24) */
label_8009D7C0:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000008u;   /* rlwinm r0,r0,0,28,28 */
label_8009D7C4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 8 */
label_8009D7C8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009D7D0;   /* 4, 2, 0x8009D7D0 */
label_8009D7CC:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_8009D7D0:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_8009D7D4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009D7DC;   /* 4, 2, 0x8009D7DC */
label_8009D7D8:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_8009D7DC:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_8009D7E0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009D7FC;   /* 4, 2, 0x8009D7FC */
label_8009D7E4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)4);   /* lwz r0,4(r24) */
label_8009D7E8:;
    cpu->gpr[4] = cpu->gpr[0] & 0x00100000u;   /* rlwinm r4,r0,0,11,11 */
label_8009D7EC:;
    cpu->gpr[0] = cpu->gpr[4] + 0xFFF00000u;   /* addis r0,r4,-16 */
label_8009D7F0:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_8009D7F4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D7FC;   /* 12, 2, 0x8009D7FC */
label_8009D7F8:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8009D7FC:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_8009D800:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8009D804:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D820;   /* 12, 2, 0x8009D820 */
label_8009D808:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)4);   /* lwz r0,4(r24) */
label_8009D80C:;
    cpu->gpr[4] = cpu->gpr[0] & 0x00200000u;   /* rlwinm r4,r0,0,10,10 */
label_8009D810:;
    cpu->gpr[0] = cpu->gpr[4] + 0xFFE00000u;   /* addis r0,r4,-32 */
label_8009D814:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_8009D818:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D820;   /* 12, 2, 0x8009D820 */
label_8009D81C:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_8009D820:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_8009D824:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D85C;   /* 12, 2, 0x8009D85C */
label_8009D828:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)112);   /* lwz r0,112(r7) */
label_8009D82C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009D830:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D84C;   /* 12, 2, 0x8009D84C */
label_8009D834:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)116);   /* lwz r0,116(r7) */
label_8009D838:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009D83C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D844;   /* 12, 2, 0x8009D844 */
label_8009D840:;
    goto label_8009D850;   /* b 0x8009D850 */
label_8009D844:;
    cpu->gpr[0] = cpu->gpr[7] + 120u;   /* addi r0,r7,120 */
label_8009D848:;
    goto label_8009D850;   /* b 0x8009D850 */
label_8009D84C:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8009D850:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009D854:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D85C;   /* 12, 2, 0x8009D85C */
label_8009D858:;
    cpu->gpr[26] = cpu->gpr[26] | 0x00000008u;   /* ori r26, r26, 0x0008 */
label_8009D85C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)4);   /* lwz r0,4(r24) */
label_8009D860:;
    cpu->gpr[4] = cpu->gpr[0] & 0x00080000u;   /* rlwinm r4,r0,0,12,12 */
label_8009D864:;
    cpu->gpr[0] = cpu->gpr[4] + 0xFFF80000u;   /* addis r0,r4,-8 */
label_8009D868:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_8009D86C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009D888;   /* 4, 2, 0x8009D888 */
label_8009D870:;
    cpu->gpr[26] = cpu->gpr[26] | 0x00000020u;   /* ori r26, r26, 0x0020 */
label_8009D874:;
    cpu->gpr[0] = cpu->gpr[26] & 0x00000008u;   /* rlwinm. r0,r26,0,28,28 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009D878:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D888;   /* 12, 2, 0x8009D888 */
label_8009D87C:;
    cpu->gpr[0] = cpu->gpr[26] & 0x00000004u;   /* rlwinm. r0,r26,0,29,29 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009D880:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D888;   /* 12, 2, 0x8009D888 */
label_8009D884:;
    cpu->gpr[26] = cpu->gpr[26] & 0xFFFFFFFBu;   /* rlwinm r26,r26,0,30,28 */
label_8009D888:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)88);   /* lwz r0,88(r24) */
label_8009D88C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lwz r3,16(r3) */
label_8009D890:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009D894:;
    cpu->gpr[26] = cpu->gpr[26] & cpu->gpr[3];   /* and r26, r26, r3 */
label_8009D898:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D8A0;   /* 12, 2, 0x8009D8A0 */
label_8009D89C:;
    cpu->gpr[26] = cpu->gpr[26] | 0x00000040u;   /* ori r26, r26, 0x0040 */
label_8009D8A0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)4);   /* lwz r0,4(r28) */
label_8009D8A4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_8009D8A8:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8009D8B4;   /* 12, 0, 0x8009D8B4 */
label_8009D8AC:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)84);   /* lwz r31,84(r28) */
label_8009D8B0:;
    goto label_8009D8C4;   /* b 0x8009D8C4 */
label_8009D8B4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r3,8(r24) */
label_8009D8B8:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)4);   /* lwz r4,4(r25) */
label_8009D8BC:;
    cpu->lr = 0x8009D8C0u;   /* continuation of the call at 8009D8BC */
    return 0x8047614Cu;
label_8009D8C4:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[13] + (u32)(s32)-26384);   /* lbz r0,-26384(r13) */
label_8009D8C8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009D8CC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009D8D8;   /* 4, 2, 0x8009D8D8 */
label_8009D8D0:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)68);   /* lwz r29,68(r27) */
label_8009D8D4:;
    goto label_8009D8DC;   /* b 0x8009D8DC */
label_8009D8D8:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_8009D8DC:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)28);   /* lwz r6,28(r24) */
label_8009D8E0:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)136);   /* lwz r5,136(r24) */
label_8009D8E4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)140);   /* lwz r3,140(r24) */
label_8009D8E8:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)144);   /* lwz r4,144(r24) */
label_8009D8EC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)148);   /* lwz r0,148(r24) */
label_8009D8F0:;
    ppc_fp_available_inline(cpu, 0x8009D8F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)0);   /* lfs f3,0(r6) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8009D8F4:;
    ppc_fp_available_inline(cpu, 0x8009D8F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)4);   /* lfs f2,4(r6) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8009D8F8:;
    ppc_fp_available_inline(cpu, 0x8009D8F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)8);   /* lfs f1,8(r6) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8009D8FC:;
    ppc_fp_available_inline(cpu, 0x8009D8FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)12);   /* lfs f0,12(r6) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009D900:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)44, cpu->gpr[3]);   /* stw r3,44(r1) */
label_8009D904:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)152);   /* lwz r30,152(r24) */
label_8009D908:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->gpr[4]);   /* stw r4,48(r1) */
label_8009D90C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r3,8(r24) */
label_8009D910:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)40, cpu->gpr[5]);   /* stw r5,40(r1) */
label_8009D914:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)4);   /* lwz r4,4(r25) */
label_8009D918:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
label_8009D91C:;
    ppc_fp_available_inline(cpu, 0x8009D91C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)56, (f32)cpu->fpr[3]);   /* stfs f3,56(r1) */
label_8009D920:;
    ppc_fp_available_inline(cpu, 0x8009D920);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)60, (f32)cpu->fpr[2]);   /* stfs f2,60(r1) */
label_8009D924:;
    ppc_fp_available_inline(cpu, 0x8009D924);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)64, (f32)cpu->fpr[1]);   /* stfs f1,64(r1) */
label_8009D928:;
    ppc_fp_available_inline(cpu, 0x8009D928);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)68, (f32)cpu->fpr[0]);   /* stfs f0,68(r1) */
label_8009D92C:;
    cpu->lr = 0x8009D930u;   /* continuation of the call at 8009D92C */
    return 0x80476170u;
label_8009DCC0:;
    cpu->gpr[11] = cpu->gpr[1] + 192u;   /* addi r11,r1,192 */
label_8009DCC4:;
    ppc_fp_available_inline(cpu, 0x8009DCC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)200, false, 0u, false, 0x8009DCC4u);   /* psq_l f31, 200(r1), 0, 0 */
label_8009DCC8:;
    ppc_fp_available_inline(cpu, 0x8009DCC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)192);   /* lfd f31,192(r1) */
label_8009DCCC:;
    cpu->lr = 0x8009DCD0u;   /* continuation of the call at 8009DCCC */
    return 0x80695EECu;
}

u32 tls_native_fn_8009D62C(CPUState* cpu) {
    goto label_8009D62C;   /* the region is a graph: enter at the row's pc */
label_8009D62C:;
    cpu->gpr[27] = cpu->gpr[3];   /* or r27, r3, r3 */
label_8009D630:;
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r27, 0 */
label_8009D634:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DCC0;   /* 12, 2, 0x8009DCC0 */
label_8009D638:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[13] + (u32)(s32)-26519);   /* lbz r0,-26519(r13) */
label_8009D63C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009D640:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D654;   /* 12, 2, 0x8009D654 */
label_8009D644:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[27] + (u32)(s32)72);   /* lbz r0,72(r27) */
label_8009D648:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000002u;   /* rlwinm r0,r0,0,30,30 */
label_8009D64C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_8009D650:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DCC0;   /* 4, 2, 0x8009DCC0 */
label_8009D654:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r5,-26380(r13) */
label_8009D658:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[13] + (u32)(s32)-26384);   /* lbz r0,-26384(r13) */
label_8009D65C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)760);   /* lwz r3,760(r5) */
label_8009D660:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009D664:;
    cpu->gpr[4] = mem_read8(cpu, cpu->gpr[27] + (u32)(s32)73);   /* lbz r4,73(r27) */
label_8009D668:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r3, 2, 0, 29 */
label_8009D66C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + cpu->gpr[0]);   /* lwzx r3, r5, r0 */
label_8009D670:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009D684;   /* 4, 2, 0x8009D684 */
label_8009D674:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r0,12(r3) */
label_8009D678:;
    cpu->gpr[0] = cpu->gpr[4] & cpu->gpr[0];   /* and r0, r4, r0 */
label_8009D67C:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r0 */
label_8009D680:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DCC0;   /* 4, 2, 0x8009DCC0 */
label_8009D684:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)20);   /* lwz r0,20(r28) */
label_8009D688:;
    cpu->gpr[26] = 0u;   /* li r26,0 */
label_8009D68C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4294967295u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, -1 */
label_8009D690:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009D698;   /* 4, 2, 0x8009D698 */
label_8009D694:;
    cpu->gpr[26] = cpu->gpr[26] | 0x00000001u;   /* ori r26, r26, 0x0001 */
label_8009D698:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r5,-26392(r13) */
label_8009D69C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)328);   /* lwz r0,328(r5) */
label_8009D6A0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009D6A4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D6B0;   /* 12, 2, 0x8009D6B0 */
label_8009D6A8:;
    cpu->gpr[26] = cpu->gpr[26] | 0x00000004u;   /* ori r26, r26, 0x0004 */
label_8009D6AC:;
    goto label_8009D764;   /* b 0x8009D764 */
label_8009D6B0:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)4);   /* lwz r4,4(r24) */
label_8009D6B4:;
    cpu->gpr[0] = cpu->gpr[4] & 0x00000008u;   /* rlwinm r0,r4,0,28,28 */
label_8009D6B8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 8 */
label_8009D6BC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009D6CC;   /* 4, 2, 0x8009D6CC */
label_8009D6C0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)260);   /* lwz r0,260(r5) */
label_8009D6C4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009D6C8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009D6D8;   /* 4, 2, 0x8009D6D8 */
label_8009D6CC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)316);   /* lwz r0,316(r5) */
label_8009D6D0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009D6D4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D748;   /* 12, 2, 0x8009D748 */
label_8009D6D8:;
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_8009D6DC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D734;   /* 12, 2, 0x8009D734 */
label_8009D6E0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)388);   /* lwz r0,388(r5) */
label_8009D6E4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009D6E8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D6F4;   /* 12, 2, 0x8009D6F4 */
label_8009D6EC:;
    cpu->gpr[26] = cpu->gpr[26] | 0x00000002u;   /* ori r26, r26, 0x0002 */
label_8009D6F0:;
    goto label_8009D734;   /* b 0x8009D734 */
label_8009D6F4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)392);   /* lwz r0,392(r5) */
label_8009D6F8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009D6FC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D708;   /* 12, 2, 0x8009D708 */
label_8009D700:;
    cpu->gpr[26] = cpu->gpr[26] | 0x00000010u;   /* ori r26, r26, 0x0010 */
label_8009D704:;
    goto label_8009D734;   /* b 0x8009D734 */
label_8009D708:;
    cpu->gpr[4] = cpu->gpr[4] & 0x00008000u;   /* rlwinm r4,r4,0,16,16 */
label_8009D70C:;
    cpu->gpr[0] = cpu->gpr[4] + 0x00000000u;   /* addis r0,r4,0 */
label_8009D710:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(32768u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x8000 */
label_8009D714:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D728;   /* 12, 2, 0x8009D728 */
label_8009D718:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[27] + (u32)(s32)72);   /* lbz r0,72(r27) */
label_8009D71C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000001u;   /* rlwinm r0,r0,0,31,31 */
label_8009D720:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0001 */
label_8009D724:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009D730;   /* 4, 2, 0x8009D730 */
label_8009D728:;
    cpu->gpr[26] = cpu->gpr[26] | 0x00000010u;   /* ori r26, r26, 0x0010 */
label_8009D72C:;
    goto label_8009D734;   /* b 0x8009D734 */
label_8009D730:;
    cpu->gpr[26] = cpu->gpr[26] | 0x00000002u;   /* ori r26, r26, 0x0002 */
label_8009D734:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)308);   /* lwz r0,308(r5) */
label_8009D738:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009D73C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D764;   /* 12, 2, 0x8009D764 */
label_8009D740:;
    cpu->gpr[26] = cpu->gpr[26] & 0xFFFFFFFDu;   /* rlwinm r26,r26,0,31,29 */
label_8009D744:;
    goto label_8009D764;   /* b 0x8009D764 */
label_8009D748:;
    cpu->gpr[0] = cpu->gpr[4] & 0x00000100u;   /* rlwinm r0,r4,0,23,23 */
label_8009D74C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(256u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 256 */
label_8009D750:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009D764;   /* 4, 2, 0x8009D764 */
label_8009D754:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)324);   /* lwz r0,324(r5) */
label_8009D758:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009D75C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D764;   /* 12, 2, 0x8009D764 */
label_8009D760:;
    cpu->gpr[26] = cpu->gpr[26] | 0x00000004u;   /* ori r26, r26, 0x0004 */
label_8009D764:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)760);   /* lwz r0,760(r5) */
label_8009D768:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009D76C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D85C;   /* 12, 2, 0x8009D85C */
label_8009D770:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)132);   /* lwz r7,132(r24) */
label_8009D774:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_8009D778:;
    cpu->gpr[6] = 1u;   /* li r6,1 */
label_8009D77C:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_8009D780:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)200);   /* lwz r8,200(r7) */
label_8009D784:;
    cpu->gpr[0] = cpu->gpr[8] & 0x00000001u;   /* rlwinm r0,r8,0,31,31 */
label_8009D788:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0001 */
label_8009D78C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009D7A4;   /* 4, 2, 0x8009D7A4 */
label_8009D790:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)4);   /* lwz r0,4(r24) */
label_8009D794:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000100u;   /* rlwinm r0,r0,0,23,23 */
label_8009D798:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(256u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 256 */
label_8009D79C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009D7A4;   /* 4, 2, 0x8009D7A4 */
label_8009D7A0:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_8009D7A4:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_8009D7A8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009D7DC;   /* 4, 2, 0x8009D7DC */
label_8009D7AC:;
    cpu->gpr[0] = cpu->gpr[8] & 0x00000002u;   /* rlwinm r0,r8,0,30,30 */
label_8009D7B0:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_8009D7B4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_8009D7B8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009D7D0;   /* 4, 2, 0x8009D7D0 */
label_8009D7BC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)4);   /* lwz r0,4(r24) */
label_8009D7C0:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000008u;   /* rlwinm r0,r0,0,28,28 */
label_8009D7C4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 8 */
label_8009D7C8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009D7D0;   /* 4, 2, 0x8009D7D0 */
label_8009D7CC:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_8009D7D0:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_8009D7D4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009D7DC;   /* 4, 2, 0x8009D7DC */
label_8009D7D8:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_8009D7DC:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_8009D7E0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009D7FC;   /* 4, 2, 0x8009D7FC */
label_8009D7E4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)4);   /* lwz r0,4(r24) */
label_8009D7E8:;
    cpu->gpr[4] = cpu->gpr[0] & 0x00100000u;   /* rlwinm r4,r0,0,11,11 */
label_8009D7EC:;
    cpu->gpr[0] = cpu->gpr[4] + 0xFFF00000u;   /* addis r0,r4,-16 */
label_8009D7F0:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_8009D7F4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D7FC;   /* 12, 2, 0x8009D7FC */
label_8009D7F8:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8009D7FC:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_8009D800:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8009D804:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D820;   /* 12, 2, 0x8009D820 */
label_8009D808:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)4);   /* lwz r0,4(r24) */
label_8009D80C:;
    cpu->gpr[4] = cpu->gpr[0] & 0x00200000u;   /* rlwinm r4,r0,0,10,10 */
label_8009D810:;
    cpu->gpr[0] = cpu->gpr[4] + 0xFFE00000u;   /* addis r0,r4,-32 */
label_8009D814:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_8009D818:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D820;   /* 12, 2, 0x8009D820 */
label_8009D81C:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_8009D820:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_8009D824:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D85C;   /* 12, 2, 0x8009D85C */
label_8009D828:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)112);   /* lwz r0,112(r7) */
label_8009D82C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009D830:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D84C;   /* 12, 2, 0x8009D84C */
label_8009D834:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)116);   /* lwz r0,116(r7) */
label_8009D838:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009D83C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D844;   /* 12, 2, 0x8009D844 */
label_8009D840:;
    goto label_8009D850;   /* b 0x8009D850 */
label_8009D844:;
    cpu->gpr[0] = cpu->gpr[7] + 120u;   /* addi r0,r7,120 */
label_8009D848:;
    goto label_8009D850;   /* b 0x8009D850 */
label_8009D84C:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8009D850:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009D854:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D85C;   /* 12, 2, 0x8009D85C */
label_8009D858:;
    cpu->gpr[26] = cpu->gpr[26] | 0x00000008u;   /* ori r26, r26, 0x0008 */
label_8009D85C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)4);   /* lwz r0,4(r24) */
label_8009D860:;
    cpu->gpr[4] = cpu->gpr[0] & 0x00080000u;   /* rlwinm r4,r0,0,12,12 */
label_8009D864:;
    cpu->gpr[0] = cpu->gpr[4] + 0xFFF80000u;   /* addis r0,r4,-8 */
label_8009D868:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_8009D86C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009D888;   /* 4, 2, 0x8009D888 */
label_8009D870:;
    cpu->gpr[26] = cpu->gpr[26] | 0x00000020u;   /* ori r26, r26, 0x0020 */
label_8009D874:;
    cpu->gpr[0] = cpu->gpr[26] & 0x00000008u;   /* rlwinm. r0,r26,0,28,28 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009D878:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D888;   /* 12, 2, 0x8009D888 */
label_8009D87C:;
    cpu->gpr[0] = cpu->gpr[26] & 0x00000004u;   /* rlwinm. r0,r26,0,29,29 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009D880:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D888;   /* 12, 2, 0x8009D888 */
label_8009D884:;
    cpu->gpr[26] = cpu->gpr[26] & 0xFFFFFFFBu;   /* rlwinm r26,r26,0,30,28 */
label_8009D888:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)88);   /* lwz r0,88(r24) */
label_8009D88C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lwz r3,16(r3) */
label_8009D890:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009D894:;
    cpu->gpr[26] = cpu->gpr[26] & cpu->gpr[3];   /* and r26, r26, r3 */
label_8009D898:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009D8A0;   /* 12, 2, 0x8009D8A0 */
label_8009D89C:;
    cpu->gpr[26] = cpu->gpr[26] | 0x00000040u;   /* ori r26, r26, 0x0040 */
label_8009D8A0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)4);   /* lwz r0,4(r28) */
label_8009D8A4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_8009D8A8:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8009D8B4;   /* 12, 0, 0x8009D8B4 */
label_8009D8AC:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)84);   /* lwz r31,84(r28) */
label_8009D8B0:;
    goto label_8009D8C4;   /* b 0x8009D8C4 */
label_8009D8B4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r3,8(r24) */
label_8009D8B8:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)4);   /* lwz r4,4(r25) */
label_8009D8BC:;
    cpu->lr = 0x8009D8C0u;   /* continuation of the call at 8009D8BC */
    return 0x8047614Cu;
label_8009D8C4:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[13] + (u32)(s32)-26384);   /* lbz r0,-26384(r13) */
label_8009D8C8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009D8CC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009D8D8;   /* 4, 2, 0x8009D8D8 */
label_8009D8D0:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)68);   /* lwz r29,68(r27) */
label_8009D8D4:;
    goto label_8009D8DC;   /* b 0x8009D8DC */
label_8009D8D8:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_8009D8DC:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)28);   /* lwz r6,28(r24) */
label_8009D8E0:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)136);   /* lwz r5,136(r24) */
label_8009D8E4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)140);   /* lwz r3,140(r24) */
label_8009D8E8:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)144);   /* lwz r4,144(r24) */
label_8009D8EC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)148);   /* lwz r0,148(r24) */
label_8009D8F0:;
    ppc_fp_available_inline(cpu, 0x8009D8F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)0);   /* lfs f3,0(r6) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8009D8F4:;
    ppc_fp_available_inline(cpu, 0x8009D8F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)4);   /* lfs f2,4(r6) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8009D8F8:;
    ppc_fp_available_inline(cpu, 0x8009D8F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)8);   /* lfs f1,8(r6) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8009D8FC:;
    ppc_fp_available_inline(cpu, 0x8009D8FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)12);   /* lfs f0,12(r6) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009D900:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)44, cpu->gpr[3]);   /* stw r3,44(r1) */
label_8009D904:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)152);   /* lwz r30,152(r24) */
label_8009D908:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->gpr[4]);   /* stw r4,48(r1) */
label_8009D90C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r3,8(r24) */
label_8009D910:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)40, cpu->gpr[5]);   /* stw r5,40(r1) */
label_8009D914:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)4);   /* lwz r4,4(r25) */
label_8009D918:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
label_8009D91C:;
    ppc_fp_available_inline(cpu, 0x8009D91C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)56, (f32)cpu->fpr[3]);   /* stfs f3,56(r1) */
label_8009D920:;
    ppc_fp_available_inline(cpu, 0x8009D920);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)60, (f32)cpu->fpr[2]);   /* stfs f2,60(r1) */
label_8009D924:;
    ppc_fp_available_inline(cpu, 0x8009D924);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)64, (f32)cpu->fpr[1]);   /* stfs f1,64(r1) */
label_8009D928:;
    ppc_fp_available_inline(cpu, 0x8009D928);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)68, (f32)cpu->fpr[0]);   /* stfs f0,68(r1) */
label_8009D92C:;
    cpu->lr = 0x8009D930u;   /* continuation of the call at 8009D92C */
    return 0x80476170u;
label_8009DCC0:;
    cpu->gpr[11] = cpu->gpr[1] + 192u;   /* addi r11,r1,192 */
label_8009DCC4:;
    ppc_fp_available_inline(cpu, 0x8009DCC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)200, false, 0u, false, 0x8009DCC4u);   /* psq_l f31, 200(r1), 0, 0 */
label_8009DCC8:;
    ppc_fp_available_inline(cpu, 0x8009DCC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)192);   /* lfd f31,192(r1) */
label_8009DCCC:;
    cpu->lr = 0x8009DCD0u;   /* continuation of the call at 8009DCCC */
    return 0x80695EECu;
}

u32 tls_native_fn_8009D8C0(CPUState* cpu) {
    goto label_8009D8C0;   /* the region is a graph: enter at the row's pc */
label_8009D8C0:;
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
label_8009D8C4:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[13] + (u32)(s32)-26384);   /* lbz r0,-26384(r13) */
label_8009D8C8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009D8CC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009D8D8;   /* 4, 2, 0x8009D8D8 */
label_8009D8D0:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)68);   /* lwz r29,68(r27) */
label_8009D8D4:;
    goto label_8009D8DC;   /* b 0x8009D8DC */
label_8009D8D8:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_8009D8DC:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)28);   /* lwz r6,28(r24) */
label_8009D8E0:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)136);   /* lwz r5,136(r24) */
label_8009D8E4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)140);   /* lwz r3,140(r24) */
label_8009D8E8:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)144);   /* lwz r4,144(r24) */
label_8009D8EC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)148);   /* lwz r0,148(r24) */
label_8009D8F0:;
    ppc_fp_available_inline(cpu, 0x8009D8F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)0);   /* lfs f3,0(r6) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8009D8F4:;
    ppc_fp_available_inline(cpu, 0x8009D8F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)4);   /* lfs f2,4(r6) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8009D8F8:;
    ppc_fp_available_inline(cpu, 0x8009D8F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)8);   /* lfs f1,8(r6) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8009D8FC:;
    ppc_fp_available_inline(cpu, 0x8009D8FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)12);   /* lfs f0,12(r6) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009D900:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)44, cpu->gpr[3]);   /* stw r3,44(r1) */
label_8009D904:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)152);   /* lwz r30,152(r24) */
label_8009D908:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->gpr[4]);   /* stw r4,48(r1) */
label_8009D90C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r3,8(r24) */
label_8009D910:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)40, cpu->gpr[5]);   /* stw r5,40(r1) */
label_8009D914:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)4);   /* lwz r4,4(r25) */
label_8009D918:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
label_8009D91C:;
    ppc_fp_available_inline(cpu, 0x8009D91C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)56, (f32)cpu->fpr[3]);   /* stfs f3,56(r1) */
label_8009D920:;
    ppc_fp_available_inline(cpu, 0x8009D920);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)60, (f32)cpu->fpr[2]);   /* stfs f2,60(r1) */
label_8009D924:;
    ppc_fp_available_inline(cpu, 0x8009D924);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)64, (f32)cpu->fpr[1]);   /* stfs f1,64(r1) */
label_8009D928:;
    ppc_fp_available_inline(cpu, 0x8009D928);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)68, (f32)cpu->fpr[0]);   /* stfs f0,68(r1) */
label_8009D92C:;
    cpu->lr = 0x8009D930u;   /* continuation of the call at 8009D92C */
    return 0x80476170u;
}

u32 tls_native_fn_8009D930(CPUState* cpu) {
    cpu->gpr[10] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)132);   /* lwz r10,132(r24) */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)20);   /* lwz r9,20(r24) */
    cpu->gpr[7] = cpu->gpr[13] + 4294934876u;   /* addi r7,r13,-32420 */
    ppc_fp_available_inline(cpu, 0x8009D940);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)56);   /* lfs f3,56(r1) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8009D944);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)60);   /* lfs f2,60(r1) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8009D948);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)64);   /* lfs f1,64(r1) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    ppc_fp_available_inline(cpu, 0x8009D94C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lfs f0,68(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lwz r6,40(r1) */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)44);   /* lwz r5,44(r1) */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lwz r4,48(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->gpr[3]);   /* stw r3,96(r1) */
    cpu->gpr[3] = cpu->gpr[1] + 72u;   /* addi r3,r1,72 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)76, cpu->gpr[26]);   /* stw r26,76(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)80, cpu->gpr[27]);   /* stw r27,80(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[28]);   /* stw r28,84(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)88, cpu->gpr[10]);   /* stw r10,88(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)92, cpu->gpr[9]);   /* stw r9,92(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)100, cpu->gpr[31]);   /* stw r31,100(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)104, cpu->gpr[8]);   /* stw r8,104(r1) */
    ppc_fp_available_inline(cpu, 0x8009D984);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)108, (f32)cpu->fpr[3]);   /* stfs f3,108(r1) */
    ppc_fp_available_inline(cpu, 0x8009D988);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)112, (f32)cpu->fpr[2]);   /* stfs f2,112(r1) */
    ppc_fp_available_inline(cpu, 0x8009D98C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)116, (f32)cpu->fpr[1]);   /* stfs f1,116(r1) */
    ppc_fp_available_inline(cpu, 0x8009D990);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)120, (f32)cpu->fpr[0]);   /* stfs f0,120(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)124, cpu->gpr[30]);   /* stw r30,124(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)128, cpu->gpr[7]);   /* stw r7,128(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)132, cpu->gpr[6]);   /* stw r6,132(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)136, cpu->gpr[5]);   /* stw r5,136(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)140, cpu->gpr[4]);   /* stw r4,140(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)144, cpu->gpr[0]);   /* stw r0,144(r1) */
    cpu->lr = 0x8009D9B0u;
    return 0x800BC438u;
}

u32 tls_native_fn_8009D9B0(CPUState* cpu) {
    goto label_8009D9B0;   /* the region is a graph: enter at the row's pc */
label_8009D9B0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)0);   /* lwz r0,0(r25) */
label_8009D9B4:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)12);   /* lwz r4,12(r24) */
label_8009D9B8:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r3, r0, 2, 0, 29 */
label_8009D9BC:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[13] + (u32)(s32)-26384);   /* lbz r0,-26384(r13) */
label_8009D9C0:;
    cpu->gpr[3] = cpu->gpr[4] + cpu->gpr[3];   /* add r3, r4, r3 */
label_8009D9C4:;
    ppc_fp_available_inline(cpu, 0x8009D9C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31064);   /* lfs f31,-31064(r2) */
    cpu->ps1[31] = cpu->fpr[31];   /* lfs writes the paired-single half too */
label_8009D9C8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)80);   /* lwz r3,80(r3) */
label_8009D9CC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009D9D0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)128, cpu->gpr[3]);   /* stw r3,128(r1) */
label_8009D9D4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DA1C;   /* 12, 2, 0x8009DA1C */
label_8009D9D8:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
label_8009D9DC:;
    cpu->gpr[3] = cpu->gpr[1] + 24u;   /* addi r3,r1,24 */
label_8009D9E0:;
    ppc_fp_available_inline(cpu, 0x8009D9E0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)56);   /* lfs f0,56(r24) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009D9E4:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)12);   /* lwz r4,12(r4) */
label_8009D9E8:;
    ppc_fp_available_inline(cpu, 0x8009D9E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)52);   /* lfs f2,52(r24) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8009D9EC:;
    ppc_fp_available_inline(cpu, 0x8009D9EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)132);   /* lfs f4,132(r4) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_8009D9F0:;
    ppc_fp_available_inline(cpu, 0x8009D9F0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)128);   /* lfs f3,128(r4) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_8009D9F4:;
    ppc_fp_available_inline(cpu, 0x8009D9F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 4u, 4u, 0u);   /* fsubs f4, f4, f0 */
label_8009D9F8:;
    ppc_fp_available_inline(cpu, 0x8009D9F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)124);   /* lfs f1,124(r4) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8009D9FC:;
    ppc_fp_available_inline(cpu, 0x8009D9FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)48);   /* lfs f0,48(r24) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009DA00:;
    ppc_fp_available_inline(cpu, 0x8009DA00);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 2u, 3u, 2u);   /* fsubs f2, f3, f2 */
label_8009DA04:;
    ppc_fp_available_inline(cpu, 0x8009DA04);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_fsubs(cpu, 0u, 1u, 0u);   /* fsubs f0, f1, f0 */
label_8009DA08:;
    ppc_fp_available_inline(cpu, 0x8009DA08);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[2]);   /* stfs f2,28(r1) */
label_8009DA0C:;
    ppc_fp_available_inline(cpu, 0x8009DA0C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)24, (f32)cpu->fpr[0]);   /* stfs f0,24(r1) */
label_8009DA10:;
    ppc_fp_available_inline(cpu, 0x8009DA10);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[4]);   /* stfs f4,32(r1) */
label_8009DA14:;
    cpu->lr = 0x8009DA18u;   /* continuation of the call at 8009DA14 */
    return 0x805F9940u;
label_8009DA1C:;
    cpu->gpr[0] = cpu->gpr[26] & 0x00000004u;   /* rlwinm. r0,r26,0,29,29 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009DA20:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DA44;   /* 12, 2, 0x8009DA44 */
label_8009DA24:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)92);   /* lwz r3,92(r24) */
label_8009DA28:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009DA2C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DA34;   /* 12, 2, 0x8009DA34 */
label_8009DA30:;
    goto label_8009DA40;   /* b 0x8009DA40 */
label_8009DA34:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)132);   /* lwz r3,132(r24) */
label_8009DA38:;
    cpu->gpr[4] = cpu->gpr[24] + 48u;   /* addi r4,r24,48 */
label_8009DA3C:;
    cpu->lr = 0x8009DA40u;   /* continuation of the call at 8009DA3C */
    return 0x800C258Cu;
label_8009DA40:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)104, cpu->gpr[3]);   /* stw r3,104(r1) */
label_8009DA44:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r6,-26380(r13) */
label_8009DA48:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8009DA4C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)2388);   /* lwz r0,2388(r6) */
label_8009DA50:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009DA54:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DA80;   /* 12, 2, 0x8009DA80 */
label_8009DA58:;
    cpu->gpr[4] = cpu->gpr[6] + 0x00010000u;   /* addis r4,r6,1 */
label_8009DA5C:;
    cpu->gpr[3] = 4096u;   /* li r3,4096 */
label_8009DA60:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-30372);   /* lwz r4,-30372(r4) */
label_8009DA64:;
    cpu->gpr[0] = cpu->gpr[4] + 4294963200u;   /* addi r0,r4,-4096 */
label_8009DA68:;
    cpu->gpr[3] = cpu->gpr[4] | ~cpu->gpr[3];   /* orc r3, r4, r3 */
label_8009DA6C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 31) & 0x7FFFFFFFu;   /* rlwinm r0, r0, 31, 1, 31 */
label_8009DA70:;
    cpu->gpr[0] = cpu->gpr[3] - cpu->gpr[0];   /* subf r0, r0, r3 */
label_8009DA74:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm. r0, r0, 1, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009DA78:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DA80;   /* 4, 2, 0x8009DA80 */
label_8009DA7C:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_8009DA80:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_8009DA84:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DBA8;   /* 12, 2, 0x8009DBA8 */
label_8009DA88:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_8009DA8C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)920);   /* lwz r0,920(r3) */
label_8009DA90:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009DA94:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DAA4;   /* 4, 2, 0x8009DAA4 */
label_8009DA98:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)760);   /* lwz r0,760(r6) */
label_8009DA9C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 8 */
label_8009DAA0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DBA8;   /* 4, 2, 0x8009DBA8 */
label_8009DAA4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_8009DAA8:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lwz r5,72(r1) */
label_8009DAAC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)2392);   /* lwz r0,2392(r3) */
label_8009DAB0:;
    cpu->gpr[4] = cpu->gpr[3] + 0x00010000u;   /* addis r4,r3,1 */
label_8009DAB4:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-30372);   /* lwz r4,-30372(r4) */
label_8009DAB8:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 3) & 0xFFFFFFF8u;   /* rlwinm r0, r0, 3, 0, 28 */
label_8009DABC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[5]);   /* stw r5,16(r1) */
label_8009DAC0:;
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[0];   /* add r0, r3, r0 */
label_8009DAC4:;
    { u64 tls_res = (u64)cpu->gpr[0] + (u64)(u32)(s32)2396u;
      cpu->gpr[6] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r6, r0, 2396 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[6]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009DAC8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[4]);   /* stw r4,20(r1) */
label_8009DACC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DAD8;   /* 12, 2, 0x8009DAD8 */
label_8009DAD0:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)0, cpu->gpr[5]);   /* stw r5,0(r6) */
label_8009DAD4:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)4, cpu->gpr[4]);   /* stw r4,4(r6) */
label_8009DAD8:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)2392);   /* lwz r5,2392(r3) */
label_8009DADC:;
    cpu->gpr[4] = cpu->gpr[3] + 0x00010000u;   /* addis r4,r3,1 */
label_8009DAE0:;
    cpu->gpr[0] = cpu->gpr[5] + 1u;   /* addi r0,r5,1 */
label_8009DAE4:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)2392, cpu->gpr[0]);   /* stw r0,2392(r3) */
label_8009DAE8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-30372);   /* lwz r0,-30372(r4) */
label_8009DAEC:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 76);   /* mulli r0, r0, 76 */
label_8009DAF0:;
    cpu->gpr[0] = cpu->gpr[4] + cpu->gpr[0];   /* add r0, r4, r0 */
label_8009DAF4:;
    { u64 tls_res = (u64)cpu->gpr[0] + (u64)(u32)(s32)-30368u;
      cpu->gpr[4] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r4, r0, -30368 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[4]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009DAF8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DB94;   /* 12, 2, 0x8009DB94 */
label_8009DAFC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lwz r0,72(r1) */
label_8009DB00:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r4) */
label_8009DB04:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)76);   /* lwz r0,76(r1) */
label_8009DB08:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r4) */
label_8009DB0C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)80);   /* lwz r0,80(r1) */
label_8009DB10:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r4) */
label_8009DB14:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lwz r0,84(r1) */
label_8009DB18:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r4) */
label_8009DB1C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)88);   /* lwz r0,88(r1) */
label_8009DB20:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)16, cpu->gpr[0]);   /* stw r0,16(r4) */
label_8009DB24:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)92);   /* lwz r0,92(r1) */
label_8009DB28:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r4) */
label_8009DB2C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lwz r0,96(r1) */
label_8009DB30:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)24, cpu->gpr[0]);   /* stw r0,24(r4) */
label_8009DB34:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)100);   /* lwz r0,100(r1) */
label_8009DB38:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)28, cpu->gpr[0]);   /* stw r0,28(r4) */
label_8009DB3C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lwz r0,104(r1) */
label_8009DB40:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)32, cpu->gpr[0]);   /* stw r0,32(r4) */
label_8009DB44:;
    ppc_fp_available_inline(cpu, 0x8009DB44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)108);   /* lfs f0,108(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009DB48:;
    ppc_fp_available_inline(cpu, 0x8009DB48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)36, (f32)cpu->fpr[0]);   /* stfs f0,36(r4) */
label_8009DB4C:;
    ppc_fp_available_inline(cpu, 0x8009DB4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfs f0,112(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009DB50:;
    ppc_fp_available_inline(cpu, 0x8009DB50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)40, (f32)cpu->fpr[0]);   /* stfs f0,40(r4) */
label_8009DB54:;
    ppc_fp_available_inline(cpu, 0x8009DB54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lfs f0,116(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009DB58:;
    ppc_fp_available_inline(cpu, 0x8009DB58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)44, (f32)cpu->fpr[0]);   /* stfs f0,44(r4) */
label_8009DB5C:;
    ppc_fp_available_inline(cpu, 0x8009DB5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lfs f0,120(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009DB60:;
    ppc_fp_available_inline(cpu, 0x8009DB60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)48, (f32)cpu->fpr[0]);   /* stfs f0,48(r4) */
label_8009DB64:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_8009DB68:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r4) */
label_8009DB6C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lwz r0,128(r1) */
label_8009DB70:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)56, cpu->gpr[0]);   /* stw r0,56(r4) */
label_8009DB74:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lwz r0,132(r1) */
label_8009DB78:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)60, cpu->gpr[0]);   /* stw r0,60(r4) */
label_8009DB7C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)136);   /* lwz r0,136(r1) */
label_8009DB80:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)64, cpu->gpr[0]);   /* stw r0,64(r4) */
label_8009DB84:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lwz r0,140(r1) */
label_8009DB88:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r4) */
label_8009DB8C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lwz r0,144(r1) */
label_8009DB90:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)72, cpu->gpr[0]);   /* stw r0,72(r4) */
label_8009DB94:;
    cpu->gpr[4] = cpu->gpr[3] + 0x00010000u;   /* addis r4,r3,1 */
label_8009DB98:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-30372);   /* lwz r3,-30372(r4) */
label_8009DB9C:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_8009DBA0:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)-30372, cpu->gpr[0]);   /* stw r0,-30372(r4) */
label_8009DBA4:;
    goto label_8009DCC0;   /* b 0x8009DCC0 */
label_8009DBA8:;
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_8009DBAC:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8009DCB4;   /* 4, 1, 0x8009DCB4 */
label_8009DBB0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_8009DBB4:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lwz r5,72(r1) */
label_8009DBB8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)2392);   /* lwz r0,2392(r3) */
label_8009DBBC:;
    cpu->gpr[4] = cpu->gpr[3] + 0x00010000u;   /* addis r4,r3,1 */
label_8009DBC0:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-30372);   /* lwz r4,-30372(r4) */
label_8009DBC4:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 3) & 0xFFFFFFF8u;   /* rlwinm r0, r0, 3, 0, 28 */
label_8009DBC8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[5]);   /* stw r5,8(r1) */
label_8009DBCC:;
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[0];   /* add r0, r3, r0 */
label_8009DBD0:;
    { u64 tls_res = (u64)cpu->gpr[0] + (u64)(u32)(s32)2396u;
      cpu->gpr[6] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r6, r0, 2396 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[6]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009DBD4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[4]);   /* stw r4,12(r1) */
label_8009DBD8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DBE4;   /* 12, 2, 0x8009DBE4 */
label_8009DBDC:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)0, cpu->gpr[5]);   /* stw r5,0(r6) */
label_8009DBE0:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)4, cpu->gpr[4]);   /* stw r4,4(r6) */
label_8009DBE4:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)2392);   /* lwz r5,2392(r3) */
label_8009DBE8:;
    cpu->gpr[4] = cpu->gpr[3] + 0x00010000u;   /* addis r4,r3,1 */
label_8009DBEC:;
    cpu->gpr[0] = cpu->gpr[5] + 1u;   /* addi r0,r5,1 */
label_8009DBF0:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)2392, cpu->gpr[0]);   /* stw r0,2392(r3) */
label_8009DBF4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-30372);   /* lwz r0,-30372(r4) */
label_8009DBF8:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 76);   /* mulli r0, r0, 76 */
label_8009DBFC:;
    cpu->gpr[0] = cpu->gpr[4] + cpu->gpr[0];   /* add r0, r4, r0 */
label_8009DC00:;
    { u64 tls_res = (u64)cpu->gpr[0] + (u64)(u32)(s32)-30368u;
      cpu->gpr[4] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r4, r0, -30368 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[4]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009DC04:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DCA0;   /* 12, 2, 0x8009DCA0 */
label_8009DC08:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lwz r0,72(r1) */
label_8009DC0C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r4) */
label_8009DC10:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)76);   /* lwz r0,76(r1) */
label_8009DC14:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r4) */
label_8009DC18:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)80);   /* lwz r0,80(r1) */
label_8009DC1C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r4) */
label_8009DC20:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lwz r0,84(r1) */
label_8009DC24:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r4) */
label_8009DC28:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)88);   /* lwz r0,88(r1) */
label_8009DC2C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)16, cpu->gpr[0]);   /* stw r0,16(r4) */
label_8009DC30:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)92);   /* lwz r0,92(r1) */
label_8009DC34:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r4) */
label_8009DC38:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lwz r0,96(r1) */
label_8009DC3C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)24, cpu->gpr[0]);   /* stw r0,24(r4) */
label_8009DC40:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)100);   /* lwz r0,100(r1) */
label_8009DC44:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)28, cpu->gpr[0]);   /* stw r0,28(r4) */
label_8009DC48:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lwz r0,104(r1) */
label_8009DC4C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)32, cpu->gpr[0]);   /* stw r0,32(r4) */
label_8009DC50:;
    ppc_fp_available_inline(cpu, 0x8009DC50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)108);   /* lfs f0,108(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009DC54:;
    ppc_fp_available_inline(cpu, 0x8009DC54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)36, (f32)cpu->fpr[0]);   /* stfs f0,36(r4) */
label_8009DC58:;
    ppc_fp_available_inline(cpu, 0x8009DC58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfs f0,112(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009DC5C:;
    ppc_fp_available_inline(cpu, 0x8009DC5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)40, (f32)cpu->fpr[0]);   /* stfs f0,40(r4) */
label_8009DC60:;
    ppc_fp_available_inline(cpu, 0x8009DC60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lfs f0,116(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009DC64:;
    ppc_fp_available_inline(cpu, 0x8009DC64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)44, (f32)cpu->fpr[0]);   /* stfs f0,44(r4) */
label_8009DC68:;
    ppc_fp_available_inline(cpu, 0x8009DC68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lfs f0,120(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009DC6C:;
    ppc_fp_available_inline(cpu, 0x8009DC6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)48, (f32)cpu->fpr[0]);   /* stfs f0,48(r4) */
label_8009DC70:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_8009DC74:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r4) */
label_8009DC78:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lwz r0,128(r1) */
label_8009DC7C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)56, cpu->gpr[0]);   /* stw r0,56(r4) */
label_8009DC80:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lwz r0,132(r1) */
label_8009DC84:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)60, cpu->gpr[0]);   /* stw r0,60(r4) */
label_8009DC88:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)136);   /* lwz r0,136(r1) */
label_8009DC8C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)64, cpu->gpr[0]);   /* stw r0,64(r4) */
label_8009DC90:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lwz r0,140(r1) */
label_8009DC94:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r4) */
label_8009DC98:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lwz r0,144(r1) */
label_8009DC9C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)72, cpu->gpr[0]);   /* stw r0,72(r4) */
label_8009DCA0:;
    cpu->gpr[4] = cpu->gpr[3] + 0x00010000u;   /* addis r4,r3,1 */
label_8009DCA4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-30372);   /* lwz r3,-30372(r4) */
label_8009DCA8:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_8009DCAC:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)-30372, cpu->gpr[0]);   /* stw r0,-30372(r4) */
label_8009DCB0:;
    goto label_8009DCC0;   /* b 0x8009DCC0 */
label_8009DCB4:;
    ppc_fp_available_inline(cpu, 0x8009DCB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[31];   /* fmr f1, f31 */
label_8009DCB8:;
    cpu->gpr[3] = cpu->gpr[1] + 72u;   /* addi r3,r1,72 */
label_8009DCBC:;
    cpu->lr = 0x8009DCC0u;   /* the chunk's bl */
    goto label_8009DE60;   /* INLINED: the callee cannot return, so its code is in this region */
label_8009DCC0:;
    cpu->gpr[11] = cpu->gpr[1] + 192u;   /* addi r11,r1,192 */
label_8009DCC4:;
    ppc_fp_available_inline(cpu, 0x8009DCC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)200, false, 0u, false, 0x8009DCC4u);   /* psq_l f31, 200(r1), 0, 0 */
label_8009DCC8:;
    ppc_fp_available_inline(cpu, 0x8009DCC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)192);   /* lfd f31,192(r1) */
label_8009DCCC:;
    cpu->lr = 0x8009DCD0u;   /* continuation of the call at 8009DCCC */
    return 0x80695EECu;
label_8009DE60:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-96; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -96(r1) */
label_8009DE64:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8009DE68:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)100, cpu->gpr[0]);   /* stw r0,100(r1) */
label_8009DE6C:;
    ppc_fp_available_inline(cpu, 0x8009DE6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)88, cpu->fpr[31]);   /* stfd f31,88(r1) */
label_8009DE70:;
    ppc_fp_available_inline(cpu, 0x8009DE70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = cpu->fpr[1];   /* fmr f31, f1 */
label_8009DE74:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)48; for (u32 k = 22u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 22u), cpu->gpr[k]); }   /* stmw r22, 48(r1) */
label_8009DE78:;
    cpu->gpr[23] = cpu->gpr[3];   /* or r23, r3, r3 */
label_8009DE7C:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r29,8(r3) */
label_8009DE80:;
    cpu->gpr[25] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lwz r25,16(r3) */
label_8009DE84:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r30,4(r3) */
label_8009DE88:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r28,12(r3) */
label_8009DE8C:;
    cpu->gpr[4] = cpu->gpr[25];   /* or r4, r25, r25 */
label_8009DE90:;
    cpu->gpr[27] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)24);   /* lwz r27,24(r3) */
label_8009DE94:;
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)28);   /* lwz r26,28(r3) */
label_8009DE98:;
    cpu->gpr[24] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)20);   /* lwz r24,20(r3) */
label_8009DE9C:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r31,8(r29) */
label_8009DEA0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_8009DEA4:;
    cpu->lr = 0x8009DEA8u;   /* continuation of the call at 8009DEA4 */
    return 0x800BDB40u;
}

u32 tls_native_fn_8009DA18(CPUState* cpu) {
    goto label_8009DA18;   /* the region is a graph: enter at the row's pc */
label_8009DA18:;
    ppc_fp_available_inline(cpu, 0x8009DA18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = cpu->fpr[1];   /* fmr f31, f1 */
label_8009DA1C:;
    cpu->gpr[0] = cpu->gpr[26] & 0x00000004u;   /* rlwinm. r0,r26,0,29,29 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009DA20:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DA44;   /* 12, 2, 0x8009DA44 */
label_8009DA24:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)92);   /* lwz r3,92(r24) */
label_8009DA28:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009DA2C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DA34;   /* 12, 2, 0x8009DA34 */
label_8009DA30:;
    goto label_8009DA40;   /* b 0x8009DA40 */
label_8009DA34:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)132);   /* lwz r3,132(r24) */
label_8009DA38:;
    cpu->gpr[4] = cpu->gpr[24] + 48u;   /* addi r4,r24,48 */
label_8009DA3C:;
    cpu->lr = 0x8009DA40u;   /* continuation of the call at 8009DA3C */
    return 0x800C258Cu;
label_8009DA40:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)104, cpu->gpr[3]);   /* stw r3,104(r1) */
label_8009DA44:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r6,-26380(r13) */
label_8009DA48:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8009DA4C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)2388);   /* lwz r0,2388(r6) */
label_8009DA50:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009DA54:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DA80;   /* 12, 2, 0x8009DA80 */
label_8009DA58:;
    cpu->gpr[4] = cpu->gpr[6] + 0x00010000u;   /* addis r4,r6,1 */
label_8009DA5C:;
    cpu->gpr[3] = 4096u;   /* li r3,4096 */
label_8009DA60:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-30372);   /* lwz r4,-30372(r4) */
label_8009DA64:;
    cpu->gpr[0] = cpu->gpr[4] + 4294963200u;   /* addi r0,r4,-4096 */
label_8009DA68:;
    cpu->gpr[3] = cpu->gpr[4] | ~cpu->gpr[3];   /* orc r3, r4, r3 */
label_8009DA6C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 31) & 0x7FFFFFFFu;   /* rlwinm r0, r0, 31, 1, 31 */
label_8009DA70:;
    cpu->gpr[0] = cpu->gpr[3] - cpu->gpr[0];   /* subf r0, r0, r3 */
label_8009DA74:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm. r0, r0, 1, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009DA78:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DA80;   /* 4, 2, 0x8009DA80 */
label_8009DA7C:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_8009DA80:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_8009DA84:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DBA8;   /* 12, 2, 0x8009DBA8 */
label_8009DA88:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_8009DA8C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)920);   /* lwz r0,920(r3) */
label_8009DA90:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009DA94:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DAA4;   /* 4, 2, 0x8009DAA4 */
label_8009DA98:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)760);   /* lwz r0,760(r6) */
label_8009DA9C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 8 */
label_8009DAA0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DBA8;   /* 4, 2, 0x8009DBA8 */
label_8009DAA4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_8009DAA8:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lwz r5,72(r1) */
label_8009DAAC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)2392);   /* lwz r0,2392(r3) */
label_8009DAB0:;
    cpu->gpr[4] = cpu->gpr[3] + 0x00010000u;   /* addis r4,r3,1 */
label_8009DAB4:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-30372);   /* lwz r4,-30372(r4) */
label_8009DAB8:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 3) & 0xFFFFFFF8u;   /* rlwinm r0, r0, 3, 0, 28 */
label_8009DABC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[5]);   /* stw r5,16(r1) */
label_8009DAC0:;
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[0];   /* add r0, r3, r0 */
label_8009DAC4:;
    { u64 tls_res = (u64)cpu->gpr[0] + (u64)(u32)(s32)2396u;
      cpu->gpr[6] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r6, r0, 2396 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[6]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009DAC8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[4]);   /* stw r4,20(r1) */
label_8009DACC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DAD8;   /* 12, 2, 0x8009DAD8 */
label_8009DAD0:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)0, cpu->gpr[5]);   /* stw r5,0(r6) */
label_8009DAD4:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)4, cpu->gpr[4]);   /* stw r4,4(r6) */
label_8009DAD8:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)2392);   /* lwz r5,2392(r3) */
label_8009DADC:;
    cpu->gpr[4] = cpu->gpr[3] + 0x00010000u;   /* addis r4,r3,1 */
label_8009DAE0:;
    cpu->gpr[0] = cpu->gpr[5] + 1u;   /* addi r0,r5,1 */
label_8009DAE4:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)2392, cpu->gpr[0]);   /* stw r0,2392(r3) */
label_8009DAE8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-30372);   /* lwz r0,-30372(r4) */
label_8009DAEC:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 76);   /* mulli r0, r0, 76 */
label_8009DAF0:;
    cpu->gpr[0] = cpu->gpr[4] + cpu->gpr[0];   /* add r0, r4, r0 */
label_8009DAF4:;
    { u64 tls_res = (u64)cpu->gpr[0] + (u64)(u32)(s32)-30368u;
      cpu->gpr[4] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r4, r0, -30368 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[4]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009DAF8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DB94;   /* 12, 2, 0x8009DB94 */
label_8009DAFC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lwz r0,72(r1) */
label_8009DB00:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r4) */
label_8009DB04:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)76);   /* lwz r0,76(r1) */
label_8009DB08:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r4) */
label_8009DB0C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)80);   /* lwz r0,80(r1) */
label_8009DB10:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r4) */
label_8009DB14:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lwz r0,84(r1) */
label_8009DB18:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r4) */
label_8009DB1C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)88);   /* lwz r0,88(r1) */
label_8009DB20:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)16, cpu->gpr[0]);   /* stw r0,16(r4) */
label_8009DB24:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)92);   /* lwz r0,92(r1) */
label_8009DB28:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r4) */
label_8009DB2C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lwz r0,96(r1) */
label_8009DB30:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)24, cpu->gpr[0]);   /* stw r0,24(r4) */
label_8009DB34:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)100);   /* lwz r0,100(r1) */
label_8009DB38:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)28, cpu->gpr[0]);   /* stw r0,28(r4) */
label_8009DB3C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lwz r0,104(r1) */
label_8009DB40:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)32, cpu->gpr[0]);   /* stw r0,32(r4) */
label_8009DB44:;
    ppc_fp_available_inline(cpu, 0x8009DB44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)108);   /* lfs f0,108(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009DB48:;
    ppc_fp_available_inline(cpu, 0x8009DB48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)36, (f32)cpu->fpr[0]);   /* stfs f0,36(r4) */
label_8009DB4C:;
    ppc_fp_available_inline(cpu, 0x8009DB4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfs f0,112(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009DB50:;
    ppc_fp_available_inline(cpu, 0x8009DB50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)40, (f32)cpu->fpr[0]);   /* stfs f0,40(r4) */
label_8009DB54:;
    ppc_fp_available_inline(cpu, 0x8009DB54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lfs f0,116(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009DB58:;
    ppc_fp_available_inline(cpu, 0x8009DB58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)44, (f32)cpu->fpr[0]);   /* stfs f0,44(r4) */
label_8009DB5C:;
    ppc_fp_available_inline(cpu, 0x8009DB5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lfs f0,120(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009DB60:;
    ppc_fp_available_inline(cpu, 0x8009DB60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)48, (f32)cpu->fpr[0]);   /* stfs f0,48(r4) */
label_8009DB64:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_8009DB68:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r4) */
label_8009DB6C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lwz r0,128(r1) */
label_8009DB70:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)56, cpu->gpr[0]);   /* stw r0,56(r4) */
label_8009DB74:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lwz r0,132(r1) */
label_8009DB78:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)60, cpu->gpr[0]);   /* stw r0,60(r4) */
label_8009DB7C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)136);   /* lwz r0,136(r1) */
label_8009DB80:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)64, cpu->gpr[0]);   /* stw r0,64(r4) */
label_8009DB84:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lwz r0,140(r1) */
label_8009DB88:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r4) */
label_8009DB8C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lwz r0,144(r1) */
label_8009DB90:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)72, cpu->gpr[0]);   /* stw r0,72(r4) */
label_8009DB94:;
    cpu->gpr[4] = cpu->gpr[3] + 0x00010000u;   /* addis r4,r3,1 */
label_8009DB98:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-30372);   /* lwz r3,-30372(r4) */
label_8009DB9C:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_8009DBA0:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)-30372, cpu->gpr[0]);   /* stw r0,-30372(r4) */
label_8009DBA4:;
    goto label_8009DCC0;   /* b 0x8009DCC0 */
label_8009DBA8:;
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_8009DBAC:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8009DCB4;   /* 4, 1, 0x8009DCB4 */
label_8009DBB0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_8009DBB4:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lwz r5,72(r1) */
label_8009DBB8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)2392);   /* lwz r0,2392(r3) */
label_8009DBBC:;
    cpu->gpr[4] = cpu->gpr[3] + 0x00010000u;   /* addis r4,r3,1 */
label_8009DBC0:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-30372);   /* lwz r4,-30372(r4) */
label_8009DBC4:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 3) & 0xFFFFFFF8u;   /* rlwinm r0, r0, 3, 0, 28 */
label_8009DBC8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[5]);   /* stw r5,8(r1) */
label_8009DBCC:;
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[0];   /* add r0, r3, r0 */
label_8009DBD0:;
    { u64 tls_res = (u64)cpu->gpr[0] + (u64)(u32)(s32)2396u;
      cpu->gpr[6] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r6, r0, 2396 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[6]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009DBD4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[4]);   /* stw r4,12(r1) */
label_8009DBD8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DBE4;   /* 12, 2, 0x8009DBE4 */
label_8009DBDC:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)0, cpu->gpr[5]);   /* stw r5,0(r6) */
label_8009DBE0:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)4, cpu->gpr[4]);   /* stw r4,4(r6) */
label_8009DBE4:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)2392);   /* lwz r5,2392(r3) */
label_8009DBE8:;
    cpu->gpr[4] = cpu->gpr[3] + 0x00010000u;   /* addis r4,r3,1 */
label_8009DBEC:;
    cpu->gpr[0] = cpu->gpr[5] + 1u;   /* addi r0,r5,1 */
label_8009DBF0:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)2392, cpu->gpr[0]);   /* stw r0,2392(r3) */
label_8009DBF4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-30372);   /* lwz r0,-30372(r4) */
label_8009DBF8:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 76);   /* mulli r0, r0, 76 */
label_8009DBFC:;
    cpu->gpr[0] = cpu->gpr[4] + cpu->gpr[0];   /* add r0, r4, r0 */
label_8009DC00:;
    { u64 tls_res = (u64)cpu->gpr[0] + (u64)(u32)(s32)-30368u;
      cpu->gpr[4] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r4, r0, -30368 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[4]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009DC04:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DCA0;   /* 12, 2, 0x8009DCA0 */
label_8009DC08:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lwz r0,72(r1) */
label_8009DC0C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r4) */
label_8009DC10:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)76);   /* lwz r0,76(r1) */
label_8009DC14:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r4) */
label_8009DC18:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)80);   /* lwz r0,80(r1) */
label_8009DC1C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r4) */
label_8009DC20:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lwz r0,84(r1) */
label_8009DC24:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r4) */
label_8009DC28:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)88);   /* lwz r0,88(r1) */
label_8009DC2C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)16, cpu->gpr[0]);   /* stw r0,16(r4) */
label_8009DC30:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)92);   /* lwz r0,92(r1) */
label_8009DC34:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r4) */
label_8009DC38:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lwz r0,96(r1) */
label_8009DC3C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)24, cpu->gpr[0]);   /* stw r0,24(r4) */
label_8009DC40:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)100);   /* lwz r0,100(r1) */
label_8009DC44:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)28, cpu->gpr[0]);   /* stw r0,28(r4) */
label_8009DC48:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lwz r0,104(r1) */
label_8009DC4C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)32, cpu->gpr[0]);   /* stw r0,32(r4) */
label_8009DC50:;
    ppc_fp_available_inline(cpu, 0x8009DC50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)108);   /* lfs f0,108(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009DC54:;
    ppc_fp_available_inline(cpu, 0x8009DC54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)36, (f32)cpu->fpr[0]);   /* stfs f0,36(r4) */
label_8009DC58:;
    ppc_fp_available_inline(cpu, 0x8009DC58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfs f0,112(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009DC5C:;
    ppc_fp_available_inline(cpu, 0x8009DC5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)40, (f32)cpu->fpr[0]);   /* stfs f0,40(r4) */
label_8009DC60:;
    ppc_fp_available_inline(cpu, 0x8009DC60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lfs f0,116(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009DC64:;
    ppc_fp_available_inline(cpu, 0x8009DC64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)44, (f32)cpu->fpr[0]);   /* stfs f0,44(r4) */
label_8009DC68:;
    ppc_fp_available_inline(cpu, 0x8009DC68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lfs f0,120(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009DC6C:;
    ppc_fp_available_inline(cpu, 0x8009DC6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)48, (f32)cpu->fpr[0]);   /* stfs f0,48(r4) */
label_8009DC70:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_8009DC74:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r4) */
label_8009DC78:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lwz r0,128(r1) */
label_8009DC7C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)56, cpu->gpr[0]);   /* stw r0,56(r4) */
label_8009DC80:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lwz r0,132(r1) */
label_8009DC84:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)60, cpu->gpr[0]);   /* stw r0,60(r4) */
label_8009DC88:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)136);   /* lwz r0,136(r1) */
label_8009DC8C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)64, cpu->gpr[0]);   /* stw r0,64(r4) */
label_8009DC90:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lwz r0,140(r1) */
label_8009DC94:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r4) */
label_8009DC98:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lwz r0,144(r1) */
label_8009DC9C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)72, cpu->gpr[0]);   /* stw r0,72(r4) */
label_8009DCA0:;
    cpu->gpr[4] = cpu->gpr[3] + 0x00010000u;   /* addis r4,r3,1 */
label_8009DCA4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-30372);   /* lwz r3,-30372(r4) */
label_8009DCA8:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_8009DCAC:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)-30372, cpu->gpr[0]);   /* stw r0,-30372(r4) */
label_8009DCB0:;
    goto label_8009DCC0;   /* b 0x8009DCC0 */
label_8009DCB4:;
    ppc_fp_available_inline(cpu, 0x8009DCB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[31];   /* fmr f1, f31 */
label_8009DCB8:;
    cpu->gpr[3] = cpu->gpr[1] + 72u;   /* addi r3,r1,72 */
label_8009DCBC:;
    cpu->lr = 0x8009DCC0u;   /* the chunk's bl */
    goto label_8009DE60;   /* INLINED: the callee cannot return, so its code is in this region */
label_8009DCC0:;
    cpu->gpr[11] = cpu->gpr[1] + 192u;   /* addi r11,r1,192 */
label_8009DCC4:;
    ppc_fp_available_inline(cpu, 0x8009DCC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)200, false, 0u, false, 0x8009DCC4u);   /* psq_l f31, 200(r1), 0, 0 */
label_8009DCC8:;
    ppc_fp_available_inline(cpu, 0x8009DCC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)192);   /* lfd f31,192(r1) */
label_8009DCCC:;
    cpu->lr = 0x8009DCD0u;   /* continuation of the call at 8009DCCC */
    return 0x80695EECu;
label_8009DE60:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-96; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -96(r1) */
label_8009DE64:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8009DE68:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)100, cpu->gpr[0]);   /* stw r0,100(r1) */
label_8009DE6C:;
    ppc_fp_available_inline(cpu, 0x8009DE6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)88, cpu->fpr[31]);   /* stfd f31,88(r1) */
label_8009DE70:;
    ppc_fp_available_inline(cpu, 0x8009DE70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = cpu->fpr[1];   /* fmr f31, f1 */
label_8009DE74:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)48; for (u32 k = 22u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 22u), cpu->gpr[k]); }   /* stmw r22, 48(r1) */
label_8009DE78:;
    cpu->gpr[23] = cpu->gpr[3];   /* or r23, r3, r3 */
label_8009DE7C:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r29,8(r3) */
label_8009DE80:;
    cpu->gpr[25] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lwz r25,16(r3) */
label_8009DE84:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r30,4(r3) */
label_8009DE88:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r28,12(r3) */
label_8009DE8C:;
    cpu->gpr[4] = cpu->gpr[25];   /* or r4, r25, r25 */
label_8009DE90:;
    cpu->gpr[27] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)24);   /* lwz r27,24(r3) */
label_8009DE94:;
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)28);   /* lwz r26,28(r3) */
label_8009DE98:;
    cpu->gpr[24] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)20);   /* lwz r24,20(r3) */
label_8009DE9C:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r31,8(r29) */
label_8009DEA0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_8009DEA4:;
    cpu->lr = 0x8009DEA8u;   /* continuation of the call at 8009DEA4 */
    return 0x800BDB40u;
}

u32 tls_native_fn_8009DA40(CPUState* cpu) {
    goto label_8009DA40;   /* the region is a graph: enter at the row's pc */
label_8009DA40:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)104, cpu->gpr[3]);   /* stw r3,104(r1) */
label_8009DA44:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r6,-26380(r13) */
label_8009DA48:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8009DA4C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)2388);   /* lwz r0,2388(r6) */
label_8009DA50:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009DA54:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DA80;   /* 12, 2, 0x8009DA80 */
label_8009DA58:;
    cpu->gpr[4] = cpu->gpr[6] + 0x00010000u;   /* addis r4,r6,1 */
label_8009DA5C:;
    cpu->gpr[3] = 4096u;   /* li r3,4096 */
label_8009DA60:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-30372);   /* lwz r4,-30372(r4) */
label_8009DA64:;
    cpu->gpr[0] = cpu->gpr[4] + 4294963200u;   /* addi r0,r4,-4096 */
label_8009DA68:;
    cpu->gpr[3] = cpu->gpr[4] | ~cpu->gpr[3];   /* orc r3, r4, r3 */
label_8009DA6C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 31) & 0x7FFFFFFFu;   /* rlwinm r0, r0, 31, 1, 31 */
label_8009DA70:;
    cpu->gpr[0] = cpu->gpr[3] - cpu->gpr[0];   /* subf r0, r0, r3 */
label_8009DA74:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm. r0, r0, 1, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009DA78:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DA80;   /* 4, 2, 0x8009DA80 */
label_8009DA7C:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_8009DA80:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_8009DA84:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DBA8;   /* 12, 2, 0x8009DBA8 */
label_8009DA88:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_8009DA8C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)920);   /* lwz r0,920(r3) */
label_8009DA90:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009DA94:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DAA4;   /* 4, 2, 0x8009DAA4 */
label_8009DA98:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)760);   /* lwz r0,760(r6) */
label_8009DA9C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 8 */
label_8009DAA0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009DBA8;   /* 4, 2, 0x8009DBA8 */
label_8009DAA4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_8009DAA8:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lwz r5,72(r1) */
label_8009DAAC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)2392);   /* lwz r0,2392(r3) */
label_8009DAB0:;
    cpu->gpr[4] = cpu->gpr[3] + 0x00010000u;   /* addis r4,r3,1 */
label_8009DAB4:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-30372);   /* lwz r4,-30372(r4) */
label_8009DAB8:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 3) & 0xFFFFFFF8u;   /* rlwinm r0, r0, 3, 0, 28 */
label_8009DABC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[5]);   /* stw r5,16(r1) */
label_8009DAC0:;
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[0];   /* add r0, r3, r0 */
label_8009DAC4:;
    { u64 tls_res = (u64)cpu->gpr[0] + (u64)(u32)(s32)2396u;
      cpu->gpr[6] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r6, r0, 2396 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[6]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009DAC8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[4]);   /* stw r4,20(r1) */
label_8009DACC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DAD8;   /* 12, 2, 0x8009DAD8 */
label_8009DAD0:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)0, cpu->gpr[5]);   /* stw r5,0(r6) */
label_8009DAD4:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)4, cpu->gpr[4]);   /* stw r4,4(r6) */
label_8009DAD8:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)2392);   /* lwz r5,2392(r3) */
label_8009DADC:;
    cpu->gpr[4] = cpu->gpr[3] + 0x00010000u;   /* addis r4,r3,1 */
label_8009DAE0:;
    cpu->gpr[0] = cpu->gpr[5] + 1u;   /* addi r0,r5,1 */
label_8009DAE4:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)2392, cpu->gpr[0]);   /* stw r0,2392(r3) */
label_8009DAE8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-30372);   /* lwz r0,-30372(r4) */
label_8009DAEC:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 76);   /* mulli r0, r0, 76 */
label_8009DAF0:;
    cpu->gpr[0] = cpu->gpr[4] + cpu->gpr[0];   /* add r0, r4, r0 */
label_8009DAF4:;
    { u64 tls_res = (u64)cpu->gpr[0] + (u64)(u32)(s32)-30368u;
      cpu->gpr[4] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r4, r0, -30368 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[4]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009DAF8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DB94;   /* 12, 2, 0x8009DB94 */
label_8009DAFC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lwz r0,72(r1) */
label_8009DB00:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r4) */
label_8009DB04:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)76);   /* lwz r0,76(r1) */
label_8009DB08:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r4) */
label_8009DB0C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)80);   /* lwz r0,80(r1) */
label_8009DB10:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r4) */
label_8009DB14:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lwz r0,84(r1) */
label_8009DB18:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r4) */
label_8009DB1C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)88);   /* lwz r0,88(r1) */
label_8009DB20:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)16, cpu->gpr[0]);   /* stw r0,16(r4) */
label_8009DB24:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)92);   /* lwz r0,92(r1) */
label_8009DB28:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r4) */
label_8009DB2C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lwz r0,96(r1) */
label_8009DB30:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)24, cpu->gpr[0]);   /* stw r0,24(r4) */
label_8009DB34:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)100);   /* lwz r0,100(r1) */
label_8009DB38:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)28, cpu->gpr[0]);   /* stw r0,28(r4) */
label_8009DB3C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lwz r0,104(r1) */
label_8009DB40:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)32, cpu->gpr[0]);   /* stw r0,32(r4) */
label_8009DB44:;
    ppc_fp_available_inline(cpu, 0x8009DB44);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)108);   /* lfs f0,108(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009DB48:;
    ppc_fp_available_inline(cpu, 0x8009DB48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)36, (f32)cpu->fpr[0]);   /* stfs f0,36(r4) */
label_8009DB4C:;
    ppc_fp_available_inline(cpu, 0x8009DB4C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfs f0,112(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009DB50:;
    ppc_fp_available_inline(cpu, 0x8009DB50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)40, (f32)cpu->fpr[0]);   /* stfs f0,40(r4) */
label_8009DB54:;
    ppc_fp_available_inline(cpu, 0x8009DB54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lfs f0,116(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009DB58:;
    ppc_fp_available_inline(cpu, 0x8009DB58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)44, (f32)cpu->fpr[0]);   /* stfs f0,44(r4) */
label_8009DB5C:;
    ppc_fp_available_inline(cpu, 0x8009DB5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lfs f0,120(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009DB60:;
    ppc_fp_available_inline(cpu, 0x8009DB60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)48, (f32)cpu->fpr[0]);   /* stfs f0,48(r4) */
label_8009DB64:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_8009DB68:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r4) */
label_8009DB6C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lwz r0,128(r1) */
label_8009DB70:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)56, cpu->gpr[0]);   /* stw r0,56(r4) */
label_8009DB74:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lwz r0,132(r1) */
label_8009DB78:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)60, cpu->gpr[0]);   /* stw r0,60(r4) */
label_8009DB7C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)136);   /* lwz r0,136(r1) */
label_8009DB80:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)64, cpu->gpr[0]);   /* stw r0,64(r4) */
label_8009DB84:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lwz r0,140(r1) */
label_8009DB88:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r4) */
label_8009DB8C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lwz r0,144(r1) */
label_8009DB90:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)72, cpu->gpr[0]);   /* stw r0,72(r4) */
label_8009DB94:;
    cpu->gpr[4] = cpu->gpr[3] + 0x00010000u;   /* addis r4,r3,1 */
label_8009DB98:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-30372);   /* lwz r3,-30372(r4) */
label_8009DB9C:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_8009DBA0:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)-30372, cpu->gpr[0]);   /* stw r0,-30372(r4) */
label_8009DBA4:;
    goto label_8009DCC0;   /* b 0x8009DCC0 */
label_8009DBA8:;
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_8009DBAC:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8009DCB4;   /* 4, 1, 0x8009DCB4 */
label_8009DBB0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_8009DBB4:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lwz r5,72(r1) */
label_8009DBB8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)2392);   /* lwz r0,2392(r3) */
label_8009DBBC:;
    cpu->gpr[4] = cpu->gpr[3] + 0x00010000u;   /* addis r4,r3,1 */
label_8009DBC0:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-30372);   /* lwz r4,-30372(r4) */
label_8009DBC4:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 3) & 0xFFFFFFF8u;   /* rlwinm r0, r0, 3, 0, 28 */
label_8009DBC8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[5]);   /* stw r5,8(r1) */
label_8009DBCC:;
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[0];   /* add r0, r3, r0 */
label_8009DBD0:;
    { u64 tls_res = (u64)cpu->gpr[0] + (u64)(u32)(s32)2396u;
      cpu->gpr[6] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r6, r0, 2396 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[6]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009DBD4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[4]);   /* stw r4,12(r1) */
label_8009DBD8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DBE4;   /* 12, 2, 0x8009DBE4 */
label_8009DBDC:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)0, cpu->gpr[5]);   /* stw r5,0(r6) */
label_8009DBE0:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)4, cpu->gpr[4]);   /* stw r4,4(r6) */
label_8009DBE4:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)2392);   /* lwz r5,2392(r3) */
label_8009DBE8:;
    cpu->gpr[4] = cpu->gpr[3] + 0x00010000u;   /* addis r4,r3,1 */
label_8009DBEC:;
    cpu->gpr[0] = cpu->gpr[5] + 1u;   /* addi r0,r5,1 */
label_8009DBF0:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)2392, cpu->gpr[0]);   /* stw r0,2392(r3) */
label_8009DBF4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-30372);   /* lwz r0,-30372(r4) */
label_8009DBF8:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 76);   /* mulli r0, r0, 76 */
label_8009DBFC:;
    cpu->gpr[0] = cpu->gpr[4] + cpu->gpr[0];   /* add r0, r4, r0 */
label_8009DC00:;
    { u64 tls_res = (u64)cpu->gpr[0] + (u64)(u32)(s32)-30368u;
      cpu->gpr[4] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r4, r0, -30368 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[4]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009DC04:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009DCA0;   /* 12, 2, 0x8009DCA0 */
label_8009DC08:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lwz r0,72(r1) */
label_8009DC0C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r4) */
label_8009DC10:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)76);   /* lwz r0,76(r1) */
label_8009DC14:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r4) */
label_8009DC18:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)80);   /* lwz r0,80(r1) */
label_8009DC1C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r4) */
label_8009DC20:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)84);   /* lwz r0,84(r1) */
label_8009DC24:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r4) */
label_8009DC28:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)88);   /* lwz r0,88(r1) */
label_8009DC2C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)16, cpu->gpr[0]);   /* stw r0,16(r4) */
label_8009DC30:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)92);   /* lwz r0,92(r1) */
label_8009DC34:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r4) */
label_8009DC38:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lwz r0,96(r1) */
label_8009DC3C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)24, cpu->gpr[0]);   /* stw r0,24(r4) */
label_8009DC40:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)100);   /* lwz r0,100(r1) */
label_8009DC44:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)28, cpu->gpr[0]);   /* stw r0,28(r4) */
label_8009DC48:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lwz r0,104(r1) */
label_8009DC4C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)32, cpu->gpr[0]);   /* stw r0,32(r4) */
label_8009DC50:;
    ppc_fp_available_inline(cpu, 0x8009DC50);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)108);   /* lfs f0,108(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009DC54:;
    ppc_fp_available_inline(cpu, 0x8009DC54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)36, (f32)cpu->fpr[0]);   /* stfs f0,36(r4) */
label_8009DC58:;
    ppc_fp_available_inline(cpu, 0x8009DC58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfs f0,112(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009DC5C:;
    ppc_fp_available_inline(cpu, 0x8009DC5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)40, (f32)cpu->fpr[0]);   /* stfs f0,40(r4) */
label_8009DC60:;
    ppc_fp_available_inline(cpu, 0x8009DC60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lfs f0,116(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009DC64:;
    ppc_fp_available_inline(cpu, 0x8009DC64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)44, (f32)cpu->fpr[0]);   /* stfs f0,44(r4) */
label_8009DC68:;
    ppc_fp_available_inline(cpu, 0x8009DC68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lfs f0,120(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8009DC6C:;
    ppc_fp_available_inline(cpu, 0x8009DC6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf32(cpu, cpu->gpr[4] + (u32)(s32)48, (f32)cpu->fpr[0]);   /* stfs f0,48(r4) */
label_8009DC70:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_8009DC74:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r4) */
label_8009DC78:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lwz r0,128(r1) */
label_8009DC7C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)56, cpu->gpr[0]);   /* stw r0,56(r4) */
label_8009DC80:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lwz r0,132(r1) */
label_8009DC84:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)60, cpu->gpr[0]);   /* stw r0,60(r4) */
label_8009DC88:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)136);   /* lwz r0,136(r1) */
label_8009DC8C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)64, cpu->gpr[0]);   /* stw r0,64(r4) */
label_8009DC90:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lwz r0,140(r1) */
label_8009DC94:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r4) */
label_8009DC98:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lwz r0,144(r1) */
label_8009DC9C:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)72, cpu->gpr[0]);   /* stw r0,72(r4) */
label_8009DCA0:;
    cpu->gpr[4] = cpu->gpr[3] + 0x00010000u;   /* addis r4,r3,1 */
label_8009DCA4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-30372);   /* lwz r3,-30372(r4) */
label_8009DCA8:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_8009DCAC:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)-30372, cpu->gpr[0]);   /* stw r0,-30372(r4) */
label_8009DCB0:;
    goto label_8009DCC0;   /* b 0x8009DCC0 */
label_8009DCB4:;
    ppc_fp_available_inline(cpu, 0x8009DCB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[1] = cpu->fpr[31];   /* fmr f1, f31 */
label_8009DCB8:;
    cpu->gpr[3] = cpu->gpr[1] + 72u;   /* addi r3,r1,72 */
label_8009DCBC:;
    cpu->lr = 0x8009DCC0u;   /* the chunk's bl */
    goto label_8009DE60;   /* INLINED: the callee cannot return, so its code is in this region */
label_8009DCC0:;
    cpu->gpr[11] = cpu->gpr[1] + 192u;   /* addi r11,r1,192 */
label_8009DCC4:;
    ppc_fp_available_inline(cpu, 0x8009DCC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)200, false, 0u, false, 0x8009DCC4u);   /* psq_l f31, 200(r1), 0, 0 */
label_8009DCC8:;
    ppc_fp_available_inline(cpu, 0x8009DCC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)192);   /* lfd f31,192(r1) */
label_8009DCCC:;
    cpu->lr = 0x8009DCD0u;   /* continuation of the call at 8009DCCC */
    return 0x80695EECu;
label_8009DE60:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-96; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -96(r1) */
label_8009DE64:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8009DE68:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)100, cpu->gpr[0]);   /* stw r0,100(r1) */
label_8009DE6C:;
    ppc_fp_available_inline(cpu, 0x8009DE6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)88, cpu->fpr[31]);   /* stfd f31,88(r1) */
label_8009DE70:;
    ppc_fp_available_inline(cpu, 0x8009DE70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = cpu->fpr[1];   /* fmr f31, f1 */
label_8009DE74:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)48; for (u32 k = 22u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 22u), cpu->gpr[k]); }   /* stmw r22, 48(r1) */
label_8009DE78:;
    cpu->gpr[23] = cpu->gpr[3];   /* or r23, r3, r3 */
label_8009DE7C:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r29,8(r3) */
label_8009DE80:;
    cpu->gpr[25] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lwz r25,16(r3) */
label_8009DE84:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r30,4(r3) */
label_8009DE88:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r28,12(r3) */
label_8009DE8C:;
    cpu->gpr[4] = cpu->gpr[25];   /* or r4, r25, r25 */
label_8009DE90:;
    cpu->gpr[27] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)24);   /* lwz r27,24(r3) */
label_8009DE94:;
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)28);   /* lwz r26,28(r3) */
label_8009DE98:;
    cpu->gpr[24] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)20);   /* lwz r24,20(r3) */
label_8009DE9C:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r31,8(r29) */
label_8009DEA0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_8009DEA4:;
    cpu->lr = 0x8009DEA8u;   /* continuation of the call at 8009DEA4 */
    return 0x800BDB40u;
}

u32 tls_native_fn_8009DCD0(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)212);   /* lwz r0,212(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 208u;   /* addi r1,r1,208 */
    return cpu->lr;   /* blr */
}
