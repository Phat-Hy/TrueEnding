/* =============================================================================================
 * 5c.46 AP-GE (BATCH 29): THE ENTRY CHAIN, SECOND HALF - `__init_user` AND `__init_cpp`.
 *
 * These are the last two bodies between `OSInit` and the game's `main`, and they are the ONLY two
 * on the retail entry chain that this layer can pay: both live in ONE unit (`src/init_user.c`), both
 * are inside that unit, and `__init_cpp`'s whole input is the `.ctors` table in the DOL's data2
 * section. Retail addresses 0x805F88C0 (32 B, 8 instructions) and 0x805F88E0 (72 B, 18).
 *
 * WHY THIS UNIT IS EXCLUDED FROM THE TRANSFORM, AND WHY IT IS SAFE TO DEFINE HERE. AP-GD put
 * `init_user.c` in `port/exclude.txt` because it exports exactly one external symbol - `exit` - and
 * that body SHADOWED the CRT's `exit` (the CRT's own `__tmainCRTStartup` -> `exit` call then ran
 * guest code and crashed). The exclusion is what removed the shadow. THIS FILE DOES NOT RE-EXPORT
 * `exit`: it defines `__init_user` and a `static __init_cpp`, the two bodies the retail's `__start`
 * actually calls, and nothing else. `tools/port_host_names.py --check` (R3) is the assertion that
 * the shadow has not come back, and it reads PASS with this unit in the link.
 *
 * THE TWO READINGS. Every statement below cites the retail word it transcribes, and they were
 * cross-checked against `python tools/port_retail.py 0x805F88C0 32 --follow` and
 * `... 0x805F88E0 72 --follow` (which agree with the decomp's own `asm` block at
 * `src/init_user.c:9-26` on every instruction - this is one of the few bodies where the src's
 * rendering and the retail text do NOT drift, and `build/asm_diff.py` is the mechanical check).
 *
 * WHAT IS NOT MODELLED, STATED: there is no guest LR and no guest GPR file across a body boundary.
 *   - `mflr r0` / `mtlr r0`: the value stored is the RETAIL's return address for that `bl` site
 *     (0x800041A8 and 0x805F88D0), which is a property of the body's own specification; the frame
 *     word is therefore well defined, and `test_init_user()` asserts the round trip.
 *   - `stw r31, 12(r1)` / `lwz r31, 12(r1)`: the entry r31 is the value `OSInit` left in the
 *     retail, nothing in the loop reads the saved copy, and a value the case cannot drive must not
 *     become a compared field - so both models declare it 0 and say so, rather than inventing one.
 * ============================================================================================= */
#include "tls_platform.h"     /* AP-FY: TLS_GUEST_CODE_FRAME - the modelled r1 (part 7) */
#include "tls_guest_api.h"
#include "tls_be.h"

/* THE BODY'S OWN STACK FRAME, modelled (AP-FY's part 7). `__init_user` is `stwu r1,-0x10(r1)` one
 * instruction in and hands the DECREMENTED r1 to `__init_cpp`, so both frames exist at once:
 *
 *   __init_user: r1 = R1_IN - 0x10   -> the LR slot at r1+0x14  == R1_IN + 0x04
 *   __init_cpp:  r1 = R1_IN - 0x20   -> the LR slot at r1+0x14  == R1_IN - 0x0c
 *                                       the r31 slot at r1+0x0c == R1_IN - 0x14
 *
 * R1_IN is `TLS_GUEST_CODE_FRAME + 0x2000`, i.e. 0x81801000: inside the 16 KiB region, above every
 * case block the code layer uses, and clear of the two slots the ROOT keeps at 0x817FF008 and
 * 0x817FF0A0 (trap (CCCC): two models that share a frame alias each other). The retail's own r1
 * here is `__ArenaLo`-adjacent and NO body reads its absolute value, so choosing it is not a
 * model of anything - but it has to be a real guest address if a temp is ever handed out. */
#define R1_IN  (TLS_GUEST_CODE_FRAME + 0x2000u)

/* The two return addresses the RETAIL has in LR at these two bodies (the instruction after the
 * `bl`): `__start` calls `__init_user` at 0x800041A4, so its LR is 0x800041A8, and
 * `__init_user` calls `__init_cpp` at 0x805F88CC, so that call's LR is 0x805F88D0. */
#define INIT_USER_LR  0x800041A8u
#define INIT_CPP_LR   0x805F88D0u

/* THE ENTRY r31, declared rather than derived (see the header note). */
#define INIT_ENTRY_R31  0u

static void __init_cpp(u32 r1_in);

/* ---- void __init_user(void)  -  retail 0x805F88C0, 32 B, 8 instructions ------------------------
 * `src/init_user.c:9-19`. The body is a call and a frame: save the LR, call the constructor walk,
 * restore, return. Its ENTIRE observable is therefore `__init_cpp`'s, plus the two frame words. */
void __init_user(void) {
    u32 r1 = R1_IN - 0x10u;                          /* stwu r1, -16(r1)        @0x805F88C0 */
    u32 r0 = INIT_USER_LR;                           /* mflr r0                 @0x805F88C4 */
    tls_be32_st((void*)(uintptr_t)(r1 + 0x14u), r0); /* stw  r0, 20(r1)         @0x805F88C8 */
    __init_cpp(r1);                                  /* bl   __init_cpp         @0x805F88CC */
    r0 = tls_be32_ld((const void*)(uintptr_t)(r1 + 0x14u)); /* lwz r0, 20(r1)     @0x805F88D0 */
    (void)r0;                                        /* mtlr r0                 @0x805F88D4 */
    r1 = r1 + 0x10u;                                 /* addi r1, r1, 16         @0x805F88D8 */
    /* blr                                                                            @0x805F88DC */
}

/* ---- static void __init_cpp(void)  -  retail 0x805F88E0, 72 B, 18 instructions -----------------
 * `src/init_user.c:21-26`. ONE STATEMENT PER INSTRUCTION, and the loop shape is the body's point:
 *
 *     r31 = _ctors;                                  /* lis/addi _ctors@ha/@l  @0x805F88F0-4
 *     goto test;                                     /* b   0x805F8908         @0x805F88F8
 *   call:  (*r12)();                                 /* mtctr r12 ; bctrl      @0x805F88FC-900
 *          r31 += 4;                                /* addi r31, r31, 4       @0x805F8904
 *   test:  r12 = *r31;                              /* lwz  r12, 0(r31)       @0x805F8908
 *          if (r12 != 0) goto call;                 /* cmpwi r12,0 ; bc 4,2   @0x805F890C-910
 *
 * **IT TESTS BEFORE IT CALLS, AND IT ADVANCES AFTER THE CALL** - a `do { } while` spelling calls the
 * terminating ZERO and an advance-before-call spelling shifts the whole table by one, and both are
 * visible in the call log the case compares (kinds 51).
 *
 * `_ctors` IS THE DOL's data2 SECTION: 0x8072D2A0..0x8072D440, 416 bytes = 104 words, read out of
 * `orig/main.dol` at file offset 0x7293A0. THE TABLE IS NOT EMPTY: 101 of the 104 words are
 * non-zero function pointers, the first of them 0x80696578 (`__init_cpp_exceptions`), and the first
 * NULL is at 0x8072D434. So this body calls 101 guest bodies on a real boot, and NOT ONE of the 101
 * is in the link's 164-symbol gap or in `port_code_price.py`'s list - they are reachable ONLY
 * through this table, which is why no name-based instrument has ever seen them (see
 * `tools/port_entry_chain.py`'s `.ctors` section and `build/ctors_probe.py`).
 *
 * A call is `tls_guest_call(addr, r3, r4)` (AP-FD): the model has no guest register file, the ctors
 * are `void(*)(void)` so r3/r4 are not part of any observable, and both sides pass 0 so the log
 * cannot disagree about them by accident. */
static void __init_cpp(u32 r1_in) {
    u32 r1 = r1_in - 0x10u;                          /* stwu r1, -16(r1)        @0x805F88E0 */
    u32 r0 = INIT_CPP_LR;                            /* mflr r0                 @0x805F88E4 */
    u32 r31 = INIT_ENTRY_R31;
    u32 r12;
    tls_be32_st((void*)(uintptr_t)(r1 + 0x14u), r0); /* stw  r0, 20(r1)         @0x805F88E8 */
    tls_be32_st((void*)(uintptr_t)(r1 + 0x0cu), r31);/* stw  r31, 12(r1)        @0x805F88EC */
    r31 = (u32)(uintptr_t)&_ctors;                   /* lis  r31, _ctors@h      @0x805F88F0 */
                                                     /* addi r31, r31, _ctors@l @0x805F88F4 */
    goto l_805F8908;                                 /* b    0x805F8908         @0x805F88F8 */
l_805F88FC:
    /* mtctr r12                                                                    @0x805F88FC */
    tls_guest_call(r12, 0u, 0u);                     /* bctrl                   @0x805F8900 */
    r31 = r31 + 4u;                                  /* addi r31, r31, 4        @0x805F8904 */
l_805F8908:
    r12 = tls_be32_ld((const void*)(uintptr_t)r31);  /* lwz  r12, 0(r31)        @0x805F8908 */
    if (r12 != 0u)                                   /* cmpwi r12, 0            @0x805F890C */
        goto l_805F88FC;                             /* bc   4,2 (bne)          @0x805F8910 */
    r0 = tls_be32_ld((const void*)(uintptr_t)(r1 + 0x14u));  /* lwz r0, 20(r1)  @0x805F8914 */
    r31 = tls_be32_ld((const void*)(uintptr_t)(r1 + 0x0cu)); /* lwz r31, 12(r1) @0x805F8918 */
    (void)r0;                                        /* mtlr r0                 @0x805F891C */
    (void)r31;
    r1 = r1 + 0x10u;                                 /* addi r1, r1, 16         @0x805F8920 */
    /* blr                                                                            @0x805F8924 */
}
