/* Port of atn_SmallAllocator_allocate (0x80083614, 332 B, game_town.c) - the small-block allocator:
 * pick a size class, find a free bit in that class's bitmap word, mark it, and hand back the block
 * address. 96 instructions, three nested loops, and one `addze` - the most involved body in this
 * pilot's partition, and still a leaf.
 *
 * WHAT IT DOES, read off the assembly (src/game_town.c:278):
 *
 *   base = *(u32*)(self + 8)                          lwz r9, 0x8(r3)
 *   row  = base; while (*(u32*)row < size) row += 8   the 8-byte class rows { stride; words; }
 *   k    = (s32)(row - base) / 8                      srawi 3 + addze  (divide, truncate to zero)
 *   n    = *(u32*)(self + 0xC) - 1                    subi r8, r4, 0x1
 *   word = *(u32*)(self + k*16 + 0x10)                the bitmap word this class covers
 *   end  = *(u32*)(self + n*16 + 0x10)                last class's word ...
 *        + *(u32*)(base + n*8 + 4) * 4                ... plus its word count * 4
 *   while (word != end) {
 *       w = *(u32*)word;
 *       if (w != 0xFFFFFFFF) {                        addis r4, r8, 0x1 / cmplwi 0xFFFF == -1
 *           bit = 0; while (w & (1 << bit)) bit++;     mtctr 32, slw/and/cmplw
 *           *(u32*)word = w | (1 << bit);              THE BITMAP STORE (offset 0 inside a block)
 *           idx = (s32)(word - *(u32*)(self+0x10)) / 4 srawi 2 + addze
 *           while (idx >= *(u32*)(arr + idx*8 + 4))    walk the class rows subtracting their
 *               idx -= *(u32*)(arr + idx*8 + 4), ...   word counts until one contains `idx`;
 *           d = self + count*16                        the 16-byte class descriptor
 *           *(u32*)(d + 0x18) += 1                     live-block counter
 *           *(u32*)(d + 0x1C) = max_signed(*(u32*)(d+0x1C), counter + 1)   cmpw/ble, signed
 *           return *(u32*)(d+0x14) + bit * *(u32*)(arr + count*8)
 *                                + (idx within class) * (*(u32*)(arr+count*8) << 5);
 *       }
 *       word += 4;
 *   }
 *   return 0;                                         li r3, 0
 *
 * So: class 0 has its descriptor at self+0x00 and its first bitmap word at self+0x10; the class
 * table at *(self+8) is 8-byte rows {stride, word count}; the descriptor stride is 16 and the
 * descriptor fields used here are +0x14 (block base), +0x18 (live count), +0x1C (high water).
 * Those offsets are INFERRED from the arithmetic, not from any header - the reviewer should check
 * them against the allocator's other user (fn_80083760, the immediately following `asm` block in the
 * same file, is the same body with different label suffixes and agrees with every one of them).
 *
 * THE TWO `addze`s ARE NOT XER STATE TO MODEL. Both are the PowerPC idiom for a signed divide by a
 * power of two rounded toward zero (srawi floors, addze adds one when the dividend was negative and
 * any bit was shifted out). C's `/` truncates toward zero on its own, so `(s32)x / 8` and `(s32)x / 4`
 * reproduce them exactly without touching carry - the one thing a bit-faithful port must NOT do is
 * write `x >> 3`, which floors.
 *
 * MEMORY. Guest RAM is a big-endian image; every access goes through mem_read32/mem_write32, never a
 * cast. The store order is the assembly's: the bitmap word is stored first, then the descriptor's
 * live count, then its high-water mark (the journal replays the original in this same order).
 */
// PORT-ROW: 0x80083614  tls_native_fn_80083614  u32  u32,u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"

u32 tls_native_fn_80083614(CPUState* cpu, u32 self, u32 size) {
    /* Class-table scan: 8-byte rows, first word ascending, so this is "first class that fits". */
    const u32 base = mem_read32(cpu, self + 0x8u);
    u32 row = base;
    for (;;) {
        const u32 cls = mem_read32(cpu, row);
        tls_cr0_u32(cpu, cls, size);            /* cmplw r0, r4 */
        if (!(cls < size))
            break;
        row += 8u;
    }

    /* The class index is a signed division by 8, truncated toward zero (srawi + addze). */
    const u32 class_index = (u32)((s32)(row - base) / 8);
    const u32 last = mem_read32(cpu, self + 0xCu) - 1u;

    /* The class's first bitmap word, and the one-past-the-end of the bitmap span the classes cover:
     * the last class's word pointer plus its word count * 4. */
    u32 word_ea = mem_read32(cpu, self + class_index * 16u + 0x10u);
    const u32 end_ea = mem_read32(cpu, self + last * 16u + 0x10u) +
                       mem_read32(cpu, base + last * 8u + 4u) * 4u;

    for (;;) {
        tls_cr0_u32(cpu, word_ea, end_ea);      /* cmplw r7, r6 */
        if (word_ea == end_ea)
            break;
        const u32 w = mem_read32(cpu, word_ea);
        /* 0xFFFFFFFF is not "full" by the bit scan - it is tested before it (addis 0x1/cmplwi). */
        tls_cr0_u32(cpu, w + 0x10000u, 0xFFFFu);   /* addis r4,r8,1 ; cmplwi r4,0xFFFF */
        if (w != 0xFFFFFFFFu) {
            /* First CLEAR bit: the scan skips a set bit (r10 == (r10 & w)) and takes the rest. */
            u32 bit = 0u;
            u32 mask = 1u;
            for (;;) {
                tls_cr0_u32(cpu, mask, mask & w);   /* cmplw r10, r4 */
                if (!((w & mask) != 0u))
                    break;
                bit++;
                mask <<= 1u;
            }

            /* Mark it free-bit -> used. The word is re-read from memory in the original; the value
             * is the same one just tested, so the read is folded away here. */
            const u32 marked = w | mask;
            mem_write32(cpu, word_ea, marked);

            /* The word's index inside the whole bitmap: signed division by 4, truncated. */
            const u32 word0 = mem_read32(cpu, self + 0x10u);
            const u32 table = mem_read32(cpu, self + 0x8u);
            u32 remain = (u32)((s32)(word_ea - word0) / 4);

            /* Walk the class rows, subtracting each class's word count, until `remain` falls
             * inside one: that class (its index in `idx`) owns the bit. */
            u32 idx = 0u;
            u32 cur = table;
            for (;;) {
                const u32 words = mem_read32(cpu, cur + 4u);
                tls_cr0_u32(cpu, remain, words);   /* cmplw r8, r0 */
                if (remain < words)
                    break;
                remain -= words;
                cur += 8u;
                idx++;
            }

            const u32 desc = self + idx * 16u;
            const u32 stride = mem_read32(cpu, table + idx * 8u);
            const u32 live = mem_read32(cpu, desc + 0x18u);
            const u32 blocks = mem_read32(cpu, desc + 0x14u);
            const u32 slot = bit * stride;
            const u32 next_live = live + 1u;

            mem_write32(cpu, desc + 0x18u, next_live);

            const u32 hi = mem_read32(cpu, desc + 0x1Cu);
            tls_cr0_s32(cpu, (s32)hi, (s32)next_live);   /* cmpw r9, r0 */
            const u32 new_hi = ((s32)hi > (s32)next_live) ? hi : next_live;
            const u32 block = blocks + slot;                 /* add r3, r6, r5 */
            const u32 offset = remain * (stride << 5u);      /* mullw r4, r8, (r4 << 5) */

            mem_write32(cpu, desc + 0x1Cu, new_hi);
            return block + offset;                           /* add r3, r4, r3 */
        }
        word_ea += 4u;
    }
    return 0u;
}
