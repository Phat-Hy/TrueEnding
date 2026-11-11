"""The lazy-CR0 insertion plan, batch 3 (5c.46 AP-ET). Two loop tests that ARE compares, a ternary
condition, and plain statement placements. Exact anchors; the applier refuses anything else.
"""
PLAN = [
    # ---- 0x80083E10: `addic.` (a RECORD form) and `cmplw r0, r4` ----
    dict(pc=0x80083E10, file='port/native/fn_80083E10.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=85, expect='    if (idx < 0)                                       /* bltlr */',
                     text=['    tls_cr0_s32(cpu, idx, 0);                          /* addic. r7, r5, -1 */',
                           '    if (idx < 0)']),
                dict(line=93, expect='        if (f14 <= key) {                              /* cmplw r0,r4 ; bgt -> next record */',
                     text=['        tls_cr0_u32(cpu, f14, key);                    /* cmplw r0,r4 ; bgt -> next record */',
                           '        if (f14 <= key) {'])]),

    # ---- 0x80091C10: `cmpwi r0,-1`, `cmpwi r6,0`, `cmpwi r0,0` (a TERNARY), `cmpw r11,r0` (loop) ----
    dict(pc=0x80091C10, file='port/native/fn_80091C10.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=60,
                     expect='    for (s32 i = 0; i < count; i++) {                              /* cmpw r11, r0; blt    */',
                     text=['    for (s32 i = 0; ; i++) {                                       /* cmpw r11, r0; blt    */',
                           '        tls_cr0_s32(cpu, i, count);',
                           '        if (!(i < count))',
                           '            break;']),
                dict(line=65, expect='        if (id == 0xFFFFFFFFu) {                                   /* cmpwi r0, -0x1       */',
                     text=['        tls_cr0_s32(cpu, (s32)id, -1);                               /* cmpwi r0, -0x1       */',
                           '        if (id == 0xFFFFFFFFu) {']),
                dict(line=66, expect='            if (fill == 0u)                                        /* cmpwi r6, 0; beq     */',
                     text=['            tls_cr0_s32(cpu, (s32)fill, 0);                            /* cmpwi r6, 0; beq     */',
                           '            if (fill == 0u)']),
                dict(line=99, expect='        const u32 src = ((s32)id < 0)                          /* cmpwi r0, 0; bge     */',
                     text=['        const u32 src = ((tls_cr0_s32(cpu, (s32)id, 0), (s32)id < 0))   /* cmpwi r0, 0; bge */'])]),

    # ---- 0x80094E2C: four plain tests ----
    dict(pc=0x80094E2C, file='port/native/fn_80094E2C.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=50, expect='    if (n == 0u)                                    /* cmpwi r6, 0x0 ; beqlr */',
                     text=['    tls_cr0_s32(cpu, (s32)n, 0);                   /* cmpwi r6, 0x0 ; beqlr */',
                           '    if (n == 0u)']),
                dict(line=53, expect='    if (n > 8u) {                                   /* cmplwi r6, 0x8 ; ble */',
                     text=['    tls_cr0_u32(cpu, n, 8u);                       /* cmplwi r6, 0x8 ; ble */',
                           '    if (n > 8u) {']),
                dict(line=56, expect='        if (r8 > 0u) {                              /* cmplwi r8, 0x0 ; ble */',
                     text=['        tls_cr0_u32(cpu, r8, 0u);                   /* cmplwi r8, 0x0 ; ble */',
                           '        if (r8 > 0u) {']),
                dict(line=74, expect='    if (r7 >= n)                                    /* cmplw r7, r6 ; bgelr */',
                     text=['    tls_cr0_u32(cpu, r7, n);                       /* cmplw r7, r6 ; bgelr */',
                           '    if (r7 >= n)'])]),

    # ---- 0x800A09D0: `cmpwi r0,0` (node_ok), `cmpwi r3,-1` (found), `cmpw r27,r29` (the for test) ----
    dict(pc=0x800A09D0, file='port/native/fn_800A09D0.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=76, expect='    for (s32 i = 0; i < count; i++) {',
                     text=['    for (s32 i = 0; ; i++) {',
                           '        tls_cr0_s32(cpu, i, count);              /* cmpw r27, r29 */',
                           '        if (!(i < count))',
                           '            break;']),
                dict(line=82, expect='        if (node_ok == 0u) {',
                     text=['        tls_cr0_s32(cpu, (s32)node_ok, 0);       /* cmpwi r0, 0 */',
                           '        if (node_ok == 0u) {']),
                dict(line=95, expect='        if ((s32)found != -1)',
                     text=['        tls_cr0_s32(cpu, (s32)found, -1);        /* cmpwi r3, -1 */',
                           '        if ((s32)found != -1)'])]),
]
