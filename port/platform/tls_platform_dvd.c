/* =============================================================================================
 * 5c.46 AP-EZ: `__DVDClearWaitingQueue` - the one `__*` symbol that is neither an intrinsic nor an
 * alarm/mutex helper. Its PowerPC body is `asm` in `src/dvdqueue.c`, a COMPILED unit (AP-EZ's
 * provenance group A), so the body is on disk and this is a transcription, not a reimplementation.
 *
 * Every store of the asm, in order:
 *     lis r6, WaitingQueue_807D1030@ha ; addi r6, r6, @l
 *     stw r6, 0(r6)  ; stw r6, 4(r6)              -> node0.next = node0.prev = &node0
 *     addi r5, r6, 0x8 ; stw r5, 0(r5) ; stw r5, 4(r5)
 *     addi r4, r6, 0x10 ; stw r4, 0(r4) ; stw r4, 4(r4)
 *     addi r3, r6, 0x18 ; stw r3, 0(r3) ; stw r3, 4(r3)
 *     blr
 * i.e. four self-linked list heads at 0x807D1030, one per DVD priority. `WaitingQueue_807D1030` is
 * a guest DATA symbol whose NAME carries its address, so `tools/port_defsym.py` places it at
 * 0x807D1030 like the other 342 - the layer does not invent a private array, because the guest's
 * own queue is what `fn_805FF530`/`fn_805FF6A0` link into.
 * ============================================================================================= */
#include "tls_platform.h"

void __DVDClearWaitingQueue(void) {
    u32* q = WaitingQueue_807D1030;
    int i;
    tls_platform_require_mem1("__DVDClearWaitingQueue");
    for (i = 0; i < 4; ++i) {
        u32* head = q + i * 2;      /* the asm's +0x0, +0x8, +0x10, +0x18 */
        head[0] = (u32)(uintptr_t)head;
        head[1] = (u32)(uintptr_t)head;
    }
}
