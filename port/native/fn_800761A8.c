/* Port of gx_applyRenderState (0x800761A8, game_sequence.c) - 11 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800761A8  tls_native_fn_800761A8  pc  none  yield:0x800761D8   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x80076250  tls_native_fn_80076250  pc  none  0x80617E40	0x80076258   # piece 1
// PORT-ROW: 0x80076258  tls_native_fn_80076258  pc  none  ret:36,yield:0x800761D8   # piece 2 (returns the caller's lr from r1+36 - 4 columns?)
// PORT-ROW: 0x80076274  tls_native_fn_80076274  pc  none  0x80617E40	0x8007627C   # piece 3
// PORT-ROW: 0x8007627C  tls_native_fn_8007627C  pc  none  ret:36,yield:0x800761D8   # piece 4 (returns the caller's lr from r1+36 - 4 columns?)
// PORT-ROW: 0x800762D0  tls_native_fn_800762D0  pc  none  ret:36,yield:0x800761D8   # piece 5 (returns the caller's lr from r1+36 - 4 columns?)
// PORT-ROW: 0x800762E8  tls_native_fn_800762E8  pc  none  ret:36,yield:0x800761D8   # piece 6 (returns the caller's lr from r1+36 - 4 columns?)
// PORT-ROW: 0x80076328  tls_native_fn_80076328  pc  none  ret:36,yield:0x800761D8   # piece 7 (returns the caller's lr from r1+36 - 4 columns?)
// PORT-ROW: 0x80076344  tls_native_fn_80076344  pc  none  ret:36,yield:0x800761D8   # piece 8 (returns the caller's lr from r1+36 - 4 columns?)
// PORT-ROW: 0x80076380  tls_native_fn_80076380  pc  none  0x80617DA0	0x8007638C   # piece 9
// PORT-ROW: 0x8007638C  tls_native_fn_8007638C  pc  none  ret:36,yield:0x800761D8   # piece 10 (returns the caller's lr from r1+36 - 4 columns?)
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

u32 tls_native_fn_800761A8(CPUState* cpu) {
    goto label_800761A8;   /* the region is a graph: enter at the row's pc */
label_800761A8:;
    cpu->downcount -= 22u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
label_800761AC:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800761B0:;
    cpu->gpr[4] = 0x80730000u;   /* lis r4,-32653 */
label_800761B4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
label_800761B8:;
    cpu->gpr[4] = cpu->gpr[4] + 5816u;   /* addi r4,r4,5816 */
label_800761BC:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)8; for (u32 k = 26u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 26u), cpu->gpr[k]); }   /* stmw r26, 8(r1) */
label_800761C0:;
    cpu->gpr[27] = cpu->gpr[3];   /* or r27, r3, r3 */
label_800761C4:;
    cpu->gpr[28] = 0u;   /* li r28,0 */
label_800761C8:;
    cpu->gpr[30] = cpu->gpr[4] + 168u;   /* addi r30,r4,168 */
label_800761CC:;
    cpu->gpr[29] = 1u;   /* li r29,1 */
label_800761D0:;
    cpu->gpr[31] = cpu->gpr[4] + 200u;   /* addi r31,r4,200 */
label_800761D4:;
    cpu->gpr[26] = cpu->gpr[4] + 240u;   /* addi r26,r4,240 */
label_800761D8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)216);   /* lwz r3,216(r27) */
label_800761DC:;
    { u32 sh = cpu->gpr[28] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[29] << sh); }   /* slw r0, r29, r28 */
label_800761E0:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 12) & 0x00000FFFu;   /* rlwinm r3, r3, 12, 20, 31 */
label_800761E4:;
    cpu->gpr[0] = cpu->gpr[3] & cpu->gpr[0];   /* and. r0, r3, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800761E8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007638C;   /* 12, 2, 0x8007638C */
label_800761EC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(7u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 7 */
label_800761F0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007638C;   /* 12, 2, 0x8007638C */
label_800761F4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80076218;   /* 4, 0, 0x80076218 */
label_800761F8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 3 */
label_800761FC:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8007620C;   /* 4, 0, 0x8007620C */
label_80076200:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 0 */
label_80076204:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80076228;   /* 4, 0, 0x80076228 */
label_80076208:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8007638C;   /* b 0x8007638C */
label_8007620C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 6 */
label_80076210:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80076318;   /* 4, 0, 0x80076318 */
label_80076214:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_800762A8;   /* b 0x800762A8 */
label_80076218:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(11u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 11 */
label_8007621C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80076374;   /* 12, 2, 0x80076374 */
label_80076220:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8007638C;   /* 4, 0, 0x8007638C */
label_80076224:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8007632C;   /* b 0x8007632C */
label_80076228:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r3,208(r27) */
label_8007622C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 1) & 0x00000001u;   /* rlwinm. r0, r3, 1, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80076230:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007625C;   /* 12, 2, 0x8007625C */
label_80076234:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 6) & 0x0000001Cu;   /* rlwinm r0, r3, 6, 27, 29 */
label_80076238:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[3], 12) & 0x000000FFu;   /* rlwinm r4, r3, 12, 24, 31 */
label_8007623C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + cpu->gpr[0]);   /* lwzx r3, r30, r0 */
label_80076240:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80076244:;
    cpu->gpr[6] = 7u;   /* li r6,7 */
label_80076248:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_8007624C:;
    cpu->lr = 0x80076250u;   /* continuation of the call at 8007624C */
    return 0x806177B0u;
label_8007625C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 7u;   /* li r3,7 */
label_80076260:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80076264:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80076268:;
    cpu->gpr[6] = 7u;   /* li r6,7 */
label_8007626C:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80076270:;
    cpu->lr = 0x80076274u;   /* continuation of the call at 80076270 */
    return 0x806177B0u;
label_800762A8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r4,208(r27) */
label_800762AC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 13) & 0x00000001u;   /* rlwinm. r0, r4, 13, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800762B0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800762D4;   /* 12, 2, 0x800762D4 */
label_800762B4:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 21) & 0x0000001Cu;   /* rlwinm r0, r4, 21, 27, 29 */
label_800762B8:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[4], 18) & 0x0000001Cu;   /* rlwinm r3, r4, 18, 27, 29 */
label_800762BC:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[31] + cpu->gpr[3]);   /* lwzx r4, r31, r3 */
label_800762C0:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800762C4:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[31] + cpu->gpr[0]);   /* lwzx r5, r31, r0 */
label_800762C8:;
    cpu->gpr[6] = 15u;   /* li r6,15 */
label_800762CC:;
    cpu->lr = 0x800762D0u;   /* continuation of the call at 800762CC */
    return 0x80617D50u;
label_800762D4:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800762D8:;
    cpu->gpr[4] = 4u;   /* li r4,4 */
label_800762DC:;
    cpu->gpr[5] = 5u;   /* li r5,5 */
label_800762E0:;
    cpu->gpr[6] = 15u;   /* li r6,15 */
label_800762E4:;
    cpu->lr = 0x800762E8u;   /* continuation of the call at 800762E4 */
    return 0x80617D50u;
label_80076318:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r0,208(r27) */
label_8007631C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 22) & 0x00000004u;   /* rlwinm r0, r0, 22, 29, 29 */
label_80076320:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[26] + cpu->gpr[0]);   /* lwzx r3, r26, r0 */
label_80076324:;
    cpu->lr = 0x80076328u;   /* continuation of the call at 80076324 */
    return 0x80614A80u;
label_8007632C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r5,208(r27) */
label_80076330:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[5], 27) & 0x0000001Cu;   /* rlwinm r0, r5, 27, 27, 29 */
label_80076334:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[5], 22) & 0x00000001u;   /* rlwinm r3, r5, 22, 31, 31 */
label_80076338:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[30] + cpu->gpr[0]);   /* lwzx r4, r30, r0 */
label_8007633C:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[5], 26) & 0x00000001u;   /* rlwinm r5, r5, 26, 31, 31 */
label_80076340:;
    cpu->lr = 0x80076344u;   /* continuation of the call at 80076340 */
    return 0x80617E00u;
label_80076374:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r0,208(r27) */
label_80076378:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[0], 28) & 0x00000001u;   /* rlwinm r3, r0, 28, 31, 31 */
label_8007637C:;
    cpu->lr = 0x80076380u;   /* continuation of the call at 8007637C */
    return 0x80617DD0u;
label_8007638C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[28] = cpu->gpr[28] + 1u;   /* addi r28,r28,1 */
label_80076390:;
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(12u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 12 */
label_80076394:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800761D8u;   /* loop yield: hand the head back */
        goto label_800761D8;
    }   /* 12, 0, 0x800761D8 */
label_80076398:;
    cpu->downcount -= 21u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)216);   /* lwz r0,216(r27) */
label_8007639C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r3,208(r27) */
label_800763A0:;
    cpu->gpr[0] = cpu->gpr[0] & 0x000FFFFFu;   /* rlwinm r0,r0,0,12,31 */
label_800763A4:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)212, cpu->gpr[3]);   /* stw r3,212(r27) */
label_800763A8:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)216, cpu->gpr[0]);   /* stw r0,216(r27) */
label_800763AC:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)8; for (u32 k = 26u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 26u)); }   /* lmw r26, 8(r1) */
label_800763B0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_800763B4:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800763B8:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_800763BC:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80076250(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x80076258u;
    return 0x80617E40u;
}

u32 tls_native_fn_80076258(CPUState* cpu) {
    goto label_80076258;   /* the region is a graph: enter at the row's pc */
label_800761D8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)216);   /* lwz r3,216(r27) */
label_800761DC:;
    { u32 sh = cpu->gpr[28] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[29] << sh); }   /* slw r0, r29, r28 */
label_800761E0:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 12) & 0x00000FFFu;   /* rlwinm r3, r3, 12, 20, 31 */
label_800761E4:;
    cpu->gpr[0] = cpu->gpr[3] & cpu->gpr[0];   /* and. r0, r3, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800761E8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007638C;   /* 12, 2, 0x8007638C */
label_800761EC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(7u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 7 */
label_800761F0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007638C;   /* 12, 2, 0x8007638C */
label_800761F4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80076218;   /* 4, 0, 0x80076218 */
label_800761F8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 3 */
label_800761FC:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8007620C;   /* 4, 0, 0x8007620C */
label_80076200:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 0 */
label_80076204:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80076228;   /* 4, 0, 0x80076228 */
label_80076208:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8007638C;   /* b 0x8007638C */
label_8007620C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 6 */
label_80076210:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80076318;   /* 4, 0, 0x80076318 */
label_80076214:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_800762A8;   /* b 0x800762A8 */
label_80076218:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(11u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 11 */
label_8007621C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80076374;   /* 12, 2, 0x80076374 */
label_80076220:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8007638C;   /* 4, 0, 0x8007638C */
label_80076224:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8007632C;   /* b 0x8007632C */
label_80076228:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r3,208(r27) */
label_8007622C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 1) & 0x00000001u;   /* rlwinm. r0, r3, 1, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80076230:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007625C;   /* 12, 2, 0x8007625C */
label_80076234:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 6) & 0x0000001Cu;   /* rlwinm r0, r3, 6, 27, 29 */
label_80076238:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[3], 12) & 0x000000FFu;   /* rlwinm r4, r3, 12, 24, 31 */
label_8007623C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + cpu->gpr[0]);   /* lwzx r3, r30, r0 */
label_80076240:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80076244:;
    cpu->gpr[6] = 7u;   /* li r6,7 */
label_80076248:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_8007624C:;
    cpu->lr = 0x80076250u;   /* continuation of the call at 8007624C */
    return 0x806177B0u;
label_80076258:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8007627C;   /* b 0x8007627C */
label_8007625C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 7u;   /* li r3,7 */
label_80076260:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80076264:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80076268:;
    cpu->gpr[6] = 7u;   /* li r6,7 */
label_8007626C:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80076270:;
    cpu->lr = 0x80076274u;   /* continuation of the call at 80076270 */
    return 0x806177B0u;
label_8007627C:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)216);   /* lwz r3,216(r27) */
label_80076280:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 12) & 0x00000FFEu;   /* rlwinm r0, r3, 12, 20, 30 */
label_80076284:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 20u);
      cpu->gpr[3] = (cpu->gpr[3] & 0x000FFFFFu) | (rot & 0xFFF00000u); }   /* rlwimi r3, r0, 20, 0, 11 */
label_80076288:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 12) & 0x00000FFFu;   /* rlwinm r0, r3, 12, 20, 31 */
label_8007628C:;
    cpu->gpr[0] = cpu->gpr[0] & 0xFFFFFFFDu;   /* rlwinm r0,r0,0,31,29 */
label_80076290:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 20u);
      cpu->gpr[3] = (cpu->gpr[3] & 0x000FFFFFu) | (rot & 0xFFF00000u); }   /* rlwimi r3, r0, 20, 0, 11 */
label_80076294:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 12) & 0x00000FFFu;   /* rlwinm r0, r3, 12, 20, 31 */
label_80076298:;
    cpu->gpr[0] = cpu->gpr[0] & 0xFFFFFFFBu;   /* rlwinm r0,r0,0,30,28 */
label_8007629C:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 20u);
      cpu->gpr[3] = (cpu->gpr[3] & 0x000FFFFFu) | (rot & 0xFFF00000u); }   /* rlwimi r3, r0, 20, 0, 11 */
label_800762A0:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)216, cpu->gpr[3]);   /* stw r3,216(r27) */
label_800762A4:;
    goto label_8007638C;   /* b 0x8007638C */
label_800762A8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r4,208(r27) */
label_800762AC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 13) & 0x00000001u;   /* rlwinm. r0, r4, 13, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800762B0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800762D4;   /* 12, 2, 0x800762D4 */
label_800762B4:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 21) & 0x0000001Cu;   /* rlwinm r0, r4, 21, 27, 29 */
label_800762B8:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[4], 18) & 0x0000001Cu;   /* rlwinm r3, r4, 18, 27, 29 */
label_800762BC:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[31] + cpu->gpr[3]);   /* lwzx r4, r31, r3 */
label_800762C0:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800762C4:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[31] + cpu->gpr[0]);   /* lwzx r5, r31, r0 */
label_800762C8:;
    cpu->gpr[6] = 15u;   /* li r6,15 */
label_800762CC:;
    cpu->lr = 0x800762D0u;   /* continuation of the call at 800762CC */
    return 0x80617D50u;
label_800762D4:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800762D8:;
    cpu->gpr[4] = 4u;   /* li r4,4 */
label_800762DC:;
    cpu->gpr[5] = 5u;   /* li r5,5 */
label_800762E0:;
    cpu->gpr[6] = 15u;   /* li r6,15 */
label_800762E4:;
    cpu->lr = 0x800762E8u;   /* continuation of the call at 800762E4 */
    return 0x80617D50u;
label_80076318:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r0,208(r27) */
label_8007631C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 22) & 0x00000004u;   /* rlwinm r0, r0, 22, 29, 29 */
label_80076320:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[26] + cpu->gpr[0]);   /* lwzx r3, r26, r0 */
label_80076324:;
    cpu->lr = 0x80076328u;   /* continuation of the call at 80076324 */
    return 0x80614A80u;
label_8007632C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r5,208(r27) */
label_80076330:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[5], 27) & 0x0000001Cu;   /* rlwinm r0, r5, 27, 27, 29 */
label_80076334:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[5], 22) & 0x00000001u;   /* rlwinm r3, r5, 22, 31, 31 */
label_80076338:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[30] + cpu->gpr[0]);   /* lwzx r4, r30, r0 */
label_8007633C:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[5], 26) & 0x00000001u;   /* rlwinm r5, r5, 26, 31, 31 */
label_80076340:;
    cpu->lr = 0x80076344u;   /* continuation of the call at 80076340 */
    return 0x80617E00u;
label_80076374:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r0,208(r27) */
label_80076378:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[0], 28) & 0x00000001u;   /* rlwinm r3, r0, 28, 31, 31 */
label_8007637C:;
    cpu->lr = 0x80076380u;   /* continuation of the call at 8007637C */
    return 0x80617DD0u;
label_8007638C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[28] = cpu->gpr[28] + 1u;   /* addi r28,r28,1 */
label_80076390:;
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(12u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 12 */
label_80076394:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800761D8u;   /* loop yield: hand the head back */
        goto label_800761D8;
    }   /* 12, 0, 0x800761D8 */
label_80076398:;
    cpu->downcount -= 21u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)216);   /* lwz r0,216(r27) */
label_8007639C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r3,208(r27) */
label_800763A0:;
    cpu->gpr[0] = cpu->gpr[0] & 0x000FFFFFu;   /* rlwinm r0,r0,0,12,31 */
label_800763A4:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)212, cpu->gpr[3]);   /* stw r3,212(r27) */
label_800763A8:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)216, cpu->gpr[0]);   /* stw r0,216(r27) */
label_800763AC:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)8; for (u32 k = 26u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 26u)); }   /* lmw r26, 8(r1) */
label_800763B0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_800763B4:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800763B8:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_800763BC:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80076274(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x8007627Cu;
    return 0x80617E40u;
}

u32 tls_native_fn_8007627C(CPUState* cpu) {
    goto label_8007627C;   /* the region is a graph: enter at the row's pc */
label_800761D8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)216);   /* lwz r3,216(r27) */
label_800761DC:;
    { u32 sh = cpu->gpr[28] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[29] << sh); }   /* slw r0, r29, r28 */
label_800761E0:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 12) & 0x00000FFFu;   /* rlwinm r3, r3, 12, 20, 31 */
label_800761E4:;
    cpu->gpr[0] = cpu->gpr[3] & cpu->gpr[0];   /* and. r0, r3, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800761E8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007638C;   /* 12, 2, 0x8007638C */
label_800761EC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(7u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 7 */
label_800761F0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007638C;   /* 12, 2, 0x8007638C */
label_800761F4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80076218;   /* 4, 0, 0x80076218 */
label_800761F8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 3 */
label_800761FC:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8007620C;   /* 4, 0, 0x8007620C */
label_80076200:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 0 */
label_80076204:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80076228;   /* 4, 0, 0x80076228 */
label_80076208:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8007638C;   /* b 0x8007638C */
label_8007620C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 6 */
label_80076210:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80076318;   /* 4, 0, 0x80076318 */
label_80076214:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_800762A8;   /* b 0x800762A8 */
label_80076218:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(11u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 11 */
label_8007621C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80076374;   /* 12, 2, 0x80076374 */
label_80076220:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8007638C;   /* 4, 0, 0x8007638C */
label_80076224:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8007632C;   /* b 0x8007632C */
label_80076228:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r3,208(r27) */
label_8007622C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 1) & 0x00000001u;   /* rlwinm. r0, r3, 1, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80076230:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007625C;   /* 12, 2, 0x8007625C */
label_80076234:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 6) & 0x0000001Cu;   /* rlwinm r0, r3, 6, 27, 29 */
label_80076238:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[3], 12) & 0x000000FFu;   /* rlwinm r4, r3, 12, 24, 31 */
label_8007623C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + cpu->gpr[0]);   /* lwzx r3, r30, r0 */
label_80076240:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80076244:;
    cpu->gpr[6] = 7u;   /* li r6,7 */
label_80076248:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_8007624C:;
    cpu->lr = 0x80076250u;   /* continuation of the call at 8007624C */
    return 0x806177B0u;
label_8007625C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 7u;   /* li r3,7 */
label_80076260:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80076264:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80076268:;
    cpu->gpr[6] = 7u;   /* li r6,7 */
label_8007626C:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80076270:;
    cpu->lr = 0x80076274u;   /* continuation of the call at 80076270 */
    return 0x806177B0u;
label_8007627C:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)216);   /* lwz r3,216(r27) */
label_80076280:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 12) & 0x00000FFEu;   /* rlwinm r0, r3, 12, 20, 30 */
label_80076284:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 20u);
      cpu->gpr[3] = (cpu->gpr[3] & 0x000FFFFFu) | (rot & 0xFFF00000u); }   /* rlwimi r3, r0, 20, 0, 11 */
label_80076288:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 12) & 0x00000FFFu;   /* rlwinm r0, r3, 12, 20, 31 */
label_8007628C:;
    cpu->gpr[0] = cpu->gpr[0] & 0xFFFFFFFDu;   /* rlwinm r0,r0,0,31,29 */
label_80076290:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 20u);
      cpu->gpr[3] = (cpu->gpr[3] & 0x000FFFFFu) | (rot & 0xFFF00000u); }   /* rlwimi r3, r0, 20, 0, 11 */
label_80076294:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 12) & 0x00000FFFu;   /* rlwinm r0, r3, 12, 20, 31 */
label_80076298:;
    cpu->gpr[0] = cpu->gpr[0] & 0xFFFFFFFBu;   /* rlwinm r0,r0,0,30,28 */
label_8007629C:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 20u);
      cpu->gpr[3] = (cpu->gpr[3] & 0x000FFFFFu) | (rot & 0xFFF00000u); }   /* rlwimi r3, r0, 20, 0, 11 */
label_800762A0:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)216, cpu->gpr[3]);   /* stw r3,216(r27) */
label_800762A4:;
    goto label_8007638C;   /* b 0x8007638C */
label_800762A8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r4,208(r27) */
label_800762AC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 13) & 0x00000001u;   /* rlwinm. r0, r4, 13, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800762B0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800762D4;   /* 12, 2, 0x800762D4 */
label_800762B4:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 21) & 0x0000001Cu;   /* rlwinm r0, r4, 21, 27, 29 */
label_800762B8:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[4], 18) & 0x0000001Cu;   /* rlwinm r3, r4, 18, 27, 29 */
label_800762BC:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[31] + cpu->gpr[3]);   /* lwzx r4, r31, r3 */
label_800762C0:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800762C4:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[31] + cpu->gpr[0]);   /* lwzx r5, r31, r0 */
label_800762C8:;
    cpu->gpr[6] = 15u;   /* li r6,15 */
label_800762CC:;
    cpu->lr = 0x800762D0u;   /* continuation of the call at 800762CC */
    return 0x80617D50u;
label_800762D4:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800762D8:;
    cpu->gpr[4] = 4u;   /* li r4,4 */
label_800762DC:;
    cpu->gpr[5] = 5u;   /* li r5,5 */
label_800762E0:;
    cpu->gpr[6] = 15u;   /* li r6,15 */
label_800762E4:;
    cpu->lr = 0x800762E8u;   /* continuation of the call at 800762E4 */
    return 0x80617D50u;
label_80076318:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r0,208(r27) */
label_8007631C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 22) & 0x00000004u;   /* rlwinm r0, r0, 22, 29, 29 */
label_80076320:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[26] + cpu->gpr[0]);   /* lwzx r3, r26, r0 */
label_80076324:;
    cpu->lr = 0x80076328u;   /* continuation of the call at 80076324 */
    return 0x80614A80u;
label_8007632C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r5,208(r27) */
label_80076330:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[5], 27) & 0x0000001Cu;   /* rlwinm r0, r5, 27, 27, 29 */
label_80076334:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[5], 22) & 0x00000001u;   /* rlwinm r3, r5, 22, 31, 31 */
label_80076338:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[30] + cpu->gpr[0]);   /* lwzx r4, r30, r0 */
label_8007633C:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[5], 26) & 0x00000001u;   /* rlwinm r5, r5, 26, 31, 31 */
label_80076340:;
    cpu->lr = 0x80076344u;   /* continuation of the call at 80076340 */
    return 0x80617E00u;
label_80076374:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r0,208(r27) */
label_80076378:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[0], 28) & 0x00000001u;   /* rlwinm r3, r0, 28, 31, 31 */
label_8007637C:;
    cpu->lr = 0x80076380u;   /* continuation of the call at 8007637C */
    return 0x80617DD0u;
label_8007638C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[28] = cpu->gpr[28] + 1u;   /* addi r28,r28,1 */
label_80076390:;
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(12u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 12 */
label_80076394:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800761D8u;   /* loop yield: hand the head back */
        goto label_800761D8;
    }   /* 12, 0, 0x800761D8 */
label_80076398:;
    cpu->downcount -= 21u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)216);   /* lwz r0,216(r27) */
label_8007639C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r3,208(r27) */
label_800763A0:;
    cpu->gpr[0] = cpu->gpr[0] & 0x000FFFFFu;   /* rlwinm r0,r0,0,12,31 */
label_800763A4:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)212, cpu->gpr[3]);   /* stw r3,212(r27) */
label_800763A8:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)216, cpu->gpr[0]);   /* stw r0,216(r27) */
label_800763AC:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)8; for (u32 k = 26u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 26u)); }   /* lmw r26, 8(r1) */
label_800763B0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_800763B4:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800763B8:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_800763BC:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_800762D0(CPUState* cpu) {
    goto label_800762D0;   /* the region is a graph: enter at the row's pc */
label_800761D8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)216);   /* lwz r3,216(r27) */
label_800761DC:;
    { u32 sh = cpu->gpr[28] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[29] << sh); }   /* slw r0, r29, r28 */
label_800761E0:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 12) & 0x00000FFFu;   /* rlwinm r3, r3, 12, 20, 31 */
label_800761E4:;
    cpu->gpr[0] = cpu->gpr[3] & cpu->gpr[0];   /* and. r0, r3, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800761E8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007638C;   /* 12, 2, 0x8007638C */
label_800761EC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(7u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 7 */
label_800761F0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007638C;   /* 12, 2, 0x8007638C */
label_800761F4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80076218;   /* 4, 0, 0x80076218 */
label_800761F8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 3 */
label_800761FC:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8007620C;   /* 4, 0, 0x8007620C */
label_80076200:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 0 */
label_80076204:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80076228;   /* 4, 0, 0x80076228 */
label_80076208:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8007638C;   /* b 0x8007638C */
label_8007620C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 6 */
label_80076210:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80076318;   /* 4, 0, 0x80076318 */
label_80076214:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_800762A8;   /* b 0x800762A8 */
label_80076218:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(11u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 11 */
label_8007621C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80076374;   /* 12, 2, 0x80076374 */
label_80076220:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8007638C;   /* 4, 0, 0x8007638C */
label_80076224:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8007632C;   /* b 0x8007632C */
label_80076228:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r3,208(r27) */
label_8007622C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 1) & 0x00000001u;   /* rlwinm. r0, r3, 1, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80076230:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007625C;   /* 12, 2, 0x8007625C */
label_80076234:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 6) & 0x0000001Cu;   /* rlwinm r0, r3, 6, 27, 29 */
label_80076238:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[3], 12) & 0x000000FFu;   /* rlwinm r4, r3, 12, 24, 31 */
label_8007623C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + cpu->gpr[0]);   /* lwzx r3, r30, r0 */
label_80076240:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80076244:;
    cpu->gpr[6] = 7u;   /* li r6,7 */
label_80076248:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_8007624C:;
    cpu->lr = 0x80076250u;   /* continuation of the call at 8007624C */
    return 0x806177B0u;
label_8007625C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 7u;   /* li r3,7 */
label_80076260:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80076264:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80076268:;
    cpu->gpr[6] = 7u;   /* li r6,7 */
label_8007626C:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80076270:;
    cpu->lr = 0x80076274u;   /* continuation of the call at 80076270 */
    return 0x806177B0u;
label_800762A8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r4,208(r27) */
label_800762AC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 13) & 0x00000001u;   /* rlwinm. r0, r4, 13, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800762B0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800762D4;   /* 12, 2, 0x800762D4 */
label_800762B4:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 21) & 0x0000001Cu;   /* rlwinm r0, r4, 21, 27, 29 */
label_800762B8:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[4], 18) & 0x0000001Cu;   /* rlwinm r3, r4, 18, 27, 29 */
label_800762BC:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[31] + cpu->gpr[3]);   /* lwzx r4, r31, r3 */
label_800762C0:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800762C4:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[31] + cpu->gpr[0]);   /* lwzx r5, r31, r0 */
label_800762C8:;
    cpu->gpr[6] = 15u;   /* li r6,15 */
label_800762CC:;
    cpu->lr = 0x800762D0u;   /* continuation of the call at 800762CC */
    return 0x80617D50u;
label_800762D0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_800762E8;   /* b 0x800762E8 */
label_800762D4:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800762D8:;
    cpu->gpr[4] = 4u;   /* li r4,4 */
label_800762DC:;
    cpu->gpr[5] = 5u;   /* li r5,5 */
label_800762E0:;
    cpu->gpr[6] = 15u;   /* li r6,15 */
label_800762E4:;
    cpu->lr = 0x800762E8u;   /* continuation of the call at 800762E4 */
    return 0x80617D50u;
label_800762E8:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)216);   /* lwz r3,216(r27) */
label_800762EC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 12) & 0x00000FFFu;   /* rlwinm r0, r3, 12, 20, 31 */
label_800762F0:;
    cpu->gpr[0] = cpu->gpr[0] & 0xFFFFFFF7u;   /* rlwinm r0,r0,0,29,27 */
label_800762F4:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 20u);
      cpu->gpr[3] = (cpu->gpr[3] & 0x000FFFFFu) | (rot & 0xFFF00000u); }   /* rlwimi r3, r0, 20, 0, 11 */
label_800762F8:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 12) & 0x00000FFFu;   /* rlwinm r0, r3, 12, 20, 31 */
label_800762FC:;
    cpu->gpr[0] = cpu->gpr[0] & 0xFFFFFFEFu;   /* rlwinm r0,r0,0,28,26 */
label_80076300:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 20u);
      cpu->gpr[3] = (cpu->gpr[3] & 0x000FFFFFu) | (rot & 0xFFF00000u); }   /* rlwimi r3, r0, 20, 0, 11 */
label_80076304:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 12) & 0x00000FFFu;   /* rlwinm r0, r3, 12, 20, 31 */
label_80076308:;
    cpu->gpr[0] = cpu->gpr[0] & 0xFFFFFFDFu;   /* rlwinm r0,r0,0,27,25 */
label_8007630C:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 20u);
      cpu->gpr[3] = (cpu->gpr[3] & 0x000FFFFFu) | (rot & 0xFFF00000u); }   /* rlwimi r3, r0, 20, 0, 11 */
label_80076310:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)216, cpu->gpr[3]);   /* stw r3,216(r27) */
label_80076314:;
    goto label_8007638C;   /* b 0x8007638C */
label_80076318:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r0,208(r27) */
label_8007631C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 22) & 0x00000004u;   /* rlwinm r0, r0, 22, 29, 29 */
label_80076320:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[26] + cpu->gpr[0]);   /* lwzx r3, r26, r0 */
label_80076324:;
    cpu->lr = 0x80076328u;   /* continuation of the call at 80076324 */
    return 0x80614A80u;
label_8007632C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r5,208(r27) */
label_80076330:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[5], 27) & 0x0000001Cu;   /* rlwinm r0, r5, 27, 27, 29 */
label_80076334:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[5], 22) & 0x00000001u;   /* rlwinm r3, r5, 22, 31, 31 */
label_80076338:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[30] + cpu->gpr[0]);   /* lwzx r4, r30, r0 */
label_8007633C:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[5], 26) & 0x00000001u;   /* rlwinm r5, r5, 26, 31, 31 */
label_80076340:;
    cpu->lr = 0x80076344u;   /* continuation of the call at 80076340 */
    return 0x80617E00u;
label_80076374:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r0,208(r27) */
label_80076378:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[0], 28) & 0x00000001u;   /* rlwinm r3, r0, 28, 31, 31 */
label_8007637C:;
    cpu->lr = 0x80076380u;   /* continuation of the call at 8007637C */
    return 0x80617DD0u;
label_8007638C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[28] = cpu->gpr[28] + 1u;   /* addi r28,r28,1 */
label_80076390:;
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(12u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 12 */
label_80076394:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800761D8u;   /* loop yield: hand the head back */
        goto label_800761D8;
    }   /* 12, 0, 0x800761D8 */
label_80076398:;
    cpu->downcount -= 21u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)216);   /* lwz r0,216(r27) */
label_8007639C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r3,208(r27) */
label_800763A0:;
    cpu->gpr[0] = cpu->gpr[0] & 0x000FFFFFu;   /* rlwinm r0,r0,0,12,31 */
label_800763A4:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)212, cpu->gpr[3]);   /* stw r3,212(r27) */
label_800763A8:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)216, cpu->gpr[0]);   /* stw r0,216(r27) */
label_800763AC:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)8; for (u32 k = 26u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 26u)); }   /* lmw r26, 8(r1) */
label_800763B0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_800763B4:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800763B8:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_800763BC:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_800762E8(CPUState* cpu) {
    goto label_800762E8;   /* the region is a graph: enter at the row's pc */
label_800761D8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)216);   /* lwz r3,216(r27) */
label_800761DC:;
    { u32 sh = cpu->gpr[28] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[29] << sh); }   /* slw r0, r29, r28 */
label_800761E0:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 12) & 0x00000FFFu;   /* rlwinm r3, r3, 12, 20, 31 */
label_800761E4:;
    cpu->gpr[0] = cpu->gpr[3] & cpu->gpr[0];   /* and. r0, r3, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800761E8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007638C;   /* 12, 2, 0x8007638C */
label_800761EC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(7u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 7 */
label_800761F0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007638C;   /* 12, 2, 0x8007638C */
label_800761F4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80076218;   /* 4, 0, 0x80076218 */
label_800761F8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 3 */
label_800761FC:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8007620C;   /* 4, 0, 0x8007620C */
label_80076200:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 0 */
label_80076204:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80076228;   /* 4, 0, 0x80076228 */
label_80076208:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8007638C;   /* b 0x8007638C */
label_8007620C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 6 */
label_80076210:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80076318;   /* 4, 0, 0x80076318 */
label_80076214:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_800762A8;   /* b 0x800762A8 */
label_80076218:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(11u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 11 */
label_8007621C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80076374;   /* 12, 2, 0x80076374 */
label_80076220:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8007638C;   /* 4, 0, 0x8007638C */
label_80076224:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8007632C;   /* b 0x8007632C */
label_80076228:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r3,208(r27) */
label_8007622C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 1) & 0x00000001u;   /* rlwinm. r0, r3, 1, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80076230:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007625C;   /* 12, 2, 0x8007625C */
label_80076234:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 6) & 0x0000001Cu;   /* rlwinm r0, r3, 6, 27, 29 */
label_80076238:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[3], 12) & 0x000000FFu;   /* rlwinm r4, r3, 12, 24, 31 */
label_8007623C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + cpu->gpr[0]);   /* lwzx r3, r30, r0 */
label_80076240:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80076244:;
    cpu->gpr[6] = 7u;   /* li r6,7 */
label_80076248:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_8007624C:;
    cpu->lr = 0x80076250u;   /* continuation of the call at 8007624C */
    return 0x806177B0u;
label_8007625C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 7u;   /* li r3,7 */
label_80076260:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80076264:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80076268:;
    cpu->gpr[6] = 7u;   /* li r6,7 */
label_8007626C:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80076270:;
    cpu->lr = 0x80076274u;   /* continuation of the call at 80076270 */
    return 0x806177B0u;
label_800762A8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r4,208(r27) */
label_800762AC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 13) & 0x00000001u;   /* rlwinm. r0, r4, 13, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800762B0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800762D4;   /* 12, 2, 0x800762D4 */
label_800762B4:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 21) & 0x0000001Cu;   /* rlwinm r0, r4, 21, 27, 29 */
label_800762B8:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[4], 18) & 0x0000001Cu;   /* rlwinm r3, r4, 18, 27, 29 */
label_800762BC:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[31] + cpu->gpr[3]);   /* lwzx r4, r31, r3 */
label_800762C0:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800762C4:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[31] + cpu->gpr[0]);   /* lwzx r5, r31, r0 */
label_800762C8:;
    cpu->gpr[6] = 15u;   /* li r6,15 */
label_800762CC:;
    cpu->lr = 0x800762D0u;   /* continuation of the call at 800762CC */
    return 0x80617D50u;
label_800762D4:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800762D8:;
    cpu->gpr[4] = 4u;   /* li r4,4 */
label_800762DC:;
    cpu->gpr[5] = 5u;   /* li r5,5 */
label_800762E0:;
    cpu->gpr[6] = 15u;   /* li r6,15 */
label_800762E4:;
    cpu->lr = 0x800762E8u;   /* continuation of the call at 800762E4 */
    return 0x80617D50u;
label_800762E8:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)216);   /* lwz r3,216(r27) */
label_800762EC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 12) & 0x00000FFFu;   /* rlwinm r0, r3, 12, 20, 31 */
label_800762F0:;
    cpu->gpr[0] = cpu->gpr[0] & 0xFFFFFFF7u;   /* rlwinm r0,r0,0,29,27 */
label_800762F4:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 20u);
      cpu->gpr[3] = (cpu->gpr[3] & 0x000FFFFFu) | (rot & 0xFFF00000u); }   /* rlwimi r3, r0, 20, 0, 11 */
label_800762F8:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 12) & 0x00000FFFu;   /* rlwinm r0, r3, 12, 20, 31 */
label_800762FC:;
    cpu->gpr[0] = cpu->gpr[0] & 0xFFFFFFEFu;   /* rlwinm r0,r0,0,28,26 */
label_80076300:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 20u);
      cpu->gpr[3] = (cpu->gpr[3] & 0x000FFFFFu) | (rot & 0xFFF00000u); }   /* rlwimi r3, r0, 20, 0, 11 */
label_80076304:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 12) & 0x00000FFFu;   /* rlwinm r0, r3, 12, 20, 31 */
label_80076308:;
    cpu->gpr[0] = cpu->gpr[0] & 0xFFFFFFDFu;   /* rlwinm r0,r0,0,27,25 */
label_8007630C:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 20u);
      cpu->gpr[3] = (cpu->gpr[3] & 0x000FFFFFu) | (rot & 0xFFF00000u); }   /* rlwimi r3, r0, 20, 0, 11 */
label_80076310:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)216, cpu->gpr[3]);   /* stw r3,216(r27) */
label_80076314:;
    goto label_8007638C;   /* b 0x8007638C */
label_80076318:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r0,208(r27) */
label_8007631C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 22) & 0x00000004u;   /* rlwinm r0, r0, 22, 29, 29 */
label_80076320:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[26] + cpu->gpr[0]);   /* lwzx r3, r26, r0 */
label_80076324:;
    cpu->lr = 0x80076328u;   /* continuation of the call at 80076324 */
    return 0x80614A80u;
label_8007632C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r5,208(r27) */
label_80076330:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[5], 27) & 0x0000001Cu;   /* rlwinm r0, r5, 27, 27, 29 */
label_80076334:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[5], 22) & 0x00000001u;   /* rlwinm r3, r5, 22, 31, 31 */
label_80076338:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[30] + cpu->gpr[0]);   /* lwzx r4, r30, r0 */
label_8007633C:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[5], 26) & 0x00000001u;   /* rlwinm r5, r5, 26, 31, 31 */
label_80076340:;
    cpu->lr = 0x80076344u;   /* continuation of the call at 80076340 */
    return 0x80617E00u;
label_80076374:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r0,208(r27) */
label_80076378:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[0], 28) & 0x00000001u;   /* rlwinm r3, r0, 28, 31, 31 */
label_8007637C:;
    cpu->lr = 0x80076380u;   /* continuation of the call at 8007637C */
    return 0x80617DD0u;
label_8007638C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[28] = cpu->gpr[28] + 1u;   /* addi r28,r28,1 */
label_80076390:;
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(12u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 12 */
label_80076394:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800761D8u;   /* loop yield: hand the head back */
        goto label_800761D8;
    }   /* 12, 0, 0x800761D8 */
label_80076398:;
    cpu->downcount -= 21u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)216);   /* lwz r0,216(r27) */
label_8007639C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r3,208(r27) */
label_800763A0:;
    cpu->gpr[0] = cpu->gpr[0] & 0x000FFFFFu;   /* rlwinm r0,r0,0,12,31 */
label_800763A4:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)212, cpu->gpr[3]);   /* stw r3,212(r27) */
label_800763A8:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)216, cpu->gpr[0]);   /* stw r0,216(r27) */
label_800763AC:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)8; for (u32 k = 26u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 26u)); }   /* lmw r26, 8(r1) */
label_800763B0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_800763B4:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800763B8:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_800763BC:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80076328(CPUState* cpu) {
    goto label_80076328;   /* the region is a graph: enter at the row's pc */
label_800761D8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)216);   /* lwz r3,216(r27) */
label_800761DC:;
    { u32 sh = cpu->gpr[28] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[29] << sh); }   /* slw r0, r29, r28 */
label_800761E0:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 12) & 0x00000FFFu;   /* rlwinm r3, r3, 12, 20, 31 */
label_800761E4:;
    cpu->gpr[0] = cpu->gpr[3] & cpu->gpr[0];   /* and. r0, r3, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800761E8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007638C;   /* 12, 2, 0x8007638C */
label_800761EC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(7u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 7 */
label_800761F0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007638C;   /* 12, 2, 0x8007638C */
label_800761F4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80076218;   /* 4, 0, 0x80076218 */
label_800761F8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 3 */
label_800761FC:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8007620C;   /* 4, 0, 0x8007620C */
label_80076200:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 0 */
label_80076204:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80076228;   /* 4, 0, 0x80076228 */
label_80076208:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8007638C;   /* b 0x8007638C */
label_8007620C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 6 */
label_80076210:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80076318;   /* 4, 0, 0x80076318 */
label_80076214:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_800762A8;   /* b 0x800762A8 */
label_80076218:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(11u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 11 */
label_8007621C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80076374;   /* 12, 2, 0x80076374 */
label_80076220:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8007638C;   /* 4, 0, 0x8007638C */
label_80076224:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8007632C;   /* b 0x8007632C */
label_80076228:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r3,208(r27) */
label_8007622C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 1) & 0x00000001u;   /* rlwinm. r0, r3, 1, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80076230:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007625C;   /* 12, 2, 0x8007625C */
label_80076234:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 6) & 0x0000001Cu;   /* rlwinm r0, r3, 6, 27, 29 */
label_80076238:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[3], 12) & 0x000000FFu;   /* rlwinm r4, r3, 12, 24, 31 */
label_8007623C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + cpu->gpr[0]);   /* lwzx r3, r30, r0 */
label_80076240:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80076244:;
    cpu->gpr[6] = 7u;   /* li r6,7 */
label_80076248:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_8007624C:;
    cpu->lr = 0x80076250u;   /* continuation of the call at 8007624C */
    return 0x806177B0u;
label_8007625C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 7u;   /* li r3,7 */
label_80076260:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80076264:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80076268:;
    cpu->gpr[6] = 7u;   /* li r6,7 */
label_8007626C:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80076270:;
    cpu->lr = 0x80076274u;   /* continuation of the call at 80076270 */
    return 0x806177B0u;
label_800762A8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r4,208(r27) */
label_800762AC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 13) & 0x00000001u;   /* rlwinm. r0, r4, 13, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800762B0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800762D4;   /* 12, 2, 0x800762D4 */
label_800762B4:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 21) & 0x0000001Cu;   /* rlwinm r0, r4, 21, 27, 29 */
label_800762B8:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[4], 18) & 0x0000001Cu;   /* rlwinm r3, r4, 18, 27, 29 */
label_800762BC:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[31] + cpu->gpr[3]);   /* lwzx r4, r31, r3 */
label_800762C0:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800762C4:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[31] + cpu->gpr[0]);   /* lwzx r5, r31, r0 */
label_800762C8:;
    cpu->gpr[6] = 15u;   /* li r6,15 */
label_800762CC:;
    cpu->lr = 0x800762D0u;   /* continuation of the call at 800762CC */
    return 0x80617D50u;
label_800762D4:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800762D8:;
    cpu->gpr[4] = 4u;   /* li r4,4 */
label_800762DC:;
    cpu->gpr[5] = 5u;   /* li r5,5 */
label_800762E0:;
    cpu->gpr[6] = 15u;   /* li r6,15 */
label_800762E4:;
    cpu->lr = 0x800762E8u;   /* continuation of the call at 800762E4 */
    return 0x80617D50u;
label_80076318:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r0,208(r27) */
label_8007631C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 22) & 0x00000004u;   /* rlwinm r0, r0, 22, 29, 29 */
label_80076320:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[26] + cpu->gpr[0]);   /* lwzx r3, r26, r0 */
label_80076324:;
    cpu->lr = 0x80076328u;   /* continuation of the call at 80076324 */
    return 0x80614A80u;
label_80076328:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8007638C;   /* b 0x8007638C */
label_8007632C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r5,208(r27) */
label_80076330:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[5], 27) & 0x0000001Cu;   /* rlwinm r0, r5, 27, 27, 29 */
label_80076334:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[5], 22) & 0x00000001u;   /* rlwinm r3, r5, 22, 31, 31 */
label_80076338:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[30] + cpu->gpr[0]);   /* lwzx r4, r30, r0 */
label_8007633C:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[5], 26) & 0x00000001u;   /* rlwinm r5, r5, 26, 31, 31 */
label_80076340:;
    cpu->lr = 0x80076344u;   /* continuation of the call at 80076340 */
    return 0x80617E00u;
label_80076374:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r0,208(r27) */
label_80076378:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[0], 28) & 0x00000001u;   /* rlwinm r3, r0, 28, 31, 31 */
label_8007637C:;
    cpu->lr = 0x80076380u;   /* continuation of the call at 8007637C */
    return 0x80617DD0u;
label_8007638C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[28] = cpu->gpr[28] + 1u;   /* addi r28,r28,1 */
label_80076390:;
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(12u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 12 */
label_80076394:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800761D8u;   /* loop yield: hand the head back */
        goto label_800761D8;
    }   /* 12, 0, 0x800761D8 */
label_80076398:;
    cpu->downcount -= 21u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)216);   /* lwz r0,216(r27) */
label_8007639C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r3,208(r27) */
label_800763A0:;
    cpu->gpr[0] = cpu->gpr[0] & 0x000FFFFFu;   /* rlwinm r0,r0,0,12,31 */
label_800763A4:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)212, cpu->gpr[3]);   /* stw r3,212(r27) */
label_800763A8:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)216, cpu->gpr[0]);   /* stw r0,216(r27) */
label_800763AC:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)8; for (u32 k = 26u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 26u)); }   /* lmw r26, 8(r1) */
label_800763B0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_800763B4:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800763B8:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_800763BC:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80076344(CPUState* cpu) {
    goto label_80076344;   /* the region is a graph: enter at the row's pc */
label_800761D8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)216);   /* lwz r3,216(r27) */
label_800761DC:;
    { u32 sh = cpu->gpr[28] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[29] << sh); }   /* slw r0, r29, r28 */
label_800761E0:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 12) & 0x00000FFFu;   /* rlwinm r3, r3, 12, 20, 31 */
label_800761E4:;
    cpu->gpr[0] = cpu->gpr[3] & cpu->gpr[0];   /* and. r0, r3, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800761E8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007638C;   /* 12, 2, 0x8007638C */
label_800761EC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(7u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 7 */
label_800761F0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007638C;   /* 12, 2, 0x8007638C */
label_800761F4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80076218;   /* 4, 0, 0x80076218 */
label_800761F8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 3 */
label_800761FC:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8007620C;   /* 4, 0, 0x8007620C */
label_80076200:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 0 */
label_80076204:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80076228;   /* 4, 0, 0x80076228 */
label_80076208:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8007638C;   /* b 0x8007638C */
label_8007620C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 6 */
label_80076210:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80076318;   /* 4, 0, 0x80076318 */
label_80076214:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_800762A8;   /* b 0x800762A8 */
label_80076218:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(11u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 11 */
label_8007621C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80076374;   /* 12, 2, 0x80076374 */
label_80076220:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8007638C;   /* 4, 0, 0x8007638C */
label_80076224:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8007632C;   /* b 0x8007632C */
label_80076228:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r3,208(r27) */
label_8007622C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 1) & 0x00000001u;   /* rlwinm. r0, r3, 1, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80076230:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007625C;   /* 12, 2, 0x8007625C */
label_80076234:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 6) & 0x0000001Cu;   /* rlwinm r0, r3, 6, 27, 29 */
label_80076238:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[3], 12) & 0x000000FFu;   /* rlwinm r4, r3, 12, 24, 31 */
label_8007623C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + cpu->gpr[0]);   /* lwzx r3, r30, r0 */
label_80076240:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80076244:;
    cpu->gpr[6] = 7u;   /* li r6,7 */
label_80076248:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_8007624C:;
    cpu->lr = 0x80076250u;   /* continuation of the call at 8007624C */
    return 0x806177B0u;
label_8007625C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 7u;   /* li r3,7 */
label_80076260:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80076264:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80076268:;
    cpu->gpr[6] = 7u;   /* li r6,7 */
label_8007626C:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80076270:;
    cpu->lr = 0x80076274u;   /* continuation of the call at 80076270 */
    return 0x806177B0u;
label_800762A8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r4,208(r27) */
label_800762AC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 13) & 0x00000001u;   /* rlwinm. r0, r4, 13, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800762B0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800762D4;   /* 12, 2, 0x800762D4 */
label_800762B4:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 21) & 0x0000001Cu;   /* rlwinm r0, r4, 21, 27, 29 */
label_800762B8:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[4], 18) & 0x0000001Cu;   /* rlwinm r3, r4, 18, 27, 29 */
label_800762BC:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[31] + cpu->gpr[3]);   /* lwzx r4, r31, r3 */
label_800762C0:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800762C4:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[31] + cpu->gpr[0]);   /* lwzx r5, r31, r0 */
label_800762C8:;
    cpu->gpr[6] = 15u;   /* li r6,15 */
label_800762CC:;
    cpu->lr = 0x800762D0u;   /* continuation of the call at 800762CC */
    return 0x80617D50u;
label_800762D4:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800762D8:;
    cpu->gpr[4] = 4u;   /* li r4,4 */
label_800762DC:;
    cpu->gpr[5] = 5u;   /* li r5,5 */
label_800762E0:;
    cpu->gpr[6] = 15u;   /* li r6,15 */
label_800762E4:;
    cpu->lr = 0x800762E8u;   /* continuation of the call at 800762E4 */
    return 0x80617D50u;
label_80076318:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r0,208(r27) */
label_8007631C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 22) & 0x00000004u;   /* rlwinm r0, r0, 22, 29, 29 */
label_80076320:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[26] + cpu->gpr[0]);   /* lwzx r3, r26, r0 */
label_80076324:;
    cpu->lr = 0x80076328u;   /* continuation of the call at 80076324 */
    return 0x80614A80u;
label_8007632C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r5,208(r27) */
label_80076330:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[5], 27) & 0x0000001Cu;   /* rlwinm r0, r5, 27, 27, 29 */
label_80076334:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[5], 22) & 0x00000001u;   /* rlwinm r3, r5, 22, 31, 31 */
label_80076338:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[30] + cpu->gpr[0]);   /* lwzx r4, r30, r0 */
label_8007633C:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[5], 26) & 0x00000001u;   /* rlwinm r5, r5, 26, 31, 31 */
label_80076340:;
    cpu->lr = 0x80076344u;   /* continuation of the call at 80076340 */
    return 0x80617E00u;
label_80076344:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)216);   /* lwz r3,216(r27) */
label_80076348:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 12) & 0x00000FFFu;   /* rlwinm r0, r3, 12, 20, 31 */
label_8007634C:;
    cpu->gpr[0] = cpu->gpr[0] & 0xFFFFFEFFu;   /* rlwinm r0,r0,0,24,22 */
label_80076350:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 20u);
      cpu->gpr[3] = (cpu->gpr[3] & 0x000FFFFFu) | (rot & 0xFFF00000u); }   /* rlwimi r3, r0, 20, 0, 11 */
label_80076354:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 12) & 0x00000FFFu;   /* rlwinm r0, r3, 12, 20, 31 */
label_80076358:;
    cpu->gpr[0] = cpu->gpr[0] & 0xFFFFFDFFu;   /* rlwinm r0,r0,0,23,21 */
label_8007635C:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 20u);
      cpu->gpr[3] = (cpu->gpr[3] & 0x000FFFFFu) | (rot & 0xFFF00000u); }   /* rlwimi r3, r0, 20, 0, 11 */
label_80076360:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 12) & 0x00000FFFu;   /* rlwinm r0, r3, 12, 20, 31 */
label_80076364:;
    cpu->gpr[0] = cpu->gpr[0] & 0xFFFFFBFFu;   /* rlwinm r0,r0,0,22,20 */
label_80076368:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 20u);
      cpu->gpr[3] = (cpu->gpr[3] & 0x000FFFFFu) | (rot & 0xFFF00000u); }   /* rlwimi r3, r0, 20, 0, 11 */
label_8007636C:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)216, cpu->gpr[3]);   /* stw r3,216(r27) */
label_80076370:;
    goto label_8007638C;   /* b 0x8007638C */
label_80076374:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r0,208(r27) */
label_80076378:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[0], 28) & 0x00000001u;   /* rlwinm r3, r0, 28, 31, 31 */
label_8007637C:;
    cpu->lr = 0x80076380u;   /* continuation of the call at 8007637C */
    return 0x80617DD0u;
label_8007638C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[28] = cpu->gpr[28] + 1u;   /* addi r28,r28,1 */
label_80076390:;
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(12u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 12 */
label_80076394:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800761D8u;   /* loop yield: hand the head back */
        goto label_800761D8;
    }   /* 12, 0, 0x800761D8 */
label_80076398:;
    cpu->downcount -= 21u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)216);   /* lwz r0,216(r27) */
label_8007639C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r3,208(r27) */
label_800763A0:;
    cpu->gpr[0] = cpu->gpr[0] & 0x000FFFFFu;   /* rlwinm r0,r0,0,12,31 */
label_800763A4:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)212, cpu->gpr[3]);   /* stw r3,212(r27) */
label_800763A8:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)216, cpu->gpr[0]);   /* stw r0,216(r27) */
label_800763AC:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)8; for (u32 k = 26u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 26u)); }   /* lmw r26, 8(r1) */
label_800763B0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_800763B4:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800763B8:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_800763BC:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80076380(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r0,208(r27) */
    cpu->gpr[3] = tls_rotl32(cpu->gpr[0], 27) & 0x00000001u;   /* rlwinm r3, r0, 27, 31, 31 */
    cpu->lr = 0x8007638Cu;
    return 0x80617DA0u;
}

u32 tls_native_fn_8007638C(CPUState* cpu) {
    goto label_8007638C;   /* the region is a graph: enter at the row's pc */
label_800761D8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)216);   /* lwz r3,216(r27) */
label_800761DC:;
    { u32 sh = cpu->gpr[28] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[29] << sh); }   /* slw r0, r29, r28 */
label_800761E0:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[3], 12) & 0x00000FFFu;   /* rlwinm r3, r3, 12, 20, 31 */
label_800761E4:;
    cpu->gpr[0] = cpu->gpr[3] & cpu->gpr[0];   /* and. r0, r3, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800761E8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007638C;   /* 12, 2, 0x8007638C */
label_800761EC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(7u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 7 */
label_800761F0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007638C;   /* 12, 2, 0x8007638C */
label_800761F4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80076218;   /* 4, 0, 0x80076218 */
label_800761F8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 3 */
label_800761FC:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8007620C;   /* 4, 0, 0x8007620C */
label_80076200:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 0 */
label_80076204:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80076228;   /* 4, 0, 0x80076228 */
label_80076208:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8007638C;   /* b 0x8007638C */
label_8007620C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 6 */
label_80076210:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80076318;   /* 4, 0, 0x80076318 */
label_80076214:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_800762A8;   /* b 0x800762A8 */
label_80076218:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(11u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 11 */
label_8007621C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80076374;   /* 12, 2, 0x80076374 */
label_80076220:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8007638C;   /* 4, 0, 0x8007638C */
label_80076224:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8007632C;   /* b 0x8007632C */
label_80076228:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r3,208(r27) */
label_8007622C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 1) & 0x00000001u;   /* rlwinm. r0, r3, 1, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80076230:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007625C;   /* 12, 2, 0x8007625C */
label_80076234:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 6) & 0x0000001Cu;   /* rlwinm r0, r3, 6, 27, 29 */
label_80076238:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[3], 12) & 0x000000FFu;   /* rlwinm r4, r3, 12, 24, 31 */
label_8007623C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + cpu->gpr[0]);   /* lwzx r3, r30, r0 */
label_80076240:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80076244:;
    cpu->gpr[6] = 7u;   /* li r6,7 */
label_80076248:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_8007624C:;
    cpu->lr = 0x80076250u;   /* continuation of the call at 8007624C */
    return 0x806177B0u;
label_8007625C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 7u;   /* li r3,7 */
label_80076260:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80076264:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80076268:;
    cpu->gpr[6] = 7u;   /* li r6,7 */
label_8007626C:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80076270:;
    cpu->lr = 0x80076274u;   /* continuation of the call at 80076270 */
    return 0x806177B0u;
label_800762A8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r4,208(r27) */
label_800762AC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 13) & 0x00000001u;   /* rlwinm. r0, r4, 13, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800762B0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800762D4;   /* 12, 2, 0x800762D4 */
label_800762B4:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 21) & 0x0000001Cu;   /* rlwinm r0, r4, 21, 27, 29 */
label_800762B8:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[4], 18) & 0x0000001Cu;   /* rlwinm r3, r4, 18, 27, 29 */
label_800762BC:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[31] + cpu->gpr[3]);   /* lwzx r4, r31, r3 */
label_800762C0:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800762C4:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[31] + cpu->gpr[0]);   /* lwzx r5, r31, r0 */
label_800762C8:;
    cpu->gpr[6] = 15u;   /* li r6,15 */
label_800762CC:;
    cpu->lr = 0x800762D0u;   /* continuation of the call at 800762CC */
    return 0x80617D50u;
label_800762D4:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800762D8:;
    cpu->gpr[4] = 4u;   /* li r4,4 */
label_800762DC:;
    cpu->gpr[5] = 5u;   /* li r5,5 */
label_800762E0:;
    cpu->gpr[6] = 15u;   /* li r6,15 */
label_800762E4:;
    cpu->lr = 0x800762E8u;   /* continuation of the call at 800762E4 */
    return 0x80617D50u;
label_80076318:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r0,208(r27) */
label_8007631C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 22) & 0x00000004u;   /* rlwinm r0, r0, 22, 29, 29 */
label_80076320:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[26] + cpu->gpr[0]);   /* lwzx r3, r26, r0 */
label_80076324:;
    cpu->lr = 0x80076328u;   /* continuation of the call at 80076324 */
    return 0x80614A80u;
label_8007632C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r5,208(r27) */
label_80076330:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[5], 27) & 0x0000001Cu;   /* rlwinm r0, r5, 27, 27, 29 */
label_80076334:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[5], 22) & 0x00000001u;   /* rlwinm r3, r5, 22, 31, 31 */
label_80076338:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[30] + cpu->gpr[0]);   /* lwzx r4, r30, r0 */
label_8007633C:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[5], 26) & 0x00000001u;   /* rlwinm r5, r5, 26, 31, 31 */
label_80076340:;
    cpu->lr = 0x80076344u;   /* continuation of the call at 80076340 */
    return 0x80617E00u;
label_80076374:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r0,208(r27) */
label_80076378:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[0], 28) & 0x00000001u;   /* rlwinm r3, r0, 28, 31, 31 */
label_8007637C:;
    cpu->lr = 0x80076380u;   /* continuation of the call at 8007637C */
    return 0x80617DD0u;
label_8007638C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[28] = cpu->gpr[28] + 1u;   /* addi r28,r28,1 */
label_80076390:;
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(12u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 12 */
label_80076394:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800761D8u;   /* loop yield: hand the head back */
        goto label_800761D8;
    }   /* 12, 0, 0x800761D8 */
label_80076398:;
    cpu->downcount -= 21u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)216);   /* lwz r0,216(r27) */
label_8007639C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)208);   /* lwz r3,208(r27) */
label_800763A0:;
    cpu->gpr[0] = cpu->gpr[0] & 0x000FFFFFu;   /* rlwinm r0,r0,0,12,31 */
label_800763A4:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)212, cpu->gpr[3]);   /* stw r3,212(r27) */
label_800763A8:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)216, cpu->gpr[0]);   /* stw r0,216(r27) */
label_800763AC:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)8; for (u32 k = 26u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 26u)); }   /* lmw r26, 8(r1) */
label_800763B0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_800763B4:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800763B8:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_800763BC:;
    return cpu->lr;   /* blr */
}
