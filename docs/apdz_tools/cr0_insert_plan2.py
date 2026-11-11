"""The lazy-CR0 insertion plan, batch 2 (5c.46 AP-ET).

Same contract as batch 1: exact line anchors, no pattern search. New shapes here:

  * `cmpwi cr6/cr7, ...` (0x80695AD0) write CR field 6/7, not CR0 -> tls_crn_s32.
  * an `else if` whose condition the guest computes with a compare cannot hold a statement, so the
    write is sequenced with the comma operator inside the condition: `else if ((write, test))`. The
    write then executes exactly when the condition is evaluated, which is the compare's position.
  * an `A && B` whose operands are two separate compares cannot share one write either: both are
    expanded to nested `if`s so each write runs only where the guest evaluates it (a final CR taken
    from a compare the guest never reached would be a worse defect than the missing write).
  * a loop TEST that is itself the compare is restructured to `for (;;) { write; if (!(test)) break; }`.
"""
PLAN = [
    # ---- 0x800C258C: `lwz r0,0xcc(r3) ; cmpwi r0,0 ; beq` (the +0xCC gate) ----
    dict(pc=0x800C258C, file='port/native/fn_800C258C.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=67,
                     expect='    if (mem_read32(cpu, self + 0xCCu) == 0u)            /* lwz r0, 0xcc(r3) ; cmpwi ; beq */',
                     text=['    const u32 gate = mem_read32(cpu, self + 0xCCu);    /* lwz r0, 0xcc(r3) */',
                           '    tls_cr0_s32(cpu, (s32)gate, 0);                     /* cmpwi r0, 0 ; beq */',
                           '    if (gate == 0u)'])]),

    # ---- 0x80618290: `cmpwi r4, 1 ; bne` on the `which` argument ----
    dict(pc=0x80618290, file='port/native/fn_80618290.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=21, expect='    u32 v = mem_read32(cpu, src + 0x0u);',
                     text=['    tls_cr0_s32(cpu, (s32)which, 1);   /* cmpwi r4, 1 */',
                           '    u32 v = mem_read32(cpu, src + 0x0u);'])]),

    # ---- 0x80695AD0: CR0, CR6 and CR7 - three different fields ----
    dict(pc=0x80695AD0, file='port/native/fn_80695AD0.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=19, expect='    if (x != 0u) {',
                     text=['    tls_cr0_s32(cpu, (s32)x, 0);      /* cmpwi r5, 0 */',
                           '    if (x != 0u) {']),
                dict(line=22, expect='    if (y != 0u) {',
                     text=['    tls_crn_s32(cpu, 6, (s32)y, 0);   /* cmpwi cr6, r6, 0 */',
                           '    if (y != 0u) {']),
                dict(line=25, expect='    if (z != 0u) {',
                     text=['    tls_crn_s32(cpu, 7, (s32)z, 0);   /* cmpwi cr7, r7, 0 */',
                           '    if (z != 0u) {'])]),

    # ---- 0x80237B20: `cmpwi r6,0` head, `cmpwi r5,0` flag (an ELSE IF), `cmpwi r0,0` next ----
    dict(pc=0x80237B20, file='port/native/fn_80237B20.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=46, expect='    if (head == 0u) {                                    /* cmpwi r6, 0x0; bne */',
                     text=['    tls_cr0_s32(cpu, (s32)head, 0);                    /* cmpwi r6, 0x0; bne */',
                           '    if (head == 0u) {']),
                dict(line=50, expect='    } else if (flag == 0u) {                             /* cmpwi r5, 0x0; bne */',
                     text=['    } else if ((tls_cr0_s32(cpu, (s32)flag, 0), flag == 0u)) {   /* cmpwi r5, 0x0; bne */']),
                dict(line=59, expect='            if (next == 0u)                              /* cmpwi r0, 0x0; bne */',
                     text=['            tls_cr0_s32(cpu, (s32)next, 0);             /* cmpwi r0, 0x0; bne */',
                           '            if (next == 0u)'])]),

    # ---- 0x80233158: list walk whose TEST is `cmpwi r3,0`, plus a three-compare match ----
    dict(pc=0x80233158, file='port/native/fn_80233158.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=34,
                     expect='    while (node != 0u) { /* cmpwi r3, 0 ; bne (test at the bottom, same thing) */',
                     text=['    for (;;) {          /* cmpwi r3, 0 ; bne (test at the bottom, same thing) */',
                           '        tls_cr0_s32(cpu, (s32)node, 0);',
                           '        if (node == 0u)',
                           '            break;']),
                dict(line=35,
                     expect='        if (mem_read32(cpu, node + 0x24u) == id /* cmplw: unsigned */',
                     text=['        const u32 kk = mem_read32(cpu, node + 0x24u);',
                           '        tls_cr0_u32(cpu, kk, id);          /* cmplw r0, r4 */',
                           '        if (kk == id']),
                dict(line=36,
                     expect='            && ((s32)mem_read32(cpu, node + 0x28u) == (s32)sub_id || (s32)sub_id == -2)) {',
                     text=['            ) {',
                           '            const u32 ss = mem_read32(cpu, node + 0x28u);',
                           '            tls_cr0_s32(cpu, (s32)ss, (s32)sub_id);   /* cmpw r0, r5 */',
                           '            int hit = ((s32)ss == (s32)sub_id);',
                           '            if (!hit) {',
                           '                tls_cr0_s32(cpu, (s32)sub_id, -2);    /* cmpwi r5, -0x2 */',
                           '                hit = ((s32)sub_id == -2);',
                           '            }',
                           '            if (hit) {']),
                # the extra `if (kk == id)` block opened above needs its own closing brace
                dict(line=45, expect='        }',
                     text=['            }',
                           '        }'])]),

    # ---- 0x8023329C: `cmplwi r0,0` (ctr) and `cmpwi r6,0` (the tail operator) ----
    dict(pc=0x8023329C, file='port/native/fn_8023329C.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=102, expect='    if (ctr != 0u) {                                        /* cmplwi r0, 0x0 ; ble */',
                     text=['    tls_cr0_u32(cpu, ctr, 0u);                             /* cmplwi r0, 0x0 ; ble */',
                           '    if (ctr != 0u) {']),
                dict(line=139, expect='    if (r6arg != 0u)                                    /* cmpwi r6, 0x0 ; beq */',
                     text=['    tls_cr0_s32(cpu, (s32)r6arg, 0);                   /* cmpwi r6, 0x0 ; beq */',
                           '    if (r6arg != 0u)'])]),

    # ---- 0x8046F834: binary search; the while test, the key compare, and two `&&` compares ----
    dict(pc=0x8046F834, file='port/native/fn_8046F834.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=48, expect='    while (lo <= hi) {                                 /* cmpw r7, r8; ble */',
                     text=['    for (;;) {                                         /* cmpw r7, r8; ble */',
                           '        tls_cr0_s32(cpu, lo, hi);',
                           '        if (!(lo <= hi))',
                           '            break;']),
                dict(line=57, expect='        if (key > v) {                                  /* cmplw r5, r0; ble */',
                     text=['        tls_cr0_u32(cpu, key, v);                       /* cmplw r5, r0; ble */',
                           '        if (key > v) {']),
                dict(line=62,
                     expect='            if (mem_read32(cpu, node + 0x58u) != 0u &&  /* lwz r0,0x58; cmpwi 0 */',
                     text=['            const u32 q1 = mem_read32(cpu, node + 0x58u);',
                           '            tls_cr0_s32(cpu, (s32)q1, 0);               /* cmpwi r0, 0 */',
                           '            if (q1 != 0u) {',
                           '                const u32 q2 = mem_read32(cpu, node + 0x4Cu);',
                           '                tls_cr0_s32(cpu, (s32)q2, 0);           /* cmpwi r0, 0 */',
                           '                if (q2 == 0u)',
                           '                    return 0u;']),
                dict(line=63,
                     expect='                mem_read32(cpu, node + 0x4Cu) == 0u)    /* lwz r0,0x4c; cmpwi 0 */',
                     text=['            }',
                           '            /* lwz r0,0x4c; cmpwi 0 falls inside the `if (q1 != 0)` above */']),
                dict(line=64, expect='                return 0u;                              /* li r3, 0x0       */',
                     text=['            /* li r3, 0x0 was the `return 0u` above */'])]),

    # ---- 0x801F04FC: `cmpwi r0,0` (n) and `cmpw r4,r0` (key vs the table word) ----
    dict(pc=0x801F04FC, file='port/native/fn_801F04FC.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=41, expect='    if (n <= 0)                                         /* cmpwi r0, 0x0 ; blelr */',
                     text=['    tls_cr0_s32(cpu, n, 0);                             /* cmpwi r0, 0x0 ; blelr */',
                           '    if (n <= 0)']),
                dict(line=49,
                     expect='        if (mem_read32(cpu, base + r5) == key) {        /* lwzx r0, r6, r5 ; cmpw r4, r0 */',
                     text=['        const u32 kv = mem_read32(cpu, base + r5);',
                           '        tls_cr0_s32(cpu, (s32)key, (s32)kv);            /* cmpw r4, r0 */',
                           '        if (kv == key) {'])]),

    # ---- 0x8020F71C: `cmpwi r0,0` (n) and `cmpw r4,r0` (id vs the record word) ----
    dict(pc=0x8020F71C, file='port/native/fn_8020F71C.c', include='#include "tls_native_cr.h"',
         include_after='#include "cpu/cpu.h"',
         edits=[dict(line=27, expect='    if (n <= 0)                               /* cmpwi r0, 0 ; ble */',
                     text=['    tls_cr0_s32(cpu, n, 0);                   /* cmpwi r0, 0 ; ble */',
                           '    if (n <= 0)']),
                dict(line=34, expect='        if ((s32)mem_read32(cpu, base + off) == (s32)id)',
                     text=['        const u32 kv = mem_read32(cpu, base + off);',
                           '        tls_cr0_s32(cpu, (s32)id, (s32)kv);   /* cmpw r4, r0 */',
                           '        if ((s32)kv == (s32)id)'])]),
]
