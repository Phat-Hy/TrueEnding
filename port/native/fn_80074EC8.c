/* Port of gx_beginQuadBatch (0x80074EC8, game_sequence.c) - 26 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80074EC8  tls_native_fn_80074EC8  pc  none   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x80074FA4  tls_native_fn_80074FA4  pc  none  yield:0x80075020,yield:0x8007515C,yield:0x800751B4,yield:0x800751E0   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x800752B4  tls_native_fn_800752B4  pc  none  yield:0x800751E0   # piece 2 (returns cpu->lr)
// PORT-ROW: 0x800752CC  tls_native_fn_800752CC  pc  none  yield:0x800751E0   # piece 3 (returns cpu->lr)
// PORT-ROW: 0x800752F0  tls_native_fn_800752F0  pc  none  yield:0x800751E0   # piece 4 (returns cpu->lr)
// PORT-ROW: 0x80075320  tls_native_fn_80075320  pc  none  0x80617200	0x8007532C   # piece 5
// PORT-ROW: 0x8007532C  tls_native_fn_8007532C  pc  none  yield:0x80075348   # piece 6 (returns cpu->lr)
// PORT-ROW: 0x80075378  tls_native_fn_80075378  pc  none  0x80617030	0x80075388   # piece 7
// PORT-ROW: 0x80075388  tls_native_fn_80075388  pc  none  yield:0x80075348   # piece 8 (returns cpu->lr)
// PORT-ROW: 0x800753BC  tls_native_fn_800753BC  pc  none  yield:0x800753A4,yield:0x800753E0,yield:0x800753EC   # piece 9 (returns cpu->lr)
// PORT-ROW: 0x80075470  tls_native_fn_80075470  pc  none   # piece 10 (returns cpu->lr)
// PORT-ROW: 0x80075484  tls_native_fn_80075484  pc  none  0x806176F0	0x80075494   # piece 11
// PORT-ROW: 0x80075494  tls_native_fn_80075494  pc  none  0x806173E0	0x800754AC   # piece 12
// PORT-ROW: 0x800754AC  tls_native_fn_800754AC  pc  none  0x80617650	0x800754B8   # piece 13
// PORT-ROW: 0x800754B8  tls_native_fn_800754B8  pc  none  0x80617460	0x800754D8   # piece 14
// PORT-ROW: 0x800754D8  tls_native_fn_800754D8  pc  none  0x80617420	0x800754F0   # piece 15
// PORT-ROW: 0x800754F0  tls_native_fn_800754F0  pc  none  0x806176A0	0x800754FC   # piece 16
// PORT-ROW: 0x800754FC  tls_native_fn_800754FC  pc  none  0x806174C0	0x8007551C   # piece 17
// PORT-ROW: 0x8007551C  tls_native_fn_8007551C  pc  none  0x80616E80	0x80075558   # piece 18
// PORT-ROW: 0x80075558  tls_native_fn_80075558  pc  none  yield:0x800753E0,yield:0x800753EC   # piece 19 (returns cpu->lr)
// PORT-ROW: 0x8007557C  tls_native_fn_8007557C  pc  none  yield:0x800742C8,yield:0x800748D8,yield:0x80074B24   # piece 20 (returns cpu->lr)
// PORT-ROW: 0x80075860  tls_native_fn_80075860  pc  none   # piece 21 (returns cpu->lr)
// PORT-ROW: 0x80075BEC  tls_native_fn_80075BEC  pc  none   # piece 22 (returns cpu->lr)
// PORT-ROW: 0x80075D64  tls_native_fn_80075D64  pc  none   # piece 23 (returns cpu->lr)
// PORT-ROW: 0x80075DCC  tls_native_fn_80075DCC  pc  none  0x806179E0	0x80075DD8   # piece 24
// PORT-ROW: 0x80075DD8  tls_native_fn_80075DD8  pc  none  ret:420   # piece 25 (returns the caller's lr from r1+420 - 4 columns?)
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

u32 tls_native_fn_80074EC8(CPUState* cpu) {
    goto label_80074EC8;   /* the region is a graph: enter at the row's pc */
label_80074EC8:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-416; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -416(r1) */
label_80074ECC:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80074ED0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)420, cpu->gpr[0]);   /* stw r0,420(r1) */
label_80074ED4:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)348; for (u32 k = 15u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 15u), cpu->gpr[k]); }   /* stmw r15, 348(r1) */
label_80074ED8:;
    cpu->gpr[24] = cpu->gpr[3];   /* or r24, r3, r3 */
label_80074EDC:;
    cpu->gpr[25] = cpu->gpr[4];   /* or r25, r4, r4 */
label_80074EE0:;
    cpu->gpr[26] = cpu->gpr[5];   /* or r26, r5, r5 */
label_80074EE4:;
    cpu->gpr[15] = cpu->gpr[8];   /* or r15, r8, r8 */
label_80074EE8:;
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r9,-26392(r13) */
label_80074EEC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[9] + (u32)(s32)516);   /* lwz r0,516(r9) */
label_80074EF0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80074EF4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80074F60;   /* 12, 2, 0x80074F60 */
label_80074EF8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)192);   /* lwz r0,192(r3) */
label_80074EFC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80074F00:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80074F60;   /* 12, 2, 0x80074F60 */
label_80074F04:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r4 */
label_80074F08:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80074F60;   /* 4, 2, 0x80074F60 */
label_80074F0C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)196);   /* lwz r0,196(r3) */
label_80074F10:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r5 */
label_80074F14:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80074F60;   /* 4, 2, 0x80074F60 */
label_80074F18:;
    cpu->gpr[0] = cpu->gpr[5] & 0x00000008u;   /* rlwinm. r0,r5,0,28,28 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80074F1C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80074F2C;   /* 12, 2, 0x80074F2C */
label_80074F20:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26580);   /* lwz r0,-26580(r13) */
label_80074F24:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[7]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r7 */
label_80074F28:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80074F60;   /* 4, 2, 0x80074F60 */
label_80074F2C:;
    cpu->gpr[0] = cpu->gpr[5] & 0x00000004u;   /* rlwinm. r0,r5,0,29,29 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80074F30:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80074F40;   /* 12, 2, 0x80074F40 */
label_80074F34:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26584);   /* lwz r0,-26584(r13) */
label_80074F38:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r6 */
label_80074F3C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80074F60;   /* 4, 2, 0x80074F60 */
label_80074F40:;
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r8, 0 */
label_80074F44:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075DD8;   /* 12, 2, 0x80075DD8 */
label_80074F48:;
    cpu->gpr[0] = cpu->gpr[5] & 0x00000020u;   /* rlwinm. r0,r5,0,26,26 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80074F4C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075DD8;   /* 12, 2, 0x80075DD8 */
label_80074F50:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)200);   /* lwz r0,200(r3) */
label_80074F54:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[8]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r8 */
label_80074F58:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80074F60;   /* 4, 2, 0x80074F60 */
label_80074F5C:;
    goto label_80075DD8;   /* b 0x80075DD8 */
label_80074F60:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80074F64:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)192, cpu->gpr[4]);   /* stw r4,192(r3) */
label_80074F68:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)196, cpu->gpr[5]);   /* stw r5,196(r3) */
label_80074F6C:;
    mem_write32(cpu, cpu->gpr[13] + (u32)(s32)-26584, cpu->gpr[6]);   /* stw r6,-26584(r13) */
label_80074F70:;
    mem_write32(cpu, cpu->gpr[13] + (u32)(s32)-26580, cpu->gpr[7]);   /* stw r7,-26580(r13) */
label_80074F74:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)200, cpu->gpr[8]);   /* stw r8,200(r3) */
label_80074F78:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80074F8C;   /* 4, 2, 0x80074F8C */
label_80074F7C:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80074F80:;
    mem_write32(cpu, cpu->gpr[13] + (u32)(s32)-26584, cpu->gpr[0]);   /* stw r0,-26584(r13) */
label_80074F84:;
    mem_write32(cpu, cpu->gpr[13] + (u32)(s32)-26580, cpu->gpr[0]);   /* stw r0,-26580(r13) */
label_80074F88:;
    goto label_80075DD8;   /* b 0x80075DD8 */
label_80074F8C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)96);   /* lwz r0,96(r4) */
label_80074F90:;
    cpu->gpr[29] = cpu->gpr[5] & 0x00000001u;   /* rlwinm r29,r5,0,31,31 */
label_80074F94:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[0]);   /* stw r0,16(r1) */
label_80074F98:;
    cpu->gpr[4] = cpu->gpr[1] + 16u;   /* addi r4,r1,16 */
label_80074F9C:;
    cpu->gpr[3] = 3u;   /* li r3,3 */
label_80074FA0:;
    cpu->lr = 0x80074FA4u;   /* continuation of the call at 80074FA0 */
    return 0x806175F0u;
label_80075DD8:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)348; for (u32 k = 15u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 15u)); }   /* lmw r15, 348(r1) */
label_80075DDC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)420);   /* lwz r0,420(r1) */
label_80075DE0:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80075DE4:;
    cpu->gpr[1] = cpu->gpr[1] + 416u;   /* addi r1,r1,416 */
label_80075DE8:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80074FA4(CPUState* cpu) {
    goto label_80074FA4;   /* the region is a graph: enter at the row's pc */
label_80074FA4:;
    cpu->downcount -= 20u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_80074FA8:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80074FAC:;
    cpu->gpr[0] = 255u;   /* li r0,255 */
label_80074FB0:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)24, (u8)cpu->gpr[3]);   /* stb r3,24(r1) */
label_80074FB4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)80, cpu->gpr[0]);   /* stw r0,80(r1) */
label_80074FB8:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)25, (u8)cpu->gpr[3]);   /* stb r3,25(r1) */
label_80074FBC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[0]);   /* stw r0,84(r1) */
label_80074FC0:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)26, (u8)cpu->gpr[3]);   /* stb r3,26(r1) */
label_80074FC4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)88, cpu->gpr[0]);   /* stw r0,88(r1) */
label_80074FC8:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)27, (u8)cpu->gpr[3]);   /* stb r3,27(r1) */
label_80074FCC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)92, cpu->gpr[0]);   /* stw r0,92(r1) */
label_80074FD0:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)28, (u8)cpu->gpr[3]);   /* stb r3,28(r1) */
label_80074FD4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->gpr[0]);   /* stw r0,96(r1) */
label_80074FD8:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)29, (u8)cpu->gpr[3]);   /* stb r3,29(r1) */
label_80074FDC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)100, cpu->gpr[0]);   /* stw r0,100(r1) */
label_80074FE0:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)30, (u8)cpu->gpr[3]);   /* stb r3,30(r1) */
label_80074FE4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)104, cpu->gpr[0]);   /* stw r0,104(r1) */
label_80074FE8:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)31, (u8)cpu->gpr[3]);   /* stb r3,31(r1) */
label_80074FEC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)108, cpu->gpr[0]);   /* stw r0,108(r1) */
label_80074FF0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075100;   /* 12, 2, 0x80075100 */
label_80074FF4:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[1] + 24u;   /* addi r5,r1,24 */
label_80074FF8:;
    cpu->gpr[6] = cpu->gpr[1] + 80u;   /* addi r6,r1,80 */
label_80074FFC:;
    cpu->gpr[7] = cpu->gpr[1] + 28u;   /* addi r7,r1,28 */
label_80075000:;
    cpu->gpr[8] = cpu->gpr[1] + 30u;   /* addi r8,r1,30 */
label_80075004:;
    cpu->gpr[10] = 0u;   /* li r10,0 */
label_80075008:;
    cpu->gpr[11] = 4u;   /* li r11,4 */
label_8007500C:;
    cpu->gpr[12] = 6u;   /* li r12,6 */
label_80075010:;
    cpu->gpr[16] = 0u;   /* li r16,0 */
label_80075014:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80075018:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_8007501C:;
    goto label_80075090;   /* b 0x80075090 */
label_80075020:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)248);   /* lwz r9,248(r25) */
label_80075024:;
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[9] + cpu->gpr[4]);   /* lwzx r9, r9, r4 */
label_80075028:;
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[9] + (u32)(s32)16);   /* lwz r9,16(r9) */
label_8007502C:;
    cpu->gpr[0] = cpu->gpr[9] + 4294967295u;   /* addi r0,r9,-1 */
label_80075030:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_80075034:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80075060;   /* 4, 1, 0x80075060 */
label_80075038:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[9]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r9, 0 */
label_8007503C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007504C;   /* 12, 2, 0x8007504C */
label_80075040:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[9]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r9, 4 */
label_80075044:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075074;   /* 12, 2, 0x80075074 */
label_80075048:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80075084;   /* b 0x80075084 */
label_8007504C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    mem_write8(cpu, cpu->gpr[5] + (u32)(s32)0, (u8)cpu->gpr[3]);   /* stb r3,0(r5) */
label_80075050:;
    cpu->gpr[5] = cpu->gpr[5] + 1u;   /* addi r5,r5,1 */
label_80075054:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)0, cpu->gpr[10]);   /* stw r10,0(r6) */
label_80075058:;
    cpu->gpr[10] = cpu->gpr[10] + 1u;   /* addi r10,r10,1 */
label_8007505C:;
    goto label_80075084;   /* b 0x80075084 */
label_80075060:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    mem_write8(cpu, cpu->gpr[7] + (u32)(s32)0, (u8)cpu->gpr[3]);   /* stb r3,0(r7) */
label_80075064:;
    cpu->gpr[7] = cpu->gpr[7] + 1u;   /* addi r7,r7,1 */
label_80075068:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)0, cpu->gpr[11]);   /* stw r11,0(r6) */
label_8007506C:;
    cpu->gpr[11] = cpu->gpr[11] + 1u;   /* addi r11,r11,1 */
label_80075070:;
    goto label_80075084;   /* b 0x80075084 */
label_80075074:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    mem_write8(cpu, cpu->gpr[8] + (u32)(s32)0, (u8)cpu->gpr[3]);   /* stb r3,0(r8) */
label_80075078:;
    cpu->gpr[8] = cpu->gpr[8] + 1u;   /* addi r8,r8,1 */
label_8007507C:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)0, cpu->gpr[12]);   /* stw r12,0(r6) */
label_80075080:;
    cpu->gpr[12] = cpu->gpr[12] + 1u;   /* addi r12,r12,1 */
label_80075084:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 4u;   /* addi r4,r4,4 */
label_80075088:;
    cpu->gpr[6] = cpu->gpr[6] + 4u;   /* addi r6,r6,4 */
label_8007508C:;
    cpu->gpr[16] = cpu->gpr[16] + 1u;   /* addi r16,r16,1 */
label_80075090:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)236);   /* lwz r0,236(r25) */
label_80075094:;
    { s32 val_a = (s32)(cpu->gpr[16]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r16, r0 */
label_80075098:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80075020u;   /* loop yield: hand the head back */
        goto label_80075020;
    }   /* 12, 0, 0x80075020 */
label_8007509C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)31);   /* lbz r0,31(r1) */
label_800750A0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800750A4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800751CC;   /* 4, 2, 0x800751CC */
label_800750A8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)30);   /* lbz r0,30(r1) */
label_800750AC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800750B0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800751CC;   /* 4, 2, 0x800751CC */
label_800750B4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)29);   /* lbz r0,29(r1) */
label_800750B8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800750BC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800751CC;   /* 4, 2, 0x800751CC */
label_800750C0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lbz r0,28(r1) */
label_800750C4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800750C8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800751CC;   /* 4, 2, 0x800751CC */
label_800750CC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)27);   /* lbz r0,27(r1) */
label_800750D0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800750D4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800751CC;   /* 4, 2, 0x800751CC */
label_800750D8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)26);   /* lbz r0,26(r1) */
label_800750DC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800750E0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800751CC;   /* 4, 2, 0x800751CC */
label_800750E4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)25);   /* lbz r0,25(r1) */
label_800750E8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800750EC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800751CC;   /* 4, 2, 0x800751CC */
label_800750F0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lbz r0,24(r1) */
label_800750F4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800750F8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800751CC;   /* 4, 2, 0x800751CC */
label_800750FC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_800751CC;   /* b 0x800751CC */
label_80075100:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)236);   /* lwz r6,236(r25) */
label_80075104:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_80075108:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0xF0FFFFFFu) | (cr_bits << 24u); }   /* cmpwi cr1, r6, 0 */
label_8007510C:;
    if ((cpu->cr & 0x04000000u) == 0u) goto label_800751CC;   /* 4, 5, 0x800751CC */
label_80075110:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)236);   /* lwz r0,236(r25) */
label_80075114:;
    cpu->gpr[4] = cpu->gpr[6] + 4294967288u;   /* addi r4,r6,-8 */
label_80075118:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 8 */
label_8007511C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800751A4;   /* 4, 1, 0x800751A4 */
label_80075120:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80075124:;
    if ((cpu->cr & 0x08000000u) != 0u) goto label_8007513C;   /* 12, 4, 0x8007513C */
label_80075128:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0x80000000u;   /* lis r3,-32768 */
label_8007512C:;
    cpu->gpr[0] = cpu->gpr[3] + 4294967294u;   /* addi r0,r3,-2 */
label_80075130:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r6, r0 */
label_80075134:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_8007513C;   /* 12, 1, 0x8007513C */
label_80075138:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_8007513C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_80075140:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800751A4;   /* 12, 2, 0x800751A4 */
label_80075144:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[4] + 7u;   /* addi r0,r4,7 */
label_80075148:;
    cpu->gpr[7] = cpu->gpr[1] + 80u;   /* addi r7,r1,80 */
label_8007514C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 29) & 0x1FFFFFFFu;   /* rlwinm r0, r0, 29, 3, 31 */
label_80075150:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_80075154:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80075158:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800751A4;   /* 4, 1, 0x800751A4 */
label_8007515C:;
    cpu->downcount -= 18u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)0, cpu->gpr[8]);   /* stw r8,0(r7) */
label_80075160:;
    cpu->gpr[3] = cpu->gpr[8] + 1u;   /* addi r3,r8,1 */
label_80075164:;
    cpu->gpr[0] = cpu->gpr[8] + 2u;   /* addi r0,r8,2 */
label_80075168:;
    cpu->gpr[6] = cpu->gpr[8] + 3u;   /* addi r6,r8,3 */
label_8007516C:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)4, cpu->gpr[3]);   /* stw r3,4(r7) */
label_80075170:;
    cpu->gpr[5] = cpu->gpr[8] + 4u;   /* addi r5,r8,4 */
label_80075174:;
    cpu->gpr[4] = cpu->gpr[8] + 5u;   /* addi r4,r8,5 */
label_80075178:;
    cpu->gpr[3] = cpu->gpr[8] + 6u;   /* addi r3,r8,6 */
label_8007517C:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r7) */
label_80075180:;
    cpu->gpr[0] = cpu->gpr[8] + 7u;   /* addi r0,r8,7 */
label_80075184:;
    cpu->gpr[8] = cpu->gpr[8] + 8u;   /* addi r8,r8,8 */
label_80075188:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)12, cpu->gpr[6]);   /* stw r6,12(r7) */
label_8007518C:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)16, cpu->gpr[5]);   /* stw r5,16(r7) */
label_80075190:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)20, cpu->gpr[4]);   /* stw r4,20(r7) */
label_80075194:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)24, cpu->gpr[3]);   /* stw r3,24(r7) */
label_80075198:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)28, cpu->gpr[0]);   /* stw r0,28(r7) */
label_8007519C:;
    cpu->gpr[7] = cpu->gpr[7] + 32u;   /* addi r7,r7,32 */
label_800751A0:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8007515Cu;   /* loop yield: hand the head back */
        goto label_8007515C;
    }   /* 16, 0, 0x8007515C */
label_800751A4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[8], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r8, 2, 0, 29 */
label_800751A8:;
    cpu->gpr[3] = cpu->gpr[1] + 80u;   /* addi r3,r1,80 */
label_800751AC:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
label_800751B0:;
    cpu->downcount -= 3u; goto label_800751C0;   /* b 0x800751C0 */
label_800751B4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[8]);   /* stw r8,0(r3) */
label_800751B8:;
    cpu->gpr[3] = cpu->gpr[3] + 4u;   /* addi r3,r3,4 */
label_800751BC:;
    cpu->gpr[8] = cpu->gpr[8] + 1u;   /* addi r8,r8,1 */
label_800751C0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)236);   /* lwz r0,236(r25) */
label_800751C4:;
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r8, r0 */
label_800751C8:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800751B4u;   /* loop yield: hand the head back */
        goto label_800751B4;
    }   /* 12, 0, 0x800751B4 */
label_800751CC:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[1] + 80u;   /* addi r30,r1,80 */
label_800751D0:;
    cpu->gpr[28] = 64u;   /* li r28,64 */
label_800751D4:;
    cpu->gpr[27] = 0u;   /* li r27,0 */
label_800751D8:;
    cpu->gpr[31] = 0u;   /* li r31,0 */
label_800751DC:;
    goto label_80075300;   /* b 0x80075300 */
label_800751E0:;
    cpu->downcount -= 45u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)248);   /* lwz r4,248(r25) */
label_800751E4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)240);   /* lwz r3,240(r25) */
label_800751E8:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[31]);   /* lwzx r4, r4, r31 */
label_800751EC:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[31]);   /* lwzx r6, r3, r31 */
label_800751F0:;
    cpu->gpr[20] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)16);   /* lwz r20,16(r4) */
label_800751F4:;
    cpu->gpr[16] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r16,0(r4) */
label_800751F8:;
    cpu->gpr[0] = cpu->gpr[20] + 4294967295u;   /* addi r0,r20,-1 */
label_800751FC:;
    cpu->gpr[17] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r17,4(r4) */
label_80075200:;
    cpu->gpr[18] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lwz r18,8(r4) */
label_80075204:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0003 */
label_80075208:;
    cpu->gpr[19] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)12);   /* lwz r19,12(r4) */
label_8007520C:;
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)20);   /* lwz r21,20(r4) */
label_80075210:;
    cpu->gpr[22] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)24);   /* lwz r22,24(r4) */
label_80075214:;
    cpu->gpr[23] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)28);   /* lwz r23,28(r4) */
label_80075218:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)32);   /* lwz r12,32(r4) */
label_8007521C:;
    cpu->gpr[11] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)36);   /* lwz r11,36(r4) */
label_80075220:;
    cpu->gpr[10] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)40);   /* lwz r10,40(r4) */
label_80075224:;
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)44);   /* lwz r9,44(r4) */
label_80075228:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)0);   /* lwz r8,0(r6) */
label_8007522C:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)4);   /* lwz r7,4(r6) */
label_80075230:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)8);   /* lwz r3,8(r6) */
label_80075234:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)12);   /* lwz r0,12(r6) */
label_80075238:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)16);   /* lwz r4,16(r6) */
label_8007523C:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)20);   /* lwz r5,20(r6) */
label_80075240:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)24);   /* lwz r6,24(r6) */
label_80075244:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)152, cpu->gpr[16]);   /* stw r16,152(r1) */
label_80075248:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)156, cpu->gpr[17]);   /* stw r17,156(r1) */
label_8007524C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)160, cpu->gpr[18]);   /* stw r18,160(r1) */
label_80075250:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)164, cpu->gpr[19]);   /* stw r19,164(r1) */
label_80075254:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)168, cpu->gpr[20]);   /* stw r20,168(r1) */
label_80075258:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)172, cpu->gpr[21]);   /* stw r21,172(r1) */
label_8007525C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)176, cpu->gpr[22]);   /* stw r22,176(r1) */
label_80075260:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)180, cpu->gpr[23]);   /* stw r23,180(r1) */
label_80075264:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)184, cpu->gpr[12]);   /* stw r12,184(r1) */
label_80075268:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)188, cpu->gpr[11]);   /* stw r11,188(r1) */
label_8007526C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)192, cpu->gpr[10]);   /* stw r10,192(r1) */
label_80075270:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)196, cpu->gpr[9]);   /* stw r9,196(r1) */
label_80075274:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->gpr[8]);   /* stw r8,48(r1) */
label_80075278:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[7]);   /* stw r7,52(r1) */
label_8007527C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)56, cpu->gpr[3]);   /* stw r3,56(r1) */
label_80075280:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)60, cpu->gpr[0]);   /* stw r0,60(r1) */
label_80075284:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->gpr[4]);   /* stw r4,64(r1) */
label_80075288:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[5]);   /* stw r5,68(r1) */
label_8007528C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)72, cpu->gpr[6]);   /* stw r6,72(r1) */
label_80075290:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800752D4;   /* 4, 1, 0x800752D4 */
label_80075294:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[20]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r20, 0 */
label_80075298:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800752F4;   /* 4, 2, 0x800752F4 */
label_8007529C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_800752A0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800752B8;   /* 4, 2, 0x800752B8 */
label_800752A4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_800752A8:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800752AC:;
    cpu->gpr[8] = 125u;   /* li r8,125 */
label_800752B0:;
    cpu->lr = 0x800752B4u;   /* continuation of the call at 800752B0 */
    return 0x80613960u;
label_800752B8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_800752BC:;
    cpu->gpr[8] = cpu->gpr[28];   /* or r8, r28, r28 */
label_800752C0:;
    cpu->gpr[6] = 60u;   /* li r6,60 */
label_800752C4:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800752C8:;
    cpu->lr = 0x800752CCu;   /* continuation of the call at 800752C8 */
    return 0x80613960u;
label_800752D4:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4u + (u64)(~cpu->gpr[20]) + 1u;
      cpu->gpr[3] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r3, r20, 4 */
label_800752D8:;
    cpu->gpr[0] = cpu->gpr[20] + 4294967292u;   /* addi r0,r20,-4 */
label_800752DC:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800752E0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_800752E4:;
    cpu->gpr[8] = cpu->gpr[28];   /* or r8, r28, r28 */
label_800752E8:;
    cpu->gpr[7] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r7, r0, 1, 31, 31 */
label_800752EC:;
    cpu->lr = 0x800752F0u;   /* continuation of the call at 800752EC */
    return 0x80613960u;
label_800752F4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] + 4u;   /* addi r31,r31,4 */
label_800752F8:;
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_800752FC:;
    cpu->gpr[27] = cpu->gpr[27] + 1u;   /* addi r27,r27,1 */
label_80075300:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)236);   /* lwz r0,236(r25) */
label_80075304:;
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r27, r0 */
label_80075308:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800751E0u;   /* loop yield: hand the head back */
        goto label_800751E0;
    }   /* 12, 0, 0x800751E0 */
label_8007530C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)128);   /* lwz r3,128(r25) */
label_80075310:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 1) & 0x00000001u;   /* rlwinm r0, r3, 1, 31, 31 */
label_80075314:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[3];   /* add r0, r0, r3 */
label_80075318:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[0], 31) & 0x000000FFu;   /* rlwinm r3, r0, 31, 24, 31 */
label_8007531C:;
    cpu->lr = 0x80075320u;   /* continuation of the call at 8007531C */
    return 0x80615D20u;
}

u32 tls_native_fn_800752B4(CPUState* cpu) {
    goto label_800752B4;   /* the region is a graph: enter at the row's pc */
label_800751E0:;
    cpu->downcount -= 45u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)248);   /* lwz r4,248(r25) */
label_800751E4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)240);   /* lwz r3,240(r25) */
label_800751E8:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[31]);   /* lwzx r4, r4, r31 */
label_800751EC:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[31]);   /* lwzx r6, r3, r31 */
label_800751F0:;
    cpu->gpr[20] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)16);   /* lwz r20,16(r4) */
label_800751F4:;
    cpu->gpr[16] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r16,0(r4) */
label_800751F8:;
    cpu->gpr[0] = cpu->gpr[20] + 4294967295u;   /* addi r0,r20,-1 */
label_800751FC:;
    cpu->gpr[17] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r17,4(r4) */
label_80075200:;
    cpu->gpr[18] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lwz r18,8(r4) */
label_80075204:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0003 */
label_80075208:;
    cpu->gpr[19] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)12);   /* lwz r19,12(r4) */
label_8007520C:;
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)20);   /* lwz r21,20(r4) */
label_80075210:;
    cpu->gpr[22] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)24);   /* lwz r22,24(r4) */
label_80075214:;
    cpu->gpr[23] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)28);   /* lwz r23,28(r4) */
label_80075218:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)32);   /* lwz r12,32(r4) */
label_8007521C:;
    cpu->gpr[11] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)36);   /* lwz r11,36(r4) */
label_80075220:;
    cpu->gpr[10] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)40);   /* lwz r10,40(r4) */
label_80075224:;
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)44);   /* lwz r9,44(r4) */
label_80075228:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)0);   /* lwz r8,0(r6) */
label_8007522C:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)4);   /* lwz r7,4(r6) */
label_80075230:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)8);   /* lwz r3,8(r6) */
label_80075234:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)12);   /* lwz r0,12(r6) */
label_80075238:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)16);   /* lwz r4,16(r6) */
label_8007523C:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)20);   /* lwz r5,20(r6) */
label_80075240:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)24);   /* lwz r6,24(r6) */
label_80075244:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)152, cpu->gpr[16]);   /* stw r16,152(r1) */
label_80075248:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)156, cpu->gpr[17]);   /* stw r17,156(r1) */
label_8007524C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)160, cpu->gpr[18]);   /* stw r18,160(r1) */
label_80075250:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)164, cpu->gpr[19]);   /* stw r19,164(r1) */
label_80075254:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)168, cpu->gpr[20]);   /* stw r20,168(r1) */
label_80075258:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)172, cpu->gpr[21]);   /* stw r21,172(r1) */
label_8007525C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)176, cpu->gpr[22]);   /* stw r22,176(r1) */
label_80075260:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)180, cpu->gpr[23]);   /* stw r23,180(r1) */
label_80075264:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)184, cpu->gpr[12]);   /* stw r12,184(r1) */
label_80075268:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)188, cpu->gpr[11]);   /* stw r11,188(r1) */
label_8007526C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)192, cpu->gpr[10]);   /* stw r10,192(r1) */
label_80075270:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)196, cpu->gpr[9]);   /* stw r9,196(r1) */
label_80075274:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->gpr[8]);   /* stw r8,48(r1) */
label_80075278:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[7]);   /* stw r7,52(r1) */
label_8007527C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)56, cpu->gpr[3]);   /* stw r3,56(r1) */
label_80075280:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)60, cpu->gpr[0]);   /* stw r0,60(r1) */
label_80075284:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->gpr[4]);   /* stw r4,64(r1) */
label_80075288:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[5]);   /* stw r5,68(r1) */
label_8007528C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)72, cpu->gpr[6]);   /* stw r6,72(r1) */
label_80075290:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800752D4;   /* 4, 1, 0x800752D4 */
label_80075294:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[20]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r20, 0 */
label_80075298:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800752F4;   /* 4, 2, 0x800752F4 */
label_8007529C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_800752A0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800752B8;   /* 4, 2, 0x800752B8 */
label_800752A4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_800752A8:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800752AC:;
    cpu->gpr[8] = 125u;   /* li r8,125 */
label_800752B0:;
    cpu->lr = 0x800752B4u;   /* continuation of the call at 800752B0 */
    return 0x80613960u;
label_800752B4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_800752F4;   /* b 0x800752F4 */
label_800752B8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_800752BC:;
    cpu->gpr[8] = cpu->gpr[28];   /* or r8, r28, r28 */
label_800752C0:;
    cpu->gpr[6] = 60u;   /* li r6,60 */
label_800752C4:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800752C8:;
    cpu->lr = 0x800752CCu;   /* continuation of the call at 800752C8 */
    return 0x80613960u;
label_800752D4:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4u + (u64)(~cpu->gpr[20]) + 1u;
      cpu->gpr[3] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r3, r20, 4 */
label_800752D8:;
    cpu->gpr[0] = cpu->gpr[20] + 4294967292u;   /* addi r0,r20,-4 */
label_800752DC:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800752E0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_800752E4:;
    cpu->gpr[8] = cpu->gpr[28];   /* or r8, r28, r28 */
label_800752E8:;
    cpu->gpr[7] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r7, r0, 1, 31, 31 */
label_800752EC:;
    cpu->lr = 0x800752F0u;   /* continuation of the call at 800752EC */
    return 0x80613960u;
label_800752F4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] + 4u;   /* addi r31,r31,4 */
label_800752F8:;
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_800752FC:;
    cpu->gpr[27] = cpu->gpr[27] + 1u;   /* addi r27,r27,1 */
label_80075300:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)236);   /* lwz r0,236(r25) */
label_80075304:;
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r27, r0 */
label_80075308:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800751E0u;   /* loop yield: hand the head back */
        goto label_800751E0;
    }   /* 12, 0, 0x800751E0 */
label_8007530C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)128);   /* lwz r3,128(r25) */
label_80075310:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 1) & 0x00000001u;   /* rlwinm r0, r3, 1, 31, 31 */
label_80075314:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[3];   /* add r0, r0, r3 */
label_80075318:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[0], 31) & 0x000000FFu;   /* rlwinm r3, r0, 31, 24, 31 */
label_8007531C:;
    cpu->lr = 0x80075320u;   /* continuation of the call at 8007531C */
    return 0x80615D20u;
}

u32 tls_native_fn_800752CC(CPUState* cpu) {
    goto label_800752CC;   /* the region is a graph: enter at the row's pc */
label_800751E0:;
    cpu->downcount -= 45u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)248);   /* lwz r4,248(r25) */
label_800751E4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)240);   /* lwz r3,240(r25) */
label_800751E8:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[31]);   /* lwzx r4, r4, r31 */
label_800751EC:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[31]);   /* lwzx r6, r3, r31 */
label_800751F0:;
    cpu->gpr[20] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)16);   /* lwz r20,16(r4) */
label_800751F4:;
    cpu->gpr[16] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r16,0(r4) */
label_800751F8:;
    cpu->gpr[0] = cpu->gpr[20] + 4294967295u;   /* addi r0,r20,-1 */
label_800751FC:;
    cpu->gpr[17] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r17,4(r4) */
label_80075200:;
    cpu->gpr[18] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lwz r18,8(r4) */
label_80075204:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0003 */
label_80075208:;
    cpu->gpr[19] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)12);   /* lwz r19,12(r4) */
label_8007520C:;
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)20);   /* lwz r21,20(r4) */
label_80075210:;
    cpu->gpr[22] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)24);   /* lwz r22,24(r4) */
label_80075214:;
    cpu->gpr[23] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)28);   /* lwz r23,28(r4) */
label_80075218:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)32);   /* lwz r12,32(r4) */
label_8007521C:;
    cpu->gpr[11] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)36);   /* lwz r11,36(r4) */
label_80075220:;
    cpu->gpr[10] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)40);   /* lwz r10,40(r4) */
label_80075224:;
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)44);   /* lwz r9,44(r4) */
label_80075228:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)0);   /* lwz r8,0(r6) */
label_8007522C:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)4);   /* lwz r7,4(r6) */
label_80075230:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)8);   /* lwz r3,8(r6) */
label_80075234:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)12);   /* lwz r0,12(r6) */
label_80075238:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)16);   /* lwz r4,16(r6) */
label_8007523C:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)20);   /* lwz r5,20(r6) */
label_80075240:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)24);   /* lwz r6,24(r6) */
label_80075244:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)152, cpu->gpr[16]);   /* stw r16,152(r1) */
label_80075248:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)156, cpu->gpr[17]);   /* stw r17,156(r1) */
label_8007524C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)160, cpu->gpr[18]);   /* stw r18,160(r1) */
label_80075250:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)164, cpu->gpr[19]);   /* stw r19,164(r1) */
label_80075254:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)168, cpu->gpr[20]);   /* stw r20,168(r1) */
label_80075258:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)172, cpu->gpr[21]);   /* stw r21,172(r1) */
label_8007525C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)176, cpu->gpr[22]);   /* stw r22,176(r1) */
label_80075260:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)180, cpu->gpr[23]);   /* stw r23,180(r1) */
label_80075264:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)184, cpu->gpr[12]);   /* stw r12,184(r1) */
label_80075268:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)188, cpu->gpr[11]);   /* stw r11,188(r1) */
label_8007526C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)192, cpu->gpr[10]);   /* stw r10,192(r1) */
label_80075270:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)196, cpu->gpr[9]);   /* stw r9,196(r1) */
label_80075274:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->gpr[8]);   /* stw r8,48(r1) */
label_80075278:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[7]);   /* stw r7,52(r1) */
label_8007527C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)56, cpu->gpr[3]);   /* stw r3,56(r1) */
label_80075280:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)60, cpu->gpr[0]);   /* stw r0,60(r1) */
label_80075284:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->gpr[4]);   /* stw r4,64(r1) */
label_80075288:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[5]);   /* stw r5,68(r1) */
label_8007528C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)72, cpu->gpr[6]);   /* stw r6,72(r1) */
label_80075290:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800752D4;   /* 4, 1, 0x800752D4 */
label_80075294:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[20]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r20, 0 */
label_80075298:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800752F4;   /* 4, 2, 0x800752F4 */
label_8007529C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_800752A0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800752B8;   /* 4, 2, 0x800752B8 */
label_800752A4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_800752A8:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800752AC:;
    cpu->gpr[8] = 125u;   /* li r8,125 */
label_800752B0:;
    cpu->lr = 0x800752B4u;   /* continuation of the call at 800752B0 */
    return 0x80613960u;
label_800752B8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_800752BC:;
    cpu->gpr[8] = cpu->gpr[28];   /* or r8, r28, r28 */
label_800752C0:;
    cpu->gpr[6] = 60u;   /* li r6,60 */
label_800752C4:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800752C8:;
    cpu->lr = 0x800752CCu;   /* continuation of the call at 800752C8 */
    return 0x80613960u;
label_800752CC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[28] = cpu->gpr[28] + 3u;   /* addi r28,r28,3 */
label_800752D0:;
    goto label_800752F4;   /* b 0x800752F4 */
label_800752D4:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4u + (u64)(~cpu->gpr[20]) + 1u;
      cpu->gpr[3] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r3, r20, 4 */
label_800752D8:;
    cpu->gpr[0] = cpu->gpr[20] + 4294967292u;   /* addi r0,r20,-4 */
label_800752DC:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800752E0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_800752E4:;
    cpu->gpr[8] = cpu->gpr[28];   /* or r8, r28, r28 */
label_800752E8:;
    cpu->gpr[7] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r7, r0, 1, 31, 31 */
label_800752EC:;
    cpu->lr = 0x800752F0u;   /* continuation of the call at 800752EC */
    return 0x80613960u;
label_800752F4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] + 4u;   /* addi r31,r31,4 */
label_800752F8:;
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_800752FC:;
    cpu->gpr[27] = cpu->gpr[27] + 1u;   /* addi r27,r27,1 */
label_80075300:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)236);   /* lwz r0,236(r25) */
label_80075304:;
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r27, r0 */
label_80075308:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800751E0u;   /* loop yield: hand the head back */
        goto label_800751E0;
    }   /* 12, 0, 0x800751E0 */
label_8007530C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)128);   /* lwz r3,128(r25) */
label_80075310:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 1) & 0x00000001u;   /* rlwinm r0, r3, 1, 31, 31 */
label_80075314:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[3];   /* add r0, r0, r3 */
label_80075318:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[0], 31) & 0x000000FFu;   /* rlwinm r3, r0, 31, 24, 31 */
label_8007531C:;
    cpu->lr = 0x80075320u;   /* continuation of the call at 8007531C */
    return 0x80615D20u;
}

u32 tls_native_fn_800752F0(CPUState* cpu) {
    goto label_800752F0;   /* the region is a graph: enter at the row's pc */
label_800751E0:;
    cpu->downcount -= 45u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)248);   /* lwz r4,248(r25) */
label_800751E4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)240);   /* lwz r3,240(r25) */
label_800751E8:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[31]);   /* lwzx r4, r4, r31 */
label_800751EC:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[31]);   /* lwzx r6, r3, r31 */
label_800751F0:;
    cpu->gpr[20] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)16);   /* lwz r20,16(r4) */
label_800751F4:;
    cpu->gpr[16] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r16,0(r4) */
label_800751F8:;
    cpu->gpr[0] = cpu->gpr[20] + 4294967295u;   /* addi r0,r20,-1 */
label_800751FC:;
    cpu->gpr[17] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r17,4(r4) */
label_80075200:;
    cpu->gpr[18] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lwz r18,8(r4) */
label_80075204:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0003 */
label_80075208:;
    cpu->gpr[19] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)12);   /* lwz r19,12(r4) */
label_8007520C:;
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)20);   /* lwz r21,20(r4) */
label_80075210:;
    cpu->gpr[22] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)24);   /* lwz r22,24(r4) */
label_80075214:;
    cpu->gpr[23] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)28);   /* lwz r23,28(r4) */
label_80075218:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)32);   /* lwz r12,32(r4) */
label_8007521C:;
    cpu->gpr[11] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)36);   /* lwz r11,36(r4) */
label_80075220:;
    cpu->gpr[10] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)40);   /* lwz r10,40(r4) */
label_80075224:;
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)44);   /* lwz r9,44(r4) */
label_80075228:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)0);   /* lwz r8,0(r6) */
label_8007522C:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)4);   /* lwz r7,4(r6) */
label_80075230:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)8);   /* lwz r3,8(r6) */
label_80075234:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)12);   /* lwz r0,12(r6) */
label_80075238:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)16);   /* lwz r4,16(r6) */
label_8007523C:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)20);   /* lwz r5,20(r6) */
label_80075240:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)24);   /* lwz r6,24(r6) */
label_80075244:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)152, cpu->gpr[16]);   /* stw r16,152(r1) */
label_80075248:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)156, cpu->gpr[17]);   /* stw r17,156(r1) */
label_8007524C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)160, cpu->gpr[18]);   /* stw r18,160(r1) */
label_80075250:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)164, cpu->gpr[19]);   /* stw r19,164(r1) */
label_80075254:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)168, cpu->gpr[20]);   /* stw r20,168(r1) */
label_80075258:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)172, cpu->gpr[21]);   /* stw r21,172(r1) */
label_8007525C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)176, cpu->gpr[22]);   /* stw r22,176(r1) */
label_80075260:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)180, cpu->gpr[23]);   /* stw r23,180(r1) */
label_80075264:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)184, cpu->gpr[12]);   /* stw r12,184(r1) */
label_80075268:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)188, cpu->gpr[11]);   /* stw r11,188(r1) */
label_8007526C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)192, cpu->gpr[10]);   /* stw r10,192(r1) */
label_80075270:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)196, cpu->gpr[9]);   /* stw r9,196(r1) */
label_80075274:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->gpr[8]);   /* stw r8,48(r1) */
label_80075278:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[7]);   /* stw r7,52(r1) */
label_8007527C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)56, cpu->gpr[3]);   /* stw r3,56(r1) */
label_80075280:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)60, cpu->gpr[0]);   /* stw r0,60(r1) */
label_80075284:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->gpr[4]);   /* stw r4,64(r1) */
label_80075288:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[5]);   /* stw r5,68(r1) */
label_8007528C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)72, cpu->gpr[6]);   /* stw r6,72(r1) */
label_80075290:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800752D4;   /* 4, 1, 0x800752D4 */
label_80075294:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[20]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r20, 0 */
label_80075298:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800752F4;   /* 4, 2, 0x800752F4 */
label_8007529C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_800752A0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800752B8;   /* 4, 2, 0x800752B8 */
label_800752A4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_800752A8:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800752AC:;
    cpu->gpr[8] = 125u;   /* li r8,125 */
label_800752B0:;
    cpu->lr = 0x800752B4u;   /* continuation of the call at 800752B0 */
    return 0x80613960u;
label_800752B8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_800752BC:;
    cpu->gpr[8] = cpu->gpr[28];   /* or r8, r28, r28 */
label_800752C0:;
    cpu->gpr[6] = 60u;   /* li r6,60 */
label_800752C4:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800752C8:;
    cpu->lr = 0x800752CCu;   /* continuation of the call at 800752C8 */
    return 0x80613960u;
label_800752D4:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)4u + (u64)(~cpu->gpr[20]) + 1u;
      cpu->gpr[3] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r3, r20, 4 */
label_800752D8:;
    cpu->gpr[0] = cpu->gpr[20] + 4294967292u;   /* addi r0,r20,-4 */
label_800752DC:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_800752E0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_800752E4:;
    cpu->gpr[8] = cpu->gpr[28];   /* or r8, r28, r28 */
label_800752E8:;
    cpu->gpr[7] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r7, r0, 1, 31, 31 */
label_800752EC:;
    cpu->lr = 0x800752F0u;   /* continuation of the call at 800752EC */
    return 0x80613960u;
label_800752F0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[28] = cpu->gpr[28] + 3u;   /* addi r28,r28,3 */
label_800752F4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] + 4u;   /* addi r31,r31,4 */
label_800752F8:;
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_800752FC:;
    cpu->gpr[27] = cpu->gpr[27] + 1u;   /* addi r27,r27,1 */
label_80075300:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)236);   /* lwz r0,236(r25) */
label_80075304:;
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r27, r0 */
label_80075308:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800751E0u;   /* loop yield: hand the head back */
        goto label_800751E0;
    }   /* 12, 0, 0x800751E0 */
label_8007530C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)128);   /* lwz r3,128(r25) */
label_80075310:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 1) & 0x00000001u;   /* rlwinm r0, r3, 1, 31, 31 */
label_80075314:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[3];   /* add r0, r0, r3 */
label_80075318:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[0], 31) & 0x000000FFu;   /* rlwinm r3, r0, 31, 24, 31 */
label_8007531C:;
    cpu->lr = 0x80075320u;   /* continuation of the call at 8007531C */
    return 0x80615D20u;
}

u32 tls_native_fn_80075320(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)316);   /* lwz r0,316(r25) */
    cpu->gpr[3] = cpu->gpr[0] & 0x000000FFu;   /* rlwinm r3,r0,0,24,31 */
    cpu->lr = 0x8007532Cu;
    return 0x80617200u;
}

u32 tls_native_fn_8007532C(CPUState* cpu) {
    goto label_8007532C;   /* the region is a graph: enter at the row's pc */
label_8007532C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)316);   /* lwz r0,316(r25) */
label_80075330:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80075334:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8007539C;   /* 4, 1, 0x8007539C */
label_80075338:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[17] = cpu->gpr[25];   /* or r17, r25, r25 */
label_8007533C:;
    cpu->gpr[16] = cpu->gpr[1] + 80u;   /* addi r16,r1,80 */
label_80075340:;
    cpu->gpr[18] = 0u;   /* li r18,0 */
label_80075344:;
    goto label_80075390;   /* b 0x80075390 */
label_80075348:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[17] + (u32)(s32)324);   /* lwz r8,324(r17) */
label_8007534C:;
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
label_80075350:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[17] + (u32)(s32)320);   /* lwz r5,320(r17) */
label_80075354:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[8], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r8, 2, 0, 29 */
label_80075358:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[17] + (u32)(s32)328);   /* lwz r7,328(r17) */
label_8007535C:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[17] + (u32)(s32)332);   /* lwz r6,332(r17) */
label_80075360:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->gpr[5]);   /* stw r5,32(r1) */
label_80075364:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[16] + cpu->gpr[0]);   /* lwzx r4, r16, r0 */
label_80075368:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[8]);   /* stw r8,36(r1) */
label_8007536C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)40, cpu->gpr[7]);   /* stw r7,40(r1) */
label_80075370:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)44, cpu->gpr[6]);   /* stw r6,44(r1) */
label_80075374:;
    cpu->lr = 0x80075378u;   /* continuation of the call at 80075374 */
    return 0x80617130u;
label_80075390:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)316);   /* lwz r0,316(r25) */
label_80075394:;
    { s32 val_a = (s32)(cpu->gpr[18]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r18, r0 */
label_80075398:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80075348u;   /* loop yield: hand the head back */
        goto label_80075348;
    }   /* 12, 0, 0x80075348 */
label_8007539C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[16] = cpu->gpr[25];   /* or r16, r25, r25 */
label_800753A0:;
    cpu->gpr[17] = 0u;   /* li r17,0 */
label_800753A4:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read8(cpu, cpu->gpr[16] + (u32)(s32)384);   /* lbz r4,384(r16) */
label_800753A8:;
    cpu->gpr[3] = cpu->gpr[17];   /* or r3, r17, r17 */
label_800753AC:;
    cpu->gpr[5] = mem_read8(cpu, cpu->gpr[16] + (u32)(s32)385);   /* lbz r5,385(r16) */
label_800753B0:;
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[16] + (u32)(s32)386);   /* lbz r6,386(r16) */
label_800753B4:;
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[16] + (u32)(s32)387);   /* lbz r7,387(r16) */
label_800753B8:;
    cpu->lr = 0x800753BCu;   /* continuation of the call at 800753B8 */
    return 0x80617730u;
}

u32 tls_native_fn_80075378(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lwz r4,40(r1) */
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)44);   /* lwz r5,44(r1) */
    cpu->lr = 0x80075388u;
    return 0x80617030u;
}

u32 tls_native_fn_80075388(CPUState* cpu) {
    goto label_80075388;   /* the region is a graph: enter at the row's pc */
label_80075348:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[17] + (u32)(s32)324);   /* lwz r8,324(r17) */
label_8007534C:;
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
label_80075350:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[17] + (u32)(s32)320);   /* lwz r5,320(r17) */
label_80075354:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[8], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r8, 2, 0, 29 */
label_80075358:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[17] + (u32)(s32)328);   /* lwz r7,328(r17) */
label_8007535C:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[17] + (u32)(s32)332);   /* lwz r6,332(r17) */
label_80075360:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->gpr[5]);   /* stw r5,32(r1) */
label_80075364:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[16] + cpu->gpr[0]);   /* lwzx r4, r16, r0 */
label_80075368:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[8]);   /* stw r8,36(r1) */
label_8007536C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)40, cpu->gpr[7]);   /* stw r7,40(r1) */
label_80075370:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)44, cpu->gpr[6]);   /* stw r6,44(r1) */
label_80075374:;
    cpu->lr = 0x80075378u;   /* continuation of the call at 80075374 */
    return 0x80617130u;
label_80075388:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[17] = cpu->gpr[17] + 16u;   /* addi r17,r17,16 */
label_8007538C:;
    cpu->gpr[18] = cpu->gpr[18] + 1u;   /* addi r18,r18,1 */
label_80075390:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)316);   /* lwz r0,316(r25) */
label_80075394:;
    { s32 val_a = (s32)(cpu->gpr[18]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r18, r0 */
label_80075398:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80075348u;   /* loop yield: hand the head back */
        goto label_80075348;
    }   /* 12, 0, 0x80075348 */
label_8007539C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[16] = cpu->gpr[25];   /* or r16, r25, r25 */
label_800753A0:;
    cpu->gpr[17] = 0u;   /* li r17,0 */
label_800753A4:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read8(cpu, cpu->gpr[16] + (u32)(s32)384);   /* lbz r4,384(r16) */
label_800753A8:;
    cpu->gpr[3] = cpu->gpr[17];   /* or r3, r17, r17 */
label_800753AC:;
    cpu->gpr[5] = mem_read8(cpu, cpu->gpr[16] + (u32)(s32)385);   /* lbz r5,385(r16) */
label_800753B0:;
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[16] + (u32)(s32)386);   /* lbz r6,386(r16) */
label_800753B4:;
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[16] + (u32)(s32)387);   /* lbz r7,387(r16) */
label_800753B8:;
    cpu->lr = 0x800753BCu;   /* continuation of the call at 800753B8 */
    return 0x80617730u;
}

u32 tls_native_fn_800753BC(CPUState* cpu) {
    goto label_800753BC;   /* the region is a graph: enter at the row's pc */
label_800753A4:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read8(cpu, cpu->gpr[16] + (u32)(s32)384);   /* lbz r4,384(r16) */
label_800753A8:;
    cpu->gpr[3] = cpu->gpr[17];   /* or r3, r17, r17 */
label_800753AC:;
    cpu->gpr[5] = mem_read8(cpu, cpu->gpr[16] + (u32)(s32)385);   /* lbz r5,385(r16) */
label_800753B0:;
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[16] + (u32)(s32)386);   /* lbz r6,386(r16) */
label_800753B4:;
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[16] + (u32)(s32)387);   /* lbz r7,387(r16) */
label_800753B8:;
    cpu->lr = 0x800753BCu;   /* continuation of the call at 800753B8 */
    return 0x80617730u;
label_800753BC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[17] = cpu->gpr[17] + 1u;   /* addi r17,r17,1 */
label_800753C0:;
    cpu->gpr[16] = cpu->gpr[16] + 4u;   /* addi r16,r16,4 */
label_800753C4:;
    { s32 val_a = (s32)(cpu->gpr[17]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r17, 3 */
label_800753C8:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800753A4u;   /* loop yield: hand the head back */
        goto label_800753A4;
    }   /* 12, 0, 0x800753A4 */
label_800753CC:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[17] = cpu->gpr[25];   /* or r17, r25, r25 */
label_800753D0:;
    cpu->gpr[19] = cpu->gpr[1] + 80u;   /* addi r19,r1,80 */
label_800753D4:;
    cpu->gpr[18] = 0u;   /* li r18,0 */
label_800753D8:;
    cpu->gpr[16] = 17u;   /* li r16,17 */
label_800753DC:;
    goto label_80075560;   /* b 0x80075560 */
label_800753E0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[1] + 196u;   /* addi r5,r1,196 */
label_800753E4:;
    cpu->gpr[4] = cpu->gpr[17] + 400u;   /* addi r4,r17,400 */
label_800753E8:;
    cpu->ctr = cpu->gpr[16];   /* mtctr r16 */
label_800753EC:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r3,4(r4) */
label_800753F0:;
    { u32 ea = cpu->gpr[4] + (u32)(s32)8; cpu->gpr[0] = mem_read32(cpu, ea); cpu->gpr[4] = ea; }   /* lwzu r0, 8(r4) */
label_800753F4:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)4, cpu->gpr[3]);   /* stw r3,4(r5) */
label_800753F8:;
    { u32 ea = cpu->gpr[5] + (u32)(s32)8; mem_write32(cpu, ea, cpu->gpr[0]); cpu->gpr[5] = ea; }   /* stwu r0, 8(r5) */
label_800753FC:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800753ECu;   /* loop yield: hand the head back */
        goto label_800753EC;
    }   /* 16, 0, 0x800753EC */
label_80075400:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)200);   /* lwz r0,200(r1) */
label_80075404:;
    cpu->gpr[6] = 255u;   /* li r6,255 */
label_80075408:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8007540C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007542C;   /* 12, 2, 0x8007542C */
label_80075410:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_80075414:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075434;   /* 12, 2, 0x80075434 */
label_80075418:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_8007541C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007543C;   /* 12, 2, 0x8007543C */
label_80075420:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 3 */
label_80075424:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075444;   /* 12, 2, 0x80075444 */
label_80075428:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80075448;   /* b 0x80075448 */
label_8007542C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 255u;   /* li r6,255 */
label_80075430:;
    goto label_80075448;   /* b 0x80075448 */
label_80075434:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 4u;   /* li r6,4 */
label_80075438:;
    goto label_80075448;   /* b 0x80075448 */
label_8007543C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 5u;   /* li r6,5 */
label_80075440:;
    goto label_80075448;   /* b 0x80075448 */
label_80075444:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 6u;   /* li r6,6 */
label_80075448:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)204);   /* lwz r5,204(r1) */
label_8007544C:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(255u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 255 */
label_80075450:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075460;   /* 12, 2, 0x80075460 */
label_80075454:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)208);   /* lwz r0,208(r1) */
label_80075458:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(255u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 255 */
label_8007545C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80075474;   /* 4, 2, 0x80075474 */
label_80075460:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
label_80075464:;
    cpu->gpr[4] = 255u;   /* li r4,255 */
label_80075468:;
    cpu->gpr[5] = 255u;   /* li r5,255 */
label_8007546C:;
    cpu->lr = 0x80075470u;   /* continuation of the call at 8007546C */
    return 0x80617880u;
label_80075474:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_80075478:;
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
label_8007547C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[19] + cpu->gpr[0]);   /* lwzx r4, r19, r0 */
label_80075480:;
    cpu->lr = 0x80075484u;   /* continuation of the call at 80075480 */
    return 0x80617880u;
label_80075560:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)400);   /* lwz r0,400(r25) */
label_80075564:;
    { s32 val_a = (s32)(cpu->gpr[18]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r18, r0 */
label_80075568:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800753E0u;   /* loop yield: hand the head back */
        goto label_800753E0;
    }   /* 12, 0, 0x800753E0 */
label_8007556C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[25];   /* or r4, r25, r25 */
label_80075570:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80075574:;
    cpu->gpr[3] = cpu->gpr[1] + 112u;   /* addi r3,r1,112 */
label_80075578:;
    cpu->lr = 0x8007557Cu;   /* continuation of the call at 80075578 */
    return 0x80072F64u;
}

u32 tls_native_fn_80075470(CPUState* cpu) {
    goto label_80075470;   /* the region is a graph: enter at the row's pc */
label_80075470:;
    goto label_80075484;   /* b 0x80075484 */
label_80075484:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)212);   /* lwz r4,212(r1) */
label_80075488:;
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
label_8007548C:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)216);   /* lwz r5,216(r1) */
label_80075490:;
    cpu->lr = 0x80075494u;   /* continuation of the call at 80075490 */
    return 0x806176F0u;
}

u32 tls_native_fn_80075484(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)212);   /* lwz r4,212(r1) */
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)216);   /* lwz r5,216(r1) */
    cpu->lr = 0x80075494u;
    return 0x806176F0u;
}

u32 tls_native_fn_80075494(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)220);   /* lwz r4,220(r1) */
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)224);   /* lwz r5,224(r1) */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)228);   /* lwz r6,228(r1) */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)232);   /* lwz r7,232(r1) */
    cpu->lr = 0x800754ACu;
    return 0x806173E0u;
}

u32 tls_native_fn_800754AC(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)236);   /* lwz r4,236(r1) */
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
    cpu->lr = 0x800754B8u;
    return 0x80617650u;
}

u32 tls_native_fn_800754B8(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)252);   /* lwz r0,252(r1) */
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)240);   /* lwz r4,240(r1) */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)244);   /* lwz r5,244(r1) */
    cpu->gpr[7] = cpu->gpr[0] & 0x000000FFu;   /* rlwinm r7,r0,0,24,31 */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)248);   /* lwz r6,248(r1) */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)256);   /* lwz r8,256(r1) */
    cpu->lr = 0x800754D8u;
    return 0x80617460u;
}

u32 tls_native_fn_800754D8(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)260);   /* lwz r4,260(r1) */
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)264);   /* lwz r5,264(r1) */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)268);   /* lwz r6,268(r1) */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)272);   /* lwz r7,272(r1) */
    cpu->lr = 0x800754F0u;
    return 0x80617420u;
}

u32 tls_native_fn_800754F0(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)276);   /* lwz r4,276(r1) */
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
    cpu->lr = 0x800754FCu;
    return 0x806176A0u;
}

u32 tls_native_fn_800754FC(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)292);   /* lwz r0,292(r1) */
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)280);   /* lwz r4,280(r1) */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)284);   /* lwz r5,284(r1) */
    cpu->gpr[7] = cpu->gpr[0] & 0x000000FFu;   /* rlwinm r7,r0,0,24,31 */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)288);   /* lwz r6,288(r1) */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)296);   /* lwz r8,296(r1) */
    cpu->lr = 0x8007551Cu;
    return 0x806174C0u;
}

u32 tls_native_fn_8007551C(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)328);   /* lwz r0,328(r1) */
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
    cpu->gpr[0] = cpu->gpr[0] & 0x000000FFu;   /* rlwinm r0,r0,0,24,31 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)332);   /* lwz r0,332(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)324);   /* lwz r0,324(r1) */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)300);   /* lwz r4,300(r1) */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)304);   /* lwz r5,304(r1) */
    cpu->gpr[10] = cpu->gpr[0] & 0x000000FFu;   /* rlwinm r10,r0,0,24,31 */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)308);   /* lwz r6,308(r1) */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)312);   /* lwz r7,312(r1) */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)316);   /* lwz r8,316(r1) */
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)320);   /* lwz r9,320(r1) */
    cpu->lr = 0x80075558u;
    return 0x80616E80u;
}

u32 tls_native_fn_80075558(CPUState* cpu) {
    goto label_80075558;   /* the region is a graph: enter at the row's pc */
label_800753E0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[1] + 196u;   /* addi r5,r1,196 */
label_800753E4:;
    cpu->gpr[4] = cpu->gpr[17] + 400u;   /* addi r4,r17,400 */
label_800753E8:;
    cpu->ctr = cpu->gpr[16];   /* mtctr r16 */
label_800753EC:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r3,4(r4) */
label_800753F0:;
    { u32 ea = cpu->gpr[4] + (u32)(s32)8; cpu->gpr[0] = mem_read32(cpu, ea); cpu->gpr[4] = ea; }   /* lwzu r0, 8(r4) */
label_800753F4:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)4, cpu->gpr[3]);   /* stw r3,4(r5) */
label_800753F8:;
    { u32 ea = cpu->gpr[5] + (u32)(s32)8; mem_write32(cpu, ea, cpu->gpr[0]); cpu->gpr[5] = ea; }   /* stwu r0, 8(r5) */
label_800753FC:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800753ECu;   /* loop yield: hand the head back */
        goto label_800753EC;
    }   /* 16, 0, 0x800753EC */
label_80075400:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)200);   /* lwz r0,200(r1) */
label_80075404:;
    cpu->gpr[6] = 255u;   /* li r6,255 */
label_80075408:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8007540C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007542C;   /* 12, 2, 0x8007542C */
label_80075410:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_80075414:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075434;   /* 12, 2, 0x80075434 */
label_80075418:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_8007541C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007543C;   /* 12, 2, 0x8007543C */
label_80075420:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 3 */
label_80075424:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075444;   /* 12, 2, 0x80075444 */
label_80075428:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80075448;   /* b 0x80075448 */
label_8007542C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 255u;   /* li r6,255 */
label_80075430:;
    goto label_80075448;   /* b 0x80075448 */
label_80075434:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 4u;   /* li r6,4 */
label_80075438:;
    goto label_80075448;   /* b 0x80075448 */
label_8007543C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 5u;   /* li r6,5 */
label_80075440:;
    goto label_80075448;   /* b 0x80075448 */
label_80075444:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 6u;   /* li r6,6 */
label_80075448:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)204);   /* lwz r5,204(r1) */
label_8007544C:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(255u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 255 */
label_80075450:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075460;   /* 12, 2, 0x80075460 */
label_80075454:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)208);   /* lwz r0,208(r1) */
label_80075458:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(255u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 255 */
label_8007545C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80075474;   /* 4, 2, 0x80075474 */
label_80075460:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
label_80075464:;
    cpu->gpr[4] = 255u;   /* li r4,255 */
label_80075468:;
    cpu->gpr[5] = 255u;   /* li r5,255 */
label_8007546C:;
    cpu->lr = 0x80075470u;   /* continuation of the call at 8007546C */
    return 0x80617880u;
label_80075474:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_80075478:;
    cpu->gpr[3] = cpu->gpr[18];   /* or r3, r18, r18 */
label_8007547C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[19] + cpu->gpr[0]);   /* lwzx r4, r19, r0 */
label_80075480:;
    cpu->lr = 0x80075484u;   /* continuation of the call at 80075480 */
    return 0x80617880u;
label_80075558:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[17] = cpu->gpr[17] + 136u;   /* addi r17,r17,136 */
label_8007555C:;
    cpu->gpr[18] = cpu->gpr[18] + 1u;   /* addi r18,r18,1 */
label_80075560:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)400);   /* lwz r0,400(r25) */
label_80075564:;
    { s32 val_a = (s32)(cpu->gpr[18]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r18, r0 */
label_80075568:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800753E0u;   /* loop yield: hand the head back */
        goto label_800753E0;
    }   /* 12, 0, 0x800753E0 */
label_8007556C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[25];   /* or r4, r25, r25 */
label_80075570:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_80075574:;
    cpu->gpr[3] = cpu->gpr[1] + 112u;   /* addi r3,r1,112 */
label_80075578:;
    cpu->lr = 0x8007557Cu;   /* continuation of the call at 80075578 */
    return 0x80072F64u;
}

u32 tls_native_fn_8007557C(CPUState* cpu) {
    goto label_8007557C;   /* the region is a graph: enter at the row's pc */
label_800742C8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-496; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -496(r1) */
label_800742CC:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800742D0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)500, cpu->gpr[0]);   /* stw r0,500(r1) */
label_800742D4:;
    cpu->gpr[11] = cpu->gpr[1] + 496u;   /* addi r11,r1,496 */
label_800742D8:;
    cpu->lr = 0x800742DCu;   /* continuation of the call at 800742D8 */
    return 0x80695E8Cu;
label_800748D8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-176; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -176(r1) */
label_800748DC:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800748E0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)180, cpu->gpr[0]);   /* stw r0,180(r1) */
label_800748E4:;
    cpu->gpr[11] = cpu->gpr[1] + 176u;   /* addi r11,r1,176 */
label_800748E8:;
    cpu->lr = 0x800748ECu;   /* continuation of the call at 800748E8 */
    return 0x80695EACu;
label_80074B24:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-192; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -192(r1) */
label_80074B28:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80074B2C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)196, cpu->gpr[0]);   /* stw r0,196(r1) */
label_80074B30:;
    cpu->gpr[11] = cpu->gpr[1] + 192u;   /* addi r11,r1,192 */
label_80074B34:;
    cpu->lr = 0x80074B38u;   /* continuation of the call at 80074B34 */
    return 0x80695EA0u;
label_8007557C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[26] & 0xFFFFFFFEu;   /* rlwinm. r0,r26,0,0,30 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075580:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075D74;   /* 12, 2, 0x80075D74 */
label_80075584:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[15]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r15, 0 */
label_80075588:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800756FC;   /* 12, 2, 0x800756FC */
label_8007558C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[26] & 0x00000020u;   /* rlwinm. r0,r26,0,26,26 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075590:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800756FC;   /* 12, 2, 0x800756FC */
label_80075594:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lwz r3,132(r1) */
label_80075598:;
    cpu->gpr[0] = cpu->gpr[3] + 2u;   /* addi r0,r3,2 */
label_8007559C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 16 */
label_800755A0:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800756D0;   /* 12, 1, 0x800756D0 */
label_800755A4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)136);   /* lwz r0,136(r1) */
label_800755A8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_800755AC:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800756D0;   /* 12, 1, 0x800756D0 */
label_800755B0:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lwz r5,140(r1) */
label_800755B4:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800755B8:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800755BC:;
    { u32 sh = cpu->gpr[4] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r4 */
label_800755C0:;
    cpu->gpr[0] = cpu->gpr[5] & cpu->gpr[0];   /* and. r0, r5, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800755C4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800755CC;   /* 12, 2, 0x800755CC */
label_800755C8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_800755CC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800755D0:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_800755D4:;
    cpu->gpr[0] = cpu->gpr[5] & cpu->gpr[0];   /* and. r0, r5, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800755D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800755E0;   /* 12, 2, 0x800755E0 */
label_800755DC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_800755E0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 2u;   /* li r0,2 */
label_800755E4:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_800755E8:;
    cpu->gpr[0] = cpu->gpr[5] & cpu->gpr[0];   /* and. r0, r5, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800755EC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800755F4;   /* 12, 2, 0x800755F4 */
label_800755F0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_800755F4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 3u;   /* li r0,3 */
label_800755F8:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_800755FC:;
    cpu->gpr[0] = cpu->gpr[5] & cpu->gpr[0];   /* and. r0, r5, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075600:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075608;   /* 12, 2, 0x80075608 */
label_80075604:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075608:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 4 */
label_8007560C:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800756D0;   /* 12, 1, 0x800756D0 */
label_80075610:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lwz r5,144(r1) */
label_80075614:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80075618:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_8007561C:;
    { u32 sh = cpu->gpr[4] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r4 */
label_80075620:;
    cpu->gpr[0] = cpu->gpr[5] & cpu->gpr[0];   /* and. r0, r5, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075624:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007562C;   /* 12, 2, 0x8007562C */
label_80075628:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_8007562C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_80075630:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_80075634:;
    cpu->gpr[0] = cpu->gpr[5] & cpu->gpr[0];   /* and. r0, r5, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075638:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075640;   /* 12, 2, 0x80075640 */
label_8007563C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075640:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 2u;   /* li r0,2 */
label_80075644:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_80075648:;
    cpu->gpr[0] = cpu->gpr[5] & cpu->gpr[0];   /* and. r0, r5, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8007564C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075654;   /* 12, 2, 0x80075654 */
label_80075650:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075654:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 3u;   /* li r0,3 */
label_80075658:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_8007565C:;
    cpu->gpr[0] = cpu->gpr[5] & cpu->gpr[0];   /* and. r0, r5, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075660:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075668;   /* 12, 2, 0x80075668 */
label_80075664:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075668:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 4 */
label_8007566C:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800756D0;   /* 12, 1, 0x800756D0 */
label_80075670:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r0,112(r1) */
label_80075674:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80075678:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800756B0;   /* 12, 2, 0x800756B0 */
label_8007567C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r0,120(r1) */
label_80075680:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80075684:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_80075688:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800756D4;   /* 12, 1, 0x800756D4 */
label_8007568C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_80075690:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_80075694:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800756D4;   /* 12, 1, 0x800756D4 */
label_80075698:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lwz r3,128(r1) */
label_8007569C:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_800756A0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_800756A4:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800756D4;   /* 12, 1, 0x800756D4 */
label_800756A8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_800756AC:;
    goto label_800756D4;   /* b 0x800756D4 */
label_800756B0:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r3,116(r1) */
label_800756B4:;
    cpu->gpr[0] = 8u;   /* li r0,8 */
label_800756B8:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[4] = (u32)((s32)value >> 31u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 31u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r4, r0, 31 */
label_800756BC:;
    cpu->gpr[5] = cpu->gpr[3] + 1u;   /* addi r5,r3,1 */
label_800756C0:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[5], 1) & 0x00000001u;   /* rlwinm r3, r5, 1, 31, 31 */
label_800756C4:;
    { u32 a = ~cpu->gpr[5]; u32 b = cpu->gpr[0];
      u64 wide = (u64)b + (u64)a + 1u;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfc r0, r5, r0 */
label_800756C8:;
    { u32 a = cpu->gpr[4]; u32 b = cpu->gpr[3];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[4] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* adde r4, r4, r3 */
label_800756CC:;
    goto label_800756D4;   /* b 0x800756D4 */
label_800756D0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800756D4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_800756D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800756F0;   /* 12, 2, 0x800756F0 */
label_800756DC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)196);   /* lwz r5,196(r24) */
label_800756E0:;
    cpu->gpr[4] = cpu->gpr[15];   /* or r4, r15, r15 */
label_800756E4:;
    cpu->gpr[3] = cpu->gpr[1] + 112u;   /* addi r3,r1,112 */
label_800756E8:;
    cpu->lr = 0x800756ECu;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x80074B24u;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_80074B24;   /* INLINED: the callee cannot return, so its code is in this region */
label_800756F0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)196);   /* lwz r0,196(r24) */
label_800756F4:;
    cpu->gpr[0] = cpu->gpr[0] & 0xFFFFFFDFu;   /* rlwinm r0,r0,0,27,25 */
label_800756F8:;
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)196, cpu->gpr[0]);   /* stw r0,196(r24) */
label_800756FC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[26] & 0x00000002u;   /* rlwinm. r0,r26,0,30,30 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075700:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075874;   /* 12, 2, 0x80075874 */
label_80075704:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lwz r3,132(r1) */
label_80075708:;
    cpu->gpr[0] = cpu->gpr[3] + 4u;   /* addi r0,r3,4 */
label_8007570C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 16 */
label_80075710:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075848;   /* 12, 1, 0x80075848 */
label_80075714:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)136);   /* lwz r0,136(r1) */
label_80075718:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_8007571C:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075848;   /* 12, 1, 0x80075848 */
label_80075720:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lwz r5,140(r1) */
label_80075724:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80075728:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_8007572C:;
    { u32 sh = cpu->gpr[4] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r4 */
label_80075730:;
    cpu->gpr[0] = cpu->gpr[5] & cpu->gpr[0];   /* and. r0, r5, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075734:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007573C;   /* 12, 2, 0x8007573C */
label_80075738:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_8007573C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_80075740:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_80075744:;
    cpu->gpr[0] = cpu->gpr[5] & cpu->gpr[0];   /* and. r0, r5, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075748:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075750;   /* 12, 2, 0x80075750 */
label_8007574C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075750:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 2u;   /* li r0,2 */
label_80075754:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_80075758:;
    cpu->gpr[0] = cpu->gpr[5] & cpu->gpr[0];   /* and. r0, r5, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8007575C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075764;   /* 12, 2, 0x80075764 */
label_80075760:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075764:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 3u;   /* li r0,3 */
label_80075768:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_8007576C:;
    cpu->gpr[0] = cpu->gpr[5] & cpu->gpr[0];   /* and. r0, r5, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075770:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075778;   /* 12, 2, 0x80075778 */
label_80075774:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075778:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[4] + 2u;   /* addi r0,r4,2 */
label_8007577C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_80075780:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075848;   /* 12, 1, 0x80075848 */
label_80075784:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lwz r5,144(r1) */
label_80075788:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_8007578C:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_80075790:;
    { u32 sh = cpu->gpr[4] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r4 */
label_80075794:;
    cpu->gpr[0] = cpu->gpr[5] & cpu->gpr[0];   /* and. r0, r5, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075798:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800757A0;   /* 12, 2, 0x800757A0 */
label_8007579C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_800757A0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800757A4:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_800757A8:;
    cpu->gpr[0] = cpu->gpr[5] & cpu->gpr[0];   /* and. r0, r5, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800757AC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800757B4;   /* 12, 2, 0x800757B4 */
label_800757B0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_800757B4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 2u;   /* li r0,2 */
label_800757B8:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_800757BC:;
    cpu->gpr[0] = cpu->gpr[5] & cpu->gpr[0];   /* and. r0, r5, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800757C0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800757C8;   /* 12, 2, 0x800757C8 */
label_800757C4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_800757C8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 3u;   /* li r0,3 */
label_800757CC:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_800757D0:;
    cpu->gpr[0] = cpu->gpr[5] & cpu->gpr[0];   /* and. r0, r5, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800757D4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800757DC;   /* 12, 2, 0x800757DC */
label_800757D8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_800757DC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[4] + 1u;   /* addi r0,r4,1 */
label_800757E0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_800757E4:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075848;   /* 12, 1, 0x80075848 */
label_800757E8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r0,112(r1) */
label_800757EC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800757F0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075828;   /* 12, 2, 0x80075828 */
label_800757F4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r0,120(r1) */
label_800757F8:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800757FC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_80075800:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_8007584C;   /* 12, 1, 0x8007584C */
label_80075804:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_80075808:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_8007580C:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_8007584C;   /* 12, 1, 0x8007584C */
label_80075810:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lwz r3,128(r1) */
label_80075814:;
    cpu->gpr[0] = cpu->gpr[3] + 2u;   /* addi r0,r3,2 */
label_80075818:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_8007581C:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_8007584C;   /* 12, 1, 0x8007584C */
label_80075820:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_80075824:;
    goto label_8007584C;   /* b 0x8007584C */
label_80075828:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r3,116(r1) */
label_8007582C:;
    cpu->gpr[0] = 8u;   /* li r0,8 */
label_80075830:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[4] = (u32)((s32)value >> 31u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 31u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r4, r0, 31 */
label_80075834:;
    cpu->gpr[5] = cpu->gpr[3] + 2u;   /* addi r5,r3,2 */
label_80075838:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[5], 1) & 0x00000001u;   /* rlwinm r3, r5, 1, 31, 31 */
label_8007583C:;
    { u32 a = ~cpu->gpr[5]; u32 b = cpu->gpr[0];
      u64 wide = (u64)b + (u64)a + 1u;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfc r0, r5, r0 */
label_80075840:;
    { u32 a = cpu->gpr[4]; u32 b = cpu->gpr[3];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[4] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* adde r4, r4, r3 */
label_80075844:;
    goto label_8007584C;   /* b 0x8007584C */
label_80075848:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_8007584C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80075850:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075864;   /* 12, 2, 0x80075864 */
label_80075854:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)196);   /* lwz r4,196(r24) */
label_80075858:;
    cpu->gpr[3] = cpu->gpr[1] + 112u;   /* addi r3,r1,112 */
label_8007585C:;
    cpu->lr = 0x80075860u;   /* continuation of the call at 8007585C */
    return 0x80073A6Cu;
label_80075864:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)196);   /* lwz r0,196(r24) */
label_80075868:;
    cpu->gpr[0] = cpu->gpr[0] & 0xFFFFFFFDu;   /* rlwinm r0,r0,0,31,29 */
label_8007586C:;
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)196, cpu->gpr[0]);   /* stw r0,196(r24) */
label_80075870:;
    goto label_80075A84;   /* b 0x80075A84 */
label_80075874:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[26] & 0x00000010u;   /* rlwinm. r0,r26,0,27,27 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075878:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075A84;   /* 12, 2, 0x80075A84 */
label_8007587C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_80075880:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_80075884:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)396);   /* lwz r3,396(r3) */
label_80075888:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8007588C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075894;   /* 12, 2, 0x80075894 */
label_80075890:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 2u;   /* li r0,2 */
label_80075894:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    cpu->gpr[3] = (u32)((s32)cpu->gpr[0] * 28);   /* mulli r3, r0, 28 */
label_80075898:;
    cpu->gpr[4] = 0x80730000u;   /* lis r4,-32653 */
label_8007589C:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lwz r5,132(r1) */
label_800758A0:;
    cpu->gpr[4] = cpu->gpr[4] + 5840u;   /* addi r4,r4,5840 */
label_800758A4:;
    cpu->gpr[6] = cpu->gpr[4] + cpu->gpr[3];   /* add r6, r4, r3 */
label_800758A8:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)12);   /* lwz r4,12(r6) */
label_800758AC:;
    cpu->gpr[4] = cpu->gpr[5] + cpu->gpr[4];   /* add r4, r5, r4 */
label_800758B0:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 16 */
label_800758B4:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075A44;   /* 12, 1, 0x80075A44 */
label_800758B8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)136);   /* lwz r5,136(r1) */
label_800758BC:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)16);   /* lwz r4,16(r6) */
label_800758C0:;
    cpu->gpr[4] = cpu->gpr[5] + cpu->gpr[4];   /* add r4, r5, r4 */
label_800758C4:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 4 */
label_800758C8:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075A44;   /* 12, 1, 0x80075A44 */
label_800758CC:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lwz r7,140(r1) */
label_800758D0:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_800758D4:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_800758D8:;
    { u32 sh = cpu->gpr[6] & 63u; cpu->gpr[4] = (sh > 31u) ? 0u : (cpu->gpr[5] << sh); }   /* slw r4, r5, r6 */
label_800758DC:;
    cpu->gpr[4] = cpu->gpr[7] & cpu->gpr[4];   /* and. r4, r7, r4 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[4]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800758E0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800758E8;   /* 12, 2, 0x800758E8 */
label_800758E4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 1u;   /* li r6,1 */
label_800758E8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_800758EC:;
    { u32 sh = cpu->gpr[4] & 63u; cpu->gpr[4] = (sh > 31u) ? 0u : (cpu->gpr[5] << sh); }   /* slw r4, r5, r4 */
label_800758F0:;
    cpu->gpr[4] = cpu->gpr[7] & cpu->gpr[4];   /* and. r4, r7, r4 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[4]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800758F4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800758FC;   /* 12, 2, 0x800758FC */
label_800758F8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[6] + 1u;   /* addi r6,r6,1 */
label_800758FC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 2u;   /* li r4,2 */
label_80075900:;
    { u32 sh = cpu->gpr[4] & 63u; cpu->gpr[4] = (sh > 31u) ? 0u : (cpu->gpr[5] << sh); }   /* slw r4, r5, r4 */
label_80075904:;
    cpu->gpr[4] = cpu->gpr[7] & cpu->gpr[4];   /* and. r4, r7, r4 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[4]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075908:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075910;   /* 12, 2, 0x80075910 */
label_8007590C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[6] + 1u;   /* addi r6,r6,1 */
label_80075910:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 3u;   /* li r4,3 */
label_80075914:;
    { u32 sh = cpu->gpr[4] & 63u; cpu->gpr[4] = (sh > 31u) ? 0u : (cpu->gpr[5] << sh); }   /* slw r4, r5, r4 */
label_80075918:;
    cpu->gpr[4] = cpu->gpr[7] & cpu->gpr[4];   /* and. r4, r7, r4 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[4]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8007591C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075924;   /* 12, 2, 0x80075924 */
label_80075920:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[6] + 1u;   /* addi r6,r6,1 */
label_80075924:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0x80730000u;   /* lis r4,-32653 */
label_80075928:;
    cpu->gpr[4] = cpu->gpr[4] + 5840u;   /* addi r4,r4,5840 */
label_8007592C:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[3];   /* add r4, r4, r3 */
label_80075930:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)20);   /* lwz r4,20(r4) */
label_80075934:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[6];   /* add r4, r4, r6 */
label_80075938:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 4 */
label_8007593C:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075A44;   /* 12, 1, 0x80075A44 */
label_80075940:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lwz r7,144(r1) */
label_80075944:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_80075948:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_8007594C:;
    { u32 sh = cpu->gpr[6] & 63u; cpu->gpr[4] = (sh > 31u) ? 0u : (cpu->gpr[5] << sh); }   /* slw r4, r5, r6 */
label_80075950:;
    cpu->gpr[4] = cpu->gpr[7] & cpu->gpr[4];   /* and. r4, r7, r4 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[4]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075954:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007595C;   /* 12, 2, 0x8007595C */
label_80075958:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 1u;   /* li r6,1 */
label_8007595C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_80075960:;
    { u32 sh = cpu->gpr[4] & 63u; cpu->gpr[4] = (sh > 31u) ? 0u : (cpu->gpr[5] << sh); }   /* slw r4, r5, r4 */
label_80075964:;
    cpu->gpr[4] = cpu->gpr[7] & cpu->gpr[4];   /* and. r4, r7, r4 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[4]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075968:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075970;   /* 12, 2, 0x80075970 */
label_8007596C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[6] + 1u;   /* addi r6,r6,1 */
label_80075970:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 2u;   /* li r4,2 */
label_80075974:;
    { u32 sh = cpu->gpr[4] & 63u; cpu->gpr[4] = (sh > 31u) ? 0u : (cpu->gpr[5] << sh); }   /* slw r4, r5, r4 */
label_80075978:;
    cpu->gpr[4] = cpu->gpr[7] & cpu->gpr[4];   /* and. r4, r7, r4 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[4]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8007597C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075984;   /* 12, 2, 0x80075984 */
label_80075980:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[6] + 1u;   /* addi r6,r6,1 */
label_80075984:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 3u;   /* li r4,3 */
label_80075988:;
    { u32 sh = cpu->gpr[4] & 63u; cpu->gpr[4] = (sh > 31u) ? 0u : (cpu->gpr[5] << sh); }   /* slw r4, r5, r4 */
label_8007598C:;
    cpu->gpr[4] = cpu->gpr[7] & cpu->gpr[4];   /* and. r4, r7, r4 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[4]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075990:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075998;   /* 12, 2, 0x80075998 */
label_80075994:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[6] + 1u;   /* addi r6,r6,1 */
label_80075998:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[8] = 0x80730000u;   /* lis r8,-32653 */
label_8007599C:;
    cpu->gpr[8] = cpu->gpr[8] + 5840u;   /* addi r8,r8,5840 */
label_800759A0:;
    cpu->gpr[5] = cpu->gpr[8] + cpu->gpr[3];   /* add r5, r8, r3 */
label_800759A4:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)24);   /* lwz r4,24(r5) */
label_800759A8:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[6];   /* add r4, r4, r6 */
label_800759AC:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 4 */
label_800759B0:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075A44;   /* 12, 1, 0x80075A44 */
label_800759B4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r4,112(r1) */
label_800759B8:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_800759BC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075A08;   /* 12, 2, 0x80075A08 */
label_800759C0:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r4,120(r1) */
label_800759C4:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_800759C8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[8] + cpu->gpr[3]);   /* lwzx r3, r8, r3 */
label_800759CC:;
    cpu->gpr[3] = cpu->gpr[4] + cpu->gpr[3];   /* add r3, r4, r3 */
label_800759D0:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 4 */
label_800759D4:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075A48;   /* 12, 1, 0x80075A48 */
label_800759D8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r4,124(r1) */
label_800759DC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)4);   /* lwz r3,4(r5) */
label_800759E0:;
    cpu->gpr[3] = cpu->gpr[4] + cpu->gpr[3];   /* add r3, r4, r3 */
label_800759E4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 2 */
label_800759E8:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075A48;   /* 12, 1, 0x80075A48 */
label_800759EC:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lwz r4,128(r1) */
label_800759F0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)8);   /* lwz r3,8(r5) */
label_800759F4:;
    cpu->gpr[3] = cpu->gpr[4] + cpu->gpr[3];   /* add r3, r4, r3 */
label_800759F8:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 2 */
label_800759FC:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075A48;   /* 12, 1, 0x80075A48 */
label_80075A00:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 1u;   /* li r6,1 */
label_80075A04:;
    goto label_80075A48;   /* b 0x80075A48 */
label_80075A08:;
    cpu->downcount -= 17u;   /* the chunk pays this on entry */
    cpu->gpr[4] = (u32)((s32)cpu->gpr[0] * 28);   /* mulli r4, r0, 28 */
label_80075A0C:;
    cpu->gpr[3] = 8u;   /* li r3,8 */
label_80075A10:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r6,116(r1) */
label_80075A14:;
    { u32 value = cpu->gpr[3];
      cpu->gpr[5] = (u32)((s32)value >> 31u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 31u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r5, r3, 31 */
label_80075A18:;
    cpu->gpr[7] = cpu->gpr[8] + cpu->gpr[4];   /* add r7, r8, r4 */
label_80075A1C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[8] + cpu->gpr[4]);   /* lwzx r4, r8, r4 */
label_80075A20:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)8);   /* lwz r8,8(r7) */
label_80075A24:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)4);   /* lwz r7,4(r7) */
label_80075A28:;
    cpu->gpr[4] = cpu->gpr[8] + cpu->gpr[4];   /* add r4, r8, r4 */
label_80075A2C:;
    cpu->gpr[6] = cpu->gpr[7] + cpu->gpr[6];   /* add r6, r7, r6 */
label_80075A30:;
    cpu->gpr[6] = cpu->gpr[6] + cpu->gpr[4];   /* add r6, r6, r4 */
label_80075A34:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[6], 1) & 0x00000001u;   /* rlwinm r4, r6, 1, 31, 31 */
label_80075A38:;
    { u32 a = ~cpu->gpr[6]; u32 b = cpu->gpr[3];
      u64 wide = (u64)b + (u64)a + 1u;
      cpu->gpr[3] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfc r3, r6, r3 */
label_80075A3C:;
    { u32 a = cpu->gpr[5]; u32 b = cpu->gpr[4];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[6] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* adde r6, r5, r4 */
label_80075A40:;
    goto label_80075A48;   /* b 0x80075A48 */
label_80075A44:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_80075A48:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_80075A4C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075A78;   /* 12, 2, 0x80075A78 */
label_80075A50:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_80075A54:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80075A68;   /* 4, 2, 0x80075A68 */
label_80075A58:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)196);   /* lwz r4,196(r24) */
label_80075A5C:;
    cpu->gpr[3] = cpu->gpr[1] + 112u;   /* addi r3,r1,112 */
label_80075A60:;
    cpu->lr = 0x80075A64u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800748D8u;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_800748D8;   /* INLINED: the callee cannot return, so its code is in this region */
label_80075A68:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)196);   /* lwz r4,196(r24) */
label_80075A6C:;
    cpu->gpr[3] = cpu->gpr[1] + 112u;   /* addi r3,r1,112 */
label_80075A70:;
    cpu->lr = 0x80075A74u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800742C8u;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_800742C8;   /* INLINED: the callee cannot return, so its code is in this region */
label_80075A78:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)196);   /* lwz r0,196(r24) */
label_80075A7C:;
    cpu->gpr[0] = cpu->gpr[0] & 0xFFFFFFEFu;   /* rlwinm r0,r0,0,28,26 */
label_80075A80:;
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)196, cpu->gpr[0]);   /* stw r0,196(r24) */
label_80075A84:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[26] & 0x00000004u;   /* rlwinm. r0,r26,0,29,29 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075A88:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075BFC;   /* 12, 2, 0x80075BFC */
label_80075A8C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26584);   /* lwz r5,-26584(r13) */
label_80075A90:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_80075A94:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075BF0;   /* 12, 2, 0x80075BF0 */
label_80075A98:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lwz r3,132(r1) */
label_80075A9C:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_80075AA0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 16 */
label_80075AA4:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075BD4;   /* 12, 1, 0x80075BD4 */
label_80075AA8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)136);   /* lwz r0,136(r1) */
label_80075AAC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_80075AB0:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075BD4;   /* 12, 1, 0x80075BD4 */
label_80075AB4:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lwz r6,140(r1) */
label_80075AB8:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80075ABC:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_80075AC0:;
    { u32 sh = cpu->gpr[4] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r4 */
label_80075AC4:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075AC8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075AD0;   /* 12, 2, 0x80075AD0 */
label_80075ACC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_80075AD0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_80075AD4:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_80075AD8:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075ADC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075AE4;   /* 12, 2, 0x80075AE4 */
label_80075AE0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075AE4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 2u;   /* li r0,2 */
label_80075AE8:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_80075AEC:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075AF0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075AF8;   /* 12, 2, 0x80075AF8 */
label_80075AF4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075AF8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 3u;   /* li r0,3 */
label_80075AFC:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_80075B00:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075B04:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075B0C;   /* 12, 2, 0x80075B0C */
label_80075B08:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075B0C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 4 */
label_80075B10:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075BD4;   /* 12, 1, 0x80075BD4 */
label_80075B14:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lwz r6,144(r1) */
label_80075B18:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80075B1C:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_80075B20:;
    { u32 sh = cpu->gpr[4] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r4 */
label_80075B24:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075B28:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075B30;   /* 12, 2, 0x80075B30 */
label_80075B2C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_80075B30:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_80075B34:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_80075B38:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075B3C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075B44;   /* 12, 2, 0x80075B44 */
label_80075B40:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075B44:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 2u;   /* li r0,2 */
label_80075B48:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_80075B4C:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075B50:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075B58;   /* 12, 2, 0x80075B58 */
label_80075B54:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075B58:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 3u;   /* li r0,3 */
label_80075B5C:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_80075B60:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075B64:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075B6C;   /* 12, 2, 0x80075B6C */
label_80075B68:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075B6C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 4 */
label_80075B70:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075BD4;   /* 12, 1, 0x80075BD4 */
label_80075B74:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r0,112(r1) */
label_80075B78:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80075B7C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075BB4;   /* 12, 2, 0x80075BB4 */
label_80075B80:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r0,120(r1) */
label_80075B84:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80075B88:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_80075B8C:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075BD8;   /* 12, 1, 0x80075BD8 */
label_80075B90:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_80075B94:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_80075B98:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075BD8;   /* 12, 1, 0x80075BD8 */
label_80075B9C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lwz r3,128(r1) */
label_80075BA0:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_80075BA4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_80075BA8:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075BD8;   /* 12, 1, 0x80075BD8 */
label_80075BAC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_80075BB0:;
    goto label_80075BD8;   /* b 0x80075BD8 */
label_80075BB4:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r3,116(r1) */
label_80075BB8:;
    cpu->gpr[0] = 8u;   /* li r0,8 */
label_80075BBC:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[4] = (u32)((s32)value >> 31u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 31u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r4, r0, 31 */
label_80075BC0:;
    cpu->gpr[6] = cpu->gpr[3] + 1u;   /* addi r6,r3,1 */
label_80075BC4:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[6], 1) & 0x00000001u;   /* rlwinm r3, r6, 1, 31, 31 */
label_80075BC8:;
    { u32 a = ~cpu->gpr[6]; u32 b = cpu->gpr[0];
      u64 wide = (u64)b + (u64)a + 1u;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfc r0, r6, r0 */
label_80075BCC:;
    { u32 a = cpu->gpr[4]; u32 b = cpu->gpr[3];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[4] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* adde r4, r4, r3 */
label_80075BD0:;
    goto label_80075BD8;   /* b 0x80075BD8 */
label_80075BD4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80075BD8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80075BDC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075BF0;   /* 12, 2, 0x80075BF0 */
label_80075BE0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)196);   /* lwz r4,196(r24) */
label_80075BE4:;
    cpu->gpr[3] = cpu->gpr[1] + 112u;   /* addi r3,r1,112 */
label_80075BE8:;
    cpu->lr = 0x80075BECu;   /* continuation of the call at 80075BE8 */
    return 0x80073194u;
label_80075BF0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)196);   /* lwz r0,196(r24) */
label_80075BF4:;
    cpu->gpr[0] = cpu->gpr[0] & 0xFFFFFFFBu;   /* rlwinm r0,r0,0,30,28 */
label_80075BF8:;
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)196, cpu->gpr[0]);   /* stw r0,196(r24) */
label_80075BFC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[26] & 0x00000008u;   /* rlwinm. r0,r26,0,28,28 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075C00:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075D74;   /* 12, 2, 0x80075D74 */
label_80075C04:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26580);   /* lwz r5,-26580(r13) */
label_80075C08:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_80075C0C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075D68;   /* 12, 2, 0x80075D68 */
label_80075C10:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lwz r3,132(r1) */
label_80075C14:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_80075C18:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 16 */
label_80075C1C:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075D4C;   /* 12, 1, 0x80075D4C */
label_80075C20:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)136);   /* lwz r0,136(r1) */
label_80075C24:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_80075C28:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075D4C;   /* 12, 1, 0x80075D4C */
label_80075C2C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lwz r6,140(r1) */
label_80075C30:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80075C34:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_80075C38:;
    { u32 sh = cpu->gpr[4] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r4 */
label_80075C3C:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075C40:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075C48;   /* 12, 2, 0x80075C48 */
label_80075C44:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_80075C48:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_80075C4C:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_80075C50:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075C54:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075C5C;   /* 12, 2, 0x80075C5C */
label_80075C58:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075C5C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 2u;   /* li r0,2 */
label_80075C60:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_80075C64:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075C68:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075C70;   /* 12, 2, 0x80075C70 */
label_80075C6C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075C70:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 3u;   /* li r0,3 */
label_80075C74:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_80075C78:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075C7C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075C84;   /* 12, 2, 0x80075C84 */
label_80075C80:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075C84:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 4 */
label_80075C88:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075D4C;   /* 12, 1, 0x80075D4C */
label_80075C8C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lwz r6,144(r1) */
label_80075C90:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80075C94:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_80075C98:;
    { u32 sh = cpu->gpr[4] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r4 */
label_80075C9C:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075CA0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075CA8;   /* 12, 2, 0x80075CA8 */
label_80075CA4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_80075CA8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_80075CAC:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_80075CB0:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075CB4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075CBC;   /* 12, 2, 0x80075CBC */
label_80075CB8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075CBC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 2u;   /* li r0,2 */
label_80075CC0:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_80075CC4:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075CC8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075CD0;   /* 12, 2, 0x80075CD0 */
label_80075CCC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075CD0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 3u;   /* li r0,3 */
label_80075CD4:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_80075CD8:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075CDC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075CE4;   /* 12, 2, 0x80075CE4 */
label_80075CE0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075CE4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 4 */
label_80075CE8:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075D4C;   /* 12, 1, 0x80075D4C */
label_80075CEC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r0,112(r1) */
label_80075CF0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80075CF4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075D2C;   /* 12, 2, 0x80075D2C */
label_80075CF8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r0,120(r1) */
label_80075CFC:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80075D00:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_80075D04:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075D50;   /* 12, 1, 0x80075D50 */
label_80075D08:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_80075D0C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_80075D10:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075D50;   /* 12, 1, 0x80075D50 */
label_80075D14:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lwz r3,128(r1) */
label_80075D18:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_80075D1C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_80075D20:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075D50;   /* 12, 1, 0x80075D50 */
label_80075D24:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_80075D28:;
    goto label_80075D50;   /* b 0x80075D50 */
label_80075D2C:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r3,116(r1) */
label_80075D30:;
    cpu->gpr[0] = 8u;   /* li r0,8 */
label_80075D34:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[4] = (u32)((s32)value >> 31u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 31u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r4, r0, 31 */
label_80075D38:;
    cpu->gpr[6] = cpu->gpr[3] + 1u;   /* addi r6,r3,1 */
label_80075D3C:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[6], 1) & 0x00000001u;   /* rlwinm r3, r6, 1, 31, 31 */
label_80075D40:;
    { u32 a = ~cpu->gpr[6]; u32 b = cpu->gpr[0];
      u64 wide = (u64)b + (u64)a + 1u;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfc r0, r6, r0 */
label_80075D44:;
    { u32 a = cpu->gpr[4]; u32 b = cpu->gpr[3];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[4] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* adde r4, r4, r3 */
label_80075D48:;
    goto label_80075D50;   /* b 0x80075D50 */
label_80075D4C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80075D50:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80075D54:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075D68;   /* 12, 2, 0x80075D68 */
label_80075D58:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)196);   /* lwz r4,196(r24) */
label_80075D5C:;
    cpu->gpr[3] = cpu->gpr[1] + 112u;   /* addi r3,r1,112 */
label_80075D60:;
    cpu->lr = 0x80075D64u;   /* continuation of the call at 80075D60 */
    return 0x80073194u;
label_80075D68:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)196);   /* lwz r0,196(r24) */
label_80075D6C:;
    cpu->gpr[0] = cpu->gpr[0] & 0xFFFFFFF7u;   /* rlwinm r0,r0,0,29,27 */
label_80075D70:;
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)196, cpu->gpr[0]);   /* stw r0,196(r24) */
label_80075D74:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r0,112(r1) */
label_80075D78:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80075D7C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075DB0;   /* 12, 2, 0x80075DB0 */
label_80075D80:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lwz r3,128(r1) */
label_80075D84:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80075D88:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80075D94;   /* 4, 1, 0x80075D94 */
label_80075D8C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] + 6u;   /* addi r0,r3,6 */
label_80075D90:;
    goto label_80075DC4;   /* b 0x80075DC4 */
label_80075D94:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r3,124(r1) */
label_80075D98:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80075D9C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80075DA8;   /* 4, 1, 0x80075DA8 */
label_80075DA0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] + 4u;   /* addi r0,r3,4 */
label_80075DA4:;
    goto label_80075DC4;   /* b 0x80075DC4 */
label_80075DA8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r0,120(r1) */
label_80075DAC:;
    goto label_80075DC4;   /* b 0x80075DC4 */
label_80075DB0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r4,120(r1) */
label_80075DB4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_80075DB8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lwz r3,128(r1) */
label_80075DBC:;
    cpu->gpr[0] = cpu->gpr[4] + cpu->gpr[0];   /* add r0, r4, r0 */
label_80075DC0:;
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[0];   /* add r0, r3, r0 */
label_80075DC4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[0] & 0x000000FFu;   /* rlwinm r3,r0,0,24,31 */
label_80075DC8:;
    cpu->lr = 0x80075DCCu;   /* continuation of the call at 80075DC8 */
    return 0x80613BB0u;
}

u32 tls_native_fn_80075860(CPUState* cpu) {
    goto label_80075860;   /* the region is a graph: enter at the row's pc */
label_80075860:;
    goto label_80075A84;   /* b 0x80075A84 */
label_80075A84:;
    cpu->gpr[0] = cpu->gpr[26] & 0x00000004u;   /* rlwinm. r0,r26,0,29,29 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075A88:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075BFC;   /* 12, 2, 0x80075BFC */
label_80075A8C:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26584);   /* lwz r5,-26584(r13) */
label_80075A90:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_80075A94:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075BF0;   /* 12, 2, 0x80075BF0 */
label_80075A98:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lwz r3,132(r1) */
label_80075A9C:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_80075AA0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 16 */
label_80075AA4:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075BD4;   /* 12, 1, 0x80075BD4 */
label_80075AA8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)136);   /* lwz r0,136(r1) */
label_80075AAC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_80075AB0:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075BD4;   /* 12, 1, 0x80075BD4 */
label_80075AB4:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lwz r6,140(r1) */
label_80075AB8:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80075ABC:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_80075AC0:;
    { u32 sh = cpu->gpr[4] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r4 */
label_80075AC4:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075AC8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075AD0;   /* 12, 2, 0x80075AD0 */
label_80075ACC:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_80075AD0:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_80075AD4:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_80075AD8:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075ADC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075AE4;   /* 12, 2, 0x80075AE4 */
label_80075AE0:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075AE4:;
    cpu->gpr[0] = 2u;   /* li r0,2 */
label_80075AE8:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_80075AEC:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075AF0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075AF8;   /* 12, 2, 0x80075AF8 */
label_80075AF4:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075AF8:;
    cpu->gpr[0] = 3u;   /* li r0,3 */
label_80075AFC:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_80075B00:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075B04:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075B0C;   /* 12, 2, 0x80075B0C */
label_80075B08:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075B0C:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 4 */
label_80075B10:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075BD4;   /* 12, 1, 0x80075BD4 */
label_80075B14:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lwz r6,144(r1) */
label_80075B18:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80075B1C:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_80075B20:;
    { u32 sh = cpu->gpr[4] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r4 */
label_80075B24:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075B28:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075B30;   /* 12, 2, 0x80075B30 */
label_80075B2C:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_80075B30:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_80075B34:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_80075B38:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075B3C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075B44;   /* 12, 2, 0x80075B44 */
label_80075B40:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075B44:;
    cpu->gpr[0] = 2u;   /* li r0,2 */
label_80075B48:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_80075B4C:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075B50:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075B58;   /* 12, 2, 0x80075B58 */
label_80075B54:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075B58:;
    cpu->gpr[0] = 3u;   /* li r0,3 */
label_80075B5C:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_80075B60:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075B64:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075B6C;   /* 12, 2, 0x80075B6C */
label_80075B68:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075B6C:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 4 */
label_80075B70:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075BD4;   /* 12, 1, 0x80075BD4 */
label_80075B74:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r0,112(r1) */
label_80075B78:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80075B7C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075BB4;   /* 12, 2, 0x80075BB4 */
label_80075B80:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r0,120(r1) */
label_80075B84:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80075B88:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_80075B8C:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075BD8;   /* 12, 1, 0x80075BD8 */
label_80075B90:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_80075B94:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_80075B98:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075BD8;   /* 12, 1, 0x80075BD8 */
label_80075B9C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lwz r3,128(r1) */
label_80075BA0:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_80075BA4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_80075BA8:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075BD8;   /* 12, 1, 0x80075BD8 */
label_80075BAC:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_80075BB0:;
    goto label_80075BD8;   /* b 0x80075BD8 */
label_80075BB4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r3,116(r1) */
label_80075BB8:;
    cpu->gpr[0] = 8u;   /* li r0,8 */
label_80075BBC:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[4] = (u32)((s32)value >> 31u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 31u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r4, r0, 31 */
label_80075BC0:;
    cpu->gpr[6] = cpu->gpr[3] + 1u;   /* addi r6,r3,1 */
label_80075BC4:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[6], 1) & 0x00000001u;   /* rlwinm r3, r6, 1, 31, 31 */
label_80075BC8:;
    { u32 a = ~cpu->gpr[6]; u32 b = cpu->gpr[0];
      u64 wide = (u64)b + (u64)a + 1u;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfc r0, r6, r0 */
label_80075BCC:;
    { u32 a = cpu->gpr[4]; u32 b = cpu->gpr[3];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[4] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* adde r4, r4, r3 */
label_80075BD0:;
    goto label_80075BD8;   /* b 0x80075BD8 */
label_80075BD4:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80075BD8:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80075BDC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075BF0;   /* 12, 2, 0x80075BF0 */
label_80075BE0:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)196);   /* lwz r4,196(r24) */
label_80075BE4:;
    cpu->gpr[3] = cpu->gpr[1] + 112u;   /* addi r3,r1,112 */
label_80075BE8:;
    cpu->lr = 0x80075BECu;   /* continuation of the call at 80075BE8 */
    return 0x80073194u;
label_80075BF0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)196);   /* lwz r0,196(r24) */
label_80075BF4:;
    cpu->gpr[0] = cpu->gpr[0] & 0xFFFFFFFBu;   /* rlwinm r0,r0,0,30,28 */
label_80075BF8:;
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)196, cpu->gpr[0]);   /* stw r0,196(r24) */
label_80075BFC:;
    cpu->gpr[0] = cpu->gpr[26] & 0x00000008u;   /* rlwinm. r0,r26,0,28,28 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075C00:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075D74;   /* 12, 2, 0x80075D74 */
label_80075C04:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26580);   /* lwz r5,-26580(r13) */
label_80075C08:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_80075C0C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075D68;   /* 12, 2, 0x80075D68 */
label_80075C10:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lwz r3,132(r1) */
label_80075C14:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_80075C18:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 16 */
label_80075C1C:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075D4C;   /* 12, 1, 0x80075D4C */
label_80075C20:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)136);   /* lwz r0,136(r1) */
label_80075C24:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_80075C28:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075D4C;   /* 12, 1, 0x80075D4C */
label_80075C2C:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lwz r6,140(r1) */
label_80075C30:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80075C34:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_80075C38:;
    { u32 sh = cpu->gpr[4] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r4 */
label_80075C3C:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075C40:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075C48;   /* 12, 2, 0x80075C48 */
label_80075C44:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_80075C48:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_80075C4C:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_80075C50:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075C54:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075C5C;   /* 12, 2, 0x80075C5C */
label_80075C58:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075C5C:;
    cpu->gpr[0] = 2u;   /* li r0,2 */
label_80075C60:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_80075C64:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075C68:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075C70;   /* 12, 2, 0x80075C70 */
label_80075C6C:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075C70:;
    cpu->gpr[0] = 3u;   /* li r0,3 */
label_80075C74:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_80075C78:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075C7C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075C84;   /* 12, 2, 0x80075C84 */
label_80075C80:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075C84:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 4 */
label_80075C88:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075D4C;   /* 12, 1, 0x80075D4C */
label_80075C8C:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lwz r6,144(r1) */
label_80075C90:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80075C94:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_80075C98:;
    { u32 sh = cpu->gpr[4] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r4 */
label_80075C9C:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075CA0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075CA8;   /* 12, 2, 0x80075CA8 */
label_80075CA4:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_80075CA8:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_80075CAC:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_80075CB0:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075CB4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075CBC;   /* 12, 2, 0x80075CBC */
label_80075CB8:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075CBC:;
    cpu->gpr[0] = 2u;   /* li r0,2 */
label_80075CC0:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_80075CC4:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075CC8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075CD0;   /* 12, 2, 0x80075CD0 */
label_80075CCC:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075CD0:;
    cpu->gpr[0] = 3u;   /* li r0,3 */
label_80075CD4:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_80075CD8:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075CDC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075CE4;   /* 12, 2, 0x80075CE4 */
label_80075CE0:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075CE4:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 4 */
label_80075CE8:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075D4C;   /* 12, 1, 0x80075D4C */
label_80075CEC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r0,112(r1) */
label_80075CF0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80075CF4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075D2C;   /* 12, 2, 0x80075D2C */
label_80075CF8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r0,120(r1) */
label_80075CFC:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80075D00:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_80075D04:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075D50;   /* 12, 1, 0x80075D50 */
label_80075D08:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_80075D0C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_80075D10:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075D50;   /* 12, 1, 0x80075D50 */
label_80075D14:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lwz r3,128(r1) */
label_80075D18:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_80075D1C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_80075D20:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075D50;   /* 12, 1, 0x80075D50 */
label_80075D24:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_80075D28:;
    goto label_80075D50;   /* b 0x80075D50 */
label_80075D2C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r3,116(r1) */
label_80075D30:;
    cpu->gpr[0] = 8u;   /* li r0,8 */
label_80075D34:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[4] = (u32)((s32)value >> 31u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 31u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r4, r0, 31 */
label_80075D38:;
    cpu->gpr[6] = cpu->gpr[3] + 1u;   /* addi r6,r3,1 */
label_80075D3C:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[6], 1) & 0x00000001u;   /* rlwinm r3, r6, 1, 31, 31 */
label_80075D40:;
    { u32 a = ~cpu->gpr[6]; u32 b = cpu->gpr[0];
      u64 wide = (u64)b + (u64)a + 1u;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfc r0, r6, r0 */
label_80075D44:;
    { u32 a = cpu->gpr[4]; u32 b = cpu->gpr[3];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[4] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* adde r4, r4, r3 */
label_80075D48:;
    goto label_80075D50;   /* b 0x80075D50 */
label_80075D4C:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80075D50:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80075D54:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075D68;   /* 12, 2, 0x80075D68 */
label_80075D58:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)196);   /* lwz r4,196(r24) */
label_80075D5C:;
    cpu->gpr[3] = cpu->gpr[1] + 112u;   /* addi r3,r1,112 */
label_80075D60:;
    cpu->lr = 0x80075D64u;   /* continuation of the call at 80075D60 */
    return 0x80073194u;
label_80075D68:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)196);   /* lwz r0,196(r24) */
label_80075D6C:;
    cpu->gpr[0] = cpu->gpr[0] & 0xFFFFFFF7u;   /* rlwinm r0,r0,0,29,27 */
label_80075D70:;
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)196, cpu->gpr[0]);   /* stw r0,196(r24) */
label_80075D74:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r0,112(r1) */
label_80075D78:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80075D7C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075DB0;   /* 12, 2, 0x80075DB0 */
label_80075D80:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lwz r3,128(r1) */
label_80075D84:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80075D88:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80075D94;   /* 4, 1, 0x80075D94 */
label_80075D8C:;
    cpu->gpr[0] = cpu->gpr[3] + 6u;   /* addi r0,r3,6 */
label_80075D90:;
    goto label_80075DC4;   /* b 0x80075DC4 */
label_80075D94:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r3,124(r1) */
label_80075D98:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80075D9C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80075DA8;   /* 4, 1, 0x80075DA8 */
label_80075DA0:;
    cpu->gpr[0] = cpu->gpr[3] + 4u;   /* addi r0,r3,4 */
label_80075DA4:;
    goto label_80075DC4;   /* b 0x80075DC4 */
label_80075DA8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r0,120(r1) */
label_80075DAC:;
    goto label_80075DC4;   /* b 0x80075DC4 */
label_80075DB0:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r4,120(r1) */
label_80075DB4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_80075DB8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lwz r3,128(r1) */
label_80075DBC:;
    cpu->gpr[0] = cpu->gpr[4] + cpu->gpr[0];   /* add r0, r4, r0 */
label_80075DC0:;
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[0];   /* add r0, r3, r0 */
label_80075DC4:;
    cpu->gpr[3] = cpu->gpr[0] & 0x000000FFu;   /* rlwinm r3,r0,0,24,31 */
label_80075DC8:;
    cpu->lr = 0x80075DCCu;   /* continuation of the call at 80075DC8 */
    return 0x80613BB0u;
}

u32 tls_native_fn_80075BEC(CPUState* cpu) {
    goto label_80075BEC;   /* the region is a graph: enter at the row's pc */
label_80075BEC:;
    goto label_80075BFC;   /* b 0x80075BFC */
label_80075BFC:;
    cpu->gpr[0] = cpu->gpr[26] & 0x00000008u;   /* rlwinm. r0,r26,0,28,28 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075C00:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075D74;   /* 12, 2, 0x80075D74 */
label_80075C04:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26580);   /* lwz r5,-26580(r13) */
label_80075C08:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_80075C0C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075D68;   /* 12, 2, 0x80075D68 */
label_80075C10:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lwz r3,132(r1) */
label_80075C14:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_80075C18:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 16 */
label_80075C1C:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075D4C;   /* 12, 1, 0x80075D4C */
label_80075C20:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)136);   /* lwz r0,136(r1) */
label_80075C24:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_80075C28:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075D4C;   /* 12, 1, 0x80075D4C */
label_80075C2C:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lwz r6,140(r1) */
label_80075C30:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80075C34:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_80075C38:;
    { u32 sh = cpu->gpr[4] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r4 */
label_80075C3C:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075C40:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075C48;   /* 12, 2, 0x80075C48 */
label_80075C44:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_80075C48:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_80075C4C:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_80075C50:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075C54:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075C5C;   /* 12, 2, 0x80075C5C */
label_80075C58:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075C5C:;
    cpu->gpr[0] = 2u;   /* li r0,2 */
label_80075C60:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_80075C64:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075C68:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075C70;   /* 12, 2, 0x80075C70 */
label_80075C6C:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075C70:;
    cpu->gpr[0] = 3u;   /* li r0,3 */
label_80075C74:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_80075C78:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075C7C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075C84;   /* 12, 2, 0x80075C84 */
label_80075C80:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075C84:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 4 */
label_80075C88:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075D4C;   /* 12, 1, 0x80075D4C */
label_80075C8C:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lwz r6,144(r1) */
label_80075C90:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80075C94:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_80075C98:;
    { u32 sh = cpu->gpr[4] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r4 */
label_80075C9C:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075CA0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075CA8;   /* 12, 2, 0x80075CA8 */
label_80075CA4:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_80075CA8:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_80075CAC:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_80075CB0:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075CB4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075CBC;   /* 12, 2, 0x80075CBC */
label_80075CB8:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075CBC:;
    cpu->gpr[0] = 2u;   /* li r0,2 */
label_80075CC0:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_80075CC4:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075CC8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075CD0;   /* 12, 2, 0x80075CD0 */
label_80075CCC:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075CD0:;
    cpu->gpr[0] = 3u;   /* li r0,3 */
label_80075CD4:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_80075CD8:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[0];   /* and. r0, r6, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80075CDC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075CE4;   /* 12, 2, 0x80075CE4 */
label_80075CE0:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80075CE4:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 4 */
label_80075CE8:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075D4C;   /* 12, 1, 0x80075D4C */
label_80075CEC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r0,112(r1) */
label_80075CF0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80075CF4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075D2C;   /* 12, 2, 0x80075D2C */
label_80075CF8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r0,120(r1) */
label_80075CFC:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80075D00:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 4 */
label_80075D04:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075D50;   /* 12, 1, 0x80075D50 */
label_80075D08:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_80075D0C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_80075D10:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075D50;   /* 12, 1, 0x80075D50 */
label_80075D14:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lwz r3,128(r1) */
label_80075D18:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_80075D1C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_80075D20:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80075D50;   /* 12, 1, 0x80075D50 */
label_80075D24:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_80075D28:;
    goto label_80075D50;   /* b 0x80075D50 */
label_80075D2C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r3,116(r1) */
label_80075D30:;
    cpu->gpr[0] = 8u;   /* li r0,8 */
label_80075D34:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[4] = (u32)((s32)value >> 31u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 31u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r4, r0, 31 */
label_80075D38:;
    cpu->gpr[6] = cpu->gpr[3] + 1u;   /* addi r6,r3,1 */
label_80075D3C:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[6], 1) & 0x00000001u;   /* rlwinm r3, r6, 1, 31, 31 */
label_80075D40:;
    { u32 a = ~cpu->gpr[6]; u32 b = cpu->gpr[0];
      u64 wide = (u64)b + (u64)a + 1u;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfc r0, r6, r0 */
label_80075D44:;
    { u32 a = cpu->gpr[4]; u32 b = cpu->gpr[3];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[4] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* adde r4, r4, r3 */
label_80075D48:;
    goto label_80075D50;   /* b 0x80075D50 */
label_80075D4C:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80075D50:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80075D54:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075D68;   /* 12, 2, 0x80075D68 */
label_80075D58:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)196);   /* lwz r4,196(r24) */
label_80075D5C:;
    cpu->gpr[3] = cpu->gpr[1] + 112u;   /* addi r3,r1,112 */
label_80075D60:;
    cpu->lr = 0x80075D64u;   /* continuation of the call at 80075D60 */
    return 0x80073194u;
label_80075D68:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)196);   /* lwz r0,196(r24) */
label_80075D6C:;
    cpu->gpr[0] = cpu->gpr[0] & 0xFFFFFFF7u;   /* rlwinm r0,r0,0,29,27 */
label_80075D70:;
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)196, cpu->gpr[0]);   /* stw r0,196(r24) */
label_80075D74:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r0,112(r1) */
label_80075D78:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80075D7C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075DB0;   /* 12, 2, 0x80075DB0 */
label_80075D80:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lwz r3,128(r1) */
label_80075D84:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80075D88:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80075D94;   /* 4, 1, 0x80075D94 */
label_80075D8C:;
    cpu->gpr[0] = cpu->gpr[3] + 6u;   /* addi r0,r3,6 */
label_80075D90:;
    goto label_80075DC4;   /* b 0x80075DC4 */
label_80075D94:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r3,124(r1) */
label_80075D98:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80075D9C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80075DA8;   /* 4, 1, 0x80075DA8 */
label_80075DA0:;
    cpu->gpr[0] = cpu->gpr[3] + 4u;   /* addi r0,r3,4 */
label_80075DA4:;
    goto label_80075DC4;   /* b 0x80075DC4 */
label_80075DA8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r0,120(r1) */
label_80075DAC:;
    goto label_80075DC4;   /* b 0x80075DC4 */
label_80075DB0:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r4,120(r1) */
label_80075DB4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_80075DB8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lwz r3,128(r1) */
label_80075DBC:;
    cpu->gpr[0] = cpu->gpr[4] + cpu->gpr[0];   /* add r0, r4, r0 */
label_80075DC0:;
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[0];   /* add r0, r3, r0 */
label_80075DC4:;
    cpu->gpr[3] = cpu->gpr[0] & 0x000000FFu;   /* rlwinm r3,r0,0,24,31 */
label_80075DC8:;
    cpu->lr = 0x80075DCCu;   /* continuation of the call at 80075DC8 */
    return 0x80613BB0u;
}

u32 tls_native_fn_80075D64(CPUState* cpu) {
    goto label_80075D64;   /* the region is a graph: enter at the row's pc */
label_80075D64:;
    goto label_80075D74;   /* b 0x80075D74 */
label_80075D74:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lwz r0,112(r1) */
label_80075D78:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80075D7C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80075DB0;   /* 12, 2, 0x80075DB0 */
label_80075D80:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lwz r3,128(r1) */
label_80075D84:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80075D88:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80075D94;   /* 4, 1, 0x80075D94 */
label_80075D8C:;
    cpu->gpr[0] = cpu->gpr[3] + 6u;   /* addi r0,r3,6 */
label_80075D90:;
    goto label_80075DC4;   /* b 0x80075DC4 */
label_80075D94:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r3,124(r1) */
label_80075D98:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80075D9C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80075DA8;   /* 4, 1, 0x80075DA8 */
label_80075DA0:;
    cpu->gpr[0] = cpu->gpr[3] + 4u;   /* addi r0,r3,4 */
label_80075DA4:;
    goto label_80075DC4;   /* b 0x80075DC4 */
label_80075DA8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r0,120(r1) */
label_80075DAC:;
    goto label_80075DC4;   /* b 0x80075DC4 */
label_80075DB0:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lwz r4,120(r1) */
label_80075DB4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r0,124(r1) */
label_80075DB8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)128);   /* lwz r3,128(r1) */
label_80075DBC:;
    cpu->gpr[0] = cpu->gpr[4] + cpu->gpr[0];   /* add r0, r4, r0 */
label_80075DC0:;
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[0];   /* add r0, r3, r0 */
label_80075DC4:;
    cpu->gpr[3] = cpu->gpr[0] & 0x000000FFu;   /* rlwinm r3,r0,0,24,31 */
label_80075DC8:;
    cpu->lr = 0x80075DCCu;   /* continuation of the call at 80075DC8 */
    return 0x80613BB0u;
}

u32 tls_native_fn_80075DCC(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lwz r0,132(r1) */
    cpu->gpr[3] = cpu->gpr[0] & 0x000000FFu;   /* rlwinm r3,r0,0,24,31 */
    cpu->lr = 0x80075DD8u;
    return 0x806179E0u;
}

u32 tls_native_fn_80075DD8(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)348; for (u32 k = 15u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 15u)); }   /* lmw r15, 348(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)420);   /* lwz r0,420(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 416u;   /* addi r1,r1,416 */
    return cpu->lr;   /* blr */
}
