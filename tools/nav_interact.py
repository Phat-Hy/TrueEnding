"""nav_interact.py - the half of 27au's negative that was never tested: STOP at an objective and press A.

WHY THIS EXISTS (2026-11-18, fourteenth session): 27at showed that *passing* within ~20 units of the
fixed objective 2589 at (22.81, 0.00, -368.17) does not advance it, and 27au showed that three `A`
presses at a random standing point change nothing.  The untested case is the obvious one: stand *at*
the objective and interact.  This tool runs one leg that ends at the objective, stops, presses `A`
several times with the objective set sampled every 500 frames, and prints what changed.

It is the same instrument as nav_loop.py (same prefix, same ranges, same transition probe); only the
leg tail and the sample spacing differ, and both are arguments so the run is reproducible.

Usage:
    python tools/nav_interact.py --tag C --back 600 --turn 1346 --walk 671 --at 18400
"""
import argparse
import io
import math
import os
import sys

import nav_loop as N  # the prefix, ranges, probe and parsers live in one place


def build_spec(back, turn, turn_dir, walk, at, presses):
    """approach -> back out -> turn -> walk -> stop at `at` -> A presses every `presses` frames."""
    segs = ['%d-%d:%s' % N.APPROACH]
    cur = N.APPROACH[1]
    if back:
        segs.append('%d-%d:LDOWN' % (cur, cur + back))
        cur += back
    if turn:
        segs.append('%d-%d:%s' % (cur, cur + turn, turn_dir))
        cur += turn
    if walk:
        segs.append('%d-%d:LUP' % (cur, cur + walk))
        cur += walk
    t = max(at, cur)
    for i in range(presses):
        a = t + i * 300
        segs.append('%d-%d:A' % (a, a + 12))
    return N.PREFIX + ',' + ','.join(segs), t + presses * 300


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--tag', default='C')
    ap.add_argument('--back', type=int, default=600)
    ap.add_argument('--turn', type=int, default=1346)
    ap.add_argument('--dir', default='LRIGHT')
    ap.add_argument('--walk', type=int, default=671)
    ap.add_argument('--at', type=int, default=18400, help='guest frame where the walk ends and stopping begins')
    ap.add_argument('--presses', type=int, default=6)
    ap.add_argument('--sample', type=int, default=500, help='objective sampling spacing')
    ap.add_argument('--frames', type=int, default=0)
    args = ap.parse_args()

    spec, end = build_spec(args.back, args.turn, args.dir, args.walk, args.at, args.presses)
    frames = args.frames or (end + 3000)
    # dense sampling from just before the arrival to the end, 8 slots
    start = max(15000, args.at - 1000)
    slots = [start + i * args.sample for i in range(8)]
    dump = ':'.join(str(s) for s in slots)

    log = 'logs_ap/nav_%s_interact.log' % args.tag
    env = dict(os.environ)
    env['TLS_MEM_DUMP_BIN'] = ';'.join('%s,0x%X,%s' % (a, n, dump) for a, n in N.RANGES)
    env['TLS_DUMP_AT_PC'] = N.TRANSITION_PCS + ':r3:100:1:5000'
    env.pop('TLS_DUMP_AT_PC_EVERY', None)
    env.pop('TLS_AURORA_SHARED_PIPE', None)
    cmd = ['pwsh', '-NoProfile', '-File', 'tools/shot_arm.ps1', '-Log', log,
           '-Arm', 'nav_interact %s (stop at %d, %d A presses)' % (args.tag, args.at, args.presses),
           '-Frames', str(frames), '-Shots', str(args.at), '-ScriptSpec', spec]
    print('leg ends at %d, run %d frames, sampling %s' % (end, frames, dump))
    import subprocess
    with io.open(log + '.console.txt', 'w', encoding='utf-8', errors='replace') as fh:
        rc = subprocess.call(cmd, cwd=N.ROOT, env=env, stdout=fh, stderr=subprocess.STDOUT)
    print('shot_arm exit', rc)

    console = N.read_log_text(os.path.join(N.ROOT, log + '.console.txt'))
    if 'handover: guest frame 1680' not in console:
        print('handover not 1680 - run is not evidence')
        return 2
    text = N.read_log_text(os.path.join(N.ROOT, log))
    for pc in ('80370B78', '8036F268', '80370F8C'):
        if '[DumpAtPc] pc=0x' + pc in text:
            print('*** TRANSITION PC %s FIRED - phase 6 ***' % pc)

    wins = N.load_windows()
    cam = N.camera_series(wins)
    print('\ncamera:')
    for fr, eye, fwd in cam:
        print('  f=%-6d eye=(%8.2f %8.2f %9.2f) fwd=(%6.3f %6.3f %6.3f)' % (fr, eye[0], eye[1], eye[2], fwd[0], fwd[1], fwd[2]))

    prev = {}
    for quest in (2624, 2589, 2590, 2622, 2623):
        series = N.quest_series(wins, quest)
        if not series:
            continue
        print('\nquest %d:' % quest)
        for fr, kind, tgt, ot in series:
            change = ''
            if quest in prev:
                pk, pt = prev[quest]
                if kind != pk:
                    change += ' <== KIND %d -> %d' % (pk, kind)
                if pt is not None and math.hypot(tgt[0] - pt[0], tgt[2] - pt[2]) > 3.0:
                    change += ' <== MOVED %.1f' % math.hypot(tgt[0] - pt[0], tgt[2] - pt[2])
            prev[quest] = (kind, tgt)
            print('  f=%-6d kind=%-4d target=(%8.2f %7.2f %9.2f)%s' % (fr, kind, tgt[0], tgt[1], tgt[2], change))
    return 0


if __name__ == '__main__':
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    raise SystemExit(main())
