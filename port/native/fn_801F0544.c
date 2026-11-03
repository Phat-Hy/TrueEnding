/* Port of math_evaluateCurve1D (0x801F0544, 300 B, game_net_match.c) - piecewise-linear evaluation of
 * a keyframe curve at a time value: the "value at time t" query, with the two ends clamped.
 *   ASM: src/game_net_match.c:1385
 *
 * WHAT IT DOES, read off the assembly. Layouts (r3 is the curve, r4 the queried time):
 *
 *     struct Curve { Key* keys;  s32 count; };   lwz r5, 0x4(r3)  /  lwz r6, 0x0(r3)
 *     struct Key   { s32 time;  f32 value; };    keys[i] is 8 bytes
 *
 *     count = curve->count;
 *     if (count == 0)  return *(f32*)0x80882C28;              // .sdata2: the "no curve" value
 *     if (count <= 1 || t <= keys[0].time) return keys[0].value;   // clamped to the first key
 *     scan i = 0..count-1 for the first i with t <= keys[i].time;  // mtctr count / bdnz
 *     if no such i: return keys[count-1].value;                // clamped to the last key
 *     prev = keys[i-1]; cur = keys[i];                        // (at i == 0 prev == cur == keys[0],
 *                                                             //  but that case already ended above)
 *     if (prev && !cur) return prev->value;                   // defensive null paths,
 *     if (!prev && cur) return cur->value;                    // mirroring the four cmpwi r7/r8 tests
 *     if (!prev || !cur) return *(f32*)0x80882C28;
 *     d0 = t - prev->time;  d1 = cur->time - prev->time;      // subf, s32 wraparound
 *     return (f32)d0 / (f32)d1 * (cur->value - prev->value) + prev->value;
 *
 * The assembly converts d0 and d1 with the CodeWarrior integer-to-double idiom: store 0x43300000 as the
 * high word, `xoris` the value into the low word, `lfd`, then subtract the 2^52-bias double at
 * 0x8073CDC8 (.rodata) with `fsubs`. `fsubs` rounds the exact double to SINGLE, so the net effect is
 * exactly `(f32)(s32)x` - double is exact for every 32-bit integer - and that is how it is written here.
 * The two time differences wrap as signed 32-bit values (`subf`), and the final step is `fmadds`, i.e.
 * ONE rounded fused single multiply-add. The body does NOT use fmaf() for it: the oracle's `fmadds` is
 * ppc_fma(single) -> cpu.c's single_fma_value, which pushes the multiplier through force_25_bit, uses
 * the host fma() in DOUBLE and then applies correct_single_fma_tie (the double-rounding fix for a
 * result that lands exactly on a single-precision midpoint). Those helpers are copied below verbatim,
 * so the last bit is the oracle's by construction rather than by a second implementation of IEEE
 * fused rounding that could round differently on a midpoint. `fdivs`/`fsubs` are plain f32
 * expressions, which round once each exactly like the instructions they replace.
 *
 * The two constants are read from guest RAM (.sdata2 0x80882C28 and .rodata 0x8073CDC8 are both
 * initialised image data, not MMIO), and 0x80882C28 is read rather than baked in.
 *
 * No calls, no stack use of the guest's (the original's 0x20-byte frame only holds the conversion
 * scratch), and both arguments are integer registers, so this is the plain expressible class.
 */
// PORT-ROW: 0x801F0544  tls_native_fn_801F0544  f32  u32,u32
#include "cpu/cpu.h"
#include <math.h>
#include <string.h>

/* ---- the runner's single-precision FMA, copied from tools/DolRecomp/src/cpu/cpu.c ------------- */
static f64 tls_f64_u64(u64 b) { f64 v; memcpy(&v, &b, 8); return v; }
static u64 tls_u64_f64(f64 v) { u64 b; memcpy(&b, &v, 8); return b; }

static u32 tls_lz_u64(u64 value) {
    u32 count = 0;
    if (value == 0u) return 64u;
    while ((value & 0x8000000000000000ull) == 0) { value <<= 1; count++; }
    return count;
}

/* cpu.c: force_25_bit - the Gekko multiplier keeps 25 fraction bits. */
static f64 tls_force25(f64 value) {
    u64 bits = tls_u64_f64(value);
    u64 fraction = bits & 0x000FFFFFFFFFFFFFull;
    u64 keep_mask = 0xFFFFFFFFF8000000ull;
    u64 round = 0x0000000008000000ull;

    if ((bits & 0x7FF0000000000000ull) == 0 && fraction != 0) {
        unsigned shift = tls_lz_u64(fraction) - 11u;
        if (shift < 28u) {
            keep_mask = ~((1ull << (27u - shift)) - 1ull);
            round >>= shift;
        } else {
            keep_mask = ~0ull;
            round = 0ull;
        }
    }
    bits = (bits & keep_mask) + (bits & round);
    return tls_f64_u64(bits);
}

/* cpu.c: correct_single_fma_tie - fixes the one case where the double-rounded fma() lands exactly on
 * a single-precision midpoint and rounding to f32 again would round the wrong way. */
static f64 tls_fma_tie(f64 a, f64 c, f64 addend, f64 result) {
    u64 bits = tls_u64_f64(result);
    if ((bits & 0x000000001FFFFFFFull) != 0x0000000010000000ull)
        return result;
    {
        f64 a_prime = addend - result;
        f64 b_prime = result + a_prime;
        f64 error = fma(a, c, a_prime) + (addend - b_prime);
        if (error == 0.0) return result;
        return tls_f64_u64((error > 0.0) == (result > 0.0) ? bits + 1ull : bits - 1ull);
    }
}

/* cpu.c: single_fma_value */
static f64 tls_single_fma(u32 fpscr, f64 a, f64 c, f64 addend) {
    f64 rounded_c = tls_force25(c);
    f64 result = fma(a, rounded_c, addend);
    if ((fpscr & 3u) == 0u)
        result = tls_fma_tie(a, rounded_c, addend, result);
    return result;
}

/* f32 view of a big-endian guest word without a pointer cast. */
static f32 tls_f32_from_bits(u32 word) {
    union { u32 u; f32 f; } c;
    c.u = word;
    return c.f;
}

static f32 tls_ld_f32(CPUState* cpu, u32 addr) {
    return tls_f32_from_bits(mem_read32(cpu, addr));
}

f32 tls_native_fn_801F0544(CPUState* cpu, u32 curve, u32 key) {
    const s32 t     = (s32)key;                     /* r4, the queried time             */
    const u32 count = mem_read32(cpu, curve + 4u);  /* lwz r5, 0x4(r3)                  */

    if (count == 0u)                                /* cmpwi cr1, r5, 0                 */
        return tls_ld_f32(cpu, 0x80882C28u);        /* lfs f1, lbl_80882C28             */

    if (count > 1u) {                               /* cmpwi r5, 1; ble -> first key    */
        const u32 head = mem_read32(cpu, curve);    /* lwz r6, 0x0(r3)                  */
        if (t <= (s32)mem_read32(cpu, head))        /* lwz r0, 0x0(r6); cmpw r4, r0; bgt */
            return tls_ld_f32(cpu, head + 4u);      /* lfs f1, 0x4(r3)                  */
    } else {
        const u32 head = mem_read32(cpu, curve);
        return tls_ld_f32(cpu, head + 4u);          /* keys[0].value                    */
    }

    /* The scan: first key whose time is >= t. prev trails cur by one element. */
    const u32 keys = mem_read32(cpu, curve);        /* r6                               */
    u32 prev  = keys;                               /* r7 (starts as r8 == keys)        */
    u32 cur   = keys;                               /* r8                               */
    u32 found = 0u;                                 /* r9                               */

    for (u32 i = 0u; i < count; i++) {              /* mtctr r5; bdnz                   */
        const u32 off = i * 8u;                     /* r3 += 8 each pass                */
        const s32 kt  = (s32)mem_read32(cpu, keys + off);  /* lwzx r0, r6, r3          */
        prev = cur;                                 /* mr r7, r8                        */
        cur  = keys + off;                          /* add r8, r6, r3                   */
        if (t <= kt) {                              /* cmpw r4, r0; bgt -> continue     */
            found = 1u;
            break;
        }
    }

    if (found == 0u)                                /* cmpwi r9, 0; bne                 */
        return tls_ld_f32(cpu, cur + 4u);           /* lfs f1, 0x4(r8)                  */

    if (prev != 0u && cur == 0u)                    /* cmpwi r7/r8 pair at 0x1260       */
        return tls_ld_f32(cpu, prev + 4u);
    if (prev == 0u && cur != 0u)                    /* pair at 0x127C                   */
        return tls_ld_f32(cpu, cur + 4u);
    if (prev == 0u || cur == 0u)                    /* 0x1294: f1 still holds the const */
        return tls_ld_f32(cpu, 0x80882C28u);

    /* Interpolate between prev and cur, all in single precision. */
    const s32 t0 = (s32)mem_read32(cpu, prev);      /* lwz r6, 0x0(r7)                  */
    const s32 t1 = (s32)mem_read32(cpu, cur);       /* lwz r0, 0x0(r8)                  */
    const s32 d0 = t - t0;                          /* subf r4, r6, r4                  */
    const s32 d1 = t1 - t0;                         /* subf r0, r6, r0                  */
    const f32 v1 = tls_ld_f32(cpu, cur + 4u);       /* lfs f0, 0x4(r8)                  */
    const f32 v0 = tls_ld_f32(cpu, prev + 4u);      /* lfs f1, 0x4(r7)                  */
    const f32 u  = (f32)d0 / (f32)d1;               /* fsubs/fsubs/fdivs: one rounding each */
    const f32 dv = v1 - v0;                         /* fsubs f0, f0, f1                 */
    /* fmadds f1, f2, f0, f1 - the oracle's own fused path, not fmaf() */
    return (f32)tls_single_fma(cpu->fpscr, (f64)u, (f64)dv, (f64)v0);
}
