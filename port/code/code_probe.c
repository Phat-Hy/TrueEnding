/* =============================================================================================
 * 5c.46 AP-FA: THE PROBE - the five transliterated functions driven from the SAME case generator
 * as `port/code/oracle_ref.c`, through the port's own model, on REAL guest memory mapped at its
 * real address.
 *
 * The comparison target is the oracle's output (cpu.c's instruction models). Everything that is
 * not the model is shared: `code_cases.h` builds the operands, both programs write them as
 * big-endian guest words, and `tls_case_report` prints the same line.
 *
 * The three .sdata2 constants are read from `orig/main.dol` - the RETAIL image - through their
 * symbols, so this program also proves the label addresses and the big-endian float read; the
 * oracle hard-codes the same three values, so a disagreement fails the comparison.
 * ============================================================================================= */

#include "../platform/tls_platform.h"
#include "../platform/tls_platform_boot.h"
#include "tls_be.h"
#include "tls_guest_api.h"
#include "tls_ps.h"
#include "code_cases.h"

static void store_word(u32 addr, u32 bits) { tls_be32_st((void*)(uintptr_t)addr, bits); }
static u32 load_word(u32 addr) { return tls_be32_ld((void*)(uintptr_t)addr); }

static u32 bits_of_f32(float v) {
    u32 bits;
    __builtin_memcpy(&bits, &v, 4);
    return bits;
}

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

    for (index = 0; index < 2048u; ++index) {
        float result = 0.0f;
        int fn = tls_case_function(index);
        tls_case_write(index, store_word);
        if (fn == TLS_CASE_MTXQUAT || fn == TLS_CASE_MTXMULTVEC) {
            /* destination memory is part of the case's input only by being whatever the image
             * holds; zero it so a previous case cannot leak in on either side */
            int i;
            for (i = 0; i < 12; ++i) store_word(TLS_CASE_MTX + 4u * (unsigned int)i, 0u);
            for (i = 0; i < 3; ++i) store_word(TLS_CASE_DST + 4u * (unsigned int)i, 0u);
        }
        if (fn == TLS_CASE_MTXQUAT)
            PSMTXQuat((void*)(uintptr_t)TLS_CASE_MTX, (const void*)(uintptr_t)TLS_CASE_Q);
        else if (fn == TLS_CASE_MTXMULTVEC)
            PSMTXMultVec((const void*)(uintptr_t)TLS_CASE_M, (const void*)(uintptr_t)TLS_CASE_SRC,
                         (void*)(uintptr_t)TLS_CASE_DST);
        else if (fn == TLS_CASE_DOT)
            result = PSVECDotProduct((const void*)(uintptr_t)TLS_CASE_A,
                                     (const void*)(uintptr_t)TLS_CASE_B);
        else if (fn == TLS_CASE_SQUAREMAG)
            result = PSVECSquareMag((const void*)(uintptr_t)TLS_CASE_A);
        else
            result = PSVECMag((const void*)(uintptr_t)TLS_CASE_A);
        tls_case_report(index, load_word, bits_of_f32, result);
    }
    return 0;
}
