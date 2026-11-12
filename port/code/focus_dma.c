/* =============================================================================================
 * 5c.46 AP-GC (BATCH 27): `fn_805ED460` FOR THE TWO CODE HARNESSES - and ONLY for them.
 *
 * `src/OSCache.c:248` is the tree's own COMPILED body (so it is not one of the 165: the layer calls
 * it, it does not have to write it), 0x805ED460..0x805ED494:
 *
 *     u32 fn_805ED460(void* dest, void* src, u32 nBytes) {
 *         u32 blocks = (nBytes + 31) >> 5;          <- 32 BYTES PER BLOCK, arbitrated here
 *         u32 count  = (blocks + 127) >> 7;         <- 128 BLOCKS PER TRANSFER, arbitrated here
 *         while (blocks != 0) {
 *             if (blocks < 128) { fn_805ED400(dest, src, blocks); blocks = 0; }
 *             else { fn_805ED400(dest, src, 0);     <- 0 IS 128, arbitrated here
 *                    blocks -= 128; dest += 0x1000; src += 0x1000; }
 *         }
 *         return count;                             <- the queue length the caller then waits for
 *     }
 *
 * THE THREE CONSTANTS THE AP-GC MODEL RESTS ON ARE ALL IN THIS ONE BODY, which is why it is a THIRD
 * READING of them and not a restatement of the transfer: 32 bytes per block, 128 blocks per run, and
 * `0` meaning 128 (`dest`/`src` step by `0x1000` = 128 * 32 on exactly that path). **A run is never
 * handed a count of 128 or more**, so the retail never reaches the field's truncation - that is
 * DERIVED from the two `rlwinm` masks and is driven only by the case set.
 *
 * WHY THIS FILE EXISTS, AND WHY IT IS NOT PART OF THE NATIVE BUILD. AP-FW put this transcription in
 * `port/platform/test_guest_stubs.c`, and trap (YYY) is why: that file is linked into all three
 * harnesses, and `platform_test`/`boot_test` link `port/platform` and NOTHING from `port/code`, so a
 * stand-in there cannot call `fn_805ED400`. That was correct while the DMA moved no bytes - the
 * stand-in only had to return the queue length. Now it must move them, and there were three ways to
 * get that: duplicate the register encoding in the platform (a THIRD copy of the semantics), leave
 * the harnesses reading whatever the case seeded while the oracle moved bytes (a silent split), or
 * put the transcription where its callee lives. This is the third.
 *
 * **THE NATIVE BUILD DOES NOT USE THIS FILE, AND IT DOES NOT NEED TO.** `tools/port_native_link.py`
 * links the 990 transformed objects, so `fn_805ED460` comes from the tree's own `OSCache.o` - the
 * real body - and ITS callee is the port's landed `fn_805ED400`, which reaches the engine. Measured
 * the other way round first: with this definition inside `port/code/cache.c` the native link failed
 * with `multiple definition of 'fn_805ED460'; ... OSCache.o first defined here`. That is a GOOD
 * failure - it says the tree already has the body - and it is why the file is on the native link's
 * skip list rather than why the call was avoided.
 * ============================================================================================= */
u32 fn_805ED460(void* dest, void* src, u32 nBytes) {
    u32 blocks = (nBytes + 31u) >> 5;             /* addi r0, r5, 31 ; srwi r0, r0, 5            */
    u32 count = (blocks + 127u) >> 7;             /* addi r3, r0, 127 ; srwi r3, r3, 7           */
    while (blocks != 0u) {                        /* cmpwi r0, 0 ; bc 12,2 (beq)                 */
        if (blocks < 128u) {
            fn_805ED400(dest, src, blocks);
            blocks = 0u;
        } else {
            fn_805ED400(dest, src, 0u);           /* 0 IS 128                                     */
            blocks -= 128u;
            dest = (void*)(uintptr_t)((u32)(uintptr_t)dest + 0x1000u);
            src  = (void*)(uintptr_t)((u32)(uintptr_t)src  + 0x1000u);
        }
    }
    return count;
}
