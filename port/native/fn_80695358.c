/* Port of __va_arg (0x80695358, recomp/native/80695358___va_arg.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80695358  tls_native_fn_80695358  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80695358(CPUState* cpu) {
    goto label_80695358;   /* the region is a graph: enter at the row's pc */
label_80695358:;
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lbz r7,0(r3) */
label_8069535C:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 3 */
label_80695360:;
    cpu->gpr[6] = cpu->gpr[3];   /* or r6, r3, r3 */
label_80695364:;
    cpu->gpr[0] = 8u;   /* li r0,8 */
label_80695368:;
    cpu->gpr[7] = (u32)(s32)(s8)cpu->gpr[7];   /* extsb r7, r7 */
label_8069536C:;
    cpu->gpr[8] = 4u;   /* li r8,4 */
label_80695370:;
    cpu->gpr[9] = 1u;   /* li r9,1 */
label_80695374:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80695378:;
    cpu->gpr[10] = 0u;   /* li r10,0 */
label_8069537C:;
    cpu->gpr[11] = 4u;   /* li r11,4 */
label_80695380:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8069539C;   /* 4, 2, 0x8069539C */
label_80695384:;
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)1);   /* lbz r7,1(r3) */
label_80695388:;
    cpu->gpr[6] = cpu->gpr[3] + 1u;   /* addi r6,r3,1 */
label_8069538C:;
    cpu->gpr[8] = 8u;   /* li r8,8 */
label_80695390:;
    cpu->gpr[10] = 32u;   /* li r10,32 */
label_80695394:;
    cpu->gpr[7] = (u32)(s32)(s8)cpu->gpr[7];   /* extsb r7, r7 */
label_80695398:;
    cpu->gpr[11] = 8u;   /* li r11,8 */
label_8069539C:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 2 */
label_806953A0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806953BC;   /* 4, 2, 0x806953BC */
label_806953A4:;
    cpu->gpr[0] = cpu->gpr[7] & 0x00000001u;   /* rlwinm. r0,r7,0,31,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806953A8:;
    cpu->gpr[8] = 8u;   /* li r8,8 */
label_806953AC:;
    cpu->gpr[0] = 7u;   /* li r0,7 */
label_806953B0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806953B8;   /* 12, 2, 0x806953B8 */
label_806953B4:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_806953B8:;
    cpu->gpr[9] = 2u;   /* li r9,2 */
label_806953BC:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r7, r0 */
label_806953C0:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_806953E4;   /* 4, 0, 0x806953E4 */
label_806953C4:;
    cpu->gpr[7] = cpu->gpr[7] + cpu->gpr[5];   /* add r7, r7, r5 */
label_806953C8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r0,8(r3) */
label_806953CC:;
    cpu->gpr[5] = (u32)((s32)cpu->gpr[7] * (s32)cpu->gpr[11]);   /* mullw r5, r7, r11 */
label_806953D0:;
    cpu->gpr[3] = cpu->gpr[0] + cpu->gpr[10];   /* add r3, r0, r10 */
label_806953D4:;
    cpu->gpr[0] = cpu->gpr[7] + cpu->gpr[9];   /* add r0, r7, r9 */
label_806953D8:;
    mem_write8(cpu, cpu->gpr[6] + (u32)(s32)0, (u8)cpu->gpr[0]);   /* stb r0,0(r6) */
label_806953DC:;
    cpu->gpr[5] = cpu->gpr[5] + cpu->gpr[3];   /* add r5, r5, r3 */
label_806953E0:;
    goto label_8069540C;   /* b 0x8069540C */
label_806953E4:;
    cpu->gpr[0] = 8u;   /* li r0,8 */
label_806953E8:;
    mem_write8(cpu, cpu->gpr[6] + (u32)(s32)0, (u8)cpu->gpr[0]);   /* stb r0,0(r6) */
label_806953EC:;
    cpu->gpr[0] = cpu->gpr[8] + 4294967295u;   /* addi r0,r8,-1 */
label_806953F0:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r5,4(r3) */
label_806953F4:;
    cpu->gpr[6] = ~(cpu->gpr[0] | cpu->gpr[0]);   /* nor r6, r0, r0 */
label_806953F8:;
    cpu->gpr[5] = cpu->gpr[8] + cpu->gpr[5];   /* add r5, r8, r5 */
label_806953FC:;
    cpu->gpr[0] = cpu->gpr[5] + 4294967295u;   /* addi r0,r5,-1 */
label_80695400:;
    cpu->gpr[5] = cpu->gpr[6] & cpu->gpr[0];   /* and r5, r6, r0 */
label_80695404:;
    cpu->gpr[0] = cpu->gpr[5] + cpu->gpr[8];   /* add r0, r5, r8 */
label_80695408:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r3) */
label_8069540C:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80695410:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80695418;   /* 4, 2, 0x80695418 */
label_80695414:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r5,0(r5) */
label_80695418:;
    cpu->gpr[3] = cpu->gpr[5];   /* or r3, r5, r5 */
label_8069541C:;
    return cpu->lr;   /* blr */
}
