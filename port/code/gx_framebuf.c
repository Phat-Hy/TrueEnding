/* =============================================================================================
 * 5c.46 AP-GN (BATCH 38): `fn_80615400` - retail **0x80615400**, `size:0x14` = **20 B**, **5
 * instructions**, `src/GXFrameBuf.c:572` - the smallest body in the layer, and the third of the
 * three sub-40-byte leaves `port_chain.py` named on `atn_Model_updateAnimation`'s chain.
 *
 * WHAT IT IS: a two-bit FIELD INSERT into one word of the GX driver's state block. `lwz r4,
 * __GXData` (which assembles to the `.sda21` form `lwz r4, 376(r2)`), read the word at `+0x23C`,
 * `rlwimi r0, r3, 7, 23, 24`, store it back. **NOTHING ELSE**: no frame, no callee, no branch, no
 * FIFO, no renderer state - this is a guest COUNTER/FIELD write, and the batch's whole proof is the
 * word it leaves behind. It is not GX-semantics work in the AGENTS.md sense (that rule is about
 * `recomp/gfx_d3d11.c`'s hand-rolled TEV layer): there is no write to the FIFO here at all.
 *
 * **THE FIELD MAPPING IS THE TRAP, AND `rlwimi` IS WHY.** `rlwimi rA, rS, SH, MB, ME` rotates the
 * source LEFT by SH and inserts bits MB..ME (MSB-numbered, INCLUSIVE) into rA. Here SH = 7,
 * MB = 23, ME = 24:
 *
 *     the kept mask    MSB bits 23..24  ->  LSB bits 8..7  ->  0x00000180
 *     the source bits  a LEFT rotate by 7 moves a source LSB bit i to LSB bit i+7, so the two
 *                      destination bits 7 and 8 receive the source's LSB bits 0 and 1
 *
 * so the inserted two-bit value is **r3's bits 0..1**, placed at the word's bits 7..8 - i.e.
 *
 *     word = (word & ~0x180) | ((r3 & 3) << 7)
 *
 * **THIS FILE'S FIRST VERSION WROTE `(((r3 >> 14) & 3) << 7)` AND THAT IS WRONG** (trap (RRRRR)):
 * the fold was derived in MSB numbering, where a LEFT rotate moves a bit toward SMALLER indices -
 * "destination MSB 23 receives source MSB 30, not source MSB 16". `build/...`'s comparison caught it
 * as 17 differing lines and the ORACLE was right, because the oracle renders the instruction
 * MECHANICALLY (`(r0 & ~0x180) | (o_rotl32(r3, 7) & 0x180)`) instead of folding it. **A hand fold of
 * `rlwimi` is a derivation with a direction in it, and the direction is what a hand gets wrong.**
 *
 * The three other "reasonable" readings - `((r3 >> 14) & 3) << 7` (above), `((r3 >> 16) & 3) << 7`
 * (the value's own significand) and `((r3 & 3) << 9)` (right source bits, wrong destination) - are
 * each a differing line on the case's pattern table, which carries arguments with bits 0..1, 14..15
 * and 16..17 set for exactly that reason.
 *
 * **THE RETAIL CANNOT SEE ITS OWN FIELD**: four of the five call sites (`GXInit.c:1092`,
 * `game_script.c:3037`, `game_drv_gx_tex_cache.c:1203`, `game_drv_audio_dsp.c:259`) pass
 * `li r3, 0` and the fifth (`game_script.c:3117`) passes `lwz r3, 0x30(r3)` - a loaded word whose
 * low bits the retail never constrains. So "the field is bits 0..1 of the argument" is a fact this
 * batch measures with a LATTICE, not one the game's own code demonstrates; a body that cleared
 * bits 7..8 unconditionally would look correct on 4 of the 5 retail call sites.
 *
 * **NO NAME IN THE MAP**: `config/symbols.txt` and `build/symbols.map` both call it `fn_80615400`
 * (size 0x14), so the layer keeps that name rather than inventing one. The field's neighbours in
 * `src/GXFrameBuf.c` are the display-copy functions and the SDK's `GXSetDispCopyGamma(GXGamma)`
 * writes a two-bit field at exactly these bits - so the LIKELY identity is that body - but "likely"
 * is not evidence and the batch does not use it for anything.
 * ============================================================================================= */
#include "tls_platform.h"
#include "tls_guest_api.h"
#include "tls_be.h"

void fn_80615400(u32 gamma) {
    u32 r0, r4;

    r4 = tls_be32_ld((const void *)&__GXData);           /* lwz  r4, __GXData     @0x80615400 */
    r0 = tls_be32_ld((const void *)(uintptr_t)(r4 + 0x23Cu));  /* lwz  r0, 0x23c(r4) @0x80615404 */
    r0 = (r0 & ~0x00000180u) | ((gamma & 0x3u) << 7u);   /* rlwimi r0,r3,7,23,24  @0x80615408 */
    tls_be32_st((void *)(uintptr_t)(r4 + 0x23Cu), r0);   /* stw  r0, 0x23c(r4)    @0x8061540C */
    /*                                                              blr                    @0x80615410 */
}
