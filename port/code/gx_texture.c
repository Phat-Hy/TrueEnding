/* =============================================================================================
 * 5c.46 AP-GQ (BATCH 41): `fn_806163C0` - retail **0x806163C0**, `size:0x14` = **20 B**, **5
 * instructions**, `src/GXTexture.c:74`, now `port/code/gx_texture.c`. NO frame, NO callee, NO branch,
 * NO indirect dispatch, NO data reference at all - the cheapest body left on
 * `atn_Model_updateAnimation`'s chain, and the first code-layer slice with **zero** data words since
 * AP-GL's `LCDisable`.
 *
 * THE BODY, as the retail prints it:
 *
 *     0x806163C0  lwz   r0, 8(r3)          ; the object's word at +8
 *     0x806163C4  rlwinm r3, r0, 0, 22, 31 ; keep MSB bits 22..31 = the LOW TEN bits
 *     0x806163C8  addi  r0, r3, 1          ; +1
 *     0x806163CC  rlwinm r3, r0, 0, 16, 31 ; keep MSB bits 16..31 = the LOW SIXTEEN bits
 *     0x806163D0  blr
 *
 * so `fn_806163C0(obj) = ((*(u32 *)(obj + 8) & 0x3FF) + 1) & 0xFFFF`.
 *
 * **IT IS ONE HALF OF A PAIR, AND THE PAIR IS THE IDENTITY.** `fn_806163E0` (retail 0x806163E0, 28 B,
 * `src/GXTexture.c:84`) is five instructions that differ in ONE of them:
 * `rlwinm r3, r0, 22, 22, 31` - rotate left by 22 (i.e. right by 10) and keep ten bits - so
 *
 *     fn_806163C0(obj) = ((w >>  0) & 0x3FF) + 1
 *     fn_806163E0(obj) = ((w >> 10) & 0x3FF) + 1     where w = *(u32 *)(obj + 8)
 *
 * **two TEN-BIT fields packed into ONE word, each returned as field + 1, each clamped to 16 bits.**
 * That is the GX texobj convention for a texture's two extents (the width/height pair stored as
 * extent-1 in ten bits each), and it is the strongest thing that can be said about this body without a
 * name: the masks are bits 0..9 and 10..19, they are DISJOINT, and their union is `0x000FFC00 |
 * 0x000003FF = 0x000FFFFF`. The batch's third reading derives BOTH masks from the two retail texts and
 * checks the partition, which is a fact neither body can show alone.
 *
 * **THE MNEMONIC SAYS "CLEAR LEFT" AND THE MASK IS ON THE RIGHT (trap (YYYYY)).** The decomp writes
 * `clrlwi r3, r0, 22`, which is `rlwinm r3, r0, 0, 22, 31`: the immediate is the number of bits
 * CLEARED from the MSB end, so `22` KEEPS ten. A reader who takes `22` as "keep the leftmost 22 bits"
 * gets `0xFFFFFC00` - the exact complement of the right answer, and it agrees with the right answer on
 * no input at all except by accident.
 *
 * **`asm_diff` READS `DIFFERENCES: 0` ON THIS BODY, AND THAT IS THE INSTRUMENT BEING COMPLETE RATHER
 * THAN THE BATCH BEING LUCKY.** It expands `clrlwi rA,rS,n` to `rlwinm rA,rS,0,n,31` (and `extrwi
 * rA,rS,n,b` to `rlwinm rA,rS,b+n,32-n,31`) before comparing - i.e. it applies exactly the ISA rule
 * the trap above is about. **An instrument expands the mnemonic by its DEFINITION; a person reads it by
 * its NAME, and the name is where the direction goes missing.** It shares this zero with `__init_user` (AP-GE) and AP-FY's 259-instruction root, but the reason here is the mnemonic expansion; it is the first body whose
 * `asm` block and retail rendering canonicalise to the same five instructions with nothing left over.
 * `cite_diff` reads 5 cited / 0 uncited.
 *
 * **THE SECOND `rlwinm` IS PROVABLY DEAD (trap (XXXXX)).** `x & 0x3FF` is in [0, 0x3FF], so `+1` is in
 * [1, 0x400] and `& 0xFFFF` cannot clear a bit that is set: the last instruction is the identity on
 * EVERY input the first four can produce, over all 1 024 reachable values - an exhaustive range, not a
 * sample. A mutation that deletes it therefore reads **differing 0**, and that 0 is CORRECT: it is the
 * other cause of a zero that AP-GO's (TTTTT) did not have a name for. **And the same instruction at a
 * different width is decisive**: as `& 0x3FF` it would turn `0x3FF + 1` into 0, so the case must carry
 * the field's all-ones row or a body that clamped at ten bits would pass everywhere else. The pair of
 * facts - dead at 16, alive at 10 - is what the mutation set measures.
 *
 * **NO NAME IN THE MAP.** `config/symbols.txt` and `build/symbols.map` both call it `fn_806163C0`
 * (size 0x14), and the layer keeps that name. It is called from EIGHTEEN `asm` blocks in nine files
 * (`game_cull.c`, `game_drv_render_geom.c`, `game_net_lobby_player.c`, `game_net_spectate_mgr.c`,
 * `game_occ.c`, `game_reticle.c`, `game_skill.c`, `game_textbox.c`, `game_texture.c`) and from no
 * compiled C anywhere - which is why this batch moves NO link number (trap (OOOOO), fifth time).
 * ============================================================================================= */
#include "tls_platform.h"
#include "tls_guest_api.h"
#include "tls_be.h"

u32 fn_806163C0(const void *obj) {
    u32 r0, r3 = (u32)(uintptr_t)obj;

    r0 = tls_be32_ld((const void *)(uintptr_t)(r3 + 0x8u));  /* lwz  r0, 0x8(r3)      @0x806163C0 */
    r3 = r0 & 0x000003FFu;                                   /* rlwinm r3,r0,0,22,31  @0x806163C4 */
    r0 = r3 + 1u;                                            /* addi r0, r3, 0x1      @0x806163C8 */
    r3 = r0 & 0x0000FFFFu;                                   /* rlwinm r3,r0,0,16,31  @0x806163CC */
    /*                                                              blr                    @0x806163D0 */
    return r3;
}

/* =============================================================================================
 * 5c.46 AP-GR (BATCH 42): `fn_806163E0` - retail **0x806163E0**, `size:0x14` = **20 B**, **5
 * instructions**, `src/GXTexture.c:84`, the SISTER of the body above and the second half of one word.
 *
 *     0x806163E0  lwz    r0, 8(r3)          ; THE SAME WORD the body above reads
 *     0x806163E4  extrwi r3, r0, 10, 12     ; = rlwinm r3,r0,22,22,31 : ROL by 22 (= ROR by 10),
 *                                           ;   keep ten bits -> ((w >> 10) & 0x3FF)
 *     0x806163E8  addi   r0, r3, 1          ; +1
 *     0x806163EC  rlwinm r3, r0, 0, 16, 31  ; the same sixteen-bit clamp, and the same DEAD
 *                                           ;   instruction: the value is in [1, 0x400]
 *     0x806163F0  blr
 *
 * **THE BATCH ABOVE DERIVED THIS BODY'S MASK WITHOUT LANDING IT** (AP-GQ's §50.1: the two bodies read
 * source bits 0..9 and 10..19 of the same word, DISJOINT, both destination masks `0x3FF`, and the two
 * rotl amounts - 0 and 22 - are what separates them). This batch lands the second half, so the pair is
 * now complete in the code layer and the partition is a property of two LANDED bodies rather than of
 * one landed body and one retail text.
 *
 * **THE DIRECTION OF THE ROTATE IS THE NEW TRAP, and it is (RRRRR)'s family one level down from
 * `rlwimi`. `rlwinm rA,rS,SH,MB,ME` rotates LEFT by SH, so SH = 22 moves the source's bit 10 down to
 * bit 0 - i.e. `>> 10`, and the two natural misreadings are both refuted by the case:**
 *
 *   `w >> 22`  (SH taken as a SHIFT amount) reads bits 22..31, which on the table's
 *              `0x000FFC00` row is 0, so the answer is 1 against 0x400 - M1;
 *   `w << 10`  (the direction flipped) loses the low ten bits entirely - `(w << 10) & 0x3FF` is 0 on
 *              EVERY input - so the answer is 1 everywhere.
 *
 * **The instruction ROTATES; C shifts, and neither shift is the instruction.** The first row that
 * separates a `>> 10` body from a `>> 22` body is the field's own `0x000FFC00`, which is why the table
 * carries it and its sister's `0x000003FF` side by side.
 *
 * **THE SECOND `rlwinm` IS DEAD HERE TOO**, by the same range proof: `(w >> 10) & 0x3FF` is in
 * [0, 0x3FF], so `+1` is in [1, 0x400] and `& 0xFFFF` cannot clear a bit. The test walks all 1 024
 * reachable values of THIS field as well, so the claim is per body and not inherited from its sister.
 *
 * **THE SIZE, CORRECTED.** AP-GQ's record called this body 28 B; `port_body_price.py` reads
 * `size:0x14` = 20 B and `[0x806163E0, 0x806163F4)`, and the two `.long 0` words at 0x806163F4 and
 * 0x806163F8 are PADDING between it and `fn_80616400`, not part of it. A retail dump run with a size
 * argument larger than the body prints the padding as instructions and makes a 20-byte body look like a
 * 28-byte one; **the size comes from the config's `size:` field, never from the dump's extent.**
 * ============================================================================================= */
u32 fn_806163E0(const void *obj) {
    u32 r0, r3 = (u32)(uintptr_t)obj;

    r0 = tls_be32_ld((const void *)(uintptr_t)(r3 + 0x8u));  /* lwz    r0, 0x8(r3)     @0x806163E0 */
    r3 = (r0 >> 10u) & 0x000003FFu;                          /* extrwi r3, r0, 10, 12   @0x806163E4 */
    r0 = r3 + 1u;                                            /* addi   r0, r3, 0x1      @0x806163E8 */
    r3 = r0 & 0x0000FFFFu;                                   /* rlwinm r3, r0, 0, 16, 31 @0x806163EC */
    /*                                                              blr                      @0x806163F0 */
    return r3;
}
