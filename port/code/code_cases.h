/* 5c.46 AP-FA / AP-FB: the shared, MODEL-FREE case generator for the code layer's numeric proof.
 *
 * Included by BOTH sides of the comparison `tools/port_code_check.py` runs:
 *   - `port/code/oracle_ref.c`  - the functions written against cpu.c's own instruction models
 *                                 (the reference the runner's timeline was accepted on);
 *   - `port/code/code_probe.c`  - the same cases through the PORT's transliterations.
 * Because the generator is shared, the only difference between the two programs is the model, so a
 * differing output line is a model difference and nothing else.
 *
 * The store/read accessors are callbacks: the oracle passes `mem_write32`/`mem_read32` (the
 * runner's byte-swapping guest memory), the probe passes `tls_be32_st`/`tls_be32_ld`. Both write
 * BIG-ENDIAN guest words, so the memory the two programs build is byte-identical.
 *
 * AP-FB (BATCH 1) added the INTEGER / POINTER class: seven leaves that touch a GLOBAL at an
 * absolute address (the decomp's `lbl_<ADDR>` names), test a word and return or store one. Their
 * cases seed the globals they read and POISON the memory they write, so a missing store shows up
 * as a differing word rather than as a pass. Two of them read a case-supplied f32 word, so the
 * special patterns (qNaN, sNaN, denormal, +-inf, -0) reach the `lfs` path too.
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
#define TLS_CASE_OBJ   (TLS_CASE_SCRATCH + 0x400u)   /* AP-FB: an object (12 words)      */
#define TLS_CASE_OBJ2  (TLS_CASE_SCRATCH + 0x500u)   /* AP-FB: the LoadHandle payload    */

/* the guest GLOBALS the integer class touches - the decomp's own lbl_<ADDR> names, so these are
 * the same addresses `tools/port_defsym.py` places and the port takes by symbol. */
#define TLS_G_LBL_807CA2D8 0x807CA2D8u   /* the GX vertex-cache hook          */
#define TLS_G_LBL_807C9AA0 0x807C9AA0u   /* the audio-mix state block         */
#define TLS_G_LBL_807C2710 0x807C2710u   /* the net-SDK 025 block             */

enum tls_case_fn {
    /* AP-FA: the five GEKKO paired-single bodies */
    TLS_CASE_DOT = 0,
    TLS_CASE_SQUAREMAG = 1,
    TLS_CASE_MAG = 2,
    TLS_CASE_MTXMULTVEC = 3,
    TLS_CASE_MTXQUAT = 4,
    /* AP-FB: the seven integer / pointer leaves */
    TLS_CASE_GAUGE_INIT = 5,     /* fn_800A08E0                    (game_gauge.c)          */
    TLS_CASE_VTXHOOK = 6,        /* fn_805E09A0                    (game_drv_gx_vertex...) */
    TLS_CASE_NETSDK = 7,         /* fn_806D4030                    (game_net_sdk_025.c)    */
    TLS_CASE_AUDIO_F = 8,        /* fn_805B6934                    (game_drv_audio_mix.c)  */
    TLS_CASE_AUDIO_U = 9,        /* fn_805B6958                    (game_drv_audio_mix.c)  */
    TLS_CASE_LH_CTOR = 10,       /* atn_LoadHandle_constructor     (cocoon_shockwave)      */
    TLS_CASE_LH_GETDATA = 11,    /* atn_LoadHandle_getData         (cocoon_shockwave)      */
    TLS_CASE_KINDS = 12
};

static unsigned int tls_case_lcg(unsigned int* s) {
    *s = *s * 1664525u + 1013904223u;
    return *s;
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

static int tls_case_function(unsigned int index) { return (int)(index % (unsigned int)TLS_CASE_KINDS); }

/* The argument `fn_805E09A0` publishes. Shared so the two sides call it with the SAME value; it is
 * deliberately not a small constant, so a store the port loses is a differing WORD and not a pass. */
static unsigned int tls_case_vtxhook_value(unsigned int index) {
    return 0x5EED0000u ^ (index * 2654435761u);
}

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
    } else if (fn == TLS_CASE_GAUGE_INIT) {
        /* the object is OUTPUT only: poison it so a store the port omits is a differing word */
        for (i = 0; i < 12; ++i)
            store(TLS_CASE_OBJ + 4u * (unsigned int)i, 0xA5A5A5A5u ^ w[i]);
    } else if (fn == TLS_CASE_VTXHOOK) {
        store(TLS_G_LBL_807CA2D8, 0x5A5A5A5Au);          /* the OLD hook, which the call replaces */
    } else if (fn == TLS_CASE_NETSDK) {
        store(TLS_G_LBL_807C2710 + 0x68u, w[0]);
        store(TLS_G_LBL_807C2710 + 0x6cu, w[1]);
        for (i = 0; i < 4; ++i) store(TLS_CASE_OBJ + 4u * (unsigned int)i, 0xA5A5A5A5u);
    } else if (fn == TLS_CASE_AUDIO_F || fn == TLS_CASE_AUDIO_U) {
        /* half the cases take the ZERO branch, half the payload branch; the payload carries w[1]'s
         * pattern, which on every 8th case is one of the specials (so the lfs path sees NaN/inf) */
        store(TLS_G_LBL_807C9AA0 + 0xa0u, (index & 1u) ? 0u : (w[0] | 1u));
        store(TLS_G_LBL_807C9AA0 + 0x4cu, w[1]);
        store(TLS_G_LBL_807C9AA0 + 0x50u, w[2]);
    } else if (fn == TLS_CASE_LH_CTOR) {
        for (i = 0; i < 2; ++i) store(TLS_CASE_OBJ + 4u * (unsigned int)i, 0xA5A5A5A5u);
    } else if (fn == TLS_CASE_LH_GETDATA) {
        store(TLS_CASE_OBJ + 0x0u, w[4]);
        store(TLS_CASE_OBJ + 0x4u, (index & 2u) ? 0u : TLS_CASE_OBJ2);
        store(TLS_CASE_OBJ2 + 0x48u, w[3]);
    } else {
        for (i = 0; i < 3; ++i) store(TLS_CASE_A + 4u * (unsigned int)i, w[i]);
        for (i = 0; i < 3; ++i) store(TLS_CASE_B + 4u * (unsigned int)i, w[3 + i]);
    }
}

static unsigned int tls_case_bits_of_f32(float v) {
    unsigned int bits;
    __builtin_memcpy(&bits, &v, 4);
    return bits;
}

/* Print one case's output. The format is the comparison key, so it must be identical on both
 * sides: `index kind return-bits [word ...]`, where the words are the fixed output region of that
 * function - the destination for the two matrix bodies, the written object for the initialisers,
 * and the published global for the setter. */
static void tls_case_report(unsigned int index, unsigned int (*read)(unsigned int addr),
                            unsigned int ret_bits) {
    char line[256];
    unsigned int addr = 0u;
    int fn = tls_case_function(index);
    int n = 0, count = 0, i;

    n += __builtin_sprintf(line + n, "%04u %02d %08X", index, fn, ret_bits);
    if (fn == TLS_CASE_MTXMULTVEC)      { addr = TLS_CASE_DST;         count = 3;  }
    else if (fn == TLS_CASE_MTXQUAT)    { addr = TLS_CASE_MTX;         count = 12; }
    else if (fn == TLS_CASE_GAUGE_INIT) { addr = TLS_CASE_OBJ;         count = 11; }
    else if (fn == TLS_CASE_VTXHOOK)    { addr = TLS_G_LBL_807CA2D8;   count = 1;  }
    else if (fn == TLS_CASE_NETSDK)     { addr = TLS_CASE_OBJ;         count = 1;  }
    else if (fn == TLS_CASE_LH_CTOR)    { addr = TLS_CASE_OBJ;         count = 2;  }
    for (i = 0; i < count; ++i)
        n += __builtin_sprintf(line + n, " %08X", read(addr + 4u * (unsigned int)i));
    __builtin_printf("%s\n", line);
}

#endif /* TLS_CODE_CASES_H */
