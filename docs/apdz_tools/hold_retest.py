"""AP-EW: A HOLD IS A MEASUREMENT AT A TIMELINE, SO IT EXPIRES - re-test a hold set.

Every `HELD` note in the manifest cites the gate that produced it. The manifest has changed a
lot since most of them were written (2 259 rows at AP-EV against 1 179 at AP-DG), and a pc that
never dispatched then is a *different* pc now: a row landed between two others changes which pcs
are block boundaries, and the pieces of a function are only reachable through the migration state
of their predecessors (AP-EV (ww)). So "0 call(s) in a 3 520-frame gate" is evidence about ONE
tree, not a permanent property of the row.

Two phases, because the answer is a measurement and needs a gate in between:

    python docs/apdz_tools/hold_retest.py on                     # install every `HELD` row
    ... build, an armed 900-frame filter, tools/gate_once.ps1 ...
    python docs/apdz_tools/hold_retest.py split <gate log> [--write]
                                     # keep the ones the gate dispatched, re-hold the rest
                                     # with the NEW measurement inline

`split` is the same rule as `hold_undispatched_rows.py` (a row that never dispatches is not
coverage) applied to a set that is allowed to have shrunk. Rows that DO dispatch are left enabled
and their old note stays: the note says why it was held once, which is still true history, and the
gate log now carries the measurement that un-held it.
"""
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent.parent
COPIES = ('port/native/manifest.tsv', 'build/manifest_full.tsv')
ROW = re.compile(r'^(#?)(0x[0-9A-Fa-f]{8})(\s)')


def read_both():
    texts = [(ROOT / c).read_text(encoding='utf-8') for c in COPIES]
    assert texts[0] == texts[1], 'the two manifest copies disagree - stop and reconcile'
    return texts[0]


def write_both(text):
    for c in COPIES:
        (ROOT / c).write_text(text, encoding='utf-8', newline='\n')


def is_held_row(line):
    """A row held FOR LACK OF DISPATCH - not a row held for a MEASURED DEFECT.

    The two notes look alike ("HELD, measured. ...") and are not the same thing: a dispatch hold
    says "0 call(s) in a 3 520-frame gate" (or "0 dispatches in a ...") and a re-test can only
    improve on it, while a defect hold says what the body got WRONG (`0x801F43E8` hands the probe
    sentinel back as a return address, `0x806169D4` has a store the probe's original wrote,
    `0x8005B734` is held unmeasured, `0x80074FA4` on a counted-loop rule). Installing a defect
    hold is not free: AP-EW's first run enabled all 210 and `0x801F43E8` immediately produced
    **974 disagreeing calls / 1 348 differing bytes** in the armed 900-frame filter - the tool
    now skips them, and `split` never re-holds them either (they are already held)."""
    m = ROW.match(line)
    if not m or m.group(1) != '#' or 'HELD' not in line:
        return False
    return ('0 call(s)' in line) or ('0 dispatches' in line)


def main():
    if len(sys.argv) < 2 or sys.argv[1] not in ('on', 'split'):
        print(__doc__)
        return 2
    text = read_both()
    lines = text.splitlines()

    if sys.argv[1] == 'on':
        n = 0
        out = []
        for line in lines:
            if is_held_row(line):
                # a row may be held for two reasons at once (held AND unproven): leave those alone,
                # the unproven set is a different question and has its own toggle (AP-DO/AP-DY).
                if 'UNPROVEN' not in line:
                    line = line[1:]
                    n += 1
            out.append(line)
        if not n:
            print('no HELD row to install')
            return 0
        write_both('\n'.join(out) + '\n')
        en = sum(1 for l in out if l[:2] == '0x')
        print('INSTALLED %d held row(s); enabled rows now %d' % (n, en))
        return 0

    # split <log>
    log = pathlib.Path(sys.argv[2])
    write = '--write' in sys.argv
    probed = set()
    for line in log.read_text(encoding='utf-8', errors='replace').splitlines():
        m = re.match(r'^\[NativeLedger\]\s+0x([0-9A-F]{8})\s+probe=(\d+)', line)
        if m:
            probed.add(int(m.group(1), 16))
    note = ('   # AP-EW RE-TESTED (%s): still 0 call(s) in a 3 520-frame gate - the hold was '
            're-measured on the current tree, not inherited.' % log.name)
    kept, reheld = [], []
    out = []
    for line in lines:
        m = ROW.match(line)
        if m and m.group(1) == '' and 'HELD' in line:
            pc = int(m.group(2), 16)
            if pc in probed:
                kept.append(pc)
            else:
                reheld.append(pc)
                line = '#' + line + note
        out.append(line)
    print('enabled HELD row(s): %d ; the gate dispatched %d ; re-holding %d'
          % (len(kept) + len(reheld), len(kept), len(reheld)))
    if kept:
        print('  NOW DISPATCHES (kept, measured): ' + ' '.join('0x%08X' % p for p in kept))
    if reheld and not write:
        print('  still 0: %d row(s) - pass --write to re-hold them' % len(reheld))
    if not write:
        return 0
    write_both('\n'.join(out) + '\n')
    print('re-held %d row(s) in both copies' % len(reheld))
    return 0


if __name__ == '__main__':
    sys.exit(main())
