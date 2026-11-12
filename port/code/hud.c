/* =============================================================================================
 * 5c.46 AP-GG (BATCH 31): `atn_HUD_projectWorldPoints` - THE LAST BODY OF THE PHASE 1 TIMELINE.
 *
 * 476 PPC bytes, 119 instructions, retail **0x8009F4AC**, `src/game_hud.c:1412`, and the ONLY body
 * left in `tools/port_code_price.py` above 0.026 % (0.357 % by `logs_ap/coverage.tsv`, the census of
 * record; 0.342 % by the older `asm_inventory.tsv` snapshot - `port_code_price.py` prints both and
 * does not re-rank silently, AP-GF §39.3).
 *
 * ADDRESS PROVENANCE, THREE WAYS (AP-GF's trap (SSSS) is why this is written down):
 *   config/symbols.txt:1824   atn_HUD_projectWorldPoints = .text:0x8009F4AC ; size:0x1DC
 *   logs_ap/coverage.tsv:28   0x8009F4AC  501865 0.357 % 476  atn_HUD_projectWorldPoints
 *   the body's EXTENT         the word at 0x8009F4AC + 476 - 4 = 0x8009F684 is 0x4E800020 (`blr`)
 * The decomp's REBUILD ELF puts it at 0x8009DE28, which is a DIFFERENT function (`lwz r3,-26592(r13)`
 * then a call to 0x800512C0). **The ELF is not the address table** (AP-GF).
 *
 * TWO READINGS, and they agree on 119 of 119 instructions:
 *   1. the `asm` block, `src/game_hud.c:1412-1540`;
 *   2. `python tools/port_retail.py 0x8009F4AC 476 --follow` - and
 *      `python build/asm_diff.py src/game_hud.c atn_HUD_projectWorldPoints build/retail_hud.txt
 *      0x8009F4AC` reads 119 = 119 with the five printed "differences" all being NAME-vs-ENCODING
 *      (`lbl_8087EFB4` vs `-26380(r13)`, `bl atn_Model_updateMatrices` vs `bl 2148079236`).
 *
 * WHAT IT IS. Two arguments: `self` (r3) carries a 0x30-byte matrix at +0x30, a flag word at +0x6c,
 * a vec2 at +0x74 and three pointers; `obj` (r4) is a HUD model object that is ALSO handed to
 * `atn_Model_updateMatrices` as that body's `self` (`mr r3, r31` at 0x8009F620) - so it carries the
 * ROOT's fields as well, and the case seeds one object with both layouts because the RETAIL has one
 * object. In order:
 *
 *   1. copy `self+0x30..0x5f` into a frame Mtx at `r1+0x70`                       (6 psq pairs)
 *   2. IF `(self->0x6c & 0x400)` AND `*(lbl_8087EFB4 + 0x2f8) == 4`:
 *        frameMtx = (*(lbl_8087EFB4 + 0x2fc) + 0x124) * frameMtx    (PSMTXConcat into r1+0x40,
 *                                                                    then copied back over the frame)
 *   3. `dst = obj->0x3c`; for `i` in `[0, obj->0x38)` (UNSIGNED test, TEST-FIRST at 0x8009F610):
 *        glob[i] = dst[i]                     <- the copy happens BEFORE the branch below
 *        dst[i]  = (self->0x80 != 0) ? self->0x80[i] : frameMtx * dst[i]
 *      `lbl_8087EF40` HOLDS THE GLOBAL ARRAY'S BASE POINTER (it is a pointer WORD in .bss).
 *   4. `atn_Model_updateMatrices(obj, lbl_8087EFB4 + 0x15c, *(u32*)(obj + obj->0x50*0x18 + 0x178))`
 *   5. IF `obj == self->0x4 + 0x10` AND `self->0x7c != 0`:
 *        `atn_Lockon_updateTargetTextures(obj, self->0x7c, &vec2(self->0x74), (f32)self->0x70)`
 *
 * FOUR THINGS A RE-DERIVATION GETS WRONG:
 *   (a) STEP 3's COPY IS BEFORE THE BRANCH. The global array therefore holds the ORIGINAL `dst[i]`
 *       and the destination holds the product - a body that concatenated first and copied after
 *       would put the PRODUCT in the global, and the report's `g0=`/`dg=` fields are where that is
 *       visible. The order is the retail's instruction order, not an optimisation.
 *   (b) THE LOOP TEST IS UNSIGNED (`cmplw r27, r0`) AND TEST-FIRST (`b 0x8009F610` jumps PAST the
 *       body to the compare), so a count of 0 writes NOTHING. A do-while writes one matrix too many.
 *   (c) `self->0x6c & 0x400` IS `rlwinm r0, r0, 0, 21, 21`, i.e. MASK 0x00000400: the `rlwinm`
 *       mask is MSB-numbered (trap (TTT); MB = ME = 21 -> bit 10 from the LSB). The `cmpwi` that
 *       follows compares the MASKED word with 0x400, so the test is "bit 10 set", not ">= 0x400".
 *       The AND is with a SECOND, independent condition (`*(lbl + 0x2f8) == 4`), and the case drives
 *       each conjunct on its own so that dropping either one is a differing line.
 *   (d) THE FIFTH STEP'S FIRST TEST IS AN EQUALITY ON A POINTER the case can produce exactly:
 *       `self->0x4` is a word the case seeds, so `obj == self->0x4 + 0x10` is REACHABLE by planting
 *       `self->0x4 = obj - 0x10`. It is not a coin flip and it is not derived-not-driven.
 *
 * WHAT IS MODELLED AND WHAT IS NOT, STATED.
 *   - THE FRAME IS MODELLED (AP-FY's part 7, second user). The body hands `r1+0x70` to
 *     `PSMTXConcat` as an OUTPUT and `r1+0x8` to `atn_Lockon_updateTargetTextures` as a READ
 *     pointer, so those are guest addresses and a host local truncated to 32 bits would not be one.
 *     `HUD_R1_IN` is `TLS_GUEST_CODE_FRAME + 0x3000`, i.e. 0x81802000: above every case block
 *     (which top out at 0x81723600) and clear of the ROOT's own frame at 0x817FF000 and of kind
 *     51's at 0x81801000 - trap (CCCC): two models that share a frame ALIAS each other, and this
 *     body CALLS the ROOT.
 *   - THE LR IS DECLARED, NOT DERIVED, AND THE REASON IS A PROPERTY OF THE RETAIL. The only entry to
 *     this body is **`hud_projectWorldPoints`, `config/symbols.txt`: `0x8009F444`, `size:0x4`, and
 *     its whole body is `b 0x8009F4AC`** - a TAIL BRANCH (measured in the chunk:
 *     `// 8009F444: b 0x8009F4AC`). A `b` does not write LR, so the return address this body saves is
 *     whatever its CALLER's caller installed, and no `bl` to 0x8009F4AC exists anywhere in the image -
 *     which is also why `port_boot_order.py` lists it among the 68 "never called anywhere" (it scans
 *     `bl` targets). Both models declare 0 and the slot is not part of any case block, so it cannot
 *     be compared by accident. AP-GE made the same call for `__init_user`'s entry `r31`.
 *   - `bl _savegpr_27` / `bl _restgpr_27` ARE NOT MODELLED: they are the ABI's register-save
 *     helpers, the same refusal AP-FD wrote down for the frame, and nothing in the body reads a
 *     restored register.
 *
 * **KNOWN HAZARD, AND IT IS THE DECOMPILED CALLER, NOT THIS BODY.** The tree renders
 * `hud_projectWorldPoints` (`src/game_hud.c:1375`) as a C function whose whole body is
 * `atn_HUD_projectWorldPoints();` - **NO ARGUMENTS**, because the tree declares it `(void)` at
 * `src/game_hud.c:84` and the RETAIL's body is a tail branch, so the decompiler could not see the
 * two pointer slots at all (trap (UU): `port_code_proto.py` reads this as a REFUSED call site,
 * "0 argument(s) for a 2-parameter signature"). In the RETAIL the arguments are simply the values
 * already in r3/r4 when 0x8009F444 runs, and **THE CALLER IS NOT DEAD**: its ADDRESS is taken at
 * `src/game_hud.c:874-876` (`lis r5, hud_projectWorldPoints@ha` / `addi r5, r5, @l`), i.e. it goes
 * into a table - trap (PPPP)'s shape one level out. So a native build that ever reaches that table
 * entry calls this body with whatever happens to be in rcx/rdx, which is undefined behaviour and
 * would be a crash, not a differing line. IT IS NOT REACHED TODAY (the native boot sequence stops at
 * `__init_cpp_exceptions`, and no case drives `hud_projectWorldPoints`), and it is recorded here
 * rather than guarded: a guard would be a statement with no retail word in it, and the honest fix is
 * to RECOVER THE TWO REGISTERS at 0x8009F444 from the retail's own caller - a batch of its own,
 * priced against that table entry.
 *
 * THREE CALLEES, ALL LANDED, AND NONE OF THEM IS BORROWED:
 *   `PSMTXConcat` (0x805F89F0, AP-FL), `atn_Model_updateMatrices` (0x80091684, AP-FY - THE ROOT,
 *   whose whole focus/radar pipeline runs behind this one dispatch) and
 *   `atn_Lockon_updateTargetTextures` (0x800954DC, AP-FQ). So the two harnesses and the real port
 *   run the SAME code for step 4 and step 5, which is why this kind's `nr=` is the ROOT's structural
 *   observable rather than a harness artefact.
 * ============================================================================================= */
#include "tls_platform.h"     /* AP-FY part 7: TLS_GUEST_CODE_FRAME - the modelled r1 */
#include "tls_guest_api.h"
#include "tls_ps.h"
#include "tls_be.h"

/* THE BODY'S OWN STACK FRAME. `stwu r1, -0xc0(r1)` one instruction in, so the frame occupies
 * [HUD_R1_IN - 0xc0, HUD_R1_IN + 4]: the LR slot is at `r1+0xc4` and the four modelled temps are at
 * `r1+0x8` (the vec2 the lockon body reads), `r1+0x10` and `r1+0x40` (the two PSMTXConcat outputs)
 * and `r1+0x70` (the frame Mtx, which is `r29`). */
#define HUD_R1_IN  (TLS_GUEST_CODE_FRAME + 0x3000u)

/* THE RETURN ADDRESS IS DECLARED, NOT DERIVED - see the header note. */
#define HUD_LR  0u

void atn_HUD_projectWorldPoints(void* selfp, void* objp) {
    u32 r30 = (u32)(uintptr_t)selfp;                  /* or   r30, r3, r3   @0x8009F4CC */
    u32 r31 = (u32)(uintptr_t)objp;                   /* or   r31, r4, r4   @0x8009F4D4 */
    u32 r1 = HUD_R1_IN - 0xC0u;                       /* stwu r1, -192(r1)  @0x8009F4AC */
    u32 r0, r3, r4, r5, r11;
    u32 r27, r28, r29;
    tls_ps f1, f2, f3, f4, f5, f6;

    r0 = HUD_LR;                                      /* mflr r0            @0x8009F4B0 */
    tls_be32_st((void*)(uintptr_t)(r1 + 0xC4u), r0);  /* stw  r0, 196(r1)   @0x8009F4B4 */
    r11 = r1 + 0xC0u;                                 /* addi r11, r1, 192  @0x8009F4B8 */
    (void)r11;                                        /* bl   _savegpr_27   @0x8009F4BC (ABI) */

    /* ---- step 1: `self+0x30..0x5f` -> the frame Mtx at r1+0x70 (r29), six pairs ---------------- */
    f1 = tls_psq_load((const void*)(uintptr_t)(r30 + 0x30u), 0, 0);  /* psq_l f1, 48(r3)  @0x8009F4C0 */
    r29 = r1 + 0x70u;                                                /* addi r29, r1, 112 @0x8009F4C4 */
    f2 = tls_psq_load((const void*)(uintptr_t)(r30 + 0x38u), 0, 0);  /* psq_l f2, 56(r3)  @0x8009F4C8 */
    f3 = tls_psq_load((const void*)(uintptr_t)(r30 + 0x40u), 0, 0);  /* psq_l f3, 64(r3)  @0x8009F4D0 */
    f4 = tls_psq_load((const void*)(uintptr_t)(r30 + 0x48u), 0, 0);  /* psq_l f4, 72(r3)  @0x8009F4D8 */
    f5 = tls_psq_load((const void*)(uintptr_t)(r30 + 0x50u), 0, 0);  /* psq_l f5, 80(r3)  @0x8009F4DC */
    f6 = tls_psq_load((const void*)(uintptr_t)(r30 + 0x58u), 0, 0);  /* psq_l f6, 88(r3)  @0x8009F4E0 */
    tls_psq_store((void*)(uintptr_t)(r29 + 0x28u), f6, 0, 0);        /* psq_st f6, 40(r29) @0x8009F4E4 */
    tls_psq_store((void*)(uintptr_t)(r29 + 0x00u), f1, 0, 0);        /* psq_st f1, 0(r29)  @0x8009F4E8 */
    tls_psq_store((void*)(uintptr_t)(r29 + 0x08u), f2, 0, 0);        /* psq_st f2, 8(r29)  @0x8009F4EC */
    tls_psq_store((void*)(uintptr_t)(r29 + 0x10u), f3, 0, 0);        /* psq_st f3, 16(r29) @0x8009F4F0 */
    tls_psq_store((void*)(uintptr_t)(r29 + 0x18u), f4, 0, 0);        /* psq_st f4, 24(r29) @0x8009F4F4 */
    tls_psq_store((void*)(uintptr_t)(r29 + 0x20u), f5, 0, 0);        /* psq_st f5, 32(r29) @0x8009F4F8 */

    /* ---- step 2: the TWO-condition arm, and the concatenation it performs --------------------- */
    r0 = tls_be32_ld((const void*)(uintptr_t)(r30 + 0x6Cu));         /* lwz r0, 108(r3)    @0x8009F4FC */
    r0 = r0 & 0x00000400u;       /* rlwinm r0, r0, 0, 21, 21 - MB = ME = 21, i.e. bit 10 @0x8009F500 */
    if (r0 == 0x00000400u) {     /* cmpwi r0, 1024 ; bc 4,2 (bne -> 0x8009F564)          @0x8009F504-8 @0x8009F508 */
        r3 = tls_be32_ld(&lbl_8087EFB4);                     /* lwz r3, -26380(r13) @0x8009F50C */
        r0 = tls_be32_ld((const void*)(uintptr_t)(r3 + 0x2F8u));  /* lwz r0, 760(r3) @0x8009F510 */
        if (r0 == 4u) {          /* cmpwi r0, 4 ; bc 4,2 (bne -> 0x8009F564)            @0x8009F514-8 @0x8009F518 */
            r3 = tls_be32_ld((const void*)(uintptr_t)(r3 + 0x2FCu));  /* lwz r3, 764(r3) @0x8009F51C */
            r4 = r29;                                        /* or   r4, r29, r29   @0x8009F520 */
            r5 = r1 + 0x40u;                                 /* addi r5, r1, 64     @0x8009F524 */
            r3 = r3 + 0x124u;                                /* addi r3, r3, 292    @0x8009F528 */
            PSMTXConcat((const void*)(uintptr_t)r3, (const void*)(uintptr_t)r4,
                        (void*)(uintptr_t)r5);               /* bl   PSMTXConcat    @0x8009F52C */
            r3 = r1 + 0x40u;                                 /* addi r3, r1, 64     @0x8009F530 */
            f1 = tls_psq_load((const void*)(uintptr_t)(r3 + 0x00u), 0, 0); /* psq_l f1, 0(r3)  @0x8009F534 */
            f2 = tls_psq_load((const void*)(uintptr_t)(r3 + 0x08u), 0, 0); /* psq_l f2, 8(r3)  @0x8009F538 */
            f3 = tls_psq_load((const void*)(uintptr_t)(r3 + 0x10u), 0, 0); /* psq_l f3, 16(r3) @0x8009F53C */
            f4 = tls_psq_load((const void*)(uintptr_t)(r3 + 0x18u), 0, 0); /* psq_l f4, 24(r3) @0x8009F540 */
            f5 = tls_psq_load((const void*)(uintptr_t)(r3 + 0x20u), 0, 0); /* psq_l f5, 32(r3) @0x8009F544 */
            f6 = tls_psq_load((const void*)(uintptr_t)(r3 + 0x28u), 0, 0); /* psq_l f6, 40(r3) @0x8009F548 */
            tls_psq_store((void*)(uintptr_t)(r29 + 0x00u), f1, 0, 0);  /* psq_st f1, 0(r29)  @0x8009F54C */
            tls_psq_store((void*)(uintptr_t)(r29 + 0x08u), f2, 0, 0);  /* psq_st f2, 8(r29)  @0x8009F550 */
            tls_psq_store((void*)(uintptr_t)(r29 + 0x10u), f3, 0, 0);  /* psq_st f3, 16(r29) @0x8009F554 */
            tls_psq_store((void*)(uintptr_t)(r29 + 0x18u), f4, 0, 0);  /* psq_st f4, 24(r29) @0x8009F558 */
            tls_psq_store((void*)(uintptr_t)(r29 + 0x20u), f5, 0, 0);  /* psq_st f5, 32(r29) @0x8009F55C */
            tls_psq_store((void*)(uintptr_t)(r29 + 0x28u), f6, 0, 0);  /* psq_st f6, 40(r29) @0x8009F560 */
        }
    }

    /* ---- step 3: the copy-out/copy-back loop, TEST-FIRST and UNSIGNED ------------------------- */
    r29 = tls_be32_ld((const void*)(uintptr_t)(r31 + 0x3Cu));  /* lwz r29, 60(r31)  @0x8009F564 */
    r27 = 0u;                                                  /* li  r27, 0        @0x8009F568 */
    r28 = 0u;                                                  /* li  r28, 0        @0x8009F56C */
    goto l_8009F610;                                           /* b   0x8009F610    @0x8009F570 */
l_8009F574:
    r4 = r29 + r28;                                            /* add r4, r29, r28  @0x8009F574 */
    r0 = tls_be32_ld(&lbl_8087EF40);                           /* lwz r0, -26496(r13) @0x8009F578 */
    f2 = tls_psq_load((const void*)(uintptr_t)(r4 + 0x08u), 0, 0); /* psq_l f2, 8(r4)   @0x8009F57C */
    f3 = tls_psq_load((const void*)(uintptr_t)(r4 + 0x10u), 0, 0); /* psq_l f3, 16(r4)  @0x8009F580 */
    r3 = r0 + r28;                                             /* add r3, r0, r28   @0x8009F584 */
    f4 = tls_psq_load((const void*)(uintptr_t)(r4 + 0x18u), 0, 0); /* psq_l f4, 24(r4)  @0x8009F588 */
    f5 = tls_psq_load((const void*)(uintptr_t)(r4 + 0x20u), 0, 0); /* psq_l f5, 32(r4)  @0x8009F58C */
    f6 = tls_psq_load((const void*)(uintptr_t)(r4 + 0x28u), 0, 0); /* psq_l f6, 40(r4)  @0x8009F590 */
    f1 = tls_psq_load((const void*)(uintptr_t)(r4 + 0x00u), 0, 0); /* psq_l f1, 0(r4)   @0x8009F594 */
    /* THE GLOBAL GETS THE **ORIGINAL** `dst[i]`: this store block is above the branch below, and the
     * order is the whole reason the report prints `g0=`/`dg=` beside `d0=`/`dd=`. */
    tls_psq_store((void*)(uintptr_t)(r3 + 0x00u), f1, 0, 0);   /* psq_st f1, 0(r3)  @0x8009F598 */
    tls_psq_store((void*)(uintptr_t)(r3 + 0x08u), f2, 0, 0);   /* psq_st f2, 8(r3)  @0x8009F59C */
    tls_psq_store((void*)(uintptr_t)(r3 + 0x10u), f3, 0, 0);   /* psq_st f3, 16(r3) @0x8009F5A0 */
    tls_psq_store((void*)(uintptr_t)(r3 + 0x18u), f4, 0, 0);   /* psq_st f4, 24(r3) @0x8009F5A4 */
    tls_psq_store((void*)(uintptr_t)(r3 + 0x20u), f5, 0, 0);   /* psq_st f5, 32(r3) @0x8009F5A8 */
    tls_psq_store((void*)(uintptr_t)(r3 + 0x28u), f6, 0, 0);   /* psq_st f6, 40(r3) @0x8009F5AC */
    r0 = tls_be32_ld((const void*)(uintptr_t)(r30 + 0x80u));   /* lwz r0, 128(r30)  @0x8009F5B0 */
    if (r0 != 0u) {              /* cmpwi r0, 0 ; bc 12,2 (beq -> 0x8009F5C4)         @0x8009F5B4-8 @0x8009F5B8 */
        r4 = r0 + r28;                                         /* add r4, r0, r28   @0x8009F5BC */
    } else {
        /*                                             b 0x8009F5D4 (the `else` is the branch) @0x8009F5C0 */
        r3 = r1 + 0x70u;                                       /* addi r3, r1, 112  @0x8009F5C4 */
        r5 = r1 + 0x10u;                                       /* addi r5, r1, 16   @0x8009F5C8 */
        PSMTXConcat((const void*)(uintptr_t)r3, (const void*)(uintptr_t)r4,
                    (void*)(uintptr_t)r5);   /* bl PSMTXConcat - a = frameMtx, b = dst[i]     @0x8009F5CC */
        r4 = r1 + 0x10u;                                       /* addi r4, r1, 16   @0x8009F5D0 */
    }
    /*                                    l_8009F5D4:                                          */
    f2 = tls_psq_load((const void*)(uintptr_t)(r4 + 0x08u), 0, 0); /* psq_l f2, 8(r4)   @0x8009F5D4 */
    r3 = r29 + r28;                                            /* add r3, r29, r28  @0x8009F5D8 */
    f3 = tls_psq_load((const void*)(uintptr_t)(r4 + 0x10u), 0, 0); /* psq_l f3, 16(r4)  @0x8009F5DC */
    r27 = r27 + 1u;                                            /* addi r27, r27, 1  @0x8009F5E0 */
    f4 = tls_psq_load((const void*)(uintptr_t)(r4 + 0x18u), 0, 0); /* psq_l f4, 24(r4)  @0x8009F5E4 */
    r28 = r28 + 0x30u;                                         /* addi r28, r28, 48 @0x8009F5E8 */
    f5 = tls_psq_load((const void*)(uintptr_t)(r4 + 0x20u), 0, 0); /* psq_l f5, 32(r4)  @0x8009F5EC */
    f6 = tls_psq_load((const void*)(uintptr_t)(r4 + 0x28u), 0, 0); /* psq_l f6, 40(r4)  @0x8009F5F0 */
    f1 = tls_psq_load((const void*)(uintptr_t)(r4 + 0x00u), 0, 0); /* psq_l f1, 0(r4)   @0x8009F5F4 */
    tls_psq_store((void*)(uintptr_t)(r3 + 0x00u), f1, 0, 0);   /* psq_st f1, 0(r3)  @0x8009F5F8 */
    tls_psq_store((void*)(uintptr_t)(r3 + 0x08u), f2, 0, 0);   /* psq_st f2, 8(r3)  @0x8009F5FC */
    tls_psq_store((void*)(uintptr_t)(r3 + 0x10u), f3, 0, 0);   /* psq_st f3, 16(r3) @0x8009F600 */
    tls_psq_store((void*)(uintptr_t)(r3 + 0x18u), f4, 0, 0);   /* psq_st f4, 24(r3) @0x8009F604 */
    tls_psq_store((void*)(uintptr_t)(r3 + 0x20u), f5, 0, 0);   /* psq_st f5, 32(r3) @0x8009F608 */
    tls_psq_store((void*)(uintptr_t)(r3 + 0x28u), f6, 0, 0);   /* psq_st f6, 40(r3) @0x8009F60C */
l_8009F610:
    r0 = tls_be32_ld((const void*)(uintptr_t)(r31 + 0x38u));   /* lwz r0, 56(r31)   @0x8009F610 */
    if (r27 < r0)                /* cmplw r27, r0 ; bc 12,0 (blt -> 0x8009F574) - UNSIGNED @0x8009F614-8 @0x8009F618 */
        goto l_8009F574;

    /* ---- step 4: THE ROOT, with the object as ITS OWN `self` --------------------------------- */
    r0 = tls_be32_ld((const void*)(uintptr_t)(r31 + 0x50u));   /* lwz r0, 80(r31)   @0x8009F61C */
    r3 = r31;                                                  /* or  r3, r31, r31  @0x8009F620 */
    r4 = tls_be32_ld(&lbl_8087EFB4);                           /* lwz r4, -26380(r13) @0x8009F624 */
    r0 = r0 * 0x18u;                                           /* mulli r0, r0, 24  @0x8009F628 */
    r4 = r4 + 0x15Cu;                                          /* addi r4, r4, 348  @0x8009F62C */
    r5 = r31 + r0;                                             /* add r5, r31, r0   @0x8009F630 */
    r5 = tls_be32_ld((const void*)(uintptr_t)(r5 + 0x178u));    /* lwz r5, 376(r5)   @0x8009F634 */
    atn_Model_updateMatrices((void*)(uintptr_t)r3, (const void*)(uintptr_t)r4,
                             (const u32*)(uintptr_t)r5);        /* bl atn_Model_updateMatrices @0x8009F638 */

    /* ---- step 5: the tail, and the ONE equality the case can plant --------------------------- */
    r3 = tls_be32_ld((const void*)(uintptr_t)(r30 + 0x04u));   /* lwz r3, 4(r30)    @0x8009F63C */
    r0 = r3 + 0x10u;                                           /* addi r0, r3, 16   @0x8009F640 */
    if (r31 == r0) {             /* cmplw r31, r0 ; bc 4,2 (bne -> 0x8009F670)        @0x8009F644-8 @0x8009F648 */
        r4 = tls_be32_ld((const void*)(uintptr_t)(r30 + 0x7Cu));  /* lwz r4, 124(r30) @0x8009F64C */
        if (r4 != 0u) {          /* cmpwi r4, 0 ; bc 12,2 (beq -> 0x8009F670)         @0x8009F650-4 @0x8009F654 */
            r5 = r1 + 0x08u;                                   /* addi r5, r1, 8    @0x8009F658 */
            f1 = tls_psq_load((const void*)(uintptr_t)(r30 + 0x74u), 0, 0); /* psq_l f1, 116(r30) @0x8009F65C */
            tls_psq_store((void*)(uintptr_t)r5, f1, 0, 0);     /* psq_st f1, 0(r5)  @0x8009F660 */
            r3 = r31;                                          /* or  r3, r31, r31  @0x8009F664 */
            atn_Lockon_updateTargetTextures((void*)(uintptr_t)r3, (void*)(uintptr_t)r4,
                                            (const void*)(uintptr_t)r5,
                                            tls_bef32_ld((const void*)(uintptr_t)(r30 + 0x70u)));
            /*                                        lfs f1, 112(r30) ; bl atn_Lockon... @0x8009F668-6C @0x8009F66C */
        }
    }
    /*                                                              l_8009F670:               */
    r11 = r1 + 0xC0u;                                          /* addi r11, r1, 192 @0x8009F670 */
    (void)r11;                                                 /* bl  _restgpr_27   @0x8009F674 (ABI) */
    r0 = tls_be32_ld((const void*)(uintptr_t)(r1 + 0xC4u));    /* lwz r0, 196(r1)   @0x8009F678 */
    (void)r0;                                                  /* mtlr r0           @0x8009F67C */
    r1 = r1 + 0xC0u;                                           /* addi r1, r1, 192  @0x8009F680 */
    (void)r1;                                                  /* blr               @0x8009F684 */
}
