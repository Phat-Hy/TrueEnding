/* Port of fn_80099F74 (0x80099F74, 164 B, game_focus.c) - the blended vertex-transform loop: for a
 * list of N 20-byte records, read two 4x3 f32 matrices from a stride table, lerp them with the
 * record's two scalars, and write the 48-byte result. Paired-single arithmetic, so the whole point
 * of this port is reproducing the runner's PSQ semantics, not just the arithmetic.
 *
 * WHAT IT DOES, read off the assembly (src/game_focus.c:1003):
 *
 *   ctr = N; p = dst - 8
 *   do {                                        <- bdnz, so the body runs at least once (N == 0
 *       ia = *(u32*)(rec+4);  ib = *(u32*)(rec+0xC)      i.e. 2^32 times, as on hardware)
 *       f0 = *(f32*)(rec+8);  f1 = *(f32*)(rec+0x10)
 *       A  = (f32*)(base + ia*0x30)             psq_lux/psq_lu x6 = 12 f32, loads first
 *       B  = (f32*)(base + ib*0x30)             psq_lux/psq_lu x6 = 12 f32
 *       for each lane: t  = (f32)(A * f0)       ps_muls0 f2..f7, f2..f7, f0
 *                      r  = (f32)fma(B, f1, t)  ps_madds0 f2..f7, f8..f13, f1, f2..f7
 *       *(48 B at p += 8 x6) = r                psq_stu x6, p advances 48 per record
 *       rec += 0x14;                            addi r3, r3, 0x14
 *   } while (--ctr);
 *
 * ALL 24 WORDS ARE LOADED BEFORE ANY STORE, so an overlapping dst/base stays a snapshot - the
 * native body keeps that order.
 *
 * THE PSQ MODEL (this is what makes it more than a memcpy with maths). Read off cpu.c:
 *   * psq_l type float = extend_f32_bits(): the f32 becomes a DOUBLE exactly, denormals included.
 *     Every value here is a plain f32, so the C `(f64)` conversion is the same thing.
 *   * ps_muls0: scalar = force_25_bit(fpr[c]) - an exact no-op for an lfs-loaded f32 (23 fraction
 *     bits) - product in double, then write_paired_result rounds it to f32. Hence `(f32)(A * f0)`.
 *   * ps_madds0: single_fma_value() = fma(a, force_25_bit(c), addend) plus, in round-to-nearest
 *     mode, correct_single_fma_tie() - a one-ULP fix-up for the double-rounding case. Reproduced
 *     below verbatim, including the fpscr rounding-mode test (cpu->fpscr, guest state).
 *   * psq_st type float: (f32) then A DENORMAL RESULT IS WRITTEN AS +0 (cpu.c: psq_store_value),
 *     which is the bit test in tls_psq_st_word.
 *
 * NOT MODELLED, deliberately: a NaN input's payload/sign. cpu.c canonicalises those
 * (paired_binary_nan / paired_fma_nan); C's own NaN propagation keeps the hardware's sign and
 * payload instead. Vertex data reaching this loop is finite - if a NaN ever did, the store
 * comparison would report the differing bytes rather than accept silently.
 *
 * ALSO NOT MODELLED: psq_l's 4-byte alignment trap (psq_access_is_valid). A misaligned base raises
 * an alignment exception in the original and is simply read here; the oracle aborts rather than
 * compares if that ever happens.
 *
 * ARGS: r3 record cursor, r4 matrix base, r5 destination, r6 count - all read before written.
 * RET: void - r3 is only advanced (`addi r3, r3, 0x14`), never a result.
 */
// PORT-ROW: 0x80099F74  tls_native_fn_80099F74  void  u32,u32,u32,u32
#include "cpu/cpu.h"
#include <math.h>
#include <string.h>

/* Host-side float bit traffic only - never guest memory. */
static f32 tls_f32_of(u32 bits) { f32 v; memcpy(&v, &bits, sizeof(v)); return v; }
static u32 tls_bits_of_f32(f32 v) { u32 b; memcpy(&b, &v, sizeof(b)); return b; }
static f64 tls_f64_of(u64 bits) { f64 v; memcpy(&v, &bits, sizeof(v)); return v; }
static u64 tls_bits_of_f64(f64 v) { u64 b; memcpy(&b, &v, sizeof(b)); return b; }

/* cpu.c: correct_single_fma_tie - only when the double result sits exactly on the f32 rounding
 * boundary, which is where a double-rounding of the FMA can differ from a true single FMA. */
static f64 tls_single_fma(CPUState* cpu, f64 a, f64 c, f64 addend) {
    f64 result = fma(a, c, addend);
    if ((cpu->fpscr & 3u) != 0u) /* not round-to-nearest: cpu.c skips the fix-up */
        return result;
    const u64 bits = tls_bits_of_f64(result);
    if ((bits & 0x1FFFFFFFull) != 0x10000000ull)
        return result;
    {
        const f64 a_prime = addend - result;
        const f64 b_prime = result + a_prime;
        const f64 error = fma(a, c, a_prime) + (addend - b_prime);
        if (error == 0.0)
            return result;
        return tls_f64_of((error > 0.0) == (result > 0.0) ? bits + 1ull : bits - 1ull);
    }
}

/* cpu.c: psq_store_value, type float - a denormal result is written as +0. Bit-level. */
static u32 tls_psq_st_word(f32 value) {
    const u32 bits = tls_bits_of_f32(value);
    if ((bits & 0x7F800000u) == 0u && (bits & 0x007FFFFFu) != 0u)
        return 0u;
    return bits;
}

void tls_native_fn_80099F74(CPUState* cpu, u32 rec, u32 base, u32 dst, u32 count) {
    u32 out = dst;      /* subi r5, r5, 0x8, then the first psq_stu lands on dst */
    u32 n = count;      /* mtctr r6 - and bdnz is tested at the bottom, so N == 0 runs 2^32 times */

    do {
        const u32 ia = mem_read32(cpu, rec + 0x4u);
        const u32 ib = mem_read32(cpu, rec + 0xCu);
    ppc_fp_available_inline(cpu, 0x80099F84);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        const f64 f0 = (f64)tls_f32_of(mem_read32(cpu, rec + 0x8u));   /* lfs f0 */
    ppc_fp_available_inline(cpu, 0x80099F88);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        const f64 f1 = (f64)tls_f32_of(mem_read32(cpu, rec + 0x10u));  /* lfs f1 */
        const u32 a_ea = base + ia * 0x30u;   /* mulli r7, r7, 0x30 ; psq_lux r7, r4 */
        const u32 b_ea = base + ib * 0x30u;   /* mulli r8, r8, 0x30 ; psq_lux r8, r4 */

        u32 aw[12], bw[12];
        f64 prod[12];
        u32 store[12];

        /* All six psq_l of A, then all six of B - loads before any store. */
    ppc_fp_available_inline(cpu, 0x80099F94);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        for (u32 k = 0; k < 12u; k++)
            aw[k] = mem_read32(cpu, a_ea + k * 4u);
    ppc_fp_available_inline(cpu, 0x80099FAC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        for (u32 k = 0; k < 12u; k++)
            bw[k] = mem_read32(cpu, b_ea + k * 4u);

        /* ps_muls0: double product of the exact f32 values, then the pair is rounded to f32. */
    ppc_fp_available_inline(cpu, 0x80099FC4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        for (u32 k = 0; k < 12u; k++)
            prod[k] = (f64)(f32)((f64)tls_f32_of(aw[k]) * f0);

        /* ps_madds0: single-precision-semantics FMA (cpu.c single_fma_value), rounded to f32. */
    ppc_fp_available_inline(cpu, 0x80099FDC);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        for (u32 k = 0; k < 12u; k++)
            store[k] = tls_psq_st_word((f32)tls_single_fma(cpu, (f64)tls_f32_of(bw[k]), f1, prod[k]));

        /* psq_stu x6: 48 bytes, ascending. */
    ppc_fp_available_inline(cpu, 0x80099FF4);   /* the chunk's FP guard: in this core it SETS MSR[FP] and never fails */
        for (u32 k = 0; k < 12u; k++)
            mem_write32(cpu, out + k * 4u, store[k]);

        out += 0x30u;   /* six psq_stu of 8 bytes */
        rec += 0x14u;   /* addi r3, r3, 0x14 */
    } while (--n != 0u);
}
