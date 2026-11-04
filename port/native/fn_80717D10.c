/* Port of fn_80717D10 (0x80717D10, game_net_sdk_057.c) - 9 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 6 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x80717D10  tls_native_fn_80717D10  pc  none  0x80695EAC  0x80717D24
// PORT-ROW: 0x80717D24  tls_native_fn_80717D24  pc  none  0x807187D0  0x80717D2C
// PORT-ROW: 0x80717D2C  tls_native_fn_80717D2C  pc  none  0x805F3130  0x80717D34
// PORT-ROW: 0x80717D44  tls_native_fn_80717D44  pc  none  0x805F3210  0x80717D4C
// PORT-ROW: 0x80717D80  tls_native_fn_80717D80  pc  none  0x80695420  0x80717D98
// PORT-ROW: 0x80717E40  tls_native_fn_80717E40  pc  none  0x807252A0  0x80717E54
// PORT-ROW: 0x80717E74  tls_native_fn_80717E74  pc  none  0x805F3210  0x80717E7C
// PORT-ROW: 0x80717E7C  tls_native_fn_80717E7C  pc  none  0x80695EF8  0x80717E84
// PORT-ROW: 0x80717E84  tls_native_fn_80717E84  pc  none  ret:52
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

u32 tls_native_fn_80717D10(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-48; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -48(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 48u;   /* addi r11,r1,48 */
    cpu->lr = 0x80717D24u;
    return 0x80695EACu;
}

u32 tls_native_fn_80717D24(CPUState* cpu) {
    cpu->gpr[31] = cpu->gpr[3];   /* or r31, r3, r3 */
    cpu->lr = 0x80717D2Cu;
    return 0x807187D0u;
}

u32 tls_native_fn_80717D2C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[3] + 852u;   /* addi r3,r3,852 */
    cpu->lr = 0x80717D34u;
    return 0x805F3130u;
}

u32 tls_native_fn_80717D44(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[3] + 852u;   /* addi r3,r3,852 */
    cpu->lr = 0x80717D4Cu;
    return 0x805F3210u;
}

u32 tls_native_fn_80717D80(CPUState* cpu) {
    cpu->gpr[4] = 0x80710000u;   /* lis r4,-32655 */
    cpu->gpr[5] = 0x80860000u;   /* lis r5,-32634 */
    cpu->gpr[4] = cpu->gpr[4] + 32416u;   /* addi r4,r4,32416 */
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[5] = cpu->gpr[5] + 12992u;   /* addi r5,r5,12992 */
    cpu->lr = 0x80717D98u;
    return 0x80695420u;
}

u32 tls_native_fn_80717E40(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[30]);   /* stw r30,8(r1) */
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
    cpu->gpr[3] = cpu->gpr[31] + 12u;   /* addi r3,r31,12 */
    cpu->gpr[4] = cpu->gpr[1] + 8u;   /* addi r4,r1,8 */
    cpu->lr = 0x80717E54u;
    return 0x807252A0u;
}

u32 tls_native_fn_80717E74(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[3] + 852u;   /* addi r3,r3,852 */
    cpu->lr = 0x80717E7Cu;
    return 0x805F3210u;
}

u32 tls_native_fn_80717E7C(CPUState* cpu) {
    cpu->gpr[11] = cpu->gpr[1] + 48u;   /* addi r11,r1,48 */
    cpu->lr = 0x80717E84u;
    return 0x80695EF8u;
}

u32 tls_native_fn_80717E84(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)52);   /* lwz r0,52(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 48u;   /* addi r1,r1,48 */
    return cpu->lr;   /* blr */
}
