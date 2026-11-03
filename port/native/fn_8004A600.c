/* Port of fn_8004A600 (0x8004A600, 96 B, game_sound.c) - the ordered-list cursor walk: it advances a
 * node pointer down a two-link linked list while the key at *(u32*)(r4) sorts below each node's
 * +0xC field, writing the last node to *r5 and two flag bytes to *r6 / *r7 on the way, then returns
 * the last node it stepped over. 27 instructions, one loop, no calls.
 *
 * WHAT IT DOES, read off the assembly (src/game_sound.c:5303):
 *
 *   *(u32*)r5 = 0;  *(u8*)r6 = 1;  *(u8*)r7 = 1;      li r9,0 / stw / li r8,1 / stb / stb
 *   prev = r3 + 4;                                    addi r10, r3, 0x4
 *   node = *(u32*)(r3 + 4);                           lwz r11, 0x4(r3)
 *   while (node != 0) {                               cmpwi r11, 0 ; bne
 *       key  = *(u32*)(r4);                           lwz r3, 0x0(r4)   (key re-read every pass)
 *       prev = node;                                  mr r10, r11
 *       if (key < *(u32*)(node + 0xC)) {              lwz r0,0xc(r11) ; cmplw ; bge
 *           node = *(u32*)(node + 0x0);               the "next" link
 *           *(u8*)r6 = 1;
 *       } else {
 *           *(u32*)r5 = node;                         stw r11, 0(r5)   BEFORE the +4 load, so an
 *           node = *(u32*)(node + 0x4);               aliased *r5 changes what is followed - the port
 *           *(u8*)r6 = 0;                             keeps that order
 *           *(u8*)r7 = 0;
 *       }
 *   }
 *   return prev;                                      mr r3, r10
 *
 * The two links are at +0x0 and +0x4 (16-bit-ish "less than / not less than" successor pair, as the
 * comparison at +0xC suggests an ordered map); the return value is the node BEFORE the one that
 * failed the comparison, and it is `self + 4` when the list is empty at entry. All five pointers are
 * guest addresses, so every access goes through mem_read32 / mem_write32 / mem_write8.
 *
 * ARGS: r3 list head holder, r4 key address, r5 out-node, r6 flag A, r7 flag B - all read before
 * written (r3 is overwritten inside the loop, but only after `addi r10, r3, 0x4` and
 * `lwz r11, 0x4(r3)`). RET: u32 - r10, the last node stepped over.
 */
// PORT-ROW: 0x8004A600  tls_native_fn_8004A600  u32  u32,u32,u32,u32,u32
#include "cpu/cpu.h"

u32 tls_native_fn_8004A600(CPUState* cpu, u32 self, u32 key_ea, u32 out_node, u32 out_flag_a,
                           u32 out_flag_b) {
    mem_write32(cpu, out_node, 0u);
    u32 prev = self + 0x4u;
    u32 node = mem_read32(cpu, self + 0x4u);
    mem_write8(cpu, out_flag_a, 1u);
    mem_write8(cpu, out_flag_b, 1u);

    while (node != 0u) {
        const u32 key = mem_read32(cpu, key_ea); /* re-read every pass, as the asm does */
        prev = node;
        if (key < mem_read32(cpu, node + 0xCu)) {
            node = mem_read32(cpu, node); /* +0x0 link */
            mem_write8(cpu, out_flag_a, 1u);
        } else {
            mem_write32(cpu, out_node, node); /* before the +0x4 load: alias-order matters */
            node = mem_read32(cpu, node + 0x4u);
            mem_write8(cpu, out_flag_a, 0u);
            mem_write8(cpu, out_flag_b, 0u);
        }
    }
    return prev;
}
