/* Port of fn_80091C10 (0x80091C10, 236 B, game_compass.c) - per-slot refresh of the compass marker
 * matrices: for each of `count` slots it either copies a 0x30-byte matrix from the other object's
 * array, or (slot id == -1, when the second flag is set) writes the "hidden" 4x3 matrix.
 *   ASM: src/game_compass.c:824
 *
 * WHAT IT DOES, read off the assembly:
 *
 *     mgr   = *(u32*)(r3 + 0x16C)         the manager node
 *     ids   = r5,  tbl = *(u32*)(mgr+0x48), count = *(u32*)(mgr+0x44)
 *     for (i = 0; i < count; i++) {                     cmpw r11, r0; blt (signed)
 *         id    = ids[i];                               lwzx r0, r5, r7   (r7 = 4*i)
 *         entry = tbl[i];                               lwzx r12, r8, r7
 *         if (id == -1) {
 *             if (r6 == 0) continue;                    cmpwi r6, 0; beq
 *             dst = *(u32*)(r3+0x3C) + entry->idx(0x18) * 0x30;
 *             dst[0x2C,0x24,0x20,0x1C,0x18,0x10,0x0C,0x08,0x04] = f7;   (9 stores)
 *             dst[0x28,0x14,0x00]                               = f0;   (3 stores)
 *         } else {
 *             src = (id < 0) ? 0 : *(u32*)(r4+0x3C) + id*0x30;
 *             dst = *(u32*)(r3+0x3C) + entry->idx(0x18) * 0x30;
 *             6 x psq_l from src+0x00..0x28, then 6 x psq_st to dst+0x00..0x28
 *         }
 *     }
 *     blr                                    (r3 is never written -> void)
 *
 * The 0x18 field of an entry is therefore an index into the destination array (stride 0x30), and the
 * same field on the *source* entry (the id) indexes the other object's array. f7 and f0 are the two
 * constants at lbl_80880BF8/lbl_80880C00 (.sdata2) - read from guest RAM rather than baked in, because
 * they are the identity/hidden matrix entries and a wrong constant would be a silent visual bug.
 *
 * The nine-then-three stfs order is reproduced as written; stfs does NOT flush denormals (emitter.c:
 * emit_fstore), and since f7/f0 are loaded with lfs the stored words are the loaded words unchanged.
 * The six psq_l of a matrix all precede its six psq_st (snapshot order, kept), and each psq_st lane goes
 * through the paired-single denormal-to-+0 rule (cpu.c: psq_store_value).
 *
 * A negative `id` other than -1 would index before the source array (the asm computes
 * `src = 0` for any id < 0 and then dereferences it) - reproduced as an address computation, exactly
 * like the original; the runner's memory access faults the same way the recompiled code would.
 */
// PORT-ROW: 0x80091C10  tls_native_fn_80091C10  void  u32,u32,u32,u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"

/* Gekko paired-single store, type float: a denormal result is written as +0 (cpu.c:
 * psq_store_value). Bit-level so the body needs no FP conversion and cannot itself raise. */
static u32 tls_psq_st_f32(u32 word) {
    if ((word & 0x7F800000u) == 0u && (word & 0x007FFFFFu) != 0u)
        return 0u;
    return word;
}

void tls_native_fn_80091C10(CPUState* cpu, u32 self, u32 other, u32 ids, u32 fill) {
    const u32 mgr   = mem_read32(cpu, self + 0x16Cu);              /* lwz r10, 0x16c(r3)   */
    const u32 tbl   = mem_read32(cpu, mgr + 0x48u);                /* lwz r8, 0x48(r10)    */
    const s32 count = (s32)mem_read32(cpu, mgr + 0x44u);           /* lwz r0, 0x44(r10)    */
    ppc_fp_available_inline(cpu, 0x80091C18);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    const u32 f7    = mem_read32(cpu, 0x80880BF8u);                /* lfs f7, lbl_80880BF8 */
    ppc_fp_available_inline(cpu, 0x80091C20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    const u32 f0    = mem_read32(cpu, 0x80880C00u);                /* lfs f0, lbl_80880C00 */

    for (s32 i = 0; ; i++) {                                       /* cmpw r11, r0; blt    */
        tls_cr0_s32(cpu, i, count);
        if (!(i < count))
            break;
        const u32 off = (u32)i * 4u;                               /* addi r7, r7, 0x4     */
        const u32 id  = mem_read32(cpu, ids + off);                /* lwzx r0, r5, r7      */
        const u32 ent = mem_read32(cpu, tbl + off);                /* lwzx r12, r8, r7     */

        tls_cr0_s32(cpu, (s32)id, -1);                               /* cmpwi r0, -0x1       */
        if (id == 0xFFFFFFFFu) {
            tls_cr0_s32(cpu, (s32)fill, 0);                            /* cmpwi r6, 0; beq     */
            if (fill == 0u)
                continue;

            const u32 dst = mem_read32(cpu, self + 0x3Cu)          /* lwz r8, 0x3c(r3)     */
                          + mem_read32(cpu, ent + 0x18u) * 0x30u;  /* lwz r0,0x18(r12)*0x30 */
    ppc_fp_available_inline(cpu, 0x80091C54);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
            mem_write32(cpu, dst + 0x2Cu, f7);
    ppc_fp_available_inline(cpu, 0x80091C58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
            mem_write32(cpu, dst + 0x24u, f7);
    ppc_fp_available_inline(cpu, 0x80091C5C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
            mem_write32(cpu, dst + 0x20u, f7);
    ppc_fp_available_inline(cpu, 0x80091C60);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
            mem_write32(cpu, dst + 0x1Cu, f7);
    ppc_fp_available_inline(cpu, 0x80091C64);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
            mem_write32(cpu, dst + 0x18u, f7);
    ppc_fp_available_inline(cpu, 0x80091C68);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
            mem_write32(cpu, dst + 0x10u, f7);
    ppc_fp_available_inline(cpu, 0x80091C6C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
            mem_write32(cpu, dst + 0x0Cu, f7);
    ppc_fp_available_inline(cpu, 0x80091C70);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
            mem_write32(cpu, dst + 0x08u, f7);
    ppc_fp_available_inline(cpu, 0x80091C74);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
            mem_write32(cpu, dst + 0x04u, f7);
    ppc_fp_available_inline(cpu, 0x80091C78);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
            mem_write32(cpu, dst + 0x28u, f0);
    ppc_fp_available_inline(cpu, 0x80091C7C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
            mem_write32(cpu, dst + 0x14u, f0);
    ppc_fp_available_inline(cpu, 0x80091C80);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
            mem_write32(cpu, dst + 0x00u, f0);
            continue;                                              /* b lbl_C10            */
        }

        /* lbl_BB4: a negative id other than -1 yields src = 0, as the assembly computes. */
        const u32 src = ((tls_cr0_s32(cpu, (s32)id, 0), (s32)id < 0))   /* cmpwi r0, 0; bge */
                      ? 0u
                      : mem_read32(cpu, other + 0x3Cu) + id * 0x30u;

        const u32 dst = mem_read32(cpu, self + 0x3Cu)          /* lwz r8, 0x3c(r3)     */
                      + mem_read32(cpu, ent + 0x18u) * 0x30u;  /* mulli r0, r0, 0x30   */
        u32 m[12];

        /* All six psq_l before any store (the assembly's snapshot order). */
    ppc_fp_available_inline(cpu, 0x80091CB0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        m[0]  = mem_read32(cpu, src + 0x00u);   /* psq_l f1, 0x0(r9)   */
        m[1]  = mem_read32(cpu, src + 0x04u);
    ppc_fp_available_inline(cpu, 0x80091CB4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        m[2]  = mem_read32(cpu, src + 0x08u);   /* psq_l f2, 0x8(r9)   */
        m[3]  = mem_read32(cpu, src + 0x0Cu);
    ppc_fp_available_inline(cpu, 0x80091CB8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        m[4]  = mem_read32(cpu, src + 0x10u);   /* psq_l f3, 0x10(r9)  */
        m[5]  = mem_read32(cpu, src + 0x14u);
    ppc_fp_available_inline(cpu, 0x80091CBC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        m[6]  = mem_read32(cpu, src + 0x18u);   /* psq_l f4, 0x18(r9)  */
        m[7]  = mem_read32(cpu, src + 0x1Cu);
    ppc_fp_available_inline(cpu, 0x80091CC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        m[8]  = mem_read32(cpu, src + 0x20u);   /* psq_l f5, 0x20(r9)  */
        m[9]  = mem_read32(cpu, src + 0x24u);
    ppc_fp_available_inline(cpu, 0x80091CC8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        m[10] = mem_read32(cpu, src + 0x28u);   /* psq_l f6, 0x28(r9)  */
        m[11] = mem_read32(cpu, src + 0x2Cu);

    ppc_fp_available_inline(cpu, 0x80091CCC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        for (u32 w = 0u; w < 12u; w++)          /* six psq_st, denormal -> +0 */
            mem_write32(cpu, dst + w * 4u, tls_psq_st_f32(m[w]));
    }
}
