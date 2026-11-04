/* Port of fn_80073A6C (0x80073A6C, game_sequence.c) - 58 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x80073A6C  tls_native_fn_80073A6C  pc  none  0x80695E84  0x80073A80
// PORT-ROW: 0x80073C10  tls_native_fn_80073C10  pc  none  0x80617730  0x80073C28
// PORT-ROW: 0x80073D94  tls_native_fn_80073D94  pc  none  0x80613960  0x80073DB0
// PORT-ROW: 0x80073DB0  tls_native_fn_80073DB0  pc  none  0x80613960  0x80073DCC
// PORT-ROW: 0x80073E38  tls_native_fn_80073E38  pc  none  0x80618420  0x80073E50
// PORT-ROW: 0x80073E50  tls_native_fn_80073E50  pc  none  0x80618420  0x80073E60
// PORT-ROW: 0x80073E60  tls_native_fn_80073E60  pc  none  0x80617880  0x80073E74
// PORT-ROW: 0x80073E74  tls_native_fn_80073E74  pc  none  0x806173E0  0x80073E8C
// PORT-ROW: 0x80073E8C  tls_native_fn_80073E8C  pc  none  0x80617460  0x80073EA8
// PORT-ROW: 0x80073EA8  tls_native_fn_80073EA8  pc  none  0x806176F0  0x80073EB8
// PORT-ROW: 0x80073EB8  tls_native_fn_80073EB8  pc  none  0x80617220  0x80073EC0
// PORT-ROW: 0x80073EC0  tls_native_fn_80073EC0  pc  none  0x80617420  0x80073ED8
// PORT-ROW: 0x80073ED8  tls_native_fn_80073ED8  pc  none  0x806174C0  0x80073EF4
// PORT-ROW: 0x80073EF4  tls_native_fn_80073EF4  pc  none  0x80617880  0x80073F08
// PORT-ROW: 0x80073F08  tls_native_fn_80073F08  pc  none  0x806173E0  0x80073F20
// PORT-ROW: 0x80073F20  tls_native_fn_80073F20  pc  none  0x80617460  0x80073F3C
// PORT-ROW: 0x80073F3C  tls_native_fn_80073F3C  pc  none  0x806176F0  0x80073F4C
// PORT-ROW: 0x80073F4C  tls_native_fn_80073F4C  pc  none  0x80617220  0x80073F54
// PORT-ROW: 0x80073F54  tls_native_fn_80073F54  pc  none  0x80617420  0x80073F6C
// PORT-ROW: 0x80073F6C  tls_native_fn_80073F6C  pc  none  0x806174C0  0x80073F88
// PORT-ROW: 0x80073FA4  tls_native_fn_80073FA4  pc  none  0x80617880  0x80073FB8
// PORT-ROW: 0x80073FB8  tls_native_fn_80073FB8  pc  none  0x806173E0  0x80073FD0
// PORT-ROW: 0x80073FD0  tls_native_fn_80073FD0  pc  none  0x80617460  0x80073FEC
// PORT-ROW: 0x80073FEC  tls_native_fn_80073FEC  pc  none  0x806176F0  0x80073FFC
// PORT-ROW: 0x80073FFC  tls_native_fn_80073FFC  pc  none  0x80617220  0x80074004
// PORT-ROW: 0x80074004  tls_native_fn_80074004  pc  none  0x80617420  0x8007401C
// PORT-ROW: 0x8007401C  tls_native_fn_8007401C  pc  none  0x806174C0  0x80074038
// PORT-ROW: 0x80074050  tls_native_fn_80074050  pc  none  0x80617880  0x80074064
// PORT-ROW: 0x80074064  tls_native_fn_80074064  pc  none  0x806173E0  0x8007407C
// PORT-ROW: 0x8007407C  tls_native_fn_8007407C  pc  none  0x80617460  0x80074098
// PORT-ROW: 0x80074098  tls_native_fn_80074098  pc  none  0x806176F0  0x800740A8
// PORT-ROW: 0x800740A8  tls_native_fn_800740A8  pc  none  0x80617220  0x800740B0
// PORT-ROW: 0x800740B0  tls_native_fn_800740B0  pc  none  0x80617420  0x800740C8
// PORT-ROW: 0x800740C8  tls_native_fn_800740C8  pc  none  0x806174C0  0x800740E4
// PORT-ROW: 0x800740E4  tls_native_fn_800740E4  pc  none  0x80617880  0x800740F8
// PORT-ROW: 0x800740F8  tls_native_fn_800740F8  pc  none  0x806173E0  0x80074110
// PORT-ROW: 0x80074110  tls_native_fn_80074110  pc  none  0x80617460  0x8007412C
// PORT-ROW: 0x8007412C  tls_native_fn_8007412C  pc  none  0x806176F0  0x8007413C
// PORT-ROW: 0x8007413C  tls_native_fn_8007413C  pc  none  0x80617220  0x80074144
// PORT-ROW: 0x80074144  tls_native_fn_80074144  pc  none  0x80617420  0x8007415C
// PORT-ROW: 0x8007415C  tls_native_fn_8007415C  pc  none  0x806174C0  0x80074178
// PORT-ROW: 0x80074188  tls_native_fn_80074188  pc  none  0x80617880  0x8007419C
// PORT-ROW: 0x8007419C  tls_native_fn_8007419C  pc  none  0x806173E0  0x800741B4
// PORT-ROW: 0x800741B4  tls_native_fn_800741B4  pc  none   # -> 0x800741C0 (chunk exit)
// PORT-ROW: 0x800741C0  tls_native_fn_800741C0  pc  none  0x80617460  0x800741D0
// PORT-ROW: 0x800741D0  tls_native_fn_800741D0  pc  none  0x806176F0  0x800741E0
// PORT-ROW: 0x800741E0  tls_native_fn_800741E0  pc  none  0x80617220  0x800741E8
// PORT-ROW: 0x800741E8  tls_native_fn_800741E8  pc  none  0x80617420  0x80074200
// PORT-ROW: 0x80074200  tls_native_fn_80074200  pc  none  0x806174C0  0x8007421C
// PORT-ROW: 0x8007421C  tls_native_fn_8007421C  pc  none  0x80617880  0x80074230
// PORT-ROW: 0x80074230  tls_native_fn_80074230  pc  none  0x806173E0  0x80074248
// PORT-ROW: 0x80074248  tls_native_fn_80074248  pc  none  0x80617460  0x80074264
// PORT-ROW: 0x80074264  tls_native_fn_80074264  pc  none  0x806176F0  0x80074274
// PORT-ROW: 0x80074274  tls_native_fn_80074274  pc  none  0x80617220  0x8007427C
// PORT-ROW: 0x8007427C  tls_native_fn_8007427C  pc  none  0x80617420  0x80074294
// PORT-ROW: 0x80074294  tls_native_fn_80074294  pc  none  0x806174C0  0x800742B0
// PORT-ROW: 0x800742B0  tls_native_fn_800742B0  pc  none  0x80695ED0  0x800742B8
// PORT-ROW: 0x800742B8  tls_native_fn_800742B8  pc  none  ret:148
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

u32 tls_native_fn_80073A6C(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-144; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -144(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)148, cpu->gpr[0]);   /* stw r0,148(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 144u;   /* addi r11,r1,144 */
    cpu->lr = 0x80073A80u;
    return 0x80695E84u;
}

u32 tls_native_fn_80073C10(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30];   /* or r3, r30, r30 */
    cpu->gpr[4] = 3u;   /* li r4,3 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 2u;   /* li r6,2 */
    cpu->gpr[7] = 3u;   /* li r7,3 */
    cpu->lr = 0x80073C28u;
    return 0x80617730u;
}

u32 tls_native_fn_80073D94(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[21];   /* or r3, r21, r21 */
    cpu->gpr[8] = cpu->gpr[19];   /* or r8, r19, r19 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x80073DB0u;
    return 0x80613960u;
}

u32 tls_native_fn_80073DB0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[20];   /* or r3, r20, r20 */
    cpu->gpr[8] = cpu->gpr[18];   /* or r8, r18, r18 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x80073DCCu;
    return 0x80613960u;
}

u32 tls_native_fn_80073E38(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
    cpu->gpr[4] = cpu->gpr[19];   /* or r4, r19, r19 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[19] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)12);   /* lwz r19,12(r3) */
    cpu->gpr[3] = cpu->gpr[19] + 1184u;   /* addi r3,r19,1184 */
    cpu->lr = 0x80073E50u;
    return 0x80618420u;
}

u32 tls_native_fn_80073E50(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[18];   /* or r4, r18, r18 */
    cpu->gpr[3] = cpu->gpr[19] + 1232u;   /* addi r3,r19,1232 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80073E60u;
    return 0x80618420u;
}

u32 tls_native_fn_80073E60(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->gpr[4] = cpu->gpr[21];   /* or r4, r21, r21 */
    cpu->gpr[5] = cpu->gpr[23];   /* or r5, r23, r23 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x80073E74u;
    return 0x80617880u;
}

u32 tls_native_fn_80073E74(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->gpr[4] = 15u;   /* li r4,15 */
    cpu->gpr[5] = 15u;   /* li r5,15 */
    cpu->gpr[6] = 15u;   /* li r6,15 */
    cpu->gpr[7] = 8u;   /* li r7,8 */
    cpu->lr = 0x80073E8Cu;
    return 0x806173E0u;
}

u32 tls_native_fn_80073E8C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 1u;   /* li r8,1 */
    cpu->lr = 0x80073EA8u;
    return 0x80617460u;
}

u32 tls_native_fn_80073EA8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->gpr[5] = cpu->gpr[31];   /* or r5, r31, r31 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x80073EB8u;
    return 0x806176F0u;
}

u32 tls_native_fn_80073EB8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->lr = 0x80073EC0u;
    return 0x80617220u;
}

u32 tls_native_fn_80073EC0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->gpr[4] = 7u;   /* li r4,7 */
    cpu->gpr[5] = 7u;   /* li r5,7 */
    cpu->gpr[6] = 7u;   /* li r6,7 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x80073ED8u;
    return 0x80617420u;
}

u32 tls_native_fn_80073ED8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x80073EF4u;
    return 0x806174C0u;
}

u32 tls_native_fn_80073EF4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
    cpu->gpr[4] = cpu->gpr[20];   /* or r4, r20, r20 */
    cpu->gpr[5] = cpu->gpr[22];   /* or r5, r22, r22 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x80073F08u;
    return 0x80617880u;
}

u32 tls_native_fn_80073F08(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
    cpu->gpr[4] = 2u;   /* li r4,2 */
    cpu->gpr[5] = 8u;   /* li r5,8 */
    cpu->gpr[6] = 12u;   /* li r6,12 */
    cpu->gpr[7] = 15u;   /* li r7,15 */
    cpu->lr = 0x80073F20u;
    return 0x806173E0u;
}

u32 tls_native_fn_80073F20(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
    cpu->gpr[4] = 10u;   /* li r4,10 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 2u;   /* li r8,2 */
    cpu->lr = 0x80073F3Cu;
    return 0x80617460u;
}

u32 tls_native_fn_80073F3C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
    cpu->gpr[5] = cpu->gpr[30];   /* or r5, r30, r30 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x80073F4Cu;
    return 0x806176F0u;
}

u32 tls_native_fn_80073F4C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
    cpu->lr = 0x80073F54u;
    return 0x80617220u;
}

u32 tls_native_fn_80073F54(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
    cpu->gpr[4] = 7u;   /* li r4,7 */
    cpu->gpr[5] = 7u;   /* li r5,7 */
    cpu->gpr[6] = 7u;   /* li r6,7 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x80073F6Cu;
    return 0x80617420u;
}

u32 tls_native_fn_80073F6C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x80073F88u;
    return 0x806174C0u;
}

u32 tls_native_fn_80073FA4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[4] = 255u;   /* li r4,255 */
    cpu->gpr[5] = 255u;   /* li r5,255 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x80073FB8u;
    return 0x80617880u;
}

u32 tls_native_fn_80073FB8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 14u;   /* li r5,14 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->gpr[7] = 15u;   /* li r7,15 */
    cpu->lr = 0x80073FD0u;
    return 0x806173E0u;
}

u32 tls_native_fn_80073FD0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x80073FECu;
    return 0x80617460u;
}

u32 tls_native_fn_80073FEC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80073FFCu;
    return 0x806176F0u;
}

u32 tls_native_fn_80073FFC(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->lr = 0x80074004u;
    return 0x80617220u;
}

u32 tls_native_fn_80074004(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[4] = 7u;   /* li r4,7 */
    cpu->gpr[5] = 7u;   /* li r5,7 */
    cpu->gpr[6] = 7u;   /* li r6,7 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x8007401Cu;
    return 0x80617420u;
}

u32 tls_native_fn_8007401C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x80074038u;
    return 0x806174C0u;
}

u32 tls_native_fn_80074050(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[4] = 255u;   /* li r4,255 */
    cpu->gpr[5] = 255u;   /* li r5,255 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x80074064u;
    return 0x80617880u;
}

u32 tls_native_fn_80074064(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[4] = 15u;   /* li r4,15 */
    cpu->gpr[5] = 14u;   /* li r5,14 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x8007407Cu;
    return 0x806173E0u;
}

u32 tls_native_fn_8007407C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 1u;   /* li r8,1 */
    cpu->lr = 0x80074098u;
    return 0x80617460u;
}

u32 tls_native_fn_80074098(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800740A8u;
    return 0x806176F0u;
}

u32 tls_native_fn_800740A8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->lr = 0x800740B0u;
    return 0x80617220u;
}

u32 tls_native_fn_800740B0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[4] = 7u;   /* li r4,7 */
    cpu->gpr[5] = 7u;   /* li r5,7 */
    cpu->gpr[6] = 7u;   /* li r6,7 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x800740C8u;
    return 0x80617420u;
}

u32 tls_native_fn_800740C8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800740E4u;
    return 0x806174C0u;
}

u32 tls_native_fn_800740E4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
    cpu->gpr[4] = 255u;   /* li r4,255 */
    cpu->gpr[5] = 255u;   /* li r5,255 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800740F8u;
    return 0x80617880u;
}

u32 tls_native_fn_800740F8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 2u;   /* li r5,2 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->gpr[7] = 15u;   /* li r7,15 */
    cpu->lr = 0x80074110u;
    return 0x806173E0u;
}

u32 tls_native_fn_80074110(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x8007412Cu;
    return 0x80617460u;
}

u32 tls_native_fn_8007412C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x8007413Cu;
    return 0x806176F0u;
}

u32 tls_native_fn_8007413C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
    cpu->lr = 0x80074144u;
    return 0x80617220u;
}

u32 tls_native_fn_80074144(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
    cpu->gpr[4] = 7u;   /* li r4,7 */
    cpu->gpr[5] = 7u;   /* li r5,7 */
    cpu->gpr[6] = 7u;   /* li r6,7 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x8007415Cu;
    return 0x80617420u;
}

u32 tls_native_fn_8007415C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x80074178u;
    return 0x806174C0u;
}

u32 tls_native_fn_80074188(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[4] = 255u;   /* li r4,255 */
    cpu->gpr[5] = 255u;   /* li r5,255 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x8007419Cu;
    return 0x80617880u;
}

u32 tls_native_fn_8007419C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[4] = 15u;   /* li r4,15 */
    cpu->gpr[5] = 14u;   /* li r5,14 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 15u;   /* li r7,15 */
    cpu->lr = 0x800741B4u;
    return 0x806173E0u;
}

u32 tls_native_fn_800741B4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    return 0x800741C0u;   /* runs off the 16 KiB chunk boundary */
}

u32 tls_native_fn_800741C0(CPUState* cpu) {
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 1u;   /* li r8,1 */
    cpu->lr = 0x800741D0u;
    return 0x80617460u;
}

u32 tls_native_fn_800741D0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800741E0u;
    return 0x806176F0u;
}

u32 tls_native_fn_800741E0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->lr = 0x800741E8u;
    return 0x80617220u;
}

u32 tls_native_fn_800741E8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[4] = 7u;   /* li r4,7 */
    cpu->gpr[5] = 7u;   /* li r5,7 */
    cpu->gpr[6] = 7u;   /* li r6,7 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x80074200u;
    return 0x80617420u;
}

u32 tls_native_fn_80074200(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x8007421Cu;
    return 0x806174C0u;
}

u32 tls_native_fn_8007421C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
    cpu->gpr[4] = 255u;   /* li r4,255 */
    cpu->gpr[5] = 255u;   /* li r5,255 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x80074230u;
    return 0x80617880u;
}

u32 tls_native_fn_80074230(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 2u;   /* li r5,2 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->gpr[7] = 15u;   /* li r7,15 */
    cpu->lr = 0x80074248u;
    return 0x806173E0u;
}

u32 tls_native_fn_80074248(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x80074264u;
    return 0x80617460u;
}

u32 tls_native_fn_80074264(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x80074274u;
    return 0x806176F0u;
}

u32 tls_native_fn_80074274(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
    cpu->lr = 0x8007427Cu;
    return 0x80617220u;
}

u32 tls_native_fn_8007427C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
    cpu->gpr[4] = 7u;   /* li r4,7 */
    cpu->gpr[5] = 7u;   /* li r5,7 */
    cpu->gpr[6] = 7u;   /* li r6,7 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x80074294u;
    return 0x80617420u;
}

u32 tls_native_fn_80074294(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[24];   /* or r3, r24, r24 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800742B0u;
    return 0x806174C0u;
}

u32 tls_native_fn_800742B0(CPUState* cpu) {
    cpu->gpr[11] = cpu->gpr[1] + 144u;   /* addi r11,r1,144 */
    cpu->lr = 0x800742B8u;
    return 0x80695ED0u;
}

u32 tls_native_fn_800742B8(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)148);   /* lwz r0,148(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 144u;   /* addi r1,r1,144 */
    return cpu->lr;   /* blr */
}
