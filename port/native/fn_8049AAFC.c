/* Port of fn_8049AAFC (0x8049AAFC, game_net_lobby_room.c) - 5 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8049AAFC  tls_native_fn_8049AAFC  pc  none  yield:0x8049ABD4   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x8049AB58  tls_native_fn_8049AB58  pc  none  ret:36,yield:0x8049ABD4   # piece 1 (returns the caller's lr from r1+36 - 4 columns?)
// PORT-ROW: 0x8049AB70  tls_native_fn_8049AB70  pc  none  ret:36   # piece 2 (returns the caller's lr from r1+36 - 4 columns?)
// PORT-ROW: 0x8049ABA4  tls_native_fn_8049ABA4  pc  none  ret:36,yield:0x8049ABD4   # piece 3 (returns the caller's lr from r1+36 - 4 columns?)
// PORT-ROW: 0x8049ABE4  tls_native_fn_8049ABE4  pc  none  ret:36,yield:0x8049ABD4   # piece 4 (returns the caller's lr from r1+36 - 4 columns?)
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

u32 tls_native_fn_8049AAFC(CPUState* cpu) {
    goto label_8049AAFC;   /* the region is a graph: enter at the row's pc */
label_8049AAFC:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
label_8049AB00:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8049AB04:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
label_8049AB08:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[31]);   /* stw r31,28(r1) */
label_8049AB0C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[30]);   /* stw r30,24(r1) */
label_8049AB10:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_8049AB14:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[29]);   /* stw r29,20(r1) */
label_8049AB18:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[28]);   /* stw r28,16(r1) */
label_8049AB1C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)832);   /* lwz r4,832(r3) */
label_8049AB20:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 3) & 0xC0000000u;   /* rlwinm r0, r4, 3, 0, 1 */
label_8049AB24:;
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
label_8049AB28:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8049ABF8;   /* 12, 2, 0x8049ABF8 */
label_8049AB2C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 4) & 0xC0000000u;   /* rlwinm r0, r4, 4, 0, 1 */
label_8049AB30:;
    cpu->gpr[31] = 1u;   /* li r31,1 */
label_8049AB34:;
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
label_8049AB38:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8049AB58;   /* 12, 2, 0x8049AB58 */
label_8049AB3C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26136);   /* lwz r4,-26136(r13) */
label_8049AB40:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)1456);   /* lwz r0,1456(r4) */
label_8049AB44:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8049AB48:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8049AB58;   /* 12, 2, 0x8049AB58 */
label_8049AB4C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[31] = 0u;   /* li r31,0 */
label_8049AB50:;
    cpu->gpr[3] = cpu->gpr[3] + 272u;   /* addi r3,r3,272 */
label_8049AB54:;
    cpu->lr = 0x8049AB58u;   /* continuation of the call at 8049AB54 */
    return 0x8008CD60u;
label_8049AB58:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)832);   /* lwz r0,832(r30) */
label_8049AB5C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 5) & 0xC0000000u;   /* rlwinm r0, r0, 5, 0, 1 */
label_8049AB60:;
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
label_8049AB64:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8049AB74;   /* 12, 2, 0x8049AB74 */
label_8049AB68:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)804);   /* lwz r3,804(r30) */
label_8049AB6C:;
    cpu->lr = 0x8049AB70u;   /* continuation of the call at 8049AB6C */
    return 0x8008CD60u;
label_8049AB74:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-23712);   /* lwz r3,-23712(r13) */
label_8049AB78:;
    cpu->gpr[29] = 1u;   /* li r29,1 */
label_8049AB7C:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8049AB80:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8049ABB0;   /* 12, 2, 0x8049ABB0 */
label_8049AB84:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)56);   /* lwz r0,56(r3) */
label_8049AB88:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000004u;   /* rlwinm r0,r0,0,29,29 */
label_8049AB8C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_8049AB90:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8049ABB0;   /* 12, 2, 0x8049ABB0 */
label_8049AB94:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_8049AB98:;
    cpu->gpr[4] = cpu->gpr[30] + 808u;   /* addi r4,r30,808 */
label_8049AB9C:;
    cpu->gpr[3] = cpu->gpr[3] + 516u;   /* addi r3,r3,516 */
label_8049ABA0:;
    cpu->lr = 0x8049ABA4u;   /* continuation of the call at 8049ABA0 */
    return 0x800502A8u;
label_8049ABB0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_8049ABB4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8049ABF8;   /* 12, 2, 0x8049ABF8 */
label_8049ABB8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26136);   /* lwz r3,-26136(r13) */
label_8049ABBC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)24);   /* lwz r0,24(r3) */
label_8049ABC0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8049ABC4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8049ABF8;   /* 12, 2, 0x8049ABF8 */
label_8049ABC8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[28] = 0u;   /* li r28,0 */
label_8049ABCC:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_8049ABD0:;
    goto label_8049ABEC;   /* b 0x8049ABEC */
label_8049ABD4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)840);   /* lwz r3,840(r30) */
label_8049ABD8:;
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
label_8049ABDC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[29]);   /* lwzx r3, r3, r29 */
label_8049ABE0:;
    cpu->lr = 0x8049ABE4u;   /* continuation of the call at 8049ABE0 */
    return 0x80490EA0u;
label_8049ABEC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)836);   /* lwz r0,836(r30) */
label_8049ABF0:;
    { u32 val_a = (u32)(cpu->gpr[28]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r28, r0 */
label_8049ABF4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8049ABD4u;   /* loop yield: hand the head back */
        goto label_8049ABD4;
    }   /* 12, 0, 0x8049ABD4 */
label_8049ABF8:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_8049ABFC:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_8049AC00:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_8049AC04:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_8049AC08:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r28,16(r1) */
label_8049AC0C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8049AC10:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_8049AC14:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8049AB58(CPUState* cpu) {
    goto label_8049AB58;   /* the region is a graph: enter at the row's pc */
label_8049AB58:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)832);   /* lwz r0,832(r30) */
label_8049AB5C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 5) & 0xC0000000u;   /* rlwinm r0, r0, 5, 0, 1 */
label_8049AB60:;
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
label_8049AB64:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8049AB74;   /* 12, 2, 0x8049AB74 */
label_8049AB68:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)804);   /* lwz r3,804(r30) */
label_8049AB6C:;
    cpu->lr = 0x8049AB70u;   /* continuation of the call at 8049AB6C */
    return 0x8008CD60u;
label_8049AB74:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-23712);   /* lwz r3,-23712(r13) */
label_8049AB78:;
    cpu->gpr[29] = 1u;   /* li r29,1 */
label_8049AB7C:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8049AB80:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8049ABB0;   /* 12, 2, 0x8049ABB0 */
label_8049AB84:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)56);   /* lwz r0,56(r3) */
label_8049AB88:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000004u;   /* rlwinm r0,r0,0,29,29 */
label_8049AB8C:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(4u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0004 */
label_8049AB90:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8049ABB0;   /* 12, 2, 0x8049ABB0 */
label_8049AB94:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_8049AB98:;
    cpu->gpr[4] = cpu->gpr[30] + 808u;   /* addi r4,r30,808 */
label_8049AB9C:;
    cpu->gpr[3] = cpu->gpr[3] + 516u;   /* addi r3,r3,516 */
label_8049ABA0:;
    cpu->lr = 0x8049ABA4u;   /* continuation of the call at 8049ABA0 */
    return 0x800502A8u;
label_8049ABB0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_8049ABB4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8049ABF8;   /* 12, 2, 0x8049ABF8 */
label_8049ABB8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26136);   /* lwz r3,-26136(r13) */
label_8049ABBC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)24);   /* lwz r0,24(r3) */
label_8049ABC0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8049ABC4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8049ABF8;   /* 12, 2, 0x8049ABF8 */
label_8049ABC8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[28] = 0u;   /* li r28,0 */
label_8049ABCC:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_8049ABD0:;
    goto label_8049ABEC;   /* b 0x8049ABEC */
label_8049ABD4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)840);   /* lwz r3,840(r30) */
label_8049ABD8:;
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
label_8049ABDC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[29]);   /* lwzx r3, r3, r29 */
label_8049ABE0:;
    cpu->lr = 0x8049ABE4u;   /* continuation of the call at 8049ABE0 */
    return 0x80490EA0u;
label_8049ABEC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)836);   /* lwz r0,836(r30) */
label_8049ABF0:;
    { u32 val_a = (u32)(cpu->gpr[28]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r28, r0 */
label_8049ABF4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8049ABD4u;   /* loop yield: hand the head back */
        goto label_8049ABD4;
    }   /* 12, 0, 0x8049ABD4 */
label_8049ABF8:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_8049ABFC:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_8049AC00:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_8049AC04:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_8049AC08:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r28,16(r1) */
label_8049AC0C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8049AC10:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_8049AC14:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8049AB70(CPUState* cpu) {
    goto label_8049AB70;   /* the region is a graph: enter at the row's pc */
label_8049AB70:;
    goto label_8049ABF8;   /* b 0x8049ABF8 */
label_8049ABF8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_8049ABFC:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_8049AC00:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_8049AC04:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_8049AC08:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r28,16(r1) */
label_8049AC0C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8049AC10:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_8049AC14:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8049ABA4(CPUState* cpu) {
    goto label_8049ABA4;   /* the region is a graph: enter at the row's pc */
label_8049ABA4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8049ABA8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8049ABB0;   /* 4, 2, 0x8049ABB0 */
label_8049ABAC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_8049ABB0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[29]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r29, 0 */
label_8049ABB4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8049ABF8;   /* 12, 2, 0x8049ABF8 */
label_8049ABB8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26136);   /* lwz r3,-26136(r13) */
label_8049ABBC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)24);   /* lwz r0,24(r3) */
label_8049ABC0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8049ABC4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8049ABF8;   /* 12, 2, 0x8049ABF8 */
label_8049ABC8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[28] = 0u;   /* li r28,0 */
label_8049ABCC:;
    cpu->gpr[29] = 0u;   /* li r29,0 */
label_8049ABD0:;
    goto label_8049ABEC;   /* b 0x8049ABEC */
label_8049ABD4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)840);   /* lwz r3,840(r30) */
label_8049ABD8:;
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
label_8049ABDC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[29]);   /* lwzx r3, r3, r29 */
label_8049ABE0:;
    cpu->lr = 0x8049ABE4u;   /* continuation of the call at 8049ABE0 */
    return 0x80490EA0u;
label_8049ABEC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)836);   /* lwz r0,836(r30) */
label_8049ABF0:;
    { u32 val_a = (u32)(cpu->gpr[28]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r28, r0 */
label_8049ABF4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8049ABD4u;   /* loop yield: hand the head back */
        goto label_8049ABD4;
    }   /* 12, 0, 0x8049ABD4 */
label_8049ABF8:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_8049ABFC:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_8049AC00:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_8049AC04:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_8049AC08:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r28,16(r1) */
label_8049AC0C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8049AC10:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_8049AC14:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8049ABE4(CPUState* cpu) {
    goto label_8049ABE4;   /* the region is a graph: enter at the row's pc */
label_8049ABD4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)840);   /* lwz r3,840(r30) */
label_8049ABD8:;
    cpu->gpr[4] = cpu->gpr[31];   /* or r4, r31, r31 */
label_8049ABDC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[29]);   /* lwzx r3, r3, r29 */
label_8049ABE0:;
    cpu->lr = 0x8049ABE4u;   /* continuation of the call at 8049ABE0 */
    return 0x80490EA0u;
label_8049ABE4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[29] = cpu->gpr[29] + 4u;   /* addi r29,r29,4 */
label_8049ABE8:;
    cpu->gpr[28] = cpu->gpr[28] + 1u;   /* addi r28,r28,1 */
label_8049ABEC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[30] + (u32)(s32)836);   /* lwz r0,836(r30) */
label_8049ABF0:;
    { u32 val_a = (u32)(cpu->gpr[28]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r28, r0 */
label_8049ABF4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8049ABD4u;   /* loop yield: hand the head back */
        goto label_8049ABD4;
    }   /* 12, 0, 0x8049ABD4 */
label_8049ABF8:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_8049ABFC:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_8049AC00:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_8049AC04:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_8049AC08:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r28,16(r1) */
label_8049AC0C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8049AC10:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_8049AC14:;
    return cpu->lr;   /* blr */
}
