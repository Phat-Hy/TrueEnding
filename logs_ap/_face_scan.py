"""logs_ap/_face_scan.py - WHICH MODEL MATRIX IS THE PLAYER'S, AND WHERE DOES IT FACE? (2026-11-27, 5z 27cn 45)

The dumps are 48-byte GX 3x4 matrices (three rows of four floats, row-major), so a dump's TRANSLATION is
`(m[3], m[7], m[11])` and its Y heading is a function of the rotation block.  This keeps the matrices whose
translation sits on the player's own position - read from the same run's `[Nav]` row at the dump frame -
and prints their heading next to the camera yaw the row also carries.

No candidate is assumed: if NO matrix sits on the player, that is the answer (the model root is not loaded
through GXLoadPosMtxImm, or the position row is not the player), and it says so.

Usage: python logs_ap/_face_scan.py logs_ap/nav_face1.log 5000 [radius]
"""
import glob
import math
import os
import re
import struct
import sys

NAV = re.compile(r"\[Nav\] f(\d+) p=\(([-\d.]+),([-\d.]+),([-\d.]+)\).*?yaw=([-\d.]+)")
DUMP = re.compile(r"\[DumpAtPc\] pc=0x([0-9A-F]+) frame=(-?\d+) r3=0x([0-9A-F]+) r4=0x([0-9A-F]+) "
                  r"r5=0x([0-9A-F]+) r6=0x([0-9A-F]+) r7=0x([0-9A-F]+) r8=0x([0-9A-F]+) r9=0x([0-9A-F]+) "
                  r"lr=0x([0-9A-F]+)")

log = sys.argv[1] if len(sys.argv) > 1 else "logs_ap/nav_face1.log"
want = int(sys.argv[2]) if len(sys.argv) > 2 else 5000
radius = float(sys.argv[3]) if len(sys.argv) > 3 else 6.0

# the player's position and the camera yaw at the dump frame (nearest logged row at or after it)
pos = None
yaw = None
best = None
for line in open(log, errors="replace"):
    m = NAV.search(line)
    if not m:
        continue
    f = int(m.group(1))
    if f >= want and best is None:
        best = (f, float(m.group(2)), float(m.group(4)), float(m.group(5)))
if best is None:
    print("no `[Nav]` row at or after f%d - cannot place the player" % want)
    sys.exit(2)
pf, px, pz, pyaw = best
print("player f%d at (%.1f,%.1f), camera yaw %.1f" % (pf, px, pz, pyaw))

# register values per dump index, from the log lines (r4 = the destination XF index)
regs = {}
for line in open(log, errors="replace"):
    m = DUMP.search(line)
    if m:
        regs[(int(m.group(2)), int(m.group(3), 16))] = (int(m.group(4), 16), int(m.group(10), 16))

files = sorted(glob.glob("build/recomp/atpc_80618350_*.bin"))
print("dump files: %d" % len(files))
if not files:
    sys.exit(0)

rows = []
bad = 0
for path in files:
    blob = open(path, "rb").read()
    if len(blob) < 48:
        continue
    m = struct.unpack(">12f", blob[:48])
    # A dump is only a matrix if its rows are unit length: ~400 of the 900 are not (a load with a
    # pointer that is not a built Mtx), and counting those as "no model at the player" would be wrong.
    n0 = math.sqrt(m[0] * m[0] + m[1] * m[1] + m[2] * m[2])
    n1 = math.sqrt(m[4] * m[4] + m[5] * m[5] + m[6] * m[6])
    n2 = math.sqrt(m[8] * m[8] + m[9] * m[9] + m[10] * m[10])
    if not (0.8 < n0 < 1.2 and 0.8 < n1 < 1.2 and 0.8 < n2 < 1.2):
        bad += 1
        continue
    tx, ty, tz = m[3], m[7], m[11]
    d = math.hypot(tx - px, tz - pz)
    # A Y rotation: the model's own +Z is row 2's (x,z); the "forward" convention is a row choice, so
    # report the two 90-degree-apart readings and let the pairing with `hd`/yaw pick one.
    h1 = math.degrees(math.atan2(m[2], m[10])) % 360.0
    h2 = math.degrees(math.atan2(m[0], m[8])) % 360.0
    rows.append((d, path, tx, ty, tz, h1, h2, m))

print("\nrotation matrices: %d of %d dumps (%d dumps are not built matrices)" % (
    len(rows), len(files), bad))
near = [r for r in rows if r[0] <= radius]
print("matrices whose translation is within %g u of the player: %d" % (radius, len(near)))
print("%-46s %8s %-20s %8s %8s" % ("file", "d(player)", "translation", "h(m02,m22)", "h(m00,m20)"))
for d, path, tx, ty, tz, h1, h2, _ in sorted(near)[:20]:
    print("%-46s %8.2f (%7.1f,%6.1f,%8.1f) %8.1f %8.1f" % (
        os.path.basename(path), d, tx, ty, tz, h1, h2))

if not near:
    dmin, pmin, tx, ty, tz, h1, h2, _ = min(rows, key=lambda r: r[0])
    print("\nNO matrix sits on the player. The closest is %.2f u away (%s) at (%.1f,%.1f,%.1f)."
          % (dmin, os.path.basename(pmin), tx, ty, tz))
    print("That is the answer to 'is the model root passed through GXLoadPosMtxImm': not at this frame's")
    print("position, or the position row is not the walker.")
