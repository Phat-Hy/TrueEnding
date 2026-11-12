/* =============================================================================================
 * 5c.46 AP-FM: `src/game_focus.c`'s matrix-array walker - `fn_8009A490` (116 PPC bytes, 0.480 % of
 * the timeline, 29 instructions).
 *
 * It is a LEAF OF A LEAF: it reads no global, writes no symbol, and its whole body is two
 * `bl PSMTXConcat` calls inside a test-first loop over a COUNT of matrices. `port_chain.py
 * fn_8009A490` reads "1 body to write ... reached but already native: PSMTXConcat", which is why
 * it could be written at all: its only callee landed in AP-FL.
 *
 * THE ARGUMENT SLOTS COME FROM THE INSTRUCTION STREAM PLUS THE ONE CALLER, not from a declaration:
 * the tree declares `extern void fn_8009A490(void);` in 30 units and never calls it from C, so the
 * five registers have to be read out of the body and out of `src/game_compass.c:543`:
 *
 *     retail 0x8009A490                      src/game_compass.c (atn_Model_updateMatrices)
 *     r3 = the DESTINATION matrix array      lis r3, 0xe000           = 0xE0000000
 *     r4 = source array A (advances)         mr r4, r24
 *     r5 = source array B (advances)         mr r5, r28
 *     r6 = the COUNT                         mr r6, r3   <- area_getAreaId(...)
 *     r7 = ONE parent matrix (does NOT advance) addi r7, r26, 0x60
 *
 * so the body is `out[i] = parent * (B[i] * A[i])` for i in [0, count). Two things about that are
 * worth stating because a "reasonable" rewrite gets them wrong:
 *
 *   1. THE FIRST CONCAT'S OPERANDS ARE (r5, r4) - B first, not A. `or r3, r30, r30` after
 *      `mr r30, r5` means the SECOND source is PSMTXConcat's first matrix, i.e. out = B * A. The
 *      body never uses the names "a"/"b", so the only evidence is the register stream;
 *   2. THE PARENT MULTIPLIES ON THE LEFT: the second call is `PSMTXConcat(r29, r27, r27)` -
 *      parent * (just-written out) - and it reads and writes the SAME matrix, which is legal
 *      because PSMTXConcat loads every operand before it stores (the port's own body does; see
 *      `mtx.c`). A rewrite that used a temporary would produce the same numbers, so this is a
 *      note rather than a check - but a rewrite that swapped the order would produce DIFFERENT
 *      numbers, and `test_focus_matrices()` is what states that.
 *
 * THE LOOP IS TEST-FIRST. The `b` at 0x8009A4B4 jumps PAST the body to the `cmpwi r28, 0`, so a
 * count of 0 writes NOTHING and returns. `subi r28, r28, 1` then `cmpwi r28, 0` / `bne` is a
 * `while (count != 0) { ... --count; }`, not a do-while: the case generator drives count 0..3 and
 * the compared window is THREE matrices, so a do-while (which writes one matrix at count 0) is a
 * differing word rather than a pass.
 *
 * THE COUNT IS NOT CLAMPED, AND IT IS COMPARED SIGNED WITH ZERO. `cmpwi`/`bne` treats 0 and 0
 * alone as "no iterations"; a NEGATIVE r6 is `0xFFFFFFxx` as a u32 and the body would walk ~2^32
 * matrices into whatever follows the destination. The retail's only caller passes an AREA ID
 * (small and non-negative), so the case generator drives 0..3 and does NOT drive a negative - a
 * value that would not fail, it would run for ever. This is the same class as AP-FK's signed
 * modulus: a property of the instruction stream that no "sane input" reveals.
 *
 * THE PROLOGUE IS THE ABI, NOT THE BODY. `stwu r1,-0x20(r1)` / `mflr` / `stw` / `stmw r27,0xc(r1)`
 * and their epilogue save r27..r31 and the link register; this layer has no guest stack (AP-FD
 * refusal #3), and the five saved registers are dead outside the body. The oracle DOES model the
 * save/restore (AP-FH trap (a): a modelled call must preserve the callee-saved set).
 * ============================================================================================= */

#include "tls_guest_api.h"
#include "tls_ps.h"       /* AP-FR: the two blend loops are pure paired-single arithmetic */
#include "tls_be.h"

/* ---------------------------------------------------------------------------------------------
 * void fn_8009A490(void* dst, const void* a, const void* b, u32 count, const void* parent)
 *                                                        retail 0x8009A490, 29 instructions
 *
 *   8009A490  stwu    r1, -32(r1)        the ABI prologue (no guest stack: see above)
 *   8009A494  mflr    r0
 *   8009A498  stw     r0, 36(r1)
 *   8009A49C  stmw    r27, 12(r1)
 *   8009A4A0  or      r27, r3, r3        r27 = dst      (advances)
 *   8009A4A4  or      r31, r4, r4        r31 = a        (advances)
 *   8009A4A8  or      r30, r5, r5        r30 = b        (advances)
 *   8009A4AC  or      r28, r6, r6        r28 = count
 *   8009A4B0  or      r29, r7, r7        r29 = parent   (FIXED)
 *   8009A4B4  b       0x8009A4E8         test-first: jump to the check
 *   8009A4B8  or      r3, r30, r30       \
 *   8009A4BC  or      r4, r31, r31        > PSMTXConcat(b, a, dst)   -> dst[i] = b[i] * a[i]
 *   8009A4C0  or      r5, r27, r27       /
 *   8009A4C4  bl      0x805F89F0         PSMTXConcat
 *   8009A4C8  or      r3, r29, r29       \
 *   8009A4CC  or      r4, r27, r27        > PSMTXConcat(parent, dst, dst) -> dst[i] = parent * dst[i]
 *   8009A4D0  or      r5, r27, r27       /
 *   8009A4D4  bl      0x805F89F0         PSMTXConcat
 *   8009A4D8  addi    r27, r27, 48       dst  += 0x30 (one Mtx)
 *   8009A4DC  addi    r28, r28, -1       count -= 1
 *   8009A4E0  addi    r31, r31, 48       a    += 0x30
 *   8009A4E4  addi    r30, r30, 48       b    += 0x30
 *   8009A4E8  cmpwi   r28, 0
 *   8009A4EC  bc      4, 2, 0x8009A4B8   BO=4, BI=2 = bne (the sense bit is BO bit 3, AP-FG trap (a))
 *   8009A4F0  lmw     r27, 12(r1)        the epilogue
 *   8009A4F4  lwz     r0, 36(r1)
 *   8009A4F8  mtlr    r0
 *   8009A4FC  addi    r1, r1, 32
 *   8009A500  blr
 *
 * Two readings agree instruction for instruction: this block and
 * `python tools/port_retail.py 0x8009A490 116 --follow` (chunk_0037_text1_800981C0.c), which also
 * names the two `bl` targets as 0x805F89F0 - the address AP-FL derived for PSMTXConcat from the
 * same instruction stream, because `build/symbols.map` carries no `PSMTX*` entry at all.
 * ------------------------------------------------------------------------------------------- */
void fn_8009A490(void* dst_, const void* a_, const void* b_, u32 count, const void* parent_) {
    u8* r27 = (u8*)dst_;
    const u8* r31 = (const u8*)a_;
    const u8* r30 = (const u8*)b_;
    u32 r28 = count;
    const u8* r29 = (const u8*)parent_;

    while (r28 != 0u) {                                  /* cmpwi r28, 0 ; bne  */
        PSMTXConcat(r30, r31, r27);                      /* bl PSMTXConcat - (r3,r4,r5) = (r30,r31,r27) */
        PSMTXConcat(r29, r27, r27);                      /* bl PSMTXConcat - parent * dst, in place     */
        r27 += 0x30u;                                    /* addi r27, r27, 48   */
        r28 -= 1u;                                       /* addi r28, r28, -1   */
        r31 += 0x30u;                                    /* addi r31, r31, 48   */
        r30 += 0x30u;                                    /* addi r30, r30, 48   */
    }
}


/* =============================================================================================
 * 5c.46 AP-FO (BATCH 13): THE ARRAY WALKER'S INDEXED SIBLING - `fn_8009A504`, 128 PPC bytes,
 * 0.059 % of the accepted timeline, 32 instructions, its own closure ONE body (PSMTXConcat, native).
 *
 * `src/game_focus.c:1404`, retail 0x8009A504..0x8009A584. The two readings agree instruction for
 * instruction MECHANICALLY (`build/asm_diff.py`: 32 of 32, DIFFERENCES: 0).
 *
 * THE SAME SHAPE AS `fn_8009A490` WITH ONE MORE INDIRECTION:
 *
 *     out[i] = parent * ( B[ idx[i] ] * A[i] )          i < count
 *
 *   r3 = the DESTINATION array            (r26, advances by 0x30)
 *   r4 = source array A                   (r30, advances by 0x30)
 *   r5 = source array B, INDEXED          (r27, FIXED - the index supplies the element)
 *   r6 = the INDEX array                  (r31, advances by 4 - one WORD per iteration)
 *   r7 = the COUNT                        (r28, decremented)
 *   r8 = ONE parent matrix                (r29, FIXED)
 *
 * The index word is the only new thing, and it is a WORD (`lwz r0, 0x0(r31)` then
 * `mulli r0, r0, 0x30`): `mulli` is a SIGNED 32-bit multiply, so a negative or huge index WRAPS
 * rather than faulting, and the body has no bounds check. The case generator drives 0..3 - B holds
 * four matrices - and the tracked test states the indirection by using a PERMUTATION, because an
 * index of {0,1,2} in order is indistinguishable from no indirection at all.
 *
 * THE LOOP IS TEST-FIRST here too (`b` past the body to `cmpwi r28, 0`), so count 0 writes nothing.
 * The advances are in the retail's order (r26, r30, r31, r28) - unobservable, and kept anyway.
 *
 * `port_chain.py fn_8009A504` reads 1 body / 128 B with PSMTXConcat already native, which is why it
 * could be written straight after its sibling. Its caller is the same function
 * (`atn_Model_updateMatrices`, `src/game_compass.c:507`) that calls the indexed walker for the
 * area-id path and `fn_8009A490` for the other.
 * ============================================================================================= */
/* THE SIGNATURE IS ONE LINE ON PURPOSE: `port_chain.py`'s definition census is LINE-CONFINED (its own
 * documented constraint, so that a match cannot run out of a multi-line `#define`) and a parameter
 * list that crosses a line makes the body invisible to it - `port_chain.py fn_8009A504` read "1 body
 * to write" while this definition sat here. The port's style is one line; keep it. */
void fn_8009A504(void* out_, const void* a_, const void* b_, const u32* idx_, u32 count, const void* parent_) {
    u8* r26 = (u8*)out_;                            /* or r26, r3, r3      @0x8009A514 */
    const u8* r30 = (const u8*)a_;                  /* or r30, r4, r4      @0x8009A518 */
    const u8* r27 = (const u8*)b_;                  /* or r27, r5, r5      @0x8009A51C */
    const u32* r31 = idx_;                          /* or r31, r6, r6      @0x8009A520 */
    u32 r28 = count;                                /* or r28, r7, r7      @0x8009A524 */
    const u8* r29 = (const u8*)parent_;             /* or r29, r8, r8      @0x8009A528 */
    u32 r0, r3, r4, r5;

    while (r28 != 0u) {                             /* cmpwi r28, 0 ; bne  @0x8009A568 */
        r0 = tls_be32_ld(r31);                      /* lwz r0, 0x0(r31)    @0x8009A530 */
        r4 = (u32)(uintptr_t)r30;                   /* mr r4, r30          @0x8009A534 */
        r5 = (u32)(uintptr_t)r26;                   /* mr r5, r26          @0x8009A538 */
        r0 = r0 * 0x30u;                            /* mulli r0, r0, 48    @0x8009A53C */
        r3 = (u32)(uintptr_t)r27 + r0;              /* add r3, r27, r0     @0x8009A540 */
        PSMTXConcat((const void*)(uintptr_t)r3, (const void*)(uintptr_t)r4,
                    (void*)(uintptr_t)r5);          /* bl PSMTXConcat      @0x8009A544 */
        PSMTXConcat(r29, r26, r26);                 /* bl PSMTXConcat      @0x8009A554 */
        r26 += 0x30u;                               /* addi r26, r26, 48   @0x8009A558 */
        r30 += 0x30u;                               /* addi r30, r30, 48   @0x8009A55C */
        r31 += 1;                                   /* addi r31, r31, 4    @0x8009A560 */
        r28 -= 1u;                                  /* subi r28, r28, 1    @0x8009A564 */
    }
}


/* =============================================================================================
 * 5c.46 AP-FR (BATCH 16): THE TWO MATRIX-BLEND LOOPS - `fn_80099F74` (164 PPC bytes, 0.086 % of the
 * accepted timeline, 41 instructions, retail 0x80099F74) and `fn_8009A018` (224 B, 0.016 %, 56
 * instructions, retail 0x8009A018). They are `src/game_focus.c:1003` and `:1050`, the d2 leaves of
 * `atn_Model_updateMatrices`'s closure, and the only two members of that closure that are plain
 * PAIRED-SINGLE arithmetic rather than bookkeeping.
 *
 * THE BODIES BLEND ONE OUTPUT MATRIX FROM TWO (or THREE) SOURCE MATRICES WITH WEIGHTS FROM A RECORD:
 *
 *     fn_80099F74 :  out[i] = src[ idxA[i] ] * wA[i] + src[ idxB[i] ] * wB[i]
 *     fn_8009A018 :  out[i] = src[ idxA[i] ] * wA[i] + src[ idxB[i] ] * wB[i] + src[ idxC[i] ] * wC[i]
 *
 * with one RECORD per output matrix (`i < count`), the record arrays walked in lockstep:
 *
 *     record +0x00  (unread by both bodies)
 *     record +0x04  idxA   (a WORD, scaled by a SIGNED `mulli ..., 0x30`)
 *     record +0x08  wA     (an `lfs`: a SCALAR load, both halves)
 *     record +0x0c  idxB
 *     record +0x10  wB
 *     record +0x14  idxC   (fn_8009A018 only)   +0x18  wC   (fn_8009A018 only)
 *     stride 0x14 (fn_80099F74) / 0x1c (fn_8009A018)
 *
 * and the slots come from the INSTRUCTION STREAM PLUS THE ONE CALLER, `src/game_focus.c:1221`
 * (`fn_8009A0F8`'s tail), because the tree declares both `void fn_...(void)` and never calls them
 * from C:
 *
 *     r3 = the RECORD array (advances by 0x14 / 0x1c per iteration)
 *     r4 = the SOURCE MATRIX array (an `idx` field is a byte displacement: `mulli idx, 0x30`)
 *     r5 = the DESTINATION (`subi r5, r5, 8` then six `psq_stu 8(r5)`, i.e. writes AT r5)
 *     r6 = the COUNT, loaded into CTR once
 *
 * THREE THINGS ARE THE BODY AND A "REASONABLE" REWRITE LOSES ALL THREE:
 *
 *   1. THE LOOP IS A DO-WHILE. `mtctr r6` then `bdnz` at the BOTTOM: a count of ZERO decrements CTR
 *      to 0xFFFFFFFF and walks ~2^32 matrices, writing through whatever follows the destination.
 *      This is the MIRROR of `fn_8009A490`, whose `b` past the body makes count 0 a no-op - and the
 *      reason the case generator here drives 1..3 and NEVER 0. The retail's own caller guards it
 *      (`cmpwi r6, 0 ; beq` at `src/game_focus.c:1145`), so count 0 is unreachable in the game.
 *   2. THE RETURN VALUE IS r3 AFTER THE ADVANCES: `addi r3, r3, 20` is inside the loop and the
 *      epilogue does not restore r3, so the body RETURNS `record + count * stride`. The tree's
 *      `void` declaration hides it (the caller re-loads r3 from r28 before each call), which is why
 *      the prototype here is `u32` and the case compares the value: it is the loop's trip count made
 *      observable without a second counter.
 *   3. `psq_lux f2, r7, r4, 0, 0` IS BOTH INDEXED AND UPDATE. It computes EA = r7 + r4 and stores EA
 *      BACK INTO r7, so the five `psq_lu 8(r7)` that follow walk the matrix from its base: six pairs
 *      at +0, +8, ..., +40 = the twelve floats of a Mtx. Reading it as an indexed load that leaves
 *      r7 alone makes the five updates read from the DISPLACEMENT (a small integer) instead of the
 *      matrix, and `mulli` is SIGNED (`divw`-class asymmetry, AP-FK trap (SS)'s family) with no
 *      bounds check on either index.
 *
 * `ps_muls0` against an `lfs` OPERAND CANNOT DISTINGUISH .ps0 FROM .ps1: `lfs` writes BOTH halves of
 * the register pair (the chunk's own rendering, `oracle_ref.c`'s `o_lfs`), so a body that used
 * `ps_muls1` would produce the same numbers. That is a property of the retail, not a hole in the
 * case set - and it is stated so that nobody "fixes" it into a `ps_muls1` and calls the difference
 * untested.
 *
 * The prologue/epilogue (`stwu`/`mflr`/`stw`/`blr`) is the ABI; these bodies save nothing, so there
 * is nothing to model. Two readings agree instruction for instruction (`build/asm_diff.py`, and
 * `python tools/port_retail.py 0x80099F74 164 --follow` / `0x8009A018 224 --follow`).
 * ============================================================================================= */
static tls_ps tls_bc(f32 v) { return tls_ps_make(v, v); }   /* an `lfs` result: both halves */

/* THE SIGNATURES ARE ONE LINE ON PURPOSE (AP-FO trap (CCC)): `port_chain.py`'s definition census is
 * line-confined, and a wrapped parameter list makes a landed body read "TO WRITE" for ever. */
u32 fn_80099F74(void* rec_, const void* src_, void* out_, u32 count) {
    u8* r3 = (u8*)rec_;                             /* r3 is the RECORD and advances */
    u32 r4 = (u32)(uintptr_t)src_;                  /* r4 = the source matrix array */
    u32 r5 = (u32)(uintptr_t)out_;                  /* r5 = the destination, pre-decremented */
    u32 ctr = count;                                /* mtctr r6            @0x80099F74 */
    tls_ps f2, f3, f4, f5, f6, f7, f8, f9, f10, f11, f12, f13;
    tls_ps f0, f1;
    u32 r7, r8;

    r5 -= 8u;                                       /* addi r5, r5, -8     @0x80099F78 */
    do {
        r7 = tls_be32_ld(r3 + 0x4u) * 0x30u;        /* lwz r7, 4(r3) ; mulli r7, r7, 48 */
        r8 = tls_be32_ld(r3 + 0xcu) * 0x30u;        /* lwz r8, 12(r3) ; mulli r8, r8, 48 */
        f0 = tls_bc(tls_bef32_ld(r3 + 0x8u));       /* lfs f0, 8(r3)       @0x80099F84 */
        f1 = tls_bc(tls_bef32_ld(r3 + 0x10u));      /* lfs f1, 16(r3)      @0x80099F88 */

        r7 += r4;                                   /* psq_lux f2, r7, r4: ea = r7 + r4, r7 = ea */
        f2 = tls_psq_load((const void*)(uintptr_t)r7, 0, 0);
        r7 += 8u; f3 = tls_psq_load((const void*)(uintptr_t)r7, 0, 0);   /* psq_lu f3, 8(r7) */
        r7 += 8u; f4 = tls_psq_load((const void*)(uintptr_t)r7, 0, 0);   /* psq_lu f4, 8(r7) */
        r7 += 8u; f5 = tls_psq_load((const void*)(uintptr_t)r7, 0, 0);   /* psq_lu f5, 8(r7) */
        r7 += 8u; f6 = tls_psq_load((const void*)(uintptr_t)r7, 0, 0);   /* psq_lu f6, 8(r7) */
        r7 += 8u; f7 = tls_psq_load((const void*)(uintptr_t)r7, 0, 0);   /* psq_lu f7, 8(r7) */

        r8 += r4;                                   /* psq_lux f8, r8, r4  @0x80099FAC */
        f8 = tls_psq_load((const void*)(uintptr_t)r8, 0, 0);
        r8 += 8u; f9  = tls_psq_load((const void*)(uintptr_t)r8, 0, 0);  /* psq_lu f9,  8(r8) */
        r8 += 8u; f10 = tls_psq_load((const void*)(uintptr_t)r8, 0, 0);  /* psq_lu f10, 8(r8) */
        r8 += 8u; f11 = tls_psq_load((const void*)(uintptr_t)r8, 0, 0);  /* psq_lu f11, 8(r8) */
        r8 += 8u; f12 = tls_psq_load((const void*)(uintptr_t)r8, 0, 0);  /* psq_lu f12, 8(r8) */
        r8 += 8u; f13 = tls_psq_load((const void*)(uintptr_t)r8, 0, 0);  /* psq_lu f13, 8(r8) */

        f2 = tls_ps_muls0(f2, f0);                  /* ps_muls0 f2, f2, f0 @0x80099FC4 */
        f3 = tls_ps_muls0(f3, f0);                  /* ps_muls0 f3, f3, f0 */
        f4 = tls_ps_muls0(f4, f0);                  /* ps_muls0 f4, f4, f0 */
        f5 = tls_ps_muls0(f5, f0);                  /* ps_muls0 f5, f5, f0 */
        f6 = tls_ps_muls0(f6, f0);                  /* ps_muls0 f6, f6, f0 */
        f7 = tls_ps_muls0(f7, f0);                  /* ps_muls0 f7, f7, f0 */
        f2 = tls_ps_madds0(f8,  f1, f2);            /* ps_madds0 f2,  f8,  f1, f2 @0x80099FDC */
        f3 = tls_ps_madds0(f9,  f1, f3);            /* ps_madds0 f3,  f9,  f1, f3 */
        f4 = tls_ps_madds0(f10, f1, f4);            /* ps_madds0 f4,  f10, f1, f4 */
        f5 = tls_ps_madds0(f11, f1, f5);            /* ps_madds0 f5,  f11, f1, f5 */
        f6 = tls_ps_madds0(f12, f1, f6);            /* ps_madds0 f6,  f12, f1, f6 */
        f7 = tls_ps_madds0(f13, f1, f7);            /* ps_madds0 f7,  f13, f1, f7 */

        r5 += 8u; tls_psq_store((void*)(uintptr_t)r5, f2, 0, 0);   /* psq_stu f2, 8(r5) @0x80099FF4 */
        r5 += 8u; tls_psq_store((void*)(uintptr_t)r5, f3, 0, 0);
        r5 += 8u; tls_psq_store((void*)(uintptr_t)r5, f4, 0, 0);
        r5 += 8u; tls_psq_store((void*)(uintptr_t)r5, f5, 0, 0);
        r5 += 8u; tls_psq_store((void*)(uintptr_t)r5, f6, 0, 0);
        r5 += 8u; tls_psq_store((void*)(uintptr_t)r5, f7, 0, 0);
        r3 += 0x14u;                                /* addi r3, r3, 20    @0x8009A00C */
    } while ((ctr -= 1u) != 0u);                    /* bc 16, 0, loop = bdnz (DO-WHILE) */
    return (u32)(uintptr_t)r3;                      /* r3 is NOT restored: the return is the walk */
}

u32 fn_8009A018(void* rec_, const void* src_, void* out_, u32 count) {
    u8* r3 = (u8*)rec_;
    u32 r4 = (u32)(uintptr_t)src_;
    u32 r5 = (u32)(uintptr_t)out_;
    u32 ctr = count;                                /* mtctr r6            @0x8009A018 */
    tls_ps f2, f3, f4, f5, f6, f7, f8, f9, f10, f11, f12, f13;
    tls_ps f0, f1;
    u32 r7, r8;

    r5 -= 8u;                                       /* addi r5, r5, -8     @0x8009A01C */
    do {
        r7 = tls_be32_ld(r3 + 0x4u) * 0x30u;        /* lwz r7, 4(r3)  - the FIRST matrix */
        r8 = tls_be32_ld(r3 + 0xcu) * 0x30u;        /* lwz r8, 12(r3) - the SECOND       */
        f0 = tls_bc(tls_bef32_ld(r3 + 0x8u));       /* lfs f0, 8(r3)  */
        f1 = tls_bc(tls_bef32_ld(r3 + 0x10u));      /* lfs f1, 16(r3) */

        r7 += r4;                                   /* psq_lux f2, r7, r4 */
        f2 = tls_psq_load((const void*)(uintptr_t)r7, 0, 0);
        r7 += 8u; f3 = tls_psq_load((const void*)(uintptr_t)r7, 0, 0);
        r7 += 8u; f4 = tls_psq_load((const void*)(uintptr_t)r7, 0, 0);
        r7 += 8u; f5 = tls_psq_load((const void*)(uintptr_t)r7, 0, 0);
        r7 += 8u; f6 = tls_psq_load((const void*)(uintptr_t)r7, 0, 0);
        r7 += 8u; f7 = tls_psq_load((const void*)(uintptr_t)r7, 0, 0);

        r8 += r4;                                   /* psq_lux f8, r8, r4 */
        f8 = tls_psq_load((const void*)(uintptr_t)r8, 0, 0);
        r8 += 8u; f9  = tls_psq_load((const void*)(uintptr_t)r8, 0, 0);
        r8 += 8u; f10 = tls_psq_load((const void*)(uintptr_t)r8, 0, 0);
        r8 += 8u; f11 = tls_psq_load((const void*)(uintptr_t)r8, 0, 0);
        r8 += 8u; f12 = tls_psq_load((const void*)(uintptr_t)r8, 0, 0);
        r8 += 8u; f13 = tls_psq_load((const void*)(uintptr_t)r8, 0, 0);

        f2 = tls_ps_muls0(f2, f0);
        f3 = tls_ps_muls0(f3, f0);
        f4 = tls_ps_muls0(f4, f0);
        f5 = tls_ps_muls0(f5, f0);
        f6 = tls_ps_muls0(f6, f0);
        f7 = tls_ps_muls0(f7, f0);
        f2 = tls_ps_madds0(f8,  f1, f2);
        f3 = tls_ps_madds0(f9,  f1, f3);
        f4 = tls_ps_madds0(f10, f1, f4);
        f5 = tls_ps_madds0(f11, f1, f5);
        f6 = tls_ps_madds0(f12, f1, f6);
        f7 = tls_ps_madds0(f13, f1, f7);

        /* THE THIRD TERM, and it RE-USES f8..f13 as the loads: the two accumulated values are
         * already in f2..f7, so the third matrix's six pairs can overwrite the second's. */
        r8 = tls_be32_ld(r3 + 0x14u) * 0x30u;       /* lwz r8, 20(r3)  @0x8009A098 */
        f1 = tls_bc(tls_bef32_ld(r3 + 0x18u));      /* lfs f1, 24(r3)  @0x8009A09C */
        r8 += r4;                                   /* psq_lux f8, r8, r4 */
        f8 = tls_psq_load((const void*)(uintptr_t)r8, 0, 0);
        r8 += 8u; f9  = tls_psq_load((const void*)(uintptr_t)r8, 0, 0);
        r8 += 8u; f10 = tls_psq_load((const void*)(uintptr_t)r8, 0, 0);
        r8 += 8u; f11 = tls_psq_load((const void*)(uintptr_t)r8, 0, 0);
        r8 += 8u; f12 = tls_psq_load((const void*)(uintptr_t)r8, 0, 0);
        r8 += 8u; f13 = tls_psq_load((const void*)(uintptr_t)r8, 0, 0);
        f2 = tls_ps_madds0(f8,  f1, f2);
        f3 = tls_ps_madds0(f9,  f1, f3);
        f4 = tls_ps_madds0(f10, f1, f4);
        f5 = tls_ps_madds0(f11, f1, f5);
        f6 = tls_ps_madds0(f12, f1, f6);
        f7 = tls_ps_madds0(f13, f1, f7);

        r5 += 8u; tls_psq_store((void*)(uintptr_t)r5, f2, 0, 0);
        r5 += 8u; tls_psq_store((void*)(uintptr_t)r5, f3, 0, 0);
        r5 += 8u; tls_psq_store((void*)(uintptr_t)r5, f4, 0, 0);
        r5 += 8u; tls_psq_store((void*)(uintptr_t)r5, f5, 0, 0);
        r5 += 8u; tls_psq_store((void*)(uintptr_t)r5, f6, 0, 0);
        r5 += 8u; tls_psq_store((void*)(uintptr_t)r5, f7, 0, 0);
        r3 += 0x1cu;                                /* addi r3, r3, 28    @0x8009A0FC */
    } while ((ctr -= 1u) != 0u);
    return (u32)(uintptr_t)r3;
}
/* =============================================================================================
 * 5c.46 AP-FW (BATCH 21): `fn_8009A0F8` (456 PPC bytes, 114 instructions, retail 0x8009A0F8,
 * `src/game_focus.c:1112`) and `fn_8009A2C0` (464 B, 116, retail 0x8009A2C0, `:1239`) - THE FOCUS
 * PIPELINE, and the last two leaves of `atn_Model_updateMatrices`'s closure before `fn_800910D4`.
 *
 * They are the SAME PROGRAM over two different record/blend pairs, and the whole point of them is a
 * DOUBLE-BUFFERED LOCKED-CACHE PIPELINE: slice the caller's records into runs of at most 32, DMA
 * each run into one of TWO locked-cache buffers, blend the run the PREVIOUS iteration loaded while
 * the next one is being fetched, and wait on the queue once per iteration.
 *
 *     pp = the state block the body keeps on its own frame (cursor, remaining, i, base[2], table[2])
 *     base[0] = 0xE0001800        base[1] = 0xE0001AA0 (A0F8) / 0xE0001BA0 (A2C0)
 *     n = min(count, 32);  table[0] = cursor & 31
 *     fn_805ED460(base[0], cursor & ~31, n * STRIDE)                    PRIME buffer 0
 *     cursor += n * STRIDE;  remaining -= n
 *     do {
 *         n  = min(r26, 32)                       r26 counts down from the CALLER'S count
 *         rec = base[i] + table[i] * STRIDE       the OLD i, i.e. the buffer primed LAST time
 *         i  = (i + 1) & 1
 *         if (min(remaining, 32) != 0) {
 *             table[i] = cursor & 31
 *             queued = fn_805ED460(base[i], cursor & ~31, min(remaining,32) * STRIDE)
 *             cursor += ...; remaining -= ...
 *         } else queued = 0
 *         fn_805ED5A0(queued)
 *         fn_80099F74 / fn_8009A018(rec, src, dst, n)
 *         dst += n * 0x30
 *     } while ((r26 -= n) > 0)
 *
 * THE FOUR DIFFERENCES BETWEEN THEM ARE THE SPECIFICATION, and each is one word in the stream:
 *
 *   |                       | fn_8009A0F8                    | fn_8009A2C0                    |
 *   | record stride         | 0x14 (`mulli ..., 20`)         | 0x1c (`mulli ..., 28`)         |
 *   | second LC buffer      | 0xE0001AA0                     | 0xE0001BA0                     |
 *   | blend                 | `fn_80099F74` (two terms)      | `fn_8009A018` (three terms)    |
 *   | destination           | r3 IS the array (`add r24`)    | r3 is the ADDRESS of a POINTER |
 *   |                       |                                | (`lwz r5, 0(r24)`, `stw` back) |
 *
 * **THE LAST ROW IS TRAP (QQQ) AGAIN, IN A SECOND BODY**: `fn_8009A2C0` reads `*(u32*)r24` for the
 * blend's destination and stores `*(u32*)r24 + n*0x30` back at the bottom, so its first argument is
 * the address of a pointer word - and the blend in the FIRST iteration reads the pointer AFTER
 * `fn_805ED5A0` has returned, i.e. the two loads are separated by a call (`lwz r5, 0(r24)` at
 * 0x8009A44C is BELOW the `bl` at 0x8009A448). A transcription that hoisted the pointer above the
 * call would be right today and wrong the moment the wait can modify it (trap (EEE)'s family).
 *
 * **THE `(ptr & 31) * 0x14` RECORD FIX IS NOT A BYTE OFFSET** (the brief says to transcribe it, not
 * fix it): `table[i] = cursor & 31` is the CURSOR's offset inside its 32-byte block, and
 * `rec = base[i] + table[i] * STRIDE` multiplies it by the RECORD STRIDE. It is not
 * `cursor & ~31` (that is the DMA's source, and the body computes BOTH from the same word).
 *
 * **THE COMPARISONS ARE SIGNED AND THAT IS LOAD-BEARING.** `cmpwi` is used throughout: a count >= 32
 * is `count >= 32` SIGNED, and `subf. / bc 12,1` is `(s32)(r26 - n) > 0`. So a count with the top
 * bit set is a NEGATIVE count, which does not take the `count >= 32` path, does not stop the loop,
 * and turns the first `mulli n, 20` into a huge byte count - a wild DMA, not a failure. **The case
 * set never drives it** (AP-FM's unclamped count; AP-FK's signed modulus): it is DERIVED here.
 *
 * THE PROLOGUE IS THE ABI (`stwu`/`mflr`/`stmw r24`/`lmw`/`mtlr`): this layer has no guest stack
 * (AP-FD refusal #3), so the eight saved registers are C locals and the five-word state block plus
 * the two-word table are C locals too - nothing takes their address in a way that can be observed.
 *
 * THE TWO CALLEES: `fn_805ED460` is a COMPILED C body in the 990 tree (`src/OSCache.c:248`), so the
 * layer declares it and the harnesses get the transcription in `port/platform/test_guest_stubs.c`
 * (§24.3's rule). `fn_805ED5A0`, `fn_80099F74` and `fn_8009A018` are native (AP-FS/AP-FR).
 *
 * Two readings agree instruction for instruction: this block and
 * `python tools/port_retail.py 0x8009A0F8 456 --follow` / `0x8009A2C0 464 --follow`.
 * ============================================================================================= */
/* the tree's own body, COMPILED, with the tree's types (revolution/os/OSCache.h:27) and the
 * harness transcription in port/platform/test_guest_stubs.c */
u32 fn_805ED460(void* dest, void* src, u32 nBytes);

void fn_8009A0F8(void* dst_, const void* src_, u32 cursor_, u32 count) {
    u32 r24 = (u32)(uintptr_t)dst_;               /* or r24, r3, r3        @0x8009A10C */
    u32 r25 = (u32)(uintptr_t)src_;               /* or r25, r4, r4        @0x8009A110 */
    u32 r26 = count;                              /* or r26, r6, r6        @0x8009A114 */
    u32 r27, r28, r29, r30;
    u32 cursor, remaining, i, base[2], table[2];
    u32 r0, r3, r4, r5, r6;

    if (count == 0u)                              /* cmpwi r6, 0 ; bc 12,2 @0x8009A118 */
        return;
    r3 = 0xE0000000u;                             /* lis r3, -8192         @0x8009A11C */
    r4 = r3 + 0x1800u;                            /* addi r4, r3, 6144     @0x8009A124 */
    r0 = r3 + 0x1AA0u;                            /* addi r0, r3, 6816     @0x8009A12C */
    cursor = cursor_;                             /* stw r5, 8(r1)         @0x8009A130 */
    r27 = 32u;                                    /* li r27, 32            @0x8009A134 */
    remaining = count;                            /* stw r6, 12(r1)        @0x8009A138 */
    i = 0u;                                       /* stw r7, 16(r1)        @0x8009A13C */
    base[0] = r4;                                 /* stw r4, 20(r1)        @0x8009A140 */
    base[1] = r0;                                 /* stw r0, 24(r1)        @0x8009A144 */
    if ((s32)count < 32)                          /* cmpwi r6, 32 ; bc 4,0 @0x8009A148 */
        r27 = r26;                                /* or r27, r26, r26      @0x8009A14C */
    if (r27 != 0u) {                              /* cmpwi r27, 0 ; bc 12,2 @0x8009A154 */
        table[i] = cursor & 0x1Fu;                /* rlwinm r4,r4,0,27,31 ; stwx @0x8009A16C */
        r5 = r27 * 20u;                           /* mulli r5, r27, 20     @0x8009A174 */
        r3 = base[i];                             /* lwzx r3, r3, r7       @0x8009A188 */
        r4 = cursor - table[i];                   /* lwzx r4, r6, r7 ; subf @0x8009A18C */
        fn_805ED460((void*)(uintptr_t)r3, (void*)(uintptr_t)r4, r5);   /* bl @0x8009A190 */
        r3 = cursor + r27 * 20u;                  /* mulli r3, r27, 20 ; add r3,r4,r3 @0x8009A1A0 */
        remaining -= r27;                         /* subf r0, r27, r0      @0x8009A1A4 */
        cursor = r3;                              /* stw r3, 8(r1)         @0x8009A1A8 */
    }
    r27 = 0u;                                     /* li r27, 0             @0x8009A1B4 */
    do {
        if ((s32)r26 > 32)                        /* cmpwi r26, 32 ; bc 12,1 @0x8009A1B8 */
            r29 = 32u;                            /* li r29, 32            @0x8009A1BC */
        else
            r29 = r26;                            /* or r29, r26, r26       @0x8009A1C4 */
        r5 = base[i];                             /* lwz r5, 12(r5)        @0x8009A1F4 */
        r4 = table[i];                            /* lwz r4, 20(r5)        @0x8009A1E8 */
        r4 = r4 * 20u;                            /* mulli r4, r4, 20      @0x8009A1F8 */
        r3 = (i + 1u) >> 31;                      /* rlwinm r3,r0,1,31,31  @0x8009A1EC */
        r0 = (i + 1u) & 1u;                       /* rlwinm r0,r0,0,31,31  @0x8009A1F0 */
        r0 = r0 ^ r3;                             /* xor r0, r0, r3        @0x8009A1FC */
        r0 = r0 - r3;                             /* subf r0, r3, r0       @0x8009A200 */
        i = r0;                                   /* stw r0, 16(r1)        @0x8009A204 */
        r28 = r5 + r4;                            /* add r28, r5, r4       @0x8009A208 */
        r6 = remaining;                           /* lwz r6, 12(r1)        @0x8009A1D0 */
        if ((s32)r6 >= 32)                        /* cmpwi r6, 32 ; bc 4,0 @0x8009A1E4 */
            r30 = 32u;                            /* li r30, 32            @0x8009A1D4 */
        else
            r30 = r6;                             /* or r30, r6, r6         @0x8009A210 */
        if (r30 != 0u) {                          /* cmpwi r30, 0 ; bc 12,2 @0x8009A214 */
            table[i] = cursor & 0x1Fu;            /* rlwinm r0,r4,0,27,31 ; stw @0x8009A230 */
            r5 = r30 * 20u;                       /* mulli r5, r30, 20     @0x8009A220 */
            r3 = base[i];                         /* lwz r3, 12(r3)        @0x8009A24C */
            r4 = cursor - table[i];               /* lwz r4, 20(r3) ; subf @0x8009A250 */
            r3 = fn_805ED460((void*)(uintptr_t)r3, (void*)(uintptr_t)r4, r5);  /* bl @0x8009A254 */
            r4 = cursor + r30 * 20u;              /* mulli r4, r30, 20 ; add @0x8009A264 */
            remaining -= r30;                     /* subf r0, r30, r0      @0x8009A268 */
            cursor = r4;                          /* stw r4, 8(r1)         @0x8009A26C */
        } else {
            r3 = 0u;                              /* li r3, 0              @0x8009A278 */
        }
        fn_805ED5A0(r3 + r27);                    /* add r3, r27, r3 ; bl  @0x8009A280 */
        fn_80099F74((void*)(uintptr_t)r28, (const void*)(uintptr_t)r25,
                    (void*)(uintptr_t)r24, r29);  /* bl fn_80099F74        @0x8009A298 */
        r0 = r29 * 0x30u;                         /* mulli r0, r29, 48     @0x8009A29C */
        r26 = r26 - r29;                          /* subf. r26, r29, r26   @0x8009A2A0 */
        r24 += r0;                                /* add r24, r24, r0      @0x8009A2A4 */
    } while ((s32)r26 > 0);                       /* bc 12,1               @0x8009A2A8 */
}

void fn_8009A2C0(void* dstp_, const void* src_, u32 cursor_, u32 count) {
    u32 r24 = (u32)(uintptr_t)dstp_;              /* or r24, r3, r3        @0x8009A2D4 */
    u32 r25 = (u32)(uintptr_t)src_;               /* or r25, r4, r4        @0x8009A2D8 */
    u32 r26 = count;                              /* or r26, r6, r6        @0x8009A2DC */
    u32 r27, r28, r29, r30;
    u32 cursor, remaining, i, base[2], table[2];
    u32 r0, r3, r4, r5, r6;

    if (count == 0u)                              /* cmpwi r6, 0 ; bc 12,2 @0x8009A2E0 */
        return;
    r3 = 0xE0000000u;                             /* lis r3, -8192         @0x8009A2E4 */
    r4 = r3 + 0x1800u;                            /* addi r4, r3, 6144     @0x8009A2EC */
    r0 = r3 + 0x1BA0u;                            /* addi r0, r3, 7072     @0x8009A2F4 */
    cursor = cursor_;                             /* stw r5, 8(r1)         @0x8009A2F8 */
    r27 = 32u;                                    /* li r27, 32            @0x8009A2FC */
    remaining = count;                            /* stw r6, 12(r1)        @0x8009A300 */
    i = 0u;                                       /* stw r7, 16(r1)        @0x8009A304 */
    base[0] = r4;                                 /* stw r4, 20(r1)        @0x8009A308 */
    base[1] = r0;                                 /* stw r0, 24(r1)        @0x8009A30C */
    if ((s32)count < 32)                          /* cmpwi r6, 32 ; bc 4,0 @0x8009A310 */
        r27 = r26;                                /* or r27, r26, r26      @0x8009A314 */
    if (r27 != 0u) {                              /* cmpwi r27, 0 ; bc 12,2 @0x8009A31C */
        table[i] = cursor & 0x1Fu;                /* rlwinm r4,r4,0,27,31 ; stwx @0x8009A334 */
        r5 = r27 * 28u;                           /* mulli r5, r27, 28     @0x8009A33C */
        r3 = base[i];                             /* lwzx r3, r3, r7       @0x8009A350 */
        r4 = cursor - table[i];                   /* lwzx r4, r6, r7 ; subf @0x8009A354 */
        fn_805ED460((void*)(uintptr_t)r3, (void*)(uintptr_t)r4, r5);   /* bl @0x8009A358 */
        r3 = cursor + r27 * 28u;                  /* mulli r3, r27, 28 ; add @0x8009A368 */
        remaining -= r27;                         /* subf r0, r27, r0      @0x8009A36C */
        cursor = r3;                              /* stw r3, 8(r1)         @0x8009A370 */
    }
    r27 = 0u;                                     /* li r27, 0             @0x8009A37C */
    do {
        if ((s32)r26 > 32)                        /* cmpwi r26, 32 ; bc 12,1 @0x8009A380 */
            r29 = 32u;                            /* li r29, 32            @0x8009A384 */
        else
            r29 = r26;                            /* or r29, r26, r26       @0x8009A38C */
        r5 = base[i];                             /* lwz r5, 12(r5)        @0x8009A3BC */
        r4 = table[i];                            /* lwz r4, 20(r5)        @0x8009A3B0 */
        r4 = r4 * 28u;                            /* mulli r4, r4, 28      @0x8009A3C0 */
        r3 = (i + 1u) >> 31;                      /* rlwinm r3,r0,1,31,31  @0x8009A3B4 */
        r0 = (i + 1u) & 1u;                       /* rlwinm r0,r0,0,31,31  @0x8009A3B8 */
        r0 = r0 ^ r3;                             /* xor r0, r0, r3        @0x8009A3C4 */
        r0 = r0 - r3;                             /* subf r0, r3, r0       @0x8009A3C8 */
        i = r0;                                   /* stw r0, 16(r1)        @0x8009A3CC */
        r28 = r5 + r4;                            /* add r28, r5, r4       @0x8009A3D0 */
        r6 = remaining;                           /* lwz r6, 12(r1)        @0x8009A398 */
        if ((s32)r6 >= 32)                        /* cmpwi r6, 32 ; bc 4,0 @0x8009A3AC */
            r30 = 32u;                            /* li r30, 32            @0x8009A39C */
        else
            r30 = r6;                             /* or r30, r6, r6         @0x8009A3D8 */
        if (r30 != 0u) {                          /* cmpwi r30, 0 ; bc 12,2 @0x8009A3DC */
            table[i] = cursor & 0x1Fu;            /* rlwinm r0,r4,0,27,31 ; stw @0x8009A3F8 */
            r5 = r30 * 28u;                       /* mulli r5, r30, 28     @0x8009A3E8 */
            r3 = base[i];                         /* lwz r3, 12(r3)        @0x8009A414 */
            r4 = cursor - table[i];               /* lwz r4, 20(r3) ; subf @0x8009A418 */
            r3 = fn_805ED460((void*)(uintptr_t)r3, (void*)(uintptr_t)r4, r5);  /* bl @0x8009A41C */
            r4 = cursor + r30 * 28u;              /* mulli r4, r30, 28 ; add @0x8009A42C */
            remaining -= r30;                     /* subf r0, r30, r0      @0x8009A430 */
            cursor = r4;                          /* stw r4, 8(r1)         @0x8009A434 */
        } else {
            r3 = 0u;                              /* li r3, 0              @0x8009A440 */
        }
        fn_805ED5A0(r3 + r27);                    /* add r3, r27, r3 ; bl  @0x8009A448 */
        r5 = tls_be32_ld((const void*)(uintptr_t)r24);   /* lwz r5, 0(r24)  AFTER the wait @0x8009A44C */
        fn_8009A018((void*)(uintptr_t)r28, (const void*)(uintptr_t)r25,
                    (void*)(uintptr_t)r5, r29);   /* bl fn_8009A018        @0x8009A460 */
        r0 = r29 * 0x30u;                         /* mulli r0, r29, 48     @0x8009A464 */
        r3 = tls_be32_ld((const void*)(uintptr_t)r24);   /* lwz r3, 0(r24)  @0x8009A468 */
        r26 = r26 - r29;                          /* subf. r26, r29, r26   @0x8009A46C */
        r0 = r3 + r0;                             /* add r0, r3, r0        @0x8009A470 */
        tls_be32_st((void*)(uintptr_t)r24, r0);   /* stw r0, 0(r24)        @0x8009A474 */
    } while ((s32)r26 > 0);                       /* bc 12,1               @0x8009A478 */
}
