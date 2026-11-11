/* 5c.46 AP-FA: the shared, MODEL-FREE case generator for the code layer's numeric proof.
 *
 * Included by BOTH sides of the comparison `tools/port_code_check.py` runs:
 *   - `port/code/oracle_ref.c`  - the five functions written against cpu.c's own instruction
 *                                 models (the reference the runner's timeline was accepted on);
 *   - `port/code/code_probe.c`  - the same five cases through the PORT's transliterations.
 * Because the generator is shared, the only difference between the two programs is the model, so a
 * differing output line is a model difference and nothing else.
 *
 * The store/read accessors are callbacks: the oracle passes `mem_write32`/`mem_read32` (the
 * runner's byte-swapping guest memory), the probe passes `tls_be32_st`/`tls_be32_ld`. Both write
 * BIG-ENDIAN guest words, so the memory the two programs build is byte-identical.
 */
#ifndef TLS_CODE_CASES_H
#define TLS_CODE_CASES_H

#define TLS_CASE_WORDS 16
#define TLS_CASE_SCRATCH 0x81700000u   /* inside MEM1, past the image, unused by the game */

/* operand addresses inside the scratch block */
#define TLS_CASE_A     (TLS_CASE_SCRATCH + 0x000u)   /* vec a / v        */
#define TLS_CASE_B     (TLS_CASE_SCRATCH + 0x040u)   /* vec b            */
#define TLS_CASE_M     (TLS_CASE_SCRATCH + 0x100u)   /* Mtx  (12 words)  */
#define TLS_CASE_SRC   (TLS_CASE_SCRATCH + 0x200u)   /* src (3 words)    */
#define TLS_CASE_DST   (TLS_CASE_SCRATCH + 0x240u)   /* dst (3 words)    */
#define TLS_CASE_Q     (TLS_CASE_SCRATCH + 0x300u)   /* quaternion       */
#define TLS_CASE_MTX   (TLS_CASE_SCRATCH + 0x340u)   /* Mtx out (12)     */

enum tls_case_fn {
    TLS_CASE_DOT = 0,
    TLS_CASE_SQUAREMAG = 1,
    TLS_CASE_MAG = 2,
    TLS_CASE_MTXMULTVEC = 3,
    TLS_CASE_MTXQUAT = 4
};

static unsigned int tls_case_lcg(unsigned int* s) {
    *s = *s * 1664525u + 1013904223u;
    return *s;
}

static float tls_case_f32(unsigned int bits) {
    float v;
    __builtin_memcpy(&v, &bits, 4);
    return v;
}

/* Values whose last bits, edge behaviour (zero, NaN, denormal, infinity) and magnitude all matter. */
static const unsigned int tls_case_specials[16] = {
    0x00000000u, 0x80000000u, 0x3F800000u, 0xBF800000u,
    0x00000001u, 0x007FFFFFu, 0x7F800000u, 0xFF800000u,
    0x7FC00000u, 0x7F800001u, 0x0C000000u, 0x4C000000u,
    0x40400000u, 0x40800000u, 0x3F000000u, 0x437F0000u,
};

/* The 16 input words of a case. Deterministic in `index`; every 8th case is drawn from the special
 * table so the edge behaviour is covered, and the rest are ordinary values in [-100, 100]. */
static void tls_case_words(unsigned int index, unsigned int w[TLS_CASE_WORDS]) {
    unsigned int s = 0x9E3779B9u ^ (index * 2654435761u);
    int i;
    for (i = 0; i < TLS_CASE_WORDS; ++i) {
        unsigned int r = tls_case_lcg(&s);
        if ((index & 7u) == 0u) {
            w[i] = tls_case_specials[(index / 8u + (unsigned int)i) & 15u];
        } else if ((index & 15u) == 3u) {
            w[i] = 0x41200000u + (r & 0x00FFFFFFu);         /* ~10.0 + a positive fraction */
        } else {
            /* a value in [-100, 100]: mantissa from the LCG, exponent in [0x4000..0x42C0] */
            w[i] = 0x40000000u + (r & 0x000FFFFFu);
            w[i] |= 0x02000000u & (r << 8);
            if (r & 0x80000000u)
                w[i] |= 0x80000000u;
        }
    }
}

static int tls_case_function(unsigned int index) { return (int)(index % 5u); }

/* Write the operands of case `index` into guest memory through `store`. */
static void tls_case_write(unsigned int index, void (*store)(unsigned int addr, unsigned int bits)) {
    unsigned int w[TLS_CASE_WORDS];
    int fn = tls_case_function(index);
    int i;
    tls_case_words(index, w);
    if (fn == TLS_CASE_MTXMULTVEC) {
        for (i = 0; i < 12; ++i) store(TLS_CASE_M + 4u * (unsigned int)i, w[i]);
        for (i = 0; i < 3; ++i) store(TLS_CASE_SRC + 4u * (unsigned int)i, w[12 + i]);
    } else if (fn == TLS_CASE_MTXQUAT) {
        for (i = 0; i < 4; ++i) store(TLS_CASE_Q + 4u * (unsigned int)i, w[i]);
    } else {
        for (i = 0; i < 3; ++i) store(TLS_CASE_A + 4u * (unsigned int)i, w[i]);
        for (i = 0; i < 3; ++i) store(TLS_CASE_B + 4u * (unsigned int)i, w[3 + i]);
    }
}

/* Print one case's output. `read` reads a guest word, `bits_of_f32` turns a returned float into its
 * bit pattern. The format is the comparison key, so it must be identical on both sides. */
static void tls_case_report(unsigned int index, unsigned int (*read)(unsigned int addr),
                            unsigned int (*bits_of_f32)(float v), float result) {
    char line[256];
    int fn = tls_case_function(index);
    int n = 0, i;
    n += __builtin_sprintf(line + n, "%04u %d", index, fn);
    if (fn == TLS_CASE_MTXMULTVEC) {
        for (i = 0; i < 3; ++i)
            n += __builtin_sprintf(line + n, " %08X", read(TLS_CASE_DST + 4u * (unsigned int)i));
    } else if (fn == TLS_CASE_MTXQUAT) {
        for (i = 0; i < 12; ++i)
            n += __builtin_sprintf(line + n, " %08X", read(TLS_CASE_MTX + 4u * (unsigned int)i));
    } else {
        n += __builtin_sprintf(line + n, " %08X", bits_of_f32(result));
    }
    __builtin_printf("%s\n", line);
}

#endif /* TLS_CODE_CASES_H */
