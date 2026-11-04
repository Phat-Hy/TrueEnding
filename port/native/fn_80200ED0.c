/* Port of fn_80200ED0 (0x80200ED0, game_system_profile.c) - 21 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 16 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x80200ED0  tls_native_fn_80200ED0  pc  none  0x800062F8  0x80200F14
// PORT-ROW: 0x80200F14  tls_native_fn_80200F14  pc  none  0x800062F8  0x80200F34
// PORT-ROW: 0x80200F34  tls_native_fn_80200F34  pc  none  0x800062F8  0x80200F60
// PORT-ROW: 0x80200F60  tls_native_fn_80200F60  pc  none  0x800062F8  0x80200F80
// PORT-ROW: 0x80200F80  tls_native_fn_80200F80  pc  none  0x800062F8  0x80200FA0
// PORT-ROW: 0x80200FA0  tls_native_fn_80200FA0  pc  none  0x800062F8  0x80200FCC
// PORT-ROW: 0x80200FCC  tls_native_fn_80200FCC  pc  none  0x800062F8  0x80201008
// PORT-ROW: 0x80201008  tls_native_fn_80201008  pc  none  0x800062F8  0x80201028
// PORT-ROW: 0x8020109C  tls_native_fn_8020109C  pc  none  0x800062F8  0x802010D8
// PORT-ROW: 0x802010D8  tls_native_fn_802010D8  pc  none  0x800062F8  0x802010F8
// PORT-ROW: 0x8020116C  tls_native_fn_8020116C  pc  none  0x800062F8  0x802011A4
// PORT-ROW: 0x802011A4  tls_native_fn_802011A4  pc  none  0x800062F8  0x802011C4
// PORT-ROW: 0x80201228  tls_native_fn_80201228  pc  none  0x800062F8  0x80201260
// PORT-ROW: 0x80201260  tls_native_fn_80201260  pc  none  0x800062F8  0x80201280
// PORT-ROW: 0x802012D4  tls_native_fn_802012D4  pc  none  0x800062F8  0x802012F4
// PORT-ROW: 0x802012F4  tls_native_fn_802012F4  pc  none  0x800062F8  0x80201314
// PORT-ROW: 0x80201314  tls_native_fn_80201314  pc  none  0x800062F8  0x80201344
// PORT-ROW: 0x80201344  tls_native_fn_80201344  pc  none  0x800062F8  0x80201380
// PORT-ROW: 0x80201380  tls_native_fn_80201380  pc  none  0x800062F8  0x802013A0
// PORT-ROW: 0x80201414  tls_native_fn_80201414  pc  none  0x800062F8  0x8020144C
// PORT-ROW: 0x8020144C  tls_native_fn_8020144C  pc  none  0x800062F8  0x8020146C
#include <string.h>
#include <math.h>
#include "cpu/cpu.h"

static f32 tls_f32_of(u32 bits) { f32 v; memcpy(&v, &bits, sizeof(v)); return v; }
static u32 tls_f32_bits(f32 v) { u32 b; memcpy(&b, &v, sizeof(b)); return b; }
static f32 tls_ldf32(CPUState* cpu, u32 ea) { return tls_f32_of(mem_read32(cpu, ea)); }
static void tls_stf32(CPUState* cpu, u32 ea, f32 v) { mem_write32(cpu, ea, tls_f32_bits(v)); }
static f64 tls_ldf64(CPUState* cpu, u32 ea) { u64 b = mem_read64(cpu, ea); f64 v; memcpy(&v, &b, sizeof(v)); return v; }
static void tls_stf64(CPUState* cpu, u32 ea, f64 v) { u64 b; memcpy(&b, &v, sizeof(b)); mem_write64(cpu, ea, b); }
static u64 tls_f64_bits(f64 v) { u64 b; memcpy(&b, &v, sizeof(b)); return b; }
static f64 tls_f64_from_bits(u64 b) { f64 v; memcpy(&v, &b, sizeof(v)); return v; }
static u32 tls_rotl32(u32 x, u32 n) { n &= 31u; return n ? ((x << n) | (x >> (32u - n))) : x; }

u32 tls_native_fn_80200ED0(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-128; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -128(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)132, cpu->gpr[0]);   /* stw r0,132(r1) */
    { u32 ea = cpu->gpr[1] + (u32)(s32)100; for (u32 k = 25u; k < 32u; k++) mem_write32(cpu, ea + 4u * (k - 25u), cpu->gpr[k]); }   /* stmw r25, 100(r1) */
    cpu->gpr[30] = cpu->gpr[5];   /* or r30, r5, r5 */
    cpu->gpr[28] = 0u;   /* li r28,0 */
    cpu->gpr[29] = cpu->gpr[3];   /* or r29, r3, r3 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r4,12(r3) */
    cpu->gpr[3] = cpu->gpr[1] + 88u;   /* addi r3,r1,88 */
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r31,0(r4) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)88, cpu->gpr[28]);   /* stw r28,88(r1) */
    mem_write16(cpu, cpu->gpr[1] + (u32)(s32)8, (u16)cpu->gpr[28]);   /* sth r28,8(r1) */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r4,0(r29) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r0,8(r29) */
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
    cpu->lr = 0x80200F14u;
    return 0x800062F8u;
}

u32 tls_native_fn_80200F14(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r4,8(r29) */
    cpu->gpr[3] = cpu->gpr[1] + 8u;   /* addi r3,r1,8 */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r0,0(r29) */
    cpu->gpr[5] = 2u;   /* li r5,2 */
    cpu->gpr[4] = cpu->gpr[4] + 4u;   /* addi r4,r4,4 */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)8, cpu->gpr[4]);   /* stw r4,8(r29) */
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[4];   /* add r4, r0, r4 */
    cpu->lr = 0x80200F34u;
    return 0x800062F8u;
}

u32 tls_native_fn_80200F34(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r4,8(r29) */
    cpu->gpr[3] = cpu->gpr[30] + 16u;   /* addi r3,r30,16 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[0] = cpu->gpr[4] + 2u;   /* addi r0,r4,2 */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r29) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)88);   /* lwz r0,88(r1) */
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)4, cpu->gpr[0]);   /* stw r0,4(r30) */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r4,0(r29) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r0,8(r29) */
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
    cpu->lr = 0x80200F60u;
    return 0x800062F8u;
}

u32 tls_native_fn_80200F60(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r4,8(r29) */
    cpu->gpr[3] = cpu->gpr[30] + 20u;   /* addi r3,r30,20 */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r0,0(r29) */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[4] = cpu->gpr[4] + 4u;   /* addi r4,r4,4 */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)8, cpu->gpr[4]);   /* stw r4,8(r29) */
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[4];   /* add r4, r0, r4 */
    cpu->lr = 0x80200F80u;
    return 0x800062F8u;
}

u32 tls_native_fn_80200F80(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r4,8(r29) */
    cpu->gpr[3] = cpu->gpr[30] + 24u;   /* addi r3,r30,24 */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r0,0(r29) */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[4] = cpu->gpr[4] + 4u;   /* addi r4,r4,4 */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)8, cpu->gpr[4]);   /* stw r4,8(r29) */
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[4];   /* add r4, r0, r4 */
    cpu->lr = 0x80200FA0u;
    return 0x800062F8u;
}

u32 tls_native_fn_80200FA0(CPUState* cpu) {
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r5,8(r29) */
    cpu->gpr[3] = cpu->gpr[1] + 72u;   /* addi r3,r1,72 */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)12);   /* lwz r4,12(r29) */
    cpu->gpr[6] = cpu->gpr[5] + 4u;   /* addi r6,r5,4 */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)8, cpu->gpr[6]);   /* stw r6,8(r29) */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[27] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r27,0(r4) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)72, cpu->gpr[28]);   /* stw r28,72(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r0,0(r29) */
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[6];   /* add r4, r0, r6 */
    cpu->lr = 0x80200FCCu;
    return 0x800062F8u;
}

u32 tls_native_fn_80200FCC(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r3,8(r29) */
    cpu->gpr[25] = cpu->gpr[30];   /* or r25, r30, r30 */
    cpu->gpr[26] = 0u;   /* li r26,0 */
    cpu->gpr[0] = cpu->gpr[3] + 4u;   /* addi r0,r3,4 */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r29) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)72);   /* lwz r0,72(r1) */
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)28, cpu->gpr[0]);   /* stw r0,28(r30) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)76, cpu->gpr[28]);   /* stw r28,76(r1) */
    cpu->gpr[3] = cpu->gpr[1] + 76u;   /* addi r3,r1,76 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)80, cpu->gpr[28]);   /* stw r28,80(r1) */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r4,0(r29) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r0,8(r29) */
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
    cpu->lr = 0x80201008u;
    return 0x800062F8u;
}

u32 tls_native_fn_80201008(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r4,8(r29) */
    cpu->gpr[3] = cpu->gpr[1] + 80u;   /* addi r3,r1,80 */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r0,0(r29) */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[4] = cpu->gpr[4] + 4u;   /* addi r4,r4,4 */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)8, cpu->gpr[4]);   /* stw r4,8(r29) */
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[4];   /* add r4, r0, r4 */
    cpu->lr = 0x80201028u;
    return 0x800062F8u;
}

u32 tls_native_fn_8020109C(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r3,8(r29) */
    cpu->gpr[25] = cpu->gpr[30];   /* or r25, r30, r30 */
    cpu->gpr[26] = 0u;   /* li r26,0 */
    cpu->gpr[0] = cpu->gpr[3] + 4u;   /* addi r0,r3,4 */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r29) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)60);   /* lwz r0,60(r1) */
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)92, cpu->gpr[0]);   /* stw r0,92(r30) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)64, cpu->gpr[27]);   /* stw r27,64(r1) */
    cpu->gpr[3] = cpu->gpr[1] + 64u;   /* addi r3,r1,64 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[27]);   /* stw r27,68(r1) */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r4,0(r29) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r0,8(r29) */
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
    cpu->lr = 0x802010D8u;
    return 0x800062F8u;
}

u32 tls_native_fn_802010D8(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r4,8(r29) */
    cpu->gpr[3] = cpu->gpr[1] + 68u;   /* addi r3,r1,68 */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r0,0(r29) */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[4] = cpu->gpr[4] + 4u;   /* addi r4,r4,4 */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)8, cpu->gpr[4]);   /* stw r4,8(r29) */
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[4];   /* add r4, r0, r4 */
    cpu->lr = 0x802010F8u;
    return 0x800062F8u;
}

u32 tls_native_fn_8020116C(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r4,8(r29) */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[3] = cpu->gpr[1] + 52u;   /* addi r3,r1,52 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[0] = cpu->gpr[4] + 4u;   /* addi r0,r4,4 */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r29) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lwz r0,48(r1) */
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)144, cpu->gpr[0]);   /* stw r0,144(r30) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[6]);   /* stw r6,52(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)56, cpu->gpr[6]);   /* stw r6,56(r1) */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r4,0(r29) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r0,8(r29) */
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
    cpu->lr = 0x802011A4u;
    return 0x800062F8u;
}

u32 tls_native_fn_802011A4(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r4,8(r29) */
    cpu->gpr[3] = cpu->gpr[1] + 56u;   /* addi r3,r1,56 */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r0,0(r29) */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[4] = cpu->gpr[4] + 4u;   /* addi r4,r4,4 */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)8, cpu->gpr[4]);   /* stw r4,8(r29) */
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[4];   /* add r4, r0, r4 */
    cpu->lr = 0x802011C4u;
    return 0x800062F8u;
}

u32 tls_native_fn_80201228(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r4,8(r29) */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[3] = cpu->gpr[1] + 40u;   /* addi r3,r1,40 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[0] = cpu->gpr[4] + 4u;   /* addi r0,r4,4 */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r29) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lwz r0,36(r1) */
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)160, cpu->gpr[0]);   /* stw r0,160(r30) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)40, cpu->gpr[6]);   /* stw r6,40(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)44, cpu->gpr[6]);   /* stw r6,44(r1) */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r4,0(r29) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r0,8(r29) */
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
    cpu->lr = 0x80201260u;
    return 0x800062F8u;
}

u32 tls_native_fn_80201260(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r4,8(r29) */
    cpu->gpr[3] = cpu->gpr[1] + 44u;   /* addi r3,r1,44 */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r0,0(r29) */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[4] = cpu->gpr[4] + 4u;   /* addi r4,r4,4 */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)8, cpu->gpr[4]);   /* stw r4,8(r29) */
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[4];   /* add r4, r0, r4 */
    cpu->lr = 0x80201280u;
    return 0x800062F8u;
}

u32 tls_native_fn_802012D4(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r4,8(r29) */
    cpu->gpr[3] = cpu->gpr[30] + 180u;   /* addi r3,r30,180 */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r0,0(r29) */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[4] = cpu->gpr[4] + 4u;   /* addi r4,r4,4 */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)8, cpu->gpr[4]);   /* stw r4,8(r29) */
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[4];   /* add r4, r0, r4 */
    cpu->lr = 0x802012F4u;
    return 0x800062F8u;
}

u32 tls_native_fn_802012F4(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r4,8(r29) */
    cpu->gpr[3] = cpu->gpr[30] + 14u;   /* addi r3,r30,14 */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r0,0(r29) */
    cpu->gpr[5] = 2u;   /* li r5,2 */
    cpu->gpr[4] = cpu->gpr[4] + 4u;   /* addi r4,r4,4 */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)8, cpu->gpr[4]);   /* stw r4,8(r29) */
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[4];   /* add r4, r0, r4 */
    cpu->lr = 0x80201314u;
    return 0x800062F8u;
}

u32 tls_native_fn_80201314(CPUState* cpu) {
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r5,8(r29) */
    cpu->gpr[28] = 0u;   /* li r28,0 */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)12);   /* lwz r4,12(r29) */
    cpu->gpr[3] = cpu->gpr[1] + 24u;   /* addi r3,r1,24 */
    cpu->gpr[6] = cpu->gpr[5] + 2u;   /* addi r6,r5,2 */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)8, cpu->gpr[6]);   /* stw r6,8(r29) */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[27] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)0);   /* lwz r27,0(r4) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)24, cpu->gpr[28]);   /* stw r28,24(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r0,0(r29) */
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[6];   /* add r4, r0, r6 */
    cpu->lr = 0x80201344u;
    return 0x800062F8u;
}

u32 tls_native_fn_80201344(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r3,8(r29) */
    cpu->gpr[25] = cpu->gpr[30];   /* or r25, r30, r30 */
    cpu->gpr[26] = 0u;   /* li r26,0 */
    cpu->gpr[0] = cpu->gpr[3] + 4u;   /* addi r0,r3,4 */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r29) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)24);   /* lwz r0,24(r1) */
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)184, cpu->gpr[0]);   /* stw r0,184(r30) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)28, cpu->gpr[28]);   /* stw r28,28(r1) */
    cpu->gpr[3] = cpu->gpr[1] + 28u;   /* addi r3,r1,28 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)32, cpu->gpr[28]);   /* stw r28,32(r1) */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r4,0(r29) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r0,8(r29) */
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
    cpu->lr = 0x80201380u;
    return 0x800062F8u;
}

u32 tls_native_fn_80201380(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r4,8(r29) */
    cpu->gpr[3] = cpu->gpr[1] + 32u;   /* addi r3,r1,32 */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r0,0(r29) */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[4] = cpu->gpr[4] + 4u;   /* addi r4,r4,4 */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)8, cpu->gpr[4]);   /* stw r4,8(r29) */
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[4];   /* add r4, r0, r4 */
    cpu->lr = 0x802013A0u;
    return 0x800062F8u;
}

u32 tls_native_fn_80201414(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r4,8(r29) */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[3] = cpu->gpr[1] + 16u;   /* addi r3,r1,16 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[0] = cpu->gpr[4] + 4u;   /* addi r0,r4,4 */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r29) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)12);   /* lwz r0,12(r1) */
    mem_write32(cpu, cpu->gpr[30] + (u32)(s32)236, cpu->gpr[0]);   /* stw r0,236(r30) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)16, cpu->gpr[6]);   /* stw r6,16(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[6]);   /* stw r6,20(r1) */
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r4,0(r29) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r0,8(r29) */
    cpu->gpr[4] = cpu->gpr[4] + cpu->gpr[0];   /* add r4, r4, r0 */
    cpu->lr = 0x8020144Cu;
    return 0x800062F8u;
}

u32 tls_native_fn_8020144C(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r4,8(r29) */
    cpu->gpr[3] = cpu->gpr[1] + 20u;   /* addi r3,r1,20 */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)0);   /* lwz r0,0(r29) */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[4] = cpu->gpr[4] + 4u;   /* addi r4,r4,4 */
    mem_write32(cpu, cpu->gpr[29] + (u32)(s32)8, cpu->gpr[4]);   /* stw r4,8(r29) */
    cpu->gpr[4] = cpu->gpr[0] + cpu->gpr[4];   /* add r4, r0, r4 */
    cpu->lr = 0x8020146Cu;
    return 0x800062F8u;
}
