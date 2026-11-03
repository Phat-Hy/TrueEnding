/* Port of fn_800A1934 (0x800A1934, 132 B, game_meter.c) - the 64-bit-key ordered-list cursor walk:
 * the same two-link descent as fn_8004A600, but the sort key at node+0x10 is a 64-bit value and the
 * comparison is done with the subfc/subfe/subfe/neg idiom rather than a single cmp. 32
 * instructions, one loop, no calls.
 *
 * WHAT IT DOES, read off the assembly (src/game_meter.c:37):
 *
 *   *(u32*)r5 = 0;  *(u8*)r6 = 1;  *(u8*)r7 = 1;    li/stw/stb/stb
 *   prev = r3 + 4;  node = *(u32*)(r3 + 4);         addi r12, r3, 0x4 ; lwz r31, 0x4(r3)
 *   while (node != 0) {                             cmpwi r31, 0 ; bne
 *       prev = node;                                mr r12, r31
 *       lhs = *(u64*)(node + 0x10);                 lwz r3, 0x10(r31) : lwz r0, 0x14(r31)
 *       rhs = *(u64*)(r4);                          lwz r8, 0x0(r4)   : lwz r9, 0x4(r4)
 *       if (rhs < lhs) {                            subfc/subfe/subfe/neg./beq - see below
 *           node = *(u32*)(node + 0x0);
 *           *(u8*)r6 = 1;
 *       } else {
 *           *(u32*)r5 = node;                       the store is followed by the +0x4 load, so an
 *           node = *(u32*)(node + 0x4);             aliased *r5 changes what is walked
 *           *(u8*)r6 = 0;  *(u8*)r7 = 0;
 *       }
 *   }
 *   return prev;                                    mr r3, r12
 *
 * THE 64-BIT COMPARISON, decoded: with a = node field (hi r3, lo r0) and b = key (hi r8, lo r9),
 * `subfc r0,r0,r9 / subfe r0,r3,r8 / subfe r0,r9,r9` leaves r0 = 0 when b >= a (unsigned 64) and
 * -1 otherwise, and `neg. r0,r0 ; beq` then takes the branch for b >= a. So the port's
 * `if (rhs < lhs)` is the +0x0 path and the else is the store path - the exact inverse pairing of
 * fn_8004A600, which is why this one is written out rather than copied from it.
 *
 * ARGS: r3 list head holder, r4 key address (u64 big-endian), r5 out-node, r6 flag A, r7 flag B -
 * all read before written. RET: u32 - the last node stepped over (r12), or `self + 4` if the list
 * was empty at entry.
 */
// PORT-ROW: 0x800A1934  tls_native_fn_800A1934  u32  u32,u32,u32,u32,u32
#include "cpu/cpu.h"

u32 tls_native_fn_800A1934(CPUState* cpu, u32 self, u32 key_ea, u32 out_node, u32 out_flag_a,
                           u32 out_flag_b) {
    mem_write32(cpu, out_node, 0u);
    u32 prev = self + 0x4u;
    u32 node = mem_read32(cpu, self + 0x4u);
    mem_write8(cpu, out_flag_a, 1u);
    mem_write8(cpu, out_flag_b, 1u);

    while (node != 0u) {
        const u32 lhs_hi = mem_read32(cpu, node + 0x10u);
        const u32 lhs_lo = mem_read32(cpu, node + 0x14u);
        const u32 rhs_hi = mem_read32(cpu, key_ea);
        const u32 rhs_lo = mem_read32(cpu, key_ea + 0x4u);
        const u64 lhs = ((u64)lhs_hi << 32) | (u64)lhs_lo; /* node field at +0x10 (u64) */
        const u64 rhs = ((u64)rhs_hi << 32) | (u64)rhs_lo; /* key at *(r4) (u64) */
        prev = node;
        if (rhs < lhs) {           /* the subfc/subfe/subfe/neg. sequence, unsigned 64-bit */
            node = mem_read32(cpu, node); /* +0x0 link */
            mem_write8(cpu, out_flag_a, 1u);
        } else {
            mem_write32(cpu, out_node, node); /* before the +0x4 load: alias order matters */
            node = mem_read32(cpu, node + 0x4u);
            mem_write8(cpu, out_flag_a, 0u);
            mem_write8(cpu, out_flag_b, 0u);
        }
    }
    return prev;
}
