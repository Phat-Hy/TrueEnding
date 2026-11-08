/* Port of __construct_new_array (0x806958E0, recomp/native/806958E0___construct_new_array.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x806958E0  tls_native_fn_806958E0  pc  none  yield:0x80695928,yield:0x80695984   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_806958E0(CPUState* cpu) {
    goto label_806958E0;   /* the region is a graph: enter at the row's pc */
label_806958E0:;
    cpu->downcount -= 18u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-48; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -48(r1) */
label_806958E4:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_806958E8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
label_806958EC:;
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_806958F0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)44, cpu->gpr[31]);   /* stw r31,44(r1) */
label_806958F4:;
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
label_806958F8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)40, cpu->gpr[30]);   /* stw r30,40(r1) */
label_806958FC:;
    cpu->gpr[30] = cpu->gpr[7];   /* or r30, r7, r7 */
label_80695900:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)36, cpu->gpr[29]);   /* stw r29,36(r1) */
label_80695904:;
    cpu->gpr[29] = cpu->gpr[6];   /* or r29, r6, r6 */
label_80695908:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->gpr[28]);   /* stw r28,32(r1) */
label_8069590C:;
    cpu->gpr[28] = cpu->gpr[4];   /* or r28, r4, r4 */
label_80695910:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[3]);   /* stw r3,8(r1) */
label_80695914:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[6]);   /* stw r6,12(r1) */
label_80695918:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[7]);   /* stw r7,16(r1) */
label_8069591C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[5]);   /* stw r5,20(r1) */
label_80695920:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[0]);   /* stw r0,24(r1) */
label_80695924:;
    goto label_8069594C;   /* b 0x8069594C */
label_80695928:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[12] = cpu->gpr[28];   /* or r12, r28, r28 */
label_8069592C:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_80695930:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_80695934:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80695938:;
    cpu->lr = 0x8069593Cu;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_8069594C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r4,24(r1) */
label_80695950:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[30]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r30 */
label_80695954:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80695928u;   /* loop yield: hand the head back */
        goto label_80695928;
    }   /* 12, 0, 0x80695928 */
label_80695958:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)16);   /* lwz r0,16(r1) */
label_8069595C:;
    { u32 val_a = (u32)(cpu->gpr[4]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r4, r0 */
label_80695960:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_806959B8;   /* 4, 0, 0x806959B8 */
label_80695964:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r0,20(r1) */
label_80695968:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_8069596C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_806959B8;   /* 12, 2, 0x806959B8 */
label_80695970:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r0,12(r1) */
label_80695974:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r3,8(r1) */
label_80695978:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * (s32)cpu->gpr[4]);   /* mullw r0, r0, r4 */
label_8069597C:;
    cpu->gpr[31] = cpu->gpr[3] + cpu->gpr[0];   /* add r31, r3, r0 */
label_80695980:;
    goto label_806959AC;   /* b 0x806959AC */
label_80695984:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r0,12(r1) */
label_80695988:;
    cpu->gpr[4] = 4294967295u;   /* li r4,-1 */
label_8069598C:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lwz r12,20(r1) */
label_80695990:;
    cpu->gpr[31] = cpu->gpr[31] - cpu->gpr[0];   /* subf r31, r0, r31 */
label_80695994:;
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
label_80695998:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_8069599C:;
    cpu->lr = 0x806959A0u;   /* the chunk's bctrl link */
    return cpu->ctr & ~3u;   /* bctrl: the target is DATA-DEPENDENT - the chassis dispatches it */
label_806959AC:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r0,24(r1) */
label_806959B0:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_806959B4:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x80695984u;   /* loop yield: hand the head back */
        goto label_80695984;
    }   /* 4, 2, 0x80695984 */
label_806959B8:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
label_806959BC:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)44);   /* lwz r31,44(r1) */
label_806959C0:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lwz r30,40(r1) */
label_806959C4:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r29,36(r1) */
label_806959C8:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)32);   /* lwz r28,32(r1) */
label_806959CC:;
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
label_806959D0:;
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
label_806959D4:;
    return cpu->lr;   /* blr */
}
