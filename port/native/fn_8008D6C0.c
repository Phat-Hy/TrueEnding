/* Port of fn_8008D6C0 (0x8008D6C0, game_minimap.c) - 3 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8008D6C0  tls_native_fn_8008D6C0  pc  none   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x8008D720  tls_native_fn_8008D720  pc  none  ret:36,yield:0x8008D738   # piece 1 (returns the caller's lr from r1+36 - 4 columns?)
// PORT-ROW: 0x8008D754  tls_native_fn_8008D754  pc  none  ret:36,yield:0x8008D738   # piece 2 (returns the caller's lr from r1+36 - 4 columns?)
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

u32 tls_native_fn_8008D6C0(CPUState* cpu) {
    goto label_8008D6C0;   /* the region is a graph: enter at the row's pc */
label_8008D6C0:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
label_8008D6C4:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8008D6C8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
label_8008D6CC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[31]);   /* stw r31,28(r1) */
label_8008D6D0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[30]);   /* stw r30,24(r1) */
label_8008D6D4:;
    cpu->gpr[30] = cpu->gpr[4];   /* or r30, r4, r4 */
label_8008D6D8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[29]);   /* stw r29,20(r1) */
label_8008D6DC:;
    cpu->gpr[29] = cpu->gpr[3];   /* or r29, r3, r3 */
label_8008D6E0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)524);   /* lwz r0,524(r3) */
label_8008D6E4:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[0] = (u32)((s32)value >> 24u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 24)) != 0)) ? 0x20000000u : 0u); }   /* srawi r0, r0, 24 */
label_8008D6E8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(8u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 8 */
label_8008D6EC:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8008D768;   /* 4, 2, 0x8008D768 */
label_8008D6F0:;
    cpu->lr = 0x8008D6F4u;   /* the chunk's bl */
    goto label_8008D78C;   /* INLINED: the callee cannot return, so its code is in this region */
label_8008D768:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_8008D76C:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_8008D770:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_8008D774:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_8008D778:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8008D77C:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_8008D780:;
    return cpu->lr;   /* blr */
label_8008D78C:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-880; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -880(r1) */
label_8008D790:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_8008D794:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)884, cpu->gpr[0]);   /* stw r0,884(r1) */
label_8008D798:;
    cpu->gpr[5] = cpu->gpr[1] + 480u;   /* addi r5,r1,480 */
label_8008D79C:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)864, cpu->fpr[31]);   /* stfd f31,864(r1) */
label_8008D7A0:;
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)872, false, 0u, false, 0x8008D7A0u);   /* psq_st f31, 872(r1), 0, 0 */
label_8008D7A4:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)848, cpu->fpr[30]);   /* stfd f30,848(r1) */
label_8008D7A8:;
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)856, false, 0u, false, 0x8008D7A8u);   /* psq_st f30, 856(r1), 0, 0 */
label_8008D7AC:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)832, cpu->fpr[29]);   /* stfd f29,832(r1) */
label_8008D7B0:;
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)840, false, 0u, false, 0x8008D7B0u);   /* psq_st f29, 840(r1), 0, 0 */
label_8008D7B4:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)816, cpu->fpr[28]);   /* stfd f28,816(r1) */
label_8008D7B8:;
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)824, false, 0u, false, 0x8008D7B8u);   /* psq_st f28, 824(r1), 0, 0 */
label_8008D7BC:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)800, cpu->fpr[27]);   /* stfd f27,800(r1) */
label_8008D7C0:;
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)808, false, 0u, false, 0x8008D7C0u);   /* psq_st f27, 808(r1), 0, 0 */
label_8008D7C4:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)784, cpu->fpr[26]);   /* stfd f26,784(r1) */
label_8008D7C8:;
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)792, false, 0u, false, 0x8008D7C8u);   /* psq_st f26, 792(r1), 0, 0 */
label_8008D7CC:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)768, cpu->fpr[25]);   /* stfd f25,768(r1) */
label_8008D7D0:;
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)776, false, 0u, false, 0x8008D7D0u);   /* psq_st f25, 776(r1), 0, 0 */
label_8008D7D4:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)752, cpu->fpr[24]);   /* stfd f24,752(r1) */
label_8008D7D8:;
    ppc_psq_store_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)760, false, 0u, false, 0x8008D7D8u);   /* psq_st f24, 760(r1), 0, 0 */
label_8008D7DC:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)736, cpu->fpr[23]);   /* stfd f23,736(r1) */
label_8008D7E0:;
    ppc_psq_store_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)744, false, 0u, false, 0x8008D7E0u);   /* psq_st f23, 744(r1), 0, 0 */
label_8008D7E4:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)720, cpu->fpr[22]);   /* stfd f22,720(r1) */
label_8008D7E8:;
    ppc_psq_store_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)728, false, 0u, false, 0x8008D7E8u);   /* psq_st f22, 728(r1), 0, 0 */
label_8008D7EC:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)704, cpu->fpr[21]);   /* stfd f21,704(r1) */
label_8008D7F0:;
    ppc_psq_store_inline(cpu, 21u, cpu->gpr[1] + (u32)(s32)712, false, 0u, false, 0x8008D7F0u);   /* psq_st f21, 712(r1), 0, 0 */
label_8008D7F4:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)688, cpu->fpr[20]);   /* stfd f20,688(r1) */
label_8008D7F8:;
    ppc_psq_store_inline(cpu, 20u, cpu->gpr[1] + (u32)(s32)696, false, 0u, false, 0x8008D7F8u);   /* psq_st f20, 696(r1), 0, 0 */
label_8008D7FC:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)672, cpu->fpr[19]);   /* stfd f19,672(r1) */
label_8008D800:;
    ppc_psq_store_inline(cpu, 19u, cpu->gpr[1] + (u32)(s32)680, false, 0u, false, 0x8008D800u);   /* psq_st f19, 680(r1), 0, 0 */
label_8008D804:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)656, cpu->fpr[18]);   /* stfd f18,656(r1) */
label_8008D808:;
    ppc_psq_store_inline(cpu, 18u, cpu->gpr[1] + (u32)(s32)664, false, 0u, false, 0x8008D808u);   /* psq_st f18, 664(r1), 0, 0 */
label_8008D80C:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)640, cpu->fpr[17]);   /* stfd f17,640(r1) */
label_8008D810:;
    ppc_psq_store_inline(cpu, 17u, cpu->gpr[1] + (u32)(s32)648, false, 0u, false, 0x8008D810u);   /* psq_st f17, 648(r1), 0, 0 */
label_8008D814:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)636, cpu->gpr[31]);   /* stw r31,636(r1) */
label_8008D818:;
    cpu->gpr[31] = cpu->gpr[4];   /* or r31, r4, r4 */
label_8008D81C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)632, cpu->gpr[30]);   /* stw r30,632(r1) */
label_8008D820:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_8008D824:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)628, cpu->gpr[29]);   /* stw r29,628(r1) */
label_8008D828:;
    cpu->gpr[29] = cpu->gpr[1] + 224u;   /* addi r29,r1,224 */
label_8008D82C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)624, cpu->gpr[28]);   /* stw r28,624(r1) */
label_8008D830:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[3] + (u32)(s32)8, false, 0u, false, 0x8008D830u);   /* psq_l f1, 8(r3), 0, 0 */
label_8008D834:;
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[3] + (u32)(s32)16, false, 0u, false, 0x8008D834u);   /* psq_l f2, 16(r3), 0, 0 */
label_8008D838:;
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[3] + (u32)(s32)24, false, 0u, false, 0x8008D838u);   /* psq_l f3, 24(r3), 0, 0 */
label_8008D83C:;
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[3] + (u32)(s32)32, false, 0u, false, 0x8008D83Cu);   /* psq_l f4, 32(r3), 0, 0 */
label_8008D840:;
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[3] + (u32)(s32)40, false, 0u, false, 0x8008D840u);   /* psq_l f5, 40(r3), 0, 0 */
label_8008D844:;
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[3] + (u32)(s32)48, false, 0u, false, 0x8008D844u);   /* psq_l f6, 48(r3), 0, 0 */
label_8008D848:;
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[5] + (u32)(s32)40, false, 0u, false, 0x8008D848u);   /* psq_st f6, 40(r5), 0, 0 */
label_8008D84C:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x8008D84Cu);   /* psq_st f1, 0(r5), 0, 0 */
label_8008D850:;
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[5] + (u32)(s32)8, false, 0u, false, 0x8008D850u);   /* psq_st f2, 8(r5), 0, 0 */
label_8008D854:;
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[5] + (u32)(s32)16, false, 0u, false, 0x8008D854u);   /* psq_st f3, 16(r5), 0, 0 */
label_8008D858:;
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[5] + (u32)(s32)24, false, 0u, false, 0x8008D858u);   /* psq_st f4, 24(r5), 0, 0 */
label_8008D85C:;
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[5] + (u32)(s32)32, false, 0u, false, 0x8008D85Cu);   /* psq_st f5, 32(r5), 0, 0 */
label_8008D860:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)176);   /* lwz r8,176(r3) */
label_8008D864:;
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r8, 0 */
label_8008D868:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8008DA24;   /* 12, 0, 0x8008DA24 */
label_8008D86C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)180);   /* lwz r0,180(r3) */
label_8008D870:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8008D874:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_8008D9E8;   /* 12, 0, 0x8008D9E8 */
label_8008D878:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 48);   /* mulli r0, r0, 48 */
label_8008D87C:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)60);   /* lwz r7,60(r3) */
label_8008D880:;
    cpu->fpr[20] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31128);   /* lfs f20,-31128(r2) */
    cpu->ps1[20] = cpu->fpr[20];   /* lfs writes the paired-single half too */
label_8008D884:;
    cpu->gpr[4] = cpu->gpr[1] + 528u;   /* addi r4,r1,528 */
label_8008D888:;
    cpu->gpr[6] = cpu->gpr[7] + cpu->gpr[0];   /* add r6, r7, r0 */
label_8008D88C:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[8] * 48);   /* mulli r0, r8, 48 */
label_8008D890:;
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)44);   /* lfs f9,44(r6) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
label_8008D894:;
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)40);   /* lfs f7,40(r6) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_8008D898:;
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)36);   /* lfs f8,36(r6) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
label_8008D89C:;
    cpu->gpr[7] = cpu->gpr[7] + cpu->gpr[0];   /* add r7, r7, r0 */
label_8008D8A0:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)32);   /* lfs f0,32(r6) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8008D8A4:;
    cpu->fpr[11] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)44);   /* lfs f11,44(r7) */
    cpu->ps1[11] = cpu->fpr[11];   /* lfs writes the paired-single half too */
label_8008D8A8:;
    cpu->fpr[10] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)40);   /* lfs f10,40(r7) */
    cpu->ps1[10] = cpu->fpr[10];   /* lfs writes the paired-single half too */
label_8008D8AC:;
    ppc_fadds(cpu, 22u, 11u, 9u);   /* fadds f22, f11, f9 */
label_8008D8B0:;
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)36);   /* lfs f9,36(r7) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
label_8008D8B4:;
    ppc_fadds(cpu, 23u, 10u, 7u);   /* fadds f23, f10, f7 */
label_8008D8B8:;
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)32);   /* lfs f7,32(r7) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_8008D8BC:;
    ppc_fadds(cpu, 24u, 9u, 8u);   /* fadds f24, f9, f8 */
label_8008D8C0:;
    cpu->fpr[8] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)28);   /* lfs f8,28(r7) */
    cpu->ps1[8] = cpu->fpr[8];   /* lfs writes the paired-single half too */
label_8008D8C4:;
    ppc_fadds(cpu, 25u, 7u, 0u);   /* fadds f25, f7, f0 */
label_8008D8C8:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)28);   /* lfs f0,28(r6) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8008D8CC:;
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)24);   /* lfs f7,24(r7) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_8008D8D0:;
    ppc_fmuls(cpu, 11u, 22u, 20u);   /* fmuls f11, f22, f20 */
label_8008D8D4:;
    ppc_fadds(cpu, 26u, 8u, 0u);   /* fadds f26, f8, f0 */
label_8008D8D8:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)24);   /* lfs f0,24(r6) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8008D8DC:;
    ppc_fadds(cpu, 27u, 7u, 0u);   /* fadds f27, f7, f0 */
label_8008D8E0:;
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)20);   /* lfs f7,20(r7) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_8008D8E4:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)20);   /* lfs f0,20(r6) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8008D8E8:;
    ppc_fmuls(cpu, 10u, 23u, 20u);   /* fmuls f10, f23, f20 */
label_8008D8EC:;
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)16);   /* lfs f12,16(r7) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
label_8008D8F0:;
    ppc_fmuls(cpu, 9u, 24u, 20u);   /* fmuls f9, f24, f20 */
label_8008D8F4:;
    ppc_fadds(cpu, 28u, 7u, 0u);   /* fadds f28, f7, f0 */
label_8008D8F8:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)16);   /* lfs f0,16(r6) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8008D8FC:;
    cpu->fpr[21] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)8);   /* lfs f21,8(r7) */
    cpu->ps1[21] = cpu->fpr[21];   /* lfs writes the paired-single half too */
label_8008D900:;
    ppc_fmuls(cpu, 8u, 25u, 20u);   /* fmuls f8, f25, f20 */
label_8008D904:;
    ppc_fadds(cpu, 29u, 12u, 0u);   /* fadds f29, f12, f0 */
label_8008D908:;
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)8);   /* lfs f12,8(r6) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
label_8008D90C:;
    ppc_fadds(cpu, 31u, 21u, 12u);   /* fadds f31, f21, f12 */
label_8008D910:;
    cpu->fpr[13] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)4);   /* lfs f13,4(r7) */
    cpu->ps1[13] = cpu->fpr[13];   /* lfs writes the paired-single half too */
label_8008D914:;
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)4);   /* lfs f12,4(r6) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
label_8008D918:;
    ppc_fmuls(cpu, 17u, 28u, 20u);   /* fmuls f17, f28, f20 */
label_8008D91C:;
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)12);   /* lfs f7,12(r7) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_8008D920:;
    ppc_fadds(cpu, 13u, 13u, 12u);   /* fadds f13, f13, f12 */
label_8008D924:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)12);   /* lfs f0,12(r6) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8008D928:;
    ppc_fmuls(cpu, 19u, 31u, 20u);   /* fmuls f19, f31, f20 */
label_8008D92C:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)548, (f32)cpu->fpr[17]);   /* stfs f17,548(r1) */
label_8008D930:;
    ppc_fmuls(cpu, 17u, 29u, 20u);   /* fmuls f17, f29, f20 */
label_8008D934:;
    ppc_fadds(cpu, 30u, 7u, 0u);   /* fadds f30, f7, f0 */
label_8008D938:;
    ppc_fmuls(cpu, 0u, 27u, 20u);   /* fmuls f0, f27, f20 */
label_8008D93C:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)544, (f32)cpu->fpr[17]);   /* stfs f17,544(r1) */
label_8008D940:;
    ppc_fmuls(cpu, 7u, 26u, 20u);   /* fmuls f7, f26, f20 */
label_8008D944:;
    cpu->fpr[21] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)0);   /* lfs f21,0(r7) */
    cpu->ps1[21] = cpu->fpr[21];   /* lfs writes the paired-single half too */
label_8008D948:;
    cpu->fpr[12] = (f64)tls_ldf32(cpu, cpu->gpr[6] + (u32)(s32)0);   /* lfs f12,0(r6) */
    cpu->ps1[12] = cpu->fpr[12];   /* lfs writes the paired-single half too */
label_8008D94C:;
    ppc_fmuls(cpu, 18u, 30u, 20u);   /* fmuls f18, f30, f20 */
label_8008D950:;
    ppc_fadds(cpu, 12u, 21u, 12u);   /* fadds f12, f21, f12 */
label_8008D954:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)552, (f32)cpu->fpr[0]);   /* stfs f0,552(r1) */
label_8008D958:;
    ppc_fmuls(cpu, 21u, 13u, 20u);   /* fmuls f21, f13, f20 */
label_8008D95C:;
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x8008D95Cu);   /* psq_l f3, 16(r4), 0, 0 */
label_8008D960:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)556, (f32)cpu->fpr[7]);   /* stfs f7,556(r1) */
label_8008D964:;
    ppc_fmuls(cpu, 0u, 12u, 20u);   /* fmuls f0, f12, f20 */
label_8008D968:;
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x8008D968u);   /* psq_l f4, 24(r4), 0, 0 */
label_8008D96C:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)528, (f32)cpu->fpr[0]);   /* stfs f0,528(r1) */
label_8008D970:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)532, (f32)cpu->fpr[21]);   /* stfs f21,532(r1) */
label_8008D974:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x8008D974u);   /* psq_l f1, 0(r4), 0, 0 */
label_8008D978:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)536, (f32)cpu->fpr[19]);   /* stfs f19,536(r1) */
label_8008D97C:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)540, (f32)cpu->fpr[18]);   /* stfs f18,540(r1) */
label_8008D980:;
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x8008D980u);   /* psq_l f2, 8(r4), 0, 0 */
label_8008D984:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)560, (f32)cpu->fpr[8]);   /* stfs f8,560(r1) */
label_8008D988:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)564, (f32)cpu->fpr[9]);   /* stfs f9,564(r1) */
label_8008D98C:;
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x8008D98Cu);   /* psq_l f5, 32(r4), 0, 0 */
label_8008D990:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)568, (f32)cpu->fpr[10]);   /* stfs f10,568(r1) */
label_8008D994:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)572, (f32)cpu->fpr[11]);   /* stfs f11,572(r1) */
label_8008D998:;
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x8008D998u);   /* psq_l f6, 40(r4), 0, 0 */
label_8008D99C:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)576, (f32)cpu->fpr[12]);   /* stfs f12,576(r1) */
label_8008D9A0:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)580, (f32)cpu->fpr[13]);   /* stfs f13,580(r1) */
label_8008D9A4:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)584, (f32)cpu->fpr[31]);   /* stfs f31,584(r1) */
label_8008D9A8:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)588, (f32)cpu->fpr[30]);   /* stfs f30,588(r1) */
label_8008D9AC:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)592, (f32)cpu->fpr[29]);   /* stfs f29,592(r1) */
label_8008D9B0:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)596, (f32)cpu->fpr[28]);   /* stfs f28,596(r1) */
label_8008D9B4:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)600, (f32)cpu->fpr[27]);   /* stfs f27,600(r1) */
label_8008D9B8:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)604, (f32)cpu->fpr[26]);   /* stfs f26,604(r1) */
label_8008D9BC:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)608, (f32)cpu->fpr[25]);   /* stfs f25,608(r1) */
label_8008D9C0:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)612, (f32)cpu->fpr[24]);   /* stfs f24,612(r1) */
label_8008D9C4:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)616, (f32)cpu->fpr[23]);   /* stfs f23,616(r1) */
label_8008D9C8:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)620, (f32)cpu->fpr[22]);   /* stfs f22,620(r1) */
label_8008D9CC:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x8008D9CCu);   /* psq_st f1, 0(r5), 0, 0 */
label_8008D9D0:;
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[5] + (u32)(s32)8, false, 0u, false, 0x8008D9D0u);   /* psq_st f2, 8(r5), 0, 0 */
label_8008D9D4:;
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[5] + (u32)(s32)16, false, 0u, false, 0x8008D9D4u);   /* psq_st f3, 16(r5), 0, 0 */
label_8008D9D8:;
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[5] + (u32)(s32)24, false, 0u, false, 0x8008D9D8u);   /* psq_st f4, 24(r5), 0, 0 */
label_8008D9DC:;
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[5] + (u32)(s32)32, false, 0u, false, 0x8008D9DCu);   /* psq_st f5, 32(r5), 0, 0 */
label_8008D9E0:;
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[5] + (u32)(s32)40, false, 0u, false, 0x8008D9E0u);   /* psq_st f6, 40(r5), 0, 0 */
label_8008D9E4:;
    goto label_8008DA24;   /* b 0x8008DA24 */
label_8008D9E8:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[8] * 48);   /* mulli r0, r8, 48 */
label_8008D9EC:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)60);   /* lwz r4,60(r3) */
label_8008D9F0:;
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
label_8008D9F4:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x8008D9F4u);   /* psq_l f1, 0(r4), 0, 0 */
label_8008D9F8:;
    ppc_psq_load_inline(cpu, 2u, cpu->gpr[4] + (u32)(s32)8, false, 0u, false, 0x8008D9F8u);   /* psq_l f2, 8(r4), 0, 0 */
label_8008D9FC:;
    ppc_psq_load_inline(cpu, 3u, cpu->gpr[4] + (u32)(s32)16, false, 0u, false, 0x8008D9FCu);   /* psq_l f3, 16(r4), 0, 0 */
label_8008DA00:;
    ppc_psq_load_inline(cpu, 4u, cpu->gpr[4] + (u32)(s32)24, false, 0u, false, 0x8008DA00u);   /* psq_l f4, 24(r4), 0, 0 */
label_8008DA04:;
    ppc_psq_load_inline(cpu, 5u, cpu->gpr[4] + (u32)(s32)32, false, 0u, false, 0x8008DA04u);   /* psq_l f5, 32(r4), 0, 0 */
label_8008DA08:;
    ppc_psq_load_inline(cpu, 6u, cpu->gpr[4] + (u32)(s32)40, false, 0u, false, 0x8008DA08u);   /* psq_l f6, 40(r4), 0, 0 */
label_8008DA0C:;
    ppc_psq_store_inline(cpu, 6u, cpu->gpr[5] + (u32)(s32)40, false, 0u, false, 0x8008DA0Cu);   /* psq_st f6, 40(r5), 0, 0 */
label_8008DA10:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[5] + (u32)(s32)0, false, 0u, false, 0x8008DA10u);   /* psq_st f1, 0(r5), 0, 0 */
label_8008DA14:;
    ppc_psq_store_inline(cpu, 2u, cpu->gpr[5] + (u32)(s32)8, false, 0u, false, 0x8008DA14u);   /* psq_st f2, 8(r5), 0, 0 */
label_8008DA18:;
    ppc_psq_store_inline(cpu, 3u, cpu->gpr[5] + (u32)(s32)16, false, 0u, false, 0x8008DA18u);   /* psq_st f3, 16(r5), 0, 0 */
label_8008DA1C:;
    ppc_psq_store_inline(cpu, 4u, cpu->gpr[5] + (u32)(s32)24, false, 0u, false, 0x8008DA1Cu);   /* psq_st f4, 24(r5), 0, 0 */
label_8008DA20:;
    ppc_psq_store_inline(cpu, 5u, cpu->gpr[5] + (u32)(s32)32, false, 0u, false, 0x8008DA20u);   /* psq_st f5, 32(r5), 0, 0 */
label_8008DA24:;
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)84);   /* lfs f7,84(r3) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
label_8008DA28:;
    cpu->gpr[28] = cpu->gpr[1] + 116u;   /* addi r28,r1,116 */
label_8008DA2C:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)172);   /* lfs f0,172(r3) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_8008DA30:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_8008DA34:;
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[30] + (u32)(s32)156, false, 0u, false, 0x8008DA34u);   /* psq_l f1, 156(r30), 0, 0 */
label_8008DA38:;
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
label_8008DA3C:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[30] + (u32)(s32)164);   /* lfs f2,164(r30) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_8008DA40:;
    ppc_fmuls(cpu, 17u, 7u, 0u);   /* fmuls f17, f7, f0 */
label_8008DA44:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)124, (f32)cpu->fpr[2]);   /* stfs f2,124(r1) */
label_8008DA48:;
    cpu->gpr[3] = cpu->gpr[1] + 480u;   /* addi r3,r1,480 */
label_8008DA4C:;
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[28] + (u32)(s32)0, false, 0u, false, 0x8008DA4Cu);   /* psq_st f1, 0(r28), 0, 0 */
label_8008DA50:;
    cpu->lr = 0x8008DA54u;   /* continuation of the call at 8008DA50 */
    return 0x805F93C0u;
}

u32 tls_native_fn_8008D720(CPUState* cpu) {
    goto label_8008D720;   /* the region is a graph: enter at the row's pc */
label_8008D720:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)524);   /* lwz r0,524(r29) */
label_8008D724:;
    cpu->gpr[0] = cpu->gpr[0] & 0x00000001u;   /* rlwinm. r0,r0,0,31,31 */
    { u32 cr_bits = 0; s32 cr_value = (s32)(cpu->gpr[0]);
      if (cr_value < 0)  cr_bits |= 0x8u;
      if (cr_value > 0)  cr_bits |= 0x4u;
      if (cr_value == 0) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }
label_8008D728:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8008D768;   /* 12, 2, 0x8008D768 */
label_8008D72C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[31] = 0u;   /* li r31,0 */
label_8008D730:;
    cpu->gpr[30] = 0u;   /* li r30,0 */
label_8008D734:;
    goto label_8008D75C;   /* b 0x8008D75C */
label_8008D738:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)264);   /* lwz r3,264(r29) */
label_8008D73C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[30]);   /* lwzx r3, r3, r30 */
label_8008D740:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)75);   /* lbz r0,75(r3) */
label_8008D744:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8008D748:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8008D754;   /* 12, 2, 0x8008D754 */
label_8008D74C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31124);   /* lfs f1,-31124(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8008D750:;
    cpu->lr = 0x8008D754u;   /* continuation of the call at 8008D750 */
    return 0x80080048u;
label_8008D754:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_8008D758:;
    cpu->gpr[31] = cpu->gpr[31] + 1u;   /* addi r31,r31,1 */
label_8008D75C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)260);   /* lwz r0,260(r29) */
label_8008D760:;
    { u32 val_a = (u32)(cpu->gpr[31]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r31, r0 */
label_8008D764:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8008D738u;   /* loop yield: hand the head back */
        goto label_8008D738;
    }   /* 12, 0, 0x8008D738 */
label_8008D768:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_8008D76C:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_8008D770:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_8008D774:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_8008D778:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8008D77C:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_8008D780:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_8008D754(CPUState* cpu) {
    goto label_8008D754;   /* the region is a graph: enter at the row's pc */
label_8008D738:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)264);   /* lwz r3,264(r29) */
label_8008D73C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[30]);   /* lwzx r3, r3, r30 */
label_8008D740:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[3] + (u32)(s32)75);   /* lbz r0,75(r3) */
label_8008D744:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8008D748:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8008D754;   /* 12, 2, 0x8008D754 */
label_8008D74C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31124);   /* lfs f1,-31124(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_8008D750:;
    cpu->lr = 0x8008D754u;   /* continuation of the call at 8008D750 */
    return 0x80080048u;
label_8008D754:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[30] = cpu->gpr[30] + 4u;   /* addi r30,r30,4 */
label_8008D758:;
    cpu->gpr[31] = cpu->gpr[31] + 1u;   /* addi r31,r31,1 */
label_8008D75C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)260);   /* lwz r0,260(r29) */
label_8008D760:;
    { u32 val_a = (u32)(cpu->gpr[31]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r31, r0 */
label_8008D764:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8008D738u;   /* loop yield: hand the head back */
        goto label_8008D738;
    }   /* 12, 0, 0x8008D738 */
label_8008D768:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_8008D76C:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)28);   /* lwz r31,28(r1) */
label_8008D770:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r30,24(r1) */
label_8008D774:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r29,20(r1) */
label_8008D778:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_8008D77C:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_8008D780:;
    return cpu->lr;   /* blr */
}
