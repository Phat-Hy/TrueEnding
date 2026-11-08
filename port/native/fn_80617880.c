/* Port of GXSetTevOrder (0x80617880, recomp/native/80617880_GXSetTevOrder.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80617880  tls_native_fn_80617880  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80617880(CPUState* cpu) {
    goto label_80617880;   /* the region is a graph: enter at the row's pc */
label_80617880:;
    cpu->gpr[11] = cpu->gpr[5] & 0xFFFFFEFFu;   /* rlwinm r11,r5,0,24,22 */
label_80617884:;
    cpu->gpr[7] = 8u;   /* li r7,8 */
label_80617888:;
    cpu->gpr[9] = tls_rotl32(cpu->gpr[3], 1) & 0x00000001u;   /* rlwinm r9, r3, 1, 31, 31 */
label_8061788C:;
    cpu->gpr[10] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r10,376(r2) */
label_80617890:;
    { u32 a = ~cpu->gpr[7]; u32 b = cpu->gpr[11];
      u64 wide = (u64)b + (u64)a + 1u;
      cpu->gpr[0] = (u32)wide;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* subfc r0, r7, r11 */
label_80617894:;
    cpu->gpr[8] = tls_rotl32(cpu->gpr[3], 2) & 0xFFFFFFFCu;   /* rlwinm r8, r3, 2, 0, 29 */
label_80617898:;
    { u32 a = cpu->gpr[7];
      u64 wide = (u64)a + ((cpu->xer >> 29) & 1u);
      u32 res = (u32)wide;
      cpu->gpr[0] = res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* addze r0, r7 */
label_8061789C:;
    cpu->gpr[9] = cpu->gpr[9] + cpu->gpr[3];   /* add r9, r9, r3 */
label_806178A0:;
    cpu->gpr[7] = cpu->gpr[10] + cpu->gpr[8];   /* add r7, r10, r8 */
label_806178A4:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 8 */
label_806178A8:;
    cpu->gpr[8] = tls_rotl32(cpu->gpr[9], 1) & 0xFFFFFFFCu;   /* rlwinm r8, r9, 1, 0, 29 */
label_806178AC:;
    { u64 res = (u64)(u32)8u + (u64)(~cpu->gpr[0]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r0, 8 */
label_806178B0:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)1444, cpu->gpr[5]);   /* stw r5,1444(r7) */
label_806178B4:;
    cpu->gpr[7] = cpu->gpr[10] + cpu->gpr[8];   /* add r7, r10, r8 */
label_806178B8:;
    cpu->gpr[9] = cpu->gpr[11] & ~cpu->gpr[0];   /* andc r9, r11, r0 */
label_806178BC:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_806178DC;   /* 12, 0, 0x806178DC */
label_806178C0:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_806178C4:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[10] + (u32)(s32)1512);   /* lwz r8,1512(r10) */
label_806178C8:;
    { u32 sh = cpu->gpr[3] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[0] << sh); }   /* slw r0, r0, r3 */
label_806178CC:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_806178D0:;
    cpu->gpr[0] = cpu->gpr[8] & ~cpu->gpr[0];   /* andc r0, r8, r0 */
label_806178D4:;
    mem_write32(cpu, cpu->gpr[10] + (u32)(s32)1512, cpu->gpr[0]);   /* stw r0,1512(r10) */
label_806178D8:;
    goto label_806178F0;   /* b 0x806178F0 */
label_806178DC:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_806178E0:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[10] + (u32)(s32)1512);   /* lwz r8,1512(r10) */
label_806178E4:;
    { u32 sh = cpu->gpr[3] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[0] << sh); }   /* slw r0, r0, r3 */
label_806178E8:;
    cpu->gpr[0] = cpu->gpr[8] | cpu->gpr[0];   /* or r0, r8, r0 */
label_806178EC:;
    mem_write32(cpu, cpu->gpr[10] + (u32)(s32)1512, cpu->gpr[0]);   /* stw r0,1512(r10) */
label_806178F0:;
    cpu->gpr[0] = cpu->gpr[3] & 0x00000001u;   /* rlwinm. r0,r3,0,31,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806178F4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80617954;   /* 12, 2, 0x80617954 */
label_806178F8:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)336);   /* lwz r8,336(r7) */
label_806178FC:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(255u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 255 */
label_80617900:;
    { u32 rot = tls_rotl32(cpu->gpr[9], 12u);
      cpu->gpr[8] = (cpu->gpr[8] & 0xFFFF8FFFu) | (rot & 0x00007000u); }   /* rlwimi r8, r9, 12, 17, 19 */
label_80617904:;
    { u32 rot = tls_rotl32(cpu->gpr[4], 15u);
      cpu->gpr[8] = (cpu->gpr[8] & 0xFFFC7FFFu) | (rot & 0x00038000u); }   /* rlwimi r8, r4, 15, 14, 16 */
label_80617908:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)336, cpu->gpr[8]);   /* stw r8,336(r7) */
label_8061790C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80617918;   /* 4, 2, 0x80617918 */
label_80617910:;
    cpu->gpr[0] = 7u;   /* li r0,7 */
label_80617914:;
    goto label_80617928;   /* b 0x80617928 */
label_80617918:;
    cpu->gpr[3] = 0x807B0000u;   /* lis r3,-32645 */
label_8061791C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[6], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r6, 2, 0, 29 */
label_80617920:;
    cpu->gpr[3] = cpu->gpr[3] + 3600u;   /* addi r3,r3,3600 */
label_80617924:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lwzx r0, r3, r0 */
label_80617928:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(255u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 255 */
label_8061792C:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 19u);
      cpu->gpr[8] = (cpu->gpr[8] & 0xFFC7FFFFu) | (rot & 0x00380000u); }   /* rlwimi r8, r0, 19, 10, 12 */
label_80617930:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)336, cpu->gpr[8]);   /* stw r8,336(r7) */
label_80617934:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80617938:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80617948;   /* 12, 2, 0x80617948 */
label_8061793C:;
    cpu->gpr[0] = cpu->gpr[5] & 0x00000100u;   /* rlwinm. r0,r5,0,23,23 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80617940:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80617948;   /* 4, 2, 0x80617948 */
label_80617944:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_80617948:;
    { u32 rot = tls_rotl32(cpu->gpr[3], 18u);
      cpu->gpr[8] = (cpu->gpr[8] & 0xFFFBFFFFu) | (rot & 0x00040000u); }   /* rlwimi r8, r3, 18, 13, 13 */
label_8061794C:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)336, cpu->gpr[8]);   /* stw r8,336(r7) */
label_80617950:;
    goto label_806179AC;   /* b 0x806179AC */
label_80617954:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)336);   /* lwz r8,336(r7) */
label_80617958:;
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(255u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 255 */
label_8061795C:;
    { u32 rot = tls_rotl32(cpu->gpr[9], 0u);
      cpu->gpr[8] = (cpu->gpr[8] & 0xFFFFFFF8u) | (rot & 0x00000007u); }   /* rlwimi r8, r9, 0, 29, 31 */
label_80617960:;
    { u32 rot = tls_rotl32(cpu->gpr[4], 3u);
      cpu->gpr[8] = (cpu->gpr[8] & 0xFFFFFFC7u) | (rot & 0x00000038u); }   /* rlwimi r8, r4, 3, 26, 28 */
label_80617964:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)336, cpu->gpr[8]);   /* stw r8,336(r7) */
label_80617968:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80617974;   /* 4, 2, 0x80617974 */
label_8061796C:;
    cpu->gpr[0] = 7u;   /* li r0,7 */
label_80617970:;
    goto label_80617984;   /* b 0x80617984 */
label_80617974:;
    cpu->gpr[3] = 0x807B0000u;   /* lis r3,-32645 */
label_80617978:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[6], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r6, 2, 0, 29 */
label_8061797C:;
    cpu->gpr[3] = cpu->gpr[3] + 3600u;   /* addi r3,r3,3600 */
label_80617980:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lwzx r0, r3, r0 */
label_80617984:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(255u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 255 */
label_80617988:;
    { u32 rot = tls_rotl32(cpu->gpr[0], 7u);
      cpu->gpr[8] = (cpu->gpr[8] & 0xFFFFFC7Fu) | (rot & 0x00000380u); }   /* rlwimi r8, r0, 7, 22, 24 */
label_8061798C:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)336, cpu->gpr[8]);   /* stw r8,336(r7) */
label_80617990:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80617994:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806179A4;   /* 12, 2, 0x806179A4 */
label_80617998:;
    cpu->gpr[0] = cpu->gpr[5] & 0x00000100u;   /* rlwinm. r0,r5,0,23,23 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8061799C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806179A4;   /* 4, 2, 0x806179A4 */
label_806179A0:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_806179A4:;
    { u32 rot = tls_rotl32(cpu->gpr[3], 6u);
      cpu->gpr[8] = (cpu->gpr[8] & 0xFFFFFFBFu) | (rot & 0x00000040u); }   /* rlwimi r8, r3, 6, 25, 25 */
label_806179A8:;
    mem_write32(cpu, cpu->gpr[7] + (u32)(s32)336, cpu->gpr[8]);   /* stw r8,336(r7) */
label_806179AC:;
    cpu->gpr[4] = 0xCC010000u;   /* lis r4,-13311 */
label_806179B0:;
    cpu->gpr[0] = 97u;   /* li r0,97 */
label_806179B4:;
    mem_write8(cpu, cpu->gpr[4] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r4) */
label_806179B8:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_806179BC:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r5,376(r2) */
label_806179C0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[7] + (u32)(s32)336);   /* lwz r3,336(r7) */
label_806179C4:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)-32768, cpu->gpr[3]);   /* stw r3,-32768(r4) */
label_806179C8:;
    mem_write16(cpu, cpu->gpr[5] + (u32)(s32)2, (u16)cpu->gpr[0]);   /* sth r0,2(r5) */
label_806179CC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)1532);   /* lwz r0,1532(r5) */
label_806179D0:;
    cpu->gpr[0] = cpu->gpr[0] | 0x00000001u;   /* ori r0, r0, 0x0001 */
label_806179D4:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)1532, cpu->gpr[0]);   /* stw r0,1532(r5) */
label_806179D8:;
    return cpu->lr;   /* blr */
}
