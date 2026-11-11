/* Port of fn_800B3978 (0x800B3978, 284 B, game_draw_2d.c) - a 2x2 MIN filter downsample: each output
 * texel is the minimum of the four source texels at (2x, 2y), (2x+1, 2y), (2x, 2y+1), (2x+1, 2y+1).
 *   ASM: src/game_draw_2d.c:1705
 *
 * WHAT IT DOES, read off the assembly (r3 = dst, r4 = src, r5 = width, r6 = height, all f32 rows):
 *
 *     half_w = width  / 2;                        srwi/srawi pair = signed truncation
 *     half_h = height / 2;
 *     out = 0;                                    r8, the dst float index
 *     for (y = 0; y < half_h; y++) {              cmpw r30, r31; blt  (signed)
 *         row0 = src + width * (2y)     * 4;      mullw r5,r9 / slwi 2
 *         row1 = src + width * (2y + 1) * 4;
 *         if (half_w <= 0) continue;              cmpwi r12, 0; ble
 *         for (i = 0; i < half_w; i++) {          mtctr r12; bdnz
 *             a = row0[2i]; b = row0[2i+1];
 *             c = row1[2i]; d = row1[2i+1];
 *             m = (b >= a) ? a : b;
 *             m = (c >= m) ? m : c;
 *             m = (d >= m) ? m : d;
 *             dst[out++] = m;                     stfs f0, 0x0(r29); r29 += 4
 *         }
 *         out += half_w;  r9 += 2;
 *     }
 *     blr                                         (r3 is never written -> void)
 *
 * THE MAX/MIN DIRECTION IS THE ONE THING WORTH DOUBLE-CHECKING IN THE ASM: `fcmpo cr0, f2, f3; bge` ->
 * take f3 (the FIRST source texel) when the second is >= it, else take the second. That is a minimum,
 * not a maximum, and it is why this reads as `(b >= a) ? a : b`. The predicate is kept as an ordered
 * `>=` because an unordered compare (NaN) leaves CR0.GE clear, so the original takes the SECOND operand
 * in that case - `(b >= a) ? a : b` in C does the same thing (NaN makes `>=` false).
 *
 * The four `stfs` to 0x8..0x14(r1) are the ORIGINAL's stack scratch (it stages the four texels and then
 * selects between their addresses); they are not guest state a caller can observe, and the store journal
 * excludes the callee's own frame ([sp_lo, sp_entry) in recomp/host_runner.c), so the body keeps them as
 * locals. `stfs` does not flush denormals (emit_fstore), so the output word is the selected input word
 * unchanged - no denormal handling is needed here, unlike a psq_st.
 *
 * Only MEM1 word loads and stores: no call, no MMIO, no paired singles.
 */
// PORT-ROW: 0x800B3978  tls_native_fn_800B3978  void  u32,u32,u32,u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"
#include <string.h>

static f32 tls_ld_f32(CPUState* cpu, u32 addr) {
    const u32 w = mem_read32(cpu, addr);
    f32 v;
    memcpy(&v, &w, 4);
    return v;
}

static void tls_st_f32(CPUState* cpu, u32 addr, f32 v) {
    u32 w;
    memcpy(&w, &v, 4);
    mem_write32(cpu, addr, w);
}

void tls_native_fn_800B3978(CPUState* cpu, u32 dst, u32 src, u32 width, u32 height) {
    const s32 half_w = (s32)width / 2;    /* srwi r7,r5,31; add; srawi r7,1 */
    const s32 half_h = (s32)height / 2;   /* same idiom for r6/r31           */
    u32 out = 0u;                         /* r8: dst float index             */
    u32 row = 0u;                         /* r9: source row index (0, 2, 4)  */

    for (s32 y = 0; ; y++) {                                   /* cmpw r30, r31; blt */
        tls_cr0_s32(cpu, y, half_h);
        if (!(y < half_h))
            break;
        const u32 row0 = src + (u32)((s32)width * (s32)row) * 4u;         /* mullw + slwi 2 */
        const u32 row1 = src + (u32)((s32)width * (s32)(row + 1u)) * 4u;
        u32 dstp = dst + out * 4u;                             /* add r29, r3, r8*4  */

        tls_cr0_s32(cpu, half_w, 0);                            /* cmpwi r12, 0 */
        for (s32 i = 0; i < half_w; i++) {                     /* mtctr r12; bdnz    */
            const u32 o = (u32)i * 8u;                         /* addi r6, r6, 0x8   */
    ppc_fp_available_inline(cpu, 0x800B39E8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
            const f32 a = tls_ld_f32(cpu, row0 + o);           /* lfsx f3, r10, r6   */
    ppc_fp_available_inline(cpu, 0x800B39EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
            const f32 b = tls_ld_f32(cpu, row0 + o + 4u);      /* lfs  f2, 0x4(r7)   */
    ppc_fp_available_inline(cpu, 0x800B39F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
            const f32 c = tls_ld_f32(cpu, row1 + o);           /* lfsx f0, r6, r0    */
    ppc_fp_available_inline(cpu, 0x800B39F8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
            const f32 d = tls_ld_f32(cpu, row1 + o + 4u);      /* lfs  f1, 0x4(r11)  */

    ppc_fp_available_inline(cpu, 0x800B39FC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
            f32 m = (b >= a) ? a : b;                          /* fcmpo f2,f3; bge  */
    ppc_fp_available_inline(cpu, 0x800B3A20);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
            m = (c >= m) ? m : c;                              /* fcmpo f0,f2; bge  */
    ppc_fp_available_inline(cpu, 0x800B3A3C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
            m = (d >= m) ? m : d;                              /* fcmpo f1,f0; bge  */

    ppc_fp_available_inline(cpu, 0x800B3A58);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
            tls_st_f32(cpu, dstp, m);                          /* stfs f0, 0x0(r29) */
            dstp += 4u;                                        /* addi r29, r29, 4  */
        }

        out += (u32)half_w;                                    /* add r8, r8, r12   */
        row += 2u;                                             /* addi r9, r9, 2    */
    }
}
