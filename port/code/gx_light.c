/* =============================================================================================
 * 5c.46 AP-GW (BATCH 47): `fn_80615700` - retail **0x80615700**, `size:0x1C` = **28 B**, **7
 * instructions**, `src/GXLight.c:60`, now `port/code/gx_light.c` (a NEW unit): NO frame, NO callee,
 * NO indirect dispatch, NO data reference, NO branch, NO load.
 *
 * THE BODY IS SIX CONSECUTIVE FLOAT STORES AND A RETURN, and nothing else:
 *
 *     0x80615700  stfs  f1, 16(r3)     ; obj+0x10 = f1
 *     0x80615704  stfs  f2, 20(r3)     ; obj+0x14 = f2
 *     0x80615708  stfs  f3, 24(r3)     ; obj+0x18 = f3
 *     0x8061570C  stfs  f4, 28(r3)     ; obj+0x1C = f4
 *     0x80615710  stfs  f5, 32(r3)     ; obj+0x20 = f5
 *     0x80615714  stfs  f6, 36(r3)     ; obj+0x24 = f6
 *     0x80615718  blr
 *
 * `r3` is the object and `f1..f6` are the first six FPR arguments, so the canonical signature is
 * `(void *obj, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f)`. The tree declares it `void
 * fn_80615700(void)` - the decompiler could not see the six float arguments because the `asm` block
 * names only the registers - and every call site passes them in registers from `asm`:
 * `src/game_scenario.c:908` and `:944` load `f1..f6` and `mr r3, r30` before the call.
 *
 * **THE SIX WORDS ARE ONE 24-BYTE WINDOW AT obj+0x10..+0x27**, the six consecutive words the GX
 * light object's own layout assigns to the `a0,a1,a2,k0,k1,k2` coefficients (offsets 0x10..0x24).
 * That layout is an OBSERVATION about the retail, not a name for it: `config/symbols.txt` line
 * 14287 calls this body `fn_80615700` (size 0x1C) and gives the neighbouring initialisers their
 * SDK names instead (`GXInitLightDistAttn` at 0x80615D20, `GXInitLightSpot` at 0x80615D50,
 * `GXInitLightObj` at 0x80615FF0). The layer therefore keeps `fn_80615700` and refuses a name.
 *
 * **WHAT A TRANSCRIPTION CAN GET WRONG, AND WHY EACH ONE IS A DIFFERENT MEASUREMENT:**
 *
 *   (1) THE DISPLACEMENTS. Six stores, a 4-byte stride, ascending from 0x10. A wrong one collides
 *       with its neighbour, so the wrong answer is another ARGUMENT, not garbage.
 *   (2) THE ARGUMENT ORDER. `f1..f6` are six DIFFERENT registers and the retail stores them in
 *       ascending order, so any permutation is a possible transcription: the case's `row` axis has
 *       cells whose values make a swap inside a triple, and a swap of the two triples, invisible -
 *       and the census counts exactly those rows.
 *   (3) THE BYTE ORDER. `stfs` is a WORD store of the float's BITS. `tls_bef32_st` assembles those
 *       bits and stores them big-endian; the defect this layer exists to prevent is the host
 *       little-endian `*(f32 *)` store, which compiles and produces a plausible-looking float.
 *   (4) THE VALUE. `stfs` does not compute. The bits go out unchanged, so a +0.0 stays 0x00000000,
 *       a -0.0 stays 0x80000000 and a NaN keeps its payload. A body that put the value through the
 *       FPU (`a + 0.0f`, a `(f64)` round trip) would answer 0x00000000 for -0.0 on x86 and would
 *       QUIET a signalling NaN - which is why the case's specials cell carries -0.0 and a NaN with
 *       a non-zero payload.
 *   (5) THE EXTENT. Six 4-byte stores and NOTHING else: the words below (obj+0x0C) and above
 *       (obj+0x28) are the case's poison and must survive. A widened store (`stfd`), a store at
 *       obj+0x0C or a seventh store is a differing word, not a differing answer.
 *
 * **NO NAME IN THE MAP** - see above - and `port_chain.py` prices it as 28 B / 7 instructions with
 * ZERO callees, ZERO indirect sites and ZERO data references, which is why it is the cheapest slice
 * left on the chain now that the `payload+96..+111` window family is closed.
 * ============================================================================================= */
#include "tls_platform.h"
#include "tls_guest_api.h"
#include "tls_be.h"

void fn_80615700(void *obj, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f) {
    u8 *p = (u8 *)obj;
    tls_bef32_st(p + 0x10u, a);   /* stfs f1, 16(r3)    @0x80615700 */
    tls_bef32_st(p + 0x14u, b);   /* stfs f2, 20(r3)    @0x80615704 */
    tls_bef32_st(p + 0x18u, c);   /* stfs f3, 24(r3)    @0x80615708 */
    tls_bef32_st(p + 0x1Cu, d);   /* stfs f4, 28(r3)    @0x8061570C */
    tls_bef32_st(p + 0x20u, e);   /* stfs f5, 32(r3)    @0x80615710 */
    tls_bef32_st(p + 0x24u, f);   /* stfs f6, 36(r3)    @0x80615714 */
                                  /* blr                @0x80615718 */
}
