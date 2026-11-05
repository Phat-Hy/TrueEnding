/* Port of fn_800C5FF0 (0x800C5FF0, game_joint.c) - 2 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800C5FF0  tls_native_fn_800C5FF0  pc  none  yield:0x800C6018   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x800C6030  tls_native_fn_800C6030  pc  none  ret:36,yield:0x800C6018   # piece 1 (returns the caller's lr from r1+36 - 4 columns?)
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

u32 tls_native_fn_800C5FF0(CPUState* cpu) {
    goto label_800C5FF0;   /* the region is a graph: enter at the row's pc */
label_800C5FF0:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
label_800C5FF4:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800C5FF8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
label_800C5FFC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[31]);   /* stw r31,28(r1) */
label_800C6000:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)24);   /* lwz r31,24(r3) */
label_800C6004:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[30]);   /* stw r30,24(r1) */
label_800C6008:;
    cpu->gpr[30] = cpu->gpr[4];   /* or r30, r4, r4 */
label_800C600C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[29]);   /* stw r29,20(r1) */
label_800C6010:;
    cpu->gpr[29] = cpu->gpr[3];   /* or r29, r3, r3 */
label_800C6014:;
    goto label_800C6044;   /* b 0x800C6044 */
label_800C6018:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r3,0(r31) */
label_800C601C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r3,4(r3) */
label_800C6020:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r3,0(r3) */
label_800C6024:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lwz r3,16(r3) */
label_800C6028:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lwz r3,16(r3) */
label_800C602C:;
    cpu->lr = 0x800C6030u;   /* continuation of the call at 800C602C */
    return 0x800DC6B4u;
label_800C6044:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)28);   /* lwz r0,28(r29) */
label_800C6048:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r3,24(r29) */
label_800C604C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_800C6050:;
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[0];   /* add r0, r3, r0 */
label_800C6054:;
    { u32 val_a = (u32)(cpu->gpr[31]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r31, r0 */
label_800C6058:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800C6018u;   /* loop yield: hand the head back */
        goto label_800C6018;
    }   /* 4, 2, 0x800C6018 */
label_800C605C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800C6060:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_800C6064:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_800C6068:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_800C606C:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_800C6070:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800C6074:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_800C6078:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_800C6030(CPUState* cpu) {
    goto label_800C6030;   /* the region is a graph: enter at the row's pc */
label_800C6018:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r3,0(r31) */
label_800C601C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r3,4(r3) */
label_800C6020:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r3,0(r3) */
label_800C6024:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lwz r3,16(r3) */
label_800C6028:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)16);   /* lwz r3,16(r3) */
label_800C602C:;
    cpu->lr = 0x800C6030u;   /* continuation of the call at 800C602C */
    return 0x800DC6B4u;
label_800C6030:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[30]); u32 val_b = (u32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r30, r3 */
label_800C6034:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800C6040;   /* 4, 2, 0x800C6040 */
label_800C6038:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)0);   /* lwz r3,0(r31) */
label_800C603C:;
    goto label_800C6060;   /* b 0x800C6060 */
label_800C6040:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[31] + 4u;   /* addi r31,r31,4 */
label_800C6044:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)28);   /* lwz r0,28(r29) */
label_800C6048:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r3,24(r29) */
label_800C604C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_800C6050:;
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[0];   /* add r0, r3, r0 */
label_800C6054:;
    { u32 val_a = (u32)(cpu->gpr[31]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r31, r0 */
label_800C6058:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800C6018u;   /* loop yield: hand the head back */
        goto label_800C6018;
    }   /* 4, 2, 0x800C6018 */
label_800C605C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800C6060:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_800C6064:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_800C6068:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_800C606C:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_800C6070:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_800C6074:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_800C6078:;
    return cpu->lr;   /* blr */
}
