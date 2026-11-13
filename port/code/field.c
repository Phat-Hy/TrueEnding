/* =============================================================================================
 * 5c.46 AP-GJ (BATCH 34): `mem_free` AND `field_initGridPoints` - 0x800844D8 and 0x80084A78,
 * `size:0x1AC` = 428 B and **107 instructions** each, `src/game_field.c:326` and `:722`.
 *
 * **THE TWO BODIES ARE THE SAME CODE, AND THAT IS A MEASUREMENT.** Their retail streams differ in
 * NINE operand strings and every one is a branch target exactly **+0x5A0** away; their `asm` blocks
 * differ in TWELVE lines and every one is a LABEL NAME. So the second transcription below was
 * generated from the first by shifting each `@0x` citation by 0x5A0 - and it is verified
 * INDEPENDENTLY: `build/asm_diff.py` reads 107 = 107 with 18 printed differences on EACH and all 18
 * NAME-vs-ENCODING, and `tools/cite_diff.py` reads 107 of 107 on EACH. **A duplicate body is not a
 * duplicate transcription**: both are statements with their own citations, and a misreading the two
 * share is what the case set's mutations exist to find.
 *
 * WHAT THE BODY IS: the lazily-built ALLOCATOR. On the first call it
 *   1. builds a static record at `lbl_807C709C` - a 32-byte size at +4, two vtable-word pairs at
 *      +0x38/+0x40 and +0xC8/+0xD0, two counts at +0x44 = 8 and +0xD4 = 6, and two ZEROED arrays
 *      `[+0x58,+0xC8)` and `[+0xE8,+0x138)` written by `bdnz` loops of 7 and 5 iterations;
 *   2. hands five 0x18-byte sub-contexts at +0x138/+0x150/+0x168/+0x180/+0x198 to `field_initContext`;
 *   3. zeroes +0x1B0, calls `fn_80082CAC(record)`, and registers the chain node
 *      `(record, dungeon_destroyContext, lbl_807C7090)` with `__register_global_object`;
 *   4. and sets the byte flag `lbl_8087EF08`, which is what makes the SECOND call skip all of it.
 *   Then - on EVERY call - it does the only thing its name promises:
 *      `fn_800832AC(record, argument, *(u32*)(record + 4), 0)`.
 *
 * **THE LAZY GUARD IS OBSERVABLE ONLY THROUGH A SECOND CALL.** The init is idempotent on everything
 * the case can compare EXCEPT the free lists the tail appends to, so a model that re-initialised
 * would ZERO the list between two frees. The case therefore calls the body MORE THAN ONCE and
 * compares the record after the frees - it does NOT plant a post-init record, because that would be
 * a THIRD COPY of the init's semantics (trap (VVV)).
 *
 * THE FRAME IS NOT MODELLED, and that is deliberate: `stwu r1,-0x10(r1)` saves r31/r30/LR, nothing is
 * handed to a callee as an address, and every temp is a C local (the AP-FJ/AP-FK rule). The two
 * `bdnz` loops are DO-WHILEs whose count is `(end + 15 - start) >> 4` - a compile-time 7 and 5, but
 * written FROM THE OPERANDS because that is what the instructions say.
 *
 * THE COLLAPSE RULE, AND THE ONE PLACE IT CANNOT APPLY. A `lis`/`addi` pair collapses to `&lbl_X`
 * (the layer's rule), which is what the five pointer stores and the three
 * `__register_global_object` arguments do. **`r8` CANNOT COLLAPSE**: the same register is used BOTH
 * as `addi r31, r8, @l` AND as `stw r7, @l(r8)` - a PAGE plus a displacement in both - so it is kept
 * as the page (`&lbl_807C709C - 0x709C`) and both uses add the displacement back. And
 * `dungeon_destroyContext` is passed as the LITERAL 0x80082BE0, not as `&...`, because in the two
 * harnesses a FUNCTION symbol's address is a HOST address (the AP-GI rule).
 *
 * THE FOUR CALLEES ARE ALL LANDED AND ALL MODELLED, so this kind runs the REAL pipeline behind every
 * call: `field_initContext` (AP-FD, `port/code/town.c`), `fn_80082CAC` (AP-FG, `dungeon.c`),
 * `fn_800832AC` (AP-FN, `town.c`) and `__register_global_object` (the tree's, transcribed in
 * `dungeon.c`; the oracle models the same 12-byte chain write). Nothing is borrowed and nothing is a
 * recorder.
 * ============================================================================================= */
#include "tls_platform.h"        /* TLS_GUEST_CODE_FRAME - the modelled r1 (AP-FY part 7)      */
#include "tls_guest_api.h"
#include "tls_be.h"

/* The bodies' own frames: `stwu r1, -0x10(r1)` is the first instruction. Nothing is passed to a
 * callee as an address, so the frame exists only so the four prologue stores are compared. */
#define FIELD_R1_MEM    (TLS_GUEST_CODE_FRAME + 0x5000u)
#define FIELD_R1_GRID   (TLS_GUEST_CODE_FRAME + 0x6000u)
/* AP-HD: `mem_realloc`'s own frame. `stwu r1, -0x20(r1)` at 0x800846FC - the SAME prologue shape as
 * its two siblings one register wider (it has TWO arguments to keep), and the frame is modelled only
 * so its four stores are compared: nothing is handed to a callee as an address. */
#define FIELD_R1_REAL   (TLS_GUEST_CODE_FRAME + 0x8000u)

/* The saved LR: both bodies are reached from `asm` callers that install it themselves, and neither
 * has a caller with a C body, so both models DECLARE 0 (AP-GE's precedent) and the slot is outside
 * every case block. */
#define FIELD_LR        0u

/* the dtor `__register_global_object` is handed: a FUNCTION address, so a literal (see the header) */
#define FIELD_DTOR      0x80082BE0u

void *mem_free(u32 arg) {
    u32 r1 = FIELD_R1_MEM - 0x10u;                       /* stwu r1, -16(r1)      @0x800844D8 */
    u32 r0, r3, r4, r5, r6, r7, r8, r9, ctr;
    u32 r30 = 0u, r31 = 0u;                              /* the CALLEE-SAVED entry values, DECLARED 0 */

    r0 = FIELD_LR;                                       /* mflr r0               @0x800844DC */
    tls_be32_st((void *)(uintptr_t)(r1 + 0x14u), r0);    /* stw  r0, 20(r1)       @0x800844E0 */
    tls_be32_st((void *)(uintptr_t)(r1 + 0x0Cu), r31);   /* stw  r31, 12(r1)      @0x800844E4 */
    tls_be32_st((void *)(uintptr_t)(r1 + 0x08u), r30);   /* stw  r30, 8(r1)       @0x800844E8 */
    r30 = arg;                             /* mr   r30, r3          @0x800844EC */
    r0 = (u32)*(const u8 *)(uintptr_t)&lbl_8087EF08;     /* lbz  r0, -26552(r13)  @0x800844F0 */
    r0 = (u32)(s32)(s8)(u8)r0;                           /* extsb. r0, r0         @0x800844F4 */
    if (r0 != 0u) goto l_tail;                           /* bne  0x80084654       @0x800844F8 */

    /* ---- 1. the static record, and the two zeroed arrays -------------------------------------- */
    r8 = (u32)(uintptr_t)&lbl_807C709C - 0x709Cu;        /* lis  r8, lbl_807C709C@ha @0x800844FC */
    r31 = r8 + 0x709Cu;                                  /* addi r31, r8, @l      @0x80084504 */
    r7 = 0u;                                             /* li   r7, 0            @0x80084508 */
    r9 = r31 + 0x58u;                                    /* addi r9, r31, 88      @0x8008450C */
    r3 = r31 + 0xC8u;                                    /* addi r3, r31, 200     @0x80084514 */
    r5 = (u32)(uintptr_t)&lbl_80778598;                  /* lis/addi r5, lbl_80778598 @0x80084500 @0x80084518 */
    r4 = (u32)(uintptr_t)&lbl_80732048;                  /* lis/addi r4, lbl_80732048 @0x80084510 @0x8008451C */
    r6 = 0x20u;                                          /* li   r6, 32           @0x80084520 */
    r0 = 0x08u;                                          /* li   r0, 8            @0x80084524 */
    /*                              cmplw r9, r3 - the CR0 the `bge` below reads   @0x80084528 */
    if (r9 >= r3) goto l_second;                         /* bge  0x80084584       @0x80084554 */
    tls_be32_st((void *)(uintptr_t)(r8 + 0x709Cu), r7);  /* stw  r7, @l(r8)       @0x8008452C */
    tls_be32_st((void *)(uintptr_t)(r31 + 0x04u), r6);   /* stw  r6, 4(r31)       @0x80084530 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0x38u), r5);   /* stw  r5, 56(r31)      @0x80084534 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0x3Cu), r7);   /* stw  r7, 60(r31)      @0x80084538 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0x40u), r4);   /* stw  r4, 64(r31)      @0x8008453C */
    tls_be32_st((void *)(uintptr_t)(r31 + 0x44u), r0);   /* stw  r0, 68(r31)      @0x80084540 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0x50u), r7);   /* stw  r7, 80(r31)      @0x80084544 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0x54u), r7);   /* stw  r7, 84(r31)      @0x80084548 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0x48u), r7);   /* stw  r7, 72(r31)      @0x8008454C */
    tls_be32_st((void *)(uintptr_t)(r31 + 0x4Cu), r7);   /* stw  r7, 76(r31)      @0x80084550 */
    r0 = r3 + 0x0Fu;                                     /* addi r0, r3, 15       @0x80084558 */
    r0 = r0 - r9;                                        /* subf r0, r9, r0       @0x8008455C */
    r0 = r0 >> 4;                                        /* srwi r0, r0, 4        @0x80084560 */
    ctr = r0;                                            /* mtctr r0              @0x80084564 */
    /*                              bge 0x80084584 (the SAME CR0)                  @0x80084568 */
    do {
        tls_be32_st((void *)(uintptr_t)(r9 + 0x08u), r7);   /* stw r7, 8(r9)     @0x8008456C */
        tls_be32_st((void *)(uintptr_t)(r9 + 0x0Cu), r7);   /* stw r7, 12(r9)    @0x80084570 */
        tls_be32_st((void *)(uintptr_t)r9, r7);             /* stw r7, 0(r9)     @0x80084574 */
        tls_be32_st((void *)(uintptr_t)(r9 + 0x04u), r7);   /* stw r7, 4(r9)     @0x80084578 */
        r9 = r9 + 0x10u;                                    /* addi r9, r9, 16   @0x8008457C */
    } while (--ctr != 0u);                               /* bdnz 0x8008456C       @0x80084580 */

l_second:
    r7 = r31 + 0xE8u;                                    /* addi r7, r31, 232     @0x80084584 */
    r3 = r31 + 0x138u;                                   /* addi r3, r31, 312     @0x80084588 */
    r5 = 0u;                                             /* li   r5, 0            @0x80084594 */
    r0 = 0x06u;                                          /* li   r0, 6            @0x80084598 */
    r6 = (u32)(uintptr_t)&lbl_80778560;                  /* lis/addi r6, lbl_80778560 @0x8008458C @0x8008459C */
    r4 = (u32)(uintptr_t)&lbl_80732088;                  /* lis/addi r4, lbl_80732088 @0x80084590 @0x800845A0 */
    /*                              cmplw r7, r3 - the CR0 the `bge` below reads   @0x800845A4 */
    if (r7 >= r3) goto l_calls;                          /* bge  0x800845F8       @0x800845C8 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0xC8u), r6);   /* stw  r6, 200(r31)     @0x800845A8 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0xCCu), r5);   /* stw  r5, 204(r31)     @0x800845AC */
    tls_be32_st((void *)(uintptr_t)(r31 + 0xD0u), r4);   /* stw  r4, 208(r31)     @0x800845B0 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0xD4u), r0);   /* stw  r0, 212(r31)     @0x800845B4 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0xE0u), r5);   /* stw  r5, 224(r31)     @0x800845B8 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0xE4u), r5);   /* stw  r5, 228(r31)     @0x800845BC */
    tls_be32_st((void *)(uintptr_t)(r31 + 0xD8u), r5);   /* stw  r5, 216(r31)     @0x800845C0 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0xDCu), r5);   /* stw  r5, 220(r31)     @0x800845C4 */
    r0 = r3 + 0x0Fu;                                     /* addi r0, r3, 15       @0x800845CC */
    r0 = r0 - r7;                                        /* subf r0, r7, r0       @0x800845D0 */
    r0 = r0 >> 4;                                        /* srwi r0, r0, 4        @0x800845D4 */
    ctr = r0;                                            /* mtctr r0              @0x800845D8 */
    /*                              bge 0x800845F8 (the SAME CR0)                  @0x800845DC */
    do {
        tls_be32_st((void *)(uintptr_t)(r7 + 0x08u), r5);   /* stw r5, 8(r7)     @0x800845E0 */
        tls_be32_st((void *)(uintptr_t)(r7 + 0x0Cu), r5);   /* stw r5, 12(r7)    @0x800845E4 */
        tls_be32_st((void *)(uintptr_t)r7, r5);             /* stw r5, 0(r7)     @0x800845E8 */
        tls_be32_st((void *)(uintptr_t)(r7 + 0x04u), r5);   /* stw r5, 4(r7)     @0x800845EC */
        r7 = r7 + 0x10u;                                    /* addi r7, r7, 16   @0x800845F0 */
    } while (--ctr != 0u);                               /* bdnz 0x800845E0       @0x800845F4 */

l_calls:
    /* ---- 2./3. five sub-contexts, the vtable, the chain node and the flag ---------------------- */
    r3 = r31 + 0x138u;                                   /* addi r3, r31, 312     @0x800845F8 */
    field_initContext((void *)(uintptr_t)r3);            /* bl   field_initContext @0x800845FC */
    r3 = r31 + 0x150u;                                   /* addi r3, r31, 336     @0x80084600 */
    field_initContext((void *)(uintptr_t)r3);            /* bl   field_initContext @0x80084604 */
    r3 = r31 + 0x168u;                                   /* addi r3, r31, 360     @0x80084608 */
    field_initContext((void *)(uintptr_t)r3);            /* bl   field_initContext @0x8008460C */
    r3 = r31 + 0x180u;                                   /* addi r3, r31, 384     @0x80084610 */
    field_initContext((void *)(uintptr_t)r3);            /* bl   field_initContext @0x80084614 */
    r3 = r31 + 0x198u;                                   /* addi r3, r31, 408     @0x80084618 */
    field_initContext((void *)(uintptr_t)r3);            /* bl   field_initContext @0x8008461C */
    r0 = 0u;                                             /* li   r0, 0            @0x80084620 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0x1B0u), r0);  /* stw  r0, 432(r31)     @0x80084624 */
    r3 = r31;                                            /* mr   r3, r31          @0x80084628 */
    fn_80082CAC((void *)(uintptr_t)r3);                  /* bl   fn_80082CAC      @0x8008462C */
    r3 = (u32)(uintptr_t)&lbl_807C709C;                  /* lis/addi r3, lbl_807C709C @0x80084630 @0x8008463C */
    r5 = (u32)(uintptr_t)&lbl_807C7090;                  /* lis/addi r5, lbl_807C7090 @0x80084638 @0x80084644 */
    r4 = FIELD_DTOR;                                     /* lis/addi r4, dungeon_destroyContext @0x80084634 @0x80084640 */
    /* THE SHARED TRANSCRIPTION, not the tree's `__register_global_object`: the tree's writes THREE
     * HOST POINTERS (8 bytes each) through a 12-byte guest block, and `port/code/dungeon.c`'s
     * `tls_register_global_object` is the guest-layout version of the same function - ONE copy, one
     * chain head, and this is its second caller. */
    (void)tls_register_global_object((void *)(uintptr_t)r3, (void *)(uintptr_t)r4,
                                     (u8 *)(uintptr_t)r5); /* bl __register_global_object @0x80084648 */
    r0 = 1u;                                             /* li   r0, 1            @0x8008464C */
    *(u8 *)(uintptr_t)&lbl_8087EF08 = (u8)r0;            /* stb  r0, -26552(r13)  @0x80084650 */

l_tail:
    /* ---- 4. the ONLY thing every call does --------------------------------------------------- */
    r3 = (u32)(uintptr_t)&lbl_807C709C;                  /* lis/addi r3, lbl_807C709C @0x80084654 @0x8008465C */
    r4 = r30;                                            /* mr   r4, r30          @0x80084658 */
    r6 = 0u;                                             /* li   r6, 0            @0x80084660 */
    r5 = tls_be32_ld((const void *)(uintptr_t)(r3 + 0x04u)); /* lwz r5, 4(r3)     @0x80084664 */
    r3 = fn_800832AC((void *)(uintptr_t)r3, r4, r5, r6);  /* bl fn_800832AC    @0x80084668 */
    r0 = tls_be32_ld((const void *)(uintptr_t)(r1 + 0x14u)); /* lwz r0, 20(r1)    @0x8008466C */
    r31 = tls_be32_ld((const void *)(uintptr_t)(r1 + 0x0Cu)); /* lwz r31, 12(r1)  @0x80084670 */
    r30 = tls_be32_ld((const void *)(uintptr_t)(r1 + 0x08u)); /* lwz r30, 8(r1)   @0x80084674 */
    (void)r0;                                            /* mtlr r0              @0x80084678 */
    r1 = r1 + 0x10u;                                     /* addi r1, r1, 16       @0x8008467C */
    (void)r1;                                            /* blr                   @0x80084680 */
    return (void *)(uintptr_t)r3;   /* the callee's r3 IS this body's return value (main uses it) */
}

/* =============================================================================================
 * `field_initGridPoints` - THE SAME 107 INSTRUCTIONS as `mem_free`, at 0x80084A78 (+0x5A0).
 *
 * It is GENERATED from the body above by shifting every `@0x` citation 0x5A0 and changing the one
 * frame constant, because THAT IS WHAT THE TWO BODIES ARE (measured: 9 differing operand strings,
 * all branch targets +0x5A0; 12 differing asm lines, all label names). It is then verified on its
 * own - `asm_diff` 107 = 107 with 18 name-vs-encoding differences against 0x80084A78's own retail
 * stream, and `cite_diff` 107 of 107 in [0x80084A78, 0x80084C24) - so the generation is a
 * convenience, not the evidence.
 * ============================================================================================= */
void *field_initGridPoints(u32 arg) {
    u32 r1 = FIELD_R1_GRID - 0x10u;                      /* stwu r1, -16(r1)      @0x80084A78 */
    u32 r0, r3, r4, r5, r6, r7, r8, r9, ctr;
    u32 r30 = 0u, r31 = 0u;                              /* the CALLEE-SAVED entry values, DECLARED 0 */

    r0 = FIELD_LR;                                       /* mflr r0               @0x80084A7C */
    tls_be32_st((void *)(uintptr_t)(r1 + 0x14u), r0);    /* stw  r0, 20(r1)       @0x80084A80 */
    tls_be32_st((void *)(uintptr_t)(r1 + 0x0Cu), r31);   /* stw  r31, 12(r1)      @0x80084A84 */
    tls_be32_st((void *)(uintptr_t)(r1 + 0x08u), r30);   /* stw  r30, 8(r1)       @0x80084A88 */
    r30 = arg;                             /* mr   r30, r3          @0x80084A8C */
    r0 = (u32)*(const u8 *)(uintptr_t)&lbl_8087EF08;     /* lbz  r0, -26552(r13)  @0x80084A90 */
    r0 = (u32)(s32)(s8)(u8)r0;                           /* extsb. r0, r0         @0x80084A94 */
    if (r0 != 0u) goto l_tail;                           /* bne  0x80084654       @0x80084A98 */

    /* ---- 1. the static record, and the two zeroed arrays -------------------------------------- */
    r8 = (u32)(uintptr_t)&lbl_807C709C - 0x709Cu;        /* lis  r8, lbl_807C709C@ha @0x80084A9C */
    r31 = r8 + 0x709Cu;                                  /* addi r31, r8, @l      @0x80084AA4 */
    r7 = 0u;                                             /* li   r7, 0            @0x80084AA8 */
    r9 = r31 + 0x58u;                                    /* addi r9, r31, 88      @0x80084AAC */
    r3 = r31 + 0xC8u;                                    /* addi r3, r31, 200     @0x80084AB4 */
    r5 = (u32)(uintptr_t)&lbl_80778598;                  /* lis/addi r5, lbl_80778598 @0x80084AA0 @0x80084AB8 */
    r4 = (u32)(uintptr_t)&lbl_80732048;                  /* lis/addi r4, lbl_80732048 @0x80084AB0 @0x80084ABC */
    r6 = 0x20u;                                          /* li   r6, 32           @0x80084AC0 */
    r0 = 0x08u;                                          /* li   r0, 8            @0x80084AC4 */
    /*                              cmplw r9, r3 - the CR0 the `bge` below reads   @0x80084AC8 */
    if (r9 >= r3) goto l_second;                         /* bge  0x80084584       @0x80084AF4 */
    tls_be32_st((void *)(uintptr_t)(r8 + 0x709Cu), r7);  /* stw  r7, @l(r8)       @0x80084ACC */
    tls_be32_st((void *)(uintptr_t)(r31 + 0x04u), r6);   /* stw  r6, 4(r31)       @0x80084AD0 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0x38u), r5);   /* stw  r5, 56(r31)      @0x80084AD4 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0x3Cu), r7);   /* stw  r7, 60(r31)      @0x80084AD8 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0x40u), r4);   /* stw  r4, 64(r31)      @0x80084ADC */
    tls_be32_st((void *)(uintptr_t)(r31 + 0x44u), r0);   /* stw  r0, 68(r31)      @0x80084AE0 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0x50u), r7);   /* stw  r7, 80(r31)      @0x80084AE4 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0x54u), r7);   /* stw  r7, 84(r31)      @0x80084AE8 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0x48u), r7);   /* stw  r7, 72(r31)      @0x80084AEC */
    tls_be32_st((void *)(uintptr_t)(r31 + 0x4Cu), r7);   /* stw  r7, 76(r31)      @0x80084AF0 */
    r0 = r3 + 0x0Fu;                                     /* addi r0, r3, 15       @0x80084AF8 */
    r0 = r0 - r9;                                        /* subf r0, r9, r0       @0x80084AFC */
    r0 = r0 >> 4;                                        /* srwi r0, r0, 4        @0x80084B00 */
    ctr = r0;                                            /* mtctr r0              @0x80084B04 */
    /*                              bge 0x80084584 (the SAME CR0)                  @0x80084B08 */
    do {
        tls_be32_st((void *)(uintptr_t)(r9 + 0x08u), r7);   /* stw r7, 8(r9)     @0x80084B0C */
        tls_be32_st((void *)(uintptr_t)(r9 + 0x0Cu), r7);   /* stw r7, 12(r9)    @0x80084B10 */
        tls_be32_st((void *)(uintptr_t)r9, r7);             /* stw r7, 0(r9)     @0x80084B14 */
        tls_be32_st((void *)(uintptr_t)(r9 + 0x04u), r7);   /* stw r7, 4(r9)     @0x80084B18 */
        r9 = r9 + 0x10u;                                    /* addi r9, r9, 16   @0x80084B1C */
    } while (--ctr != 0u);                               /* bdnz 0x8008456C       @0x80084B20 */

l_second:
    r7 = r31 + 0xE8u;                                    /* addi r7, r31, 232     @0x80084B24 */
    r3 = r31 + 0x138u;                                   /* addi r3, r31, 312     @0x80084B28 */
    r5 = 0u;                                             /* li   r5, 0            @0x80084B34 */
    r0 = 0x06u;                                          /* li   r0, 6            @0x80084B38 */
    r6 = (u32)(uintptr_t)&lbl_80778560;                  /* lis/addi r6, lbl_80778560 @0x80084B2C @0x80084B3C */
    r4 = (u32)(uintptr_t)&lbl_80732088;                  /* lis/addi r4, lbl_80732088 @0x80084B30 @0x80084B40 */
    /*                              cmplw r7, r3 - the CR0 the `bge` below reads   @0x80084B44 */
    if (r7 >= r3) goto l_calls;                          /* bge  0x800845F8       @0x80084B68 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0xC8u), r6);   /* stw  r6, 200(r31)     @0x80084B48 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0xCCu), r5);   /* stw  r5, 204(r31)     @0x80084B4C */
    tls_be32_st((void *)(uintptr_t)(r31 + 0xD0u), r4);   /* stw  r4, 208(r31)     @0x80084B50 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0xD4u), r0);   /* stw  r0, 212(r31)     @0x80084B54 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0xE0u), r5);   /* stw  r5, 224(r31)     @0x80084B58 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0xE4u), r5);   /* stw  r5, 228(r31)     @0x80084B5C */
    tls_be32_st((void *)(uintptr_t)(r31 + 0xD8u), r5);   /* stw  r5, 216(r31)     @0x80084B60 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0xDCu), r5);   /* stw  r5, 220(r31)     @0x80084B64 */
    r0 = r3 + 0x0Fu;                                     /* addi r0, r3, 15       @0x80084B6C */
    r0 = r0 - r7;                                        /* subf r0, r7, r0       @0x80084B70 */
    r0 = r0 >> 4;                                        /* srwi r0, r0, 4        @0x80084B74 */
    ctr = r0;                                            /* mtctr r0              @0x80084B78 */
    /*                              bge 0x800845F8 (the SAME CR0)                  @0x80084B7C */
    do {
        tls_be32_st((void *)(uintptr_t)(r7 + 0x08u), r5);   /* stw r5, 8(r7)     @0x80084B80 */
        tls_be32_st((void *)(uintptr_t)(r7 + 0x0Cu), r5);   /* stw r5, 12(r7)    @0x80084B84 */
        tls_be32_st((void *)(uintptr_t)r7, r5);             /* stw r5, 0(r7)     @0x80084B88 */
        tls_be32_st((void *)(uintptr_t)(r7 + 0x04u), r5);   /* stw r5, 4(r7)     @0x80084B8C */
        r7 = r7 + 0x10u;                                    /* addi r7, r7, 16   @0x80084B90 */
    } while (--ctr != 0u);                               /* bdnz 0x800845E0       @0x80084B94 */

l_calls:
    /* ---- 2./3. five sub-contexts, the vtable, the chain node and the flag ---------------------- */
    r3 = r31 + 0x138u;                                   /* addi r3, r31, 312     @0x80084B98 */
    field_initContext((void *)(uintptr_t)r3);            /* bl   field_initContext @0x80084B9C */
    r3 = r31 + 0x150u;                                   /* addi r3, r31, 336     @0x80084BA0 */
    field_initContext((void *)(uintptr_t)r3);            /* bl   field_initContext @0x80084BA4 */
    r3 = r31 + 0x168u;                                   /* addi r3, r31, 360     @0x80084BA8 */
    field_initContext((void *)(uintptr_t)r3);            /* bl   field_initContext @0x80084BAC */
    r3 = r31 + 0x180u;                                   /* addi r3, r31, 384     @0x80084BB0 */
    field_initContext((void *)(uintptr_t)r3);            /* bl   field_initContext @0x80084BB4 */
    r3 = r31 + 0x198u;                                   /* addi r3, r31, 408     @0x80084BB8 */
    field_initContext((void *)(uintptr_t)r3);            /* bl   field_initContext @0x80084BBC */
    r0 = 0u;                                             /* li   r0, 0            @0x80084BC0 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0x1B0u), r0);  /* stw  r0, 432(r31)     @0x80084BC4 */
    r3 = r31;                                            /* mr   r3, r31          @0x80084BC8 */
    fn_80082CAC((void *)(uintptr_t)r3);                  /* bl   fn_80082CAC      @0x80084BCC */
    r3 = (u32)(uintptr_t)&lbl_807C709C;                  /* lis/addi r3, lbl_807C709C @0x80084BD0 @0x80084BDC */
    r5 = (u32)(uintptr_t)&lbl_807C7090;                  /* lis/addi r5, lbl_807C7090 @0x80084BD8 @0x80084BE4 */
    r4 = FIELD_DTOR;                                     /* lis/addi r4, dungeon_destroyContext @0x80084BD4 @0x80084BE0 */
    /* THE SHARED TRANSCRIPTION, not the tree's `__register_global_object`: the tree's writes THREE
     * HOST POINTERS (8 bytes each) through a 12-byte guest block, and `port/code/dungeon.c`'s
     * `tls_register_global_object` is the guest-layout version of the same function - ONE copy, one
     * chain head, and this is its second caller. */
    (void)tls_register_global_object((void *)(uintptr_t)r3, (void *)(uintptr_t)r4,
                                     (u8 *)(uintptr_t)r5); /* bl __register_global_object @0x80084BE8 */
    r0 = 1u;                                             /* li   r0, 1            @0x80084BEC */
    *(u8 *)(uintptr_t)&lbl_8087EF08 = (u8)r0;            /* stb  r0, -26552(r13)  @0x80084BF0 */

l_tail:
    /* ---- 4. the ONLY thing every call does --------------------------------------------------- */
    r3 = (u32)(uintptr_t)&lbl_807C709C;                  /* lis/addi r3, lbl_807C709C @0x80084BF4 @0x80084BFC */
    r4 = r30;                                            /* mr   r4, r30          @0x80084BF8 */
    r6 = 0u;                                             /* li   r6, 0            @0x80084C00 */
    r5 = tls_be32_ld((const void *)(uintptr_t)(r3 + 0x04u)); /* lwz r5, 4(r3)     @0x80084C04 */
    (void)fn_800832AC((void *)(uintptr_t)r3, r4, r5, r6);    /* bl fn_800832AC    @0x80084C08 */
    r0 = tls_be32_ld((const void *)(uintptr_t)(r1 + 0x14u)); /* lwz r0, 20(r1)    @0x80084C0C */
    r31 = tls_be32_ld((const void *)(uintptr_t)(r1 + 0x0Cu)); /* lwz r31, 12(r1)  @0x80084C10 */
    r30 = tls_be32_ld((const void *)(uintptr_t)(r1 + 0x08u)); /* lwz r30, 8(r1)   @0x80084C14 */
    (void)r0;                                            /* mtlr r0              @0x80084C18 */
    r1 = r1 + 0x10u;                                     /* addi r1, r1, 16       @0x80084C1C */
    (void)r1;                                            /* blr                   @0x80084C20 */
    return (void *)(uintptr_t)r3;
}

/* =============================================================================================
 * 5c.46 AP-HD (BATCH 54): `mem_realloc` - retail **0x800846FC**, `config/symbols.txt:1567`
 * `size:0x1B8` = **440 B**, **110 instructions**, `src/game_field.c:479`, the THIRD body in
 * `port/code/field.c` - so the unit count stays **35**.
 *
 * **IT IS ITS TWO SIBLINGS' BODY WITH ONE ARGUMENT DIFFERENT, AND THAT IS MEASURED, NOT ASSERTED.**
 * `mem_free` is 0x800844D8 (428 B, 107 instructions) and `field_initGridPoints` is 0x80084A78 (the
 * same 107 instructions +0x5A0), both landed in AP-GJ. A multiset difference of this body's 110
 * retail lines against `mem_free`'s 107 leaves EXACTLY:
 *
 *     + stwu r1,-32(r1) / addi r1,r1,32        the frame is 0x10 wider (TWO arguments to keep)
 *     + stw/lwz r29,20(r1)                     one MORE saved register
 *     + or r29,r3,r3 / or r30,r4,r4            BOTH arguments are kept
 *     + or r4,r29,r29                          the tail reads the FIRST argument
 *     + or r6,r30,r30                          ** THE TAIL'S FOURTH ARGUMENT IS THE SIZE **
 *     - li   r6,0                              ... where `mem_free` passes the constant 0
 *     + lwz r0,36(r1) / mtlr / the 5 `bc` targets (different addresses, same structure)
 *
 * So the ONE semantic difference in the whole body is `or r6, r30, r30` instead of `li r6, 0`, at
 * 0x8008488C against `mem_free`'s 0x80084660. Everything else - the lazy guard, the ~40-store
 * initialisation, the two `bdnz` zeroing loops, the five `field_initContext` calls, `fn_80082CAC`,
 * `__register_global_object` and the flag - is BYTE-FOR-BYTE the sibling's, which is why the
 * transliteration below is the sibling's with the frame widened and the tail's r6 changed. **That
 * also makes M1 of the mutation suite exact: `or r6, r30, r30` -> `li r6, 0` is `mem_free`, so the
 * SIBLING CARRYOVER is not a guess about what a transcriber might write - it is the body that is
 * already in this file, one function up.** (trap (DDDDDD): a family of equal-size neighbours
 * supplies the mutants.)
 *
 * WHAT THE BODY DOES, in the retail's own order:
 *
 *   1. `stwu`/`mflr` and FOUR prologue stores (r0 at +0x24, r31 at +0x1C, r30 at +0x18, r29 at
 *      +0x14); `r30 = r4` (the SIZE) and `r29 = r3` (the OLD block) are kept across the init.
 *   2. `lbz r0, lbl_8087EF08` / `extsb.` / `bne` -> **THE LAZY GUARD**, the body's only branch. When
 *      the byte is non-zero the whole initialisation is skipped.
 *   3. the initialisation: `r31 = &lbl_807C709C`; ten scattered constant stores; a `bdnz` loop that
 *      zeroes 28 words at `+0x58..+0xC4`; eight more scattered stores at `+0xC8..+0xE4`; a second
 *      `bdnz` loop zeroing 20 words at `+0xE8..+0x134`; five `field_initContext` calls at
 *      `+0x138/+0x150/+0x168/+0x180/+0x198`; `[+0x1B0] = 0`; `fn_80082CAC(&record)`;
 *      `__register_global_object(&record, dungeon_destroyContext, &lbl_807C7090)`; and the flag
 *      byte set to 1.
 *   4. **THE ONLY THING EVERY CALL DOES** - on BOTH paths:
 *      `fn_800832AC(&record, old, *(u32 *)(&record + 4), size)`. `mem_free` is the same call with
 *      `0` for the last argument; `mem_alloc` (landed AP-FN) is `fn_800832AC(ctx, request, ctx[4],
 *      kind)`. **So this body's semantic content is "the size travels where the sibling puts a
 *      constant".**
 *
 * THE TWO `bdnz` LOOPS ARE DO-WHILEs whose count is `(end + 15 - start) >> 4` - a compile-time 7 and
 * 5, but written FROM THE OPERANDS because that is what the instructions say. THE FRAME IS NOT
 * MODELLED beyond its four stores (nothing is passed to a callee as an address - the AP-FJ/AP-FK
 * rule). `dungeon_destroyContext` is passed as the LITERAL 0x80082BE0 because in the two harnesses a
 * FUNCTION symbol's address is a HOST address (the AP-GI rule), and `__register_global_object` is
 * `port/code/dungeon.c`'s `tls_register_global_object`, the same shared transcription its two
 * siblings use.
 *
 * THE TWO `bge` GUARDS ARE THE SAME COMPARE AND NEITHER IS EVER TAKEN: `cmplw r9, r3` sets CR0 from
 * `r31+0x58` vs `r31+0xC8`, and the `bge` that follows `mtctr` re-reads THAT CR0 (addi/subf/srwi/
 * mtctr do not touch CR0), so it is the first guard's condition, tested twice. Both are written out
 * because both are in the stream, and the case's poison makes a loop that ran one iteration short a
 * differing word rather than an assumption.
 *
 * `asm_diff` reads **110 = 110 / 440 bytes, DIFFERENCES 2**, and both are the `.sda21` spelling
 * (`lbl_8087EF08` vs `-26552(r13)`) - the body reads AND writes the flag, so the one-word spelling
 * difference appears twice. `port_body_price` reads **8 bl sites / 4 distinct targets, ALL NATIVE**,
 * **0 indirect sites**, and **8 distinct data addresses, 0 data placements needed**.
 * ============================================================================================= */
void *mem_realloc(u32 old, u32 size) {
    u32 r1 = FIELD_R1_REAL - 0x20u;                      /* stwu r1, -32(r1)      @0x800846FC */
    u32 r0, r3, r4, r5, r6, r7, r8, r9, ctr;
    u32 r29 = 0u, r30 = 0u, r31 = 0u;                    /* the CALLEE-SAVED entry values, DECLARED 0 */

    r0 = FIELD_LR;                                       /* mflr r0               @0x80084700 */
    tls_be32_st((void *)(uintptr_t)(r1 + 0x24u), r0);    /* stw  r0, 36(r1)       @0x80084704 */
    tls_be32_st((void *)(uintptr_t)(r1 + 0x1Cu), r31);   /* stw  r31, 28(r1)      @0x80084708 */
    tls_be32_st((void *)(uintptr_t)(r1 + 0x18u), r30);   /* stw  r30, 24(r1)      @0x8008470C */
    r30 = size;                                          /* or   r30, r4, r4      @0x80084710 */
    tls_be32_st((void *)(uintptr_t)(r1 + 0x14u), r29);   /* stw  r29, 20(r1)      @0x80084714 */
    r29 = old;                                           /* or   r29, r3, r3      @0x80084718 */
    r0 = (u32)*(const u8 *)(uintptr_t)&lbl_8087EF08;     /* lbz  r0, -26552(r13)  @0x8008471C */
    r0 = (u32)(s32)(s8)(u8)r0;                           /* extsb. r0, r0         @0x80084720 */
    if (r0 != 0u) goto l_tail;                           /* bne  0x80084880       @0x80084724 */

    /* ---- 1. the static record, and the two zeroed arrays -------------------------------------- */
    r8 = (u32)(uintptr_t)&lbl_807C709C - 0x709Cu;        /* lis  r8, lbl_807C709C@ha @0x80084728 */
    r31 = r8 + 0x709Cu;                                  /* addi r31, r8, @l      @0x80084730 */
    r7 = 0u;                                             /* li   r7, 0            @0x80084734 */
    r9 = r31 + 0x58u;                                    /* addi r9, r31, 88      @0x80084738 */
    r3 = r31 + 0xC8u;                                    /* addi r3, r31, 200     @0x80084740 */
    r5 = (u32)(uintptr_t)&lbl_80778598;                  /* lis/addi r5, lbl_80778598 @0x8008472C @0x80084744 */
    r4 = (u32)(uintptr_t)&lbl_80732048;                  /* lis/addi r4, lbl_80732048 @0x8008473C @0x80084748 */
    r6 = 0x20u;                                          /* li   r6, 32           @0x8008474C */
    r0 = 0x08u;                                          /* li   r0, 8            @0x80084750 */
    /*                              cmplw r9, r3 - the CR0 both `bge`s read  @0x80084754 */
    if (r9 >= r3) goto l_second;                         /* bge  0x800847B0       @0x80084780 */
    tls_be32_st((void *)(uintptr_t)(r8 + 0x709Cu), r7);  /* stw  r7, @l(r8)       @0x80084758 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0x04u), r6);   /* stw  r6, 4(r31)       @0x8008475C */
    tls_be32_st((void *)(uintptr_t)(r31 + 0x38u), r5);   /* stw  r5, 56(r31)      @0x80084760 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0x3Cu), r7);   /* stw  r7, 60(r31)      @0x80084764 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0x40u), r4);   /* stw  r4, 64(r31)      @0x80084768 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0x44u), r0);   /* stw  r0, 68(r31)      @0x8008476C */
    tls_be32_st((void *)(uintptr_t)(r31 + 0x50u), r7);   /* stw  r7, 80(r31)      @0x80084770 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0x54u), r7);   /* stw  r7, 84(r31)      @0x80084774 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0x48u), r7);   /* stw  r7, 72(r31)      @0x80084778 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0x4Cu), r7);   /* stw  r7, 76(r31)      @0x8008477C */
    r0 = r3 + 0x0Fu;                                     /* addi r0, r3, 15       @0x80084784 */
    r0 = r0 - r9;                                        /* subf r0, r9, r0       @0x80084788 */
    r0 = r0 >> 4;                                        /* srwi r0, r0, 4        @0x8008478C */
    ctr = r0;                                            /* mtctr r0              @0x80084790 */
    /*                              bge 0x800847B0 (the SAME CR0)             @0x80084794 */
    do {
        tls_be32_st((void *)(uintptr_t)(r9 + 0x08u), r7);   /* stw r7, 8(r9)     @0x80084798 */
        tls_be32_st((void *)(uintptr_t)(r9 + 0x0Cu), r7);   /* stw r7, 12(r9)    @0x8008479C */
        tls_be32_st((void *)(uintptr_t)r9, r7);             /* stw r7, 0(r9)     @0x800847A0 */
        tls_be32_st((void *)(uintptr_t)(r9 + 0x04u), r7);   /* stw r7, 4(r9)     @0x800847A4 */
        r9 = r9 + 0x10u;                                    /* addi r9, r9, 16   @0x800847A8 */
    } while (--ctr != 0u);                               /* bdnz 0x80084798       @0x800847AC */

l_second:
    r7 = r31 + 0xE8u;                                    /* addi r7, r31, 232     @0x800847B0 */
    r3 = r31 + 0x138u;                                   /* addi r3, r31, 312     @0x800847B4 */
    r5 = 0u;                                             /* li   r5, 0            @0x800847C0 */
    r0 = 0x06u;                                          /* li   r0, 6            @0x800847C4 */
    r6 = (u32)(uintptr_t)&lbl_80778560;                  /* lis/addi r6, lbl_80778560 @0x800847B8 @0x800847C8 */
    r4 = (u32)(uintptr_t)&lbl_80732088;                  /* lis/addi r4, lbl_80732088 @0x800847BC @0x800847CC */
    /*                              cmplw r7, r3 - the CR0 both `bge`s read  @0x800847D0 */
    if (r7 >= r3) goto l_calls;                          /* bge  0x80084824       @0x800847F4 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0xC8u), r6);   /* stw  r6, 200(r31)     @0x800847D4 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0xCCu), r5);   /* stw  r5, 204(r31)     @0x800847D8 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0xD0u), r4);   /* stw  r4, 208(r31)     @0x800847DC */
    tls_be32_st((void *)(uintptr_t)(r31 + 0xD4u), r0);   /* stw  r0, 212(r31)     @0x800847E0 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0xE0u), r5);   /* stw  r5, 224(r31)     @0x800847E4 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0xE4u), r5);   /* stw  r5, 228(r31)     @0x800847E8 */
    tls_be32_st((void *)(uintptr_t)(r31 + 0xD8u), r5);   /* stw  r5, 216(r31)     @0x800847EC */
    tls_be32_st((void *)(uintptr_t)(r31 + 0xDCu), r5);   /* stw  r5, 220(r31)     @0x800847F0 */
    r0 = r3 + 0x0Fu;                                     /* addi r0, r3, 15       @0x800847F8 */
    r0 = r0 - r7;                                        /* subf r0, r7, r0       @0x800847FC */
    r0 = r0 >> 4;                                        /* srwi r0, r0, 4        @0x80084800 */
    ctr = r0;                                            /* mtctr r0              @0x80084804 */
    /*                              bge 0x80084824 (the SAME CR0)             @0x80084808 */
    do {
        tls_be32_st((void *)(uintptr_t)(r7 + 0x08u), r5);   /* stw r5, 8(r7)     @0x8008480C */
        tls_be32_st((void *)(uintptr_t)(r7 + 0x0Cu), r5);   /* stw r5, 12(r7)    @0x80084810 */
        tls_be32_st((void *)(uintptr_t)r7, r5);             /* stw r5, 0(r7)     @0x80084814 */
        tls_be32_st((void *)(uintptr_t)(r7 + 0x04u), r5);   /* stw r5, 4(r7)     @0x80084818 */
        r7 = r7 + 0x10u;                                    /* addi r7, r7, 16   @0x8008481C */
    } while (--ctr != 0u);                               /* bdnz 0x8008480C       @0x80084820 */

l_calls:
    /* ---- 2./3. five sub-contexts, the vtable, the chain node and the flag ---------------------- */
    r3 = r31 + 0x138u;                                   /* addi r3, r31, 312     @0x80084824 */
    field_initContext((void *)(uintptr_t)r3);            /* bl   field_initContext @0x80084828 */
    r3 = r31 + 0x150u;                                   /* addi r3, r31, 336     @0x8008482C */
    field_initContext((void *)(uintptr_t)r3);            /* bl   field_initContext @0x80084830 */
    r3 = r31 + 0x168u;                                   /* addi r3, r31, 360     @0x80084834 */
    field_initContext((void *)(uintptr_t)r3);            /* bl   field_initContext @0x80084838 */
    r3 = r31 + 0x180u;                                   /* addi r3, r31, 384     @0x8008483C */
    field_initContext((void *)(uintptr_t)r3);            /* bl   field_initContext @0x80084840 */
    r3 = r31 + 0x198u;                                   /* addi r3, r31, 408     @0x80084844 */
    field_initContext((void *)(uintptr_t)r3);            /* bl   field_initContext @0x80084848 */
    r0 = 0u;                                             /* li   r0, 0            @0x8008484C */
    tls_be32_st((void *)(uintptr_t)(r31 + 0x1B0u), r0);  /* stw  r0, 432(r31)     @0x80084850 */
    r3 = r31;                                            /* mr   r3, r31          @0x80084854 */
    fn_80082CAC((void *)(uintptr_t)r3);                  /* bl   fn_80082CAC      @0x80084858 */
    r3 = (u32)(uintptr_t)&lbl_807C709C;                  /* lis/addi r3, lbl_807C709C @0x8008485C @0x80084868 */
    r5 = (u32)(uintptr_t)&lbl_807C7090;                  /* lis/addi r5, lbl_807C7090 @0x80084864 @0x80084870 */
    r4 = FIELD_DTOR;                                     /* lis/addi r4, dungeon_destroyContext @0x80084860 @0x8008486C */
    /* THE SHARED TRANSCRIPTION, its THIRD caller (see `mem_free`). */
    (void)tls_register_global_object((void *)(uintptr_t)r3, (void *)(uintptr_t)r4,
                                     (u8 *)(uintptr_t)r5); /* bl __register_global_object @0x80084874 */
    r0 = 1u;                                             /* li   r0, 1            @0x80084878 */
    *(u8 *)(uintptr_t)&lbl_8087EF08 = (u8)r0;            /* stb  r0, -26552(r13)  @0x8008487C */

l_tail:
    /* ---- 4. the ONLY thing every call does --------------------------------------------------- */
    /* **THE ONE INSTRUCTION THAT MAKES THIS BODY A DIFFERENT FUNCTION FROM `mem_free`**: the sibling
     * writes `li r6, 0` here; this body moves the SECOND ARGUMENT into r6. Everything else in the
     * 110 instructions is the sibling's. */
    r3 = (u32)(uintptr_t)&lbl_807C709C;                  /* lis/addi r3, lbl_807C709C @0x80084880 @0x80084888 */
    r4 = r29;                                            /* or   r4, r29, r29     @0x80084884 */
    r6 = r30;                                            /* or   r6, r30, r30     @0x8008488C */
    r5 = tls_be32_ld((const void *)(uintptr_t)(r3 + 0x04u)); /* lwz r5, 4(r3)     @0x80084890 */
    r3 = fn_800832AC((void *)(uintptr_t)r3, r4, r5, r6); /* bl fn_800832AC        @0x80084894 */
    r0 = tls_be32_ld((const void *)(uintptr_t)(r1 + 0x24u)); /* lwz r0, 36(r1)    @0x80084898 */
    r31 = tls_be32_ld((const void *)(uintptr_t)(r1 + 0x1Cu)); /* lwz r31, 28(r1)  @0x8008489C */
    r30 = tls_be32_ld((const void *)(uintptr_t)(r1 + 0x18u)); /* lwz r30, 24(r1)  @0x800848A0 */
    r29 = tls_be32_ld((const void *)(uintptr_t)(r1 + 0x14u)); /* lwz r29, 20(r1)  @0x800848A4 */
    (void)r0;                                            /* mtlr r0              @0x800848A8 */
    r1 = r1 + 0x20u;                                     /* addi r1, r1, 32       @0x800848AC */
    (void)r1;                                            /* blr                   @0x800848B0 */
    return (void *)(uintptr_t)r3;   /* the callee's r3 IS this body's return value */
}
