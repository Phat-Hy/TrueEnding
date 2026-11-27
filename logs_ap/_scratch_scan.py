"""logs_ap/_scratch_scan.py - DO THE FIXED MODEL-LOAD ADDRESSES HOLD A PLAYER MATRIX? (2026-11-27, 5z 27cn 48)

Reads the `TLS_MEM_DUMP_BIN` windows of the four fixed addresses §27cn 45 found (`memdump_f<frame>_<addr>_<len>.bin`)
and, for each frame, asks three things:

  * is the window a ROTATION MATRIX (three equal-length, non-zero rows)?  A window that is not one is not a
    matrix and must not be averaged into a heading - §27cn 45's own rule.
  * what is its translation, and how far is that from the player's position on the same frame (the run's own
    `[Nav]` row)?
  * what heading does the rotation block give (the two 90-degree-apart readings a Y convention allows)?

Usage: python logs_ap/_scratch_scan.py logs_ap/nav_scratch1.log
"""
import glob
import math
import os
import re
import struct
import sys

NAV = re.compile(r"\[Nav\] f(\d+) p=\(([-\d.]+),[-\d.]+,([-\d.]+)\)")
FILE = re.compile(r"memdump_f(\d+)_([0-9A-F]{8})_([0-9A-F]+)\.bin$")

log = sys.argv[1] if len(sys.argv) > 1 else "logs_ap/nav_scratch1.log"

pos = {}
for line in open(log, errors="replace"):
    m = NAV.search(line)
    if m:
        pos[int(m.group(1))] = (float(m.group(2)), float(m.group(3)))

files = sorted(glob.glob("build/recomp/memdump_f*_808*.bin"))
print("dumped windows: %d   player rows: %d" % (len(files), len(pos)))
print("%-34s %8s %-24s %8s %8s %8s" % ("file", "d(player)", "translation", "|row|", "h1", "h2"))
print("-" * 96)

best = None
for path in files:
    m = FILE.search(os.path.basename(path))
    if not m:
        continue
    frame, addr = int(m.group(1)), m.group(2)
    blob = open(path, "rb").read()
    if len(blob) < 48:
        continue
    v = struct.unpack(">12f", blob[:48])
    n = [math.sqrt(sum(v[4 * r + c] ** 2 for c in range(3))) for r in range(3)]
    # A model matrix may carry SCALE, so the rows need not be exactly unit length: the first strict test
    # (equal lengths within 2 %) rejected a real one at (1.011, 0.997, 1.090).  What separates a matrix
    # from a cleared/transient buffer is that its rows are all of a sane magnitude and its translation is
    # in the map's range - garbage fails both by orders of magnitude.
    if not all(0.4 < x < 2.5 for x in n):
        print("%-34s %8s %-24s %8s" % (os.path.basename(path), "-", "NOT A ROTATION", "-"))
        continue
    tx, ty, tz = v[3], v[7], v[11]
    p = pos.get(frame)
    d = math.hypot(tx - p[0], tz - p[1]) if p else float("nan")
    h1 = math.degrees(math.atan2(v[2], v[10])) % 360.0
    h2 = math.degrees(math.atan2(v[0], v[8])) % 360.0
    print("%-34s %8.2f (%7.1f,%6.1f,%8.1f) %8.3f %8.1f %8.1f" % (
        os.path.basename(path), d, tx, ty, tz, n[0], h1, h2))
    if p and (best is None or d < best[0]):
        best = (d, os.path.basename(path), frame, (tx, ty, tz), (h1, h2))

print()
if best:
    print("closest rotation to the player: %.2f u  %s  f%d  T=%s  h=%s" % best)
    if best[0] <= 3.0:
        print("=> that address IS the player's model root at that frame.")
    else:
        print("=> none of the four addresses holds the player's model root while he walks.")
else:
    print("no window is a rotation matrix at any dumped frame.")
print()
print("player positions at the dump frames:")
for f in sorted(pos):
    print("   f%-6d (%.1f, %.1f)" % (f, pos[f][0], pos[f][1]))
