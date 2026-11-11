/* Port of fn_80237B20 (0x80237B20, 108 B, game_res_msg.c) - insert a node into a doubly linked list:
 * first element if the list is empty, prepend if the flag is 0, append otherwise. Returns the node.
 *   ASM: src/game_res_msg.c:1489
 *
 * LAYOUT. The list object (r3) holds the head pointer at +0x0. A node (r4) has `prev` at +0x0 and
 * `next` at +0x4, and is expected to be zeroed by the caller for the append/prepend cases (the original
 * writes prev/next itself, so a stale node is overwritten, not read).
 *
 *     head = list->head;                       lwz r6, 0x0(r3)
 *     if (head == 0) {                         cmpwi r6, 0; bne
 *         node->prev = 0; node->next = 0;      li r0,0; stw 0(r4); stw 0x4(r4)
 *         list->head = node;                   stw r4, 0x0(r3)
 *     } else if (flag == 0) {                  cmpwi r5, 0; bne
 *         list->head = node;                   stw r4, 0x0(r3)
 *         node->prev = 0;                      stw r0(=0), 0x0(r4)
 *         node->next = head;                   stw r6, 0x4(r4)
 *         head->prev = node;                   stw r4, 0x0(r6)
 *     } else {
 *         for (;;) {                           lbl_12FC / lbl_12F8
 *             next = tail->next;               lwz r0, 0x4(r6)
 *             if (next == 0) break;            cmpwi r0, 0; bne -> lbl_12F8
 *             tail = next;                     mr r6, r0
 *         }
 *         node->next = 0;                      stw r0(=0), 0x4(r4)
 *         node->prev = tail;                   stw r6, 0x0(r4)
 *         tail->next = node;                   stw r4, 0x4(r6)
 *     }
 *     return node;                             mr r3, r4
 *
 * The three stores of the append path are in the assembly's order (node->next, node->prev,
 * tail->next) and are kept in that order even though they cannot alias here.
 *
 * r3 and r4 are both read before being written (r3 as the list object, r4 as the node address), r5 only
 * by the flag test, so the row takes three arguments; the result is r3 = the node pointer handed in.
 * One dead instruction is dropped: the `b lbl_12FC` at 0x80237B3C is unreachable (a `b lbl_1318`
 * precedes it).
 *
 * No call, no MMIO, no FP.
 */
// PORT-ROW: 0x80237B20  tls_native_fn_80237B20  u32  u32,u32,u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"

u32 tls_native_fn_80237B20(CPUState* cpu, u32 list, u32 node, u32 flag) {
    const u32 head = mem_read32(cpu, list + 0x00u);      /* lwz r6, 0x0(r3) */

    tls_cr0_s32(cpu, (s32)head, 0);                    /* cmpwi r6, 0x0; bne */
    if (head == 0u) {
        mem_write32(cpu, node + 0x00u, 0u);              /* li r0,0; stw r0,0x0(r4) */
        mem_write32(cpu, node + 0x04u, 0u);              /* stw r0, 0x4(r4) */
        mem_write32(cpu, list + 0x00u, node);            /* stw r4, 0x0(r3) */
    } else if ((tls_cr0_s32(cpu, (s32)flag, 0), flag == 0u)) {   /* cmpwi r5, 0x0; bne */
        mem_write32(cpu, list + 0x00u, node);            /* stw r4, 0x0(r3) */
        mem_write32(cpu, node + 0x00u, 0u);              /* li r0,0; stw r0,0x0(r4) */
        mem_write32(cpu, node + 0x04u, head);            /* stw r6, 0x4(r4) */
        mem_write32(cpu, head + 0x00u, node);            /* stw r4, 0x0(r6) */
    } else {
        u32 tail = head;
        for (;;) {                                       /* lbl_12FC */
            const u32 next = mem_read32(cpu, tail + 0x04u);   /* lwz r0, 0x4(r6) */
            tls_cr0_s32(cpu, (s32)next, 0);             /* cmpwi r0, 0x0; bne */
            if (next == 0u)
                break;
            tail = next;                                 /* lbl_12F8: mr r6, r0 */
        }
        mem_write32(cpu, node + 0x04u, 0u);              /* stw r0(=0), 0x4(r4) */
        mem_write32(cpu, node + 0x00u, tail);            /* stw r6, 0x0(r4) */
        mem_write32(cpu, tail + 0x04u, node);            /* stw r4, 0x4(r6) */
    }

    return node;                                         /* mr r3, r4 */
}
