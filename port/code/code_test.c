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
#include "tls_ps.h"
#include "code_cases.h"

static int s_pass, s_fail;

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
    unsigned int bits[12];
} fixture;

static const fixture s_fixture[] = {
    { 0, 1, { 0x007FFFFF } },
    { 1, 1, { 0x450DE7D0 } },
    { 2, 1, { 0x4244A665 } },
    { 3, 3, { 0x44E73B12, 0x45126483, 0x44E4E7A4 } },
    { 4, 12, { 0xBF7C1347, 0x3E07117E, 0x3DE9C27B, 0x00000000, 0xBDEEC371, 0xBF7C0122,
               0x3E06FF65, 0x00000000, 0x3E04DCB7, 0x3DEE9A7E, 0x3F7C13E5, 0x00000000 } },
    { 7, 1, { 0x4241BB9A } },
    { 8, 3, { 0xC37E8000, 0x7FC00000, 0x7FC00001 } },
    { 16, 1, { 0x40000000 } },
    { 32, 1, { 0x7FC00000 } },
    { 33, 3, { 0x449C279C, 0x448FB303, 0xC48AC6CD } },
    { 34, 12, { 0xBBCC7F3C, 0xBF7FFE87, 0xBB1F4C48, 0x00000000, 0xBF7DC063, 0x3BC02F6B,
                0x3E074973, 0x00000000, 0xBE0744EF, 0x3B53EF11, 0xBF7DC154, 0x00000000 } },
    { 35, 1, { 0x449E1141 } },
    { 36, 1, { 0x4511B9E6 } },
    { 64, 12, { 0x7FC00001, 0x7FC00000, 0x7FC00000, 0x00000000, 0x7FC00000, 0x7FC00000,
                0x7FC00000, 0x00000000, 0x7FC00001, 0x7FC00001, 0x7FC00000, 0x00000000 } },
    { 100, 1, { 0x448E9F39 } },
    { 101, 1, { 0x4509BB66 } },
    { 102, 1, { 0x423C036C } },
    { 103, 3, { 0xC4961B95, 0x451D6B54, 0xC4963577 } },
    { 104, 12, { 0xBF7FDFC3, 0x3880F942, 0x3D007849, 0x00000000, 0x3880F942, 0xBF7FFF80,
                 0x3B807849, 0x00000000, 0x3D007849, 0x3B807849, 0x3F7FDF41, 0x00000000 } },
    { 500, 1, { 0x4494CEDE } },
    { 501, 1, { 0x450F7B24 } },
    { 502, 1, { 0x42047DC0 } },
    { 503, 3, { 0x40160240, 0x43287490, 0xC3145497 } },
    { 504, 12, { 0x3F800000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xBF7FFDFC,
                 0xBC007FFF, 0x00000000, 0x80000000, 0x3C007FFF, 0xBF7FFDFC, 0x00000000 } },
    { 1000, 1, { 0x437F0000 } },
    { 1024, 12, { 0x80000000, 0x3F800000, 0x00000000, 0x00000000, 0xBF800000, 0x80000000,
                  0x80000000, 0x00000000, 0x80000000, 0x80000000, 0x3F800000, 0x00000000 } },
    { 1500, 1, { 0x44867248 } },
    { 2000, 1, { 0x4B80017E } },
};

static void store_word(u32 addr, u32 bits) { tls_be32_st((void*)(uintptr_t)addr, bits); }
static u32 load_word(u32 addr) { return tls_be32_ld((void*)(uintptr_t)addr); }

static void test_fixture(void) {
    unsigned int k;
    char what[96];
    for (k = 0; k < sizeof(s_fixture) / sizeof(s_fixture[0]); ++k) {
        const fixture* f = &s_fixture[k];
        int fn = tls_case_function(f->index);
        unsigned int j;
        tls_case_write(f->index, store_word);
        if (fn == TLS_CASE_MTXQUAT) {
            for (j = 0; j < 12u; ++j) store_word(TLS_CASE_MTX + 4u * j, 0u);
            PSMTXQuat((void*)(uintptr_t)TLS_CASE_MTX, (const void*)(uintptr_t)TLS_CASE_Q);
        } else if (fn == TLS_CASE_MTXMULTVEC) {
            for (j = 0; j < 3u; ++j) store_word(TLS_CASE_DST + 4u * j, 0u);
            PSMTXMultVec((const void*)(uintptr_t)TLS_CASE_M, (const void*)(uintptr_t)TLS_CASE_SRC,
                         (void*)(uintptr_t)TLS_CASE_DST);
        } else if (fn == TLS_CASE_DOT) {
            float r = PSVECDotProduct((const void*)(uintptr_t)TLS_CASE_A,
                                      (const void*)(uintptr_t)TLS_CASE_B);
            __builtin_sprintf(what, "fixture case %u (PSVECDotProduct)", f->index);
            ok(bits_of(r) == f->bits[0], what);
            continue;
        } else if (fn == TLS_CASE_SQUAREMAG) {
            float r = PSVECSquareMag((const void*)(uintptr_t)TLS_CASE_A);
            __builtin_sprintf(what, "fixture case %u (PSVECSquareMag)", f->index);
            ok(bits_of(r) == f->bits[0], what);
            continue;
        } else {
            float r = PSVECMag((const void*)(uintptr_t)TLS_CASE_A);
            __builtin_sprintf(what, "fixture case %u (PSVECMag)", f->index);
            ok(bits_of(r) == f->bits[0], what);
            continue;
        }
        {
            u32 base = (fn == TLS_CASE_MTXQUAT) ? TLS_CASE_MTX : TLS_CASE_DST;
            int all = 1;
            for (j = 0; j < f->words; ++j)
                if (load_word(base + 4u * j) != f->bits[j])
                    all = 0;
            __builtin_sprintf(what, "fixture case %u (%s, %u word(s))", f->index,
                              fn == TLS_CASE_MTXQUAT ? "PSMTXQuat" : "PSMTXMultVec", f->words);
            ok(all, what);
        }
    }
}

int main(void) {
    tls_boot_state st;
    int64_t c1;

    if (!tls_boot_map_regions()) {
        __builtin_printf("code test: MEM1/MEM2 could not be mapped\n");
        return 2;
    }
    if (!tls_boot_load("orig/main.dol", &st)) {
        __builtin_printf("code test: %s\n", tls_boot_last_error());
        return 2;
    }
    tls_gqr_reset();
    __builtin_printf("=== code layer test (AP-FA) ===\n");

    /* 1. the constants, through their symbols, out of the retail image */
    c1 = 0x80888550LL;
    ok((u32)(uintptr_t)&lbl_80888550 == 0x80888550u, "lbl_80888550 is at 0x80888550");
    ok(bits_of(tls_bef32_ld(&lbl_80888550)) == 0x3F800000u, "lbl_80888550 reads as 1.0 from the image");
    ok(bits_of(tls_bef32_ld(&lbl_80888578)) == 0x3F000000u, "lbl_80888578 reads as 0.5 from the image");
    ok(bits_of(tls_bef32_ld(&lbl_8088857C)) == 0x40400000u, "lbl_8088857C reads as 3.0 from the image");
    (void)c1;

    test_analytic();
    test_fixture();

    __builtin_printf("=== %d passed, %d failed ===\n", s_pass, s_fail);
    return s_fail == 0 ? 0 : 1;
}
