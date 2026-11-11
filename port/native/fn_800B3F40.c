/* Port of fn_800B3F40 (0x800B3F40, 276 B, game_draw_2d.c) - the five-level buffer clear: it writes
 * one float constant over five float arrays, whose lengths are 1024, 256, 64, 16 and 4. 69
 * instructions, three loops (an 8-wide store loop, a scalar tail, and the five-array outer loop), no
 * calls, no PSQ.
 *
 * WHAT IT DOES, read off the assembly (src/game_draw_2d.c:2128):
 *
 *   if (r4 != 0) return r3;                    cmpwi r4, 0 ; bnelr   (r4 is a "please skip" flag)
 *   f0 = *(f32*)lbl_80880F4C                   lfs f0, .sdata2
 *   for (i = 0; i < 5; i++) {                  addi r4/r3 ; cmpwi r4, 5
 *       n = (32 >> i) * (32 >> i)              sraw r5,r9,r4 ; mullw r5,r5,r5  -> 1024..4
 *       i_written = 0;
 *       if (n > 8) {                           cmpwi r5,8 ; ble tail
 *           blocks = (u32)(n - 1) >> 3;        addi r0,r7,7 ; srwi r0,r0,3 ; mtctr
 *           for (b = 0; b < blocks; b++)        the ad-hoc conditions around it (cmpwi cr1 0,
 *               for (k = 0; k < 8; k++)         subi r8,0x2 / cmpw 0x7FFFFFFE) always take the
 *                   *(f32*)(*(u32*)(r3+0x14) + (i_written+k)*4) = f0;   unrolled path here, since
 *               i_written += 8;                  n > 8 is positive; kept in the port verbatim
 *       }
 *       while (i_written < n) {                subf/mtctr ; cmpw r6,r5 ; bge
 *           *(f32*)(*(u32*)(r3+0x14) + i_written*4) = f0;   stfsx, r7 += 4
 *           i_written++;
 *       }
 *       r3 += 4;                               the array POINTER is re-read from r3+0x14 every store
 *   }                                          (lwz r7, 0x14(r3) before each stfs/stfsx), because the
 *   return r3;                                 compiler cannot prove the fill does not alias it
 *
 * SO THE ARRAYS ARE *(u32*)(self + 0x14 + 4*i), and 0x14(r3) is reloaded before every single store -
 * the port keeps that reload, so an aliased pointer store behaves like the original.
 *
 * THE CONSTANT IS NOT GUESSED. f0 is `lfs` from lbl_80880F4C (.sdata2:0x80880F4C, a 4-byte float),
 * whose value is not in the source tree; the port reads it from guest memory at that address, which
 * is exactly where the original reads it and therefore cannot be wrong about it.
 *
 * ARGS: r3 (the pointer table base) and r4 (the skip flag), both read before written. The two dead
 * branches of the "should this loop be unrolled" test are reproduced structurally, not guessed away.
 *
 * RET: u32 - r3 is NOT left alone: the outer loop does `addi r3, r3, 0x4` five times, so the
 * function returns self + 0x14 on the fill path and self on the early-return path. Declaring that
 * makes the gate compare r3 as well as the stores, which is free extra coverage.
 */
// PORT-ROW: 0x800B3F40  tls_native_fn_800B3F40  u32  u32,u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"

/* The float constant's address in the guest image (.sdata2). */
#define TLS_LBL_80880F4C 0x80880F4Cu

u32 tls_native_fn_800B3F40(CPUState* cpu, u32 table, u32 skip) {
    tls_cr0_s32(cpu, (s32)skip, 0);   /* cmpwi r4, 0 ; bnelr */
    if (skip != 0u)
        return table;

    ppc_fp_available_inline(cpu, 0x800B3F48);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    const u32 f0 = mem_read32(cpu, TLS_LBL_80880F4C); /* lfs f0, lbl_80880F4C */

    u32 p = table; /* addi r3, r3, 0x4 per outer iteration */
    for (u32 i = 0; i < 5u; i++) {
        const u32 half = 0x20u >> i;          /* sraw r5, r9(0x20), r4 */
        const s32 n = (s32)(half * half);     /* mullw r5, r5, r5 */
        u32 written = 0u;                     /* li r6, 0 */

        tls_crn_s32(cpu, 1, n, 0);            /* cmpwi cr1, r5, 0 ; ble -> next array */
        if (n > 0) {
            tls_cr0_s32(cpu, n, 8);            /* cmpwi r5, 8 ; ble -> scalar tail */
            if (n > 8) {
                const u32 blocks = ((u32)n - 1u) >> 3u; /* addi r0,r7,7 ; srwi r0,r0,3 = ctr */
                for (u32 b = 0; b < blocks; b++) {
                    for (u32 k = 0; k < 8u; k++) {
                        const u32 base = mem_read32(cpu, p + 0x14u); /* reloaded per store */
    ppc_fp_available_inline(cpu, 0x800B3FB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
                        mem_write32(cpu, base + (written + k) * 4u, f0);
                    }
                    written += 8u;
                }
            }
            for (;;) {
                tls_cr0_s32(cpu, (s32)written, (s32)(u32)n);   /* cmpw r6, r5 */
                if (!(written < (u32)n))
                    break;
                const u32 base = mem_read32(cpu, p + 0x14u);
    ppc_fp_available_inline(cpu, 0x800B4034);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
                mem_write32(cpu, base + written * 4u, f0);
                written++;
            }
        }
        p += 4u;
        tls_cr0_s32(cpu, (s32)(i + 1u), 5);   /* cmpwi r4, 5, AFTER `addi r4,r4,1` */
    }
    return p; /* r3 after five `addi r3, r3, 0x4` */
}
