/* Port of fn_806136C0 (0x806136C0, recomp/native/806136C0_fn_806136C0.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x806136C0  tls_native_fn_806136C0  pc  none  yield:0x806136D8   # piece 0 (returns cpu->lr)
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

u32 tls_native_fn_806136C0(CPUState* cpu) {
    goto label_806136C0;   /* the region is a graph: enter at the row's pc */
label_806136C0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r6,376(r2) */
label_806136C4:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[3], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r3, 2, 0, 29 */
label_806136C8:;
    cpu->gpr[5] = 0x807B0000u;   /* lis r5,-32645 */
label_806136CC:;
    cpu->gpr[8] = cpu->gpr[6] + cpu->gpr[0];   /* add r8, r6, r0 */
label_806136D0:;
    goto label_8061384C;   /* b 0x8061384C */
label_806136D8:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r6,0(r4) */
label_806136DC:;
    cpu->gpr[7] = mem_read8(cpu, cpu->gpr[4] + (u32)(s32)12);   /* lbz r7,12(r4) */
label_806136E0:;
    cpu->gpr[0] = cpu->gpr[6] + 4294967287u;   /* addi r0,r6,-9 */
label_806136E4:;
    cpu->gpr[10] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)8);   /* lwz r10,8(r4) */
label_806136E8:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0010 */
label_806136EC:;
    cpu->gpr[9] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)4);   /* lwz r9,4(r4) */
label_806136F0:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80613848;   /* 12, 1, 0x80613848 */
label_806136F4:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[5] + 2148u;   /* addi r6,r5,2148 */
label_806136F8:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_806136FC:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[6] + cpu->gpr[0]);   /* lwzx r6, r6, r0 */
label_80613700:;
    cpu->ctr = cpu->gpr[6];   /* mtctr r6 */
label_80613704:;
    return cpu->ctr & ~3u;   /* bctr: the target is DATA-DEPENDENT - the chassis dispatches it, and lr is untouched (no link) */
label_80613848:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->gpr[4] + 16u;   /* addi r4,r4,16 */
label_8061384C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r0,0(r4) */
label_80613850:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(255u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 255 */
label_80613854:;
    if ((cpu->cr & 0x20000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x806136D8u;   /* loop yield: hand the head back */
        goto label_806136D8;
    }   /* 4, 2, 0x806136D8 */
label_80613858:;
    cpu->downcount -= 12u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r5,376(r2) */
label_8061385C:;
    cpu->gpr[0] = cpu->gpr[3] & 0x000000FFu;   /* rlwinm r0,r3,0,24,31 */
label_80613860:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_80613864:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)1532);   /* lwz r4,1532(r5) */
label_80613868:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_8061386C:;
    cpu->gpr[0] = cpu->gpr[0] & 0x000000FFu;   /* rlwinm r0,r0,0,24,31 */
label_80613870:;
    cpu->gpr[3] = cpu->gpr[4] | 0x00000010u;   /* ori r3, r4, 0x0010 */
label_80613874:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)1532, cpu->gpr[3]);   /* stw r3,1532(r5) */
label_80613878:;
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[5] + (u32)(s32)1531);   /* lbz r3,1531(r5) */
label_8061387C:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_80613880:;
    mem_write8(cpu, cpu->gpr[5] + (u32)(s32)1531, (u8)cpu->gpr[0]);   /* stb r0,1531(r5) */
label_80613884:;
    return cpu->lr;   /* blr */
}
