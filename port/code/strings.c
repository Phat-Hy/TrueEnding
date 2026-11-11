/* =============================================================================================
 * 5c.46 AP-FE (BATCH 3): THE QUEUE'S SHARED DEPENDENCY LAYER - `str_findChar` and the body that
 * calls it, `atn_Model_findBoneIndex`.
 *
 * WHY THIS PAIR IS WORTH DOING when the root is only 0.027 %: `tools/port_chain.py` priced the
 * closure at **3 bodies / 644 PPC bytes**, and the callees turned out to be the most depended-on
 * functions in the whole queue. Counting the callers of each symbol across the 15 499 `asm` bodies
 * in `src/`:
 *
 *     memset          835 asm bodies        strlen        523        abort      336
 *     str_findChar    397 asm bodies        OSGetMEM1ArenaHi 1      ...
 *
 * So `strlen`/`memset`/`abort` are the CRT/SDK layer the rest of the queue stands on, and
 * `str_findChar` is the first GAME body in it. That is the distinction `port_code_price.py` (share
 * over the LINK's missing set) cannot draw and `port_chain.py` can: a body can be worth writing
 * because 397 other bodies call it, and be invisible to a ranking by its own share.
 *
 * THE CRT SUBSTITUTION POLICY, stated here because this is the first body that needs it
 * (`port/exclude.txt` already replaces `memcpy.c`/`memset.c`/`msl_c.c`/`msl_cpp.c` for exactly this
 * reason: "whose behaviour the host C runtime already provides"):
 *
 *   - `strlen` (retail **0x8069533C**, 28 bytes) is a plain byte loop -
 *     `addi r4,r3,-1 ; li r3,-1 ; { lbzu r0,1(r4) ; addi r3,r3,1 ; cmpwi r0,0 ; bne }` - read from
 *     the retail text with `tools/port_retail.py 0x8069533C 28`. The host's `strlen` is
 *     BYTE-IDENTICAL on a NUL-terminated string, so it IS the substitution and this file calls it.
 *     **What that costs, named**: the comparison cannot prove `strlen` itself, because both sides
 *     call the same host function; the retail text above is the evidence, and it is 4 instructions.
 *   - `memset`/`memcpy` are byte-exact for the same reason and need no code.
 *   - `abort` is **not** byte-exact: the host's kills the process silently. When the destructor
 *     batch reaches it, it goes through `tls_platform_halt()` as a named fatal - the same decision
 *     as `OSLoadContext` and an enabled FP exception. Stated here so it is not discovered later.
 *
 * TWO READINGS, and the second is what resolved an ambiguity in the first:
 *   1. the `asm` blocks, `src/game_sky.c:534` and `src/game_compass.c:1704`;
 *   2. the retail text, `tools/port_retail.py 0x800DC6B4 460` and `... 0x80092814 156`
 *      (`chunk_0054_text1_800DC1C0.c` and `chunk_0035_text1_800901C0.c`).
 *
 * THE AMBIGUITY, and it is AP-FB trap (c)'s family: the `src` transcription writes the table-index
 * step as `clrlslwi r8, r8, 24, 2`, a MWCC MACRO whose meaning is not in the file. The retail
 * instruction is `rlwinm r8, r8, 2, 22, 29`, i.e. **`(x << 2) & 0x3FC`** - and that mask is what
 * makes the index `(((crc >> 24) ^ byte) & 0xFF) * 4` instead of the 4 GiB offset a naive "(x << 2)"
 * would give, because the byte is loaded through `extsb` (SIGN-extended) and the mask is what
 * discards the extension. Casting the byte through `(s8)` and then masking with `& 0xFFu`
 * reproduces it exactly, and the case generator deliberately feeds bytes with the high bit SET so a
 * wrong reading would fail loudly.
 *
 * WHAT THE FUNCTION IS: a CRC-32 over a NUL-terminated string, MSB-first, polynomial 0x04C11DB7
 * (the `lbl_807348A0` table in the image IS that table - entry 1 is 0x04C11DB7 and entry 2 is
 * 0x09823B6E, checked against `build/guest_image.mem1`), initialised to 0xFFFFFFFF and returned
 * complemented. `atn_Model_findBoneIndex` hashes a bone NAME and finds the entry in the model's bone
 * table whose cached id (at +0x14) matches, returning its index or -1.
 * ============================================================================================= */

#include <string.h>   /* the HOST strlen is the guest 0x8069533C substitution; an
                     * explicit prototype, because an implicit declaration is the
                     * __fabs lesson - it changes the codegen and still compiles. */
#include "tls_guest_api.h"
#include "tls_be.h"

/* The guest's per-byte CRC step, folded from SEVEN retail instructions into one expression:
 *
 *   rlwinm r9, r0, 8, 24, 31     r9  = (r0 << 8) & 0xFF      == r0 >> 24
 *   extsb  r8, byte              r8  = (s32)(s8)byte        (SIGN-extended - see the header note)
 *   xor    r8, r9, r8
 *   rlwinm r8, r8, 2, 22, 29     r8  = (r8 << 2) & 0x3FC     == (r8 & 0xFF) * 4
 *   lwzx   rT, tbl, r8           rT  = the table word
 *   rlwinm r0, r0, 8, 0, 23      r0  = (r0 << 8) & 0xFFFFFF00
 *   xor    r0, r0, rT
 *
 * It is a PURE function of (r0, byte), so folding it is a statement about dependencies rather than
 * about scheduling. The 8x UNROLL and the boundary between the chunk loop and the tail loop are NOT
 * folded, because which bytes go through which loop is observable (`strlen(s) <= 8` takes only the
 * tail), and the 8 byte loads are hoisted to the top of the iteration because they read `s + i` and
 * do not depend on the accumulator. */
#define CRC_BYTE(byte) \
    (r0 = (((r0 << 8) & 0xFFFFFF00u) ^ \
           tls_be32_ld(tbl + (((((r0 >> 24) ^ (u32)(s32)(s8)(byte)) & 0xFFu) << 2)))))

/* ---------------------------------------------------------------------------------------------
 * u32 str_findChar(const void* s)          -- src/game_sky.c:534, 460 PPC bytes, retail 0x800DC6B4
 *
 * The framework mirrors the retail text exactly: strlen, the 8-byte chunk loop, the tail loop, the
 * complemented return. `ctr` is the modelled count register (mtctr/bdnz).
 * ------------------------------------------------------------------------------------------- */
u32 str_findChar(const void* sp) {
    const u8* r31 = (const u8*)sp;
    const u8* tbl;
    const u8* r29;
    u32 r0, r3, r4, r5, r6, r7, ctr, b0, b1, b2, b3, b4, b5, b6, b7;

    r3 = (u32)strlen((const char*)r31);         /* bl strlen @0x8069533C (28 B, byte loop)  */
    r0 = 0xFFFFFFFFu;                           /* li   r0, -0x1      @0x800DC6D8          */
    r5 = 0u;                                    /* li   r5, 0x0       @0x800DC6DC          */
    if (r3 == 0u)                               /* cmpwi r3, 0x0      @0x800DC6D4          */
        goto done;                              /* beq 0x800DC85C     @0x800DC6E0          */

    r7 = r3 - 8u;                               /* addi r7, r3, -8    @0x800DC6E8          */
    if ((s32)r3 <= 8)                           /* cmplwi r3, 0x8     @0x800DC6E4          */
        goto tail;                              /* ble 0x800DC818     @0x800DC6EC          */
    r6 = (r7 + 7u) >> 3;                        /* addi r6,r7,7 ; srwi r6,r6,3 @0x800DC6F0  */
    tbl = (const u8*)&lbl_807348A0;             /* lis/addi lbl_807348A0@ha/@l @0x800DC6F4  */
    if ((s32)r7 <= 0)                           /* cmplwi r7, 0x0     @0x800DC6FC          */
        goto tail;                              /* ble 0x800DC818                          */
    ctr = r6;                                   /* mtctr r6           @0x800DC700          */
    do {
        /* one iteration = EIGHT bytes, through the retail's own unrolled sequence */
        r29 = r31 + r5;                         /* add  r29, r31, r5  @0x800DC710          */
        b0 = r29[0];                            /* lbzx r6, r31, r5   @0x800DC704          */
        b1 = r29[1];                            /* lbz  r7, 1(r29)    @0x800DC718          */
        b2 = r29[2];                            /* lbz  r6, 2(r29)    @0x800DC720          */
        b3 = r29[3];                            /* lbz  r10, 3(r29)   @0x800DC73C          */
        b4 = r29[4];                            /* lbz  r9, 4(r29)    @0x800DC748          */
        b5 = r29[5];                            /* lbz  r8, 5(r29)    @0x800DC750          */
        b6 = r29[6];                            /* lbz  r7, 6(r29)    @0x800DC758          */
        b7 = r29[7];                            /* lbz  r6, 7(r29)    @0x800DC760          */
        r5 += 8u;                               /* addi r5, r5, 8     @0x800DC740          */
        CRC_BYTE(b0);                           /* @0x800DC714..744                        */
        CRC_BYTE(b1);                           /* @0x800DC74C..768                        */
        CRC_BYTE(b2);                           /* @0x800DC76C..774                        */
        CRC_BYTE(b3);                           /* @0x800DC77C..798                        */
        CRC_BYTE(b4);                           /* @0x800DC79C..7B0                        */
        CRC_BYTE(b5);                           /* @0x800DC7B4..7C8                        */
        CRC_BYTE(b6);                           /* @0x800DC7CC..7E0                        */
        CRC_BYTE(b7);                           /* @0x800DC800..810                        */
    } while (--ctr != 0u);                      /* bdnz 0x800DC704                         */

tail:
    tbl = (const u8*)&lbl_807348A0;             /* lis r7,-32653 ; addi r7,r7,18592 @0x800DC818 */
    r4 = r3 - r5;                               /* subf r4, r5, r3    @0x800DC81C          */
    r29 = r31 + r5;                             /* add  r6, r31, r5   @0x800DC824          */
    ctr = r4;                                   /* mtctr r4           @0x800DC828          */
    if (r5 >= r3)                               /* cmplw r5, r3       @0x800DC82C          */
        goto done;                              /* bge 0x800DC85C                          */
    do {
        u32 b = *r29;                           /* lbz  r3, 0(r6)     @0x800DC834          */
        r29 += 1;                               /* addi r6, r6, 1     @0x800DC840          */
        CRC_BYTE(b);                            /* @0x800DC838..854                        */
    } while (--ctr != 0u);                      /* bdnz 0x800DC834                         */

done:
    return r0 ^ 0xFFFFFFFFu;                    /* li r3,-1 ; xor r3,r0,r3 @0x800DC85C     */
}

/* ---------------------------------------------------------------------------------------------
 * s32 atn_Model_findBoneIndex(void* model, u32 bone_id, int slot)
 *                                    -- src/game_compass.c:1704, 156 PPC bytes, retail 0x80092814
 *
 * THE PROTOTYPE IS THE TREE'S, and here that means `u32` for the middle argument: the 990 units
 * declare `extern s32 atn_Model_findBoneIndex(void*, u32, int);` and `game_manager.c:240` calls it
 * as `atn_Model_findBoneIndex(model, bone_id, 0)`, so the arity is 3 and the types are those. The
 * VALUE is an address - it goes straight into `str_findChar`, which calls `strlen` on it - so the
 * body narrows it to a guest pointer where it is used. AP-FD's town argument went the other way
 * (the tree declared `void*` there); the tree decides in both cases.
 *
 * The model is an array of 0x18-byte entries at `model + slot*0x18`, each holding a bone-list
 * pointer at +0x16C. The list holds a count at +0x44 and an array of element pointers at +0x48;
 * each element caches its bone name's CRC at +0x14.
 * ------------------------------------------------------------------------------------------- */
s32 atn_Model_findBoneIndex(void* modelp, u32 bone_id, int slot) {
    const u8* r30 = (const u8*)modelp;
    u32 r31 = (u32)slot;                        /* or r31, r5, r5     @0x80092824          */
    const u8* r4;
    const u8* arr;
    u32 r5, r0, r3, r6, r7, ctr;

    r3 = str_findChar((const void*)(uintptr_t)bone_id);   /* or r3,r4,r4 ; bl str_findChar */
    r0 = r31 * 0x18u;                           /* mulli r0, r31, 24  @0x80092838          */
    r4 = r30 + r0;                              /* add  r4, r30, r0   @0x8009283C          */
    r5 = tls_be32_ld(r4 + 0x16cu);              /* lwz  r5, 364(r4)   @0x80092840          */
    if (r5 != 0u)                               /* cmpwi r5, 0x0      @0x80092844          */
        goto have_list;                         /* bne 0x80092854                          */
    r6 = 0xFFFFFFFFu;                           /* li   r6, -0x1      @0x8009284C          */
    goto ret;                                   /* b 0x80092894                            */

have_list:
    r0 = tls_be32_ld((const u8*)(uintptr_t)r5 + 0x44u);   /* lwz r0, 68(r5)  @0x80092854   */
    r6 = 0u;                                    /* li   r6, 0x0       @0x80092858          */
    r7 = 0u;                                    /* li   r7, 0x0       @0x8009285C          */
    ctr = r0;                                   /* mtctr r0           @0x80092860          */
    if ((s32)r0 <= 0)                           /* cmpwi r0, 0x0      @0x80092864          */
        goto none;                              /* ble 0x80092890                          */
    arr = (const u8*)(uintptr_t)tls_be32_ld((const u8*)(uintptr_t)r5 + 0x48u);
                                                /* lwz r4, 72(r5)     @0x8009286C          */
    do {
        u32 elem = tls_be32_ld(arr + r7);       /* lwzx r4, r4, r7    @0x80092870          */
        u32 id = tls_be32_ld((const u8*)(uintptr_t)elem + 0x14u);
                                                /* lwz  r0, 20(r4)    @0x80092874          */
        if (r3 == id)                           /* cmplw r3, r0       @0x80092878          */
            goto ret;                           /* beq 0x80092880                          */
        r7 += 4u;                               /* addi r7, r7, 4     @0x80092884          */
        r6 += 1u;                               /* addi r6, r6, 1     @0x80092888          */
    } while (--ctr != 0u);                      /* bdnz 0x8009286C                         */
none:
    r6 = 0xFFFFFFFFu;                           /* li   r6, -0x1      @0x80092890          */
ret:
    return (s32)r6;                             /* or r3, r6, r6      @0x80092898          */
}
