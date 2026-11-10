/* Port of fn_800C24B4 (0x800C24B4, game_drv_audio_mix.c) - 4 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800C24B4  tls_native_fn_800C24B4  pc  none  0x80477FDC	0x800C24D4   # piece 0
// PORT-ROW: 0x800C24D4  tls_native_fn_800C24D4  pc  none   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x800C24E4  tls_native_fn_800C24E4  pc  none  ret:20   # piece 2 (returns the caller's lr from r1+20 - 4 columns?)
// PORT-ROW: 0x800C24F8  tls_native_fn_800C24F8  pc  none  ret:20   # piece 3 (returns the caller's lr from r1+20 - 4 columns?)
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

u32 tls_native_fn_800C24B4(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
    cpu->gpr[31] = cpu->gpr[4];   /* or r31, r4, r4 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[30]);   /* stw r30,8(r1) */
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
    cpu->lr = 0x800C24D4u;
    return 0x80477FDCu;
}

u32 tls_native_fn_800C24D4(CPUState* cpu) {
    goto label_800C24D4;   /* the region is a graph: enter at the row's pc */
label_800C24D4:;
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r31, r3 */
label_800C24D8:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_800C24F0;   /* 4, 0, 0x800C24F0 */
label_800C24DC:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_800C24E0:;
    cpu->lr = 0x800C24E4u;   /* continuation of the call at 800C24E0 */
    return 0x80477FA4u;
label_800C24F0:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_800C24F4:;
    cpu->lr = 0x800C24F8u;   /* continuation of the call at 800C24F4 */
    return 0x80477FDCu;
}

u32 tls_native_fn_800C24E4(CPUState* cpu) {
    goto label_800C24E4;   /* the region is a graph: enter at the row's pc */
label_800C24E4:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[31] * 68);   /* mulli r0, r31, 68 */
label_800C24E8:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
label_800C24EC:;
    goto label_800C2508;   /* b 0x800C2508 */
label_800C2508:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
label_800C250C:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
label_800C2510:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r30,8(r1) */
label_800C2514:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800C2518:;
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
label_800C251C:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_800C24F8(CPUState* cpu) {
    cpu->gpr[0] = cpu->gpr[31] - cpu->gpr[3];   /* subf r0, r3, r31 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)88);   /* lwz r3,88(r30) */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 68);   /* mulli r0, r0, 68 */
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r30,8(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
    return cpu->lr;   /* blr */
}
