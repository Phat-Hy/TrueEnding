/* =============================================================================================
 * 5c.46 AP-FD (BATCH 2): THE FIRST BODY IN THE QUEUE THAT IS NOT A LEAF.
 *
 * `town_updateInteractionPoints` - `src/game_town.c`, **828 PPC bytes**, **0.032 %** of the accepted
 * timeline, READY in AP-FC's graph, and on the boot path at **layer 3**. It is the head of the one
 * internal chain in the queue: landing it is what the 16 symbols behind `dtor_80084684` wait on.
 * `field_initContext` - `src/game_field.c`, 40 bytes, a leaf - is landed beside it because the
 * destructor's closure needs it (see the note at the end of this file).
 *
 * TWO INDEPENDENT READINGS, as AP-FA requires, and they AGREE instruction for instruction:
 *
 *   1. the `asm` block, `src/game_town.c:643-871` / `src/game_field.c:1008-1021`;
 *   2. the RETAL text: `build/recomp/generated/chunks/chunk_0031_text1_800801C0.c`'s per-instruction
 *      rendering at the retail addresses - `town_updateInteractionPoints` is **0x80083AD4**, 207
 *      instructions (`0x80083AD4..0x80083E0C`, the next function `fn_80083E10` starts at 0x80083E10
 *      exactly as the `src` unit's order has it). Every one of the 207 matches the `asm` block's
 *      order and operands, including the two things a re-derivation gets WRONG:
 *
 *      (a) THE REGION ORDER IS NOT ASCENDING. The seven dispatch regions are checked at object
 *          offsets 0x38, 0xc8, 0x138, **0x198, 0x150, 0x168, 0x180** - the 0x198 region is third
 *          from the end and the 0x150/0x168/0x180 three follow it. A "reasonable" hand-written
 *          version sorts them and is silently wrong whenever an id falls in two ranges.
 *      (b) `bl 0x805F3130` / `bl 0x805F3210` are `OSLockMutex` / `OSUnlockMutex`, which the
 *          decomp's assembler resolved from the same names. The RETAIL symbol map has no MSL name
 *          for them (`805F3130 000000DC fn_805F3130`), so the src `asm` block's *names* are the only
 *          place the intent is written down - which is why the transliteration calls the platform
 *          layer's transcriptions of those two bodies rather than re-implementing a lock.
 *
 * WHAT THE BODY IS. It is a container update: given a container and an id, find which of seven
 * embedded sub-containers claims the id (each has a vtable whose +0x18 and +0x14 bound the range,
 * and whose +0x10 is the "insert/remove at this id" method) and dispatch to it; a null id returns
 * immediately, and if the object publishes a mutex (a non-zero pointer at +0x1b0, the mutex itself
 * living at +0x1b4) the whole walk runs under it.
 *
 * THE SEVEN CALLS GO THROUGH `tls_guest_call` (AP-FD's new mechanism, `port/include/tls_guest_call.h`)
 * because a `bctrl` to a guest address is not a name that can be called. Unbound is a named halt.
 * ============================================================================================= */

#include "tls_platform.h"        /* OSLockMutex / OSUnlockMutex (transcribed bodies) */
#include "tls_guest_api.h"       /* the ONE prototype table (bare declarations, no trailing comment) */
#include "tls_guest_call.h"      /* AP-FD: the guest indirect call */
#include "tls_be.h"

#define GADDR(x) ((const void*)(uintptr_t)(x))

/* ---------------------------------------------------------------------------------------------
 * void field_initContext(void* self)     -- src/game_field.c:1008, 40 PPC bytes, LEAF
 *
 *   lis     r4, lbl_807785D8@ha
 *   li      r0, 0x0
 *   addi    r4, r4, lbl_807785D8@l
 *   stw     r4, 0x0(r3)          self->[0x00] = &vtable
 *   stw     r0, 0x4(r3)          self->[0x04] = 0
 *   stw     r0, 0x8(r3)
 *   stw     r0, 0xc(r3)
 *   stw     r0, 0x10(r3)
 *   stw     r0, 0x14(r3)
 *   blr
 *
 * Six stores and one address: a `lis`/`addi` pair that produces an ADDRESS is a value, so it is
 * `&lbl_807785D8` and the data layer places the symbol (AP-FB's shape). No frame, no callee.
 * ------------------------------------------------------------------------------------------- */
void field_initContext(void* obj) {
    u8* r3 = (u8*)obj;
    u32 r4 = (u32)(uintptr_t)&lbl_807785D8;     /* lis/addi lbl_807785D8@ha/@l */
    u32 r0 = 0u;                                /* li r0, 0x0                  */

    tls_be32_st(r3 + 0x0, r4);                  /* stw r4, 0x0(r3)  */
    tls_be32_st(r3 + 0x4, r0);                  /* stw r0, 0x4(r3)  */
    tls_be32_st(r3 + 0x8, r0);                  /* stw r0, 0x8(r3)  */
    tls_be32_st(r3 + 0xc, r0);                  /* stw r0, 0xc(r3)  */
    tls_be32_st(r3 + 0x10, r0);                 /* stw r0, 0x10(r3) */
    tls_be32_st(r3 + 0x14, r0);                 /* stw r0, 0x14(r3) */
}

/* ---------------------------------------------------------------------------------------------
 * void town_updateInteractionPoints(void* self, void* value)  -- src/game_town.c:643, 828 PPC bytes
 *
 * THE SECOND ARGUMENT IS A POINTER, and the census is what settled it. The first version of this
 * file declared `u32 id` (the body only ever compares r4 as an unsigned 32-bit quantity, so `u32`
 * is ABI-correct and looks right). `python tools/port_code_proto.py` then read
 *     INCOMPATIBLE  game_depth.c declares town_updateInteractionPoints(void*,void*)
 * from the tree's ONE call site, `game_depth.c:163  town_updateInteractionPoints(heap, buffer);`
 * - and the retail body agrees with the tree, not with a guess: the object `fn_80082970` builds at
 * `lbl_807C709C` is a set of ARENAS (its constructor `fn_80082CAC` hands each one a slice of
 * `OSGetMEM1ArenaHi/Lo` / `OSGetMEM2ArenaHi/Lo`), and the seven vtable slots this body calls bound
 * a range and then "release at this address". So r4 is an arena-owned ADDRESS, not an index, and
 * the port declares it the way the tree and the call site do - a guest pointer, narrowed to u32
 * inside because a guest pointer is four bytes (AP-EY pass 3).
 *
 * Register map held exactly as the body has it: r28 = self, r29 = value, r30 = mutex (or 0),
 * r31 = "this region claimed it", r12 = the vtable / the method, r3 = the argument.
 *
 * The guest's r1 frame (`stwu r1, -0x20`) is NOT reconstructed: the port runs on the host stack, and
 * the frame's only observable content is the saved r28-r31/lr that the epilogue restores, which C
 * expresses as locals. Every body landed so far is a leaf and has no frame at all; this one has a
 * frame but nothing reads it (no guest callee here takes a frame address), so the omission is named
 * rather than hidden. The retail addresses in the comments are the second reading's.
 * ------------------------------------------------------------------------------------------- */
void town_updateInteractionPoints(void* selfp, void* valuep) {
    u8* r28 = (u8*)selfp;                       /* or r28, r3, r3  @0x80083AF8 */
    u32 r29 = (u32)(uintptr_t)valuep;           /* or r29, r4, r4  @0x80083AF0 */
    u32 r0, r3, r4, r12, r30, r31;

    r4 = r29;                                   /* r4 still holds the argument */
    if (r4 == 0u)                               /* cmpwi r4, 0x0    @0x80083ADC */
        goto lbl_DF0;                           /* bc 12,2,0x80083DF0 */

    r0 = tls_be32_ld(r28 + 0x1b0);              /* lwz r0, 0x1b0(r3)  @0x80083B00 */
    if (r0 == 0u)                               /* cmpwi r0, 0x0      @0x80083B04 */
        goto lbl_868;                           /* bc 12,2,0x80083B14 */
    r30 = (u32)(uintptr_t)(r28 + 0x1b4);        /* addi r30, r3, 0x1b4 @0x80083B0C */
    goto lbl_86C;                               /* b 0x80083B18        @0x80083B10 */
lbl_868:
    r30 = 0u;                                   /* li r30, 0x0         @0x80083B14 */
lbl_86C:
    if (r30 == 0u)                              /* cmpwi r30, 0x0      @0x80083B18 */
        goto lbl_87C;                           /* bc 12,2,0x80083B28 */
    r3 = r30;                                   /* or r3, r30, r30     @0x80083B20 */
    OSLockMutex((OSMutex*)(uintptr_t)r3);       /* bl OSLockMutex      @0x80083B24 */

    /* ---- region 0x38 : entry 0x80083B28, skip-to 0x80083B68, next 0x80083B8C -------- */
lbl_87C:
    r12 = tls_be32_ld(r28 + 0x38);              /* lwz r12, 56(r28)    @0x80083B28 */
    r3 = (u32)(uintptr_t)(r28 + 0x38);          /* addi r3, r28, 56    @0x80083B2C */
    r31 = 0u;                                   /* li r31, 0x0         @0x80083B30 */
    r12 = tls_be32_ld(GADDR(r12) + 0x18);       /* lwz r12, 24(r12)    @0x80083B34 */
    r3 = tls_guest_call(r12, r3, r4);           /* mtctr/bctrl         @0x80083B38-3C */
    if (r29 < r3)                               /* cmplw r29, r3       @0x80083B40 */
        goto lbl_B68;                           /* blt                 @0x80083B44 */
    r12 = tls_be32_ld(r28 + 0x38);              /* lwz r12, 56(r28)    @0x80083B48 */
    r3 = (u32)(uintptr_t)(r28 + 0x38);          /* addi r3, r28, 56    @0x80083B4C */
    r12 = tls_be32_ld(GADDR(r12) + 0x14);       /* lwz r12, 20(r12)    @0x80083B50 */
    r3 = tls_guest_call(r12, r3, r4);           /* mtctr/bctrl         @0x80083B54-58 */
    if (r29 > r3)                               /* cmplw r29, r3       @0x80083B5C */
        goto lbl_B68;                           /* bgt                 @0x80083B60 */
    r31 = 1u;                                   /* li r31, 0x1         @0x80083B64 */
lbl_B68:
    if (r31 == 0u)                              /* cmpwi r31, 0x0      @0x80083B68 */
        goto lbl_B8C;                           /* bc 12,2,0x80083B8C */
    r12 = tls_be32_ld(r28 + 0x38);              /* lwz r12, 56(r28)    @0x80083B70 */
    r3 = (u32)(uintptr_t)(r28 + 0x38);          /* addi r3, r28, 56    @0x80083B74 */
    r4 = r29;                                   /* or r4, r29, r29     @0x80083B78 */
    r12 = tls_be32_ld(GADDR(r12) + 0x10);       /* lwz r12, 16(r12)    @0x80083B7C */
    r3 = tls_guest_call(r12, r3, r4);           /* mtctr/bctrl         @0x80083B80-84 */
    goto lbl_DE0;                               /* b 0x80083DE0        @0x80083B88 */

    /* ---- region 0xc8 : entry 0x80083B8C, skip-to 0x80083BCC, next 0x80083BF0 -------- */
lbl_B8C:
    r12 = tls_be32_ld(r28 + 0xc8);              /* lwz r12, 200(r28)   @0x80083B8C */
    r3 = (u32)(uintptr_t)(r28 + 0xc8);          /* addi r3, r28, 200   @0x80083B90 */
    r31 = 0u;                                   /* li r31, 0x0         @0x80083B94 */
    r12 = tls_be32_ld(GADDR(r12) + 0x18);       /* lwz r12, 24(r12)    @0x80083B98 */
    r3 = tls_guest_call(r12, r3, r4);           /* @0x80083B9C-A0      */
    if (r29 < r3)                               /* cmplw               @0x80083BA4 */
        goto lbl_BCC;                           /* blt                 @0x80083BA8 */
    r12 = tls_be32_ld(r28 + 0xc8);              /* lwz r12, 200(r28)   @0x80083BAC */
    r3 = (u32)(uintptr_t)(r28 + 0xc8);          /* addi r3, r28, 200   @0x80083BB0 */
    r12 = tls_be32_ld(GADDR(r12) + 0x14);       /* lwz r12, 20(r12)    @0x80083BB4 */
    r3 = tls_guest_call(r12, r3, r4);           /* @0x80083BB8-BC      */
    if (r29 > r3)                               /* cmplw               @0x80083BC0 */
        goto lbl_BCC;                           /* bgt                 @0x80083BC4 */
    r31 = 1u;                                   /* li r31, 0x1         @0x80083BC8 */
lbl_BCC:
    if (r31 == 0u)                              /* cmpwi r31, 0x0      @0x80083BCC */
        goto lbl_BF0;                           /* bc 12,2,0x80083BF0 */
    r12 = tls_be32_ld(r28 + 0xc8);              /* lwz r12, 200(r28)   @0x80083BD4 */
    r3 = (u32)(uintptr_t)(r28 + 0xc8);          /* addi r3, r28, 200   @0x80083BD8 */
    r4 = r29;                                   /* or r4, r29, r29     @0x80083BDC */
    r12 = tls_be32_ld(GADDR(r12) + 0x10);       /* lwz r12, 16(r12)    @0x80083BE0 */
    r3 = tls_guest_call(r12, r3, r4);           /* @0x80083BE4-E8      */
    goto lbl_DE0;                               /* b 0x80083DE0        @0x80083BEC */

    /* ---- region 0x138 : entry 0x80083BF0, skip-to 0x80083C30, next 0x80083C54 ------- */
lbl_BF0:
    r12 = tls_be32_ld(r28 + 0x138);             /* lwz r12, 312(r28)   @0x80083BF0 */
    r3 = (u32)(uintptr_t)(r28 + 0x138);         /* addi r3, r28, 312   @0x80083BF4 */
    r31 = 0u;                                   /* li r31, 0x0         @0x80083BF8 */
    r12 = tls_be32_ld(GADDR(r12) + 0x18);       /* lwz r12, 24(r12)    @0x80083BFC */
    r3 = tls_guest_call(r12, r3, r4);           /* @0x80083C00-04      */
    if (r29 < r3)                               /* cmplw               @0x80083C08 */
        goto lbl_C30;                           /* blt                 @0x80083C0C */
    r12 = tls_be32_ld(r28 + 0x138);             /* lwz r12, 312(r28)   @0x80083C10 */
    r3 = (u32)(uintptr_t)(r28 + 0x138);         /* addi r3, r28, 312   @0x80083C14 */
    r12 = tls_be32_ld(GADDR(r12) + 0x14);       /* lwz r12, 20(r12)    @0x80083C18 */
    r3 = tls_guest_call(r12, r3, r4);           /* @0x80083C1C-20      */
    if (r29 > r3)                               /* cmplw               @0x80083C24 */
        goto lbl_C30;                           /* bgt                 @0x80083C28 */
    r31 = 1u;                                   /* li r31, 0x1         @0x80083C2C */
lbl_C30:
    if (r31 == 0u)                              /* cmpwi r31, 0x0      @0x80083C30 */
        goto lbl_C54;                           /* bc 12,2,0x80083C54 */
    r12 = tls_be32_ld(r28 + 0x138);             /* lwz r12, 312(r28)   @0x80083C38 */
    r3 = (u32)(uintptr_t)(r28 + 0x138);         /* addi r3, r28, 312   @0x80083C3C */
    r4 = r29;                                   /* or r4, r29, r29     @0x80083C40 */
    r12 = tls_be32_ld(GADDR(r12) + 0x10);       /* lwz r12, 16(r12)    @0x80083C44 */
    r3 = tls_guest_call(r12, r3, r4);           /* @0x80083C48-4C      */
    goto lbl_DE0;                               /* b 0x80083DE0        @0x80083C50 */

    /* ---- region 0x198 : entry 0x80083C54, skip-to 0x80083C94, next 0x80083CB8 -------
     * NOTE THE ORDER: 0x198 is checked FOURTH, before 0x150/0x168/0x180. Reading (2) confirms it
     * (`lwz r12, 408(r28)` at 0x80083C54, `336(r28)` at 0x80083CB8). */
lbl_C54:
    r12 = tls_be32_ld(r28 + 0x198);             /* lwz r12, 408(r28)   @0x80083C54 */
    r3 = (u32)(uintptr_t)(r28 + 0x198);         /* addi r3, r28, 408   @0x80083C58 */
    r31 = 0u;                                   /* li r31, 0x0         @0x80083C5C */
    r12 = tls_be32_ld(GADDR(r12) + 0x18);       /* lwz r12, 24(r12)    @0x80083C60 */
    r3 = tls_guest_call(r12, r3, r4);           /* @0x80083C64-68      */
    if (r29 < r3)                               /* cmplw               @0x80083C6C */
        goto lbl_C94;                           /* blt                 @0x80083C70 */
    r12 = tls_be32_ld(r28 + 0x198);             /* lwz r12, 408(r28)   @0x80083C74 */
    r3 = (u32)(uintptr_t)(r28 + 0x198);         /* addi r3, r28, 408   @0x80083C78 */
    r12 = tls_be32_ld(GADDR(r12) + 0x14);       /* lwz r12, 20(r12)    @0x80083C7C */
    r3 = tls_guest_call(r12, r3, r4);           /* @0x80083C80-84      */
    if (r29 > r3)                               /* cmplw               @0x80083C88 */
        goto lbl_C94;                           /* bgt                 @0x80083C8C */
    r31 = 1u;                                   /* li r31, 0x1         @0x80083C90 */
lbl_C94:
    if (r31 == 0u)                              /* cmpwi r31, 0x0      @0x80083C94 */
        goto lbl_CB8;                           /* bc 12,2,0x80083CB8 */
    r12 = tls_be32_ld(r28 + 0x198);             /* lwz r12, 408(r28)   @0x80083C9C */
    r3 = (u32)(uintptr_t)(r28 + 0x198);         /* addi r3, r28, 408   @0x80083CA0 */
    r4 = r29;                                   /* or r4, r29, r29     @0x80083CA4 */
    r12 = tls_be32_ld(GADDR(r12) + 0x10);       /* lwz r12, 16(r12)    @0x80083CA8 */
    r3 = tls_guest_call(r12, r3, r4);           /* @0x80083CAC-B0      */
    goto lbl_DE0;                               /* b 0x80083DE0        @0x80083CB4 */

    /* ---- region 0x150 : entry 0x80083CB8, skip-to 0x80083CF8, next 0x80083D1C ------- */
lbl_CB8:
    r12 = tls_be32_ld(r28 + 0x150);             /* lwz r12, 336(r28)   @0x80083CB8 */
    r3 = (u32)(uintptr_t)(r28 + 0x150);         /* addi r3, r28, 336   @0x80083CBC */
    r31 = 0u;                                   /* li r31, 0x0         @0x80083CC0 */
    r12 = tls_be32_ld(GADDR(r12) + 0x18);       /* lwz r12, 24(r12)    @0x80083CC4 */
    r3 = tls_guest_call(r12, r3, r4);           /* @0x80083CC8-CC      */
    if (r29 < r3)                               /* cmplw               @0x80083CD0 */
        goto lbl_CF8;                           /* blt                 @0x80083CD4 */
    r12 = tls_be32_ld(r28 + 0x150);             /* lwz r12, 336(r28)   @0x80083CD8 */
    r3 = (u32)(uintptr_t)(r28 + 0x150);         /* addi r3, r28, 336   @0x80083CDC */
    r12 = tls_be32_ld(GADDR(r12) + 0x14);       /* lwz r12, 20(r12)    @0x80083CE0 */
    r3 = tls_guest_call(r12, r3, r4);           /* @0x80083CE4-E8      */
    if (r29 > r3)                               /* cmplw               @0x80083CEC */
        goto lbl_CF8;                           /* bgt                 @0x80083CF0 */
    r31 = 1u;                                   /* li r31, 0x1         @0x80083CF4 */
lbl_CF8:
    if (r31 == 0u)                              /* cmpwi r31, 0x0      @0x80083CF8 */
        goto lbl_D1C;                           /* bc 12,2,0x80083D1C */
    r12 = tls_be32_ld(r28 + 0x150);             /* lwz r12, 336(r28)   @0x80083D00 */
    r3 = (u32)(uintptr_t)(r28 + 0x150);         /* addi r3, r28, 336   @0x80083D04 */
    r4 = r29;                                   /* or r4, r29, r29     @0x80083D08 */
    r12 = tls_be32_ld(GADDR(r12) + 0x10);       /* lwz r12, 16(r12)    @0x80083D0C */
    r3 = tls_guest_call(r12, r3, r4);           /* @0x80083D10-14      */
    goto lbl_DE0;                               /* b 0x80083DE0        @0x80083D18 */

    /* ---- region 0x168 : entry 0x80083D1C, skip-to 0x80083D5C, next 0x80083D80 ------- */
lbl_D1C:
    r12 = tls_be32_ld(r28 + 0x168);             /* lwz r12, 360(r28)   @0x80083D1C */
    r3 = (u32)(uintptr_t)(r28 + 0x168);         /* addi r3, r28, 360   @0x80083D20 */
    r31 = 0u;                                   /* li r31, 0x0         @0x80083D24 */
    r12 = tls_be32_ld(GADDR(r12) + 0x18);       /* lwz r12, 24(r12)    @0x80083D28 */
    r3 = tls_guest_call(r12, r3, r4);           /* @0x80083D2C-30      */
    if (r29 < r3)                               /* cmplw               @0x80083D34 */
        goto lbl_D5C;                           /* blt                 @0x80083D38 */
    r12 = tls_be32_ld(r28 + 0x168);             /* lwz r12, 360(r28)   @0x80083D3C */
    r3 = (u32)(uintptr_t)(r28 + 0x168);         /* addi r3, r28, 360   @0x80083D40 */
    r12 = tls_be32_ld(GADDR(r12) + 0x14);       /* lwz r12, 20(r12)    @0x80083D44 */
    r3 = tls_guest_call(r12, r3, r4);           /* @0x80083D48-4C      */
    if (r29 > r3)                               /* cmplw               @0x80083D50 */
        goto lbl_D5C;                           /* bgt                 @0x80083D54 */
    r31 = 1u;                                   /* li r31, 0x1         @0x80083D58 */
lbl_D5C:
    if (r31 == 0u)                              /* cmpwi r31, 0x0      @0x80083D5C */
        goto lbl_D80;                           /* bc 12,2,0x80083D80 */
    r12 = tls_be32_ld(r28 + 0x168);             /* lwz r12, 360(r28)   @0x80083D64 */
    r3 = (u32)(uintptr_t)(r28 + 0x168);         /* addi r3, r28, 360   @0x80083D68 */
    r4 = r29;                                   /* or r4, r29, r29     @0x80083D6C */
    r12 = tls_be32_ld(GADDR(r12) + 0x10);       /* lwz r12, 16(r12)    @0x80083D70 */
    r3 = tls_guest_call(r12, r3, r4);           /* @0x80083D74-78      */
    goto lbl_DE0;                               /* b 0x80083DE0        @0x80083D7C */

    /* ---- region 0x180 : entry 0x80083D80, skip-to 0x80083DC0, FALLS THROUGH to 0x80083DE0 -
     * The last region has no `b` after its dispatch call: it falls into the mutex test. That
     * asymmetry is in both readings and is why this block cannot be folded into the other six. */
lbl_D80:
    r12 = tls_be32_ld(r28 + 0x180);             /* lwz r12, 384(r28)   @0x80083D80 */
    r3 = (u32)(uintptr_t)(r28 + 0x180);         /* addi r3, r28, 384   @0x80083D84 */
    r31 = 0u;                                   /* li r31, 0x0         @0x80083D88 */
    r12 = tls_be32_ld(GADDR(r12) + 0x18);       /* lwz r12, 24(r12)    @0x80083D8C */
    r3 = tls_guest_call(r12, r3, r4);           /* @0x80083D90-94      */
    if (r29 < r3)                               /* cmplw               @0x80083D98 */
        goto lbl_DC0;                           /* blt                 @0x80083D9C */
    r12 = tls_be32_ld(r28 + 0x180);             /* lwz r12, 384(r28)   @0x80083DA0 */
    r3 = (u32)(uintptr_t)(r28 + 0x180);         /* addi r3, r28, 384   @0x80083DA4 */
    r12 = tls_be32_ld(GADDR(r12) + 0x14);       /* lwz r12, 20(r12)    @0x80083DA8 */
    r3 = tls_guest_call(r12, r3, r4);           /* @0x80083DAC-B0      */
    if (r29 > r3)                               /* cmplw               @0x80083DB4 */
        goto lbl_DC0;                           /* bgt                 @0x80083DB8 */
    r31 = 1u;                                   /* li r31, 0x1         @0x80083DBC */
lbl_DC0:
    if (r31 == 0u)                              /* cmpwi r31, 0x0      @0x80083DC0 */
        goto lbl_DE0;                           /* bc 12,2,0x80083DE0 */
    r12 = tls_be32_ld(r28 + 0x180);             /* lwz r12, 384(r28)   @0x80083DC8 */
    r3 = (u32)(uintptr_t)(r28 + 0x180);         /* addi r3, r28, 384   @0x80083DCC */
    r4 = r29;                                   /* or r4, r29, r29     @0x80083DD0 */
    r12 = tls_be32_ld(GADDR(r12) + 0x10);       /* lwz r12, 16(r12)    @0x80083DD4 */
    r3 = tls_guest_call(r12, r3, r4);           /* @0x80083DD8-DC ; falls through */

lbl_DE0:
    if (r30 == 0u)                              /* cmpwi r30, 0x0      @0x80083DE0 */
        goto lbl_DF0;                           /* bc 12,2,0x80083DF0 */
    r3 = r30;                                   /* or r3, r30, r30     @0x80083DE8 */
    OSUnlockMutex((OSMutex*)(uintptr_t)r3);     /* bl OSUnlockMutex    @0x80083DEC */
lbl_DF0:
    return;                                     /* lwz x5 / mtlr / addi r1 / blr @0x80083DF0-0E0C */
}

/* =============================================================================================
 * 5c.46 AP-FN (BATCH 12): THE FIELD CONTEXT'S ALLOCATOR - `fn_800832AC`, 872 PPC bytes, 0.026 %
 * of the accepted timeline, and the body the head's closure's ROOT cannot be written without
 * (`atn_Lockon_updateTargetTextures` -> `mem_alloc` -> this).
 *
 * `src/game_town.c:37`, 218 instructions, retail 0x800832AC..0x80083614. The two readings agree
 * INSTRUCTION FOR INSTRUCTION, and this time the agreement is MECHANICAL rather than an eye pass:
 * `build/asm_diff.py` canonicalises the `asm` block against
 * `python tools/port_retail.py 0x800832AC 872 --follow` (numbers to decimal, `mr` -> `or`,
 * `subi` -> `addi -imm`, `beq`/`bne`/`bgt`/`ble` -> `bc BO, BI, <absolute target>`, `bl <name>` ->
 * its address) and reports **218 of 218 equal, DIFFERENCES: 0**. The two `bl`s are
 * OSLockMutex/OSUnlockMutex at 0x805F3130/0x805F3210 - the retail map has no MSL name for either, so
 * the `asm` block's NAMES are the only place the intent is written down (the same finding as
 * `town_updateInteractionPoints`, and the reason this file calls the platform's transcriptions).
 *
 * WHAT IT IS: the field context's `malloc`. `mem_alloc` (game_field.c) builds the singleton on first
 * use and hands THIS `(ctx, request, ctx[4], kind)`. The body takes the object's own mutex
 * (`+0x1b0` non-zero -> the mutex lives at `+0x1b4`) and then asks the sub-containers, IN A FIXED
 * ORDER, until one returns non-zero:
 *
 *     kind 0xd   -> +0x168 unconditionally, return its result
 *     kind 0xe   -> +0x180 unconditionally, return its result
 *     otherwise  -> mode word (self[0]) == 0:  +0x38 when request <= 0x60 AND self[0x3c] != 0,
 *                                              then +0xc8 when request <= 0x40 AND self[0xcc] != 0
 *                   mode word == 1:            +0xc8 when request <= 0x40 AND self[0xcc] != 0
 *                   (the mode word is loaded ONCE at 0x80083340, and the 0x80083454 arm compares
 *                    THAT register - `cmpwi r3, 1` - not a reload)
 *     kind 0x9   -> +0x198 unconditionally, return its result
 *     otherwise  -> mode 0:    +0x138, +0x150, +0x168, stop at the first non-zero
 *                   mode != 0: +0x150, +0x168,          stop at the first non-zero
 *
 * THE ORDER IS NOT THE OFFSET ORDER, AND THE TWO MODES HAVE DIFFERENT ORDERS - 0x38/0xc8 in one arm
 * against 0x138/0x150/0x168 (mode 0) or 0x150/0x168 (mode 1) in the other. That is why the case
 * generator drives every mode and every `kind` class instead of a "natural" one.
 *
 * THE SIZE BOUNDARIES ARE UNSIGNED: `cmplwi r30, 0x60` and `cmplwi r30, 0x40`, so a request of
 * 0xFFFFFFxx is larger than both and skips the small containers entirely. `cmpwi r25, 0xd` is signed,
 * but the constants are small, so no class value can alias them.
 *
 * EVERY DISPATCH IS THE SAME TEN INSTRUCTIONS and they are transcribed ONCE, in `alloc_dispatch`:
 *     lwz r12, off(r29) / lis r7, lbl_807320F4@ha / addi r3, r29, off / mr r4, r30 /
 *     lwz r12, 0xc(r12) / mr r5, r31 / mr r6, r25 / addi r7, r7, lbl_807320F4@l / mtctr / bctrl
 * so the callee is `method(self + off, request, arg3, kind, &lbl_807320F4)`. The retail varies WHICH
 * register holds the high half of the name pointer (r7 in the first two blocks, r28 in the later
 * ones) - the VALUE is the same pair, and r28 is only ever written after a call returns, so the
 * choice is unobservable. A `bctrl` to a guest address is not a name: it is `tls_guest_call5`, and an
 * unbound address is this layer's NAMED HALT.
 *
 * The ABI prologue (`stwu`/`mflr`/`stw`/`stmw r25, 0x14`) is not reconstructed - this layer has no
 * guest stack (AP-FD refusal #3). The ORACLE models the callee-saved set (AP-FH trap (a)).
 * ============================================================================================= */

/* the ten-instruction dispatch block, once */
static u32 alloc_dispatch(u32 r29, u32 off, u32 r30, u32 r31, u32 r25) {
    u32 r12, r3, r4, r5, r6, r7;

    r12 = tls_be32_ld(GADDR(r29 + off));                    /* lwz r12, off(r29)          */
    r7 = (u32)(uintptr_t)&lbl_807320F4;                     /* lis r7,@ha ; addi r7,r7,@l */
    r3 = r29 + off;                                         /* addi r3, r29, off          */
    r4 = r30;                                               /* mr r4, r30                 */
    r12 = tls_be32_ld(GADDR(r12 + 0xcu));                   /* lwz r12, 0xc(r12)          */
    r5 = r31;                                               /* mr r5, r31                 */
    r6 = r25;                                               /* mr r6, r25                 */
    return tls_guest_call5(r12, r3, r4, r5, r6, r7);        /* mtctr r12 ; bctrl          */
}

u32 fn_800832AC(void* selfp, u32 request, u32 arg3, u32 kind) {
    u32 r29 = (u32)(uintptr_t)selfp;               /* or r29, r3, r3      @0x800832BC */
    u32 r30 = request;                             /* or r30, r4, r4      @0x800832C0 */
    u32 r31 = arg3;                                /* or r31, r5, r5      @0x800832C4 */
    u32 r25 = kind;                                /* or r25, r6, r6      @0x800832C8 */
    u32 r27, r26 = 0u, r28 = 0u, r3, r0;

    r0 = tls_be32_ld(GADDR(r29 + 0x1b0u));         /* lwz r0, 0x1b0(r3)   @0x800832CC */
    if (r0 == 0u)                                  /* cmpwi r0, 0         @0x800832D0 */
        r27 = 0u;                                  /* li r27, 0           @0x800832E0 */
    else
        r27 = r29 + 0x1b4u;                        /* addi r27, r3, 0x1b4 @0x800832D8 */
    if (r27 != 0u) {                               /* cmpwi r27, 0        @0x800832E4 */
        r3 = r27;                                  /* or r3, r27, r27     @0x800832EC */
        OSLockMutex((OSMutex*)(uintptr_t)r3);      /* bl OSLockMutex      @0x800832F0 */
    }

    if (r25 == 0xdu) {                             /* cmpwi r25, 0xd      @0x800832F4 */
        r28 = alloc_dispatch(r29, 0x168u, r30, r31, r25);
        if (r27 != 0u) {                           /* cmpwi r27, 0        @0x80083324 */
            r3 = r27;                              /* or r3, r27, r27     @0x8008332C */
            OSUnlockMutex((OSMutex*)(uintptr_t)r3);/* bl OSUnlockMutex    @0x80083330 */
        }
        return r28;                                /* mr r3, r28 ; b 0x80083600 */
    }
    if (r25 == 0xeu) {                             /* cmpwi r25, 0xe      @0x80083340 */
        r26 = alloc_dispatch(r29, 0x180u, r30, r31, r25);
        if (r27 != 0u) {                           /* cmpwi r27, 0        @0x80083370 */
            r3 = r27;
            OSUnlockMutex((OSMutex*)(uintptr_t)r3);/* bl OSUnlockMutex    @0x8008337C */
        }
        return r26;                                /* mr r3, r26 ; b 0x80083600 */
    }

    r3 = tls_be32_ld(GADDR(r29 + 0x0u));           /* lwz r3, 0x0(r29)    @0x8008338C */
    if (r3 == 0u) {                                /* cmpwi r3, 0 ; bne   @0x80083390 */
        if (r30 <= 0x60u) {                        /* cmplwi r30, 0x60    @0x80083398 */
            r0 = tls_be32_ld(GADDR(r29 + 0x3cu));  /* lwz r0, 0x3c(r29)   @0x800833A0 */
            if (r0 != 0u) {                        /* cmpwi r0, 0         @0x800833A4 */
                r26 = alloc_dispatch(r29, 0x38u, r30, r31, r25);
                if (r26 != 0u) {                   /* cmpwi r3, 0         @0x800833C8 */
                    if (r27 != 0u) {               /* cmpwi r27, 0        @0x800833D0 */
                        r3 = r27;
                        OSUnlockMutex((OSMutex*)(uintptr_t)r3);   /* @0x800833D8 */
                    }
                    return r26;                    /* mr r3, r26 ; b 0x80083600 */
                }
                if (r30 <= 0x40u) {                /* cmplwi r30, 0x40    @0x800833E4 */
                    r0 = tls_be32_ld(GADDR(r29 + 0xccu));  /* lwz r0, 0xcc(r29) @0x800833EC */
                    if (r0 != 0u) {                /* cmpwi r0, 0         @0x800833F0 */
                        r26 = alloc_dispatch(r29, 0xc8u, r30, r31, r25);
                        if (r26 != 0u) {           /* cmpwi r3, 0         @0x80083414 */
                            if (r27 != 0u) {
                                r3 = r27;
                                OSUnlockMutex((OSMutex*)(uintptr_t)r3);   /* @0x80083424 */
                            }
                            return r26;
                        }
                    }
                }
            }
        }
    } else if (r3 == 1u) {                         /* cmpwi r3, 1         @0x80083454 */
        if (r30 <= 0x40u) {                        /* cmplwi r30, 0x40    @0x8008345C */
            r0 = tls_be32_ld(GADDR(r29 + 0xccu));  /* lwz r0, 0xcc(r29)   @0x80083464 */
            if (r0 != 0u) {                        /* cmpwi r0, 0         @0x80083468 */
                r26 = alloc_dispatch(r29, 0xc8u, r30, r31, r25);
                if (r26 != 0u) {                   /* cmpwi r3, 0         @0x8008348C */
                    if (r27 != 0u) {
                        r3 = r27;
                        OSUnlockMutex((OSMutex*)(uintptr_t)r3);       /* @0x8008349C */
                    }
                    return r26;
                }
            }
        }
    }

    /* ---- 0x800834BC: the class-9 arm and the two mode orders ------------------------------- */
    if (r25 == 0x9u) {                             /* cmpwi r25, 9        @0x800834BC */
        r26 = alloc_dispatch(r29, 0x198u, r30, r31, r25);
        goto lbl_alloc_unlock;                     /* b 0x80083600        @0x800834EC */
    }
    r0 = tls_be32_ld(GADDR(r29 + 0x0u));           /* lwz r0, 0x0(r29)    @0x800834C4 */
    if (r0 == 0u) {                                /* cmpwi r0, 0 ; bne   @0x800834C8 */
        r26 = alloc_dispatch(r29, 0x138u, r30, r31, r25);
        if (r26 != 0u) goto lbl_alloc_unlock;      /* cmpwi r3, 0 ; bne   @0x800834F8 */
        r26 = alloc_dispatch(r29, 0x150u, r30, r31, r25);
        if (r26 != 0u) goto lbl_alloc_unlock;      /* cmpwi r3, 0 ; bne   @0x80083524 */
        r26 = alloc_dispatch(r29, 0x168u, r30, r31, r25);
    } else {
        r26 = alloc_dispatch(r29, 0x150u, r30, r31, r25);
        if (r26 != 0u) goto lbl_alloc_unlock;      /* cmpwi r3, 0 ; bne   @0x80083548 */
        r26 = alloc_dispatch(r29, 0x168u, r30, r31, r25);
    }
lbl_alloc_unlock:
    if (r27 != 0u) {                               /* cmpwi r27, 0        @0x800835E4 */
        r3 = r27;                                  /* or r3, r27, r27     @0x800835EC */
        OSUnlockMutex((OSMutex*)(uintptr_t)r3);    /* bl OSUnlockMutex    @0x800835F0 */
    }
    return r26;                                    /* mr r3, r26          @0x800835FC */
}

/* =============================================================================================
 * WHY `field_initContext` IS HERE AND `dtor_80084684` IS NOT - THE CHAIN PRICED, NOT ASSUMED.
 *
 * AP-FC measured that all 17 BLOCKED symbols hang off `dtor_80084684` (120 B, 0.012 %) and that
 * `town_updateInteractionPoints` is the destructor's one missing callee, so the batch looked like
 * TWO bodies for 17 symbols. **It is not, and the reason is an instrument limit worth recording:**
 * `port_boot_order.py`'s universe is the LINK's undefined set, so a callee that only an `asm` body
 * calls is INVISIBLE to it. `dtor_80084684` calls `fn_80082970` - and nothing in the 990 transformed
 * units calls `fn_80082970`, so the link never names it, so the graph never saw it.
 *
 * `python tools/port_chain.py dtor_80084684` walks the `asm` bodies in `src/` instead and prices the
 * real closure:
 *
 *     d0  dtor_80084684                  120 B  0.012 %   game_field.c
 *     d1  fn_80082970                    344 B  0.000 %   game_dungeon.c
 *     d1  town_updateInteractionPoints   828 B  0.032 %   game_town.c      <-- THIS FILE
 *     d2  field_initContext               40 B  0.000 %   game_field.c     <-- THIS FILE
 *     d2  fn_80082CAC                   1536 B  0.000 %   game_dungeon.c
 *     d3  fn_80084EE8                     72 B  0.000 %   game_field.c
 *     d4  fn_8022AB18                    672 B  0.000 %   game_res_texture.c
 *     total 3 612 PPC bytes, 7 bodies
 *
 * and the last three reach OUT of that set: `fn_80082CAC` calls `OSGetMEM1ArenaHi/Lo` and
 * `OSGetMEM2ArenaHi/Lo` and `memset`; `fn_8022AB18` calls `memset` and `abort`. None of those six is
 * in the 177 either (again: nothing in the 990 units calls them), so the destructor's price is
 * **7 transliterations + 6 platform transcriptions**, i.e. 3.5x the brief's two bodies - and it is
 * REFUSED this batch rather than half-landed. `town_updateInteractionPoints` and
 * `field_initContext` are the part of that closure that closes on its own: the head has no missing
 * callee at all (`port_chain.py town_updateInteractionPoints` -> 1 body), and `field_initContext`
 * is a leaf. Both are landed above; **`dtor_80084684` is the next session's first body, and its
 * price is now measured instead of assumed.**
 * ============================================================================================= */
