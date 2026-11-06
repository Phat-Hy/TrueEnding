/* Port of fn_800ACCB8 (0x800ACCB8, game_pane.c) - 7 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 1 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x800ACCB8  tls_native_fn_800ACCB8  pc  none  0x80695EA8  0x800ACCCC
// PORT-ROW: 0x800ACF30  tls_native_fn_800ACF30  pc  none  0x800C0D4C  0x800ACF48
// PORT-ROW: 0x800ACF48  tls_native_fn_800ACF48  pc  none  0x805ED190  0x800ACF54
// PORT-ROW: 0x800ACF54  tls_native_fn_800ACF54  pc  none  0x80615FF0  0x800ACF88
// PORT-ROW: 0x800ACF88  tls_native_fn_800ACF88  pc  none  0x80616250  0x800ACFB0
// PORT-ROW: 0x800ACFB0  tls_native_fn_800ACFB0  pc  none  0x80695EF4  0x800ACFB8
// PORT-ROW: 0x800ACFB8  tls_native_fn_800ACFB8  pc  none  ret:68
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

u32 tls_native_fn_800ACCB8(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-64; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -64(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 64u;   /* addi r11,r1,64 */
    cpu->lr = 0x800ACCCCu;
    return 0x80695EA8u;
}

u32 tls_native_fn_800ACF30(CPUState* cpu) {
    cpu->gpr[26] = cpu->gpr[3];   /* or r26, r3, r3 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)104);   /* lwz r3,104(r27) */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 256u;   /* li r5,256 */
    cpu->gpr[6] = 256u;   /* li r6,256 */
    cpu->lr = 0x800ACF48u;
    return 0x800C0D4Cu;
}

u32 tls_native_fn_800ACF48(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)104);   /* lwz r3,104(r27) */
    cpu->gpr[4] = cpu->gpr[26];   /* or r4, r26, r26 */
    cpu->lr = 0x800ACF54u;
    return 0x805ED190u;
}

u32 tls_native_fn_800ACF54(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)108, cpu->gpr[31]);   /* stw r31,108(r27) */
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)112, cpu->gpr[30]);   /* stw r30,112(r27) */
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)116, cpu->gpr[29]);   /* stw r29,116(r27) */
    mem_write32(cpu, cpu->gpr[27] + (u32)(s32)120, cpu->gpr[28]);   /* stw r28,120(r27) */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)104);   /* lwz r4,104(r27) */
    cpu->gpr[3] = cpu->gpr[27] + 72u;   /* addi r3,r27,72 */
    cpu->gpr[5] = 256u;   /* li r5,256 */
    cpu->gpr[6] = 256u;   /* li r6,256 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[9] = 0u;   /* li r9,0 */
    cpu->gpr[10] = 0u;   /* li r10,0 */
    cpu->lr = 0x800ACF88u;
    return 0x80615FF0u;
}

u32 tls_native_fn_800ACF88(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30712);   /* lfs f1,-30712(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[27] + 72u;   /* addi r3,r27,72 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->fpr[2] = cpu->fpr[1];   /* fmr f2, f1 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->fpr[3] = cpu->fpr[1];   /* fmr f3, f1 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800ACFB0u;
    return 0x80616250u;
}

u32 tls_native_fn_800ACFB0(CPUState* cpu) {
    cpu->gpr[11] = cpu->gpr[1] + 64u;   /* addi r11,r1,64 */
    cpu->lr = 0x800ACFB8u;
    return 0x80695EF4u;
}

u32 tls_native_fn_800ACFB8(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)68);   /* lwz r0,68(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 64u;   /* addi r1,r1,64 */
    return cpu->lr;   /* blr */
}
