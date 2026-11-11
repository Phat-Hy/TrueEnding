/* Port of wcs_parseInt (0x800DC1DC, 172 B, game_sky.c) - parse a signed decimal integer from a UTF-16
 * string: skip spaces, accept an optional '-' (or a '.' which it does NOT treat as a decimal point),
 * then accumulate digits. Returns 0 for anything that does not start like a number.
 *   ASM: src/game_sky.c:169
 *
 * WHAT IT DOES, read off the assembly (r3 = const u16*):
 *
 *     if (s == 0) return 0;                          cmpwi r3, 0; bne
 *     while (*s == ' ') s++;                         lhz; cmplwi 0x20; beq -> addi r3,2
 *     c0 = *s;
 *     if (!('0' <= c0 <= '9') && c0 != '-' && c0 != '.') return 0;
 *     sign = (c0 == '-') ? -1 : 1;  skip = (c0 == '-') ? 1 : 0;
 *     i = skip * 2;                                  slwi r4, r6, 1
 *     acc = 0;
 *     for (;;) {                                     lbl_13C test / lbl_128 body
 *         c = s[i];
 *         if (!('0' <= c <= '9')) break;
 *         acc = acc * 10;
 *         c = s[i];  i += 2;  acc = c + acc - '0';
 *     }
 *     return acc * sign;                             mullw r3, r7, r8
 *
 * THE DIGIT TEST IS `(c - 0x30) & 0xFFFF <= 9`, built as `addis rX, c, 0x1` (c + 0x10000), `subi ...,
 * 0x30`, `clrlwi ..., 16` - i.e. the subtraction wraps at 16 bits, so it is exactly "c is 0x30..0x39"
 * for a loaded halfword. Reproduced with the same mask so the wrap is explicit.
 *
 * TWO ORIGINAL QUIRKS, kept: (1) '.' is accepted as a START character but is not consumed, so "3.14"
 * parses as 3 and ".5" as 0; (2) the digit is loaded TWICE per iteration (`lhzx r0,r3,r4` in the body
 * after the same load in the test) - harmless for a plain buffer, but the body does reload it because
 * that is what the original does.
 *
 * Accumulation is 32-bit wrapping in the original (`mulli`/`add`/`subf`), so the body uses u32 and casts
 * the product at the end - a signed multiply in C would be undefined on overflow, and "999999999999"
 * overflows exactly like this.
 *
 * Pure: no stores, no calls, no FP, one argument, r3 is both input and result -> s32.
 */
// PORT-ROW: 0x800DC1DC  tls_native_fn_800DC1DC  s32  u32
#include "cpu/cpu.h"
#include "tls_native_cr.h"

/* The original's signed/unsigned-clean digit test: (c - '0') wrapped at 16 bits <= 9. */
static int tls_is_digit(u16 c) {
    return ((u32)((u32)c - 0x30u) & 0xFFFFu) <= 9u;
}

/* 5c.46 AP-ET: both digit sites are the same masked compare (`addis r5,1 ; addi
 * r0,-48 ; rlwinm r0,0,16,31 ; cmplwi r0,9`), so one wrapper writes CR at both. */
static int tls_is_digit_cr(CPUState* cpu, u16 c) {
    const u32 d = ((u32)c - 0x30u) & 0xFFFFu;
    tls_cr0_u32(cpu, d, 9u);
    return tls_is_digit(c);
}

s32 tls_native_fn_800DC1DC(CPUState* cpu, u32 s) {
    u32 c0;
    u32 i;
    u32 acc;
    u32 sign;

    tls_cr0_s32(cpu, (s32)s, 0);                  /* cmpwi r3, 0x0; bne */
    if (s == 0u)
        return 0;

    for (;;) {                                     /* cmplwi r5, 0x20; beq */
        const u16 ch = mem_read16(cpu, s);
        tls_cr0_u32(cpu, ch, 0x20u);
        if (ch != 0x20u)
            break;
        s += 2u;                                   /* addi r3, r3, 0x2 */
    }

    c0 = mem_read16(cpu, s);                       /* lhz r5, 0x0(r3) */
    {
        int ok = tls_is_digit_cr(cpu, (u16)c0);   /* cmplwi r0, 9 */
        if (!ok) {
            tls_cr0_u32(cpu, c0, 0x2Du);          /* cmplwi r5, 0x2D */
            ok = (c0 == 0x2Du);
        }
        if (!ok) {
            tls_cr0_u32(cpu, c0, 0x2Eu);          /* cmplwi r5, 0x2E */
            ok = (c0 == 0x2Eu);
        }
        if (!ok)
            return 0;                              /* li r3, 0x0 */
    }

    sign = 1u;                                     /* li r8, 0x1 */
    i    = 0u;                                     /* li r6, 0x0 */
    tls_cr0_u32(cpu, c0, 0x2Du);                   /* cmplwi r5, 0x2d */
    if (c0 == 0x2Du) {
        sign = 0xFFFFFFFFu;                        /* li r8, -0x1 */
        i    = 1u;                                 /* li r6, 0x1  */
    }
    i <<= 1;                                       /* slwi r4, r6, 1 */

    acc = 0u;                                      /* li r7, 0x0 */
    for (;;) {
        const u16 c = mem_read16(cpu, s + i);      /* lbl_13C: lhzx r5, r3, r4 */
        if (!tls_is_digit_cr(cpu, c))               /* addis/addi/rlwinm; cmplwi 9 */
            break;
        acc = acc * 10u;                           /* mulli r7, r7, 0xa */
        {
            const u16 d = mem_read16(cpu, s + i);  /* lhzx r0, r3, r4 (reloaded) */
            i += 2u;                               /* addi r4, r4, 0x2 */
            acc = (u32)d + acc - 0x30u;            /* add r5,r0,r7; subi r7,r5,0x30 */
        }
    }

    return (s32)(acc * sign);                      /* mullw r3, r7, r8 */
}
