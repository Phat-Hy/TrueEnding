/* =============================================================================================
 * 5c.46 AP-GP (BATCH 40): `fn_80607120` - retail **0x80607120**, `size:0x20` = **32 B**, **8
 * instructions**, `src/vi.c:3126`, now `port/code/vi.c`. NO frame, NO callee, NO indirect dispatch,
 * TWO `.sda21` data addresses (four sites). The LAST leaf under 40 B on `atn_Model_updateAnimation`'s
 * chain, and the first code-layer slice since AP-GM to move the data census (641 -> 642).
 *
 * THE BODY, exactly as the retail prints it (r13 = `_SDA_BASE_` 0x808856C0):
 *
 *     0x80607120  lwz   r0, -22556(r13)   ; lbl_8087FEA4   the LATCH
 *     0x80607124  cmpw  r0, r3            ; SIGNED word compare - but the only bit tested is EQ
 *     0x80607128  bclr  12, 2             ; beqlr           unchanged -> NOTHING HAPPENS
 *     0x8060712C  lwz   r0, -22568(r13)   ; lbl_8087FE98   the PENDING-BIT word
 *     0x80607130  stw   r3, -22556(r13)   ; latch := the new value
 *     0x80607134  ori   r0, r0, 0x0010    ; pending |= 0x10   <-- AN OR, NOT A STORE
 *     0x80607138  stw   r0, -22568(r13)
 *     0x8060713C  blr
 *
 * so it is a CHANGE-DETECTING ENQUEUE: if the requested value differs from the latched one, latch it
 * and raise request bit 0x10 in a shared pending-bit word. If it is unchanged, the body reads and
 * writes NOTHING - not even the pending bit.
 *
 * **THE WORD AT 0x8087FE98 IS A PENDING-BIT QUEUE, AND THAT IS MEASURED OFF THE RETAIL'S OWN OTHER
 * WRITERS, not inferred from this body** (see §49.1): five sibling sites OR a single bit into it -
 * `fn_80607230` sets 0x80 (`lbl_8087FE98 |= 0x80`), `fn_80607290` sets 0x02 at `vi.c:3211`, 0x04 at
 * `vi.c:3407` and 0x40 at `vi.c:3497`, and this body sets 0x10 - and `VIConfigure` in
 * `src/vi3in1.c:416..475` DRAINS it highest-bit-first:
 *
 *     lwz   r0, lbl_8087FE98 ; cntlzw r0, r0 ; subfic r0, r0, 0x1f ; slw r26, r29, r0
 *     ... dispatch on r26 (0x80/0x40/0x10/0x04/0x02 -> five VI setters) ...
 *     andc  r0, r0, r26 ; stw r0, lbl_8087FE98
 *
 * `cntlzw` + `subfic 0x1f` is "index of the highest set bit", so the word is a request REGISTER whose
 * bits are consumed one per iteration. **That is why `ori` and not `stw` matters beyond bit hygiene:
 * a store of 0x10 would DISCARD every request another function queued.** The case's seeds are taken
 * from those siblings (0x02|0x04|0x80 = 0x86) for exactly this reason - trap (WWWWW).
 *
 * **THE LATCH CANNOT BE SEEN BY ITS OWN FIELD**: the body always leaves `lbl_8087FEA4 == r3`, on the
 * taken path because it stores it and on the equal path because it was already equal. So the latch
 * word can only witness a DROPPED store, never the guard - and the guard's only witness is the
 * pending word. The batch states that rather than letting a passing `w=` stand in for both (the same
 * shape as AP-GO's `l`/`gr=` division of labour, and the reason the report prints the latch seed too).
 *
 * **WHO ELSE READS THE TWO WORDS**: `fn_80607100` (`vi.c:3115`) reads the latch and multiplies it by
 * 0x22 - an ARRAY STRIDE into the table at `lbl_807ABF68 + 0x154`, i.e. the latch is an index into a
 * 0x22-byte-record mode table; `fn_806071A0` reads `lbl_8087FEA0` and `lbl_8087FEAC`. That is the
 * evidence that the latch is a MODE SELECTOR, and it is why this batch refuses to name the body
 * `VISetXXX`: the map calls it `fn_80607120` (size 0x20) and "likely" is not evidence (AP-GN's rule).
 * ============================================================================================= */
#include "tls_platform.h"
#include "tls_guest_api.h"
#include "tls_be.h"

/* **THE PROTOTYPE RETURNS `u32` AND THE TREE RETURNS `void`.** The retail never writes r3 on either
 * path - `cmpw` does not, `lwz r0`/`ori r0` do not, and the two `stw`s store r3 and r0 - so r3 at
 * the `blr` is the ARGUMENT, unchanged. The layer's convention when a `void`-declared body leaves a
 * register the caller can read is the one AP-FR set for `fn_80099F74`/`fn_8009A018` (tree: `void`,
 * header: `u32`): declare the register the body actually leaves, and let `port_code_proto.py` say
 * how many tree declarations that contradicts (here: 2, both INERT - their call sites are inside the
 * `asm` bodies `port_split.py` removed). It is a compared field for free, and it catches a body that
 * reused r3 as a temp for the pending word before any memory word moves. */
u32 fn_80607120(u32 mode) {
    u32 r0, r3 = mode;

    r0 = tls_be32_ld((const void *)&lbl_8087FEA4);       /* lwz  r0, lbl_8087FEA4 @0x80607120 */
                                                         /* cmpw r0, r3           @0x80607124 */
    if (r0 == r3) return r3;                             /* bclr 12, 2 (beqlr)    @0x80607128 */
    r0 = tls_be32_ld((const void *)&lbl_8087FE98);       /* lwz  r0, lbl_8087FE98 @0x8060712C */
    tls_be32_st((void *)&lbl_8087FEA4, r3);              /* stw  r3, lbl_8087FEA4 @0x80607130 */
    r0 = r0 | 0x0010u;                                   /* ori  r0, r0, 0x0010   @0x80607134 */
    tls_be32_st((void *)&lbl_8087FE98, r0);              /* stw  r0, lbl_8087FE98 @0x80607138 */
    /*                                                              blr                    @0x8060713C */
    return r3;
}