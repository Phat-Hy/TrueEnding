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
#include "tls_be.h"              /* AP-FJ: the scratchpad the dcbz_l model zeroes lives at a guest
                                  * address, so the test reads it big-endian */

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

/* =============================================================================================
 * 5c.46 AP-FJ (BATCH 8): `fn_805ED2C0` - THE LOCKED-CACHE ENABLE, AND THE DECISION THAT WAS OWED
 * SINCE AP-FB.
 *
 * It has been REFUSED for four sessions with a one-line reason: "1 024 + 512 cache instructions over
 * the locked L1 scratchpad plus five SPR writes; `ppc_dcbz_l` maintains `locked_cache_valid/tag`,
 * sets `HID2[DCHERR]` on a second hit and can take a MACHINE CHECK". This batch pays it, and the
 * measurement that made it a DECISION rather than a body is what the RUNNER does with each
 * instruction - read out of the emitter's own output, not argued:
 *
 *   0x805ED2DC  dcbst     -> `ppc_fallback_instruction(ctx, 0x7C00186Cu, ...); return;`
 *                             i.e. recomp/replacements.c's handler, xo 54: `pc += 4` and NOTHING else
 *   0x805ED32C  mtdbat3l  -> the same fallback (an unknown SPR write: `pc += 4`, no state)
 *   0x805ED334  mtdbat3u  -> the same fallback
 *   0x805ED34C  dcbz_l    -> `ppc_dcbz_l(ctx, ea, 0x805ED34Cu)` - the REAL model (cpu.c:1027)
 *   0x805ED2E8  mfhid2    -> `ctx->gpr[4] = ctx->hid2;`
 *   0x805ED2F0  mthid2    -> `ctx->hid2 = ctx->gpr[4];`
 *   0x805ED2C0  mfmsr/mtmsr -> `ctx->msr` read and written
 *
 * So the accepted reference's `fn_805ED2C0` is: MSR[ME] set, 1 024 hint instructions that do nothing,
 * HID2 |= 0x100F0000, TWO BAT writes that do nothing, `isync`, and **512 `dcbz_l` that are modelled
 * exactly** - each one maintaining the 512-entry locked-cache tag array and zeroing 32 bytes of the
 * scratchpad at 0xE0000000. That is a body with ONE real part, and the port owes it.
 *
 * THE THREE PIECES, and where each one lives:
 *   1. the loop's hints (`dcbt`/`dcbst`) are `tls_platform_cache_touch` / `_block_store` - EMPTY
 *      calls, for the same reason `PPCSync`/`PPCIsync` are (a real call is a compiler barrier and
 *      the hardware hint has nothing to do on a coherent host), and because the RUNNER does not
 *      model `dcbst` either;
 *   2. the BAT writes are `tls_platform_set_dbat3l/3u` - modelled registers (2 words) rather than
 *      no-ops, because "the runner skips it" is a fact about the runner, not a reason to throw the
 *      guest's write away; nothing reads them yet and that is named where they are defined;
 *   3. the `dcbz_l` is `tls_platform_lc_dcbz_l` - cpu.c's `ppc_dcbz_l` transcribed, with the
 *      MACHINE CHECK a NAMED FATAL (tls_platform.h part 6), which the retail path cannot reach
 *      because `fn_805ED390` disables interrupts first.
 *
 * THE BODY'S OWN ASYMMETRY, recorded because a re-derivation normalises it: the first loop resets
 * `r3` by `lis` AFTER the HID2 write (there are twelve `nop`s in between), and the second loop
 * re-loads 0xE0000000 with its OWN `lis` rather than using the DBAT value still in r3. The `addi`
 * runs 512 times for 512 `dcbz_l` (the `bdnz` tests after it), so r3 ends at 0xE0004000.
 * ============================================================================================= */
void fn_805ED2C0(void) {
    u32 r3;
    u32 r4;
    u32 r5;
    u32 r6;
    u32 ctr;

    r5 = PPCMfmsr();                     /* mfmsr r5                   @0x805ED2C0 */
    r5 |= TLS_MSR_ME;                    /* ori r5, r5, 0x1000         @0x805ED2C4 */
    PPCMtmsr(r5);                        /* mtmsr r5                   @0x805ED2C8 */

    r3 = 0x80000000u;                    /* lis r3, 0x8000             @0x805ED2CC */
    ctr = 1024u;                         /* li r4, 1024 ; mtctr r4     @0x805ED2D0 */
    do {
        tls_platform_cache_touch(r3);    /* dcbt 0, r3                 @0x805ED2D8 */
        tls_platform_cache_block_store(r3); /* dcbst 0, r3             @0x805ED2DC */
        r3 += 32u;                       /* addi r3, r3, 32            @0x805ED2E0 */
    } while (--ctr != 0u);               /* bc 16, 0, touch_loop       @0x805ED2E4 */

    r4 = PPCMfhid2();                    /* mfhid2 r4                  @0x805ED2E8 */
    r4 |= 0x100F0000u;                   /* oris r4, r4, 0x100F (LCE | DCHEE | 3 more) @0x805ED2EC */
    PPCMthid2(r4);                       /* mthid2 r4                  @0x805ED2F0 */
    /* twelve `nop`s @0x805ED2F4-0x805ED320: the locked cache needs the HID2 write to settle before
     * the BAT is used. Nothing to emit - a nop is not a statement. */

    r3 = 0xE0000000u;                    /* lis r3, 0xE000             @0x805ED324 */
    r3 |= 0x0002u;                       /* ori r3, r3, 0x0002         @0x805ED328 */
    tls_platform_set_dbat3l(r3);         /* mtdbat3l r3                @0x805ED32C */
    r3 |= 0x01FEu;                       /* ori r3, r3, 0x01FE         @0x805ED330 */
    tls_platform_set_dbat3u(r3);         /* mtdbat3u r3                @0x805ED334 */
    PPCIsync();                          /* isync                      @0x805ED338 */

    r3 = 0xE0000000u;                    /* lis r3, 0xE000             @0x805ED33C */
    ctr = 512u;                          /* li r6, 512 ; mtctr r6      @0x805ED340 */
    r6 = 0u;                             /* li r6, 0                   @0x805ED348 */
    do {
        tls_platform_lc_dcbz_l(r6 + r3, 0x805ED34Cu);   /* dcbz_l r6, r3  @0x805ED34C */
        r3 += 32u;                       /* addi r3, r3, 32            @0x805ED350 */
    } while (--ctr != 0u);               /* bc 16, 0, zero_loop        @0x805ED354 */
    /* twelve `nop`s @0x805ED358-0x805ED384, then blr @0x805ED388. */
}
