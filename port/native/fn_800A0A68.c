/* Port of fn_800A0A68 (0x800A0A68, game_gauge.c) - 6 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800A0A68  tls_native_fn_800A0A68  pc  none  yield:0x800A0B04,yield:0x800A0B88,yield:0x800A0C9C,yield:0x800A0CB8   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x800A0AE0  tls_native_fn_800A0AE0  pc  none  yield:0x800A0B04,yield:0x800A0B88,yield:0x800A0C9C,yield:0x800A0CB8   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x800A0C00  tls_native_fn_800A0C00  pc  none  yield:0x800A0C20,yield:0x800A0C3C   # piece 2 (returns cpu->lr)
// PORT-ROW: 0x800A0C70  tls_native_fn_800A0C70  pc  none  yield:0x800A0C9C,yield:0x800A0CB8   # piece 3 (returns cpu->lr)
// PORT-ROW: 0x800A0CEC  tls_native_fn_800A0CEC  pc  none   # piece 4 (returns cpu->lr)
// PORT-ROW: 0x800A0D44  tls_native_fn_800A0D44  pc  none   # piece 5 (returns cpu->lr)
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

u32 tls_native_fn_800A0A68(CPUState* cpu) {
    goto label_800A0A68;   /* the region is a graph: enter at the row's pc */
label_800A0A68:;
    cpu->downcount -= 21u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-64; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -64(r1) */
label_800A0A6C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800A0A70:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r1) */
label_800A0A74:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)36; for (u32 k = 25u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 25u), cpu->gpr[k]); }   /* stmw r25, 36(r1) */
label_800A0A78:;
    cpu->gpr[26] = cpu->gpr[3];   /* or r26, r3, r3 */
label_800A0A7C:;
    cpu->gpr[27] = cpu->gpr[4];   /* or r27, r4, r4 */
label_800A0A80:;
    cpu->gpr[28] = cpu->gpr[5];   /* or r28, r5, r5 */
label_800A0A84:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r0,0(r3) */
label_800A0A88:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r3,4(r3) */
label_800A0A8C:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or. r0, r3, r0 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A0A90:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A0CF8;   /* 12, 2, 0x800A0CF8 */
label_800A0A94:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[13] + (u32)(s32)-26480);   /* lbz r0,-26480(r13) */
label_800A0A98:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A0A9C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A0AE8;   /* 4, 2, 0x800A0AE8 */
label_800A0AA0:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_800A0AA4:;
    cpu->gpr[4] = 0x800A0000u;   /* lis r4,-32758 */
label_800A0AA8:;
    cpu->gpr[3] = cpu->gpr[3] + 29640u;   /* addi r3,r3,29640 */
label_800A0AAC:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800A0AB0:;
    cpu->gpr[6] = cpu->gpr[3] + 4u;   /* addi r6,r3,4 */
label_800A0AB4:;
    cpu->gpr[5] = 0x807C0000u;   /* lis r5,-32644 */
label_800A0AB8:;
    cpu->gpr[0] = cpu->gpr[3] + 20u;   /* addi r0,r3,20 */
label_800A0ABC:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[7]);   /* stw r7,0(r3) */
label_800A0AC0:;
    cpu->gpr[4] = cpu->gpr[4] + 3472u;   /* addi r4,r4,3472 */
label_800A0AC4:;
    cpu->gpr[5] = cpu->gpr[5] + 29624u;   /* addi r5,r5,29624 */
label_800A0AC8:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[7]);   /* stw r7,4(r3) */
label_800A0ACC:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)12, cpu->gpr[6]);   /* stw r6,12(r3) */
label_800A0AD0:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)16, cpu->gpr[7]);   /* stw r7,16(r3) */
label_800A0AD4:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)20, cpu->gpr[7]);   /* stw r7,20(r3) */
label_800A0AD8:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)28, cpu->gpr[0]);   /* stw r0,28(r3) */
label_800A0ADC:;
    cpu->lr = 0x800A0AE0u;   /* continuation of the call at 800A0ADC */
    return 0x80695420u;
label_800A0AE8:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[31] = 0x807C0000u;   /* lis r31,-32644 */
label_800A0AEC:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)0);   /* lwz r5,0(r26) */
label_800A0AF0:;
    cpu->gpr[31] = cpu->gpr[31] + 29640u;   /* addi r31,r31,29640 */
label_800A0AF4:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)4);   /* lwz r6,4(r26) */
label_800A0AF8:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)20);   /* lwz r7,20(r31) */
label_800A0AFC:;
    cpu->gpr[30] = cpu->gpr[31] + 20u;   /* addi r30,r31,20 */
label_800A0B00:;
    goto label_800A0B30;   /* b 0x800A0B30 */
label_800A0B04:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)20);   /* lwz r4,20(r7) */
label_800A0B08:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)16);   /* lwz r3,16(r7) */
label_800A0B0C:;
    { u32 a = ~cpu->gpr[6]; u32 b = cpu->gpr[4];
      u64 wide = (u64)b + (u64)a + 1u;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfc r0, r6, r4 */
label_800A0B10:;
    { u32 a = ~cpu->gpr[5]; u32 b = cpu->gpr[3];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r5, r3 */
label_800A0B14:;
    { u32 a = ~cpu->gpr[4]; u32 b = cpu->gpr[4];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r4, r4 */
label_800A0B18:;
    cpu->gpr[0] = (u32)(0u - cpu->gpr[0]);   /* neg. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A0B1C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A0B2C;   /* 4, 2, 0x800A0B2C */
label_800A0B20:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[7];   /* or r30, r7, r7 */
label_800A0B24:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)0);   /* lwz r7,0(r7) */
label_800A0B28:;
    goto label_800A0B30;   /* b 0x800A0B30 */
label_800A0B2C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)4);   /* lwz r7,4(r7) */
label_800A0B30:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_800A0B34:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A0B04u;   /* loop yield: hand the head back */
        goto label_800A0B04;
    }   /* 4, 2, 0x800A0B04 */
label_800A0B38:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[31] + 20u;   /* addi r0,r31,20 */
label_800A0B3C:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_800A0B40:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A0B60;   /* 12, 2, 0x800A0B60 */
label_800A0B44:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)20);   /* lwz r0,20(r30) */
label_800A0B48:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)16);   /* lwz r3,16(r30) */
label_800A0B4C:;
    { u32 a = ~cpu->gpr[0]; u32 b = cpu->gpr[6];
      u64 wide = (u64)b + (u64)a + 1u;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfc r0, r0, r6 */
label_800A0B50:;
    { u32 a = ~cpu->gpr[3]; u32 b = cpu->gpr[5];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r3, r5 */
label_800A0B54:;
    { u32 a = ~cpu->gpr[6]; u32 b = cpu->gpr[6];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r6, r6 */
label_800A0B58:;
    cpu->gpr[0] = (u32)(0u - cpu->gpr[0]);   /* neg. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A0B5C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A0B64;   /* 12, 2, 0x800A0B64 */
label_800A0B60:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[31] + 20u;   /* addi r30,r31,20 */
label_800A0B64:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)32);   /* lwz r3,32(r30) */
label_800A0B68:;
    { u64 tls_res = (u64)cpu->gpr[3] + (u64)(u32)(s32)-1u;
      cpu->gpr[0] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r0, r3, -1 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A0B6C:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)32, cpu->gpr[0]);   /* stw r0,32(r30) */
label_800A0B70:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800A0CF8;   /* 12, 1, 0x800A0CF8 */
label_800A0B74:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)24);   /* lwz r6,24(r30) */
label_800A0B78:;
    cpu->gpr[29] = cpu->gpr[31] + 4u;   /* addi r29,r31,4 */
label_800A0B7C:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)28);   /* lwz r7,28(r30) */
label_800A0B80:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r5,4(r31) */
label_800A0B84:;
    goto label_800A0BB4;   /* b 0x800A0BB4 */
label_800A0B88:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)20);   /* lwz r4,20(r5) */
label_800A0B8C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)16);   /* lwz r3,16(r5) */
label_800A0B90:;
    { u32 a = ~cpu->gpr[7]; u32 b = cpu->gpr[4];
      u64 wide = (u64)b + (u64)a + 1u;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfc r0, r7, r4 */
label_800A0B94:;
    { u32 a = ~cpu->gpr[6]; u32 b = cpu->gpr[3];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r6, r3 */
label_800A0B98:;
    { u32 a = ~cpu->gpr[4]; u32 b = cpu->gpr[4];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r4, r4 */
label_800A0B9C:;
    cpu->gpr[0] = (u32)(0u - cpu->gpr[0]);   /* neg. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A0BA0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A0BB0;   /* 4, 2, 0x800A0BB0 */
label_800A0BA4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[5];   /* or r29, r5, r5 */
label_800A0BA8:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r5,0(r5) */
label_800A0BAC:;
    goto label_800A0BB4;   /* b 0x800A0BB4 */
label_800A0BB0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)4);   /* lwz r5,4(r5) */
label_800A0BB4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_800A0BB8:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A0B88u;   /* loop yield: hand the head back */
        goto label_800A0B88;
    }   /* 4, 2, 0x800A0B88 */
label_800A0BBC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[31] + 4u;   /* addi r0,r31,4 */
label_800A0BC0:;
    { u32 val_a = (u32)(cpu->gpr[29]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r29, r0 */
label_800A0BC4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A0BE4;   /* 12, 2, 0x800A0BE4 */
label_800A0BC8:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)20);   /* lwz r0,20(r29) */
label_800A0BCC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)16);   /* lwz r3,16(r29) */
label_800A0BD0:;
    { u32 a = ~cpu->gpr[0]; u32 b = cpu->gpr[7];
      u64 wide = (u64)b + (u64)a + 1u;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfc r0, r0, r7 */
label_800A0BD4:;
    { u32 a = ~cpu->gpr[3]; u32 b = cpu->gpr[6];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r3, r6 */
label_800A0BD8:;
    { u32 a = ~cpu->gpr[7]; u32 b = cpu->gpr[7];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r7, r7 */
label_800A0BDC:;
    cpu->gpr[0] = (u32)(0u - cpu->gpr[0]);   /* neg. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A0BE0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A0BE8;   /* 12, 2, 0x800A0BE8 */
label_800A0BE4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[31] + 4u;   /* addi r29,r31,4 */
label_800A0BE8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)28);   /* lwz r3,28(r29) */
label_800A0BEC:;
    { u64 tls_res = (u64)cpu->gpr[3] + (u64)(u32)(s32)-1u;
      cpu->gpr[0] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r0, r3, -1 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A0BF0:;
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)28, cpu->gpr[0]);   /* stw r0,28(r29) */
label_800A0BF4:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800A0C7C;   /* 12, 1, 0x800A0C7C */
label_800A0BF8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r3,24(r29) */
label_800A0BFC:;
    cpu->lr = 0x800A0C00u;   /* continuation of the call at 800A0BFC */
    return 0x80084C24u;
label_800A0C7C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)28);   /* lwz r0,28(r31) */
label_800A0C80:;
    cpu->gpr[25] = cpu->gpr[30];   /* or r25, r30, r30 */
label_800A0C84:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_800A0C88:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A0CD8;   /* 4, 2, 0x800A0CD8 */
label_800A0C8C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)4);   /* lwz r3,4(r30) */
label_800A0C90:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800A0C94:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A0CBC;   /* 12, 2, 0x800A0CBC */
label_800A0C98:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_800A0CA0;   /* b 0x800A0CA0 */
label_800A0C9C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[0];   /* or r3, r0, r0 */
label_800A0CA0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r0,0(r3) */
label_800A0CA4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800A0CA8:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A0C9Cu;   /* loop yield: hand the head back */
        goto label_800A0C9C;
    }   /* 4, 2, 0x800A0C9C */
label_800A0CAC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_800A0CB0:;
    goto label_800A0CD4;   /* b 0x800A0CD4 */
label_800A0CB8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_800A0CBC:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)8);   /* lwz r0,8(r30) */
label_800A0CC0:;
    cpu->gpr[3] = cpu->gpr[0] & 0xFFFFFFFEu;   /* rlwinm r3,r0,0,0,30 */
label_800A0CC4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r0,0(r3) */
label_800A0CC8:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_800A0CCC:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A0CB8u;   /* loop yield: hand the head back */
        goto label_800A0CB8;
    }   /* 4, 2, 0x800A0CB8 */
label_800A0CD0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_800A0CD4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)28, cpu->gpr[30]);   /* stw r30,28(r31) */
label_800A0CD8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)20);   /* lwz r4,20(r31) */
label_800A0CDC:;
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
label_800A0CE0:;
    cpu->lr = 0x800A0CE4u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x800A1F84u, &tls_cyc);   /* in-block call 0x800A1F84 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED: hand it over */ }
    if (tls_native_call_continuation(cpu, 0x800A0CE4u))
        return 0x800A0CE4u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_800A0CE4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
label_800A0CE8:;
    cpu->lr = 0x800A0CECu;   /* continuation of the call at 800A0CE8 */
    return 0x80084684u;
label_800A0CF8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[13] + (u32)(s32)-26480);   /* lbz r0,-26480(r13) */
label_800A0CFC:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A0D00:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A0D4C;   /* 4, 2, 0x800A0D4C */
label_800A0D04:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_800A0D08:;
    cpu->gpr[4] = 0x800A0000u;   /* lis r4,-32758 */
label_800A0D0C:;
    cpu->gpr[3] = cpu->gpr[3] + 29640u;   /* addi r3,r3,29640 */
label_800A0D10:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800A0D14:;
    cpu->gpr[6] = cpu->gpr[3] + 4u;   /* addi r6,r3,4 */
label_800A0D18:;
    cpu->gpr[5] = 0x807C0000u;   /* lis r5,-32644 */
label_800A0D1C:;
    cpu->gpr[0] = cpu->gpr[3] + 20u;   /* addi r0,r3,20 */
label_800A0D20:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[7]);   /* stw r7,0(r3) */
label_800A0D24:;
    cpu->gpr[4] = cpu->gpr[4] + 3472u;   /* addi r4,r4,3472 */
label_800A0D28:;
    cpu->gpr[5] = cpu->gpr[5] + 29624u;   /* addi r5,r5,29624 */
label_800A0D2C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[7]);   /* stw r7,4(r3) */
label_800A0D30:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)12, cpu->gpr[6]);   /* stw r6,12(r3) */
label_800A0D34:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)16, cpu->gpr[7]);   /* stw r7,16(r3) */
label_800A0D38:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)20, cpu->gpr[7]);   /* stw r7,20(r3) */
label_800A0D3C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)28, cpu->gpr[0]);   /* stw r0,28(r3) */
label_800A0D40:;
    cpu->lr = 0x800A0D44u;   /* continuation of the call at 800A0D40 */
    return 0x80695420u;
label_800A0D4C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0x807C0000u;   /* lis r4,-32644 */
label_800A0D50:;
    cpu->gpr[5] = cpu->gpr[27];   /* or r5, r27, r27 */
label_800A0D54:;
    cpu->gpr[6] = cpu->gpr[28];   /* or r6, r28, r28 */
label_800A0D58:;
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A0D5C:;
    cpu->gpr[4] = cpu->gpr[4] + 29640u;   /* addi r4,r4,29640 */
label_800A0D60:;
    cpu->lr = 0x800A0D64u;   /* the chunk's bl */
    goto label_800A130C;   /* INLINED: the callee cannot return, so its code is in this region */
label_800A130C:;
    cpu->downcount -= 20u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-704; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -704(r1) */
label_800A1310:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800A1314:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)708, cpu->gpr[0]);   /* stw r0,708(r1) */
label_800A1318:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)684; for (u32 k = 27u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 27u), cpu->gpr[k]); }   /* stmw r27, 684(r1) */
label_800A131C:;
    cpu->gpr[31] = cpu->gpr[5];   /* or r31, r5, r5 */
label_800A1320:;
    cpu->gpr[28] = cpu->gpr[3];   /* or r28, r3, r3 */
label_800A1324:;
    cpu->gpr[29] = cpu->gpr[4];   /* or r29, r4, r4 */
label_800A1328:;
    cpu->gpr[30] = cpu->gpr[6];   /* or r30, r6, r6 */
label_800A132C:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_800A1330:;
    cpu->lr = 0x800A1334u;   /* continuation of the call at 800A1330 */
    return 0x8008B138u;
}

u32 tls_native_fn_800A0AE0(CPUState* cpu) {
    goto label_800A0AE0;   /* the region is a graph: enter at the row's pc */
label_800A0AE0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800A0AE4:;
    mem_write8(cpu, cpu->gpr[13] + (u32)(s32)-26480, (u8)cpu->gpr[0]);   /* stb r0,-26480(r13) */
label_800A0AE8:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[31] = 0x807C0000u;   /* lis r31,-32644 */
label_800A0AEC:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)0);   /* lwz r5,0(r26) */
label_800A0AF0:;
    cpu->gpr[31] = cpu->gpr[31] + 29640u;   /* addi r31,r31,29640 */
label_800A0AF4:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)4);   /* lwz r6,4(r26) */
label_800A0AF8:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)20);   /* lwz r7,20(r31) */
label_800A0AFC:;
    cpu->gpr[30] = cpu->gpr[31] + 20u;   /* addi r30,r31,20 */
label_800A0B00:;
    goto label_800A0B30;   /* b 0x800A0B30 */
label_800A0B04:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)20);   /* lwz r4,20(r7) */
label_800A0B08:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)16);   /* lwz r3,16(r7) */
label_800A0B0C:;
    { u32 a = ~cpu->gpr[6]; u32 b = cpu->gpr[4];
      u64 wide = (u64)b + (u64)a + 1u;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfc r0, r6, r4 */
label_800A0B10:;
    { u32 a = ~cpu->gpr[5]; u32 b = cpu->gpr[3];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r5, r3 */
label_800A0B14:;
    { u32 a = ~cpu->gpr[4]; u32 b = cpu->gpr[4];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r4, r4 */
label_800A0B18:;
    cpu->gpr[0] = (u32)(0u - cpu->gpr[0]);   /* neg. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A0B1C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A0B2C;   /* 4, 2, 0x800A0B2C */
label_800A0B20:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[7];   /* or r30, r7, r7 */
label_800A0B24:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)0);   /* lwz r7,0(r7) */
label_800A0B28:;
    goto label_800A0B30;   /* b 0x800A0B30 */
label_800A0B2C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)4);   /* lwz r7,4(r7) */
label_800A0B30:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_800A0B34:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A0B04u;   /* loop yield: hand the head back */
        goto label_800A0B04;
    }   /* 4, 2, 0x800A0B04 */
label_800A0B38:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[31] + 20u;   /* addi r0,r31,20 */
label_800A0B3C:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_800A0B40:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A0B60;   /* 12, 2, 0x800A0B60 */
label_800A0B44:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)20);   /* lwz r0,20(r30) */
label_800A0B48:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)16);   /* lwz r3,16(r30) */
label_800A0B4C:;
    { u32 a = ~cpu->gpr[0]; u32 b = cpu->gpr[6];
      u64 wide = (u64)b + (u64)a + 1u;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfc r0, r0, r6 */
label_800A0B50:;
    { u32 a = ~cpu->gpr[3]; u32 b = cpu->gpr[5];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r3, r5 */
label_800A0B54:;
    { u32 a = ~cpu->gpr[6]; u32 b = cpu->gpr[6];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r6, r6 */
label_800A0B58:;
    cpu->gpr[0] = (u32)(0u - cpu->gpr[0]);   /* neg. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A0B5C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A0B64;   /* 12, 2, 0x800A0B64 */
label_800A0B60:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[31] + 20u;   /* addi r30,r31,20 */
label_800A0B64:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)32);   /* lwz r3,32(r30) */
label_800A0B68:;
    { u64 tls_res = (u64)cpu->gpr[3] + (u64)(u32)(s32)-1u;
      cpu->gpr[0] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r0, r3, -1 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A0B6C:;
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)32, cpu->gpr[0]);   /* stw r0,32(r30) */
label_800A0B70:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800A0CF8;   /* 12, 1, 0x800A0CF8 */
label_800A0B74:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)24);   /* lwz r6,24(r30) */
label_800A0B78:;
    cpu->gpr[29] = cpu->gpr[31] + 4u;   /* addi r29,r31,4 */
label_800A0B7C:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)28);   /* lwz r7,28(r30) */
label_800A0B80:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r5,4(r31) */
label_800A0B84:;
    goto label_800A0BB4;   /* b 0x800A0BB4 */
label_800A0B88:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)20);   /* lwz r4,20(r5) */
label_800A0B8C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)16);   /* lwz r3,16(r5) */
label_800A0B90:;
    { u32 a = ~cpu->gpr[7]; u32 b = cpu->gpr[4];
      u64 wide = (u64)b + (u64)a + 1u;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfc r0, r7, r4 */
label_800A0B94:;
    { u32 a = ~cpu->gpr[6]; u32 b = cpu->gpr[3];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r6, r3 */
label_800A0B98:;
    { u32 a = ~cpu->gpr[4]; u32 b = cpu->gpr[4];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r4, r4 */
label_800A0B9C:;
    cpu->gpr[0] = (u32)(0u - cpu->gpr[0]);   /* neg. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A0BA0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A0BB0;   /* 4, 2, 0x800A0BB0 */
label_800A0BA4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[5];   /* or r29, r5, r5 */
label_800A0BA8:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r5,0(r5) */
label_800A0BAC:;
    goto label_800A0BB4;   /* b 0x800A0BB4 */
label_800A0BB0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)4);   /* lwz r5,4(r5) */
label_800A0BB4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_800A0BB8:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A0B88u;   /* loop yield: hand the head back */
        goto label_800A0B88;
    }   /* 4, 2, 0x800A0B88 */
label_800A0BBC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[31] + 4u;   /* addi r0,r31,4 */
label_800A0BC0:;
    { u32 val_a = (u32)(cpu->gpr[29]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r29, r0 */
label_800A0BC4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A0BE4;   /* 12, 2, 0x800A0BE4 */
label_800A0BC8:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)20);   /* lwz r0,20(r29) */
label_800A0BCC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)16);   /* lwz r3,16(r29) */
label_800A0BD0:;
    { u32 a = ~cpu->gpr[0]; u32 b = cpu->gpr[7];
      u64 wide = (u64)b + (u64)a + 1u;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfc r0, r0, r7 */
label_800A0BD4:;
    { u32 a = ~cpu->gpr[3]; u32 b = cpu->gpr[6];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r3, r6 */
label_800A0BD8:;
    { u32 a = ~cpu->gpr[7]; u32 b = cpu->gpr[7];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r7, r7 */
label_800A0BDC:;
    cpu->gpr[0] = (u32)(0u - cpu->gpr[0]);   /* neg. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A0BE0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A0BE8;   /* 12, 2, 0x800A0BE8 */
label_800A0BE4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[31] + 4u;   /* addi r29,r31,4 */
label_800A0BE8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)28);   /* lwz r3,28(r29) */
label_800A0BEC:;
    { u64 tls_res = (u64)cpu->gpr[3] + (u64)(u32)(s32)-1u;
      cpu->gpr[0] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r0, r3, -1 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A0BF0:;
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)28, cpu->gpr[0]);   /* stw r0,28(r29) */
label_800A0BF4:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800A0C7C;   /* 12, 1, 0x800A0C7C */
label_800A0BF8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r3,24(r29) */
label_800A0BFC:;
    cpu->lr = 0x800A0C00u;   /* continuation of the call at 800A0BFC */
    return 0x80084C24u;
label_800A0C7C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)28);   /* lwz r0,28(r31) */
label_800A0C80:;
    cpu->gpr[25] = cpu->gpr[30];   /* or r25, r30, r30 */
label_800A0C84:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_800A0C88:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A0CD8;   /* 4, 2, 0x800A0CD8 */
label_800A0C8C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)4);   /* lwz r3,4(r30) */
label_800A0C90:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800A0C94:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A0CBC;   /* 12, 2, 0x800A0CBC */
label_800A0C98:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_800A0CA0;   /* b 0x800A0CA0 */
label_800A0C9C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[0];   /* or r3, r0, r0 */
label_800A0CA0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r0,0(r3) */
label_800A0CA4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800A0CA8:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A0C9Cu;   /* loop yield: hand the head back */
        goto label_800A0C9C;
    }   /* 4, 2, 0x800A0C9C */
label_800A0CAC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_800A0CB0:;
    goto label_800A0CD4;   /* b 0x800A0CD4 */
label_800A0CB8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_800A0CBC:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)8);   /* lwz r0,8(r30) */
label_800A0CC0:;
    cpu->gpr[3] = cpu->gpr[0] & 0xFFFFFFFEu;   /* rlwinm r3,r0,0,0,30 */
label_800A0CC4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r0,0(r3) */
label_800A0CC8:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_800A0CCC:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A0CB8u;   /* loop yield: hand the head back */
        goto label_800A0CB8;
    }   /* 4, 2, 0x800A0CB8 */
label_800A0CD0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_800A0CD4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)28, cpu->gpr[30]);   /* stw r30,28(r31) */
label_800A0CD8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)20);   /* lwz r4,20(r31) */
label_800A0CDC:;
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
label_800A0CE0:;
    cpu->lr = 0x800A0CE4u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x800A1F84u, &tls_cyc);   /* in-block call 0x800A1F84 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED: hand it over */ }
    if (tls_native_call_continuation(cpu, 0x800A0CE4u))
        return 0x800A0CE4u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_800A0CE4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
label_800A0CE8:;
    cpu->lr = 0x800A0CECu;   /* continuation of the call at 800A0CE8 */
    return 0x80084684u;
label_800A0CF8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[13] + (u32)(s32)-26480);   /* lbz r0,-26480(r13) */
label_800A0CFC:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A0D00:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A0D4C;   /* 4, 2, 0x800A0D4C */
label_800A0D04:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_800A0D08:;
    cpu->gpr[4] = 0x800A0000u;   /* lis r4,-32758 */
label_800A0D0C:;
    cpu->gpr[3] = cpu->gpr[3] + 29640u;   /* addi r3,r3,29640 */
label_800A0D10:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800A0D14:;
    cpu->gpr[6] = cpu->gpr[3] + 4u;   /* addi r6,r3,4 */
label_800A0D18:;
    cpu->gpr[5] = 0x807C0000u;   /* lis r5,-32644 */
label_800A0D1C:;
    cpu->gpr[0] = cpu->gpr[3] + 20u;   /* addi r0,r3,20 */
label_800A0D20:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[7]);   /* stw r7,0(r3) */
label_800A0D24:;
    cpu->gpr[4] = cpu->gpr[4] + 3472u;   /* addi r4,r4,3472 */
label_800A0D28:;
    cpu->gpr[5] = cpu->gpr[5] + 29624u;   /* addi r5,r5,29624 */
label_800A0D2C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[7]);   /* stw r7,4(r3) */
label_800A0D30:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)12, cpu->gpr[6]);   /* stw r6,12(r3) */
label_800A0D34:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)16, cpu->gpr[7]);   /* stw r7,16(r3) */
label_800A0D38:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)20, cpu->gpr[7]);   /* stw r7,20(r3) */
label_800A0D3C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)28, cpu->gpr[0]);   /* stw r0,28(r3) */
label_800A0D40:;
    cpu->lr = 0x800A0D44u;   /* continuation of the call at 800A0D40 */
    return 0x80695420u;
label_800A0D4C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 0x807C0000u;   /* lis r4,-32644 */
label_800A0D50:;
    cpu->gpr[5] = cpu->gpr[27];   /* or r5, r27, r27 */
label_800A0D54:;
    cpu->gpr[6] = cpu->gpr[28];   /* or r6, r28, r28 */
label_800A0D58:;
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A0D5C:;
    cpu->gpr[4] = cpu->gpr[4] + 29640u;   /* addi r4,r4,29640 */
label_800A0D60:;
    cpu->lr = 0x800A0D64u;   /* the chunk's bl */
    goto label_800A130C;   /* INLINED: the callee cannot return, so its code is in this region */
label_800A130C:;
    cpu->downcount -= 20u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-704; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -704(r1) */
label_800A1310:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800A1314:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)708, cpu->gpr[0]);   /* stw r0,708(r1) */
label_800A1318:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)684; for (u32 k = 27u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 27u), cpu->gpr[k]); }   /* stmw r27, 684(r1) */
label_800A131C:;
    cpu->gpr[31] = cpu->gpr[5];   /* or r31, r5, r5 */
label_800A1320:;
    cpu->gpr[28] = cpu->gpr[3];   /* or r28, r3, r3 */
label_800A1324:;
    cpu->gpr[29] = cpu->gpr[4];   /* or r29, r4, r4 */
label_800A1328:;
    cpu->gpr[30] = cpu->gpr[6];   /* or r30, r6, r6 */
label_800A132C:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_800A1330:;
    cpu->lr = 0x800A1334u;   /* continuation of the call at 800A1330 */
    return 0x8008B138u;
}

u32 tls_native_fn_800A0C00(CPUState* cpu) {
    goto label_800A0C00;   /* the region is a graph: enter at the row's pc */
label_800A0C00:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)12);   /* lwz r0,12(r31) */
label_800A0C04:;
    cpu->gpr[25] = cpu->gpr[29];   /* or r25, r29, r29 */
label_800A0C08:;
    { u32 val_a = (u32)(cpu->gpr[29]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r29, r0 */
label_800A0C0C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A0C5C;   /* 4, 2, 0x800A0C5C */
label_800A0C10:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)4);   /* lwz r3,4(r29) */
label_800A0C14:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800A0C18:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A0C40;   /* 12, 2, 0x800A0C40 */
label_800A0C1C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_800A0C24;   /* b 0x800A0C24 */
label_800A0C20:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[0];   /* or r3, r0, r0 */
label_800A0C24:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r0,0(r3) */
label_800A0C28:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800A0C2C:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A0C20u;   /* loop yield: hand the head back */
        goto label_800A0C20;
    }   /* 4, 2, 0x800A0C20 */
label_800A0C30:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[3];   /* or r29, r3, r3 */
label_800A0C34:;
    goto label_800A0C58;   /* b 0x800A0C58 */
label_800A0C3C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[3];   /* or r29, r3, r3 */
label_800A0C40:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r0,8(r29) */
label_800A0C44:;
    cpu->gpr[3] = cpu->gpr[0] & 0xFFFFFFFEu;   /* rlwinm r3,r0,0,0,30 */
label_800A0C48:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r0,0(r3) */
label_800A0C4C:;
    { u32 val_a = (u32)(cpu->gpr[29]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r29, r0 */
label_800A0C50:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A0C3Cu;   /* loop yield: hand the head back */
        goto label_800A0C3C;
    }   /* 4, 2, 0x800A0C3C */
label_800A0C54:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[3];   /* or r29, r3, r3 */
label_800A0C58:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)12, cpu->gpr[29]);   /* stw r29,12(r31) */
label_800A0C5C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r4,4(r31) */
label_800A0C60:;
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
label_800A0C64:;
    cpu->lr = 0x800A0C68u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x800A1F84u, &tls_cyc);   /* in-block call 0x800A1F84 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED: hand it over */ }
    if (tls_native_call_continuation(cpu, 0x800A0C68u))
        return 0x800A0C68u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_800A0C68:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
label_800A0C6C:;
    cpu->lr = 0x800A0C70u;   /* continuation of the call at 800A0C6C */
    return 0x80084684u;
}

u32 tls_native_fn_800A0C70(CPUState* cpu) {
    goto label_800A0C70;   /* the region is a graph: enter at the row's pc */
label_800A0C70:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r3,0(r31) */
label_800A0C74:;
    cpu->gpr[0] = cpu->gpr[3] + 4294967295u;   /* addi r0,r3,-1 */
label_800A0C78:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r31) */
label_800A0C7C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)28);   /* lwz r0,28(r31) */
label_800A0C80:;
    cpu->gpr[25] = cpu->gpr[30];   /* or r25, r30, r30 */
label_800A0C84:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_800A0C88:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A0CD8;   /* 4, 2, 0x800A0CD8 */
label_800A0C8C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)4);   /* lwz r3,4(r30) */
label_800A0C90:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_800A0C94:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A0CBC;   /* 12, 2, 0x800A0CBC */
label_800A0C98:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_800A0CA0;   /* b 0x800A0CA0 */
label_800A0C9C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[0];   /* or r3, r0, r0 */
label_800A0CA0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r0,0(r3) */
label_800A0CA4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800A0CA8:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A0C9Cu;   /* loop yield: hand the head back */
        goto label_800A0C9C;
    }   /* 4, 2, 0x800A0C9C */
label_800A0CAC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_800A0CB0:;
    goto label_800A0CD4;   /* b 0x800A0CD4 */
label_800A0CB8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_800A0CBC:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)8);   /* lwz r0,8(r30) */
label_800A0CC0:;
    cpu->gpr[3] = cpu->gpr[0] & 0xFFFFFFFEu;   /* rlwinm r3,r0,0,0,30 */
label_800A0CC4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r0,0(r3) */
label_800A0CC8:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_800A0CCC:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A0CB8u;   /* loop yield: hand the head back */
        goto label_800A0CB8;
    }   /* 4, 2, 0x800A0CB8 */
label_800A0CD0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_800A0CD4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)28, cpu->gpr[30]);   /* stw r30,28(r31) */
label_800A0CD8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)20);   /* lwz r4,20(r31) */
label_800A0CDC:;
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
label_800A0CE0:;
    cpu->lr = 0x800A0CE4u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x800A1F84u, &tls_cyc);   /* in-block call 0x800A1F84 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED: hand it over */ }
    if (tls_native_call_continuation(cpu, 0x800A0CE4u))
        return 0x800A0CE4u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_800A0CE4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[25];   /* or r3, r25, r25 */
label_800A0CE8:;
    cpu->lr = 0x800A0CECu;   /* continuation of the call at 800A0CE8 */
    return 0x80084684u;
}

u32 tls_native_fn_800A0CEC(CPUState* cpu) {
    goto label_800A0CEC;   /* the region is a graph: enter at the row's pc */
label_800A0CEC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)16);   /* lwz r3,16(r31) */
label_800A0CF0:;
    cpu->gpr[0] = cpu->gpr[3] + 4294967295u;   /* addi r0,r3,-1 */
label_800A0CF4:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)16, cpu->gpr[0]);   /* stw r0,16(r31) */
label_800A0CF8:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[13] + (u32)(s32)-26480);   /* lbz r0,-26480(r13) */
label_800A0CFC:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A0D00:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800A0D4C;   /* 4, 2, 0x800A0D4C */
label_800A0D04:;
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_800A0D08:;
    cpu->gpr[4] = 0x800A0000u;   /* lis r4,-32758 */
label_800A0D0C:;
    cpu->gpr[3] = cpu->gpr[3] + 29640u;   /* addi r3,r3,29640 */
label_800A0D10:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800A0D14:;
    cpu->gpr[6] = cpu->gpr[3] + 4u;   /* addi r6,r3,4 */
label_800A0D18:;
    cpu->gpr[5] = 0x807C0000u;   /* lis r5,-32644 */
label_800A0D1C:;
    cpu->gpr[0] = cpu->gpr[3] + 20u;   /* addi r0,r3,20 */
label_800A0D20:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[7]);   /* stw r7,0(r3) */
label_800A0D24:;
    cpu->gpr[4] = cpu->gpr[4] + 3472u;   /* addi r4,r4,3472 */
label_800A0D28:;
    cpu->gpr[5] = cpu->gpr[5] + 29624u;   /* addi r5,r5,29624 */
label_800A0D2C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[7]);   /* stw r7,4(r3) */
label_800A0D30:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)12, cpu->gpr[6]);   /* stw r6,12(r3) */
label_800A0D34:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)16, cpu->gpr[7]);   /* stw r7,16(r3) */
label_800A0D38:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)20, cpu->gpr[7]);   /* stw r7,20(r3) */
label_800A0D3C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)28, cpu->gpr[0]);   /* stw r0,28(r3) */
label_800A0D40:;
    cpu->lr = 0x800A0D44u;   /* continuation of the call at 800A0D40 */
    return 0x80695420u;
label_800A0D4C:;
    cpu->gpr[4] = 0x807C0000u;   /* lis r4,-32644 */
label_800A0D50:;
    cpu->gpr[5] = cpu->gpr[27];   /* or r5, r27, r27 */
label_800A0D54:;
    cpu->gpr[6] = cpu->gpr[28];   /* or r6, r28, r28 */
label_800A0D58:;
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A0D5C:;
    cpu->gpr[4] = cpu->gpr[4] + 29640u;   /* addi r4,r4,29640 */
label_800A0D60:;
    cpu->lr = 0x800A0D64u;   /* the chunk's bl */
    goto label_800A130C;   /* INLINED: the callee cannot return, so its code is in this region */
label_800A130C:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-704; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -704(r1) */
label_800A1310:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800A1314:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)708, cpu->gpr[0]);   /* stw r0,708(r1) */
label_800A1318:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)684; for (u32 k = 27u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 27u), cpu->gpr[k]); }   /* stmw r27, 684(r1) */
label_800A131C:;
    cpu->gpr[31] = cpu->gpr[5];   /* or r31, r5, r5 */
label_800A1320:;
    cpu->gpr[28] = cpu->gpr[3];   /* or r28, r3, r3 */
label_800A1324:;
    cpu->gpr[29] = cpu->gpr[4];   /* or r29, r4, r4 */
label_800A1328:;
    cpu->gpr[30] = cpu->gpr[6];   /* or r30, r6, r6 */
label_800A132C:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_800A1330:;
    cpu->lr = 0x800A1334u;   /* continuation of the call at 800A1330 */
    return 0x8008B138u;
}

u32 tls_native_fn_800A0D44(CPUState* cpu) {
    goto label_800A0D44;   /* the region is a graph: enter at the row's pc */
label_800A0D44:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_800A0D48:;
    mem_write8(cpu, cpu->gpr[13] + (u32)(s32)-26480, (u8)cpu->gpr[0]);   /* stb r0,-26480(r13) */
label_800A0D4C:;
    cpu->gpr[4] = 0x807C0000u;   /* lis r4,-32644 */
label_800A0D50:;
    cpu->gpr[5] = cpu->gpr[27];   /* or r5, r27, r27 */
label_800A0D54:;
    cpu->gpr[6] = cpu->gpr[28];   /* or r6, r28, r28 */
label_800A0D58:;
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_800A0D5C:;
    cpu->gpr[4] = cpu->gpr[4] + 29640u;   /* addi r4,r4,29640 */
label_800A0D60:;
    cpu->lr = 0x800A0D64u;   /* the chunk's bl */
    goto label_800A130C;   /* INLINED: the callee cannot return, so its code is in this region */
label_800A130C:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-704; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -704(r1) */
label_800A1310:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800A1314:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)708, cpu->gpr[0]);   /* stw r0,708(r1) */
label_800A1318:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)684; for (u32 k = 27u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 27u), cpu->gpr[k]); }   /* stmw r27, 684(r1) */
label_800A131C:;
    cpu->gpr[31] = cpu->gpr[5];   /* or r31, r5, r5 */
label_800A1320:;
    cpu->gpr[28] = cpu->gpr[3];   /* or r28, r3, r3 */
label_800A1324:;
    cpu->gpr[29] = cpu->gpr[4];   /* or r29, r4, r4 */
label_800A1328:;
    cpu->gpr[30] = cpu->gpr[6];   /* or r30, r6, r6 */
label_800A132C:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_800A1330:;
    cpu->lr = 0x800A1334u;   /* continuation of the call at 800A1330 */
    return 0x8008B138u;
}
