/* Port of layout_drawPane (0x800A981C, game_layout.c) - 44 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 7 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x800A981C  tls_native_fn_800A981C  pc  none  0x80695EA4  0x800A9840
// PORT-ROW: 0x800A9894  tls_native_fn_800A9894  pc  none  0x80075F58  0x800A98AC
// PORT-ROW: 0x800A99B4  tls_native_fn_800A99B4  pc  none  0x806175F0  0x800A99C4
// PORT-ROW: 0x800A99C4  tls_native_fn_800A99C4  pc  none  0x806179E0  0x800A99CC
// PORT-ROW: 0x800A99CC  tls_native_fn_800A99CC  pc  none  0x80615D20  0x800A99D4
// PORT-ROW: 0x800A99D4  tls_native_fn_800A99D4  pc  none  0x80617200  0x800A99DC
// PORT-ROW: 0x800A99DC  tls_native_fn_800A99DC  pc  none  0x80615D50  0x800A99FC
// PORT-ROW: 0x800A99FC  tls_native_fn_800A99FC  pc  none  0x80613BB0  0x800A9A04
// PORT-ROW: 0x800A9A04  tls_native_fn_800A9A04  pc  none  0x80613960  0x800A9A20
// PORT-ROW: 0x800A9A20  tls_native_fn_800A9A20  pc  none  0x80613960  0x800A9A3C
// PORT-ROW: 0x800A9A3C  tls_native_fn_800A9A3C  pc  none  0x80613960  0x800A9A58
// PORT-ROW: 0x800A9A58  tls_native_fn_800A9A58  pc  none  0x80613960  0x800A9A74
// PORT-ROW: 0x800A9A74  tls_native_fn_800A9A74  pc  none  0x80613960  0x800A9A90
// PORT-ROW: 0x800A9B28  tls_native_fn_800A9B28  pc  none  0x805F90D0  0x800A9B4C
// PORT-ROW: 0x800A9B4C  tls_native_fn_800A9B4C  pc  none  0x805F90D0  0x800A9B70
// PORT-ROW: 0x800A9B70  tls_native_fn_800A9B70  pc  none  0x805F90D0  0x800A9B94
// PORT-ROW: 0x800A9B94  tls_native_fn_800A9B94  pc  none  0x80618420  0x800A9BA4
// PORT-ROW: 0x800A9BA4  tls_native_fn_800A9BA4  pc  none  0x80618420  0x800A9BB4
// PORT-ROW: 0x800A9BB4  tls_native_fn_800A9BB4  pc  none  0x80618420  0x800A9BC4
// PORT-ROW: 0x800A9BC4  tls_native_fn_800A9BC4  pc  none  0x80618420  0x800A9BD4
// PORT-ROW: 0x800A9BD4  tls_native_fn_800A9BD4  pc  none  0x80618420  0x800A9BE4
// PORT-ROW: 0x800A9C44  tls_native_fn_800A9C44  pc  none  0x805F90D0  0x800A9C68
// PORT-ROW: 0x800A9C68  tls_native_fn_800A9C68  pc  none  0x805F90D0  0x800A9C88
// PORT-ROW: 0x800A9C88  tls_native_fn_800A9C88  pc  none  0x805F90D0  0x800A9CAC
// PORT-ROW: 0x800A9CAC  tls_native_fn_800A9CAC  pc  none  0x80618420  0x800A9CBC
// PORT-ROW: 0x800A9CBC  tls_native_fn_800A9CBC  pc  none  0x80618420  0x800A9CCC
// PORT-ROW: 0x800A9CCC  tls_native_fn_800A9CCC  pc  none  0x80618420  0x800A9CDC
// PORT-ROW: 0x800A9CDC  tls_native_fn_800A9CDC  pc  none  0x80618420  0x800A9CEC
// PORT-ROW: 0x800A9CEC  tls_native_fn_800A9CEC  pc  none  0x80618420  0x800A9CFC
// PORT-ROW: 0x800A9CFC  tls_native_fn_800A9CFC  pc  none  0x800763FC  0x800A9D0C
// PORT-ROW: 0x800A9D0C  tls_native_fn_800A9D0C  pc  none  0x80617730  0x800A9D24
// PORT-ROW: 0x800A9D68  tls_native_fn_800A9D68  pc  none  0x80617650  0x800A9D74
// PORT-ROW: 0x800A9D74  tls_native_fn_800A9D74  pc  none  0x80617460  0x800A9D98
// PORT-ROW: 0x800A9D98  tls_native_fn_800A9D98  pc  none  0x806176F0  0x800A9DA8
// PORT-ROW: 0x800A9DA8  tls_native_fn_800A9DA8  pc  none  0x80617880  0x800A9DBC
// PORT-ROW: 0x800A9DBC  tls_native_fn_800A9DBC  pc  none  0x80617220  0x800A9DC4
// PORT-ROW: 0x800A9DE8  tls_native_fn_800A9DE8  pc  none  0x800BFB70  0x800A9DF0
// PORT-ROW: 0x800A9DF0  tls_native_fn_800A9DF0  pc  none  0x80614CC0  0x800A9E04
// PORT-ROW: 0x800A9E04  tls_native_fn_800A9E04  pc  none  0x80614D30  0x800A9E18
// PORT-ROW: 0x800A9E18  tls_native_fn_800A9E18  pc  none  0x80615560  0x800A9E24
// PORT-ROW: 0x800A9E24  tls_native_fn_800A9E24  pc  none  0x80614190  0x800A9E28
// PORT-ROW: 0x800A9E28  tls_native_fn_800A9E28  pc  none  0x806167B0  0x800A9E2C
// PORT-ROW: 0x800A9E2C  tls_native_fn_800A9E2C  pc  none  0x80695EF0  0x800A9E44
// PORT-ROW: 0x800A9E44  tls_native_fn_800A9E44  pc  none  ret:772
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

u32 tls_native_fn_800A981C(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-768; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -768(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)772, cpu->gpr[0]);   /* stw r0,772(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 736u;   /* addi r11,r1,736 */
    ppc_fp_available_inline(cpu, 0x800A982C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)752, cpu->fpr[31]);   /* stfd f31,752(r1) */
    ppc_fp_available_inline(cpu, 0x800A9830);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)760, false, 0u, false, 0x800A9830u);   /* psq_st f31, 760(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A9834);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)736, cpu->fpr[30]);   /* stfd f30,736(r1) */
    ppc_fp_available_inline(cpu, 0x800A9838);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)744, false, 0u, false, 0x800A9838u);   /* psq_st f30, 744(r1), 0, 0 */
    cpu->lr = 0x800A9840u;
    return 0x80695EA4u;
}

u32 tls_native_fn_800A9894(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->gpr[6] = cpu->gpr[28];   /* or r6, r28, r28 */
    cpu->gpr[7] = cpu->gpr[29];   /* or r7, r29, r29 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800A98ACu;
    return 0x80075F58u;
}

u32 tls_native_fn_800A99B4(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[25]);   /* stw r25,8(r1) */
    cpu->gpr[4] = cpu->gpr[1] + 8u;   /* addi r4,r1,8 */
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800A99C4u;
    return 0x806175F0u;
}

u32 tls_native_fn_800A99C4(CPUState* cpu) {
    cpu->gpr[3] = 5u;   /* li r3,5 */
    cpu->lr = 0x800A99CCu;
    return 0x806179E0u;
}

u32 tls_native_fn_800A99CC(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800A99D4u;
    return 0x80615D20u;
}

u32 tls_native_fn_800A99D4(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x800A99DCu;
    return 0x80617200u;
}

u32 tls_native_fn_800A99DC(CPUState* cpu) {
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 1u;   /* li r6,1 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[9] = 2u;   /* li r9,2 */
    cpu->lr = 0x800A99FCu;
    return 0x80615D50u;
}

u32 tls_native_fn_800A99FC(CPUState* cpu) {
    cpu->gpr[3] = 5u;   /* li r3,5 */
    cpu->lr = 0x800A9A04u;
    return 0x80613BB0u;
}

u32 tls_native_fn_800A9A04(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 30u;   /* li r6,30 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800A9A20u;
    return 0x80613960u;
}

u32 tls_native_fn_800A9A20(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 33u;   /* li r6,33 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800A9A3Cu;
    return 0x80613960u;
}

u32 tls_native_fn_800A9A3C(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 36u;   /* li r6,36 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800A9A58u;
    return 0x80613960u;
}

u32 tls_native_fn_800A9A58(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 39u;   /* li r6,39 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800A9A74u;
    return 0x80613960u;
}

u32 tls_native_fn_800A9A74(CPUState* cpu) {
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 42u;   /* li r6,42 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800A9A90u;
    return 0x80613960u;
}

u32 tls_native_fn_800A9B28(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30828);   /* lfs f0,-30828(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 496u;   /* addi r3,r1,496 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30840);   /* lfs f3,-30840(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 1u, 0u, 30u);   /* fmuls f1, f0, f30 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)104, (f32)cpu->fpr[3]);   /* stfs f3,104(r1) */
    ppc_fmuls(cpu, 2u, 0u, 31u);   /* fmuls f2, f0, f31 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)96, (f32)cpu->fpr[1]);   /* stfs f1,96(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)100, (f32)cpu->fpr[2]);   /* stfs f2,100(r1) */
    cpu->lr = 0x800A9B4Cu;
    return 0x805F90D0u;
}

u32 tls_native_fn_800A9B4C(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30824);   /* lfs f0,-30824(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 448u;   /* addi r3,r1,448 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30840);   /* lfs f3,-30840(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 1u, 0u, 30u);   /* fmuls f1, f0, f30 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)92, (f32)cpu->fpr[3]);   /* stfs f3,92(r1) */
    ppc_fmuls(cpu, 2u, 0u, 31u);   /* fmuls f2, f0, f31 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)84, (f32)cpu->fpr[1]);   /* stfs f1,84(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)88, (f32)cpu->fpr[2]);   /* stfs f2,88(r1) */
    cpu->lr = 0x800A9B70u;
    return 0x805F90D0u;
}

u32 tls_native_fn_800A9B70(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30820);   /* lfs f0,-30820(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 400u;   /* addi r3,r1,400 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30840);   /* lfs f3,-30840(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 1u, 0u, 30u);   /* fmuls f1, f0, f30 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)80, (f32)cpu->fpr[3]);   /* stfs f3,80(r1) */
    ppc_fmuls(cpu, 2u, 0u, 31u);   /* fmuls f2, f0, f31 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)72, (f32)cpu->fpr[1]);   /* stfs f1,72(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)76, (f32)cpu->fpr[2]);   /* stfs f2,76(r1) */
    cpu->lr = 0x800A9B94u;
    return 0x805F90D0u;
}

u32 tls_native_fn_800A9B94(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 592u;   /* addi r3,r1,592 */
    cpu->gpr[4] = 30u;   /* li r4,30 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800A9BA4u;
    return 0x80618420u;
}

u32 tls_native_fn_800A9BA4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 544u;   /* addi r3,r1,544 */
    cpu->gpr[4] = 33u;   /* li r4,33 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800A9BB4u;
    return 0x80618420u;
}

u32 tls_native_fn_800A9BB4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 496u;   /* addi r3,r1,496 */
    cpu->gpr[4] = 36u;   /* li r4,36 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800A9BC4u;
    return 0x80618420u;
}

u32 tls_native_fn_800A9BC4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 448u;   /* addi r3,r1,448 */
    cpu->gpr[4] = 39u;   /* li r4,39 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800A9BD4u;
    return 0x80618420u;
}

u32 tls_native_fn_800A9BD4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 400u;   /* addi r3,r1,400 */
    cpu->gpr[4] = 42u;   /* li r4,42 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800A9BE4u;
    return 0x80618420u;
}

u32 tls_native_fn_800A9C44(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30816);   /* lfs f0,-30816(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 256u;   /* addi r3,r1,256 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30840);   /* lfs f3,-30840(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 1u, 0u, 30u);   /* fmuls f1, f0, f30 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)56, (f32)cpu->fpr[3]);   /* stfs f3,56(r1) */
    ppc_fmuls(cpu, 2u, 0u, 31u);   /* fmuls f2, f0, f31 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[1]);   /* stfs f1,48(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[2]);   /* stfs f2,52(r1) */
    cpu->lr = 0x800A9C68u;
    return 0x805F90D0u;
}

u32 tls_native_fn_800A9C68(CPUState* cpu) {
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30840);   /* lfs f3,-30840(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->fpr[1] = cpu->fpr[30];   /* fmr f1, f30 */
    cpu->fpr[2] = cpu->fpr[31];   /* fmr f2, f31 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[30]);   /* stfs f30,36(r1) */
    cpu->gpr[3] = cpu->gpr[1] + 208u;   /* addi r3,r1,208 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[31]);   /* stfs f31,40(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[3]);   /* stfs f3,44(r1) */
    cpu->lr = 0x800A9C88u;
    return 0x805F90D0u;
}

u32 tls_native_fn_800A9C88(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30828);   /* lfs f0,-30828(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 160u;   /* addi r3,r1,160 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30840);   /* lfs f3,-30840(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 1u, 0u, 30u);   /* fmuls f1, f0, f30 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[3]);   /* stfs f3,32(r1) */
    ppc_fmuls(cpu, 2u, 0u, 31u);   /* fmuls f2, f0, f31 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)24, (f32)cpu->fpr[1]);   /* stfs f1,24(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[2]);   /* stfs f2,28(r1) */
    cpu->lr = 0x800A9CACu;
    return 0x805F90D0u;
}

u32 tls_native_fn_800A9CAC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 352u;   /* addi r3,r1,352 */
    cpu->gpr[4] = 30u;   /* li r4,30 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800A9CBCu;
    return 0x80618420u;
}

u32 tls_native_fn_800A9CBC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 304u;   /* addi r3,r1,304 */
    cpu->gpr[4] = 33u;   /* li r4,33 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800A9CCCu;
    return 0x80618420u;
}

u32 tls_native_fn_800A9CCC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 256u;   /* addi r3,r1,256 */
    cpu->gpr[4] = 36u;   /* li r4,36 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800A9CDCu;
    return 0x80618420u;
}

u32 tls_native_fn_800A9CDC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 208u;   /* addi r3,r1,208 */
    cpu->gpr[4] = 39u;   /* li r4,39 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800A9CECu;
    return 0x80618420u;
}

u32 tls_native_fn_800A9CEC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 160u;   /* addi r3,r1,160 */
    cpu->gpr[4] = 42u;   /* li r4,42 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800A9CFCu;
    return 0x80618420u;
}

u32 tls_native_fn_800A9CFC(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->gpr[4] = cpu->gpr[26];   /* or r4, r26, r26 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800A9D0Cu;
    return 0x800763FCu;
}

u32 tls_native_fn_800A9D0C(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 2u;   /* li r6,2 */
    cpu->gpr[7] = 3u;   /* li r7,3 */
    cpu->lr = 0x800A9D24u;
    return 0x80617730u;
}

u32 tls_native_fn_800A9D68(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[25] + (u32)(s32)0);   /* lwz r4,0(r25) */
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->lr = 0x800A9D74u;
    return 0x80617650u;
}

u32 tls_native_fn_800A9D74(CPUState* cpu) {
    cpu->gpr[0] = cpu->gpr[26] + 4294967292u;   /* addi r0,r26,-4 */
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[0] = cpu->gpr[0] ? (u32)__builtin_clz(cpu->gpr[0]) : 32u;   /* cntlzw r0, r0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[7] = tls_rotl32(cpu->gpr[0], 27) & 0x000000FFu;   /* rlwinm r7, r0, 27, 24, 31 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800A9D98u;
    return 0x80617460u;
}

u32 tls_native_fn_800A9D98(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800A9DA8u;
    return 0x806176F0u;
}

u32 tls_native_fn_800A9DA8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[4] = cpu->gpr[26];   /* or r4, r26, r26 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800A9DBCu;
    return 0x80617880u;
}

u32 tls_native_fn_800A9DBC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->lr = 0x800A9DC4u;
    return 0x80617220u;
}

u32 tls_native_fn_800A9DE8(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
    cpu->lr = 0x800A9DF0u;
    return 0x800BFB70u;
}

u32 tls_native_fn_800A9DF0(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[28] & 0x0000FFFFu;   /* rlwinm r5,r28,0,16,31 */
    cpu->gpr[6] = cpu->gpr[29] & 0x0000FFFFu;   /* rlwinm r6,r29,0,16,31 */
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800A9E04u;
    return 0x80614CC0u;
}

u32 tls_native_fn_800A9E04(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[30];   /* or r5, r30, r30 */
    cpu->gpr[3] = cpu->gpr[28] & 0x0000FFFFu;   /* rlwinm r3,r28,0,16,31 */
    cpu->gpr[4] = cpu->gpr[29] & 0x0000FFFFu;   /* rlwinm r4,r29,0,16,31 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->lr = 0x800A9E18u;
    return 0x80614D30u;
}

u32 tls_native_fn_800A9E18(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800A9E24u;
    return 0x80615560u;
}

u32 tls_native_fn_800A9E24(CPUState* cpu) {
    cpu->lr = 0x800A9E28u;
    return 0x80614190u;
}

u32 tls_native_fn_800A9E28(CPUState* cpu) {
    cpu->lr = 0x800A9E2Cu;
    return 0x806167B0u;
}

u32 tls_native_fn_800A9E2C(CPUState* cpu) {
    cpu->gpr[11] = cpu->gpr[1] + 736u;   /* addi r11,r1,736 */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)760, false, 0u, false, 0x800A9E30u);   /* psq_l f31, 760(r1), 0, 0 */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)752);   /* lfd f31,752(r1) */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)744, false, 0u, false, 0x800A9E38u);   /* psq_l f30, 744(r1), 0, 0 */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)736);   /* lfd f30,736(r1) */
    cpu->lr = 0x800A9E44u;
    return 0x80695EF0u;
}

u32 tls_native_fn_800A9E44(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)772);   /* lwz r0,772(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 768u;   /* addi r1,r1,768 */
    return cpu->lr;   /* blr */
}
