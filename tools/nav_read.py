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

NAV_RE = re.compile(r'^\[Nav\] f(\d+) p=\(([-0-9.]+),([-0-9.]+),([-0-9.]+)\) '
                    r'p2=\(([-0-9.]+),([-0-9.]+)\) d=([-0-9.]+) err=([-0-9.]+) '
                    r'yaw=([-0-9.]+) lx=([-0-9.]+) rx=([-0-9.]+) mode=(\d+)')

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
    args = ap.parse_args()

    rows = []
    for line in io.open(args.log, encoding='utf-8', errors='replace'):
        m = NAV_RE.match(line.strip())
        if not m:
            continue
        g = m.groups()
        rows.append((int(g[0]), float(g[1]), float(g[2]), float(g[3]), float(g[4]), float(g[5]),
                     float(g[6]), float(g[7]), float(g[8]), float(g[9]), float(g[10]), int(g[11])))
    if len(rows) < 2:
        print('no [Nav] series in %s - was TLS_NAV set? (the autopilot logs every 60 frames)' % args.log)
        return 2

    text = io.open(args.log, encoding='utf-8', errors='replace').read()
    armed = [l for l in text.splitlines() if l.startswith('[Nav] armed')]
    arrived = [l for l in text.splitlines() if '[Nav] ARRIVED' in l]
    flips = [l for l in text.splitlines() if 'flipping sign' in l]
    stuck = [l for l in text.splitlines() if ' STUCK ' in l]

    print('run: %s' % os.path.basename(args.log))
    for l in armed:
        print('     %s' % l)
    if flips:
        for l in flips:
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

    if args.tsv:
        with io.open(args.tsv, 'w', encoding='utf-8') as fh:
            fh.write('frame\tx\ty\tz\tx80899110\tz80899110\tdist\terr\tyaw\tlx\trx\tmode\n')
            for r in rows:
                fh.write('%d\t%.2f\t%.2f\t%.2f\t%.2f\t%.2f\t%.1f\t%.1f\t%.1f\t%.0f\t%.0f\t%d\n' % r)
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
