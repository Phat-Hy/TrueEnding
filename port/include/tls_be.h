/* 5c.46 AP-EX: THE GUEST-MEMORY ACCESS CONTRACT for Phase 1's endianness retrofit (design:
 * docs/PHASE1_ENDIAN_DESIGN.md).
 *
 * The decompiled tree reads and writes guest memory through host pointers - `*(u32 *)((u8 *)p + K)`
 * - because it was written for a big-endian MWCC target. x86-64 is little-endian, so every one of
 * those sites is a byte-order bug that COMPILES and runs. The retrofit is a BUILD-SIDE source
 * transform (tools/port_endian.py) over the generated copy in port/generated/, never an edit to
 * src/, and these are the functions it rewrites a site into.
 *
 * WHY BYTE-WISE: the sites are at unaligned offsets (`+ 0xc8`, `+ 0x5e8`) off pointers that may
 * themselves be unaligned, so a `*(u32 *)p` rewrite into `__builtin_bswap32(*(u32 *)p)` would be
 * both misaligned and aliasing. Byte assembly is correct for any alignment, and on x86-64 the
 * compiler folds it back into a single load + bswap wherever it can prove alignment.
 *
 * NOT covered here, and deliberately: struct copies (memcpy to/from guest buffers is byte-exact
 * and needs nothing), 8-bit accesses (a byte has no endianness - 73 of the 1 017 sites need no
 * rewrite at all), and any site the transformer REFUSES rather than guesses.
 */
#ifndef TLS_BE_H
#define TLS_BE_H

#include <stdint.h>     /* uintptr_t, for the guest-pointer accessors below */

#ifndef TLS_PORT_TYPES_INCLUDED
typedef unsigned char      u8;
typedef unsigned short     u16;
typedef unsigned int       u32;
typedef unsigned long long u64;
typedef signed char        s8;
typedef short              s16;
typedef int                s32;
typedef long long          s64;
typedef float              f32;
typedef double             f64;
#endif

static inline u32 tls_be16_ld(const void* p) {
    const u8* b = (const u8*)p;
    return ((u32)b[0] << 8) | (u32)b[1];
}
static inline void tls_be16_st(void* p, u32 v) {
    u8* b = (u8*)p;
    b[0] = (u8)(v >> 8); b[1] = (u8)v;
}
static inline u32 tls_be32_ld(const void* p) {
    const u8* b = (const u8*)p;
    return ((u32)b[0] << 24) | ((u32)b[1] << 16) | ((u32)b[2] << 8) | (u32)b[3];
}
static inline void tls_be32_st(void* p, u32 v) {
    u8* b = (u8*)p;
    b[0] = (u8)(v >> 24); b[1] = (u8)(v >> 16); b[2] = (u8)(v >> 8); b[3] = (u8)v;
}
static inline u64 tls_be64_ld(const void* p) {
    const u8* b = (const u8*)p;
    return ((u64)b[0] << 56) | ((u64)b[1] << 48) | ((u64)b[2] << 40) | ((u64)b[3] << 32) |
           ((u64)b[4] << 24) | ((u64)b[5] << 16) | ((u64)b[6] << 8) | (u64)b[7];
}
static inline void tls_be64_st(void* p, u64 v) {
    u8* b = (u8*)p;
    for (int i = 0; i < 8; i++) b[i] = (u8)(v >> (56 - 8 * i));
}
/* SIGNED loads return the SIGNED type, not the unsigned one: `*(s32 *)p` is a signed value and a
 * comparison on it must sign-extend. Returning u32 and letting the caller cast is bit-exact for a
 * store and WRONG for `if (*p < 0)` (always false), which is the kind of defect that compiles and
 * passes a smoke test. Same bits, same swap, correct type. */
static inline s16 tls_bes16_ld(const void* p) { return (s16)tls_be16_ld(p); }
static inline void tls_bes16_st(void* p, s16 v) { tls_be16_st(p, (u16)v); }
static inline s32 tls_bes32_ld(const void* p) { return (s32)tls_be32_ld(p); }
static inline void tls_bes32_st(void* p, s32 v) { tls_be32_st(p, (u32)v); }

/* GUEST POINTERS ARE FOUR BYTES (5c.46 AP-EY pass 3). The tree reads and writes them through
 * `*(T **)p`, which on x86-64 is a HOST pointer - eight bytes - so a read takes the next guest word
 * with it and a write CORRUPTS it. Measured: 296 sites (193 reads / 103 writes) in 101 units.
 *
 * THE PRECONDITION IS THE MEMORY MODEL, and it is the only reason a 32-bit guest address can be a
 * host pointer: the guest is mapped at its real address (MEM1 at 0x80000000 - measured,
 * docs/PHASE1_ENDIAN_DESIGN.md section 8). Under a malloc-based model this pair is WRONG, so it is
 * named here rather than buried in the transform. */
static inline void* tls_beptr_ld(const void* p) {
    return (void*)(uintptr_t)tls_be32_ld(p);
}
static inline void tls_beptr_st(void* p, const void* v) {
    tls_be32_st(p, (u32)(uintptr_t)v);
}

/* A float is its bits: the swap is on the WORD, and the value never goes through an FPU
 * conversion (which would round a signalling NaN - exactly what the chunk-level `f32` helpers
 * avoid). */
static inline f32 tls_bef32_ld(const void* p) {
    u32 bits = tls_be32_ld(p); f32 v; __builtin_memcpy(&v, &bits, 4); return v;
}
static inline void tls_bef32_st(void* p, f32 v) {
    u32 bits; __builtin_memcpy(&bits, &v, 4); tls_be32_st(p, bits);
}
static inline f64 tls_bef64_ld(const void* p) {
    u64 bits = tls_be64_ld(p); f64 v; __builtin_memcpy(&v, &bits, 8); return v;
}
static inline void tls_bef64_st(void* p, f64 v) {
    u64 bits; __builtin_memcpy(&bits, &v, 8); tls_be64_st(p, bits);
}

#endif /* TLS_BE_H */
