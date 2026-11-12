/* =============================================================================================
 * 5c.46 AP-GM (BATCH 37): `runtime_clampDouble` - retail **0x80695D84**, `size:0x5C` = 92 B,
 * **23 instructions**, `src/runtime.c:844` - and it is MSL's **`__cvt_fp2unsigned`**, the name
 * `src/OSContext.c:10` writes in a comment next to its own `extern void` declaration.
 *
 * WHAT IT IS, and the name is the trap: it is NOT a clamp. It is the SATURATING DOUBLE -> u32 cast
 * the C standard's unsigned conversion needs, because PowerPC has no unsigned convert instruction.
 * The whole function is four cases:
 *
 *     f1 < 0.0            -> 0
 *     !(f1 < 2^32)        -> 0xFFFFFFFF     ; the clamp, and the unordered case is HERE
 *     0.0 <= f1 < 2^31    -> (u32)f1        ; one `fctiwz`
 *     2^31 <= f1 < 2^32   -> (u32)(f1-2^31) + 0x80000000
 *
 * **THE THREE CONSTANTS ARE {0.0, 2^32, 2^31} IN THAT ORDER** (`lbl_807667C0`, MEASURED off
 * `orig/main.dol`: `0000000000000000`, `41F0000000000000`, `41E0000000000000`). The two big ones sit
 * in the order the BODY uses them, which is the REVERSE of the natural {0, 2^31, 2^32} - so a
 * re-derivation that assumes the natural order reads `f3 = 2^31` as the clamp and `f4 = 2^32` as
 * the offset. That body saturates at 2^31 instead of 2^32 and NEVER runs the `fsub`/`addis` path,
 * and the case's rows in [2^31, 2^32) are what make it a differing line.
 *
 * **THE `bge` AT 0x80695DB0 IS `LT == 0`, SO IT IS TAKEN FOR NaN TOO.** `fcmpu cr6` sets LT=0 for
 * UNORDERED, and `bc 4,24` branches on "LT clear". So the second guard is `!(f1 < 2^32)`, NOT
 * `f1 >= 2^32` - the two differ on exactly one input class, and the case's qNaN row is the only
 * thing that can see the difference. A body that writes `>=` returns 0 from the NaN path's
 * `fctiwz` (0x80000000 + 0x80000000) instead of 0xFFFFFFFF.
 *
 * **`fctiwz` + `stfd` + `lwz` IS THE CONVERSION, AND ONLY THE LOW WORD IS READ**: `stfd f2,8(r1)`
 * writes 8 bytes and `lwz r3,12(r1)` reads the SECOND of them, i.e. the low half of the double
 * format's result - where the ISA puts the 32-bit integer (`fctiwz` truncates toward zero and
 * saturates at 2^31, which the two guards mean never happens). **The high half at 8(r1) is
 * UNDEFINED by the ISA and this transcription does not write it**: the port stores the integer at
 * 12(r1) and leaves 8(r1) as the case poisoned it, while the oracle's model makes its own choice
 * there (0xFFF80000 | the integer). The report therefore compares the word the guest's own `lwz`
 * reads (`cv=`) and the poison word ABOVE the frame (`fo=`), and deliberately does not compare the
 * undefined half - stated rather than papered over.
 *
 * NO CALLEES, NO INDIRECT DISPATCH, ONE DATA ADDRESS, and the ONE data address is the reason this
 * batch exists in the instrument's own terms: `port_body_price.py` reads **0 data references** for
 * this body, because the address is a `lis`/`addi` PAIR, not the `.sda21` form its scan matches.
 * `lbl_807667C0` is a 24-byte `.sdata2` table in the image's data4 section and it is PLACED by this
 * batch - the body reads it live, so a wrong placement is a differing `ret` on every row.
 *
 * THE FRAME IS `stwu r1,-0x10(r1)`: nothing is handed to a callee as an address, but `stfd` writes
 * INTO it, so the frame is modelled (AP-FJ/AP-FK's rule) at `TLS_GUEST_CODE_FRAME + 0x7100`, the
 * first offset after `msl_releaseRefCount`'s +0x7000, and the case poisons it so the report's
 * `fo=` shows that the store did not reach past r1+0x0F.
 * ============================================================================================= */
#include "tls_platform.h"
#include "tls_guest_api.h"
#include "tls_be.h"

/* the modelled r1: TLS_GUEST_CODE_FRAME + 0x7100 = 0x81806100, i.e. the frame below is
 * [0x818060F0, 0x81806100) and `fo=` is the word at 0x81806100, just above it. */
#define CLAMP_R1   (TLS_GUEST_CODE_FRAME + 0x7100u)

u32 runtime_clampDouble(f64 f1) {
    u32 r1 = CLAMP_R1 - 0x10u;                           /* stwu r1, -16(r1)      @0x80695D84 */
    u32 r3, r4;
    f64 f0, f2, f3, f4;

    r4 = (u32)(uintptr_t)&lbl_807667C0;                  /* lis  r4, lbl@ha       @0x80695D88 */
                                                         /* addi r4, r4, lbl@l    @0x80695D8C */
    r3 = 0u;                                             /* li   r3, 0            @0x80695D90 */
    f0 = tls_bef64_ld((const void *)(uintptr_t)(r4 + 0x0u));   /* lfd f0, 0(r4)   @0x80695D94 */
    f3 = tls_bef64_ld((const void *)(uintptr_t)(r4 + 0x8u));   /* lfd f3, 8(r4)   @0x80695D98 */
    f4 = tls_bef64_ld((const void *)(uintptr_t)(r4 + 0x10u));  /* lfd f4, 16(r4)  @0x80695D9C */
    if (f1 < f0) goto l_end;                             /* fcmpu cr0,f1,f0 ; blt @0x80695DA0 @0x80695DA8 */
    r3 = r3 - 1u;                                        /* addi r3, r3, -1       @0x80695DAC */
    if (!(f1 < f3)) goto l_end;                          /* fcmpu cr6 ; bge (LT==0, i.e. also NaN) @0x80695DA4 @0x80695DB0 */
    f2 = f1;                                             /* fmr  f2, f1           @0x80695DB8 */
    if (f1 < f4) goto l_trunc;                           /* fcmpu cr7, f1, f4     @0x80695DB4 */
                                                         /* bc 12,28 (blt cr7)    @0x80695DBC */
    f2 = f1 - f4;                                        /* fsub f2, f1, f4       @0x80695DC0 */
l_trunc:
    {   /* fctiwz f2, f2 @0x80695DC4 ; stfd f2, 8(r1) @0x80695DC8 - the low half only, see the header */
        s32 iv = (s32)f2;
        tls_be32_st((void *)(uintptr_t)(r1 + 0x0Cu), (u32)iv);
    }
    r3 = tls_be32_ld((const void *)(uintptr_t)(r1 + 0x0Cu));   /* lwz r3, 12(r1)  @0x80695DCC */
    if (f1 < f4) goto l_end;                             /* bc 12,28 (blt cr7)    @0x80695DD0 */
    r3 = r3 + 0x80000000u;                               /* addis r3, r3, 0x8000  @0x80695DD4 */
l_end:
    r1 = r1 + 0x10u;                                     /* addi r1, r1, 16       @0x80695DD8 */
    return r3;                                           /* blr                   @0x80695DDC */
}
