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
#include "tls_be.h"
#include "tls_guest_api.h"
#include "tls_guest_call.h"
#include "tls_ps.h"
#include "code_cases.h"

static void store_word(u32 addr, u32 bits) { tls_be32_st((void*)(uintptr_t)addr, bits); }
static u32 load_word(u32 addr) { return tls_be32_ld((void*)(uintptr_t)addr); }

static void report(const char* why) {
    __builtin_printf("PROBE FAILED: %s\n", why);
}

int main(void) {
    tls_boot_state st;
    unsigned int index;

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
     * table returns 0 and is still RECORDED, so a wrong vtable slot is a diff and not a pass. */
    tls_guest_call_reset();
    tls_guest_call_set_resolver(tls_case_guest_stub);

    for (index = 0; index < 2048u; ++index) {
        unsigned int ret = 0u;
        int fn = tls_case_function(index);
        tls_case_write(index, store_word);
        if (fn == TLS_CASE_MTXQUAT || fn == TLS_CASE_MTXMULTVEC) {
            /* destination memory is part of the case's input only by being whatever the image
             * holds; zero it so a previous case cannot leak in on either side */
            int i;
            for (i = 0; i < 12; ++i) store_word(TLS_CASE_MTX + 4u * (unsigned int)i, 0u);
            for (i = 0; i < 3; ++i) store_word(TLS_CASE_DST + 4u * (unsigned int)i, 0u);
        }
        switch (fn) {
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
        default:
            break;
        }
        tls_case_report(index, load_word, ret);
    }
    return 0;
}
