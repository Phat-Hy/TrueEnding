/* =============================================================================================
 * 5c.46 AP-FL: `src/game_minimap.c`'s two matrix bodies - `atn_Matrix_copy` and
 * `atn_Matrix_concat` - the two cheapest leaves of `atn_HUD_projectWorldPoints`'s closure.
 *
 * Both are pure GEKKO paired-single code with no global accesses, so neither introduces a data
 * symbol. They are the last two members of the batch whose third is `PSMTXConcat` (204 B) in
 * `mtx.c`, and `atn_Matrix_concat` is a TAIL CALL into it - `b PSMTXConcat`, not `bl` - which is
 * why it could not be written before that body existed.
 *
 * THE RETAIL ADDRESSES ARE DERIVED, NOT TABLED, and the derivation is the instruction stream
 * itself: `build/symbols.map` has no entry for either name, so the three bodies were located by
 * their own bytes in `chunk_0034_text1_8008C1C0.c`:
 *
 *   atn_Matrix_copy_2  0x8008CCE8  26 instructions [0x8008CCE8, 0x8008CD1C)   NOT landed here
 *   atn_Matrix_copy    0x8008CD1C  13 instructions [0x8008CD1C, 0x8008CD50)   landed
 *   atn_Matrix_concat  0x8008CD50   4 instructions [0x8008CD50, 0x8008CD60)   landed
 *
 * (the third is the `b 0x805F89F0` at 0x8008CD5C, and the two copies are the only pair of
 * byte-identical bodies in the chunk - `python tools/port_retail.py 0x8008CCE8 104 --follow`.)
 * `atn_Matrix_copy_2` is a byte-for-byte twin of `atn_Matrix_copy` and is NOT part of the head's
 * closure, so it is priced and left: adding it would double a case kind for no measured share.
 *
 * THE ARGUMENT ORDER IS THE CALLER'S, NOT THE NAME'S. The decompiled declarations are
 * `extern void atn_Matrix_copy(void);`, so the tree says nothing about the slots; the retail body
 * reads r4 and writes r3, and `src/game_audio_env_echo.c`'s own call site builds the source in r4
 * and passes the object's field in r3 - so the FIRST argument is the DESTINATION. The same
 * reading, one level out, is what makes `atn_Matrix_concat`'s odd signature honest: its body
 * ROTATES r3 and r5 before the tail call, so its FIRST argument is `PSMTXConcat`'s OUTPUT and its
 * THIRD is `PSMTXConcat`'s first input (see the body below).
 * ============================================================================================= */

#include "tls_guest_api.h"
#include "tls_ps.h"
#include "tls_be.h"

/* ---------------------------------------------------------------------------------------------
 * void atn_Matrix_copy(void* dst, const void* src)        retail 0x8008CD1C, 13 instructions
 *
 *   psq_l f1..f6, 0..40(r4)     all six PAIRS of the source first
 *   psq_st f1..f6, 0..40(r3)    then all six stores
 *
 * The load-then-store order is the body's: an interleaved copy (load/store, load/store, ...) has
 * the same effect on disjoint objects and is a DIFFERENT instruction sequence, so it would be a
 * re-derivation rather than a transliteration. There is nothing else in the body - no prologue, no
 * global, no branch.
 * ------------------------------------------------------------------------------------------- */
void atn_Matrix_copy(void* dst_, const void* src_) {
    u8* dst = (u8*)dst_;
    const u8* src = (const u8*)src_;
    tls_ps f1, f2, f3, f4, f5, f6;

    f1 = tls_psq_load(src + 0x0, 0, 0);          /* psq_l  f1, 0(r4), 0, 0  */
    f2 = tls_psq_load(src + 0x8, 0, 0);          /* psq_l  f2, 8(r4), 0, 0  */
    f3 = tls_psq_load(src + 0x10, 0, 0);         /* psq_l  f3, 16(r4), 0, 0 */
    f4 = tls_psq_load(src + 0x18, 0, 0);         /* psq_l  f4, 24(r4), 0, 0 */
    f5 = tls_psq_load(src + 0x20, 0, 0);         /* psq_l  f5, 32(r4), 0, 0 */
    f6 = tls_psq_load(src + 0x28, 0, 0);         /* psq_l  f6, 40(r4), 0, 0 */
    tls_psq_store(dst + 0x0, f1, 0, 0);          /* psq_st f1, 0(r3), 0, 0  */
    tls_psq_store(dst + 0x8, f2, 0, 0);          /* psq_st f2, 8(r3), 0, 0  */
    tls_psq_store(dst + 0x10, f3, 0, 0);         /* psq_st f3, 16(r3), 0, 0 */
    tls_psq_store(dst + 0x18, f4, 0, 0);         /* psq_st f4, 24(r3), 0, 0 */
    tls_psq_store(dst + 0x20, f5, 0, 0);         /* psq_st f5, 32(r3), 0, 0 */
    tls_psq_store(dst + 0x28, f6, 0, 0);         /* psq_st f6, 40(r3), 0, 0 */
}

/* ---------------------------------------------------------------------------------------------
 * void atn_Matrix_concat(void* ab, const void* b, const void* a)   retail 0x8008CD50, 4 instr
 *
 *   or r0, r3, r3       (mr r0, r3)     r0 = ab
 *   or r3, r5, r5       (mr r3, r5)     r3 = a    <- the THIRD argument becomes the first matrix
 *   or r5, r0, r0       (mr r5, r0)     r5 = ab   <- the FIRST argument becomes the output
 *   b  PSMTXConcat                      a TAIL call: PSMTXConcat(a, b, ab)
 *
 * THE ROTATION IS THE WHOLE BODY, and a "natural" `atn_Matrix_concat(a, b, ab)` would pass the
 * matrices in the wrong slots and still compile, link and produce plausible numbers. The reading
 * is checked against a caller: `src/game_compass.c`'s two sites build `r3 = r1+0xa0` (a STACK
 * SCRATCH matrix), `r4` = a matrix from a table, `r5 = r26+0x60`, and then COPY the result out of
 * r1+0xa0 with `atn_Matrix_copy`. r3 is the destination there, so the rotation is what makes the
 * destination land where the caller reads it.
 *
 * The three `or` instructions are `mr` in the decomp's asm block; MWCC's `mr` IS `or rD, rS, rS`
 * and the retail disassembly prints the `or` form. Transcribed as `or` (three guest GPRs, which
 * this layer does not model) rather than as a C rename, because a renamed version would hide the
 * fact that the arguments are permuted - and `gpr[0]` is written, which is observable to nothing
 * but is still part of the instruction stream.
 * ------------------------------------------------------------------------------------------- */
void atn_Matrix_concat(void* ab, const void* b, const void* a) {
    u32 r0, r3, r5;

    r3 = (u32)(uintptr_t)ab;
    r5 = (u32)(uintptr_t)a;
    r0 = r3 | r3;                                /* or r0, r3, r3  */
    r3 = r5 | r5;                                /* or r3, r5, r5  */
    r5 = r0 | r0;                                /* or r5, r0, r0  */
    PSMTXConcat((const void*)(uintptr_t)r3, b, (void*)(uintptr_t)r5);   /* b PSMTXConcat */
}
