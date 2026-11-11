"""The lazy-CR0 insertion plan, batch 4 (5c.46 AP-ET): a record form that tests a DIFFERENCE
(`subf.`), two ternaries and a loop test (0x800B543C), and the six-deep `cmpwi` selector LADDER whose
last successful compare is what the guest hands over (0x80072914 - a `switch` in C, so the ladder is
modelled explicitly in front of it).
"""
PLAN = [
    dict(pc=0x800B543C, file='port/native/fn_800B543C.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=83, expect='    if (index_end == index_base) /* subf. r11, r5, r7 ; beq epilogue */',
                     text=['    tls_cr0_s32(cpu, (s32)(index_end - index_base), 0);   /* subf. r11, r5, r7 */',
                           '    if (index_end == index_base)']),
                dict(line=97,
                     expect='    const u32 hi = (s32)index_end < 0x20 ? index_end : 0x20u; /* cmpwi r7, 0x20 ; mr r9, r7 */',
                     text=['    const u32 hi = (tls_cr0_s32(cpu, (s32)index_end, 0x20),   /* cmpwi r7, 0x20 */',
                           '                      (s32)index_end < 0x20) ? index_end : 0x20u;']),
                dict(line=99, expect='    for (u32 i = lo; (s32)i < (s32)hi; i++) {',
                     text=['    for (u32 i = lo; ; i++) {',
                           '        tls_cr0_s32(cpu, (s32)i, (s32)hi);    /* cmpw r11, r9 */',
                           '        if (!((s32)i < (s32)hi))',
                           '            break;']),
                dict(line=100, expect='        if (i > 0x1Fu) /* cmplwi r11, 0x1f ; bgt -> next */',
                     text=['        tls_cr0_u32(cpu, i, 0x1Fu);          /* cmplwi r11, 0x1f */',
                           '        if (i > 0x1Fu)']),
                dict(line=107, expect='        if (half == 0u)                                               /* cmpi r8, 0 ; beq */',
                     text=['        tls_cr0_s32(cpu, (s32)half, 0);                               /* cmpi r8, 0 ; beq */',
                           '        if (half == 0u)'])]),

    # 0x80072914: the guest dispatches with `cmpwi r4, k ; beq` for k = 0..5, so the CR it hands over
    # is the LAST compare it evaluated - the one that matched, or cmpwi r4,5 on the default path.
    dict(pc=0x80072914, file='port/native/fn_80072914.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=107, expect='    switch (selector) {',
                     text=['    /* The selector LADDER (cmpwi r4,0 .. cmpwi r4,5, each failing test falling to',
                           '     * the next). The switch below dispatches; these lines reproduce the compares it',
                           '     * replaced, so the CR handed over is the last one the guest evaluated. */',
                           '    tls_cr0_s32(cpu, (s32)selector, 0);',
                           '    for (u32 k = 1u; k <= 5u; k++)',
                           '        if (selector != k - 1u)',
                           '            tls_cr0_s32(cpu, (s32)selector, (s32)k);',
                           '',
                           '    switch (selector) {'])]),
]
