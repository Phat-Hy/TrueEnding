"""logs_ap/_line_scan.py - IS DRIVE6'S APPROACH LINE THE VARIABLE? (2026-11-27, 5z 27cn 43)

The arm this session designed hands the recorded law back at `(160.1,-551.1)` - the first frame at which
the straight walk out of the release crosses drive6's own approach line (through `(163.6,-555.8)` at
`142.1 deg`), 0.13 u off it, with the passage at `142.6 deg` from there.  Before spending a run on that,
ask the corpus the same question the mouth scan asked about the point: **has any log ever been ON that
line?**  If many have, and none of them walked 142, then the line is not the arrival state either and the
arm is predicted to fail - which is a measurement, not a guess.

For every log this prints the frame closest to the LINE, the signed perpendicular offset (which side of
the line it is on), the 60-frame displacement into it and out of it, and the distance to the passage.

Usage: python logs_ap/_line_scan.py [max_offset] [--frame x,z] [--bearing deg]
"""
import glob
import math
import os
import re
import sys

FRAME = (163.6, -555.8)
BEARING = 142.1
PASSAGE = (186.0, -585.0)

ROW = re.compile(r"\[Nav\] f(\d+) p=\(([-\d.]+),[-\d.]+,([-\d.]+)\)")

args = [a for a in sys.argv[1:] if not a.startswith("--") and a.lstrip("-").replace(".", "").isdigit()]
max_off = float(args[0]) if args else 1.5
for i, a in enumerate(sys.argv):
    if a == "--frame" and i + 1 < len(sys.argv):
        FRAME = tuple(float(v) for v in sys.argv[i + 1].split(","))
    if a == "--bearing" and i + 1 < len(sys.argv):
        BEARING = float(sys.argv[i + 1])

UX = math.sin(math.radians(BEARING))
UZ = math.cos(math.radians(BEARING))
NX = UZ   # the line's normal
NZ = -UX

rows_by_log = {}
for path in sorted(glob.glob(os.path.join("logs_ap", "nav_*.log"))):
    frames = {}
    for line in open(path, errors="replace"):
        m = ROW.search(line)
        if m:
            frames[int(m.group(1))] = (float(m.group(2)), float(m.group(3)))
    if frames:
        rows_by_log[path] = frames


def disp60(frames, f0, f1):
    if f0 not in frames or f1 not in frames:
        return None
    dx = frames[f1][0] - frames[f0][0]
    dz = frames[f1][1] - frames[f0][1]
    step = math.hypot(dx, dz)
    if step < 0.05:
        return (float("nan"), step)
    b = math.degrees(math.atan2(dx, dz))
    if b < 0:
        b += 360.0
    return (b, step)


print("line through (%g,%g) at %g deg   %d logs   offset <= %g u" % (FRAME[0], FRAME[1], BEARING,
                                                                     len(rows_by_log), max_off))
print()
out = []
for path, frames in rows_by_log.items():
    best = None
    for f, (x, z) in frames.items():
        dx, dz = x - FRAME[0], z - FRAME[1]
        off = dx * NX + dz * NZ
        if best is None or abs(off) < abs(best[1]):
            best = (f, off)
    if best and abs(best[1]) <= max_off:
        out.append((abs(best[1]), best[1], best[0], path, frames))
out.sort()

print("%-30s %7s %7s %8s %26s %10s %26s" % (
    "log", "|off|", "signed", "at f", "60f displacement into it", "d(passage)", "60f displacement OUT of it"))
print("-" * 130)
for a, off, f, path, frames in out:
    ein = disp60(frames, f - 60, f)
    eout = disp60(frames, f, f + 60)
    x, z = frames[f]
    dp = math.hypot(x - PASSAGE[0], z - PASSAGE[1])
    fmt = lambda e: "(no rows)" if e is None else "%6.1f deg (%4.1f u)" % e
    print("%-30s %7.2f %+7.2f %8d %26s %10.1f %26s" % (
        os.path.basename(path), a, off, f, fmt(ein), dp, fmt(eout)))

print()
n142 = sum(1 for a, off, f, path, frames in out
           if (disp60(frames, f, f + 60) or (None,))[0] is not None
           and abs(((disp60(frames, f, f + 60)[0] - 142.1 + 180) % 360) - 180) <= 30)
print("logs on the line (<= %g u) whose NEXT 60 frames walk within 30 deg of 142.1: %d of %d"
      % (max_off, n142, len(out)))
