/* Port of fn_800748D8 (0x800748D8, game_sequence.c) - 12 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 5 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x800748D8  tls_native_fn_800748D8  pc  none  0x80695EAC  0x800748EC
// PORT-ROW: 0x800749A0  tls_native_fn_800749A0  pc  none  0x800D5E18  0x80074A04
// PORT-ROW: 0x80074A04  tls_native_fn_80074A04  pc  none  0x805F89F0  0x80074A14
// PORT-ROW: 0x80074A14  tls_native_fn_80074A14  pc  none  0x805F89F0  0x80074A24
// PORT-ROW: 0x80074A24  tls_native_fn_80074A24  pc  none  0x80618420  0x80074A34
// PORT-ROW: 0x80074AA4  tls_native_fn_80074AA4  pc  none  0x80617460  0x80074AC0
// PORT-ROW: 0x80074AC0  tls_native_fn_80074AC0  pc  none  0x806176F0  0x80074AD0
// PORT-ROW: 0x80074AD0  tls_native_fn_80074AD0  pc  none  0x80617220  0x80074AD8
// PORT-ROW: 0x80074AD8  tls_native_fn_80074AD8  pc  none  0x80617420  0x80074AF0
// PORT-ROW: 0x80074AF0  tls_native_fn_80074AF0  pc  none  0x806174C0  0x80074B0C
// PORT-ROW: 0x80074B0C  tls_native_fn_80074B0C  pc  none  0x80695EF8  0x80074B14
// PORT-ROW: 0x80074B14  tls_native_fn_80074B14  pc  none  ret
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

u32 tls_native_fn_800748D8(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-176; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -176(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)180, cpu->gpr[0]);   /* stw r0,180(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 176u;   /* addi r11,r1,176 */
    cpu->lr = 0x800748ECu;
    return 0x80695EACu;
}

u32 tls_native_fn_800749A0(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31536);   /* lfs f1,-31536(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 104u;   /* addi r3,r1,104 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31532);   /* lfs f0,-31532(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31504);   /* lfs f5,-31504(r2) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)148, (f32)cpu->fpr[1]);   /* stfs f1,148(r1) */
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r29,-26380(r13) */
    cpu->fpr[7] = cpu->fpr[5];   /* fmr f7, f5 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)140, (f32)cpu->fpr[1]);   /* stfs f1,140(r1) */
    cpu->fpr[8] = cpu->fpr[5];   /* fmr f8, f5 */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-31492);   /* lfs f6,-31492(r2) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)136, (f32)cpu->fpr[1]);   /* stfs f1,136(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)132, (f32)cpu->fpr[1]);   /* stfs f1,132(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)128, (f32)cpu->fpr[1]);   /* stfs f1,128(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)120, (f32)cpu->fpr[1]);   /* stfs f1,120(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)116, (f32)cpu->fpr[1]);   /* stfs f1,116(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)112, (f32)cpu->fpr[1]);   /* stfs f1,112(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)108, (f32)cpu->fpr[1]);   /* stfs f1,108(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)144, (f32)cpu->fpr[0]);   /* stfs f0,144(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)124, (f32)cpu->fpr[0]);   /* stfs f0,124(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)104, (f32)cpu->fpr[0]);   /* stfs f0,104(r1) */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)864);   /* lfs f4,864(r29) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)860);   /* lfs f3,860(r29) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)856);   /* lfs f2,856(r29) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)852);   /* lfs f1,852(r29) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->lr = 0x80074A04u;
    return 0x800D5E18u;
}

u32 tls_native_fn_80074A04(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[29] + 880u;   /* addi r3,r29,880 */
    cpu->gpr[4] = cpu->gpr[29] + 468u;   /* addi r4,r29,468 */
    cpu->gpr[5] = cpu->gpr[1] + 8u;   /* addi r5,r1,8 */
    cpu->lr = 0x80074A14u;
    return 0x805F89F0u;
}

u32 tls_native_fn_80074A14(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 104u;   /* addi r3,r1,104 */
    cpu->gpr[4] = cpu->gpr[1] + 8u;   /* addi r4,r1,8 */
    cpu->gpr[5] = cpu->gpr[1] + 56u;   /* addi r5,r1,56 */
    cpu->lr = 0x80074A24u;
    return 0x805F89F0u;
}

u32 tls_native_fn_80074A24(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[27];   /* or r4, r27, r27 */
    cpu->gpr[3] = cpu->gpr[1] + 56u;   /* addi r3,r1,56 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80074A34u;
    return 0x80618420u;
}

u32 tls_native_fn_80074AA4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x80074AC0u;
    return 0x80617460u;
}

u32 tls_native_fn_80074AC0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80074AD0u;
    return 0x806176F0u;
}

u32 tls_native_fn_80074AD0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->lr = 0x80074AD8u;
    return 0x80617220u;
}

u32 tls_native_fn_80074AD8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = 7u;   /* li r4,7 */
    cpu->gpr[5] = 7u;   /* li r5,7 */
    cpu->gpr[6] = 7u;   /* li r6,7 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x80074AF0u;
    return 0x80617420u;
}

u32 tls_native_fn_80074AF0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31];   /* or r3, r31, r31 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x80074B0Cu;
    return 0x806174C0u;
}

u32 tls_native_fn_80074B0C(CPUState* cpu) {
    cpu->gpr[11] = cpu->gpr[1] + 176u;   /* addi r11,r1,176 */
    cpu->lr = 0x80074B14u;
    return 0x80695EF8u;
}

u32 tls_native_fn_80074B14(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)180);   /* lwz r0,180(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 176u;   /* addi r1,r1,176 */
    return cpu->lr;   /* blr */
}
