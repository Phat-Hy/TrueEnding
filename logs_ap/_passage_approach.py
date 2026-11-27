"""logs_ap/_passage_approach.py - WHICH WAY IN? (2026-11-27, 5z 27cn 39)

The five wall-end arms (§27cn 34-38) all project onto ONE axis through `(166,-546)`: `hd` is 53.1 going
up-channel to the ANCHOR `(189.9,-528.6)` and -126.9 going down it to the POCKET `(136.2,-564.5)`, and the
PASSAGE `(186,-585)` is 105 deg off that axis. So the next experiment is a PLACE, not a stick - and the
cheapest question about a place is whether the corpus has ever been there.

This scans every `[Nav]` log in `logs_ap/` for frames inside a radius of the passage, and for each log
reports the CLOSEST frame, the DISPLACEMENT bearing over the 60 frames that led into it (the same 24-frame
`hd` estimator the law uses, but taken over 60 frames to smooth the jitter), and whether the run ever got
inside the rail's own leg-4 radius (15). A log with no row inside the radius is reported as never.

Usage: python logs_ap/_passage_approach.py [radius]
"""
import glob
import math
import os
import re
import sys

PASSAGE = (186.0, -585.0)
ROW = re.compile(r"\[Nav\] f(\d+) p=\(([-\d.]+),[-\d.]+,([-\d.]+)\).*?"
                 r"d=([-\d.]+) err=([-\d.]+).*?hd=([-\d.]+)")

radius = float(sys.argv[1]) if len(sys.argv) > 1 else 20.0

rows = []
for path in sorted(glob.glob(os.path.join("logs_ap", "nav_*.log"))):
    frames = {}
    for line in open(path, errors="replace"):
        m = ROW.search(line)
        if m:
            frames[int(m.group(1))] = (float(m.group(2)), float(m.group(3)), float(m.group(6)))
    if not frames:
        continue
    near = [(math.hypot(frames[f][0] - PASSAGE[0], frames[f][1] - PASSAGE[1]), f)
            for f in frames]
    best_d, best_f = min(near)
    if best_d > radius:
        continue
    rows.append((best_d, best_f, path, frames))

rows.sort()
print("%-30s %8s %8s %7s %22s %22s" % ("log", "closest", "at f", "step", "approach bearing", "from -> to"))
print("-" * 104)
AXIS = 53.1   # the channel axis §27cn 19 fitted (+52.3 / 232.3); the same LINE, so angles are mod 180
for d, f, path, frames in rows:
    f0 = f - 60
    if f0 in frames:
        dx = frames[f][0] - frames[f0][0]
        dz = frames[f][1] - frames[f0][1]
        step = math.hypot(dx, dz)
        # the game's own heading convention: atan2(dx,dz), the same one the [Nav] hd column reports
        bearing = math.degrees(math.atan2(dx, dz))
        if bearing < 0:
            bearing += 360.0
        off = abs((bearing - AXIS) % 180.0)
        if off > 90.0:
            off = 180.0 - off
        approach = "%6.1f deg (%5.1f u, %4.1f off axis)" % (bearing, step, off)
        frm = "(%7.1f,%8.1f) -> (%7.1f,%8.1f)" % (frames[f0][0], frames[f0][1],
                                                  frames[f][0], frames[f][1])
    else:
        approach = "no row f-60"
        frm = ""
    print("%-30s %8.1f %8d %7s %22s %22s" % (os.path.basename(path), d, f, "", approach, frm))

print()
# THE DENOMINATOR IS PART OF THE MEASUREMENT (2026-11-27, 5z 27cn 43). This used to divide by the number of
# `nav_*.log` FILES, and 105 of the 340 files carry no `[Nav] p=` row at all (old tools, killed runs), so the
# "4 of 338" this line printed overstated the corpus by ~44 %. Count the logs that can answer the question.
all_files = sorted(glob.glob(os.path.join("logs_ap", "nav_*.log")))
with_rows = [p for p in all_files if any(ROW.search(line) for line in open(p, errors="replace"))]
total = len(with_rows)
print("corpus: %d nav_*.log file(s), %d with a `[Nav] p=` row (the denominator below)" % (len(all_files), total))
for r in (15.0, 20.0, 30.0, 40.0, 50.0):
    n = 0
    for path in with_rows:
        best = 1e9
        for line in open(path, errors="replace"):
            m = ROW.search(line)
            if not m:
                continue
            best = min(best, math.hypot(float(m.group(2)) - PASSAGE[0], float(m.group(3)) - PASSAGE[1]))
            if best <= r:
                break
        if best <= r:
            n += 1
    print("logs that ever came within %4.0f u of the passage: %3d of %d" % (r, n, total))

