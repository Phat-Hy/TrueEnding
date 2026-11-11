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
