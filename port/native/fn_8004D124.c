/* Port of fn_8004D124 (0x8004D124, fn_8004D124.c) - 2 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8004D124  tls_native_fn_8004D124  pc  none  yield:0x8004D15C,yield:0x8004D1B4   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x8004D188  tls_native_fn_8004D188  pc  none  ret:36,yield:0x8004D15C,yield:0x8004D1B4   # piece 1 (returns the caller's lr from r1+36 - 4 columns?)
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

u32 tls_native_fn_8004D124(CPUState* cpu) {
    goto label_8004D124;   /* the region is a graph: enter at the row's pc */
label_8004D124:;
    cpu->downcount -= 14u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
label_8004D128:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8004D12C:;
    cpu->gpr[4] = cpu->gpr[3] + 0x00010000u;   /* addis r4,r3,1 */
label_8004D130:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
label_8004D134:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8004D138:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[31]);   /* stw r31,28(r1) */
label_8004D13C:;
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
label_8004D140:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[30]);   /* stw r30,24(r1) */
label_8004D144:;
    cpu->gpr[30] = 0u;   /* li r30,0 */
label_8004D148:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[29]);   /* stw r29,20(r1) */
label_8004D14C:;
    cpu->gpr[29] = cpu->gpr[31];   /* or r29, r31, r31 */
label_8004D150:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[28]);   /* stw r28,16(r1) */
label_8004D154:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)-28664, cpu->gpr[0]);   /* stw r0,-28664(r4) */
label_8004D158:;
    goto label_8004D190;   /* b 0x8004D190 */
label_8004D15C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)4);   /* lwz r3,4(r29) */
label_8004D160:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r4,8(r3) */
label_8004D164:;
    cpu->gpr[0] = cpu->gpr[4] & 0x00000001u;   /* rlwinm r0,r4,0,31,31 */
label_8004D168:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0001 */
label_8004D16C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8004D188;   /* 4, 2, 0x8004D188 */
label_8004D170:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[4] & 0x00000004u;   /* rlwinm r0,r4,0,29,29 */
label_8004D174:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_8004D178:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8004D188;   /* 4, 2, 0x8004D188 */
label_8004D17C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[31] + 0x00010000u;   /* addis r4,r31,1 */
label_8004D180:;
    cpu->gpr[4] = cpu->gpr[4] + 4294938632u;   /* addi r4,r4,-28664 */
label_8004D184:;
    cpu->lr = 0x8004D188u;   /* continuation of the call at 8004D184 */
    return 0x80058EE4u;
label_8004D188:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[29] + 4u;   /* addi r29,r29,4 */
label_8004D18C:;
    cpu->gpr[30] = cpu->gpr[30] + 1u;   /* addi r30,r30,1 */
label_8004D190:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r0,0(r31) */
label_8004D194:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_8004D198:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8004D15Cu;   /* loop yield: hand the head back */
        goto label_8004D15C;
    }   /* 12, 0, 0x8004D15C */
label_8004D19C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8004D1A0:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)8196, cpu->gpr[0]);   /* stw r0,8196(r31) */
label_8004D1A4:;
    cpu->gpr[29] = cpu->gpr[31];   /* or r29, r31, r31 */
label_8004D1A8:;
    cpu->gpr[28] = 0u;   /* li r28,0 */
label_8004D1AC:;
    cpu->gpr[30] = 4294967295u;   /* li r30,-1 */
label_8004D1B0:;
    goto label_8004D228;   /* b 0x8004D228 */
label_8004D1B4:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)4);   /* lwz r3,4(r29) */
label_8004D1B8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r0,8(r3) */
label_8004D1BC:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000001u;   /* rlwinm r0,r0,0,31,31 */
label_8004D1C0:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0001 */
label_8004D1C4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8004D220;   /* 4, 2, 0x8004D220 */
label_8004D1C8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)8196);   /* lwz r0,8196(r31) */
label_8004D1CC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_8004D1D0:;
    cpu->gpr[0] = cpu->gpr[31] + cpu->gpr[0];   /* add r0, r31, r0 */
label_8004D1D4:;
    { u64 tls_res = (u64)cpu->gpr[0] + (u64)(u32)(s32)8200u;
      cpu->gpr[4] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r4, r0, 8200 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[4]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8004D1D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8004D1E0;   /* 12, 2, 0x8004D1E0 */
label_8004D1DC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r4) */
label_8004D1E0:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[31] + 0x00010000u;   /* addis r4,r31,1 */
label_8004D1E4:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)8196);   /* lwz r5,8196(r31) */
label_8004D1E8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-28664);   /* lwz r0,-28664(r4) */
label_8004D1EC:;
    cpu->gpr[5] = cpu->gpr[5] + 1u;   /* addi r5,r5,1 */
label_8004D1F0:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)8196, cpu->gpr[5]);   /* stw r5,8196(r31) */
label_8004D1F4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8004D1F8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8004D214;   /* 12, 2, 0x8004D214 */
label_8004D1FC:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r12,0(r3) */
label_8004D200:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[12] + (u32)(s32)28);   /* lwz r12,28(r12) */
label_8004D204:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_8004D208:;
    cpu->gpr[4] = cpu->gpr[4] + 4294938632u;   /* addi r4,r4,-28664 */
label_8004D20C:;
    cpu->lr = 0x8004D210u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_8004D214:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)16, cpu->gpr[30]);   /* stw r30,16(r3) */
label_8004D218:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)20, cpu->gpr[30]);   /* stw r30,20(r3) */
label_8004D21C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)24, cpu->gpr[30]);   /* stw r30,24(r3) */
label_8004D220:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[29] + 4u;   /* addi r29,r29,4 */
label_8004D224:;
    cpu->gpr[28] = cpu->gpr[28] + 1u;   /* addi r28,r28,1 */
label_8004D228:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r0,0(r31) */
label_8004D22C:;
    { u32 val_a = (u32)(cpu->gpr[28]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r28, r0 */
label_8004D230:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8004D1B4u;   /* loop yield: hand the head back */
        goto label_8004D1B4;
    }   /* 12, 0, 0x8004D1B4 */
label_8004D234:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_8004D238:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_8004D23C:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_8004D240:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_8004D244:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r28,16(r1) */
label_8004D248:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8004D24C:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_8004D250:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8004D188(CPUState* cpu) {
    goto label_8004D188;   /* the region is a graph: enter at the row's pc */
label_8004D15C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)4);   /* lwz r3,4(r29) */
label_8004D160:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r4,8(r3) */
label_8004D164:;
    cpu->gpr[0] = cpu->gpr[4] & 0x00000001u;   /* rlwinm r0,r4,0,31,31 */
label_8004D168:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0001 */
label_8004D16C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8004D188;   /* 4, 2, 0x8004D188 */
label_8004D170:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[4] & 0x00000004u;   /* rlwinm r0,r4,0,29,29 */
label_8004D174:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_8004D178:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8004D188;   /* 4, 2, 0x8004D188 */
label_8004D17C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[31] + 0x00010000u;   /* addis r4,r31,1 */
label_8004D180:;
    cpu->gpr[4] = cpu->gpr[4] + 4294938632u;   /* addi r4,r4,-28664 */
label_8004D184:;
    cpu->lr = 0x8004D188u;   /* continuation of the call at 8004D184 */
    return 0x80058EE4u;
label_8004D188:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[29] + 4u;   /* addi r29,r29,4 */
label_8004D18C:;
    cpu->gpr[30] = cpu->gpr[30] + 1u;   /* addi r30,r30,1 */
label_8004D190:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r0,0(r31) */
label_8004D194:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_8004D198:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8004D15Cu;   /* loop yield: hand the head back */
        goto label_8004D15C;
    }   /* 12, 0, 0x8004D15C */
label_8004D19C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8004D1A0:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)8196, cpu->gpr[0]);   /* stw r0,8196(r31) */
label_8004D1A4:;
    cpu->gpr[29] = cpu->gpr[31];   /* or r29, r31, r31 */
label_8004D1A8:;
    cpu->gpr[28] = 0u;   /* li r28,0 */
label_8004D1AC:;
    cpu->gpr[30] = 4294967295u;   /* li r30,-1 */
label_8004D1B0:;
    goto label_8004D228;   /* b 0x8004D228 */
label_8004D1B4:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)4);   /* lwz r3,4(r29) */
label_8004D1B8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r0,8(r3) */
label_8004D1BC:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000001u;   /* rlwinm r0,r0,0,31,31 */
label_8004D1C0:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0001 */
label_8004D1C4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8004D220;   /* 4, 2, 0x8004D220 */
label_8004D1C8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)8196);   /* lwz r0,8196(r31) */
label_8004D1CC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_8004D1D0:;
    cpu->gpr[0] = cpu->gpr[31] + cpu->gpr[0];   /* add r0, r31, r0 */
label_8004D1D4:;
    { u64 tls_res = (u64)cpu->gpr[0] + (u64)(u32)(s32)8200u;
      cpu->gpr[4] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r4, r0, 8200 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[4]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8004D1D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8004D1E0;   /* 12, 2, 0x8004D1E0 */
label_8004D1DC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r4) */
label_8004D1E0:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[31] + 0x00010000u;   /* addis r4,r31,1 */
label_8004D1E4:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)8196);   /* lwz r5,8196(r31) */
label_8004D1E8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-28664);   /* lwz r0,-28664(r4) */
label_8004D1EC:;
    cpu->gpr[5] = cpu->gpr[5] + 1u;   /* addi r5,r5,1 */
label_8004D1F0:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)8196, cpu->gpr[5]);   /* stw r5,8196(r31) */
label_8004D1F4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8004D1F8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8004D214;   /* 12, 2, 0x8004D214 */
label_8004D1FC:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r12,0(r3) */
label_8004D200:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[12] + (u32)(s32)28);   /* lwz r12,28(r12) */
label_8004D204:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_8004D208:;
    cpu->gpr[4] = cpu->gpr[4] + 4294938632u;   /* addi r4,r4,-28664 */
label_8004D20C:;
    cpu->lr = 0x8004D210u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_8004D214:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)16, cpu->gpr[30]);   /* stw r30,16(r3) */
label_8004D218:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)20, cpu->gpr[30]);   /* stw r30,20(r3) */
label_8004D21C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)24, cpu->gpr[30]);   /* stw r30,24(r3) */
label_8004D220:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[29] + 4u;   /* addi r29,r29,4 */
label_8004D224:;
    cpu->gpr[28] = cpu->gpr[28] + 1u;   /* addi r28,r28,1 */
label_8004D228:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r0,0(r31) */
label_8004D22C:;
    { u32 val_a = (u32)(cpu->gpr[28]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r28, r0 */
label_8004D230:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8004D1B4u;   /* loop yield: hand the head back */
        goto label_8004D1B4;
    }   /* 12, 0, 0x8004D1B4 */
label_8004D234:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_8004D238:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_8004D23C:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_8004D240:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_8004D244:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r28,16(r1) */
label_8004D248:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8004D24C:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_8004D250:;
    return cpu->lr;   /* blr */
}
