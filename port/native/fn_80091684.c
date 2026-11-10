/* Port of atn_Model_updateMatrices (0x80091684, game_compass.c) - 23 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80091684  tls_native_fn_80091684  pc  none  0x8008D784	0x800916A4   # piece 0
// PORT-ROW: 0x800916A4  tls_native_fn_800916A4  pc  none  0x8008CD1C	0x800916B4   # piece 1
// PORT-ROW: 0x800916B4  tls_native_fn_800916B4  pc  none   # piece 2 (returns cpu->lr)
// PORT-ROW: 0x800916EC  tls_native_fn_800916EC  pc  none  0x8008E2D4	0x800916F0   # piece 3
// PORT-ROW: 0x800916F0  tls_native_fn_800916F0  pc  none   # piece 4 (returns cpu->lr)
// PORT-ROW: 0x8009170C  tls_native_fn_8009170C  pc  none  0x8008EECC	0x80091738   # piece 5
// PORT-ROW: 0x80091738  tls_native_fn_80091738  pc  none  0x80476130	0x80091744   # piece 6
// PORT-ROW: 0x80091744  tls_native_fn_80091744  pc  none  0x805ED220	0x80091760   # piece 7
// PORT-ROW: 0x80091760  tls_native_fn_80091760  pc  none  yield:0x80090834   # piece 8 (returns cpu->lr)
// PORT-ROW: 0x80091790  tls_native_fn_80091790  pc  none  ret:244,yield:0x8009179C   # piece 9 (returns the caller's lr from r1+244 - 4 columns?)
// PORT-ROW: 0x800917C4  tls_native_fn_800917C4  pc  none  0x8008CD1C	0x800917D0   # piece 10
// PORT-ROW: 0x800917D0  tls_native_fn_800917D0  pc  none  ret:244,yield:0x8009179C   # piece 11 (returns the caller's lr from r1+244 - 4 columns?)
// PORT-ROW: 0x800917FC  tls_native_fn_800917FC  pc  none  0x8009A490	0x80091814   # piece 12
// PORT-ROW: 0x80091814  tls_native_fn_80091814  pc  none  ret:244,yield:0x80091820   # piece 13 (returns the caller's lr from r1+244 - 4 columns?)
// PORT-ROW: 0x80091840  tls_native_fn_80091840  pc  none  0x8008CD1C	0x8009184C   # piece 14
// PORT-ROW: 0x8009184C  tls_native_fn_8009184C  pc  none  ret:244,yield:0x80091820   # piece 15 (returns the caller's lr from r1+244 - 4 columns?)
// PORT-ROW: 0x800918A0  tls_native_fn_800918A0  pc  none  0x8009A2C0	0x800918C8   # piece 16
// PORT-ROW: 0x800918C8  tls_native_fn_800918C8  pc  none  ret:244   # piece 17 (returns the caller's lr from r1+244 - 4 columns?)
// PORT-ROW: 0x80091950  tls_native_fn_80091950  pc  none  0x8008CD1C	0x8009195C   # piece 18
// PORT-ROW: 0x8009195C  tls_native_fn_8009195C  pc  none  ret:244,yield:0x800909B0,yield:0x80090C58,yield:0x800910D4,yield:0x80091928   # piece 19 (returns the caller's lr from r1+244 - 4 columns?)
// PORT-ROW: 0x80091988  tls_native_fn_80091988  pc  none  yield:0x800908FC   # piece 20 (returns cpu->lr)
// PORT-ROW: 0x800919CC  tls_native_fn_800919CC  pc  none  0x8008CD1C	0x800919D8   # piece 21
// PORT-ROW: 0x800919D8  tls_native_fn_800919D8  pc  none  ret:244,yield:0x800909B0,yield:0x80090C58,yield:0x800910D4,yield:0x800919AC   # piece 22 (returns the caller's lr from r1+244 - 4 columns?)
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

u32 tls_native_fn_80091684(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-240; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -240(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)244, cpu->gpr[0]);   /* stw r0,244(r1) */
    { u32 ea = cpu->gpr[1] + (u32)(s32)208; for (u32 k = 24u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 24u), cpu->gpr[k]); }   /* stmw r24, 208(r1) */
    cpu->gpr[26] = cpu->gpr[3];   /* or r26, r3, r3 */
    cpu->gpr[24] = cpu->gpr[4];   /* or r24, r4, r4 */
    cpu->gpr[27] = cpu->gpr[5];   /* or r27, r5, r5 */
    cpu->lr = 0x800916A4u;
    return 0x8008D784u;
}

u32 tls_native_fn_800916A4(CPUState* cpu) {
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
    cpu->gpr[4] = cpu->gpr[24];   /* or r4, r24, r24 */
    cpu->gpr[3] = cpu->gpr[26] + 96u;   /* addi r3,r26,96 */
    cpu->lr = 0x800916B4u;
    return 0x8008CD1Cu;
}

u32 tls_native_fn_800916B4(CPUState* cpu) {
    goto label_800916B4;   /* the region is a graph: enter at the row's pc */
label_800916B4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)72);   /* lwz r0,72(r31) */
label_800916B8:;
    mem_write32(cpu, cpu->gpr[26] + (u32)(s32)92, cpu->gpr[0]);   /* stw r0,92(r26) */
label_800916BC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)524);   /* lwz r3,524(r26) */
label_800916C0:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)72);   /* lwz r4,72(r31) */
label_800916C4:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 27) & 0xC0000000u;   /* rlwinm r0, r3, 27, 0, 1 */
label_800916C8:;
    cpu->gpr[4] = (u32)((s32)cpu->gpr[4] * 24);   /* mulli r4, r4, 24 */
label_800916CC:;
    { u32 value = cpu->gpr[0]; bool ca;
      if (31u == 0u) ca = false;
      else ca = (value & 0x80000000u) && ((value << (32u - 31u)) != 0);
      cpu->gpr[0] = (u32)((s32)value >> 31u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800916D0:;
    cpu->gpr[4] = cpu->gpr[26] + cpu->gpr[4];   /* add r4, r26, r4 */
label_800916D4:;
    cpu->gpr[30] = cpu->gpr[4] + 356u;   /* addi r30,r4,356 */
label_800916D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80091704;   /* 12, 2, 0x80091704 */
label_800916DC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 26) & 0xC0000000u;   /* rlwinm r0, r3, 26, 0, 1 */
label_800916E0:;
    { u32 value = cpu->gpr[0]; bool ca;
      if (31u == 0u) ca = false;
      else ca = (value & 0x80000000u) && ((value << (32u - 31u)) != 0);
      cpu->gpr[0] = (u32)((s32)value >> 31u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800916E4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80091704;   /* 12, 2, 0x80091704 */
label_800916E8:;
    cpu->lr = 0x800916ECu;   /* continuation of the call at 800916E8 */
    return 0x8008B964u;
label_80091704:;
    cpu->gpr[3] = cpu->gpr[31] + 48u;   /* addi r3,r31,48 */
label_80091708:;
    cpu->lr = 0x8009170Cu;   /* continuation of the call at 80091708 */
    return 0x80089ACCu;
}

u32 tls_native_fn_800916EC(CPUState* cpu) {
    cpu->lr = 0x800916F0u;
    return 0x8008E2D4u;
}

u32 tls_native_fn_800916F0(CPUState* cpu) {
    goto label_800916F0;   /* the region is a graph: enter at the row's pc */
label_800916F0:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 3 */
label_800916F4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80091704;   /* 4, 2, 0x80091704 */
label_800916F8:;
    cpu->gpr[0] = 4294967295u;   /* li r0,-1 */
label_800916FC:;
    mem_write32(cpu, cpu->gpr[26] + (u32)(s32)92, cpu->gpr[0]);   /* stw r0,92(r26) */
label_80091700:;
    cpu->gpr[30] = cpu->gpr[26] + 452u;   /* addi r30,r26,452 */
label_80091704:;
    cpu->gpr[3] = cpu->gpr[31] + 48u;   /* addi r3,r31,48 */
label_80091708:;
    cpu->lr = 0x8009170Cu;   /* continuation of the call at 80091708 */
    return 0x80089ACCu;
}

u32 tls_native_fn_8009170C(CPUState* cpu) {
    cpu->gpr[5] = (u32)((s32)cpu->gpr[3] * 48);   /* mulli r5, r3, 48 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)8);   /* lwz r3,8(r30) */
    cpu->gpr[4] = 6144u;   /* li r4,6144 */
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)56);   /* lwz r29,56(r3) */
    cpu->gpr[3] = cpu->gpr[31] + 48u;   /* addi r3,r31,48 */
    { u64 res = (u64)(u32)6144u + (u64)(~cpu->gpr[5]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r5, 6144 */
    cpu->gpr[4] = cpu->gpr[4] | ~cpu->gpr[5];   /* orc r4, r4, r5 */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 31) & 0x7FFFFFFFu;   /* rlwinm r0, r0, 31, 1, 31 */
    cpu->gpr[0] = cpu->gpr[4] - cpu->gpr[0];   /* subf r0, r0, r4 */
    cpu->gpr[25] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r25, r0, 1, 31, 31 */
    cpu->lr = 0x80091738u;
    return 0x8008EECCu;
}

u32 tls_native_fn_80091738(CPUState* cpu) {
    cpu->gpr[28] = cpu->gpr[3];   /* or r28, r3, r3 */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->lr = 0x80091744u;
    return 0x80476130u;
}

u32 tls_native_fn_80091744(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)88);   /* lwz r0,88(r26) */
    cpu->gpr[24] = cpu->gpr[3];   /* or r24, r3, r3 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
    cpu->gpr[3] = cpu->gpr[0];   /* or r3, r0, r0 */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)16);   /* lwz r0,16(r29) */
    cpu->gpr[4] = (u32)((s32)cpu->gpr[0] * 48);   /* mulli r4, r0, 48 */
    cpu->lr = 0x80091760u;
    return 0x805ED220u;
}

u32 tls_native_fn_80091760(CPUState* cpu) {
    goto label_80091760;   /* the region is a graph: enter at the row's pc */
label_80090834:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-144; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -144(r1) */
label_80090838:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8009083C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)148, cpu->gpr[0]);   /* stw r0,148(r1) */
label_80090840:;
    cpu->gpr[11] = cpu->gpr[1] + 144u;   /* addi r11,r1,144 */
label_80090844:;
    cpu->lr = 0x80090848u;   /* continuation of the call at 80090844 */
    return 0x80695E98u;
label_80091760:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[25]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r25, 0 */
label_80091764:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800918F4;   /* 12, 2, 0x800918F4 */
label_80091768:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r27, 0 */
label_8009176C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800917F4;   /* 12, 2, 0x800917F4 */
label_80091770:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)8);   /* lwz r3,8(r30) */
label_80091774:;
    cpu->gpr[4] = cpu->gpr[24];   /* or r4, r24, r24 */
label_80091778:;
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
label_8009177C:;
    cpu->gpr[6] = cpu->gpr[27];   /* or r6, r27, r27 */
label_80091780:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)68);   /* lwz r7,68(r3) */
label_80091784:;
    cpu->gpr[8] = cpu->gpr[26] + 96u;   /* addi r8,r26,96 */
label_80091788:;
    cpu->gpr[3] = 0xE0000000u;   /* lis r3,-8192 */
label_8009178C:;
    cpu->lr = 0x80091790u;   /* continuation of the call at 8009178C */
    return 0x8009A504u;
label_800917F4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31] + 48u;   /* addi r3,r31,48 */
label_800917F8:;
    cpu->lr = 0x800917FCu;   /* continuation of the call at 800917F8 */
    return 0x80089ACCu;
label_800918F4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r27, 0 */
label_800918F8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80091980;   /* 12, 2, 0x80091980 */
label_800918FC:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)8);   /* lwz r3,8(r30) */
label_80091900:;
    cpu->gpr[4] = cpu->gpr[24];   /* or r4, r24, r24 */
label_80091904:;
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
label_80091908:;
    cpu->gpr[6] = cpu->gpr[27];   /* or r6, r27, r27 */
label_8009190C:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)68);   /* lwz r7,68(r3) */
label_80091910:;
    cpu->gpr[8] = cpu->gpr[26] + 96u;   /* addi r8,r26,96 */
label_80091914:;
    cpu->gpr[3] = 0xE0000000u;   /* lis r3,-8192 */
label_80091918:;
    cpu->lr = 0x8009191Cu;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x80090834u;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_80090834;   /* INLINED: the callee cannot return, so its code is in this region */
label_80091980:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31] + 48u;   /* addi r3,r31,48 */
label_80091984:;
    cpu->lr = 0x80091988u;   /* continuation of the call at 80091984 */
    return 0x80089ACCu;
}

u32 tls_native_fn_80091790(CPUState* cpu) {
    goto label_80091790;   /* the region is a graph: enter at the row's pc */
label_80091790:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[24] = 0u;   /* li r24,0 */
label_80091794:;
    cpu->gpr[30] = 0u;   /* li r30,0 */
label_80091798:;
    goto label_800917E4;   /* b 0x800917E4 */
label_8009179C:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r0,24(r29) */
label_800917A0:;
    cpu->gpr[3] = cpu->gpr[1] + 160u;   /* addi r3,r1,160 */
label_800917A4:;
    cpu->gpr[5] = cpu->gpr[26] + 96u;   /* addi r5,r26,96 */
label_800917A8:;
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[30];   /* add r4, r0, r30 */
label_800917AC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r0,4(r4) */
label_800917B0:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_800917B4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + cpu->gpr[0]);   /* lwzx r0, r27, r0 */
label_800917B8:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 48);   /* mulli r0, r0, 48 */
label_800917BC:;
    cpu->gpr[4] = cpu->gpr[28] + cpu->gpr[0];   /* add r4, r28, r0 */
label_800917C0:;
    cpu->lr = 0x800917C4u;   /* continuation of the call at 800917C0 */
    return 0x8008CD50u;
label_800917E4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)20);   /* lwz r0,20(r29) */
label_800917E8:;
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r24, r0 */
label_800917EC:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009179Cu;   /* loop yield: hand the head back */
        goto label_8009179C;
    }   /* 12, 0, 0x8009179C */
label_800917F0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8009186C;   /* b 0x8009186C */
label_8009186C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)28);   /* lwz r6,28(r29) */
label_80091870:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_80091874:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80091890;   /* 4, 2, 0x80091890 */
label_80091878:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)36);   /* lwz r0,36(r29) */
label_8009187C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80091880:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80091890;   /* 4, 2, 0x80091890 */
label_80091884:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)44);   /* lwz r0,44(r29) */
label_80091888:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009188C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80091A7C;   /* 12, 2, 0x80091A7C */
label_80091890:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r3,8(r1) */
label_80091894:;
    cpu->gpr[4] = 0xE0000000u;   /* lis r4,-8192 */
label_80091898:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)32);   /* lwz r5,32(r29) */
label_8009189C:;
    cpu->lr = 0x800918A0u;   /* continuation of the call at 8009189C */
    return 0x8009A0F8u;
label_80091A7C:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)208; for (u32 k = 24u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 24u)); }   /* lmw r24, 208(r1) */
label_80091A80:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)244);   /* lwz r0,244(r1) */
label_80091A84:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80091A88:;
    cpu->gpr[1] = cpu->gpr[1] + 240u;   /* addi r1,r1,240 */
label_80091A8C:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_800917C4(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r3,8(r1) */
    cpu->gpr[4] = cpu->gpr[1] + 160u;   /* addi r4,r1,160 */
    cpu->lr = 0x800917D0u;
    return 0x8008CD1Cu;
}

u32 tls_native_fn_800917D0(CPUState* cpu) {
    goto label_800917D0;   /* the region is a graph: enter at the row's pc */
label_8009179C:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r0,24(r29) */
label_800917A0:;
    cpu->gpr[3] = cpu->gpr[1] + 160u;   /* addi r3,r1,160 */
label_800917A4:;
    cpu->gpr[5] = cpu->gpr[26] + 96u;   /* addi r5,r26,96 */
label_800917A8:;
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[30];   /* add r4, r0, r30 */
label_800917AC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r0,4(r4) */
label_800917B0:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_800917B4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + cpu->gpr[0]);   /* lwzx r0, r27, r0 */
label_800917B8:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 48);   /* mulli r0, r0, 48 */
label_800917BC:;
    cpu->gpr[4] = cpu->gpr[28] + cpu->gpr[0];   /* add r4, r28, r0 */
label_800917C0:;
    cpu->lr = 0x800917C4u;   /* continuation of the call at 800917C0 */
    return 0x8008CD50u;
label_800917D0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r3,8(r1) */
label_800917D4:;
    cpu->gpr[30] = cpu->gpr[30] + 8u;   /* addi r30,r30,8 */
label_800917D8:;
    cpu->gpr[24] = cpu->gpr[24] + 1u;   /* addi r24,r24,1 */
label_800917DC:;
    cpu->gpr[0] = cpu->gpr[3] + 48u;   /* addi r0,r3,48 */
label_800917E0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
label_800917E4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)20);   /* lwz r0,20(r29) */
label_800917E8:;
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r24, r0 */
label_800917EC:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009179Cu;   /* loop yield: hand the head back */
        goto label_8009179C;
    }   /* 12, 0, 0x8009179C */
label_800917F0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8009186C;   /* b 0x8009186C */
label_8009186C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)28);   /* lwz r6,28(r29) */
label_80091870:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_80091874:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80091890;   /* 4, 2, 0x80091890 */
label_80091878:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)36);   /* lwz r0,36(r29) */
label_8009187C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80091880:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80091890;   /* 4, 2, 0x80091890 */
label_80091884:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)44);   /* lwz r0,44(r29) */
label_80091888:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009188C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80091A7C;   /* 12, 2, 0x80091A7C */
label_80091890:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r3,8(r1) */
label_80091894:;
    cpu->gpr[4] = 0xE0000000u;   /* lis r4,-8192 */
label_80091898:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)32);   /* lwz r5,32(r29) */
label_8009189C:;
    cpu->lr = 0x800918A0u;   /* continuation of the call at 8009189C */
    return 0x8009A0F8u;
label_80091A7C:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)208; for (u32 k = 24u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 24u)); }   /* lmw r24, 208(r1) */
label_80091A80:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)244);   /* lwz r0,244(r1) */
label_80091A84:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80091A88:;
    cpu->gpr[1] = cpu->gpr[1] + 240u;   /* addi r1,r1,240 */
label_80091A8C:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_800917FC(CPUState* cpu) {
    cpu->gpr[6] = cpu->gpr[3];   /* or r6, r3, r3 */
    cpu->gpr[4] = cpu->gpr[24];   /* or r4, r24, r24 */
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
    cpu->gpr[7] = cpu->gpr[26] + 96u;   /* addi r7,r26,96 */
    cpu->gpr[3] = 0xE0000000u;   /* lis r3,-8192 */
    cpu->lr = 0x80091814u;
    return 0x8009A490u;
}

u32 tls_native_fn_80091814(CPUState* cpu) {
    goto label_80091814;   /* the region is a graph: enter at the row's pc */
label_80091814:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[24] = 0u;   /* li r24,0 */
label_80091818:;
    cpu->gpr[27] = 0u;   /* li r27,0 */
label_8009181C:;
    goto label_80091860;   /* b 0x80091860 */
label_80091820:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r0,24(r29) */
label_80091824:;
    cpu->gpr[3] = cpu->gpr[1] + 112u;   /* addi r3,r1,112 */
label_80091828:;
    cpu->gpr[5] = cpu->gpr[26] + 96u;   /* addi r5,r26,96 */
label_8009182C:;
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[27];   /* add r4, r0, r27 */
label_80091830:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r0,4(r4) */
label_80091834:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 48);   /* mulli r0, r0, 48 */
label_80091838:;
    cpu->gpr[4] = cpu->gpr[28] + cpu->gpr[0];   /* add r4, r28, r0 */
label_8009183C:;
    cpu->lr = 0x80091840u;   /* continuation of the call at 8009183C */
    return 0x8008CD50u;
label_80091860:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)20);   /* lwz r0,20(r29) */
label_80091864:;
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r24, r0 */
label_80091868:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80091820u;   /* loop yield: hand the head back */
        goto label_80091820;
    }   /* 12, 0, 0x80091820 */
label_8009186C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)28);   /* lwz r6,28(r29) */
label_80091870:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_80091874:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80091890;   /* 4, 2, 0x80091890 */
label_80091878:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)36);   /* lwz r0,36(r29) */
label_8009187C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80091880:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80091890;   /* 4, 2, 0x80091890 */
label_80091884:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)44);   /* lwz r0,44(r29) */
label_80091888:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009188C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80091A7C;   /* 12, 2, 0x80091A7C */
label_80091890:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r3,8(r1) */
label_80091894:;
    cpu->gpr[4] = 0xE0000000u;   /* lis r4,-8192 */
label_80091898:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)32);   /* lwz r5,32(r29) */
label_8009189C:;
    cpu->lr = 0x800918A0u;   /* continuation of the call at 8009189C */
    return 0x8009A0F8u;
label_80091A7C:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)208; for (u32 k = 24u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 24u)); }   /* lmw r24, 208(r1) */
label_80091A80:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)244);   /* lwz r0,244(r1) */
label_80091A84:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80091A88:;
    cpu->gpr[1] = cpu->gpr[1] + 240u;   /* addi r1,r1,240 */
label_80091A8C:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80091840(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r3,8(r1) */
    cpu->gpr[4] = cpu->gpr[1] + 112u;   /* addi r4,r1,112 */
    cpu->lr = 0x8009184Cu;
    return 0x8008CD1Cu;
}

u32 tls_native_fn_8009184C(CPUState* cpu) {
    goto label_8009184C;   /* the region is a graph: enter at the row's pc */
label_80091820:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r0,24(r29) */
label_80091824:;
    cpu->gpr[3] = cpu->gpr[1] + 112u;   /* addi r3,r1,112 */
label_80091828:;
    cpu->gpr[5] = cpu->gpr[26] + 96u;   /* addi r5,r26,96 */
label_8009182C:;
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[27];   /* add r4, r0, r27 */
label_80091830:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r0,4(r4) */
label_80091834:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 48);   /* mulli r0, r0, 48 */
label_80091838:;
    cpu->gpr[4] = cpu->gpr[28] + cpu->gpr[0];   /* add r4, r28, r0 */
label_8009183C:;
    cpu->lr = 0x80091840u;   /* continuation of the call at 8009183C */
    return 0x8008CD50u;
label_8009184C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r3,8(r1) */
label_80091850:;
    cpu->gpr[27] = cpu->gpr[27] + 8u;   /* addi r27,r27,8 */
label_80091854:;
    cpu->gpr[24] = cpu->gpr[24] + 1u;   /* addi r24,r24,1 */
label_80091858:;
    cpu->gpr[0] = cpu->gpr[3] + 48u;   /* addi r0,r3,48 */
label_8009185C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
label_80091860:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)20);   /* lwz r0,20(r29) */
label_80091864:;
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r24, r0 */
label_80091868:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80091820u;   /* loop yield: hand the head back */
        goto label_80091820;
    }   /* 12, 0, 0x80091820 */
label_8009186C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)28);   /* lwz r6,28(r29) */
label_80091870:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_80091874:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80091890;   /* 4, 2, 0x80091890 */
label_80091878:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)36);   /* lwz r0,36(r29) */
label_8009187C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80091880:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80091890;   /* 4, 2, 0x80091890 */
label_80091884:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)44);   /* lwz r0,44(r29) */
label_80091888:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009188C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80091A7C;   /* 12, 2, 0x80091A7C */
label_80091890:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r3,8(r1) */
label_80091894:;
    cpu->gpr[4] = 0xE0000000u;   /* lis r4,-8192 */
label_80091898:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)32);   /* lwz r5,32(r29) */
label_8009189C:;
    cpu->lr = 0x800918A0u;   /* continuation of the call at 8009189C */
    return 0x8009A0F8u;
label_80091A7C:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)208; for (u32 k = 24u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 24u)); }   /* lmw r24, 208(r1) */
label_80091A80:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)244);   /* lwz r0,244(r1) */
label_80091A84:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80091A88:;
    cpu->gpr[1] = cpu->gpr[1] + 240u;   /* addi r1,r1,240 */
label_80091A8C:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_800918A0(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)28);   /* lwz r0,28(r29) */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r5,8(r1) */
    cpu->gpr[4] = 0xE0000000u;   /* lis r4,-8192 */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 48);   /* mulli r0, r0, 48 */
    cpu->gpr[0] = cpu->gpr[5] + cpu->gpr[0];   /* add r0, r5, r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)40);   /* lwz r5,40(r29) */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)36);   /* lwz r6,36(r29) */
    cpu->lr = 0x800918C8u;
    return 0x8009A2C0u;
}

u32 tls_native_fn_800918C8(CPUState* cpu) {
    goto label_800918C8;   /* the region is a graph: enter at the row's pc */
label_800918C8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)36);   /* lwz r0,36(r29) */
label_800918CC:;
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800918D0:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r5,8(r1) */
label_800918D4:;
    cpu->gpr[4] = 0xE0000000u;   /* lis r4,-8192 */
label_800918D8:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 48);   /* mulli r0, r0, 48 */
label_800918DC:;
    cpu->gpr[0] = cpu->gpr[5] + cpu->gpr[0];   /* add r0, r5, r0 */
label_800918E0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
label_800918E4:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)48);   /* lwz r5,48(r29) */
label_800918E8:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)44);   /* lwz r6,44(r29) */
label_800918EC:;
    tls_native_guest_call(cpu, 0x800910D4u);   /* in-block call 0x800910D4 */
label_800918F0:;
    goto label_80091A7C;   /* b 0x80091A7C */
label_80091A7C:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)208; for (u32 k = 24u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 24u)); }   /* lmw r24, 208(r1) */
label_80091A80:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)244);   /* lwz r0,244(r1) */
label_80091A84:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80091A88:;
    cpu->gpr[1] = cpu->gpr[1] + 240u;   /* addi r1,r1,240 */
label_80091A8C:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80091950(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r3,8(r1) */
    cpu->gpr[4] = cpu->gpr[1] + 64u;   /* addi r4,r1,64 */
    cpu->lr = 0x8009195Cu;
    return 0x8008CD1Cu;
}

u32 tls_native_fn_8009195C(CPUState* cpu) {
    goto label_8009195C;   /* the region is a graph: enter at the row's pc */
label_80091928:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r0,24(r29) */
label_8009192C:;
    cpu->gpr[3] = cpu->gpr[1] + 64u;   /* addi r3,r1,64 */
label_80091930:;
    cpu->gpr[5] = cpu->gpr[26] + 96u;   /* addi r5,r26,96 */
label_80091934:;
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[30];   /* add r4, r0, r30 */
label_80091938:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r0,4(r4) */
label_8009193C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_80091940:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + cpu->gpr[0]);   /* lwzx r0, r27, r0 */
label_80091944:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 48);   /* mulli r0, r0, 48 */
label_80091948:;
    cpu->gpr[4] = cpu->gpr[28] + cpu->gpr[0];   /* add r4, r28, r0 */
label_8009194C:;
    cpu->lr = 0x80091950u;   /* continuation of the call at 8009194C */
    return 0x8008CD50u;
label_8009195C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r3,8(r1) */
label_80091960:;
    cpu->gpr[30] = cpu->gpr[30] + 8u;   /* addi r30,r30,8 */
label_80091964:;
    cpu->gpr[24] = cpu->gpr[24] + 1u;   /* addi r24,r24,1 */
label_80091968:;
    cpu->gpr[0] = cpu->gpr[3] + 48u;   /* addi r0,r3,48 */
label_8009196C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
label_80091970:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)20);   /* lwz r0,20(r29) */
label_80091974:;
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r24, r0 */
label_80091978:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80091928u;   /* loop yield: hand the head back */
        goto label_80091928;
    }   /* 12, 0, 0x80091928 */
label_8009197C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_800919F8;   /* b 0x800919F8 */
label_800919F8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)28);   /* lwz r6,28(r29) */
label_800919FC:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_80091A00:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80091A1C;   /* 4, 2, 0x80091A1C */
label_80091A04:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)36);   /* lwz r0,36(r29) */
label_80091A08:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80091A0C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80091A1C;   /* 4, 2, 0x80091A1C */
label_80091A10:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)44);   /* lwz r0,44(r29) */
label_80091A14:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80091A18:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80091A7C;   /* 12, 2, 0x80091A7C */
label_80091A1C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r3,8(r1) */
label_80091A20:;
    cpu->gpr[4] = 0xE0000000u;   /* lis r4,-8192 */
label_80091A24:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)32);   /* lwz r5,32(r29) */
label_80091A28:;
    cpu->lr = 0x80091A2Cu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800909B0u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x800909B0u, &tls_cyc);   /* in-block call 0x800909B0 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80091A2Cu))
        return 0x80091A2Cu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80091A2C:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)28);   /* lwz r0,28(r29) */
label_80091A30:;
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_80091A34:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r5,8(r1) */
label_80091A38:;
    cpu->gpr[4] = 0xE0000000u;   /* lis r4,-8192 */
label_80091A3C:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 48);   /* mulli r0, r0, 48 */
label_80091A40:;
    cpu->gpr[0] = cpu->gpr[5] + cpu->gpr[0];   /* add r0, r5, r0 */
label_80091A44:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
label_80091A48:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)40);   /* lwz r5,40(r29) */
label_80091A4C:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)36);   /* lwz r6,36(r29) */
label_80091A50:;
    cpu->lr = 0x80091A54u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x80090C58u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x80090C58u, &tls_cyc);   /* in-block call 0x80090C58 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80091A54u))
        return 0x80091A54u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80091A54:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)36);   /* lwz r0,36(r29) */
label_80091A58:;
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_80091A5C:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r5,8(r1) */
label_80091A60:;
    cpu->gpr[4] = 0xE0000000u;   /* lis r4,-8192 */
label_80091A64:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 48);   /* mulli r0, r0, 48 */
label_80091A68:;
    cpu->gpr[0] = cpu->gpr[5] + cpu->gpr[0];   /* add r0, r5, r0 */
label_80091A6C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
label_80091A70:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)48);   /* lwz r5,48(r29) */
label_80091A74:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)44);   /* lwz r6,44(r29) */
label_80091A78:;
    cpu->lr = 0x80091A7Cu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800910D4u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x800910D4u, &tls_cyc);   /* in-block call 0x800910D4 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80091A7Cu))
        return 0x80091A7Cu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80091A7C:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)208; for (u32 k = 24u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 24u)); }   /* lmw r24, 208(r1) */
label_80091A80:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)244);   /* lwz r0,244(r1) */
label_80091A84:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80091A88:;
    cpu->gpr[1] = cpu->gpr[1] + 240u;   /* addi r1,r1,240 */
label_80091A8C:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80091988(CPUState* cpu) {
    goto label_80091988;   /* the region is a graph: enter at the row's pc */
label_800908FC:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-144; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -144(r1) */
label_80090900:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80090904:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)148, cpu->gpr[0]);   /* stw r0,148(r1) */
label_80090908:;
    cpu->gpr[11] = cpu->gpr[1] + 144u;   /* addi r11,r1,144 */
label_8009090C:;
    cpu->lr = 0x80090910u;   /* continuation of the call at 8009090C */
    return 0x80695EA0u;
label_80091988:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[3];   /* or r6, r3, r3 */
label_8009198C:;
    cpu->gpr[4] = cpu->gpr[24];   /* or r4, r24, r24 */
label_80091990:;
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
label_80091994:;
    cpu->gpr[7] = cpu->gpr[26] + 96u;   /* addi r7,r26,96 */
label_80091998:;
    cpu->gpr[3] = 0xE0000000u;   /* lis r3,-8192 */
label_8009199C:;
    cpu->lr = 0x800919A0u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800908FCu;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_800908FC;   /* INLINED: the callee cannot return, so its code is in this region */
}

u32 tls_native_fn_800919CC(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r3,8(r1) */
    cpu->gpr[4] = cpu->gpr[1] + 16u;   /* addi r4,r1,16 */
    cpu->lr = 0x800919D8u;
    return 0x8008CD1Cu;
}

u32 tls_native_fn_800919D8(CPUState* cpu) {
    goto label_800919D8;   /* the region is a graph: enter at the row's pc */
label_800919AC:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r0,24(r29) */
label_800919B0:;
    cpu->gpr[3] = cpu->gpr[1] + 16u;   /* addi r3,r1,16 */
label_800919B4:;
    cpu->gpr[5] = cpu->gpr[26] + 96u;   /* addi r5,r26,96 */
label_800919B8:;
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[27];   /* add r4, r0, r27 */
label_800919BC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r0,4(r4) */
label_800919C0:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 48);   /* mulli r0, r0, 48 */
label_800919C4:;
    cpu->gpr[4] = cpu->gpr[28] + cpu->gpr[0];   /* add r4, r28, r0 */
label_800919C8:;
    cpu->lr = 0x800919CCu;   /* continuation of the call at 800919C8 */
    return 0x8008CD50u;
label_800919D8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r3,8(r1) */
label_800919DC:;
    cpu->gpr[27] = cpu->gpr[27] + 8u;   /* addi r27,r27,8 */
label_800919E0:;
    cpu->gpr[24] = cpu->gpr[24] + 1u;   /* addi r24,r24,1 */
label_800919E4:;
    cpu->gpr[0] = cpu->gpr[3] + 48u;   /* addi r0,r3,48 */
label_800919E8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
label_800919EC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)20);   /* lwz r0,20(r29) */
label_800919F0:;
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r24, r0 */
label_800919F4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800919ACu;   /* loop yield: hand the head back */
        goto label_800919AC;
    }   /* 12, 0, 0x800919AC */
label_800919F8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)28);   /* lwz r6,28(r29) */
label_800919FC:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_80091A00:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80091A1C;   /* 4, 2, 0x80091A1C */
label_80091A04:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)36);   /* lwz r0,36(r29) */
label_80091A08:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80091A0C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80091A1C;   /* 4, 2, 0x80091A1C */
label_80091A10:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)44);   /* lwz r0,44(r29) */
label_80091A14:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80091A18:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80091A7C;   /* 12, 2, 0x80091A7C */
label_80091A1C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r3,8(r1) */
label_80091A20:;
    cpu->gpr[4] = 0xE0000000u;   /* lis r4,-8192 */
label_80091A24:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)32);   /* lwz r5,32(r29) */
label_80091A28:;
    cpu->lr = 0x80091A2Cu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800909B0u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x800909B0u, &tls_cyc);   /* in-block call 0x800909B0 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80091A2Cu))
        return 0x80091A2Cu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80091A2C:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)28);   /* lwz r0,28(r29) */
label_80091A30:;
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_80091A34:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r5,8(r1) */
label_80091A38:;
    cpu->gpr[4] = 0xE0000000u;   /* lis r4,-8192 */
label_80091A3C:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 48);   /* mulli r0, r0, 48 */
label_80091A40:;
    cpu->gpr[0] = cpu->gpr[5] + cpu->gpr[0];   /* add r0, r5, r0 */
label_80091A44:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
label_80091A48:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)40);   /* lwz r5,40(r29) */
label_80091A4C:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)36);   /* lwz r6,36(r29) */
label_80091A50:;
    cpu->lr = 0x80091A54u;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x80090C58u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x80090C58u, &tls_cyc);   /* in-block call 0x80090C58 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80091A54u))
        return 0x80091A54u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80091A54:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)36);   /* lwz r0,36(r29) */
label_80091A58:;
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_80091A5C:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r5,8(r1) */
label_80091A60:;
    cpu->gpr[4] = 0xE0000000u;   /* lis r4,-8192 */
label_80091A64:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 48);   /* mulli r0, r0, 48 */
label_80091A68:;
    cpu->gpr[0] = cpu->gpr[5] + cpu->gpr[0];   /* add r0, r5, r0 */
label_80091A6C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
label_80091A70:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)48);   /* lwz r5,48(r29) */
label_80091A74:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)44);   /* lwz r6,44(r29) */
label_80091A78:;
    cpu->lr = 0x80091A7Cu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800910D4u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x800910D4u, &tls_cyc);   /* in-block call 0x800910D4 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x80091A7Cu))
        return 0x80091A7Cu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_80091A7C:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)208; for (u32 k = 24u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 24u)); }   /* lmw r24, 208(r1) */
label_80091A80:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)244);   /* lwz r0,244(r1) */
label_80091A84:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80091A88:;
    cpu->gpr[1] = cpu->gpr[1] + 240u;   /* addi r1,r1,240 */
label_80091A8C:;
    return cpu->lr;   /* blr */
}
