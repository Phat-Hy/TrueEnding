/* Port of __GXSetVtxDescs (0x80613300, recomp/native/80613300___GXSetVtxDescs.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80613300  tls_native_fn_80613300  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80613300(CPUState* cpu) {
    goto label_80613300;   /* the region is a graph: enter at the row's pc */
label_80613300:;
    cpu->gpr[5] = 0xCC010000u;   /* lis r5,-13311 */
label_80613304:;
    cpu->gpr[6] = 8u;   /* li r6,8 */
label_80613308:;
    mem_write8(cpu, cpu->gpr[5] + (u32)(s32)-32768, (u8)cpu->gpr[6]);   /* stb r6,-32768(r5) */
label_8061330C:;
    cpu->gpr[4] = 80u;   /* li r4,80 */
label_80613310:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r3,376(r2) */
label_80613314:;
    cpu->gpr[0] = 96u;   /* li r0,96 */
label_80613318:;
    mem_write8(cpu, cpu->gpr[5] + (u32)(s32)-32768, (u8)cpu->gpr[4]);   /* stb r4,-32768(r5) */
label_8061331C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)20);   /* lwz r4,20(r3) */
label_80613320:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)-32768, cpu->gpr[4]);   /* stw r4,-32768(r5) */
label_80613324:;
    mem_write8(cpu, cpu->gpr[5] + (u32)(s32)-32768, (u8)cpu->gpr[6]);   /* stb r6,-32768(r5) */
label_80613328:;
    mem_write8(cpu, cpu->gpr[5] + (u32)(s32)-32768, (u8)cpu->gpr[0]);   /* stb r0,-32768(r5) */
label_8061332C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)24);   /* lwz r0,24(r3) */
label_80613330:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r5) */
label_80613334:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)1317);   /* lbz r0,1317(r3) */
label_80613338:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8061333C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80613348;   /* 12, 2, 0x80613348 */
label_80613340:;
    cpu->gpr[8] = 2u;   /* li r8,2 */
label_80613344:;
    goto label_80613358;   /* b 0x80613358 */
label_80613348:;
    cpu->gpr[4] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)1316);   /* lbz r4,1316(r3) */
label_8061334C:;
    cpu->gpr[0] = 0u - cpu->gpr[4];   /* neg r0, r4 */
label_80613350:;
    cpu->gpr[0] = cpu->gpr[0] | cpu->gpr[4];   /* or r0, r0, r4 */
label_80613354:;
    cpu->gpr[8] = tls_rotl32(cpu->gpr[0], 1) & 0x00000001u;   /* rlwinm r8, r0, 1, 31, 31 */
label_80613358:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)20);   /* lwz r0,20(r3) */
label_8061335C:;
    cpu->gpr[6] = 0xCC010000u;   /* lis r6,-13311 */
label_80613360:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)24);   /* lwz r5,24(r3) */
label_80613364:;
    cpu->gpr[4] = 16u;   /* li r4,16 */
label_80613368:;
    cpu->gpr[7] = tls_rotl32(cpu->gpr[0], 19) & 0x0000000Fu;   /* rlwinm r7, r0, 19, 28, 31 */
label_8061336C:;
    cpu->gpr[0] = 4104u;   /* li r0,4104 */
label_80613370:;
    cpu->gpr[7] = cpu->gpr[7] ? (u32)__builtin_clz(cpu->gpr[7]) : 32u;   /* cntlzw r7, r7 */
label_80613374:;
    cpu->gpr[5] = cpu->gpr[5] & 0x0000FFFFu;   /* rlwinm r5,r5,0,16,31 */
label_80613378:;
    mem_write8(cpu, cpu->gpr[6] + (u32)(s32)-32768, (u8)cpu->gpr[4]);   /* stb r4,-32768(r6) */
label_8061337C:;
    { u64 res = (u64)(u32)33u + (u64)(~cpu->gpr[7]) + 1u;
      cpu->gpr[7] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r7, r7, 33 */
label_80613380:;
    cpu->gpr[5] = cpu->gpr[5] ? (u32)__builtin_clz(cpu->gpr[5]) : 32u;   /* cntlzw r5, r5 */
label_80613384:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[8], 2) & 0xFFFFFFFCu;   /* rlwinm r4, r8, 2, 0, 29 */
label_80613388:;
    { u64 res = (u64)(u32)33u + (u64)(~cpu->gpr[5]) + 1u;
      cpu->gpr[5] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r5, r5, 33 */
label_8061338C:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)-32768, cpu->gpr[0]);   /* stw r0,-32768(r6) */
label_80613390:;
    cpu->gpr[7] = tls_rotl32(cpu->gpr[7], 31) & 0x7FFFFFFFu;   /* rlwinm r7, r7, 31, 1, 31 */
label_80613394:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_80613398:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[5], 3) & 0xFFFFFFF0u;   /* rlwinm r5, r5, 3, 0, 27 */
label_8061339C:;
    cpu->gpr[5] = cpu->gpr[5] | cpu->gpr[7];   /* or r5, r5, r7 */
label_806133A0:;
    cpu->gpr[4] = cpu->gpr[5] | cpu->gpr[4];   /* or r4, r5, r4 */
label_806133A4:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)-32768, cpu->gpr[4]);   /* stw r4,-32768(r6) */
label_806133A8:;
    mem_write16(cpu, cpu->gpr[3] + (u32)(s32)2, (u16)cpu->gpr[0]);   /* sth r0,2(r3) */
label_806133AC:;
    return cpu->lr;   /* blr */
}
