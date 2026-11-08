/* Port of fn_804DF4BC (0x804DF4BC, game_flow_chapter_intro.c) - 4 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 1 pieces are REFUSED rather than approximated. A piece that contains a branch is emitted as a
 * REGION (5c.46 AP-DH): the whole instruction set every path reaches, rendered as C control flow,
 * with each exit the body's own hand-over - so one row covers a piece that can end at any one of
 * several calls, or at a call on one path and its own return on another.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x804DF4BC  tls_native_fn_804DF4BC  pc  none  0x80695EA0	0x804DF4D0   # piece 0
// PORT-ROW: 0x804DF4D0  tls_native_fn_804DF4D0  pc  none   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x804E061C  tls_native_fn_804E061C  pc  none  yield:0x804E0628,selfdc   # piece 3 (returns cpu->lr)
// PORT-ROW: 0x804E0688  tls_native_fn_804E0688  pc  none  ret:52   # piece 4 (returns the caller's lr from r1+52 - 4 columns?)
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

u32 tls_native_fn_804DF4BC(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-48; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -48(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 48u;   /* addi r11,r1,48 */
    cpu->lr = 0x804DF4D0u;
    return 0x80695EA0u;
}

u32 tls_native_fn_804DF4D0(CPUState* cpu) {
    goto label_804DF4D0;   /* the region is a graph: enter at the row's pc */
label_804DF4D0:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_804DF4D4:;
    mem_write32(cpu, cpu->gpr[3] + (u32)(s32)11144, cpu->gpr[4]);   /* stw r4,11144(r3) */
label_804DF4D8:;
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
label_804DF4DC:;
    cpu->gpr[9] = 0u;   /* li r9,0 */
label_804DF4E0:;
    cpu->gpr[12] = 160u;   /* li r12,160 */
label_804DF4E4:;
    cpu->gpr[10] = 20u;   /* li r10,20 */
label_804DF4E8:;
    cpu->gpr[29] = 160u;   /* li r29,160 */
label_804DF4EC:;
    cpu->gpr[30] = 20u;   /* li r30,20 */
label_804DF4F0:;
    cpu->gpr[27] = 160u;   /* li r27,160 */
label_804DF4F4:;
    cpu->gpr[28] = 20u;   /* li r28,20 */
label_804DF4F8:;
    cpu->gpr[0] = 160u;   /* li r0,160 */
label_804DF4FC:;
    cpu->gpr[26] = 20u;   /* li r26,20 */
label_804DF500:;
    return 0x804E05C4u;   /* b 0x804E05C4 */
}

u32 tls_native_fn_804E061C(CPUState* cpu) {
    goto label_804E061C;   /* the region is a graph: enter at the row's pc */
label_804E061C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_804E0620:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_804E0624:;
    goto label_804E0650;   /* b 0x804E0650 */
label_804E0628:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[6] = cpu->gpr[31] + cpu->gpr[4];   /* add r6, r31, r4 */
label_804E062C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)11356);   /* lwz r0,11356(r6) */
label_804E0630:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[0], 10) & 0x0000000Fu;   /* rlwinm r0, r0, 10, 28, 31 */
label_804E0634:;
    { u32 val_a = (u32)(cpu->gpr[0]); u32 val_b = (u32)(cpu->gpr[3]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmplw r0, r3 */
label_804E0638:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_804E0648;   /* 4, 2, 0x804E0648 */
label_804E063C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[6] + (u32)(s32)14564);   /* lwz r5,14564(r6) */
label_804E0640:;
    cpu->gpr[0] = cpu->gpr[5] + 1000u;   /* addi r0,r5,1000 */
label_804E0644:;
    mem_write32(cpu, cpu->gpr[6] + (u32)(s32)14564, cpu->gpr[0]);   /* stw r0,14564(r6) */
label_804E0648:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[7] = cpu->gpr[7] + 1u;   /* addi r7,r7,1 */
label_804E064C:;
    cpu->gpr[4] = cpu->gpr[4] + 3420u;   /* addi r4,r4,3420 */
label_804E0650:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)11144);   /* lwz r0,11144(r31) */
label_804E0654:;
    { s32 val_a = (s32)(cpu->gpr[7]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r7, r0 */
label_804E0658:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x804E0628u;   /* loop yield: hand the head back */
        goto label_804E0628;
    }   /* 12, 0, 0x804E0628 */
label_804E065C:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    cpu->gpr[0] = 0u;   /* li r0,0 */
label_804E0660:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)8, (u8)cpu->gpr[0]);   /* stb r0,8(r1) */
label_804E0664:;
    cpu->gpr[3] = cpu->gpr[31] + 11148u;   /* addi r3,r31,11148 */
label_804E0668:;
    cpu->gpr[5] = cpu->gpr[1] + 8u;   /* addi r5,r1,8 */
label_804E066C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[31] + (u32)(s32)11144);   /* lwz r0,11144(r31) */
label_804E0670:;
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 3420);   /* mulli r0, r0, 3420 */
label_804E0674:;
    cpu->gpr[4] = cpu->gpr[31] + cpu->gpr[0];   /* add r4, r31, r0 */
label_804E0678:;
    cpu->gpr[4] = cpu->gpr[4] + 11148u;   /* addi r4,r4,11148 */
label_804E067C:;
    cpu->lr = 0x804E0680u;   /* the chunk's bl sets lr before it can suspend */
    { s64 tls_cyc = 0;
      u32 tls_y = tls_native_guest_call_yield(cpu, 0x804E0698u, &tls_cyc);   /* in-block call 0x804E0698 */
      cpu->downcount -= tls_cyc;
      if (tls_y) return tls_y;   /* the callee SUSPENDED or LEFT its chunk: hand the pc it ended at over */ }
    if (tls_native_call_continuation(cpu, 0x804E0680u))
        return 0x804E0680u;   /* the callee RETURNED and the chunk's return_dispatch test ends the dispatch at the continuation */
label_804E0680:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[11] = cpu->gpr[1] + 48u;   /* addi r11,r1,48 */
label_804E0684:;
    cpu->lr = 0x804E0688u;   /* continuation of the call at 804E0684 */
    return 0x80695EECu;
}

u32 tls_native_fn_804E0688(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
    return cpu->lr;   /* blr */
}
