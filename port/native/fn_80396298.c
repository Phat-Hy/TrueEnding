/* Port of fn_80396298 (0x80396298, game_system_net_login.c) - 3 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80396298  tls_native_fn_80396298  pc  none   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x803962FC  tls_native_fn_803962FC  pc  none  ret:68,yield:0x8039631C,yield:0x80396330,yield:0x80396424,yield:0x80396440,yield:0x8039651C,yield:0x803965B0   # piece 1 (returns the caller's lr from r1+68 - 4 columns?)
// PORT-ROW: 0x803964AC  tls_native_fn_803964AC  pc  none  ret:68,yield:0x8039631C,yield:0x80396330,yield:0x80396424,yield:0x80396440,yield:0x8039651C,yield:0x803965B0   # piece 2 (returns the caller's lr from r1+68 - 4 columns?)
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

u32 tls_native_fn_80396298(CPUState* cpu) {
    goto label_80396298;   /* the region is a graph: enter at the row's pc */
label_80396298:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-64; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -64(r1) */
label_8039629C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_803962A0:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)68);   /* lwz r5,68(r4) */
label_803962A4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r1) */
label_803962A8:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_803962AC:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)16; for (u32 k = 20u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 20u), cpu->gpr[k]); }   /* stmw r20, 16(r1) */
label_803962B0:;
    cpu->gpr[21] = cpu->gpr[3];   /* or r21, r3, r3 */
label_803962B4:;
    cpu->gpr[22] = cpu->gpr[4];   /* or r22, r4, r4 */
label_803962B8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803962F0;   /* 12, 2, 0x803962F0 */
label_803962BC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25232);   /* lwz r3,-25232(r13) */
label_803962C0:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_803962C4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803962F0;   /* 12, 2, 0x803962F0 */
label_803962C8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)22164);   /* lwz r0,22164(r3) */
label_803962CC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_803962D0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803962DC;   /* 12, 2, 0x803962DC */
label_803962D4:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[5], 31) & 0x00000001u;   /* rlwinm r0, r5, 31, 31, 31 */
label_803962D8:;
    goto label_803962E0;   /* b 0x803962E0 */
label_803962DC:;
    cpu->gpr[0] = cpu->gpr[5] & 0x00000001u;   /* rlwinm r0,r5,0,31,31 */
label_803962E0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_803962E4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_803962F0;   /* 4, 2, 0x803962F0 */
label_803962E8:;
    cpu->gpr[3] = 4294967295u;   /* li r3,-1 */
label_803962EC:;
    goto label_803965E8;   /* b 0x803965E8 */
label_803962F0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25232);   /* lwz r3,-25232(r13) */
label_803962F4:;
    cpu->gpr[4] = 27u;   /* li r4,27 */
label_803962F8:;
    cpu->lr = 0x803962FCu;   /* continuation of the call at 803962F8 */
    return 0x80370174u;
label_803965E8:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)16; for (u32 k = 20u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 20u)); }   /* lmw r20, 16(r1) */
label_803965EC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r0,68(r1) */
label_803965F0:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_803965F4:;
    cpu->gpr[1] = cpu->gpr[1] + 64u;   /* addi r1,r1,64 */
label_803965F8:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_803962FC(CPUState* cpu) {
    goto label_803962FC;   /* the region is a graph: enter at the row's pc */
label_803962FC:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)36);   /* lwz r4,36(r22) */
label_80396300:;
    cpu->gpr[29] = cpu->gpr[3];   /* or r29, r3, r3 */
label_80396304:;
    cpu->gpr[30] = cpu->gpr[21] + 128u;   /* addi r30,r21,128 */
label_80396308:;
    cpu->gpr[24] = 4294967295u;   /* li r24,-1 */
label_8039630C:;
    cpu->gpr[23] = cpu->gpr[4] + 4294967295u;   /* addi r23,r4,-1 */
label_80396310:;
    cpu->gpr[31] = 0x68DC0000u;   /* lis r31,26844 */
label_80396314:;
    cpu->gpr[20] = tls_rotl32(cpu->gpr[23], 2) & 0xFFFFFFFCu;   /* rlwinm r20, r23, 2, 0, 29 */
label_80396318:;
    goto label_803964E8;   /* b 0x803964E8 */
label_8039631C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)40);   /* lwz r3,40(r22) */
label_80396320:;
    cpu->gpr[6] = cpu->gpr[21] + 128u;   /* addi r6,r21,128 */
label_80396324:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[21] + (u32)(s32)128);   /* lwz r5,128(r21) */
label_80396328:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[20]);   /* lwzx r4, r3, r20 */
label_8039632C:;
    goto label_8039634C;   /* b 0x8039634C */
label_80396330:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)12);   /* lwz r0,12(r5) */
label_80396334:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r4 */
label_80396338:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_80396348;   /* 12, 0, 0x80396348 */
label_8039633C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[5];   /* or r6, r5, r5 */
label_80396340:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r5,0(r5) */
label_80396344:;
    goto label_8039634C;   /* b 0x8039634C */
label_80396348:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)4);   /* lwz r5,4(r5) */
label_8039634C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_80396350:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80396330u;   /* loop yield: hand the head back */
        goto label_80396330;
    }   /* 4, 2, 0x80396330 */
label_80396354:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[6]); u32 val_b = (u32)(cpu->gpr[30]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r6, r30 */
label_80396358:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80396368;   /* 12, 2, 0x80396368 */
label_8039635C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)12);   /* lwz r0,12(r6) */
label_80396360:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r0 */
label_80396364:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8039636C;   /* 4, 0, 0x8039636C */
label_80396368:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[21] + 128u;   /* addi r6,r21,128 */
label_8039636C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[6]); u32 val_b = (u32)(cpu->gpr[30]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r6, r30 */
label_80396370:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803963A0;   /* 12, 2, 0x803963A0 */
label_80396374:;
    cpu->downcount -= 15u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31] + 4294937517u;   /* addi r3,r31,-29779 */
label_80396378:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)16);   /* lwz r0,16(r6) */
label_8039637C:;
    cpu->gpr[3] = (u32)(((s64)(s32)cpu->gpr[3] * (s64)(s32)cpu->gpr[4]) >> 32);   /* mulhw r3, r3, r4 */
label_80396380:;
    { u32 value = cpu->gpr[3];
      cpu->gpr[3] = (u32)((s32)value >> 12u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 12u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r3, r3, 12 */
label_80396384:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[3], 1) & 0x00000001u;   /* rlwinm r4, r3, 1, 31, 31 */
label_80396388:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[4];   /* add r3, r3, r4 */
label_8039638C:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 2) & 0xFFFFFFFCu;   /* rlwinm r3, r3, 2, 0, 29 */
label_80396390:;
    cpu->gpr[3] = cpu->gpr[21] + cpu->gpr[3];   /* add r3, r21, r3 */
label_80396394:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)100);   /* lwz r3,100(r3) */
label_80396398:;
    cpu->gpr[28] = cpu->gpr[3] + cpu->gpr[0];   /* add r28, r3, r0 */
label_8039639C:;
    goto label_803963A4;   /* b 0x803963A4 */
label_803963A0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[28] = 0u;   /* li r28,0 */
label_803963A4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 0 */
label_803963A8:;
    cpu->gpr[26] = 0u;   /* li r26,0 */
label_803963AC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803964D0;   /* 12, 2, 0x803964D0 */
label_803963B0:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)4);   /* lwz r7,4(r28) */
label_803963B4:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_803963B8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25232);   /* lwz r3,-25232(r13) */
label_803963BC:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_803963C0:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_803963C4:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4304);   /* lwz r4,4304(r3) */
label_803963C8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_803963DC;   /* 4, 2, 0x803963DC */
label_803963CC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)8);   /* lwz r0,8(r28) */
label_803963D0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_803963D4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_803963DC;   /* 4, 2, 0x803963DC */
label_803963D8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 1u;   /* li r6,1 */
label_803963DC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_803963E0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8039640C;   /* 4, 2, 0x8039640C */
label_803963E4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[7]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r7 */
label_803963E8:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_803963EC:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_80396400;   /* 12, 0, 0x80396400 */
label_803963F0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)8);   /* lwz r0,8(r28) */
label_803963F4:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r0 */
label_803963F8:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80396400;   /* 12, 1, 0x80396400 */
label_803963FC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_80396400:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80396404:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8039640C;   /* 4, 2, 0x8039640C */
label_80396408:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8039640C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_80396410:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803964D0;   /* 12, 2, 0x803964D0 */
label_80396414:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[25] = cpu->gpr[28] + 16u;   /* addi r25,r28,16 */
label_80396418:;
    cpu->gpr[26] = 1u;   /* li r26,1 */
label_8039641C:;
    cpu->gpr[27] = 0u;   /* li r27,0 */
label_80396420:;
    goto label_803964C4;   /* b 0x803964C4 */
label_80396424:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)0);   /* lwz r4,0(r25) */
label_80396428:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lwz r5,0(r28) */
label_8039642C:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80396430:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80396494;   /* 4, 0, 0x80396494 */
label_80396434:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[21] + (u32)(s32)316);   /* lwz r3,316(r21) */
label_80396438:;
    cpu->gpr[4] = cpu->gpr[21] + 316u;   /* addi r4,r21,316 */
label_8039643C:;
    goto label_8039645C;   /* b 0x8039645C */
label_80396440:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r0,12(r3) */
label_80396444:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r5 */
label_80396448:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_80396458;   /* 12, 0, 0x80396458 */
label_8039644C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
label_80396450:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r3,0(r3) */
label_80396454:;
    goto label_8039645C;   /* b 0x8039645C */
label_80396458:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r3,4(r3) */
label_8039645C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80396460:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80396440u;   /* loop yield: hand the head back */
        goto label_80396440;
    }   /* 4, 2, 0x80396440 */
label_80396464:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[21] + 316u;   /* addi r0,r21,316 */
label_80396468:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r0 */
label_8039646C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8039647C;   /* 12, 2, 0x8039647C */
label_80396470:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)12);   /* lwz r0,12(r4) */
label_80396474:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r5, r0 */
label_80396478:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80396480;   /* 4, 0, 0x80396480 */
label_8039647C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[21] + 316u;   /* addi r4,r21,316 */
label_80396480:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[21] + 316u;   /* addi r0,r21,316 */
label_80396484:;
    cpu->gpr[0] = cpu->gpr[0] - cpu->gpr[4];   /* subf r0, r4, r0 */
label_80396488:;
    cpu->gpr[0] = cpu->gpr[0] ? (u32)__builtin_clz(cpu->gpr[0]) : 32u;   /* cntlzw r0, r0 */
label_8039648C:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm r3, r0, 27, 5, 31 */
label_80396490:;
    goto label_803964AC;   /* b 0x803964AC */
label_80396494:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)4);   /* lwz r5,4(r25) */
label_80396498:;
    cpu->gpr[3] = cpu->gpr[21];   /* or r3, r21, r21 */
label_8039649C:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)16);   /* lwz r6,16(r25) */
label_803964A0:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)8);   /* lwz r7,8(r25) */
label_803964A4:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)12);   /* lwz r8,12(r25) */
label_803964A8:;
    cpu->lr = 0x803964ACu;   /* continuation of the call at 803964A8 */
    return 0x8039C7F0u;
label_803964AC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_803964B0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_803964BC;   /* 4, 2, 0x803964BC */
label_803964B4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[26] = 0u;   /* li r26,0 */
label_803964B8:;
    goto label_803964D0;   /* b 0x803964D0 */
label_803964BC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[25] = cpu->gpr[25] + 20u;   /* addi r25,r25,20 */
label_803964C0:;
    cpu->gpr[27] = cpu->gpr[27] + 1u;   /* addi r27,r27,1 */
label_803964C4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)176);   /* lwz r0,176(r28) */
label_803964C8:;
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r27, r0 */
label_803964CC:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80396424u;   /* loop yield: hand the head back */
        goto label_80396424;
    }   /* 12, 0, 0x80396424 */
label_803964D0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 0 */
label_803964D4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803964E0;   /* 12, 2, 0x803964E0 */
label_803964D8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[24] = cpu->gpr[23];   /* or r24, r23, r23 */
label_803964DC:;
    goto label_803964F0;   /* b 0x803964F0 */
label_803964E0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[23] = cpu->gpr[23] + 4294967295u;   /* addi r23,r23,-1 */
label_803964E4:;
    cpu->gpr[20] = cpu->gpr[20] + 4294967292u;   /* addi r20,r20,-4 */
label_803964E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[23]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r23, 0 */
label_803964EC:;
    if ((cpu->cr & 0x80000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8039631Cu;   /* loop yield: hand the head back */
        goto label_8039631C;
    }   /* 4, 0, 0x8039631C */
label_803964F0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_803964F4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803965E4;   /* 12, 2, 0x803965E4 */
label_803964F8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r24, 0 */
label_803964FC:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_803965E4;   /* 12, 0, 0x803965E4 */
label_80396500:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)40);   /* lwz r3,40(r22) */
label_80396504:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[24], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r24, 2, 0, 29 */
label_80396508:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[21] + (u32)(s32)128);   /* lwz r5,128(r21) */
label_8039650C:;
    cpu->gpr[6] = cpu->gpr[21] + 128u;   /* addi r6,r21,128 */
label_80396510:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lwzx r4, r3, r0 */
label_80396514:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80396518:;
    goto label_80396538;   /* b 0x80396538 */
label_8039651C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)12);   /* lwz r0,12(r5) */
label_80396520:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r4 */
label_80396524:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_80396534;   /* 12, 0, 0x80396534 */
label_80396528:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[5];   /* or r6, r5, r5 */
label_8039652C:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r5,0(r5) */
label_80396530:;
    goto label_80396538;   /* b 0x80396538 */
label_80396534:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)4);   /* lwz r5,4(r5) */
label_80396538:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_8039653C:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8039651Cu;   /* loop yield: hand the head back */
        goto label_8039651C;
    }   /* 4, 2, 0x8039651C */
label_80396540:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[21] + 128u;   /* addi r0,r21,128 */
label_80396544:;
    { u32 val_a = (u32)(cpu->gpr[6]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r6, r0 */
label_80396548:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80396558;   /* 12, 2, 0x80396558 */
label_8039654C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)12);   /* lwz r0,12(r6) */
label_80396550:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r0 */
label_80396554:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8039655C;   /* 4, 0, 0x8039655C */
label_80396558:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[21] + 128u;   /* addi r6,r21,128 */
label_8039655C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[21] + 128u;   /* addi r0,r21,128 */
label_80396560:;
    { u32 val_a = (u32)(cpu->gpr[6]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r6, r0 */
label_80396564:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80396598;   /* 12, 2, 0x80396598 */
label_80396568:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0x68DC0000u;   /* lis r3,26844 */
label_8039656C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)16);   /* lwz r0,16(r6) */
label_80396570:;
    cpu->gpr[3] = cpu->gpr[3] + 4294937517u;   /* addi r3,r3,-29779 */
label_80396574:;
    cpu->gpr[3] = (u32)(((s64)(s32)cpu->gpr[3] * (s64)(s32)cpu->gpr[4]) >> 32);   /* mulhw r3, r3, r4 */
label_80396578:;
    { u32 value = cpu->gpr[3];
      cpu->gpr[3] = (u32)((s32)value >> 12u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 12u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r3, r3, 12 */
label_8039657C:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[3], 1) & 0x00000001u;   /* rlwinm r4, r3, 1, 31, 31 */
label_80396580:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[4];   /* add r3, r3, r4 */
label_80396584:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 2) & 0xFFFFFFFCu;   /* rlwinm r3, r3, 2, 0, 29 */
label_80396588:;
    cpu->gpr[3] = cpu->gpr[21] + cpu->gpr[3];   /* add r3, r21, r3 */
label_8039658C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)100);   /* lwz r3,100(r3) */
label_80396590:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
label_80396594:;
    goto label_8039659C;   /* b 0x8039659C */
label_80396598:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8039659C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)176);   /* lwz r0,176(r3) */
label_803965A0:;
    cpu->gpr[3] = cpu->gpr[3] + 16u;   /* addi r3,r3,16 */
label_803965A4:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_803965A8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_803965AC:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_803965D8;   /* 4, 1, 0x803965D8 */
label_803965B0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r0,0(r3) */
label_803965B4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_803965B8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_803965D0;   /* 4, 2, 0x803965D0 */
label_803965BC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r0,4(r3) */
label_803965C0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(27u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 27 */
label_803965C4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_803965D0;   /* 4, 2, 0x803965D0 */
label_803965C8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[7] = 1u;   /* li r7,1 */
label_803965CC:;
    goto label_803965D8;   /* b 0x803965D8 */
label_803965D0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[3] + 20u;   /* addi r3,r3,20 */
label_803965D4:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x803965B0u;   /* loop yield: hand the head back */
        goto label_803965B0;
    }   /* 16, 0, 0x803965B0 */
label_803965D8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_803965DC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_803965E4;   /* 4, 2, 0x803965E4 */
label_803965E0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[24] = 4294967295u;   /* li r24,-1 */
label_803965E4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
label_803965E8:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)16; for (u32 k = 20u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 20u)); }   /* lmw r20, 16(r1) */
label_803965EC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r0,68(r1) */
label_803965F0:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_803965F4:;
    cpu->gpr[1] = cpu->gpr[1] + 64u;   /* addi r1,r1,64 */
label_803965F8:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_803964AC(CPUState* cpu) {
    goto label_803964AC;   /* the region is a graph: enter at the row's pc */
label_8039631C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)40);   /* lwz r3,40(r22) */
label_80396320:;
    cpu->gpr[6] = cpu->gpr[21] + 128u;   /* addi r6,r21,128 */
label_80396324:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[21] + (u32)(s32)128);   /* lwz r5,128(r21) */
label_80396328:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[20]);   /* lwzx r4, r3, r20 */
label_8039632C:;
    goto label_8039634C;   /* b 0x8039634C */
label_80396330:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)12);   /* lwz r0,12(r5) */
label_80396334:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r4 */
label_80396338:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_80396348;   /* 12, 0, 0x80396348 */
label_8039633C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[5];   /* or r6, r5, r5 */
label_80396340:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r5,0(r5) */
label_80396344:;
    goto label_8039634C;   /* b 0x8039634C */
label_80396348:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)4);   /* lwz r5,4(r5) */
label_8039634C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_80396350:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80396330u;   /* loop yield: hand the head back */
        goto label_80396330;
    }   /* 4, 2, 0x80396330 */
label_80396354:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[6]); u32 val_b = (u32)(cpu->gpr[30]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r6, r30 */
label_80396358:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80396368;   /* 12, 2, 0x80396368 */
label_8039635C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)12);   /* lwz r0,12(r6) */
label_80396360:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r0 */
label_80396364:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8039636C;   /* 4, 0, 0x8039636C */
label_80396368:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[21] + 128u;   /* addi r6,r21,128 */
label_8039636C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[6]); u32 val_b = (u32)(cpu->gpr[30]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r6, r30 */
label_80396370:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803963A0;   /* 12, 2, 0x803963A0 */
label_80396374:;
    cpu->downcount -= 15u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31] + 4294937517u;   /* addi r3,r31,-29779 */
label_80396378:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)16);   /* lwz r0,16(r6) */
label_8039637C:;
    cpu->gpr[3] = (u32)(((s64)(s32)cpu->gpr[3] * (s64)(s32)cpu->gpr[4]) >> 32);   /* mulhw r3, r3, r4 */
label_80396380:;
    { u32 value = cpu->gpr[3];
      cpu->gpr[3] = (u32)((s32)value >> 12u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 12u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r3, r3, 12 */
label_80396384:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[3], 1) & 0x00000001u;   /* rlwinm r4, r3, 1, 31, 31 */
label_80396388:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[4];   /* add r3, r3, r4 */
label_8039638C:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 2) & 0xFFFFFFFCu;   /* rlwinm r3, r3, 2, 0, 29 */
label_80396390:;
    cpu->gpr[3] = cpu->gpr[21] + cpu->gpr[3];   /* add r3, r21, r3 */
label_80396394:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)100);   /* lwz r3,100(r3) */
label_80396398:;
    cpu->gpr[28] = cpu->gpr[3] + cpu->gpr[0];   /* add r28, r3, r0 */
label_8039639C:;
    goto label_803963A4;   /* b 0x803963A4 */
label_803963A0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[28] = 0u;   /* li r28,0 */
label_803963A4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 0 */
label_803963A8:;
    cpu->gpr[26] = 0u;   /* li r26,0 */
label_803963AC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803964D0;   /* 12, 2, 0x803964D0 */
label_803963B0:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)4);   /* lwz r7,4(r28) */
label_803963B4:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_803963B8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25232);   /* lwz r3,-25232(r13) */
label_803963BC:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_803963C0:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_803963C4:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4304);   /* lwz r4,4304(r3) */
label_803963C8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_803963DC;   /* 4, 2, 0x803963DC */
label_803963CC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)8);   /* lwz r0,8(r28) */
label_803963D0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_803963D4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_803963DC;   /* 4, 2, 0x803963DC */
label_803963D8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 1u;   /* li r6,1 */
label_803963DC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_803963E0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8039640C;   /* 4, 2, 0x8039640C */
label_803963E4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[7]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r7 */
label_803963E8:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_803963EC:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_80396400;   /* 12, 0, 0x80396400 */
label_803963F0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)8);   /* lwz r0,8(r28) */
label_803963F4:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r0 */
label_803963F8:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80396400;   /* 12, 1, 0x80396400 */
label_803963FC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_80396400:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80396404:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8039640C;   /* 4, 2, 0x8039640C */
label_80396408:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8039640C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_80396410:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803964D0;   /* 12, 2, 0x803964D0 */
label_80396414:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[25] = cpu->gpr[28] + 16u;   /* addi r25,r28,16 */
label_80396418:;
    cpu->gpr[26] = 1u;   /* li r26,1 */
label_8039641C:;
    cpu->gpr[27] = 0u;   /* li r27,0 */
label_80396420:;
    goto label_803964C4;   /* b 0x803964C4 */
label_80396424:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)0);   /* lwz r4,0(r25) */
label_80396428:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lwz r5,0(r28) */
label_8039642C:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80396430:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80396494;   /* 4, 0, 0x80396494 */
label_80396434:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[21] + (u32)(s32)316);   /* lwz r3,316(r21) */
label_80396438:;
    cpu->gpr[4] = cpu->gpr[21] + 316u;   /* addi r4,r21,316 */
label_8039643C:;
    goto label_8039645C;   /* b 0x8039645C */
label_80396440:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r0,12(r3) */
label_80396444:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r5 */
label_80396448:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_80396458;   /* 12, 0, 0x80396458 */
label_8039644C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
label_80396450:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r3,0(r3) */
label_80396454:;
    goto label_8039645C;   /* b 0x8039645C */
label_80396458:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r3,4(r3) */
label_8039645C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80396460:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80396440u;   /* loop yield: hand the head back */
        goto label_80396440;
    }   /* 4, 2, 0x80396440 */
label_80396464:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[21] + 316u;   /* addi r0,r21,316 */
label_80396468:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r0 */
label_8039646C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8039647C;   /* 12, 2, 0x8039647C */
label_80396470:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)12);   /* lwz r0,12(r4) */
label_80396474:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r5, r0 */
label_80396478:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80396480;   /* 4, 0, 0x80396480 */
label_8039647C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[21] + 316u;   /* addi r4,r21,316 */
label_80396480:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[21] + 316u;   /* addi r0,r21,316 */
label_80396484:;
    cpu->gpr[0] = cpu->gpr[0] - cpu->gpr[4];   /* subf r0, r4, r0 */
label_80396488:;
    cpu->gpr[0] = cpu->gpr[0] ? (u32)__builtin_clz(cpu->gpr[0]) : 32u;   /* cntlzw r0, r0 */
label_8039648C:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[0], 27) & 0x07FFFFFFu;   /* rlwinm r3, r0, 27, 5, 31 */
label_80396490:;
    goto label_803964AC;   /* b 0x803964AC */
label_80396494:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)4);   /* lwz r5,4(r25) */
label_80396498:;
    cpu->gpr[3] = cpu->gpr[21];   /* or r3, r21, r21 */
label_8039649C:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)16);   /* lwz r6,16(r25) */
label_803964A0:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)8);   /* lwz r7,8(r25) */
label_803964A4:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)12);   /* lwz r8,12(r25) */
label_803964A8:;
    cpu->lr = 0x803964ACu;   /* continuation of the call at 803964A8 */
    return 0x8039C7F0u;
label_803964AC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_803964B0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_803964BC;   /* 4, 2, 0x803964BC */
label_803964B4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[26] = 0u;   /* li r26,0 */
label_803964B8:;
    goto label_803964D0;   /* b 0x803964D0 */
label_803964BC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[25] = cpu->gpr[25] + 20u;   /* addi r25,r25,20 */
label_803964C0:;
    cpu->gpr[27] = cpu->gpr[27] + 1u;   /* addi r27,r27,1 */
label_803964C4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)176);   /* lwz r0,176(r28) */
label_803964C8:;
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r27, r0 */
label_803964CC:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80396424u;   /* loop yield: hand the head back */
        goto label_80396424;
    }   /* 12, 0, 0x80396424 */
label_803964D0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 0 */
label_803964D4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803964E0;   /* 12, 2, 0x803964E0 */
label_803964D8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[24] = cpu->gpr[23];   /* or r24, r23, r23 */
label_803964DC:;
    goto label_803964F0;   /* b 0x803964F0 */
label_803964E0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[23] = cpu->gpr[23] + 4294967295u;   /* addi r23,r23,-1 */
label_803964E4:;
    cpu->gpr[20] = cpu->gpr[20] + 4294967292u;   /* addi r20,r20,-4 */
label_803964E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[23]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r23, 0 */
label_803964EC:;
    if ((cpu->cr & 0x80000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8039631Cu;   /* loop yield: hand the head back */
        goto label_8039631C;
    }   /* 4, 0, 0x8039631C */
label_803964F0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_803964F4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_803965E4;   /* 12, 2, 0x803965E4 */
label_803964F8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r24, 0 */
label_803964FC:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_803965E4;   /* 12, 0, 0x803965E4 */
label_80396500:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)40);   /* lwz r3,40(r22) */
label_80396504:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[24], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r24, 2, 0, 29 */
label_80396508:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[21] + (u32)(s32)128);   /* lwz r5,128(r21) */
label_8039650C:;
    cpu->gpr[6] = cpu->gpr[21] + 128u;   /* addi r6,r21,128 */
label_80396510:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lwzx r4, r3, r0 */
label_80396514:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80396518:;
    goto label_80396538;   /* b 0x80396538 */
label_8039651C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)12);   /* lwz r0,12(r5) */
label_80396520:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r4 */
label_80396524:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_80396534;   /* 12, 0, 0x80396534 */
label_80396528:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[5];   /* or r6, r5, r5 */
label_8039652C:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r5,0(r5) */
label_80396530:;
    goto label_80396538;   /* b 0x80396538 */
label_80396534:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)4);   /* lwz r5,4(r5) */
label_80396538:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_8039653C:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8039651Cu;   /* loop yield: hand the head back */
        goto label_8039651C;
    }   /* 4, 2, 0x8039651C */
label_80396540:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[21] + 128u;   /* addi r0,r21,128 */
label_80396544:;
    { u32 val_a = (u32)(cpu->gpr[6]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r6, r0 */
label_80396548:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80396558;   /* 12, 2, 0x80396558 */
label_8039654C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)12);   /* lwz r0,12(r6) */
label_80396550:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r0 */
label_80396554:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8039655C;   /* 4, 0, 0x8039655C */
label_80396558:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[21] + 128u;   /* addi r6,r21,128 */
label_8039655C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[21] + 128u;   /* addi r0,r21,128 */
label_80396560:;
    { u32 val_a = (u32)(cpu->gpr[6]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r6, r0 */
label_80396564:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80396598;   /* 12, 2, 0x80396598 */
label_80396568:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0x68DC0000u;   /* lis r3,26844 */
label_8039656C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)16);   /* lwz r0,16(r6) */
label_80396570:;
    cpu->gpr[3] = cpu->gpr[3] + 4294937517u;   /* addi r3,r3,-29779 */
label_80396574:;
    cpu->gpr[3] = (u32)(((s64)(s32)cpu->gpr[3] * (s64)(s32)cpu->gpr[4]) >> 32);   /* mulhw r3, r3, r4 */
label_80396578:;
    { u32 value = cpu->gpr[3];
      cpu->gpr[3] = (u32)((s32)value >> 12u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 12u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r3, r3, 12 */
label_8039657C:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[3], 1) & 0x00000001u;   /* rlwinm r4, r3, 1, 31, 31 */
label_80396580:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[4];   /* add r3, r3, r4 */
label_80396584:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 2) & 0xFFFFFFFCu;   /* rlwinm r3, r3, 2, 0, 29 */
label_80396588:;
    cpu->gpr[3] = cpu->gpr[21] + cpu->gpr[3];   /* add r3, r21, r3 */
label_8039658C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)100);   /* lwz r3,100(r3) */
label_80396590:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
label_80396594:;
    goto label_8039659C;   /* b 0x8039659C */
label_80396598:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8039659C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)176);   /* lwz r0,176(r3) */
label_803965A0:;
    cpu->gpr[3] = cpu->gpr[3] + 16u;   /* addi r3,r3,16 */
label_803965A4:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_803965A8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_803965AC:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_803965D8;   /* 4, 1, 0x803965D8 */
label_803965B0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r0,0(r3) */
label_803965B4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_803965B8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_803965D0;   /* 4, 2, 0x803965D0 */
label_803965BC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r0,4(r3) */
label_803965C0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(27u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 27 */
label_803965C4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_803965D0;   /* 4, 2, 0x803965D0 */
label_803965C8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[7] = 1u;   /* li r7,1 */
label_803965CC:;
    goto label_803965D8;   /* b 0x803965D8 */
label_803965D0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[3] + 20u;   /* addi r3,r3,20 */
label_803965D4:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x803965B0u;   /* loop yield: hand the head back */
        goto label_803965B0;
    }   /* 16, 0, 0x803965B0 */
label_803965D8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_803965DC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_803965E4;   /* 4, 2, 0x803965E4 */
label_803965E0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[24] = 4294967295u;   /* li r24,-1 */
label_803965E4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
label_803965E8:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)16; for (u32 k = 20u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 20u)); }   /* lmw r20, 16(r1) */
label_803965EC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r0,68(r1) */
label_803965F0:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_803965F4:;
    cpu->gpr[1] = cpu->gpr[1] + 64u;   /* addi r1,r1,64 */
label_803965F8:;
    return cpu->lr;   /* blr */
}
