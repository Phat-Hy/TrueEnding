"""logs_ap/_pair35.py - the frame-matched pair on ONE landing (5z 27cn 35, generalising `_pair34.py`).

Usage: python logs_ap/_pair35.py <control.log> <arm.log> <throw_frame> [label]

Both logs must be `TLS_NAV_LOG_EVERY=1` runs of the same arm on the same binary whose f14 000 landing is
identical; the arm is inert until the free, so nothing before the throw can be claimed from a pair whose
landings differ (5z 27cn 34 3). Prints the 60-frame grid from the throw plus the two numbers the block's
metric asks for that `_wall_arms.py` does not: the first-60 `d(target)` change and the wall's re-touch.
"""
import math
import re
import sys

ROW = re.compile(r"\[Nav\] f(\d+) p=\(([-\d.]+),[-\d.]+,([-\d.]+)\).*?"
                 r"d=([-\d.]+) err=([-\d.]+).*?lx=([-\d.]+)")
WALL = (171.1, -482.9)
PASS = (186.0, -585.0)


def load(path):
    out = {}
    for line in open(path, errors="replace"):
        m = ROW.search(line)
        if m:
            out[int(m.group(1))] = (float(m.group(2)), float(m.group(3)), float(m.group(4)),
                                    float(m.group(5)), float(m.group(6)))
    return out


def cell(rows, f):
    if f not in rows:
        return "missing"
    x, z, d, err, lx = rows[f]
    return "(%.1f,%.1f) lx%+d d=%.1f err=%.1f dwall=%.1f dpass=%.1f" % (
        x, z, int(lx), d, err, math.hypot(x - WALL[0], z - WALL[1]),
        math.hypot(x - PASS[0], z - PASS[1]))


def wall_return(rows, f0, limit=6000):
    for f in range(f0 + 1, f0 + limit):
        if f in rows and math.hypot(rows[f][0] - WALL[0], rows[f][1] - WALL[1]) < 4.0:
            return f - f0
    return None


def main():
    ctrl, arm, throw = sys.argv[1], sys.argv[2], int(sys.argv[3])
    label = sys.argv[4] if len(sys.argv) > 4 else ""
    c, a = load(ctrl), load(arm)
    print("control: %s\narm    : %s\nthrow  : f%d  %s" % (ctrl, arm, throw, label))
    print("%-8s %-62s %-62s" % ("frame", "control", "arm"))
    for off in (0, 60, 120, 300, 420, 480, 540, 600, 660, 720, 1500, 2400, 3600):
        f = throw + off
        print("f%-7d %-62s %-62s" % (f, cell(c, f), cell(a, f)))
    for name, rows in (("control", c), ("arm", a)):
        if throw in rows:
            x, z, d, err, lx = rows[throw]
            print("%s: at the throw d(target)=%.1f; wall re-touch %s frames later" % (
                name, d, wall_return(rows, throw)))
        else:
            print("%s: no row at the throw frame" % name)


main()
