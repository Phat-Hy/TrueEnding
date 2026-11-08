/* Port of fn_8067E344 (0x8067E344, recomp/native/8067E344_fn_8067E344.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8067E344  tls_native_fn_8067E344  pc  none  yield:0x8067E358,yield:0x8067E370,yield:0x8067E3C0,yield:0x8067E3D8   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_8067E344(CPUState* cpu) {
    goto label_8067E344;   /* the region is a graph: enter at the row's pc */
label_8067E344:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[3] + cpu->gpr[5];   /* add r6, r3, r5 */
label_8067E348:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[5];   /* add r4, r4, r5 */
label_8067E34C:;
    cpu->gpr[3] = cpu->gpr[6] & 0x00000003u;   /* rlwinm. r3,r6,0,30,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[3]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8067E350:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E368;   /* 12, 2, 0x8067E368 */
label_8067E354:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[5] - cpu->gpr[3];   /* subf r5, r3, r5 */
label_8067E358:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[4] + (u32)(s32)-1; cpu->gpr[0] = mem_read8(cpu, ea); cpu->gpr[4] = ea; }   /* lbzu r0, -1(r4) */
label_8067E35C:;
    { u64 tls_res = (u64)cpu->gpr[3] + (u64)(u32)(s32)-1u;
      cpu->gpr[3] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r3, r3, -1 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[3]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8067E360:;
    { u32 ea = cpu->gpr[6] + (u32)(s32)-1; mem_write8(cpu, ea, (u8)cpu->gpr[0]); cpu->gpr[6] = ea; }   /* stbu r0,-1(r6) */
label_8067E364:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8067E358u;   /* loop yield: hand the head back */
        goto label_8067E358;
    }   /* 4, 2, 0x8067E358 */
label_8067E368:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = tls_rotl32(cpu->gpr[5], 27) & 0x07FFFFFFu;   /* rlwinm. r3, r5, 27, 5, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[3]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8067E36C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E3B8;   /* 12, 2, 0x8067E3B8 */
label_8067E370:;
    cpu->downcount -= 18u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-4);   /* lwz r0,-4(r4) */
label_8067E374:;
    { u64 tls_res = (u64)cpu->gpr[3] + (u64)(u32)(s32)-1u;
      cpu->gpr[3] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r3, r3, -1 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[3]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8067E378:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)-4, cpu->gpr[0]);   /* stw r0,-4(r6) */
label_8067E37C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-8);   /* lwz r0,-8(r4) */
label_8067E380:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)-8, cpu->gpr[0]);   /* stw r0,-8(r6) */
label_8067E384:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-12);   /* lwz r0,-12(r4) */
label_8067E388:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)-12, cpu->gpr[0]);   /* stw r0,-12(r6) */
label_8067E38C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-16);   /* lwz r0,-16(r4) */
label_8067E390:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)-16, cpu->gpr[0]);   /* stw r0,-16(r6) */
label_8067E394:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-20);   /* lwz r0,-20(r4) */
label_8067E398:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)-20, cpu->gpr[0]);   /* stw r0,-20(r6) */
label_8067E39C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-24);   /* lwz r0,-24(r4) */
label_8067E3A0:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)-24, cpu->gpr[0]);   /* stw r0,-24(r6) */
label_8067E3A4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)-28);   /* lwz r0,-28(r4) */
label_8067E3A8:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)-28, cpu->gpr[0]);   /* stw r0,-28(r6) */
label_8067E3AC:;
    { u32 ea = cpu->gpr[4] + (u32)(s32)-32; cpu->gpr[0] = mem_read32(cpu, ea); cpu->gpr[4] = ea; }   /* lwzu r0, -32(r4) */
label_8067E3B0:;
    { u32 ea = cpu->gpr[6] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[0]); cpu->gpr[6] = ea; }   /* stwu r0, -32(r6) */
label_8067E3B4:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8067E370u;   /* loop yield: hand the head back */
        goto label_8067E370;
    }   /* 4, 2, 0x8067E370 */
label_8067E3B8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = tls_rotl32(cpu->gpr[5], 30) & 0x00000007u;   /* rlwinm. r3, r5, 30, 29, 31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[3]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8067E3BC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8067E3D0;   /* 12, 2, 0x8067E3D0 */
label_8067E3C0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[4] + (u32)(s32)-4; cpu->gpr[0] = mem_read32(cpu, ea); cpu->gpr[4] = ea; }   /* lwzu r0, -4(r4) */
label_8067E3C4:;
    { u64 tls_res = (u64)cpu->gpr[3] + (u64)(u32)(s32)-1u;
      cpu->gpr[3] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r3, r3, -1 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[3]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8067E3C8:;
    { u32 ea = cpu->gpr[6] + (u32)(s32)-4; mem_write32(cpu, ea, cpu->gpr[0]); cpu->gpr[6] = ea; }   /* stwu r0, -4(r6) */
label_8067E3CC:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8067E3C0u;   /* loop yield: hand the head back */
        goto label_8067E3C0;
    }   /* 4, 2, 0x8067E3C0 */
label_8067E3D0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[5] & 0x00000003u;   /* rlwinm. r5,r5,0,30,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[5]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8067E3D4:;
    if ((cpu->cr & 0x20000000u) != 0u) return cpu->lr;   /* 12, 2 */
label_8067E3D8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[4] + (u32)(s32)-1; cpu->gpr[0] = mem_read8(cpu, ea); cpu->gpr[4] = ea; }   /* lbzu r0, -1(r4) */
label_8067E3DC:;
    { u64 tls_res = (u64)cpu->gpr[5] + (u64)(u32)(s32)-1u;
      cpu->gpr[5] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r5, r5, -1 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[5]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8067E3E0:;
    { u32 ea = cpu->gpr[6] + (u32)(s32)-1; mem_write8(cpu, ea, (u8)cpu->gpr[0]); cpu->gpr[6] = ea; }   /* stbu r0,-1(r6) */
label_8067E3E4:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8067E3D8u;   /* loop yield: hand the head back */
        goto label_8067E3D8;
    }   /* 4, 2, 0x8067E3D8 */
label_8067E3E8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    return cpu->lr;   /* blr */
}
