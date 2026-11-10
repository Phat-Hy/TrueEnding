/* Port of save_computeCrc32 (0x801F6C80, 252 B, game_save_crc.c) - a CRC/classification routine whose
 * work is done by a CALLEE that fills two staged bytes on the stack, then a search over a 12-byte
 * entry table, then an append. Two rows; the interesting half is that the staged bytes and the f32
 * are handed across the call through GUEST MEMORY, exactly as the assembly does it.
 *
 *   PIECE 0  0x801F6C80  frame (48 B); save lr, f31 (stfd), r31; r31 = self; r3 = arg4;
 *                        *(u8*)(r1+8) = 0; *(u8*)(r1+9) = 0;      bl 0x800DC6B4
 *                        (the callee writes those two staged bytes and returns a u32 in r3)
 *   PIECE 1  0x801F6CB0  r4 = (s8)*(u8*)(r1+9); r5 = (s8)*(u8*)(r1+8);
 *                        *(u32*)(r1+12) = r3;  *(f32*)(r1+16) = (f32)f31;
 *                        count = *(u32*)(self+88)
 *                        if (count == 0) goto append
 *                        for (i = 0, p = self; count--; p += 12, i++) {
 *                            if (*(s8*)(p+92) != r5) continue;
 *                            if (*(s8*)(p+93) != r4) continue;
 *                            if (*(u32*)(p+96) != r3) continue;
 *                            *(u32*)(self + i*12 + 100) = *(u32*)(r1+16);   // the f32's BITS
 *                            goto epilogue;
 *                        }
 *   append:              slot = self + count*12 + 92;
 *                        if (slot != 0) { slot[0] = *(u32*)(r1+8); slot[1] = *(u32*)(r1+12);
 *                                         slot[2] = *(u32*)(r1+16); }
 *                        *(u32*)(self+88) = *(u32*)(self+88) + 1;
 *   epilogue:            lwz lr / lfd f31 / lwz r31 / drop the frame / blr
 *
 * THREE DETAILS THE GATE WOULD CATCH: the two staged bytes are SIGN-EXTENDED (`extsb`) before the
 * compares, so the body must sign-extend `(s8)`; `cmplwi r8,0` is an UNSIGNED "is it zero" test;
 * and `addic. r3, r0, 92` is a null check on the computed slot (`bc 12,2` = beq). The f32 is passed
 * as BITS (`stfs f31,16(r1)` then `lwz r4,16(r1)` in the reference), which the body reproduces with
 * mem_write32 of the narrowed value - no float comparison is involved.
 *
 * f1 is not a manifest argument: the reference copies whatever r1.. the register file holds with
 * `fmr f31, f1`, so the body reads cpu->fpr[1] directly and needs no f32 column.
 */
// PORT-ROW: 0x801F6C80  tls_native_fn_801F6C80  pc  u32,u32  0x800DC6B4  0x801F6CB0
// PORT-ROW: 0x801F6CB0  tls_native_fn_801F6CB0  pc  none
#include "cpu/cpu.h"
#include <string.h>

static u32 tls_f32_bits(f32 v) { u32 b; memcpy(&b, &v, sizeof(b)); return b; }
static u64 tls_f64_bits(f64 v) { u64 b; memcpy(&b, &v, sizeof(b)); return b; }
static void tls_set_f64(f64* dst, u64 bits) { memcpy(dst, &bits, sizeof(f64)); }

/* `cmpw`/`cmplw`'s CR0, exactly as emitter.c inlines it: signed or unsigned LT/GT/EQ plus SO from
 * XER bit 31. 5c.46 AP-DV added these because the body's four compares wrote no CR0 at all. */
static void tls_cr0_cmpw(CPUState* cpu, s32 a, s32 b) {
    u32 bits = 0;
    if (a < b) bits |= 0x8u;
    if (a > b) bits |= 0x4u;
    if (a == b) bits |= 0x2u;
    bits |= (cpu->xer >> 31) & 1u;
    cpu->cr = (cpu->cr & ~(0xFu << 28)) | (bits << 28);
}

static void tls_cr0_cmplw(CPUState* cpu, u32 a, u32 b) {
    u32 bits = 0;
    if (a < b) bits |= 0x8u;
    if (a > b) bits |= 0x4u;
    if (a == b) bits |= 0x2u;
    bits |= (cpu->xer >> 31) & 1u;
    cpu->cr = (cpu->cr & ~(0xFu << 28)) | (bits << 28);
}

u32 tls_native_fn_801F6C80(CPUState* cpu, u32 self, u32 arg4) {
    const u32 entry_sp = cpu->gpr[1];
    const u32 frame = entry_sp - 48u;
    mem_write32(cpu, frame, entry_sp);                  /* stwu r1,-48(r1) */
    cpu->gpr[1] = frame;
    mem_write32(cpu, frame + 52u, cpu->lr);             /* mflr r0; stw r0,52(r1) */
    ppc_fp_available_inline(cpu, 0x801F6C90);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    mem_write64(cpu, frame + 40u, tls_f64_bits(cpu->fpr[31]));   /* stfd f31,40(r1) */
    ppc_fp_available_inline(cpu, 0x801F6C94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    cpu->fpr[31] = cpu->fpr[1];                         /* fmr f31,f1 */
    mem_write32(cpu, frame + 36u, cpu->gpr[31]);        /* stw r31,36(r1) */
    cpu->gpr[31] = self;                                /* or r31,r3,r3 */
    cpu->gpr[3] = arg4;                                 /* or r3,r4,r4 */
    mem_write8(cpu, frame + 8u, 0u);                    /* stb r0,8(r1) */
    mem_write8(cpu, frame + 9u, 0u);                    /* stb r0,9(r1) */
    cpu->lr = 0x801F6CB0u;
    return 0x800DC6B4u;                                 /* bl 0x800DC6B4 */
}

/* 5c.46 AP-DV: THE SEARCH RUNS IN THE GUEST'S OWN REGISTERS. This body kept the entry pointer, the
 * counter, the count, the two bytes and the append count in C locals and computed the append into a
 * local `slot`, so nothing the loop keeps reached the guest - the register comparison reported
 * first=gpr3 on all 19 719 calls (native = the callee's return value, oracle = the slot count, i.e.
 * `lwz r3,88(r31)` at 0x801F6D58, which the body never performed). Behind it: r4/r5 (the `extsb`
 * bytes), r6 (the index), r7 (the advancing entry pointer), r8 (the count), **CTR** (`mtctr r8`
 * minus the passes `bdnz` made) and FOUR CR0 writes (`cmplwi r8,0`, `cmpw r5,r0`, `cmpw r4,r0`,
 * `cmplw r3,r0`, and `addic.`'s record form) - AP-DT section 2's rule, and AP-DU section 2's reason
 * for expecting more than one defect per row.
 *
 * ONE THING THIS ROW TAUGHT THE HARD WAY: the FIRST version of this repair computed the match path's
 * store address as `self + *(entry+96) + 100`, because the instruction dump it was written from had
 * 0x801F6D0C (`mulli r0,r6,12`) missing - the line fell between two slices of the listing - so the
 * `add r3,r31,r0` looked like it used the field just compared. The STORE comparison caught it in one
 * run: 1 720 differing bytes, and the row's own oracle moved with the timeline. The register check
 * cannot see that class of mistake (both versions leave r3 as a pointer), which is why the store
 * comparison and the charge remain the outer acceptance test.
 *
 * `addic.` sets XER[CA] (bit 29) and CR0; `bdnz` decrements CTR without touching CR0. The loop and
 * its hand-over are unchanged, so the guest path and the charge cannot move. */
u32 tls_native_fn_801F6CB0(CPUState* cpu) {
    const u32 frame = cpu->gpr[1];
    const u32 self = cpu->gpr[31];                      /* r31, set by piece 0 */

    cpu->gpr[4] = mem_read8(cpu, frame + 9u);           /* lbz r4,9(r1) */
    cpu->gpr[7] = self;                                 /* or r7,r31,r31 */
    cpu->gpr[0] = mem_read8(cpu, frame + 8u);           /* lbz r0,8(r1) */
    cpu->gpr[6] = 0u;                                   /* li r6,0 */
    cpu->gpr[8] = mem_read32(cpu, self + 88u);          /* lwz r8,88(r31) */
    cpu->gpr[4] = (u32)(s32)(s8)cpu->gpr[4];            /* extsb r4,r4 */
    mem_write32(cpu, frame + 12u, cpu->gpr[3]);         /* stw r3,12(r1) - the callee's result */
    cpu->gpr[5] = (u32)(s32)(s8)cpu->gpr[0];            /* extsb r5,r0 */
    mem_write32(cpu, frame + 16u, tls_f32_bits((f32)cpu->fpr[31]));  /* stfs f31,16(r1) */
    cpu->ctr = cpu->gpr[8];                             /* mtctr r8 */
    tls_cr0_cmplw(cpu, cpu->gpr[8], 0u);                /* cmplwi r8,0 */
    if (!(cpu->gpr[8] > 0u)) goto tls_append;           /* bc 4,1 (ble) -> 0x801F6D2C */

    for (;;) {
        cpu->gpr[0] = mem_read8(cpu, cpu->gpr[7] + 92u);        /* lbz r0,92(r7) */
        cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];                /* extsb r0,r0 */
        tls_cr0_cmpw(cpu, (s32)cpu->gpr[5], (s32)cpu->gpr[0]);  /* cmpw r5,r0 */
        if ((s32)cpu->gpr[5] == (s32)cpu->gpr[0]) {
            cpu->gpr[0] = mem_read8(cpu, cpu->gpr[7] + 93u);    /* lbz r0,93(r7) */
            cpu->gpr[0] = (u32)(s32)(s8)cpu->gpr[0];            /* extsb r0,r0 */
            tls_cr0_cmpw(cpu, (s32)cpu->gpr[4], (s32)cpu->gpr[0]);  /* cmpw r4,r0 */
            if ((s32)cpu->gpr[4] == (s32)cpu->gpr[0]) {
                cpu->gpr[0] = mem_read32(cpu, cpu->gpr[7] + 96u);   /* lwz r0,96(r7) */
                tls_cr0_cmplw(cpu, cpu->gpr[3], cpu->gpr[0]);       /* cmplw r3,r0 */
                if (cpu->gpr[3] == cpu->gpr[0]) {
                    /* 0x801F6D0C mulli r0,r6,12 OVERWRITES r0 before the `add`, so the address is
                     * the ENTRY's own offset, not the field just compared. Getting that wrong is a
                     * measured 1 720 differing bytes and the whole timeline behind it: the first
                     * version of this repair read the instruction list without 0x801F6D0C (it fell
                     * between two slices of the dump) and the STORE comparison caught it, not the
                     * register one - the row still reported gpr3, with a "correct" arithmetic
                     * mistake behind it. */
                    cpu->gpr[0] = (u32)((s64)(s32)cpu->gpr[6] * (s64)(s32)12);  /* mulli r0,r6,12 */
                    cpu->gpr[4] = mem_read32(cpu, frame + 16u);     /* lwz r4,16(r1) */
                    cpu->gpr[3] = self + cpu->gpr[0];               /* add r3,r31,r0 */
                    mem_write32(cpu, cpu->gpr[3] + 100u, cpu->gpr[4]);  /* stw r4,100(r3) */
                    goto tls_epilogue;                              /* b 0x801F6D64 */
                }
            }
        }
        cpu->gpr[7] += 12u;                             /* addi r7,r7,12 */
        cpu->gpr[6] += 1u;                              /* addi r6,r6,1 */
        cpu->ctr--;                                     /* bdnz r8 */
        if (cpu->ctr != 0u) continue;
        break;
    }

tls_append:
    cpu->gpr[0] = mem_read32(cpu, self + 88u);          /* lwz r0,88(r31) */
    cpu->gpr[0] = (cpu->gpr[0] * 12u) & 0xFFFFFFFFu;    /* mulli r0,r0,12 */
    cpu->gpr[0] = self + cpu->gpr[0];                   /* add r0,r31,r0 */
    {   /* addic. r3, r0, 92 - the sum, XER[CA] and CR0 */
        u64 res = (u64)cpu->gpr[0] + 92u;
        cpu->gpr[3] = (u32)res;
        cpu->xer = (cpu->xer & ~0x20000000u) | (((u32)(res >> 32) & 1u) << 29);
    }
    tls_cr0_cmpw(cpu, (s32)cpu->gpr[3], 0);             /* its record form */
    if ((s32)cpu->gpr[3] != 0) {                        /* bc 12,2 -> skip the three stores */
        cpu->gpr[0] = mem_read32(cpu, frame + 8u);      /* lwz r0,8(r1) */
        mem_write32(cpu, cpu->gpr[3] + 0u, cpu->gpr[0]);/* stw r0,0(r3) */
        cpu->gpr[0] = mem_read32(cpu, frame + 12u);     /* lwz r0,12(r1) */
        mem_write32(cpu, cpu->gpr[3] + 4u, cpu->gpr[0]);/* stw r0,4(r3) */
        cpu->gpr[0] = mem_read32(cpu, frame + 16u);     /* lwz r0,16(r1) */
        mem_write32(cpu, cpu->gpr[3] + 8u, cpu->gpr[0]);/* stw r0,8(r3) */
    }
    cpu->gpr[3] = mem_read32(cpu, self + 88u);          /* lwz r3,88(r31) */
    cpu->gpr[0] = cpu->gpr[3] + 1u;                     /* addi r0,r3,1 */
    mem_write32(cpu, self + 88u, cpu->gpr[0]);          /* stw r0,88(r31) */

tls_epilogue:
    /* Epilogue: lwz r0,52(r1); lfd f31,40(r1); lwz r31,36(r1); mtlr r0; addi r1,r1,48; blr. */
    cpu->gpr[0] = mem_read32(cpu, frame + 52u);
    cpu->lr = cpu->gpr[0];
    tls_set_f64(&cpu->fpr[31], mem_read64(cpu, frame + 40u));
    cpu->gpr[31] = mem_read32(cpu, frame + 36u);
    cpu->gpr[1] = frame + 48u;
    return cpu->lr;
}
