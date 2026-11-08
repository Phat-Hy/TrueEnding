/* Port of GXSetTevDirect (0x80617340, recomp/native/80617340_GXSetTevDirect.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80617340  tls_native_fn_80617340  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80617340(CPUState* cpu) {
    goto label_80617340;   /* the region is a graph: enter at the row's pc */
label_80617340:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80617344:;
    cpu->gpr[5] = 0x807B0000u;   /* lis r5,-32645 */
label_80617348:;
    cpu->gpr[5] = cpu->gpr[5] + 3520u;   /* addi r5,r5,3520 */
label_8061734C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80617368;   /* 4, 2, 0x80617368 */
label_80617350:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[4], 2) & 0xFFFFFFFCu;   /* rlwinm r6, r4, 2, 0, 29 */
label_80617354:;
    cpu->gpr[4] = cpu->gpr[5] + 0u;   /* addi r4,r5,0 */
label_80617358:;
    cpu->gpr[0] = cpu->gpr[5] + 40u;   /* addi r0,r5,40 */
label_8061735C:;
    cpu->gpr[8] = cpu->gpr[4] + cpu->gpr[6];   /* add r8, r4, r6 */
label_80617360:;
    cpu->gpr[9] = cpu->gpr[0] + cpu->gpr[6];   /* add r9, r0, r6 */
label_80617364:;
    goto label_8061737C;   /* b 0x8061737C */
label_80617368:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[4], 2) & 0xFFFFFFFCu;   /* rlwinm r6, r4, 2, 0, 29 */
label_8061736C:;
    cpu->gpr[4] = cpu->gpr[5] + 20u;   /* addi r4,r5,20 */
label_80617370:;
    cpu->gpr[0] = cpu->gpr[5] + 60u;   /* addi r0,r5,60 */
label_80617374:;
    cpu->gpr[8] = cpu->gpr[4] + cpu->gpr[6];   /* add r8, r4, r6 */
label_80617378:;
    cpu->gpr[9] = cpu->gpr[0] + cpu->gpr[6];   /* add r9, r0, r6 */
label_8061737C:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r7,376(r2) */
label_80617380:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r3, 2, 0, 29 */
label_80617384:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)0);   /* lwz r3,0(r8) */
label_80617388:;
    cpu->gpr[4] = 0xCC010000u;   /* lis r4,-13311 */
label_8061738C:;
    cpu->gpr[6] = cpu->gpr[7] + cpu->gpr[0];   /* add r6, r7, r0 */
label_80617390:;
    cpu->gpr[5] = 97u;   /* li r5,97 */
label_80617394:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)384);   /* lwz r8,384(r6) */
label_80617398:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_8061739C:;
    mem_write8(cpu, cpu->gpr[4] + (u32)(s32)-32768, (u8)cpu->gpr[5]);   /* stb r5,-32768(r4) */
label_806173A0:;
    cpu->gpr[8] = cpu->gpr[8] & 0xFF000000u;   /* rlwinm r8,r8,0,0,7 */
label_806173A4:;
    { u32 rot = tls_rotl32(cpu->gpr[3], 0u);
      cpu->gpr[8] = (cpu->gpr[8] & 0xFF000000u) | (rot & 0x00FFFFFFu); }   /* rlwimi r8, r3, 0, 8, 31 */
label_806173A8:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)-32768, cpu->gpr[8]);   /* stw r8,-32768(r4) */
label_806173AC:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)384, cpu->gpr[8]);   /* stw r8,384(r6) */
label_806173B0:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)448);   /* lwz r8,448(r6) */
label_806173B4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[9] + (u32)(s32)0);   /* lwz r3,0(r9) */
label_806173B8:;
    cpu->gpr[8] = cpu->gpr[8] & 0xFF00000Fu;   /* rlwinm r8,r8,0,28,7 */
label_806173BC:;
    mem_write8(cpu, cpu->gpr[4] + (u32)(s32)-32768, (u8)cpu->gpr[5]);   /* stb r5,-32768(r4) */
label_806173C0:;
    { u32 rot = tls_rotl32(cpu->gpr[3], 0u);
      cpu->gpr[8] = (cpu->gpr[8] & 0xFF00000Fu) | (rot & 0x00FFFFF0u); }   /* rlwimi r8, r3, 0, 8, 27 */
label_806173C4:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)-32768, cpu->gpr[8]);   /* stw r8,-32768(r4) */
label_806173C8:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)448, cpu->gpr[8]);   /* stw r8,448(r6) */
label_806173CC:;
    mem_write16(cpu, cpu->gpr[7] + (u32)(s32)2, (u16)cpu->gpr[0]);   /* sth r0,2(r7) */
label_806173D0:;
    return cpu->lr;   /* blr */
}
