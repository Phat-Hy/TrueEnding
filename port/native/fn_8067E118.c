/* Port of memmove (0x8067E118, msl_c.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8067E118  tls_native_fn_8067E118  pc  none  yield:0x8067E198,yield:0x8067E1BC   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_8067E118(CPUState* cpu) {
    goto label_8067E118;   /* the region is a graph: enter at the row's pc */
label_8067E118:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
label_8067E11C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8067E120:;
    cpu->gpr[6] = cpu->gpr[3] ^ cpu->gpr[4];   /* xor r6, r3, r4 */
label_8067E124:;
    { u32 val_a = (u32)(cpu->gpr[5]); u32 val_b = (u32)(32u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r5, 0x0020 */
label_8067E128:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
label_8067E12C:;
    cpu->gpr[0] = cpu->gpr[6] ? (u32)__builtin_clz(cpu->gpr[6]) : 32u;   /* cntlzw r0, r6 */
label_8067E130:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_8067E134:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
label_8067E138:;
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
label_8067E13C:;
    cpu->gpr[7] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r7, r0, 1, 31, 31 */
label_8067E140:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8067E180;   /* 12, 0, 0x8067E180 */
label_8067E144:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[6] & 0x00000003u;   /* rlwinm. r0,r6,0,30,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8067E148:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E164;   /* 12, 2, 0x8067E164 */
label_8067E14C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_8067E150:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067E15C;   /* 4, 2, 0x8067E15C */
label_8067E154:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x8067E158u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8067E3ECu, &tls_cyc);   /* in-block call 0x8067E3EC */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8067E158u))
        return 0x8067E158u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8067E158:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8067E178;   /* b 0x8067E178 */
label_8067E15C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x8067E160u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8067E4ACu, &tls_cyc);   /* in-block call 0x8067E4AC */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8067E160u))
        return 0x8067E160u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8067E160:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8067E178;   /* b 0x8067E178 */
label_8067E164:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_8067E168:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067E174;   /* 4, 2, 0x8067E174 */
label_8067E16C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x8067E170u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8067E288u, &tls_cyc);   /* in-block call 0x8067E288 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8067E170u))
        return 0x8067E170u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8067E170:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8067E178;   /* b 0x8067E178 */
label_8067E174:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->lr = 0x8067E178u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x8067E344u, &tls_cyc);   /* in-block call 0x8067E344 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x8067E178u))
        return 0x8067E178u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_8067E178:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_8067E17C:;
    goto label_8067E1D0;   /* b 0x8067E1D0 */
label_8067E180:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r7, 0 */
label_8067E184:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8067E1AC;   /* 4, 2, 0x8067E1AC */
label_8067E188:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 4294967295u;   /* addi r4,r4,-1 */
label_8067E18C:;
    cpu->gpr[3] = cpu->gpr[3] + 4294967295u;   /* addi r3,r3,-1 */
label_8067E190:;
    cpu->gpr[5] = cpu->gpr[5] + 1u;   /* addi r5,r5,1 */
label_8067E194:;
    cpu->downcount -= 2u; goto label_8067E1A0;   /* b 0x8067E1A0 */
label_8067E198:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[4] + (u32)(s32)1; cpu->gpr[0] = mem_read8(cpu, ea); cpu->gpr[4] = ea; }   /* lbzu r0, 1(r4) */
label_8067E19C:;
    { u32 ea = cpu->gpr[3] + (u32)(s32)1; mem_write8(cpu, ea, (u8)cpu->gpr[0]); cpu->gpr[3] = ea; }   /* stbu r0,1(r3) */
label_8067E1A0:;
    { u64 tls_res = (u64)cpu->gpr[5] + (u64)(u32)(s32)-1u;
      cpu->gpr[5] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r5, r5, -1 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[5]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8067E1A4:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8067E198u;   /* loop yield: hand the head back */
        goto label_8067E198;
    }   /* 4, 2, 0x8067E198 */
label_8067E1A8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_8067E1CC;   /* b 0x8067E1CC */
label_8067E1AC:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[5];   /* add r4, r4, r5 */
label_8067E1B0:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[5];   /* add r3, r3, r5 */
label_8067E1B4:;
    cpu->gpr[5] = cpu->gpr[5] + 1u;   /* addi r5,r5,1 */
label_8067E1B8:;
    cpu->downcount -= 2u; goto label_8067E1C4;   /* b 0x8067E1C4 */
label_8067E1BC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[4] + (u32)(s32)-1; cpu->gpr[0] = mem_read8(cpu, ea); cpu->gpr[4] = ea; }   /* lbzu r0, -1(r4) */
label_8067E1C0:;
    { u32 ea = cpu->gpr[3] + (u32)(s32)-1; mem_write8(cpu, ea, (u8)cpu->gpr[0]); cpu->gpr[3] = ea; }   /* stbu r0,-1(r3) */
label_8067E1C4:;
    { u64 tls_res = (u64)cpu->gpr[5] + (u64)(u32)(s32)-1u;
      cpu->gpr[5] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r5, r5, -1 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[5]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8067E1C8:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8067E1BCu;   /* loop yield: hand the head back */
        goto label_8067E1BC;
    }   /* 4, 2, 0x8067E1BC */
label_8067E1CC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_8067E1D0:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
label_8067E1D4:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
label_8067E1D8:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8067E1DC:;
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
label_8067E1E0:;
    return cpu->lr;   /* blr */
}
