/* =============================================================================================
 * 5c.46 AP-GT (BATCH 44): `fn_80477FA4` - retail **0x80477FA4**, `size:0x1C` = **28 B**, **7
 * instructions**, `src/game_event_cutscene_cam.c`, now `port/code/event_cutscene_cam.c`: NO frame, NO
 * callee, NO indirect dispatch, NO data reference.
 *
 * THE BODY is a FOURTH-instruction difference on a handle:
 *
 *     0x80477FA4  lwz   r3, 4(r3)      ; r3 = handle->payload
 *     0x80477FA8  cmpwi r3, 0
 *     0x80477FAC  bc 12, 2, +0xC       ; beq -> li r3,0 ; blr
 *     0x80477FB0  lwz   r3, 100(r3)    ; return payload[25]      <-- THE ONLY THING THAT VARIES
 *     0x80477FB4  blr
 *     0x80477FB8  li    r3, 0
 *     0x80477FBC  blr
 *
 * **IT IS ONE OF FOUR ADJACENT 28-BYTE BODIES, AND THE FAMILY IS A 4-BYTE-STRIDE WINDOW.** The four
 * sit at `0x80477FA4`, `0x80477FC0`, `0x80477FDC` and `0x80477FF8` - exactly `0x1C` apart - and their
 * instruction streams are IDENTICAL except for the immediate on the fourth:
 *
 *     fn_80477FDC  lwz r3,  96(r3)     payload + 96
 *     fn_80477FA4  lwz r3, 100(r3)     payload + 100   <-- THIS BODY
 *     fn_80477FF8  lwz r3, 104(r3)     payload + 104
 *     fn_80477FC0  lwz r3, 108(r3)     payload + 108
 *
 * **the ADDRESS order is not the OFFSET order** (FDC is the lowest address and the lowest offset, and
 * FC0 is the highest address but the second-highest offset), so a reader who assumes the four are in
 * field order and derives the third body's displacement from its position is wrong. The offsets are
 * what the retail prints and nothing else.
 *
 * **A WRONG DISPLACEMENT IS THE WHOLE RISK, AND IT IS INVISIBLE UNLESS THE FOUR FIELDS DIFFER.** The
 * siblings' offsets are 4 bytes apart, so a case that plants ONE value across `+96..+108` cannot tell
 * the four bodies apart at all - and a case that plants zero there makes the error coincide with the
 * NULL ARM's answer, which is also 0 (trap (BBBBBB), the shape AP-GS had, in a new place). The case
 * therefore plants a DISTINCT non-zero word at each of `+96`, `+100`, `+104` and `+108` on half its
 * rows, and on the other half plants zero at the three neighbours so that a wrong displacement shows
 * up as the null answer - both are needed, because they are different witnesses.
 *
 * **NO NAME IN THE MAP**: `config/symbols.txt` and `build/symbols.map` both call it `fn_80477FA4`
 * (size 0x1C), so the layer keeps that name. The four bodies are reached from `asm` blocks only.
 * ============================================================================================= */
#include "tls_platform.h"
#include "tls_guest_api.h"
#include "tls_be.h"

u32 fn_80477FA4(const void *handle) {
    u32 r3 = tls_be32_ld((const u8 *)handle + 0x4u);   /* lwz   r3, 0x4(r3)    @0x80477FA4 */
    if (r3 == 0u)                                       /* cmpwi r3, 0x0        @0x80477FA8 */
        return 0u;                                      /* bc 12,2 (beq)        @0x80477FAC */
                                                        /* li    r3, 0x0        @0x80477FB8 */
    return tls_be32_ld((const u8 *)(uintptr_t)(r3 + 100u));  /* lwz r3, 100(r3) @0x80477FB0 */
                                                        /* blr                  @0x80477FB4 */
                                                        /* blr                  @0x80477FBC */
}

/* =============================================================================================
 * 5c.46 AP-GU (BATCH 45): `fn_80477FC0` - retail **0x80477FC0**, `size:0x1C` = **28 B**, **7
 * instructions**, the SAME family and the SAME object as the body above.
 *
 *     0x80477FC0  lwz   r3, 4(r3)      ; the same handle head
 *     0x80477FC4  cmpwi r3, 0
 *     0x80477FC8  bc 12, 2, +0xC
 *     0x80477FCC  lwz   r3, 108(r3)    ; return payload[27]   <-- +108, not +100
 *     0x80477FD0  blr
 *     0x80477FD4  li    r3, 0
 *     0x80477FD8  blr
 *
 * **THE WHOLE BODY IS ONE IMMEDIATE DIFFERENT FROM `fn_80477FA4`'s**, and that is why it is worth a
 * batch rather than a sentence: its three wrong displacements are EXACTLY the three bodies that bracket
 * it (`+96` = `fn_80477FDC`, `+100` = `fn_80477FA4`, `+104` = `fn_80477FF8`), so a transcription that
 * "corrects" this body towards its better-known neighbour is not a typo, it is the other function - and
 * the case has to tell them apart on a window where all four words differ.
 *
 * **THE ADDRESS ORDER IS STILL NOT THE FIELD ORDER**: `0x80477FC0` is the HIGHEST address of the four
 * and reads the SECOND-HIGHEST offset, `+108`.
 * ============================================================================================= */
u32 fn_80477FC0(const void *handle) {
    u32 r3 = tls_be32_ld((const u8 *)handle + 0x4u);   /* lwz   r3, 0x4(r3)    @0x80477FC0 */
    if (r3 == 0u)                                       /* cmpwi r3, 0x0        @0x80477FC4 */
        return 0u;                                      /* bc 12,2 (beq)        @0x80477FC8 */
                                                        /* li    r3, 0x0        @0x80477FD4 */
    return tls_be32_ld((const u8 *)(uintptr_t)(r3 + 108u));  /* lwz r3, 108(r3) @0x80477FCC */
                                                        /* blr                  @0x80477FD0 */
                                                        /* blr                  @0x80477FD8 */
}

/* =============================================================================================
 * 5c.46 AP-GV (BATCH 46): THE LAST TWO MEMBERS - `fn_80477FDC` (retail **0x80477FDC**, `size:0x1C` =
 * **28 B**, 7 instructions, `lwz r3, 96(r3)`) and `fn_80477FF8` (retail **0x80477FF8**, `size:0x1C` =
 * **28 B**, 7 instructions, `lwz r3, 104(r3)`). With them the FAMILY IS COMPLETE: four bodies, one per
 * 4-byte field of the window at `payload+96..+111`.
 *
 * **THE ADDRESS ORDER AGAIN, AND THIS IS THE ONE THAT PROVES IT.** In address order the four bodies sit
 * `0x80477FA4` (+100), `0x80477FC0` (+108), `0x80477FDC` (+96), `0x80477FF8` (+104). `fn_80477FDC` is
 * therefore the LOWEST ADDRESS and reads the LOWEST OFFSET - the only member for which address order and
 * field order agree - and `fn_80477FC0` is the HIGHEST address reading the SECOND-HIGHEST offset. A
 * "sorted" family would place them 96, 100, 104, 108; this one does not, at either end.
 *
 * **THEY ARE THE FIRST TWO BODIES IN THE LAYER LANDED AS A PAIR IN ONE BATCH**, and the reason is the
 * shared case BLOCK (AP-GU's §54.1): the object and the printing are identical, the `v` axis simply moves
 * to a different one of the four window words, so the second body's proof is the first's with one
 * constant changed - and the PAIR check (four landed bodies, one planted window, four different answers)
 * is stronger than either alone.
 * ============================================================================================= */
u32 fn_80477FDC(const void *handle) {
    u32 r3 = tls_be32_ld((const u8 *)handle + 0x4u);   /* lwz   r3, 0x4(r3)    @0x80477FDC */
    if (r3 == 0u)                                       /* cmpwi r3, 0x0        @0x80477FE0 */
        return 0u;                                      /* bc 12,2 (beq)        @0x80477FE4 */
                                                        /* li    r3, 0x0        @0x80477FF0 */
    return tls_be32_ld((const u8 *)(uintptr_t)(r3 + 96u));   /* lwz r3, 96(r3)  @0x80477FE8 */
                                                        /* blr                  @0x80477FEC */
                                                        /* blr                  @0x80477FF4 */
}

u32 fn_80477FF8(const void *handle) {
    u32 r3 = tls_be32_ld((const u8 *)handle + 0x4u);   /* lwz   r3, 0x4(r3)    @0x80477FF8 */
    if (r3 == 0u)                                       /* cmpwi r3, 0x0        @0x80477FFC */
        return 0u;                                      /* bc 12,2 (beq)        @0x80478000 */
                                                        /* li    r3, 0x0        @0x8047800C */
    return tls_be32_ld((const u8 *)(uintptr_t)(r3 + 104u));  /* lwz r3, 104(r3) @0x80478004 */
                                                        /* blr                  @0x80478008 */
                                                        /* blr                  @0x80478010 */
}

/* =============================================================================================
 * 5c.46 AP-GX (BATCH 48): `fn_80478198` - retail **0x80478198**, `size:0x20` = **32 B**, **8
 * instructions**, `src/game_event_cutscene_cam.c:846` - the FIFTH body in this unit, and the
 * layer's SECOND two-level getter (the four window bodies above push `handle+4` then
 * `payload+0x60..0x6C`). **WHAT IS DIFFERENT IS THE ORDER: here the FIRST displacement (0x54) is
 * LARGER than the second (0x2C)**, so a reader who assumes the displacements ascend with depth
 * derives the pair backwards - and the two decoys the case plants exist for exactly that.
 *
 *     0x80478198  lwz   r3, 4(r3)        ; r3 = handle->payload
 *     0x8047819C  cmpwi r3, 0
 *     0x804781A0  bc 12, 2, +0x10        ; beq -> li r3,0 ; blr
 *     0x804781A4  lwz   r3, 84(r3)       ; r3 = payload[21]        <-- LEVEL 1, +0x54
 *     0x804781A8  lwz   r3, 44(r3)       ; return word at r3 + 44 <-- LEVEL 2, +0x2C
 *     0x804781AC  blr
 *     0x804781B0  li    r3, 0
 *     0x804781B4  blr
 *
 * **THE SECOND LOAD'S BASE IS THE FIRST LOAD'S RESULT**, so this is not two independent getters: the
 * word at `payload+0x54` is a POINTER to a second object, and the answer is that object's `+0x2C`
 * word. A transcription that dropped the second dereference would return the POINTER; one that
 * swapped the two displacements would read `payload+0x2C` and then THAT object's `+0x54`; one that
 * read `+0x54` twice would answer the word at `inner+0x54`, the case's own decoy. **The layer's (CCCCCC)
 * trap in its sharpest form so far**: AP-GS had the SAME displacement at two levels (`lwz` then
 * `lbz` at +4), where only the register's value separated the loads - here the two displacements are
 * DIFFERENT (0x54 then 0x2C), so the pair of numbers itself is the discriminator, and the case has
 * to plant a word at each level that the other level cannot produce.
 *
 * **THE GUARD IS ON LEVEL 1 ONLY.** Nothing checks `payload+0x54`, so a null there is a fault, not a
 * zero - which is why the case's decoy at `payload+0x2C` is a VALID GUEST POINTER (a second object)
 * rather than an arbitrary word: a displacement-swap mutation must be MEASURABLE, and a decoy of
 * 0x11111111 would make it dereference an unmapped address and fault the probe instead (the refusal
 * AP-GU wrote down for a guard-dropped mutation, in a new place).
 *
 * **NO NAME IN THE MAP, AND BOTH TABLES AGREE FOR ONCE**: `config/symbols.txt` and
 * `build/symbols.map` both call it `fn_80478198` (size 0x20), so the layer keeps that name. One of
 * its call sites is a TAIL call (`src/game_cull.c:335` is `b fn_80478198`, not `bl`), which is worth
 * knowing and changes nothing: the transliterated body still returns its word in r3.
 * ============================================================================================= */
u32 fn_80478198(const void *handle) {
    u32 r3 = tls_be32_ld((const u8 *)handle + 0x4u);          /* lwz   r3, 4(r3)     @0x80478198 */
    if (r3 == 0u)                                             /* cmpwi r3, 0x0       @0x8047819C */
        return 0u;                                            /* bc 12,2 (beq)       @0x804781A0 */
                                                              /* li    r3, 0x0       @0x804781B0 */
    r3 = tls_be32_ld((const u8 *)(uintptr_t)(r3 + 84u));      /* lwz   r3, 84(r3)    @0x804781A4 */
    return tls_be32_ld((const u8 *)(uintptr_t)(r3 + 44u));    /* lwz   r3, 44(r3)    @0x804781A8 */
                                                              /* blr                 @0x804781AC */
                                                              /* blr                 @0x804781B4 */
}
