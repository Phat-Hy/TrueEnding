/* Port of fn_803C6D90 (0x803C6D90, recomp/native/803C6D90_fn_803C6D90.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x803C6D90  tls_native_fn_803C6D90  pc  none  yield:0x803C6DA8   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_803C6D90(CPUState* cpu) {
    goto label_803C6D90;   /* the region is a graph: enter at the row's pc */
label_803C6D90:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r0,0(r4) */
label_803C6D94:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_803C6D98:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_803C6D9C:;
    cpu->ctr = cpu->gpr[0];   /* mtctr r0 */
label_803C6DA0:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0000 */
label_803C6DA4:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_803C6DD0;   /* 4, 1, 0x803C6DD0 */
label_803C6DA8:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r6,4(r4) */
label_803C6DAC:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[6] + cpu->gpr[3]);   /* lwzx r0, r6, r3 */
label_803C6DB0:;
    { s32 val_a = (s32)(cpu->gpr[5]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r5, r0 */
label_803C6DB4:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_803C6DC4;   /* 4, 2, 0x803C6DC4 */
label_803C6DB8:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = tls_rotl32(cpu->gpr[7], 6) & 0xFFFFFFC0u;   /* rlwinm r0, r7, 6, 0, 25 */
label_803C6DBC:;
    cpu->gpr[3] = cpu->gpr[6] + cpu->gpr[0];   /* add r3, r6, r0 */
label_803C6DC0:;
    return cpu->lr;   /* blr */
label_803C6DC4:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[3] + 64u;   /* addi r3,r3,64 */
label_803C6DC8:;
    cpu->gpr[7] = cpu->gpr[7] + 1u;   /* addi r7,r7,1 */
label_803C6DCC:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x803C6DA8u;   /* loop yield: hand the head back */
        goto label_803C6DA8;
    }   /* 16, 0, 0x803C6DA8 */
label_803C6DD0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_803C6DD4:;
    return cpu->lr;   /* blr */
}
