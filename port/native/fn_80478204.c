/* Port of fn_80478204 (0x80478204, game_sequence.c) - 16 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80478204  tls_native_fn_80478204  pc  none  0x8046D1EC	0x80478230   # piece 0
// PORT-ROW: 0x80478230  tls_native_fn_80478230  pc  none  0x8006A950	0x80478238   # piece 1
// PORT-ROW: 0x80478238  tls_native_fn_80478238  pc  none  0x8006B404	0x80478240   # piece 2
// PORT-ROW: 0x80478240  tls_native_fn_80478240  pc  none  0x800DC6B4	0x80478248   # piece 3
// PORT-ROW: 0x80478248  tls_native_fn_80478248  pc  none  yield:0x80478264   # piece 4 (returns cpu->lr)
// PORT-ROW: 0x804782AC  tls_native_fn_804782AC  pc  none   # piece 5 (returns cpu->lr)
// PORT-ROW: 0x804782D4  tls_native_fn_804782D4  pc  none   # piece 6 (returns cpu->lr)
// PORT-ROW: 0x804782E8  tls_native_fn_804782E8  pc  none  0x8046C3FC	0x80478300   # piece 7
// PORT-ROW: 0x80478300  tls_native_fn_80478300  pc  none   # piece 8 (returns cpu->lr)
// PORT-ROW: 0x80478314  tls_native_fn_80478314  pc  none  ret:292   # piece 9 (returns the caller's lr from r1+292 - 4 columns?)
// PORT-ROW: 0x8047833C  tls_native_fn_8047833C  pc  none  0x80686EA4	0x80478340   # piece 10
// PORT-ROW: 0x80478340  tls_native_fn_80478340  pc  none  ret:292   # piece 11 (returns the caller's lr from r1+292 - 4 columns?)
// PORT-ROW: 0x80478390  tls_native_fn_80478390  pc  none  ret:292   # piece 12 (returns the caller's lr from r1+292 - 4 columns?)
// PORT-ROW: 0x804783A0  tls_native_fn_804783A0  pc  none  0x8046F5CC	0x804783AC   # piece 13
// PORT-ROW: 0x804783AC  tls_native_fn_804783AC  pc  none  ret:292   # piece 14 (returns the caller's lr from r1+292 - 4 columns?)
// PORT-ROW: 0x804783B8  tls_native_fn_804783B8  pc  none  ret:292   # piece 15 (returns the caller's lr from r1+292 - 4 columns?)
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

u32 tls_native_fn_80478204(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-288; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -288(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)292, cpu->gpr[0]);   /* stw r0,292(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)284, cpu->gpr[31]);   /* stw r31,284(r1) */
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
    cpu->gpr[3] = cpu->gpr[1] + 16u;   /* addi r3,r1,16 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)280, cpu->gpr[30]);   /* stw r30,280(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)276, cpu->gpr[29]);   /* stw r29,276(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)272, cpu->gpr[28]);   /* stw r28,272(r1) */
    cpu->gpr[28] = cpu->gpr[5];   /* or r28, r5, r5 */
    cpu->lr = 0x80478230u;
    return 0x8046D1ECu;
}

u32 tls_native_fn_80478230(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 16u;   /* addi r3,r1,16 */
    cpu->lr = 0x80478238u;
    return 0x8006A950u;
}

u32 tls_native_fn_80478238(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 16u;   /* addi r3,r1,16 */
    cpu->lr = 0x80478240u;
    return 0x8006B404u;
}

u32 tls_native_fn_80478240(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 16u;   /* addi r3,r1,16 */
    cpu->lr = 0x80478248u;
    return 0x800DC6B4u;
}

u32 tls_native_fn_80478248(CPUState* cpu) {
    goto label_80478248;   /* the region is a graph: enter at the row's pc */
label_80478248:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[28]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r28, 0 */
label_8047824C:;
    cpu->gpr[5] = cpu->gpr[3];   /* or r5, r3, r3 */
label_80478250:;
    cpu->gpr[30] = 0u;   /* li r30,0 */
label_80478254:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_804782B0;   /* 12, 2, 0x804782B0 */
label_80478258:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)16084);   /* lwz r4,16084(r31) */
label_8047825C:;
    cpu->gpr[0] = cpu->gpr[31] + 16080u;   /* addi r0,r31,16080 */
label_80478260:;
    goto label_80478268;   /* b 0x80478268 */
label_80478264:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r4,4(r4) */
label_80478268:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r0 */
label_8047826C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80478280;   /* 12, 2, 0x80478280 */
label_80478270:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lwz r6,8(r4) */
label_80478274:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)72);   /* lwz r6,72(r6) */
label_80478278:;
    { u32 val_a = (u32)(cpu->gpr[3]); u32 val_b = (u32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r3, r6 */
label_8047827C:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80478264u;   /* loop yield: hand the head back */
        goto label_80478264;
    }   /* 4, 2, 0x80478264 */
label_80478280:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[31] + 16080u;   /* addi r0,r31,16080 */
label_80478284:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r0 */
label_80478288:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_804782A0;   /* 12, 2, 0x804782A0 */
label_8047828C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lwz r30,8(r4) */
label_80478290:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[30] + (u32)(s32)5);   /* lbz r0,5(r30) */
label_80478294:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80478298:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_804782A0;   /* 4, 2, 0x804782A0 */
label_8047829C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_804782B0;   /* b 0x804782B0 */
label_804782A0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_804782A4:;
    cpu->gpr[4] = cpu->gpr[31] + 72u;   /* addi r4,r31,72 */
label_804782A8:;
    cpu->lr = 0x804782ACu;   /* continuation of the call at 804782A8 */
    return 0x8046F834u;
label_804782B0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 0 */
label_804782B4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_804783B0;   /* 4, 2, 0x804783B0 */
label_804782B8:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[5] = 0x80750000u;   /* lis r5,-32651 */
label_804782BC:;
    cpu->gpr[3] = 92u;   /* li r3,92 */
label_804782C0:;
    cpu->gpr[5] = cpu->gpr[5] + 24744u;   /* addi r5,r5,24744 */
label_804782C4:;
    cpu->gpr[4] = 2u;   /* li r4,2 */
label_804782C8:;
    cpu->gpr[6] = cpu->gpr[5];   /* or r6, r5, r5 */
label_804782CC:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_804782D0:;
    cpu->lr = 0x804782D4u;   /* continuation of the call at 804782D0 */
    return 0x80084320u;
label_804783B0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_804783B4:;
    cpu->lr = 0x804783B8u;   /* continuation of the call at 804783B4 */
    return 0x804730D4u;
}

u32 tls_native_fn_804782AC(CPUState* cpu) {
    goto label_804782AC;   /* the region is a graph: enter at the row's pc */
label_804782AC:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_804782B0:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 0 */
label_804782B4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_804783B0;   /* 4, 2, 0x804783B0 */
label_804782B8:;
    cpu->gpr[5] = 0x80750000u;   /* lis r5,-32651 */
label_804782BC:;
    cpu->gpr[3] = 92u;   /* li r3,92 */
label_804782C0:;
    cpu->gpr[5] = cpu->gpr[5] + 24744u;   /* addi r5,r5,24744 */
label_804782C4:;
    cpu->gpr[4] = 2u;   /* li r4,2 */
label_804782C8:;
    cpu->gpr[6] = cpu->gpr[5];   /* or r6, r5, r5 */
label_804782CC:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_804782D0:;
    cpu->lr = 0x804782D4u;   /* continuation of the call at 804782D0 */
    return 0x80084320u;
label_804783B0:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_804783B4:;
    cpu->lr = 0x804783B8u;   /* continuation of the call at 804783B4 */
    return 0x804730D4u;
}

u32 tls_native_fn_804782D4(CPUState* cpu) {
    goto label_804782D4;   /* the region is a graph: enter at the row's pc */
label_804782D4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_804782D8:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_804782DC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_804782F4;   /* 12, 2, 0x804782F4 */
label_804782E0:;
    cpu->gpr[4] = cpu->gpr[1] + 16u;   /* addi r4,r1,16 */
label_804782E4:;
    cpu->lr = 0x804782E8u;   /* continuation of the call at 804782E4 */
    return 0x80472FACu;
label_804782F4:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_804782F8:;
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
label_804782FC:;
    cpu->lr = 0x80478300u;   /* continuation of the call at 804782FC */
    return 0x8046C3FCu;
}

u32 tls_native_fn_804782E8(CPUState* cpu) {
    cpu->gpr[3] = 0x80790000u;   /* lis r3,-32647 */
    cpu->gpr[3] = cpu->gpr[3] + 4294967176u;   /* addi r3,r3,-120 */
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)0, cpu->gpr[3]);   /* stw r3,0(r30) */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
    cpu->lr = 0x80478300u;
    return 0x8046C3FCu;
}

u32 tls_native_fn_80478300(CPUState* cpu) {
    goto label_80478300;   /* the region is a graph: enter at the row's pc */
label_80478300:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80478304:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80478394;   /* 12, 2, 0x80478394 */
label_80478308:;
    cpu->gpr[28] = cpu->gpr[31] + 16080u;   /* addi r28,r31,16080 */
label_8047830C:;
    cpu->gpr[3] = 12u;   /* li r3,12 */
label_80478310:;
    cpu->lr = 0x80478314u;   /* continuation of the call at 80478310 */
    return 0x800844D8u;
label_80478394:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_80478398:;
    cpu->gpr[4] = 4u;   /* li r4,4 */
label_8047839C:;
    cpu->lr = 0x804783A0u;   /* continuation of the call at 8047839C */
    return 0x80473104u;
}

u32 tls_native_fn_80478314(CPUState* cpu) {
    goto label_80478314;   /* the region is a graph: enter at the row's pc */
label_80478314:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80478318:;
    cpu->gpr[29] = cpu->gpr[3];   /* or r29, r3, r3 */
label_8047831C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80478340;   /* 4, 2, 0x80478340 */
label_80478320:;
    cpu->gpr[3] = 0x807C0000u;   /* lis r3,-32644 */
label_80478324:;
    cpu->gpr[4] = 0x80780000u;   /* lis r4,-32648 */
label_80478328:;
    cpu->gpr[3] = cpu->gpr[3] + 4294946600u;   /* addi r3,r3,-20696 */
label_8047832C:;
    cpu->gpr[3] = cpu->gpr[3] + 160u;   /* addi r3,r3,160 */
label_80478330:;
    cpu->gpr[4] = cpu->gpr[4] + 4294940688u;   /* addi r4,r4,-26608 */
label_80478334:;
    { u32 a = (cpu->cr >> (31u - 6u)) & 1u;
      u32 b = (cpu->cr >> (31u - 6u)) & 1u;
      u32 mask = 0x02000000u;
      u32 value = (a ^ b) & 1u;
      cpu->cr = (cpu->cr & ~mask) | (value ? mask : 0u); }   /* crxor 6, 6, 6 */
label_80478338:;
    cpu->lr = 0x8047833Cu;   /* continuation of the call at 80478338 */
    return 0x80680770u;
label_80478340:;
    { u64 tls_res = (u64)cpu->gpr[29] + (u64)(u32)(s32)8u;
      cpu->gpr[3] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r3, r29, 8 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[3]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80478344:;
    cpu->gpr[0] = cpu->gpr[31] + 16080u;   /* addi r0,r31,16080 */
label_80478348:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
label_8047834C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[29]);   /* stw r29,12(r1) */
label_80478350:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80478358;   /* 12, 2, 0x80478358 */
label_80478354:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[30]);   /* stw r30,0(r3) */
label_80478358:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lwz r3,0(r28) */
label_8047835C:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80478360:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r5,12(r1) */
label_80478364:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[5]);   /* stw r5,4(r3) */
label_80478368:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lwz r0,0(r28) */
label_8047836C:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r5) */
label_80478370:;
    mem_write32(cpu, cpu->gpr[28] + (u32)(s32)0, cpu->gpr[5]);   /* stw r5,0(r28) */
label_80478374:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)4, cpu->gpr[28]);   /* stw r28,4(r5) */
label_80478378:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)16076);   /* lwz r3,16076(r31) */
label_8047837C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[4]);   /* stw r4,12(r1) */
label_80478380:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_80478384:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)16076, cpu->gpr[0]);   /* stw r0,16076(r31) */
label_80478388:;
    goto label_804783B8;   /* b 0x804783B8 */
label_804783B8:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_804783BC:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)284);   /* lwz r31,284(r1) */
label_804783C0:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)280);   /* lwz r30,280(r1) */
label_804783C4:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)276);   /* lwz r29,276(r1) */
label_804783C8:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)272);   /* lwz r28,272(r1) */
label_804783CC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)292);   /* lwz r0,292(r1) */
label_804783D0:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_804783D4:;
    cpu->gpr[1] = cpu->gpr[1] + 288u;   /* addi r1,r1,288 */
label_804783D8:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8047833C(CPUState* cpu) {
    cpu->lr = 0x80478340u;
    return 0x80686EA4u;
}

u32 tls_native_fn_80478340(CPUState* cpu) {
    goto label_80478340;   /* the region is a graph: enter at the row's pc */
label_80478340:;
    { u64 tls_res = (u64)cpu->gpr[29] + (u64)(u32)(s32)8u;
      cpu->gpr[3] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r3, r29, 8 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[3]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80478344:;
    cpu->gpr[0] = cpu->gpr[31] + 16080u;   /* addi r0,r31,16080 */
label_80478348:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
label_8047834C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[29]);   /* stw r29,12(r1) */
label_80478350:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80478358;   /* 12, 2, 0x80478358 */
label_80478354:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)0, cpu->gpr[30]);   /* stw r30,0(r3) */
label_80478358:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lwz r3,0(r28) */
label_8047835C:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80478360:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r5,12(r1) */
label_80478364:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)4, cpu->gpr[5]);   /* stw r5,4(r3) */
label_80478368:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)0);   /* lwz r0,0(r28) */
label_8047836C:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r5) */
label_80478370:;
    mem_write32(cpu, cpu->gpr[28] + (u32)(s32)0, cpu->gpr[5]);   /* stw r5,0(r28) */
label_80478374:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)4, cpu->gpr[28]);   /* stw r28,4(r5) */
label_80478378:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)16076);   /* lwz r3,16076(r31) */
label_8047837C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[4]);   /* stw r4,12(r1) */
label_80478380:;
    cpu->gpr[0] = cpu->gpr[3] + 1u;   /* addi r0,r3,1 */
label_80478384:;
    mem_write32(cpu, cpu->gpr[31] + (u32)(s32)16076, cpu->gpr[0]);   /* stw r0,16076(r31) */
label_80478388:;
    goto label_804783B8;   /* b 0x804783B8 */
label_804783B8:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_804783BC:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)284);   /* lwz r31,284(r1) */
label_804783C0:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)280);   /* lwz r30,280(r1) */
label_804783C4:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)276);   /* lwz r29,276(r1) */
label_804783C8:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)272);   /* lwz r28,272(r1) */
label_804783CC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)292);   /* lwz r0,292(r1) */
label_804783D0:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_804783D4:;
    cpu->gpr[1] = cpu->gpr[1] + 288u;   /* addi r1,r1,288 */
label_804783D8:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80478390(CPUState* cpu) {
    goto label_80478390;   /* the region is a graph: enter at the row's pc */
label_80478390:;
    goto label_804783B8;   /* b 0x804783B8 */
label_804783B8:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_804783BC:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)284);   /* lwz r31,284(r1) */
label_804783C0:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)280);   /* lwz r30,280(r1) */
label_804783C4:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)276);   /* lwz r29,276(r1) */
label_804783C8:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)272);   /* lwz r28,272(r1) */
label_804783CC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)292);   /* lwz r0,292(r1) */
label_804783D0:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_804783D4:;
    cpu->gpr[1] = cpu->gpr[1] + 288u;   /* addi r1,r1,288 */
label_804783D8:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_804783A0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = cpu->gpr[30];   /* or r4, r30, r30 */
    cpu->lr = 0x804783ACu;
    return 0x8046F5CCu;
}

u32 tls_native_fn_804783AC(CPUState* cpu) {
    goto label_804783AC;   /* the region is a graph: enter at the row's pc */
label_804783AC:;
    goto label_804783B8;   /* b 0x804783B8 */
label_804783B8:;
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_804783BC:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)284);   /* lwz r31,284(r1) */
label_804783C0:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)280);   /* lwz r30,280(r1) */
label_804783C4:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)276);   /* lwz r29,276(r1) */
label_804783C8:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)272);   /* lwz r28,272(r1) */
label_804783CC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)292);   /* lwz r0,292(r1) */
label_804783D0:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_804783D4:;
    cpu->gpr[1] = cpu->gpr[1] + 288u;   /* addi r1,r1,288 */
label_804783D8:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_804783B8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)284);   /* lwz r31,284(r1) */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)280);   /* lwz r30,280(r1) */
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)276);   /* lwz r29,276(r1) */
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)272);   /* lwz r28,272(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)292);   /* lwz r0,292(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 288u;   /* addi r1,r1,288 */
    return cpu->lr;   /* blr */
}
