"""logs_ap/_d6_cmp.py - WHERE DOES A DRAW PART FROM drive6? (2026-11-27, 5z 27cn 44)

§27cn 23/24 replayed drive6's script on two other binaries and both diverged from drive6 at **f15 880** by
1.9-2.1 u.  This compares a draw's `[Nav]` series with drive6's own log: the common frames, the first gap
past 0.5 u, the worst gap, and a grid.

Usage: python logs_ap/_d6_cmp.py logs_ap/nav_mdraw1.log [reference] [thresh]
"""
import math
import re
import sys

ROW = re.compile(r"\[Nav\] f(\d+) p=\(([-\d.]+),[-\d.]+,([-\d.]+)\)")


def load(path):
    d = {}
    for line in open(path, errors="replace"):
        m = ROW.search(line)
        if m:
            d[int(m.group(1))] = (float(m.group(2)), float(m.group(3)))
    return d


arm = sys.argv[1] if len(sys.argv) > 1 else "logs_ap/nav_mdraw1.log"
ref = sys.argv[2] if len(sys.argv) > 2 else "logs_ap/nav_drive6.log"
thresh = float(sys.argv[3]) if len(sys.argv) > 3 else 0.5

a = load(ref)
b = load(arm)
common = sorted(set(a) & set(b))
print("reference %s: %d rows\narm       %s: %d rows\ncommon frames: %d"
      % (ref, len(a), arm, len(b), len(common)))
if not common:
    sys.exit(0)
worst, wf = 0.0, None
first = None
for f in common:
    g = math.hypot(a[f][0] - b[f][0], a[f][1] - b[f][1])
    if g > worst:
        worst, wf = g, f
    if first is None and g > thresh:
        first = (f, g)
print("first gap > %.1f u: %s" % (thresh, ("f%d, %.2f u" % first) if first else "none"))
print("worst gap %.2f u at f%s" % (worst, wf))
print()
grid = [f for f in common if f % 500 == 0][:30]
for f in grid:
    g = math.hypot(a[f][0] - b[f][0], a[f][1] - b[f][1])
    print("  f%-6d ref (%7.1f,%8.1f)   arm (%7.1f,%8.1f)   gap %5.2f" % (
        f, a[f][0], a[f][1], b[f][0], b[f][1], g))
