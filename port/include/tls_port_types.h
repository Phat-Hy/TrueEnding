#ifndef TLS_PORT_TYPES_H
#define TLS_PORT_TYPES_H

/* 5c.46 AP-CH: the native port's type and byte-order layer, force-included (-include) into every
 * decompiled translation unit.
 *
 * WHY A FORCE-INCLUDE. The matching build gets its typedefs from include/types.h, but the SDK header
 * that every unit includes (include/revolution/types.h) says `#include "types.h"`, and a quoted
 * include resolves relative to the *including* file's directory - i.e. to itself. MWCC's search
 * order differs enough that the matching build works; GCC's does not, so the typedefs never arrive
 * and every unit fails with "unknown type name 'u8'". Force-including this header is the fix that
 * touches no decompiled source.
 *
 * SECOND JOB: byte order. The game is big-endian PowerPC; this build is little-endian x86-64. The
 * decompiled C must not rely on the host's byte order where the original assumed big-endian memory,
 * so the helpers below are the ones new C should use (`be16/be32/be64` for on-disc and guest-RAM
 * layout, `le16/...` only when a format genuinely is little-endian).
 */

#include <stddef.h>
#include <stdint.h>

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long long s64;
typedef unsigned long long u64;

typedef volatile s8 vs8;
typedef volatile u8 vu8;
typedef volatile s16 vs16;
typedef volatile u16 vu16;
typedef volatile s32 vs32;
typedef volatile u32 vu32;
typedef volatile s64 vs64;
typedef volatile u64 vu64;

typedef float f32;
typedef double f64;
typedef volatile f32 vf32;
typedef volatile f64 vf64;

typedef int BOOL;
#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif
#ifndef NULL
#define NULL 0
#endif

/* ---- byte order ------------------------------------------------------------------------------- */
static inline u16 be16(u16 v) { return (u16)((u16)(v >> 8) | (u16)(v << 8)); }
static inline u32 be32(u32 v) {
    return ((v & 0x000000FFu) << 24) | ((v & 0x0000FF00u) << 8) |
           ((v & 0x00FF0000u) >> 8) | ((v & 0xFF000000u) >> 24);
}
static inline u64 be64(u64 v) {
    return ((u64)be32((u32)(v >> 32))) | ((u64)be32((u32)(v & 0xFFFFFFFFu)) << 32);
}
static inline u16 le16(u16 v) { return v; }
static inline u32 le32(u32 v) { return v; }
static inline u64 le64(u64 v) { return v; }

/* Big-endian loads/stores from guest memory or an on-disc buffer. Use these instead of a cast. */
static inline u16 read_be16(const void* p) { const u8* b = (const u8*)p; return (u16)((b[0] << 8) | b[1]); }
static inline u32 read_be32(const void* p) {
    const u8* b = (const u8*)p;
    return ((u32)b[0] << 24) | ((u32)b[1] << 16) | ((u32)b[2] << 8) | (u32)b[3];
}
static inline void write_be16(void* p, u16 v) { u8* b = (u8*)p; b[0] = (u8)(v >> 8); b[1] = (u8)v; }
static inline void write_be32(void* p, u32 v) {
    u8* b = (u8*)p;
    b[0] = (u8)(v >> 24); b[1] = (u8)(v >> 16); b[2] = (u8)(v >> 8); b[3] = (u8)v;
}

/* ---- compiler intrinsics the decompiler relied on (5c.46 AP-EZ) -------------------------------- *
 * The matching build got these from MWCC as BUILTINS: no unit in the 990 declares or defines them,
 * and the decompiled call sites are `f32 f(f32 v) { return __fabs(v); }`. Under C's
 * implicit-declaration rule gcc assumes `int __fabs()`, so the double return is read out of EAX as
 * an INTEGER - measured: `cvtss2sd %xmm0,%xmm0 ; call __fabs ; cvtsi2ss %eax,%xmm0` - which
 * compiles 990/990 and is silently wrong. Declaring them here is the same layer as the byte-order
 * contract: a BUILD declaration, never an edit to a decompiled unit. The definitions are in
 * port/platform/tls_platform_ppc.c. */
f64 __fabs(f64 v);
u32 __cntlzw(u32 v);

#endif /* TLS_PORT_TYPES_H */
