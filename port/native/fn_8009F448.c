/* Port of hud_copyBoneMatrices (0x8009F448, 100 B, game_hud.c) - a strided 0x30-byte snapshot copy
 * from a global matrix array into a bone array.
 *   ASM: src/game_hud.c:1380
 *
 * WHAT IT DOES, read off the assembly:
 *
 *     dstbase = *(u32*)(r4 + 0x3C)        lwz r8, 0x3c(r4)
 *     count   = *(u32*)(r4 + 0x38)        lwz r0, 0x38(r4)      (re-read every test)
 *     for (i = 0, off = 0; (u32)i < count; i++, off += 0x30) {
 *         src = *(u32*)0x8087EF40 + off   lwz r0, lbl_8087EF40; add r5, r0, r3
 *         dst = dstbase + off;            add r6, r8, r3
 *         6 x psq_l from src+0x00..0x28  (the twelve f32 words = one 4x3 matrix)
 *         6 x psq_st to   dst+0x00..0x28
 *     }
 *     blr                                 (r3 is left as 0x30 * count)
 *
 * The global at 0x8087EF40 (.sbss, 4-byte object) holds the *pointer* to the source matrix array, and
 * the assembly reloads it on every iteration rather than hoisting it, so this body does the same. All
 * six paired-single loads of one matrix happen before its six stores, which is what makes the copy a
 * snapshot even when r4's destination overlaps the source array - that order is preserved: the twelve
 * words are read into locals first, then written.
 *
 * THE PAIRED-SINGLE ROUND TRIP IS NOT A RAW COPY: psq_l/psq_st with GQR0 type float convert through
 * the PSQ register, and the store flushes a denormal result to +0 (cpu.c: psq_store_value). Each word
 * therefore goes through that documented rule as a bit test, exactly as fn_8008CD1C.c does. A NaN
 * payload would not survive the double round trip either; nothing in a bone matrix is a NaN, and the
 * memory comparison would report the differing bytes rather than accept silently.
 *
 * The loop is entered at the *test* label and r3 is incremented by 0x30 per pass, so the value left
 * in r3 - the declared return - is 0x30 x (number of matrices copied), not a status code.
 *
 * ARGUMENTS. The body's only INPUT register is r4 (r3 is `li r3, 0x0` at entry, before any read), but
 * the vehicle's cases pass gpr[3+i], so a one-argument body would receive r3. The row therefore
 * declares two arguments and ignores the first, which is exactly the value r3 held on entry; extra
 * declared arguments are harmless, a missing one is not.
 */
// PORT-ROW: 0x8009F448  tls_native_fn_8009F448  u32  u32,u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"

/* Gekko paired-single store, type float: a denormal result is written as +0 (cpu.c:
 * psq_store_value). Bit-level so the body needs no FP conversion and cannot itself raise. */
static u32 tls_psq_st_f32(u32 word) {
    if ((word & 0x7F800000u) == 0u && (word & 0x007FFFFFu) != 0u)
        return 0u;
    return word;
}

u32 tls_native_fn_8009F448(CPUState* cpu, u32 r3_in, u32 bones) {
    (void)r3_in;                                          /* r3 is written before it is read    */
    const u32 dstbase = mem_read32(cpu, bones + 0x3Cu);   /* lwz r8, 0x3c(r4) */
    const u32 count   = mem_read32(cpu, bones + 0x38u);   /* lwz r0, 0x38(r4) */
    u32 i   = 0u;                                         /* li r7, 0x0        */
    u32 off = 0u;                                         /* li r3, 0x0        */

    for (;;) {                                            /* cmplw r7, r0; blt  */
        tls_cr0_u32(cpu, i, count);
        if (!(i < count))
            break;
        const u32 src = mem_read32(cpu, 0x8087EF40u) + off;  /* lwz r0, lbl_8087EF40 */
        const u32 dst = dstbase + off;                       /* add r6, r8, r3       */
        u32 m[12];

        i   += 1u;
        off += 0x30u;

        /* The six psq_l, in the assembly's order, before any store. They cover 0x00..0x2F. */
    ppc_fp_available_inline(cpu, 0x8009F46C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        m[0]  = mem_read32(cpu, src + 0x00u);   /* psq_l f1, 0x0(r5)  */
        m[1]  = mem_read32(cpu, src + 0x04u);
    ppc_fp_available_inline(cpu, 0x8009F470);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        m[2]  = mem_read32(cpu, src + 0x08u);   /* psq_l f2, 0x8(r5)  */
        m[3]  = mem_read32(cpu, src + 0x0Cu);
    ppc_fp_available_inline(cpu, 0x8009F474);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        m[4]  = mem_read32(cpu, src + 0x10u);   /* psq_l f3, 0x10(r5) */
        m[5]  = mem_read32(cpu, src + 0x14u);
    ppc_fp_available_inline(cpu, 0x8009F478);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        m[6]  = mem_read32(cpu, src + 0x18u);   /* psq_l f4, 0x18(r5) */
        m[7]  = mem_read32(cpu, src + 0x1Cu);
    ppc_fp_available_inline(cpu, 0x8009F47C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        m[8]  = mem_read32(cpu, src + 0x20u);   /* psq_l f5, 0x20(r5) */
        m[9]  = mem_read32(cpu, src + 0x24u);
    ppc_fp_available_inline(cpu, 0x8009F480);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        m[10] = mem_read32(cpu, src + 0x28u);   /* psq_l f6, 0x28(r5) */
        m[11] = mem_read32(cpu, src + 0x2Cu);

        /* Then the six psq_st, each word through the paired-single store rule. */
    ppc_fp_available_inline(cpu, 0x8009F484);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        for (u32 w = 0u; w < 12u; w++)
            mem_write32(cpu, dst + w * 4u, tls_psq_st_f32(m[w]));
    }

    return off;                                           /* r3 = 0x30 x count */
}
