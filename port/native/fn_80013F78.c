/* Port of actor_dispatchMessage (0x80013F78, game_actor.c) - 16 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80013F78  tls_native_fn_80013F78  pc  none  yield:0x80013F78,yield:0x80014080,selfdc   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x80013FF0  tls_native_fn_80013FF0  pc  none  0x80686EA4	0x80013FF4   # piece 1
// PORT-ROW: 0x80013FF4  tls_native_fn_80013FF4  pc  none  yield:0x80013F78,yield:0x80014080,selfdc   # piece 2 (returns cpu->lr)
// PORT-ROW: 0x80014058  tls_native_fn_80014058  pc  none  0x80686EA4	0x8001405C   # piece 3
// PORT-ROW: 0x8001405C  tls_native_fn_8001405C  pc  none  yield:0x80013F78,yield:0x80014080,selfdc   # piece 4 (returns cpu->lr)
// PORT-ROW: 0x8001409C  tls_native_fn_8001409C  pc  none   # piece 5 (returns cpu->lr)
// PORT-ROW: 0x800140C4  tls_native_fn_800140C4  pc  none  0x80686EA4	0x800140C8   # piece 6
// PORT-ROW: 0x800140C8  tls_native_fn_800140C8  pc  none   # piece 7 (returns cpu->lr)
// PORT-ROW: 0x800140E0  tls_native_fn_800140E0  pc  none  0x8067E118	0x800140F4   # piece 8
// PORT-ROW: 0x800140F4  tls_native_fn_800140F4  pc  none   # piece 9 (returns cpu->lr)
// PORT-ROW: 0x80014110  tls_native_fn_80014110  pc  none   # piece 10 (returns cpu->lr)
// PORT-ROW: 0x80014128  tls_native_fn_80014128  pc  none   # piece 11 (returns cpu->lr)
// PORT-ROW: 0x800141C0  tls_native_fn_800141C0  pc  none   # piece 12 (returns cpu->lr)
// PORT-ROW: 0x800141F0  tls_native_fn_800141F0  pc  none  0x8067E118	0x80014200   # piece 13
// PORT-ROW: 0x80014200  tls_native_fn_80014200  pc  none  ret:100   # piece 14 (returns the caller's lr from r1+100 - 4 columns?)
// PORT-ROW: 0x80014238  tls_native_fn_80014238  pc  none  ret:100   # piece 15 (returns the caller's lr from r1+100 - 4 columns?)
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

u32 tls_native_fn_80013F78(CPUState* cpu) {
    goto label_80013F78;   /* the region is a graph: enter at the row's pc */
label_80013F78:;
    cpu->downcount -= 22u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-96; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -96(r1) */
label_80013F7C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80013F80:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)100, cpu->gpr[0]);   /* stw r0,100(r1) */
label_80013F84:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)44; for (u32 k = 19u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 19u), cpu->gpr[k]); }   /* stmw r19, 44(r1) */
label_80013F88:;
    cpu->gpr[20] = cpu->gpr[3];   /* or r20, r3, r3 */
label_80013F8C:;
    cpu->gpr[21] = cpu->gpr[4];   /* or r21, r4, r4 */
label_80013F90:;
    cpu->gpr[22] = cpu->gpr[6];   /* or r22, r6, r6 */
label_80013F94:;
    cpu->gpr[23] = cpu->gpr[7];   /* or r23, r7, r7 */
label_80013F98:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[5]);   /* stw r5,8(r1) */
label_80013F9C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r0,0(r3) */
label_80013FA0:;
    cpu->gpr[31] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm. r31, r0, 1, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[31]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80013FA4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80013FBC;   /* 4, 2, 0x80013FBC */
label_80013FA8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lbz r0,0(r3) */
label_80013FAC:;
    cpu->gpr[29] = cpu->gpr[3] + 1u;   /* addi r29,r3,1 */
label_80013FB0:;
    cpu->gpr[27] = 11u;   /* li r27,11 */
label_80013FB4:;
    cpu->gpr[28] = cpu->gpr[0] & 0x0000007Fu;   /* rlwinm r28,r0,0,25,31 */
label_80013FB8:;
    goto label_80013FC8;   /* b 0x80013FC8 */
label_80013FBC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r29,8(r3) */
label_80013FC0:;
    cpu->gpr[27] = cpu->gpr[0] & 0x7FFFFFFFu;   /* rlwinm r27,r0,0,1,31 */
label_80013FC4:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r28,4(r3) */
label_80013FC8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[28]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r28 */
label_80013FCC:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80013FF4;   /* 4, 1, 0x80013FF4 */
label_80013FD0:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0x80730000u;   /* lis r4,-32653 */
label_80013FD4:;
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_80013FD8:;
    cpu->gpr[4] = cpu->gpr[4] + 4294965540u;   /* addi r4,r4,-1756 */
label_80013FDC:;
    cpu->gpr[3] = cpu->gpr[3] + 4294946600u;   /* addi r3,r3,-20696 */
label_80013FE0:;
    cpu->gpr[4] = cpu->gpr[4] + 165u;   /* addi r4,r4,165 */
label_80013FE4:;
    cpu->gpr[3] = cpu->gpr[3] + 160u;   /* addi r3,r3,160 */
label_80013FE8:;
    { u32 a = (cpu->cr >> (31u - 6u)) & 1u;
      u32 b = (cpu->cr >> (31u - 6u)) & 1u;
      u32 mask = 0x02000000u;
      u32 value = (a ^ b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* crxor 6, 6, 6 */
label_80013FEC:;
    cpu->lr = 0x80013FF0u;   /* continuation of the call at 80013FEC */
    return 0x80680770u;
label_80013FF4:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r0,8(r1) */
label_80013FF8:;
    cpu->gpr[3] = cpu->gpr[28] - cpu->gpr[21];   /* subf r3, r21, r28 */
label_80013FFC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[3]);   /* stw r3,20(r1) */
label_80014000:;
    cpu->gpr[4] = cpu->gpr[1] + 8u;   /* addi r4,r1,8 */
label_80014004:;
    { u32 val_a = (u32)(cpu->gpr[3]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r3, r0 */
label_80014008:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80014010;   /* 4, 0, 0x80014010 */
label_8001400C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[1] + 20u;   /* addi r4,r1,20 */
label_80014010:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0x80000000u;   /* lis r3,-32768 */
label_80014014:;
    cpu->gpr[25] = cpu->gpr[23] - cpu->gpr[22];   /* subf r25, r22, r23 */
label_80014018:;
    cpu->gpr[0] = cpu->gpr[3] + 4294967294u;   /* addi r0,r3,-2 */
label_8001401C:;
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r26,0(r4) */
label_80014020:;
    { u32 val_a = (u32)(cpu->gpr[25]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r25, r0 */
label_80014024:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80014038;   /* 12, 1, 0x80014038 */
label_80014028:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[28] - cpu->gpr[26];   /* subf r30, r26, r28 */
label_8001402C:;
    cpu->gpr[0] = cpu->gpr[0] - cpu->gpr[25];   /* subf r0, r25, r0 */
label_80014030:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_80014034:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8001405C;   /* 4, 1, 0x8001405C */
label_80014038:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0x80730000u;   /* lis r4,-32653 */
label_8001403C:;
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_80014040:;
    cpu->gpr[4] = cpu->gpr[4] + 4294965540u;   /* addi r4,r4,-1756 */
label_80014044:;
    cpu->gpr[3] = cpu->gpr[3] + 4294946600u;   /* addi r3,r3,-20696 */
label_80014048:;
    cpu->gpr[4] = cpu->gpr[4] + 192u;   /* addi r4,r4,192 */
label_8001404C:;
    cpu->gpr[3] = cpu->gpr[3] + 160u;   /* addi r3,r3,160 */
label_80014050:;
    { u32 a = (cpu->cr >> (31u - 6u)) & 1u;
      u32 b = (cpu->cr >> (31u - 6u)) & 1u;
      u32 mask = 0x02000000u;
      u32 value = (a ^ b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* crxor 6, 6, 6 */
label_80014054:;
    cpu->lr = 0x80014058u;   /* continuation of the call at 80014054 */
    return 0x80680770u;
label_8001405C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[25] + cpu->gpr[30];   /* add r30, r25, r30 */
label_80014060:;
    cpu->gpr[0] = cpu->gpr[21] + cpu->gpr[26];   /* add r0, r21, r26 */
label_80014064:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[27]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r27 */
label_80014068:;
    cpu->gpr[24] = cpu->gpr[28] - cpu->gpr[0];   /* subf r24, r0, r28 */
label_8001406C:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_80014150;   /* 12, 0, 0x80014150 */
label_80014070:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[27] + 15u;   /* addi r3,r27,15 */
label_80014074:;
    cpu->gpr[0] = cpu->gpr[30] + 1u;   /* addi r0,r30,1 */
label_80014078:;
    cpu->gpr[27] = cpu->gpr[3] & 0xFFFFFFF0u;   /* rlwinm r27,r3,0,0,27 */
label_8001407C:;
    cpu->downcount -= 2u; goto label_8001408C;   /* b 0x8001408C */
label_80014080:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = tls_rotl32(cpu->gpr[27], 1) & 0xFFFFFFFEu;   /* rlwinm r3, r27, 1, 0, 30 */
label_80014084:;
    cpu->gpr[3] = cpu->gpr[3] + 15u;   /* addi r3,r3,15 */
label_80014088:;
    cpu->gpr[27] = cpu->gpr[3] & 0xFFFFFFF0u;   /* rlwinm r27,r3,0,0,27 */
label_8001408C:;
    { u32 val_a = (u32)(cpu->gpr[27]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r27, r0 */
label_80014090:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80014080u;   /* loop yield: hand the head back */
        goto label_80014080;
    }   /* 12, 0, 0x80014080 */
label_80014094:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
label_80014098:;
    cpu->lr = 0x8001409Cu;   /* continuation of the call at 80014098 */
    return 0x800844D8u;
label_80014150:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r24, 0 */
label_80014154:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80014158:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[3]);   /* stw r3,24(r1) */
label_8001415C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[3]);   /* stw r3,28(r1) */
label_80014160:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->gpr[3]);   /* stw r3,32(r1) */
label_80014164:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x800141D4u;   /* 12, 2, 0x800141D4 */
label_80014168:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[29] + cpu->gpr[21];   /* add r0, r29, r21 */
label_8001416C:;
    cpu->gpr[0] = cpu->gpr[25] + cpu->gpr[0];   /* add r0, r25, r0 */
label_80014170:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[23]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r23 */
label_80014174:;
    if ((cpu->cr & 0x80000000u) == 0u) return 0x800141D4u;   /* 4, 0, 0x800141D4 */
label_80014178:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[29] + cpu->gpr[28];   /* add r0, r29, r28 */
label_8001417C:;
    { u32 val_a = (u32)(cpu->gpr[23]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r23, r0 */
label_80014180:;
    if ((cpu->cr & 0x40000000u) != 0u) return 0x800141D4u;   /* 12, 1, 0x800141D4 */
label_80014184:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80014188:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80014198;   /* 4, 2, 0x80014198 */
label_8001418C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lbz r0,24(r1) */
label_80014190:;
    cpu->gpr[5] = cpu->gpr[0] & 0x0000007Fu;   /* rlwinm r5,r0,0,25,31 */
label_80014194:;
    goto label_8001419C;   /* b 0x8001419C */
label_80014198:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8001419C:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lbz r0,12(r1) */
label_800141A0:;
    cpu->gpr[6] = cpu->gpr[22];   /* or r6, r22, r22 */
label_800141A4:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)16, (u8)cpu->gpr[0]);   /* stb r0,16(r1) */
label_800141A8:;
    cpu->gpr[7] = cpu->gpr[23];   /* or r7, r23, r23 */
label_800141AC:;
    cpu->gpr[3] = cpu->gpr[1] + 24u;   /* addi r3,r1,24 */
label_800141B0:;
    cpu->gpr[8] = cpu->gpr[1] + 16u;   /* addi r8,r1,16 */
label_800141B4:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800141B8:;
    cpu->lr = 0x800141BCu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x80013F78u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x80013F78u, &tls_cyc);   /* in-block call 0x80013F78 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x800141BCu))
        return 0x800141BCu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_800141BC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r0,24(r1) */
}

u32 tls_native_fn_80013FF0(CPUState* cpu) {
    cpu->lr = 0x80013FF4u;
    return 0x80686EA4u;
}

u32 tls_native_fn_80013FF4(CPUState* cpu) {
    goto label_80013FF4;   /* the region is a graph: enter at the row's pc */
label_80013FF4:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r0,8(r1) */
label_80013FF8:;
    cpu->gpr[3] = cpu->gpr[28] - cpu->gpr[21];   /* subf r3, r21, r28 */
label_80013FFC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[3]);   /* stw r3,20(r1) */
label_80014000:;
    cpu->gpr[4] = cpu->gpr[1] + 8u;   /* addi r4,r1,8 */
label_80014004:;
    { u32 val_a = (u32)(cpu->gpr[3]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r3, r0 */
label_80014008:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80014010;   /* 4, 0, 0x80014010 */
label_8001400C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[1] + 20u;   /* addi r4,r1,20 */
label_80014010:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0x80000000u;   /* lis r3,-32768 */
label_80014014:;
    cpu->gpr[25] = cpu->gpr[23] - cpu->gpr[22];   /* subf r25, r22, r23 */
label_80014018:;
    cpu->gpr[0] = cpu->gpr[3] + 4294967294u;   /* addi r0,r3,-2 */
label_8001401C:;
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r26,0(r4) */
label_80014020:;
    { u32 val_a = (u32)(cpu->gpr[25]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r25, r0 */
label_80014024:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80014038;   /* 12, 1, 0x80014038 */
label_80014028:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[28] - cpu->gpr[26];   /* subf r30, r26, r28 */
label_8001402C:;
    cpu->gpr[0] = cpu->gpr[0] - cpu->gpr[25];   /* subf r0, r25, r0 */
label_80014030:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_80014034:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8001405C;   /* 4, 1, 0x8001405C */
label_80014038:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0x80730000u;   /* lis r4,-32653 */
label_8001403C:;
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_80014040:;
    cpu->gpr[4] = cpu->gpr[4] + 4294965540u;   /* addi r4,r4,-1756 */
label_80014044:;
    cpu->gpr[3] = cpu->gpr[3] + 4294946600u;   /* addi r3,r3,-20696 */
label_80014048:;
    cpu->gpr[4] = cpu->gpr[4] + 192u;   /* addi r4,r4,192 */
label_8001404C:;
    cpu->gpr[3] = cpu->gpr[3] + 160u;   /* addi r3,r3,160 */
label_80014050:;
    { u32 a = (cpu->cr >> (31u - 6u)) & 1u;
      u32 b = (cpu->cr >> (31u - 6u)) & 1u;
      u32 mask = 0x02000000u;
      u32 value = (a ^ b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* crxor 6, 6, 6 */
label_80014054:;
    cpu->lr = 0x80014058u;   /* continuation of the call at 80014054 */
    return 0x80680770u;
label_8001405C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[25] + cpu->gpr[30];   /* add r30, r25, r30 */
label_80014060:;
    cpu->gpr[0] = cpu->gpr[21] + cpu->gpr[26];   /* add r0, r21, r26 */
label_80014064:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[27]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r27 */
label_80014068:;
    cpu->gpr[24] = cpu->gpr[28] - cpu->gpr[0];   /* subf r24, r0, r28 */
label_8001406C:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_80014150;   /* 12, 0, 0x80014150 */
label_80014070:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[27] + 15u;   /* addi r3,r27,15 */
label_80014074:;
    cpu->gpr[0] = cpu->gpr[30] + 1u;   /* addi r0,r30,1 */
label_80014078:;
    cpu->gpr[27] = cpu->gpr[3] & 0xFFFFFFF0u;   /* rlwinm r27,r3,0,0,27 */
label_8001407C:;
    cpu->downcount -= 2u; goto label_8001408C;   /* b 0x8001408C */
label_80014080:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = tls_rotl32(cpu->gpr[27], 1) & 0xFFFFFFFEu;   /* rlwinm r3, r27, 1, 0, 30 */
label_80014084:;
    cpu->gpr[3] = cpu->gpr[3] + 15u;   /* addi r3,r3,15 */
label_80014088:;
    cpu->gpr[27] = cpu->gpr[3] & 0xFFFFFFF0u;   /* rlwinm r27,r3,0,0,27 */
label_8001408C:;
    { u32 val_a = (u32)(cpu->gpr[27]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r27, r0 */
label_80014090:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80014080u;   /* loop yield: hand the head back */
        goto label_80014080;
    }   /* 12, 0, 0x80014080 */
label_80014094:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
label_80014098:;
    cpu->lr = 0x8001409Cu;   /* continuation of the call at 80014098 */
    return 0x800844D8u;
label_80014150:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r24, 0 */
label_80014154:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80014158:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[3]);   /* stw r3,24(r1) */
label_8001415C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[3]);   /* stw r3,28(r1) */
label_80014160:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->gpr[3]);   /* stw r3,32(r1) */
label_80014164:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x800141D4u;   /* 12, 2, 0x800141D4 */
label_80014168:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[29] + cpu->gpr[21];   /* add r0, r29, r21 */
label_8001416C:;
    cpu->gpr[0] = cpu->gpr[25] + cpu->gpr[0];   /* add r0, r25, r0 */
label_80014170:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[23]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r23 */
label_80014174:;
    if ((cpu->cr & 0x80000000u) == 0u) return 0x800141D4u;   /* 4, 0, 0x800141D4 */
label_80014178:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[29] + cpu->gpr[28];   /* add r0, r29, r28 */
label_8001417C:;
    { u32 val_a = (u32)(cpu->gpr[23]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r23, r0 */
label_80014180:;
    if ((cpu->cr & 0x40000000u) != 0u) return 0x800141D4u;   /* 12, 1, 0x800141D4 */
label_80014184:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80014188:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80014198;   /* 4, 2, 0x80014198 */
label_8001418C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lbz r0,24(r1) */
label_80014190:;
    cpu->gpr[5] = cpu->gpr[0] & 0x0000007Fu;   /* rlwinm r5,r0,0,25,31 */
label_80014194:;
    goto label_8001419C;   /* b 0x8001419C */
label_80014198:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8001419C:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lbz r0,12(r1) */
label_800141A0:;
    cpu->gpr[6] = cpu->gpr[22];   /* or r6, r22, r22 */
label_800141A4:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)16, (u8)cpu->gpr[0]);   /* stb r0,16(r1) */
label_800141A8:;
    cpu->gpr[7] = cpu->gpr[23];   /* or r7, r23, r23 */
label_800141AC:;
    cpu->gpr[3] = cpu->gpr[1] + 24u;   /* addi r3,r1,24 */
label_800141B0:;
    cpu->gpr[8] = cpu->gpr[1] + 16u;   /* addi r8,r1,16 */
label_800141B4:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800141B8:;
    cpu->lr = 0x800141BCu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x80013F78u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x80013F78u, &tls_cyc);   /* in-block call 0x80013F78 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x800141BCu))
        return 0x800141BCu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_800141BC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r0,24(r1) */
}

u32 tls_native_fn_80014058(CPUState* cpu) {
    cpu->lr = 0x8001405Cu;
    return 0x80686EA4u;
}

u32 tls_native_fn_8001405C(CPUState* cpu) {
    goto label_8001405C;   /* the region is a graph: enter at the row's pc */
label_8001405C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[25] + cpu->gpr[30];   /* add r30, r25, r30 */
label_80014060:;
    cpu->gpr[0] = cpu->gpr[21] + cpu->gpr[26];   /* add r0, r21, r26 */
label_80014064:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[27]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r27 */
label_80014068:;
    cpu->gpr[24] = cpu->gpr[28] - cpu->gpr[0];   /* subf r24, r0, r28 */
label_8001406C:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_80014150;   /* 12, 0, 0x80014150 */
label_80014070:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[27] + 15u;   /* addi r3,r27,15 */
label_80014074:;
    cpu->gpr[0] = cpu->gpr[30] + 1u;   /* addi r0,r30,1 */
label_80014078:;
    cpu->gpr[27] = cpu->gpr[3] & 0xFFFFFFF0u;   /* rlwinm r27,r3,0,0,27 */
label_8001407C:;
    cpu->downcount -= 2u; goto label_8001408C;   /* b 0x8001408C */
label_80014080:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = tls_rotl32(cpu->gpr[27], 1) & 0xFFFFFFFEu;   /* rlwinm r3, r27, 1, 0, 30 */
label_80014084:;
    cpu->gpr[3] = cpu->gpr[3] + 15u;   /* addi r3,r3,15 */
label_80014088:;
    cpu->gpr[27] = cpu->gpr[3] & 0xFFFFFFF0u;   /* rlwinm r27,r3,0,0,27 */
label_8001408C:;
    { u32 val_a = (u32)(cpu->gpr[27]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r27, r0 */
label_80014090:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80014080u;   /* loop yield: hand the head back */
        goto label_80014080;
    }   /* 12, 0, 0x80014080 */
label_80014094:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
label_80014098:;
    cpu->lr = 0x8001409Cu;   /* continuation of the call at 80014098 */
    return 0x800844D8u;
label_80014150:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r24, 0 */
label_80014154:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80014158:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[3]);   /* stw r3,24(r1) */
label_8001415C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[3]);   /* stw r3,28(r1) */
label_80014160:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->gpr[3]);   /* stw r3,32(r1) */
label_80014164:;
    if ((cpu->cr & 0x20000000u) != 0u) return 0x800141D4u;   /* 12, 2, 0x800141D4 */
label_80014168:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[29] + cpu->gpr[21];   /* add r0, r29, r21 */
label_8001416C:;
    cpu->gpr[0] = cpu->gpr[25] + cpu->gpr[0];   /* add r0, r25, r0 */
label_80014170:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[23]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r23 */
label_80014174:;
    if ((cpu->cr & 0x80000000u) == 0u) return 0x800141D4u;   /* 4, 0, 0x800141D4 */
label_80014178:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[29] + cpu->gpr[28];   /* add r0, r29, r28 */
label_8001417C:;
    { u32 val_a = (u32)(cpu->gpr[23]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r23, r0 */
label_80014180:;
    if ((cpu->cr & 0x40000000u) != 0u) return 0x800141D4u;   /* 12, 1, 0x800141D4 */
label_80014184:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80014188:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80014198;   /* 4, 2, 0x80014198 */
label_8001418C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lbz r0,24(r1) */
label_80014190:;
    cpu->gpr[5] = cpu->gpr[0] & 0x0000007Fu;   /* rlwinm r5,r0,0,25,31 */
label_80014194:;
    goto label_8001419C;   /* b 0x8001419C */
label_80014198:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_8001419C:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lbz r0,12(r1) */
label_800141A0:;
    cpu->gpr[6] = cpu->gpr[22];   /* or r6, r22, r22 */
label_800141A4:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)16, (u8)cpu->gpr[0]);   /* stb r0,16(r1) */
label_800141A8:;
    cpu->gpr[7] = cpu->gpr[23];   /* or r7, r23, r23 */
label_800141AC:;
    cpu->gpr[3] = cpu->gpr[1] + 24u;   /* addi r3,r1,24 */
label_800141B0:;
    cpu->gpr[8] = cpu->gpr[1] + 16u;   /* addi r8,r1,16 */
label_800141B4:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800141B8:;
    cpu->lr = 0x800141BCu;   /* the chunk's bl sets lr before it can suspend */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x80013F78u;   /* the chunk suspends AT the in-chunk call (the callee is BEHIND the site) */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x80013F78u, &tls_cyc);   /* in-block call 0x80013F78 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x800141BCu))
        return 0x800141BCu;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_800141BC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r0,24(r1) */
}

u32 tls_native_fn_8001409C(CPUState* cpu) {
    goto label_8001409C;   /* the region is a graph: enter at the row's pc */
label_8001409C:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800140A0:;
    cpu->gpr[28] = cpu->gpr[3];   /* or r28, r3, r3 */
label_800140A4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800140C8;   /* 4, 2, 0x800140C8 */
label_800140A8:;
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_800140AC:;
    cpu->gpr[4] = 0x80770000u;   /* lis r4,-32649 */
label_800140B0:;
    cpu->gpr[3] = cpu->gpr[3] + 4294946600u;   /* addi r3,r3,-20696 */
label_800140B4:;
    cpu->gpr[3] = cpu->gpr[3] + 160u;   /* addi r3,r3,160 */
label_800140B8:;
    cpu->gpr[4] = cpu->gpr[4] + 23232u;   /* addi r4,r4,23232 */
label_800140BC:;
    { u32 a = (cpu->cr >> (31u - 6u)) & 1u;
      u32 b = (cpu->cr >> (31u - 6u)) & 1u;
      u32 mask = 0x02000000u;
      u32 value = (a ^ b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* crxor 6, 6, 6 */
label_800140C0:;
    cpu->lr = 0x800140C4u;   /* continuation of the call at 800140C0 */
    return 0x80680770u;
label_800140C8:;
    { s32 val_a = (s32)(cpu->gpr[21]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r21, 0 */
label_800140CC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800140E0;   /* 12, 2, 0x800140E0 */
label_800140D0:;
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
label_800140D4:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_800140D8:;
    cpu->gpr[5] = cpu->gpr[21];   /* or r5, r21, r21 */
label_800140DC:;
    cpu->lr = 0x800140E0u;   /* continuation of the call at 800140DC */
    return 0x800062F8u;
label_800140E0:;
    cpu->gpr[19] = cpu->gpr[28] + cpu->gpr[21];   /* add r19, r28, r21 */
label_800140E4:;
    cpu->gpr[4] = cpu->gpr[22];   /* or r4, r22, r22 */
label_800140E8:;
    cpu->gpr[3] = cpu->gpr[19];   /* or r3, r19, r19 */
label_800140EC:;
    cpu->gpr[5] = cpu->gpr[23] - cpu->gpr[22];   /* subf r5, r22, r23 */
label_800140F0:;
    cpu->lr = 0x800140F4u;   /* continuation of the call at 800140F0 */
    return 0x8067E118u;
}

u32 tls_native_fn_800140C4(CPUState* cpu) {
    cpu->lr = 0x800140C8u;
    return 0x80686EA4u;
}

u32 tls_native_fn_800140C8(CPUState* cpu) {
    goto label_800140C8;   /* the region is a graph: enter at the row's pc */
label_800140C8:;
    { s32 val_a = (s32)(cpu->gpr[21]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r21, 0 */
label_800140CC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800140E0;   /* 12, 2, 0x800140E0 */
label_800140D0:;
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
label_800140D4:;
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
label_800140D8:;
    cpu->gpr[5] = cpu->gpr[21];   /* or r5, r21, r21 */
label_800140DC:;
    cpu->lr = 0x800140E0u;   /* continuation of the call at 800140DC */
    return 0x800062F8u;
label_800140E0:;
    cpu->gpr[19] = cpu->gpr[28] + cpu->gpr[21];   /* add r19, r28, r21 */
label_800140E4:;
    cpu->gpr[4] = cpu->gpr[22];   /* or r4, r22, r22 */
label_800140E8:;
    cpu->gpr[3] = cpu->gpr[19];   /* or r3, r19, r19 */
label_800140EC:;
    cpu->gpr[5] = cpu->gpr[23] - cpu->gpr[22];   /* subf r5, r22, r23 */
label_800140F0:;
    cpu->lr = 0x800140F4u;   /* continuation of the call at 800140F0 */
    return 0x8067E118u;
}

u32 tls_native_fn_800140E0(CPUState* cpu) {
    cpu->gpr[19] = cpu->gpr[28] + cpu->gpr[21];   /* add r19, r28, r21 */
    cpu->gpr[4] = cpu->gpr[22];   /* or r4, r22, r22 */
    cpu->gpr[3] = cpu->gpr[19];   /* or r3, r19, r19 */
    cpu->gpr[5] = cpu->gpr[23] - cpu->gpr[22];   /* subf r5, r22, r23 */
    cpu->lr = 0x800140F4u;
    return 0x8067E118u;
}

u32 tls_native_fn_800140F4(CPUState* cpu) {
    goto label_800140F4;   /* the region is a graph: enter at the row's pc */
label_800140F4:;
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r24, 0 */
label_800140F8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80014110;   /* 12, 2, 0x80014110 */
label_800140FC:;
    cpu->gpr[0] = cpu->gpr[29] + cpu->gpr[21];   /* add r0, r29, r21 */
label_80014100:;
    cpu->gpr[5] = cpu->gpr[24];   /* or r5, r24, r24 */
label_80014104:;
    cpu->gpr[3] = cpu->gpr[19] + cpu->gpr[25];   /* add r3, r19, r25 */
label_80014108:;
    cpu->gpr[4] = cpu->gpr[26] + cpu->gpr[0];   /* add r4, r26, r0 */
label_8001410C:;
    cpu->lr = 0x80014110u;   /* continuation of the call at 8001410C */
    return 0x800062F8u;
label_80014110:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[13] + (u32)(s32)-32760);   /* lbz r0,-32760(r13) */
label_80014114:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 0 */
label_80014118:;
    mem_write8(cpu, cpu->gpr[28] + cpu->gpr[30], (u8)cpu->gpr[0]);   /* stbx r0, r28, r30 */
label_8001411C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8001412C;   /* 12, 2, 0x8001412C */
label_80014120:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_80014124:;
    cpu->lr = 0x80014128u;   /* continuation of the call at 80014124 */
    return 0x80084684u;
label_8001412C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[20] + (u32)(s32)0);   /* lwz r0,0(r20) */
label_80014130:;
    cpu->gpr[0] = cpu->gpr[0] | 0x80000000u;   /* oris r0, r0, 0x8000 */
label_80014134:;
    mem_write32(cpu, cpu->gpr[20] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r20) */
label_80014138:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[20] + (u32)(s32)0);   /* lwz r0,0(r20) */
label_8001413C:;
    { u32 rot = tls_rotl32(cpu->gpr[27], 0u);
      cpu->gpr[0] = (cpu->gpr[0] & 0x80000000u) | (rot & 0x7FFFFFFFu); }   /* rlwimi r0, r27, 0, 1, 31 */
label_80014140:;
    mem_write32(cpu, cpu->gpr[20] + (u32)(s32)8, cpu->gpr[28]);   /* stw r28,8(r20) */
label_80014144:;
    mem_write32(cpu, cpu->gpr[20] + (u32)(s32)4, cpu->gpr[30]);   /* stw r30,4(r20) */
label_80014148:;
    mem_write32(cpu, cpu->gpr[20] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r20) */
label_8001414C:;
    return 0x80014238u;   /* b 0x80014238 */
}

u32 tls_native_fn_80014110(CPUState* cpu) {
    goto label_80014110;   /* the region is a graph: enter at the row's pc */
label_80014110:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[13] + (u32)(s32)-32760);   /* lbz r0,-32760(r13) */
label_80014114:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 0 */
label_80014118:;
    mem_write8(cpu, cpu->gpr[28] + cpu->gpr[30], (u8)cpu->gpr[0]);   /* stbx r0, r28, r30 */
label_8001411C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8001412C;   /* 12, 2, 0x8001412C */
label_80014120:;
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_80014124:;
    cpu->lr = 0x80014128u;   /* continuation of the call at 80014124 */
    return 0x80084684u;
label_8001412C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[20] + (u32)(s32)0);   /* lwz r0,0(r20) */
label_80014130:;
    cpu->gpr[0] = cpu->gpr[0] | 0x80000000u;   /* oris r0, r0, 0x8000 */
label_80014134:;
    mem_write32(cpu, cpu->gpr[20] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r20) */
label_80014138:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[20] + (u32)(s32)0);   /* lwz r0,0(r20) */
label_8001413C:;
    { u32 rot = tls_rotl32(cpu->gpr[27], 0u);
      cpu->gpr[0] = (cpu->gpr[0] & 0x80000000u) | (rot & 0x7FFFFFFFu); }   /* rlwimi r0, r27, 0, 1, 31 */
label_80014140:;
    mem_write32(cpu, cpu->gpr[20] + (u32)(s32)8, cpu->gpr[28]);   /* stw r28,8(r20) */
label_80014144:;
    mem_write32(cpu, cpu->gpr[20] + (u32)(s32)4, cpu->gpr[30]);   /* stw r30,4(r20) */
label_80014148:;
    mem_write32(cpu, cpu->gpr[20] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r20) */
label_8001414C:;
    return 0x80014238u;   /* b 0x80014238 */
}

u32 tls_native_fn_80014128(CPUState* cpu) {
    goto label_80014128;   /* the region is a graph: enter at the row's pc */
label_80014128:;
    goto label_80014138;   /* b 0x80014138 */
label_80014138:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[20] + (u32)(s32)0);   /* lwz r0,0(r20) */
label_8001413C:;
    { u32 rot = tls_rotl32(cpu->gpr[27], 0u);
      cpu->gpr[0] = (cpu->gpr[0] & 0x80000000u) | (rot & 0x7FFFFFFFu); }   /* rlwimi r0, r27, 0, 1, 31 */
label_80014140:;
    mem_write32(cpu, cpu->gpr[20] + (u32)(s32)8, cpu->gpr[28]);   /* stw r28,8(r20) */
label_80014144:;
    mem_write32(cpu, cpu->gpr[20] + (u32)(s32)4, cpu->gpr[30]);   /* stw r30,4(r20) */
label_80014148:;
    mem_write32(cpu, cpu->gpr[20] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r20) */
label_8001414C:;
    return 0x80014238u;   /* b 0x80014238 */
}

u32 tls_native_fn_800141C0(CPUState* cpu) {
    goto label_800141C0;   /* the region is a graph: enter at the row's pc */
label_800141C0:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm. r0, r0, 1, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800141C4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800141D0;   /* 12, 2, 0x800141D0 */
label_800141C8:;
    cpu->gpr[22] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)32);   /* lwz r22,32(r1) */
label_800141CC:;
    goto label_800141D4;   /* b 0x800141D4 */
label_800141D0:;
    cpu->gpr[22] = cpu->gpr[1] + 25u;   /* addi r22,r1,25 */
label_800141D4:;
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r24, 0 */
label_800141D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800141F0;   /* 12, 2, 0x800141F0 */
label_800141DC:;
    cpu->gpr[0] = cpu->gpr[29] + cpu->gpr[21];   /* add r0, r29, r21 */
label_800141E0:;
    cpu->gpr[5] = cpu->gpr[24];   /* or r5, r24, r24 */
label_800141E4:;
    cpu->gpr[3] = cpu->gpr[0] + cpu->gpr[25];   /* add r3, r0, r25 */
label_800141E8:;
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[26];   /* add r4, r0, r26 */
label_800141EC:;
    cpu->lr = 0x800141F0u;   /* continuation of the call at 800141EC */
    return 0x8067E118u;
label_800141F0:;
    cpu->gpr[4] = cpu->gpr[22];   /* or r4, r22, r22 */
label_800141F4:;
    cpu->gpr[5] = cpu->gpr[25];   /* or r5, r25, r25 */
label_800141F8:;
    cpu->gpr[3] = cpu->gpr[29] + cpu->gpr[21];   /* add r3, r29, r21 */
label_800141FC:;
    cpu->lr = 0x80014200u;   /* continuation of the call at 800141FC */
    return 0x8067E118u;
}

u32 tls_native_fn_800141F0(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[22];   /* or r4, r22, r22 */
    cpu->gpr[5] = cpu->gpr[25];   /* or r5, r25, r25 */
    cpu->gpr[3] = cpu->gpr[29] + cpu->gpr[21];   /* add r3, r29, r21 */
    cpu->lr = 0x80014200u;
    return 0x8067E118u;
}

u32 tls_native_fn_80014200(CPUState* cpu) {
    goto label_80014200;   /* the region is a graph: enter at the row's pc */
label_80014200:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[13] + (u32)(s32)-32759);   /* lbz r0,-32759(r13) */
label_80014204:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 0 */
label_80014208:;
    mem_write8(cpu, cpu->gpr[29] + cpu->gpr[30], (u8)cpu->gpr[0]);   /* stbx r0, r29, r30 */
label_8001420C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80014220;   /* 4, 2, 0x80014220 */
label_80014210:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[20] + (u32)(s32)0);   /* lbz r0,0(r20) */
label_80014214:;
    { u32 rot = tls_rotl32(cpu->gpr[30], 0u);
      cpu->gpr[0] = (cpu->gpr[0] & 0xFFFFFF80u) | (rot & 0x0000007Fu); }   /* rlwimi r0, r30, 0, 25, 31 */
label_80014218:;
    mem_write8(cpu, cpu->gpr[20] + (u32)(s32)0, (u8)cpu->gpr[0]);   /* stb r0,0(r20) */
label_8001421C:;
    goto label_80014224;   /* b 0x80014224 */
label_80014220:;
    mem_write32(cpu, cpu->gpr[20] + (u32)(s32)4, cpu->gpr[30]);   /* stw r30,4(r20) */
label_80014224:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r0,24(r1) */
label_80014228:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm. r0, r0, 1, 31, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8001422C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80014238;   /* 12, 2, 0x80014238 */
label_80014230:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)32);   /* lwz r3,32(r1) */
label_80014234:;
    cpu->lr = 0x80014238u;   /* continuation of the call at 80014234 */
    return 0x80084684u;
label_80014238:;
    cpu->gpr[3] = cpu->gpr[20];   /* or r3, r20, r20 */
label_8001423C:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)44; for (u32 k = 19u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 19u)); }   /* lmw r19, 44(r1) */
label_80014240:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)100);   /* lwz r0,100(r1) */
label_80014244:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80014248:;
    cpu->gpr[1] = cpu->gpr[1] + 96u;   /* addi r1,r1,96 */
label_8001424C:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80014238(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[20];   /* or r3, r20, r20 */
    { u32 ea = cpu->gpr[1] + (u32)(s32)44; for (u32 k = 19u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 19u)); }   /* lmw r19, 44(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)100);   /* lwz r0,100(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 96u;   /* addi r1,r1,96 */
    return cpu->lr;   /* blr */
}
