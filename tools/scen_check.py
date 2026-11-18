"""scen_check.py - is the SCENARIO COMMAND RECORD advancing, or is the script waiting?

WHY THIS EXISTS (2026-11-18, fourteenth session): 27j found that the scenario command dispatcher
(`fn_8039CF8C`, called per frame by `fn_80399148`) is handed the **same 64-byte record** `00000017 ...`
at `0x923E24E0` every ~2 frames.  If that record is byte-identical at every sampled frame of a long run,
the scenario script is **waiting for something** and no amount of walking can fire a map transition -
which is a decisive negative and redirects the search to whatever sets that flag.  If it changes, the
script is advancing and the change is a script-level progress signal.

Usage:
    python tools/scen_check.py            (reads build/recomp/memdump_f*_923E24E0_40.bin)
    python tools/scen_check.py --addr 923E24E0 --len 40
"""
import argparse
import glob
import os
import re
import sys


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--addr', default='923E24E0')
    ap.add_argument('--dir', default='build/recomp')
    args = ap.parse_args()
    addr = int(args.addr, 16)

    rows = {}
    for path in glob.glob(os.path.join(args.dir, 'memdump_f*_%08X_*.bin' % addr)):
        m = re.search(r'memdump_f(\d+)_([0-9A-Fa-f]+)_([0-9A-Fa-f]+)\.bin$', path)
        if m:
            rows[int(m.group(1))] = open(path, 'rb').read()
    if not rows:
        print('no dumps of 0x%08X in %s' % (addr, args.dir))
        return 1

    print('scenario record 0x%08X - %d frames' % (addr, len(rows)))
    first = None
    identical = True
    for fr in sorted(rows):
        d = rows[fr]
        print('  f=%-6d %s' % (fr, d[:64].hex()))
        if first is None:
            first = d
        elif d != first:
            identical = False
            # where do the two differ?
            diff = [i for i in range(min(len(d), len(first))) if d[i] != first[i]]
            print('         differs at %s' % ', '.join('+0x%02X' % i for i in diff[:12]))
    print()
    if identical:
        print('RESULT: the record is BYTE-IDENTICAL at every sampled frame -> the scenario script is WAITING.')
        print('        (no amount of walking can fire a transition from here; find what sets this record)')
    else:
        print('RESULT: the record CHANGES -> the scenario script is advancing; the changes are script progress.')
    return 0


if __name__ == '__main__':
    sys.exit(main())
