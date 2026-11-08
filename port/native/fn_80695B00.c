/* Port of __ptmf_scall (0x80695B00, recomp/native/80695B00___ptmf_scall.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80695B00  tls_native_fn_80695B00  pc  none  dyn   # piece 0 (indirect exit: the body returns the target it computes)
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

u32 tls_native_fn_80695B00(CPUState* cpu) {
    goto label_80695B00;   /* the region is a graph: enter at the row's pc */
label_80695B00:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[12] + (u32)(s32)0);   /* lwz r0,0(r12) */
label_80695B04:;
    cpu->gpr[11] = mem_read32(cpu, cpu->gpr[12] + (u32)(s32)4);   /* lwz r11,4(r12) */
label_80695B08:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[12] + (u32)(s32)8);   /* lwz r12,8(r12) */
label_80695B0C:;
    cpu->gpr[3] = cpu->gpr[3] + cpu->gpr[0];   /* add r3, r3, r0 */
label_80695B10:;
    { s32 val_a = (s32)(cpu->gpr[11]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r11, 0 */
label_80695B14:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_80695B20;   /* 12, 0, 0x80695B20 */
label_80695B18:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[3] + cpu->gpr[12]);   /* lwzx r12, r3, r12 */
label_80695B1C:;
    cpu->gpr[12] = mem_read32(cpu, cpu->gpr[12] + cpu->gpr[11]);   /* lwzx r12, r12, r11 */
label_80695B20:;
    cpu->ctr = cpu->gpr[12];   /* mtctr r12 */
label_80695B24:;
    return cpu->ctr & ~3u;   /* bctr: the target is DATA-DEPENDENT - the chassis dispatches it, and lr is untouched (no link) */
}
