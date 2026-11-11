"""The lazy-CR0 insertion plan, batch 11 (5c.46 AP-ET): the LAST MISSING row, 0x80069288
(`cmpr_encodeTexture`, 11 sites, a `pc` row so the leaf instrument does not reach it - the text counter
and the piece-path register comparison are its evidence). Six min/max compares inside the 15-iteration
pass, the `r0` flag test, the alpha `< 0x7F` test, the pack order compare, the low-half agree compare,
and the final `r0` dispatch.
"""
PLAN = [
    dict(pc=0x80069288, file='port/native/fn_80069288.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[
             dict(line=66, expect='        if (r5 < r7) r7 = r5;                            /* cmplw; bc 4,0 -> min R */',
                  text=['        tls_cr0_u32(cpu, r5, r7);                       /* cmplw r5, r7 */',
                        '        if (r5 < r7) r7 = r5;']),
             dict(line=70, expect='        if (r5 < r6) r6 = r5;                            /* min G */',
                  text=['        tls_cr0_u32(cpu, r5, r6);                       /* cmplw r5, r6 */',
                        '        if (r5 < r6) r6 = r5;']),
             dict(line=74, expect='        if (r5 < r7) r7 = r5;                            /* min B */',
                  text=['        tls_cr0_u32(cpu, r5, r7);                       /* cmplw r5, r7 */',
                        '        if (r5 < r7) r7 = r5;']),
             dict(line=78, expect='        if (r5 > r8) r8 = r5;                            /* cmplw; bc 4,1 -> max R */',
                  text=['        tls_cr0_u32(cpu, r5, r8);                       /* cmplw r5, r8 */',
                        '        if (r5 > r8) r8 = r5;']),
             dict(line=82, expect='        if (r5 > r6) r6 = r5;                            /* max G */',
                  text=['        tls_cr0_u32(cpu, r5, r6);                       /* cmplw r5, r6 */',
                        '        if (r5 > r6) r6 = r5;']),
             dict(line=86, expect='        if (r5 > r7) r7 = r5;                            /* max B */',
                  text=['        tls_cr0_u32(cpu, r5, r7);                       /* cmplw r5, r7 */',
                        '        if (r5 > r7) r7 = r5;']),
             dict(line=92, expect='        if (r0_old != 0u) {',
                  text=['        tls_cr0_s32(cpu, (s32)r0_old, 0);               /* cmpwi r0, 0 */',
                        '        if (r0_old != 0u) {']),
             dict(line=96, expect='            if (r5 < 0x7Fu) r0 = 1u;                     /* cmplwi r5,0x7F; bc 4,0 */',
                  text=['            tls_cr0_u32(cpu, r5, 0x7Fu);                /* cmplwi r5, 0x7F */',
                        '            if (r5 < 0x7Fu) r0 = 1u;']),
             dict(line=111, expect='    if (pack_min > pack_max) {                           /* cmplw r8,r12; bc 4,1 */',
                  text=['    tls_cr0_u32(cpu, pack_min, pack_max);             /* cmplw r8, r12 */',
                        '    if (pack_min > pack_max) {']),
             dict(line=129, expect='        if ((pack_min & 0xFFFFu) == (pack_max & 0xFFFFu)) r0 = 1u;',
                  text=['        tls_cr0_u32(cpu, pack_min & 0xFFFFu, pack_max & 0xFFFFu);   /* cmplw r6, r5 */',
                        '        if ((pack_min & 0xFFFFu) == (pack_max & 0xFFFFu)) r0 = 1u;']),
             dict(line=143, expect='    if (r0 != 0u) {',
                  text=['    tls_cr0_s32(cpu, (s32)r0, 0);                       /* cmpwi r0, 0 */',
                        '    if (r0 != 0u) {'])]),
]
