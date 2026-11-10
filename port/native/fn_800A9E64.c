/* Port of fn_800A9E64 (0x800A9E64, game_layout.c) - 77 of its pieces, EMITTED by tools/port_emit_pieces.py from
 * `port_split_bl.py --plan --asm` (5c.46 AP-DB). Every instruction is rendered through the
 * translator's fixed table, which for the arithmetic/paired-single families calls THE SAME CORE
 * HELPER THE RECOMPILED CHUNK CALLS (ppc_psq_load_inline / ppc_fadds / ppc_fcmp / ppc_fma /
 * ppc_fres / ppc_fctiw ...), so a body cannot disagree with the reference about a semantics.
 * 1 pieces are REFUSED rather than approximated. A piece that contains a branch is emitted as a
 * REGION (5c.46 AP-DH): the whole instruction set every path reaches, rendered as C control flow,
 * with each exit the body's own hand-over - so one row covers a piece that can end at any one of
 * several calls, or at a call on one path and its own return on another.
 *
 * A piece is dispatched with r1 already at the frame (a continuation) or is the entry (its
 * stwu/mflr/stmw frame lies below entry_sp and is reproduced anyway, AP-CX 4 / AP-CY 4), and the
 * rows are verified on the pc they continue at, the lr the callee returns through, and the stores
 * byte for byte (AP-CQ/AP-CS). Piece bodies read their registers directly, so `args` is `none`.
 */
// PORT-ROW: 0x800A9E64  tls_native_fn_800A9E64  pc  none  0x80695E8C	0x800A9E98   # piece 0
// PORT-ROW: 0x800A9F08  tls_native_fn_800A9F08  pc  none  0x80616250	0x800A9F30   # piece 2
// PORT-ROW: 0x800A9F30  tls_native_fn_800A9F30  pc  none  yield:0x800A96AC   # piece 3 (returns cpu->lr)
// PORT-ROW: 0x800A9F6C  tls_native_fn_800A9F6C  pc  none  0x80616250	0x800A9F94   # piece 4
// PORT-ROW: 0x800A9F94  tls_native_fn_800A9F94  pc  none  yield:0x800A96AC   # piece 5 (returns cpu->lr)
// PORT-ROW: 0x800A9FE8  tls_native_fn_800A9FE8  pc  none  0x80616250	0x800AA010   # piece 6
// PORT-ROW: 0x800AA010  tls_native_fn_800AA010  pc  none  yield:0x800A96AC   # piece 7 (returns cpu->lr)
// PORT-ROW: 0x800AA054  tls_native_fn_800AA054  pc  none  0x80614CC0	0x800AA070   # piece 8
// PORT-ROW: 0x800AA070  tls_native_fn_800AA070  pc  none  0x80614D30	0x800AA084   # piece 9
// PORT-ROW: 0x800AA084  tls_native_fn_800AA084  pc  none  0x80615560	0x800AA090   # piece 10
// PORT-ROW: 0x800AA090  tls_native_fn_800AA090  pc  none  0x80614CC0	0x800AA0A4   # piece 11
// PORT-ROW: 0x800AA0A4  tls_native_fn_800AA0A4  pc  none  0x80614D30	0x800AA0B8   # piece 12
// PORT-ROW: 0x800AA0B8  tls_native_fn_800AA0B8  pc  none  0x80615560	0x800AA0C4   # piece 13
// PORT-ROW: 0x800AA0C4  tls_native_fn_800AA0C4  pc  none  0x80614190	0x800AA0C8   # piece 14
// PORT-ROW: 0x800AA0C8  tls_native_fn_800AA0C8  pc  none  0x80613BB0	0x800AA0D0   # piece 15
// PORT-ROW: 0x800AA0D0  tls_native_fn_800AA0D0  pc  none  0x80615D20	0x800AA0D8   # piece 16
// PORT-ROW: 0x800AA0D8  tls_native_fn_800AA0D8  pc  none  0x806179E0	0x800AA0E0   # piece 17
// PORT-ROW: 0x800AA0E0  tls_native_fn_800AA0E0  pc  none  0x80617D50	0x800AA0F4   # piece 18
// PORT-ROW: 0x800AA0F4  tls_native_fn_800AA0F4  pc  none  0x800763FC	0x800AA104   # piece 19
// PORT-ROW: 0x800AA104  tls_native_fn_800AA104  pc  none  0x80613960	0x800AA120   # piece 20
// PORT-ROW: 0x800AA120  tls_native_fn_800AA120  pc  none  0x80617340	0x800AA12C   # piece 21
// PORT-ROW: 0x800AA12C  tls_native_fn_800AA12C  pc  none  0x80617880	0x800AA140   # piece 22
// PORT-ROW: 0x800AA140  tls_native_fn_800AA140  pc  none  0x80075F58	0x800AA158   # piece 23
// PORT-ROW: 0x800AA158  tls_native_fn_800AA158  pc  none  0x800BFB70	0x800AA160   # piece 24
// PORT-ROW: 0x800AA160  tls_native_fn_800AA160  pc  none  0x80614CC0	0x800AA174   # piece 25
// PORT-ROW: 0x800AA174  tls_native_fn_800AA174  pc  none  0x80614D30	0x800AA188   # piece 26
// PORT-ROW: 0x800AA188  tls_native_fn_800AA188  pc  none  0x80615560	0x800AA194   # piece 27
// PORT-ROW: 0x800AA194  tls_native_fn_800AA194  pc  none  0x80614190	0x800AA198   # piece 28
// PORT-ROW: 0x800AA198  tls_native_fn_800AA198  pc  none  0x80613BB0	0x800AA1A0   # piece 29
// PORT-ROW: 0x800AA1A0  tls_native_fn_800AA1A0  pc  none  0x80615D20	0x800AA1A8   # piece 30
// PORT-ROW: 0x800AA1A8  tls_native_fn_800AA1A8  pc  none  0x806179E0	0x800AA1B0   # piece 31
// PORT-ROW: 0x800AA1B0  tls_native_fn_800AA1B0  pc  none  0x80617D50	0x800AA1C4   # piece 32
// PORT-ROW: 0x800AA1C4  tls_native_fn_800AA1C4  pc  none  0x800763FC	0x800AA1D4   # piece 33
// PORT-ROW: 0x800AA1D4  tls_native_fn_800AA1D4  pc  none  0x80613960	0x800AA1F0   # piece 34
// PORT-ROW: 0x800AA1F0  tls_native_fn_800AA1F0  pc  none  0x80617340	0x800AA1FC   # piece 35
// PORT-ROW: 0x800AA1FC  tls_native_fn_800AA1FC  pc  none  0x80617880	0x800AA210   # piece 36
// PORT-ROW: 0x800AA210  tls_native_fn_800AA210  pc  none  0x80075F58	0x800AA228   # piece 37
// PORT-ROW: 0x800AA228  tls_native_fn_800AA228  pc  none  0x800BFB70	0x800AA230   # piece 38
// PORT-ROW: 0x800AA230  tls_native_fn_800AA230  pc  none  0x806173E0	0x800AA25C   # piece 39
// PORT-ROW: 0x800AA25C  tls_native_fn_800AA25C  pc  none  0x80617460	0x800AA278   # piece 40
// PORT-ROW: 0x800AA278  tls_native_fn_800AA278  pc  none  0x806176F0	0x800AA288   # piece 41
// PORT-ROW: 0x800AA288  tls_native_fn_800AA288  pc  none  0x80617880	0x800AA29C   # piece 42
// PORT-ROW: 0x800AA29C  tls_native_fn_800AA29C  pc  none  0x80617650	0x800AA2A8   # piece 43
// PORT-ROW: 0x800AA2A8  tls_native_fn_800AA2A8  pc  none  0x80617220	0x800AA2B0   # piece 44
// PORT-ROW: 0x800AA2B0  tls_native_fn_800AA2B0  pc  none  0x806175F0	0x800AA324   # piece 45
// PORT-ROW: 0x800AA324  tls_native_fn_800AA324  pc  none  0x80617D50	0x800AA338   # piece 46
// PORT-ROW: 0x800AA338  tls_native_fn_800AA338  pc  none  0x800BFB70	0x800AA340   # piece 47
// PORT-ROW: 0x800AA340  tls_native_fn_800AA340  pc  none  yield:0x800AA244   # piece 48 (returns cpu->lr)
// PORT-ROW: 0x800AA368  tls_native_fn_800AA368  pc  none  0x80614CC0	0x800AA37C   # piece 49
// PORT-ROW: 0x800AA37C  tls_native_fn_800AA37C  pc  none  0x80614D30	0x800AA390   # piece 50
// PORT-ROW: 0x800AA390  tls_native_fn_800AA390  pc  none  0x80615560	0x800AA39C   # piece 51
// PORT-ROW: 0x800AA39C  tls_native_fn_800AA39C  pc  none  0x80614190	0x800AA3A0   # piece 52
// PORT-ROW: 0x800AA3A0  tls_native_fn_800AA3A0  pc  none  0x8068AD58	0x800AA3B0   # piece 53
// PORT-ROW: 0x800AA3B0  tls_native_fn_800AA3B0  pc  none  0x8068A850	0x800AA3C4   # piece 54
// PORT-ROW: 0x800AA3C4  tls_native_fn_800AA3C4  pc  none  yield:0x800A981C   # piece 55 (returns cpu->lr)
// PORT-ROW: 0x800AA40C  tls_native_fn_800AA40C  pc  none  0x8068AD58	0x800AA420   # piece 56
// PORT-ROW: 0x800AA420  tls_native_fn_800AA420  pc  none  yield:0x800A981C   # piece 57 (returns cpu->lr)
// PORT-ROW: 0x800AA46C  tls_native_fn_800AA46C  pc  none  0x80613BB0	0x800AA474   # piece 58
// PORT-ROW: 0x800AA474  tls_native_fn_800AA474  pc  none  0x80615D20	0x800AA47C   # piece 59
// PORT-ROW: 0x800AA47C  tls_native_fn_800AA47C  pc  none  0x806179E0	0x800AA484   # piece 60
// PORT-ROW: 0x800AA484  tls_native_fn_800AA484  pc  none  0x800763FC	0x800AA494   # piece 61
// PORT-ROW: 0x800AA494  tls_native_fn_800AA494  pc  none  0x80613960	0x800AA4B0   # piece 62
// PORT-ROW: 0x800AA4B0  tls_native_fn_800AA4B0  pc  none  0x80617340	0x800AA4BC   # piece 63
// PORT-ROW: 0x800AA4BC  tls_native_fn_800AA4BC  pc  none  0x80617880	0x800AA4D0   # piece 64
// PORT-ROW: 0x800AA4D0  tls_native_fn_800AA4D0  pc  none  0x80615D50	0x800AA4F0   # piece 65
// PORT-ROW: 0x800AA4F0  tls_native_fn_800AA4F0  pc  none  0x80617220	0x800AA4F8   # piece 66
// PORT-ROW: 0x800AA4F8  tls_native_fn_800AA4F8  pc  none  0x80075F58	0x800AA510   # piece 67
// PORT-ROW: 0x800AA510  tls_native_fn_800AA510  pc  none  0x800BFB70	0x800AA518   # piece 68
// PORT-ROW: 0x800AA518  tls_native_fn_800AA518  pc  none  0x80075DEC	0x800AA520   # piece 69
// PORT-ROW: 0x800AA520  tls_native_fn_800AA520  pc  none  0x80617D50	0x800AA534   # piece 70
// PORT-ROW: 0x800AA534  tls_native_fn_800AA534  pc  none  0x800763FC	0x800AA560   # piece 71
// PORT-ROW: 0x800AA560  tls_native_fn_800AA560  pc  none  yield:0x800AA578   # piece 72 (returns cpu->lr)
// PORT-ROW: 0x800AA59C  tls_native_fn_800AA59C  pc  none  yield:0x800AA578   # piece 73 (returns cpu->lr)
// PORT-ROW: 0x800AA5C4  tls_native_fn_800AA5C4  pc  none   # piece 74 (returns cpu->lr)
// PORT-ROW: 0x800AA628  tls_native_fn_800AA628  pc  none  0x8005DF90	0x800AA68C   # piece 75
// PORT-ROW: 0x800AA68C  tls_native_fn_800AA68C  pc  none  0x80695ED8	0x800AA6B4   # piece 76
// PORT-ROW: 0x800AA6B4  tls_native_fn_800AA6B4  pc  none  ret:292   # piece 77 (returns the caller's lr from r1+292 - 4 columns?)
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

u32 tls_native_fn_800A9E64(CPUState* cpu) {
    { u32 ea = cpu->gpr[1] + (u32)(s32)-288; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -288(r1) */
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)292, cpu->gpr[0]);   /* stw r0,292(r1) */
    cpu->gpr[11] = cpu->gpr[1] + 224u;   /* addi r11,r1,224 */
    ppc_fp_available_inline(cpu, 0x800A9E74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)272, cpu->fpr[31]);   /* stfd f31,272(r1) */
    ppc_fp_available_inline(cpu, 0x800A9E78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)280, false, 0u, false, 0x800A9E78u);   /* psq_st f31, 280(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A9E7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)256, cpu->fpr[30]);   /* stfd f30,256(r1) */
    ppc_fp_available_inline(cpu, 0x800A9E80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)264, false, 0u, false, 0x800A9E80u);   /* psq_st f30, 264(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A9E84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)240, cpu->fpr[29]);   /* stfd f29,240(r1) */
    ppc_fp_available_inline(cpu, 0x800A9E88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)248, false, 0u, false, 0x800A9E88u);   /* psq_st f29, 248(r1), 0, 0 */
    ppc_fp_available_inline(cpu, 0x800A9E8C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)224, cpu->fpr[28]);   /* stfd f28,224(r1) */
    ppc_fp_available_inline(cpu, 0x800A9E90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    ppc_psq_store_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)232, false, 0u, false, 0x800A9E90u);   /* psq_st f28, 232(r1), 0, 0 */
    cpu->lr = 0x800A9E98u;
    return 0x80695E8Cu;
}

u32 tls_native_fn_800A9F08(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30840);   /* lfs f1,-30840(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[22] + 4u;   /* addi r3,r22,4 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->fpr[2] = cpu->fpr[1];   /* fmr f2, f1 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->fpr[3] = cpu->fpr[1];   /* fmr f3, f1 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800A9F30u;
    return 0x80616250u;
}

u32 tls_native_fn_800A9F30(CPUState* cpu) {
    goto label_800A9F30;   /* the region is a graph: enter at the row's pc */
label_800A96AC:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
label_800A96B0:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800A96B4:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800A96B8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
label_800A96BC:;
    cpu->gpr[0] = cpu->gpr[5];   /* or r0, r5, r5 */
label_800A96C0:;
    cpu->gpr[5] = cpu->gpr[6];   /* or r5, r6, r6 */
label_800A96C4:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_800A96C8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
label_800A96CC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[30]);   /* stw r30,8(r1) */
label_800A96D0:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_800A96D4:;
    cpu->gpr[3] = cpu->gpr[4] & 0x0000FFFFu;   /* rlwinm r3,r4,0,16,31 */
label_800A96D8:;
    cpu->gpr[4] = cpu->gpr[0] & 0x0000FFFFu;   /* rlwinm r4,r0,0,16,31 */
label_800A96DC:;
    cpu->lr = 0x800A96E0u;   /* continuation of the call at 800A96DC */
    return 0x80615E00u;
label_800A9F30:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26420);   /* lwz r3,-26420(r13) */
label_800A9F34:;
    cpu->gpr[4] = cpu->gpr[25];   /* or r4, r25, r25 */
label_800A9F38:;
    cpu->gpr[5] = cpu->gpr[24];   /* or r5, r24, r24 */
label_800A9F3C:;
    cpu->gpr[6] = 6u;   /* li r6,6 */
label_800A9F40:;
    cpu->lr = 0x800A9F44u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800A96ACu;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_800A96AC;   /* INLINED: the callee cannot return, so its code is in this region */
}

u32 tls_native_fn_800A9F6C(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30840);   /* lfs f1,-30840(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[22] + 36u;   /* addi r3,r22,36 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->fpr[2] = cpu->fpr[1];   /* fmr f2, f1 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->fpr[3] = cpu->fpr[1];   /* fmr f3, f1 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800A9F94u;
    return 0x80616250u;
}

u32 tls_native_fn_800A9F94(CPUState* cpu) {
    goto label_800A9F94;   /* the region is a graph: enter at the row's pc */
label_800A96AC:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
label_800A96B0:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800A96B4:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800A96B8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
label_800A96BC:;
    cpu->gpr[0] = cpu->gpr[5];   /* or r0, r5, r5 */
label_800A96C0:;
    cpu->gpr[5] = cpu->gpr[6];   /* or r5, r6, r6 */
label_800A96C4:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_800A96C8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
label_800A96CC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[30]);   /* stw r30,8(r1) */
label_800A96D0:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_800A96D4:;
    cpu->gpr[3] = cpu->gpr[4] & 0x0000FFFFu;   /* rlwinm r3,r4,0,16,31 */
label_800A96D8:;
    cpu->gpr[4] = cpu->gpr[0] & 0x0000FFFFu;   /* rlwinm r4,r0,0,16,31 */
label_800A96DC:;
    cpu->lr = 0x800A96E0u;   /* continuation of the call at 800A96DC */
    return 0x80615E00u;
label_800A9F94:;
    cpu->downcount -= 11u;   /* the chunk pays this on entry */
    cpu->gpr[3] = tls_rotl32(cpu->gpr[30], 1) & 0x00000001u;   /* rlwinm r3, r30, 1, 31, 31 */
label_800A9F98:;
    cpu->gpr[0] = tls_rotl32(cpu->gpr[31], 1) & 0x00000001u;   /* rlwinm r0, r31, 1, 31, 31 */
label_800A9F9C:;
    cpu->gpr[4] = cpu->gpr[3] + cpu->gpr[30];   /* add r4, r3, r30 */
label_800A9FA0:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26420);   /* lwz r3,-26420(r13) */
label_800A9FA4:;
    { u32 value = cpu->gpr[4];
      cpu->gpr[20] = (u32)((s32)value >> 1u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 1)) != 0)) ? 0x20000000u : 0u); }   /* srawi r20, r4, 1 */
label_800A9FA8:;
    cpu->gpr[0] = cpu->gpr[0] + cpu->gpr[31];   /* add r0, r0, r31 */
label_800A9FAC:;
    { u32 value = cpu->gpr[0];
      cpu->gpr[21] = (u32)((s32)value >> 1u);
      cpu->xer = (cpu->xer & ~0x20000000u) |
             (((value & 0x80000000u) && ((value << (32u - 1)) != 0)) ? 0x20000000u : 0u); }   /* srawi r21, r0, 1 */
label_800A9FB0:;
    cpu->gpr[6] = 6u;   /* li r6,6 */
label_800A9FB4:;
    cpu->gpr[4] = cpu->gpr[21];   /* or r4, r21, r21 */
label_800A9FB8:;
    cpu->gpr[5] = cpu->gpr[20];   /* or r5, r20, r20 */
label_800A9FBC:;
    cpu->lr = 0x800A9FC0u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800A96ACu;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_800A96AC;   /* INLINED: the callee cannot return, so its code is in this region */
}

u32 tls_native_fn_800A9FE8(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30840);   /* lfs f1,-30840(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[1] + 80u;   /* addi r3,r1,80 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->fpr[2] = cpu->fpr[1];   /* fmr f2, f1 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->fpr[3] = cpu->fpr[1];   /* fmr f3, f1 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800AA010u;
    return 0x80616250u;
}

u32 tls_native_fn_800AA010(CPUState* cpu) {
    goto label_800AA010;   /* the region is a graph: enter at the row's pc */
label_800A96AC:;
    cpu->downcount -= 13u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-16; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -16(r1) */
label_800A96B0:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800A96B4:;
    cpu->gpr[7] = 0u;   /* li r7,0 */
label_800A96B8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)20, cpu->gpr[0]);   /* stw r0,20(r1) */
label_800A96BC:;
    cpu->gpr[0] = cpu->gpr[5];   /* or r0, r5, r5 */
label_800A96C0:;
    cpu->gpr[5] = cpu->gpr[6];   /* or r5, r6, r6 */
label_800A96C4:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_800A96C8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[31]);   /* stw r31,12(r1) */
label_800A96CC:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)8, cpu->gpr[30]);   /* stw r30,8(r1) */
label_800A96D0:;
    cpu->gpr[30] = cpu->gpr[3];   /* or r30, r3, r3 */
label_800A96D4:;
    cpu->gpr[3] = cpu->gpr[4] & 0x0000FFFFu;   /* rlwinm r3,r4,0,16,31 */
label_800A96D8:;
    cpu->gpr[4] = cpu->gpr[0] & 0x0000FFFFu;   /* rlwinm r4,r0,0,16,31 */
label_800A96DC:;
    cpu->lr = 0x800A96E0u;   /* continuation of the call at 800A96DC */
    return 0x80615E00u;
label_800AA010:;
    cpu->downcount -= 7u;   /* the chunk pays this on entry */
    cpu->gpr[29] = tls_rotl32(cpu->gpr[24], 1) & 0xFFFFFFFEu;   /* rlwinm r29, r24, 1, 0, 30 */
label_800AA014:;
    cpu->gpr[28] = tls_rotl32(cpu->gpr[25], 1) & 0xFFFFFFFEu;   /* rlwinm r28, r25, 1, 0, 30 */
label_800AA018:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26420);   /* lwz r3,-26420(r13) */
label_800AA01C:;
    cpu->gpr[4] = cpu->gpr[28];   /* or r4, r28, r28 */
label_800AA020:;
    cpu->gpr[5] = cpu->gpr[29];   /* or r5, r29, r29 */
label_800AA024:;
    cpu->gpr[6] = 6u;   /* li r6,6 */
label_800AA028:;
    cpu->lr = 0x800AA02Cu;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800A96ACu;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_800A96AC;   /* INLINED: the callee cannot return, so its code is in this region */
}

u32 tls_native_fn_800AA054(CPUState* cpu) {
    cpu->gpr[20] = tls_rotl32(cpu->gpr[24], 1) & 0x0001FFFEu;   /* rlwinm r20, r24, 1, 15, 30 */
    cpu->gpr[21] = tls_rotl32(cpu->gpr[25], 1) & 0x0001FFFEu;   /* rlwinm r21, r25, 1, 15, 30 */
    cpu->gpr[5] = tls_rotl32(cpu->gpr[25], 1) & 0x0000FFFEu;   /* rlwinm r5, r25, 1, 16, 30 */
    cpu->gpr[6] = tls_rotl32(cpu->gpr[24], 1) & 0x0000FFFEu;   /* rlwinm r6, r24, 1, 16, 30 */
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800AA070u;
    return 0x80614CC0u;
}

u32 tls_native_fn_800AA070(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[21] & 0x0000FFFFu;   /* rlwinm r3,r21,0,16,31 */
    cpu->gpr[4] = cpu->gpr[20] & 0x0000FFFFu;   /* rlwinm r4,r20,0,16,31 */
    cpu->gpr[5] = 6u;   /* li r5,6 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->lr = 0x800AA084u;
    return 0x80614D30u;
}

u32 tls_native_fn_800AA084(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[19];   /* or r3, r19, r19 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800AA090u;
    return 0x80615560u;
}

u32 tls_native_fn_800AA090(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[31] & 0x0000FFFFu;   /* rlwinm r5,r31,0,16,31 */
    cpu->gpr[6] = cpu->gpr[30] & 0x0000FFFFu;   /* rlwinm r6,r30,0,16,31 */
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800AA0A4u;
    return 0x80614CC0u;
}

u32 tls_native_fn_800AA0A4(CPUState* cpu) {
    cpu->gpr[3] = tls_rotl32(cpu->gpr[31], 31) & 0x00007FFFu;   /* rlwinm r3, r31, 31, 17, 31 */
    cpu->gpr[4] = tls_rotl32(cpu->gpr[30], 31) & 0x00007FFFu;   /* rlwinm r4, r30, 31, 17, 31 */
    cpu->gpr[5] = 6u;   /* li r5,6 */
    cpu->gpr[6] = 1u;   /* li r6,1 */
    cpu->lr = 0x800AA0B8u;
    return 0x80614D30u;
}

u32 tls_native_fn_800AA0B8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[23];   /* or r3, r23, r23 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800AA0C4u;
    return 0x80615560u;
}

u32 tls_native_fn_800AA0C4(CPUState* cpu) {
    cpu->lr = 0x800AA0C8u;
    return 0x80614190u;
}

u32 tls_native_fn_800AA0C8(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800AA0D0u;
    return 0x80613BB0u;
}

u32 tls_native_fn_800AA0D0(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x800AA0D8u;
    return 0x80615D20u;
}

u32 tls_native_fn_800AA0D8(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800AA0E0u;
    return 0x806179E0u;
}

u32 tls_native_fn_800AA0E0(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 3u;   /* li r6,3 */
    cpu->lr = 0x800AA0F4u;
    return 0x80617D50u;
}

u32 tls_native_fn_800AA0F4(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->gpr[4] = cpu->gpr[1] + 80u;   /* addi r4,r1,80 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800AA104u;
    return 0x800763FCu;
}

u32 tls_native_fn_800AA104(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800AA120u;
    return 0x80613960u;
}

u32 tls_native_fn_800AA120(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 3u;   /* li r4,3 */
    cpu->lr = 0x800AA12Cu;
    return 0x80617340u;
}

u32 tls_native_fn_800AA12C(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800AA140u;
    return 0x80617880u;
}

u32 tls_native_fn_800AA140(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->gpr[6] = cpu->gpr[28];   /* or r6, r28, r28 */
    cpu->gpr[7] = cpu->gpr[29];   /* or r7, r29, r29 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800AA158u;
    return 0x80075F58u;
}

u32 tls_native_fn_800AA158(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
    cpu->lr = 0x800AA160u;
    return 0x800BFB70u;
}

u32 tls_native_fn_800AA160(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[21] & 0x0000FFFFu;   /* rlwinm r5,r21,0,16,31 */
    cpu->gpr[6] = cpu->gpr[20] & 0x0000FFFFu;   /* rlwinm r6,r20,0,16,31 */
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800AA174u;
    return 0x80614CC0u;
}

u32 tls_native_fn_800AA174(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[25] & 0x0000FFFFu;   /* rlwinm r3,r25,0,16,31 */
    cpu->gpr[4] = cpu->gpr[24] & 0x0000FFFFu;   /* rlwinm r4,r24,0,16,31 */
    cpu->gpr[5] = 6u;   /* li r5,6 */
    cpu->gpr[6] = 1u;   /* li r6,1 */
    cpu->lr = 0x800AA188u;
    return 0x80614D30u;
}

u32 tls_native_fn_800AA188(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[27];   /* or r3, r27, r27 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->lr = 0x800AA194u;
    return 0x80615560u;
}

u32 tls_native_fn_800AA194(CPUState* cpu) {
    cpu->lr = 0x800AA198u;
    return 0x80614190u;
}

u32 tls_native_fn_800AA198(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800AA1A0u;
    return 0x80613BB0u;
}

u32 tls_native_fn_800AA1A0(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x800AA1A8u;
    return 0x80615D20u;
}

u32 tls_native_fn_800AA1A8(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800AA1B0u;
    return 0x806179E0u;
}

u32 tls_native_fn_800AA1B0(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 3u;   /* li r6,3 */
    cpu->lr = 0x800AA1C4u;
    return 0x80617D50u;
}

u32 tls_native_fn_800AA1C4(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->gpr[4] = cpu->gpr[22] + 4u;   /* addi r4,r22,4 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800AA1D4u;
    return 0x800763FCu;
}

u32 tls_native_fn_800AA1D4(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800AA1F0u;
    return 0x80613960u;
}

u32 tls_native_fn_800AA1F0(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 3u;   /* li r4,3 */
    cpu->lr = 0x800AA1FCu;
    return 0x80617340u;
}

u32 tls_native_fn_800AA1FC(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800AA210u;
    return 0x80617880u;
}

u32 tls_native_fn_800AA210(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->gpr[6] = cpu->gpr[25];   /* or r6, r25, r25 */
    cpu->gpr[7] = cpu->gpr[24];   /* or r7, r24, r24 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800AA228u;
    return 0x80075F58u;
}

u32 tls_native_fn_800AA228(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
    cpu->lr = 0x800AA230u;
    return 0x800BFB70u;
}

u32 tls_native_fn_800AA230(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
    cpu->gpr[23] = 0u;   /* li r23,0 */
    cpu->fpr[28] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30832);   /* lfs f28,-30832(r2) */
    cpu->ps1[28] = cpu->fpr[28];   /* lfs writes the paired-single half too */
    cpu->gpr[21] = cpu->gpr[3] + 84u;   /* addi r21,r3,84 */
    cpu->gpr[20] = cpu->gpr[21];   /* or r20, r21, r21 */
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 15u;   /* li r4,15 */
    cpu->gpr[5] = 8u;   /* li r5,8 */
    cpu->gpr[6] = 14u;   /* li r6,14 */
    cpu->gpr[7] = 15u;   /* li r7,15 */
    cpu->lr = 0x800AA25Cu;
    return 0x806173E0u;
}

u32 tls_native_fn_800AA25C(CPUState* cpu) {
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[21] + (u32)(s32)104);   /* lwz r5,104(r21) */
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[21] + (u32)(s32)116);   /* lwz r6,116(r21) */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->lr = 0x800AA278u;
    return 0x80617460u;
}

u32 tls_native_fn_800AA278(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800AA288u;
    return 0x806176F0u;
}

u32 tls_native_fn_800AA288(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 255u;   /* li r6,255 */
    cpu->lr = 0x800AA29Cu;
    return 0x80617880u;
}

u32 tls_native_fn_800AA29C(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 12u;   /* li r4,12 */
    cpu->lr = 0x800AA2A8u;
    return 0x80617650u;
}

u32 tls_native_fn_800AA2A8(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x800AA2B0u;
    return 0x80617220u;
}

u32 tls_native_fn_800AA2B0(CPUState* cpu) {
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[20] + (u32)(s32)56);   /* lfs f0,56(r20) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[1] + 12u;   /* addi r4,r1,12 */
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[20] + (u32)(s32)60);   /* lfs f2,60(r20) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = 0u;   /* li r3,0 */
    ppc_fmuls(cpu, 3u, 28u, 0u);   /* fmuls f3, f28, f0 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[20] + (u32)(s32)64);   /* lfs f1,64(r20) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[20] + (u32)(s32)68);   /* lfs f0,68(r20) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    ppc_fmuls(cpu, 2u, 28u, 2u);   /* fmuls f2, f28, f2 */
    ppc_fmuls(cpu, 1u, 28u, 1u);   /* fmuls f1, f28, f1 */
    ppc_fmuls(cpu, 0u, 28u, 0u);   /* fmuls f0, f28, f0 */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[3], true, &r)) cpu->fpr[3] = tls_f64_from_bits(r); }   /* fctiwz f3, f3 */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[2], true, &r)) cpu->fpr[2] = tls_f64_from_bits(r); }   /* fctiwz f2, f2 */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[1], true, &r)) cpu->fpr[1] = tls_f64_from_bits(r); }   /* fctiwz f1, f1 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)128, cpu->fpr[3]);   /* stfd f3,128(r1) */
    { u64 r; if (ppc_fctiw(cpu, cpu->fpr[0], true, &r)) cpu->fpr[0] = tls_f64_from_bits(r); }   /* fctiwz f0, f0 */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)136, cpu->fpr[2]);   /* stfd f2,136(r1) */
    cpu->gpr[7] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)132);   /* lwz r7,132(r1) */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)144, cpu->fpr[1]);   /* stfd f1,144(r1) */
    cpu->gpr[6] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)140);   /* lwz r6,140(r1) */
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)152, cpu->fpr[0]);   /* stfd f0,152(r1) */
    cpu->gpr[5] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)148);   /* lwz r5,148(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)156);   /* lwz r0,156(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)8, (u8)cpu->gpr[7]);   /* stb r7,8(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)9, (u8)cpu->gpr[6]);   /* stb r6,9(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)10, (u8)cpu->gpr[5]);   /* stb r5,10(r1) */
    mem_write8(cpu, cpu->gpr[1] + (u32)(s32)11, (u8)cpu->gpr[0]);   /* stb r0,11(r1) */
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)8);   /* lwz r0,8(r1) */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)12, cpu->gpr[0]);   /* stw r0,12(r1) */
    cpu->lr = 0x800AA324u;
    return 0x806175F0u;
}

u32 tls_native_fn_800AA324(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 2u;   /* li r4,2 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 3u;   /* li r6,3 */
    cpu->lr = 0x800AA338u;
    return 0x80617D50u;
}

u32 tls_native_fn_800AA338(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
    cpu->lr = 0x800AA340u;
    return 0x800BFB70u;
}

u32 tls_native_fn_800AA340(CPUState* cpu) {
    goto label_800AA340;   /* the region is a graph: enter at the row's pc */
label_800AA244:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800AA248:;
    cpu->gpr[4] = 15u;   /* li r4,15 */
label_800AA24C:;
    cpu->gpr[5] = 8u;   /* li r5,8 */
label_800AA250:;
    cpu->gpr[6] = 14u;   /* li r6,14 */
label_800AA254:;
    cpu->gpr[7] = 15u;   /* li r7,15 */
label_800AA258:;
    cpu->lr = 0x800AA25Cu;   /* continuation of the call at 800AA258 */
    return 0x806173E0u;
label_800AA340:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[23] = cpu->gpr[23] + 1u;   /* addi r23,r23,1 */
label_800AA344:;
    cpu->gpr[20] = cpu->gpr[20] + 16u;   /* addi r20,r20,16 */
label_800AA348:;
    { s32 val_a = (s32)(cpu->gpr[23]); s32 val_b = (s32)(3u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r23, 3 */
label_800AA34C:;
    cpu->gpr[21] = cpu->gpr[21] + 4u;   /* addi r21,r21,4 */
label_800AA350:;
    if ((cpu->cr & 0x80000000u) != 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800AA244u;   /* loop yield: hand the head back */
        goto label_800AA244;
    }   /* 12, 0, 0x800AA244 */
label_800AA354:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800AA358:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_800AA35C:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_800AA360:;
    cpu->gpr[6] = 3u;   /* li r6,3 */
label_800AA364:;
    cpu->lr = 0x800AA368u;   /* continuation of the call at 800AA364 */
    return 0x80617D50u;
}

u32 tls_native_fn_800AA368(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[25] & 0x0000FFFFu;   /* rlwinm r5,r25,0,16,31 */
    cpu->gpr[6] = cpu->gpr[24] & 0x0000FFFFu;   /* rlwinm r6,r24,0,16,31 */
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800AA37Cu;
    return 0x80614CC0u;
}

u32 tls_native_fn_800AA37C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[25] & 0x0000FFFFu;   /* rlwinm r3,r25,0,16,31 */
    cpu->gpr[4] = cpu->gpr[24] & 0x0000FFFFu;   /* rlwinm r4,r24,0,16,31 */
    cpu->gpr[5] = 6u;   /* li r5,6 */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->lr = 0x800AA390u;
    return 0x80614D30u;
}

u32 tls_native_fn_800AA390(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[26];   /* or r3, r26, r26 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800AA39Cu;
    return 0x80615560u;
}

u32 tls_native_fn_800AA39C(CPUState* cpu) {
    cpu->lr = 0x800AA3A0u;
    return 0x80614190u;
}

u32 tls_native_fn_800AA3A0(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)116);   /* lfs f1,116(r3) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[23] = cpu->gpr[3] + 120u;   /* addi r23,r3,120 */
    cpu->lr = 0x800AA3B0u;
    return 0x8068AD58u;
}

u32 tls_native_fn_800AA3B0(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
    ppc_frsp(cpu, 28u, 1u);   /* frsp f28, f1 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)116);   /* lfs f1,116(r3) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->fpr[29] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)108);   /* lfs f29,108(r3) */
    cpu->ps1[29] = cpu->fpr[29];   /* lfs writes the paired-single half too */
    cpu->lr = 0x800AA3C4u;
    return 0x8068A850u;
}

u32 tls_native_fn_800AA3C4(CPUState* cpu) {
    goto label_800AA3C4;   /* the region is a graph: enter at the row's pc */
label_800A981C:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-768; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -768(r1) */
label_800A9820:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800A9824:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)772, cpu->gpr[0]);   /* stw r0,772(r1) */
label_800A9828:;
    cpu->gpr[11] = cpu->gpr[1] + 736u;   /* addi r11,r1,736 */
label_800A982C:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)752, cpu->fpr[31]);   /* stfd f31,752(r1) */
label_800A9830:;
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)760, false, 0u, false, 0x800A9830u);   /* psq_st f31, 760(r1), 0, 0 */
label_800A9834:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)736, cpu->fpr[30]);   /* stfd f30,736(r1) */
label_800A9838:;
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)744, false, 0u, false, 0x800A9838u);   /* psq_st f30, 744(r1), 0, 0 */
label_800A983C:;
    cpu->lr = 0x800A9840u;   /* continuation of the call at 800A983C */
    return 0x80695EA4u;
label_800AA3C4:;
    cpu->downcount -= 14u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_800AA3C8:;
    cpu->fpr[0] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[28]) ^ 0x8000000000000000ull);   /* fneg f0, f28 */
label_800AA3CC:;
    ppc_frsp(cpu, 1u, 1u);   /* frsp f1, f1 */
label_800AA3D0:;
    cpu->gpr[4] = cpu->gpr[27];   /* or r4, r27, r27 */
label_800AA3D4:;
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)108);   /* lfs f3,108(r3) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800AA3D8:;
    cpu->gpr[5] = cpu->gpr[25];   /* or r5, r25, r25 */
label_800AA3DC:;
    ppc_fmuls(cpu, 2u, 0u, 29u);   /* fmuls f2, f0, f29 */
label_800AA3E0:;
    ppc_fmuls(cpu, 1u, 1u, 3u);   /* fmuls f1, f1, f3 */
label_800AA3E4:;
    cpu->gpr[6] = cpu->gpr[24];   /* or r6, r24, r24 */
label_800AA3E8:;
    cpu->gpr[8] = cpu->gpr[23];   /* or r8, r23, r23 */
label_800AA3EC:;
    cpu->gpr[3] = cpu->gpr[22] + 36u;   /* addi r3,r22,36 */
label_800AA3F0:;
    cpu->gpr[7] = 6u;   /* li r7,6 */
label_800AA3F4:;
    cpu->gpr[9] = 0u;   /* li r9,0 */
label_800AA3F8:;
    cpu->lr = 0x800AA3FCu;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800A981Cu;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_800A981C;   /* INLINED: the callee cannot return, so its code is in this region */
}

u32 tls_native_fn_800AA40C(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
    ppc_frsp(cpu, 28u, 1u);   /* frsp f28, f1 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)116);   /* lfs f1,116(r3) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->fpr[29] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)112);   /* lfs f29,112(r3) */
    cpu->ps1[29] = cpu->fpr[29];   /* lfs writes the paired-single half too */
    cpu->lr = 0x800AA420u;
    return 0x8068AD58u;
}

u32 tls_native_fn_800AA420(CPUState* cpu) {
    goto label_800AA420;   /* the region is a graph: enter at the row's pc */
label_800A981C:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    { u32 ea = cpu->gpr[1] + (u32)(s32)-768; mem_write32(cpu, ea, cpu->gpr[1]); cpu->gpr[1] = ea; }   /* stwu r1, -768(r1) */
label_800A9820:;
    cpu->gpr[0] = cpu->lr;   /* mflr r0 */
label_800A9824:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)772, cpu->gpr[0]);   /* stw r0,772(r1) */
label_800A9828:;
    cpu->gpr[11] = cpu->gpr[1] + 736u;   /* addi r11,r1,736 */
label_800A982C:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)752, cpu->fpr[31]);   /* stfd f31,752(r1) */
label_800A9830:;
    ppc_psq_store_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)760, false, 0u, false, 0x800A9830u);   /* psq_st f31, 760(r1), 0, 0 */
label_800A9834:;
    tls_stf64(cpu, cpu->gpr[1] + (u32)(s32)736, cpu->fpr[30]);   /* stfd f30,736(r1) */
label_800A9838:;
    ppc_psq_store_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)744, false, 0u, false, 0x800A9838u);   /* psq_st f30, 744(r1), 0, 0 */
label_800A983C:;
    cpu->lr = 0x800A9840u;   /* continuation of the call at 800A983C */
    return 0x80695EA4u;
label_800AA420:;
    cpu->downcount -= 14u;   /* the chunk pays this on entry */
    ppc_frsp(cpu, 0u, 1u);   /* frsp f0, f1 */
label_800AA424:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_800AA428:;
    ppc_fmuls(cpu, 2u, 28u, 29u);   /* fmuls f2, f28, f29 */
label_800AA42C:;
    cpu->gpr[4] = cpu->gpr[27];   /* or r4, r27, r27 */
label_800AA430:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)112);   /* lfs f1,112(r3) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800AA434:;
    cpu->gpr[5] = cpu->gpr[25];   /* or r5, r25, r25 */
label_800AA438:;
    cpu->fpr[0] = tls_f64_from_bits(tls_f64_bits(cpu->fpr[0]) ^ 0x8000000000000000ull);   /* fneg f0, f0 */
label_800AA43C:;
    cpu->gpr[6] = cpu->gpr[24];   /* or r6, r24, r24 */
label_800AA440:;
    cpu->gpr[8] = cpu->gpr[23];   /* or r8, r23, r23 */
label_800AA444:;
    cpu->gpr[3] = cpu->gpr[22] + 4u;   /* addi r3,r22,4 */
label_800AA448:;
    cpu->gpr[7] = 6u;   /* li r7,6 */
label_800AA44C:;
    cpu->gpr[9] = 0u;   /* li r9,0 */
label_800AA450:;
    ppc_fmuls(cpu, 1u, 0u, 1u);   /* fmuls f1, f0, f1 */
label_800AA454:;
    cpu->lr = 0x800AA458u;   /* the chunk's bl: the callee is BEHIND the site */
    if (cpu->downcount <= tls_oracle_chain_threshold())
        return 0x800A981Cu;   /* the chunk suspends AT the call (the callee is BEHIND the site) */
    goto label_800A981C;   /* INLINED: the callee cannot return, so its code is in this region */
}

u32 tls_native_fn_800AA46C(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800AA474u;
    return 0x80613BB0u;
}

u32 tls_native_fn_800AA474(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800AA47Cu;
    return 0x80615D20u;
}

u32 tls_native_fn_800AA47C(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->lr = 0x800AA484u;
    return 0x806179E0u;
}

u32 tls_native_fn_800AA484(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->gpr[4] = cpu->gpr[1] + 48u;   /* addi r4,r1,48 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800AA494u;
    return 0x800763FCu;
}

u32 tls_native_fn_800AA494(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 4u;   /* li r5,4 */
    cpu->gpr[6] = 60u;   /* li r6,60 */
    cpu->gpr[7] = 0u;   /* li r7,0 */
    cpu->gpr[8] = 125u;   /* li r8,125 */
    cpu->lr = 0x800AA4B0u;
    return 0x80613960u;
}

u32 tls_native_fn_800AA4B0(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->lr = 0x800AA4BCu;
    return 0x80617340u;
}

u32 tls_native_fn_800AA4BC(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->gpr[6] = 4u;   /* li r6,4 */
    cpu->lr = 0x800AA4D0u;
    return 0x80617880u;
}

u32 tls_native_fn_800AA4D0(CPUState* cpu) {
    cpu->gpr[3] = 4u;   /* li r3,4 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 1u;   /* li r6,1 */
    cpu->gpr[7] = 1u;   /* li r7,1 */
    cpu->gpr[8] = 0u;   /* li r8,0 */
    cpu->gpr[9] = 2u;   /* li r9,2 */
    cpu->lr = 0x800AA4F0u;
    return 0x80615D50u;
}

u32 tls_native_fn_800AA4F0(CPUState* cpu) {
    cpu->gpr[3] = 0u;   /* li r3,0 */
    cpu->lr = 0x800AA4F8u;
    return 0x80617220u;
}

u32 tls_native_fn_800AA4F8(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->gpr[6] = cpu->gpr[28];   /* or r6, r28, r28 */
    cpu->gpr[7] = cpu->gpr[29];   /* or r7, r29, r29 */
    cpu->gpr[4] = 0u;   /* li r4,0 */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->lr = 0x800AA510u;
    return 0x80075F58u;
}

u32 tls_native_fn_800AA510(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
    cpu->lr = 0x800AA518u;
    return 0x800BFB70u;
}

u32 tls_native_fn_800AA518(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    cpu->lr = 0x800AA520u;
    return 0x80075DECu;
}

u32 tls_native_fn_800AA520(CPUState* cpu) {
    cpu->gpr[3] = 1u;   /* li r3,1 */
    cpu->gpr[4] = 1u;   /* li r4,1 */
    cpu->gpr[5] = 1u;   /* li r5,1 */
    cpu->gpr[6] = 3u;   /* li r6,3 */
    cpu->lr = 0x800AA534u;
    return 0x80617D50u;
}

u32 tls_native_fn_800AA534(CPUState* cpu) {
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
    cpu->gpr[4] = cpu->gpr[22] + 4u;   /* addi r4,r22,4 */
    cpu->fpr[0] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30836);   /* lfs f0,-30836(r2) */
    cpu->ps1[0] = cpu->fpr[0];   /* lfs writes the paired-single half too */
    cpu->gpr[5] = 0u;   /* li r5,0 */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[3] + (u32)(s32)104);   /* lfs f1,104(r3) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)32, (f32)cpu->fpr[1]);   /* stfs f1,32(r1) */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26592);   /* lwz r3,-26592(r13) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)36, (f32)cpu->fpr[1]);   /* stfs f1,36(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)40, (f32)cpu->fpr[1]);   /* stfs f1,40(r1) */
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)44, (f32)cpu->fpr[0]);   /* stfs f0,44(r1) */
    cpu->lr = 0x800AA560u;
    return 0x800763FCu;
}

u32 tls_native_fn_800AA560(CPUState* cpu) {
    goto label_800AA560;   /* the region is a graph: enter at the row's pc */
label_800AA560:;
    cpu->downcount -= 6u;   /* the chunk pays this on entry */
    cpu->fpr[28] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)32);   /* lfs f28,32(r1) */
    cpu->ps1[28] = cpu->fpr[28];   /* lfs writes the paired-single half too */
label_800AA564:;
    cpu->gpr[19] = 1u;   /* li r19,1 */
label_800AA568:;
    cpu->fpr[29] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)36);   /* lfs f29,36(r1) */
    cpu->ps1[29] = cpu->fpr[29];   /* lfs writes the paired-single half too */
label_800AA56C:;
    cpu->fpr[30] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)40);   /* lfs f30,40(r1) */
    cpu->ps1[30] = cpu->fpr[30];   /* lfs writes the paired-single half too */
label_800AA570:;
    cpu->fpr[31] = (f64)tls_ldf32(cpu, cpu->gpr[1] + (u32)(s32)44);   /* lfs f31,44(r1) */
    cpu->ps1[31] = cpu->fpr[31];   /* lfs writes the paired-single half too */
label_800AA574:;
    goto label_800AA5A0;   /* b 0x800AA5A0 */
label_800AA578:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30840);   /* lfs f1,-30840(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800AA57C:;
    cpu->gpr[4] = cpu->gpr[1] + 16u;   /* addi r4,r1,16 */
label_800AA580:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[28]);   /* stfs f28,16(r1) */
label_800AA584:;
    cpu->fpr[2] = cpu->fpr[1];   /* fmr f2, f1 */
label_800AA588:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_800AA58C:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)20, (f32)cpu->fpr[29]);   /* stfs f29,20(r1) */
label_800AA590:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)24, (f32)cpu->fpr[30]);   /* stfs f30,24(r1) */
label_800AA594:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[31]);   /* stfs f31,28(r1) */
label_800AA598:;
    cpu->lr = 0x800AA59Cu;   /* continuation of the call at 800AA598 */
    return 0x800BFC18u;
label_800AA5A0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_800AA5A4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)100);   /* lwz r0,100(r3) */
label_800AA5A8:;
    { s32 val_a = (s32)(cpu->gpr[19]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r19, r0 */
label_800AA5AC:;
    if ((cpu->cr & 0x40000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800AA578u;   /* loop yield: hand the head back */
        goto label_800AA578;
    }   /* 4, 1, 0x800AA578 */
label_800AA5B0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800AA5B4:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_800AA5B8:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_800AA5BC:;
    cpu->gpr[6] = 3u;   /* li r6,3 */
label_800AA5C0:;
    cpu->lr = 0x800AA5C4u;   /* continuation of the call at 800AA5C0 */
    return 0x80617D50u;
}

u32 tls_native_fn_800AA59C(CPUState* cpu) {
    goto label_800AA59C;   /* the region is a graph: enter at the row's pc */
label_800AA578:;
    cpu->downcount -= 9u;   /* the chunk pays this on entry */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30840);   /* lfs f1,-30840(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800AA57C:;
    cpu->gpr[4] = cpu->gpr[1] + 16u;   /* addi r4,r1,16 */
label_800AA580:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)16, (f32)cpu->fpr[28]);   /* stfs f28,16(r1) */
label_800AA584:;
    cpu->fpr[2] = cpu->fpr[1];   /* fmr f2, f1 */
label_800AA588:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26380);   /* lwz r3,-26380(r13) */
label_800AA58C:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)20, (f32)cpu->fpr[29]);   /* stfs f29,20(r1) */
label_800AA590:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)24, (f32)cpu->fpr[30]);   /* stfs f30,24(r1) */
label_800AA594:;
    tls_stf32(cpu, cpu->gpr[1] + (u32)(s32)28, (f32)cpu->fpr[31]);   /* stfs f31,28(r1) */
label_800AA598:;
    cpu->lr = 0x800AA59Cu;   /* continuation of the call at 800AA598 */
    return 0x800BFC18u;
label_800AA59C:;
    cpu->downcount -= 1u;   /* the chunk pays this on entry */
    cpu->gpr[19] = cpu->gpr[19] + 1u;   /* addi r19,r19,1 */
label_800AA5A0:;
    cpu->downcount -= 4u;   /* the chunk pays this on entry */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_800AA5A4:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)100);   /* lwz r0,100(r3) */
label_800AA5A8:;
    { s32 val_a = (s32)(cpu->gpr[19]); s32 val_b = (s32)(cpu->gpr[0]); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpw r19, r0 */
label_800AA5AC:;
    if ((cpu->cr & 0x40000000u) == 0u) {
        if (cpu->downcount <= tls_oracle_chain_threshold())
            return 0x800AA578u;   /* loop yield: hand the head back */
        goto label_800AA578;
    }   /* 4, 1, 0x800AA578 */
label_800AA5B0:;
    cpu->downcount -= 5u;   /* the chunk pays this on entry */
    cpu->gpr[3] = 0u;   /* li r3,0 */
label_800AA5B4:;
    cpu->gpr[4] = 1u;   /* li r4,1 */
label_800AA5B8:;
    cpu->gpr[5] = 0u;   /* li r5,0 */
label_800AA5BC:;
    cpu->gpr[6] = 3u;   /* li r6,3 */
label_800AA5C0:;
    cpu->lr = 0x800AA5C4u;   /* continuation of the call at 800AA5C0 */
    return 0x80617D50u;
}

u32 tls_native_fn_800AA5C4(CPUState* cpu) {
    goto label_800AA5C4;   /* the region is a graph: enter at the row's pc */
label_800AA5C4:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26392);   /* lwz r3,-26392(r13) */
label_800AA5C8:;
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[3] + (u32)(s32)88);   /* lwz r0,88(r3) */
label_800AA5CC:;
    { s32 val_a = (s32)(cpu->gpr[0]); s32 val_b = (s32)(0u); u32 cr_bits = 0;
      if (val_a < val_b)  cr_bits |= 0x8u;
      if (val_a > val_b)  cr_bits |= 0x4u;
      if (val_a == val_b) cr_bits |= 0x2u;
      cr_bits |= (cpu->xer >> 31) & 1u;
      cpu->cr = (cpu->cr & 0x0FFFFFFFu) | (cr_bits << 28u); }   /* cmpwi r0, 0 */
label_800AA5D0:;
    if ((cpu->cr & 0x20000000u) != 0u) goto label_800AA68C;   /* 12, 2, 0x800AA68C */
label_800AA5D4:;
    cpu->gpr[0] = cpu->gpr[31] ^ 0x80000000u;   /* xoris r0, r31, 0x8000 */
label_800AA5D8:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)116, cpu->gpr[0]);   /* stw r0,116(r1) */
label_800AA5DC:;
    cpu->gpr[0] = cpu->gpr[30] ^ 0x80000000u;   /* xoris r0, r30, 0x8000 */
label_800AA5E0:;
    cpu->gpr[23] = 0x80730000u;   /* lis r23,-32653 */
label_800AA5E4:;
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)124, cpu->gpr[0]);   /* stw r0,124(r1) */
label_800AA5E8:;
    cpu->gpr[5] = cpu->gpr[22] + 36u;   /* addi r5,r22,36 */
label_800AA5EC:;
    cpu->fpr[4] = tls_ldf64(cpu, cpu->gpr[23] + (u32)(s32)11056);   /* lfd f4,11056(r23) */
label_800AA5F0:;
    cpu->gpr[4] = 4294967295u;   /* li r4,-1 */
label_800AA5F4:;
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfd f1,112(r1) */
label_800AA5F8:;
    cpu->gpr[6] = 0u;   /* li r6,0 */
label_800AA5FC:;
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lfd f0,120(r1) */
label_800AA600:;
    ppc_fsubs(cpu, 3u, 1u, 4u);   /* fsubs f3, f1, f4 */
label_800AA604:;
    cpu->fpr[2] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30824);   /* lfs f2,-30824(r2) */
    cpu->ps1[2] = cpu->fpr[2];   /* lfs writes the paired-single half too */
label_800AA608:;
    ppc_fsubs(cpu, 0u, 0u, 4u);   /* fsubs f0, f0, f4 */
label_800AA60C:;
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30812);   /* lfs f1,-30812(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
label_800AA610:;
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
label_800AA614:;
    ppc_fdivs(cpu, 4u, 3u, 2u);   /* fdivs f4, f3, f2 */
label_800AA618:;
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30840);   /* lfs f3,-30840(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
label_800AA61C:;
    ppc_fdivs(cpu, 5u, 0u, 2u);   /* fdivs f5, f0, f2 */
label_800AA620:;
    cpu->fpr[2] = cpu->fpr[1];   /* fmr f2, f1 */
label_800AA624:;
    cpu->lr = 0x800AA628u;   /* continuation of the call at 800AA624 */
    return 0x8005DF90u;
label_800AA68C:;
    cpu->gpr[11] = cpu->gpr[1] + 224u;   /* addi r11,r1,224 */
label_800AA690:;
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)280, false, 0u, false, 0x800AA690u);   /* psq_l f31, 280(r1), 0, 0 */
label_800AA694:;
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)272);   /* lfd f31,272(r1) */
label_800AA698:;
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)264, false, 0u, false, 0x800AA698u);   /* psq_l f30, 264(r1), 0, 0 */
label_800AA69C:;
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)256);   /* lfd f30,256(r1) */
label_800AA6A0:;
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)248, false, 0u, false, 0x800AA6A0u);   /* psq_l f29, 248(r1), 0, 0 */
label_800AA6A4:;
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)240);   /* lfd f29,240(r1) */
label_800AA6A8:;
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)232, false, 0u, false, 0x800AA6A8u);   /* psq_l f28, 232(r1), 0, 0 */
label_800AA6AC:;
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)224);   /* lfd f28,224(r1) */
label_800AA6B0:;
    cpu->lr = 0x800AA6B4u;   /* continuation of the call at 800AA6B0 */
    return 0x80695ED8u;
}

u32 tls_native_fn_800AA628(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[30] ^ 0x80000000u;   /* xoris r3, r30, 0x8000 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)116, cpu->gpr[3]);   /* stw r3,116(r1) */
    cpu->gpr[0] = cpu->gpr[31] ^ 0x80000000u;   /* xoris r0, r31, 0x8000 */
    cpu->fpr[4] = tls_ldf64(cpu, cpu->gpr[23] + (u32)(s32)11056);   /* lfd f4,11056(r23) */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfd f0,112(r1) */
    cpu->gpr[5] = cpu->gpr[22] + 4u;   /* addi r5,r22,4 */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)124, cpu->gpr[0]);   /* stw r0,124(r1) */
    cpu->gpr[4] = 4294967295u;   /* li r4,-1 */
    ppc_fsubs(cpu, 3u, 0u, 4u);   /* fsubs f3, f0, f4 */
    cpu->fpr[5] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30824);   /* lfs f5,-30824(r2) */
    cpu->ps1[5] = cpu->fpr[5];   /* lfs writes the paired-single half too */
    mem_write32(cpu, cpu->gpr[1] + (u32)(s32)116, cpu->gpr[3]);   /* stw r3,116(r1) */
    cpu->gpr[6] = 0u;   /* li r6,0 */
    cpu->fpr[1] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)120);   /* lfd f1,120(r1) */
    cpu->fpr[0] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)112);   /* lfd f0,112(r1) */
    ppc_fsubs(cpu, 2u, 1u, 4u);   /* fsubs f2, f1, f4 */
    cpu->fpr[6] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30808);   /* lfs f6,-30808(r2) */
    cpu->ps1[6] = cpu->fpr[6];   /* lfs writes the paired-single half too */
    ppc_fdivs(cpu, 7u, 3u, 5u);   /* fdivs f7, f3, f5 */
    cpu->gpr[3] = mem_read32(cpu, cpu->gpr[13] + (u32)(s32)-26640);   /* lwz r3,-26640(r13) */
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30812);   /* lfs f1,-30812(r2) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->fpr[3] = (f64)tls_ldf32(cpu, cpu->gpr[2] + (u32)(s32)-30840);   /* lfs f3,-30840(r2) */
    cpu->ps1[3] = cpu->fpr[3];   /* lfs writes the paired-single half too */
    ppc_fsubs(cpu, 0u, 0u, 4u);   /* fsubs f0, f0, f4 */
    ppc_fdivs(cpu, 4u, 2u, 5u);   /* fdivs f4, f2, f5 */
    ppc_fdivs(cpu, 5u, 0u, 5u);   /* fdivs f5, f0, f5 */
    ppc_fadds(cpu, 2u, 6u, 7u);   /* fadds f2, f6, f7 */
    cpu->lr = 0x800AA68Cu;
    return 0x8005DF90u;
}

u32 tls_native_fn_800AA68C(CPUState* cpu) {
    cpu->gpr[11] = cpu->gpr[1] + 224u;   /* addi r11,r1,224 */
    ppc_psq_load_inline(cpu, 31u, cpu->gpr[1] + (u32)(s32)280, false, 0u, false, 0x800AA690u);   /* psq_l f31, 280(r1), 0, 0 */
    cpu->fpr[31] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)272);   /* lfd f31,272(r1) */
    ppc_psq_load_inline(cpu, 30u, cpu->gpr[1] + (u32)(s32)264, false, 0u, false, 0x800AA698u);   /* psq_l f30, 264(r1), 0, 0 */
    cpu->fpr[30] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)256);   /* lfd f30,256(r1) */
    ppc_psq_load_inline(cpu, 29u, cpu->gpr[1] + (u32)(s32)248, false, 0u, false, 0x800AA6A0u);   /* psq_l f29, 248(r1), 0, 0 */
    cpu->fpr[29] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)240);   /* lfd f29,240(r1) */
    ppc_psq_load_inline(cpu, 28u, cpu->gpr[1] + (u32)(s32)232, false, 0u, false, 0x800AA6A8u);   /* psq_l f28, 232(r1), 0, 0 */
    cpu->fpr[28] = tls_ldf64(cpu, cpu->gpr[1] + (u32)(s32)224);   /* lfd f28,224(r1) */
    cpu->lr = 0x800AA6B4u;
    return 0x80695ED8u;
}

u32 tls_native_fn_800AA6B4(CPUState* cpu) {
    cpu->gpr[0] = mem_read32(cpu, cpu->gpr[1] + (u32)(s32)292);   /* lwz r0,292(r1) */
    cpu->lr = cpu->gpr[0];   /* mtlr r0 */
    cpu->gpr[1] = cpu->gpr[1] + 288u;   /* addi r1,r1,288 */
    return cpu->lr;   /* blr */
}
