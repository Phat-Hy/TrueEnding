#!/usr/bin/env python3
"""port_fix_lfs_ps1.py - apply the emitter's `lfs` -> ps1 rule to bodies that predate it.

5c.46 AP-DS (this session). THE DEFECT. A single-precision load writes BOTH halves of an fpr on
Gekko: the core models that as `fpr[d] = value; ps1[d] = value;` (cpu.c `write_single_result`), and
the RECOMPILED CHUNK inlines exactly those two assignments for every `lfs`/`lfsu`/`lfsx`/`lfsux`
(tools/DolRecomp/src/backend/emitter.c, `emit_fload`). The native-piece emitter learned the same rule
in AP-DM (tools/port_emit_pieces.py) after the register comparison found `atn_Model_drawMeshNode`
leaving ps1[11] at 0 where the oracle held 3FEC3C3C40000000.

But a body already on disk is not re-emitted by fixing the emitter, so every body written BEFORE
AP-DM still performs only the `fpr` half. The 1 719-row manifest's register check (TLS_NATIVE_REGS=1,
3 520 frames) reports 169 rows whose register file disagrees at the hand-over, and 137 of them -
4 033 670 of the 7 728 379 disagreeing calls - differ FIRST in a ps1 register: the stale-half class,
found by exactly the instrument this tool exists to clear.

WHAT THIS DOES. For every body line of the emitter's own D-form/update form

    cpu->fpr[N] = (f64)tls_ldf32(cpu, <ea>);   /* lfs fN,off(base) */

it inserts the line the emitter emits today, immediately after it:

    cpu->ps1[N] = cpu->fpr[N];   /* lfs writes the paired-single half too */

and nothing else. Four properties make that safe to do as a text pass rather than a re-emit:

  1. It only matches lines whose COMMENT is an `lfs*` instruction AND whose right-hand side is the
     emitter's exact spelling - a hand-written body that folded the load into a local (e.g.
     `const f32 az = tls_ldf32(...)`) is NOT touched, because there the fold, not the ps1 half, is
     the divergence (and copying a stale fpr into ps1 would be a new bug, not a fix).
  2. It is idempotent: a line whose next line already writes ps1[N] is left alone.
  3. It cannot change a store: ps1 is only read by `ps_*` arithmetic and `psq_st`, and the value it
     now holds is the one the ORACLE's own chunk put there.
  4. The ordering is the emitter's, so the diff is a pure insertion and reviewable line by line.

Usage:
    python tools/port_fix_lfs_ps1.py            # report only (exit 1 if any line would change)
    python tools/port_fix_lfs_ps1.py --write    # rewrite the bodies in place
"""
import argparse
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BODY_DIR = os.path.join(ROOT, 'port', 'native')

# The emitter's exact emitted form: `cpu->fpr[N] = (f64)tls_ldf32(cpu, <something>);   /* lfs ... */`
LINE = re.compile(
    r'^(?P<indent>\s*)cpu->fpr\[(?P<reg>\d+)\] = \(f64\)tls_ldf32\(cpu, .*\);'
    r'\s*/\* (?P<op>lfs[u]?[x]?) [^*]*\*/\s*$'
)
PS1_TAIL = 'cpu->ps1[%s] = cpu->fpr[%s];   /* %s writes the paired-single half too */'


def scan(path):
    """Return [(lineno, reg, op)] for every emitted lfs line missing its ps1 write."""
    with open(path, 'r', encoding='utf-8', newline='') as f:
        lines = f.read().split('\n')
    out = []
    for i, line in enumerate(lines):
        m = LINE.match(line)
        if not m:
            continue
        reg, op = m.group('reg'), m.group('op')
        nxt = lines[i + 1] if i + 1 < len(lines) else ''
        if 'ps1[%s]' % reg in nxt:
            continue
        out.append((i + 1, int(reg), op))
    return out


def fix(path):
    with open(path, 'r', encoding='utf-8', newline='') as f:
        text = f.read()
    lines = text.split('\n')
    out = []
    added = 0
    for i, line in enumerate(lines):
        out.append(line)
        m = LINE.match(line)
        if not m:
            continue
        reg, op = m.group('reg'), m.group('op')
        nxt = lines[i + 1] if i + 1 < len(lines) else ''
        if 'ps1[%s]' % reg in nxt:
            continue
        out.append('%s%s' % (m.group('indent'), PS1_TAIL % (reg, reg, op)))
        added += 1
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
            for lineno, reg, op in hits[:3]:
                print('%s:%d  %s ps1[%d]' % (name, lineno, op, reg))
    verb = 'inserted' if args.write else 'would insert'
    print('%s %d ps1 write(s) in %d body file(s) of %d' % (verb, total, touched, len(files)))
    if not args.write and total:
        sys.exit(1)


if __name__ == '__main__':
    main()
