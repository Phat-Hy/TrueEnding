/* Port of fn_8009C688 (0x8009C688, game_reticle.c) - 4 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 2 pieces are REFUSED rather than approximated. A piece that contains a branch is emitted as a
 * REGION (5c.46 AP-DH): the whole instruction set every path reaches, rendered as C control flow,
 * with each exit the body's own hand-over - so one row covers a piece that can end at any one of
 * several calls, or at a call on one path and its own return on another.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x8009C6E8  tls_native_fn_8009C6E8  pc  none   # region, 4 columns
// PORT-ROW: 0x8009C6F8  tls_native_fn_8009C6F8  pc  none   # region, 4 columns
// PORT-ROW: 0x8009C79C  tls_native_fn_8009C79C  pc  none   # region, 4 columns
// PORT-ROW: 0x8009C7AC  tls_native_fn_8009C7AC  pc  none   # region, 4 columns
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

u32 tls_native_fn_8009C6E8(CPUState* cpu) {
label_8009C6E8:;
    cpu->gpr[26] = cpu->gpr[3];   /* or r26, r3, r3 */
label_8009C6EC:;
    goto label_8009C7E0;   /* b 0x8009C7E0 */
label_8009C7E0:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(11u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 11 */
label_8009C7E4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009C800;   /* 4, 2, 0x8009C800 */
label_8009C7E8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_8009C7EC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)40);   /* lwz r0,40(r3) */
label_8009C7F0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009C7F4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009C800;   /* 12, 2, 0x8009C800 */
label_8009C7F8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_8009C7FC:;
    cpu->gpr[26] = cpu->gpr[3] + 64u;   /* addi r26,r3,64 */
label_8009C800:;
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 0 */
label_8009C804:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009C810;   /* 4, 2, 0x8009C810 */
label_8009C808:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_8009C80C:;
    cpu->gpr[26] = cpu->gpr[3] + 16u;   /* addi r26,r3,16 */
label_8009C810:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r0,4(r31) */
label_8009C814:;
    cpu->gpr[5] = cpu->gpr[26];   /* or r5, r26, r26 */
label_8009C818:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
label_8009C81C:;
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[24];   /* add r4, r0, r24 */
label_8009C820:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r4,4(r4) */
label_8009C824:;
    cpu->lr = 0x8009C828u;   /* continuation of the call at 8009C824 */
    return 0x800763C0u;
}

u32 tls_native_fn_8009C6F8(CPUState* cpu) {
label_8009C6F8:;
    cpu->gpr[26] = cpu->gpr[3];   /* or r26, r3, r3 */
label_8009C6FC:;
    goto label_8009C7E0;   /* b 0x8009C7E0 */
label_8009C7E0:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(11u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 11 */
label_8009C7E4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009C800;   /* 4, 2, 0x8009C800 */
label_8009C7E8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_8009C7EC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)40);   /* lwz r0,40(r3) */
label_8009C7F0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009C7F4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009C800;   /* 12, 2, 0x8009C800 */
label_8009C7F8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_8009C7FC:;
    cpu->gpr[26] = cpu->gpr[3] + 64u;   /* addi r26,r3,64 */
label_8009C800:;
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 0 */
label_8009C804:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009C810;   /* 4, 2, 0x8009C810 */
label_8009C808:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_8009C80C:;
    cpu->gpr[26] = cpu->gpr[3] + 16u;   /* addi r26,r3,16 */
label_8009C810:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r0,4(r31) */
label_8009C814:;
    cpu->gpr[5] = cpu->gpr[26];   /* or r5, r26, r26 */
label_8009C818:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
label_8009C81C:;
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[24];   /* add r4, r0, r24 */
label_8009C820:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r4,4(r4) */
label_8009C824:;
    cpu->lr = 0x8009C828u;   /* continuation of the call at 8009C824 */
    return 0x800763C0u;
}

u32 tls_native_fn_8009C79C(CPUState* cpu) {
label_8009C79C:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009C7A0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009C7B8;   /* 4, 2, 0x8009C7B8 */
label_8009C7A4:;
    cpu->gpr[3] = cpu->gpr[21] + 32u;   /* addi r3,r21,32 */
label_8009C7A8:;
    cpu->lr = 0x8009C7ACu;   /* continuation of the call at 8009C7A8 */
    return 0x80473EFCu;
label_8009C7B8:;
    { s32 val_a = (s32)(cpu->gpr[23]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r23, 0 */
label_8009C7BC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009C7C8;   /* 12, 2, 0x8009C7C8 */
label_8009C7C0:;
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)4);   /* lwz r26,4(r22) */
label_8009C7C4:;
    goto label_8009C7E0;   /* b 0x8009C7E0 */
label_8009C7C8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r0,4(r31) */
label_8009C7CC:;
    cpu->gpr[3] = cpu->gpr[0] + cpu->gpr[24];   /* add r3, r0, r24 */
label_8009C7D0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r3,8(r3) */
label_8009C7D4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009C7D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009C7E0;   /* 12, 2, 0x8009C7E0 */
label_8009C7DC:;
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r26,4(r3) */
label_8009C7E0:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(11u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 11 */
label_8009C7E4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009C800;   /* 4, 2, 0x8009C800 */
label_8009C7E8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_8009C7EC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)40);   /* lwz r0,40(r3) */
label_8009C7F0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009C7F4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009C800;   /* 12, 2, 0x8009C800 */
label_8009C7F8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_8009C7FC:;
    cpu->gpr[26] = cpu->gpr[3] + 64u;   /* addi r26,r3,64 */
label_8009C800:;
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 0 */
label_8009C804:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009C810;   /* 4, 2, 0x8009C810 */
label_8009C808:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_8009C80C:;
    cpu->gpr[26] = cpu->gpr[3] + 16u;   /* addi r26,r3,16 */
label_8009C810:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r0,4(r31) */
label_8009C814:;
    cpu->gpr[5] = cpu->gpr[26];   /* or r5, r26, r26 */
label_8009C818:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
label_8009C81C:;
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[24];   /* add r4, r0, r24 */
label_8009C820:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r4,4(r4) */
label_8009C824:;
    cpu->lr = 0x8009C828u;   /* continuation of the call at 8009C824 */
    return 0x800763C0u;
}

u32 tls_native_fn_8009C7AC(CPUState* cpu) {
label_8009C7AC:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 3 */
label_8009C7B0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009C7B8;   /* 4, 2, 0x8009C7B8 */
label_8009C7B4:;
    cpu->gpr[23] = 1u;   /* li r23,1 */
label_8009C7B8:;
    { s32 val_a = (s32)(cpu->gpr[23]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r23, 0 */
label_8009C7BC:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009C7C8;   /* 12, 2, 0x8009C7C8 */
label_8009C7C0:;
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[22] + (u32)(s32)4);   /* lwz r26,4(r22) */
label_8009C7C4:;
    goto label_8009C7E0;   /* b 0x8009C7E0 */
label_8009C7C8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r0,4(r31) */
label_8009C7CC:;
    cpu->gpr[3] = cpu->gpr[0] + cpu->gpr[24];   /* add r3, r0, r24 */
label_8009C7D0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)8);   /* lwz r3,8(r3) */
label_8009C7D4:;
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_8009C7D8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009C7E0;   /* 12, 2, 0x8009C7E0 */
label_8009C7DC:;
    cpu->gpr[26] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r26,4(r3) */
label_8009C7E0:;
    { s32 val_a = (s32)(cpu->gpr[30]); s32 val_b = (s32)(11u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r30, 11 */
label_8009C7E4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009C800;   /* 4, 2, 0x8009C800 */
label_8009C7E8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_8009C7EC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)40);   /* lwz r0,40(r3) */
label_8009C7F0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8009C7F4:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_8009C800;   /* 12, 2, 0x8009C800 */
label_8009C7F8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_8009C7FC:;
    cpu->gpr[26] = cpu->gpr[3] + 64u;   /* addi r26,r3,64 */
label_8009C800:;
    { s32 val_a = (s32)(cpu->gpr[26]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r26, 0 */
label_8009C804:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_8009C810;   /* 4, 2, 0x8009C810 */
label_8009C808:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_8009C80C:;
    cpu->gpr[26] = cpu->gpr[3] + 16u;   /* addi r26,r3,16 */
label_8009C810:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)4);   /* lwz r0,4(r31) */
label_8009C814:;
    cpu->gpr[5] = cpu->gpr[26];   /* or r5, r26, r26 */
label_8009C818:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
label_8009C81C:;
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[24];   /* add r4, r0, r24 */
label_8009C820:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r4,4(r4) */
label_8009C824:;
    cpu->lr = 0x8009C828u;   /* continuation of the call at 8009C824 */
    return 0x800763C0u;
}
