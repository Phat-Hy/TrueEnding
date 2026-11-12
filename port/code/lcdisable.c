/* =============================================================================================
 * 5c.46 AP-GL (BATCH 36): `LCDisable` - retail **0x805ED3D0**, `size:0x28` = 40 B, **10
 * instructions**, `src/OSCache.c:207`, and the SMALLEST body this layer has landed by every measure:
 * NO direct callees, NO indirect dispatch, NO frame, NO data reference, and one closure.
 *
 * WHAT IT DOES, in ten words: it walks the LOCKED CACHE - 512 blocks of 32 bytes, i.e. the whole
 * 16 KiB the tag array covers - issuing one `dcbi` per block, and then clears HID2's LCE bit.
 *
 *     r3 = 0xE0000000            ; lis r3, -8192 - the immediate is the SIGNED 16-bit -8192 = 0xE000
 *                                ; and lis puts it in the HIGH half, so r3 = 0xE0000000 exactly -
 *                                ; NOT its sign extension 0xFFFFE000. **THE THIRD READING CAUGHT THIS**:
 *                                ; the first version of this file wrote 0xFFFFE000, and sm_diff
 *                                ; could not see it because the OPERAND TEXT is -8192 either way.
 *     r4 = 512 ; ctr = r4        ; the block count
 *     loop: dcbi 0, r3 ; r3 += 32 ; bdnz loop
 *     r4 = mfhid2 ; r4 = rlwinm r4, r4, 0, 4, 2 ; mthid2 r4
 *
 * **THE `rlwinm` MASK WRAPS AND THAT IS THE WHOLE FUNCTION**: MB = 4 and ME = 2 with MB > ME means the
 * kept bits are 4..31 AND 0..2 - so exactly ONE bit is cleared, MSB-numbered bit 3, which is
 * `TLS_HID2_LCE` (0x10000000). A re-derivation that reads it as "clear bits 2..4" clears three bits
 * and would disable the FPU and one DMA bit as well.
 *
 * **`dcbi` IS MODELLED, AND THAT IS THIS BATCH'S PLATFORM PIECE**: `tls_platform_lc_dcbi(ea)` clears
 * that block's valid bit and tag in AP-GC's locked-cache arrays (`s_lc_valid`/`s_lc_tag`), and counts
 * the calls. The DMA engine and this body therefore agree about the same 512 slots - the transfer
 * fills them, this body empties them - and the count is the case's structural observable, because 512
 * and 511 are indistinguishable in the ARRAY (both leave it empty).
 *
 * NO FRAME AND NO LR MODELLING: the body has no `stwu`, no `mflr`, no `blr` prologue/epilogue - it is
 * ten straight-line instructions and a `blr` - so there is nothing to model and nothing to declare.
 * ============================================================================================= */
#include "tls_platform.h"
#include "tls_guest_api.h"
#include "tls_be.h"

void LCDisable(void) {
    u32 r3, r4, ctr;

    r3 = 0xE0000000u;                                    /* lis  r3, -8192        @0x805ED3D0 */
    r4 = 512u;                                           /* li   r4, 512          @0x805ED3D4 */
    ctr = r4;                                            /* mtctr r4              @0x805ED3D8 */
    do {
        tls_platform_lc_dcbi(r3);                        /* dcbi 0, r3            @0x805ED3DC */
        r3 = r3 + 32u;                                   /* addi r3, r3, 32       @0x805ED3E0 */
    } while (--ctr != 0u);                               /* bdnz 0x805ED3DC       @0x805ED3E4 */
    r4 = PPCMfhid2();                                    /* mfhid2 r4             @0x805ED3E8 */
    r4 = r4 & ~TLS_HID2_LCE;                             /* rlwinm r4,r4,0,4,2    @0x805ED3EC */
    PPCMthid2(r4);                                       /* mthid2 r4             @0x805ED3F0 */
    /*                                                              blr                    @0x805ED3F4 */
}
