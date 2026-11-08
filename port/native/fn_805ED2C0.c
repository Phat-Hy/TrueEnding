/* Port of fn_805ED2C0 (0x805ED2C0, recomp/native/805ED2C0_fn_805ED2C0.c) - 4 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x805ED2C0  tls_native_fn_805ED2C0  pc  none  yield:0x805ED2E0   # piece 0 (returns cpu->lr)
// PORT-ROW: 0x805ED2E0  tls_native_fn_805ED2E0  pc  none  yield:0x805ED2D8,yield:0x805ED2E0,yield:0x805ED330   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x805ED330  tls_native_fn_805ED330  pc  none  yield:0x805ED338   # piece 2 (returns cpu->lr)
// PORT-ROW: 0x805ED338  tls_native_fn_805ED338  pc  none  yield:0x805ED34C   # piece 3 (returns cpu->lr)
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

u32 tls_native_fn_805ED2C0(CPUState* cpu) {
    goto label_805ED2C0;   /* the region is a graph: enter at the row's pc */
label_805ED2C0:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[5] = cpu->msr;   /* mfmsr r5 */
label_805ED2C4:;
    cpu->gpr[5] = cpu->gpr[5] | 0x00001000u;   /* ori r5, r5, 0x1000 */
label_805ED2C8:;
    cpu->msr = cpu->gpr[5];   /* mtmsr r5 */
label_805ED2CC:;
    cpu->gpr[3] = 0x80000000u;   /* lis r3,-32768 */
label_805ED2D0:;
    cpu->gpr[4] = 1024u;   /* li r4,1024 */
label_805ED2D4:;
    cpu->ctr = cpu->gpr[4];   /* mtctr r4 */
label_805ED2D8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    (void)cpu;   /* dcbt 0, r3 - the chunk renders this as (void)ctx */
label_805ED2DC:;
    return 0x805ED2E0u;   /* dcbst: ppc_fallback_instruction - a NO-OP that ENDS the block; the chassis dispatches pc+4 */
}

u32 tls_native_fn_805ED2E0(CPUState* cpu) {
    goto label_805ED2E0;   /* the region is a graph: enter at the row's pc */
label_805ED2D8:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    (void)cpu;   /* dcbt 0, r3 - the chunk renders this as (void)ctx */
label_805ED2DC:;
    return 0x805ED2E0u;   /* dcbst: ppc_fallback_instruction - a NO-OP that ENDS the block; the chassis dispatches pc+4 */
label_805ED2E0:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[3] + 32u;   /* addi r3,r3,32 */
label_805ED2E4:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x805ED2D8u;   /* loop yield: hand the head back */
        goto label_805ED2D8;
    }   /* 16, 0, 0x805ED2D8 */
label_805ED2E8:;
    cpu->downcount -= 18u;   /* the chunk pays this on entry */
    cpu->gpr[4] = cpu->hid2;   /* mfhid2 r4 */
label_805ED2EC:;
    cpu->gpr[4] = cpu->gpr[4] | 0x100F0000u;   /* oris r4, r4, 0x100F */
label_805ED2F0:;
    cpu->hid2 = cpu->gpr[4];   /* mthid2 r4 */
label_805ED2F4:;
    /* nop */
label_805ED2F8:;
    /* nop */
label_805ED2FC:;
    /* nop */
label_805ED300:;
    /* nop */
label_805ED304:;
    /* nop */
label_805ED308:;
    /* nop */
label_805ED30C:;
    /* nop */
label_805ED310:;
    /* nop */
label_805ED314:;
    /* nop */
label_805ED318:;
    /* nop */
label_805ED31C:;
    /* nop */
label_805ED320:;
    /* nop */
label_805ED324:;
    cpu->gpr[3] = 0xE0000000u;   /* lis r3,-8192 */
label_805ED328:;
    cpu->gpr[3] = cpu->gpr[3] | 0x00000002u;   /* ori r3, r3, 0x0002 */
label_805ED32C:;
    return 0x805ED330u;   /* mtdbat3l: ppc_fallback_instruction - a NO-OP that ENDS the block; the chassis dispatches pc+4 */
}

u32 tls_native_fn_805ED330(CPUState* cpu) {
    goto label_805ED330;   /* the region is a graph: enter at the row's pc */
label_805ED330:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[3] = cpu->gpr[3] | 0x000001FEu;   /* ori r3, r3, 0x01FE */
label_805ED334:;
    return 0x805ED338u;   /* mtdbat3u: ppc_fallback_instruction - a NO-OP that ENDS the block; the chassis dispatches pc+4 */
}

u32 tls_native_fn_805ED338(CPUState* cpu) {
    goto label_805ED338;   /* the region is a graph: enter at the row's pc */
label_805ED338:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    ppc_memory_fence();   /* isync - the chunk calls the same core helper */
label_805ED33C:;
    cpu->gpr[3] = 0xE0000000u;   /* lis r3,-8192 */
label_805ED340:;
    cpu->gpr[6] = 512u;   /* li r6,512 */
label_805ED344:;
    cpu->ctr = cpu->gpr[6];   /* mtctr r6 */
label_805ED348:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_805ED34C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[6] + cpu->gpr[3];
      ppc_dcbz_l(cpu, ea, 0x805ED34Cu);
      if (cpu->exception) return 0x805ED34Cu; }   /* dcbz_l r6, r3 - the exception ends the block */
label_805ED350:;
    cpu->gpr[3] = cpu->gpr[3] + 32u;   /* addi r3,r3,32 */
label_805ED354:;
    if ((--cpu->ctr) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x805ED34Cu;   /* loop yield: hand the head back */
        goto label_805ED34C;
    }   /* 16, 0, 0x805ED34C */
label_805ED358:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    /* nop */
label_805ED35C:;
    /* nop */
label_805ED360:;
    /* nop */
label_805ED364:;
    /* nop */
label_805ED368:;
    /* nop */
label_805ED36C:;
    /* nop */
label_805ED370:;
    /* nop */
label_805ED374:;
    /* nop */
label_805ED378:;
    /* nop */
label_805ED37C:;
    /* nop */
label_805ED380:;
    /* nop */
label_805ED384:;
    /* nop */
label_805ED388:;
    return cpu->lr;   /* blr */
}
