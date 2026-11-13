/* =============================================================================================
 * 5c.46 AP-HA (BATCH 51): `GXSetCurrentMtx` - retail **0x80618400**, `config/symbols.txt:14374`
 * (`size:0x20` = **32 B**), **8 instructions**, `src/GXTev.c:1089`, now `port/code/gx_tev.c` - the
 * THIRTY-FIFTH unit, and the first one whose retail source file is `GXTev.c`.
 *
 * THE BODY IS THE AP-GY SHAPE ONE FIELD WIDER, AT THE DEGENERATE ROTATE:
 *
 *     0x80618400  lwz    r4, __GXData        ; r4 = *(u32 *)0x80888718  (the .sda21 pointer)
 *     0x80618404  lwz    r0, 128(r4)         ; the 6-bit field's word   (+0x80)
 *     0x80618408  rlwimi r0, r3, 0, 26, 31   ; INSERT r3's LOW SIX BITS into PPC 26..31
 *     0x8061840C  stw    r0, 128(r4)
 *     0x80618410  lwz    r0, 1532(r4)        ; the dirty-state word     (+0x5FC)
 *     0x80618414  oris   r0, r0, 0x0400      ; |= 0x04000000
 *     0x80618418  stw    r0, 1532(r4)
 *     0x8061841C  blr
 *
 * NO frame, NO callee, NO branch, NO indirect site, NO FPR access: ONE data reference (`__GXData`,
 * placed since AP-EX) and TWO rewrites of two words of the GX state block, exactly as AP-GY's body.
 *
 * **(HHHHHH)/(RRRRR), AT THE BOUNDARY WHERE THE DERIVATION DEGENERATES.** `rlwimi RA,RS,SH,MB,ME`
 * rotates RS left by SH and inserts bits MB..ME **of the ROTATED word** into RA. The mask's numbers
 * are **PPC (MSB-first)**, so `26..31` is value mask `0x0000003F`; a LEFT rotate by SH maps source
 * value bit `v` to `v+SH`, so destination value bits 5..0 come from source value bits `5..0` minus
 * SH - i.e. the source field is `rotr(mask, SH)`. **HERE SH = 0, so `rotr(0x3F, 0) = 0x3F`: the
 * rotate is the IDENTITY and the source field is the argument's LOW SIX BITS.**
 *
 *     w = (w & ~0x0000003F) | (r3 & 0x0000003F)
 *
 * **THE CONSEQUENCE IS A REFUSAL, NOT A MEASUREMENT, AND IT IS THE REASON THIS SLICE WAS CHOSEN.**
 * AP-GY's two wrong folds - the brief's "the source bits are PPC 21..23" (`(r3 & 0x700) >> 4`) and
 * "the mask's numbers used as source positions" (`(r3 >> 4) & 7`) - are both written by subtracting
 * something from the destination's bit numbers. At SH = 0 there is nothing to subtract: **both
 * "wrong" folds are the CORRECT function, bit for bit, on every input**, so `build/a6_shape.py`
 * ASSERTS their blindness is 28 of 28 rows rather than pretending to measure two functions. What is
 * left to get wrong at SH = 0 is the mask's EXTENT (a five-bit or seven-bit field), which is why
 * the case's pattern axis carries a bit one place ABOVE the field (`0x40`) as well as each of the
 * six bits alone.
 *
 * **THE RETAIL NEVER EXERCISES THE FIELD, AND THAT IS THE CASE'S DESIGN POINT.** All 35 `bl` sites to
 * this address pass `li r3, 0` (`build/a24_callers.py`: 35 of 35 with a literal, 0 of 35 loading
 * f1..f3; `build/a24_callers_r3.py`: `li r3, 0  x35`, nothing else), so on the game's own paths the
 * field is indistinguishable from a constant 0. **The lattice is then the only place the field is
 * ever non-zero**, exactly as AP-GZ's seed was the only place its answer appeared: single bits 1, 2,
 * 4, 8, 0x10, 0x20 in the argument, plus 0x40 above the field.
 *
 * **THE NAME NEEDED NO ARGUMENT HERE, AND THE MEASUREMENT THAT DECIDED IT IS THE ONE THAT REFUTES THE
 * OTHER CANDIDATE (trap (GGGGGG)).** `config/symbols.txt:14374` calls the address `GXSetCurrentMtx`
 * and so does the tree's own `asm` block, while `build/symbols.map` calls it `fn_80618400`, so the
 * layer keeps the tree's vocabulary as it did for `runtime_clampDouble` and `GXInitLightDistAttn`.
 * The difference from AP-GY is that **this time the SDK's operand count AGREES with the code**:
 * `GXSetCurrentMtx(u32 id)` takes ONE integer and the body reads exactly one GPR (r3), with nothing
 * in f1..f3. The same test REFUTES the sibling candidate at 0x80617200, which is why it was NOT
 * this batch's slice: `GXSetTexCoordScaleManually(coord, enable, ss, ts)` takes FOUR arguments and
 * that body reads no r4/r5/r6 either (45 sites, 43 with a literal, 0 float loads - `build/
 * a24_callers.py 0x80617200`), so its name is unsupported exactly as at 0x80615D20 in AP-GY and it
 * has been left to the batch that must also argue it. `src/GXTev.c` also gives this body a real
 * FIRST READING (the `asm` block), so `asm_diff` runs on it.
 *
 * **A CORRECTION TO THIS BANNER, MADE BY AP-HB (BATCH 52), WHICH LANDED THAT SIBLING.** As first
 * written the sentence above continued: 0x80617200 "is declared 45 times and defined nowhere in the
 * tree, so `asm_diff` has nothing to diff against". **That was FALSE, and the search behind it was
 * TRUNCATED**: the claim came from a `Select-Object -First 30` that never reached
 * `src/GXTexture.c:1088`, where the tree's own `asm void GXSetTexCoordScaleManually(void)` block has
 * always been. AP-HB ran `asm_diff src/GXTexture.c GXSetTexCoordScaleManually build/retail_80617200.txt
 * 0x80617200` and read **8 = 8 / 32 bytes, DIFFERENCES 1** - the same `.sda21` spelling difference
 * THIS body shows - so the sibling has a first reading and `asm_diff` runs on it.
 * **A truncated search is not evidence of absence**: grep the whole tree before writing "defined
 * nowhere". (The same correction is kept in AP-HA's §60.1, which is where the bad search was made.)
 *
 * **WHAT A TRANSCRIPTION CAN GET WRONG, AND WHY EACH IS A DIFFERENT MEASUREMENT:**
 *
 *   (1) THE FIELD'S WIDTH. Five bits (`0x1F`) leaves bit 5 of the seed standing; seven (`0x7F`)
 *       reaches one place past the field. Neither can be seen on the game's own calls (all 0).
 *   (2) THE FIELD'S POSITION. One bit high (`0x7E`, shift 1) is the AP-GY M3 error one place over.
 *   (3) THE INSERT ITSELF. An OR (`w | (r3 & 0x3F)`) cannot clear, so it is invisible only where the
 *       seed's field is already a subset of the argument's.
 *   (4) THE SECOND FIELD. `oris` is a 16-bit immediate SHIFTED LEFT 16, so `0x0400` sets value bit
 *       26; `ori 0x0400` would set bit 10. An ASSIGNMENT instead of the OR is a third function.
 *   (5) THE STORE'S DISPLACEMENT. Two `stw`s 0x57C apart; a `stw` one word high is a different word
 *       and a lost answer.
 *
 * The unit is a NEW one rather than a fourth body in `gx_light.c` because the tree's file is
 * `GXTev.c`: the layer's units follow the retail source files, which is why `GXLight.c` and
 * `GXFrameBuf.c` have their own. `port_platform.py` therefore reads **35/35** code units.
 * ============================================================================================= */
#include "tls_platform.h"
#include "tls_guest_api.h"
#include "tls_be.h"

void GXSetCurrentMtx(u32 id) {
    u32 r0, r4;

    r4 = tls_be32_ld((const void *)&__GXData);                 /* lwz    r4, __GXData    @0x80618400 */
    r0 = tls_be32_ld((const void *)(uintptr_t)(r4 + 0x80u));   /* lwz    r0, 128(r4)     @0x80618404 */
    /* `rlwimi r0,r3,0,26,31`: mask PPC 26..31 = 0x3F, SH = 0 so `rotr(mask, 0) == mask` - the
     * rotate is the identity and the source is the argument's LOW SIX BITS. */
    r0 = (r0 & ~0x0000003Fu) | (id & 0x0000003Fu);             /* rlwimi r0,r3,0,26,31   @0x80618408 */
    tls_be32_st((void *)(uintptr_t)(r4 + 0x80u), r0);          /* stw    r0, 128(r4)     @0x8061840C */
    r0 = tls_be32_ld((const void *)(uintptr_t)(r4 + 0x5FCu));  /* lwz    r0, 1532(r4)    @0x80618410 */
    r0 |= 0x04000000u;                                         /* oris   r0, r0, 0x400   @0x80618414 */
    tls_be32_st((void *)(uintptr_t)(r4 + 0x5FCu), r0);         /* stw    r0, 1532(r4)    @0x80618418 */
    /*                                                              blr                   @0x8061841C */
}
