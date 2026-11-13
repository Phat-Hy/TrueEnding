/* =============================================================================================
 * 5c.46 AP-FA: THE PROBE - the transliterated functions driven from the SAME case generator
 * as `port/code/oracle_ref.c`, through the port's own model, on REAL guest memory mapped at its
 * real address.
 *
 * The comparison target is the oracle's output (cpu.c's instruction models). Everything that is
 * not the model is shared: `code_cases.h` builds the operands, both programs write them as
 * big-endian guest words, and `tls_case_report` prints the same line.
 *
 * The .sdata2 constants are read from `orig/main.dol` - the RETAIL image - through their symbols,
 * so this program also proves the label addresses and the big-endian float read; the oracle
 * hard-codes the same values, so a disagreement fails the comparison.
 *
 * AP-FB (BATCH 1) added the seven integer / pointer leaves. They take GUEST POINTERS, so the
 * objects they write live in MEM1 at `TLS_CASE_OBJ` and every word is read back through
 * `tls_be32_ld` - the AP-FA lesson (c) again: a function that takes guest pointers cannot be tested
 * with a host array.
 * ============================================================================================= */

#include "../platform/tls_platform.h"
#include "../platform/tls_platform_boot.h"
#include <stdio.h>          /* setvbuf only: a crash must not lose the buffered lines */
#include "tls_be.h"
#include "tls_guest_api.h"
#include "tls_guest_call.h"
#include "tls_ps.h"
#include "code_cases.h"

static void store_word(u32 addr, u32 bits) { tls_be32_st((void*)(uintptr_t)addr, bits); }
static u32 load_word(u32 addr) { return tls_be32_ld((void*)(uintptr_t)addr); }
/* AP-FQ: the inverse of `tls_case_bits_of_f32`, for the one kind whose operand table carries a
 * FLOAT ARGUMENT (r3..r5 are pointers, so the alpha travels in f1 and the case stores its BITS). */
static f32 f32_of(u32 bits) {
    f32 v;
    __builtin_memcpy(&v, &bits, 4);
    return v;
}

static void report(const char* why) {
    __builtin_printf("PROBE FAILED: %s\n", why);
}

int main(void) {
    tls_boot_state st;
    unsigned int index;

    /* AP-FE's trap (a), applied to this program too: a harness that can crash must say how far it
     * got, and a pipe makes stdout fully buffered - so a fault anywhere loses every line. */
    setvbuf(stdout, (char*)0, _IONBF, 0);

    if (!tls_boot_map_regions()) {
        report("MEM1/MEM2 could not be mapped at their guest addresses");
        return 2;
    }
    if (!tls_boot_load("orig/main.dol", &st)) {
        report(tls_boot_last_error());
        return 2;
    }
    tls_gqr_reset();
    /* AP-FD: the guest indirect call. The comparison installs the SHARED RECORDING STUB as the
     * resolver for an address with no binding - so the port's `tls_guest_call` and the oracle's
     * modelled `bctrl` go through one function and fill one log. An address outside the stub's
     * table returns 0 and is still RECORDED, so a wrong vtable slot is a diff and not a pass.
     *
     * AP-FG: the same resolver now serves `tls_guest_call5`, and it also hands `fn_80082CAC` its
     * two sub-allocation buffers (the `TLS_CASE_CAC_ALLOC` slot). */
    tls_guest_call_reset();
    tls_guest_call_set_resolver(tls_case_guest_stub);
    /* AP-GI: the FRAME WRITER the two frame-writing recorders need (`fn_80479EA0`/`fn_8047A158`
     * store a pointer into the caller's frame, which is a guest address). This program's writer is
     * the same `tls_be32_st` the seeding uses. */
    tls_case_set_writer(store_word);
    /* AP-FG: the ARENA MODEL. `OSArena.c` compiles in the tree and its statics start at
     * `(void *)-1` / 0, so a body that reads them before the boot path publishes the real pair
     * computes a 1-byte span. `tls_boot_apply_arena` is the publish the layer owes; the four values
     * are then a CASE INPUT (`tls_case_arena_pair`), the same function the oracle derives them
     * from, so the pair cannot drift between the two sides. */
    tls_boot_apply_arena(&st);

    for (index = 0; index < 2048u; ++index) {
        unsigned int ret = 0u;
        int fn = tls_case_function(index);
        {
            unsigned int m1lo, m1hi, m2lo, m2hi;
            tls_case_arena_pair(index, &m1lo, &m1hi, &m2lo, &m2hi);
            OSSetMEM1ArenaLo((void*)(uintptr_t)m1lo);
            OSSetMEM1ArenaHi((void*)(uintptr_t)m1hi);
            OSSetMEM2ArenaLo((void*)(uintptr_t)m2lo);
            OSSetMEM2ArenaHi((void*)(uintptr_t)m2hi);
        }
        tls_case_write(index, store_word);
        if (fn == TLS_CASE_MTXQUAT || fn == TLS_CASE_MTXMULTVEC) {
            /* destination memory is part of the case's input only by being whatever the image
             * holds; zero it so a previous case cannot leak in on either side */
            int i;
            for (i = 0; i < 12; ++i) store_word(TLS_CASE_MTX + 4u * (unsigned int)i, 0u);
            for (i = 0; i < 3; ++i) store_word(TLS_CASE_DST + 4u * (unsigned int)i, 0u);
        }
        switch (fn) {
        /* ---- AP-HD: THE SIBLING'S BODY WITH THE SIZE WHERE IT PUTS A CONSTANT -------------------- */
        case TLS_CASE_MEMREALLOC:
            /* `mem_realloc(old, size)` - 110 instructions, 8 `bl` sites (all four targets native),
             * no indirect site and ONE branch, which is the lazy guard on `lbl_8087EF08`. The case
             * seeded that byte to 0, so the FIRST call runs the whole ~40-store initialisation and
             * sets it; calls 2..`c` take the `bne` straight to the tail. The tail is
             * `fn_800832AC(&record, old, *(u32 *)(&record + 4), size)` - `mem_free`'s call with
             * `size` where the sibling passes 0, and the ONLY instruction in the 110 that makes this
             * a different function from the body three dozen lines up in `port/code/field.c`.
             *
             * **THE CASE IS CALLED MORE THAN ONCE ON PURPOSE** (kinds 43/44's idiom): a model that
             * re-initialised would ZERO the free lists the tail appends to, so the guard is only
             * observable through a second call. The return word is the CALLEE's r3. */
            {
                unsigned int k;
                for (k = 0; k < tls_case_rea_calls(index); ++k)
                    ret = (unsigned int)(uintptr_t)mem_realloc(tls_case_rea_old(index),
                                                              tls_case_rea_size(index));
            }
            break;
        /* ---- AP-HB: A THREE-BIT INSERT AT SH = 16 AND ONE `ori` ---------------------------------- */
        case TLS_CASE_GTXSCALE:
            /* `GXSetTexCoordScaleManually(coord)` - 8 instructions, no callee, no branch, no return:
             * it reads `__GXData`, INSERTS the argument's LOW THREE BITS into value bits 16..18 of
             * the word at +0x254 (`rlwimi r0,r3,16,13,15`: destination mask PPC 13..15 = 0x00070000,
             * source mask `rotr(0x70000,16)` = 0x00000007), stores it, then ORs 0x00000006 into the
             * word at +0x5FC with ONE `ori` and stores that. The case planted the pointer at the
             * image's own 0x80888718 and seeded BOTH fields, so `w1=`/`w2=` are the answers and the
             * four neighbours are the extent at two displacements. `ret` is 0: the body returns
             * nothing and r3 is an input.
             *
             * **THE ARGUMENT COMES FROM THE SHARED PATTERN TABLE, NOT FROM ARITHMETIC HERE.** The
             * retail's 45 `bl` sites pass 0 (35x), 1 (7x) and 3 (1x) - never anything that exercises
             * bits 1 and 2 of the field - so if the driver computed a value the nine patterns would
             * be a fiction. */
            GXSetTexCoordScaleManually(tls_case_gtx_arg(index));
            ret = 0u;
            break;
        /* ---- AP-HA: A SIX-BIT INSERT AND A ONE-BIT OR --------------------------------------------- */
        case TLS_CASE_GXCURMTX:
            /* `GXSetCurrentMtx(id)` - 8 instructions, no callee, no branch, no return: it reads
             * `__GXData`, INSERTS the argument's LOW SIX BITS into value bits 0..5 of the word at
             * +0x80 (`rlwimi r0,r3,0,26,31`: mask PPC 26..31 = 0x3F, SH = 0 so the rotate is the
             * IDENTITY), stores it, then ORs 0x04000000 into the word at +0x5FC and stores that. The
             * case planted the pointer at the image's own 0x80888718 and seeded BOTH fields, so
             * `w1=`/`w2=` are the answers and the four neighbours are the extent at two
             * displacements. `ret` is 0: the body returns nothing and r3 is an input.
             *
             * **THE ARGUMENT COMES FROM THE SHARED GENERATOR AS A WORD.** It has to: the retail's 35
             * call sites all pass `li r3, 0`, so if the driver computed a value here the field would
             * be a constant and the lattice's single-bit arguments would be a fiction. */
            GXSetCurrentMtx(tls_case_gxc_arg(index));
            ret = 0u;
            break;
        /* ---- AP-GZ: THREE NEGATED FLOATS IN ONE 12-BYTE WINDOW ---------------------------------- */
        case TLS_CASE_GXNEG:
            /* `fn_806159A0(obj, a, b, c)` - 7 instructions and no return: three `fneg` into `f4`,
             * `f1`, `f0` and three `stfs` at `+0x34`, `+0x38`, `+0x3C`. `fneg` is a SIGN-BIT
             * operation and MEASURED to be what this host's `-a` does (`build/a25_neg.c`), so the
             * transliteration writes `-a` and the case's `+0.0` cell is what separates it from
             * `0.0f - a`. `ret` is 0: the body returns nothing.
             *
             * The three arguments travel as `f32` through `f32_of` - a BIT COPY - so a qNaN and a
             * denormal reach the body unchanged. An sNaN is not in the table: the oracle's double
             * round trip would quieten it (AP-GW's (FFFFFF)). */
            fn_806159A0((void *)(uintptr_t)TLS_CASE_GXN_OBJ,
                        f32_of(tls_case_gxn_word(index, 0u)),
                        f32_of(tls_case_gxn_word(index, 1u)),
                        f32_of(tls_case_gxn_word(index, 2u)));
            ret = 0u;
            break;
        /* ---- AP-GY: TWO GX STATE FIELDS IN ONE BODY ---------------------------------------------- */
        case TLS_CASE_GXLDIST:
            /* `GXInitLightDistAttn(sel)` - 9 instructions, no callee, no branch, no return: it reads
             * `__GXData`, INSERTS the argument's LOW THREE BITS into value bits 4..6 of the word at
             * +0x254 (`rlwimi r0,r3,4,25,27`: the mask is PPC 25..27 = 0x70 and a left rotate by 4
             * fills it from value bits 0..2), stores it, then ORs 0x01000004 into the word at +0x5FC
             * and stores that. The case planted the pointer at the image's own 0x80888718 and seeded
             * BOTH fields, so `w1=`/`w2=` are the answers and the four neighbours are the store
             * extent at two displacements. `ret` is 0: the body returns nothing and r3 is an input.
             *
             * THE ARGUMENT COMES FROM THE SHARED GENERATOR as a WORD, not as a value the driver
             * computes, so the two sides cannot differ about which pattern a row is. */
            GXInitLightDistAttn(tls_case_gxd_arg(index));
            ret = 0u;
            break;
        case TLS_CASE_MTXQUAT:
            PSMTXQuat((void*)(uintptr_t)TLS_CASE_MTX, (const void*)(uintptr_t)TLS_CASE_Q);
            break;
        case TLS_CASE_MTXMULTVEC:
            PSMTXMultVec((const void*)(uintptr_t)TLS_CASE_M, (const void*)(uintptr_t)TLS_CASE_SRC,
                         (void*)(uintptr_t)TLS_CASE_DST);
            break;
        case TLS_CASE_DOT:
            ret = tls_case_bits_of_f32(PSVECDotProduct((const void*)(uintptr_t)TLS_CASE_A,
                                                       (const void*)(uintptr_t)TLS_CASE_B));
            break;
        case TLS_CASE_SQUAREMAG:
            ret = tls_case_bits_of_f32(PSVECSquareMag((const void*)(uintptr_t)TLS_CASE_A));
            break;
        case TLS_CASE_MAG:
            ret = tls_case_bits_of_f32(PSVECMag((const void*)(uintptr_t)TLS_CASE_A));
            break;
        /* ---- AP-FB: the integer / pointer leaves ------------------------------------------- */
        case TLS_CASE_GAUGE_INIT:
            fn_800A08E0((void*)(uintptr_t)TLS_CASE_OBJ);
            break;
        case TLS_CASE_VTXHOOK:
            fn_805E09A0(tls_case_vtxhook_value(index));
            break;
        case TLS_CASE_NETSDK:
            ret = fn_806D4030((void*)(uintptr_t)TLS_CASE_OBJ);
            break;
        case TLS_CASE_AUDIO_F:
            ret = tls_case_bits_of_f32(fn_805B6934());
            break;
        case TLS_CASE_AUDIO_U:
            ret = fn_805B6958();
            break;
        case TLS_CASE_LH_CTOR:
            atn_LoadHandle_constructor((void*)(uintptr_t)TLS_CASE_OBJ);
            break;
        case TLS_CASE_LH_GETDATA:
            ret = atn_LoadHandle_getData((const void*)(uintptr_t)TLS_CASE_OBJ);
            break;
        /* ---- AP-FD: the first non-leaf, and its leaf neighbour ------------------------------ */
        case TLS_CASE_TOWN:
            town_updateInteractionPoints((void*)(uintptr_t)TLS_CASE_TOWN_OBJ,
                                         (void*)(uintptr_t)tls_case_town_id(index));
            break;
        case TLS_CASE_FIELD_INIT:
            field_initContext((void*)(uintptr_t)TLS_CASE_OBJ);
            break;
        /* ---- AP-FE: the shared dependency layer --------------------------------------------- */
        case TLS_CASE_STRCRC:
            ret = str_findChar((const void*)(uintptr_t)TLS_CASE_STR);
            break;
        case TLS_CASE_BONEINDEX:
            ret = (u32)atn_Model_findBoneIndex((void*)(uintptr_t)TLS_CASE_BONE_MODEL,
                                               TLS_CASE_STR, (int)tls_case_bone_slot(index));
            break;
        /* ---- AP-FF: the cocoon-shockwave trio ----------------------------------------------- */
        case TLS_CASE_LH_NAME:
            ret = (u32)(uintptr_t)atn_LoadHandle_getName((const void*)(uintptr_t)TLS_CASE_OBJ);
            break;
        case TLS_CASE_SHOCK_FREE:
            shockwave_freeEmitter((void*)(uintptr_t)TLS_CASE_OBJ);
            break;
        /* ---- AP-FG: the destructor's closure (2 744 PPC bytes, 5 bodies) --------------------- */
        case TLS_CASE_DTOR:
            dtor_80084684((void*)(uintptr_t)TLS_CASE_DUNGEON);   /* the singleton is hardcoded */
            break;
        case TLS_CASE_CTXINIT:
            ret = (u32)(uintptr_t)fn_80082970((void*)(uintptr_t)TLS_G_LBL_807C709C);
            break;
        case TLS_CASE_ARENAS:
            fn_80082CAC((void*)(uintptr_t)TLS_CASE_DUNGEON);
            break;
        case TLS_CASE_ARENABLOCK: {
            u32 m = index / (unsigned int)TLS_CASE_KINDS;
            u32 sizes[6] = { 0u, 0x1f8u, 0x1f9u, 0x400u, 0x1000u, 0x2000u };
            fn_80084EE8((void*)(uintptr_t)TLS_CASE_DUNGEON_BLK,
                        (void*)(uintptr_t)(TLS_CASE_DUNGEON_MEM + (m % 8u)), sizes[m % 6u],
                        (const void*)(uintptr_t)0x807320F5u);
            break;
        }
        case TLS_CASE_TEXALLOC: {
            u32 m = index / (unsigned int)TLS_CASE_KINDS;
            u32 sizes[6] = { 0u, 0x1f8u, 0x1f9u, 0x1ffu, 0x400u, 0x1000u };
            ret = (u32)(uintptr_t)fn_8022AB18((void*)(uintptr_t)(TLS_CASE_DUNGEON_MEM + (m % 8u)),
                                              sizes[m % 6u], 3u);
            break;
        }
        /* ---- AP-FH: the closure's 140-byte tail ---------------------------------------------- */
        case TLS_CASE_DESTROY: {
            u32 m = index / (unsigned int)TLS_CASE_KINDS;
            dungeon_destroyContext((void*)(uintptr_t)TLS_G_LBL_807C709C, (void*)(uintptr_t)((m & 1u) ? 1u : 0u));
            break;
        }
        case TLS_CASE_RELEASE: {
            u32 m = index / (unsigned int)TLS_CASE_KINDS;
            u32 flags[3] = { 0xFFFFFFFFu, 0u, 1u };
            ret = (u32)(uintptr_t)fn_80084E78((void*)(uintptr_t)TLS_CASE_DUNGEON,
                                              (void*)(uintptr_t)flags[m % 3u]);
            break;
        }
        /* ---- AP-FJ: the boot path's last layer-3 symbol, and the queue's head by share --------- */
        case TLS_CASE_MEMGET:
            mem_getAllocSize((void*)(uintptr_t)TLS_CASE_DUNGEON);
            break;
        case TLS_CASE_LCENABLE: {
            u32 msr = tls_case_lc_msr(index);
            u32 hid2 = tls_case_lc_hid2(index);
            u32 calls = tls_case_lc_calls(index);
            u32 k;
            tls_platform_lc_reset();
            PPCMtmsr(msr);
            PPCMthid2(hid2);
            for (k = 0; k < calls; ++k)
                fn_805ED2C0();
            store_word(TLS_CASE_MODEL + 0x0u, PPCMfmsr());
            store_word(TLS_CASE_MODEL + 0x4u, PPCMfhid2());
            store_word(TLS_CASE_MODEL + 0x8u, tls_platform_lc_valid_count());
            store_word(TLS_CASE_MODEL + 0xcu,
                       tls_case_lc_digest(tls_platform_lc_valid, tls_platform_lc_tag));
            PPCMtmsr(0x00002000u);
            PPCMthid2(0x20000000u);          /* PSE | ... : the oracle's cpu_setup baseline */
            break;
        }
        /* ---- AP-FK: the depth-sort record lookup --------------------------------------------- */
        case TLS_CASE_DEPTHGET: {
            u32 n, cls, flag, key;
            int hit;
            u32 arg;
            tls_case_depth_params(index, &n, &hit, &cls, &flag, &arg, &key);
            ret = fn_800D6898((void*)(uintptr_t)TLS_CASE_DEPTH,
                              (void*)(uintptr_t)TLS_CASE_DEPTH_OBJ, arg);
            break;
        }
        /* ---- AP-FL: the head's closure's three matrix leaves ---------------------------------- */
        case TLS_CASE_MTXCONCAT:
            PSMTXConcat((const void*)(uintptr_t)TLS_CASE_M, (const void*)(uintptr_t)TLS_CASE_M2,
                        (void*)(uintptr_t)TLS_CASE_MTX);
            break;
        case TLS_CASE_MCOPY:
            atn_Matrix_copy((void*)(uintptr_t)TLS_CASE_MTX2, (const void*)(uintptr_t)TLS_CASE_M2);
            break;
        case TLS_CASE_MCONCAT:
            /* the FIRST slot is the destination - see the body's own comment: the retail rotates
             * r3 and r5, so `atn_Matrix_concat(ab, b, a)` is `PSMTXConcat(a, b, ab)`. */
            atn_Matrix_concat((void*)(uintptr_t)TLS_CASE_MTX, (const void*)(uintptr_t)TLS_CASE_M2,
                              (const void*)(uintptr_t)TLS_CASE_M);
            break;
        /* ---- AP-FM: the head's closure's best bytes-per-share leaf ---------------------------- */
        case TLS_CASE_FOCUSMV:
            /* the walker: three source matrices each, ONE fixed parent, and a count of 0..3 from the
             * shared generator. The destination is poisoned whole by `tls_case_write`, so a matrix
             * the body does not write is a differing word and not a leftover. */
            fn_8009A490((void*)(uintptr_t)TLS_CASE_FOCUS_OUT,
                        (const void*)(uintptr_t)TLS_CASE_FOCUS_A,
                        (const void*)(uintptr_t)TLS_CASE_FOCUS_B,
                        tls_case_focus_count(index),
                        (const void*)(uintptr_t)TLS_CASE_FOCUS_P);
            break;
        /* ---- AP-FO: the INDEXED sibling of the walker ---------------------------------------- */
        case TLS_CASE_FOCUSIDX:
            /* same operands plus the four index words; the destination is poisoned whole, so a
             * matrix the body does not write (or writes from the wrong B element) is a differing
             * word in a known position. */
            fn_8009A504((void*)(uintptr_t)TLS_CASE_FOCUS_OUT,
                        (const void*)(uintptr_t)TLS_CASE_FOCUS_A,
                        (const void*)(uintptr_t)TLS_CASE_FOCUS_B,
                        (const u32*)(uintptr_t)TLS_CASE_FOCUS_IDX,
                        tls_case_focus_count(index),
                        (const void*)(uintptr_t)TLS_CASE_FOCUS_P);
            break;
        /* ---- AP-FN: the field context's allocator -------------------------------------------- */
        case TLS_CASE_ALLOC:
            /* the case's four inputs come from the shared generator, so the two sides cannot differ
             * about which container order they are driving. The mutex pointer is ZERO in every
             * comparison case (see `tls_case_write`), so no platform lock is taken here. */
            ret = fn_800832AC((void*)(uintptr_t)TLS_CASE_ALLOC_OBJ,
                              tls_case_alloc_request(index),
                              tls_case_alloc_arg3(index),
                              tls_case_alloc_kind(index));
            break;
        /* ---- AP-FP: the third copy of the constructor, and the allocator's only RETURN --------- */
        case TLS_CASE_MEMALLOC:
            /* The singleton is HARDCODED in the body (`lis/addi 0x807C709C`), exactly as in
             * `mem_getAllocSize`, so the case seeds that address and nothing is passed in but the
             * two argument registers. `tls_case_write` owns the cold/warm split, the poison and the
             * answering set, so both sides read the same case. */
            ret = mem_alloc(tls_case_ma_request(index), tls_case_ma_kind(index));
            break;
        /* ---- AP-FQ: the lockon target-texture update ----------------------------------------- */
        case TLS_CASE_MEMTEX:
            /* Four slots: the context, the TARGET (the case's one null), the two-float vector, and
             * the alpha in f1 - which is why the prototype puts the f32 LAST (the ABI fills r3..r5
             * first). The floats travel as BITS through this arm so the comparison is exact even for
             * a NaN or a denormal alpha: `f32_of` is a bit copy, and `stfs`/`lfs` are modelled as bit
             * copies on both sides (the layer's convention since AP-FA). */
            atn_Lockon_updateTargetTextures((void*)(uintptr_t)TLS_CASE_MT_SELF,
                                            (void*)(uintptr_t)tls_case_mt_target(index),
                                            (const void*)(uintptr_t)TLS_CASE_MT_VEC,
                                            f32_of(tls_case_mt_alpha(index)));
            break;
        /* ---- AP-FR: the four remaining leaves of `atn_Model_updateMatrices`'s closure --------- */
        case TLS_CASE_BLEND2:
        case TLS_CASE_BLEND3:
            /* The two blend loops: the record array, the four-matrix source array and the poisoned
             * three-matrix destination are `tls_case_write`'s; the COUNT is 1..3 by construction.
             * `ret` is the ADVANCED r3 (`record + count * stride`), which is the loop's trip count
             * made observable - the tree's `void` declaration hides it, the retail does not. */
            ret = (fn == TLS_CASE_BLEND2)
                      ? fn_80099F74((void*)(uintptr_t)TLS_CASE_BLEND_REC,
                                    (const void*)(uintptr_t)TLS_CASE_BLEND_SRC,
                                    (void*)(uintptr_t)TLS_CASE_BLEND_OUT,
                                    tls_case_bl_count(index))
                      : fn_8009A018((void*)(uintptr_t)TLS_CASE_BLEND_REC,
                                    (const void*)(uintptr_t)TLS_CASE_BLEND_SRC,
                                    (void*)(uintptr_t)TLS_CASE_BLEND_OUT,
                                    tls_case_bl_count(index));
            break;
        case TLS_CASE_DCZERO:
            /* the unaligned start is the case: `dcbz` aligns DOWN, so (count 32, offset 0) zeroes
             * one block and (32, 1) zeroes two */
            DCZeroRange((void*)(uintptr_t)(TLS_CASE_DCZ + tls_case_dcz_offset(index)),
                        tls_case_dcz_count(index));
            break;
        case TLS_CASE_EVMGR:
            ret = fn_80476130((const void*)(uintptr_t)TLS_CASE_EVMGR_SELF);
            break;
        /* ---- AP-FS: the radar tier of the same closure, and the DMA queue spin ------------------ */
        case TLS_CASE_RADARMV:
            /* `dst[i] = parent * (src[idx[i]] * a[i])` - the source is INDEXED, so the case's
             * permutation is what separates this body from its sibling below. */
            fn_80090834((void*)(uintptr_t)TLS_CASE_FOCUS_OUT,
                        (const void*)(uintptr_t)TLS_CASE_FOCUS_A,
                        (const void*)(uintptr_t)TLS_CASE_FOCUS_B,
                        (const u32*)(uintptr_t)TLS_CASE_FOCUS_IDX,
                        tls_case_rd_count(index),
                        (const void*)(uintptr_t)TLS_CASE_FOCUS_P);
            break;
        case TLS_CASE_RADARB:
            /* `dst[i] = parent * (b[i] * a[i])` - both sources advance and there is NO index array,
             * so this kind ignores `TLS_CASE_FOCUS_IDX` (the case still writes it; stated in
             * code_cases.h rather than "fixed" by splitting the generator). */
            fn_800908FC((void*)(uintptr_t)TLS_CASE_FOCUS_OUT,
                        (const void*)(uintptr_t)TLS_CASE_FOCUS_A,
                        (const void*)(uintptr_t)TLS_CASE_FOCUS_B,
                        tls_case_rd_count(index),
                        (const void*)(uintptr_t)TLS_CASE_FOCUS_P);
            break;
        case TLS_CASE_DMAWAIT: {
            /* The subject is HID2, so the DRIVER seeds it and publishes the model state. The
             * restore is the FULL baseline (PSE | LSQE = 0xA0000000) rather than the LCENABLE arm's
             * PSE-only 0x20000000, because the oracle's `psq_check_enabled` raises an illegal
             * instruction for a non-indexed `psq_l` without LSQE - and every matrix kind that runs
             * after this one uses them. Nothing compares HID2 after this point, so the LCENABLE
             * arm's narrower restore stays as it is. */
            u32 hid2 = tls_case_dm_hid2(index);
            u32 len = tls_case_dm_len(index);
            PPCMthid2(hid2);
            fn_805ED5A0(len);
            store_word(TLS_CASE_MODEL + 0x0u, hid2);
            store_word(TLS_CASE_MODEL + 0x4u, PPCMfhid2());
            store_word(TLS_CASE_MODEL + 0x8u, len);
            PPCMthid2(0xA0000000u);
            break;
        }
        /* ---- AP-FT: the ACCUMULATING radar leaf ------------------------------------------------ */
        case TLS_CASE_ARBLEND:
            /* `dst[i] = src[idx1[i]]*w1[i] + src[idx2[i]]*w2[i]` - SCALAR arithmetic, no
             * `PSMTXConcat`, and the destination is read back by the second half (which accumulates
             * onto what the first half wrote, not onto what the case poisoned). */
            fn_800909B0((void*)(uintptr_t)TLS_CASE_FOCUS_OUT,
                        (const void*)(uintptr_t)TLS_CASE_FOCUS_B,
                        (const void*)(uintptr_t)TLS_CASE_BLEND_REC,
                        tls_case_ar_count(index));
            break;
        /* ---- AP-FU: the THREE-term radar leaf - the one whose destination is a POINTER WORD ---- */
        case TLS_CASE_ARBLEND3:
            /* `*(u32*)pp = A*wA + B*wB + C*wC`, `*(u32*)pp += 0x30` per record. r3 is the ADDRESS
             * of the caller's pointer word, so the first argument is TLS_CASE_AC_PP and the
             * destination array is whatever the case planted there (TLS_CASE_FOCUS_OUT). */
            fn_80090C58((void*)(uintptr_t)TLS_CASE_AC_PP,
                        (const void*)(uintptr_t)TLS_CASE_FOCUS_B,
                        (const void*)(uintptr_t)TLS_CASE_BLEND_REC,
                        tls_case_ac_count(index));
            break;
        /* ---- AP-FX: the FOUR-term leaf. Same shapes as its three-term sibling, wider record ---- */
        case TLS_CASE_ARBLEND4:
            /* `*(u32*)pp = A*wA + B*wB + C*wC + D*wD`, `*(u32*)pp += 0x30` per 0x24-byte record.
             * r3 is the ADDRESS of the caller's pointer word (trap (QQQ)), the four source matrices
             * are TLS_CASE_FOCUS_B and the records are the kind's OWN block at stride 0x24. */
            fn_800910D4((void*)(uintptr_t)TLS_CASE_AC_PP,
                        (const void*)(uintptr_t)TLS_CASE_FOCUS_B,
                        (const void*)(uintptr_t)TLS_CASE_A4_REC,
                        tls_case_a4_count(index));
            break;
        /* ---- AP-FY: THE ROOT - the whole focus/radar pipeline behind one dispatch -------------- */
        case TLS_CASE_MODELMTX:
            atn_Model_updateMatrices((void*)(uintptr_t)TLS_CASE_MD_SELF,
                                     (const void*)(uintptr_t)TLS_CASE_MD_R5,
                                     tls_case_md_bit(index, 1u) ? (const u32*)0
                                                                : (const u32*)(uintptr_t)TLS_CASE_MD_IDX);
            ret = 0u;
            break;
        /* ---- AP-FV: the two DMA programmers - the platform's SPR pair AND, since AP-GC, the
         * transfer they start. `fn_805ED400` is the LOAD (locked cache first, main memory second,
         * nibble 0x12); `fn_805ED430` is the STORE (main memory first, locked cache second, 0x02) -
         * the retail callers' own argument order. The four extra published words come from the
         * PLATFORM's decode, so the line compares the two decodes rather than one copied
         * expression (trap (VVV)). ---- */
        case TLS_CASE_LCDMAOUT:
        case TLS_CASE_LCDMAIN: {
            struct tls_platform_dma d;
            unsigned before = tls_platform_dma_transfers();
            if (fn == TLS_CASE_LCDMAOUT)
                fn_805ED400((void*)(uintptr_t)tls_case_lcdma_lc(index),
                            (void*)(uintptr_t)tls_case_lcdma_ram(index),
                            tls_case_lcdma_block(index));
            else
                fn_805ED430((void*)(uintptr_t)tls_case_lcdma_ram(index),
                            (void*)(uintptr_t)tls_case_lcdma_lc(index),
                            tls_case_lcdma_block(index));
            tls_platform_dma_decode(&d);
            store_word(TLS_CASE_DMA_ST + 0x00u, tls_platform_dma_u());
            store_word(TLS_CASE_DMA_ST + 0x04u, tls_platform_dma_l());
            store_word(TLS_CASE_DMA_ST + 0x08u, d.blocks);
            store_word(TLS_CASE_DMA_ST + 0x0Cu, d.lc);
            store_word(TLS_CASE_DMA_ST + 0x10u, d.mem);
            store_word(TLS_CASE_DMA_ST + 0x14u, tls_platform_dma_transfers() - before);
            break;
        }
        /* ---- AP-FW: the FOCUS PIPELINE - the double-buffered locked-cache slices --------------- */
        case TLS_CASE_FPA:
            /* `fn_8009A0F8` takes the destination ARRAY in r3. */
            fn_8009A0F8((void*)(uintptr_t)TLS_CASE_FP_DST,
                        (const void*)(uintptr_t)TLS_CASE_FOCUS_B,
                        TLS_CASE_FP_SRC + tls_case_fp_align(index),
                        tls_case_fp_count(index));
            break;
        case TLS_CASE_FPB:
            /* `fn_8009A2C0` takes the ADDRESS of the destination pointer word (trap (QQQ)). */
            fn_8009A2C0((void*)(uintptr_t)TLS_CASE_FP_PP,
                        (const void*)(uintptr_t)TLS_CASE_FOCUS_B,
                        TLS_CASE_FP_SRC + tls_case_fp_align(index),
                        tls_case_fp_count(index));
            break;
        /* ---- AP-GE: THE ENTRY CHAIN. `__init_user` is a `void(void)` guest body: it builds its
         * own frame, calls the `static __init_cpp`, and that body walks the DOL's `.ctors` at
         * 0x8072D2A0 - 101 non-zero words in the retail image, up to four in a case. Every call goes
         * out through `tls_guest_call`, which the probe's resolver routes to the SHARED recording
         * stub, so the log this kind compares is the same object the oracle's modelled `bctrl`
         * fills. `ret` stays 0: the body returns nothing. */
        case TLS_CASE_INITUSER:
            __init_user();
            ret = 0u;
            break;
        /* ---- AP-GG: THE LAST BODY OF THE PHASE 1 TIMELINE --------------------------------------- */
        case TLS_CASE_HUDPROJ:
            /* `atn_HUD_projectWorldPoints(self, obj)` - two pointers, no return. The object is BOTH
             * the HUD's `r31` AND the ROOT's `self` (`mr r3, r31` at 0x8009F620), so the case seeds
             * ONE block with both layouts and `tls_case_md_seed` plants the ROOT's eleven. The two
             * pointer WORDS the body loads (`lbl_8087EFB4`, `lbl_8087EF40`) are planted by the case
             * at their own `.bss` addresses, so this call needs no argument for them - and the port
             * reaches them through `&lbl_...`, which is what makes a wrong defsym placement a
             * differing line. */
            atn_HUD_projectWorldPoints((void*)(uintptr_t)TLS_CASE_HP_SELF,
                                       (void*)(uintptr_t)TLS_CASE_HP_OBJ);
            ret = 0u;
            break;
        /* ---- AP-GI: THE GAME'S `main` ----------------------------------------------------------- */
        case TLS_CASE_MAIN:
            /* `guest_main(void)` - the retail's `main`, 290 instructions. It takes no argument and
             * returns nothing, so the compared line is the CALL LOG it fills, its own frame and the
             * clock struct.
             *
             * THE CLOCK IS PINNED FROM THE CASE, before the body runs: `tls_platform_set_time`
             * switches to the virtual source and `tls_platform_set_virtual_time`/`_step` pin the
             * base and the rate. The oracle sets the same two numbers in its own driver arm, so the
             * six reads per iteration agree; with the DEFAULT (no step) every 64-bit delta would be
             * 0 by construction and the three `subfc`/`subfe` pairs would be unobservable. */
            tls_platform_set_time(TLS_TIME_VIRTUAL, 60750000u);
            tls_platform_set_virtual_time((u64)TLS_CASE_MAIN_TICK_BASE);
            tls_platform_set_virtual_time_step(TLS_CASE_MAIN_TICK_STEP);
            guest_main();
            ret = 0u;
            break;
        /* ---- AP-GJ: THE LAZILY-BUILT ALLOCATOR, BOTH BODIES ------------------------------------- */
        case TLS_CASE_FIELD: {
            /* `mem_free` and `field_initGridPoints` are the SAME 107 instructions at a 0x5A0 offset,
             * so the case calls BOTH - alternating, which is what makes a transcription error in
             * either one a differing line - and the COUNT is the lattice's second axis:
             *   calls = 1  -> the record is built and one pointer freed
             *   calls > 1  -> the later calls find `lbl_8087EF08` SET and only free, so the free
             *                 lists accumulate in order. A model that re-initialised would ZERO them
             *                 between frees, which is the ONLY observable form of the lazy guard.
             * Each call frees a DIFFERENT 8-byte slot, so no two calls free the same pointer. */
            unsigned int k, calls = tls_case_fld_calls(index);
            unsigned int row = tls_case_fld_row(index);
            for (k = 0; k < calls; ++k) {
                void *a = (void *)(uintptr_t)(TLS_CASE_FLD_BLK + (unsigned int)TLS_CASE_FLD_BLKSZ * row
                                              + 8u * k);
                if ((k & 1u) == 0u)
                    mem_free(a);
                else
                    field_initGridPoints(a);
            }
            ret = 0u;
            break;
        }
        /* ---- AP-GK: MSL's REFERENCE-COUNT RELEASE ------------------------------------------------ */
        case TLS_CASE_MSL:
            /* `msl_releaseRefCount(obj)` - 30 instructions, two counters and two vtable dispatches.
             * The object and its vtable are the CASE's: obj+4 is the secondary count (the lattice's
             * second axis) and obj+8 the primary one (bit 0), and the two slot words are non-zero only
             * on the rows whose bits plant them. Both `bctrl`s go through `tls_guest_call5`, so the
             * shared recording stub sees them and the report's log is the structural observable. */
            msl_releaseRefCount((void *)(uintptr_t)TLS_CASE_MSL_OBJ);
            ret = 0u;
            break;
        /* ---- AP-GX: TWO LEVELS, TWO DISPLACEMENTS, TWO DECOYS ------------------------------------- */
        case TLS_CASE_CAMPTR:
            /* `fn_80478198(handle)` - 8 instructions: `handle+4` -> payload, guard, `payload+0x54`
             * -> a pointer, `that+0x2C` -> the answer. The case plants FOUR objects, so a body that
             * swapped the pair (or read +0x54 at both levels) answers one of the decoys - which are
             * valid mapped words, so the wrong answer is a differing line and not a fault. */
            ret = fn_80478198((const void *)(uintptr_t)TLS_CASE_CPTR_H);
            break;
        /* ---- AP-GW: SIX CONSECUTIVE FLOAT STORES (+0x10..+0x27) --------------------------------- */
        case TLS_CASE_LIGHTATTN:
            /* `fn_80615700(obj, a, b, c, d, e, f)` - 7 instructions, no callee, no load, no branch,
             * no return. The six arguments travel as `f32` (the case's own bit patterns, converted
             * by `f32_of` and NOT recomputed), the object is the case's block, and the answer is the
             * six words the body leaves behind - so `ret` is 0 and the report compares memory.
             * A body that converted a value (`a + 0.0f`, a `(f64)` round trip) would answer 0 for
             * the -0.0 cell and would quiet the qNaN, which is why `row = 1` carries both. */
            fn_80615700((void *)(uintptr_t)TLS_CASE_GXL_OBJ,
                        f32_of(tls_case_gxl_word(index, 0u)),
                        f32_of(tls_case_gxl_word(index, 1u)),
                        f32_of(tls_case_gxl_word(index, 2u)),
                        f32_of(tls_case_gxl_word(index, 3u)),
                        f32_of(tls_case_gxl_word(index, 4u)),
                        f32_of(tls_case_gxl_word(index, 5u)));
            ret = 0u;
            break;
        /* ---- AP-GV: THE FAMILY'S LAST TWO (+96 and +104) ----------------------------------------- */
        case TLS_CASE_CAMFIELD3:
            ret = fn_80477FDC((const void *)(uintptr_t)TLS_CASE_CAM_H);
            break;
        case TLS_CASE_CAMFIELD4:
            ret = fn_80477FF8((const void *)(uintptr_t)TLS_CASE_CAM_H);
            break;
        /* ---- AP-GU: THE SECOND OF THE FOUR ADJACENT 28-BYTE BODIES ------------------------------- */
        case TLS_CASE_CAMFIELD2:
            /* `fn_80477FC0(handle)` - the sibling with `lwz r3, 108(r3)`. Its three wrong
             * displacements are the three bodies that bracket it, INCLUDING kind 64's body, so the
             * case plants all four window words. */
            ret = fn_80477FC0((const void *)(uintptr_t)TLS_CASE_CAM_H);
            break;
        /* ---- AP-GT: THE FIRST OF FOUR ADJACENT 28-BYTE BODIES ------------------------------------ */
        case TLS_CASE_CAMFIELD:
            /* `fn_80477FA4(handle)` - 7 instructions, no callee, no store: the word at payload+100.
             * Its three wrong displacements are the three SIBLING bodies at +96/+104/+108, so the case
             * plants those offsets with words the answer cannot equal. */
            ret = fn_80477FA4((const void *)(uintptr_t)TLS_CASE_CAM_H);
            break;
        /* ---- AP-GS: the LoadHandle STATUS BYTE --------------------------------------------------- */
        case TLS_CASE_LHSTATUS:
            /* `atn_LoadHandle_getStatus(handle)` - the fourth LoadHandle member and a CITATION SHIFT
             * from `atn_LoadHandle_getName`, whose case arm this branch sits above: `lwz r3,4(r3)` /
             * null guard / `lbz r3,4(r3)`. The answer IS the return word, so the payload prints the
             * four inputs (`st=`, `lo=`, `nul=`, `pw=`) and `hb=` - the byte at handle+4, which is what
             * a body that dropped the SECOND dereference would return. */
            ret = atn_LoadHandle_getStatus((const void *)(uintptr_t)TLS_CASE_LHS_H);
            break;
        /* ---- AP-GR: THE SAME WORD's OTHER TEN BITS ------------------------------------------------- */
        case TLS_CASE_TEXEXT2:
            /* `fn_806163E0(obj)` - the sister, five instructions: `((*(u32 *)(obj+8) >> 10) & 0x3FF)
             * + 1`. Its own case, with its own SPLIT (`f ^ 0x000FFC00`), because complementing kind
             * 61's ten bits would leave a wrong-half body answering the same on half the rows. */
            ret = fn_806163E0((const void *)(uintptr_t)tls_case_tx2_obj(index));
            break;
        /* ---- AP-GQ: THE TEXTURE-EXTENT GETTER ---------------------------------------------------- */
        case TLS_CASE_TEXEXT:
            /* `fn_806163C0(obj)` - 5 instructions, no callee, no store: `((*(u32 *)(obj+8) & 0x3FF)
             * + 1) & 0xFFFF`. A getter's answer IS the return word, so `ret` is the whole payload and
             * the report prints only the two INPUT words (`f=`, `g=`) - see code_cases.h. The case
             * plants BOTH objects and passes exactly one, so a body that ignored its argument cannot
             * pass a single cell. */
            ret = fn_806163C0((const void *)(uintptr_t)tls_case_tx_obj(index));
            break;
        /* ---- AP-GP: THE CHANGE-DETECTING ENQUEUE -------------------------------------------------- */
        case TLS_CASE_VIDMODE:
            /* `fn_80607120(mode)` - 8 instructions and no callee: read the latch, and only if the
             * mode differs, latch it and OR 0x10 into the pending-bit word. `ret` is r3, which the
             * retail returns UNCHANGED on both paths - so the return word (field 2) is the argument
             * itself and a body that reused r3 as a temp is a differing line before any memory moves.
             * The case planted both real words and poisoned the three between/after them (see
             * code_cases.h), so `f=`/`l=` are the answers and `m0=`/`m1=`/`nb=` the store extent. */
            ret = fn_80607120(tls_case_vm_value(index));
            break;
        /* ---- AP-GO: THE ONE-FIELD SETTER WITH A DEFAULT ------------------------------------------ */
        case TLS_CASE_MODELSET:
            /* `fn_800BDB40(self, value)` - 6 instructions: the field is written FIRST, and only a
             * ZERO argument is replaced by the `.sda21` default `lbl_8087EFB8`. The case's aliasing
             * axis makes that ORDER a compared word (see code_cases.h). */
            fn_800BDB40((void *)(uintptr_t)tls_case_gom_self(index), tls_case_gom_value(index));
            ret = 0u;
            break;
        /* ---- AP-GN: THE GX DRIVER's TWO-BIT FIELD ------------------------------------------------ */
        case TLS_CASE_GXGAMMA:
            /* `fn_80615400(arg)` - 5 instructions and no return: it reads `__GXData`, inserts the
             * argument's bits 14..15 into bits 7..8 of the word at +0x23C and stores it back. The
             * case planted the pointer at the image's own 0x80888718 and seeded the word, so the
             * report's `w=` is the answer and `lo=`/`hi=` are the store's extent. */
            fn_80615400(tls_case_gx_value(index));
            ret = 0u;
            break;
        /* ---- AP-GM: MSL's SATURATING DOUBLE -> u32 CAST ------------------------------------------ */
        case TLS_CASE_CLAMP: {
            /* `runtime_clampDouble(f64)` - 23 instructions, a DOUBLE in f1 and a u32 in r3, which
             * is why this kind's compared field is the RETURN WORD and not a memory region. The
             * input is the 8 bytes the shared case wrote at TLS_CASE_CLAMP_X, loaded here through
             * the port's big-endian accessor (`tls_bef64_ld`) and on the oracle's side through
             * `mem_read64` + memcpy - the same two bytes, by two different readers.
             *
             * The body's frame is its own (TLS_GUEST_CODE_FRAME + 0x7100) and the case poisons it;
             * the report's `cv=` is the word at r1+0x0C, i.e. exactly what the body's own
             * `lwz r3,12(r1)` reads, so the comparison can see WHICH store the body made. */
            f64 arg = tls_bef64_ld((const void *)(uintptr_t)TLS_CASE_CLAMP_X);
            ret = runtime_clampDouble(arg);
            break;
        }
        /* ---- AP-GL: THE LOCKED CACHE's DISABLE -------------------------------------------------- */
        case TLS_CASE_LCDISABLE: {
            /* The body has no argument and no return; what it does is to the PLATFORM's state, so the
             * case seeds that state and then publishes the three observed words into its block. The
             * oracle plants its OWN model's array from the same two bits and publishes the same three
             * words - the comparison is three words of memory, exactly as kind 12 compares MSR/HID2. */
            unsigned int slots = tls_case_lc_slots(index);
            unsigned int hid2 = TLS_HID2_LCE | (tls_case_lc_bit(index, 0u) ? TLS_CASE_LC_OTHER : 0u);
            unsigned int k;
            tls_platform_lc_reset();
            PPCMthid2(hid2);
            tls_platform_lc_seed_valid(slots);
            (void)k;
            LCDisable();
            store_word(TLS_CASE_LC_ST + 0x0u, PPCMfhid2());
            store_word(TLS_CASE_LC_ST + 0x4u, tls_platform_lc_valid_count());
            store_word(TLS_CASE_LC_ST + 0x8u, tls_platform_lc_dcbi_calls());
            ret = 0u;
            break;
        }        default:
            /* A KIND WITH NO ARM HERE LEAVES ITS COMPARED REGION AS `tls_case_write` POISONED IT,
             * so the omission is a differing word rather than a pass - and the oracle fails loudly
             * for its own half (`ORACLE: no arm for kind ...`). */
            break;
        }
        tls_case_report(index, load_word, ret);
    }
    return 0;
}
