#!/usr/bin/env python3
"""port_fix_sraw_srawi_ca.py - apply the `sraw`/`srawi` -> XER[CA] rule to bodies that predate it.

5c.46 AP-DV (this session). THE DEFECT, measured on one row and then found to be a table gap.

PowerPC's `srawi`/`sraw` SET XER[CA]: CA is the OR of the bits shifted out of a negative value -
exactly `(value & 0x80000000) && ((value << (32 - sh)) != 0)`, which is what the CORE models and what
the RECOMPILED CHUNK inlines (tools/DolRecomp/src/backend/emitter.c, PPC_OP_SRAW/PPC_OP_SRAWI -
note that it does so for the PLAIN form too, not only the record form).

The native-piece table (tools/port_emit_pieces.py) wrote CA for the RECORD form only ('srawi.' /
'sraw.', whose branch even carries the comment "The record form also writes CA (xer bit 29), which a
following subfe/addze reads") and emitted the PLAIN form as a bare C shift. So every body written
from a plain `srawi`/`sraw` leaves the guest's CA at whatever the last `adde`/`subfe`/`addic` put
there, and the next `addze` in the SAME block adds the wrong carry.

How it was found. Row 0x800ABDA8 (a 1 308-call continuation) disagreed on every call in r4, and r4 is
`or r4,r23,r23` where `addze r23,r0` follows `srawi r0,r31,3`. The new TLS_NATIVE_REGDIF dump showed
ONLY r4 and r23 differing - r31 equal (0x280), XER equal at the boundary, guard 0 - so the shift was
right and the carry was not: 0x280>>3 = 0x50 with CA=1 gives the body 0x51, where the chunk's `srawi`
had already cleared CA from the value's sign and the chunk's `addze` produced 0x50. A boundary XER
comparison cannot see this defect, because `addze` writes CA back to the same value it consumed.

WHAT THIS DOES. For every body line of the table's own PLAIN forms

    cpu->gpr[D] = (u32)((s32)cpu->gpr[A] >> Nu);   /* srawi rD, rA, N */

and

    { u32 sh = cpu->gpr[B] & 63u; cpu->gpr[D] = (sh > 31u) ? ((u32)((s32)cpu->gpr[A] >> 31))
        : (u32)((s32)cpu->gpr[A] >> sh); }   /* sraw rD, rA, rB */

it rewrites the line into the CORE's own shape (a block that computes the result AND writes CA), and
nothing else. Four properties make that safe as a text pass rather than a re-emit:

  1. It matches the table's exact spelling including the trailing instruction comment, so a
     hand-written body that folds the shift into an expression (e.g. `const s32 mid = (lo + hi) >> 1;`
     or a comment ABOUT an srawi) is NOT touched - there the fold, not the CA, is the divergence.
  2. It is idempotent: the rewritten form carries a `/* srawi ... */` comment that the pattern no
     longer matches (it is a multi-line block), and `sraw_marks` skips a line already followed by the
     CA write.
  3. It cannot change a result register: the shift is the same expression; only XER gains the write
     the instruction performs.
  4. The record forms (`srawi.`, `sraw.`) are ALREADY correct in the table and are not matched.

Usage:
    python tools/port_fix_sraw_srawi_ca.py            # report only (exit 1 if any line would change)
    python tools/port_fix_sraw_srawi_ca.py --write    # rewrite the bodies in place
"""
import argparse
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BODY_DIR = os.path.join(ROOT, 'port', 'native')

# The table's plain srawi form. The trailing comment must name srawi WITHOUT the record dot.
SRAWI = re.compile(
    r'^(?P<indent>[ \t]*)cpu->gpr\[(?P<d>\d+)\] = \(u32\)\(\(s32\)cpu->gpr\[(?P<a>\d+)\] >> '
    r'(?P<sh>\d+)u\);   /\* srawi r(?P=d\d*)[^*]*\*/\s*$'.replace('(?P=d\\d*)', '')
)

# The table's plain sraw form (all on one line).
SRAW = re.compile(
    r'^(?P<indent>[ \t]*)\{ u32 sh = cpu->gpr\[(?P<b>\d+)\] & 63u; '
    r'cpu->gpr\[(?P<d>\d+)\] = \(sh > 31u\) \? \(\(u32\)\(\(s32\)cpu->gpr\[(?P<a>\d+)\] >> 31\)\) '
    r': \(u32\)\(\(s32\)cpu->gpr\[(?P=a)\] >> sh\); \}   /\* sraw [^*]*\*/\s*$'
)

CA_LINE = ('cpu->xer = (cpu->xer & ~0x20000000u) |\n'
           '             (((value & 0x80000000u) && ((value << (32u - %s)) != 0)) ? 0x20000000u : 0u); }')


def scan(path):
    """Return [(lineno, kind, dst, src)] for every table-form plain shift missing its CA write."""
    with open(path, 'r', encoding='utf-8', newline='') as f:
        lines = f.read().split('\n')
    out = []
    for i, line in enumerate(lines):
        m = SRAWI.match(line)
        nxt = lines[i + 1] if i + 1 < len(lines) else ''
        if m and 'xer' not in line and 'xer' not in nxt:
            out.append((i + 1, 'srawi', m.group('d'), m.group('a')))
            continue
        m = SRAW.match(line)
        nxt = lines[i + 1] if i + 1 < len(lines) else ''
        if m and 'xer' not in line and 'xer' not in nxt:
            out.append((i + 1, 'sraw', m.group('d'), m.group('a')))
    return out


def fix(path):
    with open(path, 'r', encoding='utf-8', newline='') as f:
        lines = f.read().split('\n')
    out = []
    added = 0
    for i, line in enumerate(lines):
        m = SRAWI.match(line)
        nxt = lines[i + 1] if i + 1 < len(lines) else ''
        if m and 'xer' not in line and 'xer' not in nxt:
            ind, d, a, sh = m.group('indent'), m.group('d'), m.group('a'), m.group('sh')
            out.append('%s{ u32 value = cpu->gpr[%s];' % (ind, a))
            out.append('%s  cpu->gpr[%s] = (u32)((s32)value >> %su);' % (ind, d, sh))
            out.append('%s  ' % ind + CA_LINE % sh + '   /* srawi r%s, r%s, %s */'
                       % (d, a, sh))
            added += 1
            continue
        m = SRAW.match(line)
        if m and 'xer' not in line and 'xer' not in nxt:
            ind, d, a, b = m.group('indent'), m.group('d'), m.group('a'), m.group('b')
            out.append('%s{ u32 sh = cpu->gpr[%s] & 63u; u32 value = cpu->gpr[%s]; bool ca = false;'
                       % (ind, b, a))
            out.append('%s  if (sh > 31u) { cpu->gpr[%s] = (value & 0x80000000u) ? 0xFFFFFFFFu : 0u;'
                       ' ca = (value & 0x80000000u) != 0; }' % (ind, d))
            out.append('%s  else { cpu->gpr[%s] = (u32)((s32)value >> sh);'
                       ' ca = sh == 0u ? false : ((value & 0x80000000u) &&'
                       ' ((value << (32u - sh)) != 0)); }' % (ind, d))
            out.append('%s  cpu->xer = (cpu->xer & ~0x20000000u) | (ca ? 0x20000000u : 0u); }'
                       '   /* sraw r%s, r%s, r%s */' % (ind, d, a, b))
            added += 1
            continue
        out.append(line)
    if added:
        with open(path, 'w', encoding='utf-8', newline='') as f:
            f.write('\n'.join(out))
    return added


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--write', action='store_true')
    ap.add_argument('--dir', default=BODY_DIR)
    args = ap.parse_args()

    files = sorted(f for f in os.listdir(args.dir) if f.endswith('.c'))
    total = 0
    touched = 0
    for name in files:
        path = os.path.join(args.dir, name)
        hits = scan(path)
        if not hits:
            continue
        touched += 1
        total += len(hits)
        if args.write:
            n = fix(path)
            assert n == len(hits), (name, n, len(hits))
        else:
            for lineno, kind, d, a in hits[:3]:
                print('%s:%d  %s r%s,r%s' % (name, lineno, kind, d, a))
    verb = 'rewrote' if args.write else 'would rewrite'
    print('%s %d plain sraw/srawi line(s) in %d body file(s) of %d' % (verb, total, touched, len(files)))
    if not args.write and total:
        sys.exit(1)


if __name__ == '__main__':
    main()
