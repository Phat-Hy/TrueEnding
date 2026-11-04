/* Port of fn_8011E200 (0x8011E200, game_player_combat.c) - 26 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x8011E200  tls_native_fn_8011E200  pc  none  0x80695E78  0x8011E24C
// PORT-ROW: 0x8011E304  tls_native_fn_8011E304  pc  none  0x800DC6B4  0x8011E318
// PORT-ROW: 0x8011E318  tls_native_fn_8011E318  pc  none  0x800DC6B4  0x8011E328
// PORT-ROW: 0x8011E328  tls_native_fn_8011E328  pc  none  0x800DC6B4  0x8011E334
// PORT-ROW: 0x8011E334  tls_native_fn_8011E334  pc  none  0x800DC6B4  0x8011E340
// PORT-ROW: 0x8011E340  tls_native_fn_8011E340  pc  none  0x800DC6B4  0x8011E34C
// PORT-ROW: 0x8011E34C  tls_native_fn_8011E34C  pc  none  0x800DC6B4  0x8011E358
// PORT-ROW: 0x8011E358  tls_native_fn_8011E358  pc  none  0x800DC6B4  0x8011E364
// PORT-ROW: 0x8011E364  tls_native_fn_8011E364  pc  none  0x800DC6B4  0x8011E370
// PORT-ROW: 0x8011E370  tls_native_fn_8011E370  pc  none  0x800DC6B4  0x8011E37C
// PORT-ROW: 0x8011E37C  tls_native_fn_8011E37C  pc  none  0x800DC6B4  0x8011E388
// PORT-ROW: 0x8011E388  tls_native_fn_8011E388  pc  none  0x800DC6B4  0x8011E394
// PORT-ROW: 0x8011E394  tls_native_fn_8011E394  pc  none  0x800DC6B4  0x8011E3A0
// PORT-ROW: 0x8011E3A0  tls_native_fn_8011E3A0  pc  none  0x800DC6B4  0x8011E3AC
// PORT-ROW: 0x8011E3AC  tls_native_fn_8011E3AC  pc  none  0x800DC6B4  0x8011E3B8
// PORT-ROW: 0x8011E3B8  tls_native_fn_8011E3B8  pc  none  0x800DC6B4  0x8011E3C4
// PORT-ROW: 0x8011E3C4  tls_native_fn_8011E3C4  pc  none  0x800DC6B4  0x8011E3D0
// PORT-ROW: 0x8011E3D0  tls_native_fn_8011E3D0  pc  none  0x800DC6B4  0x8011E3DC
// PORT-ROW: 0x8011E3DC  tls_native_fn_8011E3DC  pc  none  0x800DC6B4  0x8011E3E8
// PORT-ROW: 0x8011E658  tls_native_fn_8011E658  pc  none  0x80099010  0x8011E664
// PORT-ROW: 0x8011E664  tls_native_fn_8011E664  pc  none  0x80098948  0x8011E67C
// PORT-ROW: 0x8011E6E4  tls_native_fn_8011E6E4  pc  none  0x80099010  0x8011E6F0
// PORT-ROW: 0x8011E6F0  tls_native_fn_8011E6F0  pc  none  0x80098948  0x8011E708
// PORT-ROW: 0x8011E734  tls_native_fn_8011E734  pc  none  0x80099010  0x8011E740
// PORT-ROW: 0x8011E740  tls_native_fn_8011E740  pc  none  0x80098948  0x8011E758
// PORT-ROW: 0x8011E80C  tls_native_fn_8011E80C  pc  none  ret:308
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

u32 tls_native_fn_8011E200(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-304; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -304(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)308, cpu->gpr[0]);   /* stw r0,308(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 192u;   /* addi r11,r1,192 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)288, cpu->fpr[31]);   /* stfd f31,288(r1) */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)296, false, 0u, false, 0x8011E214u);   /* psq_st f31, 296(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)272, cpu->fpr[30]);   /* stfd f30,272(r1) */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)280, false, 0u, false, 0x8011E21Cu);   /* psq_st f30, 280(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)256, cpu->fpr[29]);   /* stfd f29,256(r1) */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)264, false, 0u, false, 0x8011E224u);   /* psq_st f29, 264(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)240, cpu->fpr[28]);   /* stfd f28,240(r1) */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)248, false, 0u, false, 0x8011E22Cu);   /* psq_st f28, 248(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)224, cpu->fpr[27]);   /* stfd f27,224(r1) */
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)232, false, 0u, false, 0x8011E234u);   /* psq_st f27, 232(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)208, cpu->fpr[26]);   /* stfd f26,208(r1) */
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)216, false, 0u, false, 0x8011E23Cu);   /* psq_st f26, 216(r1), 0, 0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)192, cpu->fpr[25]);   /* stfd f25,192(r1) */
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)200, false, 0u, false, 0x8011E244u);   /* psq_st f25, 200(r1), 0, 0 */
    cpu->lr = 0x8011E24Cu;
    return 0x80695E78u;
}

u32 tls_native_fn_8011E304(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[27] + (u32)(s32)0);   /* lwz r4,0(r27) */
    cpu->gpr[14] = 0x80730000u;   /* lis r14,-32653 */
    cpu->gpr[3] = cpu->gpr[14] + 28584u;   /* addi r3,r14,28584 */
    cpu->gpr[20] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)364);   /* lwz r20,364(r4) */
    cpu->lr = 0x8011E318u;
    return 0x800DC6B4u;
}

u32 tls_native_fn_8011E318(CPUState* cpu) {
    cpu->gpr[15] = cpu->gpr[14] + 28584u;   /* addi r15,r14,28584 */
    cpu->gpr[22] = cpu->gpr[3];   /* or r22, r3, r3 */
    cpu->gpr[3] = cpu->gpr[15] + 5u;   /* addi r3,r15,5 */
    cpu->lr = 0x8011E328u;
    return 0x800DC6B4u;
}

u32 tls_native_fn_8011E328(CPUState* cpu) {
    cpu->gpr[23] = cpu->gpr[3];   /* or r23, r3, r3 */
    cpu->gpr[3] = cpu->gpr[15] + 10u;   /* addi r3,r15,10 */
    cpu->lr = 0x8011E334u;
    return 0x800DC6B4u;
}

u32 tls_native_fn_8011E334(CPUState* cpu) {
    cpu->gpr[24] = cpu->gpr[3];   /* or r24, r3, r3 */
    cpu->gpr[3] = cpu->gpr[15] + 16u;   /* addi r3,r15,16 */
    cpu->lr = 0x8011E340u;
    return 0x800DC6B4u;
}

u32 tls_native_fn_8011E340(CPUState* cpu) {
    cpu->gpr[25] = cpu->gpr[3];   /* or r25, r3, r3 */
    cpu->gpr[3] = cpu->gpr[15] + 22u;   /* addi r3,r15,22 */
    cpu->lr = 0x8011E34Cu;
    return 0x800DC6B4u;
}

u32 tls_native_fn_8011E34C(CPUState* cpu) {
    cpu->gpr[14] = cpu->gpr[3];   /* or r14, r3, r3 */
    cpu->gpr[3] = cpu->gpr[15] + 31u;   /* addi r3,r15,31 */
    cpu->lr = 0x8011E358u;
    return 0x800DC6B4u;
}

u32 tls_native_fn_8011E358(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->gpr[3]);   /* stw r3,64(r1) */
    cpu->gpr[3] = cpu->gpr[15] + 40u;   /* addi r3,r15,40 */
    cpu->lr = 0x8011E364u;
    return 0x800DC6B4u;
}

u32 tls_native_fn_8011E364(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[3]);   /* stw r3,68(r1) */
    cpu->gpr[3] = cpu->gpr[15] + 54u;   /* addi r3,r15,54 */
    cpu->lr = 0x8011E370u;
    return 0x800DC6B4u;
}

u32 tls_native_fn_8011E370(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)72, cpu->gpr[3]);   /* stw r3,72(r1) */
    cpu->gpr[3] = cpu->gpr[15] + 68u;   /* addi r3,r15,68 */
    cpu->lr = 0x8011E37Cu;
    return 0x800DC6B4u;
}

u32 tls_native_fn_8011E37C(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)76, cpu->gpr[3]);   /* stw r3,76(r1) */
    cpu->gpr[3] = cpu->gpr[15] + 75u;   /* addi r3,r15,75 */
    cpu->lr = 0x8011E388u;
    return 0x800DC6B4u;
}

u32 tls_native_fn_8011E388(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)80, cpu->gpr[3]);   /* stw r3,80(r1) */
    cpu->gpr[3] = cpu->gpr[15] + 83u;   /* addi r3,r15,83 */
    cpu->lr = 0x8011E394u;
    return 0x800DC6B4u;
}

u32 tls_native_fn_8011E394(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)84, cpu->gpr[3]);   /* stw r3,84(r1) */
    cpu->gpr[3] = cpu->gpr[15] + 91u;   /* addi r3,r15,91 */
    cpu->lr = 0x8011E3A0u;
    return 0x800DC6B4u;
}

u32 tls_native_fn_8011E3A0(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)88, cpu->gpr[3]);   /* stw r3,88(r1) */
    cpu->gpr[3] = cpu->gpr[15] + 103u;   /* addi r3,r15,103 */
    cpu->lr = 0x8011E3ACu;
    return 0x800DC6B4u;
}

u32 tls_native_fn_8011E3AC(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)92, cpu->gpr[3]);   /* stw r3,92(r1) */
    cpu->gpr[3] = cpu->gpr[15] + 110u;   /* addi r3,r15,110 */
    cpu->lr = 0x8011E3B8u;
    return 0x800DC6B4u;
}

u32 tls_native_fn_8011E3B8(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->gpr[3]);   /* stw r3,96(r1) */
    cpu->gpr[3] = cpu->gpr[15] + 118u;   /* addi r3,r15,118 */
    cpu->lr = 0x8011E3C4u;
    return 0x800DC6B4u;
}

u32 tls_native_fn_8011E3C4(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)100, cpu->gpr[3]);   /* stw r3,100(r1) */
    cpu->gpr[3] = cpu->gpr[15] + 125u;   /* addi r3,r15,125 */
    cpu->lr = 0x8011E3D0u;
    return 0x800DC6B4u;
}

u32 tls_native_fn_8011E3D0(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)104, cpu->gpr[3]);   /* stw r3,104(r1) */
    cpu->gpr[3] = cpu->gpr[15] + 136u;   /* addi r3,r15,136 */
    cpu->lr = 0x8011E3DCu;
    return 0x800DC6B4u;
}

u32 tls_native_fn_8011E3DC(CPUState* cpu) {
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)108, cpu->gpr[3]);   /* stw r3,108(r1) */
    cpu->gpr[3] = cpu->gpr[15] + 143u;   /* addi r3,r15,143 */
    cpu->lr = 0x8011E3E8u;
    return 0x800DC6B4u;
}

u32 tls_native_fn_8011E658(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
    cpu->lr = 0x8011E664u;
    return 0x80099010u;
}

u32 tls_native_fn_8011E664(CPUState* cpu) {
    cpu->fpr[1] = cpu->fpr[26];   /* fmr f1, f26 */
    cpu->gpr[3] = cpu->gpr[16];   /* or r3, r16, r16 */
    cpu->gpr[5] = cpu->gpr[16];   /* or r5, r16, r16 */
    cpu->gpr[6] = cpu->gpr[1] + 8u;   /* addi r6,r1,8 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->lr = 0x8011E67Cu;
    return 0x80098948u;
}

u32 tls_native_fn_8011E6E4(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
    cpu->lr = 0x8011E6F0u;
    return 0x80099010u;
}

u32 tls_native_fn_8011E6F0(CPUState* cpu) {
    cpu->fpr[1] = cpu->fpr[25];   /* fmr f1, f25 */
    cpu->gpr[3] = cpu->gpr[15];   /* or r3, r15, r15 */
    cpu->gpr[5] = cpu->gpr[15];   /* or r5, r15, r15 */
    cpu->gpr[6] = cpu->gpr[1] + 8u;   /* addi r6,r1,8 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->lr = 0x8011E708u;
    return 0x80098948u;
}

u32 tls_native_fn_8011E734(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[29];   /* or r4, r29, r29 */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
    cpu->lr = 0x8011E740u;
    return 0x80099010u;
}

u32 tls_native_fn_8011E740(CPUState* cpu) {
    cpu->fpr[1] = cpu->fpr[25];   /* fmr f1, f25 */
    cpu->gpr[3] = cpu->gpr[16];   /* or r3, r16, r16 */
    cpu->gpr[5] = cpu->gpr[16];   /* or r5, r16, r16 */
    cpu->gpr[6] = cpu->gpr[1] + 8u;   /* addi r6,r1,8 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->lr = 0x8011E758u;
    return 0x80098948u;
}

u32 tls_native_fn_8011E80C(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)308);   /* lwz r0,308(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 304u;   /* addi r1,r1,304 */
    return cpu->lr;   /* blr */
}
