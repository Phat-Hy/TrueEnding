/* Port of atn_Model_loadNodeMatrices (0x8009B9E8, game_reticle.c) - THE 4 PIECES THE HAND-WRITTEN BODY COULD NOT TAKE, EMITTED by
 * tools/port_emit_pieces.py (5c.46 AP-EQ). The file `fn_8009B9E8.c` holds 9 hand-written bodies and
 * is left UNTOUCHED: its header records the deliberate choices (a `psq_st` spill whose reload is
 * overwritten by the following `lfd`, and so on), and `port_emit_batch.py` refuses to overwrite a
 * body without its own `EMITTED by` stamp. These pieces had NO row at all, so they are emitted
 * BESIDE those bodies, with their own copy of the emitted preamble (its helpers are `static`, so
 * two files may each hold one). `tools/port_emit_batch.py` would not install them: the four are
 * the pieces that header lists as REFUSED for "the multi-exit shape AP-CT 4 says the manifest
 * cannot express yet" - a form the planner gained afterwards (AP-DH REGION), so they render now.
 */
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

u32 tls_native_fn_8009BA04(CPUState* cpu) {
    goto label_8009BA04;   /* the region is a graph: enter at the row's pc */
label_8009BA04:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)20);   /* lwz r0,20(r4) */
label_8009BA08:;
    cpu->gpr[31] = cpu->gpr[6];   /* or r31, r6, r6 */
label_8009BA0C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(4294967295u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, -1 */
label_8009BA10:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BA68;   /* 12, 2, 0x8009BA68 */
label_8009BA14:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 48);   /* mulli r0, r0, 48 */
label_8009BA18:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_8009BA1C:;
    cpu->gpr[31] = cpu->gpr[6] + cpu->gpr[0];   /* add r31, r6, r0 */
label_8009BA20:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_8009BA24:;
    cpu->lr = 0x8009BA28u;   /* continuation of the call at 8009BA24 */
    return 0x80618350u;
label_8009BA68:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[13] + (u32)(s32)-26520);   /* lbz r0,-26520(r13) */
label_8009BA6C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009BA70:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009BA80;   /* 4, 2, 0x8009BA80 */
label_8009BA74:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[13] + (u32)(s32)-26384);   /* lbz r0,-26384(r13) */
label_8009BA78:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009BA7C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009BA90;   /* 4, 2, 0x8009BA90 */
label_8009BA80:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_8009BA84:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)564);   /* lwz r0,564(r3) */
label_8009BA88:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009BA8C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BAE8;   /* 12, 2, 0x8009BAE8 */
label_8009BA90:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[26] = cpu->gpr[5];   /* or r26, r5, r5 */
label_8009BA94:;
    cpu->gpr[27] = cpu->gpr[7];   /* or r27, r7, r7 */
label_8009BA98:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_8009BA9C:;
    cpu->gpr[28] = 0u;   /* li r28,0 */
label_8009BAA0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)16);   /* lwz r3,16(r26) */
label_8009BAA4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(4294967295u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, -1 */
label_8009BAA8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BB7C;   /* 12, 2, 0x8009BB7C */
label_8009BAAC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)0);   /* lwz r0,0(r27) */
label_8009BAB0:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r3, r0 */
label_8009BAB4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BACC;   /* 12, 2, 0x8009BACC */
label_8009BAB8:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[3] * 48);   /* mulli r0, r3, 48 */
label_8009BABC:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r27) */
label_8009BAC0:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_8009BAC4:;
    cpu->gpr[3] = cpu->gpr[31] + cpu->gpr[0];   /* add r3, r31, r0 */
label_8009BAC8:;
    cpu->lr = 0x8009BACCu;   /* continuation of the call at 8009BAC8 */
    return 0x80618350u;
label_8009BACC:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[29] + 1u;   /* addi r29,r29,1 */
label_8009BAD0:;
    cpu->gpr[27] = cpu->gpr[27] + 4u;   /* addi r27,r27,4 */
label_8009BAD4:;
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(10u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 10 */
label_8009BAD8:;
    cpu->gpr[28] = cpu->gpr[28] + 3u;   /* addi r28,r28,3 */
label_8009BADC:;
    cpu->gpr[26] = cpu->gpr[26] + 4u;   /* addi r26,r26,4 */
label_8009BAE0:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009BAA0u;   /* loop yield: hand the head back */
        goto label_8009BAA0;
    }   /* 12, 0, 0x8009BAA0 */
label_8009BAE4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8009BB7C;   /* b 0x8009BB7C */
label_8009BAE8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    ppc_fp_available_inline(cpu, 0x8009BAE8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31064);   /* lfs f31,-31064(r2) */
    cpu->ps1[31] = cpu->fpr[31];   /* lfs writes the paired-single half too */
label_8009BAEC:;
    cpu->gpr[29] = cpu->gpr[5];   /* or r29, r5, r5 */
label_8009BAF0:;
    cpu->gpr[28] = cpu->gpr[7];   /* or r28, r7, r7 */
label_8009BAF4:;
    cpu->gpr[25] = 0u;   /* li r25,0 */
label_8009BAF8:;
    cpu->gpr[27] = 0u;   /* li r27,0 */
label_8009BAFC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)16);   /* lwz r3,16(r29) */
label_8009BB00:;
    cpu->gpr[26] = cpu->gpr[27] + 30u;   /* addi r26,r27,30 */
label_8009BB04:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(4294967295u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, -1 */
label_8009BB08:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BB7C;   /* 12, 2, 0x8009BB7C */
label_8009BB0C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lwz r0,0(r28) */
label_8009BB10:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r3, r0 */
label_8009BB14:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BB64;   /* 12, 2, 0x8009BB64 */
label_8009BB18:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[3] * 48);   /* mulli r0, r3, 48 */
label_8009BB1C:;
    mem_write32(cpu, cpu->gpr[28] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r28) */
label_8009BB20:;
    cpu->gpr[4] = cpu->gpr[27];   /* or r4, r27, r27 */
label_8009BB24:;
    cpu->gpr[30] = cpu->gpr[31] + cpu->gpr[0];   /* add r30, r31, r0 */
label_8009BB28:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_8009BB2C:;
    cpu->lr = 0x8009BB30u;   /* continuation of the call at 8009BB2C */
    return 0x80618350u;
label_8009BB64:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[25] = cpu->gpr[25] + 1u;   /* addi r25,r25,1 */
label_8009BB68:;
    cpu->gpr[28] = cpu->gpr[28] + 4u;   /* addi r28,r28,4 */
label_8009BB6C:;
    { s32 val_a = (s32)(cpu->gpr[25]); s32 val_b = (s32)(10u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r25, 10 */
label_8009BB70:;
    cpu->gpr[27] = cpu->gpr[27] + 3u;   /* addi r27,r27,3 */
label_8009BB74:;
    cpu->gpr[29] = cpu->gpr[29] + 4u;   /* addi r29,r29,4 */
label_8009BB78:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009BAFCu;   /* loop yield: hand the head back */
        goto label_8009BAFC;
    }   /* 12, 0, 0x8009BAFC */
label_8009BB7C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 144u;   /* addi r11,r1,144 */
label_8009BB80:;
    ppc_fp_available_inline(cpu, 0x8009BB80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)152, false, 0u, false, 0x8009BB80u);   /* psq_l f31, 152(r1), 0, 0 */
label_8009BB84:;
    ppc_fp_available_inline(cpu, 0x8009BB84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lfd f31,144(r1) */
label_8009BB88:;
    cpu->lr = 0x8009BB8Cu;   /* continuation of the call at 8009BB88 */
    return 0x80695EF0u;
}

u32 tls_native_fn_8009BA64(CPUState* cpu) {
    goto label_8009BA64;   /* the region is a graph: enter at the row's pc */
label_8009BA64:;
    goto label_8009BB7C;   /* b 0x8009BB7C */
label_8009BB7C:;
    cpu->gpr[11] = cpu->gpr[1] + 144u;   /* addi r11,r1,144 */
label_8009BB80:;
    ppc_fp_available_inline(cpu, 0x8009BB80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)152, false, 0u, false, 0x8009BB80u);   /* psq_l f31, 152(r1), 0, 0 */
label_8009BB84:;
    ppc_fp_available_inline(cpu, 0x8009BB84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lfd f31,144(r1) */
label_8009BB88:;
    cpu->lr = 0x8009BB8Cu;   /* continuation of the call at 8009BB88 */
    return 0x80695EF0u;
}

u32 tls_native_fn_8009BACC(CPUState* cpu) {
    goto label_8009BACC;   /* the region is a graph: enter at the row's pc */
label_8009BAA0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[26] + (u32)(s32)16);   /* lwz r3,16(r26) */
label_8009BAA4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(4294967295u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, -1 */
label_8009BAA8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BB7C;   /* 12, 2, 0x8009BB7C */
label_8009BAAC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)0);   /* lwz r0,0(r27) */
label_8009BAB0:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r3, r0 */
label_8009BAB4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BACC;   /* 12, 2, 0x8009BACC */
label_8009BAB8:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[3] * 48);   /* mulli r0, r3, 48 */
label_8009BABC:;
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r27) */
label_8009BAC0:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_8009BAC4:;
    cpu->gpr[3] = cpu->gpr[31] + cpu->gpr[0];   /* add r3, r31, r0 */
label_8009BAC8:;
    cpu->lr = 0x8009BACCu;   /* continuation of the call at 8009BAC8 */
    return 0x80618350u;
label_8009BACC:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[29] + 1u;   /* addi r29,r29,1 */
label_8009BAD0:;
    cpu->gpr[27] = cpu->gpr[27] + 4u;   /* addi r27,r27,4 */
label_8009BAD4:;
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(10u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 10 */
label_8009BAD8:;
    cpu->gpr[28] = cpu->gpr[28] + 3u;   /* addi r28,r28,3 */
label_8009BADC:;
    cpu->gpr[26] = cpu->gpr[26] + 4u;   /* addi r26,r26,4 */
label_8009BAE0:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009BAA0u;   /* loop yield: hand the head back */
        goto label_8009BAA0;
    }   /* 12, 0, 0x8009BAA0 */
label_8009BAE4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8009BB7C;   /* b 0x8009BB7C */
label_8009BB7C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 144u;   /* addi r11,r1,144 */
label_8009BB80:;
    ppc_fp_available_inline(cpu, 0x8009BB80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)152, false, 0u, false, 0x8009BB80u);   /* psq_l f31, 152(r1), 0, 0 */
label_8009BB84:;
    ppc_fp_available_inline(cpu, 0x8009BB84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lfd f31,144(r1) */
label_8009BB88:;
    cpu->lr = 0x8009BB8Cu;   /* continuation of the call at 8009BB88 */
    return 0x80695EF0u;
}

u32 tls_native_fn_8009BB64(CPUState* cpu) {
    goto label_8009BB64;   /* the region is a graph: enter at the row's pc */
label_8009BAFC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)16);   /* lwz r3,16(r29) */
label_8009BB00:;
    cpu->gpr[26] = cpu->gpr[27] + 30u;   /* addi r26,r27,30 */
label_8009BB04:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(4294967295u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, -1 */
label_8009BB08:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BB7C;   /* 12, 2, 0x8009BB7C */
label_8009BB0C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lwz r0,0(r28) */
label_8009BB10:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r3, r0 */
label_8009BB14:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009BB64;   /* 12, 2, 0x8009BB64 */
label_8009BB18:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[3] * 48);   /* mulli r0, r3, 48 */
label_8009BB1C:;
    mem_write32(cpu, cpu->gpr[28] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r28) */
label_8009BB20:;
    cpu->gpr[4] = cpu->gpr[27];   /* or r4, r27, r27 */
label_8009BB24:;
    cpu->gpr[30] = cpu->gpr[31] + cpu->gpr[0];   /* add r30, r31, r0 */
label_8009BB28:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_8009BB2C:;
    cpu->lr = 0x8009BB30u;   /* continuation of the call at 8009BB2C */
    return 0x80618350u;
label_8009BB64:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[25] = cpu->gpr[25] + 1u;   /* addi r25,r25,1 */
label_8009BB68:;
    cpu->gpr[28] = cpu->gpr[28] + 4u;   /* addi r28,r28,4 */
label_8009BB6C:;
    { s32 val_a = (s32)(cpu->gpr[25]); s32 val_b = (s32)(10u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r25, 10 */
label_8009BB70:;
    cpu->gpr[27] = cpu->gpr[27] + 3u;   /* addi r27,r27,3 */
label_8009BB74:;
    cpu->gpr[29] = cpu->gpr[29] + 4u;   /* addi r29,r29,4 */
label_8009BB78:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009BAFCu;   /* loop yield: hand the head back */
        goto label_8009BAFC;
    }   /* 12, 0, 0x8009BAFC */
label_8009BB7C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 144u;   /* addi r11,r1,144 */
label_8009BB80:;
    ppc_fp_available_inline(cpu, 0x8009BB80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)152, false, 0u, false, 0x8009BB80u);   /* psq_l f31, 152(r1), 0, 0 */
label_8009BB84:;
    ppc_fp_available_inline(cpu, 0x8009BB84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)144);   /* lfd f31,144(r1) */
label_8009BB88:;
    cpu->lr = 0x8009BB8Cu;   /* continuation of the call at 8009BB88 */
    return 0x80695EF0u;
}

