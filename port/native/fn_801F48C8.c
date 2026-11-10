/* Port of save_parseSlotStats (0x801F48C8, 208 B, game_save_slot.c) - NINE PIECES, and the plainest
 * alternating split in the batch: four (string lookup, slot store) pairs, each half its own dispatch
 * in the original too, then the epilogue.
 *
 *   PIECE 0  0x801F48C8  frame 48; save lr, f31 (stfd + psq_st) and r29..r31; r29=arg1, r30=arg2,
 *                        r31=arg3; f31 = lfs 0(arg3);               bl str_findChar (0x800DC6B4)
 *   PIECE 1  0x801F4900  f1 = f31; r4 = r3 (the lookup's answer); r3 = r29+88; r5 = 0;
 *                                                                 bl fn_801FED70
 *   PIECE 2  0x801F4914  f31 = lfs 4(r31); r3 = r30;              bl str_findChar
 *   PIECE 3  0x801F4920  f1 = f31; r4 = r3; r3 = r29+88; r5 = 1;   bl fn_801FED70
 *   PIECE 4  0x801F4934  f31 = lfs 8(r31); r3 = r30;              bl str_findChar
 *   PIECE 5  0x801F4940  ... r5 = 2;                               bl fn_801FED70
 *   PIECE 6  0x801F4954  f31 = lfs 12(r31); r3 = r30;             bl str_findChar
 *   PIECE 7  0x801F4960  ... r5 = 3;                               bl fn_801FED70
 *   PIECE 8  0x801F4974  restore f31/r29..r31/lr, drop the frame, blr
 *
 * Two things a reader must not "simplify":
 *   * **f31 crosses the calls through the frame.** Piece 0 spills the CALLER's f31 with `stfd` and
 *     then overwrites f31 with `lfs 0(arg3)`; the value is a local for the whole function and the
 *     epilogue restores the caller's. The frame slot is dead memory w.r.t. the store comparison,
 *     but the value is NOT - so the spill is reproduced as a 64-bit move, not dropped.
 *   * **`r4` is not set in pieces 2/4/6.** The reference leaves whatever the previous callee
 *     returned in r4, so the second lookup's second argument is the first store's answer. The body
 *     therefore must not clobber r4 on those paths either: it writes only what the assembly writes.
 *
 * The `psq_st f31,40(r1)` / `psq_l f31,40(r1)` pair around the frame is a paired-single spill whose
 * reload is immediately overwritten by the `lfd f31,32(r1)` beside it, so it carries no value and
 * the body does not reproduce it (the two stores land in dead frame memory either way). Everything
 * else in this function is integer and byte-exact with no rounding at all.
 */
// PORT-ROW: 0x801F48C8  tls_native_fn_801F48C8  pc  u32,u32,u32  0x800DC6B4  0x801F4900
// PORT-ROW: 0x801F4900  tls_native_fn_801F4900  pc  none  0x801FED70  0x801F4914
// PORT-ROW: 0x801F4914  tls_native_fn_801F4914  pc  none  0x800DC6B4  0x801F4920
// PORT-ROW: 0x801F4920  tls_native_fn_801F4920  pc  none  0x801FED70  0x801F4934
// PORT-ROW: 0x801F4934  tls_native_fn_801F4934  pc  none  0x800DC6B4  0x801F4940
// PORT-ROW: 0x801F4940  tls_native_fn_801F4940  pc  none  0x801FED70  0x801F4954
// PORT-ROW: 0x801F4954  tls_native_fn_801F4954  pc  none  0x800DC6B4  0x801F4960
// PORT-ROW: 0x801F4960  tls_native_fn_801F4960  pc  none  0x801FED70  0x801F4974
// PORT-ROW: 0x801F4974  tls_native_fn_801F4974  pc  none
#include <string.h>
#include "cpu/cpu.h"

static f32 tls_f32_of(u32 bits) { f32 v; memcpy(&v, &bits, sizeof(v)); return v; }
static u64 tls_f64_bits(f64 v) { u64 b; memcpy(&b, &v, sizeof(b)); return b; }
static f64 tls_f64_of(u64 bits) { f64 v; memcpy(&v, &bits, sizeof(v)); return v; }
static f32 tls_ldf32(CPUState* cpu, u32 ea) { return tls_f32_of(mem_read32(cpu, ea)); }   /* lfs */

u32 tls_native_fn_801F48C8(CPUState* cpu, u32 arg1, u32 arg2, u32 arg3) {
    const u32 entry_sp = cpu->gpr[1];
    const u32 frame = entry_sp - 48u;
    mem_write32(cpu, frame, entry_sp);                  /* stwu r1,-48(r1) */
    cpu->gpr[1] = frame;
    mem_write32(cpu, frame + 52u, cpu->lr);             /* stw r0,52(r1) */
    ppc_fp_available_inline(cpu, 0x801F48D4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    mem_write64(cpu, frame + 32u, tls_f64_bits(cpu->fpr[31]));   /* stfd f31,32(r1) */
    ppc_fp_available_inline(cpu, 0x801F48D8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    mem_write32(cpu, frame + 28u, cpu->gpr[31]);         /* stw r31,28(r1) */
    cpu->gpr[31] = arg3;                                /* or r31,r5,r5 */
    mem_write32(cpu, frame + 24u, cpu->gpr[30]);         /* stw r30,24(r1) */
    cpu->gpr[30] = arg2;                                /* or r30,r4,r4 */
    mem_write32(cpu, frame + 20u, cpu->gpr[29]);         /* stw r29,20(r1) */
    cpu->gpr[29] = arg1;                                /* or r29,r3,r3 */
    cpu->gpr[3] = arg2;                                 /* or r3,r30,r30 */
    ppc_fp_available_inline(cpu, 0x801F48F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = (f64)tls_ldf32(cpu, arg3);           /* lfs f31,0(r5) */
    cpu->ps1[31] = cpu->fpr[31];   /* lfs writes the paired-single half too */
    cpu->lr = 0x801F4900u;
    return 0x800DC6B4u;                                 /* bl str_findChar */
}

u32 tls_native_fn_801F4900(CPUState* cpu) {
    cpu->fpr[1] = cpu->fpr[31];                         /* fmr f1,f31 */
    cpu->gpr[4] = cpu->gpr[3];                          /* or r4,r3,r3 */
    cpu->gpr[3] = cpu->gpr[29] + 88u;                   /* addi r3,r29,88 */
    cpu->gpr[5] = 0u;                                   /* li r5,0 */
    cpu->lr = 0x801F4914u;
    return 0x801FED70u;                                 /* bl fn_801FED70 */
}

u32 tls_native_fn_801F4914(CPUState* cpu) {
    cpu->fpr[31] = (f64)tls_ldf32(cpu, cpu->gpr[31] + 4u);   /* lfs f31,4(r31) */
    cpu->ps1[31] = cpu->fpr[31];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[30];                         /* or r3,r30,r30 */
    cpu->lr = 0x801F4920u;
    return 0x800DC6B4u;
}

u32 tls_native_fn_801F4920(CPUState* cpu) {
    cpu->fpr[1] = cpu->fpr[31];                         /* fmr f1,f31 */
    cpu->gpr[4] = cpu->gpr[3];                          /* or r4,r3,r3 */
    cpu->gpr[3] = cpu->gpr[29] + 88u;                   /* addi r3,r29,88 */
    cpu->gpr[5] = 1u;                                   /* li r5,1 */
    cpu->lr = 0x801F4934u;
    return 0x801FED70u;
}

u32 tls_native_fn_801F4934(CPUState* cpu) {
    cpu->fpr[31] = (f64)tls_ldf32(cpu, cpu->gpr[31] + 8u);   /* lfs f31,8(r31) */
    cpu->ps1[31] = cpu->fpr[31];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[30];                         /* or r3,r30,r30 */
    cpu->lr = 0x801F4940u;
    return 0x800DC6B4u;
}

u32 tls_native_fn_801F4940(CPUState* cpu) {
    cpu->fpr[1] = cpu->fpr[31];                         /* fmr f1,f31 */
    cpu->gpr[4] = cpu->gpr[3];                          /* or r4,r3,r3 */
    cpu->gpr[3] = cpu->gpr[29] + 88u;                   /* addi r3,r29,88 */
    cpu->gpr[5] = 2u;                                   /* li r5,2 */
    cpu->lr = 0x801F4954u;
    return 0x801FED70u;
}

u32 tls_native_fn_801F4954(CPUState* cpu) {
    cpu->fpr[31] = (f64)tls_ldf32(cpu, cpu->gpr[31] + 12u);  /* lfs f31,12(r31) */
    cpu->ps1[31] = cpu->fpr[31];   /* lfs writes the paired-single half too */
    cpu->gpr[3] = cpu->gpr[30];                         /* or r3,r30,r30 */
    cpu->lr = 0x801F4960u;
    return 0x800DC6B4u;
}

u32 tls_native_fn_801F4960(CPUState* cpu) {
    cpu->fpr[1] = cpu->fpr[31];                         /* fmr f1,f31 */
    cpu->gpr[4] = cpu->gpr[3];                          /* or r4,r3,r3 */
    cpu->gpr[3] = cpu->gpr[29] + 88u;                   /* addi r3,r29,88 */
    cpu->gpr[5] = 3u;                                   /* li r5,3 */
    cpu->lr = 0x801F4974u;
    return 0x801FED70u;
}

u32 tls_native_fn_801F4974(CPUState* cpu) {
    const u32 frame = cpu->gpr[1];
    cpu->gpr[0] = mem_read32(cpu, frame + 52u);         /* lwz r0,52(r1) */
    /* 5c.46 AP-DV: THE `psq_l` IS PART OF THIS PIECE AND IT WRITES ps1[31]. The body used to skip
     * straight to the `lfd`, which is why the register comparison reported this row as
     * first=ps1_31: `psq_l f31,40(r1),0,0` leaves its loaded single (and ps0's companion) in the
     * paired-single half, the `lfd f31,32(r1)` that follows overwrites only fpr[31], and the body
     * performed neither - so ps1[31] kept whatever the previous f31 writer left. It is the
     * AP-DS section 8 defect in a HAND-WRITTEN body, and the emitter's own form is the fix. */
    ppc_psq_load_inline(cpu, 31u, frame + 40u, false, 0u, false, 0x801F4978u); /* psq_l f31,40(r1),0,0 */
    cpu->fpr[31] = tls_f64_of(mem_read64(cpu, frame + 32u));   /* lfd f31,32(r1) */
    cpu->gpr[31] = mem_read32(cpu, frame + 28u);        /* lwz r31,28(r1) */
    cpu->gpr[30] = mem_read32(cpu, frame + 24u);        /* lwz r30,24(r1) */
    cpu->gpr[29] = mem_read32(cpu, frame + 20u);        /* lwz r29,20(r1) */
    cpu->lr = cpu->gpr[0];                              /* mtlr r0 */
    cpu->gpr[1] = frame + 48u;                          /* addi r1,r1,48 */
    return cpu->lr;                                     /* blr */
}
