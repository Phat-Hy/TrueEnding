"""nav_heading_check.py - which candidate signal is the character's HEADING?  (5z 27bp)

WHY THIS EXISTS. A corridor law must know which way the character is going. Recomp `[Nav]` rows carry
four candidates: `hd` (the 24-frame displacement heading), `yaw` (the camera's forward from the view
matrix), and `fc` (the heading of the Y rotation in quest 2624's manager affine at `0x816BC4C0+0xB8`,
whose other rows give the player's position). `hd` is a lagged estimate and `fc` looked like an exact
per-frame facing, so the question "is the manager affine the character?" is worth a number rather than
an argument.

THE METHOD. Walk the log's own samples, keep the pairs 60 frames apart whose displacement is at least
`--min-units`, and compare each candidate against the direction the character actually MOVED. The
candidate set for the affine is its four 90-degree row options (`fc`, `fc+90`, `fc+180`, `fc-90`),
because which row is "forward" is a convention, not a measurement; a candidate that is a row-
convention away from the truth is still usable (add the offset), so the honest test is the BEST of the
four, not just `fc`.

OUTPUT: mean/median absolute error per candidate, and how many samples are within a threshold. This is
what produced 27bp's verdict - the affine's best row is 73.7 deg off the measured displacement while
`hd` is 7.8, so the affine is the marker/bone transform 27an found and NOT the walker's heading.

Usage:
    python tools/nav_heading_check.py --log logs_ap/nav_drive12.log
    python tools/nav_heading_check.py --log logs_ap/nav_drive11.log --min-units 10 --samples
"""
import argparse
import io
import math
import re
import statistics

ROW_RE = re.compile(r'^\[Nav\] f(?P<f>\d+) p=\((?P<x>[-0-9.]+),[-0-9.]+,(?P<z>[-0-9.]+)\).*?'
                    r'yaw=(?P<yaw>[-0-9.]+) (?:hd=(?P<hd>[-0-9.]+) )?.*?'
                    r'cor=(?P<cor>-?\d+) fc=(?P<fc>[-0-9.]+)')
OBS_RE = re.compile(r'^\[Nav\] f(?P<f>\d+) p=\((?P<x>[-0-9.]+),[-0-9.]+,(?P<z>[-0-9.]+)\).*?'
                    r'yaw=(?P<yaw>[-0-9.]+) observe')


def wrap(a):
    while a > 180.0:
        a -= 360.0
    while a < -180.0:
        a += 360.0
    return a


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--log', required=True)
    ap.add_argument('--min-units', type=float, default=8.0,
                    help='displacement per sample interval required to count a sample')
    ap.add_argument('--interval', type=int, default=60, help='frames between samples to compare')
    ap.add_argument('--samples', action='store_true', help='print every compared sample')
    args = ap.parse_args()

    rows = []
    for line in io.open(args.log, encoding='utf-8', errors='replace'):
        m = ROW_RE.match(line.strip())
        if m:
            g = m.groupdict()
            rows.append((int(g['f']), float(g['x']), float(g['z']), float(g['yaw']),
                         float(g['hd']) if g['hd'] else None, float(g['fc'])))
    if len(rows) < 2:
        print('no [Nav] rows with the corridor columns in %s (a run made before 2026-11-20 has no fc=)'
              % args.log)
        return 2

    offs = (0, 90, 180, -90)
    errs = {('fc%+d' % k) if k else 'fc': [] for k in offs}
    err_hd, err_yaw = [], []
    n = 0
    if args.samples:
        print('%-7s %7s %7s %7s %7s' % ('frame', 'units', 'disp', 'fc', 'hd'))
    for a, b in zip(rows, rows[1:]):
        if b[0] - a[0] != args.interval:
            continue
        dx, dz = b[1] - a[1], b[2] - a[2]
        units = math.hypot(dx, dz)
        if units < args.min_units:
            continue
        disp = math.degrees(math.atan2(dx, dz))
        n += 1
        for k in offs:
            errs[('fc%+d' % k) if k else 'fc'].append(abs(wrap(b[5] + k - disp)))
        err_yaw.append(abs(wrap(b[3] - disp)))
        if b[4] is not None:
            err_hd.append(abs(wrap(b[4] - disp)))
        if args.samples:
            print('%-7d %7.1f %7.1f %7.1f %7s'
                  % (b[0], units, disp, b[5], '-' if b[4] is None else '%7.1f' % b[4]))

    def report(name, v):
        if not v:
            print('%-7s no samples' % name)
            return
        print('%-7s mean %6.1f  median %6.1f  within 30: %2d/%d  within 15: %2d/%d'
              % (name, sum(v) / len(v), statistics.median(v),
                 sum(1 for x in v if x < 30), len(v), sum(1 for x in v if x < 15), len(v)))

    print('\n%s: %d sample(s), %d-frame intervals, >= %.0f units of displacement'
          % (args.log, n, args.interval, args.min_units))
    print('candidates from quest 2624\'s manager affine (the four row conventions):')
    for k in offs:
        report(('fc%+d' % k) if k else 'fc', errs[('fc%+d' % k) if k else 'fc'])
    print('reference candidates:')
    report('hd', err_hd)
    report('yaw', err_yaw)
    best = min(errs.items(), key=lambda kv: sum(kv[1]) / max(1, len(kv[1])))
    print('\nVERDICT: the best affine row is %s at %.1f deg mean; hd is at %.1f deg mean.'
          % (best[0], sum(best[1]) / max(1, len(best[1])),
             sum(err_hd) / max(1, len(err_hd)) if err_hd else float('nan')))
    if err_hd and sum(best[1]) / max(1, len(best[1])) > 2.0 * (sum(err_hd) / len(err_hd)):
        print('         -> the manager affine is NOT the character\'s heading; close the law on hd.')
    else:
        print('         -> the affine tracks the displacement: it may be used as a per-frame heading.')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
