/* Port of fn_806133B0 (0x806133B0, recomp/native/806133B0_fn_806133B0.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x806133B0  tls_native_fn_806133B0  pc  none   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_806133B0(CPUState* cpu) {
    goto label_806133B0;   /* the region is a graph: enter at the row's pc */
label_806133B0:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
label_806133B4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r3,376(r2) */
label_806133B8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
label_806133BC:;
    cpu->gpr[0] = mem_read16(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lhz r0,4(r3) */
label_806133C0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_806133C4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806134D0;   /* 12, 2, 0x806134D0 */
label_806133C8:;
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)20);   /* lwz r9,20(r3) */
label_806133CC:;
    cpu->gpr[7] = cpu->gpr[13] + 4294939064u;   /* addi r7,r13,-28232 */
label_806133D0:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)28);   /* lwz r5,28(r3) */
label_806133D4:;
    cpu->gpr[0] = cpu->gpr[9] & 0x00000001u;   /* rlwinm r0,r9,0,31,31 */
label_806133D8:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[9], 31) & 0x00000001u;   /* rlwinm r4, r9, 31, 31, 31 */
label_806133DC:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[4];   /* add r0, r0, r4 */
label_806133E0:;
    cpu->gpr[8] = tls_rotl32(cpu->gpr[5], 23) & 0x00000001u;   /* rlwinm r8, r5, 23, 31, 31 */
label_806133E4:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[9], 30) & 0x00000001u;   /* rlwinm r4, r9, 30, 31, 31 */
label_806133E8:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[9], 21) & 0x00000003u;   /* rlwinm r5, r9, 21, 30, 31 */
label_806133EC:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[4];   /* add r0, r0, r4 */
label_806133F0:;
    { s32 val_a = (s32)(cpu->gpr[8]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r8, 1 */
label_806133F4:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[9], 29) & 0x00000001u;   /* rlwinm r4, r9, 29, 31, 31 */
label_806133F8:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[9], 26) & 0x00000001u;   /* rlwinm r6, r9, 26, 31, 31 */
label_806133FC:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[4];   /* add r0, r0, r4 */
label_80613400:;
    cpu->gpr[8] = tls_rotl32(cpu->gpr[9], 24) & 0x00000001u;   /* rlwinm r8, r9, 24, 31, 31 */
label_80613404:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[9], 28) & 0x00000001u;   /* rlwinm r4, r9, 28, 31, 31 */
label_80613408:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)24);   /* lwz r31,24(r3) */
label_8061340C:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[4];   /* add r0, r0, r4 */
label_80613410:;
    cpu->gpr[5] = mem_read8(cpu, cpu->gpr[7] + cpu->gpr[5]);   /* lbzx r5, r7, r5 */
label_80613414:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[9], 27) & 0x00000001u;   /* rlwinm r4, r9, 27, 31, 31 */
label_80613418:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[4];   /* add r0, r0, r4 */
label_8061341C:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[6];   /* add r0, r0, r6 */
label_80613420:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[9], 25) & 0x00000001u;   /* rlwinm r6, r9, 25, 31, 31 */
label_80613424:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[6];   /* add r0, r0, r6 */
label_80613428:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[9], 23) & 0x00000003u;   /* rlwinm r4, r9, 23, 30, 31 */
label_8061342C:;
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[7] + cpu->gpr[4]);   /* lbzx r6, r7, r4 */
label_80613430:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[8];   /* add r0, r0, r8 */
label_80613434:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_80613438:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[6];   /* add r0, r0, r6 */
label_8061343C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80613444;   /* 4, 2, 0x80613444 */
label_80613440:;
    cpu->gpr[4] = 3u;   /* li r4,3 */
label_80613444:;
    cpu->gpr[8] = (u32)((s32)cpu->gpr[5] * (s32)cpu->gpr[4]);   /* mullw r8, r5, r4 */
label_80613448:;
    cpu->gpr[7] = cpu->gpr[13] + 4294939056u;   /* addi r7,r13,-28240 */
label_8061344C:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[9], 19) & 0x00000003u;   /* rlwinm r4, r9, 19, 30, 31 */
label_80613450:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[9], 17) & 0x00000003u;   /* rlwinm r5, r9, 17, 30, 31 */
label_80613454:;
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[7] + cpu->gpr[4]);   /* lbzx r6, r7, r4 */
label_80613458:;
    cpu->gpr[5] = mem_read8(cpu, cpu->gpr[7] + cpu->gpr[5]);   /* lbzx r5, r7, r5 */
label_8061345C:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[8];   /* add r0, r0, r8 */
label_80613460:;
    cpu->gpr[12] = cpu->gpr[13] + 4294939060u;   /* addi r12,r13,-28236 */
label_80613464:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[6];   /* add r0, r0, r6 */
label_80613468:;
    cpu->gpr[4] = cpu->gpr[31] & 0x00000003u;   /* rlwinm r4,r31,0,30,31 */
label_8061346C:;
    cpu->gpr[10] = tls_rotl32(cpu->gpr[31], 30) & 0x00000003u;   /* rlwinm r10, r31, 30, 30, 31 */
label_80613470:;
    cpu->gpr[11] = mem_read8(cpu, cpu->gpr[12] + cpu->gpr[4]);   /* lbzx r11, r12, r4 */
label_80613474:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[5];   /* add r0, r0, r5 */
label_80613478:;
    cpu->gpr[9] = tls_rotl32(cpu->gpr[31], 28) & 0x00000003u;   /* rlwinm r9, r31, 28, 30, 31 */
label_8061347C:;
    cpu->gpr[8] = tls_rotl32(cpu->gpr[31], 26) & 0x00000003u;   /* rlwinm r8, r31, 26, 30, 31 */
label_80613480:;
    cpu->gpr[7] = tls_rotl32(cpu->gpr[31], 24) & 0x00000003u;   /* rlwinm r7, r31, 24, 30, 31 */
label_80613484:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[31], 22) & 0x00000003u;   /* rlwinm r6, r31, 22, 30, 31 */
label_80613488:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[31], 20) & 0x00000003u;   /* rlwinm r5, r31, 20, 30, 31 */
label_8061348C:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[31], 18) & 0x00000003u;   /* rlwinm r4, r31, 18, 30, 31 */
label_80613490:;
    cpu->gpr[10] = mem_read8(cpu, cpu->gpr[12] + cpu->gpr[10]);   /* lbzx r10, r12, r10 */
label_80613494:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[11];   /* add r0, r0, r11 */
label_80613498:;
    cpu->gpr[9] = mem_read8(cpu, cpu->gpr[12] + cpu->gpr[9]);   /* lbzx r9, r12, r9 */
label_8061349C:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[10];   /* add r0, r0, r10 */
label_806134A0:;
    cpu->gpr[8] = mem_read8(cpu, cpu->gpr[12] + cpu->gpr[8]);   /* lbzx r8, r12, r8 */
label_806134A4:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[9];   /* add r0, r0, r9 */
label_806134A8:;
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[12] + cpu->gpr[7]);   /* lbzx r7, r12, r7 */
label_806134AC:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[8];   /* add r0, r0, r8 */
label_806134B0:;
    cpu->gpr[6] = mem_read8(cpu, cpu->gpr[12] + cpu->gpr[6]);   /* lbzx r6, r12, r6 */
label_806134B4:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[7];   /* add r0, r0, r7 */
label_806134B8:;
    cpu->gpr[5] = mem_read8(cpu, cpu->gpr[12] + cpu->gpr[5]);   /* lbzx r5, r12, r5 */
label_806134BC:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[6];   /* add r0, r0, r6 */
label_806134C0:;
    cpu->gpr[4] = mem_read8(cpu, cpu->gpr[12] + cpu->gpr[4]);   /* lbzx r4, r12, r4 */
label_806134C4:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[5];   /* add r0, r0, r5 */
label_806134C8:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[4];   /* add r0, r0, r4 */
label_806134CC:;
    mem_write16(cpu, cpu->gpr[3] + (u32)(s32)6, (u16)cpu->gpr[0]);   /* sth r0,6(r3) */
label_806134D0:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r31,12(r1) */
label_806134D4:;
    cpu->gpr[1] = cpu->gpr[1] + 16u;   /* addi r1,r1,16 */
label_806134D8:;
    return cpu->lr;   /* blr */
}
