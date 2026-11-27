"""logs_ap/_handback_tally.py - WHAT DOES A WALK FROM THE HAND-BACK POINT ACTUALLY DO? (2026-11-27, 5z 27cn 43)

`_line_scan.py` found the point, `_mouth_scan.py` counted the visitors; this one answers the arm's own
question for the WHOLE corpus at once: of every log that has a frame within `radius` of `(160.1,-551.1)`
(the coordinate `RELEASE_STRAIGHT=12` would hand the law back at), what displacement do the NEXT 60
frames take?  If the answer is only 53 / 233, the point is not the arrival state and the arm is dead
before it is run.

Usage: python logs_ap/_handback_tally.py [radius] [--point x,z]
"""
import glob
import math
import os
import re
import sys

POINT = (160.1, -551.1)
args = [a for a in sys.argv[1:] if not a.startswith("--") and a.lstrip("-").replace(".", "").isdigit()]
if "--point" in sys.argv:
    POINT = tuple(float(v) for v in sys.argv[sys.argv.index("--point") + 1].split(","))
radius = float(args[0]) if args else 4.0

ROW = re.compile(r"\[Nav\] f(\d+) p=\(([-\d.]+),[-\d.]+,([-\d.]+)\)")

logs = 0
near = []
for path in sorted(glob.glob(os.path.join("logs_ap", "nav_*.log"))):
    fr = {}
    for line in open(path, errors="replace"):
        m = ROW.search(line)
        if m:
            fr[int(m.group(1))] = (float(m.group(2)), float(m.group(3)))
    if not fr:
        continue
    logs += 1
    d, f = min((math.hypot(fr[k][0] - POINT[0], fr[k][1] - POINT[1]), k) for k in fr)

    def disp(f0, f1):
        if f0 not in fr or f1 not in fr:
            return None, 0.0
        dx = fr[f1][0] - fr[f0][0]
        dz = fr[f1][1] - fr[f0][1]
        s = math.hypot(dx, dz)
        if s < 0.05:
            return None, s
        return (math.degrees(math.atan2(dx, dz)) + 360.0) % 360.0, s

    if d <= radius:
        b, s = disp(f, f + 60)
        near.append((d, os.path.basename(path), f, b, s))

print("point (%g,%g)   %d logs with rows   %d within %g u"
      % (POINT[0], POINT[1], logs, len(near), radius))
buck = {}
for d, n, f, b, s in near:
    k = "no movement" if b is None else "%d deg" % (round(b / 30.0) * 30 % 360)
    buck[k] = buck.get(k, 0) + 1
print("\nnext-60-frame displacement, bucketed to 30 deg:")
for k, v in sorted(buck.items(), key=lambda kv: -kv[1]):
    print("   %-12s %d" % (k, v))
print("\nthe closest visitors:")
for d, n, f, b, s in sorted(near)[:10]:
    print("   %-26s %.2f u at f%-6d exit %s"
          % (n, d, f, ("%6.1f deg (%5.1f u)" % (b, s)) if b is not None else "no movement"))
