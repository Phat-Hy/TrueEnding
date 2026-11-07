/* Port of fn_800BF0EC (0x800BF0EC, game_motion.c) - 3 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800BF0EC  tls_native_fn_800BF0EC  pc  none  0x80695EA8	0x800BF100   # piece 0
// PORT-ROW: 0x800BF100  tls_native_fn_800BF100  pc  none  yield:0x800BF114,yield:0x800BF140,yield:0x800BF154,yield:0x800BF270,yield:0x800BF2A8,yield:0x800BF308,yield:0x800BF30C,yield:0x800BF344,yield:0x800BF3F4,yield:0x800BF458,yield:0x800BF45C,yield:0x800BF494   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x800BF548  tls_native_fn_800BF548  pc  none  ret:36   # piece 2 (returns the caller's lr from r1+36 - 4 columns?)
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

u32 tls_native_fn_800BF0EC(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 32u;   /* addi r11,r1,32 */
    cpu->lr = 0x800BF100u;
    return 0x80695EA8u;
}

u32 tls_native_fn_800BF100(CPUState* cpu) {
    goto label_800BF100;   /* the region is a graph: enter at the row's pc */
label_800BF100:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 0x66660000u;   /* lis r6,26214 */
label_800BF104:;
    cpu->gpr[26] = cpu->gpr[3];   /* or r26, r3, r3 */
label_800BF108:;
    cpu->gpr[27] = cpu->gpr[4];   /* or r27, r4, r4 */
label_800BF10C:;
    cpu->gpr[28] = cpu->gpr[5];   /* or r28, r5, r5 */
label_800BF110:;
    cpu->gpr[31] = cpu->gpr[6] + 26215u;   /* addi r31,r6,26215 */
label_800BF114:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[27] - cpu->gpr[26];   /* subf r0, r26, r27 */
label_800BF118:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[0] = (u32)((s32)value >> 2u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 2)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r0, 2 */
label_800BF11C:;
    { u32 a = cpu->gpr[0];
      u64 wide = (u64)a + ((cpu->xer >> 29) & 1u);
      u32 res = (u32)wide;
      cpu->gpr[7] = res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* addze r7, r0 */
label_800BF120:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 1 */
label_800BF124:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800BF540;   /* 4, 1, 0x800BF540 */
label_800BF128:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(20u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 20 */
label_800BF12C:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800BF1C4;   /* 12, 1, 0x800BF1C4 */
label_800BF130:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[26]); u32 val_b = (u32)(cpu->gpr[27]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r26, r27 */
label_800BF134:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800BF540;   /* 12, 2, 0x800BF540 */
label_800BF138:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[27] + 4294967292u;   /* addi r0,r27,-4 */
label_800BF13C:;
    goto label_800BF1B8;   /* b 0x800BF1B8 */
label_800BF140:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[26]); u32 val_b = (u32)(cpu->gpr[27]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r26, r27 */
label_800BF144:;
    cpu->gpr[5] = cpu->gpr[26];   /* or r5, r26, r26 */
label_800BF148:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800BF19C;   /* 12, 2, 0x800BF19C */
label_800BF14C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[26] + 4u;   /* addi r7,r26,4 */
label_800BF150:;
    goto label_800BF194;   /* b 0x800BF194 */
label_800BF154:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r6,0(r5) */
label_800BF158:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800BF15C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)0);   /* lwz r4,0(r7) */
label_800BF160:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)4);   /* lfs f0,4(r6) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800BF164:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lfs f1,4(r4) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800BF168:;
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_800BF16C:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800BF180;   /* 12, 1, 0x800BF180 */
label_800BF170:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], false);   /* fcmpu cr0, f1, f0 */
label_800BF174:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800BF184;   /* 4, 2, 0x800BF184 */
label_800BF178:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r6 */
label_800BF17C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800BF184;   /* 4, 0, 0x800BF184 */
label_800BF180:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800BF184:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800BF188:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800BF190;   /* 12, 2, 0x800BF190 */
label_800BF18C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[7];   /* or r5, r7, r7 */
label_800BF190:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[7] + 4u;   /* addi r7,r7,4 */
label_800BF194:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[7]); u32 val_b = (u32)(cpu->gpr[27]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r7, r27 */
label_800BF198:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800BF154u;   /* loop yield: hand the head back */
        goto label_800BF154;
    }   /* 4, 2, 0x800BF154 */
label_800BF19C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[5]); u32 val_b = (u32)(cpu->gpr[26]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r5, r26 */
label_800BF1A0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800BF1B4;   /* 12, 2, 0x800BF1B4 */
label_800BF1A4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r4,0(r5) */
label_800BF1A8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)0);   /* lwz r3,0(r26) */
label_800BF1AC:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r5) */
label_800BF1B0:;
    mem_write32(cpu, cpu->gpr[26] + (u32)(s32)0, cpu->gpr[4]);   /* stw r4,0(r26) */
label_800BF1B4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[26] = cpu->gpr[26] + 4u;   /* addi r26,r26,4 */
label_800BF1B8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[26]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r26, r0 */
label_800BF1BC:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800BF140u;   /* loop yield: hand the head back */
        goto label_800BF140;
    }   /* 4, 2, 0x800BF140 */
label_800BF1C0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_800BF540;   /* b 0x800BF540 */
label_800BF1C4:;
    cpu->downcount -= 21u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-32192);   /* lwz r4,-32192(r13) */
label_800BF1C8:;
    { u32 value = cpu->gpr[7];
      cpu->gpr[0] = (u32)((s32)value >> 2u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 2)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r7, 2 */
label_800BF1CC:;
    { u32 a = cpu->gpr[0];
      u64 wide = (u64)a + ((cpu->xer >> 29) & 1u);
      u32 res = (u32)wide;
      cpu->gpr[5] = res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* addze r5, r0 */
label_800BF1D0:;
    cpu->gpr[0] = (u32)(((s64)(s32)cpu->gpr[31] * (s64)(s32)cpu->gpr[4]) >> 32);   /* mulhw r0, r31, r4 */
label_800BF1D4:;
    cpu->gpr[6] = cpu->gpr[4] + 1u;   /* addi r6,r4,1 */
label_800BF1D8:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(5u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 5 */
label_800BF1DC:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[0] = (u32)((s32)value >> 1u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 1)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r0, 1 */
label_800BF1E0:;
    cpu->gpr[3] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r3, r0, 1, 31, 31 */
label_800BF1E4:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[3];   /* add r0, r0, r3 */
label_800BF1E8:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 5);   /* mulli r0, r0, 5 */
label_800BF1EC:;
    cpu->gpr[0] = cpu->gpr[4] - cpu->gpr[0];   /* subf r0, r0, r4 */
label_800BF1F0:;
    cpu->gpr[0] = cpu->gpr[5] + cpu->gpr[0];   /* add r0, r5, r0 */
label_800BF1F4:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_800BF1F8:;
    cpu->gpr[3] = cpu->gpr[26] + cpu->gpr[0];   /* add r3, r26, r0 */
label_800BF1FC:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_800BF204;   /* 12, 0, 0x800BF204 */
label_800BF200:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 4294967292u;   /* li r6,-4 */
label_800BF204:;
    cpu->downcount -= 23u;   /* the chunk pays this on entry */
    cpu->gpr[4] = (u32)(((s64)(s32)cpu->gpr[31] * (s64)(s32)cpu->gpr[6]) >> 32);   /* mulhw r4, r31, r6 */
label_800BF208:;
    cpu->gpr[0] = cpu->gpr[6] + 1u;   /* addi r0,r6,1 */
label_800BF20C:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[7], 2) & 0xFFFFFFFCu;   /* rlwinm r5, r7, 2, 0, 29 */
label_800BF210:;
    mem_write32(cpu, cpu->gpr[13] + (u32)(s32)-32192, cpu->gpr[0]);   /* stw r0,-32192(r13) */
label_800BF214:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(5u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 5 */
label_800BF218:;
    cpu->gpr[0] = cpu->gpr[5] - cpu->gpr[7];   /* subf r0, r7, r5 */
label_800BF21C:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[0] = (u32)((s32)value >> 2u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 2)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r0, 2 */
label_800BF220:;
    { u32 a = cpu->gpr[0];
      u64 wide = (u64)a + ((cpu->xer >> 29) & 1u);
      u32 res = (u32)wide;
      cpu->gpr[5] = res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* addze r5, r0 */
label_800BF224:;
    { u32 value = cpu->gpr[4];
      cpu->gpr[0] = (u32)((s32)value >> 1u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 1)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r4, 1 */
label_800BF228:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r4, r0, 1, 31, 31 */
label_800BF22C:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[4];   /* add r0, r0, r4 */
label_800BF230:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 5);   /* mulli r0, r0, 5 */
label_800BF234:;
    cpu->gpr[0] = cpu->gpr[6] - cpu->gpr[0];   /* subf r0, r0, r6 */
label_800BF238:;
    cpu->gpr[0] = cpu->gpr[5] + cpu->gpr[0];   /* add r0, r5, r0 */
label_800BF23C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_800BF240:;
    cpu->gpr[4] = cpu->gpr[26] + cpu->gpr[0];   /* add r4, r26, r0 */
label_800BF244:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_800BF250;   /* 12, 0, 0x800BF250 */
label_800BF248:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 4294967292u;   /* li r6,-4 */
label_800BF24C:;
    mem_write32(cpu, cpu->gpr[13] + (u32)(s32)-32192, cpu->gpr[6]);   /* stw r6,-32192(r13) */
label_800BF250:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[27] + 4294967292u;   /* addi r29,r27,-4 */
label_800BF254:;
    cpu->gpr[6] = cpu->gpr[28];   /* or r6, r28, r28 */
label_800BF258:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_800BF25C:;
    cpu->lr = 0x800BF260u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x800BF9C4u, &tls_cyc);   /* in-block call 0x800BF9C4 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED: hand it over */ }
    if (tls_native_call_continuation(cpu, 0x800BF260u))
        return 0x800BF260u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_800BF260:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r4,0(r29) */
label_800BF264:;
    cpu->gpr[30] = cpu->gpr[26];   /* or r30, r26, r26 */
label_800BF268:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_800BF26C:;
    goto label_800BF274;   /* b 0x800BF274 */
label_800BF270:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_800BF274:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_800BF278:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800BF27C:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lfs f0,4(r4) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800BF280:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lfs f1,4(r3) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800BF284:;
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_800BF288:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800BF29C;   /* 12, 1, 0x800BF29C */
label_800BF28C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], false);   /* fcmpu cr0, f1, f0 */
label_800BF290:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800BF2A0;   /* 4, 2, 0x800BF2A0 */
label_800BF294:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[3]); u32 val_b = (u32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r3, r4 */
label_800BF298:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800BF2A0;   /* 4, 0, 0x800BF2A0 */
label_800BF29C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800BF2A0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800BF2A4:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800BF270u;   /* loop yield: hand the head back */
        goto label_800BF270;
    }   /* 4, 2, 0x800BF270 */
label_800BF2A8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[5] + 4294967292u;   /* addi r5,r5,-4 */
label_800BF2AC:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r5 */
label_800BF2B0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800BF2E8;   /* 12, 2, 0x800BF2E8 */
label_800BF2B4:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r3,0(r5) */
label_800BF2B8:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800BF2BC:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lfs f0,4(r4) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800BF2C0:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lfs f1,4(r3) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800BF2C4:;
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_800BF2C8:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800BF2DC;   /* 12, 1, 0x800BF2DC */
label_800BF2CC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], false);   /* fcmpu cr0, f1, f0 */
label_800BF2D0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800BF2E0;   /* 4, 2, 0x800BF2E0 */
label_800BF2D4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[3]); u32 val_b = (u32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r3, r4 */
label_800BF2D8:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800BF2E0;   /* 4, 0, 0x800BF2E0 */
label_800BF2DC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800BF2E0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800BF2E4:;
    if ((cpu->cr & 0x20000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800BF2A8u;   /* loop yield: hand the head back */
        goto label_800BF2A8;
    }   /* 12, 2, 0x800BF2A8 */
label_800BF2E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r5 */
label_800BF2EC:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800BF398;   /* 4, 0, 0x800BF398 */
label_800BF2F0:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_800BF2F4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r0,0(r5) */
label_800BF2F8:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r30) */
label_800BF2FC:;
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_800BF300:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r5) */
label_800BF304:;
    goto label_800BF30C;   /* b 0x800BF30C */
label_800BF308:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_800BF30C:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r4,0(r29) */
label_800BF310:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800BF314:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_800BF318:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lfs f0,4(r4) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800BF31C:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lfs f1,4(r3) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800BF320:;
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_800BF324:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800BF338;   /* 12, 1, 0x800BF338 */
label_800BF328:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], false);   /* fcmpu cr0, f1, f0 */
label_800BF32C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800BF33C;   /* 4, 2, 0x800BF33C */
label_800BF330:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[3]); u32 val_b = (u32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r3, r4 */
label_800BF334:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800BF33C;   /* 4, 0, 0x800BF33C */
label_800BF338:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800BF33C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800BF340:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800BF308u;   /* loop yield: hand the head back */
        goto label_800BF308;
    }   /* 4, 2, 0x800BF308 */
label_800BF344:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[5] + (u32)(s32)-4; cpu->gpr[3] = mem_read32(cpu, ea); cpu->gpr[5] = ea; }   /* lwzu r3, -4(r5) */
label_800BF348:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800BF34C:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lfs f0,4(r4) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800BF350:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lfs f1,4(r3) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800BF354:;
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_800BF358:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800BF36C;   /* 12, 1, 0x800BF36C */
label_800BF35C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], false);   /* fcmpu cr0, f1, f0 */
label_800BF360:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800BF370;   /* 4, 2, 0x800BF370 */
label_800BF364:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[3]); u32 val_b = (u32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r3, r4 */
label_800BF368:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800BF370;   /* 4, 0, 0x800BF370 */
label_800BF36C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800BF370:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800BF374:;
    if ((cpu->cr & 0x20000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800BF344u;   /* loop yield: hand the head back */
        goto label_800BF344;
    }   /* 12, 2, 0x800BF344 */
label_800BF378:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r5 */
label_800BF37C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800BF398;   /* 4, 0, 0x800BF398 */
label_800BF380:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_800BF384:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r0,0(r5) */
label_800BF388:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r30) */
label_800BF38C:;
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_800BF390:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r5) */
label_800BF394:;
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800BF30Cu;   /* loop yield: hand the head back */
    goto label_800BF30C;   /* 0x800BF30C */
label_800BF398:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[26]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r26 */
label_800BF39C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800BF4F0;   /* 4, 2, 0x800BF4F0 */
label_800BF3A0:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r4,0(r30) */
label_800BF3A4:;
    cpu->gpr[5] = cpu->gpr[27] + 4294967292u;   /* addi r5,r27,-4 */
label_800BF3A8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r3,0(r29) */
label_800BF3AC:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800BF3B0:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r30) */
label_800BF3B4:;
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_800BF3B8:;
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)0, cpu->gpr[4]);   /* stw r4,0(r29) */
label_800BF3BC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)-4);   /* lwz r3,-4(r27) */
label_800BF3C0:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)0);   /* lwz r4,0(r26) */
label_800BF3C4:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lfs f0,4(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800BF3C8:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lfs f1,4(r4) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800BF3CC:;
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_800BF3D0:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800BF3E4;   /* 12, 1, 0x800BF3E4 */
label_800BF3D4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], false);   /* fcmpu cr0, f1, f0 */
label_800BF3D8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800BF3E8;   /* 4, 2, 0x800BF3E8 */
label_800BF3DC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r3 */
label_800BF3E0:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800BF3E8;   /* 4, 0, 0x800BF3E8 */
label_800BF3E4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800BF3E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800BF3EC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800BF44C;   /* 4, 2, 0x800BF44C */
label_800BF3F0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_800BF3F8;   /* b 0x800BF3F8 */
label_800BF3F4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_800BF3F8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[27]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r27 */
label_800BF3FC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800BF434;   /* 12, 2, 0x800BF434 */
label_800BF400:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_800BF404:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800BF408:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lfs f1,4(r4) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800BF40C:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lfs f0,4(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800BF410:;
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_800BF414:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800BF428;   /* 12, 1, 0x800BF428 */
label_800BF418:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], false);   /* fcmpu cr0, f1, f0 */
label_800BF41C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800BF42C;   /* 4, 2, 0x800BF42C */
label_800BF420:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r3 */
label_800BF424:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800BF42C;   /* 4, 0, 0x800BF42C */
label_800BF428:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800BF42C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800BF430:;
    if ((cpu->cr & 0x20000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800BF3F4u;   /* loop yield: hand the head back */
        goto label_800BF3F4;
    }   /* 12, 2, 0x800BF3F4 */
label_800BF434:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r5 */
label_800BF438:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800BF44C;   /* 4, 0, 0x800BF44C */
label_800BF43C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_800BF440:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r0,0(r5) */
label_800BF444:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r30) */
label_800BF448:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r5) */
label_800BF44C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r5 */
label_800BF450:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800BF4E8;   /* 4, 0, 0x800BF4E8 */
label_800BF454:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_800BF45C;   /* b 0x800BF45C */
label_800BF458:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_800BF45C:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_800BF460:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800BF464:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)0);   /* lwz r4,0(r26) */
label_800BF468:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lfs f0,4(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800BF46C:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lfs f1,4(r4) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800BF470:;
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_800BF474:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800BF488;   /* 12, 1, 0x800BF488 */
label_800BF478:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], false);   /* fcmpu cr0, f1, f0 */
label_800BF47C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800BF48C;   /* 4, 2, 0x800BF48C */
label_800BF480:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r3 */
label_800BF484:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800BF48C;   /* 4, 0, 0x800BF48C */
label_800BF488:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800BF48C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800BF490:;
    if ((cpu->cr & 0x20000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800BF458u;   /* loop yield: hand the head back */
        goto label_800BF458;
    }   /* 12, 2, 0x800BF458 */
label_800BF494:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[5] + (u32)(s32)-4; cpu->gpr[3] = mem_read32(cpu, ea); cpu->gpr[5] = ea; }   /* lwzu r3, -4(r5) */
label_800BF498:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_800BF49C:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lfs f1,4(r4) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800BF4A0:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lfs f0,4(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800BF4A4:;
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_800BF4A8:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800BF4BC;   /* 12, 1, 0x800BF4BC */
label_800BF4AC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], false);   /* fcmpu cr0, f1, f0 */
label_800BF4B0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800BF4C0;   /* 4, 2, 0x800BF4C0 */
label_800BF4B4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r3 */
label_800BF4B8:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800BF4C0;   /* 4, 0, 0x800BF4C0 */
label_800BF4BC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800BF4C0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800BF4C4:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800BF494u;   /* loop yield: hand the head back */
        goto label_800BF494;
    }   /* 4, 2, 0x800BF494 */
label_800BF4C8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r5 */
label_800BF4CC:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800BF4E8;   /* 4, 0, 0x800BF4E8 */
label_800BF4D0:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_800BF4D4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r0,0(r5) */
label_800BF4D8:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r30) */
label_800BF4DC:;
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_800BF4E0:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r5) */
label_800BF4E4:;
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800BF45Cu;   /* loop yield: hand the head back */
    goto label_800BF45C;   /* 0x800BF45C */
label_800BF4E8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[26] = cpu->gpr[30];   /* or r26, r30, r30 */
label_800BF4EC:;
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800BF114u;   /* loop yield: hand the head back */
    goto label_800BF114;   /* 0x800BF114 */
label_800BF4F0:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30] - cpu->gpr[26];   /* subf r3, r26, r30 */
label_800BF4F4:;
    cpu->gpr[0] = cpu->gpr[27] - cpu->gpr[30];   /* subf r0, r30, r27 */
label_800BF4F8:;
    { u32 value = cpu->gpr[3];
      cpu->gpr[3] = (u32)((s32)value >> 2u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 2)) != 0)) ? 0x20000000u : 0u); }   /* srawi r3, r3, 2 */
label_800BF4FC:;
    { u32 a = cpu->gpr[3];
      u64 wide = (u64)a + ((cpu->xer >> 29) & 1u);
      u32 res = (u32)wide;
      cpu->gpr[3] = res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* addze r3, r3 */
label_800BF500:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[0] = (u32)((s32)value >> 2u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 2)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r0, 2 */
label_800BF504:;
    { u32 a = cpu->gpr[0];
      u64 wide = (u64)a + ((cpu->xer >> 29) & 1u);
      u32 res = (u32)wide;
      cpu->gpr[0] = res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* addze r0, r0 */
label_800BF508:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r3, r0 */
label_800BF50C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800BF528;   /* 4, 0, 0x800BF528 */
label_800BF510:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_800BF514:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_800BF518:;
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
label_800BF51C:;
    cpu->lr = 0x800BF520u;   /* the chunk's bl */
    goto label_800BF558;   /* INLINED: the callee cannot return, so its code is in this region */
label_800BF528:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_800BF52C:;
    cpu->gpr[4] = cpu->gpr[27];   /* or r4, r27, r27 */
label_800BF530:;
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
label_800BF534:;
    cpu->lr = 0x800BF538u;   /* the chunk's bl */
    goto label_800BF558;   /* INLINED: the callee cannot return, so its code is in this region */
label_800BF540:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 32u;   /* addi r11,r1,32 */
label_800BF544:;
    cpu->lr = 0x800BF548u;   /* continuation of the call at 800BF544 */
    return 0x80695EF4u;
label_800BF558:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
label_800BF55C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800BF560:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
label_800BF564:;
    cpu->gpr[11] = cpu->gpr[1] + 32u;   /* addi r11,r1,32 */
label_800BF568:;
    cpu->lr = 0x800BF56Cu;   /* continuation of the call at 800BF568 */
    return 0x80695EA8u;
}

u32 tls_native_fn_800BF548(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
    return cpu->lr;   /* blr */
}
