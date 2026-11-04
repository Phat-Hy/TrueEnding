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

u32 tls_native_fn_801F6C80(CPUState* cpu, u32 self, u32 arg4) {
    const u32 entry_sp = cpu->gpr[1];
    const u32 frame = entry_sp - 48u;
    mem_write32(cpu, frame, entry_sp);                  /* stwu r1,-48(r1) */
    cpu->gpr[1] = frame;
    mem_write32(cpu, frame + 52u, cpu->lr);             /* mflr r0; stw r0,52(r1) */
    mem_write64(cpu, frame + 40u, tls_f64_bits(cpu->fpr[31]));   /* stfd f31,40(r1) */
    cpu->fpr[31] = cpu->fpr[1];                         /* fmr f31,f1 */
    mem_write32(cpu, frame + 36u, cpu->gpr[31]);        /* stw r31,36(r1) */
    cpu->gpr[31] = self;                                /* or r31,r3,r3 */
    cpu->gpr[3] = arg4;                                 /* or r3,r4,r4 */
    mem_write8(cpu, frame + 8u, 0u);                    /* stb r0,8(r1) */
    mem_write8(cpu, frame + 9u, 0u);                    /* stb r0,9(r1) */
    cpu->lr = 0x801F6CB0u;
    return 0x800DC6B4u;                                 /* bl 0x800DC6B4 */
}

u32 tls_native_fn_801F6CB0(CPUState* cpu) {
    const u32 frame = cpu->gpr[1];
    const u32 self = cpu->gpr[31];                      /* r31, set by piece 0 */

    const u32 b1 = (u32)(s32)(s8)mem_read8(cpu, frame + 9u);         /* lbz r4,9 / extsb r4 */
    const u32 b0 = (u32)(s32)(s8)mem_read8(cpu, frame + 8u);         /* lbz r0,8 / extsb r5 */
    mem_write32(cpu, frame + 12u, cpu->gpr[3]);         /* stw r3,12(r1) - the callee's result */
    mem_write32(cpu, frame + 16u, tls_f32_bits((f32)cpu->fpr[31]));  /* stfs f31,16(r1) */

    const u32 count = mem_read32(cpu, self + 88u);      /* lwz r8,88(r31) */
    u32 idx = 0u;
    int found = 0;

    if (count != 0u) {                                  /* mtctr r8 ; cmplwi r8,0 ; ble */
        for (u32 done = 0, p = self; done < count; done++, p += 12u) {
            const u32 e0 = (u32)(s32)(s8)mem_read8(cpu, p + 92u);        /* lbz r0,92(r7) / extsb */
            if (b0 != e0)                                    /* cmpw r5,r0 ; bne */
                continue;
            const u32 e1 = (u32)(s32)(s8)mem_read8(cpu, p + 93u);        /* lbz r0,93(r7) / extsb */
            if (b1 != e1)                                    /* cmpw r4,r0 ; bne */
                continue;
            if (cpu->gpr[3] != mem_read32(cpu, p + 96u))     /* lwz r0,96(r7) ; cmplw */
                continue;
            mem_write32(cpu, self + done * 12u + 100u, mem_read32(cpu, frame + 16u));
            idx = done;
            found = 1;
            break;
        }
    }

    if (!found) {
        const u32 slot = self + count * 12u + 92u;      /* mulli / add / addic. r3,r0,92 */
        if (slot != 0u) {                               /* bc 12,2 (beq) */
            mem_write32(cpu, slot + 0u, mem_read32(cpu, frame + 8u));
            mem_write32(cpu, slot + 4u, mem_read32(cpu, frame + 12u));
            mem_write32(cpu, slot + 8u, mem_read32(cpu, frame + 16u));
        }
        const u32 n = mem_read32(cpu, self + 88u);      /* lwz r3,88(r31) ; addi ; stw */
        mem_write32(cpu, self + 88u, n + 1u);
    }
    (void)idx;

    /* Epilogue: lwz r0,52(r1); lfd f31,40(r1); lwz r31,36(r1); mtlr r0; addi r1,r1,48; blr. */
    cpu->lr = mem_read32(cpu, frame + 52u);
    tls_set_f64(&cpu->fpr[31], mem_read64(cpu, frame + 40u));
    cpu->gpr[31] = mem_read32(cpu, frame + 36u);
    cpu->gpr[1] = frame + 48u;
    return cpu->lr;
}
