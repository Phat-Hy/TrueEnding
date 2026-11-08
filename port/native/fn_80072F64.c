/* Port of fn_80072F64 (0x80072F64, recomp/native/80072F64_fn_80072F64.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80072F64  tls_native_fn_80072F64  pc  none  yield:0x80072F9C,yield:0x8007303C   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80072F64(CPUState* cpu) {
    goto label_80072F64;   /* the region is a graph: enter at the row's pc */
label_80072F64:;
    cpu->downcount -= 14u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)228);   /* lwz r0,228(r4) */
label_80072F68:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_80072F6C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[5]);   /* stw r5,0(r3) */
label_80072F70:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_80072F74:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80072F78:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)8, cpu->gpr[6]);   /* stw r6,8(r3) */
label_80072F7C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)12, cpu->gpr[6]);   /* stw r6,12(r3) */
label_80072F80:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)16, cpu->gpr[6]);   /* stw r6,16(r3) */
label_80072F84:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)20, cpu->gpr[6]);   /* stw r6,20(r3) */
label_80072F88:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)24, cpu->gpr[6]);   /* stw r6,24(r3) */
label_80072F8C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)28, cpu->gpr[6]);   /* stw r6,28(r3) */
label_80072F90:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)32, cpu->gpr[6]);   /* stw r6,32(r3) */
label_80072F94:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r3) */
label_80072F98:;
    goto label_80072FFC;   /* b 0x80072FFC */
label_80072F9C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)248);   /* lwz r5,248(r4) */
label_80072FA0:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[5] + cpu->gpr[7]);   /* lwzx r5, r5, r7 */
label_80072FA4:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)16);   /* lwz r5,16(r5) */
label_80072FA8:;
    cpu->gpr[0] = cpu->gpr[5] + 4294967295u;   /* addi r0,r5,-1 */
label_80072FAC:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0002 */
label_80072FB0:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80072FD8;   /* 4, 1, 0x80072FD8 */
label_80072FB4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_80072FB8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80072FC8;   /* 12, 2, 0x80072FC8 */
label_80072FBC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 4 */
label_80072FC0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80072FE8;   /* 12, 2, 0x80072FE8 */
label_80072FC4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80072FF4;   /* b 0x80072FF4 */
label_80072FC8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r5,8(r3) */
label_80072FCC:;
    cpu->gpr[0] = cpu->gpr[5] + 1u;   /* addi r0,r5,1 */
label_80072FD0:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r3) */
label_80072FD4:;
    goto label_80072FF4;   /* b 0x80072FF4 */
label_80072FD8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r5,12(r3) */
label_80072FDC:;
    cpu->gpr[0] = cpu->gpr[5] + 1u;   /* addi r0,r5,1 */
label_80072FE0:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r3) */
label_80072FE4:;
    goto label_80072FF4;   /* b 0x80072FF4 */
label_80072FE8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lwz r5,16(r3) */
label_80072FEC:;
    cpu->gpr[0] = cpu->gpr[5] + 1u;   /* addi r0,r5,1 */
label_80072FF0:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)16, cpu->gpr[0]);   /* stw r0,16(r3) */
label_80072FF4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[7] + 4u;   /* addi r7,r7,4 */
label_80072FF8:;
    cpu->gpr[8] = cpu->gpr[8] + 1u;   /* addi r8,r8,1 */
label_80072FFC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)236);   /* lwz r0,236(r4) */
label_80073000:;
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r8, r0 */
label_80073004:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80072F9Cu;   /* loop yield: hand the head back */
        goto label_80072F9C;
    }   /* 12, 0, 0x80072F9C */
label_80073008:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)400);   /* lwz r5,400(r4) */
label_8007300C:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_80073010:;
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)316);   /* lwz r9,316(r4) */
label_80073014:;
    cpu->gpr[8] = 7u;   /* li r8,7 */
label_80073018:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)20, cpu->gpr[5]);   /* stw r5,20(r3) */
label_8007301C:;
    cpu->gpr[6] = cpu->gpr[4] + 404u;   /* addi r6,r4,404 */
label_80073020:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80073024:;
    cpu->gpr[5] = 0x80770000u;   /* lis r5,-32649 */
label_80073028:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)24, cpu->gpr[9]);   /* stw r9,24(r3) */
label_8007302C:;
    cpu->gpr[9] = 0x80770000u;   /* lis r9,-32649 */
label_80073030:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)28, cpu->gpr[0]);   /* stw r0,28(r3) */
label_80073034:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)32, cpu->gpr[8]);   /* stw r8,32(r3) */
label_80073038:;
    goto label_80073184;   /* b 0x80073184 */
label_8007303C:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    cpu->gpr[11] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)12);   /* lwz r11,12(r6) */
label_80073040:;
    cpu->gpr[10] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)16);   /* lwz r10,16(r6) */
label_80073044:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)20);   /* lwz r8,20(r6) */
label_80073048:;
    { u32 sh = cpu->gpr[11] & 63u; cpu->gpr[11] = (sh > 31u) ? 0u : (cpu->gpr[0] << sh); }   /* slw r11, r0, r11 */
label_8007304C:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)28);   /* lwz r12,28(r3) */
label_80073050:;
    { u32 sh = cpu->gpr[10] & 63u; cpu->gpr[10] = (sh > 31u) ? 0u : (cpu->gpr[0] << sh); }   /* slw r10, r0, r10 */
label_80073054:;
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(14u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r8, 14 */
label_80073058:;
    cpu->gpr[8] = cpu->gpr[12] | cpu->gpr[11];   /* or r8, r12, r11 */
label_8007305C:;
    cpu->gpr[8] = cpu->gpr[8] | cpu->gpr[10];   /* or r8, r8, r10 */
label_80073060:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)28, cpu->gpr[8]);   /* stw r8,28(r3) */
label_80073064:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007308C;   /* 12, 2, 0x8007308C */
label_80073068:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)24);   /* lwz r8,24(r6) */
label_8007306C:;
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(14u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r8, 14 */
label_80073070:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007308C;   /* 12, 2, 0x8007308C */
label_80073074:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)28);   /* lwz r8,28(r6) */
label_80073078:;
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(14u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r8, 14 */
label_8007307C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007308C;   /* 12, 2, 0x8007308C */
label_80073080:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)32);   /* lwz r8,32(r6) */
label_80073084:;
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(14u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r8, 14 */
label_80073088:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800730EC;   /* 4, 2, 0x800730EC */
label_8007308C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)36);   /* lwz r8,36(r6) */
label_80073090:;
    cpu->gpr[10] = cpu->gpr[8] + 4294967284u;   /* addi r10,r8,-12 */
label_80073094:;
    { u32 val_a = (u32)(cpu->gpr[10]); u32 val_b = (u32)(19u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r10, 0x0013 */
label_80073098:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_800730EC;   /* 12, 1, 0x800730EC */
label_8007309C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[8] = cpu->gpr[5] + 31832u;   /* addi r8,r5,31832 */
label_800730A0:;
    cpu->gpr[10] = tls_rotl32(cpu->gpr[10], 2) & 0xFFFFFFFCu;   /* rlwinm r10, r10, 2, 0, 29 */
label_800730A4:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[8] + cpu->gpr[10]);   /* lwzx r8, r8, r10 */
label_800730A8:;
    cpu->ctr = cpu->gpr[8];   /* mtctr r8 */
label_800730AC:;
    return cpu->ctr & ~3u;   /* bctr: the target is DATA-DEPENDENT - the chassis dispatches it, and lr is untouched (no link) */
label_800730EC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)60);   /* lwz r8,60(r6) */
label_800730F0:;
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r8, 6 */
label_800730F4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007311C;   /* 12, 2, 0x8007311C */
label_800730F8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)64);   /* lwz r8,64(r6) */
label_800730FC:;
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r8, 6 */
label_80073100:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007311C;   /* 12, 2, 0x8007311C */
label_80073104:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)68);   /* lwz r8,68(r6) */
label_80073108:;
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r8, 6 */
label_8007310C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8007311C;   /* 12, 2, 0x8007311C */
label_80073110:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)72);   /* lwz r8,72(r6) */
label_80073114:;
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(6u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r8, 6 */
label_80073118:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8007317C;   /* 4, 2, 0x8007317C */
label_8007311C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)76);   /* lwz r8,76(r6) */
label_80073120:;
    cpu->gpr[10] = cpu->gpr[8] + 4294967280u;   /* addi r10,r8,-16 */
label_80073124:;
    { u32 val_a = (u32)(cpu->gpr[10]); u32 val_b = (u32)(15u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r10, 0x000F */
label_80073128:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_8007317C;   /* 12, 1, 0x8007317C */
label_8007312C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[8] = cpu->gpr[9] + 31768u;   /* addi r8,r9,31768 */
label_80073130:;
    cpu->gpr[10] = tls_rotl32(cpu->gpr[10], 2) & 0xFFFFFFFCu;   /* rlwinm r10, r10, 2, 0, 29 */
label_80073134:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[8] + cpu->gpr[10]);   /* lwzx r8, r8, r10 */
label_80073138:;
    cpu->ctr = cpu->gpr[8];   /* mtctr r8 */
label_8007313C:;
    return cpu->ctr & ~3u;   /* bctr: the target is DATA-DEPENDENT - the chassis dispatches it, and lr is untouched (no link) */
label_8007317C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[6] + 136u;   /* addi r6,r6,136 */
label_80073180:;
    cpu->gpr[7] = cpu->gpr[7] + 1u;   /* addi r7,r7,1 */
label_80073184:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)400);   /* lwz r8,400(r4) */
label_80073188:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(cpu->gpr[8]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r7, r8 */
label_8007318C:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8007303Cu;   /* loop yield: hand the head back */
        goto label_8007303C;
    }   /* 12, 0, 0x8007303C */
label_80073190:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    return cpu->lr;   /* blr */
}
