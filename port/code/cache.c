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


/* =============================================================================================
 * 5c.46 AP-FR (BATCH 16): `DCZeroRange` - 44 PPC bytes, 11 instructions, retail 0x805ED220, a d1
 * leaf of `atn_Model_updateMatrices`'s closure. `src/OSCache.c:93`.
 *
 * `DCFlushRangeNoSync`/`fn_805ED1C0`/`DCZeroRange` are the SAME LOOP with a different cache
 * instruction, and only one of the three has a reference model - so the SHAPE is quoted once, from
 * the one that is being landed:
 *
 *   soft:
 *     805ED220  cmplwi  r4, 0
 *     805ED224  bclr    4, 1              <- `blelr`: a count of 0 returns, and it is an UNSIGNED
 *                                            compare, so "negative" is not a reachable state
 *     805ED228  rlwinm  r5, r3, 0, 27, 31 r5 = addr & 31  (the offset INSIDE the 32-byte block)
 *     805ED22C  add     r4, r4, r5
 *     805ED230  addi    r4, r4, 31
 *     805ED234  rlwinm  r4, r4, 27, 5, 31 r4 = r4 >> 5    (the block COUNT, first block rounded in)
 *     805ED238  mtctr   r4
 *   loop:
 *     805ED23C  dcbz    0, r3
 *     805ED240  addi    r3, r3, 32
 *     805ED244  bc      16, 0, loop       <- `bdnz`: the loop is a DO-WHILE
 *     805ED248  blr
 *
 * THREE PROPERTIES, and none of them is visible in a "zero nBytes bytes" summary:
 *
 *   1. `dcbz` ALIGNS DOWN. It zeroes the 32-byte block that CONTAINS `addr`, which is why the count
 *      adds `addr & 31` before rounding up: an unaligned call zeroes the bytes BEFORE `addr` as
 *      well as the span. A case set that only drives ALIGNED pointers cannot see the two halves of
 *      that idiom, so the generator here draws the offset 0, 1, 4, 8, 16, 24, 31 and the compared
 *      window is the whole scratch block, not `[addr, addr+nBytes)`.
 *   2. THE LOOP IS A DO-WHILE, so the only thing keeping count 0 from walking 2^32 blocks is the
 *      EARLY RETURN - and the count can still be 0 WITH nBytes != 0 when the sum wraps
 *      (`nBytes` near 0xFFFFFFFF). Derived, not driven: this is the same class as `fn_80099F74`'s
 *      count and the OPPOSITE of `fn_8009A490`'s test-first loop.
 *   3. THE COUNT IS 27 BITS (`rlwinm ..., 27, 5, 31` = `>> 5` with the top five bits cleared), so a
 *      wrapped sum is truncated rather than walked: the two arms of that break are a differing
 *      block count, not a fault.
 *
 * THE `dcbz` MODEL. There is no `ppc_dcbz` in `cpu.c` - the chunk's own renderer inlines it
 * (`build/recomp/generated/chunks/chunk_0378_text1_805EC1C0.c`'s `label_805ED23C`):
 *
 *     u32 ea = ctx->gpr[3]; ea &= ~31u;
 *     for (u32 i = 0; i < 32; i += 4) mem_write32(ctx, ea + i, 0);
 *
 * so the reference is the 32-byte aligned zeroing at the GUEST address, and `tls_dcbz32` below is
 * that same four-line model on the port's side (MEM1 is mapped at its guest address, so the store
 * is a real guest write; the oracle's `o_dcbz32` is the `mem_write32` form, and the comparison is
 * what keeps the two honest).
 * ============================================================================================= */
static void tls_dcbz32(u32 ea) {
    u32 base = ea & ~31u;                /* dcbz: ea &= ~31 - IT ALIGNS DOWN */
    u32 i;
    for (i = 0u; i < 32u; i += 4u)
        tls_be32_st((void*)(uintptr_t)(base + i), 0u);
}

void DCZeroRange(void* addr_, u32 nBytes) {
    u32 addr = (u32)(uintptr_t)addr_;
    u32 ctr;

    if (nBytes == 0u)                    /* cmplwi r4, 0 ; blelr       @0x805ED220 */
        return;
    addr &= 0xFFFFFFFFu;
    ctr = (nBytes + (addr & 31u) + 31u) >> 5;    /* clrlwi / add / addi / srwi @0x805ED228 */
    do {
        tls_dcbz32(addr);                /* dcbz 0, r3                 @0x805ED23C */
        addr += 32u;                     /* addi r3, r3, 32            @0x805ED240 */
    } while ((ctr -= 1u) != 0u);         /* bc 16, 0, loop = bdnz      @0x805ED244 */
}


/* =============================================================================================
 * 5c.46 AP-FS (BATCH 17): `fn_805ED5A0` - 20 PPC bytes, 5 instructions, retail 0x805ED5A0,
 * `src/OSCache.c:282`. It is the ONLY body in `atn_Model_updateMatrices`'s closure that both
 * `fn_8009A0F8` and `fn_8009A2C0` need, which is why it is landed before either of them.
 *
 *     soft:
 *     805ED5A0  mfhid2   r4
 *     805ED5A4  rlwinm   r4, r4, 8, 28, 31   <- the assembler's `extrwi r4, r4, 4, 4`
 *     805ED5A8  cmpw     r4, r3              <- SIGNED
 *     805ED5AC  bc       12, 1, 0x805ED5A0   <- `bgt`: loop while r4 > len
 *     805ED5B0  blr
 *
 * It SPINS until the DMA queue is short enough. **THE TWO READINGS ARE THE SAME INSTRUCTION
 * SPELLED TWO WAYS, AND THE ARITHMETIC IS THE PROOF**: `extrwi rA,rS,nb,sh` is
 * `rlwinm rA,rS,sh+nb,32-nb,31`, so `extrwi r4,r4,4,4` is `rlwinm r4,r4,8,28,31` - which is exactly
 * what the retail word decodes to. That rotate puts HID2's bits **20..23** (the DMA queue length,
 * `DMAQL`) into the LOW nibble, i.e. `r4 = (HID2 >> 8) & 0xF`.
 *
 * **THE LOOP CANNOT TERMINATE ON ITS OWN IN A MODEL** and that is the interesting part: it re-reads
 * HID2 every iteration and nothing inside it writes HID2, so `DMAQL > len` is a PERMANENT
 * condition - the retail relies on a DMA engine draining the queue asynchronously, which no
 * transcription of the GUEST can do. Two consequences, both stated rather than papered over:
 *
 *   1. the case set drives `len >= DMAQL` only, where the body makes exactly ONE pass and returns.
 *      Driving `DMAQL > len` would hang the harness (AP-FR trap (JJJ)'s family: a hang is worse
 *      than a failure), and it is DERIVED here instead;
 *   2. `cmpw` is SIGNED, so `len = 0x80000000` is NEGATIVE and `DMAQL > (s32)len` holds for every
 *      queue length including 0 - i.e. a `len` with the top bit set never exits even on empty
 *      hardware. Derived, not driven.
 *
 * The case publishes the MODEL STATE (`HID2` before and after) into guest words, which is this
 * layer's rule for a body whose subject is a register rather than memory (§17.4).
 * ============================================================================================= */
void fn_805ED5A0(u32 len) {
    u32 r4;
    do {
        r4 = PPCMfhid2();                /* mfhid2 r4                  @0x805ED5A0 */
        r4 = (r4 >> 8) & 0x0Fu;          /* rlwinm r4, r4, 8, 28, 31   @0x805ED5A4 */
    } while ((s32)r4 > (s32)len);        /* cmpw r4, len ; bgt         @0x805ED5A8 */
}
