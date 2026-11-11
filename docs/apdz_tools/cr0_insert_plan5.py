"""The lazy-CR0 CORRECTION plan (5c.46 AP-ET), written after the new leaf-CR instrument measured two of
the batch's own writes as WRONG. Both are the instrument's work, not a reading of the code:

  0x80695AD0  the three `cmpwi` are BRANCHLESS (three fields written, then three `bclr` tests), so a
              write placed before each `if` leaves CR6/CR7 stale on the early-return paths. Measured:
              1 417 of 27 115 calls, native 0x28000482 vs oracle 0x28000488 (CR7 EQ vs LT).
  0x80072914  the selector ladder must STOP at the first compare that matched; the first version kept
              writing later compares. Measured: 52 661 of 52 661 calls disagreed.
"""
PLAN = [
    dict(pc=0x80695AD0, file='port/native/fn_80695AD0.c',
         edits=[
             # one comment + the three unconditional writes replace the first conditional write
             dict(line=20,
                  expect='    tls_cr0_s32(cpu, (s32)x, 0);      /* cmpwi r5, 0 */',
                  text=['    /* The guest writes ALL THREE fields before any test (three cmps, then three',
                        '     * `bclr` EQ tests) - a placement before each `if` leaves CR6/CR7 stale on an',
                        '     * early return, which the leaf-CR instrument measured (AP-ET). */',
                        '    tls_cr0_s32(cpu, (s32)x, 0);      /* cmpwi r5, 0 */',
                        '    tls_crn_s32(cpu, 6, (s32)y, 0);   /* cmpwi cr6, r6, 0 */',
                        '    tls_crn_s32(cpu, 7, (s32)z, 0);   /* cmpwi cr7, r7, 0 */']),
             dict(line=24, expect='    tls_crn_s32(cpu, 6, (s32)y, 0);   /* cmpwi cr6, r6, 0 */',
                  text=[]),
             dict(line=28, expect='    tls_crn_s32(cpu, 7, (s32)z, 0);   /* cmpwi cr7, r7, 0 */',
                  text=[])]),

    dict(pc=0x80072914, file='port/native/fn_80072914.c',
         edits=[dict(line=112, expect='    for (u32 k = 1u; k <= 5u; k++)',
                     text=['    for (u32 k = 1u; k <= 5u; k++) {',
                           '        if (selector == k - 1u)',
                           '            break;                    /* the previous compare matched: the ladder stops */']),
                dict(line=113, expect='        if (selector != k - 1u)',
                     text=['        tls_cr0_s32(cpu, (s32)selector, (s32)k); }']),
                dict(line=114, expect='            tls_cr0_s32(cpu, (s32)selector, (s32)k);',
                     text=[])]),
]
