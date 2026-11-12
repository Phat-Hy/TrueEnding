/* =============================================================================================
 * 5c.46 AP-FQ (BATCH 15): `atn_Lockon_updateTargetTextures` - 628 PPC bytes, 157 instructions,
 * retail **0x800954DC** (the slot between `fn_80095300`+0x1DC and `fn_80095750`, and 0x274 == 628
 * matches the `asm` block's instruction count exactly).
 *
 * It is the LAST leaf of `atn_HUD_projectWorldPoints`'s closure that is not `atn_Model_updateMatrices`
 * itself, it is worth **0.282 %** of the accepted timeline, and since AP-FP it prices as a SINGLE
 * body: `python tools/port_chain.py atn_Lockon_updateTargetTextures` -> 1 body / 628 B.
 *
 * TWO READINGS, and they agree instruction for instruction:
 *   1. the `asm` block, `src/game_lockon.c:447-620`;
 *   2. `python tools/port_retail.py 0x800954DC 628 --follow` - 157 instructions in
 *      [0x800954DC, 0x80095750), with its five `bl` sites named: **`bl 0x80084320` four times is
 *      `mem_alloc`** (AP-FP's body - the closure price was right) and **`bl 0x800D5808` is
 *      `atn_LH_Texture_destructAndFree`** (`build/symbols.map` names that address `fn_800D5808`;
 *      the `asm` block's symbolic `bl` is the only place the INTENT is written down).
 *
 * WHAT IT IS. For each of `self->[0x104]` targets it resolves ONE 0x18-byte entry and updates it:
 *
 *     a = self->[0x130]                 a word ARRAY of s32 indices
 *     b = self->[0x108]                 a word ARRAY of pointers; b[i] + 0xc is the entry BASE
 *     idx = a[i]  (SIGNED: `cmpwi r0,-1 ; bc 4,1` skips the entry when idx <= -1)
 *     entry = *(u32*)(b[i] + 0xc) + idx * 0x18
 *
 *   entry->[8] holds a 0x14-byte record (five floats), allocated LAZILY by `mem_alloc(0x14, 6)` and
 *   initialised to the five `.sdata2` constants (1.0, 1.0, 0.0, 0.0, 0.0 - measured out of
 *   `orig/main.dol`, and note the LAST THREE are 0.0, so the initialisation is observable as "the
 *   words changed", not as "which constant went where");
 *   then [0] = alpha (the f32 ARGUMENT, f1), [4] = alpha, [0xc] = vec[0], [0x10] = vec[1];
 *   then, if `entry->[0x11] != 0 && entry->[4] != 0`: `atn_LH_Texture_destructAndFree(entry->[4], 1)`,
 *   `entry->[0x11] = 0` (a BYTE) and `entry->[4] = 0`;
 *   and finally `entry->[4] = target` (the r4 argument) - ALWAYS, on both the freed and the
 *   never-freed path, because the store sits below the branch.
 *
 * FOUR THINGS A RE-DERIVATION GETS WRONG:
 *   (a) THE FOUR `entry->[8] == 0` GUARDS ARE NOT ONE GUARD. `mem_alloc` is called at four separate
 *       sites, each immediately before ONE of the four stores, and each re-reads `entry->[8]` - so a
 *       body that allocated ONCE at the top would behave the same here (the first call sets [8]) and
 *       would be a different transcription for no observable reason. The port keeps the four sites,
 *       because the retail's SILENCE about a failed allocation is the interesting part: if
 *       `mem_alloc` returned 0 the next `stfs` dereferences NULL (retail `stfs f25, 0(r3)` with
 *       r3 == 0). That path is NOT driven - the case set keeps the allocator answering (see
 *       `code_cases.h`) - and it is named here rather than guarded.
 *   (b) THE LOOP IS TEST-FIRST (`b 0x800956F8` past the body to `cmpwi`), so a count of 0 writes
 *       NOTHING. A do-while writes one entry too many, which the poisoned entry array makes a
 *       differing word instead of a silent no-op.
 *   (c) `idx` IS COMPARED SIGNED and MULTIPLIED SIGNED (`mulli r0, r0, 0x18`), and the skip test is
 *       `<= -1`: idx 0 is VALID. A `cmplwi`/unsigned reading would skip nothing and stride by
 *       `0xFFFFFFE8`.
 *   (d) THE FREE'S TWO STORES RUN AFTER THE CALL, and the byte at +0x11 is cleared with `stb r25`
 *       (a BYTE) while `+4` is cleared with `stw` (a WORD) - AP-FG trap (KK) in the other direction.
 *
 * WHAT IS BORROWED RATHER THAN WRITTEN. `atn_LH_Texture_destructAndFree` is a COMPILED C body in the
 * tree (`nm build/port_be/game_depth.o` -> `T atn_LH_Texture_destructAndFree`), so the port reaches
 * it with an `extern` declaration in this unit and the REAL port links the tree's own copy. The two
 * harnesses (`probe.exe`, `code_test.exe`) have no 990 objects, so `port/platform/test_guest_stubs.c`
 * carries a transcription of it that RECORDS the call and returns `this` - which is what makes the
 * call itself comparable (the pointer and the flags are compared as a log event). Its own closure
 * (`atn_LH_Texture_release_inline` -> `atn_LoadHandle_destructor` -> `dtor_80084684`) is the tree's
 * business and is NOT re-derived here.
 *
 * The two `la r5, lbl_8087D780` / `la r6, lbl_8087D77C` argument pairs the four `mem_alloc` sites
 * build are DEAD: `mem_alloc`'s own body overwrites r5 and r6 before reading them (AP-FP's
 * `l_dispatch`: `lwz r5, 4(r3)` / `or r6, r30, r30`), and r7 is never read at all. Dropping them is
 * therefore a statement about the CALLEE, not an omission - and it is why this body introduces NO
 * data symbol for those two addresses while it does introduce five for the `.sdata2` constants.
 *
 * The ABI prologue (`stwu`/`mflr`/seven `stfd`+`psq_st` pairs/`bl _savegpr_24`) is not reconstructed:
 * this layer has no guest stack (AP-FD refusal #3), and nothing in the body reads its own frame.
 * ============================================================================================= */

#include "tls_port_types.h"
#include "tls_guest_api.h"
#include "tls_be.h"

/* the borrowed tree body - see the header note; the PORT links the tree's, the HARNESSES link the
 * transcription in `port/platform/test_guest_stubs.c` (the `depth.c`/`OSArena.c`/`GXTexture.c`
 * pattern, and the reason it is NOT in `tls_guest_api.h`: the census there would demand a definition
 * the port must not supply). */
extern void* atn_LH_Texture_destructAndFree(void* thisp, s32 flags);

void atn_Lockon_updateTargetTextures(void* selfp, void* targetp, const void* vecp, f32 alpha) {
    u32 r26 = (u32)(uintptr_t)selfp;                  /* or   r26, r3, r3   @0x80095530 */
    u32 r27 = (u32)(uintptr_t)targetp;                /* or   r27, r4, r4   @0x80095534 */
    u32 r28 = (u32)(uintptr_t)vecp;                   /* or   r28, r5, r5   @0x80095538 */
    u32 r24, r29 = 0u, r30, r31 = 0u, r3, r0, r25 = 0u;   /* li r29/r31/r25, 0 @0x80095544/4C/54 */
    f32 f25 = alpha;                                  /* fmr  f25, f1       @0x80095528 */
    f32 f26, f27, f28, f29, f30, f31;

    if (r27 == 0u)                                    /* cmpwi r4, 0 ; bc 12,2 @0x8009552C */
        return;
    r30 = tls_be32_ld((const u8*)(uintptr_t)(r26 + 0x104u));   /* lwz r30, 260(r3)  @0x80095540 */
    f27 = tls_bef32_ld(&lbl_80880B88);                /* lfs  f27, -31256(r2) @0x80095548 */
    f28 = tls_bef32_ld(&lbl_80880B8C);                /* lfs  f28, -31252(r2) @0x80095550 */
    f29 = tls_bef32_ld(&lbl_80880B90);                /* lfs  f29, -31248(r2) @0x80095558 */
    f30 = tls_bef32_ld(&lbl_80880B94);                /* lfs  f30, -31244(r2) @0x8009555C */
    f31 = tls_bef32_ld(&lbl_80880B98);                /* lfs  f31, -31240(r2) @0x80095560 */

    while (r29 < r30) {                               /* cmplw r29, r30 ; blt @0x800956F8/FC */
        u32 a = tls_be32_ld((const u8*)(uintptr_t)
                            (tls_be32_ld((const u8*)(uintptr_t)(r26 + 0x130u)) + r31));
        /*                                        lwz r3, 304(r26) ; lwzx r0, r3, r31 @0x80095568/70 */
        r3 = tls_be32_ld((const u8*)(uintptr_t)
                         (tls_be32_ld((const u8*)(uintptr_t)(r26 + 0x108u)) + r31));
        /*                                        lwz r4, 264(r26) ; lwzx r3, r4, r31 @0x8009556C/74 */
        if ((s32)a <= -1)                             /* cmpwi r0, -1 ; bc 4,1  @0x80095578/7C */
            goto lbl_next;
        r0 = (u32)((s32)a * 0x18);                    /* mulli r0, r0, 24       @0x80095580 */
        r3 = tls_be32_ld((const u8*)(uintptr_t)(r3 + 0xcu));   /* lwz r3, 12(r3) @0x80095584 */
        r24 = r3 + r0;                                /* add  r24, r3, r0       @0x80095588 */

        r0 = tls_be32_ld((const u8*)(uintptr_t)(r24 + 0x8u));  /* lwz r0, 8(r24) @0x8009558C */
        if (r0 == 0u) {                               /* cmpwi ; bc 4,2         @0x80095590/94 */
            r3 = mem_alloc(0x14u, 0x6u);              /* li/li/bl 0x80084320    @0x80095598-AC */
            if (r3 != 0u) {                           /* cmpwi r3, 0 ; bc 12,2  @0x800955B0/B4 */
                tls_bef32_st((u8*)(uintptr_t)r3, f27);        /* stfs f27, 0(r3)  @0x800955B8 */
                tls_bef32_st((u8*)(uintptr_t)(r3 + 0x4u), f28);   /* stfs f28, 4(r3)  @0x800955BC */
                tls_bef32_st((u8*)(uintptr_t)(r3 + 0x8u), f29);   /* stfs f29, 8(r3)  @0x800955C0 */
                tls_bef32_st((u8*)(uintptr_t)(r3 + 0xcu), f30);   /* stfs f30, 12(r3) @0x800955C4 */
                tls_bef32_st((u8*)(uintptr_t)(r3 + 0x10u), f31);  /* stfs f31, 16(r3) @0x800955C8 */
            }
            tls_be32_st((u8*)(uintptr_t)(r24 + 0x8u), r3);        /* stw r3, 8(r24)   @0x800955CC */
        }
        r3 = tls_be32_ld((const u8*)(uintptr_t)(r24 + 0x8u));     /* lwz r3, 8(r24)   @0x800955D0 */
        tls_bef32_st((u8*)(uintptr_t)r3, f25);                    /* stfs f25, 0(r3)  @0x800955D4 */

        r0 = tls_be32_ld((const u8*)(uintptr_t)(r24 + 0x8u));     /* lwz r0, 8(r24)   @0x800955D8 */
        if (r0 == 0u) {                               /* cmpwi ; bc 4,2         @0x800955DC/E0 */
            r3 = mem_alloc(0x14u, 0x6u);              /* the SECOND site        @0x800955E4-F8 */
            if (r3 != 0u) {                           /* cmpwi ; bc 12,2        @0x800955FC/5600 */
                tls_bef32_st((u8*)(uintptr_t)r3, f27);        /* @0x80095604 */
                tls_bef32_st((u8*)(uintptr_t)(r3 + 0x4u), f28);   /* @0x80095608 */
                tls_bef32_st((u8*)(uintptr_t)(r3 + 0x8u), f29);   /* @0x8009560C */
                tls_bef32_st((u8*)(uintptr_t)(r3 + 0xcu), f30);   /* @0x80095610 */
                tls_bef32_st((u8*)(uintptr_t)(r3 + 0x10u), f31);  /* @0x80095614 */
            }
            tls_be32_st((u8*)(uintptr_t)(r24 + 0x8u), r3);        /* @0x80095618 */
        }
        r3 = tls_be32_ld((const u8*)(uintptr_t)(r24 + 0x8u));     /* lwz r3, 8(r24)   @0x8009561C */
        tls_bef32_st((u8*)(uintptr_t)(r3 + 0x4u), f25);           /* stfs f25, 4(r3)  @0x80095620 */

        r0 = tls_be32_ld((const u8*)(uintptr_t)(r24 + 0x8u));     /* lwz r0, 8(r24)   @0x80095624 */
        f26 = tls_bef32_ld((const u8*)(uintptr_t)r28);            /* lfs  f26, 0(r28) @0x80095628 */
        if (r0 == 0u) {                               /* cmpwi ; bc 4,2         @0x8009562C/30 */
            r3 = mem_alloc(0x14u, 0x6u);              /* the THIRD site         @0x80095634-48 */
            if (r3 != 0u) {                           /* cmpwi ; bc 12,2        @0x8009564C/50 */
                tls_bef32_st((u8*)(uintptr_t)r3, f27);        /* @0x80095654 */
                tls_bef32_st((u8*)(uintptr_t)(r3 + 0x4u), f28);   /* @0x80095658 */
                tls_bef32_st((u8*)(uintptr_t)(r3 + 0x8u), f29);   /* @0x8009565C */
                tls_bef32_st((u8*)(uintptr_t)(r3 + 0xcu), f30);   /* @0x80095660 */
                tls_bef32_st((u8*)(uintptr_t)(r3 + 0x10u), f31);  /* @0x80095664 */
            }
            tls_be32_st((u8*)(uintptr_t)(r24 + 0x8u), r3);        /* @0x80095668 */
        }
        r3 = tls_be32_ld((const u8*)(uintptr_t)(r24 + 0x8u));     /* lwz r3, 8(r24)   @0x8009566C */
        tls_bef32_st((u8*)(uintptr_t)(r3 + 0xcu), f26);           /* stfs f26, 12(r3) @0x80095670 */

        r0 = tls_be32_ld((const u8*)(uintptr_t)(r24 + 0x8u));     /* lwz r0, 8(r24)   @0x80095674 */
        f26 = tls_bef32_ld((const u8*)(uintptr_t)(r28 + 0x4u));   /* lfs  f26, 4(r28) @0x80095678 */
        if (r0 == 0u) {                               /* cmpwi ; bc 4,2         @0x8009567C/80 */
            r3 = mem_alloc(0x14u, 0x6u);              /* the FOURTH site        @0x80095684-98 */
            if (r3 != 0u) {                           /* cmpwi ; bc 12,2        @0x8009569C/A0 */
                tls_bef32_st((u8*)(uintptr_t)r3, f27);        /* @0x800956A4 */
                tls_bef32_st((u8*)(uintptr_t)(r3 + 0x4u), f28);   /* @0x800956A8 */
                tls_bef32_st((u8*)(uintptr_t)(r3 + 0x8u), f29);   /* @0x800956AC */
                tls_bef32_st((u8*)(uintptr_t)(r3 + 0xcu), f30);   /* @0x800956B0 */
                tls_bef32_st((u8*)(uintptr_t)(r3 + 0x10u), f31);  /* @0x800956B4 */
            }
            tls_be32_st((u8*)(uintptr_t)(r24 + 0x8u), r3);        /* @0x800956B8 */
        }
        r3 = tls_be32_ld((const u8*)(uintptr_t)(r24 + 0x8u));     /* lwz r3, 8(r24)   @0x800956BC */
        tls_bef32_st((u8*)(uintptr_t)(r3 + 0x10u), f26);          /* stfs f26, 16(r3) @0x800956C0 */

        /* ---- the free, then the unconditional target store --------------------------------- */
        if (*(const u8*)(uintptr_t)(r24 + 0x11u) == 0u)     /* lbz r0, 17(r24) ; cmpwi ; bc 12,2 */
            goto lbl_keep;                            /*                       @0x800956C4-CC */
        r3 = tls_be32_ld((const u8*)(uintptr_t)(r24 + 0x4u));     /* lwz r3, 4(r24)   @0x800956D0 */
        if (r3 == 0u)                                 /* cmpwi r3, 0 ; bc 12,2  @0x800956D4/D8 */
            goto lbl_keep;
        (void)atn_LH_Texture_destructAndFree((void*)(uintptr_t)r3, 1);   /* li r4,1 ; bl @0x800956DC */
        *(u8*)(uintptr_t)(r24 + 0x11u) = (u8)r25;    /* stb r25, 17(r24)       @0x800956E4 */
        tls_be32_st((u8*)(uintptr_t)(r24 + 0x4u), r25);   /* stw r25, 4(r24)   @0x800956E8 */
    lbl_keep:
        tls_be32_st((u8*)(uintptr_t)(r24 + 0x4u), r27);   /* stw r27, 4(r24)   @0x800956EC */
    lbl_next:
        r31 += 0x4u;                                  /* addi r31, r31, 4       @0x800956F0 */
        r29 += 0x1u;                                  /* addi r29, r29, 1       @0x800956F4 */
    }
    /* the epilogue (@0x80095700..0x8009574C) restores f25-f31, r24-r31 and lr, and returns nothing:
     * `atn_Lockon_updateTargetTextures` is a `void` body in the tree AND in the retail (no `mr r3`). */
}
