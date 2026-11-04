/* Port of fn_8046D1EC (0x8046D1EC, game_boss_cocoon_weak.c) - 15 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 39 pieces are REFUSED rather than approximated - every one of them is a branch chain
 * (cmpwi/bc/b/mtctr), i.e. the multi-exit shape AP-CT 4 says the manifest cannot express yet.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x8046D29C  tls_native_fn_8046D29C  pc  none  0x80013DC4  0x8046D2AC
// PORT-ROW: 0x8046D2AC  tls_native_fn_8046D2AC  pc  none  0x80013F78  0x8046D2D0
// PORT-ROW: 0x8046D2D0  tls_native_fn_8046D2D0  pc  none  0x8006B174  0x8046D2DC
// PORT-ROW: 0x8046D2F0  tls_native_fn_8046D2F0  pc  none  0x8006BBCC  0x8046D2F8
// PORT-ROW: 0x8046D2F8  tls_native_fn_8046D2F8  pc  none  0x8006C3F0  0x8046D314
// PORT-ROW: 0x8046D36C  tls_native_fn_8046D36C  pc  none  0x8006BC64  0x8046D378
// PORT-ROW: 0x8046D3EC  tls_native_fn_8046D3EC  pc  none  0x806827C4  0x8046D400
// PORT-ROW: 0x8046D414  tls_native_fn_8046D414  pc  none  0x8006D008  0x8046D42C
// PORT-ROW: 0x8046D42C  tls_native_fn_8046D42C  pc  none  0x8006D008  0x8046D43C
// PORT-ROW: 0x8046D484  tls_native_fn_8046D484  pc  none  0x80013DC4  0x8046D494
// PORT-ROW: 0x8046D494  tls_native_fn_8046D494  pc  none  0x80013F78  0x8046D4B8
// PORT-ROW: 0x8046D4B8  tls_native_fn_8046D4B8  pc  none  0x8006A9A4  0x8046D4C0
// PORT-ROW: 0x8046D554  tls_native_fn_8046D554  pc  none  0x80682428  0x8046D56C
// PORT-ROW: 0x8046D768  tls_native_fn_8046D768  pc  none  0x806825B4  0x8046D778
// PORT-ROW: 0x8046D7C4  tls_native_fn_8046D7C4  pc  none  ret:388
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

u32 tls_native_fn_8046D29C(CPUState* cpu) {
    cpu->gpr[27] = cpu->gpr[3];   /* or r27, r3, r3 */
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->gpr[4] = cpu->gpr[27];   /* or r4, r27, r27 */
    cpu->lr = 0x8046D2ACu;
    return 0x80013DC4u;
}

u32 tls_native_fn_8046D2AC(CPUState* cpu) {
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)20);   /* lbz r0,20(r1) */
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)16, (u8)cpu->gpr[0]);   /* stb r0,16(r1) */
    cpu->gpr[6] = cpu->gpr[30];   /* or r6, r30, r30 */
    cpu->gpr[7] = cpu->gpr[30] + cpu->gpr[27];   /* add r7, r30, r27 */
    cpu->gpr[8] = cpu->gpr[1] + 16u;   /* addi r8,r1,16 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x8046D2D0u;
    return 0x80013F78u;
}

u32 tls_native_fn_8046D2D0(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
    cpu->gpr[3] = cpu->gpr[1] + 72u;   /* addi r3,r1,72 */
    cpu->lr = 0x8046D2DCu;
    return 0x8006B174u;
}

u32 tls_native_fn_8046D2F0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 84u;   /* addi r3,r1,84 */
    cpu->lr = 0x8046D2F8u;
    return 0x8006BBCCu;
}

u32 tls_native_fn_8046D2F8(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25000);   /* lwz r4,-25000(r13) */
    cpu->gpr[6] = 0x00010000u;   /* lis r6,1 */
    cpu->gpr[3] = cpu->gpr[1] + 84u;   /* addi r3,r1,84 */
    cpu->gpr[5] = cpu->gpr[31] + 1u;   /* addi r5,r31,1 */
    cpu->gpr[4] = cpu->gpr[4] + 16136u;   /* addi r4,r4,16136 */
    cpu->gpr[6] = cpu->gpr[6] + 1u;   /* addi r6,r6,1 */
    cpu->lr = 0x8046D314u;
    return 0x8006C3F0u;
}

u32 tls_native_fn_8046D36C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 84u;   /* addi r3,r1,84 */
    cpu->gpr[4] = 4294967295u;   /* li r4,-1 */
    cpu->lr = 0x8046D378u;
    return 0x8006BC64u;
}

u32 tls_native_fn_8046D3EC(CPUState* cpu) {
    cpu->gpr[28] = 0x80750000u;   /* lis r28,-32651 */
    cpu->gpr[3] = cpu->gpr[1] + 104u;   /* addi r3,r1,104 */
    cpu->gpr[28] = cpu->gpr[28] + 22044u;   /* addi r28,r28,22044 */
    cpu->gpr[4] = cpu->gpr[28] + 324u;   /* addi r4,r28,324 */
    cpu->lr = 0x8046D400u;
    return 0x806827C4u;
}

u32 tls_native_fn_8046D414(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-25000);   /* lwz r4,-25000(r13) */
    cpu->gpr[5] = 0x80750000u;   /* lis r5,-32651 */
    cpu->gpr[3] = cpu->gpr[1] + 36u;   /* addi r3,r1,36 */
    cpu->gpr[4] = cpu->gpr[4] + 16400u;   /* addi r4,r4,16400 */
    cpu->gpr[5] = cpu->gpr[5] + 22044u;   /* addi r5,r5,22044 */
    cpu->lr = 0x8046D42Cu;
    return 0x8006D008u;
}

u32 tls_native_fn_8046D42C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 60u;   /* addi r3,r1,60 */
    cpu->gpr[4] = cpu->gpr[1] + 36u;   /* addi r4,r1,36 */
    cpu->gpr[5] = cpu->gpr[1] + 104u;   /* addi r5,r1,104 */
    cpu->lr = 0x8046D43Cu;
    return 0x8006D008u;
}

u32 tls_native_fn_8046D484(CPUState* cpu) {
    cpu->gpr[26] = cpu->gpr[3];   /* or r26, r3, r3 */
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->gpr[4] = cpu->gpr[26];   /* or r4, r26, r26 */
    cpu->lr = 0x8046D494u;
    return 0x80013DC4u;
}

u32 tls_native_fn_8046D494(CPUState* cpu) {
    cpu->gpr[0] = mem_read8(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lbz r0,8(r1) */
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)12, (u8)cpu->gpr[0]);   /* stb r0,12(r1) */
    cpu->gpr[6] = cpu->gpr[27];   /* or r6, r27, r27 */
    cpu->gpr[7] = cpu->gpr[27] + cpu->gpr[26];   /* add r7, r27, r26 */
    cpu->gpr[8] = cpu->gpr[1] + 12u;   /* addi r8,r1,12 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x8046D4B8u;
    return 0x80013F78u;
}

u32 tls_native_fn_8046D4B8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->lr = 0x8046D4C0u;
    return 0x8006A9A4u;
}

u32 tls_native_fn_8046D554(CPUState* cpu) {
    cpu->gpr[28] = 0x80750000u;   /* lis r28,-32651 */
    cpu->gpr[3] = cpu->gpr[31] + 1u;   /* addi r3,r31,1 */
    cpu->gpr[28] = cpu->gpr[28] + 22044u;   /* addi r28,r28,22044 */
    cpu->gpr[26] = 0u;   /* li r26,0 */
    cpu->gpr[4] = cpu->gpr[28] + 2u;   /* addi r4,r28,2 */
    cpu->lr = 0x8046D56Cu;
    return 0x80682428u;
}

u32 tls_native_fn_8046D768(CPUState* cpu) {
    cpu->gpr[27] = cpu->gpr[3];   /* or r27, r3, r3 */
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->gpr[4] = 92u;   /* li r4,92 */
    cpu->lr = 0x8046D778u;
    return 0x806825B4u;
}

u32 tls_native_fn_8046D7C4(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)360; for (u32 k = 26u; k < 32u; k++) cpu->gpr[k] = mem_read32(cpu, ea + 4u * (k - 26u)); }   /* lmw r26, 360(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)388);   /* lwz r0,388(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 384u;   /* addi r1,r1,384 */
    return cpu->lr;   /* blr */
}
