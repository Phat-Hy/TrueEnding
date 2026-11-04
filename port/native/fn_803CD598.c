/* Port of fn_803CD598 (0x803CD598, game_town_crowd_ai.c) - 8 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 9 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x803CD60C  tls_native_fn_803CD60C  pc  none  0x8005B3CC  0x803CD618
// PORT-ROW: 0x803CD618  tls_native_fn_803CD618  pc  none  0x80684600  0x803CD61C
// PORT-ROW: 0x803CD670  tls_native_fn_803CD670  pc  none  0x80686EA4  0x803CD674
// PORT-ROW: 0x803CD6BC  tls_native_fn_803CD6BC  pc  none  0x80686EA4  0x803CD6C0
// PORT-ROW: 0x803CD760  tls_native_fn_803CD760  pc  none  0x80686EA4  0x803CD764
// PORT-ROW: 0x803CD764  tls_native_fn_803CD764  pc  none  0x800844D8  0x803CD76C
// PORT-ROW: 0x803CD788  tls_native_fn_803CD788  pc  none  0x80686EA4  0x803CD78C
// PORT-ROW: 0x803CD904  tls_native_fn_803CD904  pc  none  ret:132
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

u32 tls_native_fn_803CD60C(CPUState* cpu) {
    cpu->gpr[19] = cpu->gpr[3] & 0x0000FFFFu;   /* rlwinm r19,r3,0,16,31 */
    cpu->gpr[3] = cpu->gpr[17];   /* or r3, r17, r17 */
    cpu->lr = 0x803CD618u;
    return 0x8005B3CCu;
}

u32 tls_native_fn_803CD618(CPUState* cpu) {
    cpu->lr = 0x803CD61Cu;
    return 0x80684600u;
}

u32 tls_native_fn_803CD670(CPUState* cpu) {
    cpu->lr = 0x803CD674u;
    return 0x80686EA4u;
}

u32 tls_native_fn_803CD6BC(CPUState* cpu) {
    cpu->lr = 0x803CD6C0u;
    return 0x80686EA4u;
}

u32 tls_native_fn_803CD760(CPUState* cpu) {
    cpu->lr = 0x803CD764u;
    return 0x80686EA4u;
}

u32 tls_native_fn_803CD764(CPUState* cpu) {
    cpu->gpr[3] = tls_rotl32(cpu->gpr[27], 2) & 0xFFFFFFFCu;   /* rlwinm r3, r27, 2, 0, 29 */
    cpu->lr = 0x803CD76Cu;
    return 0x800844D8u;
}

u32 tls_native_fn_803CD788(CPUState* cpu) {
    cpu->lr = 0x803CD78Cu;
    return 0x80686EA4u;
}

u32 tls_native_fn_803CD904(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)64; for (u32 k = 16u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 16u)); }   /* lmw r16, 64(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lwz r0,132(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 128u;   /* addi r1,r1,128 */
    return cpu->lr;   /* blr */
}
