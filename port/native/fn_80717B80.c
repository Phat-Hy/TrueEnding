/* Port of fn_80717B80 (0x80717B80, game_net_sdk_057.c) - 6 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80717B80  tls_native_fn_80717B80  pc  none  0x807187D0	0x80717BA0   # piece 0
// PORT-ROW: 0x80717BA0  tls_native_fn_80717BA0  pc  none  0x805F3130	0x80717BA8   # piece 1
// PORT-ROW: 0x80717BA8  tls_native_fn_80717BA8  pc  none  yield:0x80717BB4   # piece 2 (returns cpu->lr)
// PORT-ROW: 0x80717BC4  tls_native_fn_80717BC4  pc  none  yield:0x80717BB4   # piece 3 (returns cpu->lr)
// PORT-ROW: 0x80717BD8  tls_native_fn_80717BD8  pc  none  0x805F3210	0x80717BE0   # piece 4
// PORT-ROW: 0x80717BE0  tls_native_fn_80717BE0  pc  none  ret:36   # piece 5 (returns the caller's lr from r1+36 - 4 columns?)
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

u32 tls_native_fn_80717B80(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[31]);   /* stw r31,28(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[30]);   /* stw r30,24(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[29]);   /* stw r29,20(r1) */
    cpu->gpr[29] = cpu->gpr[3];   /* or r29, r3, r3 */
    cpu->lr = 0x80717BA0u;
    return 0x807187D0u;
}

u32 tls_native_fn_80717BA0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[3] + 852u;   /* addi r3,r3,852 */
    cpu->lr = 0x80717BA8u;
    return 0x805F3130u;
}

u32 tls_native_fn_80717BA8(CPUState* cpu) {
    goto label_80717BA8;   /* the region is a graph: enter at the row's pc */
label_80717BA8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)4);   /* lwz r31,4(r29) */
label_80717BAC:;
    cpu->gpr[30] = cpu->gpr[29] + 4u;   /* addi r30,r29,4 */
label_80717BB0:;
    goto label_80717BC4;   /* b 0x80717BC4 */
label_80717BB4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_80717BB8:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r31,0(r31) */
label_80717BBC:;
    cpu->gpr[3] = cpu->gpr[3] + 4294967048u;   /* addi r3,r3,-248 */
label_80717BC0:;
    cpu->lr = 0x80717BC4u;   /* continuation of the call at 80717BC0 */
    return 0x8070A050u;
label_80717BC4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[31]); u32 val_b = (u32)(cpu->gpr[30]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r31, r30 */
label_80717BC8:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80717BB4u;   /* loop yield: hand the head back */
        goto label_80717BB4;
    }   /* 4, 2, 0x80717BB4 */
label_80717BCC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_80717BD0:;
    cpu->lr = 0x80717BD4u;   /* the chunk's bl */
    goto label_80717D10;   /* INLINED: the callee cannot return, so its code is in this region */
label_80717D10:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-48; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -48(r1) */
label_80717D14:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80717D18:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
label_80717D1C:;
    cpu->gpr[11] = cpu->gpr[1] + 48u;   /* addi r11,r1,48 */
label_80717D20:;
    cpu->lr = 0x80717D24u;   /* continuation of the call at 80717D20 */
    return 0x80695EACu;
}

u32 tls_native_fn_80717BC4(CPUState* cpu) {
    goto label_80717BC4;   /* the region is a graph: enter at the row's pc */
label_80717BB4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_80717BB8:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r31,0(r31) */
label_80717BBC:;
    cpu->gpr[3] = cpu->gpr[3] + 4294967048u;   /* addi r3,r3,-248 */
label_80717BC0:;
    cpu->lr = 0x80717BC4u;   /* continuation of the call at 80717BC0 */
    return 0x8070A050u;
label_80717BC4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[31]); u32 val_b = (u32)(cpu->gpr[30]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r31, r30 */
label_80717BC8:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80717BB4u;   /* loop yield: hand the head back */
        goto label_80717BB4;
    }   /* 4, 2, 0x80717BB4 */
label_80717BCC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[29];   /* or r3, r29, r29 */
label_80717BD0:;
    cpu->lr = 0x80717BD4u;   /* the chunk's bl */
    goto label_80717D10;   /* INLINED: the callee cannot return, so its code is in this region */
label_80717D10:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-48; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -48(r1) */
label_80717D14:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80717D18:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
label_80717D1C:;
    cpu->gpr[11] = cpu->gpr[1] + 48u;   /* addi r11,r1,48 */
label_80717D20:;
    cpu->lr = 0x80717D24u;   /* continuation of the call at 80717D20 */
    return 0x80695EACu;
}

u32 tls_native_fn_80717BD8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[3] + 852u;   /* addi r3,r3,852 */
    cpu->lr = 0x80717BE0u;
    return 0x805F3210u;
}

u32 tls_native_fn_80717BE0(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
    return cpu->lr;   /* blr */
}
