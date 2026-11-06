/* Port of fn_800AC6DC (0x800AC6DC, game_pane.c) - 57 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 0 pieces are REFUSED rather than approximated. A piece that contains a branch is emitted as a
 * REGION (5c.46 AP-DH): the whole instruction set every path reaches, rendered as C control flow,
 * with each exit the body's own hand-over - so one row covers a piece that can end at any one of
 * several calls, or at a call on one path and its own return on another.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x800AC6DC  tls_native_fn_800AC6DC  pc  none  0x80695EA4	0x800AC6F0   # piece 0
// PORT-ROW: 0x800AC6F0  tls_native_fn_800AC6F0  pc  none   # piece 1 (returns cpu->lr)
// PORT-ROW: 0x800AC730  tls_native_fn_800AC730  pc  none  0x80615FF0	0x800AC758   # piece 2
// PORT-ROW: 0x800AC758  tls_native_fn_800AC758  pc  none  0x80616250	0x800AC780   # piece 3
// PORT-ROW: 0x800AC780  tls_native_fn_800AC780  pc  none  0x800A96AC	0x800AC794   # piece 4
// PORT-ROW: 0x800AC794  tls_native_fn_800AC794  pc  none  0x80615FF0	0x800AC7BC   # piece 5
// PORT-ROW: 0x800AC7BC  tls_native_fn_800AC7BC  pc  none  0x80616250	0x800AC7E4   # piece 6
// PORT-ROW: 0x800AC7E4  tls_native_fn_800AC7E4  pc  none  0x80614190	0x800AC7E8   # piece 7
// PORT-ROW: 0x800AC7E8  tls_native_fn_800AC7E8  pc  none  0x806167B0	0x800AC7EC   # piece 8
// PORT-ROW: 0x800AC7EC  tls_native_fn_800AC7EC  pc  none  0x800C0508	0x800AC7F8   # piece 9
// PORT-ROW: 0x800AC7F8  tls_native_fn_800AC7F8  pc  none  0x80614CC0	0x800AC80C   # piece 10
// PORT-ROW: 0x800AC80C  tls_native_fn_800AC80C  pc  none  0x80614D30	0x800AC820   # piece 11
// PORT-ROW: 0x800AC820  tls_native_fn_800AC820  pc  none  0x80615560	0x800AC82C   # piece 12
// PORT-ROW: 0x800AC82C  tls_native_fn_800AC82C  pc  none  0x80614190	0x800AC830   # piece 13
// PORT-ROW: 0x800AC830  tls_native_fn_800AC830  pc  none  0x800A981C	0x800AC85C   # piece 14
// PORT-ROW: 0x800AC85C  tls_native_fn_800AC85C  pc  none  0x800A981C	0x800AC888   # piece 15
// PORT-ROW: 0x800AC888  tls_native_fn_800AC888  pc  none  0x806179E0	0x800AC890   # piece 16
// PORT-ROW: 0x800AC890  tls_native_fn_800AC890  pc  none  0x80615D20	0x800AC898   # piece 17
// PORT-ROW: 0x800AC898  tls_native_fn_800AC898  pc  none  0x80613BB0	0x800AC8A0   # piece 18
// PORT-ROW: 0x800AC8A0  tls_native_fn_800AC8A0  pc  none  0x80613960	0x800AC8BC   # piece 19
// PORT-ROW: 0x800AC8BC  tls_native_fn_800AC8BC  pc  none  0x80613960	0x800AC8D8   # piece 20
// PORT-ROW: 0x800AC8D8  tls_native_fn_800AC8D8  pc  none  0x80613960	0x800AC8F4   # piece 21
// PORT-ROW: 0x800AC8F4  tls_native_fn_800AC8F4  pc  none  0x80613960	0x800AC910   # piece 22
// PORT-ROW: 0x800AC910  tls_native_fn_800AC910  pc  none  0x800763FC	0x800AC924   # piece 23
// PORT-ROW: 0x800AC924  tls_native_fn_800AC924  pc  none  0x800763FC	0x800AC938   # piece 24
// PORT-ROW: 0x800AC938  tls_native_fn_800AC938  pc  none  0x800763FC	0x800AC948   # piece 25
// PORT-ROW: 0x800AC948  tls_native_fn_800AC948  pc  none  0x800763FC	0x800AC958   # piece 26
// PORT-ROW: 0x800AC958  tls_native_fn_800AC958  pc  none  0x80617340	0x800AC964   # piece 27
// PORT-ROW: 0x800AC964  tls_native_fn_800AC964  pc  none  0x80617880	0x800AC978   # piece 28
// PORT-ROW: 0x800AC978  tls_native_fn_800AC978  pc  none  0x80617730	0x800AC990   # piece 29
// PORT-ROW: 0x800AC990  tls_native_fn_800AC990  pc  none  0x80617730	0x800AC9A8   # piece 30
// PORT-ROW: 0x800AC9A8  tls_native_fn_800AC9A8  pc  none  0x80617200	0x800AC9B0   # piece 31
// PORT-ROW: 0x800AC9B0  tls_native_fn_800AC9B0  pc  none  0x80617130	0x800AC9C0   # piece 32
// PORT-ROW: 0x800AC9C0  tls_native_fn_800AC9C0  pc  none  0x80617030	0x800AC9D0   # piece 33
// PORT-ROW: 0x800AC9D0  tls_native_fn_800AC9D0  pc  none  0x80617270	0x800AC9E8   # piece 34
// PORT-ROW: 0x800AC9E8  tls_native_fn_800AC9E8  pc  none  0x80616EF0	0x800ACA18   # piece 35
// PORT-ROW: 0x800ACA18  tls_native_fn_800ACA18  pc  none  0x80617340	0x800ACA24   # piece 36
// PORT-ROW: 0x800ACA24  tls_native_fn_800ACA24  pc  none  0x806173E0	0x800ACA3C   # piece 37
// PORT-ROW: 0x800ACA3C  tls_native_fn_800ACA3C  pc  none  0x80617460	0x800ACA58   # piece 38
// PORT-ROW: 0x800ACA58  tls_native_fn_800ACA58  pc  none  0x80617880	0x800ACA6C   # piece 39
// PORT-ROW: 0x800ACA6C  tls_native_fn_800ACA6C  pc  none  0x806176F0	0x800ACA7C   # piece 40
// PORT-ROW: 0x800ACA7C  tls_native_fn_800ACA7C  pc  none  0x806173E0	0x800ACA94   # piece 41
// PORT-ROW: 0x800ACA94  tls_native_fn_800ACA94  pc  none  0x80617460	0x800ACAB0   # piece 42
// PORT-ROW: 0x800ACAB0  tls_native_fn_800ACAB0  pc  none  0x80617880	0x800ACAC4   # piece 43
// PORT-ROW: 0x800ACAC4  tls_native_fn_800ACAC4  pc  none  0x806176F0	0x800ACAD4   # piece 44
// PORT-ROW: 0x800ACAD4  tls_native_fn_800ACAD4  pc  none  0x80617420	0x800ACAEC   # piece 45
// PORT-ROW: 0x800ACAEC  tls_native_fn_800ACAEC  pc  none  0x806174C0	0x800ACB08   # piece 46
// PORT-ROW: 0x800ACB08  tls_native_fn_800ACB08  pc  none   # piece 47 (returns cpu->lr)
// PORT-ROW: 0x800ACB2C  tls_native_fn_800ACB2C  pc  none  0x80617650	0x800ACB38   # piece 48
// PORT-ROW: 0x800ACB38  tls_native_fn_800ACB38  pc  none  0x806173E0	0x800ACB50   # piece 49
// PORT-ROW: 0x800ACB50  tls_native_fn_800ACB50  pc  none  0x80075DEC	0x800ACB58   # piece 50
// PORT-ROW: 0x800ACB58  tls_native_fn_800ACB58  pc  none  0x800BFB70	0x800ACB60   # piece 51
// PORT-ROW: 0x800ACB60  tls_native_fn_800ACB60  pc  none   # piece 52 (returns cpu->lr)
// PORT-ROW: 0x800ACBC8  tls_native_fn_800ACBC8  pc  none  0x8005DF90	0x800ACC2C   # piece 53
// PORT-ROW: 0x800ACC2C  tls_native_fn_800ACC2C  pc  none  0x8005DF90	0x800ACCA0   # piece 54
// PORT-ROW: 0x800ACCA0  tls_native_fn_800ACCA0  pc  none  0x80695EF0	0x800ACCA8   # piece 55
// PORT-ROW: 0x800ACCA8  tls_native_fn_800ACCA8  pc  none  ret:100   # piece 56 (returns the caller's lr from r1+100 - 4 columns?)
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

u32 tls_native_fn_800AC6DC(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-96; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -96(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)100, cpu->gpr[0]);   /* stw r0,100(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 96u;   /* addi r11,r1,96 */
    cpu->lr = 0x800AC6F0u;
    return 0x80695EA4u;
}

u32 tls_native_fn_800AC6F0(CPUState* cpu) {
    goto label_800AC6F0;   /* the region is a graph: enter at the row's pc */
label_800AC6F0:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r4,-26592(r13) */
label_800AC6F4:;
    cpu->gpr[0] = 0x43300000u;   /* lis r0,17200 */
label_800AC6F8:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r5,-26392(r13) */
label_800AC6FC:;
    cpu->gpr[29] = cpu->gpr[3];   /* or r29, r3, r3 */
label_800AC700:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)40, cpu->gpr[0]);   /* stw r0,40(r1) */
label_800AC704:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)60);   /* lwz r31,60(r4) */
label_800AC708:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)48, cpu->gpr[0]);   /* stw r0,48(r1) */
label_800AC70C:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)64);   /* lwz r30,64(r4) */
label_800AC710:;
    cpu->gpr[28] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)244);   /* lwz r28,244(r5) */
label_800AC714:;
    cpu->gpr[27] = mem_read32(cpu, cpu->gpr[5] + (u32)(s32)248);   /* lwz r27,248(r5) */
label_800AC718:;
    cpu->lr = 0x800AC71Cu;   /* the chunk's bl */
    goto label_800ACCB8;   /* INLINED: the callee cannot return, so its code is in this region */
label_800ACCB8:;
    { u32 ea = cpu->gpr[1] + (u32)(s32)-64; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -64(r1) */
label_800ACCBC:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800ACCC0:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)68, cpu->gpr[0]);   /* stw r0,68(r1) */
label_800ACCC4:;
    cpu->gpr[11] = cpu->gpr[1] + 64u;   /* addi r11,r1,64 */
label_800ACCC8:;
    cpu->lr = 0x800ACCCCu;   /* continuation of the call at 800ACCC8 */
    return 0x80695EA8u;
}

u32 tls_native_fn_800AC730(CPUState* cpu) {
    cpu->gpr[26] = cpu->gpr[3];   /* or r26, r3, r3 */
    cpu->gpr[3] = cpu->gpr[29] + 8u;   /* addi r3,r29,8 */
    cpu->gpr[4] = cpu->gpr[26];   /* or r4, r26, r26 */
    cpu->gpr[5] = cpu->gpr[28] & 0x0000FFFFu;   /* rlwinm r5,r28,0,16,31 */
    cpu->gpr[6] = cpu->gpr[27] & 0x0000FFFFu;   /* rlwinm r6,r27,0,16,31 */
    cpu->gpr[7] = 6u;   /* li r7,6 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[9] = 0u;   /* li r9,0 */
    cpu->gpr[10] = 0u;   /* li r10,0 */
    cpu->lr = 0x800AC758u;
    return 0x80615FF0u;
}

u32 tls_native_fn_800AC758(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30712);   /* lfs f1,-30712(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[29] + 8u;   /* addi r3,r29,8 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->fpr[2] = cpu->fpr[1];   /* fmr f2, f1 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->fpr[3] = cpu->fpr[1];   /* fmr f3, f1 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800AC780u;
    return 0x80616250u;
}

u32 tls_native_fn_800AC780(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26420);   /* lwz r3,-26420(r13) */
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
    cpu->gpr[5] = cpu->gpr[27];   /* or r5, r27, r27 */
    cpu->gpr[6] = 6u;   /* li r6,6 */
    cpu->lr = 0x800AC794u;
    return 0x800A96ACu;
}

u32 tls_native_fn_800AC794(CPUState* cpu) {
    cpu->gpr[25] = cpu->gpr[3];   /* or r25, r3, r3 */
    cpu->gpr[3] = cpu->gpr[29] + 40u;   /* addi r3,r29,40 */
    cpu->gpr[4] = cpu->gpr[25];   /* or r4, r25, r25 */
    cpu->gpr[5] = cpu->gpr[28] & 0x0000FFFFu;   /* rlwinm r5,r28,0,16,31 */
    cpu->gpr[6] = cpu->gpr[27] & 0x0000FFFFu;   /* rlwinm r6,r27,0,16,31 */
    cpu->gpr[7] = 6u;   /* li r7,6 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[9] = 0u;   /* li r9,0 */
    cpu->gpr[10] = 0u;   /* li r10,0 */
    cpu->lr = 0x800AC7BCu;
    return 0x80615FF0u;
}

u32 tls_native_fn_800AC7BC(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30712);   /* lfs f1,-30712(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[29] + 40u;   /* addi r3,r29,40 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->fpr[2] = cpu->fpr[1];   /* fmr f2, f1 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->fpr[3] = cpu->fpr[1];   /* fmr f3, f1 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800AC7E4u;
    return 0x80616250u;
}

u32 tls_native_fn_800AC7E4(CPUState* cpu) {
    cpu->lr = 0x800AC7E8u;
    return 0x80614190u;
}

u32 tls_native_fn_800AC7E8(CPUState* cpu) {
    cpu->lr = 0x800AC7ECu;
    return 0x806167B0u;
}

u32 tls_native_fn_800AC7EC(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800AC7F8u;
    return 0x800C0508u;
}

u32 tls_native_fn_800AC7F8(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[31] & 0x0000FFFFu;   /* rlwinm r5,r31,0,16,31 */
    cpu->gpr[6] = cpu->gpr[30] & 0x0000FFFFu;   /* rlwinm r6,r30,0,16,31 */
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800AC80Cu;
    return 0x80614CC0u;
}

u32 tls_native_fn_800AC80C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28] & 0x0000FFFFu;   /* rlwinm r3,r28,0,16,31 */
    cpu->gpr[4] = cpu->gpr[27] & 0x0000FFFFu;   /* rlwinm r4,r27,0,16,31 */
    cpu->gpr[5] = 6u;   /* li r5,6 */
    cpu->gpr[6] = 1u;   /* li r6,1 */
    cpu->lr = 0x800AC820u;
    return 0x80614D30u;
}

u32 tls_native_fn_800AC820(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->lr = 0x800AC82Cu;
    return 0x80615560u;
}

u32 tls_native_fn_800AC82C(CPUState* cpu) {
    cpu->lr = 0x800AC830u;
    return 0x80614190u;
}

u32 tls_native_fn_800AC830(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
    cpu->gpr[4] = cpu->gpr[25];   /* or r4, r25, r25 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30712);   /* lfs f2,-30712(r2) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)252);   /* lfs f1,252(r3) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[6] = cpu->gpr[27];   /* or r6, r27, r27 */
    cpu->gpr[3] = cpu->gpr[29] + 8u;   /* addi r3,r29,8 */
    cpu->gpr[7] = 6u;   /* li r7,6 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[9] = 0u;   /* li r9,0 */
    cpu->lr = 0x800AC85Cu;
    return 0x800A981Cu;
}

u32 tls_native_fn_800AC85C(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
    cpu->gpr[4] = cpu->gpr[26];   /* or r4, r26, r26 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30712);   /* lfs f1,-30712(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[28];   /* or r5, r28, r28 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)256);   /* lfs f2,256(r3) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[6] = cpu->gpr[27];   /* or r6, r27, r27 */
    cpu->gpr[3] = cpu->gpr[29] + 40u;   /* addi r3,r29,40 */
    cpu->gpr[7] = 6u;   /* li r7,6 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[9] = 0u;   /* li r9,0 */
    cpu->lr = 0x800AC888u;
    return 0x800A981Cu;
}

u32 tls_native_fn_800AC888(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->lr = 0x800AC890u;
    return 0x806179E0u;
}

u32 tls_native_fn_800AC890(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x800AC898u;
    return 0x80615D20u;
}

u32 tls_native_fn_800AC898(CPUState* cpu) {
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->lr = 0x800AC8A0u;
    return 0x80613BB0u;
}

u32 tls_native_fn_800AC8A0(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800AC8BCu;
    return 0x80613960u;
}

u32 tls_native_fn_800AC8BC(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800AC8D8u;
    return 0x80613960u;
}

u32 tls_native_fn_800AC8D8(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800AC8F4u;
    return 0x80613960u;
}

u32 tls_native_fn_800AC8F4(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800AC910u;
    return 0x80613960u;
}

u32 tls_native_fn_800AC910(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->gpr[4] = cpu->gpr[4] + 1868u;   /* addi r4,r4,1868 */
    cpu->lr = 0x800AC924u;
    return 0x800763FCu;
}

u32 tls_native_fn_800AC924(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->gpr[4] = cpu->gpr[4] + 1916u;   /* addi r4,r4,1916 */
    cpu->lr = 0x800AC938u;
    return 0x800763FCu;
}

u32 tls_native_fn_800AC938(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->gpr[4] = cpu->gpr[29] + 8u;   /* addi r4,r29,8 */
    cpu->gpr[5] = 2u;   /* li r5,2 */
    cpu->lr = 0x800AC948u;
    return 0x800763FCu;
}

u32 tls_native_fn_800AC948(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->gpr[4] = cpu->gpr[29] + 72u;   /* addi r4,r29,72 */
    cpu->gpr[5] = 3u;   /* li r5,3 */
    cpu->lr = 0x800AC958u;
    return 0x800763FCu;
}

u32 tls_native_fn_800AC958(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 3u;   /* li r4,3 */
    cpu->lr = 0x800AC964u;
    return 0x80617340u;
}

u32 tls_native_fn_800AC964(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800AC978u;
    return 0x80617880u;
}

u32 tls_native_fn_800AC978(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 2u;   /* li r6,2 */
    cpu->gpr[7] = 3u;   /* li r7,3 */
    cpu->lr = 0x800AC990u;
    return 0x80617730u;
}

u32 tls_native_fn_800AC990(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x800AC9A8u;
    return 0x80617730u;
}

u32 tls_native_fn_800AC9A8(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800AC9B0u;
    return 0x80617200u;
}

u32 tls_native_fn_800AC9B0(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800AC9C0u;
    return 0x80617130u;
}

u32 tls_native_fn_800AC9C0(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800AC9D0u;
    return 0x80617030u;
}

u32 tls_native_fn_800AC9D0(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 1u;   /* li r6,1 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->lr = 0x800AC9E8u;
    return 0x80617270u;
}

u32 tls_native_fn_800AC9E8(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30712);   /* lfs f0,-30712(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 16u;   /* addi r4,r1,16 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30704);   /* lfs f1,-30704(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = 1u;   /* li r3,1 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[0]);   /* stfs f0,16(r1) */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)20, (f32)cpu->fpr[1]);   /* stfs f1,20(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)24, (f32)cpu->fpr[0]);   /* stfs f0,24(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[1]);   /* stfs f1,28(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[0]);   /* stfs f0,32(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[0]);   /* stfs f0,36(r1) */
    cpu->lr = 0x800ACA18u;
    return 0x80616EF0u;
}

u32 tls_native_fn_800ACA18(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 4u;   /* li r4,4 */
    cpu->lr = 0x800ACA24u;
    return 0x80617340u;
}

u32 tls_native_fn_800ACA24(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 15u;   /* li r4,15 */
    cpu->gpr[5] = 15u;   /* li r5,15 */
    cpu->gpr[6] = 15u;   /* li r6,15 */
    cpu->gpr[7] = 8u;   /* li r7,8 */
    cpu->lr = 0x800ACA3Cu;
    return 0x806173E0u;
}

u32 tls_native_fn_800ACA3C(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 1u;   /* li r8,1 */
    cpu->lr = 0x800ACA58u;
    return 0x80617460u;
}

u32 tls_native_fn_800ACA58(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 3u;   /* li r4,3 */
    cpu->gpr[5] = 3u;   /* li r5,3 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800ACA6Cu;
    return 0x80617880u;
}

u32 tls_native_fn_800ACA6C(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800ACA7Cu;
    return 0x806176F0u;
}

u32 tls_native_fn_800ACA7C(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 8u;   /* li r5,8 */
    cpu->gpr[6] = 2u;   /* li r6,2 */
    cpu->gpr[7] = 15u;   /* li r7,15 */
    cpu->lr = 0x800ACA94u;
    return 0x806173E0u;
}

u32 tls_native_fn_800ACA94(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800ACAB0u;
    return 0x80617460u;
}

u32 tls_native_fn_800ACAB0(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 2u;   /* li r4,2 */
    cpu->gpr[5] = 2u;   /* li r5,2 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800ACAC4u;
    return 0x80617880u;
}

u32 tls_native_fn_800ACAC4(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800ACAD4u;
    return 0x806176F0u;
}

u32 tls_native_fn_800ACAD4(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 7u;   /* li r4,7 */
    cpu->gpr[5] = 7u;   /* li r5,7 */
    cpu->gpr[6] = 7u;   /* li r6,7 */
    cpu->gpr[7] = 5u;   /* li r7,5 */
    cpu->lr = 0x800ACAECu;
    return 0x80617420u;
}

u32 tls_native_fn_800ACAEC(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800ACB08u;
    return 0x806174C0u;
}

u32 tls_native_fn_800ACB08(CPUState* cpu) {
    goto label_800ACB08;   /* the region is a graph: enter at the row's pc */
label_800ACB08:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_800ACB0C:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)220);   /* lwz r0,220(r3) */
label_800ACB10:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800ACB14:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800ACB50;   /* 12, 2, 0x800ACB50 */
label_800ACB18:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[2] + (u32)(s32)-30708);   /* lwz r0,-30708(r2) */
label_800ACB1C:;
    cpu->gpr[4] = cpu->gpr[1] + 8u;   /* addi r4,r1,8 */
label_800ACB20:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[0]);   /* stw r0,8(r1) */
label_800ACB24:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800ACB28:;
    cpu->lr = 0x800ACB2Cu;   /* continuation of the call at 800ACB28 */
    return 0x806175F0u;
label_800ACB50:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
label_800ACB54:;
    cpu->lr = 0x800ACB58u;   /* continuation of the call at 800ACB54 */
    return 0x80075DECu;
}

u32 tls_native_fn_800ACB2C(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 13u;   /* li r4,13 */
    cpu->lr = 0x800ACB38u;
    return 0x80617650u;
}

u32 tls_native_fn_800ACB38(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 14u;   /* li r5,14 */
    cpu->gpr[6] = 2u;   /* li r6,2 */
    cpu->gpr[7] = 15u;   /* li r7,15 */
    cpu->lr = 0x800ACB50u;
    return 0x806173E0u;
}

u32 tls_native_fn_800ACB50(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->lr = 0x800ACB58u;
    return 0x80075DECu;
}

u32 tls_native_fn_800ACB58(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
    cpu->lr = 0x800ACB60u;
    return 0x800BFB70u;
}

u32 tls_native_fn_800ACB60(CPUState* cpu) {
    goto label_800ACB60;   /* the region is a graph: enter at the row's pc */
label_800ACB60:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_800ACB64:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)216);   /* lwz r0,216(r3) */
label_800ACB68:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800ACB6C:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800ACCA0;   /* 12, 2, 0x800ACCA0 */
label_800ACB70:;
    cpu->gpr[0] = cpu->gpr[31] ^ 0x80000000u;   /* xoris r0, r31, 0x8000 */
label_800ACB74:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)44, cpu->gpr[0]);   /* stw r0,44(r1) */
label_800ACB78:;
    cpu->gpr[0] = cpu->gpr[30] ^ 0x80000000u;   /* xoris r0, r30, 0x8000 */
label_800ACB7C:;
    cpu->gpr[28] = 0x80730000u;   /* lis r28,-32653 */
label_800ACB80:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
label_800ACB84:;
    cpu->gpr[4] = 4294967295u;   /* li r4,-1 */
label_800ACB88:;
    cpu->fpr[4] = tls_ldf64(cpu, cpu->gpr[28] + (u32)(s32)11240);   /* lfd f4,11240(r28) */
label_800ACB8C:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_800ACB90:;
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lfd f1,40(r1) */
label_800ACB94:;
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfd f0,48(r1) */
label_800ACB98:;
    ppc_fsubs(cpu, 3u, 1u, 4u);   /* fsubs f3, f1, f4 */
label_800ACB9C:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30696);   /* lfs f2,-30696(r2) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800ACBA0:;
    ppc_fsubs(cpu, 0u, 0u, 4u);   /* fsubs f0, f0, f4 */
label_800ACBA4:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r5,-26380(r13) */
label_800ACBA8:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30700);   /* lfs f1,-30700(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800ACBAC:;
    ppc_fdivs(cpu, 4u, 3u, 2u);   /* fdivs f4, f3, f2 */
label_800ACBB0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_800ACBB4:;
    cpu->gpr[5] = cpu->gpr[5] + 1916u;   /* addi r5,r5,1916 */
label_800ACBB8:;
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30712);   /* lfs f3,-30712(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800ACBBC:;
    ppc_fdivs(cpu, 5u, 0u, 2u);   /* fdivs f5, f0, f2 */
label_800ACBC0:;
    cpu->fpr[2] = cpu->fpr[1];   /* fmr f2, f1 */
label_800ACBC4:;
    cpu->lr = 0x800ACBC8u;   /* continuation of the call at 800ACBC4 */
    return 0x8005DF90u;
label_800ACCA0:;
    cpu->gpr[11] = cpu->gpr[1] + 96u;   /* addi r11,r1,96 */
label_800ACCA4:;
    cpu->lr = 0x800ACCA8u;   /* continuation of the call at 800ACCA4 */
    return 0x80695EF0u;
}

u32 tls_native_fn_800ACBC8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30] ^ 0x80000000u;   /* xoris r3, r30, 0x8000 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)44, cpu->gpr[3]);   /* stw r3,44(r1) */
    cpu->gpr[0] = cpu->gpr[31] ^ 0x80000000u;   /* xoris r0, r31, 0x8000 */
    cpu->fpr[4] = tls_ldf64(cpu, cpu->gpr[28] + (u32)(s32)11240);   /* lfd f4,11240(r28) */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lfd f0,40(r1) */
    cpu->gpr[5] = cpu->gpr[29] + 8u;   /* addi r5,r29,8 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[0]);   /* stw r0,52(r1) */
    cpu->gpr[4] = 4294967295u;   /* li r4,-1 */
    ppc_fsubs(cpu, 3u, 0u, 4u);   /* fsubs f3, f0, f4 */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30696);   /* lfs f5,-30696(r2) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)44, cpu->gpr[3]);   /* stw r3,44(r1) */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfd f1,48(r1) */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lfd f0,40(r1) */
    ppc_fsubs(cpu, 2u, 1u, 4u);   /* fsubs f2, f1, f4 */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30692);   /* lfs f6,-30692(r2) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
    ppc_fdivs(cpu, 7u, 3u, 5u);   /* fdivs f7, f3, f5 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30700);   /* lfs f1,-30700(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30712);   /* lfs f3,-30712(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 0u, 0u, 4u);   /* fsubs f0, f0, f4 */
    ppc_fdivs(cpu, 4u, 2u, 5u);   /* fdivs f4, f2, f5 */
    ppc_fdivs(cpu, 5u, 0u, 5u);   /* fdivs f5, f0, f5 */
    ppc_fadds(cpu, 2u, 6u, 7u);   /* fadds f2, f6, f7 */
    cpu->lr = 0x800ACC2Cu;
    return 0x8005DF90u;
}

u32 tls_native_fn_800ACC2C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[31] ^ 0x80000000u;   /* xoris r3, r31, 0x8000 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[3]);   /* stw r3,52(r1) */
    cpu->gpr[0] = cpu->gpr[30] ^ 0x80000000u;   /* xoris r0, r30, 0x8000 */
    cpu->fpr[8] = tls_ldf64(cpu, cpu->gpr[28] + (u32)(s32)11240);   /* lfd f8,11240(r28) */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfd f0,48(r1) */
    cpu->gpr[5] = cpu->gpr[29] + 72u;   /* addi r5,r29,72 */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30696);   /* lfs f5,-30696(r2) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = 4294967295u;   /* li r4,-1 */
    ppc_fsubs(cpu, 1u, 0u, 8u);   /* fsubs f1, f0, f8 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)44, cpu->gpr[0]);   /* stw r0,44(r1) */
    cpu->fpr[7] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30692);   /* lfs f7,-30692(r2) */
    cpu->ps1[7] = cpu->fpr[7];   /* lfs writes the paired-single half too */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lfd f0,40(r1) */
    ppc_fdivs(cpu, 4u, 1u, 5u);   /* fdivs f4, f1, f5 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)52, cpu->gpr[3]);   /* stw r3,52(r1) */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)44, cpu->gpr[0]);   /* stw r0,44(r1) */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)48);   /* lfd f1,48(r1) */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30712);   /* lfs f3,-30712(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 2u, 0u, 8u);   /* fsubs f2, f0, f8 */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lfd f0,40(r1) */
    ppc_fsubs(cpu, 0u, 0u, 8u);   /* fsubs f0, f0, f8 */
    ppc_fdivs(cpu, 6u, 2u, 5u);   /* fdivs f6, f2, f5 */
    ppc_fsubs(cpu, 2u, 1u, 8u);   /* fsubs f2, f1, f8 */
    ppc_fadds(cpu, 1u, 7u, 4u);   /* fadds f1, f7, f4 */
    ppc_fdivs(cpu, 4u, 2u, 5u);   /* fdivs f4, f2, f5 */
    ppc_fdivs(cpu, 5u, 0u, 5u);   /* fdivs f5, f0, f5 */
    ppc_fadds(cpu, 2u, 7u, 6u);   /* fadds f2, f7, f6 */
    cpu->lr = 0x800ACCA0u;
    return 0x8005DF90u;
}

u32 tls_native_fn_800ACCA0(CPUState* cpu) {
    cpu->gpr[11] = cpu->gpr[1] + 96u;   /* addi r11,r1,96 */
    cpu->lr = 0x800ACCA8u;
    return 0x80695EF0u;
}

u32 tls_native_fn_800ACCA8(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)100);   /* lwz r0,100(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 96u;   /* addi r1,r1,96 */
    return cpu->lr;   /* blr */
}
