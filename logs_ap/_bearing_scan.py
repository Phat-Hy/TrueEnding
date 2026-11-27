"""logs_ap/_bearing_scan.py - WHERE DOES THE DISPLACEMENT EVER GO 142? (2026-11-27, 5z 27cn 43)

§27cn 40 settled that `hd` is an OUTCOME, not a facing. But the outcome's DISTRIBUTION still says something:
if a 142-deg displacement happens all over the field, then drive6's 142 is not the special fact and the
"arrival state" is not about the bearing; if it happens only in one region, that region is the state's
address. This scans every `[Nav]` log for the LONGEST run of consecutive samples whose `hd` is within
`--tol` deg of `--bearing` (mod 360), and reports it with the positions it spans.

Usage: python logs_ap/_bearing_scan.py [--bearing 142.1] [--tol 15] [--minrun 2]
"""
import glob
import math
import os
import re
import sys

PASSAGE = (186.0, -585.0)
CORRIDOR = (250.0, -642.0)
ROW = re.compile(r"\[Nav\] f(\d+) p=\(([-\d.]+),[-\d.]+,([-\d.]+)\).*?hd=([-\d.]+)")

args = sys.argv[1:]
bearing, tol, minrun = 142.1, 15.0, 2
moved_min = 0.2
for i, a in enumerate(args):
    if a == "--bearing" and i + 1 < len(args):
        bearing = float(args[i + 1])
    if a == "--tol" and i + 1 < len(args):
        tol = float(args[i + 1])
    if a == "--minrun" and i + 1 < len(args):
        minrun = int(args[i + 1])
    if a == "--moved" and i + 1 < len(args):
        moved_min = float(args[i + 1])


def angdiff(a, b):
    return abs((a - b + 180.0) % 360.0 - 180.0)


rows = []
for path in sorted(glob.glob(os.path.join("logs_ap", "nav_*.log"))):
    fr = {}
    for line in open(path, errors="replace"):
        m = ROW.search(line)
        if m:
            fr[int(m.group(1))] = (float(m.group(2)), float(m.group(3)), float(m.group(4)))
    if fr:
        rows.append((path, fr))

print("bearing %g +/- %g deg, runs >= %d samples, %d logs" % (bearing, tol, minrun, len(rows)))
print()
out = []
for path, fr in rows:
    fs = sorted(fr)

    def moving(f):
        """`hd` is a 24-frame displacement estimate, so on a FROZEN character it keeps its last value and a
        long run of it is a stale read, not a walk (§27cn 43's addendum). Require displacement EITHER into
        or out of the sample: requiring only the step INTO it drops a genuine run whose first sample
        happens to follow a static one (leg9's 34 u walk at 143 deg)."""
        step_in = step_out = 0.0
        if f in prev:
            step_in = math.hypot(fr[f][0] - fr[prev[f]][0], fr[f][1] - fr[prev[f]][1])
        if f in nxt:
            step_out = math.hypot(fr[nxt[f]][0] - fr[f][0], fr[nxt[f]][1] - fr[f][1])
        return max(step_in, step_out) >= moved_min

    prev = {f: fs[i - 1] for i, f in enumerate(fs) if i > 0}
    nxt = {f: fs[i + 1] for i, f in enumerate(fs) if i + 1 < len(fs)}
    best = None
    run = []
    for f in fs:
        if angdiff(fr[f][2], bearing) <= tol and moving(f):
            run.append(f)
            continue
        if len(run) >= minrun:
            span = run[-1] - run[0]
            if best is None or span > best[0]:
                best = (span, run[0], run[-1], len(run))
        run = []
    if len(run) >= minrun:
        span = run[-1] - run[0]
        if best is None or span > best[0]:
            best = (span, run[0], run[-1], len(run))
    if best:
        span, f0, f1, n = best
        x0, z0, _ = fr[f0]
        x1, z1, _ = fr[f1]
        out.append((span, n, os.path.basename(path), f0, f1, (x0, z0), (x1, z1)))

out.sort(reverse=True)
print("%-28s %6s %5s %8s %8s %26s %10s" % (
    "log", "span", "n", "from f", "to f", "position span", "d(passage)"))
print("-" * 104)
for span, n, name, f0, f1, a, b in out[:30]:
    mid = ((a[0] + b[0]) / 2.0, (a[1] + b[1]) / 2.0)
    print("%-28s %6d %5d %8d %8d (%7.1f,%8.1f)->(%7.1f,%8.1f) %10.1f" % (
        name, span, n, f0, f1, a[0], a[1], b[0], b[1],
        math.hypot(mid[0] - PASSAGE[0], mid[1] - PASSAGE[1])))

print()
print("logs with any run >= %d samples at %g +/- %g: %d of %d"
      % (minrun, bearing, tol, len(out), len(rows)))
long_runs = [o for o in out if o[0] >= 300]
print("logs with a run of >= 300 frames: %d" % len(long_runs))
for span, n, name, f0, f1, a, b in long_runs[:12]:
    print("   %-28s %4d frames f%d..f%d  (%.0f,%.0f)->(%.0f,%.0f)"
          % (name, span, f0, f1, a[0], a[1], b[0], b[1]))
