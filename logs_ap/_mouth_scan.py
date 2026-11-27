"""logs_ap/_mouth_scan.py - IS THE MOUTH A PLACE, OR IS drive6 THE ONLY VISITOR? (2026-11-27, 5z 27cn 43)

§27cn 40-42 leave the passage unreachable from the wall arm: from `(166.1,-546.5)` the law's lateral
gives 53.1 and the straight forward gives 233.0, while drive6 produced 142.1 at `(163.6,-555.8)`.  The
rail's OWN leg 3 is `(163,-556) r10`, so the character passes within 10 u of that point every run and
the leg advances there - which is exactly where the direction question would be decided.

This scans every `[Nav]` log for frames inside a radius of that MOUTH and, for each, reports the closest
frame, the displacement over the 60 frames leading into it, and the bearing FROM it to the passage.  A
log that ever produced drive6's ~142 at the mouth would be a second instance of the working approach.

Usage: python logs_ap/_mouth_scan.py [radius] [--point x,z]
"""
import glob
import math
import os
import re
import sys

MOUTH = (163.0, -556.0)
PASSAGE = (186.0, -585.0)
ROW = re.compile(r"\[Nav\] f(\d+) p=\(([-\d.]+),[-\d.]+,([-\d.]+)\)")

args = [a for a in sys.argv[1:] if not a.startswith("--")]
radius = float(args[0]) if args else 6.0
if "--point" in sys.argv:
    i = sys.argv.index("--point")
    MOUTH = tuple(float(v) for v in sys.argv[i + 1].split(","))

rows_by_log = {}
for path in sorted(glob.glob(os.path.join("logs_ap", "nav_*.log"))):
    frames = {}
    for line in open(path, errors="replace"):
        m = ROW.search(line)
        if m:
            frames[int(m.group(1))] = (float(m.group(2)), float(m.group(3)))
    if frames:
        rows_by_log[path] = frames

print("mouth (%g,%g) r=%g   %d logs with rows" % (MOUTH[0], MOUTH[1], radius, len(rows_by_log)))
print()
hits = []
for path, frames in rows_by_log.items():
    best = min((math.hypot(frames[f][0] - MOUTH[0], frames[f][1] - MOUTH[1]), f) for f in frames)
    if best[0] <= radius:
        hits.append((best[0], best[1], path, frames))
hits.sort()

print("%-30s %8s %8s %26s %24s %26s" % ("log", "closest", "at f", "60f displacement into it",
                                        "bearing mouth->passage", "60f displacement OUT of it"))
print("-" * 130)
for d, f, path, frames in hits:
    def disp60(f0, f1):
        if f0 not in frames or f1 not in frames:
            return "(no rows)"
        dx = frames[f1][0] - frames[f0][0]
        dz = frames[f1][1] - frames[f0][1]
        step = math.hypot(dx, dz)
        b = math.degrees(math.atan2(dx, dz))
        if b < 0:
            b += 360.0
        return "%6.1f deg (%5.1f u, %4.1f u/f)" % (b, step, step / 60.0)
    bp = math.degrees(math.atan2(PASSAGE[0] - frames[f][0], PASSAGE[1] - frames[f][1]))
    if bp < 0:
        bp += 360.0
    print("%-30s %8.1f %8d %26s %24.1f %26s" % (
        os.path.basename(path), d, f, disp60(f - 60, f), bp, disp60(f, f + 60)))

print()
for r in (3.0, 4.0, 5.0, 6.0, 8.0, 10.0):
    n = 0
    for frames in rows_by_log.values():
        if any(math.hypot(x - MOUTH[0], z - MOUTH[1]) <= r for x, z in frames.values()):
            n += 1
    print("logs that ever came within %4.1f u of the mouth: %3d of %d" % (r, n, len(rows_by_log)))
