"""logs_ap/_draw_read.py - READ A PER-FRAME DRAW AT ONE FRAME (2026-11-27, 5z 27cn 43/44).

A draw of the MenuOnly family is only evidence if its rows can name the state that differed, and §27cn 26
measured why a 60-frame cadence cannot: the crossing is decided inside a 60-frame window.  This reads a
`TLS_NAV_LOG_EVERY=1` log and prints

  * the closest approach to the passage (186,-585) and to the corridor (250,-642), with the frame;
  * the SUSTAINED-BEARING runs - every window of >= `--minrun` frames whose displacement stays within
    `--tol` deg of `--bearing` (drive6's 142.1) - because "he walked at 142" is a run, not a sample;
  * a one-frame window around the closest approach with every column the row carries;
  * every event line (WAYPOINT / JAM / FREED / STUCK / TIMED OUT) with its frame.

Usage: python logs_ap/_draw_read.py logs_ap/nav_mdraw1.log [--bearing 142.1] [--tol 15] [--minrun 60]
"""
import math
import re
import sys

ROW = re.compile(
    r"\[Nav\] f(\d+) p=\(([-\d.]+),[-\d.]+,([-\d.]+)\).*?d=([-\d.]+) err=([-\d.]+) "
    r"yaw=([-\d.]+) hd=([-\d.]+) lx=([-\d.]+)")
LY = re.compile(r"ly=([-\d.]+)")
MODE = re.compile(r"mode=(\d+)")
WP = re.compile(r"wp=(\d+)/(\d+)")
JAM = re.compile(r"jam=(\d+) sw=(\d+)")
FC = re.compile(r"fc=([-\d.]+)")
EVENT = re.compile(r"\[Nav\] f(\d+) (WAYPOINT .*|JAM .*|sweep FREED .*|STUCK .*|TIMED OUT .*|WALLHOLD .*)$")
PASSAGE = (186.0, -585.0)
CORRIDOR = (250.0, -642.0)

args = sys.argv[1:]
paths = [a for a in args if not a.startswith("--") and not a.replace(".", "").replace("-", "").isdigit()]
bearing = 142.1
tol = 15.0
minrun = 60
for i, a in enumerate(args):
    if a == "--bearing" and i + 1 < len(args):
        bearing = float(args[i + 1])
    if a == "--tol" and i + 1 < len(args):
        tol = float(args[i + 1])
    if a == "--minrun" and i + 1 < len(args):
        minrun = int(args[i + 1])


def load(path):
    rows, events = {}, []
    for line in open(path, errors="replace"):
        m = ROW.search(line)
        if m:
            f = int(m.group(1))
            ly = LY.search(line)
            md = MODE.search(line)
            wp = WP.search(line)
            js = JAM.search(line)
            fc = FC.search(line)
            rows[f] = dict(x=float(m.group(2)), z=float(m.group(3)), d=float(m.group(4)),
                           err=float(m.group(5)), yaw=float(m.group(6)), hd=float(m.group(7)),
                           lx=float(m.group(8)),
                           ly=float(ly.group(1)) if ly else None,
                           mode=int(md.group(1)) if md else -1,
                           wp="%s/%s" % wp.groups() if wp else "",
                           jam=js.group(1) if js else "-",
                           sw=js.group(2) if js else "-",
                           fc=float(fc.group(1)) if fc else None)
            continue
        m = EVENT.search(line)
        if m:
            events.append((int(m.group(1)), m.group(2)))
    return rows, events


def bearing_of(a, b):
    d = math.degrees(math.atan2(b[0] - a[0], b[1] - a[1]))
    return d + 360.0 if d < 0 else d


def angdiff(a, b):
    return abs((a - b + 180.0) % 360.0 - 180.0)


def main(path):
    rows, events = load(path)
    fs = sorted(rows)
    if not fs:
        print("%s: no rows" % path)
        return
    print("=" * 118)
    print("%s   %d rows   f%d..f%d   cadence %d" % (
        path, len(fs), fs[0], fs[-1],
        (fs[1] - fs[0]) if len(fs) > 1 else 0))
    for name, pt in (("passage", PASSAGE), ("corridor", CORRIDOR)):
        d, f = min((math.hypot(rows[k]["x"] - pt[0], rows[k]["z"] - pt[1]), k) for k in fs)
        print("  closest %-8s %6.1f u at f%d" % (name, d, f))

    # sustained bearings over `minrun` frames, sampled every frame
    runs, start = [], None
    for f in fs:
        g = rows.get(f + minrun)
        if not g:
            break
        b = bearing_of((rows[f]["x"], rows[f]["z"]), (g["x"], g["z"]))
        ok = angdiff(b, bearing) <= tol
        if ok and start is None:
            start = f
        elif not ok and start is not None:
            if f - start >= minrun:
                runs.append((start, f, f - start))
            start = None
    print("  sustained-bearing runs (within %g deg of %g for >= %d frames): %d" % (
        tol, bearing, minrun, len(runs)))
    for a, b, n in runs[:12]:
        x0, z0 = rows[a]["x"], rows[a]["z"]
        x1, z1 = rows[b]["x"], rows[b]["z"]
        print("     f%d..f%d  %d frames  (%.1f,%.1f) -> (%.1f,%.1f)  d(passage) %.1f -> %.1f"
              % (a, b, n, x0, z0, x1, z1,
                 math.hypot(x0 - PASSAGE[0], z0 - PASSAGE[1]),
                 math.hypot(x1 - PASSAGE[0], z1 - PASSAGE[1])))

    # the window around the closest passage approach
    _, fc = min((math.hypot(rows[k]["x"] - PASSAGE[0], rows[k]["z"] - PASSAGE[1]), k) for k in fs)
    lo, hi = fc - 90, fc + 90
    print("\n  window f%d..f%d around the closest passage approach (step %d):" % (lo, hi, max(1, (fs[1] - fs[0]) if len(fs) > 1 else 1)))
    print("  %-7s %-18s %-4s %-4s %-7s %-7s %-7s %-6s %-6s %-4s %-5s %-6s %-6s %-5s" % (
        "frame", "position", "lx", "ly", "hd", "yaw", "err", "d(pas)", "mode", "cor", "wp", "jam", "sw", "tb?"))
    step = max(1, (fs[1] - fs[0]) if len(fs) > 1 else 1)
    shown = 0
    for f in range(lo, hi + 1):
        if f not in rows:
            continue
        if (f - lo) % step and f != fc:
            continue
        r = rows[f]
        print("  f%-6d (%7.1f,%8.1f) %-4.0f %-4s %-7.1f %-7.1f %-7.1f %-6.1f %-6d %-6s %-4s %-5s %-6s" % (
            f, r["x"], r["z"], r["lx"], "?" if r["ly"] is None else "%.0f" % r["ly"],
            r["hd"], r["yaw"], r["err"], math.hypot(r["x"] - PASSAGE[0], r["z"] - PASSAGE[1]),
            r["mode"], "", r["wp"], r["jam"], r["sw"]))
        shown += 1
        if shown > 60:
            print("  ...")
            break

    print("\n  events (%d):" % len(events))
    for f, txt in events[:40]:
        print("     f%-6d %s" % (f, txt))


if not paths:
    print(__doc__)
    sys.exit(2)
for p in paths:
    main(p)
