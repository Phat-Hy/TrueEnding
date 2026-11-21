"""nav_ab.py - compare TWO TLS_NAV runs that differ only in one arm (the same-binary A/B).

WHY THIS EXISTS (2026-11-21, twenty-second session): the corpus now holds a dozen `nav_*.log`
walks, and the comparisons that matter are always the same three questions:

  1. ARE THE TWO RUNS THE SAME RUN UP TO THE ARM?  Two arms of one binary must follow the same
     trajectory until the first event that the arm changes - for the cycle breaker's advance that
     is the second CYCLE (the first one arms a skirt in BOTH arms). A run that diverges earlier
     was not an A/B (a build moved the boot, a load moved the intro, the env differed), and this
     tool says the frame instead of leaving it to a reader's eye. `p8_drive22` vs `p8_drive25`
     diverged at f14 000 already and that is exactly what made drive25 inadmissible.
  2. WHAT THE ARM DID: legs (reached / CYCLE / TIMED OUT), cycle events, jams, arrivals.
  3. WHAT IT BOUGHT: path, net displacement, final distance, the closest approach to the last
     waypoint, and the furthest leg reached - the numbers a route claim has to carry.

Usage:
    python tools/nav_ab.py --a logs_ap/nav_cyc1.log --b logs_ap/nav_cyc2.log
    python tools/nav_ab.py --a A --b B --tsv logs_ap/nav_ab.tsv
"""
import argparse
import io
import math
import re
import sys

SAMPLE_RE = re.compile(r'^\[Nav\] f(?P<f>\d+) p=\((?P<x>[-0-9.]+),(?P<y>[-0-9.]+),(?P<z>[-0-9.]+)\) '
                       r'p2=\((?P<x2>[-0-9.]+),(?P<z2>[-0-9.]+)\) d=(?P<d>[-0-9.]+) err=(?P<err>[-0-9.]+) '
                       r'yaw=(?P<yaw>[-0-9.]+) (?:hd=(?P<hd>[-0-9.]+) )?lx=(?P<lx>[-0-9.]+) '
                       r'rx=(?P<rx>[-0-9.]+) mode=(?P<mode>\d+)'
                       r'(?: cor=(?P<cor>-?\d+) fc=(?P<fc>[-0-9.]+) fv=(?P<fv>\d+) rt=(?P<rt>[-0-9.]+))?'
                       r'(?: wp=(?P<wp>\d+)/(?P<wpn>\d+) t=\((?P<tx>[-0-9.]+),(?P<tz>[-0-9.]+)\) adv=(?P<adv>\d+))?')
ARM_RE = re.compile(r'^\[Nav\] cycle breaker: (?P<arm>.+)$')
WP_RE = re.compile(r'^\[Nav\] f(?P<f>\d+) WAYPOINT (?P<i>\d+)/(?P<n>\d+) (?P<why>[A-Za-z ]+?) at '
                   r'\((?P<x>[-0-9.]+),(?P<z>[-0-9.]+)\) d=(?P<d>[-0-9.]+) \(r=(?P<r>\d+), leg (?P<leg>\d+) frames\)')
CYC_RE = re.compile(r'^\[Nav\] f(?P<f>\d+) CYCLE (?P<n>\d+): back at \((?P<x>[-0-9.]+),(?P<z>[-0-9.]+)\)(?: - (?P<what>.+))?$')
WPLIST_RE = re.compile(r'^\[Nav\] waypoints: \d+ leg\(s\)(?P<rest>.*)$')
WPENT_RE = re.compile(r'(\d+):\(([-0-9.]+),([-0-9.]+)\) r(\d+)')
ARR_RE = re.compile(r'^\[Nav\] ARRIVED frame (?P<f>\d+)')
JAM_RE = re.compile(r'^\[Nav\] f(?P<f>\d+) (?:JAM |sweep FREED|sweep GAVE UP)')


class Run:
    def __init__(self, path):
        self.path = path
        self.samples = []      # (frame, x, z)
        self.arm = '(no cycle-breaker line - a binary before v7)'
        self.legs = []         # (frame, i, n, why, x, z, d, r, leg)
        self.cycles = []       # (frame, n, x, z, what)
        self.jams = []
        self.arrived = None
        self.final_t = None    # (x, z) of the last waypoint seen in the samples
        self.wp_list = []      # the route the run was armed with, from its own [Nav] waypoints line
        self.last_leg = None
        for line in io.open(path, encoding='utf-8', errors='replace'):
            s = line.strip()
            m = SAMPLE_RE.match(s)
            if m:
                g = m.groupdict()
                self.samples.append((int(g['f']), float(g['x']), float(g['z'])))
                if g['wp']:
                    self.last_leg = int(g['wp'])
                    self.final_t = (float(g['tx']), float(g['tz']))
                continue
            m = ARM_RE.match(s)
            if m:
                self.arm = m.group('arm')
                continue
            m = WP_RE.match(s)
            if m:
                g = m.groupdict()
                self.legs.append((int(g['f']), int(g['i']), int(g['n']), g['why'].strip(),
                                  float(g['x']), float(g['z']), float(g['d']), int(g['r']), int(g['leg'])))
                continue
            m = WPLIST_RE.match(s)
            if m:
                self.wp_list = [(float(e[1]), float(e[2])) for e in WPENT_RE.findall(m.group('rest'))]
                continue
            m = CYC_RE.match(s)
            if m:
                g = m.groupdict()
                self.cycles.append((int(g['f']), int(g['n']), float(g['x']), float(g['z']), (g['what'] or '').strip()))
                continue
            m = ARR_RE.match(s)
            if m:
                self.arrived = int(m.group('f'))
                continue
            if JAM_RE.match(s):
                self.jams.append(s)

    def at(self, frame):
        """Position at (or just before) a frame, from the 60-frame samples."""
        best = None
        for f, x, z in self.samples:
            if f <= frame:
                best = (f, x, z)
            else:
                break
        return best

    def walk(self):
        pts = [(x, z) for _, x, z in self.samples]
        if not pts:
            return dict(path=0.0, net=0.0, final=None, first=None)
        path = sum(math.dist(pts[i], pts[i + 1]) for i in range(len(pts) - 1))
        first, last = pts[0], pts[-1]
        net = math.dist(first, last)
        return dict(path=path, net=net, final=last, first=first)

    def closest_to(self, target):
        if not target or not self.samples:
            return None, None
        best = min(self.samples, key=lambda s: math.dist((s[1], s[2]), target))
        return math.dist((best[1], best[2]), target), best[0]


def first_divergence(a, b):
    """The first frame at which the two trajectories differ by more than 0.5 units."""
    bf = {f: (x, z) for f, x, z in b.samples}
    for f, x, z in a.samples:
        if f in bf:
            ox, oz = bf[f]
            if math.dist((x, z), (ox, oz)) > 0.5:
                return f, (x, z), (ox, oz)
    return None, None, None


def describe(r, target):
    w = r.walk()
    dist, dframe = r.closest_to(target)
    reached = [l for l in r.legs if l[3] == 'reached']
    cyc = [l for l in r.legs if l[3] == 'CYCLE']
    timed = [l for l in r.legs if l[3] == 'TIMED OUT']
    print(f'  arm        : {r.arm}')
    print(f'  samples    : {len(r.samples)} ({r.samples[0][0]}..{r.samples[-1][0]})' if r.samples else '  samples    : 0')
    if w['first']:
        print(f'  start      : ({w["first"][0]:.1f},{w["first"][1]:.1f})')
        print(f'  end        : ({w["final"][0]:.1f},{w["final"][1]:.1f})  path {w["path"]:.1f} u  net {w["net"]:.1f} u'
              f'  ({100.0 * w["net"] / w["path"] if w["path"] else 0:.1f}% of path)')
    print(f'  legs       : {len(reached)} reached, {len(cyc)} CYCLE, {len(timed)} TIMED OUT'
          + (f'  (furthest {max(l[1] for l in r.legs)}/{r.legs[0][2]})' if r.legs else ''))
    for l in r.legs:
        print(f'    f{l[0]:6d}  {l[1]}/{l[2]}  {l[3]:9s}  at ({l[4]:7.1f},{l[5]:8.1f})  d={l[6]:6.1f} r={l[7]:.0f} leg {l[8]}')
    print(f'  cycles     : {len(r.cycles)}')
    for c in r.cycles:
        print(f'    f{c[0]:6d}  CYCLE {c[1]} at ({c[2]:7.1f},{c[3]:8.1f})  {c[4]}')
    print(f'  jams       : {len(r.jams)}')
    if r.arrived:
        print(f'  ARRIVED    : frame {r.arrived}')
    if target and dist is not None:
        print(f'  closest to ({target[0]:.1f},{target[1]:.1f}): {dist:.1f} u at f{dframe}')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--a', required=True)
    ap.add_argument('--b', required=True)
    ap.add_argument('--tsv', default='')
    ap.add_argument('--target', default='')
    args = ap.parse_args()

    a, b = Run(args.a), Run(args.b)
    target = None
    if args.target:
        target = tuple(float(v) for v in args.target.split(','))
    elif a.wp_list:
        target = a.wp_list[-1]
    elif a.final_t:
        target = a.final_t

    print(f'A: {args.a}')
    describe(a, target)
    print(f'\nB: {args.b}')
    describe(b, target)

    f, pa, pb = first_divergence(a, b)
    print('\n--- the A/B ---')
    if f is None:
        print('  trajectories are IDENTICAL at every common sample (the arm changed nothing)')
    else:
        print(f'  first divergence: f{f}  A=({pa[0]:.1f},{pa[1]:.1f})  B=({pb[0]:.1f},{pb[1]:.1f})')
        first_cycle = min([c[0] for c in a.cycles], default=None)
        if first_cycle is not None and f < first_cycle:
            print(f'  WARNING: diverged at f{f}, BEFORE any CYCLE (first at f{first_cycle}) - '
                  'this is not a clean same-binary A/B')
    wa, wb = a.walk(), b.walk()
    sa = max([l[1] for l in a.legs], default=0)
    sb = max([l[1] for l in b.legs], default=0)
    da = a.closest_to(target)[0] if target else None
    db = b.closest_to(target)[0] if target else None
    print(f'  leg index   : A {sa}  B {sb}')
    print(f'  path        : A {wa["path"]:.1f}  B {wb["path"]:.1f}')
    print(f'  net         : A {wa["net"]:.1f}  B {wb["net"]:.1f}')
    if target:
        print(f'  closest     : A {da:.1f}  B {db:.1f}')
    if args.tsv:
        with io.open(args.tsv, 'w', encoding='utf-8') as fh:
            fh.write('metric\tA\tB\n')
            fh.write(f'leg_index\t{sa}\t{sb}\n')
            fh.write(f'path\t{wa["path"]:.2f}\t{wb["path"]:.2f}\n')
            fh.write(f'net\t{wa["net"]:.2f}\t{wb["net"]:.2f}\n')
            fh.write(f'cycles\t{len(a.cycles)}\t{len(b.cycles)}\n')
            fh.write(f'arrived\t{a.arrived}\t{b.arrived}\n')
            if target:
                fh.write(f'closest\t{da:.2f}\t{db:.2f}\n')
        print(f'  wrote {args.tsv}')


if __name__ == '__main__':
    sys.exit(main())
