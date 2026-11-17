"""nav_sweep.py - empirical leg search: hold one parameter, sweep the other, keep the best.

WHY THIS EXISTS (2026-11-18, fourteenth session): nav_loop.py adjusts TURN and WALK together and
oscillated in a cave (304 -> 69 -> 201 units) because the terrain deflects the walk, so a
rotation+straight-line model fits only to 104 units.  This tool does not model anything: it runs a
LIST of (turn, direction, walk) legs, measures where each one ends (quest 2624's target = the player,
dossier 27at), and reports the distances - so the best leg is a measurement, not an estimate.

Everything else is nav_loop's instrument: the same prefix, the same frame count, the same shot list,
the same eight memdump frames, the same pinned launcher, the same transition probe.

Usage:
    python tools/nav_sweep.py --tag D --target 22.81,0,-368.17 --pairs "887:LLEFT:1100,887:LLEFT:1200,887:LLEFT:1300"
"""
import argparse
import io
import math
import os
import sys

import nav_loop as N


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--pairs', required=True, help='turn:DIR:walk[,turn:DIR:walk...]')
    ap.add_argument('--target', default='22.81,0,-368.17')
    ap.add_argument('--tag', default='D')
    ap.add_argument('--back', type=int, default=600)
    args = ap.parse_args()

    tx, ty, tz = [float(v) for v in args.target.split(',')]
    legs = []
    for p in args.pairs.split(','):
        turn, d, walk = p.split(':')
        legs.append((int(turn), d, int(walk)))

    tsv = os.path.join(N.ROOT, 'logs_ap', 'nav_sweep.tsv')
    if not os.path.exists(tsv):
        io.open(tsv, 'w', encoding='utf-8').write(
            'tag\titer\tback\tturn\tdir\twalk\tplayer_x\tplayer_y\tplayer_z\tdist\tkind2624\tkind2589\ttransition\n')

    best = None
    for it, (turn, d, walk) in enumerate(legs):
        spec, end = N.build_spec(args.back, turn, d, walk)
        os.makedirs(os.path.join(N.ROOT, 'logs_ap', 'nav_scripts'), exist_ok=True)
        io.open(os.path.join(N.ROOT, 'logs_ap', 'nav_scripts', '%s_%02d.txt' % (args.tag, it)),
                'w', encoding='utf-8').write(spec + '\n')
        print('[%s %02d] turn=%d %s walk=%d (ends %d)' % (args.tag, it, turn, d, walk, end))
        sys.stdout.flush()

        rc, log = N.run_leg(args.tag, it, spec, 'logs_ap')
        console = N.read_log_text(os.path.join(N.ROOT, log + '.console.txt'))
        if 'handover: guest frame 1680' not in console:
            print('[%s %02d] handover not 1680 - not evidence, skipping' % (args.tag, it))
            continue
        text = N.read_log_text(os.path.join(N.ROOT, log))
        transition = any('[DumpAtPc] pc=0x' + pc in text for pc in ('80370B78', '8036F268', '80370F8C'))

        wins = N.load_windows()
        cam = N.camera_series(wins)
        q24 = N.quest_series(wins, 2624)
        q89 = N.quest_series(wins, 2589)
        if not cam or not q24:
            print('[%s %02d] no data - skipping' % (args.tag, it))
            continue
        px, py, pz = q24[-1][2]
        dist = math.hypot(tx - px, tz - pz)
        k24 = q24[-1][1]
        k89 = q89[-1][1] if q89 else -1

        with io.open(tsv, 'a', encoding='utf-8') as fh:
            fh.write('%s\t%d\t%d\t%d\t%s\t%d\t%.2f\t%.2f\t%.2f\t%.1f\t%d\t%d\t%s\n'
                     % (args.tag, it, args.back, turn, d, walk, px, py, pz, dist, k24, k89,
                        'yes' if transition else 'no'))
        print('[%s %02d] player=(%.1f,%.1f,%.1f) dist=%.1f kind2624=%d k2589=%d%s'
              % (args.tag, it, px, py, pz, dist, k24, k89, ' TRANSITION' if transition else ''))
        sys.stdout.flush()

        if transition:
            print('TRANSITION PC FIRED - stopping the sweep (phase 6)')
            return 0
        if best is None or dist < best[0]:
            best = (dist, turn, d, walk, (px, py, pz))

    if best:
        print('\nBEST: dist=%.1f  turn=%d %s walk=%d  end=(%.1f,%.1f,%.1f)'
              % (best[0], best[1], best[2], best[3], best[4][0], best[4][1], best[4][2]))
    return 0


if __name__ == '__main__':
    sys.exit(main())
