/* Port of model_updateBoneTransforms (0x800BDB58, 112 B, game_model.c) - push a {value, f32, list}
 * record onto the front of a per-index list, out of a bump-allocated ring.
 *   ASM: src/game_model.c:228
 *
 * MIXED ARGUMENTS: r3, r4, r5 are integer (self, the value word, the index) and f1 is a FLOAT - the
 * `stfs f1, 0x4(r5)` stores it and nothing in the body ever writes f1, so it arrives in fpr1. The row
 * declares `u32,u32,u32,f32`, which the generator maps to gpr[3], gpr[4], gpr[5], fpr[1] (integer
 * and float argument positions are independent in the PowerPC ABI).
 *
 * WHAT IT DOES:
 *
 *     idx4 = index * 4;                             slwi r7, r5, 2
 *     if (*(u32*)(self + idx4) == 0) return;         lwzx r0, r3, r7; cmpwi; beqlr   (per-index gate)
 *     cur   = *(u32*)(self + 0xF8);                  lwz r6, 0xf8(r3)   ring cursor
 *     limit = *(u32*)(self + 0xF4);                  lwz r0, 0xf4(r3)   ring end
 *     next  = cur + 0x10;                            addi r5, r6, 0x10  a 16-byte record
 *     if ((s32)next <= (s32)limit) {                 cmpw r5, r0 ; ble  SIGNED, and it compares the
 *         base = *(u32*)(self + 0xF0);                                    NEXT cursor, not the current
 *         *(u32*)(self + 0xF8) = next;               stw r5, 0xf8(r3)
 *         elem = base + cur;                         add r5, r0, r6
 *     } else elem = 0;                               li r5, 0x0   (out of ring space -> do nothing)
 *     if (elem == 0) return;                         cmpwi; beqlr
 *     *(u32*)(elem + 0x00) = value;                  stw r4, 0x0(r5)
 *     slot = self + idx4;                            add r4, r3, r7
 *     *(f32*)(elem + 0x04) = f1;                     stfs f1, 0x4(r5)
 *     *(u32*)(elem + 0x08) = 0;                      stw r0, 0x8(r5)   r0 = 0
 *     *(u32*)(elem + 0x08) = *(u32*)(slot + 0x50);   stw r0, 0x8(r5)   list head -> next
 *     *(u32*)(slot + 0x50) = elem;                   stw r5, 0x50(r4)  push front
 *     ++*(u32*)(slot + 0xA0);                        lwz/addi/stw      per-index counter
 *
 * so the object carries a per-index table at +0x50 (list heads, 4 bytes apart) and +0xA0 (counters,
 * 4 bytes apart), gates each index on the word at self+idx*4, and bump-allocates 16-byte records from
 * the ring at [self+0xF0, self+0xF4) with the cursor at self+0xF8.
 *
 * THE +0x08 STORE HAPPENS TWICE and the port keeps both: the record's next pointer is first zeroed
 * and then overwritten with the old list head. It is one address, so the guest only sees the final
 * value, but a journal-based oracle counts two stores and a reviewer should expect that.
 *
 * `stfs` IS A BIT COPY HERE. The reference build's store is
 * `dolrecomp_f32_to_bits(cpu->fpr[s])` (emitter.c:209 -> the manual f64->f32 conversion at
 * emitter.c:558), which TRUNCATES rather than rounds - but f1 is already an f32-representable value,
 * whose low 29 mantissa bits are zero, so truncation and rounding agree and the port can store the
 * argument's own bits. It does not go through the paired-single denormal flush: stfs is not psq_st.
 *
 * RETURN. The `src/` declaration is `asm void` and the body leaves r3 as `self` on both early exits,
 * then happens to clobber r3 with the OLD counter on the store path. The row is `void`, i.e. accepted
 * on its stores; do not turn it into a u32 row without deciding which of those two r3 meanings the
 * oracle should see.
 *
 * Class check: no calls, no MMIO; every store is inside the ring or the caller's object (MEM1).
 */
// PORT-ROW: 0x800BDB58  tls_native_fn_800BDB58  void  u32,u32,u32,f32
#include "cpu/cpu.h"

/* fpr <-> f32 bits, by value - the conversion the reference's stfs performs (see the header). */
static u32 tls_f32_to_bits(f32 v) {
    union { f32 f; u32 u; } x;
    x.f = v;
    return x.u;
}

void tls_native_fn_800BDB58(CPUState* cpu, u32 self, u32 value, u32 index, f32 arg1) {
    const u32 idx4 = index * 4u;                       /* slwi r7, r5, 2 */
    if (mem_read32(cpu, self + idx4) == 0u)            /* lwzx r0, r3, r7 ; cmpwi r0,0 ; beqlr */
        return;

    const u32 cur = mem_read32(cpu, self + 0xF8u);     /* lwz r6, 0xf8(r3) */
    const u32 limit = mem_read32(cpu, self + 0xF4u);   /* lwz r0, 0xf4(r3) */
    const u32 next = cur + 0x10u;                      /* addi r5, r6, 0x10 */

    u32 elem;
    if ((s32)next <= (s32)limit) {                     /* cmpw r5, r0 ; ble - SIGNED */
        const u32 base = mem_read32(cpu, self + 0xF0u); /* lwz r0, 0xf0(r3) */
        mem_write32(cpu, self + 0xF8u, next);           /* stw r5, 0xf8(r3) */
        elem = base + cur;                              /* add r5, r0, r6 */
    } else {
        elem = 0u;                                      /* li r5, 0x0 */
    }

    if (elem == 0u)                                     /* cmpwi r5, 0x0 ; beqlr */
        return;

    const u32 slot = self + idx4;                       /* add r4, r3, r7 - r4 becomes an address */
    mem_write32(cpu, elem + 0x00u, value);              /* stw r4, 0x0(r5) */
    mem_write32(cpu, elem + 0x04u, tls_f32_to_bits(arg1));  /* stfs f1, 0x4(r5) */
    mem_write32(cpu, elem + 0x08u, 0u);                 /* stw r0(0), 0x8(r5) */
    const u32 head = mem_read32(cpu, slot + 0x50u);     /* lwz r0, 0x50(r4) */
    mem_write32(cpu, elem + 0x08u, head);               /* stw r0, 0x8(r5) */
    mem_write32(cpu, slot + 0x50u, elem);               /* stw r5, 0x50(r4) */
    const u32 count = mem_read32(cpu, slot + 0xA0u);    /* lwz r3, 0xa0(r4) */
    mem_write32(cpu, slot + 0xA0u, count + 1u);         /* addi r0, r3, 1 ; stw r0, 0xa0(r4) */
}
