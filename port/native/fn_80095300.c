/* Port of fn_80095300 (0x80095300, 476 B, game_lockon.c) - TWENTY-EIGHT of its thirty-one pieces: a
 * render-state assembler that owns a 416-byte frame of matrices and passes POINTERS INTO IT to every
 * callee (`addi r3,r1,344`), so every piece is a register setup plus one cross-chunk call.
 *
 * The three pieces this body does NOT take - 9, 10 and 22 - are the multi-exit class (AP-CT §4):
 * piece 9's `bc 12,0` lands exactly on piece 25's entry (a DIFFERENT call, `0x80070B60`), and piece
 * 10's `bc 12,0` jumps to `0x8009545C` inside piece 22, whose call is `0x80091C00` rather than its
 * own. One row carries one 6th column, so those pieces cannot say which lr they mean; they are left
 * to the recompiled chunk, which is always safe here:
 *
 *   piece 8 hands over `0x80476130` with lr `0x8009538C` -> piece 10's entry, NO row -> the original
 *   runs 0x8009538C..0x800953A8 (setting r30/r31) and hands `0x80091C00` over with lr 0x800953AC
 *   -> piece 11's row, which reads r30/r31/r3 exactly as the reference left them.
 *
 * PIECE 8 is the interesting row: an IN-BLOCK call (`notify` at 0x800952F8, in the same chunk) whose
 * r3 is then used as an argument downstream, immediately followed by a cross-chunk hand-over. Both
 * shapes in one body, in the reference's own order: the in-block call runs first (the original's
 * `goto`), then r3 = its answer, then the callee is handed to the chassis.
 *
 * Zero stores in any of the 28 pieces except piece 0's prologue, which is an ENTRY piece (its frame
 * is below sp_entry and outside the store comparison); the matrix slots the callees fill are written
 * by THEIR dispatches, not by this body.
 */
// PORT-ROW: 0x80095300  tls_native_fn_80095300  pc  none  0x80695EAC  0x80095314
// PORT-ROW: 0x80095314  tls_native_fn_80095314  pc  none  0x8008E2DC  0x80095320
// PORT-ROW: 0x80095320  tls_native_fn_80095320  pc  none  0x8000DD04  0x80095328
// PORT-ROW: 0x80095328  tls_native_fn_80095328  pc  none  0x8008CCD4  0x80095334
// PORT-ROW: 0x80095334  tls_native_fn_80095334  pc  none  0x8000D124  0x80095340
// PORT-ROW: 0x80095340  tls_native_fn_80095340  pc  none  0x8000DD04  0x80095348
// PORT-ROW: 0x80095348  tls_native_fn_80095348  pc  none  0x8008CCC0  0x80095354
// PORT-ROW: 0x80095354  tls_native_fn_80095354  pc  none  0x8000D124  0x80095360
// PORT-ROW: 0x80095360  tls_native_fn_80095360  pc  none  0x8008CCE8  0x80095378
// PORT-ROW: 0x800953AC  tls_native_fn_800953AC  pc  none  0x8008CD50  0x800953C0
// PORT-ROW: 0x800953C0  tls_native_fn_800953C0  pc  none  0x80070B60  0x800953D0
// PORT-ROW: 0x800953D0  tls_native_fn_800953D0  pc  none  0x8008F5F8  0x800953E0
// PORT-ROW: 0x800953E0  tls_native_fn_800953E0  pc  none  0x8008E2E0  0x800953EC
// PORT-ROW: 0x800953EC  tls_native_fn_800953EC  pc  none  0x80091C00  0x800953FC
// PORT-ROW: 0x800953FC  tls_native_fn_800953FC  pc  none  0x8008CD50  0x80095410
// PORT-ROW: 0x80095410  tls_native_fn_80095410  pc  none  0x80070B60  0x80095420
// PORT-ROW: 0x80095420  tls_native_fn_80095420  pc  none  0x8008F5F8  0x80095430
// PORT-ROW: 0x80095430  tls_native_fn_80095430  pc  none  0x8008E2E0  0x8009543C
// PORT-ROW: 0x8009543C  tls_native_fn_8009543C  pc  none  0x80070C98  0x8009544C
// PORT-ROW: 0x8009544C  tls_native_fn_8009544C  pc  none  0x8008E2E0  0x80095458
// PORT-ROW: 0x8009546C  tls_native_fn_8009546C  pc  none  0x8008CD50  0x80095480
// PORT-ROW: 0x80095480  tls_native_fn_80095480  pc  none  0x8008CD1C  0x8009548C
// PORT-ROW: 0x8009548C  tls_native_fn_8009548C  pc  none  0x80070B60  0x8009549C
// PORT-ROW: 0x8009549C  tls_native_fn_8009549C  pc  none  0x8008E2E0  0x800954A8
// PORT-ROW: 0x800954A8  tls_native_fn_800954A8  pc  none  0x8008F5F8  0x800954B8
// PORT-ROW: 0x800954B8  tls_native_fn_800954B8  pc  none  0x8008E2E0  0x800954C4
// PORT-ROW: 0x800954C4  tls_native_fn_800954C4  pc  none  0x80695EF8  0x800954CC
// PORT-ROW: 0x800954CC  tls_native_fn_800954CC  pc  none
#include <string.h>
#include "cpu/cpu.h"
#include "tls_native_decls.h"          /* tls_native_guest_call */

static f32 tls_f32_of(u32 bits) { f32 v; memcpy(&v, &bits, sizeof(v)); return v; }
static f32 tls_ldf32(CPUState* cpu, u32 ea) { return tls_f32_of(mem_read32(cpu, ea)); }   /* lfs */

u32 tls_native_fn_80095300(CPUState* cpu) {
    const u32 entry_sp = cpu->gpr[1];
    const u32 frame = entry_sp - 416u;
    mem_write32(cpu, frame, entry_sp);                  /* stwu r1,-416(r1) */
    cpu->gpr[1] = frame;
    mem_write32(cpu, frame + 420u, cpu->lr);            /* stw r0,420(r1) */
    cpu->gpr[11] = frame + 416u;                        /* addi r11,r1,416 */
    cpu->lr = 0x80095314u;
    return 0x80695EACu;                                 /* bl _savegpr_27 */
}

u32 tls_native_fn_80095314(CPUState* cpu) {
    cpu->gpr[27] = cpu->gpr[3];                         /* or r27,r3,r3 */
    cpu->gpr[28] = cpu->gpr[4];                         /* or r28,r4,r4 */
    cpu->lr = 0x80095320u;
    return 0x8008E2DCu;
}

u32 tls_native_fn_80095320(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28];                         /* or r3,r28,r28 */
    cpu->lr = 0x80095328u;
    return 0x8000DD04u;
}

u32 tls_native_fn_80095328(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[3];                          /* or r4,r3,r3 */
    cpu->gpr[3] = cpu->gpr[1] + 20u;                    /* addi r3,r1,20 */
    cpu->lr = 0x80095334u;
    return 0x8008CCD4u;
}

u32 tls_native_fn_80095334(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[27];                         /* or r3,r27,r27 */
    cpu->gpr[4] = cpu->gpr[1] + 20u;                    /* addi r4,r1,20 */
    cpu->lr = 0x80095340u;
    return 0x8000D124u;
}

u32 tls_native_fn_80095340(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28];                         /* or r3,r28,r28 */
    cpu->lr = 0x80095348u;
    return 0x8000DD04u;
}

u32 tls_native_fn_80095348(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[3];                          /* or r4,r3,r3 */
    cpu->gpr[3] = cpu->gpr[1] + 8u;                     /* addi r3,r1,8 */
    cpu->lr = 0x80095354u;
    return 0x8008CCC0u;
}

u32 tls_native_fn_80095354(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[27] + 12u;                   /* addi r3,r27,12 */
    cpu->gpr[4] = cpu->gpr[1] + 8u;                     /* addi r4,r1,8 */
    cpu->lr = 0x80095360u;
    return 0x8000D124u;
}

u32 tls_native_fn_80095360(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[28];                         /* or r3,r28,r28 */
    /* 80095364: bl 0x800952F8 - in the SAME chunk, so the original's block ran it here. Its r3 is
     * the argument the next hand-over needs, which is why the order is load-bearing. */
    tls_native_guest_call(cpu, 0x800952F8u);
    cpu->gpr[29] = cpu->gpr[3];                         /* or r29,r3,r3 */
    cpu->gpr[3] = cpu->gpr[1] + 344u;                   /* addi r3,r1,344 */
    cpu->gpr[4] = cpu->gpr[29];                         /* or r4,r29,r29 */
    cpu->lr = 0x80095378u;
    return 0x8008CCE8u;
}

u32 tls_native_fn_800953AC(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[3];                          /* or r5,r3,r3 */
    cpu->gpr[3] = cpu->gpr[1] + 296u;                   /* addi r3,r1,296 */
    cpu->gpr[4] = cpu->gpr[31] + cpu->gpr[30] * 48u;    /* mulli r0,r30,48 ; add r4,r31,r0 */
    cpu->lr = 0x800953C0u;
    return 0x8008CD50u;
}

u32 tls_native_fn_800953C0(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[28] + 172u);   /* lfs f1,172(r28) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[27];                         /* or r4,r27,r27 */
    cpu->gpr[3] = cpu->gpr[1] + 176u;                   /* addi r3,r1,176 */
    cpu->lr = 0x800953D0u;
    return 0x80070B60u;
}

u32 tls_native_fn_800953D0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 128u;                   /* addi r3,r1,128 */
    cpu->gpr[4] = cpu->gpr[1] + 176u;                   /* addi r4,r1,176 */
    cpu->gpr[5] = cpu->gpr[1] + 296u;                   /* addi r5,r1,296 */
    cpu->lr = 0x800953E0u;
    return 0x8008F5F8u;
}

u32 tls_native_fn_800953E0(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 176u;                   /* addi r3,r1,176 */
    cpu->gpr[4] = cpu->gpr[1] + 128u;                   /* addi r4,r1,128 */
    cpu->lr = 0x800953ECu;
    return 0x8008E2E0u;
}

u32 tls_native_fn_800953EC(CPUState* cpu) {
    cpu->gpr[30] = mem_read32(cpu, cpu->gpr[28] + 180u);   /* lwz r30,180(r28) */
    cpu->gpr[3] = cpu->gpr[29] + 48u;                   /* addi r3,r29,48 */
    cpu->gpr[4] = cpu->gpr[30];                         /* or r4,r30,r30 */
    cpu->lr = 0x800953FCu;
    return 0x80091C00u;
}

u32 tls_native_fn_800953FC(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[3];                          /* or r5,r3,r3 */
    cpu->gpr[3] = cpu->gpr[1] + 248u;                   /* addi r3,r1,248 */
    cpu->gpr[4] = cpu->gpr[31] + cpu->gpr[30] * 48u;    /* mulli r0,r30,48 ; add r4,r31,r0 */
    cpu->lr = 0x80095410u;
    return 0x8008CD50u;
}

u32 tls_native_fn_80095410(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[28] + 172u);   /* lfs f1,172(r28) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[27];                         /* or r4,r27,r27 */
    cpu->gpr[3] = cpu->gpr[1] + 152u;                   /* addi r3,r1,152 */
    cpu->lr = 0x80095420u;
    return 0x80070B60u;
}

u32 tls_native_fn_80095420(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 104u;                   /* addi r3,r1,104 */
    cpu->gpr[4] = cpu->gpr[1] + 152u;                   /* addi r4,r1,152 */
    cpu->gpr[5] = cpu->gpr[1] + 248u;                   /* addi r5,r1,248 */
    cpu->lr = 0x80095430u;
    return 0x8008F5F8u;
}

u32 tls_native_fn_80095430(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 152u;                   /* addi r3,r1,152 */
    cpu->gpr[4] = cpu->gpr[1] + 104u;                   /* addi r4,r1,104 */
    cpu->lr = 0x8009543Cu;
    return 0x8008E2E0u;
}

u32 tls_native_fn_8009543C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 80u;                    /* addi r3,r1,80 */
    cpu->gpr[4] = cpu->gpr[1] + 176u;                   /* addi r4,r1,176 */
    cpu->gpr[5] = cpu->gpr[1] + 152u;                   /* addi r5,r1,152 */
    cpu->lr = 0x8009544Cu;
    return 0x80070C98u;
}

u32 tls_native_fn_8009544C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[27];                         /* or r3,r27,r27 */
    cpu->gpr[4] = cpu->gpr[1] + 80u;                    /* addi r4,r1,80 */
    cpu->lr = 0x80095458u;
    return 0x8008E2E0u;
}

u32 tls_native_fn_8009546C(CPUState* cpu) {
    cpu->gpr[5] = cpu->gpr[3];                          /* or r5,r3,r3 */
    cpu->gpr[3] = cpu->gpr[1] + 200u;                   /* addi r3,r1,200 */
    cpu->gpr[4] = cpu->gpr[31] + cpu->gpr[30] * 48u;    /* mulli r0,r30,48 ; add r4,r31,r0 */
    cpu->lr = 0x80095480u;
    return 0x8008CD50u;
}

u32 tls_native_fn_80095480(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[1] + 344u;                   /* addi r3,r1,344 */
    cpu->gpr[4] = cpu->gpr[1] + 200u;                   /* addi r4,r1,200 */
    cpu->lr = 0x8009548Cu;
    return 0x8008CD1Cu;
}

u32 tls_native_fn_8009548C(CPUState* cpu) {
    cpu->fpr[1] = (f64)tls_ldf32(cpu, cpu->gpr[28] + 172u);   /* lfs f1,172(r28) */
    cpu->ps1[1] = cpu->fpr[1];   /* lfs writes the paired-single half too */
    cpu->gpr[4] = cpu->gpr[27];                         /* or r4,r27,r27 */
    cpu->gpr[3] = cpu->gpr[1] + 56u;                    /* addi r3,r1,56 */
    cpu->lr = 0x8009549Cu;
    return 0x80070B60u;
}

u32 tls_native_fn_8009549C(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[27];                         /* or r3,r27,r27 */
    cpu->gpr[4] = cpu->gpr[1] + 56u;                    /* addi r4,r1,56 */
    cpu->lr = 0x800954A8u;
    return 0x8008E2E0u;
}

u32 tls_native_fn_800954A8(CPUState* cpu) {
    cpu->gpr[4] = cpu->gpr[27];                         /* or r4,r27,r27 */
    cpu->gpr[3] = cpu->gpr[1] + 32u;                    /* addi r3,r1,32 */
    cpu->gpr[5] = cpu->gpr[1] + 344u;                   /* addi r5,r1,344 */
    cpu->lr = 0x800954B8u;
    return 0x8008F5F8u;
}

u32 tls_native_fn_800954B8(CPUState* cpu) {
    cpu->gpr[3] = cpu->gpr[27];                         /* or r3,r27,r27 */
    cpu->gpr[4] = cpu->gpr[1] + 32u;                    /* addi r4,r1,32 */
    cpu->lr = 0x800954C4u;
    return 0x8008E2E0u;
}

u32 tls_native_fn_800954C4(CPUState* cpu) {
    cpu->gpr[11] = cpu->gpr[1] + 416u;                  /* addi r11,r1,416 */
    cpu->lr = 0x800954CCu;
    return 0x80695EF8u;                                 /* bl _restgpr_27 */
}

u32 tls_native_fn_800954CC(CPUState* cpu) {
    const u32 frame = cpu->gpr[1];
    cpu->lr = mem_read32(cpu, frame + 420u);            /* lwz r0,420(r1); mtlr r0 */
    cpu->gpr[1] = frame + 416u;                         /* addi r1,r1,416 */
    return cpu->lr;                                     /* blr */
}
