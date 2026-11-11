/* =============================================================================================
 * 5c.46 AP-FB (BATCH 1): `src/game_net_sdk_025.c`'s fn_806D4030 - a two-word getter.
 *
 * 24 PPC bytes, 6 instructions, leaf, calls nothing. It reads a global block at 0x807C2710, stores
 * one word through the caller's pointer and returns another.
 *
 * Two readings:
 *   1. `src/game_net_sdk_025.c`:
 *          lis r4, lbl_807C2710@ha / addi r4, r4, lbl_807C2710@l
 *          lwz r0, 0x6c(r4) / stw r0, 0x0(r3) / lwz r3, 0x68(r4) / blr
 *   2. the chunk, `chunk_0435_text1_806D01C0.c` `label_806D4030`: the base is built as
 *          gpr[4] = (u32)(s32)(-32644) << 16   == 0x807C0000
 *          gpr[4] += (u32)(s32)(10000)         == 0x2710 -> 0x807C2710
 *      then `lwz r0, 108(r4)` / `mem_write32(ctx, gpr[3], gpr[0])` / `lwz r3, 104(r4)`.
 *
 * NOTE THE ORDER, because it is the whole point of a transliteration: the READ of 0x6c, then the
 * STORE through r3, then the READ of 0x68. If r3 pointed at 0x807C2710+0x68 the store would
 * change the returned value; the port keeps the program order so that aliasing behaves the same
 * way, and `port/code/code_cases.h` generates cases that hit both offsets with the same pointer.
 * ============================================================================================= */

#include "tls_guest_api.h"
#include "tls_be.h"

/* ---------------------------------------------------------------------------------------------
 * u32 fn_806D4030(u32* out)
 *
 *   806D4030: lis     r4, lbl_807C2710@ha
 *   806D4034: addi    r4, r4, lbl_807C2710@l
 *   806D4038: lwz     r0, 0x6c(r4)
 *   806D403C: stw     r0, 0x0(r3)
 *   806D4040: lwz     r3, 0x68(r4)
 *   806D4044: blr
 * ------------------------------------------------------------------------------------------- */
u32 fn_806D4030(void* out) {
    const u8* r4 = (const u8*)&lbl_807C2710;        /* lis/addi lbl_807C2710@ha/@l */
    u32 r0 = tls_be32_ld(r4 + 0x6c);                /* lwz r0, 0x6c(r4)            */
    tls_be32_st(out, r0);                           /* stw r0, 0x0(r3)             */
    return tls_be32_ld(r4 + 0x68);                  /* lwz r3, 0x68(r4)            */
}
