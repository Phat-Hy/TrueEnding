/* Port of LCDisable (0x805ED3D0, recomp/native/805ED3D0_LCDisable.c) - 2 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x805ED3D0  tls_native_fn_805ED3D0  pc  none  yield:0x805ED3E0   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x805ED3E0  tls_native_fn_805ED3E0  pc  none  yield:0x805ED3DC,yield:0x805ED3E0   # piece 1 (returns cpu->lr)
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

u32 tls_native_fn_805ED3D0(CPUState* cpu) {
    goto label_805ED3D0;   /* the region is a graph: enter at the row's pc */
label_805ED3D0:;
    cpu->gpr[3] = 0xE0000000u;   /* lis r3,-8192 */
label_805ED3D4:;
    cpu->gpr[4] = 512u;   /* li r4,512 */
label_805ED3D8:;
    cpu->ctr = cpu->gpr[4];   /* mtctr r4 */
label_805ED3DC:;
    return 0x805ED3E0u;   /* dcbi: ppc_fallback_instruction - a NO-OP that ENDS the block; the chassis dispatches pc+4 */
}

u32 tls_native_fn_805ED3E0(CPUState* cpu) {
    goto label_805ED3E0;   /* the region is a graph: enter at the row's pc */
label_805ED3DC:;
    return 0x805ED3E0u;   /* dcbi: ppc_fallback_instruction - a NO-OP that ENDS the block; the chassis dispatches pc+4 */
label_805ED3E0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[3] + 32u;   /* addi r3,r3,32 */
label_805ED3E4:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x805ED3DCu;   /* loop yield: hand the head back */
        goto label_805ED3DC;
    }   /* 16, 0, 0x805ED3DC */
label_805ED3E8:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->hid2;   /* mfhid2 r4 */
label_805ED3EC:;
    cpu->gpr[4] = cpu->gpr[4] & 0xEFFFFFFFu;   /* rlwinm r4,r4,0,4,2 */
label_805ED3F0:;
    cpu->hid2 = cpu->gpr[4];   /* mthid2 r4 */
label_805ED3F4:;
    return cpu->lr;   /* blr */
}
