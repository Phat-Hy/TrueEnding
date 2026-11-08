/* Port of fn_800A19B8 (0x800A19B8, recomp/native/800A19B8_fn_800A19B8.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800A19B8  tls_native_fn_800A19B8  pc  none  yield:0x800A19E0   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_800A19B8(CPUState* cpu) {
    goto label_800A19B8;   /* the region is a graph: enter at the row's pc */
label_800A19B8:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
label_800A19BC:;
    cpu->gpr[11] = 0u;   /* li r11,0 */
label_800A19C0:;
    cpu->gpr[10] = 1u;   /* li r10,1 */
label_800A19C4:;
    cpu->gpr[12] = cpu->gpr[3] + 4u;   /* addi r12,r3,4 */
label_800A19C8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
label_800A19CC:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[11]);   /* stw r11,0(r5) */
label_800A19D0:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r31,4(r3) */
label_800A19D4:;
    mem_write8(cpu, cpu->gpr[6] + (u32)(s32)0, (u8)cpu->gpr[10]);   /* stb r10,0(r6) */
label_800A19D8:;
    mem_write8(cpu, cpu->gpr[7] + (u32)(s32)0, (u8)cpu->gpr[10]);   /* stb r10,0(r7) */
label_800A19DC:;
    goto label_800A1A24;   /* b 0x800A1A24 */
label_800A19E0:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r9,4(r4) */
label_800A19E4:;
    cpu->gpr[12] = cpu->gpr[31];   /* or r12, r31, r31 */
label_800A19E8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)20);   /* lwz r0,20(r31) */
label_800A19EC:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r8,0(r4) */
label_800A19F0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)16);   /* lwz r3,16(r31) */
label_800A19F4:;
    { u32 a = ~cpu->gpr[0]; u32 b = cpu->gpr[9];
      u64 wide = (u64)b + (u64)a + 1u;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfc r0, r0, r9 */
label_800A19F8:;
    { u32 a = ~cpu->gpr[3]; u32 b = cpu->gpr[8];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r3, r8 */
label_800A19FC:;
    { u32 a = ~cpu->gpr[9]; u32 b = cpu->gpr[9];
      u32 carry = (cpu->xer >> 29) & 1u;
      u64 wide = (u64)a + (u64)b + carry;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfe r0, r9, r9 */
label_800A1A00:;
    cpu->gpr[0] = (u32)(0u - cpu->gpr[0]);   /* neg. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_800A1A04:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800A1A14;   /* 12, 2, 0x800A1A14 */
label_800A1A08:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r31,0(r31) */
label_800A1A0C:;
    mem_write8(cpu, cpu->gpr[6] + (u32)(s32)0, (u8)cpu->gpr[10]);   /* stb r10,0(r6) */
label_800A1A10:;
    goto label_800A1A24;   /* b 0x800A1A24 */
label_800A1A14:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[31]);   /* stw r31,0(r5) */
label_800A1A18:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r31,4(r31) */
label_800A1A1C:;
    mem_write8(cpu, cpu->gpr[6] + (u32)(s32)0, (u8)cpu->gpr[11]);   /* stb r11,0(r6) */
label_800A1A20:;
    mem_write8(cpu, cpu->gpr[7] + (u32)(s32)0, (u8)cpu->gpr[11]);   /* stb r11,0(r7) */
label_800A1A24:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 0 */
label_800A1A28:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800A19E0u;   /* loop yield: hand the head back */
        goto label_800A19E0;
    }   /* 4, 2, 0x800A19E0 */
label_800A1A2C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
label_800A1A30:;
    cpu->gpr[3] = cpu->gpr[12];   /* or r3, r12, r12 */
label_800A1A34:;
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
label_800A1A38:;
    return cpu->lr;   /* blr */
}
