"""scen_world.py - read the guest's SCENARIO VARIABLE and FLAG arrays out of a world memdump.

WHY THIS EXISTS (2026-11-18, fifteenth session): the scenario scripts the game runs every frame
(`fn_8039CF8C` interpreting the command table at `0x8074F0B0`) read and write two arrays inside the
WORLD object (`wire = *(0x8087F430)`, a 0x5778-byte heap object allocated at boot by `fn_80365730`):

  * `wire + 0x50E4 + id*4`, id 0..255   - "small" variables   (`fn_80370A78`, writer `fn_80370AE4`)
  * `wire + 0x10E4 + id*4`, id 0..4095  - "flags"             (`fn_80370174`, writer `fn_80370320`)

The field's own sequence script (dossier 5z 27az) is four commands long and reads exactly two of
these: `var[0xD2] = <value of list node (id 0x3F7, type 2)>` then `if (var[0xD2] <op> 4)
var[0x8C] = 1`.  The quest ids the objective probe reports (2589, 2590, 2622, 2623, 2624) are also used
as FLAG INDICES by the scenario module (`fn_80399148` tests flag 2590 = 0xA1E when it decides whether
to run a sequence entry), so this one dump answers both "is the script's gate open" and "has the quest
flag the sequence waits on been set".

Usage:
    python tools/scen_world.py --dump build/recomp/memdump_f6000_80B8DCC0_10000.bin --base 0x80B8DCC0
    ... --vars 0x0,0x8C,0xD2 --flags 0xA1D,0xA1E,0xA3E,0xA3F,0xA40 --all-vars --all-flags

The dump must be at least 0x54E4 bytes for both arrays (0x5778 covers the whole object); a short dump
is reported rather than silently truncated.
"""
import argparse
import os
import struct
import sys

VARS_OFF = 0x50E4
VARS_N = 256
FLAGS_OFF = 0x10E4
FLAGS_N = 4096
OBJECT_SIZE = 0x5778

KNOWN_VARS = {
    0x00: 'script var 0',
    0x8C: 'var[0x8C] - the field sequence script sets this to 1 when its IF passes',
    0xD2: 'var[0xD2] - loaded every frame from list node (id 0x3F7, type 2)',
}
KNOWN_FLAGS = {
    0xA1D: 'quest 2589 flag',
    0xA1E: 'quest 2590 flag - fn_80399148 gates a sequence entry on this',
    0xA3E: 'quest 2622 flag',
    0xA3F: 'quest 2623 flag',
    0xA40: 'quest 2624 flag',
}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--dump', required=True)
    ap.add_argument('--base', default='0x80B8DCC0')
    ap.add_argument('--vars', default='0x0,0x8C,0xD2')
    ap.add_argument('--flags', default='0xA1D,0xA1E,0xA3E,0xA3F,0xA40')
    ap.add_argument('--all-vars', action='store_true')
    ap.add_argument('--all-flags', action='store_true')
    args = ap.parse_args()

    base = int(args.base, 0)
    data = open(args.dump, 'rb').read()
    print('dump %s: %d bytes from 0x%08X (world object needs %d)' % (
        os.path.basename(args.dump), len(data), base, OBJECT_SIZE))
    if len(data) < VARS_OFF + VARS_N * 4:
        print('!! dump is too short to hold the variable array (need 0x%X)' % (VARS_OFF + VARS_N * 4))
        return 2

    def word(off):
        return struct.unpack('>I', data[off:off + 4])[0]

    def var(i):
        return word(VARS_OFF + i * 4)

    def flag(i):
        if i >= FLAGS_N:
            return None
        return word(FLAGS_OFF + i * 4)

    print('-- variables (world+0x%04X, %d words)' % (VARS_OFF, VARS_N))
    want = [int(v, 0) for v in args.vars.split(',') if v]
    if args.all_vars:
        want = list(range(VARS_N))
    for i in want:
        if i >= VARS_N:
            print('   var[0x%X] out of range' % i)
            continue
        v = var(i)
        note = KNOWN_VARS.get(i, '')
        if v or not args.all_vars:
            print('   var[0x%02X] = %10d  (0x%08X)  %s' % (i, v, v, note))

    print('-- flags (world+0x%04X, %d words)' % (FLAGS_OFF, FLAGS_N))
    want = [int(v, 0) for v in args.flags.split(',') if v]
    nonzero = 0
    if args.all_flags:
        for i in range(FLAGS_N):
            f = flag(i)
            if f:
                nonzero += 1
                print('   flag[0x%03X] = %d  %s' % (i, f, KNOWN_FLAGS.get(i, '')))
        print('   (%d of %d flags non-zero)' % (nonzero, FLAGS_N))
    else:
        for i in want:
            f = flag(i)
            if f is None:
                print('   flag[0x%X] out of range' % i)
                continue
            print('   flag[0x%03X] = %10d  (0x%08X)  %s' % (i, f, f, KNOWN_FLAGS.get(i, '')))

    print('-- verdict for the field sequence script (dossier 5z 27az)')
    v210 = var(0xD2)
    v140 = var(0x8C)
    print('   var[0xD2] = %d  ->  the IF compares it with the constant 4' % v210)
    print('   var[0x8C] = %d  ->  %s' % (v140, 'SET (the gate opened at least once)' if v140 else 'NEVER SET'))
    return 0


if __name__ == '__main__':
    sys.exit(main())
