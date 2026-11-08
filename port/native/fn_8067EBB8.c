/* Port of long2str (0x8067EBB8, recomp/native/8067EBB8_long2str.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8067EBB8  tls_native_fn_8067EBB8  pc  none  yield:0x8067EC8C,yield:0x8067ED7C   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_8067EBB8(CPUState* cpu) {
    goto label_8067EBB8;   /* the region is a graph: enter at the row's pc */
label_8067EBB8:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8067EBBC:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_8067EBC0:;
    mem_write8(cpu, cpu->gpr[4] + (u32)(s32)-1, (u8)cpu->gpr[8]);   /* stb r8,-1(r4) */
label_8067EBC4:;
    cpu->gpr[6] = cpu->gpr[4] + 4294967295u;   /* addi r6,r4,-1 */
label_8067EBC8:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_8067EBCC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067EBFC;   /* 4, 2, 0x8067EBFC */
label_8067EBD0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)12);   /* lwz r0,12(r5) */
label_8067EBD4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8067EBD8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067EBFC;   /* 4, 2, 0x8067EBFC */
label_8067EBDC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[5] + (u32)(s32)3);   /* lbz r0,3(r5) */
label_8067EBE0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8067EBE4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067EBF4;   /* 12, 2, 0x8067EBF4 */
label_8067EBE8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[5] + (u32)(s32)5);   /* lbz r0,5(r5) */
label_8067EBEC:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(111u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x006F */
label_8067EBF0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067EBFC;   /* 12, 2, 0x8067EBFC */
label_8067EBF4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[6];   /* or r3, r6, r6 */
label_8067EBF8:;
    return cpu->lr;   /* blr */
label_8067EBFC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[9] = mem_read8(cpu, cpu->gpr[5] + (u32)(s32)5);   /* lbz r9,5(r5) */
label_8067EC00:;
    { s32 val_a = (s32)(cpu->gpr[9]); s32 val_b = (s32)(100u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r9, 100 */
label_8067EC04:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067EC34;   /* 12, 2, 0x8067EC34 */
label_8067EC08:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[9]); s32 val_b = (s32)(105u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r9, 105 */
label_8067EC0C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067EC34;   /* 12, 2, 0x8067EC34 */
label_8067EC10:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[9]); s32 val_b = (s32)(111u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r9, 111 */
label_8067EC14:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067EC60;   /* 12, 2, 0x8067EC60 */
label_8067EC18:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[9]); s32 val_b = (s32)(117u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r9, 117 */
label_8067EC1C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067EC70;   /* 12, 2, 0x8067EC70 */
label_8067EC20:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[9]); s32 val_b = (s32)(120u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r9, 120 */
label_8067EC24:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067EC80;   /* 12, 2, 0x8067EC80 */
label_8067EC28:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[9]); s32 val_b = (s32)(88u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r9, 88 */
label_8067EC2C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067EC80;   /* 12, 2, 0x8067EC80 */
label_8067EC30:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8067EC8C;   /* b 0x8067EC8C */
label_8067EC34:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8067EC38:;
    cpu->gpr[0] = 10u;   /* li r0,10 */
label_8067EC3C:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8067EC8C;   /* 4, 0, 0x8067EC8C */
label_8067EC40:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    { u32 value = cpu->gpr[3];
      cpu->gpr[9] = (u32)((s32)value >> 31u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 31u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r9, r3, 31 */
label_8067EC44:;
    cpu->gpr[8] = 0x80000000u;   /* lis r8,-32768 */
label_8067EC48:;
    cpu->gpr[8] = cpu->gpr[9] ^ cpu->gpr[8];   /* xor r8, r9, r8 */
label_8067EC4C:;
    cpu->gpr[8] = cpu->gpr[3] | cpu->gpr[8];   /* or. r8, r3, r8 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[8]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8067EC50:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067EC58;   /* 12, 2, 0x8067EC58 */
label_8067EC54:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u - cpu->gpr[3];   /* neg r3, r3 */
label_8067EC58:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[8] = 1u;   /* li r8,1 */
label_8067EC5C:;
    goto label_8067EC8C;   /* b 0x8067EC8C */
label_8067EC60:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8067EC64:;
    mem_write8(cpu, cpu->gpr[5] + (u32)(s32)1, (u8)cpu->gpr[0]);   /* stb r0,1(r5) */
label_8067EC68:;
    cpu->gpr[0] = 8u;   /* li r0,8 */
label_8067EC6C:;
    goto label_8067EC8C;   /* b 0x8067EC8C */
label_8067EC70:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8067EC74:;
    mem_write8(cpu, cpu->gpr[5] + (u32)(s32)1, (u8)cpu->gpr[0]);   /* stb r0,1(r5) */
label_8067EC78:;
    cpu->gpr[0] = 10u;   /* li r0,10 */
label_8067EC7C:;
    goto label_8067EC8C;   /* b 0x8067EC8C */
label_8067EC80:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8067EC84:;
    mem_write8(cpu, cpu->gpr[5] + (u32)(s32)1, (u8)cpu->gpr[0]);   /* stb r0,1(r5) */
label_8067EC88:;
    cpu->gpr[0] = 16u;   /* li r0,16 */
label_8067EC8C:;
    cpu->downcount -= 88u;   /* the chunk pays this on entry */
    { u32 divisor = cpu->gpr[0]; cpu->gpr[9] = divisor == 0 ? 0u : cpu->gpr[3] / divisor; }   /* divwu r9, r3, r0 */
label_8067EC90:;
    cpu->gpr[9] = (u32)((s32)cpu->gpr[9] * (s32)cpu->gpr[0]);   /* mullw r9, r9, r0 */
label_8067EC94:;
    cpu->gpr[11] = cpu->gpr[3] - cpu->gpr[9];   /* subf r11, r9, r3 */
label_8067EC98:;
    { u32 divisor = cpu->gpr[0]; cpu->gpr[3] = divisor == 0 ? 0u : cpu->gpr[3] / divisor; }   /* divwu r3, r3, r0 */
label_8067EC9C:;
    { s32 val_a = (s32)(cpu->gpr[11]); s32 val_b = (s32)(10u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r11, 10 */
label_8067ECA0:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8067ECAC;   /* 4, 0, 0x8067ECAC */
label_8067ECA4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[11] + 48u;   /* addi r11,r11,48 */
label_8067ECA8:;
    goto label_8067ECC4;   /* b 0x8067ECC4 */
label_8067ECAC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[9] = mem_read8(cpu, cpu->gpr[5] + (u32)(s32)5);   /* lbz r9,5(r5) */
label_8067ECB0:;
    cpu->gpr[10] = cpu->gpr[11] + 55u;   /* addi r10,r11,55 */
label_8067ECB4:;
    { u32 val_a = (u32)(cpu->gpr[9]); u32 val_b = (u32)(120u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r9, 0x0078 */
label_8067ECB8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067ECC0;   /* 4, 2, 0x8067ECC0 */
label_8067ECBC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[10] = cpu->gpr[11] + 87u;   /* addi r10,r11,87 */
label_8067ECC0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[10];   /* or r11, r10, r10 */
label_8067ECC4:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8067ECC8:;
    mem_write8(cpu, cpu->gpr[6] + (u32)(s32)-1, (u8)cpu->gpr[11]);   /* stb r11,-1(r6) */
label_8067ECCC:;
    cpu->gpr[6] = cpu->gpr[6] + 4294967295u;   /* addi r6,r6,-1 */
label_8067ECD0:;
    cpu->gpr[7] = cpu->gpr[7] + 1u;   /* addi r7,r7,1 */
label_8067ECD4:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8067EC8Cu;   /* loop yield: hand the head back */
        goto label_8067EC8C;
    }   /* 4, 2, 0x8067EC8C */
label_8067ECD8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0008 */
label_8067ECDC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067ED04;   /* 4, 2, 0x8067ED04 */
label_8067ECE0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[5] + (u32)(s32)3);   /* lbz r3,3(r5) */
label_8067ECE4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8067ECE8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067ED04;   /* 12, 2, 0x8067ED04 */
label_8067ECEC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[6] + (u32)(s32)0);   /* lbz r3,0(r6) */
label_8067ECF0:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(48u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 48 */
label_8067ECF4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067ED04;   /* 12, 2, 0x8067ED04 */
label_8067ECF8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 48u;   /* li r3,48 */
label_8067ECFC:;
    { u32 ea = cpu->gpr[6] + (u32)(s32)-1; mem_write8(cpu, ea, (u8)cpu->gpr[3]); cpu->gpr[6] = ea; }   /* stbu r3,-1(r6) */
label_8067ED00:;
    cpu->gpr[7] = cpu->gpr[7] + 1u;   /* addi r7,r7,1 */
label_8067ED04:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lbz r3,0(r5) */
label_8067ED08:;
    { u32 val_a = (u32)(cpu->gpr[3]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r3, 0x0002 */
label_8067ED0C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067ED58;   /* 4, 2, 0x8067ED58 */
label_8067ED10:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)8);   /* lwz r3,8(r5) */
label_8067ED14:;
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r8, 0 */
label_8067ED18:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)12, cpu->gpr[3]);   /* stw r3,12(r5) */
label_8067ED1C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067ED2C;   /* 4, 2, 0x8067ED2C */
label_8067ED20:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[5] + (u32)(s32)1);   /* lbz r3,1(r5) */
label_8067ED24:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8067ED28:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067ED38;   /* 12, 2, 0x8067ED38 */
label_8067ED2C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)12);   /* lwz r3,12(r5) */
label_8067ED30:;
    cpu->gpr[3] = cpu->gpr[3] + 4294967295u;   /* addi r3,r3,-1 */
label_8067ED34:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)12, cpu->gpr[3]);   /* stw r3,12(r5) */
label_8067ED38:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0010 */
label_8067ED3C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067ED58;   /* 4, 2, 0x8067ED58 */
label_8067ED40:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[5] + (u32)(s32)3);   /* lbz r3,3(r5) */
label_8067ED44:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8067ED48:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067ED58;   /* 12, 2, 0x8067ED58 */
label_8067ED4C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)12);   /* lwz r3,12(r5) */
label_8067ED50:;
    cpu->gpr[3] = cpu->gpr[3] + 4294967294u;   /* addi r3,r3,-2 */
label_8067ED54:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)12, cpu->gpr[3]);   /* stw r3,12(r5) */
label_8067ED58:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)12);   /* lwz r9,12(r5) */
label_8067ED5C:;
    cpu->gpr[3] = cpu->gpr[4] - cpu->gpr[6];   /* subf r3, r6, r4 */
label_8067ED60:;
    cpu->gpr[3] = cpu->gpr[9] + cpu->gpr[3];   /* add r3, r9, r3 */
label_8067ED64:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(509u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 509 */
label_8067ED68:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8067ED74;   /* 4, 1, 0x8067ED74 */
label_8067ED6C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8067ED70:;
    return cpu->lr;   /* blr */
label_8067ED74:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[4] = 48u;   /* li r4,48 */
label_8067ED78:;
    cpu->downcount -= 3u; goto label_8067ED84;   /* b 0x8067ED84 */
label_8067ED7C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[6] + (u32)(s32)-1; mem_write8(cpu, ea, (u8)cpu->gpr[4]); cpu->gpr[6] = ea; }   /* stbu r4,-1(r6) */
label_8067ED80:;
    cpu->gpr[7] = cpu->gpr[7] + 1u;   /* addi r7,r7,1 */
label_8067ED84:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)12);   /* lwz r3,12(r5) */
label_8067ED88:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r7, r3 */
label_8067ED8C:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8067ED7Cu;   /* loop yield: hand the head back */
        goto label_8067ED7C;
    }   /* 12, 0, 0x8067ED7C */
label_8067ED90:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0010 */
label_8067ED94:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067EDB4;   /* 4, 2, 0x8067EDB4 */
label_8067ED98:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[5] + (u32)(s32)3);   /* lbz r0,3(r5) */
label_8067ED9C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8067EDA0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067EDB4;   /* 12, 2, 0x8067EDB4 */
label_8067EDA4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[5] + (u32)(s32)5);   /* lbz r3,5(r5) */
label_8067EDA8:;
    cpu->gpr[0] = 48u;   /* li r0,48 */
label_8067EDAC:;
    mem_write8(cpu, cpu->gpr[6] + (u32)(s32)-1, (u8)cpu->gpr[3]);   /* stb r3,-1(r6) */
label_8067EDB0:;
    { u32 ea = cpu->gpr[6] + (u32)(s32)-2; mem_write8(cpu, ea, (u8)cpu->gpr[0]); cpu->gpr[6] = ea; }   /* stbu r0,-2(r6) */
label_8067EDB4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r8, 0 */
label_8067EDB8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067EDC8;   /* 12, 2, 0x8067EDC8 */
label_8067EDBC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 45u;   /* li r0,45 */
label_8067EDC0:;
    { u32 ea = cpu->gpr[6] + (u32)(s32)-1; mem_write8(cpu, ea, (u8)cpu->gpr[0]); cpu->gpr[6] = ea; }   /* stbu r0,-1(r6) */
label_8067EDC4:;
    goto label_8067EDF0;   /* b 0x8067EDF0 */
label_8067EDC8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[5] + (u32)(s32)1);   /* lbz r0,1(r5) */
label_8067EDCC:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0001 */
label_8067EDD0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067EDE0;   /* 4, 2, 0x8067EDE0 */
label_8067EDD4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 43u;   /* li r0,43 */
label_8067EDD8:;
    { u32 ea = cpu->gpr[6] + (u32)(s32)-1; mem_write8(cpu, ea, (u8)cpu->gpr[0]); cpu->gpr[6] = ea; }   /* stbu r0,-1(r6) */
label_8067EDDC:;
    goto label_8067EDF0;   /* b 0x8067EDF0 */
label_8067EDE0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_8067EDE4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067EDF0;   /* 4, 2, 0x8067EDF0 */
label_8067EDE8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 32u;   /* li r0,32 */
label_8067EDEC:;
    { u32 ea = cpu->gpr[6] + (u32)(s32)-1; mem_write8(cpu, ea, (u8)cpu->gpr[0]); cpu->gpr[6] = ea; }   /* stbu r0,-1(r6) */
label_8067EDF0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[6];   /* or r3, r6, r6 */
label_8067EDF4:;
    return cpu->lr;   /* blr */
}
