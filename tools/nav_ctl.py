"""nav_ctl.py - ONE run that settles the CONTROL MODEL (camera-relative or character-relative).

WHY THIS EXISTS (2026-11-19, seventeenth session, dossier 5z 27bb): five runs of the navigation
toolkit could not measure a turn constant, and the reason written down at the end of the sixteenth
session is a hypothesis - that the left stick moves the character in CAMERA space (`LUP` along the
camera's forward, `LLEFT`/`LRIGHT` strafe at full speed) while the camera is turned with the RIGHT
stick (`RLEFT`/`RRIGHT`).  If that is true, every `LRIGHT`-turns-the-character leg this project has
ever run was a STRAFE, which would explain the 0.11-vs-0.91 dispute, the curved headings and the
"walk rate" that ranges 0.22-0.85 u/frame, and it would replace the whole steering model.

The test is a single run off the SAME 20-entry prefix `nav_loop.py` uses (identical up to guest
14 500, so it is directly comparable to p8_turn4's measured positions), then a small ladder of
windows that each answer one question:

  LUP     baseline - is he walking at all where the prefix leaves him?
  LRIGHT  LEFT stick right, alone.  A turn moves him ~0 units and rotates the camera (if the camera
          follows him); a strafe moves him SIDEWAYS in the camera frame at walking speed.  The run
          separates the two by decomposing his displacement in the camera's own (forward, right)
          basis, and by reading the camera yaw before and after.
  LUP     did the facing change?  The heading of THIS leg is the answer.
  RRIGHT  RIGHT stick right, alone.  The character should not move; the camera yaw should change.
  LUP     walks along the new camera forward - the operational meaning of "the camera steers".
  ZL      the tutorial card's own instruction ("Press ZL to reset the camera behind the player") -
          does one press snap the camera behind him?
  LUP     and this is the walk after the snap.

MEASUREMENT, and what makes it honest: every number comes from the guest's own memory, not from
the camera's yaw alone.  The player is quest 2624's target (`+0xC4/+0xD4/+0xE4`, dossier 27at) and
the camera is the view matrix at `*(0x8087EFB4)+0x15C` (27aq).  A leg is only read as steering when
its own `moved`/`rate` sit in the walking band 0.2-0.5 u/frame (validity rule xviii, 27bb) - above
0.60 is labelled a CUTSCENE and below 5 units LEG DID NOT WALK, exactly as `nav_loop.py` does.

THE DUMP LIMIT IS THE INSTRUMENT'S SHAPE: `TLS_MEM_DUMP_BIN` allows at most 8 frames per range and
4 ranges (recomp/host_runner.c, HOST_MEM_DUMP_BIN_MAX_*), so 16 samples is the maximum in one run.
They are spent as two ranges per address - camera at A and B, player at A and B - and the sample
frames below are chosen to BRACKET each window, not to be evenly spaced, so every window has a
before and an after.

Usage:
    python tools/nav_ctl.py --dry-run                     # print the spec, launch nothing
    python tools/nav_ctl.py --frames 16200 --tag p8_ctl1  # the run (pinned)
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

# The 20 entries `nav_loop.py` replays; identical up to guest 14 500. Deliberately copied rather
# than imported: a control run that silently changed with nav_loop's PREFIX would not be comparable
# to p8_turn4, and the two tools are allowed to move independently.
PREFIX = ('600-612:A,900-912:A,1200-1212:A,1440-1452:UP,1500-1512:A,1600-1612:A,1700-1712:A,'
          '1800-1812:A,3900-5100:LUP,5200-5450:A,6300-6550:A,6600-7100:LRIGHT,7100-8800:LUP,'
          '8900-9100:A,10000-10200:A,10200-10700:LRIGHT,10700-12600:LUP,12700-12900:A,'
          '13800-14000:A,14000-14500:LRIGHT')

# The ladder. (start, end, input) - windows are inclusive and contiguous from 14 500.
# Keep the LRIGHT/RRIGHT windows at the SAME length: their rates are compared directly.
WINDOWS = [
    (14500, 14700, 'LUP'),
    (14700, 15000, 'LRIGHT'),
    (15000, 15200, 'LUP'),
    (15200, 15400, 'RRIGHT'),
    (15400, 15600, 'LUP'),
    (15600, 15612, 'ZL'),
    (15612, 15900, 'LUP'),
]

# 16 sample frames, bracketing every window boundary. Two ranges per address (8 frames each).
DUMP_A = '14000:14400:14500:14600:14700:14800:14900:15000'
DUMP_B = '15100:15200:15300:15400:15500:15600:15612:15900'

CAMERA = ('0x80D2313C', 0x30)     # view matrix -> eye, forward (27aq)
PLAYER = ('0x816BC000', 0x8000)   # manager 2624 -> target = the player (27at)
PLAYER_OFF = 0x816BC4C0 - 0x816BC000
TRANSITION_PCS = '80370B78,8036F268,80370F8C'
WALK_LO, WALK_HI = 0.20, 0.50     # validity rule xviii


def f32(d, o):
    return struct.unpack('>f', d[o:o + 4])[0]


def u32(d, o):
    return struct.unpack('>I', d[o:o + 4])[0]


def build_spec(windows):
    segs = [PREFIX] + ['%d-%d:%s' % w for w in windows]
    return ','.join(segs), windows[-1][1]


def clear_dumps():
    """A run's series must be its OWN: load_windows() globs the directory, so a stale dump from an
    earlier run mixes into the series (measured 2026-11-18, nav_loop.py's note)."""
    for stale in glob.glob(os.path.join(MEMDUMP_DIR, 'memdump_f*.bin')):
        try:
            os.remove(stale)
        except OSError:
            pass


def run_arm(tag, spec, frames, shots, log):
    env = dict(os.environ)
    env['TLS_MEM_DUMP_BIN'] = '%s,0x%X,%s;%s,0x%X,%s;%s,0x%X,%s;%s,0x%X,%s' % (
        CAMERA[0], CAMERA[1], DUMP_A, PLAYER[0], PLAYER[1], DUMP_A,
        CAMERA[0], CAMERA[1], DUMP_B, PLAYER[0], PLAYER[1], DUMP_B)
    env['TLS_DUMP_AT_PC'] = TRANSITION_PCS + ':r3:100:1:5000'
    env.pop('TLS_DUMP_AT_PC_EVERY', None)
    env.pop('TLS_AURORA_SHARED_PIPE', None)
    clear_dumps()
    cmd = ['pwsh', '-NoProfile', '-File', 'tools/shot_arm.ps1', '-Log', log,
           '-Arm', 'nav_ctl %s' % tag, '-Frames', str(frames),
           '-Shots', shots, '-ScriptSpec', spec]
    outp = log + '.console.txt'
    with io.open(outp, 'w', encoding='utf-8', errors='replace') as fh:
        rc = subprocess.call(cmd, cwd=ROOT, env=env, stdout=fh, stderr=subprocess.STDOUT)
    return rc


def load_series():
    """[(frame, player, kind, eye, fwd)] sorted by frame; misses are reported, never interpolated."""
    cam, ply = {}, {}
    for path in glob.glob(os.path.join(MEMDUMP_DIR, 'memdump_f*.bin')):
        m = re.search(r'memdump_f(\d+)_([0-9A-Fa-f]+)_([0-9A-Fa-f]+)\.bin$', path)
        if not m:
            continue
        fr, base = int(m.group(1)), int(m.group(2), 16)
        d = open(path, 'rb').read()
        if base == int(CAMERA[0], 16) and len(d) >= 48:
            cam[fr] = d
        elif base == int(PLAYER[0], 16) and len(d) >= PLAYER_OFF + 0x660:
            ply[fr] = d
    rows = []
    for fr in sorted(set(cam) & set(ply)):
        c, p = cam[fr], ply[fr]
        m = [[f32(c, r * 16 + k * 4) for k in range(4)] for r in range(3)]
        t = [m[r][3] for r in range(3)]
        eye = [-sum(m[r][k] * t[r] for r in range(3)) for k in range(3)]
        fwd = [-m[2][0], -m[2][1], -m[2][2]]
        n = math.sqrt(fwd[0] ** 2 + fwd[2] ** 2) or 1.0
        o = PLAYER_OFF
        ply_pos = (f32(p, o + 0xC4), f32(p, o + 0xD4), f32(p, o + 0xE4))
        kind = u32(p, o + 0x2DC)
        rows.append((fr, ply_pos, kind, eye, (fwd[0] / n, fwd[1], fwd[2] / n)))
    return rows


def yaw_deg(v):
    """Heading about +y in degrees, 0 = +z, +90 = +x (the convention nav_loop.py prints)."""
    return math.degrees(math.atan2(v[0], v[2]))


def wrap(a):
    while a > 180.0:
        a -= 360.0
    while a <= -180.0:
        a += 360.0
    return a


def label(moved, rate):
    if moved < 5.0:
        return 'LEG DID NOT WALK'
    if rate > 0.60:
        return 'CUTSCENE, not steering'
    if rate < WALK_LO:
        return 'slower than the walking band'
    if rate > WALK_HI:
        return 'faster than the walking band'
    return 'walking band'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--frames', type=int, default=16200)
    ap.add_argument('--tag', default='ctl1')
    ap.add_argument('--shots', default='15500')
    ap.add_argument('--dry-run', action='store_true')
    args = ap.parse_args()

    spec, end = build_spec(WINDOWS)
    entries = spec.count(',') + 1
    print('spec (%d entries, last window ends %d):' % (entries, end))
    print(spec)
    if args.dry_run:
        print('\nwindows:')
        for w in WINDOWS:
            print('  %5d-%5d  %s' % w)
        return 0
    if entries > 128:
        print('FAIL: %d entries exceeds TLS_INPUT_SCRIPT_MAX 128' % entries)
        return 2

    log = os.path.join('logs_ap', 'nav_%s.log' % args.tag)
    rc = run_arm(args.tag, spec, args.frames, args.shots, log)
    console = io.open(log + '.console.txt', encoding='utf-8', errors='replace').read() \
        if os.path.exists(log + '.console.txt') else ''
    if 'handover: guest frame 1680' not in console:
        print('FAIL: handover is not 1680 - this run is not evidence (see %s)' % (log + '.console.txt'))
        return 3
    if 'script: %d of %d entries loaded' % (entries, entries) not in console:
        print('FAIL: the parser did not load all %d entries' % entries)
        return 3

    rows = load_series()
    if len(rows) < 4:
        print('FAIL: only %d complete sample(s) - need camera+player at the same frame' % len(rows))
        return 4

    print('\n%-6s %-24s %-24s %-24s %9s %7s %7s' %
          ('frame', 'player (x,y,z)', 'camera eye', 'camera fwd (n)', 'kind', 'yaw', 'moved'))
    prev = None
    for fr, p, kind, eye, fwd in rows:
        moved = ''
        if prev:
            moved = '%.1f' % math.hypot(p[0] - prev[1][0], p[2] - prev[1][2])
        print('%-6d (%8.2f,%7.2f,%8.2f) (%8.2f,%7.2f,%8.2f) (%6.3f,%6.3f) %9d %7.1f %7s' %
              (fr, p[0], p[1], p[2], eye[0], eye[1], eye[2], fwd[0], fwd[2], kind,
               yaw_deg(fwd), moved))
        prev = (fr, p)

    # ---- per-window displacement, decomposed in the camera frame at the window's START ----------
    def sample_at(fr):
        """The last sample at or before `fr`, else the first after it."""
        best = None
        for r in rows:
            if r[0] <= fr:
                best = r
            elif best is None:
                return r
        return best

    print('\nwindow analysis (camera basis taken at the window start; '
          'right = (fz,-fx) in XZ):')
    print('%-15s %-7s %8s %7s %8s %9s %9s %8s %8s' %
          ('window', 'input', 'moved', 'rate', 'heading', 'along_fwd', 'along_right',
           'dyaw_cam', 'dyaw_ply'))
    out = []
    for (s, e, inp) in WINDOWS:
        a, b = sample_at(s), sample_at(e)
        if a is None or b is None or a[0] == b[0]:
            print('%-15s %-7s  no samples bracketing it (a=%s b=%s)' %
                  ('%d-%d' % (s, e), inp, a[0] if a else '-', b[0] if b else '-'))
            continue
        dx, dz = b[1][0] - a[1][0], b[1][2] - a[1][2]
        dist = math.hypot(dx, dz)
        n = max(1, b[0] - a[0])
        rate = dist / n
        hd = math.degrees(math.atan2(dx, dz)) if dist > 1e-4 else float('nan')
        fx, fz = a[4][0], a[4][2]
        fwd_dot, rgt_dot = fx * dx + fz * dz, fz * dx - fx * dz
        dyaw_cam = wrap(yaw_deg(b[4]) - yaw_deg(a[4]))
        dyaw_ply = wrap(hd - yaw_deg(a[4])) if dist > 1e-4 else float('nan')
        lbl = label(dist, rate)
        print('%-15s %-7s %8.1f %7.3f %8.1f %9.1f %9.1f %8.1f %8s' %
              ('%d-%d' % (s, e), inp, dist, rate, hd, fwd_dot, rgt_dot, dyaw_cam,
               ('%.1f' % dyaw_ply) if dyaw_ply == dyaw_ply else '-'))
        out.append((s, e, inp, a[0], b[0], dist, rate, hd, fwd_dot, rgt_dot, dyaw_cam,
                    dyaw_ply, lbl))

    # ---- the verdict, stated as the numbers that decide it -------------------------------------
    print('\nverdict:')
    d = {inp: r for r in out if r[0] == 14700}
    if 14700 in [r[0] for r in out]:
        r = [x for x in out if x[0] == 14700][0]
        s, e, inp, fa, fb, dist, rate, hd, fwd_dot, rgt_dot, dyaw_cam, dyaw_ply, lbl = r
        print('  LRIGHT alone: moved %.1f (%.2f u/frame), %.0f%% of it along the camera RIGHT, '
              'camera turned %.1f deg -> %s' %
              (dist, rate, (rgt_dot / dist * 100.0) if dist > 1e-6 else 0.0, dyaw_cam, lbl))
        if dist > 5.0 and abs(rgt_dot) > 0.7 * dist:
            print('  => the LEFT stick STRAFES in camera space: movement is CAMERA-RELATIVE.')
        elif dist < 5.0 and abs(dyaw_cam) > 10.0:
            print('  => LRIGHT TURNED the character (camera followed): movement is CHARACTER-RELATIVE.')
        elif dist < 5.0:
            print('  => LRIGHT neither moved him nor turned the camera: the window measured nothing '
                  '(he may be walled); read the next windows before concluding.')
        else:
            print('  => mixed: %.0f%% along right with the camera turning %.0f deg - read the series.'
                  % ((rgt_dot / dist * 100.0) if dist > 1e-6 else 0.0, dyaw_cam))
    rr = [x for x in out if x[0] == 15200]
    if rr:
        s, e, inp, fa, fb, dist, rate, hd, fwd_dot, rgt_dot, dyaw_cam, dyaw_ply, lbl = rr[0]
        print('  RRIGHT alone: camera turned %.1f deg, player moved %.1f (%.2f u/frame) -> %s' %
              (dyaw_cam, dist, rate, lbl))
    zl = [x for x in out if x[0] == 15600]
    if zl:
        s, e, inp, fa, fb, dist, rate, hd, fwd_dot, rgt_dot, dyaw_cam, dyaw_ply, lbl = zl[0]
        print('  ZL: camera turned %.1f deg in 12 frames, player moved %.1f -> %s' %
              (dyaw_cam, dist, 'camera reset' if abs(dyaw_cam) > 5 else 'no observed reset'))

    tsv = os.path.join(ROOT, 'logs_ap', 'nav_ctl.tsv')
    new = not os.path.exists(tsv)
    with io.open(tsv, 'a', encoding='utf-8') as fh:
        if new:
            fh.write('tag\twindow\tinput\tframe_a\tframe_b\tmoved\trate\theading\talong_fwd\t'
                     'along_right\tdyaw_cam\tdyaw_player\tlabel\n')
        for r in out:
            fh.write('%s\t%d-%d\t%s\t%d\t%d\t%.1f\t%.3f\t%.1f\t%.1f\t%.1f\t%.1f\t%.1f\t%s\n' %
                     (args.tag, r[0], r[1], r[2], r[3], r[4], r[5], r[6], r[7], r[8], r[9], r[10],
                      r[11] if r[11] == r[11] else 0.0, r[12]))
    print('\nrun log: %s' % log)
    print('window rows appended to logs_ap/nav_ctl.tsv')
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
