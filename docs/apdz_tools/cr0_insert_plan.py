"""The lazy-CR0 insertion plan, batch 1 (5c.46 AP-ET).

Every entry names an ENABLED row, its body file, and the exact 1-based lines the edits replace, with
the exact text those lines must hold. `docs/apdz_tools/cr0_apply.py` refuses a file if any anchor does
not match, so no write is ever placed by a pattern search (AP-EP's brace-less-`if` trap).

The write is the emitter's own compare shape, mirrored into the hand-written body at the instruction's
program position: `cmpwi`/`cmpw` -> tls_cr0_s32 (signed), `cmplwi`/`cmplw` -> tls_cr0_u32. Where the
compare is a two-operand test the body already performs, the operands are the two values that test
compares, in the instruction's order (rA first). A loop test is restructured to
`for (;;) { write; if (!(test)) break; ... }` because a `while (cond)` evaluates the compare at the
exit too, and that final CR value is the one the piece hands over.

Batch 1 = the rows whose compare sites all map to a plain statement (no `else if` chain, no
three-way fold), which is also the set whose writes a 900-frame armed register check can validate
per row.
"""
PLAN = [
    # ---- the eight 28-byte accessors: `lwz r3, 4(r3) ; cmpwi r3, 0 ; beq` ----
    dict(pc=0x80473EFC, file='port/native/fn_80473EFC.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=15, expect='    if (h == 0u) {',
                     text=['    tls_cr0_s32(cpu, (s32)h, 0);   /* cmpwi r3, 0 */',
                           '    if (h == 0u) {'])]),
    dict(pc=0x80475DF8, file='port/native/fn_80475DF8.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=13, expect='    if (h == 0u) {',
                     text=['    tls_cr0_s32(cpu, (s32)h, 0);   /* cmpwi r3, 0 */',
                           '    if (h == 0u) {'])]),
    dict(pc=0x80476130, file='port/native/fn_80476130.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=15, expect='    if (h == 0u) {',
                     text=['    tls_cr0_s32(cpu, (s32)h, 0);   /* cmpwi r3, 0 */',
                           '    if (h == 0u) {'])]),
    dict(pc=0x80476194, file='port/native/fn_80476194.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=13, expect='    if (h == 0u) {',
                     text=['    tls_cr0_s32(cpu, (s32)h, 0);   /* cmpwi r3, 0 */',
                           '    if (h == 0u) {'])]),
    dict(pc=0x804761B0, file='port/native/fn_804761B0.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=13, expect='    if (h == 0u) {',
                     text=['    tls_cr0_s32(cpu, (s32)h, 0);   /* cmpwi r3, 0 */',
                           '    if (h == 0u) {'])]),
    dict(pc=0x804761CC, file='port/native/fn_804761CC.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=13, expect='    if (h == 0u) {',
                     text=['    tls_cr0_s32(cpu, (s32)h, 0);   /* cmpwi r3, 0 */',
                           '    if (h == 0u) {'])]),
    dict(pc=0x804761E8, file='port/native/fn_804761E8.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=13, expect='    if (h == 0u) {',
                     text=['    tls_cr0_s32(cpu, (s32)h, 0);   /* cmpwi r3, 0 */',
                           '    if (h == 0u) {'])]),
    dict(pc=0x80477FDC, file='port/native/fn_80477FDC.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=13, expect='    if (h == 0u) {',
                     text=['    tls_cr0_s32(cpu, (s32)h, 0);   /* cmpwi r3, 0 */',
                           '    if (h == 0u) {'])]),

    # ---- 0x8071C4B0: `cmpwi r4, 7 ; bgt` ----
    dict(pc=0x8071C4B0, file='port/native/fn_8071C4B0.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=13, expect='    if ((s32)idx > 7) {',
                     text=['    tls_cr0_s32(cpu, idx, 7);   /* cmpwi r4, 7 */',
                           '    if ((s32)idx > 7) {'])]),

    # ---- 0x800BDB40: `cmpwi r4, 0 ; beq` on the id (the store before it is memory-side) ----
    dict(pc=0x800BDB40, file='port/native/fn_800BDB40.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=17, expect='    if (id != 0u) {',
                     text=['    tls_cr0_s32(cpu, (s32)id, 0);   /* cmpwi r4, 0 */',
                           '    if (id != 0u) {'])]),

    # ---- 0x800BC438: `cmpwi r5, 0` on the halfword handle ----
    dict(pc=0x800BC438, file='port/native/fn_800BC438.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=25, expect='    if (h == 0u) {',
                     text=['    tls_cr0_s32(cpu, (s32)h, 0);   /* cmpwi r5, 0 */',
                           '    if (h == 0u) {'])]),

    # ---- 0x800C8278: two `cmpwi r0, 0` tests, each on its own loaded word ----
    dict(pc=0x800C8278, file='port/native/fn_800C8278.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=14, expect='    if ((s32)mem_read32(cpu, self + 0xA4u) > 0) {',
                     text=['    const s32 v = (s32)mem_read32(cpu, self + 0xA4u);',
                           '    tls_cr0_s32(cpu, v, 0);                     /* cmpwi r0, 0 */',
                           '    if (v > 0) {']),
                dict(line=17, expect='    if (mem_read32(cpu, self + 0x4u) != 0u) {',
                     text=['    const u32 w = mem_read32(cpu, self + 0x4u);',
                           '    tls_cr0_s32(cpu, (s32)w, 0);                /* cmpwi r0, 0 */',
                           '    if (w != 0u) {'])]),

    # ---- 0x800081C0: `cmpwi r0, 0` (count) and `cmpw r3, r0` (id vs entry) ----
    dict(pc=0x800081C0, file='port/native/fn_800081C0.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=19, expect='    if (count <= 0) {',
                     text=['    tls_cr0_s32(cpu, count, 0);   /* cmpwi r0, 0 */',
                           '    if (count <= 0) {']),
                dict(line=24, expect='        if (mem_read32(cpu, entry) == id) {',
                     text=['        const u32 v = mem_read32(cpu, entry);',
                           '        tls_cr0_s32(cpu, (s32)id, (s32)v);   /* cmpw r3, r0 */',
                           '        if (v == id) {'])]),

    # ---- 0x80080528: `cmpwi r0, 0` (n) and `cmpw r0, r4` (k vs key) ----
    dict(pc=0x80080528, file='port/native/fn_80080528.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=29, expect='    if (n <= 0)                                      /* cmpwi r0, 0 ; ble */',
                     text=['    tls_cr0_s32(cpu, n, 0);                          /* cmpwi r0, 0 ; ble */',
                           '    if (n <= 0)']),
                dict(line=36, expect='        if (k == (s32)key)',
                     text=['        tls_cr0_s32(cpu, k, (s32)key);               /* cmpw r0, r4 */',
                           '        if (k == (s32)key)'])]),

    # ---- 0x80473F50: `cmpwi r4,0`, then `cmpwi r0,1` and `cmpwi r0,2` on one loaded byte ----
    dict(pc=0x80473F50, file='port/native/fn_80473F50.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=16, expect='    if (h == 0u) {',
                     text=['    tls_cr0_s32(cpu, (s32)h, 0);               /* cmpwi r4, 0 */',
                           '    if (h == 0u) {']),
                dict(line=19, expect='    if (mem_read8(cpu, h + 0x4u) == 1u) {',
                     text=['    const u32 st = mem_read8(cpu, h + 0x4u);   /* lbz r0, 0x4(r4) */',
                           '    tls_cr0_s32(cpu, (s32)st, 1);              /* cmpwi r0, 1 */',
                           '    if (st == 1u) {']),
                dict(line=22, expect='    if (mem_read8(cpu, h + 0x4u) == 2u) {',
                     text=['    tls_cr0_s32(cpu, (s32)st, 2);              /* cmpwi r0, 2 */',
                           '    if (st == 2u) {'])]),

    # ---- 0x800A05AC: `cmpwi r6,0` (node), `cmpw r5,r8` (start vs count), `cmplw r0,r4` (key) ----
    dict(pc=0x800A05AC, file='port/native/fn_800A05AC.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=42, expect='    if (node == 0u)',
                     text=['    tls_cr0_s32(cpu, (s32)node, 0);        /* cmpwi r6, 0 */',
                           '    if (node == 0u)']),
                dict(line=45, expect='    if ((s32)start >= count)',
                     text=['    tls_cr0_s32(cpu, (s32)start, count);   /* cmpw r5, r8 */',
                           '    if ((s32)start >= count)']),
                dict(line=50, expect='        if (mem_read32(cpu, elem + 0x14u) == key)',
                     text=['        const u32 kv = mem_read32(cpu, elem + 0x14u);',
                           '        tls_cr0_u32(cpu, kv, key);            /* cmplw r0, r4 */',
                           '        if (kv == key)'])]),

    # ---- 0x80056EB0: six compares, all two-operand tests the body already performs ----
    dict(pc=0x80056EB0, file='port/native/fn_80056EB0.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=35, expect='    if (a == -1)',
                     text=['    tls_cr0_s32(cpu, a, -1);                    /* cmpwi r8, -1 */',
                           '    if (a == -1)']),
                dict(line=39, expect='    if (x == -1)',
                     text=['    tls_cr0_s32(cpu, x, -1);                    /* cmpwi r7, -1 */',
                           '    if (x == -1)']),
                dict(line=51,
                     expect='    if ((s32)(ax - half) > a) /* subf r0, r5, r7 ; cmpw r0, r8 ; bgt */',
                     text=['    tls_cr0_s32(cpu, (s32)(ax - half), a);     /* cmpw r0, r8 */',
                           '    if ((s32)(ax - half) > a)']),
                dict(line=53,
                     expect='    if ((s32)(ax + half) < a) /* add r0, r7, r5 ; cmpw r8, r0 ; bgt => a > x + half */',
                     text=['    tls_cr0_s32(cpu, a, (s32)(ax + half));     /* cmpw r8, r0 */',
                           '    if ((s32)(ax + half) < a)']),
                dict(line=55,
                     expect='    if ((s32)(ay - half) > ac) /* subf r0, r5, r4 ; cmpw r0, r3 ; bgt */',
                     text=['    tls_cr0_s32(cpu, (s32)(ay - half), (s32)ac);   /* cmpw r0, r3 */',
                           '    if ((s32)(ay - half) > ac)']),
                dict(line=57,
                     expect='    if ((s32)(ay + half) < ac) /* add r0, r4, r5 ; cmpw r3, r0 ; bgt => c > y + half */',
                     text=['    tls_cr0_s32(cpu, (s32)ac, (s32)(ay + half));   /* cmpw r3, r0 */',
                           '    if ((s32)(ay + half) < ac)'])]),

    # ---- 0x80069060: `cmplwi r6,0x7F` (alpha) and two `cmpw r10,r26` distance tests ----
    dict(pc=0x80069060, file='port/native/fn_80069060.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=95, expect='        if (mem_read8(cpu, pbase + 3u) < 0x7Fu) {',
                     text=['        const u32 a3 = mem_read8(cpu, pbase + 3u);   /* lbz r6, 0x3(r7) */',
                           '        tls_cr0_u32(cpu, a3, 0x7Fu);                 /* cmplwi r6, 0x7F */',
                           '        if (a3 < 0x7Fu) {']),
                dict(line=115,
                     expect='        if ((s32)dd < (s32)dc) {          /* cmpw r10, r26; bge -> signed less-than */',
                     text=['        tls_cr0_s32(cpu, (s32)dd, (s32)dc);   /* cmpw r10, r26 */',
                           '        if ((s32)dd < (s32)dc) {']),
                dict(line=124, expect='        if ((s32)de < (s32)min)           /* cmpw r10, r26; bge */',
                     text=['        tls_cr0_s32(cpu, (s32)de, (s32)min);   /* cmpw r10, r26 */',
                           '        if ((s32)de < (s32)min)'])]),

    # ---- 0x8009F448: the loop TEST is the compare (`cmplw r7, r0`), so restructure the while ----
    dict(pc=0x8009F448, file='port/native/fn_8009F448.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=55,
                     expect='    while (i < count) {                                   /* cmplw r7, r0; blt  */',
                     text=['    for (;;) {                                            /* cmplw r7, r0; blt  */',
                           '        tls_cr0_u32(cpu, i, count);',
                           '        if (!(i < count))',
                           '            break;'])]),

    # ---- 0x80232B98: list walk; the `while (node != 0)` TEST is `cmpwi r3,0` ----
    dict(pc=0x80232B98, file='port/native/fn_80232B98.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=31,
                     expect='    if (id == 0xFFFFFFFFu)                       /* cmpwi r5, -0x1 */',
                     text=['    tls_cr0_s32(cpu, (s32)id, -1);               /* cmpwi r5, -0x1 */',
                           '    if (id == 0xFFFFFFFFu)']),
                dict(line=35, expect='    while (node != 0u) {                         /* cmpwi r3, 0x0; bne */',
                     text=['    for (;;) {                                   /* cmpwi r3, 0x0; bne */',
                           '        tls_cr0_s32(cpu, (s32)node, 0);',
                           '        if (node == 0u)',
                           '            break;']),
                dict(line=36,
                     expect='        if (mem_read32(cpu, node + 0x24u) == key) {          /* cmplw r0, r4  */',
                     text=['        const u32 k2 = mem_read32(cpu, node + 0x24u);',
                           '        tls_cr0_u32(cpu, k2, key);                       /* cmplw r0, r4  */',
                           '        if (k2 == key) {']),
                dict(line=37,
                     expect='            if (mem_read32(cpu, node + 0x28u) == id)         /* cmpw  r0, r5  */',
                     text=['            const u32 i2 = mem_read32(cpu, node + 0x28u);',
                           '            tls_cr0_s32(cpu, (s32)i2, (s32)id);          /* cmpw  r0, r5  */',
                           '            if (i2 == id)']),
                dict(line=39,
                     expect='            if (id == 0xFFFFFFFEu)                           /* cmpwi r5, -0x2 */',
                     text=['            tls_cr0_s32(cpu, (s32)id, -2);                   /* cmpwi r5, -0x2 */',
                           '            if (id == 0xFFFFFFFEu)'])]),

    # ---- 0x80071088: the compares live in the two static equality helpers ----
    dict(pc=0x80071088, file='port/native/fn_80071088.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=37, expect='    return va == vb;',
                     text=['    tls_cr0_s32(cpu, (s32)va, (s32)vb);   /* cmpw r5, r0 (every pass) */',
                           '    return va == vb;']),
                dict(line=43, expect='    return va == vb;',
                     text=['    tls_cr0_u32(cpu, (u32)va, (u32)vb);   /* cmplw r5, r0 (lbz pair) */',
                           '    return va == vb;'])]),
]
