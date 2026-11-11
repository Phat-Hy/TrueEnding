/* =============================================================================================
 * 5c.46 AP-FB (BATCH 1): `src/game_gauge.c`'s fn_800A08E0 - a LEAF INITIALISER.
 *
 * Why this one, priced: 60 PPC bytes, 14 instructions, 0.001 % of measured runtime, and - the
 * property the queue is actually ordered by - it CALLS NOTHING. The remaining 184 are ranked by
 * share but the top of that list is a dependency graph: `fn_805ED2C0` (0.513 %), the head, is an
 * OSCache body refused this batch (`docs/PHASE1_CODE_LAYER.md` section 9), and the next two name a
 * runner port body whose callees are guest code. This body needs TWO .sdata2 constants and the
 * guest pointer in r3, and nothing else.
 *
 * TWO READINGS, as AP-FA established:
 *   1. the `asm` block in `src/game_gauge.c` (the specification),
 *   2. the chunk's own instruction-level rendering, `build/recomp/generated/chunks/
 *      chunk_0039_text1_800A01C0.c` `label_800A08E0` - which is where the `lfs`/`stfs` SHAPES come
 *      from: an `lfs` writes BOTH halves of the register (`fpr[d] = ps1[d] = extend_f32_bits`),
 *      and an `stfs` stores `f32_to_bits(fpr[d])`, the chunk's BIT-LEVEL narrowing, not a C cast.
 *
 * The two constants are read through their SYMBOLS (`&lbl_80880C98`), not by a numeric address,
 * so `tools/port_defsym.py` places them by name and the link proves the decomp's label agrees with
 * the derived SDA base: the chunk renders the loads as `-30984(r2)` and `-30980(r2)`, i.e.
 * 0x808885A0 - 30984 = 0x80880C98 and - 30980 = 0x80880C9C, EXACTLY the two labels.
 * ============================================================================================= */

#include "tls_guest_api.h"
#include "tls_ps.h"
#include "tls_be.h"

/* `lfs fN, D(rA)`: the chunk's own form, `dolrecomp_f32_from_bits(mem_read32(ea))` into BOTH
 * halves. `tls_ps_from_bits` is that function's transcription (cpu.c:810 `extend_f32_bits`), and
 * it is deliberately NOT a `(f64)f32` cast: for a NaN payload or a denormal the two differ. */
static tls_ps tls_lfs_exact(const void* ea) {
    tls_ps r;
    r.ps0 = r.ps1 = tls_ps_from_bits(tls_be32_ld(ea));
    return r;
}

/* ---------------------------------------------------------------------------------------------
 * void fn_800A08E0(Gauge* self)
 *
 *   800A08E0: lfs     f1, -30984(r2)      f1 = lbl_80880C98 = 0.0
 *   800A08E4: li      r0, 0
 *   800A08E8: lfs     f0, -30980(r2)      f0 = lbl_80880C9C = 1.0
 *   800A08EC: stw     r0, 0(r3)           self->[0x00] = 0
 *   800A08F0: stfs    f1, 4(r3)           self->[0x04] = f1
 *             ... 0x08, 0x0c, 0x10, 0x14, 0x18, 0x1c          (7 more f1)
 *             stfs    f0, 0x20(r3), 0x24(r3), 0x28(r3)        (3 x f0)
 *             blr
 * ------------------------------------------------------------------------------------------- */
void fn_800A08E0(void* obj) {
    u8* r3 = (u8*)obj;
    tls_ps f1, f0;
    u32 r0;

    f1 = tls_lfs_exact(&lbl_80880C98);              /* lfs f1, -30984(r2) */
    r0 = 0u;                                        /* li r0, 0           */
    f0 = tls_lfs_exact(&lbl_80880C9C);              /* lfs f0, -30980(r2) */
    tls_be32_st(r3 + 0x00, r0);                     /* stw r0, 0(r3)      */
    tls_be32_st(r3 + 0x04, tls_ps_to_bits(f1.ps0)); /* stfs f1, 4(r3)     */
    tls_be32_st(r3 + 0x08, tls_ps_to_bits(f1.ps0));
    tls_be32_st(r3 + 0x0c, tls_ps_to_bits(f1.ps0));
    tls_be32_st(r3 + 0x10, tls_ps_to_bits(f1.ps0));
    tls_be32_st(r3 + 0x14, tls_ps_to_bits(f1.ps0));
    tls_be32_st(r3 + 0x18, tls_ps_to_bits(f1.ps0));
    tls_be32_st(r3 + 0x1c, tls_ps_to_bits(f1.ps0));
    tls_be32_st(r3 + 0x20, tls_ps_to_bits(f0.ps0)); /* stfs f0, 0x20(r3)  */
    tls_be32_st(r3 + 0x24, tls_ps_to_bits(f0.ps0));
    tls_be32_st(r3 + 0x28, tls_ps_to_bits(f0.ps0));
}
