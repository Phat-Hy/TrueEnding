/* =============================================================================================
 * 5c.46 AP-FI (BATCH 7): THE HID0 TRIO - a DECISION, not a transliteration, and the reason it is
 * three bodies and a new instrument rather than three bodies and the comparison.
 *
 * `DCEnable` (20 B), `ICEnable` (20 B) and `ICFlashInvalidate` (16 B) are on the BOOT PATH at layer
 * 3 (`__OSCacheInit` calls them), they are **56 PPC bytes between them**, and they have been REFUSED
 * since AP-FC with the same sentence: "the chunks render `mfhid0`/`mthid0` as
 * `ppc_fallback_instruction`, a NO-OP, so the reference writes nothing while the hardware writes
 * HID0; the port must decide which side it is on."
 *
 * =============================================================================================
 * THE MEASUREMENT THAT SETTLES IT, and it is WORSE for the reference than "writes nothing".
 *
 *   chunk_0378_text1_805EC1C0.c, at `label_805ED140`:
 *       // 805ED140: sync          -> ppc_memory_fence();
 *       // 805ED144: mfhid0   r3   -> ppc_fallback_instruction(ctx, 0x7C70FAA6u, 0x805ED144u); return;
 *       // 805ED148: ori     r3, r3, 0x4000
 *       // 805ED14C: mthid0  r3   -> ppc_fallback_instruction(ctx, 0x7C70FBA6u, 0x805ED14Cu); return;
 *
 * `ppc_fallback_instruction` does not merely skip the SPR write - it **RETURNS from the block**. So
 * the reference's `DCEnable` is `ppc_memory_fence(); (fallback); return;`: it never executes the
 * `ori` either, and `gpr[3]` is unchanged when it returns. **The reference is not a model of these
 * three functions at all; it is a model of the disassembler giving up twice.**
 *
 * =============================================================================================
 * THE DECISION: THE PORT IS ON THE HARDWARE'S SIDE, AND ITS PROOF MUST BE A DIFFERENT INSTRUMENT.
 *
 * The port writes HID0. That is not a guess about what the game meant - it is the only reading under
 * which the functions do anything at all, and it is what makes `s_hid0` a real register instead of a
 * constant 0 (the platform model's own note: "a cache-enable routine that reads HID0 == 0 concludes
 * the cache is off and enables it, which is the correct conclusion for a port whose memory is
 * coherent and whose caches are the host's").
 *
 * **AND THAT MAKES `port_code_check.py`'s 2 048-case comparison the WRONG INSTRUMENT FOR THEM, which
 * is the real content of this batch.** The comparison's rule is "the port agrees with the reference
 * model". Here the reference model is `return;`, so agreement would mean the port ALSO writes
 * nothing - i.e. agreement is the defect. An oracle arm for these three kinds would have to model
 * the hardware instead of the reference, and then the comparison would assert nothing about either.
 * So they get **no case kind**, and their proof is `port/code/code_test.c`'s `test_hid0_trio()`:
 * a direct statement of each body's effect on the modelled register, of the three bit positions,
 * and of idempotence. **A body whose reference is a no-op cannot be proven by a comparison against
 * that reference; it needs a statement of intent, and this is where it lives.**
 *
 * THE BITS, from the `ori` immediates in the retail text (they are the specification):
 *   DCEnable          ori r3, r3, 0x4000   -> HID0[17] DCE   (data cache enable)
 *   ICEnable          ori r3, r3, 0x8000   -> HID0[16] ICE   (instruction cache enable)
 *   ICFlashInvalidate ori r3, r3, 0x0800   -> HID0[20] ICFI  (instruction cache flash invalidate)
 * and the two barriers are the first instruction of `DCEnable` (`sync`) and of `ICEnable` (`isync`).
 * ============================================================================================= */

#include "tls_platform.h"        /* PPCMfhid0 / PPCMthid0 / PPCSync / PPCIsync, and the reason they
                                  * are the layer's own dependencies rather than the census's */
#include "tls_guest_api.h"       /* the ONE prototype table */

/* ---------------------------------------------------------------------------------------------
 * void DCEnable(void)   -- 20 PPC bytes, 5 instructions, retail 0x805ED140
 *
 *   sync                     the data cache is about to be touched: order the accesses first
 *   mfhid0 r3                r3 = HID0
 *   ori    r3, r3, 0x4000    HID0[17] = DCE
 *   mthid0 r3                HID0 = r3
 *   blr
 *
 * A READ-MODIFY-WRITE, not a store of a constant: the body preserves every other HID0 bit, which is
 * what `ori` after `mfspr` means. A port that stored `0x4000` outright would clear the guest's other
 * cache bits (DCFI, SLEEP, ...) and the test below catches exactly that by setting an unrelated bit
 * first.
 * ------------------------------------------------------------------------------------------- */
void DCEnable(void) {
    PPCSync();                       /* sync                     @0x805ED140 */
    {
        u32 r3 = PPCMfhid0();        /* mfhid0 r3                @0x805ED144 */
        r3 |= 0x4000u;               /* ori r3, r3, 0x4000       @0x805ED148 */
        PPCMthid0(r3);               /* mthid0 r3                @0x805ED14C */
    }
}

/* ---------------------------------------------------------------------------------------------
 * void ICEnable(void)   -- 20 PPC bytes, 5 instructions, retail 0x805ED2A0
 *
 *   isync                    discard anything the instruction prefetch has already taken
 *   mfhid0 r3
 *   ori    r3, r3, 0x8000    HID0[16] = ICE
 *   mthid0 r3
 *   blr
 * ------------------------------------------------------------------------------------------- */
void ICEnable(void) {
    PPCIsync();                      /* isync                    @0x805ED2A0 */
    {
        u32 r3 = PPCMfhid0();        /* mfhid0 r3                @0x805ED2A4 */
        r3 |= 0x8000u;               /* ori r3, r3, 0x8000       @0x805ED2A8 */
        PPCMthid0(r3);               /* mthid0 r3                @0x805ED2AC */
    }
}

/* ---------------------------------------------------------------------------------------------
 * void ICFlashInvalidate(void)   -- 16 PPC bytes, 4 instructions, retail 0x805ED290
 *
 *   mfhid0 r3
 *   ori    r3, r3, 0x0800    HID0[20] = ICFI
 *   mthid0 r3
 *   blr
 *
 * NO BARRIER, and that asymmetry is the body's: `ICEnable` needs the `isync` BEFORE it reads HID0,
 * `ICFlashInvalidate` has none. It is the kind of difference a "reasonable" re-derivation smooths
 * away, so it is stated here and checked by the test's instruction-order claim rather than by eye.
 * ------------------------------------------------------------------------------------------- */
void ICFlashInvalidate(void) {
    u32 r3 = PPCMfhid0();            /* mfhid0 r3                @0x805ED290 */
    r3 |= 0x0800u;                   /* ori r3, r3, 0x0800       @0x805ED294 */
    PPCMthid0(r3);                   /* mthid0 r3                @0x805ED298 */
}
