/* Port of fn_8046F5CC (0x8046F5CC, recomp/native/8046F5CC_fn_8046F5CC.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8046F5CC  tls_native_fn_8046F5CC  pc  none  yield:0x8046F610,yield:0x8046F6C0,yield:0x8046F724,yield:0x8046F7A4,yield:0x8046F808   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_8046F5CC(CPUState* cpu) {
    goto label_8046F5CC;   /* the region is a graph: enter at the row's pc */
label_8046F5CC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r5,72(r3) */
label_8046F5D0:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r5, 0 */
label_8046F5D4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8046F600;   /* 4, 2, 0x8046F600 */
label_8046F5D8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r0,72(r3) */
label_8046F5DC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_8046F5E0:;
    cpu->gpr[0] = cpu->gpr[3] + cpu->gpr[0];   /* add r0, r3, r0 */
label_8046F5E4:;
    { u64 tls_res = (u64)cpu->gpr[0] + (u64)(u32)(s32)76u;
      cpu->gpr[5] = (u32)tls_res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(tls_res >> 32) & 1u) << 29); }   /* addic. r5, r0, 76 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[5]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8046F5E8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8046F5F0;   /* 12, 2, 0x8046F5F0 */
label_8046F5EC:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[4]);   /* stw r4,0(r5) */
label_8046F5F0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r4,72(r3) */
label_8046F5F4:;
    cpu->gpr[0] = cpu->gpr[4] + 1u;   /* addi r0,r4,1 */
label_8046F5F8:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)72, cpu->gpr[0]);   /* stw r0,72(r3) */
label_8046F5FC:;
    return cpu->lr;   /* blr */
label_8046F600:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)72);   /* lwz r8,72(r4) */
label_8046F604:;
    cpu->gpr[9] = cpu->gpr[5] + 4294967295u;   /* addi r9,r5,-1 */
label_8046F608:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_8046F60C:;
    goto label_8046F658;   /* b 0x8046F658 */
label_8046F610:;
    cpu->downcount -= 10u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[7] + cpu->gpr[9];   /* add r5, r7, r9 */
label_8046F614:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[5], 1) & 0x00000001u;   /* rlwinm r0, r5, 1, 31, 31 */
label_8046F618:;
    cpu->gpr[6] = cpu->gpr[0] + cpu->gpr[5];   /* add r6, r0, r5 */
label_8046F61C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[6], 1) & 0xFFFFFFFCu;   /* rlwinm r0, r6, 1, 0, 29 */
label_8046F620:;
    cpu->gpr[5] = cpu->gpr[3] + cpu->gpr[0];   /* add r5, r3, r0 */
label_8046F624:;
    { u32 value = cpu->gpr[6];
      cpu->gpr[6] = (u32)((s32)value >> 1u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 1u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r6, r6, 1 */
label_8046F628:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)76);   /* lwz r5,76(r5) */
label_8046F62C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)72);   /* lwz r0,72(r5) */
label_8046F630:;
    { u32 val_a = (u32)(cpu->gpr[8]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r8, r0 */
label_8046F634:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8046F63C;   /* 4, 1, 0x8046F63C */
label_8046F638:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[6] + 1u;   /* addi r7,r6,1 */
label_8046F63C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[6], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r6, 2, 0, 29 */
label_8046F640:;
    cpu->gpr[5] = cpu->gpr[3] + cpu->gpr[0];   /* add r5, r3, r0 */
label_8046F644:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)76);   /* lwz r5,76(r5) */
label_8046F648:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)72);   /* lwz r0,72(r5) */
label_8046F64C:;
    { u32 val_a = (u32)(cpu->gpr[8]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r8, r0 */
label_8046F650:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_8046F658;   /* 12, 1, 0x8046F658 */
label_8046F654:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[9] = cpu->gpr[6] + 4294967295u;   /* addi r9,r6,-1 */
label_8046F658:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(cpu->gpr[9]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r7, r9 */
label_8046F65C:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8046F610u;   /* loop yield: hand the head back */
        goto label_8046F610;
    }   /* 12, 0, 0x8046F610 */
label_8046F660:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[7] = tls_rotl32(cpu->gpr[7], 2) & 0xFFFFFFFCu;   /* rlwinm r7, r7, 2, 0, 29 */
label_8046F664:;
    cpu->gpr[6] = cpu->gpr[3] + cpu->gpr[7];   /* add r6, r3, r7 */
label_8046F668:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)76);   /* lwz r5,76(r6) */
label_8046F66C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)72);   /* lwz r0,72(r5) */
label_8046F670:;
    { u32 val_a = (u32)(cpu->gpr[8]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r8, r0 */
label_8046F674:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8046F750;   /* 4, 0, 0x8046F750 */
label_8046F678:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    { u32 value = cpu->gpr[7];
      cpu->gpr[0] = (u32)((s32)value >> 2u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 2u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r7, 2 */
label_8046F67C:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r8,72(r3) */
label_8046F680:;
    { u32 a = cpu->gpr[0];
      u64 wide = (u64)a + ((cpu->xer >> 29) & 1u);
      u32 res = (u32)wide;
      cpu->gpr[6] = res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* addze r6, r0 */
label_8046F684:;
    { u32 val_a = (u32)(cpu->gpr[8]); u32 val_b = (u32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0xF0FFFFFFu) | (cr_bits << 24u); }   /* cmplw cr1, r8, r6 */
label_8046F688:;
    if ((cpu->cr & 0x04000000u) == 0u) goto label_8046F734;   /* 4, 5, 0x8046F734 */
label_8046F68C:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[8] - cpu->gpr[6];   /* subf r0, r6, r8 */
label_8046F690:;
    cpu->gpr[7] = cpu->gpr[6] + 8u;   /* addi r7,r6,8 */
label_8046F694:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0008 */
label_8046F698:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8046F70C;   /* 4, 1, 0x8046F70C */
label_8046F69C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x08000000u) != 0u) goto label_8046F70C;   /* 12, 4, 0x8046F70C */
label_8046F6A0:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[8] + 7u;   /* addi r0,r8,7 */
label_8046F6A4:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[8], 2) & 0xFFFFFFFCu;   /* rlwinm r5, r8, 2, 0, 29 */
label_8046F6A8:;
    cpu->gpr[0] = cpu->gpr[0] - cpu->gpr[7];   /* subf r0, r7, r0 */
label_8046F6AC:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 29) & 0x1FFFFFFFu;   /* rlwinm r0, r0, 29, 3, 31 */
label_8046F6B0:;
    cpu->gpr[5] = cpu->gpr[3] + cpu->gpr[5];   /* add r5, r3, r5 */
label_8046F6B4:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_8046F6B8:;
    { u32 val_a = (u32)(cpu->gpr[8]); u32 val_b = (u32)(cpu->gpr[7]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r8, r7 */
label_8046F6BC:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8046F70C;   /* 4, 1, 0x8046F70C */
label_8046F6C0:;
    cpu->downcount -= 19u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)72);   /* lwz r0,72(r5) */
label_8046F6C4:;
    cpu->gpr[8] = cpu->gpr[8] + 4294967288u;   /* addi r8,r8,-8 */
label_8046F6C8:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)76, cpu->gpr[0]);   /* stw r0,76(r5) */
label_8046F6CC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)68);   /* lwz r0,68(r5) */
label_8046F6D0:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)72, cpu->gpr[0]);   /* stw r0,72(r5) */
label_8046F6D4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)64);   /* lwz r0,64(r5) */
label_8046F6D8:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r5) */
label_8046F6DC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)60);   /* lwz r0,60(r5) */
label_8046F6E0:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)64, cpu->gpr[0]);   /* stw r0,64(r5) */
label_8046F6E4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)56);   /* lwz r0,56(r5) */
label_8046F6E8:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)60, cpu->gpr[0]);   /* stw r0,60(r5) */
label_8046F6EC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)52);   /* lwz r0,52(r5) */
label_8046F6F0:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)56, cpu->gpr[0]);   /* stw r0,56(r5) */
label_8046F6F4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)48);   /* lwz r0,48(r5) */
label_8046F6F8:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r5) */
label_8046F6FC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)44);   /* lwz r0,44(r5) */
label_8046F700:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)48, cpu->gpr[0]);   /* stw r0,48(r5) */
label_8046F704:;
    cpu->gpr[5] = cpu->gpr[5] + 4294967264u;   /* addi r5,r5,-32 */
label_8046F708:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8046F6C0u;   /* loop yield: hand the head back */
        goto label_8046F6C0;
    }   /* 16, 0, 0x8046F6C0 */
label_8046F70C:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[5] = tls_rotl32(cpu->gpr[8], 2) & 0xFFFFFFFCu;   /* rlwinm r5, r8, 2, 0, 29 */
label_8046F710:;
    cpu->gpr[0] = cpu->gpr[8] - cpu->gpr[6];   /* subf r0, r6, r8 */
label_8046F714:;
    cpu->gpr[5] = cpu->gpr[3] + cpu->gpr[5];   /* add r5, r3, r5 */
label_8046F718:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_8046F71C:;
    { u32 val_a = (u32)(cpu->gpr[8]); u32 val_b = (u32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r8, r6 */
label_8046F720:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8046F734;   /* 4, 1, 0x8046F734 */
label_8046F724:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)72);   /* lwz r0,72(r5) */
label_8046F728:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)76, cpu->gpr[0]);   /* stw r0,76(r5) */
label_8046F72C:;
    cpu->gpr[5] = cpu->gpr[5] + 4294967292u;   /* addi r5,r5,-4 */
label_8046F730:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8046F724u;   /* loop yield: hand the head back */
        goto label_8046F724;
    }   /* 16, 0, 0x8046F724 */
label_8046F734:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[6], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r6, 2, 0, 29 */
label_8046F738:;
    cpu->gpr[5] = cpu->gpr[3] + cpu->gpr[0];   /* add r5, r3, r0 */
label_8046F73C:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)76, cpu->gpr[4]);   /* stw r4,76(r5) */
label_8046F740:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r4,72(r3) */
label_8046F744:;
    cpu->gpr[0] = cpu->gpr[4] + 1u;   /* addi r0,r4,1 */
label_8046F748:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)72, cpu->gpr[0]);   /* stw r0,72(r3) */
label_8046F74C:;
    return cpu->lr;   /* blr */
label_8046F750:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->gpr[3] + 76u;   /* addi r5,r3,76 */
label_8046F754:;
    cpu->gpr[0] = cpu->gpr[6] + 80u;   /* addi r0,r6,80 */
label_8046F758:;
    cpu->gpr[0] = cpu->gpr[0] - cpu->gpr[5];   /* subf r0, r5, r0 */
label_8046F75C:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r8,72(r3) */
label_8046F760:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[0] = (u32)((s32)value >> 2u);
      cpu->xer = (cpu->xer & ~0x20000000u) | (((value & 0x80000000u) && ((value << (32u - 2u)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r0, 2 */
label_8046F764:;
    { u32 a = cpu->gpr[0];
      u64 wide = (u64)a + ((cpu->xer >> 29) & 1u);
      u32 res = (u32)wide;
      cpu->gpr[6] = res;
      cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(wide >> 32) & 1u) << 29); }   /* addze r6, r0 */
label_8046F768:;
    { u32 val_a = (u32)(cpu->gpr[8]); u32 val_b = (u32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0xF0FFFFFFu) | (cr_bits << 24u); }   /* cmplw cr1, r8, r6 */
label_8046F76C:;
    if ((cpu->cr & 0x04000000u) == 0u) goto label_8046F818;   /* 4, 5, 0x8046F818 */
label_8046F770:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[8] - cpu->gpr[6];   /* subf r0, r6, r8 */
label_8046F774:;
    cpu->gpr[7] = cpu->gpr[6] + 8u;   /* addi r7,r6,8 */
label_8046F778:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0008 */
label_8046F77C:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8046F7F0;   /* 4, 1, 0x8046F7F0 */
label_8046F780:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    if ((cpu->cr & 0x08000000u) != 0u) goto label_8046F7F0;   /* 12, 4, 0x8046F7F0 */
label_8046F784:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = cpu->gpr[8] + 7u;   /* addi r0,r8,7 */
label_8046F788:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[8], 2) & 0xFFFFFFFCu;   /* rlwinm r5, r8, 2, 0, 29 */
label_8046F78C:;
    cpu->gpr[0] = cpu->gpr[0] - cpu->gpr[7];   /* subf r0, r7, r0 */
label_8046F790:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 29) & 0x1FFFFFFFu;   /* rlwinm r0, r0, 29, 3, 31 */
label_8046F794:;
    cpu->gpr[5] = cpu->gpr[3] + cpu->gpr[5];   /* add r5, r3, r5 */
label_8046F798:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_8046F79C:;
    { u32 val_a = (u32)(cpu->gpr[8]); u32 val_b = (u32)(cpu->gpr[7]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r8, r7 */
label_8046F7A0:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8046F7F0;   /* 4, 1, 0x8046F7F0 */
label_8046F7A4:;
    cpu->downcount -= 19u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)72);   /* lwz r0,72(r5) */
label_8046F7A8:;
    cpu->gpr[8] = cpu->gpr[8] + 4294967288u;   /* addi r8,r8,-8 */
label_8046F7AC:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)76, cpu->gpr[0]);   /* stw r0,76(r5) */
label_8046F7B0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)68);   /* lwz r0,68(r5) */
label_8046F7B4:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)72, cpu->gpr[0]);   /* stw r0,72(r5) */
label_8046F7B8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)64);   /* lwz r0,64(r5) */
label_8046F7BC:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r5) */
label_8046F7C0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)60);   /* lwz r0,60(r5) */
label_8046F7C4:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)64, cpu->gpr[0]);   /* stw r0,64(r5) */
label_8046F7C8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)56);   /* lwz r0,56(r5) */
label_8046F7CC:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)60, cpu->gpr[0]);   /* stw r0,60(r5) */
label_8046F7D0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)52);   /* lwz r0,52(r5) */
label_8046F7D4:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)56, cpu->gpr[0]);   /* stw r0,56(r5) */
label_8046F7D8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)48);   /* lwz r0,48(r5) */
label_8046F7DC:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r5) */
label_8046F7E0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)44);   /* lwz r0,44(r5) */
label_8046F7E4:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)48, cpu->gpr[0]);   /* stw r0,48(r5) */
label_8046F7E8:;
    cpu->gpr[5] = cpu->gpr[5] + 4294967264u;   /* addi r5,r5,-32 */
label_8046F7EC:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8046F7A4u;   /* loop yield: hand the head back */
        goto label_8046F7A4;
    }   /* 16, 0, 0x8046F7A4 */
label_8046F7F0:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[5] = tls_rotl32(cpu->gpr[8], 2) & 0xFFFFFFFCu;   /* rlwinm r5, r8, 2, 0, 29 */
label_8046F7F4:;
    cpu->gpr[0] = cpu->gpr[8] - cpu->gpr[6];   /* subf r0, r6, r8 */
label_8046F7F8:;
    cpu->gpr[5] = cpu->gpr[3] + cpu->gpr[5];   /* add r5, r3, r5 */
label_8046F7FC:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_8046F800:;
    { u32 val_a = (u32)(cpu->gpr[8]); u32 val_b = (u32)(cpu->gpr[6]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r8, r6 */
label_8046F804:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_8046F818;   /* 4, 1, 0x8046F818 */
label_8046F808:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)72);   /* lwz r0,72(r5) */
label_8046F80C:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)76, cpu->gpr[0]);   /* stw r0,76(r5) */
label_8046F810:;
    cpu->gpr[5] = cpu->gpr[5] + 4294967292u;   /* addi r5,r5,-4 */
label_8046F814:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8046F808u;   /* loop yield: hand the head back */
        goto label_8046F808;
    }   /* 16, 0, 0x8046F808 */
label_8046F818:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[6], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r6, 2, 0, 29 */
label_8046F81C:;
    cpu->gpr[5] = cpu->gpr[3] + cpu->gpr[0];   /* add r5, r3, r0 */
label_8046F820:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)76, cpu->gpr[4]);   /* stw r4,76(r5) */
label_8046F824:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)72);   /* lwz r4,72(r3) */
label_8046F828:;
    cpu->gpr[0] = cpu->gpr[4] + 1u;   /* addi r0,r4,1 */
label_8046F82C:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)72, cpu->gpr[0]);   /* stw r0,72(r3) */
label_8046F830:;
    return cpu->lr;   /* blr */
}
