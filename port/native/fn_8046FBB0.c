/* Port of atn_Arc_findFile (0x8046FBB0, game_boss_cocoon_laser_aim.c) - 2 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8046FBB0  tls_native_fn_8046FBB0  pc  none  yield:0x8046FC14   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x8046FC88  tls_native_fn_8046FC88  pc  none  ret:276,yield:0x8046FCA0   # piece 1 (returns the caller's lr from r1+276 - 4 columns?)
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
static f64 tls_ps_from_bits(u32 bits) { u64 x = bits; u64 exp = (x >> 23) & 0xFFu; u64 frac = x & 0x007FFFFFu; u64 result; if (exp > 0 && exp < 255) {  u64 y = !(exp >> 7); u64 z = (y << 61) | (y << 60) | (y << 59);  result = ((x & 0xC0000000u) << 32) | z | ((x & 0x3FFFFFFFu) << 29); } else if (exp == 0 && frac != 0) {  exp = 1023 - 126;  do { frac <<= 1; exp -= 1; } while ((frac & 0x00800000u) == 0);  result = ((x & 0x80000000u) << 32) | (exp << 52) | ((frac & 0x007FFFFFu) << 29); } else {  u64 y = exp >> 7; u64 z = (y << 61) | (y << 60) | (y << 59);  result = ((x & 0xC0000000u) << 32) | z | ((x & 0x3FFFFFFFu) << 29); } f64 value; memcpy(&value, &result, sizeof(value)); return value; }
static u32 tls_ps_to_bits(f64 value) { u64 bits; memcpy(&bits, &value, sizeof(bits)); u32 exp = (u32)((bits >> 52) & 0x7FFu); if (exp > 896 || (bits & 0x7FFFFFFFFFFFFFFFull) == 0)  return (u32)(((bits >> 32) & 0xC0000000u) | ((bits >> 29) & 0x3FFFFFFFu)); if (exp >= 874) {  u32 result = (u32)(0x80000000u | ((bits & 0x000FFFFFFFFFFFFFull) >> 21));  result >>= 905 - exp; result |= (u32)((bits >> 32) & 0x80000000u); return result; } return (u32)(((bits >> 32) & 0xC0000000u) | ((bits >> 29) & 0x3FFFFFFFu)); }

u32 tls_native_fn_8046FBB0(CPUState* cpu) {
    goto label_8046FBB0;   /* the region is a graph: enter at the row's pc */
label_8046FBB0:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-272; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -272(r1) */
label_8046FBB4:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8046FBB8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)276, cpu->gpr[0]);   /* stw r0,276(r1) */
label_8046FBBC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)120);   /* lwz r0,120(r3) */
label_8046FBC0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)268, cpu->gpr[31]);   /* stw r31,268(r1) */
label_8046FBC4:;
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
label_8046FBC8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8046FBCC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8046FBDC;   /* 12, 2, 0x8046FBDC */
label_8046FBD0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r0,0(r3) */
label_8046FBD4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8046FBD8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8046FBE4;   /* 4, 2, 0x8046FBE4 */
label_8046FBDC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 4294967295u;   /* li r3,-1 */
label_8046FBE0:;
    goto label_8046FD08;   /* b 0x8046FD08 */
label_8046FBE4:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lbz r0,0(r4) */
label_8046FBE8:;
    cpu->gpr[7] = cpu->gpr[1] + 8u;   /* addi r7,r1,8 */
label_8046FBEC:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r0, r0 */
label_8046FBF0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(47u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 47 */
label_8046FBF4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8046FC00;   /* 12, 2, 0x8046FC00 */
label_8046FBF8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(92u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 92 */
label_8046FBFC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8046FC04;   /* 4, 2, 0x8046FC04 */
label_8046FC00:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_8046FC04:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[5] = 0x807C0000u;   /* lis r5,-32644 */
label_8046FC08:;
    cpu->gpr[6] = 47u;   /* li r6,47 */
label_8046FC0C:;
    cpu->gpr[5] = cpu->gpr[5] + 4294947712u;   /* addi r5,r5,-19584 */
label_8046FC10:;
    goto label_8046FC6C;   /* b 0x8046FC6C */
label_8046FC14:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[3];   /* extsb r0, r3 */
label_8046FC18:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(92u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 92 */
label_8046FC1C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8046FC30;   /* 4, 2, 0x8046FC30 */
label_8046FC20:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    mem_write8(cpu, cpu->gpr[7] + (u32)(s32)0, (u8)cpu->gpr[6]);   /* stb r6,0(r7) */
label_8046FC24:;
    cpu->gpr[7] = cpu->gpr[7] + 1u;   /* addi r7,r7,1 */
label_8046FC28:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_8046FC2C:;
    goto label_8046FC6C;   /* b 0x8046FC6C */
label_8046FC30:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lbz r0,0(r4) */
label_8046FC34:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_8046FC38:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_8046FC3C:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r0, r0 */
label_8046FC40:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(255u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x00FF */
label_8046FC44:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_8046FC4C;   /* 12, 1, 0x8046FC4C */
label_8046FC48:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8046FC4C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8046FC50:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8046FC58;   /* 12, 2, 0x8046FC58 */
label_8046FC54:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8046FC64;   /* b 0x8046FC64 */
label_8046FC58:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)56);   /* lwz r3,56(r5) */
label_8046FC5C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lwz r3,16(r3) */
label_8046FC60:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + cpu->gpr[0]);   /* lbzx r0, r3, r0 */
label_8046FC64:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    mem_write8(cpu, cpu->gpr[7] + (u32)(s32)0, (u8)cpu->gpr[0]);   /* stb r0,0(r7) */
label_8046FC68:;
    cpu->gpr[7] = cpu->gpr[7] + 1u;   /* addi r7,r7,1 */
label_8046FC6C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lbz r3,0(r4) */
label_8046FC70:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[3];   /* extsb. */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8046FC74:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8046FC14u;   /* loop yield: hand the head back */
        goto label_8046FC14;
    }   /* 4, 2, 0x8046FC14 */
label_8046FC78:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8046FC7C:;
    mem_write8(cpu, cpu->gpr[7] + (u32)(s32)0, (u8)cpu->gpr[0]);   /* stb r0,0(r7) */
label_8046FC80:;
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
label_8046FC84:;
    cpu->lr = 0x8046FC88u;   /* continuation of the call at 8046FC84 */
    return 0x800DC6B4u;
label_8046FD08:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)276);   /* lwz r0,276(r1) */
label_8046FD0C:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)268);   /* lwz r31,268(r1) */
label_8046FD10:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8046FD14:;
    cpu->gpr[1] = cpu->gpr[1] + 272u;   /* addi r1,r1,272 */
label_8046FD18:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8046FC88(CPUState* cpu) {
    goto label_8046FC88;   /* the region is a graph: enter at the row's pc */
label_8046FC88:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r6,0(r31) */
label_8046FC8C:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_8046FC90:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r5,4(r31) */
label_8046FC94:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[6], 1) & 0x00000001u;   /* rlwinm r0, r6, 1, 31, 31 */
label_8046FC98:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[6];   /* add r0, r0, r6 */
label_8046FC9C:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[8] = (u32)((s32)value >> 1u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 1u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r8, r0, 1 */
label_8046FCA0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[8] = cpu->gpr[8] + cpu->gpr[7];   /* add r8, r8, r7 */
label_8046FCA4:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[8], 4) & 0xFFFFFFF0u;   /* rlwinm r0, r8, 4, 0, 27 */
label_8046FCA8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + cpu->gpr[0]);   /* lwzx r0, r5, r0 */
label_8046FCAC:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r3 */
label_8046FCB0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8046FCBC;   /* 4, 2, 0x8046FCBC */
label_8046FCB4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[8];   /* or r3, r8, r8 */
label_8046FCB8:;
    goto label_8046FD08;   /* b 0x8046FD08 */
label_8046FCBC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8046FCC4;   /* 4, 0, 0x8046FCC4 */
label_8046FCC0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[8];   /* or r7, r8, r8 */
label_8046FCC4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r3 */
label_8046FCC8:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8046FCD0;   /* 12, 0, 0x8046FCD0 */
label_8046FCCC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[8];   /* or r6, r8, r8 */
label_8046FCD0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[6] - cpu->gpr[7];   /* subf r4, r7, r6 */
label_8046FCD4:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 1) & 0x00000001u;   /* rlwinm r0, r4, 1, 31, 31 */
label_8046FCD8:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[4];   /* add r0, r0, r4 */
label_8046FCDC:;
    { u32 value = cpu->gpr[0]; bool ca;
      if (1u == 0u) ca = false;
      else ca = (value & 0x80000000u) && ((value << (32u - 1u)) != 0);
      cpu->gpr[8] = (u32)((s32)value >> 1u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[8]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8046FCE0:;
    if ((cpu->cr & 0x40000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8046FCA0u;   /* loop yield: hand the head back */
        goto label_8046FCA0;
    }   /* 12, 1, 0x8046FCA0 */
label_8046FCE4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8046FD04;   /* 4, 2, 0x8046FD04 */
label_8046FCE8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r4,4(r31) */
label_8046FCEC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[8], 4) & 0xFFFFFFF0u;   /* rlwinm r0, r8, 4, 0, 27 */
label_8046FCF0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[0]);   /* lwzx r0, r4, r0 */
label_8046FCF4:;
    { u32 val_a = (u32)(cpu->gpr[3]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r3, r0 */
label_8046FCF8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8046FD04;   /* 4, 2, 0x8046FD04 */
label_8046FCFC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8046FD00:;
    goto label_8046FD08;   /* b 0x8046FD08 */
label_8046FD04:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 4294967295u;   /* li r3,-1 */
label_8046FD08:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)276);   /* lwz r0,276(r1) */
label_8046FD0C:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)268);   /* lwz r31,268(r1) */
label_8046FD10:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8046FD14:;
    cpu->gpr[1] = cpu->gpr[1] + 272u;   /* addi r1,r1,272 */
label_8046FD18:;
    return cpu->lr;   /* blr */
}
