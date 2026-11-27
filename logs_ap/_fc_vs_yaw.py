"""logs_ap/_fc_vs_yaw.py - ARE `fc` AND `yaw` INDEPENDENT COLUMNS, OR ONE MIRRORED? (2026-11-27, 5z 27cn 44)

§27cn 40 (rule lxxxiv) rests on "two 'facing' columns agreeing with each other is not evidence about the
walk: yaw 149.5 and affine 164.1 both said 'the passage' and he walked 233.0".  If `fc` is just the camera
yaw mirrored about a constant - `fc = c - yaw (mod 360)` - then the two columns are ONE instrument, the
"two agreeing columns" were never two, and 164.1 carries no information that 149.5 did not.

This reads every `[Nav]` row that carries both `yaw=` and `fc=` and reports the distribution of
`(fc + yaw) mod 360`: a tight cluster is a mirror; a wide spread is an independent column.

Usage: python logs_ap/_fc_vs_yaw.py [logs...]
"""
import glob
import math
import os
import re
import sys

ROW = re.compile(r"\[Nav\] f(\d+) .*?yaw=([-\d.]+).*?fc=([-\d.]+)")


def spread(vals):
    """Circular spread: the mean resultant length (1.0 = one direction, 0 = uniform)."""
    sx = sum(math.cos(math.radians(v)) for v in vals)
    sy = sum(math.sin(math.radians(v)) for v in vals)
    n = len(vals)
    return math.hypot(sx, sy) / n if n else 0.0, (math.degrees(math.atan2(sy, sx)) % 360.0)


paths = sys.argv[1:] or sorted(glob.glob(os.path.join("logs_ap", "nav_*.log")))
total = 0
allv = []
print("%-30s %7s %8s %8s %9s %9s" % ("log", "rows", "R", "mean", "p05", "p95"))
print("-" * 78)
for path in paths:
    vals = []
    for line in open(path, errors="replace"):
        m = ROW.search(line)
        if m:
            vals.append((float(m.group(2)) + float(m.group(3))) % 360.0)
    if len(vals) < 20:
        continue
    R, mean = spread(vals)
    s = sorted(vals)
    p05 = s[int(0.05 * (len(s) - 1))]
    p95 = s[int(0.95 * (len(s) - 1))]
    total += len(vals)
    allv.extend(vals)
    print("%-30s %7d %8.3f %8.1f %9.1f %9.1f" % (os.path.basename(path), len(vals), R, mean, p05, p95))

R, mean = spread(allv)
print("-" * 78)
print("ALL %d rows from %d logs: R = %.4f about %.1f deg (1.0 = every row on one value)" % (
    len(allv), sum(1 for p in paths if os.path.exists(p)), R, mean))

# The distribution, not just its first moment: a single tight mode is a mirror, two modes are two laws.
hist = [0] * 36
for v in allv:
    hist[int(v // 10) % 36] += 1
top = max(hist) or 1
print("\n(fc + yaw) mod 360, 10-degree bins:")
for i, n in enumerate(hist):
    if n:
        print("   %3d-%3d  %6d  %s" % (i * 10, i * 10 + 9, n, "#" * max(1, int(40.0 * n / top))))

# And the per-frame DERIVATIVE, which is what "the two columns agree" actually used: if fc's step is the
# negative of yaw's, the two rows are the same rotation in opposite sign conventions.
step_vals = []
for path in paths:
    prev = None
    for line in open(path, errors="replace"):
        m = ROW.search(line)
        if not m:
            continue
        y, c = float(m.group(2)), float(m.group(3))
        if prev is not None:
            dy = (y - prev[0] + 180.0) % 360.0 - 180.0
            dc = (c - prev[1] + 180.0) % 360.0 - 180.0
            if abs(dy) + abs(dc) > 0.2:
                step_vals.append((dc + dy + 180.0) % 360.0 - 180.0)
        prev = (y, c)
if step_vals:
    Rs, ms = spread([v % 360.0 for v in step_vals])
    n_small = sum(1 for v in step_vals if abs(v) < 5.0)
    print("\nper-frame step of (fc + yaw): %d steps, R = %.3f about %.1f deg, %d within +/-5 deg (%.1f %%)"
          % (len(step_vals), Rs, ms, n_small, 100.0 * n_small / len(step_vals)))
