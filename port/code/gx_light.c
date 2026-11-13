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

/* =============================================================================================
 * 5c.46 AP-GY (BATCH 49): `GXInitLightDistAttn` - retail **0x80615D20**, `size:0x24` = **36 B**,
 * **9 instructions**, `src/GXLight.c:519`, the SECOND body in `port/code/gx_light.c`.
 *
 * THE BODY IS THE AP-GN SHAPE TWICE IN ONE FUNCTION, plus the rotate that batch warned about:
 *
 *     0x80615D20  lwz    r4, __GXData        ; r4 = *(u32 *)0x80888718  (the .sda21 pointer)
 *     0x80615D24  lwz    r0, 0x254(r4)
 *     0x80615D28  rlwimi r0, r3, 4, 25, 27   ; INSERT r3's bits 21..23 into bits 25..27
 *     0x80615D2C  stw    r0, 0x254(r4)
 *     0x80615D30  lwz    r0, 0x5fc(r4)
 *     0x80615D34  oris   r0, r0, 0x100       ; |= 0x01000000
 *     0x80615D38  ori    r0, r0, 0x4         ; |= 0x00000004
 *     0x80615D3C  stw    r0, 0x5fc(r4)
 *     0x80615D40  blr
 *
 * NO frame, NO callee, NO branch, NO indirect site, NO argument loaded from memory: ONE data
 * reference (`__GXData`, placed since AP-EX) and TWO rewrites of two words of the GX state block.
 *
 * **(RRRRR)/(YYYYY), THE WHOLE TRAP - AND THE BRIEF'S OWN FORMULA FELL INTO IT.** `rlwimi RA,RS,SH,MB,ME`
 * rotates RS left by SH and inserts bits MB..ME **of the ROTATED word** into RA. `rlwimi r0, r3, 4,
 * 25, 27` therefore writes
 *
 *     w = (w & ~0x00000070) | (rotl32(r3, 4) & 0x00000070) = (w & ~0x00000070) | ((r3 & 0x7) << 4)
 *
 * The mask's numbers 25..27 are **PPC (MSB-first) bit numbers**, so they mean value mask 0x70. A LEFT
 * rotate by 4 moves VALUE bit v to v+4, so destination value bits 6,5,4 come from source value bits
 * 2,1,0 - i.e. the source field is **r3's LOW THREE BITS** (PPC bits 29..31). Equivalently, in PPC
 * numbering a left rotate by SH moves source PPC bit n to PPC bit n-SH, so destination PPC 25..27
 * comes from source PPC **29..31**: the numbers ADD 4, they do not subtract.
 *
 * **AP-GX's record and this batch's own brief both wrote the subtraction** -
 * `(w & ~0x70) | ((r3 & 0x700) >> 4)`, "the source bits are r3's 21..23" - which is a different
 * function, and the layer's TWO-READING discipline is what caught it: the ORACLE below models the
 * instruction by its definition (`rotl32(sel,4) & 0x70`) and the probe first carried the FOLDED form
 * from the brief, and `port_code_check` printed differing rows (the captured tail began with lattice
 * patterns 6, 1, 2 and 3). `build/a24_mutations.py`'s M1 IS that first version, so the number is
 * measured rather than remembered: **20 of the 28 rows**. `tools/port_emit_pieces.py:1299` - the
 * emitter that renders the retail's own
 * instructions - uses the same definition (`tls_rotl32` then mask), and the retail's 71 callers settle
 * it a third time: **67 of the 67 with a literal pass 0 or 1** (`li r3, 0` x24, `li r3, 1` x43) and
 * **0 of the 67 pass anything outside 0..7** (`build/a24_callers_r3.py`). A field fed value bits 8..10
 * would need 0x100/0x200/0x400 at every call site and would make 0 and 1 indistinguishable - so the
 * brief's arithmetic was wrong, the address was never in doubt, and the body is the LOW-BITS insert.
 * The trap lesson is therefore sharper than (YYYYY) stated it: read the mnemonic by its definition,
 * and check the DERIVATION against the call sites, because a wrong fold is a plausible function.
 *
 * THE SECOND FIELD IS NOT A SHIFT AT ALL: `oris`/`ori` are two ORs into the word at `+0x5FC`, so the
 * body can only SET bits 24 and 2 and never clear them - and `0x01000004` written as a STORE would
 * be a different body on every row whose seed holds any other bit. The seed axis has one value for
 * which the OR is a NO-OP (`0xA5A5A5A5` already holds both bits), and that coincidence is a named
 * cell of the lattice, not an oversight.
 *
 * **THE NAME, DECIDED IN WRITING (trap (GGGGGG)).** Two tables disagree about this ADDRESS:
 *
 *     config/symbols.txt:14297  GXInitLightDistAttn = .text:0x80615D20; // size:0x24
 *     build/symbols.map        80615D20 00000024 fn_80615D20
 *
 * and the SDK's `GXInitLightDistAttn(lt_obj, ref_dist, ref_brightness, dist_func)` takes a light
 * object and TWO FLOATS. This body cannot be that function: it contains **no FPR access at all**
 * (no `lfs`, no `lfd`, no FP arithmetic - a float cannot arrive through a GPR), and the retail's own
 * 71 `bl` sites to this address (`build/a24_callers.py`, scanned out of `orig/main.dol` itself) put
 * a SMALL INTEGER in r3, with **0 of the 71** loading f1..f3 in the four words before the call -
 * `li r3, 1` at 0x805D8634 followed by `bl 0x80615D20` at 0x805D8638 is typical. So the ADDRESS is
 * not in doubt and the NAME is: **the layer keeps the tree's vocabulary** - the symbol stays
 * `GXInitLightDistAttn`, exactly as `runtime_clampDouble` keeps the tree's name against
 * `build/symbols.map`'s `fn_` name - and the honest statement of what the body DOES is the two
 * mechanisms above: a 3-bit field insert at `+0x254` from the argument's **low three bits**, plus a
 * 2-bit OR at `+0x5FC`. The canonical signature is `void GXInitLightDistAttn(u32 sel)`; the tree
 * declares it `(void)` and every call site is a `bl` inside an `asm` body, so those declarations are
 * INERT by `port_code_proto.py`'s definition.
 * ============================================================================================= */
void GXInitLightDistAttn(u32 sel) {
    u32 r0, r4;

    r4 = tls_be32_ld((const void *)&__GXData);                 /* lwz    r4, __GXData    @0x80615D20 */
    r0 = tls_be32_ld((const void *)(uintptr_t)(r4 + 0x254u));  /* lwz    r0, 0x254(r4)   @0x80615D24 */
    r0 = (r0 & ~0x00000070u) | ((sel & 0x00000007u) << 4u);    /* rlwimi r0,r3,4,25,27   @0x80615D28 */
    tls_be32_st((void *)(uintptr_t)(r4 + 0x254u), r0);         /* stw    r0, 0x254(r4)   @0x80615D2C */
    r0 = tls_be32_ld((const void *)(uintptr_t)(r4 + 0x5FCu));  /* lwz    r0, 0x5fc(r4)   @0x80615D30 */
    r0 |= 0x01000000u;                                         /* oris   r0, r0, 0x100   @0x80615D34 */
    r0 |= 0x00000004u;                                         /* ori    r0, r0, 0x4     @0x80615D38 */
    tls_be32_st((void *)(uintptr_t)(r4 + 0x5FCu), r0);         /* stw    r0, 0x5fc(r4)   @0x80615D3C */
    /*                                                              blr                   @0x80615D40 */
}

/* =============================================================================================
 * 5c.46 AP-GZ (BATCH 50): `fn_806159A0` - retail **0x806159A0**, `size:0x1C` = **28 B**, **7
 * instructions**, `src/GXLight.c:260`, the THIRD body in `port/code/gx_light.c`.
 *
 * THE FIRST BODY IN THE LAYER WHOSE ANSWER IS A COMPUTED FLOAT:
 *
 *     0x806159A0  fneg  f4, f1
 *     0x806159A4  fneg  f1, f2
 *     0x806159A8  fneg  f0, f3
 *     0x806159AC  stfs  f4, 52(r3)     ; obj+0x34 = -f1
 *     0x806159B0  stfs  f1, 56(r3)     ; obj+0x38 = -f2
 *     0x806159B4  stfs  f0, 60(r3)     ; obj+0x3C = -f3
 *     0x806159B8  blr
 *
 * NO frame, NO callee, NO branch, NO load, NO indirect site, **NO data reference**, so nothing is
 * placed for it and `port_body_price.py` reads 0/0/0. The object arrives in `r3` and the three floats
 * in `f1..f3`, so the canonical signature is `(void *obj, f32 a, f32 b, f32 c)`.
 *
 * **THE REGISTER SHUFFLE IS SCHEDULING, NOT SEMANTICS, AND THAT IS THE BODY'S ONE READING TRAP.**
 * The retail negates in the order `f4 <- -f1`, `f1 <- -f2`, `f0 <- -f3` (the second `fneg` overwrites
 * the register the first one read), and the stores name `f4`, `f1`, `f0` in that order at ASCENDING
 * displacements. A reader who matches the sequences positionally - first `fneg` to first `stfs`, so
 * "`-f1` goes to +0x34" - gets the same function here; a reader who matches the REGISTER NUMBERS
 * gets `-f1` at +0x34, `-f2` at +0x38, `-f3` at +0x3C. Both are right, and `build/a25_third.py`
 * derives the mapping from a REGISTER DATAFLOW (f4 is -f1, f4 goes to +0x34) rather than from the
 * order, which is what makes the two readings independent.
 *
 * **`fneg` IS A SIGN-BIT OPERATION, AND THE HOST'S `-a` WAS MEASURED TO BE THE SAME ONE.** MEASURED
 * (`build/a25_neg.c`, gcc -O1 -ffp-contract=off, all eight inputs printed): `-a` flips bit 31 and
 * nothing else for `+0.0` -> `0x80000000`, `-0.0` -> `0x00000000`, `+INF` -> `0xFF800000`, `-INF` ->
 * `0x7F800000`, a qNaN with payload 1 -> `0xFFC00001` (payload kept), the smallest denormal, AND an
 * sNaN -> `0xFF800001` (still signalling). The contrast measurement is in the same run: `0.0f - a`
 * answers `0x00000000` for `+0.0`, `0x7FC00001` for the qNaN - unchanged sign - and **QUIETENS the
 * sNaN** to `0x7FC00001`. So the transliteration writes `-a` (the definition), one mutation is
 * `0.0f - a` (the arithmetic reading, which the +0.0 and qNaN cells separate), and **an sNaN is still
 * not an admissible case input** - not because of this body but because the ORACLE's model converts
 * the argument to a double and back, which quietens it (AP-GW's (FFFFFF), re-measured here).
 * ============================================================================================= */
void fn_806159A0(void *obj, f32 a, f32 b, f32 c) {
    u8 *p = (u8 *)obj;
    tls_bef32_st(p + 0x34u, -a);   /* fneg f4, f1 ; stfs f4, 52(r3)   @0x806159A0, @0x806159AC */
    tls_bef32_st(p + 0x38u, -b);   /* fneg f1, f2 ; stfs f1, 56(r3)   @0x806159A4, @0x806159B0 */
    tls_bef32_st(p + 0x3Cu, -c);   /* fneg f0, f3 ; stfs f0, 60(r3)   @0x806159A8, @0x806159B4 */
                                   /* blr                              @0x806159B8 */
}
