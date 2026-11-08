/* Port of strcmp (0x80682428, recomp/native/80682428_strcmp.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80682428  tls_native_fn_80682428  pc  none  yield:0x80682478,yield:0x806824D4,yield:0x8068251C   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_80682428(CPUState* cpu) {
    goto label_80682428;   /* the region is a graph: enter at the row's pc */
label_80682428:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lbz r5,0(r3) */
label_8068242C:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lbz r0,0(r4) */
label_80682430:;
    cpu->gpr[0] = cpu->gpr[5] - cpu->gpr[0];   /* subf. r0, r0, r5 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80682434:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80682440;   /* 12, 2, 0x80682440 */
label_80682438:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[0];   /* or r3, r0, r0 */
label_8068243C:;
    return cpu->lr;   /* blr */
label_80682440:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[4] & 0x00000003u;   /* rlwinm r0,r4,0,30,31 */
label_80682444:;
    cpu->gpr[6] = cpu->gpr[3] & 0x00000003u;   /* rlwinm r6,r3,0,30,31 */
label_80682448:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r6 */
label_8068244C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8068250C;   /* 4, 2, 0x8068250C */
label_80682450:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[6]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r6, 0 */
label_80682454:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806824AC;   /* 12, 2, 0x806824AC */
label_80682458:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_8068245C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80682468;   /* 4, 2, 0x80682468 */
label_80682460:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80682464:;
    return cpu->lr;   /* blr */
label_80682468:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    { u64 res = (u64)(u32)3u + (u64)(~cpu->gpr[6]) + 1u;
      cpu->gpr[0] = (u32)res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29); }   /* subfic r0, r6, 3 */
label_8068246C:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_80682470:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80682474:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806824A4;   /* 12, 2, 0x806824A4 */
label_80682478:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[3] + (u32)(s32)1; cpu->gpr[5] = mem_read8(cpu, ea); cpu->gpr[3] = ea; }   /* lbzu r5, 1(r3) */
label_8068247C:;
    { u32 ea = cpu->gpr[4] + (u32)(s32)1; cpu->gpr[0] = mem_read8(cpu, ea); cpu->gpr[4] = ea; }   /* lbzu r0, 1(r4) */
label_80682480:;
    cpu->gpr[0] = cpu->gpr[5] - cpu->gpr[0];   /* subf. r0, r0, r5 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80682484:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80682490;   /* 12, 2, 0x80682490 */
label_80682488:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[0];   /* or r3, r0, r0 */
label_8068248C:;
    return cpu->lr;   /* blr */
label_80682490:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_80682494:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806824A0;   /* 4, 2, 0x806824A0 */
label_80682498:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_8068249C:;
    return cpu->lr;   /* blr */
label_806824A0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80682478u;   /* loop yield: hand the head back */
        goto label_80682478;
    }   /* 16, 0, 0x80682478 */
label_806824A4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[3] + 1u;   /* addi r3,r3,1 */
label_806824A8:;
    cpu->gpr[4] = cpu->gpr[4] + 1u;   /* addi r4,r4,1 */
label_806824AC:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lwz r7,0(r3) */
label_806824B0:;
    cpu->gpr[5] = 0x80810000u;   /* lis r5,-32639 */
label_806824B4:;
    cpu->gpr[6] = cpu->gpr[5] + 4294934656u;   /* addi r6,r5,-32640 */
label_806824B8:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r8,0(r4) */
label_806824BC:;
    cpu->gpr[5] = cpu->gpr[7] + 0xFEFF0000u;   /* addis r5,r7,-257 */
label_806824C0:;
    cpu->gpr[5] = cpu->gpr[5] + 4294967039u;   /* addi r5,r5,-257 */
label_806824C4:;
    cpu->gpr[5] = cpu->gpr[5] & ~cpu->gpr[7];   /* andc r5, r5, r7 */
label_806824C8:;
    cpu->gpr[0] = cpu->gpr[5] & cpu->gpr[6];   /* and. r0, r5, r6 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806824CC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806824F4;   /* 4, 2, 0x806824F4 */
label_806824D0:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_806824EC;   /* b 0x806824EC */
label_806824D4:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[3] + (u32)(s32)4; cpu->gpr[7] = mem_read32(cpu, ea); cpu->gpr[3] = ea; }   /* lwzu r7, 4(r3) */
label_806824D8:;
    { u32 ea = cpu->gpr[4] + (u32)(s32)4; cpu->gpr[8] = mem_read32(cpu, ea); cpu->gpr[4] = ea; }   /* lwzu r8, 4(r4) */
label_806824DC:;
    cpu->gpr[5] = cpu->gpr[7] + 0xFEFF0000u;   /* addis r5,r7,-257 */
label_806824E0:;
    cpu->gpr[0] = cpu->gpr[5] + 4294967039u;   /* addi r0,r5,-257 */
label_806824E4:;
    cpu->gpr[0] = cpu->gpr[0] & cpu->gpr[6];   /* and. r0, r0, r6 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_806824E8:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_806824F4;   /* 4, 2, 0x806824F4 */
label_806824EC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { u32 val_a = (u32)(cpu->gpr[7]); u32 val_b = (u32)(cpu->gpr[8]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r7, r8 */
label_806824F0:;
    if ((cpu->cr & 0x20000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x806824D4u;   /* loop yield: hand the head back */
        goto label_806824D4;
    }   /* 12, 2, 0x806824D4 */
label_806824F4:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)0);   /* lbz r5,0(r3) */
label_806824F8:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lbz r0,0(r4) */
label_806824FC:;
    cpu->gpr[0] = cpu->gpr[5] - cpu->gpr[0];   /* subf. r0, r0, r5 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80682500:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8068250C;   /* 12, 2, 0x8068250C */
label_80682504:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[0];   /* or r3, r0, r0 */
label_80682508:;
    return cpu->lr;   /* blr */
label_8068250C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_80682510:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8068251C;   /* 4, 2, 0x8068251C */
label_80682514:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80682518:;
    return cpu->lr;   /* blr */
label_8068251C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[3] + (u32)(s32)1; cpu->gpr[5] = mem_read8(cpu, ea); cpu->gpr[3] = ea; }   /* lbzu r5, 1(r3) */
label_80682520:;
    { u32 ea = cpu->gpr[4] + (u32)(s32)1; cpu->gpr[0] = mem_read8(cpu, ea); cpu->gpr[4] = ea; }   /* lbzu r0, 1(r4) */
label_80682524:;
    cpu->gpr[0] = cpu->gpr[5] - cpu->gpr[0];   /* subf. r0, r0, r5 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_80682528:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80682534;   /* 12, 2, 0x80682534 */
label_8068252C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[0];   /* or r3, r0, r0 */
label_80682530:;
    return cpu->lr;   /* blr */
label_80682534:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_80682538:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8068251Cu;   /* loop yield: hand the head back */
        goto label_8068251C;
    }   /* 4, 2, 0x8068251C */
label_8068253C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_80682540:;
    return cpu->lr;   /* blr */
}
