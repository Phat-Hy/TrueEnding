"""nav_read.py - read a TLS_NAV autopilot run: the trajectory, the barrier's own node, the reward.

WHY THIS EXISTS (2026-11-19, seventeenth session, dossier 5z 27bc): the autopilot prints one `[Nav]`
line every 60 frames, so a 30 000-frame walk leaves ~500 lines of (position, distance, bearing
error, camera yaw, stick, mode) IN THE RUN'S OWN LOG.  That is a denser trajectory than any memdump
instrument this project has - 16 samples was the old limit - but only if it is parsed, and a wall of
printf is not evidence.  This tool turns it into the two things phase 6 needs:

  1. THE WALK: total path length, net displacement, where it started and stopped, the rate over the
     walking stretches (validity rule xviii: 0.2-0.5 u/frame for a leg; the field's own RUN measured
     0.74-0.88 in p8_ctl1, so the band is reported, not enforced), stalls (mode 1/2 entries) and
     whether the arrival branch ran.
  2. THE REWARD: the barrier's node `0x81726A80` state word (`+0x54`), durability (`+0x27C`),
     threshold (`+0x280`) and active flag (`+0x288`) at every dumped frame, plus `var[0xD2]`,
     `var[0x8C]` and the two script containers from the world object - the same numbers the poke
     runs were judged by (5z 27ba), so a walk-made break and a poked one are directly comparable.

Usage:
    python tools/nav_read.py --log logs_ap/nav_auto2.log
    python tools/nav_read.py --log logs_ap/nav_auto2.log --dumps        # + node/world tables
    python tools/nav_read.py --log logs_ap/nav_auto2.log --tsv out.tsv  # the raw series
"""
import argparse
import glob
import io
import math
import os
import re
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MEMDUMP_DIR = os.path.join(ROOT, 'build', 'recomp')

NAV_RE = re.compile(r'^\[Nav\] f(?P<f>\d+) p=\((?P<x>[-0-9.]+),(?P<y>[-0-9.]+),(?P<z>[-0-9.]+)\) '
                    r'p2=\((?P<x2>[-0-9.]+),(?P<z2>[-0-9.]+)\) d=(?P<d>[-0-9.]+) err=(?P<err>[-0-9.]+) '
                    r'yaw=(?P<yaw>[-0-9.]+) (?:hd=(?P<hd>[-0-9.]+) )?lx=(?P<lx>[-0-9.]+) '
                    r'rx=(?P<rx>[-0-9.]+) mode=(?P<mode>\d+)'
                    # THE CORRIDOR LAW'S COLUMNS (5z 27bp), optional so every older log still reads:
                    # cor 0 off / 1 straight / 2 turning / 3 settling / -1 disabled, fc = the manager
                    # affine's heading (the instrument that measured the negative), fv = the row votes
                    # (v0 + 10*v1 + 100*v2 + 1000*v3), rt = the calibrated deg/frame.
                    r'(?: cor=(?P<cor>-?\d+) fc=(?P<fc>[-0-9.]+) fv=(?P<fv>\d+) rt=(?P<rt>[-0-9.]+))?')
# OBSERVE MODE's line (5z 27bc): no p2, no stick, no mode - the pad belonged to the script.
NAV_OBS_RE = re.compile(r'^\[Nav\] f(?P<f>\d+) p=\((?P<x>[-0-9.]+),(?P<y>[-0-9.]+),(?P<z>[-0-9.]+)\) '
                        r'd=(?P<d>[-0-9.]+) err=(?P<err>[-0-9.]+) yaw=(?P<yaw>[-0-9.]+) observe')

NODE_BASE = 0x81726A80          # the gmk::FragileObject node 1015 window the poke runs dumped
NODE_OFF = {0x54: 'state', 0x27C: 'durability', 0x280: 'threshold', 0x288: 'active'}
WORLD = 0x811671C0              # the 0x5778-byte world object (vars + flags), 5z 27az
VARS_OFF, FLAGS_OFF = 0x50E4, 0x10E4


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--log', required=True)
    ap.add_argument('--dumps', action='store_true')
    ap.add_argument('--tsv', default='')
    ap.add_argument('--stride', type=int, default=0, help='print every Nth sample (0 = 10)')
    # INPUT-LIVENESS (5z 27bc): the ON windows of the probe script, "a-b,c-d,...". Every interval
    # between two samples is classified by the window its MIDPOINT falls in, and the tool prints the
    # mean displacement rate in ON vs OFF. A game that is reading the stick moves the character in
    # the ON windows and not in the OFF ones; a cutscene moves him in both.
    ap.add_argument('--on', default='', help='comma-separated ON windows, e.g. 3000-3300,3600-3900')
    args = ap.parse_args()

    rows = []
    for line in io.open(args.log, encoding='utf-8', errors='replace'):
        s = line.strip()
        m = NAV_RE.match(s)
        if m:
            g = m.groupdict()
            rows.append((int(g['f']), float(g['x']), float(g['y']), float(g['z']),
                         float(g['x2']), float(g['z2']), float(g['d']), float(g['err']),
                         float(g['yaw']), float(g['lx']), float(g['rx']), int(g['mode']),
                         int(g['cor']) if g['cor'] else None,
                         float(g['fc']) if g['fc'] else None,
                         int(g['fv']) if g['fv'] else 0,
                         float(g['rt']) if g['rt'] else None))
            continue
        o = NAV_OBS_RE.match(s)
        if o:
            g = o.groupdict()
            rows.append((int(g['f']), float(g['x']), float(g['y']), float(g['z']), 0.0, 0.0,
                         float(g['d']), float(g['err']), float(g['yaw']), 0.0, 0.0, -1,
                         None, None, 0, None))
    if len(rows) < 2:
        print('no [Nav] series in %s - was TLS_NAV set? (the autopilot logs every 60 frames)' % args.log)
        return 2

    text = io.open(args.log, encoding='utf-8', errors='replace').read()
    armed = [l for l in text.splitlines() if l.startswith('[Nav] armed')]
    arrived = [l for l in text.splitlines() if '[Nav] ARRIVED' in l]
    flips = [l for l in text.splitlines() if 'flipping sign' in l]
    stuck = [l for l in text.splitlines() if ' STUCK ' in l]
    # WAYPOINTS (5z 27bj): the seeded route and every leg change, including a leg that was
    # ABANDONED (TIMED OUT) because the terrain would not let it be reached - that line is the
    # difference between "the route was walked" and "the run gave up on a point".
    route = [l for l in text.splitlines() if l.startswith('[Nav] waypoints:')]
    legs = [l for l in text.splitlines() if ' WAYPOINT ' in l]
    # THE CORRIDOR LAW (5z 27bo): its own instrument. The facing lock, every TURN with the heading
    # it actually produced, every polarity flip and a disable are the whole evidence for whether
    # the law can hold a heading - and the TURN lines are the calibration table (deg/frame).
    cor_setup = [l for l in text.splitlines() if ' corridor law:' in l]
    cor_face = [l for l in text.splitlines()
                if 'facing ' in l or 'FACING ' in l]
    turns = [l for l in text.splitlines() if ' TURN ' in l and l.lstrip().startswith('[Nav]')]
    jams = [l for l in text.splitlines() if (' JAM ' in l or 'sweep ' in l)]

    print('run: %s' % os.path.basename(args.log))
    for l in armed:
        print('     %s' % l)
    for l in route:
        print('     %s' % l)
    if legs:
        print('     legs advanced: %d' % len(legs))
        for l in legs:
            print('       %s' % l)
    if flips:
        for l in flips:
            print('     %s' % l)
    # THE CORRIDOR LAW'S OWN SECTION (5z 27bo): setup, the facing lock, every turn with the heading
    # it actually produced, and the jam/sweep lines that break the leg. A run where `cor=0` stays at
    # every sample never used the facing at all - that is the first thing to read.
    for l in cor_setup:
        print('     %s' % l)
    for l in cor_face[:6]:
        print('     %s' % l)
    if turns:
        print('     corridor turns: %d' % len(turns))
        for l in turns[:40]:
            print('       %s' % l)
        if len(turns) > 40:
            print('       ... %d more' % (len(turns) - 40))
    for l in jams[:40]:
        print('     %s' % l)
    print('samples: %d, frames %d..%d' % (len(rows), rows[0][0], rows[-1][0]))

    f0, x0, y0, z0 = rows[0][0], rows[0][1], rows[0][2], rows[0][3]
    f1, x1, y1, z1 = rows[-1][0], rows[-1][1], rows[-1][2], rows[-1][3]
    path = 0.0
    for a, b in zip(rows, rows[1:]):
        path += math.hypot(b[1] - a[1], b[3] - a[3])
    net = math.hypot(x1 - x0, z1 - z0)
    print('start   f%d (%.1f, %.1f, %.1f)' % (f0, x0, y0, z0))
    print('end     f%d (%.1f, %.1f, %.1f)' % (f1, x1, y1, z1))
    print('path    %.1f units in %d frames (%.2f u/frame mean; %.0f%% of it is net displacement)'
          % (path, f1 - f0, path / max(1, f1 - f0), 100.0 * net / max(1.0, path)))
    print('net     %.1f units, final distance %.1f' % (net, rows[-1][6]))
    print('stalls  %d STUCK line(s); arrived: %s' % (len(stuck), 'YES' if arrived else 'no'))
    for l in arrived:
        print('     %s' % l)

    # per-interval rate table, in 1 000-frame buckets, so the walking stretches are visible
    print('\nrate by 1 000-frame bucket (net displacement / frames):')
    i = 0
    while i < len(rows):
        bucket = rows[i][0] // 1000
        j = i
        while j + 1 < len(rows) and rows[j + 1][0] // 1000 == bucket:
            j += 1
        a, b = rows[i], rows[j]
        d = math.hypot(b[1] - a[1], b[3] - a[3])
        n = max(1, b[0] - a[0])
        print('  f%-6d %-6d  %7.1f units  %6.3f u/frame' % (a[0], b[0], d, d / n))
        i = j + 1

    # ---- INPUT LIVENESS: displacement inside the ON windows vs outside them -------------------
    if args.on:
        wins = []
        for w in args.on.split(','):
            if not w.strip():
                continue
            a, b = w.split('-')
            wins.append((int(a), int(b)))

        def is_on(fr):
            return any(a <= fr <= b for a, b in wins)

        on_d, on_n, off_d, off_n = 0.0, 0.0, 0.0, 0.0
        segments = []
        for a, b in zip(rows, rows[1:]):
            dt = b[0] - a[0]
            if dt <= 0:
                continue
            d = math.hypot(b[1] - a[1], b[3] - a[3])
            mid = (a[0] + b[0]) / 2.0
            if is_on(mid):
                on_d += d
                on_n += dt
            else:
                off_d += d
                off_n += dt
            segments.append((a[0], b[0], d, is_on(mid)))
        r_on = on_d / on_n if on_n else 0.0
        r_off = off_d / off_n if off_n else 0.0
        print('\ninput liveness (ON windows = %d, %.0f%% of the probe span):' % (len(wins),
              100.0 * on_n / max(1.0, on_n + off_n)))
        print('  ON   %6.0f frames  %9.1f units  %6.3f u/frame' % (on_n, on_d, r_on))
        print('  OFF  %6.0f frames  %9.1f units  %6.3f u/frame' % (off_n, off_d, r_off))
        if on_n and off_n:
            ratio = r_on / max(1e-6, r_off)
            print('  ratio ON/OFF = %.2f' % ratio)
            if r_off < 0.05 * max(r_on, 1e-6):
                print('  VERDICT: the character moves ONLY when the stick is held -> THE GAME IS READING THE STICK')
            elif ratio < 1.5:
                print('  VERDICT: displacement does not follow the stick -> the motion is the SCENE, not input '
                      '(or the probe windows are outside the playable stretch)')
            else:
                print('  VERDICT: mixed (ON is %.1fx OFF) - read the per-segment table' % ratio)
        # per-segment table, one line per 1 000-frame bucket, ON vs OFF split
        print('\nper-bucket ON/OFF split:')
        i = 0
        while i < len(segments):
            bucket = segments[i][0] // 1000
            j = i
            while j + 1 < len(segments) and segments[j + 1][0] // 1000 == bucket:
                j += 1
            seg = segments[i:j + 1]
            a = seg[0][0]
            b = seg[-1][1]
            don = sum(s[2] for s in seg if s[3])
            doff = sum(s[2] for s in seg if not s[3])
            n_on = sum(s[1] - s[0] for s in seg if s[3])
            n_off = sum(s[1] - s[0] for s in seg if not s[3])
            print('  f%-6d %-6d  ON %6.1f u / %4.0f f = %.2f   OFF %6.1f u / %4.0f f = %.2f'
                  % (a, b, don, n_on, don / n_on if n_on else 0.0,
                     doff, n_off, doff / n_off if n_off else 0.0))
            i = j + 1

    if args.tsv:
        with io.open(args.tsv, 'w', encoding='utf-8') as fh:
            fh.write('frame\tx\ty\tz\tx80899110\tz80899110\tdist\terr\tyaw\tlx\trx\tmode\t'
                     'cor\tfc\tfv\trate\n')
            for r in rows:
                fh.write('%d\t%.2f\t%.2f\t%.2f\t%.2f\t%.2f\t%.1f\t%.1f\t%.1f\t%.0f\t%.0f\t%d\t%s\t%s\t%d\t%s\n'
                         % (r[0], r[1], r[2], r[3], r[4], r[5], r[6], r[7], r[8], r[9], r[10], r[11],
                            '' if r[12] is None else '%d' % r[12],
                            '' if r[13] is None else '%.1f' % r[13], r[14],
                            '' if r[15] is None else '%.2f' % r[15]))
        print('\nseries written to %s' % args.tsv)

    # ---- transitions and the game's own telemetry across the walk -----------------------------
    trans = [l for l in text.splitlines() if l.startswith('[DumpAtPc]')]
    print('\nmap-transition PCs fired: %d' % len(trans))
    for l in trans[:5]:
        print('  ' + l)

    if not args.dumps:
        return 0

    # ---- the barrier's node and the world's variables at the dumped frames ---------------------
    node, world = {}, {}
    for path_ in glob.glob(os.path.join(MEMDUMP_DIR, 'memdump_f*.bin')):
        m = re.search(r'memdump_f(\d+)_([0-9A-Fa-f]+)_([0-9A-Fa-f]+)\.bin$', path_)
        if not m:
            continue
        fr, base = int(m.group(1)), int(m.group(2), 16)
        d = open(path_, 'rb').read()
        if base == NODE_BASE:
            node[fr] = d
        elif base == WORLD:
            world[fr] = d
    if not node and not world:
        print('\nno node/world dumps in build/recomp - run with TLS_MEM_DUMP_BIN to fill this in')
        return 0

    if node:
        print('\nbarrier node 0x%08X (gmk::FragileObject 1015):' % NODE_BASE)
        print('  %-7s %-8s %-10s %-9s %-7s' % ('frame', 'state', 'durability', 'threshold', 'active'))
        for fr in sorted(node):
            d = node[fr]
            vals = {off: struct.unpack('>I', d[off:off + 4])[0] for off in NODE_OFF}
            print('  %-7d %-8d %-10d %-9d %-7d' % (fr, vals[0x54], vals[0x27C], vals[0x280], vals[0x288]))
    if world:
        print('\nworld variables/flags (0x%08X):' % WORLD)
        print('  %-7s %-8s %-9s %-12s %-12s' % ('frame', 'var=D2', 'var=8C', 'cont(+0x94)', 'cursor(+0x90)'))
        for fr in sorted(world):
            d = world[fr]
            v = lambda i: struct.unpack('>I', d[VARS_OFF + i * 4:VARS_OFF + i * 4 + 4])[0]
            # the sequence object is 0x815C16C0, not the world object; the containers below are read
            # from the world dump only if they fall inside it, otherwise reported as '-'
            print('  %-7d %-8d %-9d %-12s %-12s' % (fr, v(0xD2), v(0x8C), '-', '-'))
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
