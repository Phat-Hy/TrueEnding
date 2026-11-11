/* Port of fn_80071088 (0x80071088, 408 B, game_script.c) - the big struct equality comparator:
 * returns 1 when two guest structures compare equal field by field, 0 on the first difference. 102
 * instructions, two straight-line loops, no calls and no stores - the largest body in this
 * partition and the cheapest per instruction.
 *
 * WHAT IT DOES, read off the assembly (src/game_script.c:2481):
 *
 *   loop A, 9 times (mtctr 9, stride 0x30):        addi r6/r7, 0x30
 *       *(u32*)(a + 0x00) == *(u32*)(b + 0x00)     cmpw -> bne "return 0"
 *       *(u32*)(a + 0x04) == *(u32*)(b + 0x04)
 *       *(u32*)(a + 0x08) == *(u32*)(b + 0x08)
 *       *(u8 *)(a + 0x0C) == *(u8 *)(b + 0x0C)     lbz + cmplw
 *   loop B, 9 times (mtctr 9, stride 0x18):        addi r3/r4, 0x18
 *       *(u32*)(a + 0x1B0 .. 0x1C4)                six words, 0x18 bytes, all compared
 *   return 1;
 *
 * so the first region is nine 0x30-byte chunks of which only the first 13 bytes carry compared
 * fields (+0xD..+0x2F is padding, deliberately skipped), and it ends exactly at 0x1B0 where the
 * second region begins: nine 0x18-byte chunks compared in full, 0x1B0..0x287.
 *
 * SIGNEDNESS IS IRRELEVANT TO THE ANSWER: the words use `cmpw` and the byte uses `cmplw`, but the
 * branches only ever test EQ, which both forms compute identically, so the port compares with == and
 * records that here instead of inventing a sign distinction the function never uses. r8 and r6 are
 * counters the original increments by 2 and never reads (`addi r8, r8, 0x2`) - dead, not ported.
 *
 * ARGS: r3 structure A, r4 structure B (read once into r7/r6 at entry, then only cursors). Both are
 * read before written. RET: u32 - 1 equal, 0 different. Each side's word is loaded before the other's
 * in the original, and the helpers keep that order.
 */
// PORT-ROW: 0x80071088  tls_native_fn_80071088  u32  u32,u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"

/* Load A's word, then B's, then compare - the original's order (lwz r5 ; lwz r0 ; cmpw). */
static int tls_eq_u32(CPUState* cpu, u32 ea_a, u32 ea_b) {
    const u32 va = mem_read32(cpu, ea_a);
    const u32 vb = mem_read32(cpu, ea_b);
    tls_cr0_s32(cpu, (s32)va, (s32)vb);   /* cmpw r5, r0 (every pass) */
    return va == vb;
}

static int tls_eq_u8(CPUState* cpu, u32 ea_a, u32 ea_b) {
    const u8 va = mem_read8(cpu, ea_a);
    const u8 vb = mem_read8(cpu, ea_b);
    tls_cr0_u32(cpu, (u32)va, (u32)vb);   /* cmplw r5, r0 (lbz pair) */
    return va == vb;
}

u32 tls_native_fn_80071088(CPUState* cpu, u32 struct_a, u32 struct_b) {
    /* Loop A: 9 x 0x30 - three words and a byte, padding skipped. */
    for (u32 k = 0; k < 9u; k++) {
        const u32 pa = struct_a + k * 0x30u;
        const u32 pb = struct_b + k * 0x30u;
        if (!tls_eq_u32(cpu, pa, pb))
            return 0u;
        if (!tls_eq_u32(cpu, pa + 0x4u, pb + 0x4u))
            return 0u;
        if (!tls_eq_u32(cpu, pa + 0x8u, pb + 0x8u))
            return 0u;
        if (!tls_eq_u8(cpu, pa + 0xCu, pb + 0xCu)) /* lbz ; cmplw */
            return 0u;
    }

    /* Loop B: 9 x 0x18 starting at 0x1B0 - six words per chunk, all of it. */
    for (u32 k = 0; k < 9u; k++) {
        const u32 pa = struct_a + k * 0x18u;
        const u32 pb = struct_b + k * 0x18u;
        for (u32 w = 0; w < 6u; w++) {
            if (!tls_eq_u32(cpu, pa + 0x1B0u + w * 4u, pb + 0x1B0u + w * 4u))
                return 0u;
        }
    }
    return 1u; /* li r3, 0x1 */
}
