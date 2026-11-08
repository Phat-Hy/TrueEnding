/* Port of fn_80683BB0 (0x80683BB0, recomp/native/80683BB0_fn_80683BB0.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80683BB0  tls_native_fn_80683BB0  pc  none  yield:0x80683C64   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80683BB0(CPUState* cpu) {
    goto label_80683BB0;   /* the region is a graph: enter at the row's pc */
label_80683BB0:;
    cpu->downcount -= 30u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-80; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -80(r1) */
label_80683BB4:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80683BB8:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80683BBC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[0]);   /* stw r0,84(r1) */
label_80683BC0:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)20; for (u32 k = 17u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 17u), cpu->gpr[k]); }   /* stmw r17, 20(r1) */
label_80683BC4:;
    cpu->gpr[27] = 0u;   /* li r27,0 */
label_80683BC8:;
    cpu->gpr[17] = cpu->gpr[3];   /* or r17, r3, r3 */
label_80683BCC:;
    cpu->gpr[18] = cpu->gpr[4];   /* or r18, r4, r4 */
label_80683BD0:;
    cpu->gpr[19] = cpu->gpr[5];   /* or r19, r5, r5 */
label_80683BD4:;
    cpu->gpr[20] = cpu->gpr[6];   /* or r20, r6, r6 */
label_80683BD8:;
    cpu->gpr[21] = cpu->gpr[7];   /* or r21, r7, r7 */
label_80683BDC:;
    cpu->gpr[22] = cpu->gpr[8];   /* or r22, r8, r8 */
label_80683BE0:;
    cpu->gpr[23] = cpu->gpr[9];   /* or r23, r9, r9 */
label_80683BE4:;
    cpu->gpr[28] = 1u;   /* li r28,1 */
label_80683BE8:;
    cpu->gpr[26] = 0u;   /* li r26,0 */
label_80683BEC:;
    cpu->gpr[25] = 0u;   /* li r25,0 */
label_80683BF0:;
    cpu->gpr[24] = 0u;   /* li r24,0 */
label_80683BF4:;
    mem_write32(cpu, cpu->gpr[9] + (u32)(s32)0, cpu->gpr[27]);   /* stw r27,0(r9) */
label_80683BF8:;
    mem_write32(cpu, cpu->gpr[8] + (u32)(s32)0, cpu->gpr[27]);   /* stw r27,0(r8) */
label_80683BFC:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_80683C18;   /* 12, 0, 0x80683C18 */
label_80683C00:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 1 */
label_80683C04:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80683C18;   /* 12, 2, 0x80683C18 */
label_80683C08:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(36u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 36 */
label_80683C0C:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80683C18;   /* 12, 1, 0x80683C18 */
label_80683C10:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 1 */
label_80683C14:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_80683C20;   /* 4, 0, 0x80683C20 */
label_80683C18:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[28] = 64u;   /* li r28,64 */
label_80683C1C:;
    goto label_80683C40;   /* b 0x80683C40 */
label_80683C20:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[19];   /* or r12, r19, r19 */
label_80683C24:;
    cpu->gpr[3] = cpu->gpr[20];   /* or r3, r20, r20 */
label_80683C28:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80683C2C:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80683C30:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80683C34:;
    cpu->gpr[27] = 1u;   /* li r27,1 */
label_80683C38:;
    cpu->lr = 0x80683C3Cu;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_80683C40:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[17]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r17, 0 */
label_80683C44:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80683C50;   /* 12, 2, 0x80683C50 */
label_80683C48:;
    cpu->downcount -= 41u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 4294967295u;   /* li r0,-1 */
label_80683C4C:;
    { u32 divisor = cpu->gpr[17]; cpu->gpr[24] = divisor == 0 ? 0u : cpu->gpr[0] / divisor; }   /* divwu r24, r0, r17 */
label_80683C50:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_80683C54:;
    cpu->gpr[30] = 1u;   /* li r30,1 */
label_80683C58:;
    cpu->gpr[31] = 4294967295u;   /* li r31,-1 */
label_80683C5C:;
    cpu->gpr[29] = cpu->gpr[3] + 4294947712u;   /* addi r29,r3,-19584 */
label_80683C60:;
    goto label_80683F60;   /* b 0x80683F60 */
label_80683C64:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 1 */
label_80683C68:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80683C90;   /* 12, 2, 0x80683C90 */
label_80683C6C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 2 */
label_80683C70:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80683D50;   /* 12, 2, 0x80683D50 */
label_80683C74:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 4 */
label_80683C78:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80683D98;   /* 12, 2, 0x80683D98 */
label_80683C7C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 8 */
label_80683C80:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80683DE8;   /* 12, 2, 0x80683DE8 */
label_80683C84:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 16 */
label_80683C88:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80683DE8;   /* 12, 2, 0x80683DE8 */
label_80683C8C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80683F60;   /* b 0x80683F60 */
label_80683C90:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(255u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r4, 0x00FF */
label_80683C94:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_80683C98:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80683CA0;   /* 12, 1, 0x80683CA0 */
label_80683C9C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80683CA0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80683CA4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80683CB0;   /* 12, 2, 0x80683CB0 */
label_80683CA8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80683CAC:;
    goto label_80683CC4;   /* b 0x80683CC4 */
label_80683CB0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)56);   /* lwz r3,56(r29) */
label_80683CB4:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r4, 1, 0, 30 */
label_80683CB8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r3,8(r3) */
label_80683CBC:;
    cpu->gpr[0] = mem_read16(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lhzx r0, r3, r0 */
label_80683CC0:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000100u;   /* rlwinm r0,r0,0,23,23 */
label_80683CC4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80683CC8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80683CF0;   /* 12, 2, 0x80683CF0 */
label_80683CCC:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[19];   /* or r12, r19, r19 */
label_80683CD0:;
    cpu->gpr[3] = cpu->gpr[20];   /* or r3, r20, r20 */
label_80683CD4:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80683CD8:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80683CDC:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80683CE0:;
    cpu->lr = 0x80683CE4u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_80683CF0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(43u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 43 */
label_80683CF4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80683D1C;   /* 4, 2, 0x80683D1C */
label_80683CF8:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[19];   /* or r12, r19, r19 */
label_80683CFC:;
    cpu->gpr[3] = cpu->gpr[20];   /* or r3, r20, r20 */
label_80683D00:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80683D04:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80683D08:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80683D0C:;
    cpu->gpr[27] = cpu->gpr[27] + 1u;   /* addi r27,r27,1 */
label_80683D10:;
    cpu->lr = 0x80683D14u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_80683D1C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(45u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 45 */
label_80683D20:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80683D48;   /* 4, 2, 0x80683D48 */
label_80683D24:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[19];   /* or r12, r19, r19 */
label_80683D28:;
    cpu->gpr[3] = cpu->gpr[20];   /* or r3, r20, r20 */
label_80683D2C:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80683D30:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80683D34:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80683D38:;
    cpu->gpr[27] = cpu->gpr[27] + 1u;   /* addi r27,r27,1 */
label_80683D3C:;
    cpu->lr = 0x80683D40u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_80683D48:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[28] = 2u;   /* li r28,2 */
label_80683D4C:;
    goto label_80683F60;   /* b 0x80683F60 */
label_80683D50:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[17]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r17, 0 */
label_80683D54:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80683D60;   /* 12, 2, 0x80683D60 */
label_80683D58:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[17]); s32 val_b = (s32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r17, 16 */
label_80683D5C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80683D90;   /* 4, 2, 0x80683D90 */
label_80683D60:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(48u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 48 */
label_80683D64:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80683D90;   /* 4, 2, 0x80683D90 */
label_80683D68:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[19];   /* or r12, r19, r19 */
label_80683D6C:;
    cpu->gpr[3] = cpu->gpr[20];   /* or r3, r20, r20 */
label_80683D70:;
    cpu->gpr[28] = 4u;   /* li r28,4 */
label_80683D74:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80683D78:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80683D7C:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80683D80:;
    cpu->gpr[27] = cpu->gpr[27] + 1u;   /* addi r27,r27,1 */
label_80683D84:;
    cpu->lr = 0x80683D88u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_80683D90:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[28] = 8u;   /* li r28,8 */
label_80683D94:;
    goto label_80683F60;   /* b 0x80683F60 */
label_80683D98:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(88u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 88 */
label_80683D9C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80683DA8;   /* 12, 2, 0x80683DA8 */
label_80683DA0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(120u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 120 */
label_80683DA4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80683DD4;   /* 4, 2, 0x80683DD4 */
label_80683DA8:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[19];   /* or r12, r19, r19 */
label_80683DAC:;
    cpu->gpr[3] = cpu->gpr[20];   /* or r3, r20, r20 */
label_80683DB0:;
    cpu->gpr[17] = 16u;   /* li r17,16 */
label_80683DB4:;
    cpu->gpr[28] = 8u;   /* li r28,8 */
label_80683DB8:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80683DBC:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80683DC0:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80683DC4:;
    cpu->gpr[27] = cpu->gpr[27] + 1u;   /* addi r27,r27,1 */
label_80683DC8:;
    cpu->lr = 0x80683DCCu;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_80683DD4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[17]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r17, 0 */
label_80683DD8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80683DE0;   /* 4, 2, 0x80683DE0 */
label_80683DDC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[17] = 8u;   /* li r17,8 */
label_80683DE0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[28] = 16u;   /* li r28,16 */
label_80683DE4:;
    goto label_80683F60;   /* b 0x80683F60 */
label_80683DE8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[17]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r17, 0 */
label_80683DEC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80683DF4;   /* 4, 2, 0x80683DF4 */
label_80683DF0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[17] = 10u;   /* li r17,10 */
label_80683DF4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r24, 0 */
label_80683DF8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80683E00;   /* 4, 2, 0x80683E00 */
label_80683DFC:;
    cpu->downcount -= 40u;   /* the chunk pays this on entry */
    { u32 divisor = cpu->gpr[17]; cpu->gpr[24] = divisor == 0 ? 0u : cpu->gpr[31] / divisor; }   /* divwu r24, r31, r17 */
label_80683E00:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(255u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r4, 0x00FF */
label_80683E04:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_80683E08:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80683E10;   /* 12, 1, 0x80683E10 */
label_80683E0C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80683E10:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80683E14:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80683E20;   /* 12, 2, 0x80683E20 */
label_80683E18:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80683E1C:;
    goto label_80683E34;   /* b 0x80683E34 */
label_80683E20:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)56);   /* lwz r3,56(r29) */
label_80683E24:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r4, 1, 0, 30 */
label_80683E28:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r3,8(r3) */
label_80683E2C:;
    cpu->gpr[0] = mem_read16(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lhzx r0, r3, r0 */
label_80683E30:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000008u;   /* rlwinm r0,r0,0,28,28 */
label_80683E34:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80683E38:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80683E60;   /* 12, 2, 0x80683E60 */
label_80683E3C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 4294967248u;   /* addi r4,r4,-48 */
label_80683E40:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(cpu->gpr[17]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r4, r17 */
label_80683E44:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_80683F18;   /* 12, 0, 0x80683F18 */
label_80683E48:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 16 */
label_80683E4C:;
    cpu->gpr[28] = 64u;   /* li r28,64 */
label_80683E50:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80683E58;   /* 4, 2, 0x80683E58 */
label_80683E54:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[28] = 32u;   /* li r28,32 */
label_80683E58:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 48u;   /* addi r4,r4,48 */
label_80683E5C:;
    goto label_80683F60;   /* b 0x80683F60 */
label_80683E60:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(255u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r4, 0x00FF */
label_80683E64:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_80683E68:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80683E70;   /* 12, 1, 0x80683E70 */
label_80683E6C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80683E70:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80683E74:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80683E80;   /* 12, 2, 0x80683E80 */
label_80683E78:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80683E7C:;
    goto label_80683E94;   /* b 0x80683E94 */
label_80683E80:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)56);   /* lwz r3,56(r29) */
label_80683E84:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 1) & 0xFFFFFFFEu;   /* rlwinm r0, r4, 1, 0, 30 */
label_80683E88:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r3,8(r3) */
label_80683E8C:;
    cpu->gpr[0] = mem_read16(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lhzx r0, r3, r0 */
label_80683E90:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000001u;   /* rlwinm r0,r0,0,31,31 */
label_80683E94:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80683E98:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80683ED4;   /* 12, 2, 0x80683ED4 */
label_80683E9C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(255u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r4, 0x00FF */
label_80683EA0:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_80683EA4:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80683EAC;   /* 12, 1, 0x80683EAC */
label_80683EA8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80683EAC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80683EB0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80683EBC;   /* 12, 2, 0x80683EBC */
label_80683EB4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[4];   /* or r3, r4, r4 */
label_80683EB8:;
    goto label_80683EC8;   /* b 0x80683EC8 */
label_80683EBC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)56);   /* lwz r3,56(r29) */
label_80683EC0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r3,12(r3) */
label_80683EC4:;
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[3] + cpu->gpr[4]);   /* lbzx r3, r3, r4 */
label_80683EC8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] + 4294967241u;   /* addi r0,r3,-55 */
label_80683ECC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[17]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r17 */
label_80683ED0:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_80683EEC;   /* 12, 0, 0x80683EEC */
label_80683ED4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 16 */
label_80683ED8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80683EE4;   /* 4, 2, 0x80683EE4 */
label_80683EDC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[28] = 32u;   /* li r28,32 */
label_80683EE0:;
    goto label_80683F60;   /* b 0x80683F60 */
label_80683EE4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[28] = 64u;   /* li r28,64 */
label_80683EE8:;
    goto label_80683F60;   /* b 0x80683F60 */
label_80683EEC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(255u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r4, 0x00FF */
label_80683EF0:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_80683EF4:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80683EFC;   /* 12, 1, 0x80683EFC */
label_80683EF8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_80683EFC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80683F00:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80683F08;   /* 12, 2, 0x80683F08 */
label_80683F04:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_80683F14;   /* b 0x80683F14 */
label_80683F08:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)56);   /* lwz r3,56(r29) */
label_80683F0C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r3,12(r3) */
label_80683F10:;
    cpu->gpr[4] = mem_read8(cpu, cpu->gpr[3] + cpu->gpr[4]);   /* lbzx r4, r3, r4 */
label_80683F14:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 4294967241u;   /* addi r4,r4,-55 */
label_80683F18:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[25]); u32 val_b = (u32)(cpu->gpr[24]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r25, r24 */
label_80683F1C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80683F24;   /* 4, 1, 0x80683F24 */
label_80683F20:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)0, cpu->gpr[30]);   /* stw r30,0(r23) */
label_80683F24:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[25] = (u32)((s32)cpu->gpr[25] * (s32)cpu->gpr[17]);   /* mullw r25, r25, r17 */
label_80683F28:;
    { u64 res = (u64)(u32)4294967295u + (u64)(~cpu->gpr[25]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r25, -1 */
label_80683F2C:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r0 */
label_80683F30:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_80683F38;   /* 4, 1, 0x80683F38 */
label_80683F34:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[23] + (u32)(s32)0, cpu->gpr[30]);   /* stw r30,0(r23) */
label_80683F38:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[19];   /* or r12, r19, r19 */
label_80683F3C:;
    cpu->gpr[25] = cpu->gpr[25] + cpu->gpr[4];   /* add r25, r25, r4 */
label_80683F40:;
    cpu->gpr[3] = cpu->gpr[20];   /* or r3, r20, r20 */
label_80683F44:;
    cpu->gpr[28] = 16u;   /* li r28,16 */
label_80683F48:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80683F4C:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_80683F50:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80683F54:;
    cpu->gpr[27] = cpu->gpr[27] + 1u;   /* addi r27,r27,1 */
label_80683F58:;
    cpu->lr = 0x80683F5Cu;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_80683F60:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(cpu->gpr[18]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r27, r18 */
label_80683F64:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80683F78;   /* 12, 1, 0x80683F78 */
label_80683F68:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(4294967295u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, -1 */
label_80683F6C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80683F78;   /* 12, 2, 0x80683F78 */
label_80683F70:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[28] & 0x00000060u;   /* rlwinm. r0,r28,0,25,26 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80683F74:;
    if ((cpu->cr & 0x20000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80683C64u;   /* loop yield: hand the head back */
        goto label_80683C64;
    }   /* 12, 2, 0x80683C64 */
label_80683F78:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[28] & 0x00000034u;   /* andi. r0, r28, 0x0034 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80683F7C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80683F8C;   /* 4, 2, 0x80683F8C */
label_80683F80:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[25] = 0u;   /* li r25,0 */
label_80683F84:;
    mem_write32(cpu, cpu->gpr[21] + (u32)(s32)0, cpu->gpr[25]);   /* stw r25,0(r21) */
label_80683F88:;
    goto label_80683F98;   /* b 0x80683F98 */
label_80683F8C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[27] + cpu->gpr[26];   /* add r3, r27, r26 */
label_80683F90:;
    cpu->gpr[0] = cpu->gpr[3] + 4294967295u;   /* addi r0,r3,-1 */
label_80683F94:;
    mem_write32(cpu, cpu->gpr[21] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r21) */
label_80683F98:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[19];   /* or r12, r19, r19 */
label_80683F9C:;
    cpu->gpr[3] = cpu->gpr[20];   /* or r3, r20, r20 */
label_80683FA0:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_80683FA4:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80683FA8:;
    cpu->lr = 0x80683FACu;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
}
