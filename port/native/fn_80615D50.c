/* Port of GXInitLightSpot (0x80615D50, recomp/native/80615D50_GXInitLightSpot.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80615D50  tls_native_fn_80615D50  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80615D50(CPUState* cpu) {
    goto label_80615D50;   /* the region is a graph: enter at the row's pc */
label_80615D50:;
    { s32 val_a = (s32)(cpu->gpr[9]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r9, 0 */
label_80615D54:;
    cpu->gpr[10] = 0u;   /* li r10,0 */
label_80615D58:;
    { u32 rot = tls_rotl32(cpu->gpr[4], 1u);
      cpu->gpr[10] = (cpu->gpr[10] & 0xFFFFFFFDu) | (rot & 0x00000002u); }   /* rlwimi r10, r4, 1, 30, 30 */
label_80615D5C:;
    cpu->gpr[11] = cpu->gpr[3] & 0x00000003u;   /* rlwinm r11,r3,0,30,31 */
label_80615D60:;
    { u32 rot = tls_rotl32(cpu->gpr[6], 0u);
      cpu->gpr[10] = (cpu->gpr[10] & 0xFFFFFFFEu) | (rot & 0x00000001u); }   /* rlwimi r10, r6, 0, 31, 31 */
label_80615D64:;
    { u32 rot = tls_rotl32(cpu->gpr[5], 6u);
      cpu->gpr[10] = (cpu->gpr[10] & 0xFFFFFFBFu) | (rot & 0x00000040u); }   /* rlwimi r10, r5, 6, 25, 25 */
label_80615D68:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80615D70;   /* 4, 2, 0x80615D70 */
label_80615D6C:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_80615D70:;
    { u64 res = (u64)(u32)2u + (u64)(~cpu->gpr[9]) + 1u;
      cpu->gpr[5] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r5, r9, 2 */
label_80615D74:;
    cpu->gpr[4] = cpu->gpr[9] + 4294967294u;   /* addi r4,r9,-2 */
label_80615D78:;
    cpu->gpr[4] = cpu->gpr[5] | cpu->gpr[4];   /* or r4, r5, r4 */
label_80615D7C:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r5,376(r2) */
label_80615D80:;
    cpu->gpr[0] = 0u - cpu->gpr[9];   /* neg r0, r9 */
label_80615D84:;
    { u32 rot = tls_rotl32(cpu->gpr[8], 7u);
      cpu->gpr[10] = (cpu->gpr[10] & 0xFFFFFE7Fu) | (rot & 0x00000180u); }   /* rlwimi r10, r8, 7, 23, 24 */
label_80615D88:;
    { u32 rot = tls_rotl32(cpu->gpr[4], 10u);
      cpu->gpr[10] = (cpu->gpr[10] & 0xFFFFFDFFu) | (rot & 0x00000200u); }   /* rlwimi r10, r4, 10, 22, 22 */
label_80615D8C:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[11], 2) & 0xFFFFFFFCu;   /* rlwinm r4, r11, 2, 0, 29 */
label_80615D90:;
    cpu->gpr[0] = cpu->gpr[0] | cpu->gpr[9];   /* or r0, r0, r9 */
label_80615D94:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 4 */
label_80615D98:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 11u);
      cpu->gpr[10] = (cpu->gpr[10] & 0xFFFFFBFFu) | (rot & 0x00000400u); }   /* rlwimi r10, r0, 11, 21, 21 */
label_80615D9C:;
    cpu->gpr[4] = cpu->gpr[5] + cpu->gpr[4];   /* add r4, r5, r4 */
label_80615DA0:;
    { u32 rot = tls_rotl32(cpu->gpr[7], 2u);
      cpu->gpr[10] = (cpu->gpr[10] & 0xFFFFFFC3u) | (rot & 0x0000003Cu); }   /* rlwimi r10, r7, 2, 26, 29 */
label_80615DA4:;
    cpu->gpr[0] = 4096u;   /* li r0,4096 */
label_80615DA8:;
    { u32 rot = tls_rotl32(cpu->gpr[7], 7u);
      cpu->gpr[10] = (cpu->gpr[10] & 0xFFFF87FFu) | (rot & 0x00007800u); }   /* rlwimi r10, r7, 7, 17, 20 */
label_80615DAC:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)184, cpu->gpr[10]);   /* stw r10,184(r4) */
label_80615DB0:;
    { u32 sh = cpu->gpr[11] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[0] << sh); }   /* slw r0, r0, r11 */
label_80615DB4:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)1532);   /* lwz r4,1532(r5) */
label_80615DB8:;
    cpu->gpr[0] = cpu->gpr[4] | cpu->gpr[0];   /* or r0, r4, r0 */
label_80615DBC:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)1532, cpu->gpr[0]);   /* stw r0,1532(r5) */
label_80615DC0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80615DD8;   /* 4, 2, 0x80615DD8 */
label_80615DC4:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)192, cpu->gpr[10]);   /* stw r10,192(r5) */
label_80615DC8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)1532);   /* lwz r0,1532(r5) */
label_80615DCC:;
    cpu->gpr[0] = cpu->gpr[0] | 0x00005000u;   /* ori r0, r0, 0x5000 */
label_80615DD0:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)1532, cpu->gpr[0]);   /* stw r0,1532(r5) */
label_80615DD4:;
    return cpu->lr;   /* blr */
label_80615DD8:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(5u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 5 */
label_80615DDC:;
    if ((cpu->cr & 0x20000000u) == 0u) return cpu->lr;   /* 4, 2 */
label_80615DE0:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)196, cpu->gpr[10]);   /* stw r10,196(r5) */
label_80615DE4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)1532);   /* lwz r0,1532(r5) */
label_80615DE8:;
    cpu->gpr[0] = cpu->gpr[0] | 0x0000A000u;   /* ori r0, r0, 0xA000 */
label_80615DEC:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)1532, cpu->gpr[0]);   /* stw r0,1532(r5) */
label_80615DF0:;
    return cpu->lr;   /* blr */
}
