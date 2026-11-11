/* =============================================================================================
 * 5c.46 AP-FA: the PowerPC FPU model the code layer's transliterations run on.
 *
 * EVERY function here is a transcription of `tools/DolRecomp/src/cpu/cpu.c`, whose line is named
 * beside it, because that model is the reference the runner's accepted 2 259-row timeline was
 * measured against. The reason for a copy rather than a call: cpu.c's models take a `CPUState*`
 * but the port has no guest register file - a transliterated leaf's registers are C locals. What
 * is copied is the ARITHMETIC (the Gekko quirks included); what is supplied here is the register
 * (`tls_ps`) and the FPU state, which is the platform layer's modelled FPSCR.
 *
 * THE GEKKO QUIRKS ARE NOT OPTIONAL, and each one is a place a "reasonable" reimplementation would
 * be silently wrong:
 *   - `force_25_bit`  (cpu.c:1392): the multiplicand of fmuls/ps_mul/ps_mulsN is truncated to 25
 *     mantissa bits. That is the 750CL's own multiply precision, and it moves the last bit.
 *   - `correct_single_fma_tie` (cpu.c:1413): a single-precision fused multiply-add whose exact
 *     result lands on a f32 tie is nudged by the residual. Without it PSVECMag differs in the last
 *     bit for some inputs.
 *   - `extend_f32_bits` (cpu.c:810): a paired-single register holds a single-precision value in a
 *     DOUBLE register, and a load EXTENDS the f32 bit pattern (NaN payload and denormal included)
 *     rather than converting it. A C `(f64)f32` cast is a different value for a NaN payload.
 *   - `ppc_approx_rsqrt` (cpu.c:1162): frsqrte is a 32-entry estimate table, not 1/sqrt. This is
 *     decision (a) in `port/include/tls_ps.h`.
 *
 * The verification is `tools/port_code_check.py`: it compiles cpu.c, runs the reference model and
 * this model over the same inputs, and prints the number compared and the number differing. A copy
 * that drifts is a red line in one command, which is the only kind of claim this project accepts.
 * ============================================================================================= */

#include <math.h>

#include "../platform/tls_platform.h"
#include "tls_be.h"
#include "tls_ps.h"

/* ---- bits ----------------------------------------------------------------------------------- */
static u32 f32_bits(f32 value) {
    u32 bits;
    __builtin_memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static f32 f32_value(u32 bits) {
    f32 value;
    __builtin_memcpy(&value, &bits, sizeof(value));
    return value;
}

static u64 f64_bits(f64 value) {
    u64 bits;
    __builtin_memcpy(&bits, &value, sizeof(bits));
    return bits;
}

static f64 f64_value(u64 bits) {
    f64 value;
    __builtin_memcpy(&value, &bits, sizeof(value));
    return value;
}

static int is_snan(f64 value) {
    u64 bits = f64_bits(value);
    u64 fraction = bits & 0x000FFFFFFFFFFFFFull;
    return (bits & 0x7FF0000000000000ull) == 0x7FF0000000000000ull &&
           fraction != 0 && (fraction & 0x0008000000000000ull) == 0;
}

static f64 quiet_nan(f64 value) {
    return f64_value(f64_bits(value) | 0x0008000000000000ull);
}

/* ---- the modelled FPSCR --------------------------------------------------------------------- */
enum {
    FPSCR_ZX     = 0x04000000u,
    FPSCR_XX     = 0x02000000u,
    FPSCR_VXSNAN = 0x01000000u,
    FPSCR_VXISI  = 0x00800000u,
    FPSCR_VXIDI  = 0x00400000u,
    FPSCR_VXZDZ  = 0x00200000u,
    FPSCR_VXIMZ  = 0x00100000u,
    FPSCR_FR     = 0x00040000u,
    FPSCR_FI     = 0x00020000u,
    FPSCR_VE     = 0x00000080u,
    FPSCR_OE     = 0x00000040u,
    FPSCR_UE     = 0x00000020u,
    FPSCR_ZE     = 0x00000010u,
    FPSCR_XE     = 0x00000008u,
    FPSCR_NI     = 0x00000004u,
};

/* cpu.c:1234. The 0x80000000 bit is FEX, which a sticky exception sets. */
static void set_fp_exception(u32 bit) {
    u32 fp = tls_platform_fpscr();
    if ((fp & bit) != bit)
        tls_platform_set_fpscr(fp | 0x80000000u);
    tls_platform_set_fpscr(tls_platform_fpscr() | bit);
}

/* cpu.c:1302: FPRF is bits 12-16 (the class code is the low five bits of that field). */
static void set_fprf(u32 value) {
    u32 fp = tls_platform_fpscr();
    tls_platform_set_fpscr((fp & ~(0x1Fu << 12)) | ((value & 0x1Fu) << 12));
}

static u32 classify_f32(f32 value) {
    u32 bits = f32_bits(value);
    u32 sign = bits >> 31;
    u32 exponent = bits & 0x7F800000u;
    u32 fraction = bits & 0x007FFFFFu;
    if (exponent == 0x7F800000u)
        return fraction ? 0x11u : (sign ? 0x09u : 0x05u);
    if (exponent == 0)
        return fraction ? (sign ? 0x18u : 0x14u) : (sign ? 0x12u : 0x02u);
    return sign ? 0x08u : 0x04u;
}

static u32 classify_f64(f64 value) {
    u64 bits = f64_bits(value);
    u64 sign = bits >> 63;
    u64 exponent = bits & 0x7FF0000000000000ull;
    u64 fraction = bits & 0x000FFFFFFFFFFFFFull;
    if (exponent == 0x7FF0000000000000ull)
        return fraction ? 0x11u : (sign ? 0x09u : 0x05u);
    if (exponent == 0)
        return fraction ? (sign ? 0x18u : 0x14u) : (sign ? 0x12u : 0x02u);
    return sign ? 0x08u : 0x04u;
}

/* A sticky exception the guest has ENABLED cannot be delivered by a layer with no exception model
 * (tls_platform.h, part 1). Naming it is the honest outcome: the alternative is a plausible wrong
 * value, which is the defect class this project keeps paying for. */
static void fp_exception_check(u32 exception) {
    u32 fp = tls_platform_fpscr();
    const u32 invalid = FPSCR_VXSNAN | FPSCR_VXISI | FPSCR_VXIDI | FPSCR_VXZDZ | FPSCR_VXIMZ;
    if ((exception & invalid) && (fp & FPSCR_VE))
        tls_platform_halt("unimplemented instruction: an ENABLED FP invalid-operation exception "
                          "(the port has no PPC exception model)");
    if ((exception & FPSCR_ZX) && (fp & FPSCR_ZE))
        tls_platform_halt("unimplemented instruction: an ENABLED FP zero-divide exception "
                          "(the port has no PPC exception model)");
    if ((exception & FPSCR_XX) && (fp & FPSCR_XE))
        tls_platform_halt("unimplemented instruction: an ENABLED FP inexact exception "
                          "(the port has no PPC exception model)");
}

static void clear_fi_fr(void) {
    tls_platform_set_fpscr(tls_platform_fpscr() & ~(FPSCR_FI | FPSCR_FR));
}

static void set_fi_fr(f64 exact, f64 rounded) {
    clear_fi_fr();
    if (isnan(exact) || exact == rounded)
        return;
    set_fp_exception(FPSCR_XX);
    tls_platform_set_fpscr(tls_platform_fpscr() | FPSCR_FI);
    if (fabs(rounded) > fabs(exact))
        tls_platform_set_fpscr(tls_platform_fpscr() | FPSCR_FR);
}

/* cpu.c:1605 */
static f32 force_single(f64 value) {
    if (tls_platform_fpscr() & FPSCR_NI) {
        u64 bits = f64_bits(value);
        if ((bits & 0x7FFFFFFFFFFFFFFFull) < 0x3810000000000000ull)
            return f32_value((u32)(bits >> 32) & 0x80000000u);
    }

    f32 result = (f32)value;
    if ((tls_platform_fpscr() & FPSCR_NI) && fpclassify(result) == FP_SUBNORMAL)
        return copysignf(0.0f, result);
    return result;
}

/* ---- the Gekko arithmetic ------------------------------------------------------------------- */
/* cpu.c:1383 */
static unsigned leading_zeroes_u64(u64 value) {
    unsigned count = 0;
    while ((value & 0x8000000000000000ull) == 0) {
        value <<= 1;
        count++;
    }
    return count;
}

/* cpu.c:1392: the multiplicand of every single-precision multiply is 25-bit. */
static f64 force_25_bit(f64 value) {
    u64 bits = f64_bits(value);
    u64 fraction = bits & 0x000FFFFFFFFFFFFFull;
    u64 keep_mask = 0xFFFFFFFFF8000000ull;
    u64 round = 0x0000000008000000ull;

    if ((bits & 0x7FF0000000000000ull) == 0 && fraction != 0) {
        unsigned shift = leading_zeroes_u64(fraction) - 11;
        if (shift < 28) {
            keep_mask = ~((1ull << (27 - shift)) - 1);
            round >>= shift;
        } else {
            keep_mask = ~0ull;
            round = 0;
        }
    }

    bits = (bits & keep_mask) + (bits & round);
    return f64_value(bits);
}

/* cpu.c:1413 */
static f64 correct_single_fma_tie(f64 a, f64 c, f64 addend, f64 result) {
    u64 bits = f64_bits(result);
    if ((bits & 0x000000001FFFFFFFull) != 0x0000000010000000ull)
        return result;

    f64 a_prime = addend - result;
    f64 b_prime = result + a_prime;
    f64 error = fma(a, c, a_prime) + (addend - b_prime);
    if (error == 0.0)
        return result;
    return f64_value((error > 0.0) == (result > 0.0) ? bits + 1 : bits - 1);
}

/* cpu.c:1426 */
static f64 single_fma_value(f64 a, f64 c, f64 addend) {
    f64 rounded_c = force_25_bit(c);
    f64 result = fma(a, rounded_c, addend);
    if ((tls_platform_fpscr() & 3u) == 0)
        result = correct_single_fma_tie(a, rounded_c, addend, result);
    return result;
}

/* ---- the binary single-precision result path (cpu.c:1638/1693) ------------------------------ */
typedef struct {
    f64 value;
    u32 exception;
} tls_fp_binary;

enum tls_fp_op { TLS_FP_ADD, TLS_FP_SUB, TLS_FP_MUL, TLS_FP_DIV };

static f64 force_25_for_op(f64 value, enum tls_fp_op op) {
    /* Only a MULTIPLY forces the multiplicand (cpu.c:1722 and ppc_ps_mul_op:1806). */
    return op == TLS_FP_MUL ? force_25_bit(value) : value;
}

static tls_fp_binary binary_fp(enum tls_fp_op op, f64 a, f64 b) {
    tls_fp_binary result = { 0.0, 0u };
    switch (op) {
    case TLS_FP_ADD: result.value = a + b; break;
    case TLS_FP_SUB: result.value = a - b; break;
    case TLS_FP_MUL: result.value = a * b; break;
    case TLS_FP_DIV: result.value = a / b; break;
    }

    if (op == TLS_FP_DIV && isinf(result.value) && b == 0.0) {
        result.exception = FPSCR_ZX;
    } else if (isnan(result.value)) {
        if (is_snan(a) || is_snan(b))
            result.exception = FPSCR_VXSNAN;
        clear_fi_fr();

        if (isnan(a))
            result.value = quiet_nan(a);
        else if (isnan(b))
            result.value = quiet_nan(b);
        else if (op == TLS_FP_MUL) {
            result.value = f64_value(0x7FF8000000000000ull);
            result.exception = FPSCR_VXIMZ;
        } else if (op == TLS_FP_DIV) {
            result.value = f64_value(0x7FF8000000000000ull);
            result.exception = b == 0.0 ? FPSCR_VXZDZ : FPSCR_VXIDI;
        } else {
            result.value = f64_value(0x7FF8000000000000ull);
            result.exception = FPSCR_VXISI;
        }
    } else if ((op == TLS_FP_ADD || op == TLS_FP_SUB) && (isinf(a) || isinf(b))) {
        clear_fi_fr();
    }

    if (result.exception)
        set_fp_exception(result.exception);
    return result;
}

static f32 binary_single(f64 a, f64 b, enum tls_fp_op op) {
    tls_fp_binary result = binary_fp(op, a, force_25_for_op(b, op));
    f32 rounded;
    if (result.exception)
        fp_exception_check(result.exception);
    rounded = force_single(result.value);
    if (isfinite(result.value))
        set_fi_fr(result.value, (f64)rounded);
    set_fprf(classify_f32(rounded));
    return rounded;
}

/* ---- scalar forms --------------------------------------------------------------------------- */
f32 tls_frsp(f64 b) {
    f32 rounded = force_single(b);
    if (isnan(b)) {
        int snan = is_snan(b);
        if (snan)
            set_fp_exception(FPSCR_VXSNAN);
        clear_fi_fr();
        if (snan && (tls_platform_fpscr() & FPSCR_VE))
            tls_platform_halt("unimplemented instruction: an ENABLED FP invalid-operation exception "
                              "on frsp (the port has no PPC exception model)");
    } else {
        set_fi_fr(b, (f64)rounded);
    }
    set_fprf(classify_f32(rounded));
    return rounded;
}

f32 tls_fadds(f64 a, f64 b) { return binary_single(a, b, TLS_FP_ADD); }
f32 tls_fsubs(f64 a, f64 b) { return binary_single(a, b, TLS_FP_SUB); }
f32 tls_fmuls(f64 a, f64 c) { return binary_single(a, c, TLS_FP_MUL); }
f32 tls_fdivs(f64 a, f64 b) { return binary_single(a, b, TLS_FP_DIV); }

/* The four FMA single forms (cpu.c ppc_fma:1434 with single=true), in the instruction's argument
 * order: fD, fA, fC, fB means a = fA, c = fC, b = fB, and fmsubs is `a*c - b`, fnmsubs is
 * `-(a*c) + b` = `b - a*c`. */
static f32 fma_single(f64 a, f64 c, f64 b, int subtract, int negative) {
    f64 addend = subtract ? -b : b;
    f64 result = (f64)(f32)single_fma_value(a, c, addend);

    if (isnan(result)) {
        if (is_snan(a) || is_snan(b) || is_snan(c))
            set_fp_exception(FPSCR_VXSNAN);
        clear_fi_fr();
        if (isnan(a))
            result = quiet_nan(a);
        else if (isnan(b))
            result = quiet_nan(b);
        else if (isnan(c))
            result = quiet_nan(c);
        else
            result = f64_value(0x7FF8000000000000ull);   /* the DEFAULT qNaN, +sign (cpu.c:1462) */
    }
    if (negative) {
        result = (f64)(f32)result;
        if (!isnan(result))
            result = -result;
    }
    {
        f32 rounded = force_single(result);
        set_fprf(classify_f32(rounded));
        return rounded;
    }
}

f32 tls_fmadds(f64 a, f64 c, f64 b)  { return fma_single(a, c, b, 0, 0); }
f32 tls_fmsubs(f64 a, f64 c, f64 b)  { return fma_single(a, c, b, 1, 0); }
f32 tls_fnmadds(f64 a, f64 c, f64 b) { return fma_single(a, c, b, 0, 1); }
f32 tls_fnmsubs(f64 a, f64 c, f64 b) { return fma_single(a, c, b, 1, 1); }

/* ---- the frsqrte / fres tables (cpu.c:1128 and :1139, adapted from Dolphin's FloatUtils) ----- */
typedef struct {
    s32 base;
    s32 dec;
} tls_estimate_entry;

static const tls_estimate_entry tls_frsqrte_table[32] = {
    {0x1a7e800, -0x568}, {0x17cb800, -0x4f3}, {0x1552800, -0x48d}, {0x130c000, -0x435},
    {0x10f2000, -0x3e7}, {0x0eff000, -0x3a2}, {0x0d2e000, -0x365}, {0x0b7c000, -0x32e},
    {0x09e5000, -0x2fc}, {0x0867000, -0x2d0}, {0x06ff000, -0x2a8}, {0x05ab800, -0x283},
    {0x046a000, -0x261}, {0x0339800, -0x243}, {0x0218800, -0x226}, {0x0105800, -0x20b},
    {0x3ffa000, -0x7a4}, {0x3c29000, -0x700}, {0x38aa000, -0x670}, {0x3572000, -0x5f2},
    {0x3279000, -0x584}, {0x2fb7000, -0x524}, {0x2d26000, -0x4cc}, {0x2ac0000, -0x47e},
    {0x2881000, -0x43a}, {0x2665000, -0x3fa}, {0x2468000, -0x3c2}, {0x2287000, -0x38e},
    {0x20c1000, -0x35e}, {0x1f12000, -0x332}, {0x1d79000, -0x30a}, {0x1bf4000, -0x2e6},
};

static const tls_estimate_entry tls_fres_table[32] = {
    {0x7ff800, 0x3e1}, {0x783800, 0x3a7}, {0x70ea00, 0x371}, {0x6a0800, 0x340},
    {0x638800, 0x313}, {0x5d6200, 0x2ea}, {0x579000, 0x2c4}, {0x520800, 0x2a0},
    {0x4cc800, 0x27f}, {0x47ca00, 0x261}, {0x430800, 0x245}, {0x3e8000, 0x22a},
    {0x3a2c00, 0x212}, {0x360800, 0x1fb}, {0x321400, 0x1e5}, {0x2e4a00, 0x1d1},
    {0x2aa800, 0x1be}, {0x272c00, 0x1ac}, {0x23d600, 0x19b}, {0x209e00, 0x18b},
    {0x1d8800, 0x17c}, {0x1a9000, 0x16e}, {0x17ae00, 0x15b}, {0x14f800, 0x15b},
    {0x124400, 0x143}, {0x0fbe00, 0x143}, {0x0d3800, 0x12d}, {0x0ade00, 0x12d},
    {0x088400, 0x11a}, {0x065000, 0x11a}, {0x041c00, 0x108}, {0x020c00, 0x106},
};

/* cpu.c:1162, verbatim. */
static f64 tls_approx_rsqrt(f64 value) {
    u64 bits = f64_bits(value);
    u64 mantissa = bits & 0x000FFFFFFFFFFFFFull;
    u64 sign = bits & 0x8000000000000000ull;
    s64 exponent = (s64)(bits & 0x7FF0000000000000ull);

    if (mantissa == 0 && exponent == 0)
        return f64_value(sign | 0x7FF0000000000000ull);
    if (exponent == (s64)0x7FF0000000000000ull) {
        if (mantissa == 0)
            return sign ? f64_value(0x7FF8000000000000ull) : 0.0;
        return f64_value(bits | 0x0008000000000000ull);
    }
    if (sign)
        return f64_value(0x7FF8000000000000ull);

    if (exponent == 0) {
        do {
            exponent -= (s64)0x0010000000000000ull;
            mantissa <<= 1;
        } while ((mantissa & 0x0010000000000000ull) == 0);
        mantissa &= 0x000FFFFFFFFFFFFFull;
        exponent += (s64)0x0010000000000000ull;
    }

    {
        u64 exponent_lsb = (u64)exponent & 0x0010000000000000ull;
        u32 i;
        const tls_estimate_entry* entry;
        exponent = ((s64)0x3FF0000000000000ull -
                    (exponent - (s64)0x3FE0000000000000ull) / 2) &
                   (s64)0x7FF0000000000000ull;
        i = (u32)((exponent_lsb | mantissa) >> 37);
        entry = &tls_frsqrte_table[i / 2048u];
        bits = (u64)exponent |
               ((u64)(entry->base + entry->dec * (s32)(i % 2048u)) << 26);
    }
    return f64_value(bits);
}

/* cpu.c:1198, verbatim. */
static f64 tls_approx_reciprocal(f64 value) {
    u64 bits = f64_bits(value);
    u64 mantissa = bits & 0x000FFFFFFFFFFFFFull;
    u64 sign = bits & 0x8000000000000000ull;
    u64 exponent = bits & 0x7FF0000000000000ull;

    if (mantissa == 0 && exponent == 0)
        return f64_value(sign | 0x7FF0000000000000ull);
    if (exponent == 0x7FF0000000000000ull) {
        if (mantissa == 0)
            return f64_value(sign);
        return f64_value(bits | 0x0008000000000000ull);
    }
    if (exponent < (895ull << 52))
        return f64_value(sign | 0x47EFFFFFE0000000ull);
    if (exponent >= (1149ull << 52))
        return f64_value(sign);

    exponent = 0x7FD0000000000000ull - exponent;
    {
        u32 i = (u32)(mantissa >> 37);
        const tls_estimate_entry* entry = &tls_fres_table[i / 1024u];
        /* NOTE the reciprocal's table formula is NOT the rsqrt one: the shift is 29 and the
         * interpolation is `base - (dec*i + 1)/2` (cpu.c:1219). Copying the rsqrt shape here is
         * the mistake the oracle comparison caught, which is why this pair is compared at all. */
        bits = sign | exponent |
               ((u64)(entry->base - (entry->dec * (s32)(i % 1024u) + 1) / 2) << 29);
    }
    return f64_value(bits);
}

/* cpu.c:1326 ppc_frsqrte / :1306 ppc_fres, without the caller's exception-enable early return. */
static f64 fp_estimate(f64 value, int reciprocal) {
    if (value < 0.0) {
        set_fp_exception(0x00000200u);
        tls_platform_set_fpscr(tls_platform_fpscr() & ~0x00006000u);
        if (tls_platform_fpscr() & 0x80u)
            tls_platform_halt("unimplemented instruction: an ENABLED FP invalid-operation exception "
                              "on an estimate (the port has no PPC exception model)");
    } else if (value == 0.0) {
        set_fp_exception(0x04000000u);
        tls_platform_set_fpscr(tls_platform_fpscr() & ~0x00006000u);
        if (tls_platform_fpscr() & 0x10u)
            tls_platform_halt("unimplemented instruction: an ENABLED FP zero-divide exception "
                              "on an estimate (the port has no PPC exception model)");
    } else if (is_snan(value)) {
        set_fp_exception(0x01000000u);
        tls_platform_set_fpscr(tls_platform_fpscr() & ~0x00006000u);
        if (tls_platform_fpscr() & 0x80u)
            tls_platform_halt("unimplemented instruction: an ENABLED FP invalid-operation exception "
                              "on an estimate (the port has no PPC exception model)");
    } else if (isnan(value) || isinf(value)) {
        tls_platform_set_fpscr(tls_platform_fpscr() & ~0x00006000u);
    }

    if (reciprocal) {
        f64 result = tls_approx_reciprocal(value);
        set_fprf(classify_f32((f32)result));
        return result;
    } else {
        f64 result = tls_approx_rsqrt(value);
        set_fprf(classify_f64(result));
        return result;
    }
}

f64 tls_fres(f64 b)     { return fp_estimate(b, 1); }
f64 tls_frsqrte(f64 b)  { return fp_estimate(b, 0); }

/* cpu.c:1547 ppc_fcmp (unordered). Returns the four-bit compare: 1 unordered, 8 less, 4 greater,
 * 2 equal - so `fcmpu; beqlr` is `if (tls_fcmpu(a, b) & 2) return;`. */
int tls_fcmpu(f64 a, f64 b) {
    int compare;
    if (isnan(a) || isnan(b)) {
        compare = 1;
        if (is_snan(a) || is_snan(b)) {
            set_fp_exception(FPSCR_VXSNAN);
            if ((tls_platform_fpscr() & FPSCR_VE) == 0)
                set_fp_exception(0x00080000u);
        }
    } else if (a < b) {
        compare = 8;
    } else if (a > b) {
        compare = 4;
    } else {
        compare = 2;
    }
    {
        u32 fp = tls_platform_fpscr();
        tls_platform_set_fpscr((fp & ~(0xFu << 12)) | ((u32)compare << 12));
    }
    return compare;
}

/* ---- the register representation ------------------------------------------------------------ */
u32 tls_ps_to_bits(f64 half) { return f32_bits((f32)half); }

f64 tls_ps_from_bits(u32 bits) {
    /* cpu.c:810 extend_f32_bits, verbatim: a psq_l does not CONVERT, it extends the pattern. */
    u64 exponent = (bits >> 23) & 0xFFu;
    u64 fraction = bits & 0x007FFFFFu;
    u64 result;

    if (exponent > 0 && exponent < 255) {
        u64 high_exponent = !(exponent >> 7);
        u64 extension = (high_exponent << 61) | (high_exponent << 60) | (high_exponent << 59);
        result = ((u64)(bits & 0xC0000000u) << 32) | extension |
                 ((u64)(bits & 0x3FFFFFFFu) << 29);
    } else if (exponent == 0 && fraction != 0) {
        exponent = 1023 - 126;
        do {
            fraction <<= 1;
            exponent--;
        } while ((fraction & 0x00800000u) == 0);
        result = ((u64)(bits & 0x80000000u) << 32) | (exponent << 52) |
                 ((fraction & 0x007FFFFFu) << 29);
    } else {
        u64 high_exponent = exponent >> 7;
        u64 extension = (high_exponent << 61) | (high_exponent << 60) | (high_exponent << 59);
        result = ((u64)(bits & 0xC0000000u) << 32) | extension |
                 ((u64)(bits & 0x3FFFFFFFu) << 29);
    }
    return f64_value(result);
}

tls_ps tls_ps_make(f32 ps0, f32 ps1) {
    tls_ps r;
    r.ps0 = (f64)ps0;
    r.ps1 = (f64)ps1;
    return r;
}

f32 tls_ps_f32(tls_ps v) { return (f32)v.ps0; }

/* ---- the paired-single arithmetic ----------------------------------------------------------- */
/* cpu.c:1761 write_paired_result: every result half is rounded to SINGLE precision. */
static tls_ps write_paired(f64 ps0, f64 ps1) {
    tls_ps r;
    r.ps0 = (f64)(f32)ps0;
    r.ps1 = (f64)(f32)ps1;
    set_fprf(classify_f32((f32)ps0));
    return r;
}

/* cpu.c:1767 */
static f64 paired_binary_nan(f64 a, f64 b, f64 result) {
    if (isnan(a))
        return quiet_nan(a);
    if (isnan(b))
        return quiet_nan(b);
    if (isnan(result))
        return f64_value(0x7FF8000000000000ull);
    return result;
}

/* cpu.c:1777 */
static f64 paired_fma_nan(f64 a, f64 b, f64 c, f64 result) {
    if (isnan(a))
        return quiet_nan(a);
    if (isnan(b))
        return quiet_nan(b);
    if (isnan(c))
        return quiet_nan(c);
    if (isnan(result))
        return f64_value(0x7FF8000000000000ull);
    return result;
}

tls_ps tls_ps_add(tls_ps a, tls_ps b) {
    return write_paired(paired_binary_nan(a.ps0, b.ps0, a.ps0 + b.ps0),
                        paired_binary_nan(a.ps1, b.ps1, a.ps1 + b.ps1));
}

tls_ps tls_ps_sub(tls_ps a, tls_ps b) {
    return write_paired(paired_binary_nan(a.ps0, b.ps0, a.ps0 - b.ps0),
                        paired_binary_nan(a.ps1, b.ps1, a.ps1 - b.ps1));
}

tls_ps tls_ps_mul(tls_ps a, tls_ps c) {
    f64 c0 = force_25_bit(c.ps0);
    f64 c1 = force_25_bit(c.ps1);
    return write_paired(paired_binary_nan(a.ps0, c.ps0, a.ps0 * c0),
                        paired_binary_nan(a.ps1, c.ps1, a.ps1 * c1));
}

tls_ps tls_ps_div(tls_ps a, tls_ps b) {
    tls_fp_binary r0 = binary_fp(TLS_FP_DIV, a.ps0, b.ps0);
    tls_fp_binary r1 = binary_fp(TLS_FP_DIV, a.ps1, b.ps1);
    if (r0.exception) fp_exception_check(r0.exception);
    if (r1.exception) fp_exception_check(r1.exception);
    return write_paired(r0.value, r1.value);
}

/* cpu.c:1823 */
static tls_ps ps_fma(tls_ps a, tls_ps c, tls_ps b, int subtract, int negative) {
    f64 ps0 = single_fma_value(a.ps0, c.ps0, subtract ? -b.ps0 : b.ps0);
    f64 ps1 = single_fma_value(a.ps1, c.ps1, subtract ? -b.ps1 : b.ps1);
    ps0 = paired_fma_nan(a.ps0, b.ps0, c.ps0, ps0);
    ps1 = paired_fma_nan(a.ps1, b.ps1, c.ps1, ps1);
    if (negative) {
        ps0 = (f64)(f32)ps0;
        ps1 = (f64)(f32)ps1;
        if (!isnan(ps0))
            ps0 = -ps0;
        if (!isnan(ps1))
            ps1 = -ps1;
    }
    return write_paired(ps0, ps1);
}

tls_ps tls_ps_madd(tls_ps a, tls_ps c, tls_ps b)  { return ps_fma(a, c, b, 0, 0); }
tls_ps tls_ps_msub(tls_ps a, tls_ps c, tls_ps b)  { return ps_fma(a, c, b, 1, 0); }
tls_ps tls_ps_nmadd(tls_ps a, tls_ps c, tls_ps b) { return ps_fma(a, c, b, 0, 1); }
tls_ps tls_ps_nmsub(tls_ps a, tls_ps c, tls_ps b) { return ps_fma(a, c, b, 1, 1); }

/* cpu.c:1844 */
tls_ps tls_ps_madds0(tls_ps a, tls_ps c, tls_ps b) {
    f64 ps0 = single_fma_value(a.ps0, c.ps0, b.ps0);
    f64 ps1 = single_fma_value(a.ps1, c.ps0, b.ps1);
    return write_paired(paired_fma_nan(a.ps0, b.ps0, c.ps0, ps0),
                        paired_fma_nan(a.ps1, b.ps1, c.ps0, ps1));
}

tls_ps tls_ps_madds1(tls_ps a, tls_ps c, tls_ps b) {
    f64 ps0 = single_fma_value(a.ps0, c.ps1, b.ps0);
    f64 ps1 = single_fma_value(a.ps1, c.ps1, b.ps1);
    return write_paired(paired_fma_nan(a.ps0, b.ps0, c.ps1, ps0),
                        paired_fma_nan(a.ps1, b.ps1, c.ps1, ps1));
}

/* cpu.c:1860 */
tls_ps tls_ps_sum0(tls_ps a, tls_ps c, tls_ps b) {
    return write_paired(paired_binary_nan(a.ps0, b.ps1, a.ps0 + b.ps1), c.ps1);
}

tls_ps tls_ps_sum1(tls_ps a, tls_ps c, tls_ps b) {
    return write_paired(c.ps0, paired_binary_nan(a.ps0, b.ps1, a.ps0 + b.ps1));
}

tls_ps tls_ps_muls0(tls_ps a, tls_ps c) {
    f64 scalar = force_25_bit(c.ps0);
    return write_paired(paired_binary_nan(a.ps0, c.ps0, a.ps0 * scalar),
                        paired_binary_nan(a.ps1, c.ps0, a.ps1 * scalar));
}

tls_ps tls_ps_muls1(tls_ps a, tls_ps c) {
    f64 scalar = force_25_bit(c.ps1);
    return write_paired(paired_binary_nan(a.ps0, c.ps1, a.ps0 * scalar),
                        paired_binary_nan(a.ps1, c.ps1, a.ps1 * scalar));
}

tls_ps tls_ps_merge00(tls_ps a, tls_ps b) { tls_ps r; r.ps0 = a.ps0; r.ps1 = b.ps0; return r; }
tls_ps tls_ps_merge01(tls_ps a, tls_ps b) { tls_ps r; r.ps0 = a.ps0; r.ps1 = b.ps1; return r; }
tls_ps tls_ps_merge10(tls_ps a, tls_ps b) { tls_ps r; r.ps0 = a.ps1; r.ps1 = b.ps0; return r; }
tls_ps tls_ps_merge11(tls_ps a, tls_ps b) { tls_ps r; r.ps0 = a.ps1; r.ps1 = b.ps1; return r; }

tls_ps tls_ps_mr(tls_ps a) { return a; }

/* The sign forms are BIT operations on both halves (the chunk's `ps_to_bits ... ^ 0x80000000`),
 * not arithmetic: `ps_neg` of a NaN keeps its payload. */
tls_ps tls_ps_neg(tls_ps a) {
    tls_ps r;
    r.ps0 = tls_ps_from_bits(tls_ps_to_bits(a.ps0) ^ 0x80000000u);
    r.ps1 = tls_ps_from_bits(tls_ps_to_bits(a.ps1) ^ 0x80000000u);
    return r;
}

tls_ps tls_ps_abs(tls_ps a) {
    tls_ps r;
    r.ps0 = tls_ps_from_bits(tls_ps_to_bits(a.ps0) & 0x7FFFFFFFu);
    r.ps1 = tls_ps_from_bits(tls_ps_to_bits(a.ps1) & 0x7FFFFFFFu);
    return r;
}

tls_ps tls_ps_nabs(tls_ps a) {
    tls_ps r;
    r.ps0 = tls_ps_from_bits(tls_ps_to_bits(a.ps0) | 0x80000000u);
    r.ps1 = tls_ps_from_bits(tls_ps_to_bits(a.ps1) | 0x80000000u);
    return r;
}

/* cpu.c:1365 ppc_ps_rsqrte / :1351 ppc_ps_res: per-lane, with the same edge-case stickies. */
static tls_ps ps_estimate(tls_ps b, int reciprocal) {
    tls_ps r;
    if (b.ps0 < 0.0 || b.ps1 < 0.0) {
        set_fp_exception(0x00000200u);
        tls_platform_set_fpscr(tls_platform_fpscr() & ~0x00006000u);
    }
    if (is_snan(b.ps0) || is_snan(b.ps1))
        set_fp_exception(0x01000000u);
    if (isnan(b.ps0) || isinf(b.ps0) || isnan(b.ps1) || isinf(b.ps1))
        tls_platform_set_fpscr(tls_platform_fpscr() & ~0x00006000u);
    if (reciprocal) {
        /* cpu.c:1360 stores the estimator's f64 RESULT unchanged: an estimate is not a
         * single-precision result, and rounding it here would change every refinement after it. */
        r.ps0 = tls_approx_reciprocal(b.ps0);
        r.ps1 = tls_approx_reciprocal(b.ps1);
    } else {
        r.ps0 = tls_approx_rsqrt(b.ps0);
        r.ps1 = tls_approx_rsqrt(b.ps1);
    }
    set_fprf(classify_f32((f32)r.ps0));
    return r;
}

tls_ps tls_ps_res(tls_ps b)    { return ps_estimate(b, 1); }
tls_ps tls_ps_rsqrte(tls_ps b) { return ps_estimate(b, 0); }

/* ---- the GQR file --------------------------------------------------------------------------- */
static u32 s_gqr[8];    /* zero = float type, scale 0: the guest's own reset state */

u32 tls_gqr_get(unsigned index) { return s_gqr[index & 7u]; }
void tls_gqr_set(unsigned index, u32 value) { s_gqr[index & 7u] = value; }
/* The boot harness and the smoke test need this to be reachable without a guest `mtspr`. */
void tls_gqr_reset(void) { unsigned i; for (i = 0; i < 8u; ++i) s_gqr[i] = 0u; }

/* ---- paired-single loads and stores (cpu.c:882/913/943/976) --------------------------------- */
static s32 gqr_scale(u32 value) { return (s32)(value & 0x3Fu) << 26 >> 26; }

static u32 psq_type_size(u8 type) {
    switch (type) {
    case 0: return 4;
    case 4:
    case 6: return 1;
    case 5:
    case 7: return 2;
    default: return 0;
    }
}

static int f32_is_denormal(f32 value) {
    u32 bits = f32_bits(value);
    return (bits & 0x7F800000u) == 0 && (bits & 0x007FFFFFu) != 0;
}

static f64 psq_load_value(const u8* p, u8 type, s32 scale) {
    switch (type) {
    case 0:  return tls_ps_from_bits(tls_be32_ld(p));
    case 4:  return (f64)(f32)ldexp((f64)p[0], -scale);
    case 5:  return (f64)(f32)ldexp((f64)tls_be16_ld(p), -scale);
    case 6:  return (f64)(f32)ldexp((f64)(s8)p[0], -scale);
    case 7:  return (f64)(f32)ldexp((f64)(s16)tls_be16_ld(p), -scale);
    default: return 0.0;
    }
}

static s64 psq_quantize_int(f64 value, s64 min_value, s64 max_value, s32 scale) {
    f64 scaled;
    if (isnan(value))
        return max_value;
    if (isinf(value))
        return value < 0.0 ? min_value : max_value;

    scaled = trunc(ldexp(value, scale));
    if (scaled <= (f64)min_value)
        return min_value;
    if (scaled >= (f64)max_value)
        return max_value;
    return (s64)scaled;
}

static void psq_store_value(u8* p, u8 type, s32 scale, f64 value) {
    switch (type) {
    case 0: {
        f32 single = (f32)value;
        tls_be32_st(p, f32_is_denormal(single) ? 0u : f32_bits(single));
        break;
    }
    case 4:
        p[0] = (u8)psq_quantize_int(value, 0, 255, scale);
        break;
    case 5:
        tls_be16_st(p, (u16)psq_quantize_int(value, 0, 65535, scale));
        break;
    case 6:
        p[0] = (u8)(s8)psq_quantize_int(value, -128, 127, scale);
        break;
    case 7:
        tls_be16_st(p, (u16)(s16)psq_quantize_int(value, -32768, 32767, scale));
        break;
    }
}

tls_ps tls_psq_load(const void* ea, int w, unsigned gqr_index) {
    u32 gqr = tls_gqr_get(gqr_index);
    s32 scale = gqr_scale(gqr >> 24);
    u8 type = (u8)((gqr >> 16) & 7u);
    u32 size = psq_type_size(type);
    const u8* p = (const u8*)ea;
    tls_ps r;

    if (size == 0u)
        tls_platform_halt("psq_l: the GQR names an undefined load type (the guest would take an "
                          "illegal-instruction trap; the port has no exception model)");
    r.ps0 = psq_load_value(p, type, scale);
    r.ps1 = w ? 1.0 : psq_load_value(p + size, type, scale);
    return r;
}

void tls_psq_store(void* ea, tls_ps value, int w, unsigned gqr_index) {
    u32 gqr = tls_gqr_get(gqr_index);
    s32 scale = gqr_scale(gqr >> 8);
    u8 type = (u8)(gqr & 7u);
    u32 size = psq_type_size(type);
    u8* p = (u8*)ea;

    if (size == 0u)
        tls_platform_halt("psq_st: the GQR names an undefined store type (the guest would take an "
                          "illegal-instruction trap; the port has no exception model)");
    psq_store_value(p, type, scale, value.ps0);
    if (!w)
        psq_store_value(p + size, type, scale, value.ps1);
}
