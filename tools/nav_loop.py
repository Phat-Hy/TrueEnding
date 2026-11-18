"""nav_loop.py - closed-loop navigation for phase 6, meant to run UNATTENDED.

WHY THIS EXISTS (2026-11-18, fourteenth session): the field can now be measured - the camera's view
matrix is at *(0x8087EFB4)+0x15C (0x80D2313C) and quest manager 2624's target is the PLAYER's own
position (dossier 5z 27aq/27at) - and a scripted leg moves him a measured distance (LUP ~0.30
units/frame, LRIGHT ~0.11 deg/frame, 27at/27au).  So steering is arithmetic, not guesswork: run a leg,
read where he ended and which way he faces, compute the bearing to the target, rewrite the leg, repeat.

ONE RUN = ONE LEG.  Every run replays the same 24-entry prefix (identical up to guest 14 500), then a
leg this tool owns, then idle.  The shot list, the frame count and the eight memdump frames are the
SAME in every iteration, so the only variable between runs is the leg - which is 27ai's rule, and it is
what makes the measurements comparable.

MEASUREMENTS PER RUN (all from `TLS_MEM_DUMP_BIN`, big-endian guest memory):
  * 0x80D2313C,0x30          camera view matrix -> eye = -R^T t and forward = -row2
  * 0x816BC000,0x8000        manager 2624 -> kind, +0xC0 target (= the PLAYER), objective +0x18
  * 0x8164E000,0x8000        manager 2589 -> kind, target (the fixed objective this loop aims at)
  * 0x816B0000,0xC000        manager 2622 -> kind, target
and `TLS_DUMP_AT_PC` is armed on the three transition PCs, so a map transition is logged and ends the
loop instead of being missed.

STOP CONDITIONS: within --tol units of the target; a transition PC fires; --iters exhausted; or three
iterations with no improvement (`stuck`), which is recorded rather than hidden.

Usage (one phase, unattended):
    python tools/nav_loop.py --iters 20 --target 22.81,0,-368.17 --tag A
"""
import argparse
import glob
import io
import math
import os
import re
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MEMDUMP_DIR = os.path.join(ROOT, 'build', 'recomp')

# The 24-entry prefix the whole session has used; identical up to guest 14 500, which is where the leg
# begins.  Kept in one place so every iteration is the same instrument.
PREFIX = ('600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,'
          '1800-1812:A,3900-5100:LUP,5200-5450:A,6300-6550:A,6600-7100:LRIGHT,7100-8800:LUP,'
          '8900-9100:A,10000-10200:A,10200-10700:LRIGHT,10700-12600:LUP,12700-12900:A,13800-14000:A,'
          '14000-14500:LRIGHT')

LEG_START = 14500
APPROACH = (LEG_START, 15000, 'LUP')      # the approach every leg keeps (27at's route)
FRAMES = 25000                            # constant: one instrument
SHOTS = '19500'                           # constant: a changing shot list moves the trajectory (27ag)
DUMP_FRAMES = '15000:17000:19000:20000:21000:22000:23000:24000'

RANGES = [
    ('0x80D2313C', 0x30),      # camera view matrix
    ('0x816BC000', 0x8000),    # 2624 (player) + 2623
    ('0x8164E000', 0x8000),    # 2589 + 2590
    ('0x816B0000', 0xC000),    # 2622
]
TRANSITION_PCS = '80370B78,8036F268,80370F8C'

# THE STEERING CONSTANTS ARE NOT VERIFIED, AND THE SESSION THAT TRIED TO VERIFY THEM IS RECORDED HERE
# (2026-11-19, sixteenth session, dossier 5z 27bb).  TURN_DEG_PER_FRAME carries 27at/27au's 0.11 while
# 27aw records the turn rate as "0.91 deg/frame, not 0.11" - an 8x disagreement that makes every computed
# turn overshoot or undershoot, which is what the old tag-B rows below show (the loop walks between
# (-84,-83), (23.8,-299) and (90,-179) instead of converging).  THREE runs were spent trying to measure it
# and NONE could: the field's first `LUP` windows (3 900-5 100) do not move the player at all, and the
# position series at 7 600-9 200 is not input-driven walking either (it moves him 1.3 units per 300 frames,
# then 0.33-0.65 units per FRAME - faster than the 0.30 walk - and puts him back on the field's start
# position (-9.52, 0, -267.00) at frame 9 000).  So either the intro drives him until control is handed
# over LATER than `Seq: Game`, or quest 2624's target is not the player outside a stall (27at only
# established it at one).  Either way: **a leg's `moved` column is the first thing to read** - a leg whose
# displacement is under a few units measured nothing, whatever the distance column says.
TURN_DEG_PER_FRAME = 0.11     # 27at/27au, first order - DISPUTED, see 5z 27bb
WALK_UNITS_PER_FRAME = 0.30   # 27at/27au, first order - reproduced (0.31 u/frame, p8_turn1)

# quest id -> manager address (27am, anchored every run); 2624's target is the player
MANAGERS = {2622: 0x816B59C0, 2623: 0x816B90E0, 2624: 0x816BC4C0, 2589: 0x8164ED00, 2590: 0x81652300}


def f(d, o):
    return struct.unpack('>f', d[o:o + 4])[0]


def u(d, o):
    return struct.unpack('>I', d[o:o + 4])[0]


def load_windows():
    """{base: {frame: bytes}} for the memdump files of the last run."""
    out = {}
    for path in glob.glob(os.path.join(MEMDUMP_DIR, 'memdump_f*.bin')):
        m = re.search(r'memdump_f(\d+)_([0-9A-Fa-f]+)_([0-9A-Fa-f]+)\.bin$', path)
        if not m:
            continue
        out.setdefault(int(m.group(2), 16), {})[int(m.group(1))] = open(path, 'rb').read()
    return out


def camera_series(wins):
    """[(frame, eye, forward)] from the view-matrix window, oldest first."""
    win = wins.get(0x80D2313C)
    if not win:
        return []
    out = []
    for fr in sorted(win):
        d = win[fr]
        if len(d) < 48:
            continue
        m = [[f(d, r * 16 + c * 4) for c in range(4)] for r in range(3)]
        t = [m[r][3] for r in range(3)]
        eye = [-sum(m[r][c] * t[r] for r in range(3)) for c in range(3)]
        # forward: the camera looks along -row2 (row-major view matrix, row-vector convention)
        fwd = [-m[2][0], -m[2][1], -m[2][2]]
        n = math.sqrt(sum(v * v for v in fwd)) or 1.0
        out.append((fr, eye, [v / n for v in fwd]))
    return out


def quest_series(wins, quest):
    """[(frame, kind, target, obj_translation)] for one quest, oldest first."""
    base = MANAGERS[quest] & ~0xFFFF
    # the manager lives inside a dumped window; find the window that contains it
    addr = MANAGERS[quest]
    for wbase, win in wins.items():
        if wbase <= addr < wbase + max(len(d) for d in win.values()):
            out = []
            for fr in sorted(win):
                d = win[fr]
                off = addr - wbase
                if off + 0x660 > len(d):
                    continue
                obj = u(d, off + 0x648)
                kind = u(d, off + 0x2DC)
                tgt = (f(d, off + 0xC4), f(d, off + 0xD4), f(d, off + 0xE4))
                ot = None
                for b2, w2 in wins.items():
                    if b2 <= obj < b2 + max(len(x) for x in w2.values()):
                        o2 = obj - b2
                        dd = w2.get(fr)
                        if dd and o2 + 0x50 <= len(dd):
                            ot = (f(dd, o2 + 0x24), f(dd, o2 + 0x34), f(dd, o2 + 0x44))
                        break
                out.append((fr, kind, tgt, ot))
            return out
    return []


def build_spec(back, turn_frames, turn_dir, walk_frames, turn2=0, dir2='LLEFT', walk2=0,
               turn3=0, dir3='LLEFT', walk3=0):
    """The leg: approach (fixed), back out, turn, walk, [turn2, walk2], then idle to FRAMES.

    A SECOND turn+walk exists because one is not enough in a cave: measured 2026-11-18, a leg ending at
    (23.81, 0.00, -298.95) is blocked by a wall for any walk length, while 8 degrees less turn at the
    same walk reaches (65.51, 0.00, -555.14) - i.e. the corridor is a narrow bearing, and the target is
    then reached by a second, shorter leg from inside it."""
    segs = ['%d-%d:%s' % APPROACH]
    cur = APPROACH[1]
    if back > 0:
        segs.append('%d-%d:LDOWN' % (cur, cur + back))
        cur += back
    if turn_frames > 0:
        segs.append('%d-%d:%s' % (cur, cur + turn_frames, turn_dir))
        cur += turn_frames
    if walk_frames > 0:
        segs.append('%d-%d:LUP' % (cur, cur + walk_frames))
        cur += walk_frames
    if turn2 > 0:
        segs.append('%d-%d:%s' % (cur, cur + turn2, dir2))
        cur += turn2
    if walk2 > 0:
        segs.append('%d-%d:LUP' % (cur, cur + walk2))
        cur += walk2
    if turn3 > 0:
        segs.append('%d-%d:%s' % (cur, cur + turn3, dir3))
        cur += turn3
    if walk3 > 0:
        segs.append('%d-%d:LUP' % (cur, cur + walk3))
        cur += walk3
    return PREFIX + ',' + ','.join(segs), cur


def angle_between(a, b):
    """Signed angle in degrees from a to b, about +y (positive = turn right)."""
    dot = a[0] * b[0] + a[2] * b[2]
    det = a[2] * b[0] - a[0] * b[2]
    return math.degrees(math.atan2(det, dot))


def run_leg(tag, it, spec, logdir):
    """One pinned run through shot_arm.ps1; output goes to FILES (no pipe capture)."""
    log = os.path.join('logs_ap', 'nav_%s_%02d.log' % (tag, it))
    env = dict(os.environ)
    env['TLS_MEM_DUMP_BIN'] = ';'.join('%s,0x%X,%s' % (a, n, DUMP_FRAMES) for a, n in RANGES)
    env['TLS_DUMP_AT_PC'] = TRANSITION_PCS + ':r3:100:1:5000'
    env.pop('TLS_DUMP_AT_PC_EVERY', None)
    env.pop('TLS_AURORA_SHARED_PIPE', None)
    # CLEAR THE PREVIOUS RUN'S DUMPS FIRST. load_windows() reads every memdump_f*.bin in the
    # directory, so without this a leg's series is a MIXTURE of its own frames and stale frames from
    # earlier runs - measured 2026-11-18: the same leg read 55.3 units in one run and 507.3 in the
    # next, and the "last frame" came from a different run entirely. A tool that labels its own
    # evidence can lie exactly this way.
    for stale in glob.glob(os.path.join(MEMDUMP_DIR, 'memdump_f*.bin')):
        try:
            os.remove(stale)
        except OSError:
            pass
    cmd = ['pwsh', '-NoProfile', '-File', 'tools/shot_arm.ps1', '-Log', log,
           '-Arm', 'nav_loop %s iter %d' % (tag, it), '-Frames', str(FRAMES),
           '-Shots', SHOTS, '-ScriptSpec', spec]
    outp = log + '.console.txt'
    with io.open(outp, 'w', encoding='utf-8', errors='replace') as fh:
        rc = subprocess.call(cmd, cwd=ROOT, env=env, stdout=fh, stderr=subprocess.STDOUT)
    return rc, log


def read_log_text(path):
    try:
        return io.open(path, encoding='utf-8', errors='replace').read()
    except OSError:
        return ''


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--iters', type=int, default=10)
    ap.add_argument('--target', default='22.81,0,-368.17')
    ap.add_argument('--tag', default='A')
    ap.add_argument('--tol', type=float, default=15.0)
    ap.add_argument('--start-turn', type=int, default=1600)
    ap.add_argument('--start-walk', type=int, default=600)
    ap.add_argument('--back', type=int, default=600)
    args = ap.parse_args()

    tx, ty, tz = [float(v) for v in args.target.split(',')]
    os.makedirs(os.path.join(ROOT, 'logs_ap', 'nav_scripts'), exist_ok=True)
    tsv = os.path.join(ROOT, 'logs_ap', 'nav_loop.tsv')
    if not os.path.exists(tsv):
        io.open(tsv, 'w', encoding='utf-8').write(
            'tag\titer\tframes\tback\tturn\tdir\twalk\tplayer_x\tplayer_y\tplayer_z\tdist\t'
            'kind2624\tkind2589\tobj2589\tstuck\ttransition\tnote\n')

    back, turn, walk = args.back, args.start_turn, args.start_walk
    direction = 'LRIGHT'
    prev = None
    no_progress = 0

    for it in range(args.iters):
        spec, leg_end = build_spec(back, turn, direction, walk)
        io.open(os.path.join(ROOT, 'logs_ap', 'nav_scripts', '%s_%02d.txt' % (args.tag, it)),
                'w', encoding='utf-8').write(spec + '\n')
        print('[%s %02d] leg: back=%d turn=%d %s walk=%d (ends %d)' % (args.tag, it, back, turn, direction, walk, leg_end))
        sys.stdout.flush()

        rc, log = run_leg(args.tag, it, spec, 'logs_ap')
        text = read_log_text(log)
        # the handover line is printed by shot_arm to the CONSOLE, not into the runner log
        console = read_log_text(log + '.console.txt')
        if 'handover: guest frame 1680' not in console:
            print('[%s %02d] handover not 1680 - run is not evidence, stopping' % (args.tag, it))
            sys.stdout.flush()
            return 2
        transition = '[DumpAtPc] pc=0x80370B78' in text or '[DumpAtPc] pc=0x8036F268' in text or \
                     '[DumpAtPc] pc=0x80370F8C' in text

        wins = load_windows()
        cam = camera_series(wins)
        q2624 = quest_series(wins, 2624)
        q2589 = quest_series(wins, 2589)
        if not cam or not q2624:
            print('[%s %02d] no camera/2624 data - stopping' % (args.tag, it))
            sys.stdout.flush()
            return 3

        # player = 2624's target (dossier 27at); facing from the camera at the same frame
        fr_last = q2624[-1][0]
        cam_at = [c for c in cam if c[0] <= fr_last][-1]
        px, py, pz = q2624[-1][2]
        fwd = cam_at[2]
        dist = math.hypot(tx - px, tz - pz)

        k2624 = q2624[-1][1]
        k2589 = q2589[-1][1] if q2589 else -1
        o2589 = q2589[-1][2] if q2589 else (0, 0, 0)
        o2589_s = '(%.2f,%.2f,%.2f)' % o2589

        # DID THIS LEG MOVE AT ALL, AND DID IT *WALK*? (2026-11-19, 5z 27bb.) The distance column says
        # where the player is, not whether the script moved him: measured this session, the field's early
        # `LUP` windows move him 0 units and the 7 600-9 200 series is not input-driven at all, so a leg
        # can "improve its distance" while the character never takes a step. `moved` is the displacement
        # across this run's own dumped frames - the cheap lie-detector for every steering conclusion.
        # And it is not enough on its own: at the dead end a `LDOWN` put the field into something that
        # moves him 230-270 units between dumps 280-400 frames apart (0.67-0.83 u/frame, 2-3x the fastest
        # measured walk) while the captures at those frames show DIFFERENT SCENES (luma 19.5 vs 135.1), so
        # `rate` above ~0.6 u/frame means a cutscene, not steering, and the leg is not a steering result.
        p_first = q2624[0][2]
        fr_span = max(1, q2624[-1][0] - q2624[0][0])
        moved = math.hypot(px - p_first[0], pz - p_first[2])
        rate = moved / fr_span

        stuck = ''
        if prev is not None and abs(px - prev[0]) + abs(pz - prev[1]) < 5.0:
            no_progress += 1
            stuck = 'yes' if no_progress >= 2 else 'maybe'
        else:
            no_progress = 0
        prev = (px, pz)

        note = ''
        if transition:
            note = 'TRANSITION PC FIRED - phase 6'
        elif dist <= args.tol:
            note = 'ARRIVED'
        elif moved < 5.0:
            note = 'LEG DID NOT WALK (moved %.1f)' % moved
        elif rate > 0.60:
            note = 'MOVED %.0f AT %.2f u/f - a CUTSCENE, not steering' % (moved, rate)

        with io.open(tsv, 'a', encoding='utf-8') as fh:
            fh.write('%s\t%d\t%d\t%d\t%d\t%s\t%d\t%.2f\t%.2f\t%.2f\t%.1f\t%d\t%d\t%s\t%s\t%s\t%s\n'
                     % (args.tag, it, leg_end, back, turn, direction, walk, px, py, pz, dist,
                        k2624, k2589, o2589_s, stuck, 'yes' if transition else 'no', note))
        print('[%s %02d] player=(%.1f,%.1f,%.1f) eye=(%.1f,%.1f,%.1f) dist=%.1f moved=%.1f rate=%.2f kind2624=%d k2589=%d %s'
              % (args.tag, it, px, py, pz, cam_at[1][0], cam_at[1][1], cam_at[1][2], dist, moved, rate,
                 k2624, k2589, note))
        sys.stdout.flush()

        if transition:
            print('TRANSITION - stopping the loop')
            return 0
        if dist <= args.tol:
            print('ARRIVED within %.1f units - stopping' % args.tol)
            return 0
        if no_progress >= 3:
            print('no progress three times - stopping (stuck at %.1f units)' % dist)
            return 4

        # ---- the correction: steer the bearing, then the distance --------------------------------
        want = [tx - px, 0.0, tz - pz]
        n = math.hypot(want[0], want[2]) or 1.0
        want = [want[0] / n, 0.0, want[2] / n]
        delta = angle_between(fwd, want)          # + = target is to the right
        direction = 'LRIGHT' if delta >= 0 else 'LLEFT'
        turn = int(max(0, min(2400, abs(delta) / TURN_DEG_PER_FRAME)))
        if abs(delta) < 6:
            turn = 0
        walk = int(max(0, min(3000, dist / WALK_UNITS_PER_FRAME)))
        if walk < 60:
            walk = 60

    print('iterations exhausted')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
