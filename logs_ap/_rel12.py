"""logs_ap/_rel12.py - THE HAND-BACK ON DRIVE6'S OWN APPROACH LINE (2026-11-27, 5z 27cn 43).

The arm: `TLS_NAV_WALL_FLIP_RELEASE_STRAIGHT=12` on the §27cn 37 release.  The straight walk out of the
release was measured (§27cn 40) at 233.0 deg and its own rows cross drive6's 142.1-deg approach line at
f16 717, (160.1,-551.1) - 0.13 units off that line, with the passage at 142.6 deg from there.  12 frames
of straight walk therefore hand the recorded law back at the one coordinate in this project's history
where a WALK at 142 has been produced.

This tool answers the one question the arm asks, from the rows:
  * the hand-back frame and the 60-frame displacement bearing that follows it;
  * whether the distance to the passage falls (the walk went in) or rises (it went up-channel);
  * the run's own minima and legs, which `_wall_arms.py` prints for every arm.

Usage: python logs_ap/_rel12.py logs_ap/nav_relstraight12.log [compare.log ...]
"""
import math
import re
import sys

PASSAGE = (186.0, -585.0)
ANCHOR = (189.9, -528.6)
POCKET = (136.2, -564.5)
RELEASE = 16705
HANDBACK = 16717

ROW = re.compile(
    r"\[Nav\] f(\d+) p=\(([-\d.]+),[-\d.]+,([-\d.]+)\).*?d=([-\d.]+) err=([-\d.]+) "
    r"yaw=([-\d.]+) hd=([-\d.]+) lx=([-\d.]+)(?:.*?ly=([-\d.]+))?")
WP = re.compile(r"\[Nav\] f(\d+) WAYPOINT (\d+)/(\d+) (reached|TIMED OUT|CYCLE)")
STRAIGHT = re.compile(r"WALLHOLD RELEASE straight (\d+) frame\(s\)")
DONE = re.compile(r"POSTFREE straight done at \(([-\d.]+),([-\d.]+)\) after (\d+) frame\(s\)")


def load(path):
    rows, wps, straight, done = {}, [], None, None
    for line in open(path, errors="replace"):
        m = ROW.search(line)
        if m:
            rows[int(m.group(1))] = dict(
                x=float(m.group(2)), z=float(m.group(3)), d=float(m.group(4)),
                err=float(m.group(5)), yaw=float(m.group(6)), hd=float(m.group(7)),
                lx=float(m.group(8)), ly=float(m.group(9)) if m.group(9) else None)
            continue
        m = WP.search(line)
        if m:
            wps.append((int(m.group(1)), int(m.group(2)), m.group(4)))
            continue
        m = STRAIGHT.search(line)
        if m:
            straight = int(m.group(1))
            continue
        m = DONE.search(line)
        if m:
            done = (float(m.group(1)), float(m.group(2)), int(m.group(3)))
    return rows, wps, straight, done


def bearing(a, b):
    """The [Nav] row's own convention: atan2(dx,dz), degrees in [0,360)."""
    d = math.degrees(math.atan2(b[0] - a[0], b[1] - a[1]))
    return d + 360.0 if d < 0 else d


def dist(a, b):
    return math.hypot(a[0] - b[0], a[1] - b[1])


def main(paths):
    for path in paths:
        rows, wps, straight, done = load(path)
        fs = sorted(rows)
        if not fs:
            print("%s: no rows" % path)
            continue
        print("=" * 108)
        print("%s   rows %d   straight armed %s   done %s" % (path, len(fs), straight, done))
        bp = min((dist((rows[f]["x"], rows[f]["z"]), PASSAGE), f) for f in fs)
        bc = min((dist((rows[f]["x"], rows[f]["z"]), CORRIDOR), f) for f in fs) if fs else (0, 0)
        end = (rows[fs[-1]]["x"], rows[fs[-1]]["z"])
        path_len = sum(dist((rows[a]["x"], rows[a]["z"]), (rows[b]["x"], rows[b]["z"]))
                       for a, b in zip(fs, fs[1:]))
        print("  closest passage %.1f at f%d   closest corridor %.1f at f%d"
              % (bp[0], bp[1], bc[0], bc[1]))
        print("  end (%.1f,%.1f)  d(passage) %.1f  path %.1f  legs reached %s"
              % (end[0], end[1], dist(end, PASSAGE), path_len,
                 max([n for _, n, how in wps if how == "reached"], default=0)))
        print("  WAYPOINT events: %s" % (wps,))
        if RELEASE not in rows:
            print("  no row at the release frame f%d - not this arm's log" % RELEASE)
            continue
        # the hand-back frame: the first row after the release that writes lx again
        hb = next((f for f in fs if f > RELEASE and rows[f]["lx"] != 0.0), None)
        print("  hand-back (first lx != 0 after the release): f%s" % hb)
        print("  %-7s %-18s %-6s %-6s %-6s %-6s %-7s %-7s %-18s" % (
            "frame", "position", "lx", "ly", "hd", "err", "d(pass)", "bear(p)", "60f displacement"))
        for f in [RELEASE] + [f for f in (HANDBACK, hb) if f] + list(range(RELEASE + 12, RELEASE + 205, 24)):
            f = int(f)
            if f not in rows:
                continue
            r = rows[f]
            g = rows.get(f + 60)
            disp = ""
            if g:
                b = bearing((r["x"], r["z"]), (g["x"], g["z"]))
                disp = "%6.1f deg (%5.1f u)" % (b, dist((r["x"], r["z"]), (g["x"], g["z"])))
            print("  f%-6d (%7.1f,%8.1f) %-6.0f %-6s %-6.1f %-6.1f %-7.1f %-7.1f %-18s" % (
                f, r["x"], r["z"], r["lx"], "?" if r["ly"] is None else "%.0f" % r["ly"],
                r["hd"], r["err"], dist((r["x"], r["z"]), PASSAGE),
                bearing((r["x"], r["z"]), PASSAGE), disp))


CORRIDOR = (250.0, -642.0)
if __name__ == "__main__":
    if len(sys.argv) < 2:
        print(__doc__)
        sys.exit(2)
    main(sys.argv[1:])
