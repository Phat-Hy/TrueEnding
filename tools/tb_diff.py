"""tb_diff.py - find the FIRST frame at which two runs of the SAME command differ.

WHY THIS EXISTS (2026-11-22, twenty-third session, dossier 5z 27cf).

`nav_r7`, `r8`, `r9` and `r10` were launched with the **identical command** and did not agree:
`r10` reproduced `r8` at all 500 `[Nav]` samples (same path 9 372.6, same net 551.8, same end
`(136.2,-564.5)`, same 31 jams, same closest 395.30 at the same frame), while `r9` split from that
pair at **f27 560** by 1.17 units with its `yaw`/`hd`/`fc` already different. So the project's walks
are *mostly* reproducible and occasionally not, and the thing that decides which route a run takes is
a single earlier event. `tools/nav_ab.py` finds the first differing *position*, but position is an
integrated quantity: by the time it reads 1.17 units apart, the cause is thousands of frames old.

The guest timebase is a much sharper oracle, because it is a **running sum of per-frame increments**:

    1 000 000  once per frame, in host_simulate_vblank()            (FIXED)
  +    62 500  per DRAIN STEP actually taken                       (VARIABLE: the loop breaks early
                                                                   when the guest is idle and no
                                                                   callback ran)
  +       200  per OSGetTime / __OSGetSystemTime call              (VARIABLE: guest control flow)
  +       100  per OSGetTick call                                  (VARIABLE: guest control flow)

so `tb` at frame N is a fingerprint of every guest decision taken up to N. Two runs that executed the
same work have the same `tb`; the first frame whose `tb` differs is the first frame they did not.
`TLS_TB_TRACE=1` prints that row -- and `d`, `steps`, `gt`, `gk` -- once per guest frame.

This tool therefore answers three questions in one pass:

  1. Is the instrument sound?  Every row must satisfy the identity above. A mismatch means something
     the runner does not know about moved the timebase, which is itself a finding.
  2. What differs FIRST?  Frame, field, and both values -- in a fixed order of causality (tb before
     steps before gt before blocks before pc), so the answer is the earliest cause, not a symptom.
  3. Was the pair even perturbed?  If every common row is identical, the two runs are the same run and
     the divergence being chased lies outside this pair; the tool says so instead of inventing one.

Usage:
    python tools/tb_diff.py --a logs_ap/nav_t1.log --b logs_ap/nav_t2.log
    python tools/tb_diff.py --a A --b B --tsv logs_ap/tb_diff.tsv
"""
import argparse
import io
import re
import sys

TB_RE = re.compile(
    r'^\[TB\] f=(?P<f>\d+) tb=(?P<tb>\d+) d=(?P<d>\d+) steps=(?P<steps>\d+) gt=(?P<gt>\d+) '
    r'gk=(?P<gk>\d+) blocks=(?P<blocks>\d+) pc=0x(?P<pc>[0-9A-Fa-f]+) lr=0x(?P<lr>[0-9A-Fa-f]+)')

# The order is the order of CAUSE, not of convenience: a differing `gt` explains a differing `d`,
# which explains a differing `tb`; a differing `pc` is where the guest already was, i.e. a symptom.
FIELDS = ('tb', 'steps', 'gt', 'gk', 'blocks', 'pc', 'lr')

BASE = 1000000
PER_STEP = 62500
PER_GETTIME = 200
PER_GETTICK = 100


def expected_delta(steps, gt, gk):
    return BASE + PER_STEP * steps + PER_GETTIME * gt + PER_GETTICK * gk


class Trace:
    def __init__(self, path):
        self.path = path
        self.rows = {}
        self.order = []
        self.bad = []          # (frame, d, expected) where the identity failed
        self.steps_hist = {}
        self.gt_hist = {}
        self.gk_hist = {}
        with io.open(path, encoding='utf-8', errors='replace') as fh:
            for line in fh:
                m = TB_RE.match(line.strip())
                if not m:
                    continue
                g = m.groupdict()
                f = int(g['f'])
                row = dict(tb=int(g['tb']), d=int(g['d']), steps=int(g['steps']), gt=int(g['gt']),
                           gk=int(g['gk']), blocks=int(g['blocks']), pc=int(g['pc'], 16),
                           lr=int(g['lr'], 16))
                self.rows[f] = row
                self.order.append(f)
                exp = expected_delta(row['steps'], row['gt'], row['gk'])
                if row['d'] != exp:
                    self.bad.append((f, row['d'], exp))
                self.steps_hist[row['steps']] = self.steps_hist.get(row['steps'], 0) + 1
                self.gt_hist[row['gt']] = self.gt_hist.get(row['gt'], 0) + 1
                self.gk_hist[row['gk']] = self.gk_hist.get(row['gk'], 0) + 1

    def span(self):
        return (self.order[0], self.order[-1]) if self.order else (None, None)


def hist_line(name, hist):
    keys = sorted(hist)
    shown = ', '.join(f'{k}:{hist[k]}' for k in keys[:12])
    if len(keys) > 12:
        shown += f', ... ({len(keys)} distinct)'
    return f'  {name:6s} {shown}'


def report(t):
    lo, hi = t.span()
    print(f'{t.path}')
    if not t.rows:
        print('  NO [TB] rows - the run was not armed with TLS_TB_TRACE=1 (or is not this binary).')
        return
    print(f'  frames   : {len(t.rows)} ({lo}..{hi})')
    print(f'  identity : ', end='')
    if t.bad:
        print(f'FAILED on {len(t.bad)} row(s) - something else moved the timebase:')
        for f, d, exp in t.bad[:5]:
            print(f'    f{f}: d={d} expected={exp} (off by {d - exp})')
    else:
        print(f'OK on all {len(t.rows)} rows (d = 1 000 000 + 62 500*steps + 200*gt + 100*gk)')
    print(hist_line('steps', t.steps_hist))
    print(hist_line('gt', t.gt_hist))
    print(hist_line('gk', t.gk_hist))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--a', required=True)
    ap.add_argument('--b', required=True)
    ap.add_argument('--tsv', default='')
    args = ap.parse_args()

    a, b = Trace(args.a), Trace(args.b)
    report(a)
    print()
    report(b)
    print('\n--- the pair ---')

    if not a.rows or not b.rows:
        print('  cannot compare: one side has no [TB] rows')
        return 2

    common = sorted(set(a.rows) & set(b.rows))
    if not common:
        print('  cannot compare: no common frames')
        return 2

    first_by_field = {}
    for f in common:
        ra, rb = a.rows[f], b.rows[f]
        for name in FIELDS:
            if name not in first_by_field and ra[name] != rb[name]:
                first_by_field[name] = f

    if not first_by_field:
        print(f'  IDENTICAL at all {len(common)} common [TB] rows: tb, steps, gt, gk, blocks, pc and lr.')
        print('  Two runs of one command took the same work decisions at every frame in this window, so')
        print('  this pair is not where the divergence lives - the walk pair is the same run.')
    else:
        earliest = min(first_by_field.values())
        print(f'  first frame with ANY difference: f{earliest}')
        for name in FIELDS:
            f = first_by_field.get(name)
            if f is None:
                print(f'    {name:6s} identical through f{common[-1]}')
            else:
                va, vb = a.rows[f][name], b.rows[f][name]
                fa = f'{va} (0x{va:08X})' if name in ('pc', 'lr') else str(va)
                fb = f'{vb} (0x{vb:08X})' if name in ('pc', 'lr') else str(vb)
                lead = ' <-- the cause' if f == earliest else ''
                print(f'    {name:6s} f{f:<7d} A={fa}  B={fb}{lead}')

        f = earliest
        ra, rb = a.rows[f], b.rows[f]
        print(f'\n  at f{f}:')
        print(f'    d      A={ra["d"]}  B={rb["d"]}  (difference {rb["d"] - ra["d"]:+d})')
        for name in ('steps', 'gt', 'gk'):
            if ra[name] != rb[name]:
                per = {'steps': PER_STEP, 'gt': PER_GETTIME, 'gk': PER_GETTICK}[name]
                print(f'    {name:6s} A={ra[name]}  B={rb[name]}  -> {per:+d} ticks each, '
                      f'accounts for {(rb[name] - ra[name]) * per:+d} of the delta difference')
        # tb itself must lag its own delta by exactly one frame's worth if the cause is a delta
        if ra['tb'] != rb['tb'] and ra['d'] == rb['d']:
            print('    NOTE: tb differs while d matches - the two accumulated sums parted earlier '
                  'than this frame, so look at the first d mismatch, not the first tb mismatch')

    if args.tsv:
        with io.open(args.tsv, 'w', encoding='utf-8') as fh:
            fh.write('field\tfirst_frame\n')
            for name in FIELDS:
                fh.write(f'{name}\t{first_by_field.get(name, "")}\n')
            fh.write(f'tb_rows_a\t{len(a.rows)}\n')
            fh.write(f'tb_rows_b\t{len(b.rows)}\n')
            fh.write(f'identity_mismatch_a\t{len(a.bad)}\n')
            fh.write(f'identity_mismatch_b\t{len(b.bad)}\n')
        print(f'\n  wrote {args.tsv}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
