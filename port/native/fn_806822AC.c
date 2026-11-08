/* Port of strcpy (0x806822AC, recomp/native/806822AC_strcpy.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x806822AC  tls_native_fn_806822AC  pc  none  yield:0x806822E8,yield:0x80682328,yield:0x80682358   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_806822AC(CPUState* cpu) {
    goto label_806822AC;   /* the region is a graph: enter at the row's pc */
label_806822AC:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[3] & 0x00000003u;   /* rlwinm r0,r3,0,30,31 */
label_806822B0:;
    cpu->gpr[5] = cpu->gpr[4] & 0x00000003u;   /* rlwinm r5,r4,0,30,31 */
label_806822B4:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[5]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r5 */
label_806822B8:;
    cpu->gpr[7] = cpu->gpr[3];   /* or r7, r3, r3 */
label_806822BC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80682348;   /* 4, 2, 0x80682348 */
label_806822C0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_806822C4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80682304;   /* 12, 2, 0x80682304 */
label_806822C8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lbz r0,0(r4) */
label_806822CC:;
    mem_write8(cpu, cpu->gpr[3] + (u32)(s32)0, (u8)cpu->gpr[0]);   /* stb r0,0(r3) */
label_806822D0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_806822D4:;
    if ((cpu->cr & 0x20000000u) != 0u) return cpu->lr;   /* 12, 2 */
label_806822D8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)3u + (u64)(~cpu->gpr[5]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r5, 3 */
label_806822DC:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_806822E0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_806822E4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806822FC;   /* 12, 2, 0x806822FC */
label_806822E8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[4] + (u32)(s32)1; cpu->gpr[0] = mem_read8(cpu, ea); cpu->gpr[4] = ea; }   /* lbzu r0, 1(r4) */
label_806822EC:;
    { u32 ea = cpu->gpr[7] + (u32)(s32)1; mem_write8(cpu, ea, (u8)cpu->gpr[0]); cpu->gpr[7] = ea; }   /* stbu r0,1(r7) */
label_806822F0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_806822F4:;
    if ((cpu->cr & 0x20000000u) != 0u) return cpu->lr;   /* 12, 2 */
label_806822F8:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x806822E8u;   /* loop yield: hand the head back */
        goto label_806822E8;
    }   /* 16, 0, 0x806822E8 */
label_806822FC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[7] + 1u;   /* addi r7,r7,1 */
label_80682300:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_80682304:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r8,0(r4) */
label_80682308:;
    cpu->gpr[5] = 0x80810000u;   /* lis r5,-32639 */
label_8068230C:;
    cpu->gpr[5] = cpu->gpr[5] + 4294934656u;   /* addi r5,r5,-32640 */
label_80682310:;
    cpu->gpr[6] = cpu->gpr[8] + 0xFEFF0000u;   /* addis r6,r8,-257 */
label_80682314:;
    cpu->gpr[6] = cpu->gpr[6] + 4294967039u;   /* addi r6,r6,-257 */
label_80682318:;
    cpu->gpr[6] = cpu->gpr[6] & ~cpu->gpr[8];   /* andc r6, r6, r8 */
label_8068231C:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[5];   /* and. r0, r6, r5 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80682320:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80682348;   /* 4, 2, 0x80682348 */
label_80682324:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[7] + 4294967292u;   /* addi r7,r7,-4 */
label_80682328:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[7] + (u32)(s32)4; mem_write32(cpu, ea, cpu->gpr[8]); cpu->gpr[7] = ea; }   /* stwu r8, 4(r7) */
label_8068232C:;
    { u32 ea = cpu->gpr[4] + (u32)(s32)4; cpu->gpr[8] = mem_read32(cpu, ea); cpu->gpr[4] = ea; }   /* lwzu r8, 4(r4) */
label_80682330:;
    cpu->gpr[6] = cpu->gpr[8] + 0xFEFF0000u;   /* addis r6,r8,-257 */
label_80682334:;
    cpu->gpr[6] = cpu->gpr[6] + 4294967039u;   /* addi r6,r6,-257 */
label_80682338:;
    cpu->gpr[6] = cpu->gpr[6] & ~cpu->gpr[8];   /* andc r6, r6, r8 */
label_8068233C:;
    cpu->gpr[0] = cpu->gpr[6] & cpu->gpr[5];   /* and. r0, r6, r5 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80682340:;
    if ((cpu->cr & 0x20000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80682328u;   /* loop yield: hand the head back */
        goto label_80682328;
    }   /* 12, 2, 0x80682328 */
label_80682344:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[7] + 4u;   /* addi r7,r7,4 */
label_80682348:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lbz r0,0(r4) */
label_8068234C:;
    mem_write8(cpu, cpu->gpr[7] + (u32)(s32)0, (u8)cpu->gpr[0]);   /* stb r0,0(r7) */
label_80682350:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80682354:;
    if ((cpu->cr & 0x20000000u) != 0u) return cpu->lr;   /* 12, 2 */
label_80682358:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[4] + (u32)(s32)1; cpu->gpr[0] = mem_read8(cpu, ea); cpu->gpr[4] = ea; }   /* lbzu r0, 1(r4) */
label_8068235C:;
    { u32 ea = cpu->gpr[7] + (u32)(s32)1; mem_write8(cpu, ea, (u8)cpu->gpr[0]); cpu->gpr[7] = ea; }   /* stbu r0,1(r7) */
label_80682360:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80682364:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80682358u;   /* loop yield: hand the head back */
        goto label_80682358;
    }   /* 4, 2, 0x80682358 */
label_80682368:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    return cpu->lr;   /* blr */
}
