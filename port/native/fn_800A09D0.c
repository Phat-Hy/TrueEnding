/* Port of fn_800A09D0 (0x800A09D0, 152 B, game_gauge.c) - THE FIRST FUNCTION MIGRATED WITH AN
 * IN-BLOCK CALL: its one callee is in the SAME 16 KB chunk, so the ORIGINAL ran it inside this
 * function's own block and the chassis never dispatched it.
 *
 *   lwz  r4, 0x16C(r4)                     ; a table in the owner object
 *   r29 = *(u32*)(r4 + 0x44)               ; count
 *   r30 = *(u32*)(r4 + 0x4C)               ; 8-byte { index; key } rows
 *   for (i = 0; i < count; i++, arr += 8) {
 *       node_ok = *(u32*)(node + 8) != 0   ; lwz r0, 0x8(r25); cmpwi 0
 *       idx     = *(u32*)(arr + 0)         ; lwz r26, 0(r30)  (index, NOT the counter)
 *       if (!node_ok) {
 *           *(u16*)(out + 2*idx) = 0xFFFF  ; sthx r31 (r31 = -1)
 *           continue;
 *       }
 *       r3 = node; r4 = *(u32*)(arr + 4); r5 = last    ; mr r3,r25 / lwz r4,0x4(r30) / mr r5,r28
 *       r3 = fn_800A05AC(r3, r4, r5)       ; bl 0x800A05AC  <- IN THE SAME CHUNK (an in-block call)
 *       *(u16*)(out + 2*idx) = (u16)r3     ; sthx r3,r24,r0  (stored BEFORE the -1 test)
 *       if ((s32)r3 != -1) last = r3;      ; cmpwi r3,-1 / beq / mr r28,r3
 *   }
 *   return r3                              ; whatever r3 holds: the last call's result, or the
 *                                          ; entry r3 when no call ran - reproduced exactly
 *
 * WHERE THE CALL GOES, AND WHY IT IS NOT A PIECE (5c.46 AP-CR). `tools/port_split_bl.py --plan`
 * reads the code the recompiler emitted for this function:
 *
 *     0x800A0A20  ctx->lr = 0x800A0A24u; goto label_800A05AC;      an IN-CHUNK call
 *
 * - a goto, not a dispatch: the callee (fn_800A05AC, itself an accepted native row) ran INSIDE this
 * function's block, so cutting here into two rows would ADD two chassis dispatches the original
 * never spent. Instead the body makes the call IN-BLOCK with tls_native_guest_call(), which runs the
 * generated chunk at 0x800A05AC with r1 already on this function's frame - the same code, in the
 * same block, and the callee's `blr` comes back here. The oracle's guard for the whole row already
 * counts everything that block did, so the charge is unchanged; the store journal is armed across
 * the body, so the callee's stores are compared like the body's own.
 *
 * THE FRAME IS GUEST MEMORY, NOT HOST LOCALS. stwu / mflr / stmw are reproduced literally for the
 * same reason the split's pieces reproduce it: the callee is dispatched with r1 pointing at this
 * function's frame and builds its own frame below it, and the epilogue must restore r24..r31 and lr
 * from that frame exactly as `lmw` / `lwz r0, 0x34(r1)` / `mtlr r0` do. The stores all land in dead
 * memory (this function's frame, below entry_sp, and the caller's linkage area at entry_sp + 4),
 * which the probe excludes and still rolls back.
 *
 * WHAT THE ASM DOES THAT A C TRANSLATION MUST NOT "SIMPLIFY": the index comes from the ROW
 * (lwz r26, 0(r30)), not from the loop counter, and the store uses r31 = 0xFFFFFFFF truncated to 16
 * bits. The counter (r27) and the row pointer (r30) advance independently of it. `cmpw r27, r29`
 * and `cmpwi r3, -1` are SIGNED compares.
 */
// PORT-ROW: 0x800A09D0  tls_native_fn_800A09D0  s32  u32,u32,u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"
/* tls_native_guest_call (recomp/tls_native_decls.h, generated from this manifest). */
#include "tls_native_decls.h"

s32 tls_native_fn_800A09D0(CPUState* cpu, u32 out, u32 owner, u32 node) {
    /* stwu r1, -0x30(r1): store the old r1 at the new frame, then move r1. */
    const u32 entry_sp = cpu->gpr[1];
    const u32 frame = entry_sp - 0x30u;
    mem_write32(cpu, frame, entry_sp);
    cpu->gpr[1] = frame;

    /* mflr r0; stw r0, 0x34(r1) -> entry_sp + 4: the caller's linkage area. */
    mem_write32(cpu, frame + 0x34u, cpu->lr);

    /* stmw r24, 0x10(r1): r24..r31 (8 words, 0x10..0x2C). */
    for (u32 k = 0; k < 8u; k++)
        mem_write32(cpu, frame + 0x10u + k * 4u, cpu->gpr[24u + k]);

    /* The table the loop walks. */
    const u32 table = mem_read32(cpu, owner + 0x16Cu);
    const s32 count = (s32)mem_read32(cpu, table + 0x44u);
    const u32 rows = mem_read32(cpu, table + 0x4Cu);

    /* r28 = the last index found, r31 = -1 (the "no node" sentinel), r3 at entry = `out`. */
    u32 last = 0u;
    s32 result = (s32)out;

    for (s32 i = 0; ; i++) {
        tls_cr0_s32(cpu, i, count);              /* cmpw r27, r29 */
        if (!(i < count))
            break;
        const u32 row = rows + (u32)i * 8u;
        /* The reference's read order: node->field_8 first, then the row. */
        const u32 node_ok = mem_read32(cpu, node + 0x8u);
        const u32 index = mem_read32(cpu, row);

        tls_cr0_s32(cpu, (s32)node_ok, 0);       /* cmpwi r0, 0 */
        if (node_ok == 0u) {
            mem_write16(cpu, out + (index << 1), (u16)0xFFFFu);
            continue;
        }

        /* bl 0x800A05AC - IN THIS BLOCK: r3 = node, r4 = the row's key, r5 = the last index. */
        cpu->gpr[3] = node;
        cpu->gpr[4] = mem_read32(cpu, row + 4u);
        cpu->gpr[5] = last;
        tls_native_guest_call(cpu, 0x800A05ACu);
        const u32 found = cpu->gpr[3];

        mem_write16(cpu, out + (index << 1), (u16)found);
        tls_cr0_s32(cpu, (s32)found, -1);        /* cmpwi r3, -1 */
        if ((s32)found != -1)
            last = found;
        result = (s32)found;
    }

    /* Epilogue: lmw r24, 0x10(r1); lwz r0, 0x34(r1); mtlr r0; addi r1, r1, 0x30; blr. */
    for (u32 k = 0; k < 8u; k++)
        cpu->gpr[24u + k] = mem_read32(cpu, frame + 0x10u + k * 4u);
    cpu->lr = mem_read32(cpu, frame + 0x34u);
    cpu->gpr[1] = entry_sp;

    return result;
}
