/* Port of fn_80094E2C (0x80094E2C, 232 B, game_target.c) - store one word into every element of a
 * pointer array's +0x34 field.   ASM: src/game_target.c:2452
 *
 * ARGUMENTS: r3 = self, r4 = the word to store. Both are read before written and r3 is never
 * written, so the row is `u32,u32` with a void result.
 *
 *     n = *(u32*)(self + 0x104);                lwz r6, 0x104(r3)
 *     if (n == 0) return;                       cmpwi r6,0 ; beqlr
 *     if (n > 8) {                              cmplwi r6,0x8 ; ble
 *         for (chunks = ((n-8)+7)>>3; chunks; chunks--) {
 *             for (k = 0; k < 8; k++) {         the unrolled body, 0x20 bytes of array per pass
 *                 base = *(u32*)(self + 0x108);
 *                 e = *(u32*)(base + r5 + k*4);
 *                 *(u32*)(e + 0x34) = r4;
 *             }
 *             r5 += 0x20; r7 += 8;              r7 counts the elements already done
 *         }
 *     }
 *     if (r7 >= n) return;                      cmplw r7,r6 ; bgelr
 *     for (rem = n - r7; rem; rem--) {          the scalar tail, one element per pass
 *         base = *(u32*)(self + 0x108);
 *         e = *(u32*)(base + r7*4 ... +4 each pass);
 *         *(u32*)(e + 0x34) = r4;
 *     }
 *
 * The array is at *(u32*)(self + 0x108) with its count at self + 0x104, and each element is a pointer
 * to an object whose +0x34 word receives the argument.
 *
 * THE BASE POINTER IS RE-READ FROM self+0x108 FOR EVERY ELEMENT, not hoisted, and the port keeps that
 * (as it keeps `add r8, r0, r5` recomputing base+offset each time). It is the only pointer load inside
 * the loops, so hoisting it would change how many guest loads the function performs - invisible to a
 * byte comparison, but it is the original's access pattern and the journal counts stores, not loads,
 * so there is no reason to deviate.
 *
 * THE TRIP COUNTS ARE THE ASSEMBLY'S, not "n elements in two loops": the unrolled loop runs
 * ((n-8)+7)>>3 times and can only be entered when n > 8 AND n-8 > 0, then the tail runs n-r7 passes
 * guarded by an UNSIGNED `cmplw r7, n`. For n = 8..16 the unrolled loop handles the first 8 and the
 * tail handles the rest; for n <= 8 the unrolled loop is skipped entirely.
 *
 * Class check: no calls, no float, no MMIO; every store goes through an element pointer (MEM1).
 * Return: void - r3 is only the base object.
 */
// PORT-ROW: 0x80094E2C  tls_native_fn_80094E2C  void  u32,u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"

void tls_native_fn_80094E2C(CPUState* cpu, u32 self, u32 value) {
    const u32 n = mem_read32(cpu, self + 0x104u);   /* lwz r6, 0x104(r3) */
    u32 r7 = 0u;                                    /* li r7, 0x0 - elements already done */

    tls_cr0_s32(cpu, (s32)n, 0);                   /* cmpwi r6, 0x0 ; beqlr */
    if (n == 0u)
        return;

    tls_cr0_u32(cpu, n, 8u);                       /* cmplwi r6, 0x8 ; ble */
    if (n > 8u) {
        const u32 r8 = n - 8u;                      /* subi r8, r6, 0x8 */
        const u32 chunks = (r8 + 7u) >> 3u;         /* addi r0,r8,7 ; srwi r0,r0,3 */
        tls_cr0_u32(cpu, r8, 0u);                   /* cmplwi r8, 0x0 ; ble */
        if (r8 > 0u) {
            u32 ctr = chunks;                       /* mtctr r0 */
            u32 r5 = 0u;                            /* li r5, 0x0 */
            do {
                r7 += 8u;                           /* addi r7, r7, 0x8 */
                for (u32 k = 0u; k < 8u; k++) {
                    const u32 base = mem_read32(cpu, self + 0x108u);   /* lwz r0, 0x108(r3) */
                    const u32 e = mem_read32(cpu, base + r5 + k * 4u); /* add ; lwz r8, 0xN(r8) */
                    mem_write32(cpu, e + 0x34u, value);                /* stw r4, 0x34(r8) */
                }
                r5 += 0x20u;                        /* addi r5, r5, 0x20 */
            } while (--ctr != 0u);                  /* bdnz */
        }
    }

    /* lbl_...2020: the scalar tail. */
    const u32 rem = n - r7;                         /* subf r0, r7, r6 */
    u32 off = r7 * 4u;                              /* slwi r8, r7, 2 */
    tls_cr0_u32(cpu, r7, n);                       /* cmplw r7, r6 ; bgelr */
    if (r7 >= n)
        return;
    u32 ctr2 = rem;                                 /* mtctr r0 */
    do {
        const u32 base = mem_read32(cpu, self + 0x108u);     /* lwz r5, 0x108(r3) */
        const u32 e = mem_read32(cpu, base + off);           /* lwzx r5, r5, r8 */
        off += 4u;                                           /* addi r8, r8, 0x4 */
        mem_write32(cpu, e + 0x34u, value);                  /* stw r4, 0x34(r5) */
    } while (--ctr2 != 0u);                                  /* bdnz */
}
