/* =============================================================================================
 * 5c.46 AP-FS (BATCH 17): `src/game_radar.c`'s two MATRIX-SLICE loops - `fn_80090834` (200 PPC
 * bytes, 0.000 % - never dispatched in the measured timeline) and `fn_800908FC` (180 B, 0.000 %).
 *
 * They are d1 leaves of `atn_Model_updateMatrices`'s closure, and they are worth landing for a
 * reason the share ranking cannot express: the closure is what gates the ROOT (1 036 B, 0.784 %),
 * and every name in it has to be native before the root can be written. `port_chain.py` prices each
 * of them as a ONE-BODY closure - the only callee is `PSMTXConcat`, native since AP-FL - which is
 * why this tier is taken before the two `game_focus.c` callers (0.014 % and 0.005 %) whose
 * `fn_805ED460` drags `fn_805ED400`, an ASM body that IS in the 166.
 *
 * THE TWO BODIES ARE THE SAME LOOP WITH ONE OPERAND DIFFERENT:
 *
 *     fn_80090834  dst[i] = parent * ( src[ idx[i] ] * a[i] )     6 slots, the source INDEXED
 *     fn_800908FC  dst[i] = parent * (      b[i]     * a[i] )     5 slots, both sources advancing
 *
 * and the register order inside each `PSMTXConcat` is the specification, not a style: the FIRST
 * argument is the left factor. `fn_80090834` passes `(src + idx*0x30, a + i*0x30, tmp)` so the
 * product is `src[idx] * a[i]`, and `fn_800908FC` passes `(b + i*0x30, a + i*0x30, tmp)` so it is
 * `b[i] * a[i]` - two DIFFERENT matrices first, which a refactor into one shared helper would have
 * to get right twice. Then both pass `(parent, tmp, tmp2)`, so the parent multiplies ON THE LEFT.
 *
 * THE LOOP IS TEST-FIRST AND THE COMPARE IS UNSIGNED (`cmplw`), which is the opposite of the two
 * blend loops AP-FR landed three functions away: `fn_80099F74` is `mtctr` + `bdnz` and needs an
 * external guard against count 0, while these two test `i < count` before the body, so **count 0
 * writes nothing** and count 0 is a normal case, not a hazard. `cmplw` also means a count with the
 * top bit set is a HUGE unsigned bound (not "negative, so zero iterations"), so it is derived and
 * not driven - the same rule as AP-FM's unclamped count.
 *
 * THE COPY OUT IS SIX PAIRED-SINGLE PAIRS THROUGH A STACK TEMP (`psq_l`/`psq_st` at +0, +8, ...,
 * +0x28 = the twelve floats of a Mtx). The asm interleaves the loads and the stores; that order is
 * NOT observable here because the temp is on the stack frame and the destination is the caller's
 * array, so the two never alias - stated rather than left as an unexplained difference from the
 * source block.
 *
 * THE PROLOGUE IS THE ABI, NOT THE BODY (`stwu` / `mflr` / `_savegpr_22` / `_restgpr_22`): this
 * layer has no guest stack (AP-FD refusal #3) and r22..r31 are dead once the body returns, so the
 * port uses C locals. The ORACLE models the save/restore, because it works in `c->gpr[]` and a
 * modelled callee must preserve the callee-saved set (AP-FH trap (a)).
 *
 * Two readings agree instruction for instruction: these blocks and
 * `python tools/port_retail.py 0x80090834 200 --follow` / `0x800908FC 180 --follow`.
 * ============================================================================================= */

#include "tls_guest_api.h"
#include "tls_ps.h"
#include "tls_be.h"

/* THE SIGNATURES ARE ONE LINE ON PURPOSE (AP-FO trap (CCC)): `port_chain.py`'s definition census
 * is line-confined, and a wrapped parameter list makes a landed body read "TO WRITE" for ever. */
void fn_80090834(void* dst_, const void* a_, const void* src_, const u32* idx_, u32 count, const void* parent_) {
    u8* r22 = (u8*)dst_;                     /* mr r22, r3    - advances by 0x30 */
    const u8* r23 = (const u8*)a_;           /* mr r23, r4    - advances by 0x30 */
    const u8* r24 = (const u8*)src_;         /* mr r24, r5    - the INDEXED array */
    const u32* r25 = idx_;                   /* mr r25, r6    - one index WORD per matrix */
    u32 r28 = 0u;                            /* li r28, 0     - i */
    u32 r31 = 0u;                            /* li r31, 0     - i * 0x30 */
    u32 r30 = 0u;                            /* li r30, 0     - i * 4 */
    tls_ps f1, f2, f3, f4, f5, f6;

    while (r28 < count) {                    /* cmplw r28, r26 ; blt (UNSIGNED, test-first) */
        u32 r0 = tls_be32_ld((const u8*)r25 + r30);          /* lwzx r0, r25, r30 */
        u8 tmp[0x30];
        r0 *= 0x30u;                                         /* mulli r0, r0, 0x30 */
        PSMTXConcat(r24 + r0, r23 + r31, tmp);               /* bl PSMTXConcat: src[idx] * a */
        PSMTXConcat(parent_, tmp, tmp);                      /* bl PSMTXConcat: parent * that */

        /* the temp, copied out through the paired-single file (the stack slot the retail uses) */
        f1 = tls_psq_load(tmp + 0x00u, 0, 0);                /* psq_l f1, 0x0(r29), 0, 0 */
        f2 = tls_psq_load(tmp + 0x08u, 0, 0);                /* psq_l f2, 0x8(r29), 0, 0 */
        f3 = tls_psq_load(tmp + 0x10u, 0, 0);                /* psq_l f3, 0x10(r29) */
        f4 = tls_psq_load(tmp + 0x18u, 0, 0);                /* psq_l f4, 0x18(r29) */
        f5 = tls_psq_load(tmp + 0x20u, 0, 0);                /* psq_l f5, 0x20(r29) */
        f6 = tls_psq_load(tmp + 0x28u, 0, 0);                /* psq_l f6, 0x28(r29) */
        tls_psq_store(r22 + r31 + 0x00u, f1, 0, 0);          /* psq_st f1, 0x0(r3)  */
        tls_psq_store(r22 + r31 + 0x08u, f2, 0, 0);          /* psq_st f2, 0x8(r3)  */
        tls_psq_store(r22 + r31 + 0x10u, f3, 0, 0);          /* psq_st f3, 0x10(r3) */
        tls_psq_store(r22 + r31 + 0x18u, f4, 0, 0);          /* psq_st f4, 0x18(r3) */
        tls_psq_store(r22 + r31 + 0x20u, f5, 0, 0);          /* psq_st f5, 0x20(r3) */
        tls_psq_store(r22 + r31 + 0x28u, f6, 0, 0);          /* psq_st f6, 0x28(r3) */
        r28 += 1u;                                           /* addi r28, r28, 0x1  */
        r31 += 0x30u;                                        /* addi r31, r31, 0x30 */
        r30 += 4u;                                           /* addi r30, r30, 0x4  */
    }
}

void fn_800908FC(void* dst_, const void* a_, const void* b_, u32 count, const void* parent_) {
    u8* r24 = (u8*)dst_;                     /* mr r24, r3    - advances by 0x30 */
    const u8* r25 = (const u8*)a_;           /* mr r25, r4    - advances by 0x30 */
    const u8* r26 = (const u8*)b_;           /* mr r26, r5    - advances by 0x30 */
    u32 r29 = 0u;                            /* li r29, 0     - i */
    u32 r31 = 0u;                            /* li r31, 0     - i * 0x30 */
    tls_ps f1, f2, f3, f4, f5, f6;

    while (r29 < count) {                    /* cmplw r29, r27 ; blt (UNSIGNED, test-first) */
        u8 tmp[0x30];

        /* THE FIRST FACTOR IS b, NOT a - `add r3, r26, r31` / `add r4, r25, r31` */
        PSMTXConcat(r26 + r31, r25 + r31, tmp);               /* bl PSMTXConcat: b[i] * a[i] */
        PSMTXConcat(parent_, tmp, tmp);                      /* bl PSMTXConcat: parent * that */

        f1 = tls_psq_load(tmp + 0x00u, 0, 0);                /* psq_l f1, 0x0(r30), 0, 0 */
        f2 = tls_psq_load(tmp + 0x08u, 0, 0);                /* psq_l f2, 0x8(r30) */
        f3 = tls_psq_load(tmp + 0x10u, 0, 0);                /* psq_l f3, 0x10(r30) */
        f4 = tls_psq_load(tmp + 0x18u, 0, 0);                /* psq_l f4, 0x18(r30) */
        f5 = tls_psq_load(tmp + 0x20u, 0, 0);                /* psq_l f5, 0x20(r30) */
        f6 = tls_psq_load(tmp + 0x28u, 0, 0);                /* psq_l f6, 0x28(r30) */
        tls_psq_store(r24 + r31 + 0x00u, f1, 0, 0);          /* psq_st f1, 0x0(r3)  */
        tls_psq_store(r24 + r31 + 0x08u, f2, 0, 0);          /* psq_st f2, 0x8(r3)  */
        tls_psq_store(r24 + r31 + 0x10u, f3, 0, 0);          /* psq_st f3, 0x10(r3) */
        tls_psq_store(r24 + r31 + 0x18u, f4, 0, 0);          /* psq_st f4, 0x18(r3) */
        tls_psq_store(r24 + r31 + 0x20u, f5, 0, 0);          /* psq_st f5, 0x20(r3) */
        tls_psq_store(r24 + r31 + 0x28u, f6, 0, 0);          /* psq_st f6, 0x28(r3) */
        r29 += 1u;                                           /* addi r29, r29, 0x1  */
        r31 += 0x30u;                                        /* addi r31, r31, 0x30 */
    }
}
