"""THE PER-ROW LEDGER DIFF (5c.46 AP-EN).

`[NativeLedger]` prints one line per probed pc: `probe= early= charged= blocks=`. Comparing two gate
logs row by row is the decisive attribution instrument the handover keeps reaching for, and every
session so far has re-written the same twenty lines of regex to do it. This is that instrument:

    python docs/apdz_tools/ledger_diff.py <old.log[.a1]> <new.log[.a1]> [--frames]

It prints

  * the charge total of each side and the delta (which must equal the delta of the `[NativeCharge]`
    line to the digit - the tool reads that line too and cross-checks it),
  * the rows that APPEARED and DISAPPEARED (a row that stops dispatching is a timeline move),
  * every pre-existing row whose probe/charged/blocks changed, with the per-row delta,
  * with `--frames`, the `[Runner] Frame` table diff: the sampled frame block total on both sides,
    the delta, and the frames whose block count differs. The total is the tie-breaker between a pure
    attribution change and a timeline move; the per-frame list is the sharper form (AP-EL: one row's
    schedule shift lands on exactly one sampled frame and moves the content hash).

Exit code is 0 when there is no delta at all (identical ledgers and frame table), 1 otherwise, so it
can gate a batch from a script.
"""
import re
import sys
import argparse

LEDGER = re.compile(r'^\[NativeLedger\]\s+0x([0-9A-Fa-f]{8})\s+probe=(\d+)\s+early=(\d+)\s+'
                    r'charged=(\d+)\s+blocks=(-?\d+)')
TOTAL = re.compile(r'^\[NativeLedger\]\s+(\d+)\s+pc\(s\) probed,\s+(\d+)\s+probe\(s\),\s+'
                   r'(-?\d+)\s+block\(s\)')
CHARGE = re.compile(r'^\[NativeCharge\]\s+(-?\d+)\s+block\(s\) over\s+(\d+)')
FRAME = re.compile(r'^\[Runner\] Frame (\d+) \((\d+) blks\)')


def read(path):
    led, total, charge, frames = {}, None, None, {}
    with open(path, encoding='utf-8', errors='replace') as fh:
        for line in fh:
            m = LEDGER.match(line)
            if m:
                led[int(m.group(1), 16)] = tuple(int(m.group(i)) for i in (2, 3, 4, 5))
                continue
            m = TOTAL.match(line)
            if m:
                total = (int(m.group(1)), int(m.group(2)), int(m.group(3)))
                continue
            m = CHARGE.match(line)
            if m:
                charge = (int(m.group(1)), int(m.group(2)))
                continue
            m = FRAME.match(line)
            if m:
                frames[int(m.group(1))] = int(m.group(2))
    return led, total, charge, frames


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('old')
    ap.add_argument('new')
    ap.add_argument('--frames', action='store_true', help='also diff the sampled frame block table')
    ap.add_argument('--changed-only', action='store_true')
    a = ap.parse_args()

    la, ta, ca, fa = read(a.old)
    lb, tb, cb, fb = read(a.new)
    print('old: %s' % a.old)
    print('new: %s' % a.new)
    print('  [NativeLedger] %s  ->  %s' % (ta, tb))
    print('  [NativeCharge] %s  ->  %s' % (ca, cb))
    sa = sum(v[3] for v in la.values())
    sb = sum(v[3] for v in lb.values())
    print('  summed per-row blocks: %d -> %d (%+d)' % (sa, sb, sb - sa))
    if ca and cb:
        print('  charge delta %+d ; per-row delta %+d ; %s'
              % (cb[0] - ca[0], sb - sa,
                 'CONSISTENT' if (cb[0] - ca[0]) == (sb - sa) else 'MISMATCH - one of the two '
                 'log lines is not the accounting it claims to be'))
    if ca and cb and (cb[0] - ca[0]) != (sb - sa):
        print('  charge line: %+d ; summed rows: %+d' % (cb[0] - ca[0], sb - sa))

    new = sorted(set(lb) - set(la))
    gone = sorted(set(la) - set(lb))
    changed = [(p, la[p], lb[p]) for p in sorted(set(la) & set(lb)) if la[p] != lb[p]]
    print('  rows: %d -> %d ; %d APPEARED, %d DISAPPEARED, %d pre-existing CHANGED'
          % (len(la), len(lb), len(new), len(gone), len(changed)))
    for p in new:
        print('    NEW    0x%08X probe=%d early=%d charged=%d blocks=%d' % ((p,) + lb[p]))
    for p in gone:
        print('    GONE   0x%08X probe=%d early=%d charged=%d blocks=%d' % ((p,) + la[p]))
    for p, x, y in changed:
        print('    CHG    0x%08X probe %d%+d charged %d%+d blocks %d%+d'
              % (p, x[0], y[0] - x[0], x[2], y[2] - x[2], x[3], y[3] - x[3]))
    if not a.changed_only:
        print('  (unchanged rows: %d)' % (len(la) - len(changed) - len(gone)))

    if a.frames:
        keys = sorted(set(fa) & set(fb))
        sa2 = sum(fa[k] for k in keys)
        sb2 = sum(fb[k] for k in keys)
        print('  [Runner] Frame table: %d sampled frame(s) on both sides' % len(keys))
        print('    block total %d -> %d (%+d)' % (sa2, sb2, sb2 - sa2))
        diffs = [k for k in keys if fa[k] != fb[k]]
        print('    frames whose block count differs: %d' % len(diffs))
        for k in diffs:
            print('      frame %d: %d -> %d (%+d)' % (k, fa[k], fb[k], fb[k] - fa[k]))
    return 0 if not new and not gone and not changed and (
        not a.frames or sum(fa[k] for k in set(fa) & set(fb)) == sum(fb[k] for k in set(fa) & set(fb))) else 1


if __name__ == '__main__':
    sys.exit(main())
