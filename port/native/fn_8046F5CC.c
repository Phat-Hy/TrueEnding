/* Port of fn_8046F5CC (0x8046F5CC, 616 B, game_boss_cocoon_laser_aim.c) - sorted insert into an
 * array of pointers that lives inside the caller's own object.
 *   ASM: src/game_boss_cocoon_laser_aim.c:841
 *
 * LAYOUT: self+0x48 is the element count, the elements are u32 guest pointers at
 * self+0x4C+4*i, and the sort key of an element is the word at element+0x48. The function inserts the
 * caller's pointer (`elem`, the r4 argument) at the position that keeps the array ordered by that key.
 *
 *     n = self->count;
 *     if (n == 0) {                            the empty-array fast path, index 0
 *         p = self + n*4 + 0x4C;
 *         if (p != 0) *(u32*)p = elem;         addic. r5,r0,0x4c / beq - never taken in practice
 *         self->count = self->count + 1;
 *         return;
 *     }
 *     key = elem->field48;                     lwz r8, 0x48(r4) - the NEW element's key
 *     lo = 0; hi = n-1;
 *     while (lo < hi) {                        cmpw/blt - SIGNED
 *         mid = (lo+hi)/2;                     see the mid note below
 *         if (key <= self[mid]->field48) lo = mid+1;    cmplw/ble - UNSIGNED
 *         if (key >  self[mid]->field48) continue;      cmplw/bgt - UNSIGNED
 *         hi = mid-1;
 *     }
 *     if (key < self[lo]->field48)  insert_at = lo;                the lower-bound result
 *     else                          insert_at = lo+1;              one slot above it
 *     ... move the tail up by one slot and store elem there; count++
 *
 * All three key comparisons are `cmplw`, UNSIGNED, while the loop bound is `cmpw`, SIGNED - a
 * distinction the port keeps (`<` on u32 for the keys, `<` on s32 for lo/hi).
 *
 * THE MID IS NOT (lo+hi)>>1. The assembly is
 *     add r5,r7,r9 ; srwi r0,r5,31 ; add r6,r0,r5 ; extlwi r0,r6,30,1 ; srawi r6,r6,1
 * i.e. add the sum's OWN sign bit back before the arithmetic shift (CodeWarrior's signed /2, correct
 * for a negative sum) and then reuse the corrected value for the ELEMENT ADDRESS via
 * `extlwi r6,30,1` = (x<<1) & ~3 = 4*mid. The port computes mid the same way instead of `(lo+hi)/2`,
 * which differs for a negative sum; lo+hi cannot be negative here, but the address expression also
 * depends on the corrected value, so it is reproduced rather than simplified.
 *
 * THE TWO INSERT PATHS COMPUTE THE SAME INDEX DIFFERENTLY, which matters if the port "cleans it up":
 *   * lower-bound path:  `srawi r0, r7, 2 ; addze r6, r0` recovers the index from the BYTE OFFSET
 *     lo*4 that the previous `slwi r7,r7,2` built - a signed /4 (round toward zero), reproduced by
 *     tls_div_pow2_signed().
 *   * upper path (0x8005B8C): the index is recovered from an ADDRESS -
 *     `(r6 + 0x50) - (self + 0x4C)` then signed /4, where r6 is `self + lo*4`. The +0x50 against the
 *     array base 0x4C is exactly the "+1 slot".
 * Both then run the identical tail.
 *
 * THE TAIL IS A DESCENDING MOVE, 8 ELEMENTS PER ITERATION, and its per-element order is load-then-
 * store with the destination one slot above the source. The port keeps that pairwise order (each
 * `lwz 0xNN(r5)` immediately before its `stw 0xNN+4(r5)`), because the destination of pair k is the
 * source of pair k-1. Note the 8-way unrolled count is `(n + 7 - (insert_at + 8)) >> 3` and the
 * remainder loop then runs from the DECREMENTED n down to insert_at - reproduced literally.
 * The `blt cr1, lbl_...0B48` after `cmplwi r0,0x8` is dead (it tests cr1 from the earlier
 * `cmplw cr1, r8, r6`, which is already known false when the unrolled loop is entered) and is not
 * modelled.
 *
 * Class check: no calls, no float, no MMIO; every store is inside the caller's object (MEM1).
 * Arguments: r3 (self) and r4 (elem), both read before written; r5..r9 are locals. Return: void -
 * r3 is only ever a base address.
 */
// PORT-ROW: 0x8046F5CC  tls_native_fn_8046F5CC  void  u32,u32
#include "cpu/cpu.h"

/* srawi rD,rS,n ; addze: SIGNED division by 2^n rounding toward zero (CA from srawi is 1 exactly
 * when the value is negative and a 1-bit was shifted out). */
static s32 tls_div_pow2_signed(s32 x, unsigned n) {
    const u32 ca = ((u32)x & 0x80000000u) != 0u && (((u32)x & ((1u << n) - 1u)) != 0u) ? 1u : 0u;
    return (s32)((u32)(x >> n) + ca);
}

/* The common tail: move elements [insert_at, n) up one slot, store elem at insert_at, n++.
 * `n` is the count as read before the move; the entry value of self+0x48 is not re-read here. */
static void tls_insert_at(CPUState* cpu, u32 self, u32 elem, s32 insert_at, u32 n) {
    if (n > (u32)insert_at) {                      /* cmplw cr1, r8, r6 ; ble -> skip the move (UNSIGNED) */
        const u32 diff = n - (u32)insert_at;       /* subf r0, r6, r8 */
        const u32 stop = (u32)insert_at + 8u;      /* addi r7, r6, 0x8 */
        u32 r8 = n;

        if (diff > 8u) {                           /* cmplwi r0, 0x8 ; ble -> remainder only */
            const u32 chunks = ((n + 7u) - stop) >> 3;   /* addi/slwi/subf/srwi */
            u32 r5 = self + n * 4u;                      /* slwi r5, r8, 2 ; add r5,r3,r5 */
            if (n > stop) {                              /* cmplw r8, r7 ; ble -> remainder */
                u32 ctr = chunks;                        /* mtctr r0 */
                do {
                    /* eight slots, highest first, each load immediately before its store */
                    mem_write32(cpu, r5 + 0x4Cu, mem_read32(cpu, r5 + 0x48u));
                    mem_write32(cpu, r5 + 0x48u, mem_read32(cpu, r5 + 0x44u));
                    mem_write32(cpu, r5 + 0x44u, mem_read32(cpu, r5 + 0x40u));
                    mem_write32(cpu, r5 + 0x40u, mem_read32(cpu, r5 + 0x3Cu));
                    mem_write32(cpu, r5 + 0x3Cu, mem_read32(cpu, r5 + 0x38u));
                    mem_write32(cpu, r5 + 0x38u, mem_read32(cpu, r5 + 0x34u));
                    mem_write32(cpu, r5 + 0x34u, mem_read32(cpu, r5 + 0x30u));
                    mem_write32(cpu, r5 + 0x30u, mem_read32(cpu, r5 + 0x2Cu));
                    r8 -= 8u;                            /* subi r8, r8, 0x8 */
                    r5 -= 0x20u;                         /* subi r5, r5, 0x20 */
                } while (--ctr != 0u);
            }
        }

        /* the single-slot remainder, from the decremented count down to insert_at */
        if (r8 > (u32)insert_at) {                       /* cmplw r8, r6 ; ble - UNSIGNED */
            u32 r5 = self + r8 * 4u;                     /* slwi r5, r8, 2 ; add r5,r3,r5 */
            u32 ctr = r8 - (u32)insert_at;               /* subf r0, r6, r8 */
            do {
                mem_write32(cpu, r5 + 0x4Cu, mem_read32(cpu, r5 + 0x48u));
                r5 -= 4u;                                /* subi r5, r5, 0x4 */
            } while (--ctr != 0u);
        }
    }

    /* lbl_...0B70 / lbl_...0C54: store the new element and bump the count. */
    {
        const u32 r5 = self + (u32)insert_at * 4u;   /* slwi r0, r6, 2 ; add r5, r3, r0 */
        mem_write32(cpu, r5 + 0x4Cu, elem);          /* stw r4, 0x4c(r5) */
        const u32 c = mem_read32(cpu, self + 0x48u); /* lwz r4, 0x48(r3) */
        mem_write32(cpu, self + 0x48u, c + 1u);      /* stw r0, 0x48(r3) */
    }
}

void tls_native_fn_8046F5CC(CPUState* cpu, u32 self, u32 elem) {
    const u32 n = mem_read32(cpu, self + 0x48u);     /* lwz r5, 0x48(r3) */

    if (n == 0u) {
        /* Empty array: the slot is index 0. `addic. r5, r0, 0x4c` also sets CA, unused. */
        const u32 r0 = self + n * 4u;                /* lwz/slwi/add */
        const u32 p = r0 + 0x4Cu;                    /* addic. r5, r0, 0x4c */
        if (p != 0u)                                 /* beq lbl_...0A2C */
            mem_write32(cpu, p, elem);               /* stw r4, 0x0(r5) */
        const u32 c = mem_read32(cpu, self + 0x48u);  /* lwz r4, 0x48(r3) */
        mem_write32(cpu, self + 0x48u, c + 1u);
        return;
    }

    const u32 key = mem_read32(cpu, elem + 0x48u);   /* lwz r8, 0x48(r4) - the NEW key */
    s32 lo = 0;                                      /* li r7, 0x0 */
    s32 hi = (s32)n - 1;                             /* subi r9, r5, 0x1 */

    while (lo < hi) {                                /* lbl_...0A94: cmpw r7,r9 ; blt */
        const u32 sum = (u32)lo + (u32)hi;
        const u32 r6v = sum + (sum >> 31);           /* srwi r0, r5, 31 ; add r6, r0, r5 */
        const u32 off = (r6v << 1) & 0xFFFFFFFCu;    /* extlwi r0, r6, 30, 1 = 4 * mid */
        const s32 mid = (s32)r6v >> 1;               /* srawi r6, r6, 1 */

        const u32 e1 = mem_read32(cpu, self + off + 0x4Cu);        /* lwz r5, 0x4c(r5) */
        if (key <= mem_read32(cpu, e1 + 0x48u))      /* cmplw r8, r0 ; ble */
            lo = mid + 1;                            /* addi r7, r6, 0x1 */

        const u32 e2 = mem_read32(cpu, self + (u32)mid * 4u + 0x4Cu);  /* slwi/add/lwz - reloaded */
        if (key > mem_read32(cpu, e2 + 0x48u))       /* cmplw r8, r0 ; bgt lbl_...0A94 */
            continue;                                /* re-test lo < hi */
        hi = mid - 1;                                /* subi r9, r6, 0x1 */
    }

    /* lbl_...0B00: does the new key sort before the element at lo? */
    {
        const u32 r7off = (u32)lo * 4u;                          /* slwi r7, r7, 2 */
        const u32 r6addr = self + r7off;                         /* add r6, r3, r7 */
        const u32 e = mem_read32(cpu, r6addr + 0x4Cu);           /* lwz r5, 0x4c(r6) */
        const u32 ncount = mem_read32(cpu, self + 0x48u);        /* lwz r8, 0x48(r3) */

        if (key < mem_read32(cpu, e + 0x48u)) {                  /* cmplw r8, r0 ; bge -> upper */
            /* insert at lo: recover the index from the byte offset (signed /4, round to zero) */
            const s32 ins = tls_div_pow2_signed((s32)r7off, 2);  /* srawi r0,r7,2 ; addze r6,r0 */
            tls_insert_at(cpu, self, elem, ins, ncount);
        } else {
            /* lbl_...0B8C: insert at lo+1, recovered from an ADDRESS */
            const u32 base = self + 0x4Cu;                       /* addi r5, r3, 0x4c */
            const u32 top = r6addr + 0x50u;                      /* addi r0, r6, 0x50 */
            const s32 ins = tls_div_pow2_signed((s32)(top - base), 2);  /* subf ; srawi ; addze */
            tls_insert_at(cpu, self, elem, ins, ncount);
        }
    }
}

