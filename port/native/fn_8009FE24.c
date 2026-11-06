/* Port of fn_8009FE24 (0x8009FE24, game_hud.c) - 10 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8009FE24  tls_native_fn_8009FE24  pc  none  yield:0x8009FE94   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x8009FE6C  tls_native_fn_8009FE6C  pc  none  ret:52,yield:0x8009FE94   # piece 1 (returns the caller's lr from r1+52 - 4 columns?)
// PORT-ROW: 0x8009FEBC  tls_native_fn_8009FEBC  pc  none   # piece 2 (returns cpu->lr)
// PORT-ROW: 0x8009FED0  tls_native_fn_8009FED0  pc  none  0x80084684	0x8009FED8   # piece 3
// PORT-ROW: 0x8009FED8  tls_native_fn_8009FED8  pc  none  ret:52,yield:0x8009FE94   # piece 4 (returns the caller's lr from r1+52 - 4 columns?)
// PORT-ROW: 0x8009FF00  tls_native_fn_8009FF00  pc  none  ret:52,yield:0x8009FE94   # piece 5 (returns the caller's lr from r1+52 - 4 columns?)
// PORT-ROW: 0x8009FF20  tls_native_fn_8009FF20  pc  none  ret:52,yield:0x8009FE94   # piece 6 (returns the caller's lr from r1+52 - 4 columns?)
// PORT-ROW: 0x8009FF38  tls_native_fn_8009FF38  pc  none  ret:52,yield:0x8009FE94   # piece 7 (returns the caller's lr from r1+52 - 4 columns?)
// PORT-ROW: 0x8009FF70  tls_native_fn_8009FF70  pc  none  ret:52,yield:0x8009FE94   # piece 8 (returns the caller's lr from r1+52 - 4 columns?)
// PORT-ROW: 0x8009FF9C  tls_native_fn_8009FF9C  pc  none  ret:52,yield:0x8009FE94   # piece 9 (returns the caller's lr from r1+52 - 4 columns?)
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

u32 tls_native_fn_8009FE24(CPUState* cpu) {
    goto label_8009FE24;   /* the region is a graph: enter at the row's pc */
label_8009FE24:;
    cpu->downcount -= 17u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-48; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -48(r1) */
label_8009FE28:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8009FE2C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
label_8009FE30:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)16; for (u32 k = 24u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 24u), cpu->gpr[k]); }   /* stmw r24, 16(r1) */
label_8009FE34:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[13] + (u32)(s32)-26488);   /* lbz r0,-26488(r13) */
label_8009FE38:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009FE3C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FE74;   /* 4, 2, 0x8009FE74 */
label_8009FE40:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    cpu->gpr[6] = 0x807C0000u;   /* lis r6,-32644 */
label_8009FE44:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8009FE48:;
    cpu->gpr[3] = cpu->gpr[6] + 29612u;   /* addi r3,r6,29612 */
label_8009FE4C:;
    cpu->gpr[4] = 0x800A0000u;   /* lis r4,-32758 */
label_8009FE50:;
    cpu->gpr[5] = 0x807C0000u;   /* lis r5,-32644 */
label_8009FE54:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)29612, cpu->gpr[0]);   /* stw r0,29612(r6) */
label_8009FE58:;
    cpu->gpr[4] = cpu->gpr[4] + 4294965004u;   /* addi r4,r4,-2292 */
label_8009FE5C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r3) */
label_8009FE60:;
    cpu->gpr[5] = cpu->gpr[5] + 29600u;   /* addi r5,r5,29600 */
label_8009FE64:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r3) */
label_8009FE68:;
    cpu->lr = 0x8009FE6Cu;   /* continuation of the call at 8009FE68 */
    return 0x80695420u;
label_8009FE74:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[31] = 0x807C0000u;   /* lis r31,-32644 */
label_8009FE78:;
    cpu->gpr[25] = 0u;   /* li r25,0 */
label_8009FE7C:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)29612);   /* lwz r30,29612(r31) */
label_8009FE80:;
    cpu->gpr[26] = cpu->gpr[31] + 29612u;   /* addi r26,r31,29612 */
label_8009FE84:;
    cpu->gpr[27] = 0x800A0000u;   /* lis r27,-32758 */
label_8009FE88:;
    cpu->gpr[28] = 0x807C0000u;   /* lis r28,-32644 */
label_8009FE8C:;
    cpu->gpr[29] = 1u;   /* li r29,1 */
label_8009FE90:;
    goto label_8009FF74;   /* b 0x8009FF74 */
label_8009FE94:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[24] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r24,0(r30) */
label_8009FE98:;
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0xF0FFFFFFu) | (cr_bits << 24u); }   /* cmpwi cr1, r24, 0 */
label_8009FE9C:;
    if ((cpu->cr & 0x02000000u) != 0u) goto label_8009FEE0;   /* 12, 6, 0x8009FEE0 */
label_8009FEA0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)552);   /* lwz r0,552(r24) */
label_8009FEA4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009FEA8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FEE0;   /* 4, 2, 0x8009FEE0 */
label_8009FEAC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x02000000u) != 0u) goto label_8009FED8;   /* 12, 6, 0x8009FED8 */
label_8009FEB0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[24] + 16u;   /* addi r3,r24,16 */
label_8009FEB4:;
    cpu->gpr[4] = 4294967295u;   /* li r4,-1 */
label_8009FEB8:;
    cpu->lr = 0x8009FEBCu;   /* continuation of the call at 8009FEB8 */
    return 0x8008A76Cu;
label_8009FED8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[25]);   /* stw r25,0(r30) */
label_8009FEDC:;
    goto label_8009FF70;   /* b 0x8009FF70 */
label_8009FEE0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r24, 0 */
label_8009FEE4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009FF70;   /* 12, 2, 0x8009FF70 */
label_8009FEE8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[24] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r24,0(r30) */
label_8009FEEC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r0,8(r24) */
label_8009FEF0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009FEF4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FF24;   /* 4, 2, 0x8009FF24 */
label_8009FEF8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
label_8009FEFC:;
    cpu->lr = 0x8009FF00u;   /* continuation of the call at 8009FEFC */
    return 0x80473F50u;
label_8009FF24:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)12);   /* lwz r0,12(r24) */
label_8009FF28:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009FF2C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FF4C;   /* 4, 2, 0x8009FF4C */
label_8009FF30:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[24] + 16u;   /* addi r3,r24,16 */
label_8009FF34:;
    cpu->lr = 0x8009FF38u;   /* continuation of the call at 8009FF34 */
    return 0x8008B140u;
label_8009FF4C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8009FF50:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009FF54:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FF70;   /* 4, 2, 0x8009FF70 */
label_8009FF58:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_8009FF5C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)540);   /* lwz r0,540(r3) */
label_8009FF60:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000001u;   /* rlwinm. r0,r0,0,31,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009FF64:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009FF70;   /* 12, 2, 0x8009FF70 */
label_8009FF68:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[3] + 16u;   /* addi r3,r3,16 */
label_8009FF6C:;
    cpu->lr = 0x8009FF70u;   /* continuation of the call at 8009FF6C */
    return 0x80095CD0u;
label_8009FF70:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_8009FF74:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[13] + (u32)(s32)-26488);   /* lbz r0,-26488(r13) */
label_8009FF78:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009FF7C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FFA0;   /* 4, 2, 0x8009FFA0 */
label_8009FF80:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)29612, cpu->gpr[25]);   /* stw r25,29612(r31) */
label_8009FF84:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_8009FF88:;
    cpu->gpr[4] = cpu->gpr[27] + 4294965004u;   /* addi r4,r27,-2292 */
label_8009FF8C:;
    cpu->gpr[5] = cpu->gpr[28] + 29600u;   /* addi r5,r28,29600 */
label_8009FF90:;
    mem_write32(cpu, cpu->gpr[26] + (u32)(s32)4, cpu->gpr[25]);   /* stw r25,4(r26) */
label_8009FF94:;
    mem_write32(cpu, cpu->gpr[26] + (u32)(s32)8, cpu->gpr[25]);   /* stw r25,8(r26) */
label_8009FF98:;
    cpu->lr = 0x8009FF9Cu;   /* continuation of the call at 8009FF98 */
    return 0x80695420u;
label_8009FFA0:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)4);   /* lwz r0,4(r26) */
label_8009FFA4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)29612);   /* lwz r3,29612(r31) */
label_8009FFA8:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_8009FFAC:;
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[0];   /* add r0, r3, r0 */
label_8009FFB0:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_8009FFB4:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009FE94u;   /* loop yield: hand the head back */
        goto label_8009FE94;
    }   /* 4, 2, 0x8009FE94 */
label_8009FFB8:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)16; for (u32 k = 24u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 24u)); }   /* lmw r24, 16(r1) */
label_8009FFBC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_8009FFC0:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8009FFC4:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_8009FFC8:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8009FE6C(CPUState* cpu) {
    goto label_8009FE6C;   /* the region is a graph: enter at the row's pc */
label_8009FE6C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8009FE70:;
    mem_write8(cpu, cpu->gpr[13] + (u32)(s32)-26488, (u8)cpu->gpr[0]);   /* stb r0,-26488(r13) */
label_8009FE74:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[31] = 0x807C0000u;   /* lis r31,-32644 */
label_8009FE78:;
    cpu->gpr[25] = 0u;   /* li r25,0 */
label_8009FE7C:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)29612);   /* lwz r30,29612(r31) */
label_8009FE80:;
    cpu->gpr[26] = cpu->gpr[31] + 29612u;   /* addi r26,r31,29612 */
label_8009FE84:;
    cpu->gpr[27] = 0x800A0000u;   /* lis r27,-32758 */
label_8009FE88:;
    cpu->gpr[28] = 0x807C0000u;   /* lis r28,-32644 */
label_8009FE8C:;
    cpu->gpr[29] = 1u;   /* li r29,1 */
label_8009FE90:;
    goto label_8009FF74;   /* b 0x8009FF74 */
label_8009FE94:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[24] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r24,0(r30) */
label_8009FE98:;
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0xF0FFFFFFu) | (cr_bits << 24u); }   /* cmpwi cr1, r24, 0 */
label_8009FE9C:;
    if ((cpu->cr & 0x02000000u) != 0u) goto label_8009FEE0;   /* 12, 6, 0x8009FEE0 */
label_8009FEA0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)552);   /* lwz r0,552(r24) */
label_8009FEA4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009FEA8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FEE0;   /* 4, 2, 0x8009FEE0 */
label_8009FEAC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x02000000u) != 0u) goto label_8009FED8;   /* 12, 6, 0x8009FED8 */
label_8009FEB0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[24] + 16u;   /* addi r3,r24,16 */
label_8009FEB4:;
    cpu->gpr[4] = 4294967295u;   /* li r4,-1 */
label_8009FEB8:;
    cpu->lr = 0x8009FEBCu;   /* continuation of the call at 8009FEB8 */
    return 0x8008A76Cu;
label_8009FED8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[25]);   /* stw r25,0(r30) */
label_8009FEDC:;
    goto label_8009FF70;   /* b 0x8009FF70 */
label_8009FEE0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r24, 0 */
label_8009FEE4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009FF70;   /* 12, 2, 0x8009FF70 */
label_8009FEE8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[24] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r24,0(r30) */
label_8009FEEC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r0,8(r24) */
label_8009FEF0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009FEF4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FF24;   /* 4, 2, 0x8009FF24 */
label_8009FEF8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
label_8009FEFC:;
    cpu->lr = 0x8009FF00u;   /* continuation of the call at 8009FEFC */
    return 0x80473F50u;
label_8009FF24:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)12);   /* lwz r0,12(r24) */
label_8009FF28:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009FF2C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FF4C;   /* 4, 2, 0x8009FF4C */
label_8009FF30:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[24] + 16u;   /* addi r3,r24,16 */
label_8009FF34:;
    cpu->lr = 0x8009FF38u;   /* continuation of the call at 8009FF34 */
    return 0x8008B140u;
label_8009FF4C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8009FF50:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009FF54:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FF70;   /* 4, 2, 0x8009FF70 */
label_8009FF58:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_8009FF5C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)540);   /* lwz r0,540(r3) */
label_8009FF60:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000001u;   /* rlwinm. r0,r0,0,31,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009FF64:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009FF70;   /* 12, 2, 0x8009FF70 */
label_8009FF68:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[3] + 16u;   /* addi r3,r3,16 */
label_8009FF6C:;
    cpu->lr = 0x8009FF70u;   /* continuation of the call at 8009FF6C */
    return 0x80095CD0u;
label_8009FF70:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_8009FF74:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[13] + (u32)(s32)-26488);   /* lbz r0,-26488(r13) */
label_8009FF78:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009FF7C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FFA0;   /* 4, 2, 0x8009FFA0 */
label_8009FF80:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)29612, cpu->gpr[25]);   /* stw r25,29612(r31) */
label_8009FF84:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_8009FF88:;
    cpu->gpr[4] = cpu->gpr[27] + 4294965004u;   /* addi r4,r27,-2292 */
label_8009FF8C:;
    cpu->gpr[5] = cpu->gpr[28] + 29600u;   /* addi r5,r28,29600 */
label_8009FF90:;
    mem_write32(cpu, cpu->gpr[26] + (u32)(s32)4, cpu->gpr[25]);   /* stw r25,4(r26) */
label_8009FF94:;
    mem_write32(cpu, cpu->gpr[26] + (u32)(s32)8, cpu->gpr[25]);   /* stw r25,8(r26) */
label_8009FF98:;
    cpu->lr = 0x8009FF9Cu;   /* continuation of the call at 8009FF98 */
    return 0x80695420u;
label_8009FFA0:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)4);   /* lwz r0,4(r26) */
label_8009FFA4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)29612);   /* lwz r3,29612(r31) */
label_8009FFA8:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_8009FFAC:;
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[0];   /* add r0, r3, r0 */
label_8009FFB0:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_8009FFB4:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009FE94u;   /* loop yield: hand the head back */
        goto label_8009FE94;
    }   /* 4, 2, 0x8009FE94 */
label_8009FFB8:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)16; for (u32 k = 24u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 24u)); }   /* lmw r24, 16(r1) */
label_8009FFBC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_8009FFC0:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8009FFC4:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_8009FFC8:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8009FEBC(CPUState* cpu) {
    goto label_8009FEBC;   /* the region is a graph: enter at the row's pc */
label_8009FEBC:;
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r24, 0 */
label_8009FEC0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009FED0;   /* 12, 2, 0x8009FED0 */
label_8009FEC4:;
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
label_8009FEC8:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_8009FECC:;
    cpu->lr = 0x8009FED0u;   /* continuation of the call at 8009FECC */
    return 0x80473E8Cu;
label_8009FED0:;
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
label_8009FED4:;
    cpu->lr = 0x8009FED8u;   /* continuation of the call at 8009FED4 */
    return 0x80084684u;
}

u32 tls_native_fn_8009FED0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
    cpu->lr = 0x8009FED8u;
    return 0x80084684u;
}

u32 tls_native_fn_8009FED8(CPUState* cpu) {
    goto label_8009FED8;   /* the region is a graph: enter at the row's pc */
label_8009FE94:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[24] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r24,0(r30) */
label_8009FE98:;
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0xF0FFFFFFu) | (cr_bits << 24u); }   /* cmpwi cr1, r24, 0 */
label_8009FE9C:;
    if ((cpu->cr & 0x02000000u) != 0u) goto label_8009FEE0;   /* 12, 6, 0x8009FEE0 */
label_8009FEA0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)552);   /* lwz r0,552(r24) */
label_8009FEA4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009FEA8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FEE0;   /* 4, 2, 0x8009FEE0 */
label_8009FEAC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x02000000u) != 0u) goto label_8009FED8;   /* 12, 6, 0x8009FED8 */
label_8009FEB0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[24] + 16u;   /* addi r3,r24,16 */
label_8009FEB4:;
    cpu->gpr[4] = 4294967295u;   /* li r4,-1 */
label_8009FEB8:;
    cpu->lr = 0x8009FEBCu;   /* continuation of the call at 8009FEB8 */
    return 0x8008A76Cu;
label_8009FED8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[25]);   /* stw r25,0(r30) */
label_8009FEDC:;
    goto label_8009FF70;   /* b 0x8009FF70 */
label_8009FEE0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r24, 0 */
label_8009FEE4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009FF70;   /* 12, 2, 0x8009FF70 */
label_8009FEE8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[24] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r24,0(r30) */
label_8009FEEC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r0,8(r24) */
label_8009FEF0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009FEF4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FF24;   /* 4, 2, 0x8009FF24 */
label_8009FEF8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
label_8009FEFC:;
    cpu->lr = 0x8009FF00u;   /* continuation of the call at 8009FEFC */
    return 0x80473F50u;
label_8009FF24:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)12);   /* lwz r0,12(r24) */
label_8009FF28:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009FF2C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FF4C;   /* 4, 2, 0x8009FF4C */
label_8009FF30:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[24] + 16u;   /* addi r3,r24,16 */
label_8009FF34:;
    cpu->lr = 0x8009FF38u;   /* continuation of the call at 8009FF34 */
    return 0x8008B140u;
label_8009FF4C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8009FF50:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009FF54:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FF70;   /* 4, 2, 0x8009FF70 */
label_8009FF58:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_8009FF5C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)540);   /* lwz r0,540(r3) */
label_8009FF60:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000001u;   /* rlwinm. r0,r0,0,31,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009FF64:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009FF70;   /* 12, 2, 0x8009FF70 */
label_8009FF68:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[3] + 16u;   /* addi r3,r3,16 */
label_8009FF6C:;
    cpu->lr = 0x8009FF70u;   /* continuation of the call at 8009FF6C */
    return 0x80095CD0u;
label_8009FF70:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_8009FF74:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[13] + (u32)(s32)-26488);   /* lbz r0,-26488(r13) */
label_8009FF78:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009FF7C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FFA0;   /* 4, 2, 0x8009FFA0 */
label_8009FF80:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)29612, cpu->gpr[25]);   /* stw r25,29612(r31) */
label_8009FF84:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_8009FF88:;
    cpu->gpr[4] = cpu->gpr[27] + 4294965004u;   /* addi r4,r27,-2292 */
label_8009FF8C:;
    cpu->gpr[5] = cpu->gpr[28] + 29600u;   /* addi r5,r28,29600 */
label_8009FF90:;
    mem_write32(cpu, cpu->gpr[26] + (u32)(s32)4, cpu->gpr[25]);   /* stw r25,4(r26) */
label_8009FF94:;
    mem_write32(cpu, cpu->gpr[26] + (u32)(s32)8, cpu->gpr[25]);   /* stw r25,8(r26) */
label_8009FF98:;
    cpu->lr = 0x8009FF9Cu;   /* continuation of the call at 8009FF98 */
    return 0x80695420u;
label_8009FFA0:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)4);   /* lwz r0,4(r26) */
label_8009FFA4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)29612);   /* lwz r3,29612(r31) */
label_8009FFA8:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_8009FFAC:;
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[0];   /* add r0, r3, r0 */
label_8009FFB0:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_8009FFB4:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009FE94u;   /* loop yield: hand the head back */
        goto label_8009FE94;
    }   /* 4, 2, 0x8009FE94 */
label_8009FFB8:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)16; for (u32 k = 24u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 24u)); }   /* lmw r24, 16(r1) */
label_8009FFBC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_8009FFC0:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8009FFC4:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_8009FFC8:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8009FF00(CPUState* cpu) {
    goto label_8009FF00;   /* the region is a graph: enter at the row's pc */
label_8009FE94:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[24] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r24,0(r30) */
label_8009FE98:;
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0xF0FFFFFFu) | (cr_bits << 24u); }   /* cmpwi cr1, r24, 0 */
label_8009FE9C:;
    if ((cpu->cr & 0x02000000u) != 0u) goto label_8009FEE0;   /* 12, 6, 0x8009FEE0 */
label_8009FEA0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)552);   /* lwz r0,552(r24) */
label_8009FEA4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009FEA8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FEE0;   /* 4, 2, 0x8009FEE0 */
label_8009FEAC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x02000000u) != 0u) goto label_8009FED8;   /* 12, 6, 0x8009FED8 */
label_8009FEB0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[24] + 16u;   /* addi r3,r24,16 */
label_8009FEB4:;
    cpu->gpr[4] = 4294967295u;   /* li r4,-1 */
label_8009FEB8:;
    cpu->lr = 0x8009FEBCu;   /* continuation of the call at 8009FEB8 */
    return 0x8008A76Cu;
label_8009FED8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[25]);   /* stw r25,0(r30) */
label_8009FEDC:;
    goto label_8009FF70;   /* b 0x8009FF70 */
label_8009FEE0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r24, 0 */
label_8009FEE4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009FF70;   /* 12, 2, 0x8009FF70 */
label_8009FEE8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[24] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r24,0(r30) */
label_8009FEEC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r0,8(r24) */
label_8009FEF0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009FEF4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FF24;   /* 4, 2, 0x8009FF24 */
label_8009FEF8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
label_8009FEFC:;
    cpu->lr = 0x8009FF00u;   /* continuation of the call at 8009FEFC */
    return 0x80473F50u;
label_8009FF00:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009FF04:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009FF10;   /* 12, 2, 0x8009FF10 */
label_8009FF08:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8009FF0C:;
    goto label_8009FF50;   /* b 0x8009FF50 */
label_8009FF10:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
label_8009FF14:;
    cpu->lr = 0x8009FF18u;   /* the chunk's bl */
    goto label_800A005C;   /* INLINED: the callee cannot return, so its code is in this region */
label_8009FF24:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)12);   /* lwz r0,12(r24) */
label_8009FF28:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009FF2C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FF4C;   /* 4, 2, 0x8009FF4C */
label_8009FF30:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[24] + 16u;   /* addi r3,r24,16 */
label_8009FF34:;
    cpu->lr = 0x8009FF38u;   /* continuation of the call at 8009FF34 */
    return 0x8008B140u;
label_8009FF4C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8009FF50:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009FF54:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FF70;   /* 4, 2, 0x8009FF70 */
label_8009FF58:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_8009FF5C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)540);   /* lwz r0,540(r3) */
label_8009FF60:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000001u;   /* rlwinm. r0,r0,0,31,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009FF64:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009FF70;   /* 12, 2, 0x8009FF70 */
label_8009FF68:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[3] + 16u;   /* addi r3,r3,16 */
label_8009FF6C:;
    cpu->lr = 0x8009FF70u;   /* continuation of the call at 8009FF6C */
    return 0x80095CD0u;
label_8009FF70:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_8009FF74:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[13] + (u32)(s32)-26488);   /* lbz r0,-26488(r13) */
label_8009FF78:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009FF7C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FFA0;   /* 4, 2, 0x8009FFA0 */
label_8009FF80:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)29612, cpu->gpr[25]);   /* stw r25,29612(r31) */
label_8009FF84:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_8009FF88:;
    cpu->gpr[4] = cpu->gpr[27] + 4294965004u;   /* addi r4,r27,-2292 */
label_8009FF8C:;
    cpu->gpr[5] = cpu->gpr[28] + 29600u;   /* addi r5,r28,29600 */
label_8009FF90:;
    mem_write32(cpu, cpu->gpr[26] + (u32)(s32)4, cpu->gpr[25]);   /* stw r25,4(r26) */
label_8009FF94:;
    mem_write32(cpu, cpu->gpr[26] + (u32)(s32)8, cpu->gpr[25]);   /* stw r25,8(r26) */
label_8009FF98:;
    cpu->lr = 0x8009FF9Cu;   /* continuation of the call at 8009FF98 */
    return 0x80695420u;
label_8009FFA0:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)4);   /* lwz r0,4(r26) */
label_8009FFA4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)29612);   /* lwz r3,29612(r31) */
label_8009FFA8:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_8009FFAC:;
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[0];   /* add r0, r3, r0 */
label_8009FFB0:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_8009FFB4:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009FE94u;   /* loop yield: hand the head back */
        goto label_8009FE94;
    }   /* 4, 2, 0x8009FE94 */
label_8009FFB8:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)16; for (u32 k = 24u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 24u)); }   /* lmw r24, 16(r1) */
label_8009FFBC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_8009FFC0:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8009FFC4:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_8009FFC8:;
    return cpu->lr;   /* blr */
label_800A005C:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-2704; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -2704(r1) */
label_800A0060:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800A0064:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)2708, cpu->gpr[0]);   /* stw r0,2708(r1) */
label_800A0068:;
    cpu->gpr[0] = 2696u;   /* li r0,2696 */
label_800A006C:;
    cpu->gpr[11] = cpu->gpr[1] + 2688u;   /* addi r11,r1,2688 */
label_800A0070:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)2688, cpu->fpr[31]);   /* stfd f31,2688(r1) */
label_800A0074:;
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + cpu->gpr[0], false, 0u, true, 0x800A0074u);   /* psq_stx f31, r1, r0, 0, 0 */
label_800A0078:;
    cpu->lr = 0x800A007Cu;   /* continuation of the call at 800A0078 */
    return 0x80695EA8u;
}

u32 tls_native_fn_8009FF20(CPUState* cpu) {
    goto label_8009FF20;   /* the region is a graph: enter at the row's pc */
label_8009FE94:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[24] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r24,0(r30) */
label_8009FE98:;
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0xF0FFFFFFu) | (cr_bits << 24u); }   /* cmpwi cr1, r24, 0 */
label_8009FE9C:;
    if ((cpu->cr & 0x02000000u) != 0u) goto label_8009FEE0;   /* 12, 6, 0x8009FEE0 */
label_8009FEA0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)552);   /* lwz r0,552(r24) */
label_8009FEA4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009FEA8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FEE0;   /* 4, 2, 0x8009FEE0 */
label_8009FEAC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x02000000u) != 0u) goto label_8009FED8;   /* 12, 6, 0x8009FED8 */
label_8009FEB0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[24] + 16u;   /* addi r3,r24,16 */
label_8009FEB4:;
    cpu->gpr[4] = 4294967295u;   /* li r4,-1 */
label_8009FEB8:;
    cpu->lr = 0x8009FEBCu;   /* continuation of the call at 8009FEB8 */
    return 0x8008A76Cu;
label_8009FED8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[25]);   /* stw r25,0(r30) */
label_8009FEDC:;
    goto label_8009FF70;   /* b 0x8009FF70 */
label_8009FEE0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r24, 0 */
label_8009FEE4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009FF70;   /* 12, 2, 0x8009FF70 */
label_8009FEE8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[24] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r24,0(r30) */
label_8009FEEC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r0,8(r24) */
label_8009FEF0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009FEF4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FF24;   /* 4, 2, 0x8009FF24 */
label_8009FEF8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
label_8009FEFC:;
    cpu->lr = 0x8009FF00u;   /* continuation of the call at 8009FEFC */
    return 0x80473F50u;
label_8009FF20:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)8, cpu->gpr[29]);   /* stw r29,8(r24) */
label_8009FF24:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)12);   /* lwz r0,12(r24) */
label_8009FF28:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009FF2C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FF4C;   /* 4, 2, 0x8009FF4C */
label_8009FF30:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[24] + 16u;   /* addi r3,r24,16 */
label_8009FF34:;
    cpu->lr = 0x8009FF38u;   /* continuation of the call at 8009FF34 */
    return 0x8008B140u;
label_8009FF4C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8009FF50:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009FF54:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FF70;   /* 4, 2, 0x8009FF70 */
label_8009FF58:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_8009FF5C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)540);   /* lwz r0,540(r3) */
label_8009FF60:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000001u;   /* rlwinm. r0,r0,0,31,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009FF64:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009FF70;   /* 12, 2, 0x8009FF70 */
label_8009FF68:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[3] + 16u;   /* addi r3,r3,16 */
label_8009FF6C:;
    cpu->lr = 0x8009FF70u;   /* continuation of the call at 8009FF6C */
    return 0x80095CD0u;
label_8009FF70:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_8009FF74:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[13] + (u32)(s32)-26488);   /* lbz r0,-26488(r13) */
label_8009FF78:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009FF7C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FFA0;   /* 4, 2, 0x8009FFA0 */
label_8009FF80:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)29612, cpu->gpr[25]);   /* stw r25,29612(r31) */
label_8009FF84:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_8009FF88:;
    cpu->gpr[4] = cpu->gpr[27] + 4294965004u;   /* addi r4,r27,-2292 */
label_8009FF8C:;
    cpu->gpr[5] = cpu->gpr[28] + 29600u;   /* addi r5,r28,29600 */
label_8009FF90:;
    mem_write32(cpu, cpu->gpr[26] + (u32)(s32)4, cpu->gpr[25]);   /* stw r25,4(r26) */
label_8009FF94:;
    mem_write32(cpu, cpu->gpr[26] + (u32)(s32)8, cpu->gpr[25]);   /* stw r25,8(r26) */
label_8009FF98:;
    cpu->lr = 0x8009FF9Cu;   /* continuation of the call at 8009FF98 */
    return 0x80695420u;
label_8009FFA0:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)4);   /* lwz r0,4(r26) */
label_8009FFA4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)29612);   /* lwz r3,29612(r31) */
label_8009FFA8:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_8009FFAC:;
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[0];   /* add r0, r3, r0 */
label_8009FFB0:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_8009FFB4:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009FE94u;   /* loop yield: hand the head back */
        goto label_8009FE94;
    }   /* 4, 2, 0x8009FE94 */
label_8009FFB8:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)16; for (u32 k = 24u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 24u)); }   /* lmw r24, 16(r1) */
label_8009FFBC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_8009FFC0:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8009FFC4:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_8009FFC8:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8009FF38(CPUState* cpu) {
    goto label_8009FF38;   /* the region is a graph: enter at the row's pc */
label_8009FE94:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[24] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r24,0(r30) */
label_8009FE98:;
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0xF0FFFFFFu) | (cr_bits << 24u); }   /* cmpwi cr1, r24, 0 */
label_8009FE9C:;
    if ((cpu->cr & 0x02000000u) != 0u) goto label_8009FEE0;   /* 12, 6, 0x8009FEE0 */
label_8009FEA0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)552);   /* lwz r0,552(r24) */
label_8009FEA4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009FEA8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FEE0;   /* 4, 2, 0x8009FEE0 */
label_8009FEAC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x02000000u) != 0u) goto label_8009FED8;   /* 12, 6, 0x8009FED8 */
label_8009FEB0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[24] + 16u;   /* addi r3,r24,16 */
label_8009FEB4:;
    cpu->gpr[4] = 4294967295u;   /* li r4,-1 */
label_8009FEB8:;
    cpu->lr = 0x8009FEBCu;   /* continuation of the call at 8009FEB8 */
    return 0x8008A76Cu;
label_8009FED8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[25]);   /* stw r25,0(r30) */
label_8009FEDC:;
    goto label_8009FF70;   /* b 0x8009FF70 */
label_8009FEE0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r24, 0 */
label_8009FEE4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009FF70;   /* 12, 2, 0x8009FF70 */
label_8009FEE8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[24] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r24,0(r30) */
label_8009FEEC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r0,8(r24) */
label_8009FEF0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009FEF4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FF24;   /* 4, 2, 0x8009FF24 */
label_8009FEF8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
label_8009FEFC:;
    cpu->lr = 0x8009FF00u;   /* continuation of the call at 8009FEFC */
    return 0x80473F50u;
label_8009FF24:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)12);   /* lwz r0,12(r24) */
label_8009FF28:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009FF2C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FF4C;   /* 4, 2, 0x8009FF4C */
label_8009FF30:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[24] + 16u;   /* addi r3,r24,16 */
label_8009FF34:;
    cpu->lr = 0x8009FF38u;   /* continuation of the call at 8009FF34 */
    return 0x8008B140u;
label_8009FF38:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009FF3C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009FF48;   /* 12, 2, 0x8009FF48 */
label_8009FF40:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_8009FF44:;
    goto label_8009FF50;   /* b 0x8009FF50 */
label_8009FF48:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[24] + (u32)(s32)12, cpu->gpr[29]);   /* stw r29,12(r24) */
label_8009FF4C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8009FF50:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009FF54:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FF70;   /* 4, 2, 0x8009FF70 */
label_8009FF58:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_8009FF5C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)540);   /* lwz r0,540(r3) */
label_8009FF60:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000001u;   /* rlwinm. r0,r0,0,31,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009FF64:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009FF70;   /* 12, 2, 0x8009FF70 */
label_8009FF68:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[3] + 16u;   /* addi r3,r3,16 */
label_8009FF6C:;
    cpu->lr = 0x8009FF70u;   /* continuation of the call at 8009FF6C */
    return 0x80095CD0u;
label_8009FF70:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_8009FF74:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[13] + (u32)(s32)-26488);   /* lbz r0,-26488(r13) */
label_8009FF78:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009FF7C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FFA0;   /* 4, 2, 0x8009FFA0 */
label_8009FF80:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)29612, cpu->gpr[25]);   /* stw r25,29612(r31) */
label_8009FF84:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_8009FF88:;
    cpu->gpr[4] = cpu->gpr[27] + 4294965004u;   /* addi r4,r27,-2292 */
label_8009FF8C:;
    cpu->gpr[5] = cpu->gpr[28] + 29600u;   /* addi r5,r28,29600 */
label_8009FF90:;
    mem_write32(cpu, cpu->gpr[26] + (u32)(s32)4, cpu->gpr[25]);   /* stw r25,4(r26) */
label_8009FF94:;
    mem_write32(cpu, cpu->gpr[26] + (u32)(s32)8, cpu->gpr[25]);   /* stw r25,8(r26) */
label_8009FF98:;
    cpu->lr = 0x8009FF9Cu;   /* continuation of the call at 8009FF98 */
    return 0x80695420u;
label_8009FFA0:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)4);   /* lwz r0,4(r26) */
label_8009FFA4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)29612);   /* lwz r3,29612(r31) */
label_8009FFA8:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_8009FFAC:;
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[0];   /* add r0, r3, r0 */
label_8009FFB0:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_8009FFB4:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009FE94u;   /* loop yield: hand the head back */
        goto label_8009FE94;
    }   /* 4, 2, 0x8009FE94 */
label_8009FFB8:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)16; for (u32 k = 24u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 24u)); }   /* lmw r24, 16(r1) */
label_8009FFBC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_8009FFC0:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8009FFC4:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_8009FFC8:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8009FF70(CPUState* cpu) {
    goto label_8009FF70;   /* the region is a graph: enter at the row's pc */
label_8009FE94:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[24] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r24,0(r30) */
label_8009FE98:;
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0xF0FFFFFFu) | (cr_bits << 24u); }   /* cmpwi cr1, r24, 0 */
label_8009FE9C:;
    if ((cpu->cr & 0x02000000u) != 0u) goto label_8009FEE0;   /* 12, 6, 0x8009FEE0 */
label_8009FEA0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)552);   /* lwz r0,552(r24) */
label_8009FEA4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009FEA8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FEE0;   /* 4, 2, 0x8009FEE0 */
label_8009FEAC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x02000000u) != 0u) goto label_8009FED8;   /* 12, 6, 0x8009FED8 */
label_8009FEB0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[24] + 16u;   /* addi r3,r24,16 */
label_8009FEB4:;
    cpu->gpr[4] = 4294967295u;   /* li r4,-1 */
label_8009FEB8:;
    cpu->lr = 0x8009FEBCu;   /* continuation of the call at 8009FEB8 */
    return 0x8008A76Cu;
label_8009FED8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[25]);   /* stw r25,0(r30) */
label_8009FEDC:;
    goto label_8009FF70;   /* b 0x8009FF70 */
label_8009FEE0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r24, 0 */
label_8009FEE4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009FF70;   /* 12, 2, 0x8009FF70 */
label_8009FEE8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[24] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r24,0(r30) */
label_8009FEEC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r0,8(r24) */
label_8009FEF0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009FEF4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FF24;   /* 4, 2, 0x8009FF24 */
label_8009FEF8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
label_8009FEFC:;
    cpu->lr = 0x8009FF00u;   /* continuation of the call at 8009FEFC */
    return 0x80473F50u;
label_8009FF24:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)12);   /* lwz r0,12(r24) */
label_8009FF28:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009FF2C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FF4C;   /* 4, 2, 0x8009FF4C */
label_8009FF30:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[24] + 16u;   /* addi r3,r24,16 */
label_8009FF34:;
    cpu->lr = 0x8009FF38u;   /* continuation of the call at 8009FF34 */
    return 0x8008B140u;
label_8009FF4C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8009FF50:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009FF54:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FF70;   /* 4, 2, 0x8009FF70 */
label_8009FF58:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_8009FF5C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)540);   /* lwz r0,540(r3) */
label_8009FF60:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000001u;   /* rlwinm. r0,r0,0,31,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009FF64:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009FF70;   /* 12, 2, 0x8009FF70 */
label_8009FF68:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[3] + 16u;   /* addi r3,r3,16 */
label_8009FF6C:;
    cpu->lr = 0x8009FF70u;   /* continuation of the call at 8009FF6C */
    return 0x80095CD0u;
label_8009FF70:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_8009FF74:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[13] + (u32)(s32)-26488);   /* lbz r0,-26488(r13) */
label_8009FF78:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009FF7C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FFA0;   /* 4, 2, 0x8009FFA0 */
label_8009FF80:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)29612, cpu->gpr[25]);   /* stw r25,29612(r31) */
label_8009FF84:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_8009FF88:;
    cpu->gpr[4] = cpu->gpr[27] + 4294965004u;   /* addi r4,r27,-2292 */
label_8009FF8C:;
    cpu->gpr[5] = cpu->gpr[28] + 29600u;   /* addi r5,r28,29600 */
label_8009FF90:;
    mem_write32(cpu, cpu->gpr[26] + (u32)(s32)4, cpu->gpr[25]);   /* stw r25,4(r26) */
label_8009FF94:;
    mem_write32(cpu, cpu->gpr[26] + (u32)(s32)8, cpu->gpr[25]);   /* stw r25,8(r26) */
label_8009FF98:;
    cpu->lr = 0x8009FF9Cu;   /* continuation of the call at 8009FF98 */
    return 0x80695420u;
label_8009FFA0:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)4);   /* lwz r0,4(r26) */
label_8009FFA4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)29612);   /* lwz r3,29612(r31) */
label_8009FFA8:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_8009FFAC:;
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[0];   /* add r0, r3, r0 */
label_8009FFB0:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_8009FFB4:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009FE94u;   /* loop yield: hand the head back */
        goto label_8009FE94;
    }   /* 4, 2, 0x8009FE94 */
label_8009FFB8:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)16; for (u32 k = 24u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 24u)); }   /* lmw r24, 16(r1) */
label_8009FFBC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_8009FFC0:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8009FFC4:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_8009FFC8:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8009FF9C(CPUState* cpu) {
    goto label_8009FF9C;   /* the region is a graph: enter at the row's pc */
label_8009FE94:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[24] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r24,0(r30) */
label_8009FE98:;
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0xF0FFFFFFu) | (cr_bits << 24u); }   /* cmpwi cr1, r24, 0 */
label_8009FE9C:;
    if ((cpu->cr & 0x02000000u) != 0u) goto label_8009FEE0;   /* 12, 6, 0x8009FEE0 */
label_8009FEA0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)552);   /* lwz r0,552(r24) */
label_8009FEA4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009FEA8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FEE0;   /* 4, 2, 0x8009FEE0 */
label_8009FEAC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x02000000u) != 0u) goto label_8009FED8;   /* 12, 6, 0x8009FED8 */
label_8009FEB0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[24] + 16u;   /* addi r3,r24,16 */
label_8009FEB4:;
    cpu->gpr[4] = 4294967295u;   /* li r4,-1 */
label_8009FEB8:;
    cpu->lr = 0x8009FEBCu;   /* continuation of the call at 8009FEB8 */
    return 0x8008A76Cu;
label_8009FED8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[25]);   /* stw r25,0(r30) */
label_8009FEDC:;
    goto label_8009FF70;   /* b 0x8009FF70 */
label_8009FEE0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[24]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r24, 0 */
label_8009FEE4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009FF70;   /* 12, 2, 0x8009FF70 */
label_8009FEE8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[24] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r24,0(r30) */
label_8009FEEC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)8);   /* lwz r0,8(r24) */
label_8009FEF0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009FEF4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FF24;   /* 4, 2, 0x8009FF24 */
label_8009FEF8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
label_8009FEFC:;
    cpu->lr = 0x8009FF00u;   /* continuation of the call at 8009FEFC */
    return 0x80473F50u;
label_8009FF24:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)12);   /* lwz r0,12(r24) */
label_8009FF28:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009FF2C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FF4C;   /* 4, 2, 0x8009FF4C */
label_8009FF30:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[24] + 16u;   /* addi r3,r24,16 */
label_8009FF34:;
    cpu->lr = 0x8009FF38u;   /* continuation of the call at 8009FF34 */
    return 0x8008B140u;
label_8009FF4C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8009FF50:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009FF54:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FF70;   /* 4, 2, 0x8009FF70 */
label_8009FF58:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)0);   /* lwz r3,0(r30) */
label_8009FF5C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)540);   /* lwz r0,540(r3) */
label_8009FF60:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000001u;   /* rlwinm. r0,r0,0,31,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009FF64:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009FF70;   /* 12, 2, 0x8009FF70 */
label_8009FF68:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[3] + 16u;   /* addi r3,r3,16 */
label_8009FF6C:;
    cpu->lr = 0x8009FF70u;   /* continuation of the call at 8009FF6C */
    return 0x80095CD0u;
label_8009FF70:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_8009FF74:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[13] + (u32)(s32)-26488);   /* lbz r0,-26488(r13) */
label_8009FF78:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8009FF7C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009FFA0;   /* 4, 2, 0x8009FFA0 */
label_8009FF80:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)29612, cpu->gpr[25]);   /* stw r25,29612(r31) */
label_8009FF84:;
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
label_8009FF88:;
    cpu->gpr[4] = cpu->gpr[27] + 4294965004u;   /* addi r4,r27,-2292 */
label_8009FF8C:;
    cpu->gpr[5] = cpu->gpr[28] + 29600u;   /* addi r5,r28,29600 */
label_8009FF90:;
    mem_write32(cpu, cpu->gpr[26] + (u32)(s32)4, cpu->gpr[25]);   /* stw r25,4(r26) */
label_8009FF94:;
    mem_write32(cpu, cpu->gpr[26] + (u32)(s32)8, cpu->gpr[25]);   /* stw r25,8(r26) */
label_8009FF98:;
    cpu->lr = 0x8009FF9Cu;   /* continuation of the call at 8009FF98 */
    return 0x80695420u;
label_8009FF9C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write8(cpu, cpu->gpr[13] + (u32)(s32)-26488, (u8)cpu->gpr[29]);   /* stb r29,-26488(r13) */
label_8009FFA0:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)4);   /* lwz r0,4(r26) */
label_8009FFA4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)29612);   /* lwz r3,29612(r31) */
label_8009FFA8:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_8009FFAC:;
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[0];   /* add r0, r3, r0 */
label_8009FFB0:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_8009FFB4:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009FE94u;   /* loop yield: hand the head back */
        goto label_8009FE94;
    }   /* 4, 2, 0x8009FE94 */
label_8009FFB8:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)16; for (u32 k = 24u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 24u)); }   /* lmw r24, 16(r1) */
label_8009FFBC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_8009FFC0:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8009FFC4:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_8009FFC8:;
    return cpu->lr;   /* blr */
}
