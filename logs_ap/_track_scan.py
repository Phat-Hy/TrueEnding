"""logs_ap/_track_scan.py - WHICH MODEL ROOT TRACKS THE PLAYER? (2026-11-27, 5z 27cn 48)

One frame cannot tell the player's model from an NPC standing next to him (§27cn 48: 4 matrices within 6 u,
266 within 25 u).  What separates them is MOTION: the player's model root moves exactly as the `[Nav]`
position does.  With only ~6 adjacent frames the player moved 0.43 u - smaller than the noise - so this
tool compares the TOTAL displacement over the whole batch (angle and length ratio), which is what a 7 u
baseline makes meaningful, and only counts a batch whose player actually moved >= 1 u.

The `[DumpAtPc]` line carries (pc, frame, r4, lr); the FILE NAME carries the hit index, so the two are
paired sequentially - keying the log lines by pc matched no file at all in the first version.

Usage: python logs_ap/_track_scan.py logs_ap/nav_face6.log
"""
import collections
import math
import os
import re
import struct
import sys

DUMP = re.compile(r"\[DumpAtPc\] pc=0x([0-9A-F]+) frame=(-?\d+) r3=0x([0-9A-F]+) r4=0x([0-9A-F]+) "
                  r".*?lr=0x([0-9A-F]+)")
WROTE = re.compile(r"\[DumpAtPc\] wrote build/recomp/atpc_[0-9A-F]+_(\d+)_([0-9A-F]{8})\.bin")
NAV = re.compile(r"\[Nav\] f(\d+) p=\(([-\d.]+),[-\d.]+,([-\d.]+)\).*?yaw=([-\d.]+).*?hd=([-\d.]+)"
                 r".*?fc=([-\d.]+)")
FILE = re.compile(r"atpc_[0-9A-F]+_(\d+)_([0-9A-F]{8})\.bin$")

log = sys.argv[1] if len(sys.argv) > 1 else "logs_ap/nav_face6.log"

nav = {}
for line in open(log, errors="replace"):
    m = NAV.search(line)
    if m:
        nav[int(m.group(1))] = (float(m.group(2)), float(m.group(3)),   # x, z
                                float(m.group(4)), float(m.group(5)), float(m.group(6)))  # yaw, hd, fc

hits = {}
pending = None
for line in open(log, errors="replace"):
    m = DUMP.search(line)
    if m:
        pending = (int(m.group(2)), int(m.group(4), 16), int(m.group(5), 16))
        continue
    w = WROTE.search(line)
    if w and pending:
        hits[(int(w.group(1)), w.group(2))] = pending
        pending = None

by_addr = collections.defaultdict(list)
for path in sorted(os.listdir("build/recomp")):
    m = FILE.search(path)
    if not m:
        continue
    key = (int(m.group(1)), m.group(2))
    if key not in hits:
        continue
    blob = open(os.path.join("build/recomp", path), "rb").read()
    if len(blob) < 48:
        continue
    frame, r4, lr = hits[key]
    v = struct.unpack(">12f", blob[:48])
    lens = [math.sqrt(sum(v[4 * r + c] ** 2 for c in range(3))) for r in range(3)]
    if not all(0.4 < x < 2.5 for x in lens):
        continue
    tx, ty, tz = v[3], v[7], v[11]
    if abs(tx) > 5000 or abs(tz) > 5000:
        continue
    h = math.degrees(math.atan2(v[2], v[10])) % 360.0
    by_addr[key[1]].append((frame, (tx, ty, tz), h, r4, lr))

print("addresses: %d   nav rows: %d" % (len(by_addr), len(nav)))
scored = []
for addr, samples in by_addr.items():
    frames = sorted(set(s[0] for s in samples))
    if len(frames) < 3:
        continue
    f0, f1 = frames[0], frames[-1]
    nv0, nv1 = nav.get(f0), nav.get(f1)
    if not nv0 or not nv1:
        continue
    t0 = next(s[1] for s in samples if s[0] == f0)
    t1 = next(s[1] for s in samples if s[0] == f1)
    mdx, mdz = t1[0] - t0[0], t1[2] - t0[2]
    pdx, pdz = nv1[0] - nv0[0], nv1[1] - nv0[1]
    pm = math.hypot(pdx, pdz)
    if pm < 1.0:
        continue
    mm = math.hypot(mdx, mdz)
    if mm < 0.1 or math.hypot(t0[0], t0[2]) < 1.0:
        continue
    ang = math.degrees(math.acos(max(-1.0, min(1.0, (mdx * pdx + mdz * pdz) / (mm * pm)))))
    scored.append((math.hypot(mdx - pdx, mdz - pdz), ang, mm / pm, addr, f0, f1, t0, samples[0][2],
                   nv0))

scored.sort()
print("\n%-11s %8s %8s %7s %7s %8s %-24s %8s %8s %8s" % (
    "addr", "frames", "resid", "angle", "lenRatio", "h(model)", "translation", "hd", "yaw", "fc"))
for resid, ang, ratio, addr, f0, f1, t0, h, nv in scored[:12]:
    print("0x%-9s %8s %8.2f %7.1f %7.2f %8.1f (%7.1f,%6.1f,%8.1f) %8.1f %8.1f %8.1f" % (
        addr, "%d-%d" % (f0, f1), resid, ang, ratio, h, t0[0], t0[1], t0[2], nv[3], nv[2], nv[4]))

if scored:
    resid, ang, ratio, addr, f0, f1, t0, h, nv = scored[0]
    print("\nBEST: 0x%s  residual %.2f u, angle %.1f deg, length ratio %.2f over f%d-f%d"
          % (addr, resid, ang, ratio, f0, f1))
    if resid < 1.0 and ang < 20.0:
        print("=> it TRACKS the player.  heading %.1f deg against hd %.1f, yaw %.1f, fc %.1f"
              % (h, nv[3], nv[2], nv[4]))
    else:
        print("=> nothing tracks within 1 u / 20 deg; the player's model root is not in this batch.")
else:
    print("\nno address survived the filters (player moved < 1 u, or no matrix repeated).")
