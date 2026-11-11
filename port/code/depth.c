/* =============================================================================================
 * 5c.46 AP-FK (BATCH 9): `fn_800D6898` - THE DEPTH-SORT RECORD LOOKUP, and the four-session-old
 * REFUSAL that was wrong about what its callees are.
 *
 * The brief called this body "REFUSED - its three callees are `fn_80616400`/`fn_80616430`/
 * `fn_806163B0`, inside `src`'s `asm` blocks, not native-callable" from AP-FB to AP-FJ. They are
 * not `asm` at all:
 *
 *     src/GXTexture.c:69   u32   fn_806163B0(const void* p) { return (ld32(p+0xc) & 0xFFFFFF) << 5; }
 *     src/GXTexture.c:94   void* fn_80616400(const void* o) { return ld32(o+0x14); }  -- a guest word
 *     src/GXTexture.c:109  u32   fn_80616430(const void* o) { return *(const u8*)((char*)o + 0x1f) & 1; }
 *
 * three C bodies in a COMPILED unit, `T` in `build/port_be/GXTexture.o`, and the retail's own sizes
 * agree (12 / 8 / 12 bytes). So the port BORROWS them, exactly as `fn_80082CAC` borrows
 * `src/OSArena.c`'s four getters (AP-FG §14.1) - and the 0.290 % body costs ONE transliteration.
 *
 * =============================================================================================
 * THE BODY, from the `asm` block in `src/game_depth.c:1253` and the retail text at 0x800D6898
 * (`python tools/port_retail.py 0x800D6898 272 --follow`), which agree instruction for instruction:
 *
 *   fn_800D6898(self, obj, index):
 *     r30 = fn_80616400(obj)           the CLASS value (a guest word at obj+0x14)
 *     r29 = fn_80616430(obj) & 0xFF    ONE bit (obj+0x1f & 1), zero-extended to a byte
 *     r3  = fn_806163B0(obj)           the KEY: ((obj[0xc] & 0xFFFFFF) << 5)
 *     n   = self[0x8]                  a SIGNED count
 *     search the n words at self[0x18C + 4i] for r3:
 *         found    -> r6 = i
 *         not found-> r6 = index % n, and self[0x18C + 4*r6] = r3   (`divw`/`mullw`/`subf`)
 *     if (unsigned)(r30 - 8) <= 2      -> return 0                  (classes 8, 9, 10)
 *     if (r30 == 6) return self + 16*r6 + (r29 ? 0x10C : 0x0C)
 *     else          return self + 16*r6 + (r29 ? 0x0C  : 0x8C)
 *
 * THE THREE THINGS A RE-DERIVATION GETS WRONG, and each is a distinct instruction property:
 *
 * 1. **THE COUNT IS SIGNED** (`cmpwi r5,0 ; ble`), and the loop's `bdnz` is the CTR form of a
 *    do-while - so `n <= 0` skips the whole search and leaves r6 = -1.
 * 2. **THE MODULUS IS SIGNED** (`divw`, `mullw`, `subf`), and `n == 0` on the miss path is a
 *    DIVISION BY ZERO - a program exception on the guest, i.e. a NAMED FATAL here (this layer has
 *    no exception delivery). The case generator never drives it, and the test proves the fatal
 *    fires.
 * 3. **`cmplwi r0, 2 ; ble` IS AN UNSIGNED COMPARISON** - `r0 = r30 - 8`. A class value BELOW 8
 *    wraps to 0xFFFFFFF8.. and does NOT take the early return; only 8, 9 and 10 do. A signed
 *    re-derivation returns 0 for every class below 8 and is wrong for all of them.
 *
 * The three accessors are BORROWED, so the comparison's second reading of them is the oracle's own
 * one-line rendition (`o_fn_800D6898` in oracle_ref.c reads obj+0x14 / obj+0x1f / obj+0xc itself) -
 * which makes the 2 048-case run prove the TREE's C bodies as well as this one.
 * ============================================================================================= */
#include "tls_platform.h"        /* tls_platform_halt: the division by zero */
#include "tls_guest_api.h"       /* the ONE prototype table */
#include "tls_be.h"

/* The three callees, declared HERE rather than in `tls_guest_api.h`, for the reason AP-FG gave for
 * `OSArena.c`'s getters: they are the TREE's bodies, not the port's, so a declaration in the port's
 * prototype table would make `port_code_proto.py` demand a definition the port must not supply. */
extern u32   fn_806163B0(const void *p);
extern void *fn_80616400(const void *obj);
extern u32   fn_80616430(const void *obj);

#define GADR(x) ((const void *)(uintptr_t)(x))

u32 fn_800D6898(void *selfp, void *objp, u32 index) {
    u8 *self = (u8 *)selfp;
    u32 r27 = (u32)(uintptr_t)objp;                  /* or   r27, r4, r4     @0x800D68A8 */
    u32 r31 = (u32)(uintptr_t)selfp;                 /* or   r31, r3, r3     @0x800D68AC */
    u32 r28 = index;                                 /* or   r28, r5, r5     @0x800D68B0 */
    u32 r30, r29, r3, r5, r6, r7, r4, r0;
    int ctr;

    r3 = (u32)(uintptr_t)fn_80616400(GADR(r27));     /* bl fn_80616400       @0x800D68B8 */
    r30 = r3;                                        /* or   r30, r3, r3     @0x800D68BC */
    r3 = fn_80616430(GADR(r27));                     /* bl fn_80616430       @0x800D68C4 */
    r29 = r3 & 0xFFu;                                /* rlwinm r29,r3,0,24,31 @0x800D68C8 */
    r3 = fn_806163B0(GADR(r27));                     /* bl fn_806163B0       @0x800D68D0 */
    r5 = tls_be32_ld(self + 0x8u);                   /* lwz  r5, 8(r31)      @0x800D68D4 */
    r4 = r31;                                        /* or   r4, r31, r31    @0x800D68D8 */
    r6 = 0xFFFFFFFFu;                                /* li   r6, -1          @0x800D68DC */
    r7 = 0u;                                         /* li   r7, 0           @0x800D68E0 */
    ctr = (s32)r5;                                   /* mtctr r5             @0x800D68E4 */
    if (ctr > 0) {                                   /* cmpwi r5,0 ; ble     @0x800D68E8 */
        do {
            r0 = tls_be32_ld((u8 *)(uintptr_t)(r4 + 0x18Cu));   /* lwz r0,396(r4) @0x800D68F0 */
            if (r3 == r0) {                          /* cmplw r3, r0 ; bne   @0x800D68F4 */
                r6 = r7;                             /* or   r6, r7, r7      @0x800D68FC */
                break;                               /* b    @0x800D6900     */
            }
            r4 += 4u;                                /* addi r4, r4, 4       @0x800D6904 */
            r7 += 1u;                                /* addi r7, r7, 1       @0x800D6908 */
            --ctr;                                   /* bc 16,0 (bdnz)       @0x800D690C */
        } while (ctr != 0);
    }
    if (r6 == 0xFFFFFFFFu) {                         /* cmpwi r6,-1 ; bne    @0x800D6910 */
        /* divw / mullw / subf: SIGNED, and a zero count is the guest's division-by-zero trap. */
        if ((s32)r5 == 0) {                          /* divw r0, r28, r5     @0x800D6918 */
            tls_platform_halt("fn_800D6898: division by a ZERO depth count - the guest takes a "
                              "program exception here, and this layer has no exception delivery");
        }
        r0 = (u32)((s32)r28 / (s32)r5);              /* divw r0, r28, r5     @0x800D6918 */
        r0 = r0 * r5;                                /* mullw r0, r0, r5     @0x800D691C */
        r6 = r28 - r0;                               /* subf r6, r0, r28     @0x800D6920 */
        r4 = r31 + (r6 << 2);                        /* slwi/add r4,r31,r0   @0x800D6924 */
        tls_be32_st((u8 *)(uintptr_t)(r4 + 0x18Cu), r3);   /* stw r3, 396(r4) @0x800D692C */
    }
    r0 = r30 - 8u;                                   /* subi r0, r30, 8      @0x800D6930 */
    r3 = 0u;                                         /* li   r3, 0           @0x800D6934 */
    if (r0 > 2u) {                                   /* cmplwi r0,2 ; ble    @0x800D6938 */
        if (r30 == 6u) {                             /* cmpwi r30,6 ; bne    @0x800D693C */
            if (r29 != 0u)                           /* cmpwi r29,0 ; beq    @0x800D6940 */
                r3 = r31 + (r6 << 4) + 0x10Cu;       /* slwi/add/addi        @0x800D6944 */
            else
                r3 = r31 + (r6 << 4) + 0x0Cu;        /* slwi/add/addi        @0x800D6954 */
        } else {
            if (r29 != 0u)                           /* cmpwi r29,0 ; beq    @0x800D6960 */
                r3 = r31 + (r6 << 4) + 0x0Cu;        /* slwi/add/addi        @0x800D6964 */
            else
                r3 = r31 + (r6 << 4) + 0x8Cu;        /* slwi/add/addi        @0x800D6974 */
        }
    }
    return r3;                                       /* the epilogue restores r27..r31 and blrs */
}
