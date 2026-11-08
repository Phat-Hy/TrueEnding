/* Port of fn_8049AA1C (0x8049AA1C, fn_8049AA1C.c) - 4 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8049AA1C  tls_native_fn_8049AA1C  pc  none  yield:0x8049AAC0   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x8049AA5C  tls_native_fn_8049AA5C  pc  none  0x800902C0	0x8049AA74   # piece 1
// PORT-ROW: 0x8049AA74  tls_native_fn_8049AA74  pc  none  ret:52,dyn   # piece 2 (returns the caller's lr from r1+52 - 4 columns?)
// PORT-ROW: 0x8049AACC  tls_native_fn_8049AACC  pc  none  ret:52,yield:0x8049AAC0   # piece 3 (returns the caller's lr from r1+52 - 4 columns?)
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

u32 tls_native_fn_8049AA1C(CPUState* cpu) {
    goto label_8049AA1C;   /* the region is a graph: enter at the row's pc */
label_8049AA1C:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-48; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -48(r1) */
label_8049AA20:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8049AA24:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
label_8049AA28:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)44, cpu->gpr[31]);   /* stw r31,44(r1) */
label_8049AA2C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)40, cpu->gpr[30]);   /* stw r30,40(r1) */
label_8049AA30:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[29]);   /* stw r29,36(r1) */
label_8049AA34:;
    cpu->gpr[29] = cpu->gpr[3];   /* or r29, r3, r3 */
label_8049AA38:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)832);   /* lwz r4,832(r3) */
label_8049AA3C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 3) & 0xC0000000u;   /* rlwinm r0, r4, 3, 0, 1 */
label_8049AA40:;
    { u32 value = cpu->gpr[0]; bool ca;
      if (31u == 0u) ca = false;
      else ca = (value & 0x80000000u) && ((value << (32u - 31u)) != 0);
      cpu->gpr[0] = (u32)((s32)value >> 31u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8049AA44:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8049AAE0;   /* 12, 2, 0x8049AAE0 */
label_8049AA48:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 5) & 0xC0000000u;   /* rlwinm r0, r4, 5, 0, 1 */
label_8049AA4C:;
    { u32 value = cpu->gpr[0]; bool ca;
      if (31u == 0u) ca = false;
      else ca = (value & 0x80000000u) && ((value << (32u - 31u)) != 0);
      cpu->gpr[0] = (u32)((s32)value >> 31u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8049AA50:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8049AAB4;   /* 12, 2, 0x8049AAB4 */
label_8049AA54:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)804);   /* lwz r3,804(r3) */
label_8049AA58:;
    cpu->lr = 0x8049AA5Cu;   /* continuation of the call at 8049AA58 */
    return 0x80092A4Cu;
label_8049AAB4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[30] = 0u;   /* li r30,0 */
label_8049AAB8:;
    cpu->gpr[31] = 0u;   /* li r31,0 */
label_8049AABC:;
    goto label_8049AAD4;   /* b 0x8049AAD4 */
label_8049AAC0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)840);   /* lwz r3,840(r29) */
label_8049AAC4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[31]);   /* lwzx r3, r3, r31 */
label_8049AAC8:;
    cpu->lr = 0x8049AACCu;   /* continuation of the call at 8049AAC8 */
    return 0x80490E38u;
label_8049AAD4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)836);   /* lwz r0,836(r29) */
label_8049AAD8:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_8049AADC:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8049AAC0u;   /* loop yield: hand the head back */
        goto label_8049AAC0;
    }   /* 12, 0, 0x8049AAC0 */
label_8049AAE0:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_8049AAE4:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)44);   /* lwz r31,44(r1) */
label_8049AAE8:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lwz r30,40(r1) */
label_8049AAEC:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r29,36(r1) */
label_8049AAF0:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8049AAF4:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_8049AAF8:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8049AA5C(CPUState* cpu) {
    cpu->gpr[0] = 0u;   /* li r0,0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
    cpu->gpr[5] = cpu->gpr[1] + 8u;   /* addi r5,r1,8 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)804);   /* lwz r3,804(r29) */
    cpu->lr = 0x8049AA74u;
    return 0x800902C0u;
}

u32 tls_native_fn_8049AA74(CPUState* cpu) {
    goto label_8049AA74;   /* the region is a graph: enter at the row's pc */
label_8049AA74:;
    { u64 tls_res = (u64)cpu->gpr[1] + (u64)(u32)(s32)8u;
      cpu->gpr[3] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r3, r1, 8 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[3]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8049AA78:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8049AAE0;   /* 12, 2, 0x8049AAE0 */
label_8049AA7C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r4,8(r1) */
label_8049AA80:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_8049AA84:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8049AAE0;   /* 12, 2, 0x8049AAE0 */
label_8049AA88:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r12,0(r4) */
label_8049AA8C:;
    { s32 val_a = (s32)(cpu->gpr[12]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r12, 0 */
label_8049AA90:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8049AAA8;   /* 12, 2, 0x8049AAA8 */
label_8049AA94:;
    cpu->gpr[3] = cpu->gpr[3] + 4u;   /* addi r3,r3,4 */
label_8049AA98:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_8049AA9C:;
    cpu->gpr[4] = cpu->gpr[3];   /* or r4, r3, r3 */
label_8049AAA0:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_8049AAA4:;
    cpu->lr = 0x8049AAA8u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_8049AAA8:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8049AAAC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
label_8049AAB0:;
    goto label_8049AAE0;   /* b 0x8049AAE0 */
label_8049AAE0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_8049AAE4:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)44);   /* lwz r31,44(r1) */
label_8049AAE8:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lwz r30,40(r1) */
label_8049AAEC:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r29,36(r1) */
label_8049AAF0:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8049AAF4:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_8049AAF8:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8049AACC(CPUState* cpu) {
    goto label_8049AACC;   /* the region is a graph: enter at the row's pc */
label_8049AAC0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)840);   /* lwz r3,840(r29) */
label_8049AAC4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[31]);   /* lwzx r3, r3, r31 */
label_8049AAC8:;
    cpu->lr = 0x8049AACCu;   /* continuation of the call at 8049AAC8 */
    return 0x80490E38u;
label_8049AACC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] + 4u;   /* addi r31,r31,4 */
label_8049AAD0:;
    cpu->gpr[30] = cpu->gpr[30] + 1u;   /* addi r30,r30,1 */
label_8049AAD4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)836);   /* lwz r0,836(r29) */
label_8049AAD8:;
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r0 */
label_8049AADC:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8049AAC0u;   /* loop yield: hand the head back */
        goto label_8049AAC0;
    }   /* 12, 0, 0x8049AAC0 */
label_8049AAE0:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_8049AAE4:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)44);   /* lwz r31,44(r1) */
label_8049AAE8:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lwz r30,40(r1) */
label_8049AAEC:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r29,36(r1) */
label_8049AAF0:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8049AAF4:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_8049AAF8:;
    return cpu->lr;   /* blr */
}
