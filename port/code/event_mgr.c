/* =============================================================================================
 * 5c.46 AP-FR (BATCH 16): `src/game_event_cutscene_mgr.c`'s two-load getter - `fn_80476130`,
 * 28 PPC bytes in `build/symbols.map` (0x1C, i.e. the map's size INCLUDES the four bytes of
 * alignment padding after the body: the body is 6 instructions = 24 B), retail 0x80476130, a d2
 * leaf of `atn_Model_updateMatrices`'s closure.
 *
 *     soft:
 *     80476130  lwz    r3, 4(r3)          r3 = self->[4]
 *     80476134  cmpwi  r3, 0
 *     80476138  bc     12, 2, 0x80476144  <- `beq` (BO=12 BI=2 is the EQUAL form, AP-FG trap (II))
 *     8047613C  lwz    r3, 108(r3)        r3 = r3->[0x6c]
 *     80476140  blr
 *     80476144  li     r3, 0              the null arm
 *     80476148  blr
 *
 * It is `return self->[4] ? self->[4]->[0x6c] : 0;` and nothing else - the whole body is the NULL
 * GUARD plus the one offset, which is why the case set's whole job is to reach BOTH arms and to
 * pin the offset: `+0x6c` and not `+0x68`, and a `self->[4]` that is a WORD (a guest pointer), not
 * a host one.
 *
 * WHAT THE CASE SET MUST NOT DO: poison `self->[4]`. A poisoned pointer field is a WILD READ, not
 * a failure - AP-FN trap (RR) measured a hang from exactly that - so the generator drives the field
 * as either 0 or the address of a real scratch block whose +0x6c is a distinctive word, and the
 * "no other word is read" property is proved by the compared window being the target block, not by
 * a garbage pointer.
 *
 * `port_chain.py fn_80476130` reads 0 bodies to write; the tree declares it `void fn_80476130(void);`
 * (`src/game_event_cutscene_mgr.c:80`) and never calls it from C - its only callers are `asm` bodies
 * - so the ONE slot comes from the instruction stream (`r3` in, `r3` out) and the prototype is
 * `u32 fn_80476130(const void* self)`.
 * ============================================================================================= */

#include "tls_guest_api.h"
#include "tls_be.h"

u32 fn_80476130(const void* self_) {
    const u8* self = (const u8*)self_;
    u32 r3;

    r3 = tls_be32_ld(self + 0x4u);                  /* lwz r3, 4(r3)      @0x80476130 */
    if (r3 == 0u)                                   /* cmpwi r3, 0 ; beq  @0x80476134 */
        return 0u;                                  /* li r3, 0           @0x80476144 */
    return tls_be32_ld((const void*)(uintptr_t)(r3 + 0x6cu));   /* lwz r3, 108(r3) @0x8047613C */
}
