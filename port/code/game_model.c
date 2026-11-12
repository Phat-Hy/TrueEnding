/* =============================================================================================
 * 5c.46 AP-GO (BATCH 39): `fn_800BDB40` - retail **0x800BDB40**, `size:0x18` = **24 B**, **6
 * instructions**, `src/game_model.c:217`, and the THIRD of the sub-40-byte leaves `port_chain.py`
 * names on `atn_Model_updateAnimation`'s chain.
 *
 * WHAT IT IS: a one-field SETTER WITH A DEFAULT, and the default is a GLOBAL WORD:
 *
 *     0x800BDB40  cmpwi r4, 0                  ; is the value zero?
 *     0x800BDB44  stw   r4, 0x2FC(r3)          ; the field is written FIRST, before the test
 *     0x800BDB48  bnelr                        ; value != 0 -> done
 *     0x800BDB4C  lwz   r0, lbl_8087EFB8       ; the DEFAULT, out of a `.sda21` global
 *     0x800BDB50  stw   r0, 0x2FC(r3)          ; ... written to the same field
 *     0x800BDB54  blr
 *
 * **THE STORE COMES BEFORE THE TEST AND THAT IS THE WHOLE BATCH.** `cmpwi` reads the REGISTER, so the
 * order is invisible on every object the game passes: `stw r4` then `bnelr` and `bnelr` then `lwz` /
 * `stw` write the same two answers. It becomes visible on exactly one input: **an object whose field
 * ALIASES the global** (self = 0x8087EFB8 - 0x2FC). There the first store ZEROES the word the default
 * reads, so the retail's answer is 0 while a body that read the default first would return the
 * planted value. The case carries that aliasing as an axis for precisely this reason, and mutation M1
 * measures it.
 *
 * NO FRAME, NO CALLEE, NO INDIRECT DISPATCH, ONE data address (`lbl_8087EFB8`, at 0x8087EFB8 =
 * `_SDA_BASE_` 0x808856C0 - 0x6708, `lwz r0, -26376(r13)`), already placed by the data layer.
 * ============================================================================================= */
#include "tls_platform.h"
#include "tls_guest_api.h"
#include "tls_be.h"

void fn_800BDB40(void *self, u32 value) {
    u32 r0, r3 = (u32)(uintptr_t)self, r4 = value;

    /*                                                              cmpwi r4, 0            @0x800BDB40 */
    tls_be32_st((void *)(uintptr_t)(r3 + 0x2FCu), r4);   /* stw  r4, 0x2fc(r3)    @0x800BDB44 */
    if (r4 != 0u) return;                                /* bnelr                 @0x800BDB48 */
    r0 = tls_be32_ld((const void *)&lbl_8087EFB8);       /* lwz  r0, lbl_8087EFB8 @0x800BDB4C */
    tls_be32_st((void *)(uintptr_t)(r3 + 0x2FCu), r0);   /* stw  r0, 0x2fc(r3)    @0x800BDB50 */
    /*                                                              blr                    @0x800BDB54 */
}
