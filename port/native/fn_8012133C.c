/* Port of fn_8012133C (0x8012133C, game_player_equip.c) - 14 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 21 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x8012133C  tls_native_fn_8012133C  pc  none  0x80695E78  0x801213A0
// PORT-ROW: 0x80121400  tls_native_fn_80121400  pc  none  0x80218218  0x8012140C
// PORT-ROW: 0x8012140C  tls_native_fn_8012140C  pc  none  0x800DC6B4  0x80121410
// PORT-ROW: 0x80121410  tls_native_fn_80121410  pc  none  0x80097D7C  0x8012142C
// PORT-ROW: 0x80121934  tls_native_fn_80121934  pc  none  0x805F93C0  0x80121954
// PORT-ROW: 0x80121954  tls_native_fn_80121954  pc  none  0x8023A8B4  0x801219E8
// PORT-ROW: 0x80121C3C  tls_native_fn_80121C3C  pc  none  0x800CB440  0x80121C48
// PORT-ROW: 0x80121C48  tls_native_fn_80121C48  pc  none  0x800CB3A0  0x80121C54
// PORT-ROW: 0x80121C6C  tls_native_fn_80121C6C  pc  none  0x805F93C0  0x80121C8C
// PORT-ROW: 0x80121C8C  tls_native_fn_80121C8C  pc  none  0x800C344C  0x80121CDC
// PORT-ROW: 0x80121CDC  tls_native_fn_80121CDC  pc  none  0x800CB440  0x80121CE8
// PORT-ROW: 0x80121CE8  tls_native_fn_80121CE8  pc  none  0x800CB3A0  0x80121CF4
// PORT-ROW: 0x80121D30  tls_native_fn_80121D30  pc  none  0x800CB3A0  0x80121D44
// PORT-ROW: 0x80121E04  tls_native_fn_80121E04  pc  none  ret:564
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

u32 tls_native_fn_8012133C(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-560; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -560(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)564, cpu->gpr[0]);   /* stw r0,564(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 400u;   /* addi r11,r1,400 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)544, cpu->fpr[31]);   /* stfd f31,544(r1) */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)552, false, 0u, false, 0x80121350u);   /* psq_st f31, 552(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)528, cpu->fpr[30]);   /* stfd f30,528(r1) */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)536, false, 0u, false, 0x80121358u);   /* psq_st f30, 536(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)512, cpu->fpr[29]);   /* stfd f29,512(r1) */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)520, false, 0u, false, 0x80121360u);   /* psq_st f29, 520(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)496, cpu->fpr[28]);   /* stfd f28,496(r1) */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)504, false, 0u, false, 0x80121368u);   /* psq_st f28, 504(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)480, cpu->fpr[27]);   /* stfd f27,480(r1) */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)488, false, 0u, false, 0x80121370u);   /* psq_st f27, 488(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)464, cpu->fpr[26]);   /* stfd f26,464(r1) */
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)472, false, 0u, false, 0x80121378u);   /* psq_st f26, 472(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)448, cpu->fpr[25]);   /* stfd f25,448(r1) */
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)456, false, 0u, false, 0x80121380u);   /* psq_st f25, 456(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)432, cpu->fpr[24]);   /* stfd f24,432(r1) */
    ppc_psq_store_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)440, false, 0u, false, 0x80121388u);   /* psq_st f24, 440(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)416, cpu->fpr[23]);   /* stfd f23,416(r1) */
    ppc_psq_store_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)424, false, 0u, false, 0x80121390u);   /* psq_st f23, 424(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)400, cpu->fpr[22]);   /* stfd f22,400(r1) */
    ppc_psq_store_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)408, false, 0u, false, 0x80121398u);   /* psq_st f22, 408(r1), 0, 0 */
    cpu->lr = 0x801213A0u;
    return 0x80695E78u;
}

u32 tls_native_fn_80121400(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)304, cpu->gpr[3]);   /* stw r3,304(r1) */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)4);   /* lwz r3,4(r15) */
    cpu->lr = 0x8012140Cu;
    return 0x80218218u;
}

u32 tls_native_fn_8012140C(CPUState* cpu) {
    cpu->lr = 0x80121410u;
    return 0x800DC6B4u;
}

u32 tls_native_fn_80121410(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)8);   /* lwz r4,8(r15) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)308, cpu->gpr[3]);   /* stw r3,308(r1) */
    cpu->gpr[3] = cpu->gpr[23];   /* or r3, r23, r23 */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[4] * 48);   /* mulli r0, r4, 48 */
    cpu->gpr[5] = cpu->gpr[23] + cpu->gpr[0];   /* add r5, r23, r0 */
    cpu->fpr[24] = (f64)tls_ldf32(cpu, cpu->gpr[5] + (u32)(s32)564);   /* lfs f24,564(r5) */
    cpu->ps1[24] = cpu->fpr[24];   /* lfs writes the paired-single half too */
    cpu->lr = 0x8012142Cu;
    return 0x80097D7Cu;
}

u32 tls_native_fn_80121934(CPUState* cpu) {
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[24] + (u32)(s32)20, false, 0u, false, 0x80121934u);   /* psq_l f1, 20(r24), 0, 0 */
    cpu->gpr[4] = cpu->gpr[26];   /* or r4, r26, r26 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)28);   /* lfs f2,28(r24) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[26];   /* or r5, r26, r26 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)104, (f32)cpu->fpr[2]);   /* stfs f2,104(r1) */
    cpu->gpr[3] = cpu->gpr[1] + 232u;   /* addi r3,r1,232 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[26] + (u32)(s32)0, false, 0u, false, 0x8012194Cu);   /* psq_st f1, 0(r26), 0, 0 */
    cpu->lr = 0x80121954u;
    return 0x805F93C0u;
}

u32 tls_native_fn_80121954(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)0);   /* lwz r4,0(r15) */
    cpu->gpr[8] = cpu->gpr[1] + 120u;   /* addi r8,r1,120 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)104);   /* lfs f0,104(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[7] = cpu->gpr[1] + 132u;   /* addi r7,r1,132 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)1328);   /* lfs f3,1328(r4) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->gpr[9] = cpu->gpr[1] + 40u;   /* addi r9,r1,40 */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)1324);   /* lfs f5,1324(r4) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    ppc_fadds(cpu, 6u, 3u, 0u);   /* fadds f6, f3, f0 */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)100);   /* lfs f4,100(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)1320);   /* lfs f3,1320(r4) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfs f0,96(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fadds(cpu, 4u, 5u, 4u);   /* fadds f4, f5, f4 */
    ppc_fadds(cpu, 0u, 3u, 0u);   /* fadds f0, f3, f0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)140, (f32)cpu->fpr[6]);   /* stfs f6,140(r1) */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25344);   /* lwz r3,-25344(r13) */
    cpu->gpr[10] = 4294967295u;   /* li r10,-1 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)136, (f32)cpu->fpr[4]);   /* stfs f4,136(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)132, (f32)cpu->fpr[0]);   /* stfs f0,132(r1) */
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)1332, false, 0u, false, 0x801219A4u);   /* psq_l f1, 1332(r4), 0, 0 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[4] + (u32)(s32)1340);   /* lfs f2,1340(r4) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[8];   /* or r4, r8, r8 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)128, (f32)cpu->fpr[2]);   /* stfs f2,128(r1) */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[4] + (u32)(s32)0, false, 0u, false, 0x801219B4u);   /* psq_st f1, 0(r4), 0, 0 */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)44);   /* lwz r0,44(r24) */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)32);   /* lfs f1,32(r24) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[16] + (u32)(s32)32);   /* lwz r4,32(r16) */
    cpu->gpr[0] = (u32)((s32)cpu->gpr[0] * 12);   /* mulli r0, r0, 12 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[29]);   /* stfs f29,40(r1) */
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[29]);   /* stfs f29,44(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[29]);   /* stfs f29,48(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[29]);   /* stfs f29,52(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[27]);   /* stw r27,8(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[28]);   /* stw r28,12(r1) */
    cpu->lr = 0x801219E8u;
    return 0x8023A8B4u;
}

u32 tls_native_fn_80121C3C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 32u;   /* addi r3,r1,32 */
    cpu->gpr[4] = cpu->gpr[1] + 28u;   /* addi r4,r1,28 */
    cpu->lr = 0x80121C48u;
    return 0x800CB440u;
}

u32 tls_native_fn_80121C48(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 28u;   /* addi r3,r1,28 */
    cpu->gpr[4] = 4294967295u;   /* li r4,-1 */
    cpu->lr = 0x80121C54u;
    return 0x800CB3A0u;
}

u32 tls_native_fn_80121C6C(CPUState* cpu) {
    ppc_psq_load_inline(cpu, 1u, cpu->gpr[24] + (u32)(s32)20, false, 0u, false, 0x80121C6Cu);   /* psq_l f1, 20(r24), 0, 0 */
    cpu->gpr[4] = cpu->gpr[25];   /* or r4, r25, r25 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)28);   /* lfs f2,28(r24) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[25];   /* or r5, r25, r25 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)116, (f32)cpu->fpr[2]);   /* stfs f2,116(r1) */
    cpu->gpr[3] = cpu->gpr[1] + 184u;   /* addi r3,r1,184 */
    ppc_psq_store_inline(cpu, 1u, cpu->gpr[25] + (u32)(s32)0, false, 0u, false, 0x80121C84u);   /* psq_st f1, 0(r25), 0, 0 */
    cpu->lr = 0x80121C8Cu;
    return 0x805F93C0u;
}

u32 tls_native_fn_80121C8C(CPUState* cpu) {
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[15] + (u32)(s32)0);   /* lwz r7,0(r15) */
    cpu->gpr[4] = cpu->gpr[18];   /* or r4, r18, r18 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lfs f0,116(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 24u;   /* addi r3,r1,24 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)1328);   /* lfs f3,1328(r7) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[1] + 72u;   /* addi r5,r1,72 */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)1324);   /* lfs f5,1324(r7) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    ppc_fadds(cpu, 6u, 3u, 0u);   /* fadds f6, f3, f0 */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[7] + (u32)(s32)1320);   /* lfs f3,1320(r7) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfs f4,112(r1) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
    cpu->gpr[7] = 4294967295u;   /* li r7,-1 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)108);   /* lfs f0,108(r1) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fadds(cpu, 4u, 5u, 4u);   /* fadds f4, f5, f4 */
    ppc_fadds(cpu, 0u, 3u, 0u);   /* fadds f0, f3, f0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)80, (f32)cpu->fpr[6]);   /* stfs f6,80(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)76, (f32)cpu->fpr[4]);   /* stfs f4,76(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)72, (f32)cpu->fpr[0]);   /* stfs f0,72(r1) */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)32);   /* lfs f1,32(r24) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->lr = 0x80121CDCu;
    return 0x800C344Cu;
}

u32 tls_native_fn_80121CDC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 32u;   /* addi r3,r1,32 */
    cpu->gpr[4] = cpu->gpr[1] + 24u;   /* addi r4,r1,24 */
    cpu->lr = 0x80121CE8u;
    return 0x800CB440u;
}

u32 tls_native_fn_80121CE8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 24u;   /* addi r3,r1,24 */
    cpu->gpr[4] = 4294967295u;   /* li r4,-1 */
    cpu->lr = 0x80121CF4u;
    return 0x800CB3A0u;
}

u32 tls_native_fn_80121D30(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[15] + (u32)(s32)44, cpu->gpr[19]);   /* stw r19,44(r15) */
    cpu->gpr[3] = cpu->gpr[1] + 32u;   /* addi r3,r1,32 */
    cpu->gpr[18] = 1u;   /* li r18,1 */
    cpu->gpr[4] = 4294967295u;   /* li r4,-1 */
    cpu->lr = 0x80121D44u;
    return 0x800CB3A0u;
}

u32 tls_native_fn_80121E04(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)564);   /* lwz r0,564(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 560u;   /* addi r1,r1,560 */
    return cpu->lr;   /* blr */
}
