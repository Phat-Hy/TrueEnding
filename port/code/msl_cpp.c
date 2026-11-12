/* =============================================================================================
 * 5c.46 AP-GK (BATCH 35): `msl_releaseRefCount` - retail **0x806952C4**, `size:0x78` = 120 B,
 * **30 instructions**, `src/msl_cpp.c`, and the LAST blocker `port_boot_order.py` named on
 * `atn_Model_updateAnimation`'s chain (0.292 %, the largest single item left).
 *
 * WHAT IT IS: MSL's reference-count release, and its whole observable is TWO COUNTERS AND TWO
 * DISPATCHES. The object carries a vtable pointer at +0, a SECONDARY count at +4 and a PRIMARY count
 * at +8. The body decrements +4 and, only if it reached ZERO, calls vtable slot 4
 * (`*(*(self) + 0x10)`) with the object as its first argument; then decrements +8 and, only if THAT
 * reached zero (and `self` is non-null), calls vtable slot 2 (`*(*(self) + 8)`) with
 * `(self, 1)` - the destructor shape.
 *
 * **THE TWO GUARDS ARE INDEPENDENT AND THE CASE DRIVES THEM APART.** The first dispatch happens iff
 * `*(u32*)(self+4)` was 1 and the second iff `*(u32*)(self+8)` was 1, so the case's ROW BITS plant
 * those two counters at 1 or 2 and a single bit can never stand for both (trap (UUUU)'s family: two
 * guards driven from one bit is a case hole).
 *
 * **THE TWO VTABLE WORDS ARE THE CASE'S TOO.** `r12` is loaded from `*(u32*)self` and then from
 * `+0x10` (slot 4) or `+8` (slot 2), so a case that plants a ZERO in either slot makes the body SKIP
 * that dispatch - which is what the `cmpwi r12, 0` / `beq` at 0x8069530C is for. The `cmpwi r31, 0`
 * at 0x80695308 is the compiler's `if (this)` after the decrement and is DEAD here: r31 came from r3
 * and is never written, so the only way it is 0 is a null `this`, which the +4 store above would
 * already have faulted on. It is transcribed, cited, and NOT DRIVEN (trap (MMM)).
 *
 * **THE TWO `bctrl` SITES ARE THE CASE'S INDIRECT DISPATCH**, and both go through
 * `tls_guest_call5` - the port's one door to a guest function pointer - so the shared recording stub
 * sees them and the report's log is the STRUCTURAL observable. Their argument registers are the
 * retail's: at 0x806952F4 the call's r3 is still the ARGUMENT (`r3` has not been written since the
 * entry) and r4/r5 are the caller's leftovers, which both models declare 0; at 0x80695324 r3 = r31
 * and r4 = 1 are the retail's own two instructions.
 *
 * THE FRAME IS NOT MODELLED (AP-FJ/AP-FK): `stwu r1,-0x10(r1)` saves r31 and LR and nothing is handed
 * to a callee as an address. The saved LR is DECLARED 0 - no C body calls this function - and the
 * saved r31 is DECLARED 0 for the same reason `main`'s 18 registers are.
 * ============================================================================================= */
#include "tls_platform.h"
#include "tls_guest_api.h"
#include "tls_guest_call.h"
#include "tls_be.h"

#define MSL_R1   (TLS_GUEST_CODE_FRAME + 0x7000u)
#define MSL_LR   0u

void msl_releaseRefCount(void *p) {
    u32 r1 = MSL_R1 - 0x10u;                             /* stwu r1, -16(r1)      @0x806952C4 */
    u32 r0, r3, r4, r5, r12;
    u32 r31 = 0u;                                        /* the saved register, DECLARED 0 */

    r0 = MSL_LR;                                         /* mflr r0               @0x806952C8 */
    tls_be32_st((void *)(uintptr_t)(r1 + 0x14u), r0);    /* stw  r0, 20(r1)       @0x806952CC */
    tls_be32_st((void *)(uintptr_t)(r1 + 0x0Cu), r31);   /* stw  r31, 12(r1)      @0x806952D0 */
    r31 = (u32)(uintptr_t)p;                             /* or   r31, r3, r3      @0x806952D4 */
    r3 = r31;                                            /* (r3 is still the argument)       */
    r0 = tls_be32_ld((const void *)(uintptr_t)(r3 + 0x04u));    /* lwz  r0, 4(r3)  @0x806952D8 */
    r0 = r0 - 1u;                                        /* addic. r0, r0, -1     @0x806952DC */
    tls_be32_st((void *)(uintptr_t)(r3 + 0x04u), r0);    /* stw  r0, 4(r3)        @0x806952E0 */
    if (r0 != 0u) goto l_end;                            /* bc 4,2 (bne)          @0x806952E4 */
    r12 = tls_be32_ld((const void *)(uintptr_t)r3);      /* lwz  r12, 0(r3)       @0x806952E8 */
    r12 = tls_be32_ld((const void *)(uintptr_t)(r12 + 0x10u)); /* lwz r12, 16(r12) @0x806952EC */
    r4 = 0u;                                             /* (the caller's leftover, declared 0) */
    r5 = 0u;                                             /* (the caller's leftover, declared 0) */
    (void)tls_guest_call5(r12, r3, r4, r5, 0u, 0u);      /* mtctr r12 ; bctrl     @0x806952F0 @0x806952F4 */
    r0 = tls_be32_ld((const void *)(uintptr_t)(r31 + 0x08u));   /* lwz  r0, 8(r31) @0x806952F8 */
    r0 = r0 - 1u;                                        /* addic. r0, r0, -1     @0x806952FC */
    tls_be32_st((void *)(uintptr_t)(r31 + 0x08u), r0);   /* stw  r0, 8(r31)       @0x80695300 */
    if (r0 != 0u) goto l_end;                            /* bc 4,2 (bne)          @0x80695304 */
    if (r31 == 0u) goto l_end;                           /* cmpwi r31, 0 ; bc 12,2 @0x80695308 @0x8069530C */
    r12 = tls_be32_ld((const void *)(uintptr_t)r31);     /* lwz  r12, 0(r31)      @0x80695310 */
    r3 = r31;                                            /* or   r3, r31, r31     @0x80695314 */
    r4 = 1u;                                             /* li   r4, 1            @0x80695318 */
    r12 = tls_be32_ld((const void *)(uintptr_t)(r12 + 0x08u)); /* lwz r12, 8(r12)  @0x8069531C */
    (void)tls_guest_call5(r12, r3, r4, 0u, 0u, 0u);      /* mtctr r12 ; bctrl     @0x80695320 @0x80695324 */

l_end:
    r0 = tls_be32_ld((const void *)(uintptr_t)(r1 + 0x14u)); /* lwz r0, 20(r1)    @0x80695328 */
    r31 = tls_be32_ld((const void *)(uintptr_t)(r1 + 0x0Cu)); /* lwz r31, 12(r1)  @0x8069532C */
    (void)r0;                                            /* mtlr r0               @0x80695330 */
    r1 = r1 + 0x10u;                                     /* addi r1, r1, 16       @0x80695334 */
    (void)r1;                                            /* blr                   @0x80695338 */
}
