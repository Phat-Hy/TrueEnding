/* Port of fn_800C258C (0x800C258C, 168 B, game_skeleton.c) - rectangle hit test: return a pointer to
 * the rectangle when a 2D point is inside it, else NULL.   ASM: src/game_skeleton.c:1524
 *
 * ARGUMENTS: r3 = self, r4 = pointer to the point (x at r4+0, y at r4+8 - stride 8, not 4). Neither
 * float register is read before it is written, so the row is `u32,u32`.
 *
 *     if (*(u32*)(self + 0xCC) == 0) return NULL;      lwz r0,0xcc(r3) ; cmpwi ; beq
 *     s  = *(f32*)0x808810E8;                          lfs f2, lbl_808810E8   GUEST constant
 *     w  = *(f32*)(self + 0xDC);                       lfs f0, 0xdc(r3)
 *     h  = *(f32*)(self + 0xE0);                       lfs f1, 0xe0(r3)
 *     x  = *(f32*)(self + 0xD4);                       lfs f0, 0xd4(r3)
 *     y  = *(f32*)(self + 0xD8);                       lfs f1, 0xd8(r3)
 *     px = *(f32*)(r4 + 0);                            lfs f2, 0x0(r4)
 *     py = *(f32*)(r4 + 8);                            lfs f1, 0x8(r4)
 *     lowx = x - w*s;  lowy = y - h*s;                 fmuls + fsubs
 *     if (!(px >= lowx))                return NULL;   fcmpo + cror eq,gt,eq ; bne
 *     if (!(px <= lowx + w))            return NULL;   fcmpo + cror eq,lt,eq ; bne
 *     if (!(py >= lowy))                return NULL;
 *     if (!(py <= lowy + h))            return NULL;
 *     return self + 0xD0;                              addi r3, r3, 0xd0
 *
 * so the rectangle is anchored at (self+0xD4, self+0xD8) with its LOW corner pulled back by
 * (size * s), i.e. s is a centre-to-corner factor supplied by the guest constant at 0x808810E8, and
 * the far edge is low + size (the size is re-read, not the doubled half-extent).
 *
 * THE FOUR TESTS ARE ORDERED COMPARISONS and the cror merge makes an UNORDERED compare fail every one
 * of them, so a NaN in the point or in the rectangle is a miss. Writing them as `px >= lowx` etc. in
 * C reproduces that exactly.
 *
 * THE GUEST CONSTANT IS READ AT RUNTIME through mem_read32 (config/symbols.txt:
 * `lbl_808810E8 = .sdata2:0x808810E8 data:float`). Rule 7 forbids HOST state, not guest state; baking
 * the value in would be a guess about a .sdata2 initialiser.
 *
 * The six `stfs` to r1+0x08..0x1C are the original's own frame and are DEAD (no read follows them;
 * they look like the remains of a struct the source built on the stack). They are not modelled, and
 * they are not guest stores, so they cannot affect the comparison.
 *
 * FLOAT PRECISION: fmuls/fadds/fsubs go through cpu.c binary_single(), which computes in DOUBLE and
 * rounds to f32, so each helper below does `(f32)(op in f64)` rather than a plain f32 op. For a
 * multiply of two f32s the two are identical; for the subtracts it keeps the reference's exact
 * rounding rather than the C operator's.
 *
 * RETURN: u32, and r3 really is computed on both paths (`addi r3, r3, 0xd0` vs `li r3, 0x0`), even
 * though `src/` declares the function `void`. This is a finder, not a store function.
 *
 * WRITTEN FOR `-ffp-contract=off` (the native build now passes it): the asm has no fused operation
 * at all - each fmuls/fsubs/fadds is separate - and each one is its own helper that rounds once in
 * double and once to f32. There is no `a*b+c` in this body for the compiler to contract.
 *
 * Class check: no calls, no float arguments, no stores at all, no MMIO.
 */
// PORT-ROW: 0x800C258C  tls_native_fn_800C258C  u32  u32,u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"

static f32 tls_f32_from_bits(u32 bits) {
    union { u32 u; f32 f; } x;
    x.u = bits;
    return x.f;
}

/* cpu.c binary_single(): compute in double, round to f32. */
static f32 tls_fmuls(f32 a, f32 b) { return (f32)((f64)a * (f64)b); }
static f32 tls_fsubs(f32 a, f32 b) { return (f32)((f64)a - (f64)b); }
static f32 tls_fadds(f32 a, f32 b) { return (f32)((f64)a + (f64)b); }

u32 tls_native_fn_800C258C(CPUState* cpu, u32 self, u32 point) {
    const u32 gate = mem_read32(cpu, self + 0xCCu);    /* lwz r0, 0xcc(r3) */
    tls_cr0_s32(cpu, (s32)gate, 0);                     /* cmpwi r0, 0 ; beq */
    if (gate == 0u)
        return 0u;                                      /* li r3, 0x0 */

    ppc_fp_available_inline(cpu, 0x800C259C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    const f32 s = tls_f32_from_bits(mem_read32(cpu, 0x808810E8u));   /* lfs f2, lbl_808810E8 */
    ppc_fp_available_inline(cpu, 0x800C25A0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    const f32 w = tls_f32_from_bits(mem_read32(cpu, self + 0xDCu));  /* lfs f0, 0xdc(r3) */
    ppc_fp_available_inline(cpu, 0x800C25A4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    const f32 h = tls_f32_from_bits(mem_read32(cpu, self + 0xE0u));  /* lfs f1, 0xe0(r3) */
    ppc_fp_available_inline(cpu, 0x800C25AC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    const f32 x = tls_f32_from_bits(mem_read32(cpu, self + 0xD4u));  /* lfs f0, 0xd4(r3) */
    ppc_fp_available_inline(cpu, 0x800C25B4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    const f32 px = tls_f32_from_bits(mem_read32(cpu, point + 0u));   /* lfs f2, 0x0(r4) */
    ppc_fp_available_inline(cpu, 0x800C25B8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    const f32 y = tls_f32_from_bits(mem_read32(cpu, self + 0xD8u));  /* lfs f1, 0xd8(r3) */
    ppc_fp_available_inline(cpu, 0x800C25C4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    const f32 py = tls_f32_from_bits(mem_read32(cpu, point + 8u));   /* lfs f1, 0x8(r4) */

    ppc_fp_available_inline(cpu, 0x800C25A8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    const f32 f4 = tls_fmuls(w, s);                     /* fmuls f4, f0, f2 */
    ppc_fp_available_inline(cpu, 0x800C25B0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    const f32 f3 = tls_fmuls(h, s);                     /* fmuls f3, f1, f2 */
    ppc_fp_available_inline(cpu, 0x800C25BC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    const f32 lowx = tls_fsubs(x, f4);                  /* fsubs f6, f0, f4 */
    ppc_fp_available_inline(cpu, 0x800C25C0);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    const f32 lowy = tls_fsubs(y, f3);                  /* fsubs f5, f1, f3 */

    ppc_fp_available_inline(cpu, 0x800C25C8);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    if (!(px >= lowx))                                  /* fcmpo + cror eq,gt,eq ; bne */
        return 0u;
    ppc_fp_available_inline(cpu, 0x800C25EC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    const f32 f0 = tls_fadds(lowx, w);                  /* lfs f0,0xdc(r3) ; fadds f0, f6, f0 */
    ppc_fp_available_inline(cpu, 0x800C25F4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    if (!(px <= f0))                                    /* fcmpo + cror eq,lt,eq ; bne */
        return 0u;
    ppc_fp_available_inline(cpu, 0x800C2600);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    if (!(py >= lowy))                                  /* fcmpo + cror eq,gt,eq ; bne */
        return 0u;
    ppc_fp_available_inline(cpu, 0x800C260C);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    const f32 f0b = tls_fadds(lowy, h);                 /* lfs f0,0xe0(r3) ; fadds f0, f5, f0 */
    ppc_fp_available_inline(cpu, 0x800C2614);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
    if (!(py <= f0b))                                   /* fcmpo + cror eq,lt,eq ; bne */
        return 0u;

    return self + 0xD0u;                                /* addi r3, r3, 0xd0 */
}
