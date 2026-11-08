/* Port of fn_8004A600 (0x8004A600, recomp/native/8004A600_fn_8004A600.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8004A600  tls_native_fn_8004A600  pc  none  yield:0x8004A620   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_8004A600(CPUState* cpu) {
    goto label_8004A600;   /* the region is a graph: enter at the row's pc */
label_8004A600:;
    cpu->downcount -= 8u;   /* the chunk pays this on entry */
    cpu->gpr[9] = 0u;   /* li r9,0 */
label_8004A604:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[9]);   /* stw r9,0(r5) */
label_8004A608:;
    cpu->gpr[8] = 1u;   /* li r8,1 */
label_8004A60C:;
    cpu->gpr[10] = cpu->gpr[3] + 4u;   /* addi r10,r3,4 */
label_8004A610:;
    cpu->gpr[11] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)4);   /* lwz r11,4(r3) */
label_8004A614:;
    mem_write8(cpu, cpu->gpr[6] + (u32)(s32)0, (u8)cpu->gpr[8]);   /* stb r8,0(r6) */
label_8004A618:;
    mem_write8(cpu, cpu->gpr[7] + (u32)(s32)0, (u8)cpu->gpr[8]);   /* stb r8,0(r7) */
label_8004A61C:;
    goto label_8004A650;   /* b 0x8004A650 */
label_8004A620:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r3,0(r4) */
label_8004A624:;
    cpu->gpr[10] = cpu->gpr[11];   /* or r10, r11, r11 */
label_8004A628:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[11] + (u32)(s32)12);   /* lwz r0,12(r11) */
label_8004A62C:;
    { u32 val_a = (u32)(cpu->gpr[3]); u32 val_b = (u32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r3, r0 */
label_8004A630:;
    if ((cpu->cr & 0x80000000u) == 0u) goto label_8004A640;   /* 4, 0, 0x8004A640 */
label_8004A634:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[11] = mem_read32(cpu, cpu->gpr[11] + (u32)(s32)0);   /* lwz r11,0(r11) */
label_8004A638:;
    mem_write8(cpu, cpu->gpr[6] + (u32)(s32)0, (u8)cpu->gpr[8]);   /* stb r8,0(r6) */
label_8004A63C:;
    goto label_8004A650;   /* b 0x8004A650 */
label_8004A640:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)0, cpu->gpr[11]);   /* stw r11,0(r5) */
label_8004A644:;
    cpu->gpr[11] = mem_read32(cpu, cpu->gpr[11] + (u32)(s32)4);   /* lwz r11,4(r11) */
label_8004A648:;
    mem_write8(cpu, cpu->gpr[6] + (u32)(s32)0, (u8)cpu->gpr[9]);   /* stb r9,0(r6) */
label_8004A64C:;
    mem_write8(cpu, cpu->gpr[7] + (u32)(s32)0, (u8)cpu->gpr[9]);   /* stb r9,0(r7) */
label_8004A650:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[11]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r11, 0 */
label_8004A654:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x8004A620u;   /* loop yield: hand the head back */
        goto label_8004A620;
    }   /* 4, 2, 0x8004A620 */
label_8004A658:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[10];   /* or r3, r10, r10 */
label_8004A65C:;
    return cpu->lr;   /* blr */
}
