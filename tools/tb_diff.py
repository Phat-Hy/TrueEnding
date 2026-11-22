"""tb_diff.py - find the FIRST frame at which two runs of the SAME command differ.

WHY THIS EXISTS (2026-11-22, twenty-third session, dossier 5z 27cf/27cg).

`nav_r7`, `r8`, `r9` and `r10` were launched with the **identical command** and did not agree:
`r10` reproduced `r8` at all 500 `[Nav]` samples, while `r9` split from that pair at **f27 560** by
1.17 units. `tools/nav_ab.py` finds the first differing *position*, but position is an integrated
quantity: by the time it reads 1.17 units apart, the cause is thousands of frames old.

Two sharper oracles, both printed once per guest frame by `TLS_TB_TRACE=1`:

  1. THE TIMEBASE `tb` -- a running sum of per-frame increments,
         1 000 000 (vblank, fixed) + 62 500 per drain step + 200 per OSGetTime + 100 per OSGetTick,
     so `tb` at frame N fingerprints every guest decision up to N. In this workload `steps` is
     always 4 and `gk` always 0, so `d = 1 250 000 + 200*gt` and `gt` is the only live term.
     MEASURED (5z 27cf): `tb` moves only **two frames after** the block-budget cut does, so it is a
     SYMPTOM - which is why it must never be read as the cause.

  2. THE STATE `st`/`en` -- a 64-bit FNV-1a hash of the guest's whole ARCHITECTURAL state (GPRs,
     FPRs, paired-single halves, pc/lr/ctr/cr/xer/fpscr/msr/srr/dar/dsisr/ear/hid2, sr, gqr),
     taken as the frame is entered (`st`) and as it is left (`en`), with `timebase` deliberately
     EXCLUDED. This is the sharp one: `pc`/`lr` are 2 registers of ~100, so a pair can differ in real
     state for many frames while the frame-end PC happens to coincide.

The report is therefore ordered by CAUSE, and the headline is the first frame whose ENTERING STATE
differs - because that frame's predecessor is where the divergence actually happened.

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
    r'gk=(?P<gk>\d+) blocks=(?P<blocks>\d+) pc=0x(?P<pc>[0-9A-Fa-f]+) lr=0x(?P<lr>[0-9A-Fa-f]+)'
    r'(?: st=(?P<st>[0-9A-Fa-f]+) en=(?P<en>[0-9A-Fa-f]+))?')

# Order of CAUSE. `st` leads because the state a frame is entered with is the previous frame's
# outcome: the first frame whose `st` differs localises the origin to its predecessor. `tb` and `d`
# follow `pc` because 27cf measured them as downstream of the cut.
FIELDS = ('st', 'pc', 'lr', 'tb', 'steps', 'gt', 'gk', 'blocks', 'en')

BASE = 1000000
PER_STEP = 62500
PER_GETTIME = 200
PER_GETTICK = 100

HEX_FIELDS = ('pc', 'lr', 'st', 'en')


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
        self.has_state = False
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
                if g['st']:
                    row['st'] = int(g['st'], 16)
                    row['en'] = int(g['en'], 16)
                    self.has_state = True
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
    print('  identity : ', end='')
    if t.bad:
        print(f'FAILED on {len(t.bad)} row(s) - something else moved the timebase:')
        for f, d, exp in t.bad[:5]:
            print(f'    f{f}: d={d} expected={exp} (off by {d - exp})')
    else:
        print(f'OK on all {len(t.rows)} rows (d = 1 000 000 + 62 500*steps + 200*gt + 100*gk)')
    print(f'  state    : {"st/en present" if t.has_state else "absent (a binary before 5z 27cg)"}')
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

    # Drop st/en from the comparison when either log predates the state fingerprint, so the tool
    # still works on 5z 27cf-era logs instead of reporting a phantom difference at frame 0.
    fields = tuple(f for f in FIELDS if not (f in ('st', 'en') and not (a.has_state and b.has_state)))

    common = sorted(set(a.rows) & set(b.rows))
    if not common:
        print('  cannot compare: no common frames')
        return 2

    first_by_field = {}
    for f in common:
        ra, rb = a.rows[f], b.rows[f]
        for name in fields:
            if name not in first_by_field and ra[name] != rb[name]:
                first_by_field[name] = f

    if not first_by_field:
        print(f'  IDENTICAL at all {len(common)} common [TB] rows'
              + (' (including the full state hash).' if a.has_state and b.has_state else '.'))
        print('  Two runs of one command took the same decisions at every frame in this window, so this')
        print('  pair is not where a divergence lives - the two runs are the same run.')
    else:
        # The headline: the first frame entered in a different state. Its predecessor is the origin.
        origin = first_by_field.get('st')
        if origin is not None:
            print(f'  FIRST STATE DIFFERENCE: entering f{origin}'
                  f'  (so the divergence happened DURING f{origin - 1})')
        earliest = min(first_by_field.values())
        print(f'  first frame with ANY difference: f{earliest}')
        for name in fields:
            f = first_by_field.get(name)
            if f is None:
                print(f'    {name:6s} identical through f{common[-1]}')
            else:
                va, vb = a.rows[f][name], b.rows[f][name]
                if name in HEX_FIELDS:
                    width = 16 if name in ('st', 'en') else 8
                    fa = f'0x{va:0{width}X}'
                    fb = f'0x{vb:0{width}X}'
                else:
                    fa, fb = str(va), str(vb)
                lead = ' <-- the cause' if f == earliest else ''
                print(f'    {name:6s} f{f:<7d} A={fa}  B={fb}{lead}')

        if 'st' in first_by_field:
            f = first_by_field['st'] - 1
            if f in a.rows and f in b.rows:
                ra, rb = a.rows[f], b.rows[f]
                same = all(ra[k] == rb[k] for k in fields if k != 'en')
                print(f'\n  the last frame entered identically is f{f}:'
                      f' {"every tracked field matches" if same else "some field already differs"}')
                print(f'    f{f} A: pc=0x{ra["pc"]:08X} tb={ra["tb"]} en=0x{ra.get("en", 0):016X}')
                print(f'    f{f} B: pc=0x{rb["pc"]:08X} tb={rb["tb"]} en=0x{rb.get("en", 0):016X}')

    if args.tsv:
        with io.open(args.tsv, 'w', encoding='utf-8') as fh:
            fh.write('field\tfirst_frame\n')
            for name in fields:
                fh.write(f'{name}\t{first_by_field.get(name, "")}\n')
            fh.write(f'tb_rows_a\t{len(a.rows)}\n')
            fh.write(f'tb_rows_b\t{len(b.rows)}\n')
            fh.write(f'identity_mismatch_a\t{len(a.bad)}\n')
            fh.write(f'identity_mismatch_b\t{len(b.bad)}\n')
        print(f'\n  wrote {args.tsv}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
