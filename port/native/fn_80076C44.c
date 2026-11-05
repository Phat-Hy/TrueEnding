/* Port of fn_80076C44 (0x80076C44, game_sequence.c) - 3 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80076C44  tls_native_fn_80076C44  pc  none  yield:0x80076C68   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x80076C94  tls_native_fn_80076C94  pc  none  ret:36,yield:0x80076C68   # piece 1 (returns the caller's lr from r1+36 - 4 columns?)
// PORT-ROW: 0x80076CE4  tls_native_fn_80076CE4  pc  none  ret:36,yield:0x80076D00,yield:0x80076E90   # piece 2 (returns the caller's lr from r1+36 - 4 columns?)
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

u32 tls_native_fn_80076C44(CPUState* cpu) {
    goto label_80076C44;   /* the region is a graph: enter at the row's pc */
label_80076C44:;
    cpu->downcount -= 19u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-32; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -32(r1) */
label_80076C48:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_80076C4C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r1) */
label_80076C50:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)12; for (u32 k = 27u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 27u), cpu->gpr[k]); }   /* stmw r27, 12(r1) */
label_80076C54:;
    cpu->gpr[29] = cpu->gpr[3];   /* or r29, r3, r3 */
label_80076C58:;
    cpu->gpr[30] = cpu->gpr[4];   /* or r30, r4, r4 */
label_80076C5C:;
    cpu->gpr[31] = 256u;   /* li r31,256 */
label_80076C60:;
    cpu->gpr[28] = cpu->gpr[29];   /* or r28, r29, r29 */
label_80076C64:;
    cpu->gpr[27] = 0u;   /* li r27,0 */
label_80076C68:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(256u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 256 */
label_80076C6C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80076C80;   /* 4, 2, 0x80076C80 */
label_80076C70:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)224);   /* lwz r0,224(r28) */
label_80076C74:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80076C78:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80076C80;   /* 4, 2, 0x80076C80 */
label_80076C7C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[27];   /* or r31, r27, r27 */
label_80076C80:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)224);   /* lwz r4,224(r28) */
label_80076C84:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80076C88:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80076CB8;   /* 12, 2, 0x80076CB8 */
label_80076C8C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_80076C90:;
    cpu->lr = 0x80076C94u;   /* continuation of the call at 80076C90 */
    return 0x80071088u;
label_80076CB8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[27] = cpu->gpr[27] + 1u;   /* addi r27,r27,1 */
label_80076CBC:;
    cpu->gpr[28] = cpu->gpr[28] + 8u;   /* addi r28,r28,8 */
label_80076CC0:;
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(256u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r27, 256 */
label_80076CC4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80076C68u;   /* loop yield: hand the head back */
        goto label_80076C68;
    }   /* 12, 0, 0x80076C68 */
label_80076CC8:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[5] = 0x80730000u;   /* lis r5,-32653 */
label_80076CCC:;
    cpu->gpr[3] = 648u;   /* li r3,648 */
label_80076CD0:;
    cpu->gpr[5] = cpu->gpr[5] + 6080u;   /* addi r5,r5,6080 */
label_80076CD4:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_80076CD8:;
    cpu->gpr[6] = cpu->gpr[5];   /* or r6, r5, r5 */
label_80076CDC:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80076CE0:;
    cpu->lr = 0x80076CE4u;   /* continuation of the call at 80076CE0 */
    return 0x80084320u;
}

u32 tls_native_fn_80076C94(CPUState* cpu) {
    goto label_80076C94;   /* the region is a graph: enter at the row's pc */
label_80076C68:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[31]); s32 val_b = (s32)(256u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r31, 256 */
label_80076C6C:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80076C80;   /* 4, 2, 0x80076C80 */
label_80076C70:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)224);   /* lwz r0,224(r28) */
label_80076C74:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_80076C78:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_80076C80;   /* 4, 2, 0x80076C80 */
label_80076C7C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[31] = cpu->gpr[27];   /* or r31, r27, r27 */
label_80076C80:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[28] + (u32)(s32)224);   /* lwz r4,224(r28) */
label_80076C84:;
    { s32 val_a = (s32)(cpu->gpr[4]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r4, 0 */
label_80076C88:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80076CB8;   /* 12, 2, 0x80076CB8 */
label_80076C8C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
label_80076C90:;
    cpu->lr = 0x80076C94u;   /* continuation of the call at 80076C90 */
    return 0x80071088u;
label_80076C94:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80076C98:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80076CB8;   /* 12, 2, 0x80076CB8 */
label_80076C9C:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[27], 3) & 0xFFFFFFF8u;   /* rlwinm r0, r27, 3, 0, 28 */
label_80076CA0:;
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
label_80076CA4:;
    cpu->gpr[5] = cpu->gpr[29] + cpu->gpr[0];   /* add r5, r29, r0 */
label_80076CA8:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)228);   /* lwz r4,228(r5) */
label_80076CAC:;
    cpu->gpr[0] = cpu->gpr[4] + 1u;   /* addi r0,r4,1 */
label_80076CB0:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)228, cpu->gpr[0]);   /* stw r0,228(r5) */
label_80076CB4:;
    goto label_80076F74;   /* b 0x80076F74 */
label_80076CB8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[27] = cpu->gpr[27] + 1u;   /* addi r27,r27,1 */
label_80076CBC:;
    cpu->gpr[28] = cpu->gpr[28] + 8u;   /* addi r28,r28,8 */
label_80076CC0:;
    { s32 val_a = (s32)(cpu->gpr[27]); s32 val_b = (s32)(256u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r27, 256 */
label_80076CC4:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80076C68u;   /* loop yield: hand the head back */
        goto label_80076C68;
    }   /* 12, 0, 0x80076C68 */
label_80076CC8:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[5] = 0x80730000u;   /* lis r5,-32653 */
label_80076CCC:;
    cpu->gpr[3] = 648u;   /* li r3,648 */
label_80076CD0:;
    cpu->gpr[5] = cpu->gpr[5] + 6080u;   /* addi r5,r5,6080 */
label_80076CD4:;
    cpu->gpr[4] = 6u;   /* li r4,6 */
label_80076CD8:;
    cpu->gpr[6] = cpu->gpr[5];   /* or r6, r5, r5 */
label_80076CDC:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_80076CE0:;
    cpu->lr = 0x80076CE4u;   /* continuation of the call at 80076CE0 */
    return 0x80084320u;
label_80076F74:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)12; for (u32 k = 27u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 27u)); }   /* lmw r27, 12(r1) */
label_80076F78:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_80076F7C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80076F80:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_80076F84:;
    return cpu->lr;   /* blr */
}

u32 tls_native_fn_80076CE4(CPUState* cpu) {
    goto label_80076CE4;   /* the region is a graph: enter at the row's pc */
label_80076CE4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[3]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r3, 0 */
label_80076CE8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_80076F5C;   /* 12, 2, 0x80076F5C */
label_80076CEC:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 3u;   /* li r0,3 */
label_80076CF0:;
    cpu->gpr[5] = cpu->gpr[30];   /* or r5, r30, r30 */
label_80076CF4:;
    cpu->gpr[6] = cpu->gpr[3];   /* or r6, r3, r3 */
label_80076CF8:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80076CFC:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_80076D00:;
    cpu->downcount -= 68u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)0);   /* lwz r0,0(r5) */
label_80076D04:;
    cpu->gpr[4] = cpu->gpr[4] + 8u;   /* addi r4,r4,8 */
label_80076D08:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)0, cpu->gpr[0]);   /* stw r0,0(r6) */
label_80076D0C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)4);   /* lwz r0,4(r5) */
label_80076D10:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r6) */
label_80076D14:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)8);   /* lwz r0,8(r5) */
label_80076D18:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r6) */
label_80076D1C:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[5] + (u32)(s32)12);   /* lbz r0,12(r5) */
label_80076D20:;
    mem_write8(cpu, cpu->gpr[6] + (u32)(s32)12, (u8)cpu->gpr[0]);   /* stb r0,12(r6) */
label_80076D24:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)16);   /* lwz r0,16(r5) */
label_80076D28:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)16, cpu->gpr[0]);   /* stw r0,16(r6) */
label_80076D2C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)20);   /* lwz r0,20(r5) */
label_80076D30:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r6) */
label_80076D34:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)24);   /* lwz r0,24(r5) */
label_80076D38:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)24, cpu->gpr[0]);   /* stw r0,24(r6) */
label_80076D3C:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[5] + (u32)(s32)28);   /* lbz r0,28(r5) */
label_80076D40:;
    mem_write8(cpu, cpu->gpr[6] + (u32)(s32)28, (u8)cpu->gpr[0]);   /* stb r0,28(r6) */
label_80076D44:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)32);   /* lwz r0,32(r5) */
label_80076D48:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)32, cpu->gpr[0]);   /* stw r0,32(r6) */
label_80076D4C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)36);   /* lwz r0,36(r5) */
label_80076D50:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)36, cpu->gpr[0]);   /* stw r0,36(r6) */
label_80076D54:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)40);   /* lwz r0,40(r5) */
label_80076D58:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)40, cpu->gpr[0]);   /* stw r0,40(r6) */
label_80076D5C:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[5] + (u32)(s32)44);   /* lbz r0,44(r5) */
label_80076D60:;
    mem_write8(cpu, cpu->gpr[6] + (u32)(s32)44, (u8)cpu->gpr[0]);   /* stb r0,44(r6) */
label_80076D64:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)48);   /* lwz r0,48(r5) */
label_80076D68:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)48, cpu->gpr[0]);   /* stw r0,48(r6) */
label_80076D6C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)52);   /* lwz r0,52(r5) */
label_80076D70:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r6) */
label_80076D74:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)56);   /* lwz r0,56(r5) */
label_80076D78:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)56, cpu->gpr[0]);   /* stw r0,56(r6) */
label_80076D7C:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[5] + (u32)(s32)60);   /* lbz r0,60(r5) */
label_80076D80:;
    mem_write8(cpu, cpu->gpr[6] + (u32)(s32)60, (u8)cpu->gpr[0]);   /* stb r0,60(r6) */
label_80076D84:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)64);   /* lwz r0,64(r5) */
label_80076D88:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)64, cpu->gpr[0]);   /* stw r0,64(r6) */
label_80076D8C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)68);   /* lwz r0,68(r5) */
label_80076D90:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r6) */
label_80076D94:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)72);   /* lwz r0,72(r5) */
label_80076D98:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)72, cpu->gpr[0]);   /* stw r0,72(r6) */
label_80076D9C:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[5] + (u32)(s32)76);   /* lbz r0,76(r5) */
label_80076DA0:;
    mem_write8(cpu, cpu->gpr[6] + (u32)(s32)76, (u8)cpu->gpr[0]);   /* stb r0,76(r6) */
label_80076DA4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)80);   /* lwz r0,80(r5) */
label_80076DA8:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)80, cpu->gpr[0]);   /* stw r0,80(r6) */
label_80076DAC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)84);   /* lwz r0,84(r5) */
label_80076DB0:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)84, cpu->gpr[0]);   /* stw r0,84(r6) */
label_80076DB4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)88);   /* lwz r0,88(r5) */
label_80076DB8:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)88, cpu->gpr[0]);   /* stw r0,88(r6) */
label_80076DBC:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[5] + (u32)(s32)92);   /* lbz r0,92(r5) */
label_80076DC0:;
    mem_write8(cpu, cpu->gpr[6] + (u32)(s32)92, (u8)cpu->gpr[0]);   /* stb r0,92(r6) */
label_80076DC4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)96);   /* lwz r0,96(r5) */
label_80076DC8:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)96, cpu->gpr[0]);   /* stw r0,96(r6) */
label_80076DCC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)100);   /* lwz r0,100(r5) */
label_80076DD0:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)100, cpu->gpr[0]);   /* stw r0,100(r6) */
label_80076DD4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)104);   /* lwz r0,104(r5) */
label_80076DD8:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)104, cpu->gpr[0]);   /* stw r0,104(r6) */
label_80076DDC:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[5] + (u32)(s32)108);   /* lbz r0,108(r5) */
label_80076DE0:;
    mem_write8(cpu, cpu->gpr[6] + (u32)(s32)108, (u8)cpu->gpr[0]);   /* stb r0,108(r6) */
label_80076DE4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)112);   /* lwz r0,112(r5) */
label_80076DE8:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)112, cpu->gpr[0]);   /* stw r0,112(r6) */
label_80076DEC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)116);   /* lwz r0,116(r5) */
label_80076DF0:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)116, cpu->gpr[0]);   /* stw r0,116(r6) */
label_80076DF4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)120);   /* lwz r0,120(r5) */
label_80076DF8:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)120, cpu->gpr[0]);   /* stw r0,120(r6) */
label_80076DFC:;
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[5] + (u32)(s32)124);   /* lbz r0,124(r5) */
label_80076E00:;
    cpu->gpr[5] = cpu->gpr[5] + 128u;   /* addi r5,r5,128 */
label_80076E04:;
    mem_write8(cpu, cpu->gpr[6] + (u32)(s32)124, (u8)cpu->gpr[0]);   /* stb r0,124(r6) */
label_80076E08:;
    cpu->gpr[6] = cpu->gpr[6] + 128u;   /* addi r6,r6,128 */
label_80076E0C:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80076D00u;   /* loop yield: hand the head back */
        goto label_80076D00;
    }   /* 16, 0, 0x80076D00 */
label_80076E10:;
    cpu->downcount -= 33u;   /* the chunk pays this on entry */
    cpu->gpr[4] = tls_rotl32(cpu->gpr[4], 4) & 0xFFFFFFF0u;   /* rlwinm r4, r4, 4, 0, 27 */
label_80076E14:;
    cpu->gpr[0] = 3u;   /* li r0,3 */
label_80076E18:;
    cpu->gpr[8] = cpu->gpr[30] + cpu->gpr[4];   /* add r8, r30, r4 */
label_80076E1C:;
    cpu->gpr[5] = cpu->gpr[30];   /* or r5, r30, r30 */
label_80076E20:;
    cpu->gpr[9] = cpu->gpr[3] + cpu->gpr[4];   /* add r9, r3, r4 */
label_80076E24:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[30] + cpu->gpr[4]);   /* lwzx r4, r30, r4 */
label_80076E28:;
    mem_write32(cpu, cpu->gpr[9] + (u32)(s32)0, cpu->gpr[4]);   /* stw r4,0(r9) */
label_80076E2C:;
    cpu->gpr[6] = cpu->gpr[3];   /* or r6, r3, r3 */
label_80076E30:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_80076E34:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)4);   /* lwz r7,4(r8) */
label_80076E38:;
    mem_write32(cpu, cpu->gpr[9] + (u32)(s32)4, cpu->gpr[7]);   /* stw r7,4(r9) */
label_80076E3C:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)8);   /* lwz r7,8(r8) */
label_80076E40:;
    mem_write32(cpu, cpu->gpr[9] + (u32)(s32)8, cpu->gpr[7]);   /* stw r7,8(r9) */
label_80076E44:;
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[8] + (u32)(s32)12);   /* lbz r7,12(r8) */
label_80076E48:;
    mem_write8(cpu, cpu->gpr[9] + (u32)(s32)12, (u8)cpu->gpr[7]);   /* stb r7,12(r9) */
label_80076E4C:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)16);   /* lwz r7,16(r8) */
label_80076E50:;
    mem_write32(cpu, cpu->gpr[9] + (u32)(s32)16, cpu->gpr[7]);   /* stw r7,16(r9) */
label_80076E54:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)20);   /* lwz r7,20(r8) */
label_80076E58:;
    mem_write32(cpu, cpu->gpr[9] + (u32)(s32)20, cpu->gpr[7]);   /* stw r7,20(r9) */
label_80076E5C:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)24);   /* lwz r7,24(r8) */
label_80076E60:;
    mem_write32(cpu, cpu->gpr[9] + (u32)(s32)24, cpu->gpr[7]);   /* stw r7,24(r9) */
label_80076E64:;
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[8] + (u32)(s32)28);   /* lbz r7,28(r8) */
label_80076E68:;
    mem_write8(cpu, cpu->gpr[9] + (u32)(s32)28, (u8)cpu->gpr[7]);   /* stb r7,28(r9) */
label_80076E6C:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)32);   /* lwz r7,32(r8) */
label_80076E70:;
    mem_write32(cpu, cpu->gpr[9] + (u32)(s32)32, cpu->gpr[7]);   /* stw r7,32(r9) */
label_80076E74:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)36);   /* lwz r7,36(r8) */
label_80076E78:;
    mem_write32(cpu, cpu->gpr[9] + (u32)(s32)36, cpu->gpr[7]);   /* stw r7,36(r9) */
label_80076E7C:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[8] + (u32)(s32)40);   /* lwz r7,40(r8) */
label_80076E80:;
    mem_write32(cpu, cpu->gpr[9] + (u32)(s32)40, cpu->gpr[7]);   /* stw r7,40(r9) */
label_80076E84:;
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[8] + (u32)(s32)44);   /* lbz r7,44(r8) */
label_80076E88:;
    mem_write8(cpu, cpu->gpr[9] + (u32)(s32)44, (u8)cpu->gpr[7]);   /* stb r7,44(r9) */
label_80076E8C:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_80076E90:;
    cpu->downcount -= 36u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)432);   /* lwz r0,432(r5) */
label_80076E94:;
    cpu->gpr[4] = cpu->gpr[4] + 8u;   /* addi r4,r4,8 */
label_80076E98:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)432, cpu->gpr[0]);   /* stw r0,432(r6) */
label_80076E9C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)436);   /* lwz r0,436(r5) */
label_80076EA0:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)436, cpu->gpr[0]);   /* stw r0,436(r6) */
label_80076EA4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)440);   /* lwz r0,440(r5) */
label_80076EA8:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)440, cpu->gpr[0]);   /* stw r0,440(r6) */
label_80076EAC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)444);   /* lwz r0,444(r5) */
label_80076EB0:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)444, cpu->gpr[0]);   /* stw r0,444(r6) */
label_80076EB4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)448);   /* lwz r0,448(r5) */
label_80076EB8:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)448, cpu->gpr[0]);   /* stw r0,448(r6) */
label_80076EBC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)452);   /* lwz r0,452(r5) */
label_80076EC0:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)452, cpu->gpr[0]);   /* stw r0,452(r6) */
label_80076EC4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)456);   /* lwz r0,456(r5) */
label_80076EC8:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)456, cpu->gpr[0]);   /* stw r0,456(r6) */
label_80076ECC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)460);   /* lwz r0,460(r5) */
label_80076ED0:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)460, cpu->gpr[0]);   /* stw r0,460(r6) */
label_80076ED4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)464);   /* lwz r0,464(r5) */
label_80076ED8:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)464, cpu->gpr[0]);   /* stw r0,464(r6) */
label_80076EDC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)468);   /* lwz r0,468(r5) */
label_80076EE0:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)468, cpu->gpr[0]);   /* stw r0,468(r6) */
label_80076EE4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)472);   /* lwz r0,472(r5) */
label_80076EE8:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)472, cpu->gpr[0]);   /* stw r0,472(r6) */
label_80076EEC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)476);   /* lwz r0,476(r5) */
label_80076EF0:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)476, cpu->gpr[0]);   /* stw r0,476(r6) */
label_80076EF4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)480);   /* lwz r0,480(r5) */
label_80076EF8:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)480, cpu->gpr[0]);   /* stw r0,480(r6) */
label_80076EFC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)484);   /* lwz r0,484(r5) */
label_80076F00:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)484, cpu->gpr[0]);   /* stw r0,484(r6) */
label_80076F04:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)488);   /* lwz r0,488(r5) */
label_80076F08:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)488, cpu->gpr[0]);   /* stw r0,488(r6) */
label_80076F0C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)492);   /* lwz r0,492(r5) */
label_80076F10:;
    cpu->gpr[5] = cpu->gpr[5] + 64u;   /* addi r5,r5,64 */
label_80076F14:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)492, cpu->gpr[0]);   /* stw r0,492(r6) */
label_80076F18:;
    cpu->gpr[6] = cpu->gpr[6] + 64u;   /* addi r6,r6,64 */
label_80076F1C:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80076E90u;   /* loop yield: hand the head back */
        goto label_80076E90;
    }   /* 16, 0, 0x80076E90 */
label_80076F20:;
    cpu->downcount -= 15u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[4], 3) & 0xFFFFFFF8u;   /* rlwinm r0, r4, 3, 0, 28 */
label_80076F24:;
    cpu->gpr[5] = cpu->gpr[30] + cpu->gpr[0];   /* add r5, r30, r0 */
label_80076F28:;
    cpu->gpr[4] = cpu->gpr[3] + cpu->gpr[0];   /* add r4, r3, r0 */
label_80076F2C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)432);   /* lwz r0,432(r5) */
label_80076F30:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)432, cpu->gpr[0]);   /* stw r0,432(r4) */
label_80076F34:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)436);   /* lwz r0,436(r5) */
label_80076F38:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)436, cpu->gpr[0]);   /* stw r0,436(r4) */
label_80076F3C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)440);   /* lwz r0,440(r5) */
label_80076F40:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)440, cpu->gpr[0]);   /* stw r0,440(r4) */
label_80076F44:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)444);   /* lwz r0,444(r5) */
label_80076F48:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)444, cpu->gpr[0]);   /* stw r0,444(r4) */
label_80076F4C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)448);   /* lwz r0,448(r5) */
label_80076F50:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)448, cpu->gpr[0]);   /* stw r0,448(r4) */
label_80076F54:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)452);   /* lwz r0,452(r5) */
label_80076F58:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)452, cpu->gpr[0]);   /* stw r0,452(r4) */
label_80076F5C:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[4] = tls_rotl32(cpu->gpr[31], 3) & 0xFFFFFFF8u;   /* rlwinm r4, r31, 3, 0, 28 */
label_80076F60:;
    cpu->gpr[0] = 1u;   /* li r0,1 */
label_80076F64:;
    cpu->gpr[4] = cpu->gpr[29] + cpu->gpr[4];   /* add r4, r29, r4 */
label_80076F68:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)224, cpu->gpr[3]);   /* stw r3,224(r4) */
label_80076F6C:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_80076F70:;
    mem_write32(cpu, cpu->gpr[4] + (u32)(s32)228, cpu->gpr[0]);   /* stw r0,228(r4) */
label_80076F74:;
    cpu->downcount -= 16u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)12; for (u32 k = 27u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 27u)); }   /* lmw r27, 12(r1) */
label_80076F78:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
label_80076F7C:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_80076F80:;
    cpu->gpr[1] = cpu->gpr[1] + 32u;   /* addi r1,r1,32 */
label_80076F84:;
    return cpu->lr;   /* blr */
}
