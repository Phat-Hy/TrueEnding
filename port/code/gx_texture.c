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

/* =============================================================================================
 * 5c.46 AP-HB (BATCH 52): `GXSetTexCoordScaleManually` - retail **0x80617200**,
 * `config/symbols.txt:14333` (`size:0x20` = **32 B**), **8 instructions**, `src/GXTexture.c:1088`,
 * now the THIRD body in `port/code/gx_texture.c` - so the unit count stays **35**.
 *
 * THE BODY, and the tree's OWN `asm` block IS the first reading (so `asm_diff` runs on this body,
 * unlike AP-HA's sibling which has none here):
 *
 *     0x80617200  lwz    r4, __GXData        ; r4 = *(u32 *)0x80888718  (the .sda21 pointer)
 *     0x80617204  lwz    r0, 596(r4)         ; the 3-bit field's word   (+0x254)
 *     0x80617208  rlwimi r0, r3, 16, 13, 15  ; INSERT r3's LOW THREE BITS into PPC 13..15
 *     0x8061720C  stw    r0, 596(r4)
 *     0x80617210  lwz    r0, 1532(r4)        ; the dirty-state word     (+0x5FC)
 *     0x80617214  ori    r0, r0, 0x0006      ; ONE `ori` - NO `oris` - so bits 1 and 2
 *     0x80617218  stw    r0, 1532(r4)
 *     0x8061721C  blr
 *
 * `asm_diff src/GXTexture.c GXSetTexCoordScaleManually build/retail_80617200.txt 0x80617200` reads
 * **8 = 8 / 32 bytes, DIFFERENCES 1**, and the one difference is the `.sda21` SPELLING
 * (`__GXData` vs `376(r2)`) that AP-GN's and AP-GY's landed bodies show for the same word - the
 * same one difference AP-GY's record describes, and not a semantic one.
 *
 * **(HHHHHH) AT SH = 16, AND THE TRAP HAS A FLOOR HERE - TWICE, BOTH DERIVED.** `rlwimi RA,RS,SH,
 * MB,ME` rotates RS left by SH and inserts the bits MB..ME OF THE ROTATED WORD. The mask's numbers
 * are PPC (MSB-first), so:
 *
 *   destination:  PPC 13..15 -> value bits 18..16 -> mask **0x00070000** (width 3, LSB 16);
 *   source:       a left rotate by SH maps value bit `v` to `v + SH`, so destination value 16..18
 *                 comes from source value 0..2. Rotating the destination mask BACK by SH gives
 *                 `rotr32(0x00070000, 16)` = **0x00000007**, and the shift from the two masks'
 *                 lowest set bits is 31-16-0 ... = **16**.
 *
 *     w = (w & ~0x00070000) | ((r3 & 0x00000007) << 16)
 *
 * So this is AP-GY's source (the argument's low three bits) at a much HIGHER destination, and the
 * TWO CANDIDATE FOLDS THAT WERE *WRONG* AT SH = 4 ARE NOT MERELY RIGHT HERE, THEY ARE DERIVED
 * IDENTITIES - which is why they are REFUSED with a prediction of 0 rather than measured:
 *
 *   (1) THE SUBTRACTION FOLD IS AN IDENTITY. PPC 13..15 **+16** = 29..31 and 13..15 **-16** =
 *       -3..-1 = 29..31 (mod 32), because 2 x SH = 32 = 0 (mod 32). AP-HA met the same collapse at
 *       SH = 0; the family's remaining leaves sit at exactly the two shifts where the direction of
 *       the fold cannot matter. **A latency a later reader should verify against the next body
 *       rather than inherit: it is 2*SH = 0 (mod 32), i.e. SH in {0, 16} only.**
 *   (2) THE ROTATE'S DIRECTION IS INVISIBLE. `rotl(x, 16) == rotr(x, 16)` for EVERY 32-bit word,
 *       because 16 is its own inverse; `build/a27_third.py` ASSERTS the identity over the whole
 *       word range rather than sampling it, and the census asserts the mutation's blindness is
 *       27 of 27.
 *
 * **WHAT IS LIVE IS THE ROTATE BEING OMITTED** - `(arg & 0x00070000)` in place of
 * `(arg & 7) << 16`, i.e. a reader who takes the mask's numbers as the SOURCE field (the natural
 * misreading of `MB..ME`, and the one AP-GY had to measure at SH = 4). It differs on 7 of the
 * lattice's 9 argument patterns and is blind only on `0x00000000` and `0x00000008` (one bit above
 * the field): those two write the same 0 either way. **That is the mutation this body exists to
 * measure**, and it is M1 in `build/a27_mutations.py`.
 *
 * **ONE `ori`, AND IT IS NOT `oris`.** The sibling body immediately before this one in the retail,
 * `fn_80617130`, ends `ori r3, r3, 0x3` against the SAME `+0x5FC` word - so `ori 0x3` for
 * `ori 0x6` is the SIBLING-CARRYOVER mutation, and it is in the suite as M9. `ori`'s immediate is
 * ZERO-EXTENDED, so 0x6 sets value bits 1 and 2 (0x5FC |= 0x00000006); an `oris 0x6` would set bits
 * 17 and 18 instead, which is M8 and has a genuinely blind half: the case's second seed already
 * holds 0x00060006.
 *
 * **THE NAME NEEDED AN ARGUMENT AND THE OPERAND COUNT SUPPLIED IT (trap (GGGGGG)).**
 * `config/symbols.txt:14333` AND the tree's own `asm` block both call this address
 * `GXSetTexCoordScaleManually`; `build/symbols.map` calls it `fn_80617200`. The SDK's API of that
 * name is `GXSetTexCoordScaleManually(coord, enable, ss, ts)` - **FOUR** arguments - while this body
 * reads exactly **ONE** GPR (r3) and touches no r4/r5/r6. So **the SDK reading is recorded as
 * UNSUPPORTED** (AP-GY's precedent at 0x80615D20), the symbol keeps the TREE's vocabulary because it
 * is the tree's own `asm` name, and the canonical signature takes the one integer. The CALL SITES are
 * the evidence and they agree with the mechanism rather than with the API - MEASURED this session
 * with `build/a24_callers.py 0x80617200` and `build/a24_callers_r3.py 0x80617200`:
 *
 *     **45 `bl` sites; 43 carry a literal `li r3, N` in the 18 bytes before the call**
 *     (`li r3, 0` x35, `li r3, 1` x7, `li r3, 3` x1), 2 are computed (0x80075328, 0x805D268C),
 *     **0 of 45 load f1..f3** - and **43 of 43 literals are in 0..7, none outside**.
 *
 * Every literal inside the SDK's own texcoord range is consistent with the field being a texcoord
 * id even though the four-argument signature is not supported; a field fed from value bits 16..18
 * would need 0x10000 at every site, which no site has.
 *
 * **TWO NOTES ON THIS UNIT, NOW THAT IT HOLDS THREE BODIES.** (AAAAAA): the mutation instruments key
 * on the `@0x80617208` CITATION and not on the statement's text, because `gx_texture.c`'s two older
 * bodies contain the same `tls_be32_ld`/`tls_be32_st` shapes and a text key would find the wrong one.
 * (ZZZZZ) The size is `config/symbols.txt`'s `size:0x20`; the dump `[0x80617200, 0x80617220)` and the
 * config agree exactly here, and neither is inferred from how far a dump was asked to read.
 * ============================================================================================= */
void GXSetTexCoordScaleManually(u32 coord) {
    u32 r0, r4;

    r4 = tls_be32_ld((const void *)&__GXData);                 /* lwz    r4, __GXData        @0x80617200 */
    r0 = tls_be32_ld((const void *)(uintptr_t)(r4 + 0x254u));  /* lwz    r0, 596(r4)         @0x80617204 */
    /* `rlwimi r0,r3,16,13,15`: mask PPC 13..15 = value 0x00070000, and a left rotate by 16 fills
     * value bits 16..18 from value bits 0..2 - so `rotr(0x70000, 16)` = 0x7 is the SOURCE mask and
     * the argument's LOW THREE BITS are what travel. At SH = 16 this is the ONLY live reading of the
     * rotate: the subtraction fold and the rotation's direction are both identities here (see the
     * banner), which is why neither appears in the mutation suite as a measurement. */
    r0 = (r0 & ~0x00070000u) | ((coord & 0x00000007u) << 16u);
    /*                                                              rlwimi r0,r3,16,13,15 @0x80617208 */
    tls_be32_st((void *)(uintptr_t)(r4 + 0x254u), r0);         /* stw    r0, 596(r4)         @0x8061720C */
    r0 = tls_be32_ld((const void *)(uintptr_t)(r4 + 0x5FCu));  /* lwz    r0, 1532(r4)        @0x80617210 */
    r0 |= 0x00000006u;                                         /* ori    r0, r0, 0x6         @0x80617214 */
    tls_be32_st((void *)(uintptr_t)(r4 + 0x5FCu), r0);         /* stw    r0, 1532(r4)        @0x80617218 */
    /*                                                              blr                         @0x8061721C */
}
