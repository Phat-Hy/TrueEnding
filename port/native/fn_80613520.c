/* Port of GXSetVtxAttrFmt (0x80613520, recomp/native/80613520_GXSetVtxAttrFmt.c) - 1 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80613520  tls_native_fn_80613520  pc  none  dyn   # piece 0 (indirect exit: the body returns the target it computes)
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

u32 tls_native_fn_80613520(CPUState* cpu) {
    goto label_80613520;   /* the region is a graph: enter at the row's pc */
label_80613520:;
    cpu->gpr[0] = cpu->gpr[4] + 4294967287u;   /* addi r0,r4,-9 */
label_80613524:;
    cpu->gpr[8] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r8,376(r2) */
label_80613528:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(16u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplwi r0, 0x0010 */
label_8061352C:;
    cpu->gpr[4] = tls_rotl32(cpu->gpr[3], 2) & 0xFFFFFFFCu;   /* rlwinm r4, r3, 2, 0, 29 */
label_80613530:;
    cpu->gpr[8] = cpu->gpr[8] + cpu->gpr[4];   /* add r8, r8, r4 */
label_80613534:;
    if ((cpu->cr & 0x40000000u) != 0u) goto label_80613690;   /* 12, 1, 0x80613690 */
label_80613538:;
    cpu->gpr[4] = 0x807B0000u;   /* lis r4,-32645 */
label_8061353C:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 2) & 0xFFFFFFFCu;   /* rlwinm r0, r0, 2, 0, 29 */
label_80613540:;
    cpu->gpr[4] = cpu->gpr[4] + 2080u;   /* addi r4,r4,2080 */
label_80613544:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[4] + cpu->gpr[0]);   /* lwzx r4, r4, r0 */
label_80613548:;
    cpu->ctr = cpu->gpr[4];   /* mtctr r4 */
label_8061354C:;
    return cpu->ctr & ~3u;   /* bctr: the target is DATA-DEPENDENT - the chassis dispatches it, and lr is untouched (no link) */
label_80613690:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)376);   /* lwz r5,376(r2) */
label_80613694:;
    cpu->gpr[0] = cpu->gpr[3] & 0x000000FFu;   /* rlwinm r0,r3,0,24,31 */
label_80613698:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_8061369C:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)1532);   /* lwz r4,1532(r5) */
label_806136A0:;
    { u32 sh = cpu->gpr[0] & 63u; cpu->gpr[0] = (sh > 31u) ? 0u : (cpu->gpr[3] << sh); }   /* slw r0, r3, r0 */
label_806136A4:;
    cpu->gpr[0] = cpu->gpr[0] & 0x000000FFu;   /* rlwinm r0,r0,0,24,31 */
label_806136A8:;
    cpu->gpr[3] = cpu->gpr[4] | 0x00000010u;   /* ori r3, r4, 0x0010 */
label_806136AC:;
    mem_write32(cpu, cpu->gpr[5] + (u32)(s32)1532, cpu->gpr[3]);   /* stw r3,1532(r5) */
label_806136B0:;
    cpu->gpr[3] = mem_read8(cpu, cpu->gpr[5] + (u32)(s32)1531);   /* lbz r3,1531(r5) */
label_806136B4:;
    cpu->gpr[0] = cpu->gpr[3] | cpu->gpr[0];   /* or r0, r3, r0 */
label_806136B8:;
    mem_write8(cpu, cpu->gpr[5] + (u32)(s32)1531, (u8)cpu->gpr[0]);   /* stb r0,1531(r5) */
label_806136BC:;
    return cpu->lr;   /* blr */
}
