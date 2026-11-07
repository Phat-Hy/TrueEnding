/* Port of fn_800AF544 (0x800AF544, game_graphic.c) - 76 of its pieces, EMITTED by tools/port_emit_pieces.py from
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
// PORT-ROW: 0x800AF544  tls_native_fn_800AF544  pc  none  0x80695E98	0x800AF558   # piece 0
// PORT-ROW: 0x800AF558  tls_native_fn_800AF558  pc  none  0x80617E00	0x800AF578   # piece 1
// PORT-ROW: 0x800AF578  tls_native_fn_800AF578  pc  none   # piece 2 (returns cpu->lr)
// PORT-ROW: 0x800AF590  tls_native_fn_800AF590  pc  none   # piece 3 (returns cpu->lr)
// PORT-ROW: 0x800AF5D8  tls_native_fn_800AF5D8  pc  none  0x80615FF0	0x800AF600   # piece 4
// PORT-ROW: 0x800AF600  tls_native_fn_800AF600  pc  none  0x80616250	0x800AF628   # piece 5
// PORT-ROW: 0x800AF628  tls_native_fn_800AF628  pc  none  0x800A96AC	0x800AF63C   # piece 6
// PORT-ROW: 0x800AF63C  tls_native_fn_800AF63C  pc  none  0x80615FF0	0x800AF664   # piece 7
// PORT-ROW: 0x800AF664  tls_native_fn_800AF664  pc  none  0x80616250	0x800AF68C   # piece 8
// PORT-ROW: 0x800AF68C  tls_native_fn_800AF68C  pc  none  0x800C0508	0x800AF698   # piece 9
// PORT-ROW: 0x800AF698  tls_native_fn_800AF698  pc  none   # piece 10 (returns cpu->lr)
// PORT-ROW: 0x800AF6AC  tls_native_fn_800AF6AC  pc  none  0x80613BB0	0x800AF6B4   # piece 11
// PORT-ROW: 0x800AF6B4  tls_native_fn_800AF6B4  pc  none  0x80615D20	0x800AF6BC   # piece 12
// PORT-ROW: 0x800AF6BC  tls_native_fn_800AF6BC  pc  none  0x80617200	0x800AF6C4   # piece 13
// PORT-ROW: 0x800AF6C4  tls_native_fn_800AF6C4  pc  none  0x800763FC	0x800AF6D8   # piece 14
// PORT-ROW: 0x800AF6D8  tls_native_fn_800AF6D8  pc  none  0x80613960	0x800AF6F4   # piece 15
// PORT-ROW: 0x800AF6F4  tls_native_fn_800AF6F4  pc  none   # piece 16 (returns cpu->lr)
// PORT-ROW: 0x800AF700  tls_native_fn_800AF700  pc  none  0x80613BB0	0x800AF708   # piece 17
// PORT-ROW: 0x800AF708  tls_native_fn_800AF708  pc  none  0x80615D20	0x800AF710   # piece 18
// PORT-ROW: 0x800AF710  tls_native_fn_800AF710  pc  none  0x80617200	0x800AF718   # piece 19
// PORT-ROW: 0x800AF718  tls_native_fn_800AF718  pc  none  0x80615D50	0x800AF738   # piece 20
// PORT-ROW: 0x800AF738  tls_native_fn_800AF738  pc  none  0x800763FC	0x800AF748   # piece 21
// PORT-ROW: 0x800AF748  tls_native_fn_800AF748  pc  none  0x800763FC	0x800AF75C   # piece 22
// PORT-ROW: 0x800AF75C  tls_native_fn_800AF75C  pc  none  0x80613960	0x800AF778   # piece 23
// PORT-ROW: 0x800AF778  tls_native_fn_800AF778  pc  none  0x80613960	0x800AF794   # piece 24
// PORT-ROW: 0x800AF794  tls_native_fn_800AF794  pc  none  0x80617130	0x800AF7A4   # piece 25
// PORT-ROW: 0x800AF7A4  tls_native_fn_800AF7A4  pc  none  0x80617030	0x800AF7B4   # piece 26
// PORT-ROW: 0x800AF7B4  tls_native_fn_800AF7B4  pc  none  0x80617270	0x800AF7CC   # piece 27
// PORT-ROW: 0x800AF7CC  tls_native_fn_800AF7CC  pc  none  0x80616EF0	0x800AF800   # piece 28
// PORT-ROW: 0x800AF800  tls_native_fn_800AF800  pc  none  0x806173E0	0x800AF818   # piece 29
// PORT-ROW: 0x800AF818  tls_native_fn_800AF818  pc  none  0x80617460	0x800AF834   # piece 30
// PORT-ROW: 0x800AF834  tls_native_fn_800AF834  pc  none  0x80617880	0x800AF848   # piece 31
// PORT-ROW: 0x800AF848  tls_native_fn_800AF848  pc  none  0x806176F0	0x800AF858   # piece 32
// PORT-ROW: 0x800AF858  tls_native_fn_800AF858  pc  none   # piece 33 (returns cpu->lr)
// PORT-ROW: 0x800AF87C  tls_native_fn_800AF87C  pc  none  0x80617460	0x800AF898   # piece 34
// PORT-ROW: 0x800AF898  tls_native_fn_800AF898  pc  none  0x80617880	0x800AF8AC   # piece 35
// PORT-ROW: 0x800AF8AC  tls_native_fn_800AF8AC  pc  none  0x806176F0	0x800AF8BC   # piece 36
// PORT-ROW: 0x800AF8BC  tls_native_fn_800AF8BC  pc  none  0x80617D50	0x800AF8D0   # piece 37
// PORT-ROW: 0x800AF8D0  tls_native_fn_800AF8D0  pc  none   # piece 38 (returns cpu->lr)
// PORT-ROW: 0x800AF8F4  tls_native_fn_800AF8F4  pc  none   # piece 39 (returns cpu->lr)
// PORT-ROW: 0x800AF910  tls_native_fn_800AF910  pc  none  0x800BFB70	0x800AF918   # piece 40
// PORT-ROW: 0x800AF918  tls_native_fn_800AF918  pc  none   # piece 41 (returns cpu->lr)
// PORT-ROW: 0x800AF938  tls_native_fn_800AF938  pc  none  0x80614D30	0x800AF94C   # piece 42
// PORT-ROW: 0x800AF94C  tls_native_fn_800AF94C  pc  none   # piece 43 (returns cpu->lr)
// PORT-ROW: 0x800AF964  tls_native_fn_800AF964  pc  none  0x80614D30	0x800AF978   # piece 44
// PORT-ROW: 0x800AF978  tls_native_fn_800AF978  pc  none  0x80615560	0x800AF984   # piece 45
// PORT-ROW: 0x800AF984  tls_native_fn_800AF984  pc  none  0x80614190	0x800AF988   # piece 46
// PORT-ROW: 0x800AF988  tls_native_fn_800AF988  pc  none  0x80075DEC	0x800AF990   # piece 47
// PORT-ROW: 0x800AF990  tls_native_fn_800AF990  pc  none  0x800A981C	0x800AF9B8   # piece 48
// PORT-ROW: 0x800AF9B8  tls_native_fn_800AF9B8  pc  none  0x800A981C	0x800AF9E0   # piece 49
// PORT-ROW: 0x800AF9E0  tls_native_fn_800AF9E0  pc  none  yield:0x800AE568,yield:0x800AF9FC,yield:0x800AFA4C   # piece 50 (returns cpu->lr)
// PORT-ROW: 0x800AFA84  tls_native_fn_800AFA84  pc  none  yield:0x800AFA4C   # piece 51 (returns cpu->lr)
// PORT-ROW: 0x800AFA9C  tls_native_fn_800AFA9C  pc  none  0x80615D20	0x800AFAA4   # piece 52
// PORT-ROW: 0x800AFAA4  tls_native_fn_800AFAA4  pc  none  0x806179E0	0x800AFAAC   # piece 53
// PORT-ROW: 0x800AFAAC  tls_native_fn_800AFAAC  pc  none  0x80617200	0x800AFAB4   # piece 54
// PORT-ROW: 0x800AFAB4  tls_native_fn_800AFAB4  pc  none   # piece 55 (returns cpu->lr)
// PORT-ROW: 0x800AFC20  tls_native_fn_800AFC20  pc  none  0x80617460	0x800AFC3C   # piece 56
// PORT-ROW: 0x800AFC3C  tls_native_fn_800AFC3C  pc  none  0x806173E0	0x800AFC54   # piece 57
// PORT-ROW: 0x800AFC54  tls_native_fn_800AFC54  pc  none  0x80617880	0x800AFC68   # piece 58
// PORT-ROW: 0x800AFC68  tls_native_fn_800AFC68  pc  none  0x80617220	0x800AFC70   # piece 59
// PORT-ROW: 0x800AFC70  tls_native_fn_800AFC70  pc  none  0x80617650	0x800AFC7C   # piece 60
// PORT-ROW: 0x800AFC7C  tls_native_fn_800AFC7C  pc  none  0x80617460	0x800AFC98   # piece 61
// PORT-ROW: 0x800AFC98  tls_native_fn_800AFC98  pc  none  0x806173E0	0x800AFCB0   # piece 62
// PORT-ROW: 0x800AFCB0  tls_native_fn_800AFCB0  pc  none  0x80617880	0x800AFCC4   # piece 63
// PORT-ROW: 0x800AFCC4  tls_native_fn_800AFCC4  pc  none  0x80617220	0x800AFCCC   # piece 64
// PORT-ROW: 0x800AFCCC  tls_native_fn_800AFCCC  pc  none  0x80613960	0x800AFCE8   # piece 65
// PORT-ROW: 0x800AFCE8  tls_native_fn_800AFCE8  pc  none  0x80613960	0x800AFD04   # piece 66
// PORT-ROW: 0x800AFD04  tls_native_fn_800AFD04  pc  none  0x800763FC	0x800AFD18   # piece 67
// PORT-ROW: 0x800AFD18  tls_native_fn_800AFD18  pc  none  0x800763FC	0x800AFD28   # piece 68
// PORT-ROW: 0x800AFD28  tls_native_fn_800AFD28  pc  none  0x80617D50	0x800AFD3C   # piece 69
// PORT-ROW: 0x800AFD3C  tls_native_fn_800AFD3C  pc  none  0x80075F58	0x800AFD54   # piece 70
// PORT-ROW: 0x800AFD54  tls_native_fn_800AFD54  pc  none  0x800BFB70	0x800AFD5C   # piece 71
// PORT-ROW: 0x800AFD5C  tls_native_fn_800AFD5C  pc  none   # piece 72 (returns cpu->lr)
// PORT-ROW: 0x800AFDC4  tls_native_fn_800AFDC4  pc  none  0x8005DF90	0x800AFE28   # piece 73
// PORT-ROW: 0x800AFE28  tls_native_fn_800AFE28  pc  none  0x80695EE4	0x800AFE30   # piece 74
// PORT-ROW: 0x800AFE30  tls_native_fn_800AFE30  pc  none  ret:180   # piece 75 (returns the caller's lr from r1+180 - 4 columns?)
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

u32 tls_native_fn_800AF544(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-176; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -176(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)180, cpu->gpr[0]);   /* stw r0,180(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 176u;   /* addi r11,r1,176 */
    cpu->lr = 0x800AF558u;
    return 0x80695E98u;
}

u32 tls_native_fn_800AF558(CPUState* cpu) {
    cpu->gpr[0] = 0x43300000u;   /* lis r0,17200 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)88, cpu->gpr[0]);   /* stw r0,88(r1) */
    cpu->gpr[24] = cpu->gpr[3];   /* or r24, r3, r3 */
    cpu->gpr[3] = 0u;   /* li r3,0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)96, cpu->gpr[0]);   /* stw r0,96(r1) */
    cpu->gpr[4] = 3u;   /* li r4,3 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800AF578u;
    return 0x80617E00u;
}

u32 tls_native_fn_800AF578(CPUState* cpu) {
    goto label_800AF578;   /* the region is a graph: enter at the row's pc */
label_800AF578:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)116);   /* lfs f1,116(r24) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800AF57C:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30592);   /* lfs f0,-30592(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800AF580:;
    cpu->gpr[29] = mem_read32(cpu, cpu->gpr[24] + (u32)(s32)4);   /* lwz r29,4(r24) */
label_800AF584:;
    ppc_fcmp(cpu, 0u, cpu->fpr[1], cpu->fpr[0], true);   /* fcmpo cr0, f1, f0 */
label_800AF588:;
    if ((cpu->cr & 0x80000000u) != 0u) goto label_800AFE28;   /* 12, 0, 0x800AFE28 */
label_800AF58C:;
    cpu->lr = 0x800AF590u;   /* continuation of the call at 800AF58C */
    return 0x806167B0u;
label_800AFE28:;
    cpu->gpr[11] = cpu->gpr[1] + 176u;   /* addi r11,r1,176 */
label_800AFE2C:;
    cpu->lr = 0x800AFE30u;   /* continuation of the call at 800AFE2C */
    return 0x80695EE4u;
}

u32 tls_native_fn_800AF590(CPUState* cpu) {
    goto label_800AF590;   /* the region is a graph: enter at the row's pc */
label_800AF590:;
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r4,-26592(r13) */
label_800AF594:;
    cpu->gpr[23] = 1u;   /* li r23,1 */
label_800AF598:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)20);   /* lwz r0,20(r29) */
label_800AF59C:;
    cpu->gpr[25] = 40u;   /* li r25,40 */
label_800AF5A0:;
    cpu->gpr[31] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)60);   /* lwz r31,60(r4) */
label_800AF5A4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r3,8(r29) */
label_800AF5A8:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800AF5AC:;
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[4] + (u32)(s32)64);   /* lwz r30,64(r4) */
label_800AF5B0:;
    { u32 sh = cpu->gpr[3] & 63u; u32 value = cpu->gpr[31]; bool ca = false;
      if (sh > 31u) { cpu->gpr[27] = (value & 0x80000000u) ? 0xFFFFFFFFu : 0u; ca = (value & 0x80000000u) != 0; }
      else { cpu->gpr[27] = (u32)((s32)value >> sh); ca = sh == 0u ? false : ((value & 0x80000000u) && ((value << (32u - sh)) != 0)); }
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }   /* sraw r27, r31, r3 */
label_800AF5B4:;
    { u32 sh = cpu->gpr[3] & 63u; u32 value = cpu->gpr[30]; bool ca = false;
      if (sh > 31u) { cpu->gpr[26] = (value & 0x80000000u) ? 0xFFFFFFFFu : 0u; ca = (value & 0x80000000u) != 0; }
      else { cpu->gpr[26] = (u32)((s32)value >> sh); ca = sh == 0u ? false : ((value & 0x80000000u) && ((value << (32u - sh)) != 0)); }
      cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }   /* sraw r26, r30, r3 */
label_800AF5B8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800AF5C4;   /* 12, 2, 0x800AF5C4 */
label_800AF5BC:;
    cpu->gpr[23] = 4u;   /* li r23,4 */
label_800AF5C0:;
    cpu->gpr[25] = 4u;   /* li r25,4 */
label_800AF5C4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26420);   /* lwz r3,-26420(r13) */
label_800AF5C8:;
    cpu->gpr[4] = cpu->gpr[27];   /* or r4, r27, r27 */
label_800AF5CC:;
    cpu->gpr[5] = cpu->gpr[26];   /* or r5, r26, r26 */
label_800AF5D0:;
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
label_800AF5D4:;
    cpu->lr = 0x800AF5D8u;   /* continuation of the call at 800AF5D4 */
    return 0x800A96ACu;
}

u32 tls_native_fn_800AF5D8(CPUState* cpu) {
    cpu->gpr[28] = cpu->gpr[3];   /* or r28, r3, r3 */
    cpu->gpr[7] = cpu->gpr[23];   /* or r7, r23, r23 */
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
    cpu->gpr[3] = cpu->gpr[24] + 8u;   /* addi r3,r24,8 */
    cpu->gpr[5] = cpu->gpr[27] & 0x0000FFFFu;   /* rlwinm r5,r27,0,16,31 */
    cpu->gpr[6] = cpu->gpr[26] & 0x0000FFFFu;   /* rlwinm r6,r26,0,16,31 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[9] = 0u;   /* li r9,0 */
    cpu->gpr[10] = 0u;   /* li r10,0 */
    cpu->lr = 0x800AF600u;
    return 0x80615FF0u;
}

u32 tls_native_fn_800AF600(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30608);   /* lfs f1,-30608(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[24] + 8u;   /* addi r3,r24,8 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->fpr[2] = cpu->fpr[1];   /* fmr f2, f1 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->fpr[3] = cpu->fpr[1];   /* fmr f3, f1 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800AF628u;
    return 0x80616250u;
}

u32 tls_native_fn_800AF628(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26420);   /* lwz r3,-26420(r13) */
    cpu->gpr[4] = cpu->gpr[27];   /* or r4, r27, r27 */
    cpu->gpr[5] = cpu->gpr[26];   /* or r5, r26, r26 */
    cpu->gpr[6] = cpu->gpr[23];   /* or r6, r23, r23 */
    cpu->lr = 0x800AF63Cu;
    return 0x800A96ACu;
}

u32 tls_native_fn_800AF63C(CPUState* cpu) {
    cpu->gpr[22] = cpu->gpr[3];   /* or r22, r3, r3 */
    cpu->gpr[7] = cpu->gpr[23];   /* or r7, r23, r23 */
    cpu->gpr[4] = cpu->gpr[22];   /* or r4, r22, r22 */
    cpu->gpr[3] = cpu->gpr[1] + 56u;   /* addi r3,r1,56 */
    cpu->gpr[5] = cpu->gpr[27] & 0x0000FFFFu;   /* rlwinm r5,r27,0,16,31 */
    cpu->gpr[6] = cpu->gpr[26] & 0x0000FFFFu;   /* rlwinm r6,r26,0,16,31 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[9] = 0u;   /* li r9,0 */
    cpu->gpr[10] = 0u;   /* li r10,0 */
    cpu->lr = 0x800AF664u;
    return 0x80615FF0u;
}

u32 tls_native_fn_800AF664(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30608);   /* lfs f1,-30608(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 56u;   /* addi r3,r1,56 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->fpr[2] = cpu->fpr[1];   /* fmr f2, f1 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->fpr[3] = cpu->fpr[1];   /* fmr f3, f1 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800AF68Cu;
    return 0x80616250u;
}

u32 tls_native_fn_800AF68C(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->lr = 0x800AF698u;
    return 0x800C0508u;
}

u32 tls_native_fn_800AF698(CPUState* cpu) {
    goto label_800AF698;   /* the region is a graph: enter at the row's pc */
label_800AF698:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)20);   /* lwz r0,20(r29) */
label_800AF69C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800AF6A0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800AF6F8;   /* 12, 2, 0x800AF6F8 */
label_800AF6A4:;
    cpu->gpr[3] = 2u;   /* li r3,2 */
label_800AF6A8:;
    cpu->lr = 0x800AF6ACu;   /* continuation of the call at 800AF6A8 */
    return 0x806179E0u;
label_800AF6F8:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800AF6FC:;
    cpu->lr = 0x800AF700u;   /* continuation of the call at 800AF6FC */
    return 0x806179E0u;
}

u32 tls_native_fn_800AF6AC(CPUState* cpu) {
    cpu->gpr[3] = 3u;   /* li r3,3 */
    cpu->lr = 0x800AF6B4u;
    return 0x80613BB0u;
}

u32 tls_native_fn_800AF6B4(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800AF6BCu;
    return 0x80615D20u;
}

u32 tls_native_fn_800AF6BC(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800AF6C4u;
    return 0x80617200u;
}

u32 tls_native_fn_800AF6C4(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
    cpu->gpr[5] = 2u;   /* li r5,2 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->gpr[4] = cpu->gpr[4] + 1868u;   /* addi r4,r4,1868 */
    cpu->lr = 0x800AF6D8u;
    return 0x800763FCu;
}

u32 tls_native_fn_800AF6D8(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800AF6F4u;
    return 0x80613960u;
}

u32 tls_native_fn_800AF6F4(CPUState* cpu) {
    goto label_800AF6F4;   /* the region is a graph: enter at the row's pc */
label_800AF6F4:;
    goto label_800AF718;   /* b 0x800AF718 */
label_800AF718:;
    cpu->gpr[3] = 4u;   /* li r3,4 */
label_800AF71C:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800AF720:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_800AF724:;
    cpu->gpr[6] = 1u;   /* li r6,1 */
label_800AF728:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800AF72C:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_800AF730:;
    cpu->gpr[9] = 2u;   /* li r9,2 */
label_800AF734:;
    cpu->lr = 0x800AF738u;   /* continuation of the call at 800AF734 */
    return 0x80615D50u;
}

u32 tls_native_fn_800AF700(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->lr = 0x800AF708u;
    return 0x80613BB0u;
}

u32 tls_native_fn_800AF708(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800AF710u;
    return 0x80615D20u;
}

u32 tls_native_fn_800AF710(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800AF718u;
    return 0x80617200u;
}

u32 tls_native_fn_800AF718(CPUState* cpu) {
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 1u;   /* li r6,1 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[9] = 2u;   /* li r9,2 */
    cpu->lr = 0x800AF738u;
    return 0x80615D50u;
}

u32 tls_native_fn_800AF738(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->gpr[4] = cpu->gpr[24] + 56u;   /* addi r4,r24,56 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800AF748u;
    return 0x800763FCu;
}

u32 tls_native_fn_800AF748(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->gpr[4] = cpu->gpr[4] + 1916u;   /* addi r4,r4,1916 */
    cpu->lr = 0x800AF75Cu;
    return 0x800763FCu;
}

u32 tls_native_fn_800AF75C(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800AF778u;
    return 0x80613960u;
}

u32 tls_native_fn_800AF778(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800AF794u;
    return 0x80613960u;
}

u32 tls_native_fn_800AF794(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800AF7A4u;
    return 0x80617130u;
}

u32 tls_native_fn_800AF7A4(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800AF7B4u;
    return 0x80617030u;
}

u32 tls_native_fn_800AF7B4(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 1u;   /* li r6,1 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->lr = 0x800AF7CCu;
    return 0x80617270u;
}

u32 tls_native_fn_800AF7CC(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30608);   /* lfs f0,-30608(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 32u;   /* addi r4,r1,32 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[13] + (u32)(s32)-32344);   /* lfs f1,-32344(r13) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-32340);   /* lwz r0,-32340(r13) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[1]);   /* stfs f1,32(r1) */
    cpu->gpr[5] = (u32)(s32)(s8)cpu->gpr[0];   /* extsb r5, r0 */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[0]);   /* stfs f0,36(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[0]);   /* stfs f0,40(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[0]);   /* stfs f0,44(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)48, (f32)cpu->fpr[1]);   /* stfs f1,48(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)52, (f32)cpu->fpr[0]);   /* stfs f0,52(r1) */
    cpu->lr = 0x800AF800u;
    return 0x80616EF0u;
}

u32 tls_native_fn_800AF800(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 15u;   /* li r4,15 */
    cpu->gpr[5] = 15u;   /* li r5,15 */
    cpu->gpr[6] = 15u;   /* li r6,15 */
    cpu->gpr[7] = 8u;   /* li r7,8 */
    cpu->lr = 0x800AF818u;
    return 0x806173E0u;
}

u32 tls_native_fn_800AF818(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800AF834u;
    return 0x80617460u;
}

u32 tls_native_fn_800AF834(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800AF848u;
    return 0x80617880u;
}

u32 tls_native_fn_800AF848(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800AF858u;
    return 0x806176F0u;
}

u32 tls_native_fn_800AF858(CPUState* cpu) {
    goto label_800AF858;   /* the region is a graph: enter at the row's pc */
label_800AF858:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)20);   /* lwz r0,20(r29) */
label_800AF85C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800AF860:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800AF8BC;   /* 12, 2, 0x800AF8BC */
label_800AF864:;
    cpu->gpr[3] = 1u;   /* li r3,1 */
label_800AF868:;
    cpu->gpr[4] = 15u;   /* li r4,15 */
label_800AF86C:;
    cpu->gpr[5] = 8u;   /* li r5,8 */
label_800AF870:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_800AF874:;
    cpu->gpr[7] = 15u;   /* li r7,15 */
label_800AF878:;
    cpu->lr = 0x800AF87Cu;   /* continuation of the call at 800AF878 */
    return 0x806173E0u;
label_800AF8BC:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800AF8C0:;
    cpu->gpr[4] = 4u;   /* li r4,4 */
label_800AF8C4:;
    cpu->gpr[5] = 1u;   /* li r5,1 */
label_800AF8C8:;
    cpu->gpr[6] = 3u;   /* li r6,3 */
label_800AF8CC:;
    cpu->lr = 0x800AF8D0u;   /* continuation of the call at 800AF8CC */
    return 0x80617D50u;
}

u32 tls_native_fn_800AF87C(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800AF898u;
    return 0x80617460u;
}

u32 tls_native_fn_800AF898(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 2u;   /* li r4,2 */
    cpu->gpr[5] = 2u;   /* li r5,2 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800AF8ACu;
    return 0x80617880u;
}

u32 tls_native_fn_800AF8AC(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800AF8BCu;
    return 0x806176F0u;
}

u32 tls_native_fn_800AF8BC(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 4u;   /* li r4,4 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 3u;   /* li r6,3 */
    cpu->lr = 0x800AF8D0u;
    return 0x80617D50u;
}

u32 tls_native_fn_800AF8D0(CPUState* cpu) {
    goto label_800AF8D0;   /* the region is a graph: enter at the row's pc */
label_800AF8D0:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r0,8(r29) */
label_800AF8D4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800AF8D8:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800AF8F8;   /* 4, 1, 0x800AF8F8 */
label_800AF8DC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
label_800AF8E0:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[27], 1) & 0xFFFFFFFEu;   /* rlwinm r6, r27, 1, 0, 30 */
label_800AF8E4:;
    cpu->gpr[7] = tls_rotl32(cpu->gpr[26], 1) & 0xFFFFFFFEu;   /* rlwinm r7, r26, 1, 0, 30 */
label_800AF8E8:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800AF8EC:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_800AF8F0:;
    cpu->lr = 0x800AF8F4u;   /* continuation of the call at 800AF8F0 */
    return 0x80075F58u;
label_800AF8F8:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
label_800AF8FC:;
    cpu->gpr[6] = cpu->gpr[27];   /* or r6, r27, r27 */
label_800AF900:;
    cpu->gpr[7] = cpu->gpr[26];   /* or r7, r26, r26 */
label_800AF904:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800AF908:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_800AF90C:;
    cpu->lr = 0x800AF910u;   /* continuation of the call at 800AF90C */
    return 0x80075F58u;
}

u32 tls_native_fn_800AF8F4(CPUState* cpu) {
    goto label_800AF8F4;   /* the region is a graph: enter at the row's pc */
label_800AF8F4:;
    goto label_800AF910;   /* b 0x800AF910 */
label_800AF910:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_800AF914:;
    cpu->lr = 0x800AF918u;   /* continuation of the call at 800AF914 */
    return 0x800BFB70u;
}

u32 tls_native_fn_800AF910(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
    cpu->lr = 0x800AF918u;
    return 0x800BFB70u;
}

u32 tls_native_fn_800AF918(CPUState* cpu) {
    goto label_800AF918;   /* the region is a graph: enter at the row's pc */
label_800AF918:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)8);   /* lwz r0,8(r29) */
label_800AF91C:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800AF920:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800AF950;   /* 4, 1, 0x800AF950 */
label_800AF924:;
    cpu->gpr[5] = tls_rotl32(cpu->gpr[27], 1) & 0x0000FFFEu;   /* rlwinm r5, r27, 1, 16, 30 */
label_800AF928:;
    cpu->gpr[6] = tls_rotl32(cpu->gpr[26], 1) & 0x0000FFFEu;   /* rlwinm r6, r26, 1, 16, 30 */
label_800AF92C:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800AF930:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800AF934:;
    cpu->lr = 0x800AF938u;   /* continuation of the call at 800AF934 */
    return 0x80614CC0u;
label_800AF950:;
    cpu->gpr[5] = cpu->gpr[27] & 0x0000FFFFu;   /* rlwinm r5,r27,0,16,31 */
label_800AF954:;
    cpu->gpr[6] = cpu->gpr[26] & 0x0000FFFFu;   /* rlwinm r6,r26,0,16,31 */
label_800AF958:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800AF95C:;
    cpu->gpr[4] = 0u;   /* li r4,0 */
label_800AF960:;
    cpu->lr = 0x800AF964u;   /* continuation of the call at 800AF960 */
    return 0x80614CC0u;
}

u32 tls_native_fn_800AF938(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[25];   /* or r5, r25, r25 */
    cpu->gpr[3] = cpu->gpr[27] & 0x0000FFFFu;   /* rlwinm r3,r27,0,16,31 */
    cpu->gpr[4] = cpu->gpr[26] & 0x0000FFFFu;   /* rlwinm r4,r26,0,16,31 */
    cpu->gpr[6] = 1u;   /* li r6,1 */
    cpu->lr = 0x800AF94Cu;
    return 0x80614D30u;
}

u32 tls_native_fn_800AF94C(CPUState* cpu) {
    goto label_800AF94C;   /* the region is a graph: enter at the row's pc */
label_800AF94C:;
    goto label_800AF978;   /* b 0x800AF978 */
label_800AF978:;
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
label_800AF97C:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_800AF980:;
    cpu->lr = 0x800AF984u;   /* continuation of the call at 800AF980 */
    return 0x80615560u;
}

u32 tls_native_fn_800AF964(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[25];   /* or r5, r25, r25 */
    cpu->gpr[3] = cpu->gpr[27] & 0x0000FFFFu;   /* rlwinm r3,r27,0,16,31 */
    cpu->gpr[4] = cpu->gpr[26] & 0x0000FFFFu;   /* rlwinm r4,r26,0,16,31 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->lr = 0x800AF978u;
    return 0x80614D30u;
}

u32 tls_native_fn_800AF978(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28];   /* or r3, r28, r28 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->lr = 0x800AF984u;
    return 0x80615560u;
}

u32 tls_native_fn_800AF984(CPUState* cpu) {
    cpu->lr = 0x800AF988u;
    return 0x80614190u;
}

u32 tls_native_fn_800AF988(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->lr = 0x800AF990u;
    return 0x80075DECu;
}

u32 tls_native_fn_800AF990(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30612);   /* lfs f1,-30612(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[22];   /* or r4, r22, r22 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30608);   /* lfs f2,-30608(r2) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[27];   /* or r5, r27, r27 */
    cpu->gpr[6] = cpu->gpr[26];   /* or r6, r26, r26 */
    cpu->gpr[7] = cpu->gpr[25];   /* or r7, r25, r25 */
    cpu->gpr[3] = cpu->gpr[24] + 8u;   /* addi r3,r24,8 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[9] = 0u;   /* li r9,0 */
    cpu->lr = 0x800AF9B8u;
    return 0x800A981Cu;
}

u32 tls_native_fn_800AF9B8(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30608);   /* lfs f1,-30608(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30612);   /* lfs f2,-30612(r2) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = cpu->gpr[27];   /* or r5, r27, r27 */
    cpu->gpr[6] = cpu->gpr[26];   /* or r6, r26, r26 */
    cpu->gpr[7] = cpu->gpr[25];   /* or r7, r25, r25 */
    cpu->gpr[3] = cpu->gpr[1] + 56u;   /* addi r3,r1,56 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[9] = 0u;   /* li r9,0 */
    cpu->lr = 0x800AF9E0u;
    return 0x800A981Cu;
}

u32 tls_native_fn_800AF9E0(CPUState* cpu) {
    goto label_800AF9E0;   /* the region is a graph: enter at the row's pc */
label_800AE568:;
    cpu->downcount -= 25u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-368; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -368(r1) */
label_800AE56C:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800AE570:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)372, cpu->gpr[0]);   /* stw r0,372(r1) */
label_800AE574:;
    cpu->gpr[11] = cpu->gpr[1] + 208u;   /* addi r11,r1,208 */
label_800AE578:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)352, cpu->fpr[31]);   /* stfd f31,352(r1) */
label_800AE57C:;
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)360, false, 0u, false, 0x800AE57Cu);   /* psq_st f31, 360(r1), 0, 0 */
label_800AE580:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)336, cpu->fpr[30]);   /* stfd f30,336(r1) */
label_800AE584:;
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)344, false, 0u, false, 0x800AE584u);   /* psq_st f30, 344(r1), 0, 0 */
label_800AE588:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)320, cpu->fpr[29]);   /* stfd f29,320(r1) */
label_800AE58C:;
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)328, false, 0u, false, 0x800AE58Cu);   /* psq_st f29, 328(r1), 0, 0 */
label_800AE590:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)304, cpu->fpr[28]);   /* stfd f28,304(r1) */
label_800AE594:;
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)312, false, 0u, false, 0x800AE594u);   /* psq_st f28, 312(r1), 0, 0 */
label_800AE598:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)288, cpu->fpr[27]);   /* stfd f27,288(r1) */
label_800AE59C:;
    ppc_psq_store_inline(cpu, 27u, cpu->gpr[1] + (u32)(s32)296, false, 0u, false, 0x800AE59Cu);   /* psq_st f27, 296(r1), 0, 0 */
label_800AE5A0:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)272, cpu->fpr[26]);   /* stfd f26,272(r1) */
label_800AE5A4:;
    ppc_psq_store_inline(cpu, 26u, cpu->gpr[1] + (u32)(s32)280, false, 0u, false, 0x800AE5A4u);   /* psq_st f26, 280(r1), 0, 0 */
label_800AE5A8:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)256, cpu->fpr[25]);   /* stfd f25,256(r1) */
label_800AE5AC:;
    ppc_psq_store_inline(cpu, 25u, cpu->gpr[1] + (u32)(s32)264, false, 0u, false, 0x800AE5ACu);   /* psq_st f25, 264(r1), 0, 0 */
label_800AE5B0:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)240, cpu->fpr[24]);   /* stfd f24,240(r1) */
label_800AE5B4:;
    ppc_psq_store_inline(cpu, 24u, cpu->gpr[1] + (u32)(s32)248, false, 0u, false, 0x800AE5B4u);   /* psq_st f24, 248(r1), 0, 0 */
label_800AE5B8:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)224, cpu->fpr[23]);   /* stfd f23,224(r1) */
label_800AE5BC:;
    ppc_psq_store_inline(cpu, 23u, cpu->gpr[1] + (u32)(s32)232, false, 0u, false, 0x800AE5BCu);   /* psq_st f23, 232(r1), 0, 0 */
label_800AE5C0:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)208, cpu->fpr[22]);   /* stfd f22,208(r1) */
label_800AE5C4:;
    ppc_psq_store_inline(cpu, 22u, cpu->gpr[1] + (u32)(s32)216, false, 0u, false, 0x800AE5C4u);   /* psq_st f22, 216(r1), 0, 0 */
label_800AE5C8:;
    cpu->lr = 0x800AE5CCu;   /* continuation of the call at 800AE5C8 */
    return 0x80695EA4u;
label_800AF9E0:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)24);   /* lwz r0,24(r29) */
label_800AF9E4:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800AF9E8:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800AF9F4;   /* 12, 2, 0x800AF9F4 */
label_800AF9EC:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(2u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 2 */
label_800AF9F0:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800AFA3C;   /* 4, 2, 0x800AFA3C */
label_800AF9F4:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[22] = 0u;   /* li r22,0 */
label_800AF9F8:;
    goto label_800AFA2C;   /* b 0x800AFA2C */
label_800AF9FC:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)108);   /* lfs f1,108(r24) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800AFA00:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_800AFA04:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)112);   /* lfs f2,112(r24) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800AFA08:;
    cpu->gpr[5] = cpu->gpr[27];   /* or r5, r27, r27 */
label_800AFA0C:;
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)28);   /* lfs f3,28(r29) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800AFA10:;
    cpu->gpr[6] = cpu->gpr[26];   /* or r6, r26, r26 */
label_800AFA14:;
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)32);   /* lfs f4,32(r29) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_800AFA18:;
    cpu->gpr[7] = cpu->gpr[25];   /* or r7, r25, r25 */
label_800AFA1C:;
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)36);   /* lfs f5,36(r29) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_800AFA20:;
    cpu->gpr[3] = cpu->gpr[24] + 8u;   /* addi r3,r24,8 */
label_800AFA24:;
    cpu->lr = 0x800AFA28u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800AE568u;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_800AE568;   /* INLINED: the callee cannot return, so its code is in this region */
label_800AFA2C:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)12);   /* lwz r0,12(r29) */
label_800AFA30:;
    { s32 val_a = (s32)(cpu->gpr[22]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r22, r0 */
label_800AFA34:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800AF9FCu;   /* loop yield: hand the head back */
        goto label_800AF9FC;
    }   /* 12, 0, 0x800AF9FC */
label_800AFA38:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    goto label_800AFA94;   /* b 0x800AFA94 */
label_800AFA3C:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(1u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 1 */
label_800AFA40:;
    if ((cpu->cr & 0x20000000u) == 0u) goto label_800AFA94;   /* 4, 2, 0x800AFA94 */
label_800AFA44:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[22] = 0u;   /* li r22,0 */
label_800AFA48:;
    goto label_800AFA88;   /* b 0x800AFA88 */
label_800AFA4C:;
    cpu->downcount -= 14u;   /* the chunk pays this on entry */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)108);   /* lfs f3,108(r24) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800AFA50:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_800AFA54:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)28);   /* lfs f1,28(r29) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800AFA58:;
    cpu->gpr[5] = cpu->gpr[27];   /* or r5, r27, r27 */
label_800AFA5C:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)112);   /* lfs f2,112(r24) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800AFA60:;
    cpu->gpr[6] = cpu->gpr[26];   /* or r6, r26, r26 */
label_800AFA64:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)32);   /* lfs f0,32(r29) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800AFA68:;
    ppc_fmuls(cpu, 1u, 3u, 1u);   /* fmuls f1, f3, f1 */
label_800AFA6C:;
    cpu->gpr[7] = cpu->gpr[25];   /* or r7, r25, r25 */
label_800AFA70:;
    cpu->gpr[3] = cpu->gpr[24] + 8u;   /* addi r3,r24,8 */
label_800AFA74:;
    ppc_fmuls(cpu, 2u, 2u, 0u);   /* fmuls f2, f2, f0 */
label_800AFA78:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_800AFA7C:;
    cpu->gpr[9] = 1u;   /* li r9,1 */
label_800AFA80:;
    cpu->lr = 0x800AFA84u;   /* continuation of the call at 800AFA80 */
    return 0x800A981Cu;
label_800AFA88:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)12);   /* lwz r0,12(r29) */
label_800AFA8C:;
    { s32 val_a = (s32)(cpu->gpr[22]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r22, r0 */
label_800AFA90:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800AFA4Cu;   /* loop yield: hand the head back */
        goto label_800AFA4C;
    }   /* 12, 0, 0x800AFA4C */
label_800AFA94:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 2u;   /* li r3,2 */
label_800AFA98:;
    cpu->lr = 0x800AFA9Cu;   /* continuation of the call at 800AFA98 */
    return 0x80613BB0u;
}

u32 tls_native_fn_800AFA84(CPUState* cpu) {
    goto label_800AFA84;   /* the region is a graph: enter at the row's pc */
label_800AFA4C:;
    cpu->downcount -= 14u;   /* the chunk pays this on entry */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)108);   /* lfs f3,108(r24) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800AFA50:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_800AFA54:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)28);   /* lfs f1,28(r29) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800AFA58:;
    cpu->gpr[5] = cpu->gpr[27];   /* or r5, r27, r27 */
label_800AFA5C:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)112);   /* lfs f2,112(r24) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800AFA60:;
    cpu->gpr[6] = cpu->gpr[26];   /* or r6, r26, r26 */
label_800AFA64:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)32);   /* lfs f0,32(r29) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800AFA68:;
    ppc_fmuls(cpu, 1u, 3u, 1u);   /* fmuls f1, f3, f1 */
label_800AFA6C:;
    cpu->gpr[7] = cpu->gpr[25];   /* or r7, r25, r25 */
label_800AFA70:;
    cpu->gpr[3] = cpu->gpr[24] + 8u;   /* addi r3,r24,8 */
label_800AFA74:;
    ppc_fmuls(cpu, 2u, 2u, 0u);   /* fmuls f2, f2, f0 */
label_800AFA78:;
    cpu->gpr[8] = 0u;   /* li r8,0 */
label_800AFA7C:;
    cpu->gpr[9] = 1u;   /* li r9,1 */
label_800AFA80:;
    cpu->lr = 0x800AFA84u;   /* continuation of the call at 800AFA80 */
    return 0x800A981Cu;
label_800AFA84:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[22] = cpu->gpr[22] + 1u;   /* addi r22,r22,1 */
label_800AFA88:;
    cpu->downcount -= 3u;   /* the chunk pays this on entry */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[29] + (u32)(s32)12);   /* lwz r0,12(r29) */
label_800AFA8C:;
    { s32 val_a = (s32)(cpu->gpr[22]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r22, r0 */
label_800AFA90:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800AFA4Cu;   /* loop yield: hand the head back */
        goto label_800AFA4C;
    }   /* 12, 0, 0x800AFA4C */
label_800AFA94:;
    cpu->downcount -= 2u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 2u;   /* li r3,2 */
label_800AFA98:;
    cpu->lr = 0x800AFA9Cu;   /* continuation of the call at 800AFA98 */
    return 0x80613BB0u;
}

u32 tls_native_fn_800AFA9C(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x800AFAA4u;
    return 0x80615D20u;
}

u32 tls_native_fn_800AFAA4(CPUState* cpu) {
    cpu->gpr[3] = 2u;   /* li r3,2 */
    cpu->lr = 0x800AFAACu;
    return 0x806179E0u;
}

u32 tls_native_fn_800AFAAC(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x800AFAB4u;
    return 0x80617200u;
}

u32 tls_native_fn_800AFAB4(CPUState* cpu) {
    goto label_800AFAB4;   /* the region is a graph: enter at the row's pc */
label_800AFAB4:;
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)40);   /* lfs f5,40(r29) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
label_800AFAB8:;
    cpu->fpr[4] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)40);   /* lfs f4,40(r24) */
    cpu->ps1[4] = cpu->fpr[4];   /* lfs writes the paired-single half too */
label_800AFABC:;
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)44);   /* lfs f3,44(r29) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800AFAC0:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)44);   /* lfs f1,44(r24) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800AFAC4:;
    ppc_fsubs(cpu, 6u, 5u, 4u);   /* fsubs f6, f5, f4 */
label_800AFAC8:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)48);   /* lfs f2,48(r29) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800AFACC:;
    ppc_fsubs(cpu, 7u, 3u, 1u);   /* fsubs f7, f3, f1 */
label_800AFAD0:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)48);   /* lfs f0,48(r24) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800AFAD4:;
    cpu->fpr[3] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[6]) & 0x7FFFFFFFFFFFFFFFull);   /* fabs f3, f6 */
label_800AFAD8:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)52);   /* lfs f1,52(r29) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800AFADC:;
    ppc_fsubs(cpu, 8u, 2u, 0u);   /* fsubs f8, f2, f0 */
label_800AFAE0:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)52);   /* lfs f0,52(r24) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800AFAE4:;
    ppc_frsp(cpu, 2u, 3u);   /* frsp f2, f3 */
label_800AFAE8:;
    cpu->fpr[9] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30584);   /* lfs f9,-30584(r2) */
    cpu->ps1[9] = cpu->fpr[9];   /* lfs writes the paired-single half too */
label_800AFAEC:;
    ppc_fsubs(cpu, 1u, 1u, 0u);   /* fsubs f1, f1, f0 */
label_800AFAF0:;
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30588);   /* lfs f3,-30588(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800AFAF4:;
    ppc_fcmp(cpu, 0u, cpu->fpr[2], cpu->fpr[9], true);   /* fcmpo cr0, f2, f9 */
label_800AFAF8:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800AFB08;   /* 4, 1, 0x800AFB08 */
label_800AFAFC:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[6], cpu->fpr[3], cpu->fpr[4], true, false, false, &r)) cpu->fpr[0] = cpu->ps1[0] = r; }   /* fmadds f0, f6, f3, f4 */
label_800AFB00:;
    tls_stf32(cpu, cpu->gpr[24] + (u32)(s32)40, (f32)cpu->fpr[0]);   /* stfs f0,40(r24) */
label_800AFB04:;
    goto label_800AFB0C;   /* b 0x800AFB0C */
label_800AFB08:;
    tls_stf32(cpu, cpu->gpr[24] + (u32)(s32)40, (f32)cpu->fpr[5]);   /* stfs f5,40(r24) */
label_800AFB0C:;
    cpu->fpr[0] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[7]) & 0x7FFFFFFFFFFFFFFFull);   /* fabs f0, f7 */
label_800AFB10:;
    ppc_frsp(cpu, 0u, 0u);   /* frsp f0, f0 */
label_800AFB14:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[9], true);   /* fcmpo cr0, f0, f9 */
label_800AFB18:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800AFB2C;   /* 4, 1, 0x800AFB2C */
label_800AFB1C:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)44);   /* lfs f0,44(r24) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800AFB20:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[7], cpu->fpr[3], cpu->fpr[0], true, false, false, &r)) cpu->fpr[0] = cpu->ps1[0] = r; }   /* fmadds f0, f7, f3, f0 */
label_800AFB24:;
    tls_stf32(cpu, cpu->gpr[24] + (u32)(s32)44, (f32)cpu->fpr[0]);   /* stfs f0,44(r24) */
label_800AFB28:;
    goto label_800AFB34;   /* b 0x800AFB34 */
label_800AFB2C:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)44);   /* lfs f0,44(r29) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800AFB30:;
    tls_stf32(cpu, cpu->gpr[24] + (u32)(s32)44, (f32)cpu->fpr[0]);   /* stfs f0,44(r24) */
label_800AFB34:;
    cpu->fpr[0] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[8]) & 0x7FFFFFFFFFFFFFFFull);   /* fabs f0, f8 */
label_800AFB38:;
    ppc_frsp(cpu, 0u, 0u);   /* frsp f0, f0 */
label_800AFB3C:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[9], true);   /* fcmpo cr0, f0, f9 */
label_800AFB40:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800AFB54;   /* 4, 1, 0x800AFB54 */
label_800AFB44:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)48);   /* lfs f0,48(r24) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800AFB48:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[8], cpu->fpr[3], cpu->fpr[0], true, false, false, &r)) cpu->fpr[0] = cpu->ps1[0] = r; }   /* fmadds f0, f8, f3, f0 */
label_800AFB4C:;
    tls_stf32(cpu, cpu->gpr[24] + (u32)(s32)48, (f32)cpu->fpr[0]);   /* stfs f0,48(r24) */
label_800AFB50:;
    goto label_800AFB5C;   /* b 0x800AFB5C */
label_800AFB54:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)48);   /* lfs f0,48(r29) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800AFB58:;
    tls_stf32(cpu, cpu->gpr[24] + (u32)(s32)48, (f32)cpu->fpr[0]);   /* stfs f0,48(r24) */
label_800AFB5C:;
    cpu->fpr[0] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[1]) & 0x7FFFFFFFFFFFFFFFull);   /* fabs f0, f1 */
label_800AFB60:;
    ppc_frsp(cpu, 0u, 0u);   /* frsp f0, f0 */
label_800AFB64:;
    ppc_fcmp(cpu, 0u, cpu->fpr[0], cpu->fpr[9], true);   /* fcmpo cr0, f0, f9 */
label_800AFB68:;
    if ((cpu->cr & 0x40000000u) == 0u) goto label_800AFB7C;   /* 4, 1, 0x800AFB7C */
label_800AFB6C:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)52);   /* lfs f0,52(r24) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800AFB70:;
    { f64 r; if (ppc_fma(cpu, cpu->fpr[1], cpu->fpr[3], cpu->fpr[0], true, false, false, &r)) cpu->fpr[0] = cpu->ps1[0] = r; }   /* fmadds f0, f1, f3, f0 */
label_800AFB74:;
    tls_stf32(cpu, cpu->gpr[24] + (u32)(s32)52, (f32)cpu->fpr[0]);   /* stfs f0,52(r24) */
label_800AFB78:;
    goto label_800AFB84;   /* b 0x800AFB84 */
label_800AFB7C:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[29] + (u32)(s32)52);   /* lfs f0,52(r29) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800AFB80:;
    tls_stf32(cpu, cpu->gpr[24] + (u32)(s32)52, (f32)cpu->fpr[0]);   /* stfs f0,52(r24) */
label_800AFB84:;
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)116);   /* lfs f3,116(r24) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800AFB88:;
    cpu->gpr[4] = cpu->gpr[1] + 12u;   /* addi r4,r1,12 */
label_800AFB8C:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)52);   /* lfs f1,52(r24) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800AFB90:;
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800AFB94:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)48);   /* lfs f0,48(r24) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800AFB98:;
    ppc_fmuls(cpu, 4u, 1u, 3u);   /* fmuls f4, f1, f3 */
label_800AFB9C:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)44);   /* lfs f2,44(r24) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800AFBA0:;
    ppc_fmuls(cpu, 5u, 0u, 3u);   /* fmuls f5, f0, f3 */
label_800AFBA4:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[24] + (u32)(s32)40);   /* lfs f1,40(r24) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800AFBA8:;
    ppc_fmuls(cpu, 2u, 2u, 3u);   /* fmuls f2, f2, f3 */
label_800AFBAC:;
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30580);   /* lfs f0,-30580(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
label_800AFBB0:;
    ppc_fmuls(cpu, 6u, 1u, 3u);   /* fmuls f6, f1, f3 */
label_800AFBB4:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)20, (f32)cpu->fpr[2]);   /* stfs f2,20(r1) */
label_800AFBB8:;
    ppc_fmuls(cpu, 1u, 0u, 5u);   /* fmuls f1, f0, f5 */
label_800AFBBC:;
    ppc_fmuls(cpu, 2u, 0u, 2u);   /* fmuls f2, f0, f2 */
label_800AFBC0:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[6]);   /* stfs f6,16(r1) */
label_800AFBC4:;
    ppc_fmuls(cpu, 3u, 0u, 6u);   /* fmuls f3, f0, f6 */
label_800AFBC8:;
    ppc_fmuls(cpu, 0u, 0u, 4u);   /* fmuls f0, f0, f4 */
label_800AFBCC:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)24, (f32)cpu->fpr[5]);   /* stfs f5,24(r1) */
label_800AFBD0:;
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[2], true, &r)) cpu->fpr[2] = tls_f64_from_bits(r); }   /* fctiwz f2, f2 */
label_800AFBD4:;
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[3], true, &r)) cpu->fpr[3] = tls_f64_from_bits(r); }   /* fctiwz f3, f3 */
label_800AFBD8:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[4]);   /* stfs f4,28(r1) */
label_800AFBDC:;
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[1], true, &r)) cpu->fpr[1] = tls_f64_from_bits(r); }   /* fctiwz f1, f1 */
label_800AFBE0:;
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[0], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f0 */
label_800AFBE4:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)112, cpu->fpr[2]);   /* stfd f2,112(r1) */
label_800AFBE8:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)104, cpu->fpr[3]);   /* stfd f3,104(r1) */
label_800AFBEC:;
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)116);   /* lwz r6,116(r1) */
label_800AFBF0:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)120, cpu->fpr[1]);   /* stfd f1,120(r1) */
label_800AFBF4:;
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)108);   /* lwz r7,108(r1) */
label_800AFBF8:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)128, cpu->fpr[0]);   /* stfd f0,128(r1) */
label_800AFBFC:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)124);   /* lwz r5,124(r1) */
label_800AFC00:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lwz r0,132(r1) */
label_800AFC04:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)8, (u8)cpu->gpr[7]);   /* stb r7,8(r1) */
label_800AFC08:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)9, (u8)cpu->gpr[6]);   /* stb r6,9(r1) */
label_800AFC0C:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)10, (u8)cpu->gpr[5]);   /* stb r5,10(r1) */
label_800AFC10:;
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)11, (u8)cpu->gpr[0]);   /* stb r0,11(r1) */
label_800AFC14:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r0,8(r1) */
label_800AFC18:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r1) */
label_800AFC1C:;
    cpu->lr = 0x800AFC20u;   /* continuation of the call at 800AFC1C */
    return 0x806175F0u;
}

u32 tls_native_fn_800AFC20(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800AFC3Cu;
    return 0x80617460u;
}

u32 tls_native_fn_800AFC3C(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 15u;   /* li r4,15 */
    cpu->gpr[5] = 15u;   /* li r5,15 */
    cpu->gpr[6] = 15u;   /* li r6,15 */
    cpu->gpr[7] = 8u;   /* li r7,8 */
    cpu->lr = 0x800AFC54u;
    return 0x806173E0u;
}

u32 tls_native_fn_800AFC54(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800AFC68u;
    return 0x80617880u;
}

u32 tls_native_fn_800AFC68(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x800AFC70u;
    return 0x80617220u;
}

u32 tls_native_fn_800AFC70(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 12u;   /* li r4,12 */
    cpu->lr = 0x800AFC7Cu;
    return 0x80617650u;
}

u32 tls_native_fn_800AFC7C(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800AFC98u;
    return 0x80617460u;
}

u32 tls_native_fn_800AFC98(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 15u;   /* li r4,15 */
    cpu->gpr[5] = 8u;   /* li r5,8 */
    cpu->gpr[6] = 14u;   /* li r6,14 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->lr = 0x800AFCB0u;
    return 0x806173E0u;
}

u32 tls_native_fn_800AFCB0(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800AFCC4u;
    return 0x80617880u;
}

u32 tls_native_fn_800AFCC4(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800AFCCCu;
    return 0x80617220u;
}

u32 tls_native_fn_800AFCCC(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800AFCE8u;
    return 0x80613960u;
}

u32 tls_native_fn_800AFCE8(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800AFD04u;
    return 0x80613960u;
}

u32 tls_native_fn_800AFD04(CPUState* cpu) {
    cpu->gpr[4] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r4,-26380(r13) */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->gpr[4] = cpu->gpr[4] + 1868u;   /* addi r4,r4,1868 */
    cpu->lr = 0x800AFD18u;
    return 0x800763FCu;
}

u32 tls_native_fn_800AFD18(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->gpr[4] = cpu->gpr[24] + 8u;   /* addi r4,r24,8 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->lr = 0x800AFD28u;
    return 0x800763FCu;
}

u32 tls_native_fn_800AFD28(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 4u;   /* li r4,4 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 3u;   /* li r6,3 */
    cpu->lr = 0x800AFD3Cu;
    return 0x80617D50u;
}

u32 tls_native_fn_800AFD3C(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->gpr[6] = cpu->gpr[31];   /* or r6, r31, r31 */
    cpu->gpr[7] = cpu->gpr[30];   /* or r7, r30, r30 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800AFD54u;
    return 0x80075F58u;
}

u32 tls_native_fn_800AFD54(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
    cpu->lr = 0x800AFD5Cu;
    return 0x800BFB70u;
}

u32 tls_native_fn_800AFD5C(CPUState* cpu) {
    goto label_800AFD5C;   /* the region is a graph: enter at the row's pc */
label_800AFD5C:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_800AFD60:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)616);   /* lwz r0,616(r3) */
label_800AFD64:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800AFD68:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800AFE28;   /* 12, 2, 0x800AFE28 */
label_800AFD6C:;
    cpu->gpr[0] = cpu->gpr[31] ^ 0x80000000u;   /* xoris r0, r31, 0x8000 */
label_800AFD70:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)92, cpu->gpr[0]);   /* stw r0,92(r1) */
label_800AFD74:;
    cpu->gpr[0] = cpu->gpr[30] ^ 0x80000000u;   /* xoris r0, r30, 0x8000 */
label_800AFD78:;
    cpu->gpr[25] = 0x80730000u;   /* lis r25,-32653 */
label_800AFD7C:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)100, cpu->gpr[0]);   /* stw r0,100(r1) */
label_800AFD80:;
    cpu->gpr[4] = 4294967295u;   /* li r4,-1 */
label_800AFD84:;
    cpu->fpr[4] = tls_ldf64(cpu, cpu->gpr[25] + (u32)(s32)11384);   /* lfd f4,11384(r25) */
label_800AFD88:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_800AFD8C:;
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)88);   /* lfd f1,88(r1) */
label_800AFD90:;
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfd f0,96(r1) */
label_800AFD94:;
    ppc_fsubs(cpu, 3u, 1u, 4u);   /* fsubs f3, f1, f4 */
label_800AFD98:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30572);   /* lfs f2,-30572(r2) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800AFD9C:;
    ppc_fsubs(cpu, 0u, 0u, 4u);   /* fsubs f0, f0, f4 */
label_800AFDA0:;
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r5,-26380(r13) */
label_800AFDA4:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30576);   /* lfs f1,-30576(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800AFDA8:;
    ppc_fdivs(cpu, 4u, 3u, 2u);   /* fdivs f4, f3, f2 */
label_800AFDAC:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_800AFDB0:;
    cpu->gpr[5] = cpu->gpr[5] + 1916u;   /* addi r5,r5,1916 */
label_800AFDB4:;
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30608);   /* lfs f3,-30608(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800AFDB8:;
    ppc_fdivs(cpu, 5u, 0u, 2u);   /* fdivs f5, f0, f2 */
label_800AFDBC:;
    cpu->fpr[2] = cpu->fpr[1];   /* fmr f2, f1 */
label_800AFDC0:;
    cpu->lr = 0x800AFDC4u;   /* continuation of the call at 800AFDC0 */
    return 0x8005DF90u;
label_800AFE28:;
    cpu->gpr[11] = cpu->gpr[1] + 176u;   /* addi r11,r1,176 */
label_800AFE2C:;
    cpu->lr = 0x800AFE30u;   /* continuation of the call at 800AFE2C */
    return 0x80695EE4u;
}

u32 tls_native_fn_800AFDC4(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30] ^ 0x80000000u;   /* xoris r3, r30, 0x8000 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)92, cpu->gpr[3]);   /* stw r3,92(r1) */
    cpu->gpr[0] = cpu->gpr[31] ^ 0x80000000u;   /* xoris r0, r31, 0x8000 */
    cpu->fpr[4] = tls_ldf64(cpu, cpu->gpr[25] + (u32)(s32)11384);   /* lfd f4,11384(r25) */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)88);   /* lfd f0,88(r1) */
    cpu->gpr[5] = cpu->gpr[24] + 8u;   /* addi r5,r24,8 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)100, cpu->gpr[0]);   /* stw r0,100(r1) */
    cpu->gpr[4] = 4294967295u;   /* li r4,-1 */
    ppc_fsubs(cpu, 3u, 0u, 4u);   /* fsubs f3, f0, f4 */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30572);   /* lfs f5,-30572(r2) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)92, cpu->gpr[3]);   /* stw r3,92(r1) */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)96);   /* lfd f1,96(r1) */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)88);   /* lfd f0,88(r1) */
    ppc_fsubs(cpu, 2u, 1u, 4u);   /* fsubs f2, f1, f4 */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30568);   /* lfs f6,-30568(r2) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
    ppc_fdivs(cpu, 7u, 3u, 5u);   /* fdivs f7, f3, f5 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30576);   /* lfs f1,-30576(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30608);   /* lfs f3,-30608(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 0u, 0u, 4u);   /* fsubs f0, f0, f4 */
    ppc_fdivs(cpu, 4u, 2u, 5u);   /* fdivs f4, f2, f5 */
    ppc_fdivs(cpu, 5u, 0u, 5u);   /* fdivs f5, f0, f5 */
    ppc_fadds(cpu, 2u, 6u, 7u);   /* fadds f2, f6, f7 */
    cpu->lr = 0x800AFE28u;
    return 0x8005DF90u;
}

u32 tls_native_fn_800AFE28(CPUState* cpu) {
    cpu->gpr[11] = cpu->gpr[1] + 176u;   /* addi r11,r1,176 */
    cpu->lr = 0x800AFE30u;
    return 0x80695EE4u;
}

u32 tls_native_fn_800AFE30(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)180);   /* lwz r0,180(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 176u;   /* addi r1,r1,176 */
    return cpu->lr;   /* blr */
}
