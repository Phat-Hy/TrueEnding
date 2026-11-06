/* Port of fn_800C0A50 (0x800C0A50, 60 B, game_motion.c) - a 15-instruction function that is a small
 * lesson in MERGE handling: the "already stamped" path jumps INTO the middle of the continuation
 * piece, so PIECE 0 runs the epilogue itself on that path.
 *
 *   PIECE 0  0x800C0A50  stwu / mflr+stw; r3 = *(u32*)(r3);
 *                        if (r3 == 0) goto 0x800C0A78        bc 12,2  <-- a MERGE into piece 1
 *                        bl 0x800B5994                        (r3 = the loaded word)
 *   PIECE 1  0x800C0A6C  r3 = (cntlzw(r3) >> 5)              "did the callee return 0?"
 *                        b 0x800C0A7C
 *                        0x800C0A78: r3 = 1                   the merge target
 *                        0x800C0A7C: lwz lr / addi r1 / blr
 *
 * The merge path ends in the SAME epilogue, so returning that pc instead of running it would cost one
 * chassis dispatch the original never spent: the body inlines `r3 = 1` and the epilogue. The other
 * path hands 0x800B5994 over with lr = 0x800C0A6C (the row's 6th column), and piece 1's own row sees
 * the callee's r3.
 *
 * `cntlzw(r3) >> 5` is the MSL idiom for `(r3 == 0)`: 32 leading zeros for 0 gives 1, anything else
 * gives 0. It is written as the reference's `rlwinm r3,r0,27,5,31`, whose mask makes it a REAL shift
 * (not a rotate) - see AP-CS §3 for the one that was not.
 */
// PORT-ROW: 0x800C0A50  tls_native_fn_800C0A50  pc  u32  0x800B5994  0x800C0A6C
// PORT-ROW: 0x800C0A6C  tls_native_fn_800C0A6C  pc  none
#include "cpu/cpu.h"

static u32 tls_cntlzw(u32 v) {
    u32 n = 0;
    while (n < 32u && (v & (0x80000000u >> n)) == 0u)
        n++;
    return n;
}

/* 5c.46 AP-DT: THE CR0 OF `cmpwi r3,0`, which the body folded into `== 0u`. The register comparison
 * reported this row 257 413 times with `first=cr`; CR0 is guest-visible (the very next block can branch
 * on it). Reproduced as the chunk inlines every compare - `emitter.c emit_compare_s32`: LT/GT/EQ bits
 * plus SO from XER bit 0. One compare, and both exits keep its value. */
static u32 tls_cmp_bits_s32(s32 a, s32 b) {
    u32 bits = 0u;
    if (a < b) bits |= 0x8u;
    if (a > b) bits |= 0x4u;
    if (a == b) bits |= 0x2u;
    return bits;
}
static void tls_cr0_set(CPUState* cpu, u32 bits) {
    cpu->cr = (cpu->cr & ~0xF0000000u) | ((bits | (((u32)cpu->xer >> 31) & 1u)) << 28);
}

u32 tls_native_fn_800C0A50(CPUState* cpu, u32 arg) {
    const u32 entry_sp = cpu->gpr[1];
    const u32 frame = entry_sp - 16u;
    mem_write32(cpu, frame, entry_sp);                  /* stwu r1,-16(r1) */
    cpu->gpr[1] = frame;
    mem_write32(cpu, frame + 20u, cpu->lr);             /* mflr r0; stw r0,20(r1) */

    const u32 v = mem_read32(cpu, arg);                 /* lwz r3,0(r3) */
    tls_cr0_set(cpu, tls_cmp_bits_s32((s32)v, 0));      /* cmpwi r3,0 (AP-DT) */
    if (v == 0u) {                                      /* bc 12,2 -> merge */
        cpu->gpr[3] = 1u;                               /* li r3,1 */
        cpu->lr = mem_read32(cpu, frame + 20u);         /* lwz r0,20(r1); mtlr r0 */
        cpu->gpr[1] = frame + 16u;                      /* addi r1,r1,16 */
        return cpu->lr;                                 /* blr */
    }

    cpu->gpr[3] = v;                                    /* r3 is already the loaded word */
    cpu->lr = 0x800C0A6Cu;
    return 0x800B5994u;                                 /* bl 0x800B5994 */
}

u32 tls_native_fn_800C0A6C(CPUState* cpu) {
    const u32 frame = cpu->gpr[1];
    cpu->gpr[3] = tls_cntlzw(cpu->gpr[3]) >> 5;         /* cntlzw r0,r3 ; rlwinm r3,r0,27,5,31 */
    cpu->lr = mem_read32(cpu, frame + 20u);             /* lwz r0,20(r1); mtlr r0 */
    cpu->gpr[1] = frame + 16u;                          /* addi r1,r1,16 */
    return cpu->lr;                                     /* blr */
}
