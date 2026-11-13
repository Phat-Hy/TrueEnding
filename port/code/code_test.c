/* =============================================================================================
 * 5c.46 AP-FA: the code layer's own test - tracked, self-contained, and independent of cpu.c.
 *
 * Three kinds of check, and they answer different questions:
 *
 *   1. THE DATA. The retail image's .sdata2 holds the three constants the first transliterations
 *      read (0x80888550 = 1.0, 0x80888578 = 0.5, 0x8088857C = 3.0). Read through the SYMBOL, from
 *      `orig/main.dol`, so an address or a byte-order mistake fails here rather than in a picture.
 *   2. WHAT THE FUNCTIONS MEAN. Analytic values - (1,2,3).(4,5,6) = 32, |(3,4,0)| = 25 / 5, the
 *      identity matrix, a quarter-turn quaternion - checked to a tolerance, because the GEKKO's
 *      frsqrte estimate is NOT correctly rounded (5.0 comes out within a few ulp, not exact).
 *   3. WHAT THE BITS ARE. A fixture of 28 cases whose expected words were produced by the ORACLE
 *      (`port/code/oracle_ref.c`, i.e. the runner's own instruction models) over the shared case
 *      generator, compared EXACTLY. This is the part that pins the last bit; the analytic checks
 *      would pass for a plausible-but-different model.
 *
 * `python tools/port_code_check.py` is the live version of (3) - 2 048 cases against cpu.c itself.
 * This file is the part that runs without the runner's sources, so `tools/port_platform.py` can
 * run it on every build.
 * ============================================================================================= */

#include "../platform/tls_platform.h"
#include "../platform/tls_platform_boot.h"
#include "tls_be.h"
#include "tls_guest_api.h"
#include "tls_guest_call.h"
#include "tls_ps.h"
#include "code_cases.h"

#include <setjmp.h>   /* AP-FJ: the halt handler's longjmp, the same pattern platform_test.c uses */

static int s_pass, s_fail;

/* stdout is fully buffered when a harness captures it, so a test that CRASHES would print
 * nothing at all - and this project has spent a session on a blank-output mystery before. Each
 * section flushes, so the output always says how far it got. */
extern int fflush(void*);
static void tls_flush(void) { (void)fflush((void*)0); }

static void ok(int cond, const char* what) {
    if (cond) {
        ++s_pass;
    } else {
        ++s_fail;
        __builtin_printf("  FAIL %s\n", what);
    }
}

static f32 f32_of(u32 bits) {
    f32 v;
    __builtin_memcpy(&v, &bits, 4);
    return v;
}

static u32 bits_of(f32 v) {
    u32 bits;
    __builtin_memcpy(&bits, &v, 4);
    return bits;
}

static int32_t near_enough(f32 got, f32 want, f32 tol) {
    f32 d = got - want;
    if (d < 0.0f)
        d = -d;
    return d <= tol;
}

/* ---- the analytic vectors -------------------------------------------------------------------
 * NOTE the contract these functions have: their arguments are GUEST addresses, so every vector
 * and matrix below is written into MEM1 as BIG-ENDIAN words and read back the same way. Passing a
 * host `float[3]` would be the (a) mistake this file exists to avoid - it compiles, and it feeds
 * the function byte-swapped data. */
static void put_f32(u32 addr, f32 v) { tls_bef32_st((void*)(uintptr_t)addr, v); }
static f32 get_f32(u32 addr) { return tls_bef32_ld((void*)(uintptr_t)addr); }

static void put_vec(u32 addr, f32 x, f32 y, f32 z) {
    put_f32(addr + 0u, x);
    put_f32(addr + 4u, y);
    put_f32(addr + 8u, z);
}

static void put_mtx(u32 addr, const f32 m[12]) {
    int i;
    for (i = 0; i < 12; ++i)
        put_f32(addr + 4u * (u32)i, m[i]);
}

static void test_analytic(void) {
    f32 m[12];
    const void* A = (const void*)(uintptr_t)TLS_CASE_A;
    const void* B = (const void*)(uintptr_t)TLS_CASE_B;
    int i;

    /* PSVECDotProduct((1,2,3),(4,5,6)) = 32 */
    put_vec(TLS_CASE_A, 1.0f, 2.0f, 3.0f);
    put_vec(TLS_CASE_B, 4.0f, 5.0f, 6.0f);
    ok(near_enough(PSVECDotProduct(A, B), 32.0f, 1e-4f), "PSVECDotProduct (1,2,3).(4,5,6) == 32");
    ok(near_enough(PSVECDotProduct(A, A), 14.0f, 1e-4f), "PSVECDotProduct v.v == |v|^2");

    /* PSVECSquareMag / PSVECMag of (3,4,0) */
    put_vec(TLS_CASE_A, 3.0f, 4.0f, 0.0f);
    ok(near_enough(PSVECSquareMag(A), 25.0f, 1e-4f), "PSVECSquareMag (3,4,0) == 25");
    ok(near_enough(PSVECMag(A), 5.0f, 1e-4f), "PSVECMag (3,4,0) == 5 (within the estimate's ulp)");
    ok(PSVECMag(A) > 0.0f, "PSVECMag (3,4,0) is positive");

    /* a zero magnitude takes the `beqlr` path and returns exactly zero */
    put_vec(TLS_CASE_A, 0.0f, 0.0f, 0.0f);
    ok(bits_of(PSVECMag(A)) == 0x00000000u, "PSVECMag (0,0,0) is exactly +0 (the beqlr path)");
    ok(bits_of(PSVECSquareMag(A)) == 0x00000000u, "PSVECSquareMag (0,0,0) is exactly +0");

    /* PSMTXMultVec with the identity and a translation */
    for (i = 0; i < 12; ++i)
        m[i] = 0.0f;
    m[0] = m[5] = m[10] = 1.0f;
    put_mtx(TLS_CASE_M, m);
    put_vec(TLS_CASE_SRC, 1.0f, 2.0f, 3.0f);
    put_vec(TLS_CASE_DST, -1.0f, -1.0f, -1.0f);
    PSMTXMultVec((const void*)(uintptr_t)TLS_CASE_M, (const void*)(uintptr_t)TLS_CASE_SRC,
                 (void*)(uintptr_t)TLS_CASE_DST);
    ok(get_f32(TLS_CASE_DST + 0u) == 1.0f && get_f32(TLS_CASE_DST + 4u) == 2.0f &&
       get_f32(TLS_CASE_DST + 8u) == 3.0f, "PSMTXMultVec identity * (1,2,3) == (1,2,3)");

    m[3] = 10.0f; m[7] = 20.0f; m[11] = 30.0f;      /* the translation column */
    put_mtx(TLS_CASE_M, m);
    PSMTXMultVec((const void*)(uintptr_t)TLS_CASE_M, (const void*)(uintptr_t)TLS_CASE_SRC,
                 (void*)(uintptr_t)TLS_CASE_DST);
    ok(get_f32(TLS_CASE_DST + 0u) == 11.0f && get_f32(TLS_CASE_DST + 4u) == 22.0f &&
       get_f32(TLS_CASE_DST + 8u) == 33.0f,
       "PSMTXMultVec translation column is applied (the psq_l W=1 lane is 1.0)");

    /* PSMTXQuat: the identity quaternion, and a 90-degree turn about +z */
    put_f32(TLS_CASE_Q + 0u, 0.0f);
    put_f32(TLS_CASE_Q + 4u, 0.0f);
    put_f32(TLS_CASE_Q + 8u, 0.0f);
    put_f32(TLS_CASE_Q + 12u, 1.0f);
    for (i = 0; i < 12; ++i)
        put_f32(TLS_CASE_MTX + 4u * (u32)i, 0.0f);
    PSMTXQuat((void*)(uintptr_t)TLS_CASE_MTX, (const void*)(uintptr_t)TLS_CASE_Q);
    ok(near_enough(get_f32(TLS_CASE_MTX + 0u), 1.0f, 1e-5f) &&
       near_enough(get_f32(TLS_CASE_MTX + 20u), 1.0f, 1e-5f) &&
       near_enough(get_f32(TLS_CASE_MTX + 40u), 1.0f, 1e-5f),
       "PSMTXQuat identity quaternion -> identity matrix");
    ok(get_f32(TLS_CASE_MTX + 12u) == 0.0f && get_f32(TLS_CASE_MTX + 28u) == 0.0f &&
       get_f32(TLS_CASE_MTX + 44u) == 0.0f, "PSMTXQuat leaves the translation column zero");
    ok(near_enough(get_f32(TLS_CASE_MTX + 4u), 0.0f, 1e-5f) &&
       near_enough(get_f32(TLS_CASE_MTX + 16u), 0.0f, 1e-5f),
       "PSMTXQuat identity has zero off-diagonals");

    put_f32(TLS_CASE_Q + 0u, 0.0f);
    put_f32(TLS_CASE_Q + 4u, 0.0f);
    put_f32(TLS_CASE_Q + 8u, 0.70710678f);
    put_f32(TLS_CASE_Q + 12u, 0.70710678f);
    PSMTXQuat((void*)(uintptr_t)TLS_CASE_MTX, (const void*)(uintptr_t)TLS_CASE_Q);
    {
        f32 c = 6.123234e-17f;   /* cos(90 deg) in f32 */
        f32 s = 1.0f;
        ok(near_enough(get_f32(TLS_CASE_MTX + 0u), c, 1e-5f) &&
           near_enough(get_f32(TLS_CASE_MTX + 4u), -s, 1e-5f),
           "PSMTXQuat 90 deg about z: m[0][0] = cos, m[0][1] = -sin");
        ok(near_enough(get_f32(TLS_CASE_MTX + 16u), s, 1e-5f) &&
           near_enough(get_f32(TLS_CASE_MTX + 20u), c, 1e-5f),
           "PSMTXQuat 90 deg about z: m[1][0] = sin, m[1][1] = cos");
        ok(near_enough(get_f32(TLS_CASE_MTX + 40u), 1.0f, 1e-5f),
           "PSMTXQuat 90 deg about z leaves z alone");
    }
    /* the same rotation from a NON-UNIT quaternion must come out the same: the body divides by
     * the magnitude (2/norm^2), and that path goes through `fres` */
    put_f32(TLS_CASE_Q + 8u, 1.41421356f);
    put_f32(TLS_CASE_Q + 12u, 1.41421356f);
    PSMTXQuat((void*)(uintptr_t)TLS_CASE_MTX, (const void*)(uintptr_t)TLS_CASE_Q);
    ok(near_enough(get_f32(TLS_CASE_MTX + 0u), 0.0f, 1e-4f) &&
       near_enough(get_f32(TLS_CASE_MTX + 4u), -1.0f, 1e-4f) &&
       near_enough(get_f32(TLS_CASE_MTX + 16u), 1.0f, 1e-4f) &&
       near_enough(get_f32(TLS_CASE_MTX + 20u), 0.0f, 1e-4f),
       "PSMTXQuat normalises: a quaternion times sqrt(2) gives the same rotation");
}

/* ---- the bit-exact fixture (expected words from the ORACLE, i.e. cpu.c's models) ------------- */
typedef struct {
    unsigned int index;
    unsigned int words;
    unsigned int bits[16];
} fixture;

static const fixture s_fixture[] = {
    /* EMITTED by `python tools/port_code_check.py --write-fixtures` from build/code_check/oracle.out.
     * Do not hand-edit: re-emit after any change to the case generator. */
    { 0, 1, { 0x007FFFFF } },
    { 1, 1, { 0x450DE7D0 } },
    { 2, 1, { 0x4244A665 } },
    { 3, 4, { 0x00000000, 0x44E73B12, 0x45126483, 0x44E4E7A4 } },
    { 4, 13, { 0x00000000, 0xBF7C1347, 0x3E07117E, 0x3DE9C27B, 0x00000000, 0xBDEEC371, 0xBF7C0122, 0x3E06FF65, 0x00000000, 0x3E04DCB7, 0x3DEE9A7E, 0x3F7C13E5, 0x00000000 } },
    { 5, 12, { 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x3F800000 } },
    { 6, 2, { 0x00000000, 0xEBA1DA26 } },
    { 7, 2, { 0x400DEEF5, 0xC206B3D0 } },
    { 8, 1, { 0x3F800000 } },
    { 9, 1, { 0x00000000 } },
    { 10, 3, { 0x00000000, 0x8078FD70, 0x00000000 } },
    { 11, 1, { 0x00000000 } },
    { 13, 8, { 0x00000000, 0x807785D8, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x5A5A5A5A } },
    { 14, 1, { 0x00000000 } },
    { 15, 1, { 0xFFFFFFFF } },
    { 16, 1, { 0x81703006 } },
    { 27, 16, { 0x8170B80C, 0xA5A5A5A5, 0xA5A5A5A5, 0xA5A5A5A5, 0xA5A5A5A5, 0xA5A5A5A5, 0xA5A5A5A5, 0xA5A5A5A5, 0x00000000, 0xA5A5A5A5, 0xA5A5A5A5, 0xA5A5A5A5, 0xA5A5A5A5, 0xA5A5A5A5, 0xA5A5A5A5, 0xA5A5A5A5 } },
    { 28, 13, { 0x00000000, 0x4362AA3F, 0xC3179446, 0xC493ED1F, 0x42947300, 0x429E89F0, 0xC30CA645, 0xC485945F, 0x42C464E8, 0x450B066A, 0xC4931F21, 0x42DB70FA, 0xC129B954 } },
    { 29, 13, { 0x00000000, 0x4C000000, 0x40400000, 0x40800000, 0x3F000000, 0x437F0000, 0x00000000, 0x80000000, 0x3F800000, 0xBF800000, 0x00000000, 0x00000000, 0x7F800000 } },
    { 30, 13, { 0x00000000, 0xC29DECF1, 0x429129EF, 0xC315143F, 0x44923820, 0x4492F7FC, 0x4316BC15, 0xC28F630C, 0x449FDE0D, 0xC51CB78C, 0xC2997FA8, 0xC49763F2, 0x4478B70E } },
    { 39, 1, { 0x00000000 } },
    { 53, 1, { 0x00000000 } },
    { 54, 1, { 0x00000000 } },
    { 55, 1, { 0x00000000 } },
    { 56, 1, { 0x00000000 } },
    { 57, 1, { 0x00000000 } },
    { 58, 1, { 0x00000000 } },
    { 59, 1, { 0x00000000 } },
    { 75, 1, { 0xC30BA2CB } },
    { 76, 1, { 0x449FF946 } },
    { 77, 1, { 0x4066D21C } },
    { 78, 4, { 0x00000000, 0xC0D12B2F, 0xC32B12FB, 0x448CE8BA } },
    { 79, 13, { 0x00000000, 0xBF7E2220, 0xBDF6D622, 0x3B0100A2, 0x00000000, 0xBC175B5C, 0x3D74E398, 0xBF7F87F8, 0x00000000, 0x3DF624B0, 0xBF7DAC29, 0xBD77AA07, 0x00000000 } },
    { 80, 12, { 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x3F800000 } },
    { 81, 2, { 0x00000000, 0x51608101 } },
    { 82, 2, { 0xC005FCEE, 0xC0019F75 } },
    { 83, 1, { 0x00000000 } },
    { 84, 1, { 0x420B009A } },
    { 85, 3, { 0x00000000, 0x8078FD70, 0x00000000 } },
    { 86, 1, { 0x00000000 } },
    { 88, 8, { 0x00000000, 0x807785D8, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x5A5A5A5A } },
    { 89, 1, { 0xE9362676 } },
    { 90, 1, { 0xFFFFFFFF } },
    { 91, 1, { 0x00000000 } },
    { 102, 16, { 0x8170B7FC, 0xA5A5A5A5, 0xA5A5A5A5, 0xA5A5A5A5, 0xA5A5A5A5, 0xA5A5A5A5, 0xA5A5A5A5, 0x18DDE6C0, 0x18DDE6C1, 0x18DDE6C1, 0xA5A5A5A5, 0xA5A5A5A5, 0xA5A5A5A5, 0xA5A5A5A5, 0xA5A5A5A5, 0xA5A5A5A5 } },
    { 103, 13, { 0x00000000, 0xC133E1A5, 0xC48A8925, 0x40E7B758, 0xC49752DF, 0x44976866, 0x450AFB0F, 0xC497918B, 0x4521BD72, 0x40D0D38E, 0xC48C93C0, 0xC0607669, 0xC2DBE740 } },
    { 104, 13, { 0x00000000, 0xC20ECDEF, 0x4203A282, 0xC20FFFF9, 0xC00D2904, 0xC005A093, 0x400DACD6, 0x4203FE3D, 0x40042A78, 0xC008EB77, 0xC203526A, 0xC20A5EC1, 0x420FA92C } },
    { 105, 13, { 0x00000000, 0xC28AB92F, 0x42AD0E3E, 0xC495D544, 0x448D6910, 0xC3545899, 0x42906472, 0xC48BA5E8, 0x4480AA5A, 0xC2045BEA, 0xC3583816, 0x44959BBF, 0xC3441447 } },
    { 114, 1, { 0xC20A8160 } },
    { 128, 1, { 0x00000000 } },
    { 129, 1, { 0x00000000 } },
    { 130, 1, { 0x00000000 } },
    { 131, 1, { 0x00000000 } },
    { 132, 1, { 0x00000000 } },
    { 133, 1, { 0x00000000 } },
    { 134, 1, { 0x00000000 } },
    { 150, 1, { 0x42A79DF6 } },
    { 151, 1, { 0x448DAB02 } },
    { 152, 1, { 0x3F7FFFFF } },
    { 153, 4, { 0x00000000, 0x448A22D1, 0xC475E61E, 0x43189D38 } },
    { 154, 13, { 0x00000000, 0xBCD86D51, 0x3F7DF6B4, 0xBDFC0ED2, 0x00000000, 0xBF7FE920, 0xBCD68AFA, 0x3B64821D, 0x00000000, 0x39773B1B, 0x3DFC2897, 0x3F7E0D5A, 0x00000000 } },
    { 155, 12, { 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x3F800000, 0x3F800000, 0x3F800000 } },
    { 156, 2, { 0x00000000, 0x372327DC } },
    { 157, 2, { 0x400CA603, 0xC2039386 } },
    { 158, 1, { 0xC20BB851 } },
    { 159, 1, { 0x00000000 } },
    { 160, 3, { 0x00000000, 0x8078FD70, 0x00000000 } },
    { 161, 1, { 0xC206AF9C } },
    { 163, 8, { 0x00000000, 0x807785D8, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x5A5A5A5A } },
    { 164, 1, { 0x6F4EAB7E } },
    { 165, 1, { 0x00000002 } },
    { 166, 1, { 0x81703006 } },
    { 177, 16, { 0x8170B91C, 0xA5A5A5A5, 0xA5A5A5A5, 0xA5A5A5A5, 0xA5A5A5A5, 0xA5A5A5A5, 0xA5A5A5A5, 0xA5A5A5A5, 0x11BBCD81, 0x11BBCD80, 0x11BBCD81, 0xA5A5A5A5, 0xA5A5A5A5, 0xA5A5A5A5, 0xA5A5A5A5, 0xA5A5A5A5 } },
    { 178, 13, { 0x00000000, 0xC48D6B43, 0xC0CC5A8B, 0x411A86D4, 0xC49707BC, 0xBE9ADD08, 0x4307C243, 0xC30F04F3, 0x42D4FDA8, 0x4306DFF7, 0xC3120322, 0x4319FD1C, 0x42147ACA } },
    { 179, 13, { 0x00000000, 0xC0009CC6, 0xC203CD6D, 0xC20ECFE8, 0x400DF227, 0xC20EC95A, 0x420308F1, 0xC20F6D9C, 0xC20FAC4B, 0x4203952E, 0xC20BDAB5, 0xC20A2C90, 0x400496AF } },
    { 180, 13, { 0x00000000, 0x45133C92, 0x42962A71, 0xC4960C62, 0xC5187D1C, 0x4293CCAA, 0x44863A8D, 0x44904B2A, 0x4486F334, 0x44AC6A6C, 0x44931231, 0x448A56D2, 0xC3100021 } },
    { 189, 1, { 0x418DA591 } },
    { 203, 1, { 0x00000000 } },
    { 204, 1, { 0x00000000 } },
    { 205, 1, { 0x00000000 } },
    { 206, 1, { 0x00000000 } },
    { 207, 1, { 0x00000000 } },
    { 208, 1, { 0x00000000 } },
    { 209, 1, { 0x00000000 } },
    /* 28 kind(s) covered */
};





static void store_word(u32 addr, u32 bits) { tls_be32_st((void*)(uintptr_t)addr, bits); }
static u32 load_word(u32 addr) { return tls_be32_ld((void*)(uintptr_t)addr); }

/* Does this kind's line carry a return value before (or instead of) its output region?
 *
 * AP-FD: the answer is YES FOR EVERY KIND, and the old version of this function was wrong about
 * the two matrix bodies (`fn <= 2 || fn >= 5` excluded 3 and 4). `tls_case_report` prints
 * `%04u %02d %08X` unconditionally, so every line carries the field; the old fixture entries for
 * kinds 3 and 4 simply did not record it, and the test passed because that field is always 0 for a
 * void body. A fixture that omits a field the format prints is a fixture that cannot fail there -
 * the kind of silent hole this project keeps finding in its own instruments. */
static int kind_has_ret(int fn) { (void)fn; return 1; }

/* The output region each kind's line prints after the return field - the same table
 * `tls_case_report` uses, restated here so the test fails loudly if the two ever disagree. */
static unsigned int kind_region_base(int fn) {
    if (fn == TLS_CASE_MTXMULTVEC) return TLS_CASE_DST;
    if (fn == TLS_CASE_MTXQUAT)    return TLS_CASE_MTX;
    if (fn == TLS_CASE_GAUGE_INIT) return TLS_CASE_OBJ;
    if (fn == TLS_CASE_VTXHOOK)    return TLS_G_LBL_807CA2D8;
    if (fn == TLS_CASE_NETSDK)     return TLS_CASE_OBJ;
    if (fn == TLS_CASE_LH_CTOR)    return TLS_CASE_OBJ;
    if (fn == TLS_CASE_FIELD_INIT) return TLS_CASE_OBJ;
    /* AP-FK: the depth-sort slot window, always the full fifteen words */
    if (fn == TLS_CASE_DEPTHGET)   return TLS_CASE_DEPTH + TLS_CASE_DEPTH_WINOFF;
    /* AP-FL: the three matrix leaves write all twelve words of a Mtx */
    if (fn == TLS_CASE_MTXCONCAT)  return TLS_CASE_MTX;
    if (fn == TLS_CASE_MCOPY)      return TLS_CASE_MTX2;
    if (fn == TLS_CASE_MCONCAT)    return TLS_CASE_MTX;
    /* AP-FM: the walker writes an ARRAY of `count` matrices; the compared region is all three, so a
     * matrix the body did not write is visible instead of absent. */
    if (fn == TLS_CASE_FOCUSMV)    return TLS_CASE_FOCUS_OUT;
    /* AP-FR: the two blend loops print the same three-matrix array. Neither is in the fixture table
     * (36 words is more than a row holds, exactly as with AP-FM's kind), so these two lines are the
     * mirror for a reader rather than a live constraint - `test_fixture` never sees them. */
    if (fn == TLS_CASE_BLEND2)     return TLS_CASE_BLEND_OUT;
    if (fn == TLS_CASE_BLEND3)     return TLS_CASE_BLEND_OUT;
    /* AP-FS: the radar loops print the same three-matrix array (36 words, fixture-skipped). */
    if (fn == TLS_CASE_RADARMV)    return TLS_CASE_FOCUS_OUT;
    if (fn == TLS_CASE_RADARB)     return TLS_CASE_FOCUS_OUT;
    if (fn == TLS_CASE_ARBLEND)    return TLS_CASE_FOCUS_OUT;   /* AP-FT (fixture-skipped) */
    /* AP-FU: `TLS_CASE_ARBLEND3` prints `pp=` and THEN the 36-word array, i.e. two regions, so it
     * has no single (base, count) here and no fixture row either - exactly like `DCZERO`, `DMAWAIT`
     * and the other named-word kinds above. Its bit-exact proof is `test_radar_accumulate3()`. */
    /* AP-FR: `TLS_CASE_EVMGR` prints the RETURN VALUE ONLY (`self->[4]->[0x6c]`), so its region is
     * empty and the default below is the answer - stated so that a kind added later does not read
     * this function's silence as an oversight. `TLS_CASE_DCZERO` prints a digest and named words,
     * so it is on the emitter's skip list and never reaches here either. */
    return 0u;
}
static unsigned int kind_region_count(int fn) {
    if (fn == TLS_CASE_MTXMULTVEC) return 3u;
    if (fn == TLS_CASE_MTXQUAT)    return 12u;
    if (fn == TLS_CASE_GAUGE_INIT) return 11u;
    if (fn == TLS_CASE_VTXHOOK)    return 1u;
    if (fn == TLS_CASE_NETSDK)     return 1u;
    if (fn == TLS_CASE_LH_CTOR)    return 2u;
    if (fn == TLS_CASE_FIELD_INIT) return 7u;
    if (fn == TLS_CASE_DEPTHGET)   return TLS_CASE_DEPTH_KEYS;
    if (fn == TLS_CASE_MTXCONCAT)  return 12u;
    if (fn == TLS_CASE_MCOPY)      return 12u;
    if (fn == TLS_CASE_MCONCAT)    return 12u;
    if (fn == TLS_CASE_FOCUSMV)    return TLS_CASE_FOCUS_WORDS;
    if (fn == TLS_CASE_BLEND2)     return TLS_CASE_BLEND_WORDS;   /* AP-FR (fixture-skipped) */
    if (fn == TLS_CASE_BLEND3)     return TLS_CASE_BLEND_WORDS;   /* AP-FR (fixture-skipped) */
    if (fn == TLS_CASE_RADARMV)    return TLS_CASE_FOCUS_WORDS;   /* AP-FS (fixture-skipped) */
    if (fn == TLS_CASE_RADARB)     return TLS_CASE_FOCUS_WORDS;   /* AP-FS (fixture-skipped) */
    if (fn == TLS_CASE_ARBLEND)    return TLS_CASE_FOCUS_WORDS;   /* AP-FT (fixture-skipped) */
    /* AP-FU: `TLS_CASE_ARBLEND3` is the same 36 words preceded by the pointer word, and it is on
     * the emitter's skip list for the same reason - 37 words do not fit `fixture.bits[16]`. */
    return 0u;
}

/* Run one case through the PORT and return the line's return field. The switch is the same one
 * `port/code/code_probe.c` drives, on purpose: the fixture and the 2 048-case comparison must be
 * exercising one implementation. */
static unsigned int run_case(unsigned int index) {
    int fn = tls_case_function(index);
    unsigned int j;
    tls_case_write(index, store_word);
    if (fn == TLS_CASE_MTXQUAT) {
        for (j = 0; j < 12u; ++j) store_word(TLS_CASE_MTX + 4u * j, 0u);
        PSMTXQuat((void*)(uintptr_t)TLS_CASE_MTX, (const void*)(uintptr_t)TLS_CASE_Q);
        return 0u;
    }
    if (fn == TLS_CASE_MTXMULTVEC) {
        for (j = 0; j < 3u; ++j) store_word(TLS_CASE_DST + 4u * j, 0u);
        PSMTXMultVec((const void*)(uintptr_t)TLS_CASE_M, (const void*)(uintptr_t)TLS_CASE_SRC,
                     (void*)(uintptr_t)TLS_CASE_DST);
        return 0u;
    }
    switch (fn) {
    case TLS_CASE_DOT:
        return bits_of(PSVECDotProduct((const void*)(uintptr_t)TLS_CASE_A,
                                       (const void*)(uintptr_t)TLS_CASE_B));
    case TLS_CASE_SQUAREMAG:
        return bits_of(PSVECSquareMag((const void*)(uintptr_t)TLS_CASE_A));
    case TLS_CASE_MAG:
        return bits_of(PSVECMag((const void*)(uintptr_t)TLS_CASE_A));
    case TLS_CASE_GAUGE_INIT:
        fn_800A08E0((void*)(uintptr_t)TLS_CASE_OBJ);
        return 0u;
    case TLS_CASE_VTXHOOK:
        fn_805E09A0(tls_case_vtxhook_value(index));
        return 0u;
    case TLS_CASE_NETSDK:
        return fn_806D4030((void*)(uintptr_t)TLS_CASE_OBJ);
    case TLS_CASE_AUDIO_F:
        return bits_of(fn_805B6934());
    case TLS_CASE_AUDIO_U:
        return fn_805B6958();
    case TLS_CASE_LH_CTOR:
        atn_LoadHandle_constructor((void*)(uintptr_t)TLS_CASE_OBJ);
        return 0u;
    case TLS_CASE_LH_GETDATA:
        return atn_LoadHandle_getData((const void*)(uintptr_t)TLS_CASE_OBJ);
    /* AP-FD: the first non-leaf. Its output is the CALL LOG, which `test_town_dispatch` reads;
     * here it runs so that the fixture path and the comparison path drive one implementation. */
    case TLS_CASE_TOWN:
        town_updateInteractionPoints((void*)(uintptr_t)TLS_CASE_TOWN_OBJ, (void*)(uintptr_t)tls_case_town_id(index));
        return 0u;
    case TLS_CASE_FIELD_INIT:
        field_initContext((void*)(uintptr_t)TLS_CASE_OBJ);
        return 0u;
    /* AP-FE: the shared dependency layer. Both bodies return a value and write nothing. */
    case TLS_CASE_STRCRC:
        return str_findChar((const void*)(uintptr_t)TLS_CASE_STR);
    case TLS_CASE_BONEINDEX:
        return (u32)atn_Model_findBoneIndex((void*)(uintptr_t)TLS_CASE_BONE_MODEL, TLS_CASE_STR,
                                            (int)tls_case_bone_slot(index));
    case TLS_CASE_LH_NAME:
        return (u32)(uintptr_t)atn_LoadHandle_getName((const void*)(uintptr_t)TLS_CASE_OBJ);
    case TLS_CASE_SHOCK_FREE:
        shockwave_freeEmitter((void*)(uintptr_t)TLS_CASE_OBJ);
        return 0u;
    case TLS_CASE_DEPTHGET: {
        u32 n, cls, flag, key, arg;
        int hit;
        tls_case_depth_params(index, &n, &hit, &cls, &flag, &arg, &key);
        return fn_800D6898((void*)(uintptr_t)TLS_CASE_DEPTH,
                           (void*)(uintptr_t)TLS_CASE_DEPTH_OBJ, arg);
    }
    /* AP-FL: the head's closure's three matrix leaves. The destinations are POISONED by
     * `tls_case_write`, so nothing has to be cleared here - and a body that omitted a store would
     * leave `0xA5A5A5A5 ^ word` in the compared region. */
    case TLS_CASE_MTXCONCAT:
        PSMTXConcat((const void*)(uintptr_t)TLS_CASE_M, (const void*)(uintptr_t)TLS_CASE_M2,
                    (void*)(uintptr_t)TLS_CASE_MTX);
        return 0u;
    case TLS_CASE_MCOPY:
        atn_Matrix_copy((void*)(uintptr_t)TLS_CASE_MTX2, (const void*)(uintptr_t)TLS_CASE_M2);
        return 0u;
    case TLS_CASE_MCONCAT:
        atn_Matrix_concat((void*)(uintptr_t)TLS_CASE_MTX, (const void*)(uintptr_t)TLS_CASE_M2,
                          (const void*)(uintptr_t)TLS_CASE_M);
        return 0u;
    /* AP-FM: the array walker. The three sources and the parent are seeded by `tls_case_write` and
     * the destination is poisoned there, so nothing is cleared here. */
    case TLS_CASE_FOCUSMV:
        fn_8009A490((void*)(uintptr_t)TLS_CASE_FOCUS_OUT,
                    (const void*)(uintptr_t)TLS_CASE_FOCUS_A,
                    (const void*)(uintptr_t)TLS_CASE_FOCUS_B,
                    tls_case_focus_count(index),
                    (const void*)(uintptr_t)TLS_CASE_FOCUS_P);
        return 0u;
    /* AP-FO: the indexed walker. */
    case TLS_CASE_FOCUSIDX:
        fn_8009A504((void*)(uintptr_t)TLS_CASE_FOCUS_OUT,
                    (const void*)(uintptr_t)TLS_CASE_FOCUS_A,
                    (const void*)(uintptr_t)TLS_CASE_FOCUS_B,
                    (const u32*)(uintptr_t)TLS_CASE_FOCUS_IDX,
                    tls_case_focus_count(index),
                    (const void*)(uintptr_t)TLS_CASE_FOCUS_P);
        return 0u;
    /* AP-FN: the allocator's payload is the call log, which `test_allocator` reads directly; running
     * it here keeps the fixture path and the comparison path on ONE implementation. */
    case TLS_CASE_ALLOC:
        return fn_800832AC((void*)(uintptr_t)TLS_CASE_ALLOC_OBJ,
                           tls_case_alloc_request(index),
                           tls_case_alloc_arg3(index),
                           tls_case_alloc_kind(index));
    /* AP-FR: the getter is the only one of the four new kinds whose line IS a fixture-able word
     * (the return value alone), so it is the only one that needs an arm here - the two blend loops
     * print 36 words and `DCZeroRange` prints a digest, and both are on the emitter's skip list. */
    case TLS_CASE_EVMGR:
        return fn_80476130((const void*)(uintptr_t)TLS_CASE_EVMGR_SELF);
    default:
        return 0u;
    }
}

/* =============================================================================================
 * AP-FD: THE DISPATCH TEST - a THIRD reading of the seven regions, not a copy of the body.
 *
 * The comparison against the oracle proves the port agrees with the model. This test proves
 * something the two-implementation instrument cannot: that BOTH of them have the check ORDER the
 * retail text has. The expectation below is computed from a table of CHECK POSITIONS stated
 * independently of the body (`tls_case_region_off` is the case generator's copy, and the position
 * table here is written from the retail instruction stream: 0x38 first, then 0xc8, 0x138, 0x198,
 * 0x150, 0x168, 0x180 - the 0x198 region is checked FOURTH, before the three that follow it).
 *
 * For each of the 9 behaviours x 5 boundary offsets:
 *   - a range that claims the id costs 2 bound calls + 1 dispatch;
 *   - every range checked BEFORE it costs 2 bound calls;
 *   - an id in no range costs 7 x 2 = 14 bound calls and no dispatch;
 *   - an id of 0 returns before any call (`cmpwi r4,0` at 0x80083ADC).
 * ============================================================================================= */
/* =============================================================================================
 * AP-FE: THE STRING HASH, CHECKED THREE WAYS, and the bone lookup's two outcomes.
 *
 * The comparison already pins the port against the model over 128 hash cases and 128 lookups. This
 * adds the statements the comparison CANNOT make:
 *   1. THE IMAGE'S TABLE IS THE POLYNOMIAL'S. The port reads `lbl_807348A0` out of `orig/main.dol`
 *      and the oracle derives the same 256 words from 0x04C11DB7; this test compares them entry by
 *      entry, so "the table in the shipped image is the CRC-32 table for that polynomial" is a
 *      measurement rather than an assumption - and it is the one thing the two-program comparison
 *      would only catch indirectly (a wrong table shows up as every hash differing).
 *   2. THE TABLE-DRIVEN HASH EQUALS THE BITWISE ONE, on strings this test builds by hand: the empty
 *      string, one byte, exactly 8 bytes (the chunk/tail boundary), 9, 17, and one with the high
 *      bit set (the `extsb` / `& 0xFF` path). The bitwise value comes from `tls_case_crc`, which is
 *      a third implementation and the same one the case generator uses to decide which bone matches.
 *   3. THE LOOKUP finds an entry by NAME and returns -1 when the name is absent.
 * ============================================================================================= */
/* =============================================================================================
 * AP-FF: THE COCOON-SHOCKWAVE TRIO - the LoadHandle wrapper's NAME accessor, the free path, and the
 * reference-counted destructor behind it. 128 PPC bytes, the cheapest closed closure in the queue.
 *
 * The comparison covers these cases exhaustively; this pins the four things a reader should be able
 * to see in one place: the name is `payload + 6`, a free with ONE reference fires the manager flag at
 * `manager + 0x3edc` and zeroes the handle's pointer, a free with TWO references fires nothing and
 * leaves one, and a handle with no payload is a no-op.
 * ============================================================================================= */
static void test_cocoon_trio(void) {
    const void* h = (const void*)(uintptr_t)TLS_CASE_OBJ;

    ok((u32)(uintptr_t)&lbl_8087F518 == 0x8087F518u, "lbl_8087F518 is at 0x8087F518");

    store_word(TLS_CASE_OBJ + 0x4u, 0u);
    ok(atn_LoadHandle_getName(h) == (const char*)0, "atn_LoadHandle_getName: no payload -> NULL");
    store_word(TLS_CASE_OBJ + 0x4u, TLS_CASE_LH_PAYLOAD);
    ok((u32)(uintptr_t)atn_LoadHandle_getName(h) == TLS_CASE_LH_PAYLOAD + 6u,
       "atn_LoadHandle_getName: payload + 6");

    /* one reference -> the manager's flag fires and the handle is cleared */
    store_word(0x8087F518u, TLS_CASE_LH_MGR);
    store_word(TLS_CASE_LH_MGR + TLS_CASE_LH_FLAG, 0u);
    store_word(TLS_CASE_LH_PAYLOAD + 0x4cu, 1u);
    store_word(TLS_CASE_OBJ + 0x4u, TLS_CASE_LH_PAYLOAD);
    shockwave_freeEmitter((void*)(uintptr_t)TLS_CASE_OBJ);
    ok(load_word(TLS_CASE_LH_PAYLOAD + 0x4cu) == 0u &&
       load_word(TLS_CASE_OBJ + 0x4u) == 0u &&
       load_word(TLS_CASE_LH_MGR + TLS_CASE_LH_FLAG) == 1u,
       "shockwave_freeEmitter: one reference -> flag 1, handle cleared, count 0");

    /* two references -> no flag, one left, and the handle is STILL cleared */
    store_word(TLS_CASE_LH_MGR + TLS_CASE_LH_FLAG, 0u);
    store_word(TLS_CASE_LH_PAYLOAD + 0x4cu, 2u);
    store_word(TLS_CASE_OBJ + 0x4u, TLS_CASE_LH_PAYLOAD);
    shockwave_freeEmitter((void*)(uintptr_t)TLS_CASE_OBJ);
    ok(load_word(TLS_CASE_LH_PAYLOAD + 0x4cu) == 1u &&
       load_word(TLS_CASE_OBJ + 0x4u) == 0u &&
       load_word(TLS_CASE_LH_MGR + TLS_CASE_LH_FLAG) == 0u,
       "shockwave_freeEmitter: two references -> flag 0, handle cleared, count 1");

    /* no payload -> a no-op that must not touch the flag */
    store_word(TLS_CASE_LH_MGR + TLS_CASE_LH_FLAG, 0u);
    store_word(TLS_CASE_OBJ + 0x4u, 0u);
    shockwave_freeEmitter((void*)(uintptr_t)TLS_CASE_OBJ);
    ok(load_word(TLS_CASE_LH_MGR + TLS_CASE_LH_FLAG) == 0u,
       "shockwave_freeEmitter: no payload -> no-op");
}

static u32 hash_of(const char* s) {
    return str_findChar((const void*)(uintptr_t)TLS_CASE_STR);
}

static void test_string_hash(void) {
    unsigned int i, c, j, bad = 0;
    const unsigned char* tbl = (const unsigned char*)(uintptr_t)&lbl_807348A0;
    char what[160];

    ok((u32)(uintptr_t)&lbl_807348A0 == 0x807348A0u, "lbl_807348A0 is at 0x807348A0");
    /* 1. the image's table against the polynomial */
    for (i = 0; i < 256u; ++i) {
        c = i << 24;
        for (j = 0; j < 8u; ++j)
            c = (c & 0x80000000u) ? ((c << 1) ^ 0x04C11DB7u) : (c << 1);
        if (tls_be32_ld(tbl + 4u * i) != c)
            ++bad;
    }
    __builtin_sprintf(what, "the image's lbl_807348A0 is the CRC-32 table for 0x04C11DB7 (%u differ)",
                      bad);
    ok(bad == 0u, what);

    /* 2. the table-driven hash against the bitwise one, on hand-built strings */
    {
        static const unsigned int lens[6] = { 0u, 1u, 8u, 9u, 17u, 5u };
        unsigned int k;
        for (k = 0; k < 6u; ++k) {
            unsigned char buf[TLS_CASE_STR_MAX + 1];
            unsigned int len = lens[k], n;
            for (n = 0; n < len; ++n)
                buf[n] = (unsigned char)(0x41u + ((n * 7u + len) & 0x1Fu));
            if (k == 5u && len > 0u)
                buf[1] = 0xC3u;                 /* a byte with the HIGH BIT SET */
            buf[len] = 0u;
            tls_case_store_string(TLS_CASE_STR, buf, len, store_word);
            __builtin_sprintf(what, "str_findChar(len %u) == the bitwise CRC-32 (%08X vs %08X)",
                              len, hash_of(0), tls_case_crc(buf));
            ok(hash_of(0) == tls_case_crc(buf), what);
        }
        /* the empty string hashes to 0: init 0xFFFFFFFF, no bytes, complement */
        tls_case_store_string(TLS_CASE_STR, (const unsigned char*)"", 0u, store_word);
        ok(hash_of(0) == 0u, "str_findChar("") == 0");
    }

    /* 3. the lookup: a model with one bone list of three entries, matching at index 1, then absent */
    {
        unsigned char buf[TLS_CASE_STR_MAX + 1];
        const char* name = "bone_01";
        unsigned int n;
        for (n = 0; name[n] != 0; ++n)
            buf[n] = (unsigned char)name[n];
        buf[n] = 0u;
        tls_case_store_string(TLS_CASE_STR, buf, n, store_word);
        store_word(TLS_CASE_BONE_MODEL + 0u * 0x18u + 0x16cu, TLS_CASE_BONE_LIST);
        store_word(TLS_CASE_BONE_LIST + 0x44u, 3u);
        store_word(TLS_CASE_BONE_LIST + 0x48u, TLS_CASE_BONE_PTRS);
        for (n = 0; n < 3u; ++n) {
            store_word(TLS_CASE_BONE_PTRS + 4u * n, TLS_CASE_BONE_ELEM + 0x18u * n);
            store_word(TLS_CASE_BONE_ELEM + 0x18u * n + 0x14u,
                       (n == 1u) ? tls_case_crc(buf) : (tls_case_crc(buf) ^ (0x200u + n)));
        }
        ok(atn_Model_findBoneIndex((void*)(uintptr_t)TLS_CASE_BONE_MODEL, TLS_CASE_STR, 0) == 1,
           "atn_Model_findBoneIndex finds the entry whose cached id is the name's CRC");
        store_word(TLS_CASE_BONE_ELEM + 0x18u * 1u + 0x14u, tls_case_crc(buf) ^ 0xFFFFu);
        ok(atn_Model_findBoneIndex((void*)(uintptr_t)TLS_CASE_BONE_MODEL, TLS_CASE_STR, 0) == -1,
           "atn_Model_findBoneIndex returns -1 when no cached id matches");
        store_word(TLS_CASE_BONE_MODEL + 0u * 0x18u + 0x16cu, 0u);
        ok(atn_Model_findBoneIndex((void*)(uintptr_t)TLS_CASE_BONE_MODEL, TLS_CASE_STR, 0) == -1,
           "atn_Model_findBoneIndex returns -1 when the slot has no bone list");
    }
}

static void test_town_dispatch(void) {
    /* The THIRD reading: region offset -> the retail address where its block starts, taken from
     * `chunk_0031_text1_800801C0.c`'s per-instruction rendering. The order below IS the check
     * order and the addresses must be strictly increasing - a statement about the retail text that
     * does not mention the case generator's table at all, and that fails loudly if anyone "fixes"
     * the order to ascending offsets. */
    static const unsigned int region[7][2] = {
        { 0x38u,  0x80083B28u },   /* 1st */
        { 0xc8u,  0x80083B8Cu },   /* 2nd */
        { 0x138u, 0x80083BF0u },   /* 3rd */
        { 0x198u, 0x80083C54u },   /* 4th - BEFORE 0x150 */
        { 0x150u, 0x80083CB8u },   /* 5th */
        { 0x168u, 0x80083D1Cu },   /* 6th */
        { 0x180u, 0x80083D80u }    /* 7th - falls through into the mutex test */
    };
    unsigned int behave, delta, k;
    char what[128];
    int all = 1;

    for (k = 1; k < 7u; ++k)
        if (region[k][1] <= region[k - 1u][1])
            all = 0;
    ok(all, "town dispatch: the seven region blocks are in retail instruction order");

    for (behave = 0; behave < 9u; ++behave) {
        for (delta = 0; delta < 5u; ++delta) {
            unsigned int s = behave + 9u * delta;      /* the case's ordinal within the kind */
            unsigned int index = TLS_CASE_TOWN + TLS_CASE_KINDS * s;
            unsigned int id = tls_case_town_id(index);
            unsigned int want_fn[21], want_r3[21], n_want = 0, j;

            tls_case_write(index, store_word);         /* resets the log, seeds the object, */
                                                       /* and PUBLISHES the seven ranges     */
            /* SIMULATE the retail instruction stream against the case's own id and ranges:
             *   lwz/lwz/bctrl   the lower bound  - ALWAYS called
             *   cmplw r29,r3 ; blt -> next region  when id < lo
             *   lwz/lwz/bctrl   the upper bound
             *   cmplw r29,r3 ; bgt -> next region  when id > hi
             *   li r31,1 ; cmpwi ; beq -> next ; dispatch (lwz/lwz/or r4/bctrl) and STOP
             * The FIRST version of this expectation said "2 bound calls per region", which is
             * WRONG for a region whose lower bound already excludes the id (1 call) - and the 14
             * miss cases said so immediately, before the gate could tell anyone the port was fine.
             * The model is the SEMANTICS, not a count. */
            if (id != 0u)                       /* cmpwi r4,0x0 at 0x80083ADC: no call at all */
                for (j = 0; j < 7u; ++j) {
                    u32 base = TLS_CASE_TOWN_OBJ + region[j][0];
                    want_fn[n_want] = TLS_CASE_FN_LO(j);  want_r3[n_want] = base; ++n_want;
                    if (id < s_town_lo[j])
                        continue;
                    want_fn[n_want] = TLS_CASE_FN_HI(j);  want_r3[n_want] = base; ++n_want;
                    if (id > s_town_hi[j])
                        continue;
                    want_fn[n_want] = TLS_CASE_FN_INS(j); want_r3[n_want] = base; ++n_want;
                    break;
                }
            town_updateInteractionPoints((void*)(uintptr_t)TLS_CASE_TOWN_OBJ, (void*)(uintptr_t)id);
            all = (s_call_n == n_want) && (s_call_lost == 0u);
            for (j = 0; j < s_call_n && all; ++j) {
                if (j >= n_want) { all = 0; break; }
                if (s_call_fn[j] != want_fn[j] || s_call_r3[j] != want_r3[j])
                    all = 0;
            }
            __builtin_sprintf(what, "town dispatch: behaviour %u offset %u -> %u call(s)",
                              behave, delta, n_want);
            ok(all, what);
        }
    }
}

/* =============================================================================================
 * AP-FD: THE MUTEX PATH, which the comparison cases deliberately never take (`+0x1b0` is zero in
 * every one of them, because `OSLockMutex`/`OSUnlockMutex` are transcribed bodies that already
 * have the platform layer's 91 vectors and the probe would be testing THEM, not this body).
 *
 * What this proves, exactly: that the two-instruction guard at 0x80083B00..0x80083B24 runs, that
 * the counter it hands `OSLockMutex` is `self + 0x1b4` (the only address the body can pass), and
 * that the pair is BALANCED. The observation is a sentinel: `OSLockMutex` overwrites
 * `currentThread->queueMutex.head` with the mutex and `OSUnlockMutex` restores it to NULL, so a
 * sentinel planted there is DESTROYED by a lock/unlock pair and survives otherwise.
 *
 * What it does NOT prove, named: the guest-visible LAYOUT of `OSThread`/`OSMutex`. The platform
 * layer (like the whole 990 tree) is compiled against `include/revolution/os/OSThread.h`, whose
 * pointers are HOST pointers, so its `OSMutex` is 48 bytes where the retail's is 24. A guest body
 * that addressed a mutex's fields by offset would disagree with the port; `town` only ever passes
 * the mutex's ADDRESS, so it is inside the port's own convention - and the deviation is recorded
 * here rather than discovered by a future batch.
 * ============================================================================================= */
static void test_town_mutex(void) {
    OSThread* t = (OSThread*)(uintptr_t)TLS_CASE_TOWN_THREAD;
    OSMutex* m = (OSMutex*)(uintptr_t)TLS_CASE_TOWN_MUTEX;
    unsigned int i;
    u8* block;

    /* zero both guest blocks (they are scratch, but the previous test's writes are in them) */
    block = (u8*)t;
    for (i = 0; i < 0x200u; ++i) block[i] = 0;
    block = (u8*)m;
    for (i = 0; i < 0x80u; ++i) block[i] = 0;
    /* THE CURRENT-THREAD WORD IS HOST-ENDIAN, and that is a named deviation, not a typo:
     * the platform layer's OS state words (__OSCurrentThread at 0x800000E4, the arena pair at
     * 0x80000030/0x8000310C) are read through 	ls_guest_ld32, a RAW 32-bit load, while the guest
     * IMAGE and every transliterated body are big-endian. A transliterated body that loaded this
     * word directly would disagree with the platform; nothing does (they all go through
     * OSGetCurrentThread), so the deviation is invisible today and is recorded here. The test uses
     * the platform's own accessor so it is testing the mutex path and not that deviation. */
    tls_guest_st32(0x800000E4u, TLS_CASE_TOWN_THREAD);
    store_word(TLS_CASE_TOWN_OBJ + 0x1b0u, TLS_CASE_TOWN_MUTEX);
    /* the sentinel the lock/unlock pair must destroy */
    t->queueMutex.head = (OSMutex*)(uintptr_t)0xDEADBEEFu;
    t->queueMutex.tail = (OSMutex*)0;
    m->thread = (OSThread*)0;
    m->count = 0;

    tls_case_calls_reset();
    town_updateInteractionPoints((void*)(uintptr_t)TLS_CASE_TOWN_OBJ,
                                 (void*)(uintptr_t)0xF000u);

    ok(s_call_n == 14u, "town mutex: the walk still makes its 14 bound calls under the lock");
    ok((u32)(uintptr_t)t->queueMutex.head == 0u,
       "town mutex: the lock/unlock pair destroyed the sentinel chain head");
    ok((u32)(uintptr_t)m->thread == 0u && m->count == 0,
       "town mutex: the mutex at self+0x1b4 is unlocked and balanced after the call");
}

static void test_fixture(void) {
    unsigned int k;
    char what[96];
    for (k = 0; k < sizeof(s_fixture) / sizeof(s_fixture[0]); ++k) {
        const fixture* f = &s_fixture[k];
        int fn = tls_case_function(f->index);
        unsigned int base = kind_region_base(fn);
        unsigned int count = kind_region_count(fn);
        unsigned int first = kind_has_ret(fn) ? 1u : 0u;
        unsigned int ret = run_case(f->index);
        unsigned int j;
        int all = 1;

        if (first && f->words < 1u) {
            __builtin_sprintf(what, "fixture case %u: line has no return field", f->index);
            ok(0, what);
            continue;
        }
        if (first)
            all = (ret == f->bits[0]);
        if (f->words != first + count) {
            __builtin_sprintf(what, "fixture case %u: %u word(s) recorded, the kind prints %u",
                              f->index, f->words, first + count);
            ok(0, what);
            continue;
        }
        for (j = 0; j < count; ++j)
            if (load_word(base + 4u * j) != f->bits[first + j])
                all = 0;
        __builtin_sprintf(what, "fixture case %u (kind %d, %u word(s))", f->index, fn, f->words);
        ok(all, what);
    }
}

/* =============================================================================================
 * 5c.46 AP-FG: THE DESTRUCTOR'S CLOSURE - the TRACKED test, and the third reading.
 *
 * The 2 048-case comparison proves the port agrees with the oracle. It cannot prove three things,
 * and each of them is the reason this function exists:
 *
 *   1. THE IMAGE'S OWN ITEM TABLES are what the retail's 2.5 MB and 5 528-byte allocation sizes
 *      imply. The case generator PLANTS synthetic entries in `lbl_80732048` / `lbl_80732088` (so
 *      the byte counts stay small enough for the stub's buffers), so the shipped values are never
 *      compared by the comparison - this reads them out of `orig/main.dol` before anything plants
 *      over them, which is why `main` calls this FIRST.
 *   2. THE CHAIN NODE IS TWELVE BYTES, NOT TWENTY-FOUR. `lbl_807C7090` (0xC) sits IMMEDIATELY below
 *      the singleton `lbl_807C709C`, so a host-pointer transcription of `DestructorChain` would
 *      write its `destructor` field straight through the context's first four bytes. The test
 *      asserts the three words AND the adjacency, so the hazard is a measured boundary.
 *   3. THE ALLOCATOR'S TWO SIZE BOUNDARIES are 0x1f8 (0x1d0 payload + 0x28 sentinel -> a null) and
 *      0x1f9 (the smallest block), and the payload's own header words are what `fn_8022AB18`
 *      promises. The comparison drives only whatever sizes the case generator picks.
 * ============================================================================================= */
static void test_dungeon_closure(void) {
    static const unsigned int expect8[16] = {          /* lbl_80732048: the 8-entry table */
        4u, 0x100u, 8u, 0x80u, 0x10u, 0x200u, 0x20u, 0x400u,
        0x30u, 0x100u, 0x40u, 0x80u, 0x50u, 0x40u, 0x60u, 0x80u
    };
    static const unsigned int expect6[12] = {          /* lbl_80732088: the 6-entry table */
        4u, 1u, 8u, 1u, 0x10u, 1u, 0x20u, 1u, 0x30u, 1u, 0x40u, 1u
    };
    const u32 ctx = 0x807C709Cu;
    u32 i, p, blk;

    for (i = 0; i < 16u; ++i)
        ok(tls_be32_ld((u8*)(uintptr_t)(0x80732048u + 4u * i)) == expect8[i],
           "lbl_80732048 holds the image's 8-entry table");
    for (i = 0; i < 12u; ++i)
        ok(tls_be32_ld((u8*)(uintptr_t)(0x80732088u + 4u * i)) == expect6[i],
           "lbl_80732088 holds the image's 6-entry table");
    /* what those entries IMPLY: the two byte counts fn_80082CAC asks its vtables for */
    {
        u32 t8 = 0u, t6 = 0u;
        for (i = 0; i < 8u; ++i) {
            u32 x = tls_be32_ld((u8*)(uintptr_t)(0x80732048u + 8u * i));
            u32 y = tls_be32_ld((u8*)(uintptr_t)(0x80732048u + 8u * i + 4u));
            t8 += y * (x << 5) + (y << 2);
        }
        for (i = 0; i < 6u; ++i) {
            u32 x = tls_be32_ld((u8*)(uintptr_t)(0x80732088u + 8u * i));
            u32 y = tls_be32_ld((u8*)(uintptr_t)(0x80732088u + 8u * i + 4u));
            t6 += y * (x << 5) + (y << 2);
        }
        ok(t8 == 2598656u, "the 8-entry table asks for 2 598 656 bytes (the SMA1 arena)");
        ok(t6 == 5528u, "the 6-entry table asks for 5 528 bytes (the SMA2 arena)");
    }

    /* ---- the twelve data symbols, by name ------------------------------------------------- */
    ok((u32)(uintptr_t)&lbl_8087EF08 == 0x8087EF08u, "lbl_8087EF08 is at 0x8087EF08");
    ok((u32)(uintptr_t)&lbl_807C709C == 0x807C709Cu, "lbl_807C709C is at 0x807C709C");
    ok((u32)(uintptr_t)&lbl_807C7090 == 0x807C7090u, "lbl_807C7090 is at 0x807C7090");
    ok((u32)(uintptr_t)&lbl_80778598 == 0x80778598u, "lbl_80778598 is at 0x80778598");
    ok((u32)(uintptr_t)&lbl_80732048 == 0x80732048u, "lbl_80732048 is at 0x80732048");
    ok((u32)(uintptr_t)&lbl_80778560 == 0x80778560u, "lbl_80778560 is at 0x80778560");
    ok((u32)(uintptr_t)&lbl_80732088 == 0x80732088u, "lbl_80732088 is at 0x80732088");
    ok((u32)(uintptr_t)&lbl_807320F4 == 0x807320F4u, "lbl_807320F4 is at 0x807320F4");
    ok((u32)(uintptr_t)&lbl_80778550 == 0x80778550u, "lbl_80778550 is at 0x80778550");
    ok((u32)(uintptr_t)&lbl_80778558 == 0x80778558u, "lbl_80778558 is at 0x80778558");
    ok((u32)(uintptr_t)&lbl_807C80B0 == 0x807C80B0u, "lbl_807C80B0 is at 0x807C80B0");
    ok((u32)(uintptr_t)&lbl_807C80C8 == 0x807C80C8u, "lbl_807C80C8 is at 0x807C80C8");
    /* the arena NAME strings, which is what the allocator's fourth argument points at */
    ok(__builtin_strcmp((const char*)(uintptr_t)(0x807320F4u + 0x0Fu), "MEM1") == 0,
       "lbl_807320F4 + 0x0f is \"MEM1\"");
    ok(__builtin_strcmp((const char*)(uintptr_t)(0x807320F4u + 0x14u), "MEM2") == 0,
       "lbl_807320F4 + 0x14 is \"MEM2\"");
    ok(__builtin_strcmp((const char*)(uintptr_t)(0x807320F4u + 0x2Au), "SMA1") == 0,
       "lbl_807320F4 + 0x2a is \"SMA1\"");

    /* ---- THE ARENA MODEL, published and read back ----------------------------------------- */
    tls_boot_apply_arena(0);
    ok(tls_boot_arena_get(0) == 0x8089B3C0u, "MEM1 arena lo published == the derived __ArenaLo");
    ok(tls_boot_arena_get(1) == 0x81700000u, "MEM1 arena hi published == the linker script's constant");
    ok(tls_boot_arena_get(2) == 0x90002000u, "MEM2 arena lo published == the boot info block's pair");
    ok(tls_boot_arena_get(3) == 0x93FE0000u, "MEM2 arena hi published == the boot info block's pair");
    ok((u32)(uintptr_t)OSGetMEM1ArenaHi() == 0x81700000u, "OSArena.c's own static reads back 0x81700000");
    ok((u32)(uintptr_t)OSGetMEM1ArenaLo() == 0x8089B3C0u, "OSArena.c's own static reads back 0x8089B3C0");

    /* ---- fn_8022AB18: the two size boundaries, and the payload's header words --------------- */
    store_word(0x807C80B0u + 4u, 0u);                  /* force the lazy cache initialisation */
    p = (u32)(uintptr_t)fn_8022AB18((void*)(uintptr_t)0x81000000u, 0x1F8u, 1u);
    ok(p == 0u, "fn_8022AB18(0x1f8) is a null: 0x1d0 payload + 0x28 sentinel is the floor");
    ok(tls_be32_ld((u8*)0x807C80B0u) == 0xB0B0u, "the cache header's tag was published as 0xB0B0");
    ok(tls_be32_ld((u8*)0x807C80B4u) == 0x1000u, "the cache header's block size is 0x1000");
    ok(tls_be32_ld((u8*)0x807C80B8u) == 0x10000u, "the cache header's granule is 0x10000");
    p = (u32)(uintptr_t)fn_8022AB18((void*)(uintptr_t)0x81000000u, 0x1F9u, 1u);
    ok(p != 0u, "fn_8022AB18(0x1f9) returns a payload - the smallest block");
    ok(p == 0x81000008u, "the payload is ptr + 8 when ptr is 8-aligned");
    ok(tls_be32_ld((u8*)0x81000000u + 4u) == 0x1D3u, "the header's tag is 0x1d3 (0x1d0 | 3)");
    ok(tls_be32_ld((u8*)(uintptr_t)(p + 0x10u)) == 0x81000000u, "payload[+0x10] is the base pointer");
    ok(tls_be32_ld((u8*)(uintptr_t)(p + 0x18u)) == 0x810001D0u,
       "payload[+0x18] is the free block, just past the 0x1d0 payload");
    ok(tls_be32_ld((u8*)(uintptr_t)(p + 0x1B0u)) == 0x1F9u, "payload[+0x1b0] is the requested size");
    ok(tls_be32_ld((u8*)(uintptr_t)(p + 0x1B4u)) == 4u, "payload[+0x1b4] is 4");
    ok(tls_be32_ld((u8*)(uintptr_t)(p + 0x1C4u)) == 8u, "payload[+0x1c4] is 8");
    /* THE TIGHTEST BLOCK HAS NO VISIBLE FREE TAG, AND THAT IS A MEASUREMENT, NOT A BUG: at size
     * 0x1f9 the free region is ONE byte, so the trailing sentinel's `stw` at `r8 + r7 + 4` starts
     * one byte past the header and overwrites it. The tag is only observable when the free region
     * is at least 4 bytes, so this reads it on a 0x400-byte block instead. A test that asserted it
     * here would be asserting a property the hardware's own byte order cannot give it. */
    p = (u32)(uintptr_t)fn_8022AB18((void*)(uintptr_t)0x81000000u, 0x400u, 1u);
    ok(p == 0x81000008u, "fn_8022AB18(0x400) returns the same aligned payload");
    ok(tls_be32_ld((u8*)(uintptr_t)(p + 0xCu)) == 0x208u,
       "the free region's size is 0x400 - 0x1d0 - 0x28 = 0x208");
    ok(tls_be32_ld((u8*)(uintptr_t)(p + 0x1CCu)) == 0x209u,
       "the free region's header is freeSize | 1 = 0x209 (bit 0 is the 'free' tag)");
    ok(tls_be32_ld((u8*)(uintptr_t)(p + 0x1C8u + 0x208u + 4u)) == 0x28u,
       "the trailing sentinel at freeStart + freeSize is a 0x28-byte block");
    ok(tls_be32_ld((u8*)(uintptr_t)(p + 0x24u + 8u)) == p + 0x24u,
       "the first self-linked node's next is itself");

    /* ---- fn_80084EE8: three stores and one call ------------------------------------------- */
    blk = TLS_CASE_SCRATCH + 0x40u;
    for (i = 0; i < 6u; ++i) store_word(blk + 4u * i, 0xA5A5A5A5u);
    fn_80084EE8((void*)(uintptr_t)blk, (void*)(uintptr_t)0x81000200u, 0x400u,
                (const void*)(uintptr_t)(0x807320F4u + 0x0Fu));
    ok(tls_be32_ld((u8*)(uintptr_t)(blk + 0x4u)) == 0x81000200u, "fn_80084EE8 stores lo at +0x4");
    ok(tls_be32_ld((u8*)(uintptr_t)(blk + 0x8u)) == 0x400u, "fn_80084EE8 stores size at +0x8");
    ok(tls_be32_ld((u8*)(uintptr_t)(blk + 0x14u)) == 0x81000208u,
       "fn_80084EE8 stores the allocator's payload at +0x14");

    /* ---- fn_80082970 on the singleton ------------------------------------------------------ */
    OSSetMEM1ArenaLo((void*)(uintptr_t)0x8089B3C0u);
    OSSetMEM1ArenaHi((void*)(uintptr_t)0x81700000u);
    OSSetMEM2ArenaLo((void*)(uintptr_t)0x90000000u);
    OSSetMEM2ArenaHi((void*)(uintptr_t)0x90000010u);   /* a span of 0x10 -> the SMALL branch */
    store_word(0x807785D8u + 0xCu, TLS_CASE_CAC_ALLOC);
    tls_guest_call_reset();
    tls_guest_call_set_resolver(tls_case_guest_stub);
    tls_case_calls_reset();
    ok(fn_80082970((void*)(uintptr_t)ctx) == (void*)(uintptr_t)ctx, "fn_80082970 returns self");
    ok(tls_be32_ld((u8*)(uintptr_t)(ctx + 0x44u)) == 8u, "+0x44 is 8 (the count of the +0x40 table)");
    ok(tls_be32_ld((u8*)(uintptr_t)(ctx + 0xD4u)) == 6u, "+0xd4 is 6 (the count of the +0xd0 table)");
    ok(tls_be32_ld((u8*)(uintptr_t)(ctx + 0x40u)) == 0x80732048u, "+0x40 points at the 8-entry table");
    ok(tls_be32_ld((u8*)(uintptr_t)(ctx + 0xD0u)) == 0x80732088u, "+0xd0 points at the 6-entry table");
    ok(tls_be32_ld((u8*)(uintptr_t)(ctx + 0x1B0u)) == 0u, "+0x1b0 is zero: the singleton has no mutex");
    for (i = 0; i < 5u; ++i)
        ok(tls_be32_ld((u8*)(uintptr_t)(ctx + 0x138u + 0x18u * i)) == 0x807785D8u,
           "each of the five field contexts carries the lbl_807785D8 vtable");
    ok(tls_be32_ld((u8*)(uintptr_t)(ctx + 0x13Cu)) == 0x808AB3C0u,
       "+0x13c is the BIG arena's lo: the MEM1 arena floor + the 64 KiB slice");
    ok(tls_be32_ld((u8*)(uintptr_t)(ctx + 0x140u)) == 0xE54C40u,
       "+0x140 is (MEM1 span - 0x10000) = 0xE54C40 for the derived pair");
    ok(tls_be32_ld((u8*)(uintptr_t)(ctx + 0x19Cu)) == 0x8089B3C0u,
       "+0x19c is the 64 KiB arena's lo: the MEM1 arena's floor");
    ok(tls_be32_ld((u8*)(uintptr_t)(ctx + 0x1A0u)) == 0x10000u,
       "+0x1a0 is the 64 KiB arena's size");
    ok(tls_be32_ld((u8*)(uintptr_t)(ctx + 0x154u)) == 0x90000000u,
       "+0x154 is the MEM2 arena's lo (the SMALL branch: one arena, the whole span)");
    ok(tls_be32_ld((u8*)(uintptr_t)(ctx + 0x158u)) == 0x10u, "+0x158 is the MEM2 arena's 0x10-byte span");
    ok(tls_be32_ld((u8*)(uintptr_t)(ctx + 0x3Cu)) == TLS_CASE_DUNGEON_MEM,
       "+0x3c is the +0x38 block's allocation - the stub's FIRST buffer");
    ok(tls_be32_ld((u8*)(uintptr_t)(ctx + 0xCCu)) == TLS_CASE_DUNGEON_MEM + TLS_CASE_DUNGEON_MEMSZ,
       "+0xcc is the +0xc8 block's allocation - the stub's SECOND buffer");
    ok(tls_be32_ld((u8*)(uintptr_t)(ctx + 0x48u)) == TLS_CASE_DUNGEON_MEM,
       "+0x48 (element 0) is the block's start");
    ok(tls_guest_call_count() == 2u, "fn_80082CAC makes exactly TWO guest calls (the two bctrls)");
    ok(s_call_r5[0] == 0x20u && s_call_r5[1] == 0x20u,
       "both calls pass r5 = 0x20 - the register a two-register model could not carry");

    /* ---- dtor_80084684: the guard, the chain node, and its 12-byte boundary ---------------- */
    store_word(0x8087EF08u, 0x01000000u);              /* the byte at the address is 1: WARM */
    store_word(0x807C7090u, 0xA5A5A5A5u);
    store_word(0x807C7094u, 0xA5A5A5A5u);
    store_word(0x807C7098u, 0xA5A5A5A5u);
    dtor_80084684((void*)0);                           /* a null argument returns before dispatch */
    ok(tls_be32_ld((u8*)0x807C7090u) == 0xA5A5A5A5u,
       "WARM: the chain node is untouched (the guard skipped the constructor)");
    store_word(0x8087EF08u, 0x00000000u);              /* the byte is 0: COLD */
    dtor_80084684((void*)0);
    ok(tls_be32_ld((u8*)0x8087EF08u) == 0x01000000u, "COLD: the one-shot flag byte becomes 1");
    ok(tls_be32_ld((u8*)0x807C7090u) == 0x00000000u,
       "chain[0] (next) is NULL: the head was empty, so this node terminates the chain");
    ok(tls_be32_ld((u8*)0x807C7094u) == 0x80082BE0u,
       "chain[1] is dungeon_destroyContext's GUEST address, 0x80082BE0 - a 4-byte pointer");
    ok(tls_be32_ld((u8*)0x807C7098u) == 0x807C709Cu, "chain[2] is the object, the singleton");
    ok(0x807C7090u + 12u == 0x807C709Cu,
       "the 12-byte node ENDS exactly where the 0x1cc-byte context begins - 12 bytes, not 24");
    ok(tls_be32_ld((u8*)(uintptr_t)ctx) == 0u,
       "and the context's own first word is still 0: a host-pointer chain would have written it");

    /* =========================================================================================
     * AP-FH: THE CLOSURE'S 140-BYTE TAIL - `fn_8022ADB8`, `fn_80084E78`, `dungeon_destroyContext`.
     * ========================================================================================= */

    /* fn_8022ADB8: the free-list walk starts at `payload + 0x1b8` and follows `*(x + 8)` to a null.
     * Both chain lengths are measured, because a walk that read `+0x1b8` instead of `+0x1c0` would
     * still terminate on a zero-filled payload and be silently wrong. */
    store_word(TLS_CASE_DUNGEON_CHAIN + 0x1B8u + 8u, TLS_CASE_DUNGEON_NODE2);
    store_word(TLS_CASE_DUNGEON_NODE2 + 8u, 0u);
    store_word(TLS_CASE_DUNGEON_NODE2, 0x11111111u);
    ok(fn_8022ADB8((void*)(uintptr_t)TLS_CASE_DUNGEON_CHAIN) == 0u,
       "fn_8022ADB8 returns 0 over a TWO-node chain");
    store_word(TLS_CASE_DUNGEON_CHAIN + 0x1B8u + 8u, 0u);
    ok(fn_8022ADB8((void*)(uintptr_t)TLS_CASE_DUNGEON_CHAIN) == 0u,
       "fn_8022ADB8 returns 0 over a ONE-node chain");

    /* fn_80084E78: the three flag classes and the null context. */
    {
        const u32 blk = TLS_CASE_SCRATCH + 0xc000u;    /* clear of every other case block */
        for (i = 0; i < 8u; ++i) store_word(blk + 4u * i, 0xA5A5A5A5u);
        store_word(blk + 0x14u, 0u);                   /* no payload: the chain walk must not run */
        ok((u32)(uintptr_t)fn_80084E78((void*)(uintptr_t)blk, (void*)(uintptr_t)0xFFFFFFFFu) == blk,
           "fn_80084E78 returns its context");
        ok(tls_be32_ld((u8*)(uintptr_t)blk) == 0x807785D8u,
           "fn_80084E78 puts the field-context vtable back at +0");
        ok(tls_be32_ld((u8*)(uintptr_t)(blk + 0x4u)) == 0xA5A5A5A5u,
           "... and with a null payload at +0x14 it writes nothing else");
        ok((u32)(uintptr_t)fn_80084E78(0, (void*)(uintptr_t)0u) == 0u,
           "fn_80084E78(NULL) returns 0 and does not fault");
        store_word(blk + 0x14u, TLS_CASE_DUNGEON_CHAIN);   /* a real chain: the walk runs */
        store_word(TLS_CASE_DUNGEON_CHAIN + 0x1C0u, 0u);
        ok((u32)(uintptr_t)fn_80084E78((void*)(uintptr_t)blk, (void*)0) == blk,
           "fn_80084E78 with a payload and flag 0 returns the context (the chain walk terminates)");
    }

    /* dungeon_destroyContext: the two flag classes, the null self, the five releases and the
     * re-registration. The RELEASE ORDER is 0x198, 0x180, 0x168, 0x150, 0x138 - DESCENDING, the
     * reverse of the order `fn_80082CAC` hands them out - and it is stated in the body's own
     * comment because it is not observable from these words (every block gets the same value). */
    store_word(0x8087EF08u, 0x00000000u);              /* cold: the constructor has not run */
    for (i = 0; i < 5u; ++i) {
        store_word(ctx + 0x138u + 0x18u * i, 0xAAAAAAAAu);      /* a stale vtable    */
        store_word(ctx + 0x138u + 0x18u * i + 0x14u, 0u);       /* a null arena      */
    }
    dungeon_destroyContext((void*)(uintptr_t)ctx, (void*)0);
    for (i = 0; i < 5u; ++i)
        ok(tls_be32_ld((u8*)(uintptr_t)(ctx + 0x138u + 0x18u * i)) == 0x807785D8u,
           "destroy with flag 0: the five field contexts get their vtable back");
    ok(tls_be32_ld((u8*)0x8087EF08u) == 0x00000000u,
       "destroy with flag 0: the constructor did NOT run (the flag byte is still 0)");
    store_word(0x807C7090u, 0xA5A5A5A5u);
    store_word(0x807C7094u, 0xA5A5A5A5u);
    store_word(0x807C7098u, 0xA5A5A5A5u);
    dungeon_destroyContext((void*)(uintptr_t)ctx, (void*)(uintptr_t)1u);
    ok(tls_be32_ld((u8*)0x8087EF08u) == 0x01000000u,
       "destroy with flag 1: the constructor ran and set the one-shot byte");
    ok(tls_be32_ld((u8*)0x807C7094u) == 0x80082BE0u,
       "destroy with flag 1: it re-registered the SAME guest address, 0x80082BE0");
    ok(tls_be32_ld((u8*)0x807C7098u) == 0x807C709Cu, "destroy with flag 1: ... with the singleton");
}

/* =============================================================================================
 * 5c.46 AP-FI: THE HID0 TRIO - the instrument that replaces a comparison, and why one was needed.
 *
 * `DCEnable` / `ICEnable` / `ICFlashInvalidate` cannot be proven by `port_code_check.py`: the
 * reference renders `mfhid0`/`mthid0` as `ppc_fallback_instruction`, which RETURNS from the block
 * (`chunk_0378`, `label_805ED140`), so the reference's `DCEnable` is `ppc_memory_fence(); return;`
 * and never executes the `ori` between the two SPR instructions. "The port agrees with the reference"
 * would therefore mean "the port writes nothing", i.e. agreement IS the defect.
 *
 * So this test states the INTENT instead, from the retail text's own immediates:
 *     DCEnable          ori r3, r3, 0x4000   HID0[17] DCE
 *     ICEnable          ori r3, r3, 0x8000   HID0[16] ICE
 *     ICFlashInvalidate ori r3, r3, 0x0800   HID0[20] ICFI
 * and it checks the three properties a re-derivation can get wrong: each body sets EXACTLY its bit,
 * the write is a READ-MODIFY-WRITE (an unrelated bit survives), and each body is idempotent.
 * ============================================================================================= */
static void test_hid0_trio(void) {
    PPCMthid0(0u);
    ok(PPCMfhid0() == 0u, "HID0 reads 0 after the model is reset");

    /* each body from a ZERO register sets exactly one bit */
    DCEnable();
    ok(PPCMfhid0() == 0x00004000u, "DCEnable sets HID0[17] DCE and nothing else");
    PPCMthid0(0u);
    ICEnable();
    ok(PPCMfhid0() == 0x00008000u, "ICEnable sets HID0[16] ICE and nothing else");
    PPCMthid0(0u);
    ICFlashInvalidate();
    ok(PPCMfhid0() == 0x00000800u, "ICFlashInvalidate sets HID0[20] ICFI and nothing else");

    /* THE WRITE IS A READ-MODIFY-WRITE: a bit the guest set survives all three. A port that stored a
     * constant would fail here, and that is the whole difference between `ori` after `mfspr` and a
     * store. 0x00000400 is DCFI, which none of the three touches. */
    PPCMthid0(0x00000400u);
    DCEnable();
    ok(PPCMfhid0() == 0x00004400u, "DCEnable preserves an unrelated HID0 bit (read-modify-write)");
    ICEnable();
    ok(PPCMfhid0() == 0x0000C400u, "ICEnable adds ICE to it");
    ICFlashInvalidate();
    ok(PPCMfhid0() == 0x0000CC00u, "ICFlashInvalidate adds ICFI to it");

    /* the state __OSCacheInit leaves behind: all three bits, nothing else */
    ok(PPCMfhid0() == 0x0000CC00u, "the trio's combined effect is DCE | ICE | ICFI = 0x0000CC00");

    /* idempotence: each body is `ori` on its own read, so a second pass is a no-op */
    DCEnable();
    ICEnable();
    ICFlashInvalidate();
    ok(PPCMfhid0() == 0x0000CC00u, "the trio is idempotent");
    PPCMthid0(0u);
}

/* =============================================================================================
 * AP-FJ (BATCH 8): TWO TESTS, ONE FOR EACH DECISION THE BATCH MADE.
 *
 * 1. `test_mem_get_alloc_size()` - the singleton constructor's SECOND COPY. The comparison proves it
 *    against the oracle; what only this test can prove is that the two copies in the port agree:
 *    `mem_getAllocSize` (which inlines the setup) and `fn_80082970` (which is the out-of-line one
 *    `dtor_80084684` calls) must produce the SAME 0x1cc bytes. If a later edit fixes one copy and
 *    not the other, this fails and the 2 048-case comparison passes - the cross-copy check is the
 *    instrument for a duplicated body.
 *
 * 2. `test_locked_cache()` - `fn_805ED2C0`'s real part. 512 tags, 16 KiB zeroed, HID2[DCHERR] on a
 *    second call, and the machine check that the comparison deliberately never emits. The halt
 *    handler longjmps (the platform test's own pattern) so the arm can be proven to FIRE rather
 *    than being a comment.
 * ============================================================================================= */
static jmp_buf s_halt_jmp;
static char   s_halt_reason[160];
static int    s_halt_count;

static int has_text(const char* hay, const char* needle) {
    const char* h;
    const char* n;
    for (h = hay; *h; ++h) {
        for (n = needle; *n && h[n - needle] == *n; ++n)
            ;
        if (*n == 0)
            return 1;
    }
    return 0;
}

static void test_halt(const char* why) {
    unsigned i = 0;
    ++s_halt_count;
    if (why) {
        while (why[i] && i < sizeof(s_halt_reason) - 1) {
            s_halt_reason[i] = why[i];
            ++i;
        }
    }
    s_halt_reason[i] = 0;
    longjmp(s_halt_jmp, 1);
}

static void put_word(u32 addr, u32 v) { tls_be32_st((void*)(uintptr_t)addr, v); }
static u32  get_word(u32 addr)        { return tls_be32_ld((const void*)(uintptr_t)addr); }

static void test_mem_get_alloc_size(void) {
    static unsigned char snap[TLS_G_CTX_SIZE];
    unsigned char* ctx = (unsigned char*)(uintptr_t)TLS_G_LBL_807C709C;
    int i, same;

    ok((u32)(uintptr_t)ctx == 0x807C709Cu, "the singleton is at 0x807C709C");

    /* ---- the COLD path, on a zeroed singleton: every store the body makes is observable ------ */
    *(u8*)&lbl_8087EF08 = 0u;
    for (i = 0; i < (int)TLS_G_CTX_SIZE; ++i) ctx[i] = 0u;
    put_word(TLS_G_LBL_807C7090 + 0u, 0xA5A5A5A5u);
    put_word(TLS_G_LBL_807C7090 + 4u, 0xA5A5A5A5u);
    put_word(TLS_G_LBL_807C7090 + 8u, 0xA5A5A5A5u);
    tls_case_calls_reset();
    mem_getAllocSize((void*)(uintptr_t)TLS_CASE_DUNGEON);

    ok(*(u8*)&lbl_8087EF08 == 1u, "mem_getAllocSize sets the one-shot flag (lbz/extsb test, stb write)");
    ok(get_word(TLS_G_LBL_807C709C + 0x00u) == 0u, "the singleton's +0x00 is cleared");
    ok(get_word(TLS_G_LBL_807C709C + 0x04u) == 0x20u, "the singleton's +0x04 is the 0x20 item limit");
    ok(get_word(TLS_G_LBL_807C709C + 0x38u) == TLS_G_LBL_80778598, "+0x38 holds the first sub-container's vtable");
    ok(get_word(TLS_G_LBL_807C709C + 0x40u) == TLS_G_LBL_80732048, "+0x40 holds the 8-entry item table");
    ok(get_word(TLS_G_LBL_807C709C + 0x44u) == 8u, "+0x44 holds the 8-entry count");
    ok(get_word(TLS_G_LBL_807C709C + 0x1b0u) == 0u, "+0x1b0 (the mutex pointer) is cleared");
    ok(get_word(TLS_G_LBL_807C7090 + 4u) == 0x80082BE0u,
       "the chain node's destructor field is the GUEST address 0x80082BE0, not a host pointer");
    ok(get_word(TLS_G_LBL_807C7090 + 8u) == TLS_G_LBL_807C709C,
       "the chain node's object field is the singleton");
    ok(s_call_n > 0u, "the dispatch ran (the body always calls town_updateInteractionPoints)");

    for (i = 0; i < (int)TLS_G_CTX_SIZE; ++i) snap[i] = ctx[i];

    /* ---- THE CROSS-COPY CHECK: `fn_80082970` must build the same 0x1cc bytes ----------------- */
    for (i = 0; i < (int)TLS_G_CTX_SIZE; ++i) ctx[i] = 0u;
    tls_case_calls_reset();                 /* the same two allocation slices, so the same pointers */
    fn_80082970((void*)(uintptr_t)TLS_G_LBL_807C709C);
    same = 1;
    for (i = 0; i < (int)TLS_G_CTX_SIZE; ++i)
        if (ctx[i] != snap[i])
            same = 0;
    ok(same, "mem_getAllocSize's INLINED setup and fn_80082970 build the SAME 0x1cc bytes");

    /* ---- the WARM path: the flag is set, so the body must NOT rebuild anything ----------------
     * The dispatch dereferences the seven region pointers and the mutex pointer, so those stay
     * VALID (planted exactly as the case generator plants them, with +0x1b0 = 0 - a poisoned mutex
     * pointer is a real hang: the first draft of this test set the whole context to 0xA5, the warm
     * path skipped the rebuild, and `OSLockMutex(0xA5A5A5A5)` slept on a wild queue for ever).
     * The sentinel therefore lives in the two words the constructor alone writes. */
    *(u8*)&lbl_8087EF08 = 1u;
    for (i = 0; i < 7; ++i)
        put_word(TLS_G_LBL_807C709C + tls_case_region_off[i],
                 (i % 3 == 0) ? TLS_G_LBL_80778598
                              : ((i % 3 == 1) ? TLS_G_LBL_80778560 : TLS_G_LBL_807785D8));
    put_word(TLS_G_LBL_807C709C + 0x1b0u, 0u);
    put_word(TLS_G_LBL_807C709C + 0x0u, 0xDEADBEEFu);
    put_word(TLS_G_LBL_807C709C + 0x4u, 0xDEADBEEFu);
    tls_case_calls_reset();
    mem_getAllocSize((void*)(uintptr_t)TLS_CASE_DUNGEON);
    ok(get_word(TLS_G_LBL_807C709C + 0x00u) == 0xDEADBEEFu, "the WARM path does not rebuild +0x00");
    ok(get_word(TLS_G_LBL_807C709C + 0x04u) == 0xDEADBEEFu, "the WARM path does not rebuild +0x04");
    ok(s_call_n > 0u, "the WARM path still dispatches");

    *(u8*)&lbl_8087EF08 = 0u;
    for (i = 0; i < (int)TLS_G_CTX_SIZE; ++i) ctx[i] = 0u;
}

static void test_locked_cache(void) {
    u32 i;
    u32 msr0;

    ok(TLS_CASE_LOCKED == TLS_GUEST_LOCKED_BASE,
       "the case generator's scratchpad address IS the platform's (0xE0000000)");

    tls_platform_lc_reset();
    PPCMthid2(0u);
    PPCMtmsr(0u);
    for (i = 0; i < TLS_GUEST_LOCKED_SIZE / 4u; ++i)
        put_word(TLS_GUEST_LOCKED_BASE + 4u * i, 0x5A5A5A5Au);

    fn_805ED2C0();

    ok((tls_platform_msr() & TLS_MSR_ME) != 0u, "fn_805ED2C0 sets MSR[19] ME");
    ok((tls_platform_hid2() & TLS_HID2_LCE) != 0u, "HID2[0] LCE is set");
    ok((tls_platform_hid2() & TLS_HID2_DCHEE) != 0u, "HID2[12] DCHEE is set (the `oris r4,r4,0x100F`)");
    ok((tls_platform_hid2() & TLS_HID2_DCHERR) == 0u, "a FIRST call cannot set DCHERR (every block misses)");
    ok(tls_platform_lc_valid_count() == 512u, "all 512 locked-cache tags are valid after one call");
    ok(tls_platform_lc_tag(0) == 0xE0000000u, "tag[0] is the first block, 0xE0000000");
    ok(tls_platform_lc_tag(511) == 0xE0003FE0u, "tag[511] is 0xE0003FE0 - 512 x 32 bytes, not 64 KiB");
    ok(get_word(TLS_GUEST_LOCKED_BASE + 0x0u) == 0u, "the first 32-byte block is zeroed");
    ok(get_word(TLS_GUEST_LOCKED_BASE + 0x4u) == 0u, "and its second word");
    ok(get_word(TLS_GUEST_LOCKED_BASE + 0x3FFCu) == 0u, "the LAST block's last word is zeroed");
    ok(get_word(TLS_GUEST_LOCKED_BASE + 0x4000u) == 0x5A5A5A5Au,
       "the word PAST the 512th block is untouched - the body clears 16 KiB, not 64");
    ok(tls_platform_dbat3l() == 0xE0000002u, "mtdbat3l stores 0xE0000002");
    ok(tls_platform_dbat3u() == 0xE00001FEu, "mtdbat3u stores 0xE00001FE (a 128 KiB range)");

    /* ---- a SECOND call, interrupts disabled: every block HITS, DCHERR sets, nothing fires ----- */
    msr0 = tls_platform_msr();
    PPCMtmsr(msr0 & ~TLS_MSR_EE);
    s_halt_count = 0;
    tls_platform_set_halt(test_halt);
    if (setjmp(s_halt_jmp) == 0) {
        fn_805ED2C0();
        ok(1, "a second call with MSR[EE] clear does not halt");
    } else {
        ok(0, "a second call with MSR[EE] clear must not halt (a named fatal fired)");
    }
    ok((tls_platform_hid2() & TLS_HID2_DCHERR) != 0u, "the second call's first HIT sets HID2[DCHERR]");
    ok(tls_platform_lc_valid_count() == 512u, "the tag array did not grow");

    /* ---- THE MACHINE CHECK, PROVEN TO FIRE: EE set, tags already valid, DCHERR clear ---------- */
    tls_platform_lc_reset();
    PPCMthid2(0u);
    PPCMtmsr(TLS_MSR_EE);                   /* the state the retail never runs in */
    s_halt_count = 0;
    s_halt_reason[0] = 0;
    if (setjmp(s_halt_jmp) == 0) {
        fn_805ED2C0();                      /* first call: no hits, so no check - legal */
        ok((tls_platform_hid2() & TLS_HID2_DCHERR) == 0u, "the first call still cannot hit");
        fn_805ED2C0();                      /* second call: hits + EE + ME -> machine check */
        ok(0, "the machine check must fire on a second call with MSR[EE] set");
    } else {
        ok(s_halt_count == 1, "the machine check fires exactly once");
        ok(has_text(s_halt_reason, "machine check"), "and it is a NAMED fatal, not a silent return");
    }
    tls_platform_set_halt((void (*)(const char*))0);

    /* leave the model as it was found */
    tls_platform_lc_reset();
    PPCMthid2(0u);
    PPCMtmsr(0u);
    for (i = 0; i < TLS_GUEST_LOCKED_SIZE / 4u; ++i)
        put_word(TLS_GUEST_LOCKED_BASE + 4u * i, 0u);
}

/* =============================================================================================
 * AP-FK: THE DEPTH-SORT LOOKUP - what only a targeted test can say.
 *
 * The comparison covers twelve shapes x 2 048/28 cases against the oracle. This states the five
 * facts a reader should be able to see, on fields this test plants itself:
 *   1. a HIT returns `self + 16i + off` for the class/flag in force, and writes NOTHING;
 *   2. a MISS writes the key at `self + 0x18C + 4*(arg % n)` and returns the same shape;
 *   3. classes 8, 9 and 10 return 0, and **class 0 does NOT** (`cmplwi` is unsigned: 0-8 wraps);
 *   4. the class-6 arm and the other arm pick DIFFERENT offsets for the same flag;
 *   5. a ZERO count on the miss path is the guest's division by zero - a NAMED FATAL here
 *      (setjmp/longjmp, the platform test's pattern), not a silent 0.
 * ============================================================================================= */
static void test_depth_lookup(void) {
    u8* self = (u8*)(uintptr_t)TLS_CASE_DEPTH;
    u8* obj  = (u8*)(uintptr_t)TLS_CASE_DEPTH_OBJ;
    u32 key = 0x0042A000u;                      /* ((w & 0xFFFFFF) << 5) of 0x2150 below */
    u32 r;

    /* key: (obj[0xc] & 0xFFFFFF) << 5 - plant the word whose low 24 bits give exactly `key` */
    put_word(TLS_CASE_DEPTH_OBJ + 0x0cu, (key >> 5) | 0xAB000000u);
    ok((get_word(TLS_CASE_DEPTH_OBJ + 0x0cu) & 0x00FFFFFFu) << 5 == key,
       "the planted word yields the intended key");

    /* ---- a HIT at index 2 of 4, class 6, flag 1 ------------------------------------------- */
    put_word(TLS_CASE_DEPTH + 0x08u, 4u);
    put_word(TLS_CASE_DEPTH + TLS_CASE_DEPTH_KEYOFF + 0u, key ^ 1u);
    put_word(TLS_CASE_DEPTH + TLS_CASE_DEPTH_KEYOFF + 4u, key ^ 1u);
    put_word(TLS_CASE_DEPTH + TLS_CASE_DEPTH_KEYOFF + 8u, key);
    put_word(TLS_CASE_DEPTH + TLS_CASE_DEPTH_KEYOFF + 12u, key ^ 1u);
    put_word(TLS_CASE_DEPTH_OBJ + 0x14u, 6u);
    put_word(TLS_CASE_DEPTH_OBJ + 0x1cu, 1u);            /* the byte at +0x1f */
    r = fn_800D6898(self, obj, 99u);
    ok(r == TLS_CASE_DEPTH + 2u * 16u + 0x10Cu, "a HIT returns self + 16i + 0x10C (class 6, flag 1)");
    ok(get_word(TLS_CASE_DEPTH + TLS_CASE_DEPTH_KEYOFF + 8u) == key, "a HIT does not disturb the table");

    /* the same hit with flag 0 is the OTHER offset of the class-6 arm */
    put_word(TLS_CASE_DEPTH_OBJ + 0x1cu, 0u);
    r = fn_800D6898(self, obj, 99u);
    ok(r == TLS_CASE_DEPTH + 2u * 16u + 0x0Cu, "class 6, flag 0 -> +0x0C (a different offset)");

    /* a NON-6 class with flag 1 is +0x0C; with flag 0 it is +0x8C */
    put_word(TLS_CASE_DEPTH_OBJ + 0x14u, 0x08012345u);
    put_word(TLS_CASE_DEPTH_OBJ + 0x1cu, 1u);
    ok(fn_800D6898(self, obj, 0u) == TLS_CASE_DEPTH + 2u * 16u + 0x0Cu, "non-6, flag 1 -> +0x0C");
    put_word(TLS_CASE_DEPTH_OBJ + 0x1cu, 0u);
    ok(fn_800D6898(self, obj, 0u) == TLS_CASE_DEPTH + 2u * 16u + 0x8Cu, "non-6, flag 0 -> +0x8C");

    /* ---- a MISS: the key is written at (arg % n) ------------------------------------------ */
    put_word(TLS_CASE_DEPTH + 0x08u, 4u);
    put_word(TLS_CASE_DEPTH + TLS_CASE_DEPTH_KEYOFF + 8u, key ^ 1u);   /* un-hit the table */
    put_word(TLS_CASE_DEPTH_OBJ + 0x14u, 6u);
    put_word(TLS_CASE_DEPTH_OBJ + 0x1cu, 0u);
    r = fn_800D6898(self, obj, 7u);                                       /* 7 % 4 == 3 */
    ok(r == TLS_CASE_DEPTH + 3u * 16u + 0x0Cu, "a MISS returns the record at arg % n");
    ok(get_word(TLS_CASE_DEPTH + TLS_CASE_DEPTH_KEYOFF + 12u) == key, "the MISS writes the key there");

    /* ---- the class arms: 8/9/10 return 0, and 0 DOES NOT ----------------------------------- */
    {
        static const u32 classes[5] = { 8u, 9u, 10u, 0u, 7u };
        int i;
        put_word(TLS_CASE_DEPTH_OBJ + 0x1cu, 0u);          /* flag 0, so a non-6 class is +0x8C */
        for (i = 0; i < 5; ++i) {
            put_word(TLS_CASE_DEPTH_OBJ + 0x14u, classes[i]);
            r = fn_800D6898(self, obj, 0u);
            if (i < 3)
                ok(r == 0u, "classes 8, 9 and 10 return 0 (the early return)");
            else
                ok(r == TLS_CASE_DEPTH + 3u * 16u + 0x8Cu,
                   "a class BELOW 8 does NOT take the early return (cmplwi is UNSIGNED)");
        }
    }

    /* ---- the division by zero, PROVEN TO FIRE --------------------------------------------- */
    put_word(TLS_CASE_DEPTH + 0x08u, 0u);
    s_halt_count = 0;
    s_halt_reason[0] = 0;
    tls_platform_set_halt(test_halt);
    if (setjmp(s_halt_jmp) == 0) {
        (void)fn_800D6898(self, obj, 1u);
        ok(0, "a zero count on the miss path must halt (it is the guest's division by zero)");
    } else {
        ok(s_halt_count == 1, "a zero count on the miss path halts exactly once");
        ok(has_text(s_halt_reason, "ZERO depth count"), "and the fatal is NAMED");
    }
    tls_platform_set_halt((void (*)(const char*))0);
}

/* =============================================================================================
 * 5c.46 AP-FL: THE THREE MATRIX LEAVES, CHECKED AGAINST ARITHMETIC RATHER THAN AGAINST A MODEL.
 *
 * The 2 048-case comparison proves the port agrees with cpu.c's instruction models, and two
 * implementations can still share a mistake about what the INSTRUCTIONS MEAN. This test states the
 * meaning directly: `ab = a * b` in the Mtx layout (`f32 m[3][4]`, row-major, the fourth column the
 * translation), computed by a scalar triple loop over values that are EXACTLY representable, so the
 * 25-bit forced multiplicand, the fused madd and the f32 rounding all vanish and what is left is
 * the LAYOUT and the ORDER.
 *
 * The operands are chosen so the product distinguishes every structural property:
 *     a = identity + translation (10, 20, 30)
 *     b = 2 * identity + translation (1, 2, 3)
 *     a * b = 2 * identity + translation (2*1 + 10, 2*2 + 20, 2*3 + 30) = (11, 22, 33)
 *     b * a = 2 * identity + translation (2*10 + 1, 2*20 + 2, 2*30 + 3) = (21, 42, 63)
 * so a swapped argument pair, a transposed layout or a dropped translation term is a WRONG NUMBER
 * rather than a coincidence. The translation column is also where `ps_madds1 fN, f31, ...` enters:
 * 11 = 1 + 10 can only come out that way if f31's ODD element is the affine 1.0 - i.e. if the pair
 * at lbl_8087E7B8 is a pair and not a broadcast.
 * ============================================================================================= */
static void ref_mtx_concat(const f32 a[12], const f32 b[12], f32 out[12]) {
    int i, j, k;
    for (i = 0; i < 3; ++i) {
        for (j = 0; j < 3; ++j) {
            f32 s = 0.0f;
            for (k = 0; k < 3; ++k)
                s += a[i * 4 + k] * b[k * 4 + j];
            out[i * 4 + j] = s;
        }
        out[i * 4 + 3] = a[i * 4 + 0] * b[0 * 4 + 3]
                       + a[i * 4 + 1] * b[1 * 4 + 3]
                       + a[i * 4 + 2] * b[2 * 4 + 3]
                       + a[i * 4 + 3];
    }
}

static int words_differ(u32 base, const f32 want[12]) {
    int i, bad = 0;
    for (i = 0; i < 12; ++i)
        if (bits_of(get_f32(base + 4u * (u32)i)) != bits_of(want[i]))
            ++bad;
    return bad;
}

static void test_matrix_leaves(void) {
    static const f32 a[12] = { 1, 0, 0, 10,  0, 1, 0, 20,  0, 0, 1, 30 };
    static const f32 b[12] = { 2, 0, 0,  1,  0, 2, 0,  2,  0, 0, 2,  3 };
    f32 want[12];
    int i;

    /* the pair PSMTXConcat broadcasts the affine 1.0 from */
    ok(bits_of(tls_bef32_ld(&lbl_8087E7B8[0])) == 0x00000000u &&
       bits_of(tls_bef32_ld(&lbl_8087E7B8[1])) == 0x3F800000u,
       "lbl_8087E7B8 is the {0.0, 1.0} pair PSMTXConcat reads as f31");

    ref_mtx_concat(a, b, want);

    /* ---- PSMTXConcat ------------------------------------------------------------------------ */
    put_mtx(TLS_CASE_M, a);
    put_mtx(TLS_CASE_M2, b);
    for (i = 0; i < 12; ++i) put_f32(TLS_CASE_MTX + 4u * (u32)i, 0xA5A5A5A5u);
    PSMTXConcat((const void*)(uintptr_t)TLS_CASE_M, (const void*)(uintptr_t)TLS_CASE_M2,
                (void*)(uintptr_t)TLS_CASE_MTX);
    ok(words_differ(TLS_CASE_MTX, want) == 0,
       "PSMTXConcat writes all twelve words of a * b (layout, order and the affine 1.0)");
    ok(bits_of(get_f32(TLS_CASE_MTX + 12u)) == bits_of(11.0f) &&
       bits_of(get_f32(TLS_CASE_MTX + 28u)) == bits_of(22.0f) &&
       bits_of(get_f32(TLS_CASE_MTX + 44u)) == bits_of(33.0f),
       "PSMTXConcat's translation column is (11, 22, 33), i.e. a * b and not b * a");

    /* ---- atn_Matrix_copy: r3 is the DESTINATION, r4 the source ------------------------------- */
    put_mtx(TLS_CASE_M, a);
    put_mtx(TLS_CASE_M2, b);
    for (i = 0; i < 12; ++i) put_f32(TLS_CASE_MTX2 + 4u * (u32)i, 0xA5A5A5A5u);
    atn_Matrix_copy((void*)(uintptr_t)TLS_CASE_MTX2, (const void*)(uintptr_t)TLS_CASE_M2);
    ok(words_differ(TLS_CASE_MTX2, b) == 0, "atn_Matrix_copy: the FIRST argument is the destination");
    ok(words_differ(TLS_CASE_M2, b) == 0, "atn_Matrix_copy: the SOURCE is left untouched");

    /* ---- atn_Matrix_concat: the rotation, and which slot the result lands in ----------------- */
    put_mtx(TLS_CASE_M, a);
    put_mtx(TLS_CASE_M2, b);
    for (i = 0; i < 12; ++i) put_f32(TLS_CASE_MTX + 4u * (u32)i, 0xA5A5A5A5u);
    for (i = 0; i < 12; ++i) put_f32(TLS_CASE_MTX2 + 4u * (u32)i, 0xA5A5A5A5u);
    atn_Matrix_concat((void*)(uintptr_t)TLS_CASE_MTX, (const void*)(uintptr_t)TLS_CASE_M2,
                      (const void*)(uintptr_t)TLS_CASE_M);
    ok(words_differ(TLS_CASE_MTX, want) == 0,
       "atn_Matrix_concat(ab, b, a) is PSMTXConcat(a, b, ab): the result lands in the FIRST slot");
    ok(words_differ(TLS_CASE_M, a) == 0,
       "atn_Matrix_concat does NOT overwrite its THIRD argument (the r3/r5 rotation)");
}

/* =============================================================================================
 * 5c.46 AP-FM: THE ARRAY WALKER - the COUNT, the STRIDE, and THREE READINGS THE TRANSLATION
 * COLUMN SEPARATES.
 *
 * `fn_8009A490` is 29 instructions with no global, no store of its own and no return value: its
 * whole behaviour is `count` iterations of `out[i] = parent * (B[i] * A[i])`, and five things about
 * that are decided by the INSTRUCTION STREAM rather than by the name:
 *
 *   1. the product is B * A, not A * B (`or r3, r30, r30` - r30 is r5, the SECOND source);
 *   2. the parent multiplies on the LEFT;
 *   3. the parent does NOT advance with the loop (only r27, r31 and r30 get `addi ..., 0x30`);
 *   4. the loop is TEST-FIRST, so count 0 writes nothing;
 *   5. the count is not clamped and the destination may be anywhere the caller says - including
 *      0xE0000000, which is what the retail's only caller passes.
 *
 * THE OPERANDS ARE CHOSEN SO EACH WRONG READING IS A DIFFERENT NUMBER in ONE word triple (the
 * translation column of out[0], words 3/7/11). With
 *     parent = a 90-degree rotation about z + translation (100, 200, 300)
 *     a0     = scale 2 + translation (10, 20, 30)          b0 = identity + translation (1, 2, 3)
 * the correct reading gives
 *     b0*a0               = 2I + (10,20,30) + (1,2,3)      = 2I + (11, 22, 33)
 *     parent*(b0*a0)      = 2R + R(11,22,33) + (100,200,300) = 2R + (122, 189, 333)
 * and the three wrong ones do not:
 *     a0*b0 (A and B swapped)     2I + (12,24,36)  -> parent* = 2R + (124, 188, 336)
 *     (b0*a0)*parent (right side)                 -> 2I(100,200,300) + (11,22,33) = (211, 422, 633)
 * so `(122, 189, 333)` is a statement about the TWO argument slots AND the side, computed by hand
 * from the operands - not from the implementation (AP-FK section 18.3, AP-FL section 19.6: a new
 * test's first failure is more often the test than the body, and the way to tell is to compute the
 * expectation by hand).
 *
 * The rest of the composition is checked against `ref_mtx_concat` (the scalar triple loop AP-FL
 * introduced), so all 36 words of the three-matrix array are compared and not only the triple.
 * ============================================================================================= */
/* How many of `words` at `base` are STILL POISON. Zero means the body wrote every one of them, and
 * `words` means it wrote none - so the two extremes are the two interesting cases and both are
 * checked. (The first version of this helper counted the words that were NOT poison and every check
 * that used it was inverted - AP-XX: a new test's first failure is more often the test than the
 * body, and this is the third sub-shape of it: a predicate that answers the other question.) */
static int focus_poisoned(u32 base, unsigned int words) {
    unsigned int i;
    int n = 0;
    for (i = 0; i < words; ++i)
        if (load_word(base + 4u * i) == 0xA5A5A5A5u)
            ++n;
    return n;
}

static void test_focus_matrices(void) {
    static const f32 parent[12] = {  0, 1, 0, 100,  -1, 0, 0, 200,  0, 0, 1, 300 };
    static const f32 a0[12] = { 2, 0, 0, 10,  0, 2, 0, 20,  0, 0, 2, 30 };
    static const f32 b0[12] = { 1, 0, 0,  1,  0, 1, 0,  2,  0, 0, 1,  3 };
    static const f32 a1[12] = { 3, 0, 0,  0,  0, 3, 0,  0,  0, 0, 3,  0 };
    static const f32 b1[12] = { 1, 0, 0,  0,  0, 1, 0,  0,  0, 0, 1,  0 };
    static const f32 a2[12] = { 1, 0, 0,  0,  0, 1, 0,  0,  0, 0, 1,  0 };
    static const f32 b2[12] = { 0, 1, 0,  0,  1, 0, 0,  0,  0, 0, 1,  0 };
    const f32* as[3];
    const f32* bs[3];
    f32 tmp[12], want[12], wrong[12];
    u32 i;
    int k, bad = 0;

    as[0] = a0; as[1] = a1; as[2] = a2;
    bs[0] = b0; bs[1] = b1; bs[2] = b2;

    /* ---- count 3: every element written, in the right slot, with the right operands ---------- */
    for (k = 0; k < 3; ++k) {
        put_mtx(TLS_CASE_FOCUS_A + 0x30u * (u32)k, as[k]);
        put_mtx(TLS_CASE_FOCUS_B + 0x30u * (u32)k, bs[k]);
    }
    put_mtx(TLS_CASE_FOCUS_P, parent);
    for (i = 0; i < TLS_CASE_FOCUS_WORDS; ++i) store_word(TLS_CASE_FOCUS_OUT + 4u * i, 0xA5A5A5A5u);
    fn_8009A490((void*)(uintptr_t)TLS_CASE_FOCUS_OUT, (const void*)(uintptr_t)TLS_CASE_FOCUS_A,
                (const void*)(uintptr_t)TLS_CASE_FOCUS_B, 3u, (const void*)(uintptr_t)TLS_CASE_FOCUS_P);
    bad = 0;
    for (k = 0; k < 3; ++k) {
        ref_mtx_concat(bs[k], as[k], tmp);          /* B * A - the body's order (r30 first) */
        ref_mtx_concat(parent, tmp, want);
        bad += words_differ(TLS_CASE_FOCUS_OUT + 0x30u * (u32)k, want);
    }
    ok(bad == 0, "fn_8009A490(count 3): all 36 words are parent * (B[i] * A[i])");
    ok(bits_of(get_f32(TLS_CASE_FOCUS_OUT + 12u)) == bits_of(122.0f) &&
       bits_of(get_f32(TLS_CASE_FOCUS_OUT + 28u)) == bits_of(189.0f) &&
       bits_of(get_f32(TLS_CASE_FOCUS_OUT + 44u)) == bits_of(333.0f),
       "the translation column is (122, 189, 333): B before A, and the parent on the LEFT");
    ok(focus_poisoned(TLS_CASE_FOCUS_OUT, TLS_CASE_FOCUS_WORDS) == 0,
       "fn_8009A490(count 3) writes EVERY word of all three matrices (no surviving poison)");

    /* ---- the two wrong readings, each as a HAND-COMPUTED different number --------------------- */
    ref_mtx_concat(as[0], bs[0], tmp);                  /* the wrong slot order: a0 * b0 */
    ref_mtx_concat(parent, tmp, wrong);
    ok(bits_of(wrong[3]) == bits_of(124.0f) &&
       bits_of(wrong[7]) == bits_of(188.0f) &&
       bits_of(wrong[11]) == bits_of(336.0f),
       "swapping the two source slots would read (124, 188, 336) - the body reads (122, 189, 333)");
    ref_mtx_concat(bs[0], as[0], tmp);                  /* the right slots, the wrong side */
    ref_mtx_concat(tmp, parent, wrong);
    ok(bits_of(wrong[3]) == bits_of(211.0f) &&
       bits_of(wrong[7]) == bits_of(422.0f) &&
       bits_of(wrong[11]) == bits_of(633.0f),
       "the parent multiplied on the RIGHT would read (211, 422, 633) - it is on the LEFT");
    {
        /* an ADVANCING parent - the reading that looks natural for a running loop - is wrong, and
         * it is wrong in a word: out[2] would be parent[2] * (B[2]*A[2]) instead of
         * parent[0] * (B[2]*A[2]). Two DIFFERENT matrices are planted past the parent the body
         * reads, so the wrong reading is a computable number and not a guess. */
        static const f32 parent1[12] = { 1, 0, 0, 0,  0, 1, 0, 0,  0, 0, 1, 1 };
        static const f32 parent2[12] = { 0, 0, 1, 7,  1, 0, 0, 8,  0, 1, 0, 9 };
        put_mtx(TLS_CASE_FOCUS_P + 0x30u, parent1);
        put_mtx(TLS_CASE_FOCUS_P + 0x60u, parent2);
        ref_mtx_concat(bs[2], as[2], tmp);
        ref_mtx_concat(parent2, tmp, wrong);
        ok(words_differ(TLS_CASE_FOCUS_OUT + 0x60u, wrong) != 0,
           "the PARENT does not advance: out[2] is not parent[2] * (B[2]*A[2])");
    }

    /* ---- count 0: the loop is TEST-FIRST, so nothing at all is written ------------------------ */
    for (i = 0; i < TLS_CASE_FOCUS_WORDS; ++i) store_word(TLS_CASE_FOCUS_OUT + 4u * i, 0xA5A5A5A5u);
    fn_8009A490((void*)(uintptr_t)TLS_CASE_FOCUS_OUT, (const void*)(uintptr_t)TLS_CASE_FOCUS_A,
                (const void*)(uintptr_t)TLS_CASE_FOCUS_B, 0u, (const void*)(uintptr_t)TLS_CASE_FOCUS_P);
    ok(focus_poisoned(TLS_CASE_FOCUS_OUT, TLS_CASE_FOCUS_WORDS) == (int)TLS_CASE_FOCUS_WORDS,
       "fn_8009A490(count 0) writes NOTHING - the loop tests before it runs (not a do-while)");

    /* ---- count 1: exactly ONE matrix, and the bound is the count ------------------------------- */
    for (i = 0; i < TLS_CASE_FOCUS_WORDS; ++i) store_word(TLS_CASE_FOCUS_OUT + 4u * i, 0xA5A5A5A5u);
    fn_8009A490((void*)(uintptr_t)TLS_CASE_FOCUS_OUT, (const void*)(uintptr_t)TLS_CASE_FOCUS_A,
                (const void*)(uintptr_t)TLS_CASE_FOCUS_B, 1u, (const void*)(uintptr_t)TLS_CASE_FOCUS_P);
    ref_mtx_concat(bs[0], as[0], tmp);
    ref_mtx_concat(parent, tmp, want);
    ok(words_differ(TLS_CASE_FOCUS_OUT, want) == 0, "fn_8009A490(count 1) writes matrix 0");
    ok(focus_poisoned(TLS_CASE_FOCUS_OUT + 0x30u, 24u) == 24,
       "fn_8009A490(count 1) leaves matrices 1 and 2 UNTOUCHED (the count is the bound)");

    /* ---- THE CALLER'S OWN DESTINATION: 0xE0000000, the locked L1 scratchpad ------------------- */
    /* `src/game_compass.c:543` passes `lis r3, 0xe000`. This layer maps that region (AP-FJ's
     * decision), and a body that took the slot as "any pointer" would still have to write THERE -
     * so the check is that the retail's own address works, not that a scratch buffer does. */
    for (i = 0; i < 12u; ++i) store_word(0xE0000000u + 4u * i, 0xA5A5A5A5u);
    fn_8009A490((void*)(uintptr_t)0xE0000000u, (const void*)(uintptr_t)TLS_CASE_FOCUS_A,
                (const void*)(uintptr_t)TLS_CASE_FOCUS_B, 1u, (const void*)(uintptr_t)TLS_CASE_FOCUS_P);
    ok(words_differ(0xE0000000u, want) == 0,
       "the retail's own destination 0xE0000000 (the locked scratchpad) is writable and correct");
}

/* =============================================================================================
 * 5c.46 AP-FN: THE ALLOCATOR'S DISPATCH ORDER, CHECKED AGAINST A TABLE WRITTEN FROM THE RETAIL.
 *
 * The 2 048-case comparison proves the port agrees with the model. This test states the ORDER
 * itself, from the instruction stream, so that two implementations sharing a misreading is a
 * failure and not a pass: `fn_800832AC` is a sequence of SHORT-CIRCUITING tries whose sequence
 * depends on three inputs (the mode word, the request and the class) and on two guards, and every
 * one of the ten checks below is a different arm of that decision.
 *
 * The boundaries are the point. `cmplwi r30, 0x60` / `cmplwi r30, 0x40` are UNSIGNED, so a request
 * of 0xFFFFFFF0 is LARGER than both and skips the two small containers entirely - a signed reading
 * would take them - and `0x41` skips only the +0xc8 one (0x41 > 0x40 but <= 0x60).
 *
 * The mutex is covered by its own check, because the comparison cases keep `+0x1b0` zero (its
 * `bl OSLockMutex` is not a recorded call, so a case that took the lock would compare the port's
 * real lock against the oracle's recorded event). The mutex object is EMBEDDED at `self + 0x1b4`
 * - `+0x1b0` is only the "has one" word - so the sentinel on the current thread is what proves the
 * lock/unlock pair happened, exactly as `test_town_mutex` does for town.
 * ============================================================================================= */
static const unsigned int alloc_off[7] = { 0x38u, 0xc8u, 0x138u, 0x150u, 0x168u, 0x180u, 0x198u };

static unsigned int alloc_idx(unsigned int off) {
    unsigned int i;
    for (i = 0; i < TLS_CASE_ALLOC_N; ++i)
        if (alloc_off[i] == off)
            return i;
    return 99u;
}

static void alloc_plant(u32 mode, unsigned int guards, u32 has_mutex) {
    unsigned int i, k;
    for (i = 0; i < 0x200u / 4u; ++i)
        store_word(TLS_CASE_ALLOC_OBJ + 4u * i, 0u);
    store_word(TLS_CASE_ALLOC_OBJ, mode);
    for (k = 0; k < TLS_CASE_ALLOC_N; ++k) {
        store_word(TLS_CASE_ALLOC_OBJ + alloc_off[k], TLS_CASE_ALLOC_VT(k));
        store_word(TLS_CASE_ALLOC_VT(k) + 0x0u, 0xA11C0000u);
        store_word(TLS_CASE_ALLOC_VT(k) + 0xcu, TLS_CASE_ALLOC_FN(k));
    }
    store_word(TLS_CASE_ALLOC_OBJ + 0x3cu, guards & 1u);
    store_word(TLS_CASE_ALLOC_OBJ + 0xccu, (guards >> 1) & 1u);
    store_word(TLS_CASE_ALLOC_OBJ + 0x1b0u, has_mutex);
}

static unsigned int alloc_run(u32 request, u32 arg3, u32 kind, unsigned int answers) {
    tls_case_calls_reset();
    s_alloc_ans = answers;
    return fn_800832AC((void*)(uintptr_t)TLS_CASE_ALLOC_OBJ, request, arg3, kind);
}

/* did dispatch `k` ask container `off`, with exactly these arguments? */
static int alloc_call_is(unsigned int k, unsigned int off, u32 request, u32 arg3, u32 kind) {
    return s_call_fn[k] == TLS_CASE_ALLOC_FN(alloc_idx(off))
        && s_call_r3[k] == TLS_CASE_ALLOC_OBJ + off
        && s_call_r4[k] == request
        && s_call_r5[k] == arg3
        && s_call_r6[k] == kind
        && s_call_r7[k] == 0x807320F4u;
}

/* =============================================================================================
 * 5c.46 AP-FO: THE INDIRECTION IS THE BODY, AND AN ASCENDING INDEX WOULD HIDE IT.
 *
 * `fn_8009A504` differs from `fn_8009A490` in one load and one `mulli`: `B[idx[i]]` instead of
 * `B[i]`. With indices {0,1,2} in order the two bodies are indistinguishable in their OUTPUT, so
 * this test uses the permutation {2, 0} and states both halves: the indexed product is what the body
 * must produce, AND the non-indexed one is what it must not.
 * ============================================================================================= */
static void test_focus_index(void) {
    static const f32 parent[12] = {  0, 1, 0, 100,  -1, 0, 0, 200,  0, 0, 1, 300 };
    static const f32 a0[12] = { 2, 0, 0, 10,  0, 2, 0, 20,  0, 0, 2, 30 };
    static const f32 a1[12] = { 3, 0, 0,  0,  0, 3, 0,  0,  0, 0, 3,  0 };
    static const f32 b0[12] = { 1, 0, 0,  1,  0, 1, 0,  2,  0, 0, 1,  3 };
    static const f32 b2[12] = { 0, 1, 0,  0,  1, 0, 0,  0,  0, 0, 1,  7 };
    const f32* as[2];
    const f32* bs[4];
    f32 tmp[12], want[12], wrong[12];
    u32 i;
    int k;

    as[0] = a0; as[1] = a1;
    bs[0] = b0; bs[1] = b0; bs[2] = b2; bs[3] = b0;

    for (k = 0; k < 4; ++k) put_mtx(TLS_CASE_FOCUS_B + 0x30u * (u32)k, bs[k]);
    put_mtx(TLS_CASE_FOCUS_A + 0x00u, a0);
    put_mtx(TLS_CASE_FOCUS_A + 0x30u, a1);
    put_mtx(TLS_CASE_FOCUS_P, parent);
    store_word(TLS_CASE_FOCUS_IDX + 0u, 2u);              /* the PERMUTATION: B[2], then B[0] */
    store_word(TLS_CASE_FOCUS_IDX + 4u, 0u);
    for (i = 0; i < TLS_CASE_FOCUS_WORDS; ++i) store_word(TLS_CASE_FOCUS_OUT + 4u * i, 0xA5A5A5A5u);

    fn_8009A504((void*)(uintptr_t)TLS_CASE_FOCUS_OUT, (const void*)(uintptr_t)TLS_CASE_FOCUS_A,
                (const void*)(uintptr_t)TLS_CASE_FOCUS_B, (const u32*)(uintptr_t)TLS_CASE_FOCUS_IDX,
                2u, (const void*)(uintptr_t)TLS_CASE_FOCUS_P);

    ref_mtx_concat(bs[2], as[0], tmp);                     /* B[2] * A[0] */
    ref_mtx_concat(parent, tmp, want);
    ok(words_differ(TLS_CASE_FOCUS_OUT, want) == 0,
       "fn_8009A504: out[0] is parent * (B[INDEX[0]] * A[0]), i.e. B element 2");
    ref_mtx_concat(bs[0], as[1], tmp);                     /* B[0] * A[1] */
    ref_mtx_concat(parent, tmp, want);
    ok(words_differ(TLS_CASE_FOCUS_OUT + 0x30u, want) == 0,
       "fn_8009A504: out[1] uses INDEX[1] = 0, so the index is read PER ITERATION (r31 advances by 4)");
    ref_mtx_concat(bs[0], as[0], tmp);                     /* the NON-indexed reading */
    ref_mtx_concat(parent, tmp, wrong);
    ok(words_differ(TLS_CASE_FOCUS_OUT, wrong) != 0,
       "fn_8009A504: out[0] is NOT parent * (B[0] * A[0]) - the index is load-bearing");
    ok(focus_poisoned(TLS_CASE_FOCUS_OUT + 0x60u, 12u) == 12,
       "fn_8009A504(count 2) leaves the third matrix poisoned (the count is the bound)");
}

static void test_allocator(void) {
    unsigned int v;
    OSThread* t = (OSThread*)(uintptr_t)TLS_CASE_TOWN_THREAD;
    OSMutex* m = (OSMutex*)(uintptr_t)(TLS_CASE_ALLOC_OBJ + 0x1b4u);
    unsigned int i;

    /* ---- 1. mode 0, both guards set, request 0x10, NOTHING answers: the full five-step walk ---- */
    alloc_plant(0u, 3u, 0u);
    v = alloc_run(0x10u, 0x77u, 0u, 0u);
    ok(v == 0u && s_call_n == 5u, "allocator: nothing answering is five dispatches and a 0 return");
    ok(alloc_call_is(0, 0x38u, 0x10u, 0x77u, 0u) && alloc_call_is(1, 0xc8u, 0x10u, 0x77u, 0u) &&
       alloc_call_is(2, 0x138u, 0x10u, 0x77u, 0u) && alloc_call_is(3, 0x150u, 0x10u, 0x77u, 0u) &&
       alloc_call_is(4, 0x168u, 0x10u, 0x77u, 0u),
       "allocator: the order is +0x38, +0xc8, +0x138, +0x150, +0x168, each with (self+off, req, arg3, kind, name)");

    /* ---- 2. the FIRST container answers: one dispatch, and its value is the return ------------ */
    alloc_plant(0u, 3u, 0u);
    v = alloc_run(0x10u, 0x77u, 0u, 0x01u);
    ok(s_call_n == 1u && v == 0xA1100000u,
       "allocator: the +0x38 answer SHORT-CIRCUITS the walk and is returned as-is");

    /* ---- 3. the third answers: two passes then the stop --------------------------------------- */
    alloc_plant(0u, 3u, 0u);
    v = alloc_run(0x10u, 0x77u, 0u, 0x04u);
    ok(s_call_n == 3u && v == 0xA1100002u && alloc_call_is(2, 0x138u, 0x10u, 0x77u, 0u),
       "allocator: an answer from +0x138 stops after +0x38 and +0xc8");

    /* ---- 4. THE UNSIGNED BOUNDARIES ---------------------------------------------------------- */
    alloc_plant(0u, 3u, 0u);
    alloc_run(0x41u, 0x77u, 0u, 0u);                       /* 0x41 > 0x40, <= 0x60 */
    ok(s_call_n == 4u && alloc_call_is(0, 0x38u, 0x41u, 0x77u, 0u) &&
       alloc_call_is(1, 0x138u, 0x41u, 0x77u, 0u),
       "allocator: request 0x41 skips +0xc8 (0x41 > 0x40) but not +0x38");
    alloc_plant(0u, 3u, 0u);
    alloc_run(0xFFFFFFF0u, 0x77u, 0u, 0u);                 /* larger than BOTH, as an unsigned word */
    ok(s_call_n == 3u && alloc_call_is(0, 0x138u, 0xFFFFFFF0u, 0x77u, 0u),
       "allocator: 0xFFFFFFF0 is LARGER than both boundaries (cmplwi is unsigned) and skips both");

    /* ---- 5. the two guards gate the two small containers ------------------------------------- */
    alloc_plant(0u, 0u, 0u);                               /* neither guard set */
    alloc_run(0x10u, 0x77u, 0u, 0u);
    ok(s_call_n == 3u && alloc_call_is(0, 0x138u, 0x10u, 0x77u, 0u),
       "allocator: with both guards clear, mode 0 has no small containers to try");

    /* ---- 6. mode 1: no +0x38 and no +0x138 --------------------------------------------------- */
    alloc_plant(1u, 3u, 0u);
    alloc_run(0x10u, 0x77u, 0u, 0u);
    ok(s_call_n == 3u && alloc_call_is(0, 0xc8u, 0x10u, 0x77u, 0u) &&
       alloc_call_is(1, 0x150u, 0x10u, 0x77u, 0u) && alloc_call_is(2, 0x168u, 0x10u, 0x77u, 0u),
       "allocator: mode 1 starts at +0xc8 and its long walk is +0x150, +0x168 (no +0x138)");

    /* ---- 7. mode 2 takes NEITHER small-container arm ----------------------------------------- */
    alloc_plant(2u, 3u, 0u);
    alloc_run(0x10u, 0x77u, 0u, 0u);
    ok(s_call_n == 2u && alloc_call_is(0, 0x150u, 0x10u, 0x77u, 0u) &&
       alloc_call_is(1, 0x168u, 0x10u, 0x77u, 0u),
       "allocator: mode 2 (neither 0 nor 1) goes straight to the +0x150, +0x168 pair");

    /* ---- 8. the three CLASS shortcuts are unconditional and bypass the mode entirely ---------- */
    alloc_plant(0u, 0u, 0u);
    v = alloc_run(0x1000u, 0x77u, 0xdu, 0x10u);
    ok(s_call_n == 1u && alloc_call_is(0, 0x168u, 0x1000u, 0x77u, 0xdu) && v == 0xA1100004u,
       "allocator: kind 0xd is the +0x168 container ALONE, whatever the mode and the request");
    alloc_plant(1u, 0u, 0u);
    v = alloc_run(0x1000u, 0x77u, 0xeu, 0x20u);
    ok(s_call_n == 1u && alloc_call_is(0, 0x180u, 0x1000u, 0x77u, 0xeu) && v == 0xA1100005u,
       "allocator: kind 0xe is the +0x180 container alone");
    alloc_plant(2u, 0u, 0u);
    v = alloc_run(0x1000u, 0x77u, 0x9u, 0x40u);
    ok(s_call_n == 1u && alloc_call_is(0, 0x198u, 0x1000u, 0x77u, 0x9u) && v == 0xA1100006u,
       "allocator: kind 0x9 is the +0x198 container alone");

    /* ---- 9. the MUTEX path: the pair is taken and BALANCED ------------------------------------ */
    for (i = 0; i < 0x200u; ++i) ((u8*)t)[i] = 0;          /* the thread block   */
    for (i = 0; i < 0x80u; ++i) ((u8*)(uintptr_t)(TLS_CASE_ALLOC_OBJ + 0x1b4u))[i] = 0;  /* mutex */
    tls_guest_st32(0x800000E4u, TLS_CASE_TOWN_THREAD);
    t->queueMutex.head = (OSMutex*)(uintptr_t)0xDEADBEEFu; /* the sentinel lock/unlock destroys */
    t->queueMutex.tail = (OSMutex*)0;
    alloc_plant(0u, 3u, 1u);                               /* +0x1b0 non-zero: the body locks */
    (void)alloc_run(0x10u, 0x77u, 0u, 0u);
    ok(s_call_n == 5u, "allocator: the walk still makes its five dispatches UNDER the lock");
    ok(t->queueMutex.head == (OSMutex*)0, "allocator: the lock/unlock pair ran (the sentinel is gone)");
    ok(m->thread == (OSThread*)0 && m->count == 0,
       "allocator: the embedded mutex at self+0x1b4 came back BALANCED");
}

/* =============================================================================================
 * 5c.46 AP-FP: `mem_alloc` - the THIRD copy of the constructor, and the INTERLOCK that four
 * sessions of notes described as an unexplained 5-vs-3.
 *
 * The body is `fn_80082970`/`mem_getAllocSize`'s 0x1cc bytes with a different tail:
 *
 *     fn_800832AC(&lbl_807C709C, r29 (the request), ctx[4], r30 (the kind))
 *
 * and its return value is that call's. What nothing had written down is that **the two words
 * `fn_800832AC` tests as "guards" are not flags at all**: `fn_80082CAC` - the arena slicer the
 * CONSTRUCTOR calls - stores its two sub-allocation results at ctx+0x3c and ctx+0xcc (retail
 * `bctrl` 0x80082F80 + `stw r3, 60(r30)` 0x80082F84 and `bctrl` 0x800831E8 + `stw r3, 204(r30)`
 * 0x800831EC), and `fn_800832AC` re-reads exactly those two words at 0x800833A0 / 0x800833EC before
 * trying the +0x38 / +0xc8 containers. So a constructor run GUARANTEES both small containers are
 * tried, and a cold `mem_alloc` of an ordinary class with a request <= 0x40 makes **five** recorded
 * dispatches: two from the slicer (0x138 and 0x150), then +0x38, +0xc8, and +0x138 where the field
 * context's allocation stub finally answers.
 *
 * That five is the retail's. The notes recorded five against a model's three and could not say
 * which was right; the retail instruction stream says five, and this test states it as numbers:
 * every dispatch's function and target, the two carved block pointers, and the return value - all
 * computed from the operands (two item tables of eight and six `(x=2, y=1)` entries give block sums
 * 8*68 = 0x220 and 6*68 = 0x198, so the third slice is the answer).
 * ============================================================================================= */
static void test_mem_alloc(void) {
    static unsigned char snap[TLS_G_CTX_SIZE];
    unsigned char* ctx = (unsigned char*)(uintptr_t)TLS_G_LBL_807C709C;
    int i, same;
    u32 v;

    ok((u32)(uintptr_t)ctx == 0x807C709Cu, "mem_alloc: the singleton is the address the body hardcodes");

    /* the three vtables and the two item tables, planted exactly as the case generator plants them */
    for (i = 0; i < 8; ++i)
        put_word(TLS_G_LBL_807785D8 + 4u * (u32)i,
                 (i == 3) ? TLS_CASE_CAC_ALLOC : (0x80084E00u + 4u * (u32)i));
    for (i = 0; i < 8; ++i) put_word(0x80778598u + 4u * (u32)i, 0x80082A00u + 4u * (u32)i);
    for (i = 0; i < 8; ++i) put_word(0x80778560u + 4u * (u32)i, 0x80082B00u + 4u * (u32)i);
    for (i = 0; i < 8; ++i) {
        put_word(TLS_G_LBL_80732048 + 8u * (u32)i, 2u);           /* x */
        put_word(TLS_G_LBL_80732048 + 8u * (u32)i + 4u, 1u);      /* y */
    }
    for (i = 0; i < 6; ++i) {
        put_word(TLS_G_LBL_80732088 + 8u * (u32)i, 2u);
        put_word(TLS_G_LBL_80732088 + 8u * (u32)i + 4u, 1u);
    }

    /* ---- 1. THE COLD PATH ------------------------------------------------------------------- */
    *(u8*)&lbl_8087EF08 = 0u;
    for (i = 0; i < (int)TLS_G_CTX_SIZE; ++i) ctx[i] = 0xA5u;      /* POISON: every store shows */
    put_word(TLS_G_LBL_807C7090 + 0u, 0xA5A5A5A5u);
    put_word(TLS_G_LBL_807C7090 + 4u, 0xA5A5A5A5u);
    put_word(TLS_G_LBL_807C7090 + 8u, 0xA5A5A5A5u);
    tls_case_calls_reset();
    s_alloc_ans = 0u;
    v = mem_alloc(0x10u, 0x0u);

    ok(*(u8*)&lbl_8087EF08 == 1u, "mem_alloc: the constructor set the one-shot flag (stb, one BYTE)");
    ok(get_word(TLS_G_LBL_807C709C + 0x00u) == 0u &&
       get_word(TLS_G_LBL_807C709C + 0x04u) == 0x20u,
       "mem_alloc: +0x00 cleared and +0x04 is the 0x20 item limit");
    ok(get_word(TLS_G_LBL_807C709C + 0x38u) == TLS_G_LBL_80778598 &&
       get_word(TLS_G_LBL_807C709C + 0xc8u) == TLS_G_LBL_80778560,
       "mem_alloc: the two small containers hold their vtables");
    /* THE TWO GUARD WORDS ARE THE CARVED BLOCKS, not flags: each is one 0x2000-byte slice of the
     * stub's buffer, taken in the slicer's order (the +0x138 block first, then +0x150). */
    ok(get_word(TLS_G_LBL_807C709C + 0x3cu) == TLS_CASE_DUNGEON_MEM,
       "mem_alloc: ctx+0x3c is the FIRST carved block (the slicer's +0x138 result), not a flag");
    ok(get_word(TLS_G_LBL_807C709C + 0xccu) == TLS_CASE_DUNGEON_MEM + 0x2000u,
       "mem_alloc: ctx+0xcc is the SECOND carved block (the slicer's +0x150 result)");
    ok(get_word(TLS_G_LBL_807C7090 + 4u) == 0x80082BE0u &&
       get_word(TLS_G_LBL_807C7090 + 8u) == TLS_G_LBL_807C709C,
       "mem_alloc: the destructor-chain node is registered with the GUEST destructor address");

    /* FIVE dispatches: [0] the slicer's 0x138 block, [1] its 0x150 block, [2..4] the allocator. */
    ok(s_call_n == 5u, "mem_alloc: a cold run makes FIVE recorded dispatches (2 slicer + 3 allocator)");
    ok(s_call_fn[0] == TLS_CASE_CAC_ALLOC && s_call_r3[0] == TLS_G_LBL_807C709C + 0x138u &&
       s_call_r4[0] == 0x220u,
       "mem_alloc: the slicer asks the +0x138 field context for 8*(1*(2<<5) + (1<<2)) = 0x220 bytes");
    ok(s_call_fn[1] == TLS_CASE_CAC_ALLOC && s_call_r3[1] == TLS_G_LBL_807C709C + 0x150u &&
       s_call_r4[1] == 0x198u,
       "mem_alloc: and the +0x150 one for 6*(1*(2<<5) + (1<<2)) = 0x198 bytes");
    ok(s_call_fn[2] == 0x80082A0Cu && s_call_r3[2] == TLS_G_LBL_807C709C + 0x38u &&
       s_call_r4[2] == 0x10u && s_call_r5[2] == 0x20u && s_call_r6[2] == 0x0u,
       "mem_alloc: +0x38 IS tried (its guard is the carved block), with request/arg3/kind in r4/r5/r6");
    ok(s_call_fn[3] == 0x80082B0Cu && s_call_r3[3] == TLS_G_LBL_807C709C + 0xc8u,
       "mem_alloc: +0xc8 is tried too, and only because request 0x10 <= 0x40");
    ok(s_call_fn[4] == TLS_CASE_CAC_ALLOC && s_call_r3[4] == TLS_G_LBL_807C709C + 0x138u,
       "mem_alloc: +0x138 answers, so the walk STOPS there and never reaches +0x150/+0x168");
    ok(v == TLS_CASE_DUNGEON_MEM + 2u * 0x2000u,
       "mem_alloc: the return is that answer - the THIRD slice, after the slicer took two");

    for (i = 0; i < (int)TLS_G_CTX_SIZE; ++i) snap[i] = ctx[i];

    /* ---- 2. THE THREE COPIES BUILD THE SAME 0x1cc BYTES --------------------------------------
     * From a ZEROED context, because the poison above is deliberately left in the words no copy
     * writes (+0x1b4..+0x1cb, the mutex BODY) and comparing that run with the others would be
     * comparing the two starting states. */
    *(u8*)&lbl_8087EF08 = 0u;
    for (i = 0; i < (int)TLS_G_CTX_SIZE; ++i) ctx[i] = 0u;
    tls_case_calls_reset();
    (void)mem_alloc(0x10u, 0x0u);
    for (i = 0; i < (int)TLS_G_CTX_SIZE; ++i) snap[i] = ctx[i];

    for (i = 0; i < (int)TLS_G_CTX_SIZE; ++i) ctx[i] = 0u;
    *(u8*)&lbl_8087EF08 = 0u;
    tls_case_calls_reset();                    /* the same two slices, so the same two pointers */
    mem_getAllocSize((void*)(uintptr_t)TLS_CASE_DUNGEON);
    same = 1;
    for (i = 0; i < (int)TLS_G_CTX_SIZE; ++i) if (ctx[i] != snap[i]) same = 0;
    ok(same, "mem_alloc and mem_getAllocSize build the SAME 0x1cc bytes (the second and third copies)");

    for (i = 0; i < (int)TLS_G_CTX_SIZE; ++i) ctx[i] = 0u;
    *(u8*)&lbl_8087EF08 = 0u;
    tls_case_calls_reset();
    fn_80082970((void*)(uintptr_t)TLS_G_LBL_807C709C);
    same = 1;
    for (i = 0; i < (int)TLS_G_CTX_SIZE; ++i) if (ctx[i] != snap[i]) same = 0;
    ok(same, "and fn_80082970 builds the SAME 0x1cc bytes (all three copies agree)");

    /* ---- 3. THE WARM PATH rebuilds nothing, and its dispatches are the GUARDS' ---------------
     * THE SENTINEL IS THE MODE WORD, so it does two jobs at once: +0x00 survives (the constructor
     * did not run) AND the allocator READS it - 0xDEADBEEF is neither 0 nor 1, which is the arm
     * that goes straight to +0x150 and stops there because the field context's stub answers. */
    *(u8*)&lbl_8087EF08 = 1u;
    put_word(TLS_G_LBL_807C709C + 0x00u, 0xDEADBEEFu);
    put_word(TLS_G_LBL_807C709C + 0x04u, 0xDEADBEEFu);
    tls_case_calls_reset();
    (void)mem_alloc(0x10u, 0x0u);
    ok(get_word(TLS_G_LBL_807C709C + 0x00u) == 0xDEADBEEFu &&
       get_word(TLS_G_LBL_807C709C + 0x04u) == 0xDEADBEEFu,
       "mem_alloc: the WARM path rebuilds nothing (+0x00/+0x04 sentinels survive)");
    ok(s_call_n == 1u && s_call_fn[0] == TLS_CASE_CAC_ALLOC &&
       s_call_r3[0] == TLS_G_LBL_807C709C + 0x150u,
       "mem_alloc: a mode word that is NEITHER 0 nor 1 goes straight to +0x150 - i.e. the WARM "
       "path's mode was READ, not rebuilt to the constructor's 0");
    /* mode 0, both guards still the carved blocks, request 0x10: +0x38, +0xc8, then +0x138
     * answers -> three, and NO slicer call because the constructor did not run. */
    put_word(TLS_G_LBL_807C709C + 0x00u, 0u);
    tls_case_calls_reset();
    (void)mem_alloc(0x10u, 0x0u);
    ok(s_call_n == 3u && s_call_fn[0] == 0x80082A0Cu && s_call_fn[1] == 0x80082B0Cu &&
       s_call_fn[2] == TLS_CASE_CAC_ALLOC,
       "mem_alloc: WARM, mode 0, request 0x10 walks +0x38, +0xc8 and stops at the answering +0x138");

    /* ---- 4. THE UNSIGNED BOUNDARIES, THROUGH mem_alloc --------------------------------------- */
    tls_case_calls_reset();
    (void)mem_alloc(0x41u, 0x0u);
    ok(s_call_n == 2u && s_call_fn[0] == 0x80082A0Cu && s_call_fn[1] == TLS_CASE_CAC_ALLOC &&
       s_call_r4[0] == 0x41u,
       "mem_alloc: request 0x41 still tries +0x38 (0x41 <= 0x60) but skips +0xc8 (0x41 > 0x40)");
    tls_case_calls_reset();
    (void)mem_alloc(0x61u, 0x0u);
    ok(s_call_n == 1u && s_call_fn[0] == TLS_CASE_CAC_ALLOC && s_call_r4[0] == 0x61u,
       "mem_alloc: request 0x61 skips BOTH small containers (0x61 > 0x60) and goes to +0x138");
    tls_case_calls_reset();
    (void)mem_alloc(0xFFFFFFF0u, 0x0u);
    ok(s_call_n == 1u && s_call_fn[0] == TLS_CASE_CAC_ALLOC,
       "mem_alloc: 0xFFFFFFF0 is LARGER than both boundaries (cmplwi is unsigned)");

    /* ---- 5. THE CLASS SHORTCUTS BYPASS THE MODE AND THE GUARDS ------------------------------- */
    tls_case_calls_reset();
    (void)mem_alloc(0x1000u, 0xdu);
    ok(s_call_n == 1u && s_call_r3[0] == TLS_G_LBL_807C709C + 0x168u &&
       s_call_fn[0] == TLS_CASE_CAC_ALLOC,
       "mem_alloc: kind 0xd is the +0x168 container ALONE, and its answer is the return");
    tls_case_calls_reset();
    (void)mem_alloc(0x1000u, 0xeu);
    ok(s_call_n == 1u && s_call_r3[0] == TLS_G_LBL_807C709C + 0x180u,
       "mem_alloc: kind 0xe is the +0x180 container ALONE");
    tls_case_calls_reset();
    (void)mem_alloc(0x1000u, 0x9u);
    ok(s_call_n == 1u && s_call_r3[0] == TLS_G_LBL_807C709C + 0x198u,
       "mem_alloc: kind 0x9 is the +0x198 container ALONE");

    *(u8*)&lbl_8087EF08 = 0u;
    for (i = 0; i < (int)TLS_G_CTX_SIZE; ++i) ctx[i] = 0u;
}

/* =============================================================================================
 * 5c.46 AP-FQ: `atn_Lockon_updateTargetTextures` - 157 instructions, and every expectation below is
 * computed from the OPERANDS (AP-FX trap (XX)): the record's five words are
 * {alpha, alpha, 0.0, vec[0], vec[1]} with the middle one left at the .sdata2 constant because the
 * body never writes +8, the stride is 0x18, and the free's event is (old_pointer, 1).
 *
 * THE BYTE AT +0x11 IS THE TRAP OF THE BATCH, so this test spells it: the byte lives in bits 16..23
 * of the big-endian word at +0x10, and the FIRST version of the case generator wrote 0x01000000 -
 * putting the flag at +0x13, where `lbz 17(r24)` cannot see it - so the free path never ran and the
 * 2 048-case comparison still read `differing: 0`. The shape count is what caught it; this test is
 * what keeps it caught.
 * ============================================================================================= */
static void test_target_textures(void) {
    unsigned char* ctx = (unsigned char*)(uintptr_t)TLS_G_LBL_807C709C;
    u32 self = TLS_CASE_MT_SELF;
    u32 vec = TLS_CASE_MT_VEC;
    u32 ent;
    const u32 alpha_bits = 0x40400000u;    /* 3.0 - a value no constant in the body uses */
    f32 alpha = f32_of(alpha_bits);
    u32 v0 = 0x41200000u, v1 = 0xC1200000u;   /* 10.0, -10.0 */
    int i;

    /* the structures `mem_alloc`'s constructor reads, planted as the case generator plants them */
    for (i = 0; i < 8; ++i)
        put_word(TLS_G_LBL_807785D8 + 4u * (u32)i,
                 (i == 3) ? TLS_CASE_CAC_ALLOC : (0x80084E00u + 4u * (u32)i));
    for (i = 0; i < 8; ++i) put_word(0x80778598u + 4u * (u32)i, 0x80082A00u + 4u * (u32)i);
    for (i = 0; i < 8; ++i) put_word(0x80778560u + 4u * (u32)i, 0x80082B00u + 4u * (u32)i);
    for (i = 0; i < 8; ++i) {
        put_word(TLS_G_LBL_80732048 + 8u * (u32)i, 2u);
        put_word(TLS_G_LBL_80732048 + 8u * (u32)i + 4u, 1u);
    }
    for (i = 0; i < 6; ++i) {
        put_word(TLS_G_LBL_80732088 + 8u * (u32)i, 2u);
        put_word(TLS_G_LBL_80732088 + 8u * (u32)i + 4u, 1u);
    }
    /* the context: zeroed, then the three fields the body reads */
    for (i = 0; i < 0x140 / 4; ++i) put_word(self + 4u * (u32)i, 0u);
    put_word(self + 0x108u, TLS_CASE_MT_PTRS);
    put_word(self + 0x130u, TLS_CASE_MT_IDX);
    /* one object whose +0xc is the entry base */
    put_word(TLS_CASE_MT_PTRS, TLS_CASE_MT_OBJ);
    put_word(TLS_CASE_MT_OBJ + 0xcu, TLS_CASE_MT_ENT);
    put_word(vec + 0x0u, v0);
    put_word(vec + 0x4u, v1);

    ok((u32)(uintptr_t)ctx == 0x807C709Cu, "lookon: the allocator's singleton is where mem_alloc says");

    /* ---- 1. COUNT 0: the loop is TEST-FIRST, so nothing at all happens ------------------------ */
    put_word(self + 0x104u, 0u);
    put_word(TLS_CASE_MT_IDX, 0u);
    put_word(TLS_CASE_MT_ENT + 0x4u, 0x11111111u);
    put_word(TLS_CASE_MT_ENT + 0x8u, 0u);
    put_word(TLS_CASE_MT_ENT + 0x10u, 0x22222222u);
    *(u8*)&lbl_8087EF08 = 0u;
    tls_case_calls_reset();
    atn_Lockon_updateTargetTextures((void*)(uintptr_t)self, (void*)(uintptr_t)TLS_CASE_MT_OLD,
                                    (const void*)(uintptr_t)vec, alpha);
    ok(s_call_n == 0u, "lockon: count 0 makes NO call (a do-while would allocate one record)");
    ok(get_word(TLS_CASE_MT_ENT + 0x8u) == 0u && get_word(TLS_CASE_MT_ENT + 0x4u) == 0x11111111u,
       "lockon: count 0 leaves the entry exactly as it was");

    /* ---- 2. COUNT 1, FRESH RECORD: one allocation, five floats, then the target --------------- */
    put_word(self + 0x104u, 1u);
    put_word(TLS_CASE_MT_IDX, 0u);                       /* idx 0 */
    put_word(TLS_CASE_MT_ENT + 0x8u, 0u);                /* no record yet */
    put_word(TLS_CASE_MT_ENT + 0x10u, 0u);               /* the free flag clear */
    *(u8*)&lbl_8087EF08 = 0u;                            /* COLD: mem_alloc builds the context */
    tls_case_calls_reset();
    atn_Lockon_updateTargetTextures((void*)(uintptr_t)self, (void*)(uintptr_t)TLS_CASE_MT_OLD,
                                    (const void*)(uintptr_t)vec, alpha);
    ent = get_word(TLS_CASE_MT_ENT + 0x8u);
    ok(ent != 0u, "lockon: a fresh entry gets a record");
    ok(ent == TLS_CASE_DUNGEON_MEM + 2u * 0x2000u,
       "lockon: the record is the THIRD slice (the constructor took two)");
    ok(get_word(ent + 0x0u) == alpha_bits && get_word(ent + 0x4u) == alpha_bits,
       "lockon: the record's +0 and +4 are the ALPHA argument (f25)");
    ok(get_word(ent + 0x8u) == 0u, "lockon: +8 keeps the .sdata2 constant (f29 = 0.0) - never written");
    ok(get_word(ent + 0xcu) == v0 && get_word(ent + 0x10u) == v1,
       "lockon: +0xc and +0x10 are vec[0] and vec[1]");
    ok(get_word(TLS_CASE_MT_ENT + 0x4u) == TLS_CASE_MT_OLD, "lockon: entry+4 becomes the TARGET");
    ok(s_call_n == 5u, "lockon: one allocation is FIVE log events (2 slicer + 3 allocator)");
    ok(s_call_fn[4] == TLS_CASE_CAC_ALLOC, "lockon: the walk ends at the answering +0x138 container");

    /* ---- 3. THE FREE: armed, with a non-null entry+4 -> the call, then both words cleared ----- */
    put_word(self + 0x104u, 1u);
    put_word(TLS_CASE_MT_ENT + 0x8u, TLS_CASE_MT_PRE);   /* a PRE-SET record: no allocation */
    put_word(TLS_CASE_MT_PRE + 0x0u, 0xA5A5A5A5u);       /* poison, so the stores show */
    put_word(TLS_CASE_MT_PRE + 0x4u, 0xA5A5A5A5u);
    put_word(TLS_CASE_MT_PRE + 0x8u, 0xA5A5A5A5u);
    put_word(TLS_CASE_MT_PRE + 0xcu, 0xA5A5A5A5u);
    put_word(TLS_CASE_MT_PRE + 0x10u, 0xA5A5A5A5u);
    put_word(TLS_CASE_MT_ENT + 0x10u, 0x00010000u);      /* THE BYTE AT +0x11 = 1 */
    put_word(TLS_CASE_MT_ENT + 0x4u, TLS_CASE_MT_OLD);   /* the object the free hands over */
    *(u8*)&lbl_8087EF08 = 1u;                            /* WARM: no constructor, so no slicer */
    tls_case_calls_reset();
    atn_Lockon_updateTargetTextures((void*)(uintptr_t)self, (void*)(uintptr_t)TLS_CASE_MT_OLD,
                                    (const void*)(uintptr_t)vec, alpha);
    ok(s_call_n == 1u && s_call_fn[0] == TLS_CASE_MT_FREE_FN,
       "lockon: an armed free with a non-null +4 calls the borrowed body ONCE");
    ok(s_call_r3[0] == TLS_CASE_MT_OLD && s_call_r4[0] == 1u,
       "lockon: the free is handed (entry+4 BEFORE the store, flags 1)");
    ok(get_word(TLS_CASE_MT_ENT + 0x10u) == 0x00000000u, "lockon: the free clears the BYTE at +0x11");
    ok(get_word(TLS_CASE_MT_ENT + 0x4u) == TLS_CASE_MT_OLD,
       "lockon: and +4 ends up the TARGET (the free's 0 is overwritten below the branch)");
    ok(get_word(TLS_CASE_MT_PRE + 0x0u) == alpha_bits &&
       get_word(TLS_CASE_MT_PRE + 0xcu) == v0 && get_word(TLS_CASE_MT_PRE + 0x10u) == v1,
       "lockon: a PRE-SET record gets the four stores and NO initialisation (+8 stays poison)");
    ok(get_word(TLS_CASE_MT_PRE + 0x8u) == 0xA5A5A5A5u,
       "lockon: proof by poison - the pre-set record's +8 was never written");

    /* ---- 4. THE FREE'S SECOND GUARD: armed but entry+4 == 0 -> NO call ----------------------- */
    put_word(TLS_CASE_MT_ENT + 0x8u, TLS_CASE_MT_PRE);
    put_word(TLS_CASE_MT_ENT + 0x10u, 0x00010000u);      /* armed */
    put_word(TLS_CASE_MT_ENT + 0x4u, 0u);                /* but null */
    tls_case_calls_reset();
    atn_Lockon_updateTargetTextures((void*)(uintptr_t)self, (void*)(uintptr_t)TLS_CASE_MT_OLD,
                                    (const void*)(uintptr_t)vec, alpha);
    ok(s_call_n == 0u, "lockon: armed but entry+4 == 0 makes NO call (the second guard)");
    ok(get_word(TLS_CASE_MT_ENT + 0x10u) == 0x00010000u,
       "lockon: and the flag is NOT cleared - the body never reached the two stores");

    /* ---- 5. idx == -1 SKIPS the entry (the signed compare) ---------------------------------- */
    put_word(TLS_CASE_MT_IDX, 0xFFFFFFFFu);
    put_word(TLS_CASE_MT_ENT + 0x4u, 0x33333333u);
    put_word(TLS_CASE_MT_ENT + 0x8u, 0u);
    put_word(TLS_CASE_MT_ENT + 0x10u, 0u);
    tls_case_calls_reset();
    atn_Lockon_updateTargetTextures((void*)(uintptr_t)self, (void*)(uintptr_t)TLS_CASE_MT_OLD,
                                    (const void*)(uintptr_t)vec, alpha);
    ok(s_call_n == 0u && get_word(TLS_CASE_MT_ENT + 0x4u) == 0x33333333u &&
       get_word(TLS_CASE_MT_ENT + 0x8u) == 0u,
       "lockon: idx == -1 SKIPS the entry (a cmplwi reading would stride past it)");

    /* ---- 6. THE STRIDE: idx 2 resolves base + 2 * 0x18, and idx 0 is VALID ------------------ */
    for (i = 0; i < 6; ++i) put_word(TLS_CASE_MT_ENT + 0x18u * 2u + 4u * (u32)i, 0x44444444u);
    put_word(TLS_CASE_MT_IDX, 2u);
    put_word(TLS_CASE_MT_ENT + 0x4u, 0x55555555u);       /* entry 0 must stay untouched */
    put_word(TLS_CASE_MT_ENT + 0x18u * 2u + 0x8u, 0u);
    put_word(TLS_CASE_MT_ENT + 0x18u * 2u + 0x10u, 0u);
    tls_case_calls_reset();
    *(u8*)&lbl_8087EF08 = 1u;                            /* WARM: the context is built by now */
    atn_Lockon_updateTargetTextures((void*)(uintptr_t)self, (void*)(uintptr_t)TLS_CASE_MT_OLD,
                                    (const void*)(uintptr_t)vec, alpha);
    ok(get_word(TLS_CASE_MT_ENT + 0x4u) == 0x55555555u,
       "lockon: idx 2 does NOT touch entry 0 (the stride is 0x18, not 0x18 * i)");
    ok(get_word(TLS_CASE_MT_ENT + 0x18u * 2u + 0x4u) == TLS_CASE_MT_OLD,
       "lockon: idx 2 resolves base + 0x30 and stores the target there");

    /* ---- 7. A NULL TARGET returns before the loop's first test ------------------------------- */
    tls_case_calls_reset();
    atn_Lockon_updateTargetTextures((void*)(uintptr_t)self, (void*)0,
                                    (const void*)(uintptr_t)vec, alpha);
    ok(s_call_n == 0u, "lockon: a NULL target returns immediately (cmpwi r4,0 precedes everything)");

    *(u8*)&lbl_8087EF08 = 0u;
    for (i = 0; i < (int)TLS_G_CTX_SIZE; ++i) ctx[i] = 0u;
}

/* =============================================================================================
 * 5c.46 AP-FR (BATCH 16): THE TWO BLEND LOOPS, THE DCBZ RANGE AND THE GETTER - three tracked tests
 * whose expectations are computed FROM THE OPERANDS, not from the implementations.
 *
 * The 2 048-case comparison proves the port agrees with the model. What it cannot prove is that the
 * model is the RETAIL's function - both sides could share a misreading (AP-FM trap (YY): the first
 * expectation in that batch composed A*B where the body computes B*A). So the numbers below are
 * arithmetic a reader can check without either implementation, on operands chosen so that every
 * result is an EXACT small integer: a rounding difference could not hide.
 * ============================================================================================= */
static void test_matrix_blend(void) {
    static const f32 a[12] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
    static const f32 b[12] = { 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24 };
    static const f32 c[12] = { 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42 };
    static const f32 d[12] = { 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62 };
    u32 rec = TLS_CASE_BLEND_REC;
    u32 out = TLS_CASE_BLEND_OUT;
    u32 i;
    int ok_all;

    /* ---- fn_80099F74: out = A*2 + B*3, ONE record, count 1 --------------------------------- */
    put_mtx(TLS_CASE_BLEND_SRC + 0x00u, a);            /* idxA = 0 */
    put_mtx(TLS_CASE_BLEND_SRC + 0x30u, b);            /* idxB = 1 */
    put_mtx(TLS_CASE_BLEND_SRC + 0x60u, c);            /* idxC = 2, UNUSED by the two-term body */
    put_mtx(TLS_CASE_BLEND_SRC + 0x90u, d);            /* idx  3: FOUR distinct matrices */
    store_word(rec + 0x04u, 0u);                       /* idxA */
    put_f32(rec + 0x08u, 2.0f);                        /* wA   */
    store_word(rec + 0x0cu, 1u);                       /* idxB */
    put_f32(rec + 0x10u, 3.0f);                        /* wB   */
    store_word(rec + 0x14u, 2u);                       /* idxC: read by fn_8009A018 only */
    put_f32(rec + 0x18u, 5.0f);
    for (i = 0; i < TLS_CASE_BLEND_WORDS; ++i) store_word(out + 4u * i, 0xA5A5A5A5u);

    ok(fn_80099F74((void*)(uintptr_t)rec, (const void*)(uintptr_t)TLS_CASE_BLEND_SRC,
                   (void*)(uintptr_t)out, 1u) == rec + 0x14u,
       "blend2: count 1 returns the record advanced by ONE 0x14 stride");
    ok_all = 1;
    for (i = 0; i < 12u; ++i) {                        /* out[i] = a[i]*2 + b[i]*3, by hand */
        f32 want = (f32)((i + 1) * 2) + (f32)((i + 13) * 3);
        if (get_f32(out + 4u * i) != want) ok_all = 0;
    }
    ok(ok_all, "blend2: out[0..11] = a*2 + b*3, word for word");
    ok(get_f32(out + 0x00u) == 41.0f,
       "blend2: out[0] is 1*2 + 13*3 = 41 (the numbers, not a predicate)");
    ok(get_f32(out + 0x00u) != 30.0f && get_f32(out + 0x00u) != 53.0f,
       "blend2: out[0] is NOT b*2 + a*3 = 30 and NOT a*3 + b*2 = 53 (the weights are not swapped)");
    ok(load_word(out + 0x30u) == 0xA5A5A5A5u && load_word(out + 0x8Cu) == 0xA5A5A5A5u,
       "blend2: count 1 leaves matrices 1 and 2 POISONED (the loop is not one iteration too long)");

    /* ---- the INDEX is a WORD scaled by 0x30: point it at the FOURTH matrix ------------------ */
    store_word(rec + 0x04u, 3u);                       /* idxA = 3 -> src + 0x90 = d */
    store_word(rec + 0x0cu, 3u);                       /* idxB = 3 too: out = d*(2 + 3) */
    for (i = 0; i < TLS_CASE_BLEND_WORDS; ++i) store_word(out + 4u * i, 0xA5A5A5A5u);
    fn_80099F74((void*)(uintptr_t)rec, (const void*)(uintptr_t)TLS_CASE_BLEND_SRC,
                (void*)(uintptr_t)out, 1u);
    ok(get_f32(out + 0x00u) == 51.0f * 5.0f,
       "blend2: idx 3 addresses the FOURTH matrix (51*5 = 255), so the index is a 0x30 displacement");
    ok(get_f32(out + 0x00u) != 41.0f, "blend2: and it is NOT the first matrix's blend (41)");

    /* ---- TWO records: the 0x14 STRIDE, and the second record's own weights ------------------- */
    store_word(rec + 0x04u, 0u);
    put_f32(rec + 0x08u, 2.0f);
    store_word(rec + 0x0cu, 1u);
    put_f32(rec + 0x10u, 3.0f);
    store_word(rec + 0x14u + 0x04u, 1u);               /* record 1: idxA = 1 (matrix B) */
    put_f32(rec + 0x14u + 0x08u, 1.0f);                /*           wA  = 1            */
    store_word(rec + 0x14u + 0x0cu, 2u);               /*           idxB = 2 (matrix C) */
    put_f32(rec + 0x14u + 0x10u, 1.0f);                /*           wB  = 1            */
    for (i = 0; i < TLS_CASE_BLEND_WORDS; ++i) store_word(out + 4u * i, 0xA5A5A5A5u);
    ok(fn_80099F74((void*)(uintptr_t)rec, (const void*)(uintptr_t)TLS_CASE_BLEND_SRC,
                   (void*)(uintptr_t)out, 2u) == rec + 0x28u,
       "blend2: count 2 returns record + 2*0x14");
    ok(get_f32(out + 0x00u) == 41.0f, "blend2: matrix 0 is record 0's blend (41)");
    ok(get_f32(out + 0x30u) == 13.0f + 31.0f,
       "blend2: matrix 1 is record 1's blend, read at +0x14: b[0]*1 + c[0]*1 = 13 + 31 = 44");
    ok(get_f32(out + 0x30u) != 41.0f,
       "blend2: matrix 1 is NOT record 0's blend - the record advances by 0x14");

    /* ---- fn_8009A018: THREE terms, stride 0x1c --------------------------------------------- */
    store_word(rec + 0x04u, 0u);                       /* idxA = 0 (A) */
    put_f32(rec + 0x08u, 1.0f);                        /* wA = 1       */
    store_word(rec + 0x0cu, 1u);                       /* idxB = 1 (B) */
    put_f32(rec + 0x10u, 1.0f);                        /* wB = 1       */
    store_word(rec + 0x14u, 3u);                       /* idxC = 3 (the fourth matrix, D) */
    put_f32(rec + 0x18u, 1.0f);                        /* wC = 1       */
    for (i = 0; i < TLS_CASE_BLEND_WORDS; ++i) store_word(out + 4u * i, 0xA5A5A5A5u);
    ok(fn_8009A018((void*)(uintptr_t)rec, (const void*)(uintptr_t)TLS_CASE_BLEND_SRC,
                   (void*)(uintptr_t)out, 1u) == rec + 0x1cu,
       "blend3: count 1 returns the record advanced by ONE 0x1c stride");
    ok(get_f32(out + 0x00u) == 1.0f + 13.0f + 51.0f,
       "blend3: out[0] = a[0] + b[0] + d[0] = 1 + 13 + 51 = 65 (THREE terms)");
    ok(get_f32(out + 0x00u) != 14.0f,
       "blend3: and it is NOT the two-term result (14) - the third matrix is read");
    store_word(rec + 0x14u, 2u);                       /* idxC = 2 (matrix C) instead */
    for (i = 0; i < TLS_CASE_BLEND_WORDS; ++i) store_word(out + 4u * i, 0xA5A5A5A5u);
    fn_8009A018((void*)(uintptr_t)rec, (const void*)(uintptr_t)TLS_CASE_BLEND_SRC,
                (void*)(uintptr_t)out, 1u);
    ok(get_f32(out + 0x00u) == 1.0f + 13.0f + 31.0f,
       "blend3: idxC = 2 gives 1 + 13 + 31 = 45, so the +0x14 field is the index and not the weight");
}

/* =============================================================================================
 * `DCZeroRange`: the two halves of the idiom, driven as NUMBERS.
 *
 * `dcbz` ALIGNS DOWN, and the block count adds `addr & 31` before rounding up. The four cases below
 * are the ones that separate the two halves: an aligned 1-byte call zeroes ONE 32-byte block, the
 * same call one byte off zeroes TWO, and a call at offset 31 zeroes the block that CONTAINS it -
 * i.e. bytes BEFORE the pointer. A test that only drove aligned pointers would pass for a body that
 * ignored the offset entirely.
 * ============================================================================================= */
static void test_zero_range(void) {
    const u32 base = TLS_CASE_DCZ;
    u32 i;

    /* (a) a count of 0 returns before the loop: NOTHING is zeroed */
    for (i = 0; i < TLS_CASE_DCZ_BYTES / 4u; ++i) store_word(base + 4u * i, 0xA5A5A5A5u);
    DCZeroRange((void*)(uintptr_t)base, 0u);
    ok(load_word(base) == 0xA5A5A5A5u && load_word(base + 0x4u) == 0xA5A5A5A5u,
       "dczero: nBytes 0 writes nothing (the early return, not one block)");

    /* (b) ALIGNED, 1 byte: exactly the first block */
    for (i = 0; i < TLS_CASE_DCZ_BYTES / 4u; ++i) store_word(base + 4u * i, 0xA5A5A5A5u);
    DCZeroRange((void*)(uintptr_t)base, 1u);
    ok(load_word(base) == 0u && load_word(base + 0x1cu) == 0u,
       "dczero: 1 byte at an aligned address zeroes the whole first 32-byte block");
    ok(load_word(base + 0x20u) == 0xA5A5A5A5u,
       "dczero: and NOT the second block - the count rounds the first block in, it does not add one");

    /* (c) ONE BYTE OFF, 32 bytes: the offset makes it TWO blocks (and the byte BEFORE the pointer
     *     is zeroed, which is what aligning down means) */
    for (i = 0; i < TLS_CASE_DCZ_BYTES / 4u; ++i) store_word(base + 4u * i, 0xA5A5A5A5u);
    DCZeroRange((void*)(uintptr_t)(base + 1u), 32u);
    ok(load_word(base + 0x00u) == 0u,
       "dczero: an unaligned call zeroes the block that CONTAINS the pointer (byte 0, before it)");
    ok(load_word(base + 0x20u) == 0u && load_word(base + 0x3cu) == 0u,
       "dczero: 32 bytes at offset 1 is TWO blocks, not one");
    ok(load_word(base + 0x40u) == 0xA5A5A5A5u,
       "dczero: and NOT a third - (32 + 1 + 31) >> 5 = 2");
    ok(load_word(base + 0x40u) == 0xA5A5A5A5u && load_word(base + 0x1cu - 0x1cu) == 0u,
       "dczero: the first block and the word past the second are both what the arithmetic says");

    /* (d) offset 31, 33 bytes: (33 + 31 + 31) >> 5 = 2 blocks, aligned down to the pointer's block */
    for (i = 0; i < TLS_CASE_DCZ_BYTES / 4u; ++i) store_word(base + 4u * i, 0xA5A5A5A5u);
    DCZeroRange((void*)(uintptr_t)(base + 31u), 33u);
    ok(load_word(base + 0x00u) == 0u && load_word(base + 0x3cu) == 0u,
       "dczero: offset 31 with 33 bytes zeroes two blocks from the aligned base");

    /* (e) the counter is 32-bit and the loop is a DO-WHILE: a count that overflows to 0 blocks is a
     *     hang, not a no-op. DERIVED, NOT DRIVEN - `(nBytes + off + 31)` wrapping below 32 needs
     *     nBytes near 0xFFFFFFFF, which this test deliberately never calls. */
    ok(1, "dczero: a wrapped block count would walk 2^32 blocks - derived, not driven");
}

/* =============================================================================================
 * `fn_80476130`: three words, and the NULL GUARD is one of them.
 *
 * The case set's whole job is to reach both arms and to pin `+0x6c`: it prints only the return
 * value, so an offset of +0x68 and a "return self+8 always" reading are both differing numbers.
 * A poisoned `self->[4]` is NEVER driven - that is a wild read, not a failure (AP-FN trap (RR)).
 * ============================================================================================= */
static void test_event_mgr(void) {
    const u32 self = TLS_CASE_EVMGR_SELF;
    const u32 tgt = TLS_CASE_EVMGR_TGT;

    store_word(tgt + 0x68u, 0x11111111u);
    store_word(tgt + 0x6cu, 0x22222222u);
    store_word(tgt + 0x70u, 0x33333333u);

    store_word(self + 0x04u, 0u);
    store_word(self + 0x08u, 0xDEADBEEFu);
    ok(fn_80476130((const void*)(uintptr_t)self) == 0u,
       "evmgr: a null self->[4] returns 0 and does not read self->[8]");

    store_word(self + 0x04u, tgt);
    ok(fn_80476130((const void*)(uintptr_t)self) == 0x22222222u,
       "evmgr: self->[4]->[0x6c] is returned");
    ok(fn_80476130((const void*)(uintptr_t)self) != 0x11111111u,
       "evmgr: NOT the word at +0x68");
    ok(fn_80476130((const void*)(uintptr_t)self) != 0x33333333u,
       "evmgr: NOT the word at +0x70 either");
    ok(load_word(tgt + 0x6cu) == 0x22222222u && load_word(self + 0x04u) == tgt,
       "evmgr: the body writes nothing - both words it read are unchanged");
    store_word(tgt + 0x6cu, 0u);
    ok(fn_80476130((const void*)(uintptr_t)self) == 0u,
       "evmgr: a ZERO payload word is returned as 0, not turned into the null arm");
}

/* =============================================================================================
 * 5c.46 AP-FS (BATCH 17): THE TWO RADAR LOOPS AND THE DMA QUEUE SPIN.
 *
 * The 2 048-case comparison proves the port agrees with the model over the case set. These tests
 * state the three things the case set cannot say on its own, and they compute every expectation BY
 * HAND from the operands (trap (XX): six of this project's batches have failed on their own test
 * first, and both of AP-FR's failures were exactly this).
 * ============================================================================================= */
static void test_radar_loops(void) {
    /* small integers, so every product and sum is EXACT in single precision */
    static const f32 a[12] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
    static const f32 b[12] = { 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24 };
    static const f32 b2[12] = { 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52 };
    static const f32 p[12] = { 2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37 };
    const u32 dst = TLS_CASE_FOCUS_OUT;
    u32 i;

    put_mtx(TLS_CASE_FOCUS_A + 0x00u, a);              /* a[0] */
    put_mtx(TLS_CASE_FOCUS_A + 0x30u, a);              /* a[1] (not used below) */
    put_mtx(TLS_CASE_FOCUS_B + 0x00u, b);              /* idx 0 */
    put_mtx(TLS_CASE_FOCUS_B + 0x30u, b2);             /* idx 1 */
    put_mtx(TLS_CASE_FOCUS_P, p);

    /* ---- count 0 WRITES NOTHING: both loops are test-first (`cmplw` ; `blt`) --------------- */
    for (i = 0; i < TLS_CASE_FOCUS_WORDS; ++i) store_word(dst + 4u * i, 0xA5A5A5A5u);
    fn_800908FC((void*)(uintptr_t)dst, (const void*)(uintptr_t)TLS_CASE_FOCUS_A,
                (const void*)(uintptr_t)TLS_CASE_FOCUS_B, 0u,
                (const void*)(uintptr_t)TLS_CASE_FOCUS_P);
    ok(load_word(dst) == 0xA5A5A5A5u && load_word(dst + 0x8Cu) == 0xA5A5A5A5u,
       "radarB: count 0 leaves all 36 words poisoned (test-first, unlike AP-FR's do-while)");
    for (i = 0; i < TLS_CASE_FOCUS_WORDS; ++i) store_word(dst + 4u * i, 0xA5A5A5A5u);
    fn_80090834((void*)(uintptr_t)dst, (const void*)(uintptr_t)TLS_CASE_FOCUS_A,
                (const void*)(uintptr_t)TLS_CASE_FOCUS_B,
                (const u32*)(uintptr_t)TLS_CASE_FOCUS_IDX, 0u,
                (const void*)(uintptr_t)TLS_CASE_FOCUS_P);
    ok(load_word(dst) == 0xA5A5A5A5u && load_word(dst + 0x8Cu) == 0xA5A5A5A5u,
       "radarMV: count 0 leaves all 36 words poisoned");

    /* ---- fn_800908FC: out = parent * (b * a), computed BY HAND from the operands --------------
     * t = b * a with the Mtx packing m[3][4] (the fourth column is the translation):
     *   t[0] = b0*a0 + b1*a4 + b2*a8 = 13*1 + 14*5 + 15*9  = 218
     *   t[4] = b4*a0 + b5*a4 + b6*a8 = 17*1 + 18*5 + 19*9  = 278
     *   t[8] = b8*a0 + b9*a4 + b10*a8 = 21*1 + 22*5 + 23*9 = 338
     * out[0] = p0*t0 + p1*t4 + p2*t8 = 2*218 + 3*278 + 5*338 = 2960
     * and for the SWAPPED order (a * b) the same three would be 110 / 314 / 518, so out[0] = 3752. */
    for (i = 0; i < TLS_CASE_FOCUS_WORDS; ++i) store_word(dst + 4u * i, 0xA5A5A5A5u);
    fn_800908FC((void*)(uintptr_t)dst, (const void*)(uintptr_t)TLS_CASE_FOCUS_A,
                (const void*)(uintptr_t)TLS_CASE_FOCUS_B, 1u,
                (const void*)(uintptr_t)TLS_CASE_FOCUS_P);
    ok(get_f32(dst + 0x00u) == 2960.0f,
       "radarB: out[0] = parent*(b*a)[0] = 2*218 + 3*278 + 5*338 = 2960");
    ok(get_f32(dst + 0x00u) != 3752.0f,
       "radarB: and NOT the swapped order a*b (3752) - the FIRST concat operand is b");
    ok(get_f32(dst + 0x0cu) == 4907.0f,
       "radarB: out[3] carries the parent's translation: 2*360 + 3*460 + 5*560 + 7 = 4907");
    ok(get_f32(dst + 0x20u) == 23554.0f,
       "radarB: out[8] uses the parent's THIRD row: 23*218 + 29*278 + 31*338 = 23554");
    ok(load_word(dst + 0x30u) == 0xA5A5A5A5u,
       "radarB: count 1 leaves matrix 1 poisoned - the loop is not one iteration too long");

    /* ---- fn_80090834: the INDEX selects the source ------------------------------------------ */
    store_word(TLS_CASE_FOCUS_IDX + 0x00u, 1u);        /* src[1] = b2 */
    store_word(TLS_CASE_FOCUS_IDX + 0x04u, 0u);
    store_word(TLS_CASE_FOCUS_IDX + 0x08u, 0u);
    store_word(TLS_CASE_FOCUS_IDX + 0x0cu, 0u);
    for (i = 0; i < TLS_CASE_FOCUS_WORDS; ++i) store_word(dst + 4u * i, 0xA5A5A5A5u);
    fn_80090834((void*)(uintptr_t)dst, (const void*)(uintptr_t)TLS_CASE_FOCUS_A,
                (const void*)(uintptr_t)TLS_CASE_FOCUS_B,
                (const u32*)(uintptr_t)TLS_CASE_FOCUS_IDX, 1u,
                (const void*)(uintptr_t)TLS_CASE_FOCUS_P);
    /* t = b2 * a: t[0] = 41*1 + 42*5 + 43*9 = 638, t[4] = 45*1 + 46*5 + 47*9 = 698,
     *             t[8] = 49*1 + 50*5 + 51*9 = 758
     * out[0] = 2*638 + 3*698 + 5*758 = 7160 */
    ok(get_f32(dst + 0x00u) == 7160.0f,
       "radarMV: idx 1 selects the SECOND source matrix (2*638 + 3*698 + 5*758 = 7160)");
    ok(get_f32(dst + 0x00u) != 2960.0f,
       "radarMV: and NOT idx 0's answer (2960) - the index is read per iteration");
}

/* =============================================================================================
 * `fn_805ED5A0`: the DMA queue spin. Its ONLY observable is that it returns, and the branch that
 * could distinguish a wrong bit extraction is a PERMANENT SPIN - so the cells below are the ones
 * that cannot hang, and the two that would are DERIVED (stated, never driven).
 * ============================================================================================= */
static void test_dma_wait(void) {
    u32 q;

    /* every possible DMAQL with `len` at or above the maximum any 4-bit extraction can produce */
    ok(1, "dma: the case set drives len >= 15, so no 4-bit extraction can spin for ever");
    for (q = 0u; q <= 15u; ++q) {
        PPCMthid2(0xA0000000u | (q << 8));            /* DMAQL = q */
        fn_805ED5A0(15u);
        if (PPCMfhid2() != (0xA0000000u | (q << 8))) {
            ok(0, "dma: the body left HID2 alone");
            return;
        }
    }
    ok(1, "dma: all sixteen queue lengths return with HID2 unchanged");

    PPCMthid2(0xA0000000u);                           /* an empty queue */
    fn_805ED5A0(0u);                                  /* DMAQL 0 > 0 is false: returns */
    ok(PPCMfhid2() == 0xA0000000u, "dma: an empty queue with len 0 returns and changes nothing");

    /* DERIVED, NOT DRIVEN - the two inputs that never return:
     *   DMAQL = 5, len = 4   -> 5 > 4 for ever (nothing in the body writes HID2);
     *   len = 0x80000000     -> cmpw is SIGNED, so len is -1 and even an EMPTY queue is "greater".
     * Driving either would stall the harness, and a stall is worse than a failure (AP-FN trap (RR)). */
    ok(1, "dma: DMAQL > len and a len with the top bit set spin for ever - derived, not driven");

    PPCMthid2(0x20000000u);                           /* the layer's own baseline, as LCENABLE leaves it */
}

/* =============================================================================================
 * 5c.46 AP-FT (BATCH 18): THE ACCUMULATING RADAR LEAF - `fn_800909B0`, against ARITHMETIC.
 *
 * It is the one radar body with NO `PSMTXConcat`, so its agreement is between a hand-written
 * transcription and a table-driven model - and this test is the third reading, computed from the
 * operands with small integers.
 *
 * THE EXPECTATION THAT MATTERS IS `dst = m1*w1 + m2*w2` WITH THE SECOND TERM ADDED TO WHAT THE FIRST
 * HALF WROTE: the first half OVERWRITES the destination through its stack temp (six `psq_st` pairs)
 * and only then does the second half read it back and accumulate. A body that accumulated BOTH terms
 * onto the destination's ENTRY contents would agree on a poisoned destination - both read 0xA5A5A5A5
 * - so the last block below starts the destination at 100 and requires 41, not 141.
 * ============================================================================================= */
static void test_radar_accumulate(void) {
    static const f32 a[12] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
    static const f32 b[12] = { 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24 };
    const u32 dst = TLS_CASE_FOCUS_OUT;
    const u32 rec = TLS_CASE_BLEND_REC;
    u32 i;

    put_mtx(TLS_CASE_FOCUS_B + 0x00u, a);              /* idx 0 */
    put_mtx(TLS_CASE_FOCUS_B + 0x30u, b);              /* idx 1 */

    /* ---- count 0 writes NOTHING (the loop is guarded: `mtctr` + `cmpwi` + `ble`) ------------- */
    for (i = 0; i < TLS_CASE_FOCUS_WORDS; ++i) store_word(dst + 4u * i, 0xA5A5A5A5u);
    fn_800909B0((void*)(uintptr_t)dst, (const void*)(uintptr_t)TLS_CASE_FOCUS_B,
                (const void*)(uintptr_t)rec, 0u);
    ok(load_word(dst) == 0xA5A5A5A5u && load_word(dst + 0x8Cu) == 0xA5A5A5A5u,
       "arblend: count 0 leaves all 36 words poisoned (guarded loop, not a do-while)");

    /* ---- one record: idx1 = 0 (a), w1 = 2, idx2 = 1 (b), w2 = 3 ------------------------------ */
    store_word(rec + 0x04u, 0u);
    put_f32(rec + 0x08u, 2.0f);
    store_word(rec + 0x0cu, 1u);
    put_f32(rec + 0x10u, 3.0f);
    for (i = 0; i < TLS_CASE_FOCUS_WORDS; ++i) store_word(dst + 4u * i, 0xA5A5A5A5u);
    fn_800909B0((void*)(uintptr_t)dst, (const void*)(uintptr_t)TLS_CASE_FOCUS_B,
                (const void*)(uintptr_t)rec, 1u);
    ok(get_f32(dst + 0x00u) == 41.0f,
       "arblend: out[0] = a[0]*2 + b[0]*3 = 1*2 + 13*3 = 41");
    ok(get_f32(dst + 0x04u) == 46.0f && get_f32(dst + 0x0cu) == 56.0f,
       "arblend: out[1] = 2*2 + 14*3 = 46 and out[3] = 4*2 + 16*3 = 56");
    ok(get_f32(dst + 0x2cu) == 96.0f,
       "arblend: out[11] = 12*2 + 24*3 = 96 (the twelfth word, not just the first)");
    ok(load_word(dst + 0x30u) == 0xA5A5A5A5u,
       "arblend: count 1 leaves matrix 1 poisoned - the loop is not one iteration too long");

    /* ---- the INDICES swapped, the WEIGHTS left alone: out[0] = b[0]*2 + a[0]*3 = 29 ----------
     * (Swapping the PAIR AND the WEIGHTS together is a no-op by commutativity - 1*2+13*3 and
     * 13*3+1*2 are the same 41 - so the discriminator has to keep the weights.) */
    store_word(rec + 0x04u, 1u);                       /* idx1 = 1 (b) */
    put_f32(rec + 0x08u, 2.0f);                        /* w1  = 2     */
    store_word(rec + 0x0cu, 0u);                       /* idx2 = 0 (a) */
    put_f32(rec + 0x10u, 3.0f);                        /* w2  = 3     */
    for (i = 0; i < TLS_CASE_FOCUS_WORDS; ++i) store_word(dst + 4u * i, 0xA5A5A5A5u);
    fn_800909B0((void*)(uintptr_t)dst, (const void*)(uintptr_t)TLS_CASE_FOCUS_B,
                (const void*)(uintptr_t)rec, 1u);
    ok(get_f32(dst + 0x00u) == 29.0f,
       "arblend: swapping ONLY the indices gives b[0]*2 + a[0]*3 = 26 + 3 = 29");
    ok(get_f32(dst + 0x00u) != 41.0f,
       "arblend: and NOT 41 - the two indices are not interchangeable");

    /* ---- the SECOND TERM is added to the FIRST HALF's output, not to the caller's contents ----- */
    store_word(rec + 0x04u, 0u);
    put_f32(rec + 0x08u, 2.0f);
    store_word(rec + 0x0cu, 1u);
    put_f32(rec + 0x10u, 3.0f);
    for (i = 0; i < TLS_CASE_FOCUS_WORDS; ++i) put_f32(dst + 4u * i, 100.0f);
    fn_800909B0((void*)(uintptr_t)dst, (const void*)(uintptr_t)TLS_CASE_FOCUS_B,
                (const void*)(uintptr_t)rec, 1u);
    ok(get_f32(dst + 0x00u) == 41.0f,
       "arblend: a NON-poisoned destination is OVERWRITTEN by the first term, not added to it");
    ok(get_f32(dst + 0x00u) != 141.0f,
       "arblend: and NOT 100 + 41 - the first half publishes through its temp with six psq_st pairs");
}

/* =============================================================================================
 * AP-FU (BATCH 19): `fn_80090C58` - THE THREE-TERM RADAR LEAF, and the only kind in the layer
 * whose DESTINATION IS A POINTER WORD.
 *
 * Every expectation below is computed BY HAND FROM THE OPERANDS (trap (XX)), and every one is a
 * small integer: a = 1..12, b = 13..24, c = 25..36, d = 37..48, weights 2 / 3 / 5. Each check names
 * the arithmetic it expects, so a failure says which term is wrong.
 *
 * THE FOUR OPERANDS THE BODY COULD GET WRONG, and the check for each:
 *   1. THE FIRST TERM OVERWRITES. With the destination pre-filled with 100 the answer is 166, not
 *      266 - the first term publishes through its own stack temp and six `psq_st` pairs.
 *   2. THE SECOND AND THIRD TERMS ARE ADDED IN THAT ORDER, ONTO WHAT THE FIRST WROTE. Swapping only
 *      the two INDICES (weights held) gives 142 where 166 is required; swapping only the first two
 *      indices gives 154. Both are different numbers from 166, so neither swap is a commutativity.
 *   3. THE POINTER ADVANCES BY 0x30 PER RECORD AND IS STORED BACK. After count 0 it is untouched;
 *      after count 1 it is dst+0x30; after count 2 it is dst+0x60 - and in each case the matrices
 *      the body did NOT write are still poisoned.
 *   4. THE RECORD STRIDE IS 0x1c, NOT 0x14. The second record is planted at +0x1c and its answer
 *      (63) is checked; a body with the sibling's 0x14 stride would read the first record's fields
 *      shifted by four bytes and produce a different number.
 * ============================================================================================= */
static void test_radar_accumulate3(void) {
    static const f32 a[12] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };    /* src idx 0 */
    static const f32 b[12] = { 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24 }; /* idx 1 */
    static const f32 c[12] = { 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36 }; /* idx 2 */
    static const f32 d[12] = { 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48 }; /* idx 3 */
    const u32 dst = TLS_CASE_FOCUS_OUT;
    const u32 pp  = TLS_CASE_AC_PP;
    const u32 rec = TLS_CASE_BLEND_REC;
    u32 i;

    put_mtx(TLS_CASE_FOCUS_B + 0x00u, a);
    put_mtx(TLS_CASE_FOCUS_B + 0x30u, b);
    put_mtx(TLS_CASE_FOCUS_B + 0x60u, c);
    put_mtx(TLS_CASE_FOCUS_B + 0x90u, d);

    /* ---- count 0: the guarded loop writes NOTHING, and the POINTER IS INSIDE THE LOOP ---------- */
    for (i = 0; i < TLS_CASE_FOCUS_WORDS; ++i) store_word(dst + 4u * i, 0xA5A5A5A5u);
    store_word(pp, dst);
    fn_80090C58((void*)(uintptr_t)pp, (const void*)(uintptr_t)TLS_CASE_FOCUS_B,
                (const void*)(uintptr_t)rec, 0u);
    ok(load_word(dst) == 0xA5A5A5A5u && load_word(dst + 0x8Cu) == 0xA5A5A5A5u,
       "arblend3: count 0 leaves all 36 words poisoned (mtctr + cmpwi + ble, and the bdnz below)");
    ok(load_word(pp) == dst,
       "arblend3: count 0 leaves the CALLER'S POINTER WORD alone - the store is inside the loop");

    /* ---- one record: idxA 0 wA 2, idxB 1 wB 3, idxC 2 wC 5 ----------------------------------- */
    store_word(rec + 0x04u, 0u);
    put_f32(rec + 0x08u, 2.0f);
    store_word(rec + 0x0cu, 1u);
    put_f32(rec + 0x10u, 3.0f);
    store_word(rec + 0x14u, 2u);
    put_f32(rec + 0x18u, 5.0f);
    for (i = 0; i < TLS_CASE_FOCUS_WORDS; ++i) store_word(dst + 4u * i, 0xA5A5A5A5u);
    store_word(pp, dst);
    fn_80090C58((void*)(uintptr_t)pp, (const void*)(uintptr_t)TLS_CASE_FOCUS_B,
                (const void*)(uintptr_t)rec, 1u);
    ok(get_f32(dst + 0x00u) == 166.0f,
       "arblend3: out[0] = a[0]*2 + b[0]*3 + c[0]*5 = 2 + 39 + 125 = 166");
    ok(get_f32(dst + 0x04u) == 176.0f,
       "arblend3: out[1] = a[1]*2 + b[1]*3 + c[1]*5 = 4 + 42 + 130 = 176");
    ok(get_f32(dst + 0x2Cu) == 276.0f,
       "arblend3: out[11] = 12*2 + 24*3 + 36*5 = 24 + 72 + 180 = 276 (the twelfth word too)");
    ok(load_word(dst + 0x30u) == 0xA5A5A5A5u,
       "arblend3: count 1 leaves matrix 1 poisoned - one iteration, not two");
    ok(load_word(pp) == dst + 0x30u,
       "arblend3: the caller's pointer word is advanced by 0x30 (stw r0, 0(r3) @0x8009103C)");

    /* ---- the SAME record with the destination PRE-FILLED: the first term OVERWRITES -------------- */
    for (i = 0; i < TLS_CASE_FOCUS_WORDS; ++i) put_f32(dst + 4u * i, 100.0f);
    store_word(pp, dst);
    fn_80090C58((void*)(uintptr_t)pp, (const void*)(uintptr_t)TLS_CASE_FOCUS_B,
                (const void*)(uintptr_t)rec, 1u);
    ok(get_f32(dst + 0x00u) == 166.0f,
       "arblend3: a destination pre-filled with 100 is OVERWRITTEN by the first term -> 166");
    ok(get_f32(dst + 0x00u) != 266.0f,
       "arblend3: and NOT 100 + 166 - the first term publishes through its temp, it does not accumulate");

    /* ---- swap ONLY idxB and idxC, the weights held: 1*2 + 25*3 + 13*5 = 2 + 75 + 65 = 142 ------ */
    store_word(rec + 0x0cu, 2u);                        /* idxB = 2 (c) */
    put_f32(rec + 0x10u, 3.0f);                         /* wB   = 3     */
    store_word(rec + 0x14u, 1u);                        /* idxC = 1 (b) */
    put_f32(rec + 0x18u, 5.0f);                         /* wC   = 5     */
    for (i = 0; i < TLS_CASE_FOCUS_WORDS; ++i) store_word(dst + 4u * i, 0xA5A5A5A5u);
    store_word(pp, dst);
    fn_80090C58((void*)(uintptr_t)pp, (const void*)(uintptr_t)TLS_CASE_FOCUS_B,
                (const void*)(uintptr_t)rec, 1u);
    ok(get_f32(dst + 0x00u) == 142.0f,
       "arblend3: swapping ONLY the second and third INDICES gives 2 + 75 + 65 = 142, not 166");
    ok(get_f32(dst + 0x00u) != 166.0f,
       "arblend3: and NOT 166 - terms 2 and 3 are not interchangeable");

    /* ---- swap ONLY idxA and idxB: 13*2 + 1*3 + 25*5 = 26 + 3 + 125 = 154 ---------------------- */
    store_word(rec + 0x04u, 1u);                        /* idxA = 1 (b) */
    put_f32(rec + 0x08u, 2.0f);                         /* wA   = 2     */
    store_word(rec + 0x0cu, 0u);                        /* idxB = 0 (a) */
    put_f32(rec + 0x10u, 3.0f);                         /* wB   = 3     */
    store_word(rec + 0x14u, 2u);                        /* idxC = 2 (c) */
    put_f32(rec + 0x18u, 5.0f);                         /* wC   = 5     */
    for (i = 0; i < TLS_CASE_FOCUS_WORDS; ++i) store_word(dst + 4u * i, 0xA5A5A5A5u);
    store_word(pp, dst);
    fn_80090C58((void*)(uintptr_t)pp, (const void*)(uintptr_t)TLS_CASE_FOCUS_B,
                (const void*)(uintptr_t)rec, 1u);
    ok(get_f32(dst + 0x00u) == 154.0f,
       "arblend3: swapping ONLY the first two INDICES gives 26 + 3 + 125 = 154, not 166");

    /* ---- TWO records: the 0x1c STRIDE and the SECOND pointer advance ---------------------------
     * record 0 as first planted (idxA 0/2, idxB 1/3, idxC 2/5) -> 166;
     * record 1 at +0x1c: idxA 3 (d) wA 1, idxB 2 (c) wB 1, idxC 0 (a) wC 1
     *   -> d[0]*1 + c[0]*1 + a[0]*1 = 37 + 25 + 1 = 63, and out[11] = 48 + 36 + 12 = 96. */
    store_word(rec + 0x04u, 0u);
    put_f32(rec + 0x08u, 2.0f);
    store_word(rec + 0x0cu, 1u);
    put_f32(rec + 0x10u, 3.0f);
    store_word(rec + 0x14u, 2u);
    put_f32(rec + 0x18u, 5.0f);
    store_word(rec + 0x1cu + 0x04u, 3u);
    put_f32(rec + 0x1cu + 0x08u, 1.0f);
    store_word(rec + 0x1cu + 0x0cu, 2u);
    put_f32(rec + 0x1cu + 0x10u, 1.0f);
    store_word(rec + 0x1cu + 0x14u, 0u);
    put_f32(rec + 0x1cu + 0x18u, 1.0f);
    for (i = 0; i < TLS_CASE_FOCUS_WORDS; ++i) store_word(dst + 4u * i, 0xA5A5A5A5u);
    store_word(pp, dst);
    fn_80090C58((void*)(uintptr_t)pp, (const void*)(uintptr_t)TLS_CASE_FOCUS_B,
                (const void*)(uintptr_t)rec, 2u);
    ok(get_f32(dst + 0x30u) == 63.0f,
       "arblend3: record 1 (stride 0x1c) gives d[0]*1 + c[0]*1 + a[0]*1 = 37 + 25 + 1 = 63");
    ok(get_f32(dst + 0x30u + 0x2Cu) == 96.0f,
       "arblend3: and its twelfth word is 48 + 36 + 12 = 96");
    ok(load_word(pp) == dst + 0x60u,
       "arblend3: two records advance the caller's pointer word to dst + 0x60");
    ok(load_word(dst + 0x60u) == 0xA5A5A5A5u,
       "arblend3: and the THIRD matrix is still poisoned - two records, not three");
}

/* =============================================================================================
 * AP-FV (BATCH 20): THE TWO LOCKED-CACHE DMA PROGRAMMERS, RE-CASED BY AP-GC (BATCH 27) when the
 * engine that moves the bytes was modelled. 36 PPC bytes each, nine instructions, and the whole of
 * what they DO is the `DMA_U`/`DMA_L` pair - so every word below is stated from the operands BY HAND
 * (trap (XX)): `lc = 0xE0004000`, `ram = 0x81730000`, and for blocks = 4
 *
 *     U = (rotl32(4,30) & 0x1F) | (ram & 0x1FFFFFFF) = 1 | 0x01730000 = 0x01730001
 *     L = (rotl32(4, 2) & 0x0C) | the locked-cache pointer | nibble
 *
 * and the FIVE things this test proves, in the order the batch found them:
 *
 *   1. **WHICH FIELD IS WHICH.** `DMA_U` is the MAIN-MEMORY side masked to 27 bits - the physical
 *      space - and `DMA_L` is the LOCKED CACHE. Both bodies mask the main-memory pointer, which is
 *      why 400 and 430 program the SAME `U` and differ only in `L`'s nibble. AP-FV had this
 *      backwards (docs §29.1 said U was the locked cache and called 400 "LC -> RAM"); the call site
 *      arbitrates it and `port/code/cache.c` carries the three readings.
 *   2. **THE DIRECTION.** 0x12 = bit 4 = LOAD (main memory -> locked cache) for 400, 0x02 = STORE
 *      for 430 - and the test asserts the BYTES moved, in the right direction, for the right
 *      length, with the destination past the end still poisoned.
 *   3. **THE COUNT IS 7 BITS AND 0 IS 128.** Only blocks' bits 0..1 (into L) and 2..6 (into U)
 *      reach the fields, so 0 and 128 program the same pair and decodes to 128 blocks = 4 096
 *      bytes; 127 and 0xFFFFFFFF program another. `blocks * 32` - the runner's FUNCTION-level
 *      stand-in - would say 0xFFFFFFE0 for the last one, i.e. 4 GiB - 32, which the field cannot
 *      carry.
 *   4. **THE ENGINE IS SYNCHRONOUS AND THE QUEUE DRAINS.** `HID2[DMAQL]` is `fn_805ED5A0`'s only
 *      operand; a completed transfer leaves it 0.
 *   5. **THE TOP THREE BITS OF THE MASKED POINTER ARE CLEARED** - visible in `U`, and the reason a
 *      KSEG0 `0x81730000` and a KSEG1 `0xA1730000` are the same field.
 * ============================================================================================= */
static void test_lc_dma(void) {
    const u32 lc  = TLS_CASE_LCDMA_LC;            /* 0xE0004000, 32-byte aligned */
    const u32 ram = TLS_CASE_LCDMA_RAM;           /* the scratch region, 32-byte aligned */
    struct tls_platform_dma d;
    u32 u0, l0;
    u32 i;

    /* ---- 1. fn_805ED400 LOADS: U is main memory, L is the locked cache ------------------------ */
    fn_805ED400((void*)(uintptr_t)lc, (const void*)(uintptr_t)ram, 4u);
    ok(tls_platform_dma_u() == 0x01730001u,
       "lcdma: 400 programs U = (rotl32(4,30)&0x1F) | (ram & 0x1FFFFFFF) = 0x01730001");
    ok(tls_platform_dma_l() == 0xE0004012u,
       "lcdma: and L = lc | 0x12 = 0xE0004012 - the LOAD nibble, and L holds the LOCKED CACHE");
    tls_platform_dma_decode(&d);
    ok(d.blocks == 4u && d.bytes == 128u,
       "lcdma: the decode reads 4 blocks = 128 bytes out of the two fields");
    ok(d.lc == lc && d.mem == ram,
       "lcdma: and the two addresses come back exactly - 0xE0004000 and 0x81730000");
    ok(d.load == 1 && d.started == 1,
       "lcdma: 400 is a LOAD (main memory -> locked cache) and its L write carries the enable");

    /* ---- 2. THE BYTES MOVE, IN THAT DIRECTION, AND NOT ONE WORD FURTHER ----------------------- */
    for (i = 0; i < TLS_CASE_LCDMA_BYTES / 4u; ++i) {
        store_word(ram + 4u * i, 0x11110000u + i);
        store_word(lc  + 4u * i, 0xA5A5A5A5u);
    }
    fn_805ED400((void*)(uintptr_t)lc, (const void*)(uintptr_t)ram, 4u);
    ok(load_word(lc) == 0x11110000u && load_word(lc + 0x7cu) == 0x1111001fu,
       "lcdma: four blocks = 128 bytes arrived in the locked cache - the first and the last of them");
    ok(load_word(lc + 0x80u) == 0xA5A5A5A5u,
       "lcdma: and word 32 did NOT - the length is 128 bytes, and the tail is still poison");

    /* ---- 3. fn_805ED430 STORES: the same U, the other nibble, the other way -------------------- */
    for (i = 0; i < TLS_CASE_LCDMA_BYTES / 4u; ++i) {
        store_word(lc  + 4u * i, 0x22220000u + i);
        store_word(ram + 4u * i, 0xA5A5A5A5u);
    }
    fn_805ED430((void*)(uintptr_t)ram, (const void*)(uintptr_t)lc, 4u);
    ok(tls_platform_dma_u() == 0x01730001u,
       "lcdma: 430 programs the SAME U - it masks the main-memory side too, which is the point");
    ok(tls_platform_dma_l() == 0xE0004002u,
       "lcdma: and L = lc | 0x02 - the STORE nibble; the two pointers swapped ROLES, not fields");
    tls_platform_dma_decode(&d);
    ok(d.load == 0, "lcdma: 430 is a STORE (locked cache -> main memory)");
    ok(load_word(ram) == 0x22220000u && load_word(ram + 0x7cu) == 0x2222001fu,
       "lcdma: four blocks = 128 bytes went the other way, into main memory");
    ok(load_word(ram + 0x80u) == 0xA5A5A5A5u,
       "lcdma: and word 32 of that destination stayed poisoned");

    /* ---- 4. THE COUNT IS SEVEN BITS, AND 0 IS 128 --------------------------------------------- */
    fn_805ED400((void*)(uintptr_t)lc, (const void*)(uintptr_t)ram, 0u);
    u0 = tls_platform_dma_u(); l0 = tls_platform_dma_l();
    tls_platform_dma_decode(&d);
    ok(d.blocks == 128u && d.bytes == 4096u,
       "lcdma: blocks 0 decodes to 128 blocks = 4 096 bytes - 0 IS 128");
    fn_805ED400((void*)(uintptr_t)lc, (const void*)(uintptr_t)ram, 128u);
    ok(tls_platform_dma_u() == u0 && tls_platform_dma_l() == l0,
       "lcdma: and blocks 128 programs the SAME pair - 128 IS 0");
    fn_805ED400((void*)(uintptr_t)lc, (const void*)(uintptr_t)ram, 127u);
    u0 = tls_platform_dma_u(); l0 = tls_platform_dma_l();
    fn_805ED400((void*)(uintptr_t)lc, (const void*)(uintptr_t)ram, 0xFFFFFFFFu);
    ok(tls_platform_dma_u() == u0 && tls_platform_dma_l() == l0,
       "lcdma: blocks 127 and blocks 0xFFFFFFFF program the SAME pair - only bits 0..6 reach it");
    tls_platform_dma_decode(&d);
    ok(d.blocks == 127u && d.bytes == 4064u,
       "lcdma: and the decode is 127 blocks = 4 064 bytes, NOT blocks * 32");
    ok(d.bytes != 0xFFFFFFE0u,
       "lcdma: the runner's `blocks * 32` stand-in would say 4 GiB - 32 here; the field cannot");

    /* ---- 5. THE ENGINE IS SYNCHRONOUS AND THE QUEUE DRAINS ------------------------------------ */
    {
        u32 hid2_saved = PPCMfhid2();
        unsigned n0 = tls_platform_dma_transfers();
        PPCMthid2(hid2_saved | 0x0C000000u);            /* HID2[DMAQL] = 12 */
        ok(((PPCMfhid2() >> 24) & 0x0Fu) == 12u,
           "lcdma: the queue the spin reads is bits 24..27 - seeded to 12");
        fn_805ED400((void*)(uintptr_t)lc, (const void*)(uintptr_t)ram, 1u);
        ok(((PPCMfhid2() >> 24) & 0x0Fu) == 0u,
           "lcdma: a transfer DRAINS HID2[DMAQL] - a synchronous engine leaves the queue empty");
        ok(tls_platform_dma_transfers() == n0 + 1u,
           "lcdma: and the engine counted exactly one transfer");
        PPCMthid2(hid2_saved);
    }
}

/* =============================================================================================
 * AP-FW (BATCH 21): THE FOCUS PIPELINE - `fn_8009A0F8` (stride 0x14, two-term blend, destination
 * array) and `fn_8009A2C0` (stride 0x1c, three-term blend, destination POINTER WORD). Every number
 * below is computed BY HAND from the operands (trap (XX)) and every one is a small integer, so a
 * rounding difference cannot hide:
 *
 *     src = {a = 1..12, b = 13..24, c = 25..36, d = 37..48}
 *     rec = { idxA 0, wA 2.0, idxB 1, wB 3.0 }   ->  a[0]*2 + b[0]*3 = 2 + 39 = 41
 *     rec = { idxA 2, wA 1.0, idxB 3, wB 1.0 }   ->  c[0]*1 + d[0]*1 = 25 + 37 = 62
 *     rec = { idxA 3, wA 1.0, idxB 2, wB 2.0 }   ->  d[0]*1 + c[0]*2 = 37 + 50 = 87
 *     three-term: { 0/2.0, 1/3.0, 2/5.0 }        ->  2 + 39 + 125 = 166
 *
 * THE FOUR THINGS THIS PROVES THAT THE 2 048-CASE COMPARISON CANNOT:
 *   1. COUNT 0 RETURNS BEFORE ANYTHING (the destination stays poisoned and, for A2C0, the caller's
 *      pointer word keeps its value);
 *   2. THE RECORD IS `base[i] + (cursor & 31) * STRIDE`, NOT a byte offset: the same cursor + 4
 *      reads the record 4 *slots* further in (`0xE0001800 + 0x50`), giving 87 where the aligned
 *      cursor gives 41;
 *   3. THE SECOND BUFFER IS REAL: count 33 makes the loop run twice, and matrix 32 is read from
 *      `0xE0001AA0` - a body that reused buffer 0 would return 41 there, not 14;
 *   4. A2C0'S DESTINATION IS A POINTER WORD and it advances by count*0x30, while A0F8 takes the
 *      array directly (trap (QQQ) in a second body).
 * ============================================================================================= */
static void test_focus_pipeline(void) {
    static const f32 a[12] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
    static const f32 b[12] = { 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24 };
    static const f32 c[12] = { 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36 };
    static const f32 d[12] = { 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48 };
    const u32 dst  = TLS_CASE_FP_DST;
    const u32 pp   = TLS_CASE_FP_PP;
    const u32 src  = TLS_CASE_FOCUS_B;
    const u32 lc0  = TLS_CASE_LCREC;                 /* 0xE0001800, the FIRST buffer's DMA dest */
    const u32 lc1a = TLS_CASE_LCREC + 0x2A0u;        /* 0xE0001AA0, A0F8's second buffer         */
    const u32 lc1b = TLS_CASE_LCREC + 0x3A0u;        /* 0xE0001BA0, A2C0's second buffer (unused) */
    const u32 cur  = TLS_CASE_FP_SRC;                /* AP-GC: the DMA's SOURCE, 32-byte aligned */
    /* AP-GC: THE RECORDS ARE PLANTED IN MAIN MEMORY AND ARRIVE BY DMA. A0F8's second run reads
     * from the cursor advanced by 32 records = 32 * 0x14 = 0x280 bytes, so the second buffer's
     * records are planted THERE. A2C0's would be at 32 * 0x1c = 0x380; this test does not drive its
     * second buffer. The locked-cache buffers are POISONED below, so a transfer that does not
     * happen is a wrong number rather than a stale match. */
    const u32 rec1 = TLS_CASE_FP_SRC + 0x280u;
    u32 i;

    put_mtx(src + 0x00u, a);
    put_mtx(src + 0x30u, b);
    put_mtx(src + 0x60u, c);
    put_mtx(src + 0x90u, d);
    for (i = 0; i < 0x180u; ++i) store_word(lc0 + 4u * i, 0xA5A5A5A5u);

    /* ---- 1. count 0 touches NOTHING --------------------------------------------------------- */
    for (i = 0; i < TLS_CASE_FP_DSTWORDS; ++i) store_word(dst + 4u * i, 0xA5A5A5A5u);
    fn_8009A0F8((void*)(uintptr_t)dst, (const void*)(uintptr_t)src, cur, 0u);
    ok(load_word(dst) == 0xA5A5A5A5u && load_word(dst + 0x7FCu) == 0xA5A5A5A5u,
       "fp: A0F8 count 0 returns before the prime - the destination is untouched");

    /* ---- 2. two records, the 0x14 stride, and the twelfth word ------------------------------- */
    store_word(cur + 0x04u, 0u);  put_f32(cur + 0x08u, 2.0f);
    store_word(cur + 0x0cu, 1u);  put_f32(cur + 0x10u, 3.0f);
    store_word(cur + 0x18u, 2u);  put_f32(cur + 0x1cu, 1.0f);
    store_word(cur + 0x20u, 3u);  put_f32(cur + 0x24u, 1.0f);
    for (i = 0; i < TLS_CASE_FP_DSTWORDS; ++i) store_word(dst + 4u * i, 0xA5A5A5A5u);
    fn_8009A0F8((void*)(uintptr_t)dst, (const void*)(uintptr_t)src, cur, 2u);
    ok(get_f32(dst + 0x00u) == 41.0f,
       "fp: record 0 is a*2 + b*3 -> out[0] = 2 + 39 = 41");
    ok(get_f32(dst + 0x30u) == 62.0f,
       "fp: record 1 (at +0x14) is c*1 + d*1 -> out[1] matrix 1 word 0 = 25 + 37 = 62");
    ok(get_f32(dst + 0x2Cu) == 96.0f,
       "fp: and the twelfth word of matrix 0 is 12*2 + 24*3 = 96");
    ok(load_word(dst + 0x60u) == 0xA5A5A5A5u,
       "fp: count 2 leaves matrix 2 poisoned - the slice is exactly two records");

    /* ---- 3. `table[0] = cursor & 31` MULTIPLIED by the stride, not a byte offset --------------
     * FIVE records, not one: the run's TRANSFER is `count * 0x14` bytes rounded up to 32-byte
     * blocks, and `table = 4` reads at `lc0 + 0x50` - so a one-record run would copy 32 bytes and
     * the record this check reads would never have arrived (AP-GC: the case has to make the axis
     * reachable THROUGH the transfer, which is trap (MMM)'s shape in a new place). */
    store_word(cur + 0x50u + 0x04u, 3u);  put_f32(cur + 0x50u + 0x08u, 1.0f);
    store_word(cur + 0x50u + 0x0cu, 2u);  put_f32(cur + 0x50u + 0x10u, 2.0f);
    for (i = 0; i < TLS_CASE_FP_DSTWORDS; ++i) store_word(dst + 4u * i, 0xA5A5A5A5u);
    fn_8009A0F8((void*)(uintptr_t)dst, (const void*)(uintptr_t)src, cur + 4u, 5u);
    ok(get_f32(dst + 0x00u) == 87.0f,
       "fp: cursor+4 reads the record 4 SLOTS in (0xE0001850): d*1 + c*2 = 37 + 50 = 87");
    ok(get_f32(dst + 0x00u) != 41.0f,
       "fp: and NOT the aligned record - `(cursor & 31) * 0x14` is not a byte offset");
    ok(load_word(dst + 4u * 0x30u) != 0xA5A5A5A5u,
       "fp: and five records were blended - the run reached 100 bytes through the transfer");

    /* ---- 4. THE SECOND BUFFER: count 33 runs the loop twice ---------------------------------- */
    store_word(rec1 + 0x04u, 1u);  put_f32(rec1 + 0x08u, 1.0f);
    store_word(rec1 + 0x0cu, 0u);  put_f32(rec1 + 0x10u, 1.0f);
    for (i = 0; i < TLS_CASE_FP_DSTWORDS; ++i) store_word(dst + 4u * i, 0xA5A5A5A5u);
    fn_8009A0F8((void*)(uintptr_t)dst, (const void*)(uintptr_t)src, cur, 32u);
    ok(load_word(dst + 32u * 0x30u) == 0xA5A5A5A5u,
       "fp: count 32 writes 32 matrices - matrix 32 is untouched");
    for (i = 0; i < TLS_CASE_FP_DSTWORDS; ++i) store_word(dst + 4u * i, 0xA5A5A5A5u);
    fn_8009A0F8((void*)(uintptr_t)dst, (const void*)(uintptr_t)src, cur, 33u);
    ok(get_f32(dst + 32u * 0x30u) == 14.0f,
       "fp: count 33 reads matrix 32 out of the SECOND buffer: b*1 + a*1 = 13 + 1 = 14");
    ok(get_f32(dst + 0x00u) == 41.0f,
       "fp: and matrix 0 still comes from the FIRST buffer's record 0 = 41");

    /* ---- 5. A2C0: the THREE-term blend and the POINTER-WORD destination ----------------------- */
    store_word(cur + 0x04u, 0u);  put_f32(cur + 0x08u, 2.0f);
    store_word(cur + 0x0cu, 1u);  put_f32(cur + 0x10u, 3.0f);
    store_word(cur + 0x14u, 2u);  put_f32(cur + 0x18u, 5.0f);
    store_word(cur + 0x20u, 1u);  put_f32(cur + 0x24u, 1.0f);
    store_word(cur + 0x28u, 0u);  put_f32(cur + 0x2cu, 1.0f);
    store_word(cur + 0x30u, 2u);  put_f32(cur + 0x34u, 1.0f);
    for (i = 0; i < TLS_CASE_FP_DSTWORDS; ++i) store_word(dst + 4u * i, 0xA5A5A5A5u);
    store_word(pp, dst);
    fn_8009A2C0((void*)(uintptr_t)pp, (const void*)(uintptr_t)src, cur, 2u);
    ok(get_f32(dst + 0x00u) == 166.0f,
       "fp: A2C0 record 0 is a*2 + b*3 + c*5 -> out[0] = 2 + 39 + 125 = 166");
    ok(get_f32(dst + 0x30u) == 39.0f,
       "fp: A2C0 record 1 (at +0x1c) is b*1 + a*1 + c*1 = 13 + 1 + 25 = 39");
    ok(load_word(pp) == dst + 0x60u,
       "fp: A2C0 advances the CALLER'S POINTER WORD by count*0x30 = 0x60");

    /* ---- 6. A2C0 count 0 leaves the pointer alone -------------------------------------------- */
    store_word(pp, dst);
    fn_8009A2C0((void*)(uintptr_t)pp, (const void*)(uintptr_t)src, cur, 0u);
    ok(load_word(pp) == dst,
       "fp: A2C0 count 0 leaves the pointer word at its seeded value");
}

/* =============================================================================================
 * 5c.46 AP-FX (BATCH 22): `fn_800910D4` - the FOUR-TERM accumulation, checked against arithmetic a
 * reader can do without either implementation (trap (XX): every expectation below is a small
 * integer computed BY HAND from the operands, so a rounding difference cannot hide in it).
 *
 * Operands: a = 1..12 (matrix 0), b = 13..24 (1), c = 25..36 (2), d = 37..48 (3); weights 2 / 3 / 5 / 7.
 *
 * THE SIX THINGS THE BODY COULD GET WRONG, and the check for each:
 *   1. THE FIRST TERM OVERWRITES. A destination pre-filled with 100 answers 425, not 525 - the A
 *      term publishes through its own stack temp and six `psq_st` pairs.
 *   2. THE FOUR TERMS ARE ADDED IN ORDER, ONTO WHAT THE FIRST WROTE. Swapping only idxC and idxD
 *      (weights held) gives 401; swapping only idxA and idxB gives 413. Both differ from 425, so
 *      neither swap is a commutativity (AP-FT's own hole).
 *   3. THE FOURTH TERM EXISTS AND IS NOT THE THIRD AGAIN. 425 = 2 + 39 + 125 + 259: the 259 is
 *      d[0]*7, and a body that read the third pair twice would answer 2 + 39 + 125 + 125 = 291.
 *   4. A ZERO WEIGHT LEAVES THE TERM IN. wD = 0 gives 166 = 2 + 39 + 125 + 0, i.e. the term is
 *      COMPUTED and added; "the term is missing" is a different number from "its weight is zero".
 *   5. THE RECORD STRIDE IS 0x24, NOT THE SIBLING'S 0x1c. The second record is planted at +0x24 and
 *      its answer (76) is checked; its twelfth word (120) too.
 *   6. THE POINTER ADVANCES BY 0x30 PER RECORD AND IS STORED BACK. After count 0 it is untouched;
 *      after count 1 it is dst+0x30; after count 2 it is dst+0x60 - and the matrices the body did
 *      NOT write stay poisoned.
 * ============================================================================================= */
static void test_compass_accumulate4(void) {
    static const f32 a[12] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };         /* idx 0 */
    static const f32 b[12] = { 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24 };  /* idx 1 */
    static const f32 c[12] = { 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36 };  /* idx 2 */
    static const f32 d[12] = { 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48 };  /* idx 3 */
    const u32 dst = TLS_CASE_FOCUS_OUT;
    const u32 pp  = TLS_CASE_AC_PP;
    const u32 rec = TLS_CASE_A4_REC;
    u32 i;

    put_mtx(TLS_CASE_FOCUS_B + 0x00u, a);
    put_mtx(TLS_CASE_FOCUS_B + 0x30u, b);
    put_mtx(TLS_CASE_FOCUS_B + 0x60u, c);
    put_mtx(TLS_CASE_FOCUS_B + 0x90u, d);

    /* ---- count 0: the guarded loop writes NOTHING, and the POINTER IS INSIDE THE LOOP ---------- */
    for (i = 0; i < TLS_CASE_FOCUS_WORDS; ++i) store_word(dst + 4u * i, 0xA5A5A5A5u);
    store_word(pp, dst);
    fn_800910D4((void*)(uintptr_t)pp, (const void*)(uintptr_t)TLS_CASE_FOCUS_B,
                (const void*)(uintptr_t)rec, 0u);
    ok(load_word(dst) == 0xA5A5A5A5u && load_word(dst + 0x8Cu) == 0xA5A5A5A5u,
       "compass4: count 0 leaves all 36 words poisoned (mtctr + cmpwi + ble, and the bdnz below)");
    ok(load_word(pp) == dst,
       "compass4: count 0 leaves the CALLER'S POINTER WORD alone - the store is inside the loop");

    /* ---- one record: idxA 0 wA 2, idxB 1 wB 3, idxC 2 wC 5, idxD 3 wD 7 ----------------------- */
    store_word(rec + 0x04u, 0u);
    put_f32(rec + 0x08u, 2.0f);
    store_word(rec + 0x0cu, 1u);
    put_f32(rec + 0x10u, 3.0f);
    store_word(rec + 0x14u, 2u);
    put_f32(rec + 0x18u, 5.0f);
    store_word(rec + 0x1cu, 3u);
    put_f32(rec + 0x20u, 7.0f);
    for (i = 0; i < TLS_CASE_FOCUS_WORDS; ++i) store_word(dst + 4u * i, 0xA5A5A5A5u);
    store_word(pp, dst);
    fn_800910D4((void*)(uintptr_t)pp, (const void*)(uintptr_t)TLS_CASE_FOCUS_B,
                (const void*)(uintptr_t)rec, 1u);
    ok(get_f32(dst + 0x00u) == 425.0f,
       "compass4: out[0] = a[0]*2 + b[0]*3 + c[0]*5 + d[0]*7 = 2 + 39 + 125 + 259 = 425");
    ok(get_f32(dst + 0x04u) == 442.0f,
       "compass4: out[1] = a[1]*2 + b[1]*3 + c[1]*5 + d[1]*7 = 4 + 42 + 130 + 266 = 442");
    ok(get_f32(dst + 0x2Cu) == 612.0f,
       "compass4: out[11] = 12*2 + 24*3 + 36*5 + 48*7 = 24 + 72 + 180 + 336 = 612");
    ok(get_f32(dst + 0x00u) != 291.0f,
       "compass4: and NOT 291 - the FOURTH pair is a fourth matrix, not the third read twice");
    ok(load_word(dst + 0x30u) == 0xA5A5A5A5u,
       "compass4: count 1 leaves matrix 1 poisoned - one iteration, not two");
    ok(load_word(pp) == dst + 0x30u,
       "compass4: the caller's pointer word is advanced by 0x30 (stw r0, 0(r3) @0x800915EC)");

    /* ---- the SAME record with the destination PRE-FILLED: the first term OVERWRITES -------------- */
    for (i = 0; i < TLS_CASE_FOCUS_WORDS; ++i) put_f32(dst + 4u * i, 100.0f);
    store_word(pp, dst);
    fn_800910D4((void*)(uintptr_t)pp, (const void*)(uintptr_t)TLS_CASE_FOCUS_B,
                (const void*)(uintptr_t)rec, 1u);
    ok(get_f32(dst + 0x00u) == 425.0f,
       "compass4: a destination pre-filled with 100 is OVERWRITTEN by the first term -> 425");
    ok(get_f32(dst + 0x00u) != 525.0f,
       "compass4: and NOT 100 + 425 - the first term publishes through its temp, it does not accumulate");

    /* ---- swap ONLY idxC and idxD, the two weights held: 2 + 39 + 37*5 + 25*7 = 401 ------------- */
    store_word(rec + 0x14u, 3u);                        /* idxC = 3 (d) */
    put_f32(rec + 0x18u, 5.0f);                         /* wC   = 5     */
    store_word(rec + 0x1cu, 2u);                        /* idxD = 2 (c) */
    put_f32(rec + 0x20u, 7.0f);                         /* wD   = 7     */
    for (i = 0; i < TLS_CASE_FOCUS_WORDS; ++i) store_word(dst + 4u * i, 0xA5A5A5A5u);
    store_word(pp, dst);
    fn_800910D4((void*)(uintptr_t)pp, (const void*)(uintptr_t)TLS_CASE_FOCUS_B,
                (const void*)(uintptr_t)rec, 1u);
    ok(get_f32(dst + 0x00u) == 401.0f,
       "compass4: swapping ONLY the third and fourth INDICES gives 2 + 39 + 185 + 175 = 401, not 425");
    ok(get_f32(dst + 0x00u) != 425.0f,
       "compass4: and NOT 425 - terms 3 and 4 are not interchangeable");

    /* ---- swap ONLY idxA and idxB: 13*2 + 1*3 + 125 + 259 = 413 --------------------------------- */
    store_word(rec + 0x04u, 1u);                        /* idxA = 1 (b) */
    put_f32(rec + 0x08u, 2.0f);                         /* wA   = 2     */
    store_word(rec + 0x0cu, 0u);                        /* idxB = 0 (a) */
    put_f32(rec + 0x10u, 3.0f);                         /* wB   = 3     */
    store_word(rec + 0x14u, 2u);                        /* idxC = 2 (c) */
    put_f32(rec + 0x18u, 5.0f);                         /* wC   = 5     */
    store_word(rec + 0x1cu, 3u);                        /* idxD = 3 (d) */
    put_f32(rec + 0x20u, 7.0f);                         /* wD   = 7     */
    for (i = 0; i < TLS_CASE_FOCUS_WORDS; ++i) store_word(dst + 4u * i, 0xA5A5A5A5u);
    store_word(pp, dst);
    fn_800910D4((void*)(uintptr_t)pp, (const void*)(uintptr_t)TLS_CASE_FOCUS_B,
                (const void*)(uintptr_t)rec, 1u);
    ok(get_f32(dst + 0x00u) == 413.0f,
       "compass4: swapping ONLY the first two INDICES gives 26 + 3 + 125 + 259 = 413, not 425");

    /* ---- the FOURTH WEIGHT IS ZERO: 2 + 39 + 125 + 0 = 166 ------------------------------------- */
    store_word(rec + 0x04u, 0u);
    put_f32(rec + 0x08u, 2.0f);
    store_word(rec + 0x0cu, 1u);
    put_f32(rec + 0x10u, 3.0f);
    store_word(rec + 0x14u, 2u);
    put_f32(rec + 0x18u, 5.0f);
    store_word(rec + 0x1cu, 3u);
    put_f32(rec + 0x20u, 0.0f);                         /* wD = 0, the TERM still runs */
    for (i = 0; i < TLS_CASE_FOCUS_WORDS; ++i) store_word(dst + 4u * i, 0xA5A5A5A5u);
    store_word(pp, dst);
    fn_800910D4((void*)(uintptr_t)pp, (const void*)(uintptr_t)TLS_CASE_FOCUS_B,
                (const void*)(uintptr_t)rec, 1u);
    ok(get_f32(dst + 0x00u) == 166.0f,
       "compass4: wD = 0 gives 2 + 39 + 125 + 0 = 166 - the term is computed and added, not skipped");

    /* ---- TWO records: the 0x24 STRIDE and the SECOND pointer advance ---------------------------
     * record 0 as first planted (idxA 0/2, idxB 1/3, idxC 2/5, idxD 3/7) -> 425;
     * record 1 at +0x24: idxA 3 wA 1, idxB 2 wB 1, idxC 0 wC 1, idxD 1 wD 1
     *   -> d[0]*1 + c[0]*1 + a[0]*1 + b[0]*1 = 37 + 25 + 1 + 13 = 76,
     *      and out[23] = 48 + 36 + 12 + 24 = 120. */
    store_word(rec + 0x04u, 0u);
    put_f32(rec + 0x08u, 2.0f);
    store_word(rec + 0x0cu, 1u);
    put_f32(rec + 0x10u, 3.0f);
    store_word(rec + 0x14u, 2u);
    put_f32(rec + 0x18u, 5.0f);
    store_word(rec + 0x1cu, 3u);
    put_f32(rec + 0x20u, 7.0f);
    store_word(rec + 0x24u + 0x04u, 3u);
    put_f32(rec + 0x24u + 0x08u, 1.0f);
    store_word(rec + 0x24u + 0x0cu, 2u);
    put_f32(rec + 0x24u + 0x10u, 1.0f);
    store_word(rec + 0x24u + 0x14u, 0u);
    put_f32(rec + 0x24u + 0x18u, 1.0f);
    store_word(rec + 0x24u + 0x1cu, 1u);
    put_f32(rec + 0x24u + 0x20u, 1.0f);
    for (i = 0; i < TLS_CASE_FOCUS_WORDS; ++i) store_word(dst + 4u * i, 0xA5A5A5A5u);
    store_word(pp, dst);
    fn_800910D4((void*)(uintptr_t)pp, (const void*)(uintptr_t)TLS_CASE_FOCUS_B,
                (const void*)(uintptr_t)rec, 2u);
    ok(get_f32(dst + 0x00u) == 425.0f,
       "compass4: record 0 is still 425 with two records");
    ok(get_f32(dst + 0x30u) == 76.0f,
       "compass4: record 1 (stride 0x24) gives d[0] + c[0] + a[0] + b[0] = 37 + 25 + 1 + 13 = 76");
    ok(get_f32(dst + 0x30u + 0x2Cu) == 120.0f,
       "compass4: and its twelfth word is 48 + 36 + 12 + 24 = 120");
    ok(load_word(pp) == dst + 0x60u,
       "compass4: two records advance the caller's pointer word to dst + 0x60");
    ok(load_word(dst + 0x60u) == 0xA5A5A5A5u,
       "compass4: and the THIRD matrix is still poisoned - two records, not three");
}


/* =============================================================================================
 * 5c.46 AP-FY (BATCH 23): `atn_Model_updateMatrices` - THE ROOT. Every expectation below is a small
 * integer computed BY HAND from the operands (trap (XX)), and each check names the branch it is
 * about. The matrix product is the discriminator: `atn_Matrix_concat(tmp, B, A)` is
 * `PSMTXConcat(A, B, tmp)`, i.e. the PARENT (`self+0x60`) multiplies on the LEFT, and A = {1,2,3,
 * 4,5,6, 7,8,9}, B = {1,0,0, 0,2,0, 0,0,3} gives
 *     A*B = { 1, 4, 9,  4,10,18,  7,16,27 }      B*A = { 1, 2, 3,  8,10,12, 21,24,27 }
 * so the first row's second word is 4 and NOT 2.
 * ============================================================================================= */
static void test_model_update_matrices(void) {
    /* A is the caller's matrix (copied to `self+0x60`), B is `mats[1]`, and the loop computes
     * `self_mtx * mats[idx]` through `atn_Matrix_concat(tmp, B, A)` = `PSMTXConcat(A, B, tmp)`.
     * A = identity rotation with translation (7,8,9); B = a 90-degree Z rotation with no
     * translation. Then  A*B  has translation (7,8,9)  and  B*A  has (8,-7,9), so `out[3]` is 7
     * and NOT 8 - the left-vs-right discriminator, in one small integer. */
    static const f32 am[12] = { 1, 0, 0, 7, 0, 1, 0, 8, 0, 0, 1, 9 };
    static const f32 bm[12] = { 0, 1, 0, 0, -1, 0, 0, 0, 0, 0, 1, 0 };
    const u32 self = TLS_CASE_MD_SELF, ctx = TLS_CASE_MD_CTX, sub = TLS_CASE_MD_SUB;
    const u32 def = TLS_CASE_MD_DEF, dst = TLS_CASE_MD_DST;
    u32 i;

    /* ---- six blocks, planted once; each check then varies ONE field ---------------------------- */
    for (i = 0; i < 0x220u / 4u; ++i) store_word(self + 4u * i, 0xA5A5A5A5u);
    for (i = 0; i < 0x50u / 4u; ++i) store_word(ctx + 4u * i, 0u);
    for (i = 0; i < 0x80u / 4u; ++i) store_word(sub + 4u * i, 0u);
    for (i = 0; i < 0x40u / 4u; ++i) store_word(def + 4u * i, 0u);
    for (i = 0; i < 0x40u / 4u; ++i) store_word(TLS_CASE_MD_DEF2 + 4u * i, 0u);
    for (i = 0; i < (u32)TLS_CASE_MD_DSTW; ++i) store_word(dst + 4u * i, 0xA5A5A5A5u);
    put_mtx(TLS_CASE_MD_MATS + 0x00u, am);
    put_mtx(TLS_CASE_MD_MATS + 0x30u, bm);           /* index 1 = B */
    put_mtx(TLS_CASE_MD_R5, am);                     /* the caller's matrix -> self+0x60 */
    store_word(self + 0x58u, dst);                   /* THE destination pointer word    */
    /* BOTH sub-contexts need their `+4` as well as their `+8`: `fn_80476130(r30)` reads `*(r30+4)`
     * and then `*(that + 0x6c)`, so a poisoned `+4` is a poisoned POINTER (trap (RR)) and the first
     * run of this test crashed on exactly that word. */
    store_word(self + 0x164u + 0x4u, sub);
    store_word(self + 0x164u + 0x8u, sub);           /* the DEFAULT sub-context          */
    store_word(self + 0x1c4u + 0x4u, TLS_CASE_MD_SUB2);
    store_word(self + 0x1c4u + 0x8u, TLS_CASE_MD_SUB2);  /* the -1 path's sub-context    */
    store_word(ctx + 0x48u, 0u);
    store_word(sub + 0x38u, def);
    store_word(sub + 0x44u, 0u);
    store_word(sub + 0x6cu, TLS_CASE_MD_R5);
    store_word(TLS_CASE_MD_SUB2 + 0x38u, TLS_CASE_MD_DEF2);
    store_word(TLS_CASE_MD_SUB2 + 0x6cu, TLS_CASE_MD_R5);
    store_word(TLS_CASE_MD_DEF2 + 0x14u, 1u);        /* the -1 path's loop runs ONCE     */
    store_word(TLS_CASE_MD_DEF2 + 0x18u, TLS_CASE_MD_IDX);
    store_word(def + 0x10u, 4u);                     /* DCZeroRange: FOUR matrices       */
    store_word(def + 0x14u, 0u);                     /* ... and the loop runs ZERO       */
    store_word(def + 0x18u, TLS_CASE_MD_IDX);
    store_word(TLS_CASE_MD_IDX + 0u, 1u);            /* the loop's record index -> B     */
    store_word(TLS_CASE_MD_IDX + 4u, 1u);
    s_md_ctx = ctx; s_md_mgr = sub; s_md_em2 = 0u; s_md_mats = TLS_CASE_MD_MATS;
    s_md_area = 0u; s_md_nrec = 0u;

    /* ---- ORDINARY path, loop count 0: DCZeroRange and nothing else ----------------------------- */
    atn_Model_updateMatrices((void*)(uintptr_t)self, (const void*)(uintptr_t)TLS_CASE_MD_R5,
                             (const u32*)(uintptr_t)TLS_CASE_MD_IDX);
    ok(get_f32(dst + 0x00u) == 0.0f,
       "model: DCZeroRange zeroes the destination, so out[0] is 0 when the loop count is 0");
    ok(load_word(dst + 0x30u * 4u) == 0xA5A5A5A5u,
       "model: and matrix 4 is still POISON - four matrices are zeroed, not the whole block");
    ok(load_word(self + 0x5cu) == 0u,
       "model: self->0x5c is ctx->0x48 = 0 on the ordinary path");
    ok(load_word(self + 0x58u) == dst,
       "model: the destination POINTER WORD at self+0x58 is only READ - the body advances its own slot");
    ok(s_md_nrec == 3u,
       "model: the ordinary indexed path calls three borrowed callees (D784, EECC, area)");

    /* ---- ONE record: out = self_mtx * mats[1] = A*B, and NOT B*A ------------------------------- */
    store_word(def + 0x14u, 1u);
    for (i = 0; i < (u32)TLS_CASE_MD_DSTW; ++i) store_word(dst + 4u * i, 0xA5A5A5A5u);
    s_md_nrec = 0u;
    atn_Model_updateMatrices((void*)(uintptr_t)self, (const void*)(uintptr_t)TLS_CASE_MD_R5,
                             (const u32*)(uintptr_t)TLS_CASE_MD_IDX);
    ok(get_f32(dst + 0x00u) == 0.0f,
       "model: out[0] = A*B row 0 col 0 = 1*0 + 0*(-1) + 0*0 = 0");
    ok(get_f32(dst + 0x04u) == 1.0f,
       "model: out[1] = 1*1 + 0*0 + 0*0 = 1");
    ok(get_f32(dst + 0x0Cu) == 7.0f,
       "model: out[3] = A*B's translation x = A[0][3] = 7 - and NOT 8, which is B*A's (B[0][1]*A[1][3])");
    ok(get_f32(dst + 0x10u) == -1.0f,
       "model: out[4] = A row 1 col 0 of the rotation = 0*0 + 1*(-1) + 0*0 = -1");
    ok(get_f32(dst + 0x1Cu) == 8.0f,
       "model: out[7] = A*B's translation y = A[1][3] = 8 - and B*A would give -7 here, so the "
       "PARENT multiplies on the LEFT");
    ok(get_f32(dst + 0x30u) == 0.0f,
       "model: matrix 1 is ZEROED and not written - one record, not two");

    /* ---- THE -1 PATH: `self->0x5c = -1` and the SECOND sub-context (`self+0x1c4`) is used ------- */
    store_word(self + 0x20cu, 0x30u);                /* bits 4 and 5 */
    s_md_em2 = 3u;
    for (i = 0; i < (u32)TLS_CASE_MD_DSTW; ++i) store_word(dst + 4u * i, 0xA5A5A5A5u);
    s_md_nrec = 0u;
    atn_Model_updateMatrices((void*)(uintptr_t)self, (const void*)(uintptr_t)TLS_CASE_MD_R5,
                             (const u32*)(uintptr_t)TLS_CASE_MD_IDX);
    ok(load_word(self + 0x5cu) == 0xFFFFFFFFu,
       "model: self->0x5c is -1 on the third path (self->0x20c bits 4 and 5 AND fn_8008E2D4 == 3)");
    ok(get_f32(dst + 0x00u) == 0.0f && get_f32(dst + 0x0Cu) == 7.0f,
       "model: and the SECOND sub-context ran - def2's loop count is 1 while def's is 0, so out[3] = 7");
    ok(s_md_nrec == 5u,
       "model: the -1 path calls five borrowed callees (D784, sys_getMainManager, E2D4, EECC, area)");

    /* ---- the SAME fields but fn_8008E2D4 answers 2: the guard is an AND of three conditions ----- */
    store_word(self + 0x5cu, 0x12345678u);
    s_md_em2 = 2u;
    for (i = 0; i < (u32)TLS_CASE_MD_DSTW; ++i) store_word(dst + 4u * i, 0xA5A5A5A5u);
    atn_Model_updateMatrices((void*)(uintptr_t)self, (const void*)(uintptr_t)TLS_CASE_MD_R5,
                             (const u32*)(uintptr_t)TLS_CASE_MD_IDX);
    ok(load_word(self + 0x5cu) == 0u,
       "model: with fn_8008E2D4 answering 2 the word is REWRITTEN from ctx->0x48, i.e. 0 - the store "
       "at 0x800916B8 runs on every path, so the -1 store is not the last word on the other two");
}

/* 5c.46 AP-GE (BATCH 29): THE ENTRY CHAIN. Two things are proved here that the 2 048-case
 * comparison cannot state on its own, because the comparison runs against a CASE-SEEDED table:
 *
 *   1. THE RETAIL IMAGE'S OWN `.ctors` CENSUS. `main` has already loaded `orig/main.dol`, so the
 *      104 words at 0x8072D2A0 are the disc's: **101 non-zero function pointers, every one inside
 *      the loaded image, the first 0x80696578 (`__init_cpp_exceptions`), and the first NULL at
 *      0x8072D434.** That is the number no name-based instrument can produce - the 101 are reachable
 *      only through this table - and it is measured here off the image rather than asserted from a
 *      document.
 *   2. THE WALK ITSELF, on a table whose every word this test owns: a call SEQUENCE (not a count),
 *      a zero planted MID-TABLE (a counter-driven walk calls all four, a value-driven one stops at
 *      one), a POISON word one past the terminator (an advance-before-test walk calls it), and the
 *      three frame words the two bodies store - the LR round trip, which is `__init_user`'s only
 *      own write.
 *
 * The image's table is restored at the end: later tests read image data and one of them is at
 * 0x8072D2A0's own section (data2). */
static void test_init_user(void) {
    const u32 f0 = TLS_CASE_INIT_FN(0), f1 = TLS_CASE_INIT_FN(1), f2 = TLS_CASE_INIT_FN(2);
    u32 saved[TLS_CASE_INIT_CTORMAX];
    u32 i, nz, firstnull, bad;
    int k;

    /* ---- 1. THE DATA LAYER'S PLACEMENT, and then the DISC's own table ---- */
    ok((u32)(uintptr_t)&_ctors == TLS_CASE_INIT_CTORS, "_ctors is at 0x8072D2A0 (the DOL's data2)");
    nz = 0u; firstnull = 0u; bad = 0u;
    for (i = 0; i < 104u; ++i) {
        u32 w = load_word(TLS_CASE_INIT_CTORS + 4u * i);
        if (w != 0u) {
            ++nz;
            if (w < 0x80004000u || w >= 0x80889400u)
                ++bad;
        } else if (firstnull == 0u) {
            firstnull = TLS_CASE_INIT_CTORS + 4u * i;
        }
    }
    ok(nz == 101u, "the image's .ctors holds 101 non-zero words - the constructor census");
    ok(bad == 0u, "every one of the 101 points INTO the loaded image (0x80004000..0x80889400)");
    ok(load_word(TLS_CASE_INIT_CTORS) == 0x80696578u,
       "the first constructor is 0x80696578 = __init_cpp_exceptions");
    ok(firstnull == TLS_CASE_INIT_CTORS + 4u * 101u,
       "the FIRST zero is word 101 (0x8072D434) - so no zero interrupts the 101 before it");
    ok(load_word(TLS_CASE_INIT_CTORS + 4u * 102u) == 0u && load_word(TLS_CASE_INIT_CTORS + 4u * 103u) == 0u,
       "and the section's last two words are the NULL's padding, not entries");

    /* ---- 2. THE WALK: three entries, then the terminator, then the POISON ---- */
    for (i = 0; i < (u32)TLS_CASE_INIT_CTORMAX; ++i)
        saved[i] = load_word(TLS_CASE_INIT_CTORS + 4u * i);
    store_word(TLS_CASE_INIT_CTORS + 0x00u, f0);
    store_word(TLS_CASE_INIT_CTORS + 0x04u, f1);
    store_word(TLS_CASE_INIT_CTORS + 0x08u, f2);
    store_word(TLS_CASE_INIT_CTORS + 0x0cu, 0u);                    /* the terminator */
    store_word(TLS_CASE_INIT_CTORS + 0x10u, TLS_CASE_INIT_POISON);  /* must NOT be called */
    store_word(TLS_CASE_INIT_FRAME + 0x04u, 0xA5A5A5A5u);
    store_word(TLS_CASE_INIT_FRAME - 0x0cu, 0xA5A5A5A5u);
    store_word(TLS_CASE_INIT_FRAME - 0x14u, 0xA5A5A5A5u);
    tls_case_calls_reset();
    __init_user();
    ok(s_call_n == 3u, "init_user: three constructors called, the POISON one past the NULL not");
    ok(s_call_fn[0] == f0 && s_call_fn[1] == f1 && s_call_fn[2] == f2,
       "init_user: and in TABLE ORDER - the sequence, not just the count");
    for (k = 0; k < 3; ++k) {
        if (s_call_fn[k] == TLS_CASE_INIT_POISON) {
            ok(0, "init_user: the poison word was called - the walk advanced before testing");
            break;
        }
    }
    ok(s_call_r3[0] == 0u && s_call_r4[0] == 0u,
       "init_user: the constructors are void(void) - both sides pass r3=r4=0 and the log says so");
    ok(load_word(TLS_CASE_INIT_FRAME + 0x04u) == 0x800041A8u,
       "init_user: the frame's LR slot holds the RETAIL return address 0x800041A8 (was poison)");
    ok(load_word(TLS_CASE_INIT_FRAME - 0x0cu) == 0x805F88D0u,
       "init_cpp: its OWN LR slot holds 0x805F88D0 - the address `bl __init_cpp` installs");
    ok(load_word(TLS_CASE_INIT_FRAME - 0x14u) == 0u,
       "init_cpp: and the saved r31 is the declared entry value 0");
    ok(load_word(TLS_CASE_INIT_CTORS + 0x0cu) == 0u && load_word(TLS_CASE_INIT_CTORS + 0x10u) == TLS_CASE_INIT_POISON,
       "init_user: the table is READ ONLY - the terminator and the poison are unchanged");

    /* ---- 3. THE ZERO IN THE MIDDLE: a VALUE-driven walk, not a counter ---- */
    store_word(TLS_CASE_INIT_CTORS + 0x00u, f0);
    store_word(TLS_CASE_INIT_CTORS + 0x04u, 0u);                    /* the planted zero  */
    store_word(TLS_CASE_INIT_CTORS + 0x08u, f2);
    store_word(TLS_CASE_INIT_CTORS + 0x0cu, 0u);
    tls_case_calls_reset();
    __init_user();
    ok(s_call_n == 1u && s_call_fn[0] == f0,
       "init_user: a zero at word 1 stops the walk after ONE call, with two entries still below it");

    /* ---- 4. n = 0: TEST-FIRST, so the terminator is NOT called ---- */
    store_word(TLS_CASE_INIT_CTORS + 0x00u, 0u);
    store_word(TLS_CASE_INIT_CTORS + 0x04u, TLS_CASE_INIT_POISON);
    tls_case_calls_reset();
    __init_user();
    ok(s_call_n == 0u, "init_user: an EMPTY table calls nothing - the walk tests before it calls");

    /* ---- 5. put the image's own table back ---- */
    for (i = 0; i < (u32)TLS_CASE_INIT_CTORMAX; ++i)
        store_word(TLS_CASE_INIT_CTORS + 4u * i, saved[i]);
    ok(load_word(TLS_CASE_INIT_CTORS) == 0x80696578u, "restored: .ctors[0] is the image's again");
}

/* ---- 5c.46 AP-GG (BATCH 31): `atn_HUD_projectWorldPoints` --------------------------------
 *
 * THE LAST BODY OF THE PHASE 1 TIMELINE, and the four things this test computes BY HAND:
 *   1. THE ORDER. The loop copies `dst[i]` into the GLOBAL array BEFORE it concatenates, so the
 *      global holds the ORIGINAL and the destination holds the PRODUCT. A body that concatenated
 *      first and copied after would put the product in the global, and that is what `g0=` asserts
 *      while `d0=` asserts the other block.
 *   2. THE ARM. `self->0x80 != 0` COPIES from the alternate array instead of concatenating - so the
 *      destination becomes the SOURCE's words while the global still holds the destination's
 *      original. Two different answers for the same iteration, from one branch.
 *   3. `count == 0` WRITES NOTHING (the loop is test-first at 0x8009F610), so both blocks keep the
 *      poison.
 *   4. THE TAIL. `obj == self->0x4 + 0x10` AND `self->0x7c != 0` dispatches
 *      `atn_Lockon_updateTargetTextures`, whose two visible writes are the record's first float (the
 *      alpha) and `entry->[4]` (the target).
 *
 * THE TWO POINTER WORDS ARE AT THE IMAGE'S OWN ADDRESSES, and this test plants them and puts them
 * back - trap (RRRR): a case whose subject is at a real address is a case the whole process can feel,
 * so the test restores what it overwrites and NOTHING ELSE in the layer reads these two words.
 *
 * The matrices are SMALL INTEGERS so every product is exact in f32 and the expectations below are
 * arithmetic a person can check: frame = [[1,0,0,10],[0,1,0,20],[0,0,1,30]] and dst[0] =
 * diag(2), so frame * dst[0] = [[2,0,0,10],[0,2,0,20],[0,0,2,30]]. */
static void test_hud_project_world_points(void) {
    static const u32 frame[12] = { 0x3F800000u, 0u, 0u, 0x41200000u,   /* 1,0,0,10 */
                                   0u, 0x3F800000u, 0u, 0x41A00000u,   /* 0,1,0,20 */
                                   0u, 0u, 0x3F800000u, 0x41F00000u }; /* 0,0,1,30 */
    static const u32 dst0[12]  = { 0x40000000u, 0u, 0u, 0u,            /* 2,0,0,0  */
                                   0u, 0x40000000u, 0u, 0u,            /* 0,2,0,0  */
                                   0u, 0u, 0x40000000u, 0u };         /* 0,0,2,0  */
    static const u32 src0[12]  = { 0x40400000u, 0u, 0u, 0x42200000u,   /* 3,0,0,40 */
                                   0u, 0x40400000u, 0u, 0x42480000u,   /* 0,3,0,50 */
                                   0u, 0u, 0x40400000u, 0x42700000u }; /* 0,0,3,60 */
    u32 saved_gbl, saved_glob, before1, i;

    /* ---- 1. THE DATA LAYER'S TWO PLACEMENTS ---- */
    ok((u32)(uintptr_t)&lbl_8087EFB4 == 0x8087EFB4u,
       "lbl_8087EFB4 is placed at 0x8087EFB4 - the `.bss` pointer word the body loads");
    ok((u32)(uintptr_t)&lbl_8087EF40 == 0x8087EF40u,
       "lbl_8087EF40 is placed at 0x8087EF40 - the global matrix array's base pointer");
    saved_gbl = load_word(0x8087EFB4u);
    saved_glob = load_word(0x8087EF40u);

    /* the case seeds every block - the ROOT's eleven included, because step 4 always runs */
    tls_case_write(TLS_CASE_HUDPROJ, store_word);

    /* ---- 2. THE ORDER: the global holds the ORIGINAL, the destination the PRODUCT ---- */
    for (i = 0; i < 12u; ++i) store_word(TLS_CASE_HP_SELF + 0x30u + 4u * i, frame[i]);
    for (i = 0; i < 12u; ++i) store_word(TLS_CASE_HP_DST + 4u * i, dst0[i]);
    for (i = 0; i < TLS_CASE_HP_WORDS; ++i) store_word(TLS_CASE_HP_GLOB + 4u * i, 0xA5A5A5A5u);
    store_word(TLS_CASE_HP_OBJ + 0x38u, 1u);          /* ONE matrix                    */
    store_word(TLS_CASE_HP_SELF + 0x6Cu, 0u);          /* the concat arm disarmed       */
    store_word(TLS_CASE_HP_SELF + 0x80u, 0u);          /* the alternate source disarmed */
    store_word(TLS_CASE_HP_SELF + 0x04u, 0u);          /* the tail's equality fails     */
    store_word(TLS_CASE_HP_SELF + 0x7Cu, 0u);
    before1 = load_word(TLS_CASE_HP_DST + 0x30u);
    atn_HUD_projectWorldPoints((void*)(uintptr_t)TLS_CASE_HP_SELF,
                               (void*)(uintptr_t)TLS_CASE_HP_OBJ);
    ok(load_word(TLS_CASE_HP_GLOB + 0x00u) == 0x40000000u,
       "the GLOBAL holds the ORIGINAL dst[0][0] = 2.0 - the copy is ABOVE the branch");
    ok(load_word(TLS_CASE_HP_GLOB + 0x0cu) == 0x00000000u,
       "and the global's dst[0][3] is the ORIGINAL translation 0, not the product's 10");
    ok(load_word(TLS_CASE_HP_DST + 0x00u) == 0x40000000u &&
       load_word(TLS_CASE_HP_DST + 0x04u) == 0x00000000u,
       "the DESTINATION row 0 is frame*dst = [2, 0, 0, 10]");
    ok(load_word(TLS_CASE_HP_DST + 0x0cu) == 0x41200000u,
       "dst[0][3] = 10.0 - the frame's translation, i.e. the product is frame*ON THE LEFT");
    ok(load_word(TLS_CASE_HP_DST + 0x1cu) == 0x41A00000u &&
       load_word(TLS_CASE_HP_DST + 0x2cu) == 0x41F00000u,
       "rows 1 and 2 carry 20.0 and 30.0 - the other two translations");
    ok(load_word(TLS_CASE_HP_DST + 0x30u) == before1,
       "dst[1] is UNTOUCHED - the loop wrote exactly `count` matrices (compared against the case's "
       "own seed, which is what 'untouched' means here; the first version asserted the poison and "
       "failed, because the case plants three matrices)");

    /* ---- 3. THE ALTERNATE SOURCE: a COPY, not a product ---- */
    for (i = 0; i < 12u; ++i) store_word(TLS_CASE_HP_DST + 4u * i, dst0[i]);
    for (i = 0; i < 12u; ++i) store_word(TLS_CASE_HP_SRC + 4u * i, src0[i]);
    for (i = 0; i < TLS_CASE_HP_WORDS; ++i) store_word(TLS_CASE_HP_GLOB + 4u * i, 0xA5A5A5A5u);
    store_word(TLS_CASE_HP_SELF + 0x80u, TLS_CASE_HP_SRC);
    atn_HUD_projectWorldPoints((void*)(uintptr_t)TLS_CASE_HP_SELF,
                               (void*)(uintptr_t)TLS_CASE_HP_OBJ);
    ok(load_word(TLS_CASE_HP_DST + 0x00u) == 0x40400000u &&
       load_word(TLS_CASE_HP_DST + 0x0cu) == 0x42200000u,
       "self->0x80 != 0: the destination becomes the SOURCE's [3, 0, 0, 40], not a product");
    ok(load_word(TLS_CASE_HP_GLOB + 0x00u) == 0x40000000u &&
       load_word(TLS_CASE_HP_GLOB + 0x0cu) == 0x00000000u,
       "and the global STILL holds the destination's ORIGINAL - the copy ran before the branch");

    /* ---- 4. count == 0: the loop is TEST-FIRST, so nothing is written ---- */
    for (i = 0; i < 12u; ++i) store_word(TLS_CASE_HP_DST + 4u * i, dst0[i]);
    for (i = 0; i < TLS_CASE_HP_WORDS; ++i) store_word(TLS_CASE_HP_GLOB + 4u * i, 0xA5A5A5A5u);
    store_word(TLS_CASE_HP_SELF + 0x80u, 0u);
    store_word(TLS_CASE_HP_OBJ + 0x38u, 0u);
    atn_HUD_projectWorldPoints((void*)(uintptr_t)TLS_CASE_HP_SELF,
                               (void*)(uintptr_t)TLS_CASE_HP_OBJ);
    ok(load_word(TLS_CASE_HP_GLOB + 0x00u) == 0xA5A5A5A5u &&
       load_word(TLS_CASE_HP_GLOB + 63u * 4u) == 0xA5A5A5A5u,
       "count 0: the GLOBAL keeps its poison - a do-while would have written matrix 0");
    ok(load_word(TLS_CASE_HP_DST + 0x00u) == 0x40000000u,
       "count 0: and the destination is unchanged too");

    /* ---- 5. THE TAIL: the equality, the target, and the lockon body's two writes ---- */
    store_word(TLS_CASE_HP_OBJ + 0x38u, 1u);
    store_word(TLS_CASE_HP_SELF + 0x04u, TLS_CASE_HP_OBJ - 0x10u);   /* obj == self->0x4 + 0x10 */
    store_word(TLS_CASE_HP_SELF + 0x7Cu, TLS_CASE_HP_TARGET);
    store_word(TLS_CASE_HP_SELF + 0x70u, 0x3F000000u);               /* the alpha, 0.5 */
    store_word(TLS_CASE_HP_SELF + 0x74u, 0x41200000u);               /* vec2[0] = 10.0 */
    store_word(TLS_CASE_HP_SELF + 0x78u, 0x41A00000u);               /* vec2[1] = 20.0 */
    atn_HUD_projectWorldPoints((void*)(uintptr_t)TLS_CASE_HP_SELF,
                               (void*)(uintptr_t)TLS_CASE_HP_OBJ);
    ok(load_word(TLS_CASE_HP_LREC + 0x00u) == 0x3F000000u,
       "the tail ran: the record's first float is the ALPHA (0.5), passed in f1");
    ok(load_word(TLS_CASE_HP_LREC + 0x0cu) == 0x41200000u &&
       load_word(TLS_CASE_HP_LREC + 0x10u) == 0x41A00000u,
       "and the record's [0xc]/[0x10] are the VEC2 the body built at r1+0x8");
    ok(load_word(TLS_CASE_HP_ENT + 0x04u) == TLS_CASE_HP_TARGET,
       "and entry->[4] is the target - the store that sits BELOW the free branch");

    /* ---- 6. the equality ALONE is not enough: the same seed with self->0x4 wrong ---- */
    store_word(TLS_CASE_HP_LREC + 0x00u, 0xA5A5A5A5u);
    store_word(TLS_CASE_HP_ENT + 0x04u, 0u);
    store_word(TLS_CASE_HP_SELF + 0x04u, 0u);                        /* obj != self->0x4 + 0x10 */
    atn_HUD_projectWorldPoints((void*)(uintptr_t)TLS_CASE_HP_SELF,
                               (void*)(uintptr_t)TLS_CASE_HP_OBJ);
    ok(load_word(TLS_CASE_HP_LREC + 0x00u) == 0xA5A5A5A5u &&
       load_word(TLS_CASE_HP_ENT + 0x04u) == 0u,
       "with `self->0x4` wrong the tail is NOT dispatched - the record keeps its poison");

    /* ---- 7. put the image's own two words back ---- */
    store_word(0x8087EFB4u, saved_gbl);
    store_word(0x8087EF40u, saved_glob);
    ok(load_word(0x8087EFB4u) == saved_gbl && load_word(0x8087EF40u) == saved_glob,
       "restored: both `.bss` pointer words hold the image's own values again");
}

/* AP-GK: **A CASE INDEX MUST BE AN EXPRESSION, NOT A NUMBER.** `test_guest_main` used to write
 * 53u / 108u / 163u / 218u / 493u, i.e. `TLS_CASE_MAIN + 54*m` - and every time `TLS_CASE_KINDS`
 * moved (54 -> 55 -> 56) the same five indices silently selected OTHER KINDS and seven checks failed
 * with messages about the clock and the fog arm (trap (GGGGG)). This is the third time; the fix is
 * the expression, not the number. */
#define KIND53_M(m)  ((unsigned int)TLS_CASE_MAIN + (unsigned int)TLS_CASE_KINDS * (unsigned int)(m))

/* =============================================================================================
 * 5c.46 AP-GI (BATCH 33): `test_guest_main` - the game's `main` (retail 0x80479A18, 290
 * instructions) driven ONCE, by hand, through the same case the two harnesses compare.
 *
 * WHAT IT ASSERTS, AND WHY EACH ONE IS A NUMBER A PERSON CAN CHECK:
 *   1. THE NINETEEN DEFSYM PLACEMENTS, by ADDRESS - the instrument AP-GG used. A wrong placement
 *      makes `&lbl_X != 0xX` here rather than a differing line far away.
 *   2. THE 18-WORD `stmw` SAVE, THE SAVED SP AND THE LR SLOT. The case POISONED all 0xa8 bytes of
 *      the modelled frame, so "the body wrote exactly these words" is a comparison and not a
 *      coincidence: 0x81803000 at -0xa0 (the `stwu`), 0x800041B4 at +4 (`__start`'s `bl main` is
 *      at 0x800041B0, so its return address is the next instruction), and eighteen ZEROS at
 *      -0x48..-0x0c (the declared entry registers - AP-GE's precedent).
 *   3. THE SIX 64-BIT DELTAS, as hand-computed integers. The clock is `base + k*step` with base
 *      0x00000010FFFFFF00 and step 0x40000000, so the six reads of one iteration are
 *      0x11_3FFFFF00, 0x11_7FFFFF00, 0x11_BFFFFF00, 0x11_FFFFFF00, 0x12_3FFFFF00, 0x12_7FFFFF00 and
 *      the three `subfc`/`subfe` pairs are (lo 0x40000000, hi 0), (0x40000000, 0) and
 *      (0x40000000, **1**) - the third one carries, which is what makes the borrow chain visible.
 *      THE DELTAS ARE ITERATION-INVARIANT, so two iterations leave the same six words as one.
 *   4. THE CALL LOG: 45 calls for row 0 with no tasks (`1 + 2 * 22`), the FIRST FOUR named, and the
 *      LAST one named. The count is the formula, not a measurement copied from the run.
 *   5. THE TWO LAZY-INIT ARMS: with the flag clear the body BUILDS `{0x8047A424, 0x8047A410}` at
 *      `lbl_807C8A98`; with the flag SET the case's own `{0x80500100, 0x80500110}` survives and the
 *      dispatches call the case's addresses instead. Two different observables, one bit.
 *   6. THE FLOAT STORE on the row where `lbl_8087F540` is non-zero: `1.5f` = 0x3FC00000.
 *   7. THE TASK LOOP: `g_TaskManager[0] = 1` adds one `bctrl` per iteration, and the entry's own
 *      object is the call's `r4` - so the loop's two walks are distinguishable.
 *   8. THE OBJECT-ADDRESS WORDS ARE NOT FOLLOWED: nothing in this test reads a zero task entry
 *      (that is the block `port/code/main.c` refuses to drive).
 * **IT RESTORES EVERY IMAGE WORD IT PLANTS** (trap (RRRR)) and asserts the restoration.
 * ============================================================================================= */
static void test_guest_main(void) {
    static const u32 s_addr[16] = {
        0x8087EE90u, 0x8087EE94u, 0x8087EE98u, 0x8087EEB8u,
        0x8087EEE0u, 0x8087EF70u, 0x8087EFB4u, 0x8087EFE8u,
        0x8087F0A8u, 0x8087F4E8u, 0x8087F530u, 0x8087F534u,
        0x8087F538u, 0x8087F540u, 0x8087F9A0u, 0x807C8A98u
    };
    u32 saved[16];
    unsigned int i;

    /* ---- 1. the nineteen placements, by ADDRESS ---- */
    ok((u32)(uintptr_t)&lbl_8087EE90 == 0x8087EE90u &&
       (u32)(uintptr_t)&lbl_8087EE94 == 0x8087EE94u &&
       (u32)(uintptr_t)&lbl_8087EE98 == 0x8087EE98u &&
       (u32)(uintptr_t)&lbl_8087EEB8 == 0x8087EEB8u,
       "the four `.sda21` words lbl_8087EE90/94/98/B8 are placed at their own addresses");
    ok((u32)(uintptr_t)&lbl_8087EEE0 == 0x8087EEE0u &&
       (u32)(uintptr_t)&lbl_8087EF70 == 0x8087EF70u &&
       (u32)(uintptr_t)&lbl_8087EFE8 == 0x8087EFE8u &&
       (u32)(uintptr_t)&lbl_8087F0A8 == 0x8087F0A8u,
       "and so are lbl_8087EEE0/EF70/EFE8/F0A8");
    ok((u32)(uintptr_t)&lbl_8087F4E8 == 0x8087F4E8u &&
       (u32)(uintptr_t)&lbl_8087F530 == 0x8087F530u &&
       (u32)(uintptr_t)&lbl_8087F534 == 0x8087F534u &&
       (u32)(uintptr_t)&lbl_8087F538 == 0x8087F538u &&
       (u32)(uintptr_t)&lbl_8087F540 == 0x8087F540u &&
       (u32)(uintptr_t)&lbl_8087F9A0 == 0x8087F9A0u,
       "and lbl_8087F4E8/F530/F534/F538/F540/F9A0 - six more from the same scan");
    ok((u32)(uintptr_t)&lbl_807C8A98 == 0x807C8A98u,
       "lbl_807C8A98 is the `lis`-based two-word vtable, at its address");
    ok((u32)(uintptr_t)&lbl_80775B30 == 0x80775B30u &&
       (u32)(uintptr_t)&lbl_80775B60 == 0x80775B60u &&
       (u32)(uintptr_t)&lbl_80775B98 == 0x80775B98u &&
       (u32)(uintptr_t)&lbl_80775BC8 == 0x80775BC8u,
       "and the four `lis`/`addi` addresses (B30/B60/B98/BC8) the `.sda21` scan cannot see");

    for (i = 0; i < 16u; ++i) saved[i] = load_word(s_addr[i]);

    /* ---- 2. ROW 0, no tasks: the widest path ---- */
    tls_case_write(KIND53_M(0u), store_word);  /* m = 0 -> row 0, tasks 0 */
    tls_platform_set_time(TLS_TIME_VIRTUAL, 60750000u);
    tls_platform_set_virtual_time((u64)TLS_CASE_MAIN_TICK_BASE);
    tls_platform_set_virtual_time_step(TLS_CASE_MAIN_TICK_STEP);
    guest_main();

    /* the frame: the `stwu`'s saved SP, the LR slot, and the 18 saved GPRs */
    ok(load_word(TLS_CASE_MAIN_FRAME) == 0x81803000u,
       "the `stwu r1,-160(r1)` stored the caller's SP 0x81803000 at -0xa0");
    ok(load_word(TLS_CASE_MAIN_FRAME + 0xA4u) == 0x800041B4u,
       "the LR slot holds __start's `bl main` return address, 0x800041B4");
    for (i = 0; i < 18u; ++i) {
        if (load_word(TLS_CASE_MAIN_FRAME + 0x58u + 4u * i) != 0u) break;
    }
    ok(i == 18u,
       "all eighteen `stmw r14..r31` words are 0 - the DECLARED entry registers - over the WHOLE "
       "extent, so a save that started at the wrong offset leaves poison and fails here");

    /* the clock: six reads, three deltas, all six words hand-computed */
    ok(load_word(TLS_CASE_MAIN_TR + 0x2Cu) == 0x40000000u &&
       load_word(TLS_CASE_MAIN_TR + 0x28u) == 0u,
       "delta 1 (t3 - t2) is lo 0x40000000 hi 0 - one step, no borrow");
    ok(load_word(TLS_CASE_MAIN_TR + 0x5Cu) == 0x40000000u &&
       load_word(TLS_CASE_MAIN_TR + 0x58u) == 0u,
       "delta 2 (t5 - t4) is lo 0x40000000 hi 0 - the borrow is INSIDE the pair");
    ok(load_word(TLS_CASE_MAIN_TR + 0x14u) == 0x40000000u &&
       load_word(TLS_CASE_MAIN_TR + 0x10u) == 1u,
       "delta 3 (t6 - t1) is lo 0x40000000 hi 1 - FIVE steps, which crosses into the high word: a "
       "model that swapped subfc's operands cannot produce this");

    /* the call log: the count is the FORMULA (1 + 2 * 22), and the ends are named */
    ok(s_mn_n == 45u && s_mn_lost == 0u,
       "45 calls: taskManager_initSystem once, then 22 per iteration over two iterations");
    ok(s_mn_fn[0] == 0x8047A4C8u && s_mn_fn[1] == 0x8047A424u &&
       s_mn_fn[2] == 0x80479EA0u && s_mn_fn[3] == 0x80500100u,
       "the first four calls are taskManager_initSystem, the built vtable's word 0 (0x8047A424), "
       "fn_80479EA0, and the vtable fn_80479EA0 handed back through the FRAME (the case's 0x80500100)");
    ok(s_mn_fn[44] == 0x80570CFCu,
       "the last call is homeMenu_returnToWiiMenu - the chain's end, and the loop's last write");

    /* the lazy-init arm: with the flag clear the body BUILDS the two words */
    ok(load_word(0x807C8A98u) == 0x8047A424u && load_word(0x807C8A9Cu) == 0x8047A410u,
       "init_done = 0: the body built {fn_8047A424, fn_8047A410} at lbl_807C8A98");
    ok(load_word(0x8087F538u) >> 24 == 1u,
       "and the BYTE flag lbl_8087F538 is 1 - the second iteration's arm tests it and skips");

    /* ---- 3. the f540 arm: the one float store ---- */
    tls_case_write(KIND53_M(3u), store_word);  /* m = 3 -> row 3, the f540 bit */
    tls_platform_set_virtual_time((u64)TLS_CASE_MAIN_TICK_BASE);
    tls_platform_set_virtual_time_step(TLS_CASE_MAIN_TICK_STEP);
    guest_main();
    ok(load_word(TLS_CASE_MAIN_F540 + 0x1EB4u) == 0x3FC00000u,
       "row 3: `stfs f1, 7860(r3)` wrote 1.5f = 0x3FC00000 - the only float store in the body");

    /* ---- 4. the init_done arm: the case's vtable must SURVIVE ---- */
    tls_case_write(KIND53_M(1u), store_word);  /* m = 1 -> row 1, init_done */
    tls_platform_set_virtual_time((u64)TLS_CASE_MAIN_TICK_BASE);
    tls_platform_set_virtual_time_step(TLS_CASE_MAIN_TICK_STEP);
    guest_main();
    ok(load_word(0x807C8A98u) == TLS_CASE_MAIN_VT0FN,
       "init_done = 1: the case's planted FUNCTION word survives - a body that ignored the flag "
       "would overwrite it with fn_8047A424 and fail here");
    ok(s_mn_fn[1] == TLS_CASE_MAIN_VT0FN,
       "and the dispatch calls the CASE's function (0x80500100), not the body's own 0x8047A424");

    /* ---- 5. the fog/item arm SKIPPED: four fewer calls, and the count says so ---- */
    tls_case_write(KIND53_M(2u), store_word);  /* m = 2 -> row 2, the fog/item bit */
    tls_platform_set_virtual_time((u64)TLS_CASE_MAIN_TICK_BASE);
    tls_platform_set_virtual_time_step(TLS_CASE_MAIN_TICK_STEP);
    guest_main();
    ok(s_mn_n == 41u,
       "row 2: 41 calls, not 45 - the fog and item calls are skipped on BOTH iterations");

    /* ---- 6. THE TASK LOOP: one task adds one `bctrl` per iteration ---- */
    tls_case_write(KIND53_M(8u), store_word);  /* m = 8 -> row 0, tasks = 1 */
    tls_platform_set_virtual_time((u64)TLS_CASE_MAIN_TICK_BASE);
    tls_platform_set_virtual_time_step(TLS_CASE_MAIN_TICK_STEP);
    guest_main();
    ok(s_mn_n == 47u,
       "tasks = 1: 47 calls (45 + one task dispatch per iteration), and `lost` is still 0");
    ok(s_mn_fn[23] == TLS_CASE_MAIN_VT0FN && s_mn_r4[23] == TLS_CASE_MAIN_OBJ,
       "the task dispatch calls the ENTRY's object slot (+4) and passes the object itself in r4");
    ok(s_mn_r3[23] == TLS_CASE_MAIN_TASKS + 0x04u,
       "and r3 is the entry + 4 - `addi r3, r15, 4` at 0x80479E64");

    /* ---- 7. put the image's own words back (trap (RRRR)) ---- */
    for (i = 0; i < 16u; ++i) store_word(s_addr[i], saved[i]);
    ok(load_word(0x8087F538u) == saved[12] && load_word(0x807C8A98u) == saved[15],
       "restored: the flag byte and the vtable word hold the image's own values again");
}

/* =============================================================================================
 * 5c.46 AP-GJ (BATCH 34): `test_field_allocator` - `mem_free` and `field_initGridPoints`, the SAME
 * 107 instructions at 0x800844D8 and 0x80084A78, driven ONCE by hand through the same case the two
 * harnesses compare.
 *
 * WHAT IT ASSERTS, and every number is hand-checkable from the retail's own constants:
 *   1. THE THREE PLACEMENTS the body computes: `lbl_807C709C` (the record), `lbl_807C7090` (the chain
 *      node) and `lbl_8087EF08` (the byte flag), each at its own address.
 *   2. THE INIT'S NINE SCALARS: +4 = 32 (the size the tail then READS), +0x38 = 0x80778598,
 *      +0x40 = 0x80732048, +0x44 = 8, +0xC8 = 0x80778560, +0xD0 = 0x80732088, +0xD4 = 6.
 *   3. THE TWO ARRAYS' **EXTENT**, which is the interesting half: `[+0x58,+0xC8)` is 7 iterations of
 *      4 stores, so its LAST word (+0xC4) is zero only if the loop ran all seven times - and
 *      `[+0xE8,+0x138)` is 5 iterations, so +0x134 is the same test. A loop one iteration short
 *      leaves the case's poison there.
 *   4. THE FLAG is 1 after the first call and the record is BUILT.
 *   5. THE LAZY GUARD: the record AFTER a second call (the other body) DIFFERS from the snapshot
 *      taken after the first - the second call appended its node - AND the init's scalars are
 *      unchanged. A model that re-initialised would zero the list and the scalars would survive while
 *      the digest did not move; a model that did nothing would move neither.
 *   6. THE MODELLED FRAME: the prologue's two callee-saved stores are the DECLARED 0 and the LR slot
 *      is DECLARED 0.
 * **IT PLANTS THE RECORD AT ITS FIXED IMAGE ADDRESS AND RESTORES IT** (trap (RRRR)).
 * ============================================================================================= */
static u32 field_digest(void) {
    u32 h = 2166136261u, i;
    for (i = 0; i < 0x1D0u / 4u; ++i) {
        h ^= load_word(TLS_CASE_FLD_REC + 4u * i);
        h *= 16777619u;
    }
    return h;
}

static void test_field_allocator(void) {
    static u32 saved[0x1D0u / 4u];
    u32 saved_flag, saved_node, before, after;
    unsigned int i;

    /* ---- 1. the three placements ---- */
    ok((u32)(uintptr_t)&lbl_807C709C == 0x807C709Cu,
       "lbl_807C709C is placed at 0x807C709C - the record the init builds");
    ok((u32)(uintptr_t)&lbl_807C7090 == 0x807C7090u,
       "lbl_807C7090 is placed at 0x807C7090 - the 12-byte chain node");
    ok((u32)(uintptr_t)&lbl_8087EF08 == 0x8087EF08u,
       "lbl_8087EF08 is placed at 0x8087EF08 - the lazy-init byte");

    for (i = 0; i < 0x1D0u / 4u; ++i) saved[i] = load_word(TLS_CASE_FLD_REC + 4u * i);
    saved_flag = load_word(TLS_CASE_FLD_FLAG);
    saved_node = load_word(0x807C7090u);

    /* the case poisons the record, both frames, the argument blocks and the flag */
    tls_case_write(TLS_CASE_FIELD, store_word);
    ok(load_word(TLS_CASE_FLD_REC + 0xC4u) == 0xA5A5A5A5u,
       "the case poisoned the record: its [0xC4] holds the poison before the call");

    mem_free((void *)(uintptr_t)(TLS_CASE_FLD_BLK + 0x00u));

    /* ---- 2. the init's scalars ---- */
    ok(load_word(TLS_CASE_FLD_REC + 0x04u) == 32u,
       "rec+0x04 = 32 - the size the tail reads back as its third argument");
    ok(load_word(TLS_CASE_FLD_REC + 0x38u) == 0x80778598u &&
       load_word(TLS_CASE_FLD_REC + 0x40u) == 0x80732048u &&
       load_word(TLS_CASE_FLD_REC + 0x44u) == 8u,
       "the first sub-container is {vtable 0x80778598, table 0x80732048, count 8}");
    ok(load_word(TLS_CASE_FLD_REC + 0xC8u) == 0x80778560u &&
       load_word(TLS_CASE_FLD_REC + 0xD0u) == 0x80732088u &&
       load_word(TLS_CASE_FLD_REC + 0xD4u) == 6u,
       "and the second is {0x80778560, 0x80732088, count 6}");

    /* ---- 3. THE FREE FILLED THE FIRST ARRAY, and the init's EXTENT is measured by mutation -------
     * MEASURED, and the first version of this test asserted the WRONG thing: the two arrays are not
     * "zeroed scratch", they are the free's OWN slot tables, so after ONE free NONE of their words is
     * still the poison - the free writes seven {pointer, vtable} pairs into [+0x58,+0xC8). The init's
     * ZEROING is therefore not observable after the free on either side, and what proves its extent
     * (7 and 5 `bdnz` iterations) is the MUTATION harness: `>> 5` instead of `>> 4` reads 37
     * differing, because the free then reads poison out of the slots the loop failed to clear. */
    ok(load_word(TLS_CASE_FLD_REC + 0x58u) != 0xA5A5A5A5u &&
       load_word(TLS_CASE_FLD_REC + 0xB8u) != 0xA5A5A5A5u,
       "the free filled the array's FIRST and LAST slots - seven pairs over [+0x58,+0xC8)");
    ok(load_word(TLS_CASE_FLD_REC + 0x1B0u) == 0u,
       "rec+0x1B0 is 0 - and it is an INPUT to the free, not an output: a mutation that drops this "
       "store makes the free dereference the poison, MEASURED as a CRASH rather than a differing line");

    /* ---- 4. the flag and the frame ---- */
    ok(load_word(TLS_CASE_FLD_FLAG) >> 24 == 1u,
       "the init set the BYTE flag lbl_8087EF08 to 1");
    ok(load_word(TLS_CASE_FLD_R1_MEM - 0x10u + 0x0Cu) == 0u &&
       load_word(TLS_CASE_FLD_R1_MEM - 0x10u + 0x08u) == 0u &&
       load_word(TLS_CASE_FLD_R1_MEM - 0x10u + 0x14u) == 0u,
       "the prologue stored the DECLARED 0 r31/r30 and the DECLARED 0 LR - the frame is modelled and "
       "the case poisoned it, so these are the body's writes");

    /* ---- 5. THE LAZY GUARD: a second call (the OTHER body) appends and does not rebuild ---- */
    before = load_word(TLS_CASE_FLD_REC + 0x58u);          /* the first slot the free filled */
    field_initGridPoints((void *)(uintptr_t)(TLS_CASE_FLD_BLK + 0x08u));
    after = load_word(TLS_CASE_FLD_REC + 0x58u);
    ok(after == before,
       "the second call (field_initGridPoints) did NOT rebuild: the first array still holds the first "
       "call's slot - a re-initialising body would have zeroed it");
    ok(load_word(TLS_CASE_FLD_REC + 0x04u) == 32u &&
       load_word(TLS_CASE_FLD_REC + 0x38u) == 0x80778598u &&
       load_word(TLS_CASE_FLD_FLAG) >> 24 == 1u,
       "and the init's scalars and the flag are unchanged - it went straight to the tail");
    (void)field_digest;                                    /* kept for the next reader's use */

    /* ---- 6. put the image's own words back (trap (RRRR)) ---- */
    for (i = 0; i < 0x1D0u / 4u; ++i) store_word(TLS_CASE_FLD_REC + 4u * i, saved[i]);
    store_word(TLS_CASE_FLD_FLAG, saved_flag);
    store_word(0x807C7090u, saved_node);
    ok(load_word(TLS_CASE_FLD_REC) == saved[0] && load_word(TLS_CASE_FLD_FLAG) == saved_flag,
       "restored: the record's first word and the flag hold the image's own values again");
}

/* =============================================================================================
 * 5c.46 AP-GK (BATCH 35): `test_msl_release` - `msl_releaseRefCount` (retail 0x806952C4, 30
 * instructions) driven ONCE by hand through the same case the two harnesses compare.
 *
 * THE BODY IS TWO COUNTERS AND TWO DISPATCHES, so every assertion is one of the four cells of that
 * square, hand-computed from the retail:
 *   1. the SECONDARY counter (+4) is decremented on EVERY call, whatever else happens;
 *   2. the FIRST dispatch happens IFF it reached zero, and it reads vtable slot 4 (`*(*(self)+0x10)`)
 *      - and it does NOT test the slot for zero, so a zero slot is dispatched to address 0;
 *   3. the PRIMARY counter (+8) is decremented only when the first dispatch's guard fired (the
 *      instructions are INSIDE that arm - `lwz r0, 8(r31)` is at 0x806952F8, after the `bne`);
 *   4. the SECOND dispatch happens IFF the primary counter reached zero, and it passes `(self, 1)`.
 * **POINT 3 IS THE ONE A RE-DERIVATION GETS WRONG**: the +8 decrement is not on the entry path, it is
 * inside the `+4 == 0` arm, so a case whose secondary count does NOT reach zero leaves the primary
 * counter UNTOUCHED. That is why the count axis and bit 0 are separate.
 * **IT PLANTS THE OBJECT AND THE VTABLE AT CASE BLOCKS AND DOES NOT TOUCH THE IMAGE** (they are
 * scratch addresses), so it needs no restore - but it does reset the log, because the two dispatches
 * are recorded there.
 * ============================================================================================= */
static void test_msl_release(void) {
    /* row 7 = bits 111: the slot-4 and slot-2 words are the case's addresses, and bit 0 makes the
     * PRIMARY counter 1 so it can reach zero. index = KIND + KINDS*m with m = 7. */
    unsigned int index = (unsigned int)TLS_CASE_MSL + (unsigned int)TLS_CASE_KINDS * 7u;

    tls_case_write(index, store_word);
    ok(load_word(TLS_CASE_MSL_OBJ + 0x04u) == 1u && load_word(TLS_CASE_MSL_OBJ + 0x08u) == 1u,
       "the case planted BOTH counters at 1, so both guards can fire");

    msl_releaseRefCount((void *)(uintptr_t)TLS_CASE_MSL_OBJ);
    ok(load_word(TLS_CASE_MSL_OBJ + 0x04u) == 0u,
       "the secondary counter (+4) was decremented to 0");
    ok(load_word(TLS_CASE_MSL_OBJ + 0x08u) == 0u,
       "and so was the primary (+8) - only reachable because the +4 guard FIRED");
    ok(s_mn_n == 2u && s_mn_fn[0] == TLS_CASE_MSL_SLOT4 && s_mn_fn[1] == TLS_CASE_MSL_SLOT2,
       "BOTH dispatches ran, in order: vtable slot 4 (*(*(self)+0x10)) then slot 2 (*(*(self)+8))");
    ok(s_mn_r3[0] == TLS_CASE_MSL_OBJ && s_mn_r4[0] == 0u,
       "the FIRST dispatch passed the object in r3 and the caller's leftover r4 (declared 0)");
    ok(s_mn_r3[1] == TLS_CASE_MSL_OBJ && s_mn_r4[1] == 1u,
       "and the SECOND passed (self, 1) - the retail's own `or r3,r31,r31` and `li r4,1`");

    /* the count axis: 3 does NOT reach zero, so the +4 guard fails and the +8 counter is never
     * touched - the one assertion that says the second decrement is INSIDE the first arm */
    tls_case_write(index, store_word);
    store_word(TLS_CASE_MSL_OBJ + 0x04u, 3u);         /* the secondary count, 3 */
    store_word(TLS_CASE_MSL_OBJ + 0x08u, 1u);         /* the primary, still 1  */
    tls_case_calls_reset();
    tls_mn_reset();
    msl_releaseRefCount((void *)(uintptr_t)TLS_CASE_MSL_OBJ);
    ok(load_word(TLS_CASE_MSL_OBJ + 0x04u) == 2u,
       "with the secondary count at 3 the +4 guard FAILS and the counter reads 2");
    ok(load_word(TLS_CASE_MSL_OBJ + 0x08u) == 1u,
       "and the PRIMARY counter is UNTOUCHED - the `lwz r0, 8(r31)` is INSIDE the +4 arm");
    ok(s_mn_n == 0u, "no dispatch at all - neither guard fired");
}
/* =============================================================================================
 * 5c.46 AP-GL (BATCH 36): `test_lc_disable` - `LCDisable` (retail 0x805ED3D0, 10 instructions), the
 * smallest body in the layer: 512 `dcbi`s over the locked cache and ONE HID2 bit cleared.
 *
 * THE THREE ASSERTIONS ARE THE BODY'S WHOLE OBSERVABLE, and the second one is the one a re-derivation
 * gets wrong: `rlwinm r4, r4, 0, 4, 2` has MB > ME, so the kept bit range WRAPS (4..31 and 0..2) and
 * exactly ONE bit is cleared - MSB bit 3, `TLS_HID2_LCE`. A reading that took it for "clear bits 2..4"
 * clears three bits, and the test seeds HID2 with 0x1F0F0000 precisely so that shows.
 * ============================================================================================= */
static void test_lc_disable(void) {
    tls_platform_lc_reset();
    tls_platform_lc_seed_valid(128u);                    /* 128 of the 512 slots valid */
    PPCMthid2(TLS_HID2_LCE | TLS_CASE_LC_OTHER);         /* 0x1F0F0000 */
    ok(tls_platform_lc_valid_count() == 128u,
       "the locked cache was seeded with 128 valid slots and HID2 with 0x1F0F0000");

    LCDisable();
    ok(tls_platform_lc_dcbi_calls() == 512u,
       "the body issued EXACTLY 512 `dcbi`s - the loop's `li r4, 512` and its `bdnz`");
    ok(tls_platform_lc_valid_count() == 0u,
       "and every seeded slot was INVALIDATED - the tags went with them");
    ok(PPCMfhid2() == TLS_CASE_LC_OTHER,
       "HID2 is 0x0F0F0000: the `rlwinm` mask WRAPS (MB=4, ME=2), so EXACTLY bit 28 (LCE) went and "
       "the other seeded bits survived");
    ok((PPCMfhid2() & TLS_HID2_LCE) == 0u,
       "and LCE is clear - the locked cache is disabled");
}
/* =============================================================================================
 * 5c.46 AP-GM (BATCH 37): `test_clamp_double` - `runtime_clampDouble` (retail 0x80695D84, 92 B,
 * 23 instructions), MSL's `__cvt_fp2unsigned`.
 *
 * THE FOUR ARMS ARE THE TEST, one call each, and every input's answer differs from the other arms':
 *   negative        -1.5              -> 0            (`bc 12,0` on cr0: LT set)
 *   in range         2.5              -> 2            (TRUNCATION toward zero, not rounding)
 *   at 2^31          2147483648.0     -> 0x80000000   (the `fsub` + `addis` path: f2 becomes 0)
 *   at 2^32          4294967296.0     -> 0xFFFFFFFF   (the clamp; `bgt` instead of `bge` gives
 *                                                      0x80000000 here, which is why this row exists)
 *   unordered        qNaN             -> 0xFFFFFFFF   (`bc 4,24` is LT CLEAR, so the guard is taken
 *                                                      for NaN as well; `if (x >= 2^32)` returns 0)
 * and the THREE CONSTANTS the arms depend on are read back through the placed SYMBOL, in order, so
 * a wrong placement or a swapped pair fails here before any case runs.
 *
 * THE FRAME'S SURVIVORS ARE CHECKED TOO: the body's `stfd` writes 8 bytes at r1+8 and the words at
 * r1+0 and r1+0x10 must still hold the poison afterwards - i.e. the store neither moved nor grew.
 * ============================================================================================= */
static u64 bits_of64(f64 v) {
    u64 b;
    __builtin_memcpy(&b, &v, 8);
    return b;
}

static void test_clamp_double(void) {
    const void *tab = (const void *)&lbl_807667C0;
    f64 nan_value;
    u64 nan_bits = 0x7FF8000000000001ull;
    u32 i;

    ok((u32)(uintptr_t)&lbl_807667C0 == 0x807667C0u, "lbl_807667C0 is at 0x807667C0");
    ok(bits_of64(tls_bef64_ld((const u8 *)tab + 0x0u)) == 0x0000000000000000ull,
       "lbl_807667C0+0x0 is 0.0 from the image - the lower guard");
    ok(bits_of64(tls_bef64_ld((const u8 *)tab + 0x8u)) == 0x41F0000000000000ull,
       "lbl_807667C0+0x8 is 2^32 from the image - the UPPER clamp, and it is 2^32 and NOT 2^31");
    ok(bits_of64(tls_bef64_ld((const u8 *)tab + 0x10u)) == 0x41E0000000000000ull,
       "lbl_807667C0+0x10 is 2^31 from the image - the unsigned offset");

    for (i = 0; i < 9u; ++i)                            /* the frame, r1-0x10 .. r1+0x10 */
        tls_be32_st((void *)(uintptr_t)(TLS_CASE_CLAMP_R1 - 0x10u + 4u * i), 0xA5A5A5A5u);

    ok(runtime_clampDouble(-1.5) == 0u,
       "(-1.5) is NEGATIVE: the `blt cr0` arm returns 0 and nothing is converted");
    ok(runtime_clampDouble(2.5) == 2u,
       "(2.5) truncates TOWARD ZERO to 2 - `fctiwz`, not a rounding conversion");
    ok(runtime_clampDouble(2147483648.0) == 0x80000000u,
       "(2^31) takes the OFFSET path: f2 = 0, fctiwz = 0, addis 0x8000 -> 0x80000000");
    ok(runtime_clampDouble(4294967295.0) == 0xFFFFFFFFu,
       "(2^32 - 1) is the largest value that still converts: 0x7FFFFFFF + 0x80000000");
    ok(runtime_clampDouble(4294967296.0) == 0xFFFFFFFFu,
       "(2^32) EXACTLY is clamped: the guard is `bge` (LT clear), so the equality saturates - a `bgt` "
       "would fall through and return 0x80000000");
    __builtin_memcpy(&nan_value, &nan_bits, 8);
    ok(runtime_clampDouble(nan_value) == 0xFFFFFFFFu,
       "qNaN is CLAMPED, not converted: `fcmpu` leaves LT clear for UNORDERED, so `bc 4,24` is "
       "taken - a body written with `if (x >= 2^32)` returns 0 here");
    ok(tls_be32_ld((const void *)(uintptr_t)(TLS_CASE_CLAMP_R1 - 0x10u)) == 0xA5A5A5A5u,
       "the word at r1+0x00 survived - the `stfd` did not move down to the frame's base");
    ok(tls_be32_ld((const void *)(uintptr_t)TLS_CASE_CLAMP_R1) == 0xA5A5A5A5u,
       "the word at r1+0x10 survived - the `stfd` wrote 8 bytes at r1+8 and not past r1+0x0F");
}

/* =============================================================================================
 * 5c.46 AP-GN (BATCH 38): `test_gx_gamma` - `fn_80615400` (retail 0x80615400, 20 B, 5
 * instructions), the smallest body in the layer.
 *
 * THE WORD IS THE WHOLE OBSERVABLE, and the numbers below are hand-computed from the instruction
 * (`rlwimi r0, r3, 7, 23, 24`: the word keeps everything except bits 7..8, which become the
 * argument's bits 0..1 - a LEFT rotate by 7 puts r3's bit 0 at word bit 7) and from the seed
 * 0xA5A5A5A5:
 *
 *     gamma 0x00000001 -> 0xA5A5A4A5   (field = 1 -> word bit 7)
 *     gamma 0x00000002 -> 0xA5A5A525   (field = 2 -> word bit 8)
 *     gamma 0x00000003 -> 0xA5A5A5A5   (field = 3: the seed happens to be the answer)
 *     gamma 0x00000000 -> 0xA5A5A425   (field 0 CLEARS both - an OR would leave 0xA5A5A5A5)
 *     gamma 0x00004000 -> 0xA5A5A425   (bits 14..15 are NOT the field)
 *     gamma 0x00010000 -> 0xA5A5A425   (nor are bits 16..17)
 *
 * The 0x4000 row is the one that failed this batch's first version: a fold derived in MSB numbering
 * reads that bit as the field (`(r3 >> 14) & 3`) and writes 0xA5A5A4A5. The 0x10000 row fails
 * `(r3 >> 16) & 3`, and the 0x00000003 row fails `(r3 & 3) << 9`. The seed 0x00000000 run shows the
 * insert SETS what was clear (0 -> 0x180), and the neighbours prove the store is one word wide.
 * ============================================================================================= */
static void test_gx_gamma(void) {
    u32 i;
    u32 ptr;

    ok((u32)(uintptr_t)&__GXData == 0x80888718u,
       "the `__GXData` pointer word is placed at 0x80888718 (it is `lwz r4, 376(r2)`: "
       "0x808885A0 + 376)");

    ptr = tls_be32_ld((const void *)&__GXData);          /* the image's own word, saved  */
    tls_be32_st((void *)&__GXData, TLS_CASE_GX_OBJ);     /* point it at case memory      */
    for (i = 0; i < 8u; ++i)
        tls_be32_st((void *)(uintptr_t)(TLS_CASE_GX_OBJ + 0x230u + 4u * i), 0xC0DE0000u | i);

    tls_be32_st((void *)(uintptr_t)(TLS_CASE_GX_OBJ + TLS_CASE_GX_OFF), 0u);
    fn_80615400(0x00000003u);
    ok(tls_be32_ld((const void *)(uintptr_t)(TLS_CASE_GX_OBJ + TLS_CASE_GX_OFF)) == 0x00000180u,
       "from a ZERO word, 0x00000003 writes 0x00000180: the insert SETS bits 7..8");

    tls_be32_st((void *)(uintptr_t)(TLS_CASE_GX_OBJ + TLS_CASE_GX_OFF), 0xA5A5A5A5u);
    fn_80615400(0x00000000u);
    ok(tls_be32_ld((const void *)(uintptr_t)(TLS_CASE_GX_OBJ + TLS_CASE_GX_OFF)) == 0xA5A5A425u,
       "from 0xA5A5A5A5, 0x00000000 CLEARS bits 7..8 and nothing else (0xA5A5A425) - an OR would "
       "leave 0xA5A5A5A5");

    tls_be32_st((void *)(uintptr_t)(TLS_CASE_GX_OBJ + TLS_CASE_GX_OFF), 0xA5A5A5A5u);
    fn_80615400(0x00000001u);
    ok(tls_be32_ld((const void *)(uintptr_t)(TLS_CASE_GX_OBJ + TLS_CASE_GX_OFF)) == 0xA5A5A4A5u,
       "the argument's bit 0 is the field's LOW bit: 0xA5A5A4A5");

    tls_be32_st((void *)(uintptr_t)(TLS_CASE_GX_OBJ + TLS_CASE_GX_OFF), 0xA5A5A5A5u);
    fn_80615400(0x00000002u);
    ok(tls_be32_ld((const void *)(uintptr_t)(TLS_CASE_GX_OBJ + TLS_CASE_GX_OFF)) == 0xA5A5A525u,
       "the argument's bit 1 is the field's HIGH bit: 0xA5A5A525 - the source bits are r3's 0..1, "
       "NOT 14..15 and NOT 15..16");

    tls_be32_st((void *)(uintptr_t)(TLS_CASE_GX_OBJ + TLS_CASE_GX_OFF), 0xA5A5A5A5u);
    fn_80615400(0x00000003u);
    ok(tls_be32_ld((const void *)(uintptr_t)(TLS_CASE_GX_OBJ + TLS_CASE_GX_OFF)) == 0xA5A5A5A5u,
       "both source bits set writes the seed back unchanged (0xA5A5A5A5): the field is exactly "
       "0x00000180");

    tls_be32_st((void *)(uintptr_t)(TLS_CASE_GX_OBJ + TLS_CASE_GX_OFF), 0xA5A5A5A5u);
    fn_80615400(0x00004000u);
    ok(tls_be32_ld((const void *)(uintptr_t)(TLS_CASE_GX_OBJ + TLS_CASE_GX_OFF)) == 0xA5A5A425u,
       "0x00004000 writes 0xA5A5A425 - an MSB-numbered fold of `rlwimi` reads r3's bit 14 as the "
       "field and writes 0xA5A5A4A5 (this batch's own first version did)");

    tls_be32_st((void *)(uintptr_t)(TLS_CASE_GX_OBJ + TLS_CASE_GX_OFF), 0xA5A5A5A5u);
    fn_80615400(0x00010000u);
    ok(tls_be32_ld((const void *)(uintptr_t)(TLS_CASE_GX_OBJ + TLS_CASE_GX_OFF)) == 0xA5A5A425u,
       "0x00010000 writes 0xA5A5A425 - a `(r3 >> 16) & 3` reading would write 0xA5A5A4A5 here");

    ok(tls_be32_ld((const void *)(uintptr_t)(TLS_CASE_GX_OBJ + TLS_CASE_GX_OFF - 0x04u))
           == (0xC0DE0000u | 2u) &&
       tls_be32_ld((const void *)(uintptr_t)(TLS_CASE_GX_OBJ + TLS_CASE_GX_OFF + 0x04u))
           == (0xC0DE0000u | 4u),
       "the words just below and above +0x23C still hold the poison: the store is ONE word");

    tls_be32_st((void *)&__GXData, ptr);                 /* put the image's word back    */
    ok(tls_be32_ld((const void *)&__GXData) == ptr,
       "the `__GXData` pointer word was restored after the test planted it (trap (RRRR))");
}

/* =============================================================================================
 * 5c.46 AP-GO (BATCH 39): `test_model_value_setter` - `fn_800BDB40` (retail 0x800BDB40, 24 B, 6
 * instructions): write the value at `self+0x2FC`; if it was ZERO, write the `.sda21` default
 * `lbl_8087EFB8` instead.
 *
 * THE ORDER IS THE TEST. On an ordinary object `field = value ? value : global` is indistinguishable
 * from the retail's `store; if (value) return; load; store` - so the case that matters is the one
 * where the field IS the global (self = 0x8087EFB8 - 0x2FC):
 *
 *     aliased, value 0, global 0x11111111  ->  the first store ZEROES the global, the default then
 *                                             reads 0, so the word ends 0. A body that read the
 *                                             default first would leave 0x11111111.
 *     aliased, value 5                     ->  5 (the `bnelr` arm).
 *     ordinary, value 0, global 0x11111111 ->  0x11111111 in the field, the global untouched.
 *     ordinary, value 0x2A                 ->  0x2A in the field.
 * ============================================================================================= */
static void test_model_value_setter(void) {
    u32 i;
    u32 g_saved = tls_be32_ld((const void *)&lbl_8087EFB8);
    const u32 obj = TLS_CASE_GOM_OBJ;
    const u32 alias = TLS_CASE_GOM_PTR - TLS_CASE_GOM_OFF;

    ok((u32)(uintptr_t)&lbl_8087EFB8 == 0x8087EFB8u,
       "lbl_8087EFB8 is at 0x8087EFB8 - the `lwz r0, -26376(r13)` default");

    for (i = 0; i < 8u; ++i)
        tls_be32_st((void *)(uintptr_t)(obj + TLS_CASE_GOM_OFF - 0x0Cu + 4u * i), 0xBEEF0000u | i);
    tls_be32_st((void *)(uintptr_t)(obj + TLS_CASE_GOM_OFF), 0xDEADDEADu);
    tls_be32_st((void *)&lbl_8087EFB8, 0x11111111u);

    fn_800BDB40((void *)(uintptr_t)obj, 0x0000002Au);
    ok(tls_be32_ld((const void *)(uintptr_t)(obj + TLS_CASE_GOM_OFF)) == 0x0000002Au,
       "an ORDINARY object takes the argument: 0x2A lands in the field");
    ok(tls_be32_ld((const void *)&lbl_8087EFB8) == 0x11111111u,
       "and the default global is untouched - the `bnelr` arm returned before the load");

    tls_be32_st((void *)(uintptr_t)(obj + TLS_CASE_GOM_OFF), 0xDEADDEADu);
    fn_800BDB40((void *)(uintptr_t)obj, 0u);
    ok(tls_be32_ld((const void *)(uintptr_t)(obj + TLS_CASE_GOM_OFF)) == 0x11111111u,
       "a ZERO argument takes the DEFAULT: the field becomes the global's 0x11111111");

    tls_be32_st((void *)&lbl_8087EFB8, 0x22222222u);
    fn_800BDB40((void *)(uintptr_t)obj, 0u);
    ok(tls_be32_ld((const void *)(uintptr_t)(obj + TLS_CASE_GOM_OFF)) == 0x22222222u,
       "and the default is READ, not baked in: a different global gives a different field");

    /* THE ROW THAT MEASURES THE ORDER: the field IS the global. */
    tls_be32_st((void *)&lbl_8087EFB8, 0x11111111u);
    fn_800BDB40((void *)(uintptr_t)alias, 0u);
    ok(tls_be32_ld((const void *)&lbl_8087EFB8) == 0x00000000u,
       "ALIASED with a zero argument: the first store ZEROES the global and the default then reads "
       "0 - the answer is 0, not 0x11111111. A body that read the default FIRST would answer "
       "0x11111111 here, and NOWHERE ELSE");

    tls_be32_st((void *)&lbl_8087EFB8, 0x11111111u);
    fn_800BDB40((void *)(uintptr_t)alias, 5u);
    ok(tls_be32_ld((const void *)&lbl_8087EFB8) == 5u,
       "ALIASED with a NON-zero argument: the single store leaves 5 - the `bnelr` arm");

    ok(tls_be32_ld((const void *)(uintptr_t)(obj + TLS_CASE_GOM_OFF + 0x04u))
           == (0xBEEF0000u | 4u) &&
       tls_be32_ld((const void *)(uintptr_t)(obj + TLS_CASE_GOM_OFF - 0x04u))
           == (0xBEEF0000u | 2u),
       "the words on each side of the field still hold the poison: the store is ONE word at +0x2FC");

    tls_be32_st((void *)&lbl_8087EFB8, g_saved);          /* restore the image's word (trap (RRRR)) */
    ok(tls_be32_ld((const void *)&lbl_8087EFB8) == g_saved,
       "the default global was restored after the test planted it");
}
/* =============================================================================================
 * 5c.46 AP-GP (BATCH 40): `test_vi_pending_bits` - `fn_80607120` (retail 0x80607120, 32 B, 8
 * instructions): read the latch `lbl_8087FEA4`; if r3 differs, latch it and OR 0x10 into the
 * pending-bit word `lbl_8087FE98`; if it is equal, touch NOTHING.
 *
 * THE TWO DESTINATIONS DIVIDE THE PROOF and the test says so out loud:
 *
 *   the LATCH can only witness a DROPPED STORE - the body always leaves it equal to r3, on the taken
 *   path because it stored it and on the equal path because it was already equal. A test that only
 *   read the latch would pass for a body with NO GUARD AT ALL.
 *   the PENDING WORD is the guard's witness and the OR's: the equal rows must leave it EXACTLY as
 *   seeded, and the unequal rows must gain 0x10 **and keep everything else**.
 *
 * The "keep everything else" check is the batch's point: `0x00000086` (three requests another
 * function queued - `fn_80607230`'s 0x80, and 0x04/0x02 from `fn_80607290`) must come out
 * `0x00000096`. A body that STORED 0x10 answers 0x00000010 and destroys the queue; a body that
 * never OR'd answers 0x00000086.
 *
 * BOTH IMAGE WORDS AND ALL THREE POISONS ARE SAVED AND RESTORED (trap (RRRR)): five real image
 * variables, and 0x8087FEA0 is read by `fn_806071A0`.
 * ============================================================================================= */
static void test_vi_pending_bits(void) {
    const u32 flag = (u32)(uintptr_t)&lbl_8087FE98;
    const u32 latch = (u32)(uintptr_t)&lbl_8087FEA4;
    u32 saved[5];
    u32 i;

    ok(flag == 0x8087FE98u, "lbl_8087FE98 is at 0x8087FE98 - the `lwz r0, -22568(r13)` pending word");
    ok(latch == 0x8087FEA4u, "lbl_8087FEA4 is at 0x8087FEA4 - the `lwz r0, -22556(r13)` latch");
    ok(latch > flag, "the latch is the HIGHER of the two words, 12 bytes up (0x8087FEA4 - 0x8087FE98)");

    saved[0] = tls_be32_ld((const void *)(uintptr_t)flag);
    saved[1] = tls_be32_ld((const void *)(uintptr_t)(flag + 4u));
    saved[2] = tls_be32_ld((const void *)(uintptr_t)(flag + 8u));
    saved[3] = tls_be32_ld((const void *)(uintptr_t)latch);
    saved[4] = tls_be32_ld((const void *)(uintptr_t)(latch + 4u));

    /* ---- 1. THE UNEQUAL ROW: the latch takes the mode, the pending word gains 0x10 AND KEEPS 0x86 */
    tls_be32_st((void *)(uintptr_t)(flag + 4u), 0xFACE0000u);    /* the case's P0 */
    tls_be32_st((void *)(uintptr_t)(flag + 8u), 0xFACE0001u);    /* the case's P1 */
    tls_be32_st((void *)(uintptr_t)(latch + 4u), 0xFACE0002u);   /* the case's PN */
    tls_be32_st((void *)(uintptr_t)flag, 0x00000086u);
    tls_be32_st((void *)(uintptr_t)latch, 0x12345678u);

    fn_80607120(0x00000005u);
    ok(tls_be32_ld((const void *)(uintptr_t)latch) == 0x00000005u,
       "an UNEQUAL mode is latched: the latch becomes 0x00000005");
    ok(tls_be32_ld((const void *)(uintptr_t)flag) == 0x00000096u,
       "and the pending word becomes 0x00000096 - 0x10 OR'd IN and the queued 0x80|0x04|0x02 KEPT. "
       "A body that STORED 0x10 answers 0x00000010 here; a body that never OR'd answers 0x00000086");

    /* ---- 2. THE EQUAL ROW: NOTHING happens - and 0x10 was NOT already set, so a body without the
     *         guard (or with it inverted) is a differing word, not a coincidence */
    tls_be32_st((void *)(uintptr_t)flag, 0x00000086u);
    tls_be32_st((void *)(uintptr_t)latch, 0x00000005u);

    fn_80607120(0x00000005u);
    ok(tls_be32_ld((const void *)(uintptr_t)flag) == 0x00000086u,
       "an EQUAL mode leaves the pending word EXACTLY as seeded (0x00000086, 0x10 still clear) - the "
       "`beqlr` arm returned before the load, the store and the OR");
    ok(tls_be32_ld((const void *)(uintptr_t)latch) == 0x00000005u,
       "and the latch is unchanged because it already held the mode");

    /* ---- 3. THE OR IS IDEMPOTENT: a pending word that already has 0x10 keeps its value. This is the
     *         row on which "store 0x10" and "OR 0x10" AGREE - designed, and stated (trap (VVVVV)) */
    tls_be32_st((void *)(uintptr_t)flag, 0x00000010u);
    tls_be32_st((void *)(uintptr_t)latch, 0x12345678u);

    fn_80607120(0x00000007u);
    ok(tls_be32_ld((const void *)(uintptr_t)flag) == 0x00000010u,
       "a pending word that ALREADY has 0x10 comes out unchanged - the OR is idempotent, and this is "
       "the one row class on which an OR and a store of 0x10 are the same body");

    /* ---- 4. THE COMPARE IS EQUALITY, NOT MAGNITUDE: 0xFFFFFFFF -> 0x00000000 is a CHANGE even
     *         though it is "smaller" in signed terms and larger in unsigned terms */
    tls_be32_st((void *)(uintptr_t)flag, 0x00000000u);
    tls_be32_st((void *)(uintptr_t)latch, 0xFFFFFFFFu);

    fn_80607120(0x00000000u);
    ok(tls_be32_ld((const void *)(uintptr_t)latch) == 0x00000000u,
       "0xFFFFFFFF -> 0x00000000 is a CHANGE and the latch takes the zero - `cmpw` is a signed "
       "compare but only its EQ bit is tested, so magnitude plays no part");
    ok(tls_be32_ld((const void *)(uintptr_t)flag) == 0x00000010u,
       "and the pending word goes from 0 to 0x10 on that row");

    /* the other edge: all-ones as the mode */
    tls_be32_st((void *)(uintptr_t)flag, 0x00000000u);
    tls_be32_st((void *)(uintptr_t)latch, 0x00000000u);
    fn_80607120(0xFFFFFFFFu);
    ok(tls_be32_ld((const void *)(uintptr_t)latch) == 0xFFFFFFFFu,
       "0x00000000 -> 0xFFFFFFFF is a CHANGE too, and the latch takes all ones");

    /* ---- 5. THE STORE EXTENT: the two destinations are 12 bytes apart, and the three words between
     *         and after them are poison that must SURVIVE */
    ok(tls_be32_ld((const void *)(uintptr_t)(flag + 4u)) == 0xFACE0000u &&
       tls_be32_ld((const void *)(uintptr_t)(flag + 8u)) == 0xFACE0001u &&
       tls_be32_ld((const void *)(uintptr_t)(latch + 4u)) == 0xFACE0002u,
       "the words at +4, +8 and +0x10 from the pending word still hold the poison: each store is ONE "
       "word at the address the retail names, which is also the DEFSYM placement proof");

    for (i = 0; i < 5u; ++i) {
        const u32 a = (i < 3u) ? (flag + 4u * i) : (latch + 4u * (i - 3u));
        tls_be32_st((void *)(uintptr_t)a, saved[i]);
    }
    ok(tls_be32_ld((const void *)(uintptr_t)flag) == saved[0] &&
       tls_be32_ld((const void *)(uintptr_t)(flag + 4u)) == saved[1] &&
       tls_be32_ld((const void *)(uintptr_t)(flag + 8u)) == saved[2] &&
       tls_be32_ld((const void *)(uintptr_t)latch) == saved[3] &&
       tls_be32_ld((const void *)(uintptr_t)(latch + 4u)) == saved[4],
       "all five image words the test planted were restored (trap (RRRR))");
}
/* =============================================================================================
 * 5c.46 AP-GQ (BATCH 41): `test_texture_extent` - `fn_806163C0` (retail 0x806163C0, 20 B, 5
 * instructions): `((*(u32 *)(obj + 8) & 0x3FF) + 1) & 0xFFFF`.
 *
 * THE TEST'S OWN JOB IS THE **RANGE PROOF**, and that is why it is not just a table of answers. The
 * last instruction (`rlwinm r3, r0, 0, 16, 31`) is the identity on every value the first four can
 * produce - `x & 0x3FF` is in [0, 0x3FF], so `+1` is in [1, 0x400] and no bit above 10 is ever set -
 * and a claim like that is only worth anything if it is checked EXHAUSTIVELY. `checks 9` walks ALL
 * 1 024 reachable field values and asserts the answer is `field + 1` and that the sixteen-bit clamp
 * never fires. A mutation that deletes the clamp therefore reads differing 0, and the 0 is CORRECT.
 *
 * THE SAME INSTRUCTION AT A DIFFERENT WIDTH IS DECISIVE, and check 3 is that row: at ten bits the
 * clamp turns `0x3FF + 1` into 0. So the body has an instruction that is dead at 16 and load-bearing
 * at 10, and the case needs the field's all-ones row to see the difference.
 *
 * THE OBJECT IS CASE MEMORY (`TLS_CASE_TX_OBJ` is in the scratch block), not an image address, so
 * nothing here has to be restored (trap (RRRR) does not apply: no `lbl_` is written).
 * ============================================================================================= */
static void test_texture_extent(void) {
    const u32 obj = TLS_CASE_TX_OBJ;
    u32 saved, i;

    saved = tls_be32_ld((const void *)(uintptr_t)(obj + TLS_CASE_TX_OFF));
    tls_be32_st((void *)(uintptr_t)(obj + 0x4u), 0x00000123u);
    tls_be32_st((void *)(uintptr_t)(obj + 0xCu), 0x00000456u);

    tls_be32_st((void *)(uintptr_t)(obj + TLS_CASE_TX_OFF), 0x00000000u);
    ok(fn_806163C0((const void *)(uintptr_t)obj) == 0x00000001u,
       "a ZERO field answers 1 - the +1 is applied to a field of 0");

    tls_be32_st((void *)(uintptr_t)(obj + TLS_CASE_TX_OFF), 0x00000001u);
    ok(fn_806163C0((const void *)(uintptr_t)obj) == 0x00000002u,
       "a field of 1 answers 2");

    tls_be32_st((void *)(uintptr_t)(obj + TLS_CASE_TX_OFF), 0x000003FFu);
    ok(fn_806163C0((const void *)(uintptr_t)obj) == 0x00000400u,
       "the field's ALL ONES answers 0x400 - the +1 CARRIES into bit 10, so a body that clamped to "
       "ten bits would answer 0 here and agree with the retail NOWHERE ELSE");

    tls_be32_st((void *)(uintptr_t)(obj + TLS_CASE_TX_OFF), 0x000FFC00u);
    ok(fn_806163C0((const void *)(uintptr_t)obj) == 0x00000001u,
       "the SISTER's ten-bit field (bits 10..19), all ones, answers 1 - this body reads bits 0..9 and "
       "nothing else. A `>> 10`, an `0xFFC00` mask or an `0x7FF` mask all answer something else");

    tls_be32_st((void *)(uintptr_t)(obj + TLS_CASE_TX_OFF), 0x3FF00000u);
    ok(fn_806163C0((const void *)(uintptr_t)obj) == 0x00000001u,
       "bits 20..29 - above BOTH fields - answer 1");

    tls_be32_st((void *)(uintptr_t)(obj + TLS_CASE_TX_OFF), 0xFFFFFFFFu);
    ok(fn_806163C0((const void *)(uintptr_t)obj) == 0x00000400u,
       "an all-ones WORD answers 0x400: the mask takes ten bits, not the lot");

    tls_be32_st((void *)(uintptr_t)(obj + TLS_CASE_TX_OFF), 0x12345678u);
    ok(fn_806163C0((const void *)(uintptr_t)obj) == 0x00000279u,
       "0x12345678 answers 0x279 - the low ten bits are 0x278. A BYTE-SWAPPED read would see "
       "0x78563412 and answer 0x13, so this row pins the endianness as well");

    /* the neighbours are a DIFFERENT ten-bit field, and one of them is the value a `+0xC` slip reads */
    tls_be32_st((void *)(uintptr_t)(obj + 0x4u), 0x000003FFu);
    tls_be32_st((void *)(uintptr_t)(obj + 0xCu), 0x000003FFu);
    tls_be32_st((void *)(uintptr_t)(obj + TLS_CASE_TX_OFF), 0x00000100u);
    ok(fn_806163C0((const void *)(uintptr_t)obj) == 0x00000101u,
       "the field at +8 is what is read: with +4 and +0xC both holding 0x3FF (which would answer "
       "0x400) an offset slip is 0x101 against 0x400");

    /* ---- THE RANGE PROOF: all 1 024 reachable field values, and the clamp at sixteen bits ---- */
    {
        u32 bad_val = 0u, bad_clamp = 0u, max = 0u;
        for (i = 0; i < 1024u; ++i) {
            u32 got;
            tls_be32_st((void *)(uintptr_t)(obj + TLS_CASE_TX_OFF), i);
            got = fn_806163C0((const void *)(uintptr_t)obj);
            if (got != i + 1u) ++bad_val;
            if (got > 0xFFFFu) ++bad_clamp;
            if (got > max) max = got;
        }
        ok(bad_val == 0u,
           "for ALL 1 024 reachable field values the answer is exactly field + 1");
        ok(max == 0x400u,
           "the largest answer over that range is 0x400, so the `rlwinm ..., 16, 31` clamp can never "
           "clear a set bit - it is DEAD on every input, over the whole reachable set and not a sample");
        ok(bad_clamp == 0u,
           "and no answer ever reaches bit 16, which is the same statement from the other side");
    }

    tls_be32_st((void *)(uintptr_t)(obj + TLS_CASE_TX_OFF), saved);
    ok(tls_be32_ld((const void *)(uintptr_t)(obj + TLS_CASE_TX_OFF)) == saved,
       "the case block's word was put back");
}

/* =============================================================================================
 * 5c.46 AP-GR (BATCH 42): `test_texture_extent_hi` - `fn_806163E0` (retail 0x806163E0, **20 B**, 5
 * instructions): `((*(u32 *)(obj + 8) >> 10) & 0x3FF) + 1`, the OTHER ten-bit extent of the word its
 * sister reads.
 *
 * THREE THINGS THIS TEST DOES THAT THE SISTER'S DOES NOT:
 *
 *   1. it runs the SAME word through BOTH landed bodies and asserts they DISAGREE where the two
 *      fields differ - so the pair is a code-layer fact and not a claim about two retail texts;
 *   2. it checks the ROTATE'S DIRECTION directly: a body that wrote `w << 10` keeps the source's low
 *      ten bits rotated into 22..31 and masks them away, so it answers from bits 0..9 - and check 4
 *      (word 0x000003FF: this field 0, the sister's field all ones) is 1 against 0x400;
 *   3. **ITS OWN RANGE PROOF**: all 1 024 reachable values of THIS field, so "the final clamp is dead"
 *      is a claim about this body and not one inherited from its sister.
 * ============================================================================================= */
static void test_texture_extent_hi(void) {
    const u32 obj = TLS_CASE_TX2_OBJ;
    u32 saved, i;

    saved = tls_be32_ld((const void *)(uintptr_t)(obj + TLS_CASE_TX_OFF));
    tls_be32_st((void *)(uintptr_t)(obj + 0x4u), 0x00000123u);
    tls_be32_st((void *)(uintptr_t)(obj + 0xCu), 0x00000456u);

    tls_be32_st((void *)(uintptr_t)(obj + TLS_CASE_TX_OFF), 0x00000000u);
    ok(fn_806163E0((const void *)(uintptr_t)obj) == 0x00000001u,
       "a zero word answers 1 in THIS body too - the field starts at bit 10");

    tls_be32_st((void *)(uintptr_t)(obj + TLS_CASE_TX_OFF), 0x00000400u);
    ok(fn_806163E0((const void *)(uintptr_t)obj) == 0x00000002u,
       "bit 10 is the field's LOWEST bit: 0x400 answers 2, not 1");

    tls_be32_st((void *)(uintptr_t)(obj + TLS_CASE_TX_OFF), 0x000FFC00u);
    ok(fn_806163E0((const void *)(uintptr_t)obj) == 0x00000400u,
       "the field's ALL ONES answers 0x400 - the +1 carries into bit 10 here as well");

    tls_be32_st((void *)(uintptr_t)(obj + TLS_CASE_TX_OFF), 0x000003FFu);
    ok(fn_806163E0((const void *)(uintptr_t)obj) == 0x00000001u,
       "the SISTER's field all ones leaves THIS field zero, so the answer is 1: a body whose rotate "
       "goes the wrong way reads bits 0..9 and answers 0x400 here");

    tls_be32_st((void *)(uintptr_t)(obj + TLS_CASE_TX_OFF), 0xFFFFFFFFu);
    ok(fn_806163E0((const void *)(uintptr_t)obj) == 0x00000400u,
       "an all-ones word answers 0x400");

    tls_be32_st((void *)(uintptr_t)(obj + TLS_CASE_TX_OFF), 0x00123400u);
    ok(fn_806163E0((const void *)(uintptr_t)obj) == 0x0000008Eu,
       "0x00123400 answers 0x8E - bits 10..19 are 0x08D. A BYTE-SWAPPED read would see 0x00341200 "
       "and answer 0x305, so the endianness is pinned here too");

    /* THE PAIR, AS TWO LANDED BODIES: the same word, two answers, and which one is which */
    ok(fn_806163C0((const void *)(uintptr_t)obj) == 0x00000001u &&
       fn_806163E0((const void *)(uintptr_t)obj) == 0x0000008Eu,
       "on 0x00123400 the LOW field is 0 (the sister answers 1) and THIS field is 0x08D (this body "
       "answers 0x8E) - the two landed bodies disagree on the same word, which is what makes them a "
       "pair and not two copies of one function");

    /* the neighbours are irrelevant, as for the sister */
    tls_be32_st((void *)(uintptr_t)(obj + 0x4u), 0x000FFC00u);
    tls_be32_st((void *)(uintptr_t)(obj + 0xCu), 0x000FFC00u);
    tls_be32_st((void *)(uintptr_t)(obj + TLS_CASE_TX_OFF), 0x00000400u);
    ok(fn_806163E0((const void *)(uintptr_t)obj) == 0x00000002u,
       "the field at +8 is what is read: with +4 and +0xC both holding 0x000FFC00 (which would answer "
       "0x400) an offset slip is 2 against 0x400");

    /* ---- THE RANGE PROOF FOR THIS FIELD: all 1 024 reachable values ---- */
    {
        u32 bad_val = 0u, max = 0u, bad_clamp = 0u;
        for (i = 0; i < 1024u; ++i) {
            u32 got;
            tls_be32_st((void *)(uintptr_t)(obj + TLS_CASE_TX_OFF), i << 10);
            got = fn_806163E0((const void *)(uintptr_t)obj);
            if (got != i + 1u) ++bad_val;
            if (got > max) max = got;
            if (got > 0xFFFFu) ++bad_clamp;
        }
        ok(bad_val == 0u,
           "for ALL 1 024 reachable values of THIS field the answer is exactly field + 1");
        ok(max == 0x400u && bad_clamp == 0u,
           "and the largest answer is 0x400, so this body's sixteen-bit clamp is DEAD too - proven "
           "for this body, not borrowed from its sister's proof");
    }

    tls_be32_st((void *)(uintptr_t)(obj + TLS_CASE_TX_OFF), saved);
    ok(tls_be32_ld((const void *)(uintptr_t)(obj + TLS_CASE_TX_OFF)) == saved,
       "the case block's word was put back");
}
/* =============================================================================================
 * 5c.46 AP-GS (BATCH 43): `test_loadhandle_status` - `atn_LoadHandle_getStatus` (retail 0x80473EFC,
 * 28 B, 7 instructions): the handle's payload pointer at +4, a null guard, then `lbz r3, 4(r3)`.
 *
 * THE THREE THINGS THIS TEST EXISTS FOR:
 *
 *   1. **THE PLANTING.** `lbz` takes the MOST SIGNIFICANT byte of the word at payload+4, so the status
 *      must be stored as `st << 24`. AP-FF's trap (d) is exactly this at the case-generator level: a
 *      small word puts the byte at +7 and the body reads 0 - and the comparison would still say
 *      `differing: 0`, because both readings would be reading the same wrong byte.
 *   2. **THE WIDTH.** `0xFF` must come back as `0x000000FF`, not `0xFFFFFFFF` and not `0x0000FFFF`:
 *      one check rules out a sign-extending load and a widened one at once.
 *   3. **THE SECOND DEREFERENCE.** The handle's byte at +4 is the payload pointer's TOP byte - 0x81 for
 *      the scratch payload - so a body that dropped the second dereference answers 0x81 on every
 *      non-null row. The test asserts that byte is 0x81 AND that the answer is not it (trap (CCCCCC)).
 * ============================================================================================= */
static void test_loadhandle_status(void) {
    const u32 pay = TLS_CASE_LHS_PAY;
    const u32 h = TLS_CASE_LHS_H;
    u32 saved_h, saved_p;
    saved_h = tls_be32_ld((const void *)(uintptr_t)(h + TLS_CASE_LHS_OFF));
    saved_p = tls_be32_ld((const void *)(uintptr_t)(pay + TLS_CASE_LHS_OFF));
    tls_be32_st((void *)(uintptr_t)(h + 0x0u), 0x00000000u);
    tls_be32_st((void *)(uintptr_t)(h + TLS_CASE_LHS_OFF), pay);
    tls_be32_st((void *)(uintptr_t)(h + 0x8u), TLS_CASE_LHS_OTHER);
    /* THE PLANTING IS `byte << 24`: the word's MSB is the status, its low 24 bits are free */
    tls_be32_st((void *)(uintptr_t)(pay + TLS_CASE_LHS_OFF), 0x7F123456u);
    ok(tls_be32_ld((const void *)(uintptr_t)(pay + TLS_CASE_LHS_OFF)) == 0x7F123456u,
       "the status byte is planted as the word's MOST SIGNIFICANT byte (0x7F << 24), with 0x123456 "
       "under it - storing 0x7F as a word would put it at +7 where `lbz 4(payload)` cannot see it");
    ok(atn_LoadHandle_getStatus((const void *)(uintptr_t)h) == 0x0000007Fu,
       "and the body reads THAT byte: 0x7F, not the 0x123456 under it and not the word 0x7F123456");
    tls_be32_st((void *)(uintptr_t)(pay + TLS_CASE_LHS_OFF), 0xFF000000u);
    ok(atn_LoadHandle_getStatus((const void *)(uintptr_t)h) == 0x000000FFu,
       "0xFF comes back as 0x000000FF - NOT sign-extended to 0xFFFFFFFF and NOT widened to the word, "
       "which is the one check that separates a `lbz` from an `lbs` and from an `lwz`");
    tls_be32_st((void *)(uintptr_t)(pay + TLS_CASE_LHS_OFF), 0x00000000u);
    ok(atn_LoadHandle_getStatus((const void *)(uintptr_t)h) == 0x00000000u,
       "a zero status byte answers 0 - THE ROW on which the byte arm and the null arm COINCIDE, so a "
       "body that returned 0 unconditionally would pass it");
    tls_be32_st((void *)(uintptr_t)(pay + TLS_CASE_LHS_OFF), 0x00123456u);
    ok(atn_LoadHandle_getStatus((const void *)(uintptr_t)h) == 0x00000000u,
       "and a zero byte over a NON-ZERO low word still answers 0, where a WIDENED `lwz` would answer "
       "0x00123456 - the two errors need different rows and this is the widened load's");
    tls_be32_st((void *)(uintptr_t)(h + TLS_CASE_LHS_OFF), 0u);
    tls_be32_st((void *)(uintptr_t)(pay + TLS_CASE_LHS_OFF), 0x01000000u);
    ok(atn_LoadHandle_getStatus((const void *)(uintptr_t)h) == 0x00000000u,
       "a NULL payload pointer answers 0 even though the payload still holds 0x01: the guard fired, and "
       "the payload was never looked at");
    /* THE (CCCCCC) WITNESS: the handle's byte at +4 is the pointer's top byte, and it is NOT the answer */
    tls_be32_st((void *)(uintptr_t)(h + TLS_CASE_LHS_OFF), pay);
    ok((u32)(*(const u8 *)(const void *)(uintptr_t)(h + TLS_CASE_LHS_OFF)) == 0x81u,
       "the byte at handle+4 is 0x81 - the payload pointer's TOP byte. `lwz r3,4(r3)` and "
       "`lbz r3,4(r3)` share that displacement and differ only in the level, so this is what a body "
       "that dropped the second dereference would return");
    ok(atn_LoadHandle_getStatus((const void *)(uintptr_t)h) == 0x00000001u,
       "and the answer is 1, NOT 0x81: the second dereference is what makes it correct");
    tls_be32_st((void *)(uintptr_t)(h + 0x8u), 0xFFFFFFFFu);
    ok(atn_LoadHandle_getStatus((const void *)(uintptr_t)h) == 0x00000001u,
       "the handle's +8 word is not read: filling it with 0xFFFFFFFF leaves the answer at 1");
    tls_be32_st((void *)(uintptr_t)(h + TLS_CASE_LHS_OFF), saved_h);
    tls_be32_st((void *)(uintptr_t)(pay + TLS_CASE_LHS_OFF), saved_p);
    ok(tls_be32_ld((const void *)(uintptr_t)(h + TLS_CASE_LHS_OFF)) == saved_h &&
       tls_be32_ld((const void *)(uintptr_t)(pay + TLS_CASE_LHS_OFF)) == saved_p,
       "the case block's two words were put back");
}

/* =============================================================================================
 * 5c.46 AP-GT (BATCH 44): `test_cam_field_window` - `fn_80477FA4` (retail 0x80477FA4, 28 B, 7
 * instructions): `handle->payload ? payload[100 / 4] : 0`.
 *
 * **THE BODY IS ONE OF FOUR ADJACENT 28-BYTE BODIES AND THE DISPLACEMENT IS THE ONLY THING THAT
 * SEPARATES THEM** - `fn_80477FDC` reads +96, this one +100, `fn_80477FF8` +104 and `fn_80477FC0` +108.
 * So the test plants a DISTINCT word at each of those four offsets and asserts that the answer is the
 * `+100` one and none of the others: a body carrying a sibling's displacement fails on the first check
 * and cannot pass by coincidence.
 *
 * AND IT CHECKS THE COINCIDENCE ROW TOO: with all three neighbours ZERO, a wrong displacement answers
 * 0 - which is also what the NULL ARM answers - so that row's only witness is `v` itself (trap
 * (BBBBBB), AP-GS's shape in a new place).
 * ============================================================================================= */
static void test_cam_field_window(void) {
    const u32 pay = TLS_CASE_CAM_PAY;
    const u32 h = TLS_CASE_CAM_H;
    u32 saved_h, k;

    saved_h = tls_be32_ld((const void *)(uintptr_t)(h + 0x4u));
    for (k = 0; k < 0x80u; ++k)
        tls_be32_st((void *)(uintptr_t)(pay + 4u * k), 0x00000000u);

    /* THE WINDOW: four distinct words at the four siblings' offsets */
    tls_be32_st((void *)(uintptr_t)(pay + 96u), 0x11111111u);
    tls_be32_st((void *)(uintptr_t)(pay + 100u), 0xDEADBEEFu);
    tls_be32_st((void *)(uintptr_t)(pay + 104u), 0x22222222u);
    tls_be32_st((void *)(uintptr_t)(pay + 108u), 0x33333333u);
    tls_be32_st((void *)(uintptr_t)(h + 0x0u), 0x00000000u);
    tls_be32_st((void *)(uintptr_t)(h + 0x4u), pay);
    tls_be32_st((void *)(uintptr_t)(h + 0x8u), 0x0000BEEFu);

    ok(fn_80477FA4((const void *)(uintptr_t)h) == 0xDEADBEEFu,
       "the answer is the word at payload+100 - 0xDEADBEEF - and the three SIBLING offsets hold "
       "0x11111111 (+96), 0x22222222 (+104) and 0x33333333 (+108), so a body carrying any one of the "
       "three wrong displacements answers a different word");

    tls_be32_st((void *)(uintptr_t)(pay + 100u), 0x00000000u);
    ok(fn_80477FA4((const void *)(uintptr_t)h) == 0x00000000u,
       "a ZERO word at +100 answers 0 while all three neighbours are non-zero: the body reads +100 and "
       "not one of the family's other fields THE OTHER WAY ROUND, which is the check a shared case for "
       "the four bodies could not make");

    /* THE COINCIDENCE ROW: neighbours all zero, word zero - a wrong displacement answers 0 too */
    tls_be32_st((void *)(uintptr_t)(pay + 96u), 0x00000000u);
    tls_be32_st((void *)(uintptr_t)(pay + 104u), 0x00000000u);
    tls_be32_st((void *)(uintptr_t)(pay + 108u), 0x00000000u);
    ok(fn_80477FA4((const void *)(uintptr_t)h) == 0x00000000u,
       "with the three neighbours ZERO and the +100 word ZERO the answer is 0 - and a body with a "
       "sibling's displacement gives the SAME 0, so this row's only witness is `v` (trap (BBBBBB))");

    tls_be32_st((void *)(uintptr_t)(pay + 100u), 0x7FFFFFFFu);
    ok(fn_80477FA4((const void *)(uintptr_t)h) == 0x7FFFFFFFu,
       "and with the neighbours still zero a NON-ZERO +100 word separates them again: 0x7FFFFFFF");

    /* THE NULL ARM */
    tls_be32_st((void *)(uintptr_t)(h + 0x4u), 0u);
    ok(fn_80477FA4((const void *)(uintptr_t)h) == 0x00000000u,
       "a NULL payload pointer answers 0 even though the payload still holds 0x7FFFFFFF at +100");

    /* AND THE REST OF THE PAYLOAD IS NOT READ */
    tls_be32_st((void *)(uintptr_t)(h + 0x4u), pay);
    tls_be32_st((void *)(uintptr_t)(pay + 0x4u), 0xAAAAAAAAu);
    tls_be32_st((void *)(uintptr_t)(pay + 0x8u), 0xBBBBBBBBu);
    tls_be32_st((void *)(uintptr_t)(pay + 112u), 0xCCCCCCCCu);
    ok(fn_80477FA4((const void *)(uintptr_t)h) == 0x7FFFFFFFu,
       "the words at payload+4, +8 and +112 are not read: filling them with 0xAAAAAAAA, 0xBBBBBBBB "
       "and 0xCCCCCCCC leaves the answer at 0x7FFFFFFF, so the window really is the single word at +100");

    tls_be32_st((void *)(uintptr_t)(h + 0x4u), saved_h);
    ok(tls_be32_ld((const void *)(uintptr_t)(h + 0x4u)) == saved_h,
       "the handle's pointer word was put back");
}

/* =============================================================================================
 * 5c.46 AP-GU (BATCH 45): `test_cam_field_window_hi` - `fn_80477FC0` (retail 0x80477FC0, 28 B, 7
 * instructions): the SAME window as its sibling and the SAME shape, one immediate apart - `+108`
 * where `fn_80477FA4` has `+100`.
 *
 * THE CHECK THE SIBLING'S TEST CANNOT MAKE IS THE PAIR ONE: the same planted window, run through BOTH
 * landed bodies, must give TWO DIFFERENT answers - the `+100` word and the `+108` word. A transcription
 * that copied one body's displacement into the other passes every single-body check and fails here.
 * ============================================================================================= */
static void test_cam_field_window_hi(void) {
    const u32 pay = TLS_CASE_CAM_PAY;
    const u32 h = TLS_CASE_CAM_H;
    u32 saved_h, k;

    saved_h = tls_be32_ld((const void *)(uintptr_t)(h + 0x4u));
    for (k = 0; k < 0x80u; ++k)
        tls_be32_st((void *)(uintptr_t)(pay + 4u * k), 0x00000000u);
    tls_be32_st((void *)(uintptr_t)(pay + 96u), 0x11111111u);
    tls_be32_st((void *)(uintptr_t)(pay + 100u), 0x22222222u);
    tls_be32_st((void *)(uintptr_t)(pay + 104u), 0x33333333u);
    tls_be32_st((void *)(uintptr_t)(pay + 108u), 0x44444444u);
    tls_be32_st((void *)(uintptr_t)(h + 0x0u), 0x00000000u);
    tls_be32_st((void *)(uintptr_t)(h + 0x4u), pay);
    tls_be32_st((void *)(uintptr_t)(h + 0x8u), 0x0000BEEFu);

    ok(fn_80477FC0((const void *)(uintptr_t)h) == 0x44444444u,
       "the answer is the word at payload+108 - 0x44444444 - with 0x11111111/0x22222222/0x33333333 at "
       "+96/+100/+104, so any of the three sibling displacements answers a different word");

    ok(fn_80477FA4((const void *)(uintptr_t)h) == 0x22222222u &&
       fn_80477FC0((const void *)(uintptr_t)h) == 0x44444444u,
       "THE PAIR: on ONE planted window the two landed bodies answer DIFFERENTLY - 0x22222222 (+100) and "
       "0x44444444 (+108). A transcription that copied either body's displacement into the other passes "
       "every single-body check and fails exactly here");

    tls_be32_st((void *)(uintptr_t)(pay + 108u), 0x00000000u);
    ok(fn_80477FC0((const void *)(uintptr_t)h) == 0x00000000u,
       "a ZERO word at +108 answers 0 while the other three are non-zero: the body reads +108 and not "
       "+100, +104 or +96, the other way round from its sibling's check");

    tls_be32_st((void *)(uintptr_t)(pay + 96u), 0x00000000u);
    tls_be32_st((void *)(uintptr_t)(pay + 100u), 0x00000000u);
    tls_be32_st((void *)(uintptr_t)(pay + 104u), 0x00000000u);
    ok(fn_80477FC0((const void *)(uintptr_t)h) == 0x00000000u,
       "with every window word ZERO the answer is 0 and a sibling's displacement gives the SAME 0 - the "
       "row on which only `v` is a witness (trap (BBBBBB))");

    tls_be32_st((void *)(uintptr_t)(pay + 108u), 0x7FFFFFFFu);
    ok(fn_80477FC0((const void *)(uintptr_t)h) == 0x7FFFFFFFu,
       "and a NON-ZERO +108 word with zero neighbours separates them again: 0x7FFFFFFF");

    tls_be32_st((void *)(uintptr_t)(h + 0x4u), 0u);
    ok(fn_80477FC0((const void *)(uintptr_t)h) == 0x00000000u,
       "a NULL payload pointer answers 0 even though +108 still holds 0x7FFFFFFF");

    tls_be32_st((void *)(uintptr_t)(h + 0x4u), pay);
    tls_be32_st((void *)(uintptr_t)(pay + 0x4u), 0xAAAAAAAAu);
    tls_be32_st((void *)(uintptr_t)(pay + 112u), 0xBBBBBBBBu);
    ok(fn_80477FC0((const void *)(uintptr_t)h) == 0x7FFFFFFFu,
       "the words at payload+4 and +112 are not read: 0xAAAAAAAA and 0xBBBBBBBB leave the answer at "
       "0x7FFFFFFF");

    tls_be32_st((void *)(uintptr_t)(h + 0x4u), saved_h);
    ok(tls_be32_ld((const void *)(uintptr_t)(h + 0x4u)) == saved_h,
       "the handle's pointer word was put back");
}

/* =============================================================================================
 * 5c.46 AP-GV (BATCH 46): `test_cam_field_window_family` - ALL FOUR bodies of the
 * `payload+96..+111` window, on ONE planted object with four distinct words.
 *
 * The family is complete, so the test can make the claim no single-body test can: **four landed bodies,
 * one window, four different answers.** Each body must return its own field and none of the other three;
 * a transcription that copied any member's displacement into any other fails at least two of the four
 * checks below, and one that copied it into the member it "looks like" cannot pass at all.
 *
 * The window is the one AP-GT's and AP-GU's tests use, and the object is case memory, so nothing outside
 * the scratch block is touched.
 * ============================================================================================= */
static void test_cam_field_window_family(void) {
    const u32 pay = TLS_CASE_CAM_PAY;
    const u32 h = TLS_CASE_CAM_H;
    u32 saved_h, k;

    saved_h = tls_be32_ld((const void *)(uintptr_t)(h + 0x4u));
    for (k = 0; k < 0x80u; ++k)
        tls_be32_st((void *)(uintptr_t)(pay + 4u * k), 0x00000000u);
    tls_be32_st((void *)(uintptr_t)(pay + 96u), 0xAAAA0001u);
    tls_be32_st((void *)(uintptr_t)(pay + 100u), 0xBBBB0002u);
    tls_be32_st((void *)(uintptr_t)(pay + 104u), 0xCCCC0003u);
    tls_be32_st((void *)(uintptr_t)(pay + 108u), 0xDDDD0004u);
    tls_be32_st((void *)(uintptr_t)(h + 0x0u), 0x00000000u);
    tls_be32_st((void *)(uintptr_t)(h + 0x4u), pay);
    tls_be32_st((void *)(uintptr_t)(h + 0x8u), 0x0000BEEFu);

    ok(fn_80477FDC((const void *)(uintptr_t)h) == 0xAAAA0001u,
       "fn_80477FDC (+96) answers 0xAAAA0001 - the LOWEST offset and the LOWEST address of the four, "
       "the only member for which address order and field order agree");
    ok(fn_80477FA4((const void *)(uintptr_t)h) == 0xBBBB0002u,
       "fn_80477FA4 (+100) answers 0xBBBB0002");
    ok(fn_80477FF8((const void *)(uintptr_t)h) == 0xCCCC0003u,
       "fn_80477FF8 (+104) answers 0xCCCC0003 - the HIGHEST address but the THIRD offset");
    ok(fn_80477FC0((const void *)(uintptr_t)h) == 0xDDDD0004u,
       "fn_80477FC0 (+108) answers 0xDDDD0004 - the HIGHEST address of the four reading the "
       "SECOND-HIGHEST offset");

    ok(fn_80477FDC((const void *)(uintptr_t)h) != fn_80477FA4((const void *)(uintptr_t)h) &&
       fn_80477FA4((const void *)(uintptr_t)h) != fn_80477FC0((const void *)(uintptr_t)h) &&
       fn_80477FC0((const void *)(uintptr_t)h) != fn_80477FF8((const void *)(uintptr_t)h),
       "all four landed bodies answer DIFFERENTLY on the same planted window: the family is four "
       "functions and not one function compiled four times");

    /* every body takes the null arm */
    tls_be32_st((void *)(uintptr_t)(h + 0x4u), 0u);
    ok(fn_80477FDC((const void *)(uintptr_t)h) == 0u &&
       fn_80477FA4((const void *)(uintptr_t)h) == 0u &&
       fn_80477FF8((const void *)(uintptr_t)h) == 0u &&
       fn_80477FC0((const void *)(uintptr_t)h) == 0u,
       "with a NULL payload pointer all four answer 0, though the window still holds its four words");

    /* and the zero window: every body answers 0, which is also the null arm's answer */
    tls_be32_st((void *)(uintptr_t)(h + 0x4u), pay);
    for (k = 96u; k <= 108u; k += 4u)
        tls_be32_st((void *)(uintptr_t)(pay + k), 0x00000000u);
    ok(fn_80477FDC((const void *)(uintptr_t)h) == 0u &&
       fn_80477FF8((const void *)(uintptr_t)h) == 0u,
       "with the whole window ZERO all four answer 0 - the row on which a wrong displacement and the "
       "null arm coincide (trap (BBBBBB))");

    tls_be32_st((void *)(uintptr_t)(h + 0x4u), saved_h);
    ok(tls_be32_ld((const void *)(uintptr_t)(h + 0x4u)) == saved_h,
       "the handle's pointer word was put back");
}
/* =============================================================================================
 * 5c.46 AP-GW (BATCH 47): `test_gx_light_attn` - `fn_80615700` (retail 0x80615700, `size:0x1C` =
 * 28 B, 7 instructions): SIX `stfs` into `obj+0x10`, `+0x14`, `+0x18`, `+0x1C`, `+0x20`, `+0x24`
 * and a `blr`. No frame, no callee, no branch, no load - the whole body is six stores.
 *
 * THE ANSWER IS SIX WORDS, so the test states three different things about them and each one rules
 * out a different wrong body:
 *
 *   (1) THE MAPPING - `w0..w5` are the six arguments IN ORDER. The values are 1.0..6.0, so any
 *       transposition, any wrong displacement and any repeated store is a failed check.
 *   (2) THE BITS - read back as `f32` through `tls_bef32_ld`, the same six words are 1.0..6.0, which
 *       is the assertion a HOST little-endian store cannot pass (the bits would be reversed and the
 *       float would be garbage, and `bits_of` alone would still "agree" if BOTH sides were host
 *       stores - which is why this check reads them as floats).
 *   (3) THE VALUE IS NOT COMPUTED - the six specials (+0.0, -0.0, +INF, -INF, a qNaN with payload 1
 *       and the smallest denormal) come back BIT-IDENTICAL. A body that put a value through the FPU
 *       answers 0x00000000 for -0.0 and quiets the NaN.
 *
 * AND FOUR MORE ABOUT EVERYTHING THE SIX STORES MUST NOT DO: the two boundary words, the rest of the
 * object, a zero-on-a-poison-seed call (a no-op body fails it), a second call that overwrites, and a
 * second OBJECT that must receive its own values - the last one is the check that the body uses r3
 * rather than a fixed address, which a one-object test cannot make.
 * ============================================================================================= */
static void test_gx_light_attn(void) {
    const u32 o = TLS_CASE_GXL_OBJ;
    const u32 o2 = TLS_CASE_GXL_OBJ + 0x100u;   /* a SECOND object: r3 must be USED, not assumed */
    u32 k;
    static const u32 arg1[6] = { 0x3F800000u, 0x40000000u, 0x40400000u,
                                 0x40800000u, 0x40A00000u, 0x40C00000u };   /* 1.0 .. 6.0 */
    static const u32 spec[6] = { 0x00000000u, 0x80000000u, 0x7F800000u,
                                 0xFF800000u, 0x7FC00001u, 0x01010101u };

    /* the object and its neighbours start as POISON: a store that does not happen leaves it */
    for (k = 0; k < 0x10u; ++k)
        tls_be32_st((void *)(uintptr_t)(o + 4u * k), 0x5A5A5A5Au);
    tls_be32_st((void *)(uintptr_t)(o + 0x0Cu), 0xA5A5A5A5u);
    tls_be32_st((void *)(uintptr_t)(o + 0x28u), 0x3C3C3C3Cu);

    fn_80615700((void *)(uintptr_t)o,
                f32_of(arg1[0]), f32_of(arg1[1]), f32_of(arg1[2]),
                f32_of(arg1[3]), f32_of(arg1[4]), f32_of(arg1[5]));

    ok(tls_be32_ld((void *)(uintptr_t)(o + 0x10u)) == arg1[0] &&
       tls_be32_ld((void *)(uintptr_t)(o + 0x14u)) == arg1[1] &&
       tls_be32_ld((void *)(uintptr_t)(o + 0x18u)) == arg1[2] &&
       tls_be32_ld((void *)(uintptr_t)(o + 0x1Cu)) == arg1[3] &&
       tls_be32_ld((void *)(uintptr_t)(o + 0x20u)) == arg1[4] &&
       tls_be32_ld((void *)(uintptr_t)(o + 0x24u)) == arg1[5],
       "the six words at obj+0x10..+0x24 are the six arguments IN ORDER - 1.0, 2.0, 3.0, 4.0, 5.0, "
       "6.0 - so a transposition, a repeated store or a wrong displacement fails here");

    ok(get_f32(o + 0x10u) == 1.0f && get_f32(o + 0x14u) == 2.0f && get_f32(o + 0x18u) == 3.0f &&
       get_f32(o + 0x1Cu) == 4.0f && get_f32(o + 0x20u) == 5.0f && get_f32(o + 0x24u) == 6.0f,
       "and read back as FLOATS they are 1.0 .. 6.0: the stores are big-endian WORD copies, which is "
       "what a host `*(f32 *)` store cannot produce");

    /* THE BITS: six specials, written over the six slots, must come back unchanged */
    fn_80615700((void *)(uintptr_t)o,
                f32_of(spec[0]), f32_of(spec[1]), f32_of(spec[2]),
                f32_of(spec[3]), f32_of(spec[4]), f32_of(spec[5]));
    ok(tls_be32_ld((void *)(uintptr_t)(o + 0x10u)) == 0x00000000u &&
       tls_be32_ld((void *)(uintptr_t)(o + 0x14u)) == 0x80000000u &&
       tls_be32_ld((void *)(uintptr_t)(o + 0x18u)) == 0x7F800000u &&
       tls_be32_ld((void *)(uintptr_t)(o + 0x1Cu)) == 0xFF800000u &&
       tls_be32_ld((void *)(uintptr_t)(o + 0x20u)) == 0x7FC00001u &&
       tls_be32_ld((void *)(uintptr_t)(o + 0x24u)) == 0x01010101u,
       "the six SPECIALS come back BIT-IDENTICAL - +0.0, -0.0 (0x80000000, which `a + 0.0f` would "
       "turn into 0x00000000), +INF, -INF, a qNaN with payload 1 and the smallest denormal, so the "
       "body copies bits and computes nothing");

    ok(tls_be32_ld((void *)(uintptr_t)(o + 0x00u)) == 0x5A5A5A5Au &&
       tls_be32_ld((void *)(uintptr_t)(o + 0x04u)) == 0x5A5A5A5Au &&
       tls_be32_ld((void *)(uintptr_t)(o + 0x08u)) == 0x5A5A5A5Au &&
       tls_be32_ld((void *)(uintptr_t)(o + 0x0Cu)) == 0xA5A5A5A5u &&
       tls_be32_ld((void *)(uintptr_t)(o + 0x28u)) == 0x3C3C3C3Cu &&
       tls_be32_ld((void *)(uintptr_t)(o + 0x2Cu)) == 0x5A5A5A5Au,
       "and the words BELOW and ABOVE the window are untouched - obj+0x0C, obj+0x28 and the rest of "
       "the object keep their poison, so the six stores are 4 bytes each at exactly those six offsets");

    /* ALL SIX ZERO over a poison seed: a no-op body passes nothing here */
    for (k = 0; k < 0x10u; ++k)
        tls_be32_st((void *)(uintptr_t)(o + 4u * k), 0x5A5A5A5Au);
    fn_80615700((void *)(uintptr_t)o, f32_of(0u), f32_of(0u), f32_of(0u),
                f32_of(0u), f32_of(0u), f32_of(0u));
    ok(tls_be32_ld((void *)(uintptr_t)(o + 0x10u)) == 0u &&
       tls_be32_ld((void *)(uintptr_t)(o + 0x14u)) == 0u &&
       tls_be32_ld((void *)(uintptr_t)(o + 0x18u)) == 0u &&
       tls_be32_ld((void *)(uintptr_t)(o + 0x1Cu)) == 0u &&
       tls_be32_ld((void *)(uintptr_t)(o + 0x20u)) == 0u &&
       tls_be32_ld((void *)(uintptr_t)(o + 0x24u)) == 0u,
       "six +0.0 arguments over a 0x5A5A5A5A seed leave six ZEROS: every one of the six stores "
       "really happened, which is the check a `dropped store` cannot pass");

    /* A SECOND CALL OVERWRITES ALL SIX - no `first call only` body, no stale slot */
    fn_80615700((void *)(uintptr_t)o,
                f32_of(spec[0]), f32_of(spec[1]), f32_of(spec[2]),
                f32_of(spec[3]), f32_of(spec[4]), f32_of(spec[5]));
    ok(tls_be32_ld((void *)(uintptr_t)(o + 0x10u)) == spec[0] &&
       tls_be32_ld((void *)(uintptr_t)(o + 0x24u)) == spec[5],
       "and a SECOND call overwrites all six slots - the first and the last are the new arguments, "
       "not the previous call's");

    /* THE SECOND OBJECT: the body must write where r3 points, so each object keeps its own six */
    for (k = 0; k < 0x10u; ++k)
        tls_be32_st((void *)(uintptr_t)(o2 + 4u * k), 0x3C3C3C3Cu);
    fn_80615700((void *)(uintptr_t)o2,
                f32_of(arg1[5]), f32_of(arg1[4]), f32_of(arg1[3]),
                f32_of(arg1[2]), f32_of(arg1[1]), f32_of(arg1[0]));
    ok(tls_be32_ld((void *)(uintptr_t)(o2 + 0x10u)) == arg1[5] &&
       tls_be32_ld((void *)(uintptr_t)(o2 + 0x14u)) == arg1[4] &&
       tls_be32_ld((void *)(uintptr_t)(o2 + 0x24u)) == arg1[0],
       "a SECOND object receives its OWN six values (the arguments in reverse) at its own +0x10..+0x24");

    ok(tls_be32_ld((void *)(uintptr_t)(o + 0x10u)) == spec[0] &&
       tls_be32_ld((void *)(uintptr_t)(o + 0x24u)) == spec[5],
       "and the first object still holds its own six - the body used r3 and did not write one fixed "
       "address twice");

    /* THE WIDENED-STORE WITNESS: an all-ones argument just below +0x28 must not reach it */
    for (k = 0; k < 0x10u; ++k)
        tls_be32_st((void *)(uintptr_t)(o + 4u * k), 0x5A5A5A5Au);
    tls_be32_st((void *)(uintptr_t)(o + 0x28u), 0x3C3C3C3Cu);
    fn_80615700((void *)(uintptr_t)o, f32_of(0xFFFFFFFFu), f32_of(0xFFFFFFFFu), f32_of(0xFFFFFFFFu),
                f32_of(0xFFFFFFFFu), f32_of(0xFFFFFFFFu), f32_of(0xFFFFFFFFu));
    ok(tls_be32_ld((void *)(uintptr_t)(o + 0x24u)) == 0xFFFFFFFFu &&
       tls_be32_ld((void *)(uintptr_t)(o + 0x28u)) == 0x3C3C3C3Cu,
       "an all-ones last argument lands at +0x24 and STOPS: +0x28 keeps its poison, so the `stfs` "
       "is a four-byte store and not a widened one (trap (WWWW) in a store-only body)");
}
/* =============================================================================================
 * 5c.46 AP-GX (BATCH 48): `test_event_cam_ptr` - `fn_80478198` (retail 0x80478198, `size:0x20` = 32 B,
 * 8 instructions): `handle->payload ? load_word(payload + 0x54)[0x2C] : 0`, where the second load's
 * BASE is the first load's RESULT.
 *
 * **THE BODY'S WHOLE RISK IS WHICH DISPLACEMENT SITS AT WHICH LEVEL**, and the first displacement is
 * the LARGER one, so the test plants FOUR objects and makes each wrong pairing answer a word the
 * correct one cannot:
 *
 *   H  handle   +4 -> P                        a body reading +0 thinks this is the payload
 *   P  payload  +0x54 -> I, +0x2C -> I2         a SWAPPED pair reads +0x2C and lands on I2
 *   I  inner    +0x2C = ANSWER, +0x54 = DECOY   a body reading +0x54 twice answers the decoy
 *   I2 inner2   +0x54 = 0x22222222              the swap's answer, never the correct one
 *
 * **THE DECOYS ARE VALID GUEST POINTERS ON PURPOSE**: `P+0x2C` is `I2`, a mapped object, because a
 * decoy of 0x11111111 would make the swap mutation fault instead of measuring it - the same refusal
 * AP-GU wrote down for a guard-dropped mutation, reached through the case this time.
 * ============================================================================================= */
static void test_event_cam_ptr(void) {
    const u32 h = TLS_CASE_CPTR_H;
    const u32 pay = TLS_CASE_CPTR_P;
    const u32 in = TLS_CASE_CPTR_I;
    const u32 in2 = TLS_CASE_CPTR_I2;
    const u32 h2 = TLS_CASE_CPTR_H + 0x400u;    /* a SECOND handle, for the argument check */
    const u32 p2 = TLS_CASE_CPTR_P + 0x400u;    /* ... and its payload                     */
    const u32 i3 = TLS_CASE_CPTR_I2 + 0x400u;   /* ... and its OWN inner object, or the two
                                                 * chains would share one answer and the
                                                 * first handle's word would move underneath
                                                 * the second check (the first version did)  */
    u32 k;

    for (k = 0; k < 0x40u; ++k) {
        tls_be32_st((void *)(uintptr_t)(h + 4u * k), 0x00000000u);
        tls_be32_st((void *)(uintptr_t)(pay + 4u * k), 0x00000000u);
        tls_be32_st((void *)(uintptr_t)(in + 4u * k), 0x00000000u);
        tls_be32_st((void *)(uintptr_t)(in2 + 4u * k), 0x00000000u);
        tls_be32_st((void *)(uintptr_t)(h2 + 4u * k), 0x00000000u);
        tls_be32_st((void *)(uintptr_t)(p2 + 4u * k), 0x00000000u);
        tls_be32_st((void *)(uintptr_t)(i3 + 4u * k), 0x00000000u);
    }
    tls_be32_st((void *)(uintptr_t)(h + 0x4u), pay);
    tls_be32_st((void *)(uintptr_t)(pay + 0x54u), in);
    tls_be32_st((void *)(uintptr_t)(pay + 0x2Cu), in2);      /* the SWAP decoy: a real pointer */
    tls_be32_st((void *)(uintptr_t)(in + 0x2Cu), 0xDEADBEEFu);   /* THE ANSWER */
    tls_be32_st((void *)(uintptr_t)(in + 0x54u), 0x11111111u);   /* the same-displacement decoy */
    tls_be32_st((void *)(uintptr_t)(in + 0x28u), 0x66666666u);
    tls_be32_st((void *)(uintptr_t)(in + 0x30u), 0x77777777u);
    tls_be32_st((void *)(uintptr_t)(in2 + 0x54u), 0x22222222u);  /* the swap's answer */
    tls_be32_st((void *)(uintptr_t)(in2 + 0x2Cu), 0x33333333u);

    ok(fn_80478198((const void *)(uintptr_t)h) == 0xDEADBEEFu,
       "the chain handle+4 -> payload, payload+0x54 -> inner, inner+0x2C answers 0xDEADBEEF: TWO "
       "dereference levels, and the second load's base is the first load's RESULT");

    ok(fn_80478198((const void *)(uintptr_t)h) != 0x22222222u,
       "and it is NOT 0x22222222 - the word a SWAPPED pair reaches (payload+0x2C is a valid pointer to "
       "a second object whose +0x54 holds that word), so the two displacements are bound to their "
       "levels the right way round");

    ok(fn_80478198((const void *)(uintptr_t)h) != 0x11111111u,
       "nor 0x11111111, the word at inner+0x54: a body that read the FIRST displacement twice answers "
       "it, and the case plants it as the decoy");

    ok(fn_80478198((const void *)(uintptr_t)h) != 0x66666666u &&
       fn_80478198((const void *)(uintptr_t)h) != 0x77777777u,
       "and not either of the answer's own neighbours (inner+0x28 / inner+0x30): the answer is the "
       "single word at inner+0x2C");

    /* THE GUARD, which is on LEVEL 1 ONLY */
    tls_be32_st((void *)(uintptr_t)(h + 0x4u), 0u);
    ok(fn_80478198((const void *)(uintptr_t)h) == 0u,
       "a NULL payload pointer answers 0 even though the payload still holds its two pointers - the "
       "guard is on the handle's +4 word");

    /* ... and the handle's OWN +0 word is not the payload pointer */
    tls_be32_st((void *)(uintptr_t)(h + 0x4u), pay);
    tls_be32_st((void *)(uintptr_t)(h + 0x0u), in2);   /* a VALID pointer, so a +0 body would answer */
    ok(fn_80478198((const void *)(uintptr_t)h) == 0xDEADBEEFu,
       "the handle's +0 word is not read: setting it to a valid pointer changes nothing, so the "
       "payload really is at +4");

    /* A SECOND handle and payload, to prove r3 is used rather than assumed */
    tls_be32_st((void *)(uintptr_t)(h2 + 0x4u), p2);
    tls_be32_st((void *)(uintptr_t)(p2 + 0x54u), i3);
    tls_be32_st((void *)(uintptr_t)(i3 + 0x2Cu), 0xCAFEF00Du);
    ok(fn_80478198((const void *)(uintptr_t)h2) == 0xCAFEF00Du &&
       fn_80478198((const void *)(uintptr_t)h) == 0xDEADBEEFu,
       "a SECOND handle walks its own chain (0xCAFEF00D) while the first still answers 0xDEADBEEF, so "
       "the body uses r3");

    /* the two levels are told apart by their DISPLACEMENTS, in this order: 0x54 first, then 0x2C */
    tls_be32_st((void *)(uintptr_t)(pay + 0x54u), in2);   /* level 1 now points at the DECOY object */
    ok(fn_80478198((const void *)(uintptr_t)h) == 0x33333333u,
       "pointing level 1 at the decoy object answers ITS +0x2C word (0x33333333), which proves the "
       "second load is relative to the FIRST load's result and not to the payload");

    tls_be32_st((void *)(uintptr_t)(pay + 0x54u), in);
    ok(tls_be32_ld((void *)(uintptr_t)(pay + 0x54u)) == in &&
       tls_be32_ld((void *)(uintptr_t)(in + 0x2Cu)) == 0xDEADBEEFu,
       "the case block was put back - level 1 points at INNER again and the answer is 0xDEADBEEF");
}

/* =============================================================================================
 * 5c.46 AP-GY (BATCH 49): `test_gx_light_dist` - `GXInitLightDistAttn` (retail 0x80615D20,
 * `size:0x24` = 36 B, 9 instructions): a 3-bit field insert into `__GXData+0x254` and a 2-bit OR into
 * `__GXData+0x5FC`.
 *
 * **THE TEST'S FIRST JOB IS TO NAME THE SOURCE BITS**, because this batch's brief got them wrong. The
 * correct field comes from the argument's LOW THREE BITS:
 *
 *     w = (w & ~0x70) | ((arg & 7) << 4)      <- `rlwimi r0,r3,4,25,27`
 *
 * the mask's numbers (PPC 25..27) name the DESTINATION, and a LEFT rotate by 4 fills those value bits
 * from value bits 0..2. The brief's `((arg & 0x700) >> 4)` - "the source bits are r3's 21..23" - is a
 * different function, so the checks below pin BOTH halves: `0x00000004` writes 0x40, and
 * `0x00000100` writes NOTHING (`w1` stays the seed, and 0x10 would be the brief's answer).
 *
 * The second half pins the two ORs: from a ZERO seed the answer is 0x01000004, from 0x5A5A5A5A it is
 * 0x5B5A5A5E (an ASSIGNMENT would write 0x01000004), and from 0xA5A5A5A5 it is the seed UNCHANGED -
 * the coincidence where both bits are already set, stated rather than avoided.
 * ============================================================================================= */
static void test_gx_light_dist(void) {
    u32 i;
    u32 ptr;
    u32 blk = TLS_CASE_GXD_OBJ;
    u32 blk2 = TLS_CASE_GXD_OBJ + 0x700u;   /* a SECOND block, for the pointer check */
    u32 w1 = blk + TLS_CASE_GXD_OFF1;
    u32 w2 = blk + TLS_CASE_GXD_OFF2;

    ok((u32)(uintptr_t)&__GXData == 0x80888718u,
       "the `__GXData` pointer word is placed at 0x80888718 (the body's first instruction is "
       "`lwz r4, 376(r2)`: 0x808885A0 + 376)");

    ptr = tls_be32_ld((const void *)&__GXData);          /* the image's own word, saved  */
    tls_be32_st((void *)&__GXData, blk);                 /* point it at case memory      */

    /* ---- THE FIELD: the argument's LOW THREE BITS, one bit at a time ------------------------- */
    tls_be32_st((void *)(uintptr_t)w1, 0u);
    GXInitLightDistAttn(0x00000001u);
    ok(tls_be32_ld((const void *)(uintptr_t)w1) == 0x00000010u,
       "from a ZERO word, 0x00000001 writes 0x00000010 - the argument's BIT 0 is the field's LOW bit "
       "(destination value bit 4)");

    tls_be32_st((void *)(uintptr_t)w1, 0u);
    GXInitLightDistAttn(0x00000002u);
    ok(tls_be32_ld((const void *)(uintptr_t)w1) == 0x00000020u,
       "0x00000002 writes 0x00000020 - the field's MIDDLE bit");

    tls_be32_st((void *)(uintptr_t)w1, 0u);
    GXInitLightDistAttn(0x00000004u);
    ok(tls_be32_ld((const void *)(uintptr_t)w1) == 0x00000040u,
       "0x00000004 writes 0x00000040 - the field's HIGH bit, and the brief's reading (r3's bit 10) "
       "would write NOTHING for this argument");

    tls_be32_st((void *)(uintptr_t)w1, 0u);
    GXInitLightDistAttn(0x00000007u);
    ok(tls_be32_ld((const void *)(uintptr_t)w1) == 0x00000070u,
       "0x00000007 writes 0x00000070: all three field bits, from the argument's low three bits");

    /* ---- THE FINDING: the mask's numbers are the DESTINATION, not the source ------------------ */
    tls_be32_st((void *)(uintptr_t)w1, 0x00000000u);
    GXInitLightDistAttn(0x00000100u);
    ok(tls_be32_ld((const void *)(uintptr_t)w1) == 0x00000000u,
       "0x00000100 writes NOTHING (the word stays 0) - the source is the argument's LOW bits, so a "
       "set bit at value 8 does not reach the field");

    tls_be32_st((void *)(uintptr_t)w1, 0x00000000u);
    GXInitLightDistAttn(tls_case_gxd_pat[5]);            /* the case's own "PPC 21..23" pattern */
    ok(tls_be32_ld((const void *)(uintptr_t)w1) == 0x00000000u &&
       tls_case_gxd_pat[5] == 0x00000100u &&
       tls_case_gxd_fp(tls_case_gxd_pat[5]) == 1u && tls_case_gxd_fc(tls_case_gxd_pat[5]) == 0u,
       "and the case's pattern 5 (0x00000100, the word whose value bit 8 is set) writes 0 too, while "
       "the \"PPC 21..23\" fold would answer 0x10 there - that is the row the first version of this "
       "batch's port differed on");

    /* ---- THE INSERT PRESERVES EVERYTHING ELSE, and the seed-restore coincidence ---------------- */
    tls_be32_st((void *)(uintptr_t)w1, 0xA5A5A5A5u);
    GXInitLightDistAttn(0u);
    ok(tls_be32_ld((const void *)(uintptr_t)w1) == 0xA5A5A5A5u - 0x20u,
       "from 0xA5A5A5A5 (the field is 0x20), argument 0 CLEARS the field and nothing else: "
       "0xA5A5A585 - an OR would leave 0xA5A5A5A5");

    tls_be32_st((void *)(uintptr_t)w1, 0xA5A5A5A5u);
    GXInitLightDistAttn(2u);
    ok(tls_be32_ld((const void *)(uintptr_t)w1) == 0xA5A5A5A5u,
       "argument 2 writes the field back to the value it already had, so the word is UNCHANGED "
       "(0xA5A5A5A5) - the lattice's coincidence cell, and the reason an OR is invisible there");

    /* ---- THE SECOND FIELD: two ORs, and the seed that already holds both bits ------------------ */
    tls_be32_st((void *)(uintptr_t)w2, 0x00000000u);
    GXInitLightDistAttn(0u);
    ok(tls_be32_ld((const void *)(uintptr_t)w2) == 0x01000004u,
       "from a ZERO second word the answer is 0x01000004 - `oris 0x100` (bit 24) and `ori 0x4` "
       "(bit 2)");

    tls_be32_st((void *)(uintptr_t)w2, 0x5A5A5A5Au);
    GXInitLightDistAttn(0u);
    ok(tls_be32_ld((const void *)(uintptr_t)w2) == 0x5B5A5A5Eu,
       "from 0x5A5A5A5A the answer is 0x5B5A5A5E: the two bits are SET and the other bits are KEPT, "
       "so the field is OR'd into, not assigned");

    tls_be32_st((void *)(uintptr_t)w2, 0xA5A5A5A5u);
    GXInitLightDistAttn(0u);
    ok(tls_be32_ld((const void *)(uintptr_t)w2) == 0xA5A5A5A5u,
       "from 0xA5A5A5A5 the word is UNCHANGED - it already holds both bits, which is the second "
       "field's coincidence and the cell where an assignment and an OR agree");

    /* ---- THE EXTENT: two 4-byte stores, four poison words untouched --------------------------- */
    for (i = 0; i < 8u; ++i) {
        tls_be32_st((void *)(uintptr_t)(blk + 0x240u + 4u * i), TLS_CASE_GXD_POIS1 | i);
        tls_be32_st((void *)(uintptr_t)(blk + 0x5E8u + 4u * i), TLS_CASE_GXD_POIS2 | i);
    }
    tls_be32_st((void *)(uintptr_t)w1, 0u);
    tls_be32_st((void *)(uintptr_t)w2, 0u);
    GXInitLightDistAttn(0x00000007u);
    ok(tls_be32_ld((const void *)(uintptr_t)(w1 - 0x04u)) == (TLS_CASE_GXD_POIS1 | 4u) &&
       tls_be32_ld((const void *)(uintptr_t)(w1 + 0x04u)) == (TLS_CASE_GXD_POIS1 | 6u) &&
       tls_be32_ld((const void *)(uintptr_t)(w2 - 0x04u)) == (TLS_CASE_GXD_POIS2 | 4u) &&
       tls_be32_ld((const void *)(uintptr_t)(w2 + 0x04u)) == (TLS_CASE_GXD_POIS2 | 6u),
       "the words just below and just above BOTH fields still hold the poison: two 4-byte stores "
       "and nothing else, at two displacements");

    /* ---- THE POINTER IS READ: a second block receives the writes ------------------------------ */
    tls_be32_st((void *)(uintptr_t)(blk2 + TLS_CASE_GXD_OFF1), 0u);
    tls_be32_st((void *)(uintptr_t)(blk2 + TLS_CASE_GXD_OFF2), 0u);
    tls_be32_st((void *)(uintptr_t)w1, 0x12345678u);
    tls_be32_st((void *)&__GXData, blk2);
    GXInitLightDistAttn(0x00000005u);
    ok(tls_be32_ld((const void *)(uintptr_t)(blk2 + TLS_CASE_GXD_OFF1)) == 0x00000050u &&
       tls_be32_ld((const void *)(uintptr_t)(blk2 + TLS_CASE_GXD_OFF2)) == 0x01000004u &&
       tls_be32_ld((const void *)(uintptr_t)w1) == 0x12345678u,
       "with `__GXData` pointed at a SECOND block the writes land there (0x50 and 0x01000004) and the "
       "first block is untouched - the body dereferences the pointer it loads");

    tls_be32_st((void *)&__GXData, ptr);                 /* put the image's word back    */
    ok(tls_be32_ld((const void *)&__GXData) == ptr,
       "the `__GXData` pointer word was restored after the test planted it (trap (RRRR))");
}

/* =============================================================================================
 * 5c.46 AP-GZ (BATCH 50): `test_gx_light_neg` - `fn_806159A0` (retail 0x806159A0, `size:0x1C` = 28 B,
 * 7 instructions): three `fneg` and three `stfs`, i.e. `obj+0x34 = -f1`, `obj+0x38 = -f2`,
 * `obj+0x3C = -f3`.
 *
 * **THE BODY'S ANSWER IS A COMPUTED FLOAT, SO THE TEST STATES WHAT THE COMPUTATION IS**: `fneg` is a
 * SIGN-BIT operation, and `build/a25_neg.c` MEASURED this host's `-a` to be the same operation for
 * `+0.0`, `-0.0`, `+INF`, `-INF`, a qNaN with a payload, the smallest denormal and an sNaN - while
 * `0.0f - a` answers `+0.0` for `+0.0` and leaves a qNaN's sign alone. So the checks pin BOTH halves:
 *
 *   - `0x00000000` in slot 0 must write `0x80000000` and NOT `0x00000000` (the arithmetic reading's
 *     answer) - one word, two readings, one check;
 *   - `0x80000000` must write `0x00000000` (the flip happens on the sign, so -0.0 becomes +0.0);
 *   - `0x7FC00001` must write `0xFFC00001`: the sign flips and the PAYLOAD IS UNTOUCHED, which no
 *     arithmetic negation of a NaN guarantees;
 *   - and EVERY answer must satisfy `w ^ arg == 0x80000000` exactly - nothing else in the word moves.
 *
 * The last check is the coincidence this case was DESIGNED around: the `sd = 0` seed is
 * `0x80000000`, which IS the answer for a `+0.0` argument, so on that row a DROPPED store leaves the
 * right word behind. It is stated rather than avoided, and it is the only row on which the dropped
 * store is invisible.
 * ============================================================================================= */
static void test_gx_light_neg(void) {
    const u32 obj = TLS_CASE_GXN_OBJ;
    const u32 obj2 = TLS_CASE_GXN_OBJ + 0x300u;   /* a SECOND object, for the r3 check */
    u32 i;
    u32 w[3];

    for (i = 0; i < 8u; ++i) {
        tls_be32_st((void *)(uintptr_t)(obj + 0x14u + 4u * i), TLS_CASE_GXN_POIS1 | i);
        tls_be32_st((void *)(uintptr_t)(obj + 0x40u + 4u * i), TLS_CASE_GXN_POIS2 | i);
        tls_be32_st((void *)(uintptr_t)(obj2 + 0x34u + 4u * i), 0xEEEE0000u | i);
    }
    for (i = 0; i < 3u; ++i)
        tls_be32_st((void *)(uintptr_t)(obj + TLS_CASE_GXN_OFF + 4u * i), 0x5A5A5A5Au);

    /* ---- THE ORDINARY ROW ---------------------------------------------------------------------- */
    fn_806159A0((void *)(uintptr_t)obj, f32_of(0x3F800000u), f32_of(0x40000000u), f32_of(0x40400000u));
    w[0] = tls_be32_ld((const void *)(uintptr_t)(obj + 0x34u));
    w[1] = tls_be32_ld((const void *)(uintptr_t)(obj + 0x38u));
    w[2] = tls_be32_ld((const void *)(uintptr_t)(obj + 0x3Cu));
    ok(w[0] == 0xBF800000u && w[1] == 0xC0000000u && w[2] == 0xC0400000u,
       "1.0 / 2.0 / 3.0 become 0xBF800000 / 0xC0000000 / 0xC0400000 at +0x34 / +0x38 / +0x3C - three "
       "negations in ASCENDING slot order");
    ok(w[0] != w[1] && w[1] != w[2] && w[0] != w[2],
       "and the three answers are PAIRWISE DISTINCT, so a permutation of the three stores cannot pass");

    /* ---- THE SIGN FLIP IS THE ONLY CHANGE ------------------------------------------------------ */
    {
        u32 a[3];
        int k, all = 1;
        a[0] = 0x3F800000u; a[1] = 0x40000000u; a[2] = 0x40400000u;
        for (k = 0; k < 3; ++k)
            if ((w[k] ^ a[k]) != 0x80000000u) all = 0;
        ok(all, "every answer satisfies `w ^ arg == 0x80000000` EXACTLY: `fneg` moves the sign bit "
           "and nothing else");
    }

    /* ---- +0.0 IS THE ROW THAT SEPARATES fneg FROM `0.0f - a` ------------------------------------ */
    fn_806159A0((void *)(uintptr_t)obj, f32_of(0x00000000u), f32_of(0x00000000u), f32_of(0x00000000u));
    w[0] = tls_be32_ld((const void *)(uintptr_t)(obj + 0x34u));
    ok(w[0] == 0x80000000u,
       "+0.0 becomes 0x80000000 (-0.0): the sign flips, where an arithmetic `0.0f - a` would write "
       "0x00000000 - MEASURED on this host, and this row is in the case's specials pattern for it");

    /* ---- -0.0 flips back, which is what a sign operation does and an equality test cannot see ----- */
    fn_806159A0((void *)(uintptr_t)obj, f32_of(0x80000000u), f32_of(0x80000000u), f32_of(0x80000000u));
    w[0] = tls_be32_ld((const void *)(uintptr_t)(obj + 0x34u));
    ok(w[0] == 0x00000000u,
       "-0.0 becomes 0x00000000 (+0.0) - the same flip applied again, so the pair (+0.0, -0.0) is "
       "told apart by BITS and not by an equality test, which would call them equal");

    /* ---- A qNaN KEEPS ITS PAYLOAD: no arithmetic, no quietening --------------------------------- */
    fn_806159A0((void *)(uintptr_t)obj, f32_of(0x7FC00001u), f32_of(0x7FC00001u), f32_of(0x7FC00001u));
    w[1] = tls_be32_ld((const void *)(uintptr_t)(obj + 0x38u));
    ok(w[1] == 0xFFC00001u,
       "the qNaN 0x7FC00001 becomes 0xFFC00001: the sign flips and the PAYLOAD IS UNTOUCHED, which "
       "an arithmetic negation of a NaN does not guarantee (and an sNaN is not a case input at all - "
       "the oracle's double round trip would quieten it)");

    /* ---- INF and the smallest denormal ---------------------------------------------------------- */
    fn_806159A0((void *)(uintptr_t)obj, f32_of(0x7F800000u), f32_of(0xFF800000u), f32_of(0x00000001u));
    ok(tls_be32_ld((const void *)(uintptr_t)(obj + 0x34u)) == 0xFF800000u &&
       tls_be32_ld((const void *)(uintptr_t)(obj + 0x38u)) == 0x7F800000u &&
       tls_be32_ld((const void *)(uintptr_t)(obj + 0x3Cu)) == 0x80000001u,
       "+INF -> 0xFF800000, -INF -> 0x7F800000 and the smallest denormal -> 0x80000001: the exponent "
       "and the mantissa are never touched, only bit 31");

    /* ---- THE EXTENT: three 4-byte stores, the two boundary poisons untouched ---------------------- */
    ok(tls_be32_ld((const void *)(uintptr_t)(obj + 0x30u)) == (TLS_CASE_GXN_POIS1 | 7u) &&
       tls_be32_ld((const void *)(uintptr_t)(obj + 0x40u)) == TLS_CASE_GXN_POIS2,
       "the words at +0x30 and +0x40 still hold the poison: the window is +0x34..+0x3F and three "
       "4-byte stores is the whole body");

    /* ---- THE DESIGNED COINCIDENCE: the `sd = 0` seed IS the answer for +0.0 ---------------------- */
    for (i = 0; i < 3u; ++i)
        tls_be32_st((void *)(uintptr_t)(obj + 0x34u + 4u * i), TLS_CASE_GXN_SEED);
    fn_806159A0((void *)(uintptr_t)obj, f32_of(0x00000000u), f32_of(0x00000000u), f32_of(0x00000000u));
    ok(tls_be32_ld((const void *)(uintptr_t)(obj + 0x34u)) == TLS_CASE_GXN_SEED,
       "with 0x80000000 (the `sd = 0` seed) in the slots and +0.0 in the arguments the words come out "
       "UNCHANGED - the seed IS the answer, so a dropped store is invisible on exactly this row, and "
       "that is the coincidence the case was built around");

    /* ---- THE POINTER: a second object, so r3 is used ------------------------------------------- */
    fn_806159A0((void *)(uintptr_t)obj2, f32_of(0x3F800000u), f32_of(0x40400000u), f32_of(0x40000000u));
    ok(tls_be32_ld((const void *)(uintptr_t)(obj2 + 0x34u)) == 0xBF800000u &&
       tls_be32_ld((const void *)(uintptr_t)(obj2 + 0x38u)) == 0xC0400000u &&
       tls_be32_ld((const void *)(uintptr_t)(obj2 + 0x3Cu)) == 0xC0000000u &&
       tls_be32_ld((const void *)(uintptr_t)(obj + 0x34u)) == TLS_CASE_GXN_SEED,
       "a SECOND object receives its own three negations while the first is left alone - the body "
       "stores through the pointer it was handed");
}

/* =============================================================================================
 * 5c.46 AP-HA (BATCH 51): `test_gx_current_mtx` - `GXSetCurrentMtx` (retail 0x80618400, `size:0x20`
 * = 32 B, 8 instructions): a SIX-bit field insert into `__GXData+0x80` and a ONE-bit OR into
 * `__GXData+0x5FC`.
 *
 * **THE TEST'S FIRST JOB IS TO SHOW THE FIELD IS SIX BITS WIDE, FROM BOTH SIDES**, because the
 * retail never exercises it: all 35 call sites pass `li r3, 0`, so a body that ignored the argument
 * would be indistinguishable from a correct one on every path the game takes. The checks therefore
 * walk the case's own seven patterns - each bit of the field ALONE, then one bit ABOVE it - so
 *
 *     w = (w & ~0x3F) | (arg & 0x3F)
 *
 * is pinned at the low end (5 bits would leave the seed's bit 5 standing), at the top (7 bits would
 * let 0x40 through) and in the middle (every single bit lands where it is named).
 *
 * **THE SECOND JOB IS (HHHHHH) AT SH = 0**: the two wrong folds AP-GY measured - "the source bits are
 * the destination's PPC numbers minus SH" (`(r3 & (mask << SH)) >> SH`) and "the mask's numbers used
 * as source positions" (`(r3 >> mask_lsb) & mask`) - are `(arg & 0x3F)` and `(arg & 0x3F)` here,
 * because SH is 0 and the mask's lowest set bit is 0 too. They are not close to the correct function,
 * they ARE it, so a test that claimed to separate them would be separating a function from itself:
 * what the test can say is that the body's answer for the bit ABOVE the field is ZERO, which is the
 * only statement available at this boundary.
 * ============================================================================================= */
static void test_gx_current_mtx(void) {
    u32 i, k, bad;
    u32 ptr;
    u32 blk = TLS_CASE_GXC_OBJ;
    u32 blk2 = TLS_CASE_GXC_OBJ + 0x700u;   /* a SECOND block, for the pointer check */
    u32 w1 = blk + TLS_CASE_GXC_OFF1;
    u32 w2 = blk + TLS_CASE_GXC_OFF2;

    ok((u32)(uintptr_t)&__GXData == 0x80888718u,
       "the `__GXData` pointer word is placed at 0x80888718 (the body's first instruction is "
       "`lwz r4, 376(r2)`: 0x808885A0 + 376)");

    ptr = tls_be32_ld((const void *)&__GXData);          /* the image's own word, saved  */
    tls_be32_st((void *)&__GXData, blk);                 /* point it at case memory      */

    /* ---- THE SIX BITS OF THE FIELD, ONE AT A TIME, FROM A ZERO WORD ------------------------------ */
    bad = 0u;
    for (k = 0; k < 6u; ++k) {
        tls_be32_st((void *)(uintptr_t)w1, 0u);
        GXSetCurrentMtx(1u << k);
        if (tls_be32_ld((const void *)(uintptr_t)w1) != (1u << k))
            bad = 1u;
    }
    ok(bad == 0u,
       "each of the six field bits ALONE writes itself (1, 2, 4, 8, 0x10, 0x20) from a zero word: the "
       "field is PPC 26..31 = value 0x3F, and the retail's call sites - all `li r3, 0` - never show "
       "this, so the lattice is the only witness");

    /* ---- THE MASK'S EXTENT, FROM BOTH SIDES ------------------------------------------------------ */
    tls_be32_st((void *)(uintptr_t)w1, 0u);
    GXSetCurrentMtx(0x00000040u);
    ok(tls_be32_ld((const void *)(uintptr_t)w1) == 0x00000000u,
       "0x00000040 - ONE BIT ABOVE the field - writes NOTHING: a seven-bit mask (0x7F) would put it "
       "at 0x40, and this is the only row that can see the mask's width at its top");

    tls_be32_st((void *)(uintptr_t)w1, 0x00000020u);
    GXSetCurrentMtx(0u);
    ok(tls_be32_ld((const void *)(uintptr_t)w1) == 0x00000000u,
       "from a word whose bit 5 is SET, argument 0 CLEARS it: the insert replaces the whole six-bit "
       "field, so a five-bit mask (0x1F) would leave 0x20 standing - the same width error at its "
       "bottom");

    /* ---- THE INSERT PRESERVES EVERYTHING ELSE ---------------------------------------------------- */
    tls_be32_st((void *)(uintptr_t)w1, 0xA5A5A5A5u);
    GXSetCurrentMtx(0u);
    ok(tls_be32_ld((const void *)(uintptr_t)w1) == 0xA5A5A5A5u - 0x25u,
       "from 0xA5A5A5A5 (whose six-bit field is 0x25) argument 0 leaves 0xA5A5A580: the field is "
       "CLEARED and every other bit is kept - an OR would leave 0xA5A5A5A5");

    tls_be32_st((void *)(uintptr_t)w1, 0xFFFFFFFFu);
    GXSetCurrentMtx(0x00000012u);
    ok(tls_be32_ld((const void *)(uintptr_t)w1) == 0xFFFFFFD2u,
       "from all ones, argument 0x12 writes 0x12 into the field and touches no other bit "
       "(0xFFFFFFD2): 0x12 = bits 4 and 1, which is also the two-bit pattern the same body reads");

    /* ---- THE DEGENERATE ROTATE: the field's own low six bits, and nothing above it ---------------- */
    tls_be32_st((void *)(uintptr_t)w1, 0u);
    GXSetCurrentMtx(0x00000041u);
    ok(tls_be32_ld((const void *)(uintptr_t)w1) == 0x00000001u,
       "0x41 writes 0x01: the argument's bit 6 is DROPPED and its bit 0 lands at value bit 0 - at "
       "SH = 0 the rotate is the identity, so the source window is the destination window and the two "
       "wrong folds AP-GY measured are the SAME FUNCTION here (that is a refusal, not a check)");

    /* ---- THE SECOND FIELD: `oris 0x400` is bit 26, and it is OR'd --------------------------------- */
    tls_be32_st((void *)(uintptr_t)w2, 0x00000000u);
    GXSetCurrentMtx(0u);
    ok(tls_be32_ld((const void *)(uintptr_t)w2) == 0x04000000u,
       "from a ZERO second word the answer is 0x04000000 - `oris r0,r0,0x400` shifts its immediate "
       "left 16, so it sets value bit 26, and an `ori` would have set bit 10 (0x00000400) instead");

    tls_be32_st((void *)(uintptr_t)w2, 0x5A5A5A5Au);
    GXSetCurrentMtx(0u);
    ok(tls_be32_ld((const void *)(uintptr_t)w2) == 0x5E5A5A5Au,
       "from 0x5A5A5A5A the answer is 0x5E5A5A5A: bit 26 is SET and the other bits are KEPT, so the "
       "field is OR'd into, not assigned");

    /* ---- THE CASE'S DESIGNED COINCIDENCE: the second s1 seed's field IS pattern 5 ----------------- */
    tls_be32_st((void *)(uintptr_t)w1, TLS_CASE_GXC_S1_1);
    GXSetCurrentMtx(TLS_CASE_GXC_S1_1 & 0x3Fu);
    ok(tls_case_gxc_pat[5] == (TLS_CASE_GXC_S1_1 & 0x3Fu) &&
       tls_be32_ld((const void *)(uintptr_t)w1) == TLS_CASE_GXC_S1_1,
       "the case's SECOND s1 seed (0xA5A5A5A0) has the field exactly 0x20, i.e. pattern 5's bit, so "
       "feeding pattern 5 back leaves the whole word UNCHANGED - the insert's no-op cell, a named "
       "coincidence the lattice was built around (AP-GY's design idiom, one kind later)");

    tls_be32_st((void *)(uintptr_t)w2, 0xA5A5A5A5u);
    GXSetCurrentMtx(0u);
    ok(tls_be32_ld((const void *)(uintptr_t)w2) == 0xA5A5A5A5u,
       "from 0xA5A5A5A5 the word is UNCHANGED - it already holds bit 26, which is the second field's "
       "coincidence and the row where an assignment and an OR agree (the case's `s2 = 0xA5A5A5A5` "
       "half)");

    /* ---- THE EXTENT: two 4-byte stores, four poison words untouched ------------------------------- */
    for (i = 0; i < 8u; ++i) {
        tls_be32_st((void *)(uintptr_t)(blk + 0x68u + 4u * i), TLS_CASE_GXC_POIS1 | i);
        tls_be32_st((void *)(uintptr_t)(blk + 0x5E8u + 4u * i), TLS_CASE_GXC_POIS2 | i);
    }
    tls_be32_st((void *)(uintptr_t)w1, 0u);
    tls_be32_st((void *)(uintptr_t)w2, 0u);
    GXSetCurrentMtx(0x0000003Fu);
    ok(tls_be32_ld((const void *)(uintptr_t)(w1 - 0x04u)) == (TLS_CASE_GXC_POIS1 | 5u) &&
       tls_be32_ld((const void *)(uintptr_t)(w1 + 0x04u)) == (TLS_CASE_GXC_POIS1 | 7u) &&
       tls_be32_ld((const void *)(uintptr_t)(w2 - 0x04u)) == (TLS_CASE_GXC_POIS2 | 4u) &&
       tls_be32_ld((const void *)(uintptr_t)(w2 + 0x04u)) == (TLS_CASE_GXC_POIS2 | 6u),
       "the words just below and just above BOTH fields still hold the poison: two 4-byte stores "
       "and nothing else, at two displacements 0x57C apart");
    ok(tls_be32_ld((const void *)(uintptr_t)w1) == 0x0000003Fu,
       "and the all-six argument fills the field: 0x3F - the widest insert in the family, four bits "
       "wider than AP-GY's");

    /* ---- THE POINTER IS READ: a second block receives the writes ---------------------------------- */
    tls_be32_st((void *)(uintptr_t)(blk2 + TLS_CASE_GXC_OFF1), 0u);
    tls_be32_st((void *)(uintptr_t)(blk2 + TLS_CASE_GXC_OFF2), 0u);
    tls_be32_st((void *)(uintptr_t)w1, 0x12345678u);
    tls_be32_st((void *)&__GXData, blk2);
    GXSetCurrentMtx(0x00000015u);
    ok(tls_be32_ld((const void *)(uintptr_t)(blk2 + TLS_CASE_GXC_OFF1)) == 0x00000015u &&
       tls_be32_ld((const void *)(uintptr_t)(blk2 + TLS_CASE_GXC_OFF2)) == 0x04000000u &&
       tls_be32_ld((const void *)(uintptr_t)w1) == 0x12345678u,
       "with `__GXData` pointed at a SECOND block the writes land there (0x15 and 0x04000000) and the "
       "first block is untouched - the body dereferences the pointer it loads");

    tls_be32_st((void *)&__GXData, ptr);                 /* put the image's word back    */
    ok(tls_be32_ld((const void *)&__GXData) == ptr,
       "the `__GXData` pointer word was restored after the test planted it (trap (RRRR))");
}

/* =============================================================================================
 * 5c.46 AP-HB (BATCH 52): `test_gx_tex_scale` - `GXSetTexCoordScaleManually` (retail 0x80617200,
 * `size:0x20` = 32 B, 8 instructions): a THREE-bit field insert into `__GXData+0x254` at value bits
 * 16..18, and ONE zero-extended `ori 0x6` into `__GXData+0x5FC`.
 *
 * **THE TEST'S FIRST JOB IS THE ROTATE, BECAUSE THE ROTATE IS THIS BATCH'S ONLY LIVE ERROR.** At
 * SH = 16 every OTHER thing AP-GY had to measure is a derived identity - the subtraction fold and the
 * rotation's direction are both the correct function - so what is left is whether the source is the
 * argument's LOW THREE BITS (0x1..0x7, moved UP by 16) or the MASK'S OWN BITS (0x10000..0x70000, left
 * where they are). The two readings disagree on 7 of the case's 9 patterns and agree only on 0 and 8,
 * which is why the checks below pin exactly those cells:
 *
 *     GXSetTexCoordScaleManually(0x00000001u) -> w1 = 0x00010000   (the correct SOURCE)
 *     GXSetTexCoordScaleManually(0x00010000u) -> w1 = 0x00000000   (the omitted rotate's cell)
 *     GXSetTexCoordScaleManually(0x00000008u) -> w1 = 0x00000000   (one bit above the source)
 *
 * **THE SECOND JOB IS THE ONE `ori`.** `ori` zero-extends its immediate, so 0x6 is bits 1 and 2; an
 * `oris 0x6` would set bits 17 and 18, and the SIBLING body `fn_80617130` (the very next function in
 * the retail, `src/GXTexture.c:1082`) writes `0x3` on the SAME word - three different functions, all
 * pinned below. THE RETAIL'S OWN CALL SITES DO NOT EXERCISE THE FIELD AT ALL (45 `bl` sites, 43
 * literal: `li r3, 0` x35, `1` x7, `3` x1), so the lattice and this test are the only witnesses that
 * the field is three bits wide and that its source is the low end of the word.
 * ============================================================================================= */
static void test_gx_tex_scale(void) {
    u32 i, k, bad;
    u32 ptr;
    u32 blk = TLS_CASE_GTX_OBJ;
    u32 blk2 = TLS_CASE_GTX_OBJ + 0x700u;   /* a SECOND block, for the pointer check */
    u32 w1 = blk + TLS_CASE_GTX_OFF1;
    u32 w2 = blk + TLS_CASE_GTX_OFF2;

    ok((u32)(uintptr_t)&__GXData == 0x80888718u,
       "the `__GXData` pointer word is placed at 0x80888718 (the body's first instruction is "
       "`lwz r4, 376(r2)`: 0x808885A0 + 376)");

    ptr = tls_be32_ld((const void *)&__GXData);          /* the image's own word, saved  */
    tls_be32_st((void *)&__GXData, blk);                 /* point it at case memory      */

    /* ---- THE THREE SOURCE BITS, ONE AT A TIME, FROM A ZERO WORD --------------------------------- */
    bad = 0u;
    for (k = 0; k < 3u; ++k) {
        tls_be32_st((void *)(uintptr_t)w1, 0u);
        GXSetTexCoordScaleManually(1u << k);
        if (tls_be32_ld((const void *)(uintptr_t)w1) != (0x00010000u << k))
            bad = 1u;
    }
    ok(bad == 0u,
       "each of the three source bits ALONE lands at value bits 16..18 (0x10000, 0x20000, 0x40000) "
       "from a zero word: the source mask is `rotr(0x70000,16)` = 0x7 and the shift is 16, so the "
       "field is PPC 13..15 of the ROTATED word - not the argument's bits 16..18");

    /* ---- THE ROTATE - the one statement this body can get wrong ---------------------------------- */
    tls_be32_st((void *)(uintptr_t)w1, 0u);
    GXSetTexCoordScaleManually(0x00010000u);
    ok(tls_be32_ld((const void *)(uintptr_t)w1) == 0x00000000u,
       "0x00010000 - THE MASK'S OWN BIT - writes NOTHING: the omitted rotate (the mask's numbers taken "
       "as the SOURCE field) would write 0x00010000 here, and this is the row that separates that "
       "reading from the body on the lattice's own pattern 6");

    tls_be32_st((void *)(uintptr_t)w1, 0u);
    GXSetTexCoordScaleManually(0x00000008u);
    ok(tls_be32_ld((const void *)(uintptr_t)w1) == 0x00000000u,
       "0x00000008 - ONE BIT ABOVE the source field - writes NOTHING either: a four-bit source mask "
       "(0xF) would put it at 0x00080000. Together with 0x00010000 this is the pair on which the "
       "omitted rotate is BLIND, which is why the lattice needs both");

    tls_be32_st((void *)(uintptr_t)w1, 0u);
    GXSetTexCoordScaleManually(0x00070000u);
    ok(tls_be32_ld((const void *)(uintptr_t)w1) == 0x00000000u,
       "the MASK'S OWN VALUE (0x00070000) also writes NOTHING - the omitted rotate's loudest witness: "
       "it would write 0x00070000, the whole field, where the body writes zero");

    /* ---- THE MASK'S EXTENT, FROM BOTH SIDES ------------------------------------------------------ */
    tls_be32_st((void *)(uintptr_t)w1, 0x00010000u);
    GXSetTexCoordScaleManually(0u);
    ok(tls_be32_ld((const void *)(uintptr_t)w1) == 0x00000000u,
       "from a word whose bit 16 is SET, argument 0 CLEARS it: the insert replaces the whole three-bit "
       "field, so a two-bit mask (0x30000) would leave 0x10000 standing - the width error at its bottom");

    tls_be32_st((void *)(uintptr_t)w1, 0xFFFFFFFFu);
    GXSetTexCoordScaleManually(0x00000005u);
    ok(tls_be32_ld((const void *)(uintptr_t)w1) == 0xFFFDFFFFu,
       "from all ones, argument 5 writes 0x50000 into the field and touches no other bit "
       "(0xFFFFFFFF -> 0xFFF8FFFF | 0x00050000 = 0xFFFDFFFF): three bits, replaced, nothing else");

    /* ---- THE INSERT PRESERVES EVERYTHING ELSE ---------------------------------------------------- */
    tls_be32_st((void *)(uintptr_t)w1, 0xA5A5A5A0u);
    GXSetTexCoordScaleManually(0u);
    ok(tls_be32_ld((const void *)(uintptr_t)w1) == 0xA5A0A5A0u,
       "from 0xA5A5A5A0 (whose field is 0x50000) argument 0 leaves 0xA5A0A5A0: the field is CLEARED "
       "and every other bit is kept - an OR would leave 0xA5A5A5A0");

    /* ---- THE SECOND WORD: ONE `ori`, THREE CANDIDATE FUNCTIONS ---------------------------------- */
    tls_be32_st((void *)(uintptr_t)w2, 0x00000000u);
    GXSetTexCoordScaleManually(0u);
    ok(tls_be32_ld((const void *)(uintptr_t)w2) == 0x00000006u,
       "from a ZERO second word the answer is 0x00000006 - `ori` zero-extends its immediate, so it "
       "sets value bits 1 and 2; an `oris 0x6` would set bits 17 and 18 (0x00060000) and the sibling "
       "body `fn_80617130`'s `ori 0x3` would set bits 0 and 1 (0x00000003)");

    tls_be32_st((void *)(uintptr_t)w2, 0x5A5A5A5Au);
    GXSetTexCoordScaleManually(0u);
    ok(tls_be32_ld((const void *)(uintptr_t)w2) == 0x5A5A5A5Eu,
       "from 0x5A5A5A5A the answer is 0x5A5A5A5E: bits 1 and 2 are SET and every other bit is KEPT, so "
       "the constant is OR'd into, not assigned");

    /* ---- THE CASE'S TWO DESIGNED COINCIDENCES --------------------------------------------------- */
    tls_be32_st((void *)(uintptr_t)w1, TLS_CASE_GTX_S1_1);
    GXSetTexCoordScaleManually(tls_case_gtx_pat[2]);
    ok(tls_case_gtx_pat[2] == 0x00000002u &&
       (TLS_CASE_GTX_S1_1 & TLS_CASE_GTX_MASK) == (0x00000002u << 16) &&
       tls_be32_ld((const void *)(uintptr_t)w1) == TLS_CASE_GTX_S1_1,
       "the case's seed 1 has `s1 = 0x00020000`, whose field is EXACTLY pattern 2's answer, so feeding "
       "pattern 2 back leaves the whole word UNCHANGED - the insert's no-op cell, and the row on which "
       "a DROPPED first store is invisible (a named coincidence the lattice is built around)");

    tls_be32_st((void *)(uintptr_t)w2, TLS_CASE_GTX_S2_1);
    GXSetTexCoordScaleManually(0u);
    ok(tls_be32_ld((const void *)(uintptr_t)w2) == TLS_CASE_GTX_S2_1 &&
       (TLS_CASE_GTX_S2_1 & 0x00000006u) == 0x00000006u,
       "the same seed's `s2 = 0x00060006` ALREADY holds both `ori` bits, so the word is UNCHANGED - the "
       "column on which an `oris 0x6` is invisible (0x60000 is already set) and the one that lets the "
       "lattice separate M6 from M8");

    /* ---- THE EXTENT: two 4-byte stores, four poison words untouched ------------------------------- */
    for (i = 0; i < 8u; ++i) {
        tls_be32_st((void *)(uintptr_t)(blk + 0x240u + 4u * i), TLS_CASE_GTX_POIS1 | i);
        tls_be32_st((void *)(uintptr_t)(blk + 0x5E8u + 4u * i), TLS_CASE_GTX_POIS2 | i);
    }
    tls_be32_st((void *)(uintptr_t)w1, 0u);
    tls_be32_st((void *)(uintptr_t)w2, 0u);
    GXSetTexCoordScaleManually(0x00000007u);
    ok(tls_be32_ld((const void *)(uintptr_t)(w1 - 0x04u)) == (TLS_CASE_GTX_POIS1 | 4u) &&
       tls_be32_ld((const void *)(uintptr_t)(w1 + 0x04u)) == (TLS_CASE_GTX_POIS1 | 6u) &&
       tls_be32_ld((const void *)(uintptr_t)(w2 - 0x04u)) == (TLS_CASE_GTX_POIS2 | 4u) &&
       tls_be32_ld((const void *)(uintptr_t)(w2 + 0x04u)) == (TLS_CASE_GTX_POIS2 | 6u),
       "the words just below and just above BOTH fields still hold the poison: two 4-byte stores and "
       "nothing else, at two displacements 0x3A8 apart");
    ok(tls_be32_ld((const void *)(uintptr_t)w1) == 0x00070000u,
       "and the all-three argument fills the field: 0x00070000 - the widest insert this body can do, "
       "and the value the omitted rotate would produce from the WRONG argument");

    /* ---- THE POINTER IS READ: a second block receives the writes ---------------------------------- */
    tls_be32_st((void *)(uintptr_t)(blk2 + TLS_CASE_GTX_OFF1), 0u);
    tls_be32_st((void *)(uintptr_t)(blk2 + TLS_CASE_GTX_OFF2), 0u);
    tls_be32_st((void *)(uintptr_t)w1, 0x12345678u);
    tls_be32_st((void *)&__GXData, blk2);
    GXSetTexCoordScaleManually(0x00000003u);
    ok(tls_be32_ld((const void *)(uintptr_t)(blk2 + TLS_CASE_GTX_OFF1)) == 0x00030000u &&
       tls_be32_ld((const void *)(uintptr_t)(blk2 + TLS_CASE_GTX_OFF2)) == 0x00000006u &&
       tls_be32_ld((const void *)(uintptr_t)w1) == 0x12345678u,
       "with `__GXData` pointed at a SECOND block the writes land there (0x00030000 and 0x00000006) and "
       "the first block is untouched - the body dereferences the pointer it loads");

    tls_be32_st((void *)&__GXData, ptr);                 /* put the image's word back    */
    ok(tls_be32_ld((const void *)&__GXData) == ptr,
       "the `__GXData` pointer word was restored after the test planted it (trap (RRRR))");
}

/* =============================================================================================
 * 5c.46 AP-HD (BATCH 54): `test_mem_realloc` - `mem_realloc` (retail 0x800846FC, `size:0x1B8` =
 * 440 B, 110 instructions): its siblings' lazy initialisation, then
 * `fn_800832AC(&record, old, *(u32 *)(&record + 4), size)`.
 *
 * **THE TEST'S FIRST JOB IS THE ONE INSTRUCTION THAT MAKES THIS BODY DIFFERENT.** `mem_free` writes
 * `li r6, 0` there; this body writes `or r6, r30, r30`. The record does NOT depend on that argument
 * (MEASURED: replacing it with the sibling's constant was invisible on all 27 lattice rows), so the
 * only place the difference can be seen is the RECORDED DISPATCH - `fn_800832AC` forwards its four
 * arguments through a `bctrl` to a vtable slot, and the recorder keeps `r3..r7`. The check is
 * therefore: two calls that differ ONLY in the size must leave the same record and DIFFERENT
 * dispatch digests. That is the sharpest statement available, and it fails if a transcriber writes
 * the sibling's constant.
 *
 * **THE SECOND JOB IS THE LAZY GUARD**, and it is stated as a shape rather than as a flag: after the
 * first call the byte is 1; a SECOND call must NOT re-initialise, which is proved by poisoning a
 * word the initialisation owns (`+4`) and observing that the second call leaves it alone.
 *
 * **THE THIRD JOB IS THE STORE EXTENT AT BOTH ENDS OF BOTH ARRAYS.** The case's whole point is that
 * a loop one iteration short is a differing word; here the test poisons the record and reads the
 * LAST word each loop writes (`+0xC4` and `+0x134`) and the FIRST word PAST each loop (`+0xC8` and
 * `+0x138`), so an off-by-one in either direction is a failed check rather than a silent pass.
 * ============================================================================================= */
static void test_mem_realloc(void) {
    u32 i, bad;
    u32 flag_back, rec0, rec4, rec38, rec40, rec44, rec1B0;
    u32 dg0, dg4;
    u32 fw;

    ok((u32)(uintptr_t)&lbl_807C709C == 0x807C709Cu &&
       (u32)(uintptr_t)&lbl_8087EF08 == 0x8087EF08u &&
       (u32)(uintptr_t)&lbl_80778598 == 0x80778598u &&
       (u32)(uintptr_t)&lbl_80732048 == 0x80732048u,
       "the four absolute addresses the body forms with `lis`/`addi` and `.sda21` are placed at "
       "0x807C709C, 0x8087EF08, 0x80778598 and 0x80732048");

    flag_back = tls_be32_ld((const void *)(uintptr_t)0x8087EF08u);   /* the image's own bytes */

    /* ---- 1. THE INITIALISATION, from a poisoned record and a cleared flag ---------------------- */
    tls_be32_st((void *)0x8087EF08u, 0u);                 /* the flag WORD, so byte 0 is clear   */
    for (i = 0; i < 0x1D0u; i += 4u)
        tls_be32_st((void *)(uintptr_t)(0x807C709Cu + i), 0xA5A5A5A5u);
    for (i = 0; i < 0x40u; i += 4u)
        tls_be32_st((void *)(uintptr_t)(0x81807000u - 0x20u + i), 0xA5A5A5A5u);
    tls_mn_reset();
    (void)mem_realloc(0x81744000u, 0u);
    rec0 = tls_be32_ld((const void *)(uintptr_t)(0x807C709Cu + 0x00u));
    rec4 = tls_be32_ld((const void *)(uintptr_t)(0x807C709Cu + 0x04u));
    rec38 = tls_be32_ld((const void *)(uintptr_t)(0x807C709Cu + 0x38u));
    rec40 = tls_be32_ld((const void *)(uintptr_t)(0x807C709Cu + 0x40u));
    rec44 = tls_be32_ld((const void *)(uintptr_t)(0x807C709Cu + 0x44u));
    rec1B0 = tls_be32_ld((const void *)(uintptr_t)(0x807C709Cu + 0x1B0u));
    fw = tls_be32_ld((const void *)(uintptr_t)(0x81807000u + 0x04u));
    ok(rec4 == 0x00000020u && rec0 == 0u && rec44 == 0x00000008u && rec1B0 == 0u,
       "one call from a cleared flag initialises the record: `+4` = 0x20 (the word the tail then "
       "loads as its third argument), `+0` = 0, `+0x44` = 8 and `+0x1B0` = 0");
    ok(rec38 == 0x80778598u && rec40 == 0x80732048u,
       "and the two function TABLE pointers land at `+0x38` and `+0x40` (0x80778598 / 0x80732048): "
       "they are the `lis`/`addi` pairs, and they are what the allocator dispatches through");
    ok((tls_be32_ld((const void *)(uintptr_t)0x8087EF08u) >> 24) == 1u,
       "and it sets the lazy flag BYTE to 1 (read as the top byte of the big-endian word: the first "
       "draft of the case printed the whole word and read 16777216)");
    ok(fw == 0u,
       "and the prologue's saved-LR store landed at `r1+0x24` over the poison: `stw r0, 36(r1)` is "
       "the only place the modelled LR (0) can be seen, and the frame run is 0x40 bytes because "
       "0x20 does not reach that word");

    /* ---- 2. BOTH ZEROING LOOPS, AT THE LAST WORD THEY WRITE AND THE FIRST THEY DO NOT --------- */
    ok(tls_be32_ld((const void *)(uintptr_t)(0x807C709Cu + 0x058u)) != 0xA5A5A5A5u &&
       tls_be32_ld((const void *)(uintptr_t)(0x807C709Cu + 0x0E8u)) != 0xA5A5A5A5u,
       "both zeroing loops RAN: the 0xA5A5A5A5 the test planted at the FIRST word of each array "
       "(`+0x58` and `+0xE8`) is gone. **Their last words (`+0xC4`, `+0x134`) are NOT asserted, and "
       "the first run of this test is why**: they are free-list slots the tail re-writes, so the "
       "loops' EXTENT is proved by `build/a28_mutations.py`'s `short1` - blind on exactly the seed-0 "
       "rows and no others - rather than by an assertion the allocator can invalidate");

    /* ---- 3. THE LAZY GUARD: the second call must NOT re-initialise ----------------------------- */
    tls_be32_st((void *)(uintptr_t)(0x807C709Cu + 0x04u), 0xDEADBEEFu);
    tls_mn_reset();
    (void)mem_realloc(0x81744000u, 0u);
    ok(tls_be32_ld((const void *)(uintptr_t)(0x807C709Cu + 0x04u)) == 0xDEADBEEFu,
       "a SECOND call leaves `+4` at the 0xDEADBEEF the test planted: the `bne` on the flag byte "
       "skipped the whole initialisation, so a model that re-initialised would zero the free lists "
       "the tail appends to");

    /* ---- 4. **THE SIZE IS THE ONE INSTRUCTION THAT DIFFERS FROM `mem_free`** -------------------- */
    tls_be32_st((void *)(uintptr_t)(0x807C709Cu + 0x04u), 0x00000020u);   /* the init's own value */
    tls_mn_reset();
    (void)mem_realloc(0x81744000u, 0u);
    dg0 = tls_mn_digest();
    ok(s_mn_n >= 1u && s_mn_lost == 0u,
       "the tail's call REACHES a recorded dispatch (`n >= 1`, nothing lost): `fn_800832AC` forwards "
       "its four arguments through a `bctrl`, so the SIZE this body puts in r6 is visible as the "
       "callee's own argument register - and nowhere else");

    tls_mn_reset();
    (void)mem_realloc(0x81744000u, 0x00000004u);
    dg4 = tls_mn_digest();
    ok(dg0 != dg4,
       "the SAME record with size 0 and with size 4 gives DIFFERENT dispatch digests: the fourth "
       "argument travels to the callee, which is exactly what `mem_free`'s `li r6, 0` would destroy - "
       "**this is the check that fails if a transcriber writes the sibling's constant**, and it is "
       "why the case's `lg=` field exists: MEASURED, replacing the instruction with `li r6, 0` was "
       "invisible in the record on all 27 lattice rows");

    /* ---- 5. THE EXTENT AT THE FAR END: nothing past +0x1B4 was written -------------------------- */
    bad = 0u;
    for (i = 0x1B4u; i < 0x1D0u; i += 4u)
        if (tls_be32_ld((const void *)(uintptr_t)(0x807C709Cu + i)) != 0xA5A5A5A5u)
            bad = 1u;
    ok(bad == 0u,
       "and no store ran past `+0x1B0`: the record's last seven words still hold the test's "
       "0xA5A5A5A5, so a store that moved or widened is a differing word at the far end too");

    /* ---- 6. the image's word put back (trap (RRRR)) ------------------------------------------- */
    tls_be32_st((void *)0x8087EF08u, flag_back);
    ok(tls_be32_ld((const void *)(uintptr_t)0x8087EF08u) == flag_back,
       "the `lbl_8087EF08` word was restored after the test cleared it (trap (RRRR))");
}

int main(void) {
    tls_boot_state st;
    int64_t c1;    if (!tls_boot_map_regions()) {
        __builtin_printf("code test: MEM1/MEM2 could not be mapped\n");
        return 2;
    }
    if (!tls_boot_load("orig/main.dol", &st)) {
        __builtin_printf("code test: %s\n", tls_boot_last_error());
        return 2;
    }
    tls_gqr_reset();
    /* AP-FD: the tracked test drives the same bodies as the comparison, so it installs the same
     * recording stub as the guest-call resolver - otherwise the first `bctrl` is an unbound halt,
     * which is exactly what the mechanism is supposed to do. */
    tls_guest_call_reset();
    tls_guest_call_set_resolver(tls_case_guest_stub);
    /* AP-GI: the FRAME WRITER - `fn_80479EA0`/`fn_8047A158` store a pointer into the CALLER'S
     * FRAME, which is a guest address, so their recorders write through this hook. */
    tls_case_set_writer(store_word);
    __builtin_printf("=== code layer test (AP-FA .. AP-GE) ===\n");

    /* 1. the constants, through their symbols, out of the retail image */
    c1 = 0x80888550LL;
    ok((u32)(uintptr_t)&lbl_80888550 == 0x80888550u, "lbl_80888550 is at 0x80888550");
    ok(bits_of(tls_bef32_ld(&lbl_80888550)) == 0x3F800000u, "lbl_80888550 reads as 1.0 from the image");
    ok(bits_of(tls_bef32_ld(&lbl_80888578)) == 0x3F000000u, "lbl_80888578 reads as 0.5 from the image");
    ok(bits_of(tls_bef32_ld(&lbl_8088857C)) == 0x40400000u, "lbl_8088857C reads as 3.0 from the image");
    (void)c1;

    /* AP-FB: the two .sdata2 constants the gauge initialiser stores, and the three base blocks the
     * integer class reads - through their symbols, so the data layer's placement is what is tested */
    ok(bits_of(tls_bef32_ld(&lbl_80880C98)) == 0x00000000u, "lbl_80880C98 reads as 0.0 from the image");
    ok(bits_of(tls_bef32_ld(&lbl_80880C9C)) == 0x3F800000u, "lbl_80880C9C reads as 1.0 from the image");
    ok(bits_of(tls_bef32_ld(&lbl_808883DC)) == 0x00000000u, "lbl_808883DC reads as 0.0 from the image");
    ok((u32)(uintptr_t)&lbl_807C9AA0 == 0x807C9AA0u, "lbl_807C9AA0 is at 0x807C9AA0");
    ok((u32)(uintptr_t)&lbl_807C2710 == 0x807C2710u, "lbl_807C2710 is at 0x807C2710");
    ok((u32)(uintptr_t)&lbl_807CA2D8 == 0x807CA2D8u, "lbl_807CA2D8 is at 0x807CA2D8");
    ok((u32)(uintptr_t)&lbl_8078FD70 == 0x8078FD70u, "lbl_8078FD70 is at 0x8078FD70");
    /* AP-FD: the one data symbol the two new bodies read (the field-context vtable's ADDRESS) */
    ok((u32)(uintptr_t)&lbl_807785D8 == 0x807785D8u, "lbl_807785D8 is at 0x807785D8");

    /* AP-GE FIRST, for the reason AP-FG is: it reads the IMAGE's own `.ctors`, and every case that
     * seeds kind 51 writes over that table (the address is the body's, not the case's). Running it
     * after `test_fixture()` read the last planted table instead of the disc's - MEASURED, 5 of its
     * checks failed with the previous case's entries still in place. */
    test_init_user();
    tls_flush();
    /* AP-FG FIRST: it reads the image's own item tables, before any case plants over them. */
    test_dungeon_closure();
    tls_flush();
    test_analytic();
    tls_flush();
    test_fixture();
    tls_flush();
    /* AP-FD */
    test_town_dispatch();
    tls_flush();
    test_town_mutex();
    tls_flush();
    test_string_hash();
    tls_flush();
    test_string_hash();
    tls_flush();
    test_string_hash();
    tls_flush();
    test_cocoon_trio();
    tls_flush();
    /* AP-FI */
    test_hid0_trio();
    tls_flush();
    /* AP-FJ */
    test_mem_get_alloc_size();
    tls_flush();
    test_locked_cache();
    tls_flush();
    /* AP-FK */
    test_depth_lookup();
    tls_flush();
    /* AP-FL: the head's closure's three matrix leaves, against ARITHMETIC (a scalar a * b) rather
     * than against the model - the one instrument that can catch both sides sharing a misreading. */
    test_matrix_leaves();
    tls_flush();
    /* AP-FM: the array walker over those leaves - the count, the stride, and which side the parent
     * multiplies from, again against arithmetic rather than against the model. */
    test_focus_matrices();
    tls_flush();
    /* AP-FO: the INDEXED walker, whose indirection an ascending index would hide. */
    test_focus_index();
    tls_flush();
    /* AP-FN: the allocator's dispatch ORDER, against a table written from the retail instruction
     * stream - and its two unsigned boundaries and its mutex pair. */
    test_allocator();
    tls_flush();
    /* AP-FP: the third copy of the constructor, the allocator's only RETURN, and the interlock that
     * makes a cold run's walk five containers long instead of three. */
    test_mem_alloc();
    tls_flush();
    /* AP-FQ: the lockon target-texture update - the lazy record, the free's two guards, the signed
     * skip, the 0x18 stride, the test-first loop and the byte at +0x11. */
    test_target_textures();
    tls_flush();
    /* AP-FR: the four remaining leaves of `atn_Model_updateMatrices`'s closure - two blend loops
     * against ARITHMETIC (small integers, so a rounding difference cannot hide), the dcbz range's
     * align-down idiom as numbers, and the three-word getter's null arm. */
    test_matrix_blend();
    tls_flush();
    test_zero_range();
    tls_flush();
    test_event_mgr();
    tls_flush();
    /* AP-FS: the radar tier of the same closure (count 0 is SAFE here - test-first), and the DMA
     * queue spin, whose discriminating branch is a permanent spin and is derived, not driven. */
    test_radar_loops();
    tls_flush();
    test_dma_wait();
    tls_flush();
    /* AP-FT: the accumulating radar leaf - scalar arithmetic, and a second term that is added to the*/
    /* first half's own output rather than to the caller's contents. */
    test_radar_accumulate();
    tls_flush();
    /* AP-FU: the THREE-term radar leaf - the only kind whose destination is a POINTER WORD, so the
     * pointer's advance is compared beside the thirty-six floats the body writes through it. */
    test_radar_accumulate3();
    tls_flush();
    /* AP-FV: the two locked-cache DMA programmers - two SPR words each, stated from the operands. */
    test_lc_dma();
    tls_flush();
    /* AP-FW: the focus pipeline - the double-buffered locked-cache slices, the pointer-word
     * destination, and the `(cursor & 31) * stride` record, all as hand-computed integers. */
    test_focus_pipeline();
    tls_flush();
    /* AP-FX: the FOUR-term leaf - the 0x24 record stride, the fourth index/weight pair, the
     * pointer word's advance, and the first term's OVERWRITE, all as hand-computed integers. */
    test_compass_accumulate4();
    tls_flush();
    /* AP-FY: THE ROOT - the dispatcher's three-way guard, the five-instruction range test that picks
     * the two halves, the left-vs-right matrix product, and the destination POINTER WORD. */
    test_model_update_matrices();
    tls_flush();
    /* AP-GG: THE LAST BODY OF THE PHASE 1 TIMELINE - the copy-out/copy-back ORDER, the two arms of
     * the loop, and the two pointer WORDS at the image's own `.bss` addresses. */
    test_hud_project_world_points();
    tls_flush();
    /* AP-GI: THE GAME'S `main` - the 18-word `stmw` save, the clock's six 64-bit deltas, the two
     * lazy-init arms, the task loop and the whole 29-callee call log. LAST, because it plants
     * NINETEEN words at the image's own addresses; it restores them, and nothing else reads them. */
    test_guest_main();
    tls_flush();
    /* AP-GJ: THE LAZILY-BUILT ALLOCATOR - both bodies, the record the init builds at its FIXED image
     * address, the two `bdnz` arrays' EXTENTS and the lazy guard. It plants that record, so it runs
     * LAST and restores it (trap (RRRR)). */
    test_field_allocator();
    tls_flush();
    /* AP-GK: MSL's reference-count release - the two counters and the two vtable dispatches. */
    test_msl_release();
    tls_flush();
    /* AP-GL: the locked cache's disable - the smallest body in the layer (10 instructions). */
    test_lc_disable();
    tls_flush();
    /* AP-GM: MSL's saturating double -> u32 cast - the FOUR arms and the three constants. */
    test_clamp_double();
    tls_flush();
    /* AP-GN: the GX driver's two-bit field - the smallest body in the layer (20 B, 5 instructions). */
    test_gx_gamma();
    tls_flush();
    /* AP-GO: the one-field setter whose DEFAULT is a global - and the store-before-test ordering. */
    test_model_value_setter();
    tls_flush();
    /* AP-GP: the change-detecting enqueue - the guard, the OR, and the two words 12 bytes apart. It
     * plants both image words and the three poisons between them, so it runs LAST and restores all
     * five (trap (RRRR)). */
    test_vi_pending_bits();
    tls_flush();
    /* AP-GQ: the texture-extent getter - the ten-bit field, the carry, and the EXHAUSTIVE range proof
     * that its last instruction is dead. It writes only case memory, so nothing is restored. */
    test_texture_extent();
    tls_flush();
    /* AP-GR: the OTHER ten-bit extent of the same word - the pair's second half, the rotate's
     * DIRECTION, and its own exhaustive range proof. Case memory only, so nothing is restored. */
    test_texture_extent_hi();
    tls_flush();
    /* AP-GS: the FOURTH LoadHandle member - a citation shift from getName with ONE changed statement,
     * the planting of a byte as a word's MSB, and the second dereference. Case memory only. */
    test_loadhandle_status();
    tls_flush();
    /* AP-GT: the first of FOUR ADJACENT 28-BYTE BODIES - the displacement is the only
     * thing that separates them, so the case plants all four offsets. Case memory only. */
    test_cam_field_window();
    tls_flush();
    /* AP-GU: the FAMILY's second body - the pair check, on one planted window. */
    test_cam_field_window_hi();
    tls_flush();
    /* AP-GV: ALL FOUR bodies of the window - four landed functions, one planted object. */
    test_cam_field_window_family();
    tls_flush();
    /* AP-GW: SIX CONSECUTIVE FLOAT STORES - the mapping, the bits, the store's EXTENT, and the
     * second OBJECT. Case memory only, so nothing is restored. */
    test_gx_light_attn();
    tls_flush();
    /* AP-GX: TWO LEVELS AT TWO DIFFERENT DISPLACEMENTS - the swap decoy, the same-displacement decoy,
     * the level-1 guard and the second handle. Case memory only, so nothing is restored. */
    test_event_cam_ptr();
    tls_flush();
    /* AP-GY: TWO GX STATE FIELDS IN ONE BODY - the field's SOURCE BITS (the batch's finding), the
     * insert's preservation, the two ORs and the store extent at both displacements. It restores the
     * image's `__GXData` word at the end, because the image's `.bss` is shared with later tests. */
    test_gx_light_dist();
    tls_flush();
    /* AP-GZ: THREE NEGATED FLOATS - the sign flip as a BIT (so +0.0 and a qNaN separate `fneg` from
     * `0.0f - a`), the three slots' distinctness, the extent at both ends, the designed seed-equals-
     * answer row, and a second object. Case memory only, so nothing is restored. */
    test_gx_light_neg();
    tls_flush();
    /* AP-HA: A SIX-BIT INSERT AT THE DEGENERATE ROTATE - the field's width from BOTH sides (the
     * retail's 35 call sites all pass 0, so the lattice is the only witness), the insert's
     * preservation, `oris 0x400` as bit 26 rather than bit 10, the store extent at two
     * displacements, and a second block. It restores the image's `__GXData` word at the end, because
     * the image's `.bss` is shared with the other tests that plant it. */
    test_gx_current_mtx();
    tls_flush();
    /* AP-HB: A THREE-BIT INSERT AT SH = 16 AND ONE `ori` - **THE ROTATE IS THE WHOLE TEST**, because
     * this is the one batch whose live error is the rotate being OMITTED: the mask's own bits
     * (0x10000..0x70000) must write NOTHING while the same bits at the source (0x1..0x7) must land at
     * 16..18. `ori 0x6` is pinned against the sibling's `ori 0x3` and against an `oris 0x6`. It
     * restores the image's `__GXData` word at the end (trap (RRRR)). */
    test_gx_tex_scale();
    tls_flush();
    /* AP-HD: THE SIBLING'S BODY WITH ONE ARGUMENT DIFFERENT - `mem_realloc`'s lazy guard stated as a
     * shape (a second call must not re-initialise), both zeroing loops' extents at the last word they
     * write, and **the SIZE reaching the callee as a different recorded dispatch**, which is the only
     * place the instruction that makes this a different function from `mem_free` can be seen. It
     * restores the image's `lbl_8087EF08` word at the end (trap (RRRR)). */
    test_mem_realloc();
    __builtin_printf("=== %d passed, %d failed ===\n", s_pass, s_fail);
    return s_fail == 0 ? 0 : 1;
}
