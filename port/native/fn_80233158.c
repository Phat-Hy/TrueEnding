/* Port of fn_80233158 (0x80233158, 88 B, game_res_effect.c) - the effect-parameter setter: walk a
 * linked list, find every node whose id matches, and copy four floats into it. 25 instructions, one
 * loop, no calls.
 *
 * WHAT IT DOES, read off the assembly (src/game_res_effect.c:254):
 *
 *   for (node = *(u32*)(self + 0xC); node != 0; node = *(u32*)(node + 0x4)) {
 *       if (*(u32*)(node + 0x24) != r4) continue;      cmplw (UNSIGNED)
 *       if (*(u32*)(node + 0x28) != r5 && r5 != -2) continue;  cmpw (SIGNED) ; cmpwi r5, -2
 *       *(f32*)(node + 0xAC) = *(f32*)(r6 + 0x0);      lfs/stfs x4, read-then-store pairs
 *       *(f32*)(node + 0xB0) = *(f32*)(r6 + 0x4);
 *       *(f32*)(node + 0xB4) = *(f32*)(r6 + 0x8);
 *       *(f32*)(node + 0xB8) = *(f32*)(r6 + 0xC);
 *   }
 *
 * EVERY MATCHING NODE IS UPDATED (there is no break), r5 == -2 means "any sub-id", the id compare at
 * +0x24 is unsigned while the sub-id compare at +0x28 is signed, and the link is at +0x4.
 *
 * THE FLOATS ARE A WORD COPY, not an FP operation: each value is `lfs` (f32 -> double, exact) then
 * `stfs` (double -> f32, exact for a value that came from an f32), so the four stores reproduce the
 * source bytes bit for bit - including denormals, which stfs does NOT flush (that rule is psq_st
 * only). The read/store pairs are kept interleaved, as in the asm, so a source that aliases the node
 * behaves like the original.
 *
 * ARGS: r3 list holder, r4 id, r5 sub-id (-2 = any), r6 float source. All four are read before
 * written. RET: u32 - the loop can only exit with r3 == 0, so the original always leaves 0 in r3;
 * returning it gives the gate one more thing to compare for free.
 */
// PORT-ROW: 0x80233158  tls_native_fn_80233158  u32  u32,u32,u32,u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"

u32 tls_native_fn_80233158(CPUState* cpu, u32 self, u32 id, u32 sub_id, u32 src) {
    u32 node = mem_read32(cpu, self + 0xCu);
    for (;;) {          /* cmpwi r3, 0 ; bne (test at the bottom, same thing) */
        tls_cr0_s32(cpu, (s32)node, 0);
        if (node == 0u)
            break;
        const u32 kk = mem_read32(cpu, node + 0x24u);
        tls_cr0_u32(cpu, kk, id);          /* cmplw r0, r4 */
        if (kk == id
            ) {
            const u32 ss = mem_read32(cpu, node + 0x28u);
            tls_cr0_s32(cpu, (s32)ss, (s32)sub_id);   /* cmpw r0, r5 */
            int hit = ((s32)ss == (s32)sub_id);
            if (!hit) {
                tls_cr0_s32(cpu, (s32)sub_id, -2);    /* cmpwi r5, -0x2 */
                hit = ((s32)sub_id == -2);
            }
            if (hit) {
    ppc_fp_available_inline(cpu, 0x80233180);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
            mem_write32(cpu, node + 0xACu, mem_read32(cpu, src + 0x0u));
    ppc_fp_available_inline(cpu, 0x80233188);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
            mem_write32(cpu, node + 0xB0u, mem_read32(cpu, src + 0x4u));
    ppc_fp_available_inline(cpu, 0x80233190);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
            mem_write32(cpu, node + 0xB4u, mem_read32(cpu, src + 0x8u));
    ppc_fp_available_inline(cpu, 0x80233198);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
            mem_write32(cpu, node + 0xB8u, mem_read32(cpu, src + 0xCu));
            }
        }
        node = mem_read32(cpu, node + 0x4u);
    }
    return 0u;
}
