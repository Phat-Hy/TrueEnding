/* Port of fn_8009C688 (0x8009C688, game_reticle.c) - 6 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8009C688  tls_native_fn_8009C688  pc  none  yield:0x8009C6B4,yield:0x8009C718   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x8009C6E8  tls_native_fn_8009C6E8  pc  none   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x8009C6F8  tls_native_fn_8009C6F8  pc  none   # piece 2 (returns cpu->lr)
// PORT-ROW: 0x8009C79C  tls_native_fn_8009C79C  pc  none   # piece 3 (returns cpu->lr)
// PORT-ROW: 0x8009C7AC  tls_native_fn_8009C7AC  pc  none   # piece 4 (returns cpu->lr)
// PORT-ROW: 0x8009C828  tls_native_fn_8009C828  pc  none  ret:68,yield:0x8009C6B4,yield:0x8009C718   # piece 5 (returns the caller's lr from r1+68 - 4 columns?)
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

u32 tls_native_fn_8009C688(CPUState* cpu) {
    goto label_8009C688;   /* the region is a graph: enter at the row's pc */
label_8009C688:;
    cpu->downcount -= 21u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-64; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -64(r1) */
label_8009C68C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8009C690:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r1) */
label_8009C694:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)20; for (u32 k = 21u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 21u), cpu->gpr[k]); }   /* stmw r21, 20(r1) */
label_8009C698:;
    cpu->gpr[25] = cpu->gpr[3];   /* or r25, r3, r3 */
label_8009C69C:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r31,8(r3) */
label_8009C6A0:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_8009C6A4:;
    cpu->gpr[27] = 0u;   /* li r27,0 */
label_8009C6A8:;
    cpu->gpr[24] = 0u;   /* li r24,0 */
label_8009C6AC:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r28,0(r31) */
label_8009C6B0:;
    goto label_8009C830;   /* b 0x8009C830 */
label_8009C6B4:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r0,4(r31) */
label_8009C6B8:;
    cpu->gpr[26] = 0u;   /* li r26,0 */
label_8009C6BC:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[24] + cpu->gpr[0]);   /* lwzx r30, r24, r0 */
label_8009C6C0:;
    cpu->gpr[6] = cpu->gpr[0] + cpu->gpr[24];   /* add r6, r0, r24 */
label_8009C6C4:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(20u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 20 */
label_8009C6C8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009C6E0;   /* 12, 2, 0x8009C6E0 */
label_8009C6CC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(22u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 22 */
label_8009C6D0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009C6F0;   /* 12, 2, 0x8009C6F0 */
label_8009C6D4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(21u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 21 */
label_8009C6D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009C700;   /* 12, 2, 0x8009C700 */
label_8009C6DC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8009C70C;   /* b 0x8009C70C */
label_8009C6E0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_8009C6E4:;
    cpu->lr = 0x8009C6E8u;   /* continuation of the call at 8009C6E4 */
    return 0x800C0A8Cu;
label_8009C6F0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_8009C6F4:;
    cpu->lr = 0x8009C6F8u;   /* continuation of the call at 8009C6F4 */
    return 0x800C0A98u;
label_8009C700:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_8009C704:;
    cpu->gpr[26] = cpu->gpr[3] + 1868u;   /* addi r26,r3,1868 */
label_8009C708:;
    goto label_8009C7E0;   /* b 0x8009C7E0 */
label_8009C70C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[5] = (u32)((s32)cpu->gpr[29] * 24);   /* mulli r5, r29, 24 */
label_8009C710:;
    cpu->gpr[4] = mem_read8(cpu, cpu->gpr[25] + (u32)(s32)74);   /* lbz r4,74(r25) */
label_8009C714:;
    goto label_8009C720;   /* b 0x8009C720 */
label_8009C718:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[5] + 24u;   /* addi r5,r5,24 */
label_8009C71C:;
    cpu->gpr[29] = cpu->gpr[29] + 1u;   /* addi r29,r29,1 */
label_8009C720:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r29, r4 */
label_8009C724:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8009C740;   /* 4, 0, 0x8009C740 */
label_8009C728:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)12);   /* lwz r0,12(r25) */
label_8009C72C:;
    cpu->gpr[3] = cpu->gpr[0] + cpu->gpr[5];   /* add r3, r0, r5 */
label_8009C730:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lbz r0,16(r3) */
label_8009C734:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r0, r0 */
label_8009C738:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[30]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r30 */
label_8009C73C:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009C718u;   /* loop yield: hand the head back */
        goto label_8009C718;
    }   /* 12, 0, 0x8009C718 */
label_8009C740:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r29, r4 */
label_8009C744:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8009C76C;   /* 4, 0, 0x8009C76C */
label_8009C748:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[29] * 24);   /* mulli r0, r29, 24 */
label_8009C74C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)12);   /* lwz r3,12(r25) */
label_8009C750:;
    cpu->gpr[22] = cpu->gpr[3] + cpu->gpr[0];   /* add r22, r3, r0 */
label_8009C754:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[22] + (u32)(s32)16);   /* lbz r0,16(r22) */
label_8009C758:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r0, r0 */
label_8009C75C:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r30, r0 */
label_8009C760:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009C76C;   /* 4, 2, 0x8009C76C */
label_8009C764:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[29] + 1u;   /* addi r29,r29,1 */
label_8009C768:;
    goto label_8009C770;   /* b 0x8009C770 */
label_8009C76C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[22] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)8);   /* lwz r22,8(r6) */
label_8009C770:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[22]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r22, 0 */
label_8009C774:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009C7E0;   /* 12, 2, 0x8009C7E0 */
label_8009C778:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)4);   /* lwz r21,4(r22) */
label_8009C77C:;
    { s32 val_a = (s32)(cpu->gpr[21]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r21, 0 */
label_8009C780:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009C7C8;   /* 12, 2, 0x8009C7C8 */
label_8009C784:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[21] + (u32)(s32)40);   /* lwz r0,40(r21) */
label_8009C788:;
    cpu->gpr[23] = 0u;   /* li r23,0 */
label_8009C78C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009C790:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009C7B4;   /* 4, 2, 0x8009C7B4 */
label_8009C794:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[21];   /* or r3, r21, r21 */
label_8009C798:;
    cpu->lr = 0x8009C79Cu;   /* continuation of the call at 8009C798 */
    return 0x800D59B8u;
label_8009C7B4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[23] = 1u;   /* li r23,1 */
label_8009C7B8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[23]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r23, 0 */
label_8009C7BC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009C7C8;   /* 12, 2, 0x8009C7C8 */
label_8009C7C0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)4);   /* lwz r26,4(r22) */
label_8009C7C4:;
    goto label_8009C7E0;   /* b 0x8009C7E0 */
label_8009C7C8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r0,4(r31) */
label_8009C7CC:;
    cpu->gpr[3] = cpu->gpr[0] + cpu->gpr[24];   /* add r3, r0, r24 */
label_8009C7D0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r3,8(r3) */
label_8009C7D4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009C7D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009C7E0;   /* 12, 2, 0x8009C7E0 */
label_8009C7DC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r26,4(r3) */
label_8009C7E0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(11u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 11 */
label_8009C7E4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009C800;   /* 4, 2, 0x8009C800 */
label_8009C7E8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_8009C7EC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)40);   /* lwz r0,40(r3) */
label_8009C7F0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009C7F4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009C800;   /* 12, 2, 0x8009C800 */
label_8009C7F8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_8009C7FC:;
    cpu->gpr[26] = cpu->gpr[3] + 64u;   /* addi r26,r3,64 */
label_8009C800:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 0 */
label_8009C804:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009C810;   /* 4, 2, 0x8009C810 */
label_8009C808:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_8009C80C:;
    cpu->gpr[26] = cpu->gpr[3] + 16u;   /* addi r26,r3,16 */
label_8009C810:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r0,4(r31) */
label_8009C814:;
    cpu->gpr[5] = cpu->gpr[26];   /* or r5, r26, r26 */
label_8009C818:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
label_8009C81C:;
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[24];   /* add r4, r0, r24 */
label_8009C820:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r4,4(r4) */
label_8009C824:;
    cpu->lr = 0x8009C828u;   /* continuation of the call at 8009C824 */
    return 0x800763C0u;
label_8009C830:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[27]); u32 val_b = (u32)(cpu->gpr[28]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r27, r28 */
label_8009C834:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009C6B4u;   /* loop yield: hand the head back */
        goto label_8009C6B4;
    }   /* 12, 0, 0x8009C6B4 */
label_8009C838:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)20; for (u32 k = 21u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 21u)); }   /* lmw r21, 20(r1) */
label_8009C83C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r0,68(r1) */
label_8009C840:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8009C844:;
    cpu->gpr[1] = cpu->gpr[1] + 64u;   /* addi r1,r1,64 */
label_8009C848:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8009C6E8(CPUState* cpu) {
    goto label_8009C6E8;   /* the region is a graph: enter at the row's pc */
label_8009C6E8:;
    cpu->gpr[26] = cpu->gpr[3];   /* or r26, r3, r3 */
label_8009C6EC:;
    goto label_8009C7E0;   /* b 0x8009C7E0 */
label_8009C7E0:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(11u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 11 */
label_8009C7E4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009C800;   /* 4, 2, 0x8009C800 */
label_8009C7E8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_8009C7EC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)40);   /* lwz r0,40(r3) */
label_8009C7F0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009C7F4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009C800;   /* 12, 2, 0x8009C800 */
label_8009C7F8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_8009C7FC:;
    cpu->gpr[26] = cpu->gpr[3] + 64u;   /* addi r26,r3,64 */
label_8009C800:;
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 0 */
label_8009C804:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009C810;   /* 4, 2, 0x8009C810 */
label_8009C808:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_8009C80C:;
    cpu->gpr[26] = cpu->gpr[3] + 16u;   /* addi r26,r3,16 */
label_8009C810:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r0,4(r31) */
label_8009C814:;
    cpu->gpr[5] = cpu->gpr[26];   /* or r5, r26, r26 */
label_8009C818:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
label_8009C81C:;
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[24];   /* add r4, r0, r24 */
label_8009C820:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r4,4(r4) */
label_8009C824:;
    cpu->lr = 0x8009C828u;   /* continuation of the call at 8009C824 */
    return 0x800763C0u;
}

u32 tls_native_fn_8009C6F8(CPUState* cpu) {
    goto label_8009C6F8;   /* the region is a graph: enter at the row's pc */
label_8009C6F8:;
    cpu->gpr[26] = cpu->gpr[3];   /* or r26, r3, r3 */
label_8009C6FC:;
    goto label_8009C7E0;   /* b 0x8009C7E0 */
label_8009C7E0:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(11u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 11 */
label_8009C7E4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009C800;   /* 4, 2, 0x8009C800 */
label_8009C7E8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_8009C7EC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)40);   /* lwz r0,40(r3) */
label_8009C7F0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009C7F4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009C800;   /* 12, 2, 0x8009C800 */
label_8009C7F8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_8009C7FC:;
    cpu->gpr[26] = cpu->gpr[3] + 64u;   /* addi r26,r3,64 */
label_8009C800:;
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 0 */
label_8009C804:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009C810;   /* 4, 2, 0x8009C810 */
label_8009C808:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_8009C80C:;
    cpu->gpr[26] = cpu->gpr[3] + 16u;   /* addi r26,r3,16 */
label_8009C810:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r0,4(r31) */
label_8009C814:;
    cpu->gpr[5] = cpu->gpr[26];   /* or r5, r26, r26 */
label_8009C818:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
label_8009C81C:;
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[24];   /* add r4, r0, r24 */
label_8009C820:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r4,4(r4) */
label_8009C824:;
    cpu->lr = 0x8009C828u;   /* continuation of the call at 8009C824 */
    return 0x800763C0u;
}

u32 tls_native_fn_8009C79C(CPUState* cpu) {
    goto label_8009C79C;   /* the region is a graph: enter at the row's pc */
label_8009C79C:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009C7A0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009C7B8;   /* 4, 2, 0x8009C7B8 */
label_8009C7A4:;
    cpu->gpr[3] = cpu->gpr[21] + 32u;   /* addi r3,r21,32 */
label_8009C7A8:;
    cpu->lr = 0x8009C7ACu;   /* continuation of the call at 8009C7A8 */
    return 0x80473EFCu;
label_8009C7B8:;
    { s32 val_a = (s32)(cpu->gpr[23]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r23, 0 */
label_8009C7BC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009C7C8;   /* 12, 2, 0x8009C7C8 */
label_8009C7C0:;
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)4);   /* lwz r26,4(r22) */
label_8009C7C4:;
    goto label_8009C7E0;   /* b 0x8009C7E0 */
label_8009C7C8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r0,4(r31) */
label_8009C7CC:;
    cpu->gpr[3] = cpu->gpr[0] + cpu->gpr[24];   /* add r3, r0, r24 */
label_8009C7D0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r3,8(r3) */
label_8009C7D4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009C7D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009C7E0;   /* 12, 2, 0x8009C7E0 */
label_8009C7DC:;
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r26,4(r3) */
label_8009C7E0:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(11u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 11 */
label_8009C7E4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009C800;   /* 4, 2, 0x8009C800 */
label_8009C7E8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_8009C7EC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)40);   /* lwz r0,40(r3) */
label_8009C7F0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009C7F4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009C800;   /* 12, 2, 0x8009C800 */
label_8009C7F8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_8009C7FC:;
    cpu->gpr[26] = cpu->gpr[3] + 64u;   /* addi r26,r3,64 */
label_8009C800:;
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 0 */
label_8009C804:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009C810;   /* 4, 2, 0x8009C810 */
label_8009C808:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_8009C80C:;
    cpu->gpr[26] = cpu->gpr[3] + 16u;   /* addi r26,r3,16 */
label_8009C810:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r0,4(r31) */
label_8009C814:;
    cpu->gpr[5] = cpu->gpr[26];   /* or r5, r26, r26 */
label_8009C818:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
label_8009C81C:;
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[24];   /* add r4, r0, r24 */
label_8009C820:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r4,4(r4) */
label_8009C824:;
    cpu->lr = 0x8009C828u;   /* continuation of the call at 8009C824 */
    return 0x800763C0u;
}

u32 tls_native_fn_8009C7AC(CPUState* cpu) {
    goto label_8009C7AC;   /* the region is a graph: enter at the row's pc */
label_8009C7AC:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 3 */
label_8009C7B0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009C7B8;   /* 4, 2, 0x8009C7B8 */
label_8009C7B4:;
    cpu->gpr[23] = 1u;   /* li r23,1 */
label_8009C7B8:;
    { s32 val_a = (s32)(cpu->gpr[23]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r23, 0 */
label_8009C7BC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009C7C8;   /* 12, 2, 0x8009C7C8 */
label_8009C7C0:;
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)4);   /* lwz r26,4(r22) */
label_8009C7C4:;
    goto label_8009C7E0;   /* b 0x8009C7E0 */
label_8009C7C8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r0,4(r31) */
label_8009C7CC:;
    cpu->gpr[3] = cpu->gpr[0] + cpu->gpr[24];   /* add r3, r0, r24 */
label_8009C7D0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r3,8(r3) */
label_8009C7D4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009C7D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009C7E0;   /* 12, 2, 0x8009C7E0 */
label_8009C7DC:;
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r26,4(r3) */
label_8009C7E0:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(11u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 11 */
label_8009C7E4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009C800;   /* 4, 2, 0x8009C800 */
label_8009C7E8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_8009C7EC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)40);   /* lwz r0,40(r3) */
label_8009C7F0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009C7F4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009C800;   /* 12, 2, 0x8009C800 */
label_8009C7F8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_8009C7FC:;
    cpu->gpr[26] = cpu->gpr[3] + 64u;   /* addi r26,r3,64 */
label_8009C800:;
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 0 */
label_8009C804:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009C810;   /* 4, 2, 0x8009C810 */
label_8009C808:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_8009C80C:;
    cpu->gpr[26] = cpu->gpr[3] + 16u;   /* addi r26,r3,16 */
label_8009C810:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r0,4(r31) */
label_8009C814:;
    cpu->gpr[5] = cpu->gpr[26];   /* or r5, r26, r26 */
label_8009C818:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
label_8009C81C:;
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[24];   /* add r4, r0, r24 */
label_8009C820:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r4,4(r4) */
label_8009C824:;
    cpu->lr = 0x8009C828u;   /* continuation of the call at 8009C824 */
    return 0x800763C0u;
}

u32 tls_native_fn_8009C828(CPUState* cpu) {
    goto label_8009C828;   /* the region is a graph: enter at the row's pc */
label_8009C6B4:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r0,4(r31) */
label_8009C6B8:;
    cpu->gpr[26] = 0u;   /* li r26,0 */
label_8009C6BC:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[24] + cpu->gpr[0]);   /* lwzx r30, r24, r0 */
label_8009C6C0:;
    cpu->gpr[6] = cpu->gpr[0] + cpu->gpr[24];   /* add r6, r0, r24 */
label_8009C6C4:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(20u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 20 */
label_8009C6C8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009C6E0;   /* 12, 2, 0x8009C6E0 */
label_8009C6CC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(22u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 22 */
label_8009C6D0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009C6F0;   /* 12, 2, 0x8009C6F0 */
label_8009C6D4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(21u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 21 */
label_8009C6D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009C700;   /* 12, 2, 0x8009C700 */
label_8009C6DC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8009C70C;   /* b 0x8009C70C */
label_8009C6E0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_8009C6E4:;
    cpu->lr = 0x8009C6E8u;   /* continuation of the call at 8009C6E4 */
    return 0x800C0A8Cu;
label_8009C6F0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_8009C6F4:;
    cpu->lr = 0x8009C6F8u;   /* continuation of the call at 8009C6F4 */
    return 0x800C0A98u;
label_8009C700:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_8009C704:;
    cpu->gpr[26] = cpu->gpr[3] + 1868u;   /* addi r26,r3,1868 */
label_8009C708:;
    goto label_8009C7E0;   /* b 0x8009C7E0 */
label_8009C70C:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[5] = (u32)((s32)cpu->gpr[29] * 24);   /* mulli r5, r29, 24 */
label_8009C710:;
    cpu->gpr[4] = mem_read8(cpu, cpu->gpr[25] + (u32)(s32)74);   /* lbz r4,74(r25) */
label_8009C714:;
    goto label_8009C720;   /* b 0x8009C720 */
label_8009C718:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[5] + 24u;   /* addi r5,r5,24 */
label_8009C71C:;
    cpu->gpr[29] = cpu->gpr[29] + 1u;   /* addi r29,r29,1 */
label_8009C720:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r29, r4 */
label_8009C724:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8009C740;   /* 4, 0, 0x8009C740 */
label_8009C728:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)12);   /* lwz r0,12(r25) */
label_8009C72C:;
    cpu->gpr[3] = cpu->gpr[0] + cpu->gpr[5];   /* add r3, r0, r5 */
label_8009C730:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lbz r0,16(r3) */
label_8009C734:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r0, r0 */
label_8009C738:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(cpu->gpr[30]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r0, r30 */
label_8009C73C:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009C718u;   /* loop yield: hand the head back */
        goto label_8009C718;
    }   /* 12, 0, 0x8009C718 */
label_8009C740:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(cpu->gpr[4]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r29, r4 */
label_8009C744:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8009C76C;   /* 4, 0, 0x8009C76C */
label_8009C748:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[29] * 24);   /* mulli r0, r29, 24 */
label_8009C74C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)12);   /* lwz r3,12(r25) */
label_8009C750:;
    cpu->gpr[22] = cpu->gpr[3] + cpu->gpr[0];   /* add r22, r3, r0 */
label_8009C754:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[22] + (u32)(s32)16);   /* lbz r0,16(r22) */
label_8009C758:;
    cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r0, r0 */
label_8009C75C:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r30, r0 */
label_8009C760:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009C76C;   /* 4, 2, 0x8009C76C */
label_8009C764:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[29] + 1u;   /* addi r29,r29,1 */
label_8009C768:;
    goto label_8009C770;   /* b 0x8009C770 */
label_8009C76C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[22] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)8);   /* lwz r22,8(r6) */
label_8009C770:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[22]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r22, 0 */
label_8009C774:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009C7E0;   /* 12, 2, 0x8009C7E0 */
label_8009C778:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[21] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)4);   /* lwz r21,4(r22) */
label_8009C77C:;
    { s32 val_a = (s32)(cpu->gpr[21]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r21, 0 */
label_8009C780:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009C7C8;   /* 12, 2, 0x8009C7C8 */
label_8009C784:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[21] + (u32)(s32)40);   /* lwz r0,40(r21) */
label_8009C788:;
    cpu->gpr[23] = 0u;   /* li r23,0 */
label_8009C78C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009C790:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009C7B4;   /* 4, 2, 0x8009C7B4 */
label_8009C794:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[21];   /* or r3, r21, r21 */
label_8009C798:;
    cpu->lr = 0x8009C79Cu;   /* continuation of the call at 8009C798 */
    return 0x800D59B8u;
label_8009C7B4:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[23] = 1u;   /* li r23,1 */
label_8009C7B8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[23]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r23, 0 */
label_8009C7BC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009C7C8;   /* 12, 2, 0x8009C7C8 */
label_8009C7C0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)4);   /* lwz r26,4(r22) */
label_8009C7C4:;
    goto label_8009C7E0;   /* b 0x8009C7E0 */
label_8009C7C8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r0,4(r31) */
label_8009C7CC:;
    cpu->gpr[3] = cpu->gpr[0] + cpu->gpr[24];   /* add r3, r0, r24 */
label_8009C7D0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r3,8(r3) */
label_8009C7D4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009C7D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009C7E0;   /* 12, 2, 0x8009C7E0 */
label_8009C7DC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r26,4(r3) */
label_8009C7E0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(11u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 11 */
label_8009C7E4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009C800;   /* 4, 2, 0x8009C800 */
label_8009C7E8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_8009C7EC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)40);   /* lwz r0,40(r3) */
label_8009C7F0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009C7F4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009C800;   /* 12, 2, 0x8009C800 */
label_8009C7F8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_8009C7FC:;
    cpu->gpr[26] = cpu->gpr[3] + 64u;   /* addi r26,r3,64 */
label_8009C800:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 0 */
label_8009C804:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009C810;   /* 4, 2, 0x8009C810 */
label_8009C808:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_8009C80C:;
    cpu->gpr[26] = cpu->gpr[3] + 16u;   /* addi r26,r3,16 */
label_8009C810:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r0,4(r31) */
label_8009C814:;
    cpu->gpr[5] = cpu->gpr[26];   /* or r5, r26, r26 */
label_8009C818:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
label_8009C81C:;
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[24];   /* add r4, r0, r24 */
label_8009C820:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r4,4(r4) */
label_8009C824:;
    cpu->lr = 0x8009C828u;   /* continuation of the call at 8009C824 */
    return 0x800763C0u;
label_8009C828:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[27] = cpu->gpr[27] + 1u;   /* addi r27,r27,1 */
label_8009C82C:;
    cpu->gpr[24] = cpu->gpr[24] + 12u;   /* addi r24,r24,12 */
label_8009C830:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[27]); u32 val_b = (u32)(cpu->gpr[28]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r27, r28 */
label_8009C834:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8009C6B4u;   /* loop yield: hand the head back */
        goto label_8009C6B4;
    }   /* 12, 0, 0x8009C6B4 */
label_8009C838:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)20; for (u32 k = 21u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 21u)); }   /* lmw r21, 20(r1) */
label_8009C83C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r0,68(r1) */
label_8009C840:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8009C844:;
    cpu->gpr[1] = cpu->gpr[1] + 64u;   /* addi r1,r1,64 */
label_8009C848:;
    return cpu->lr;   /* blr */
}
