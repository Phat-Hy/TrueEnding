"""AP-DY: which of the 113 `UNPROVEN (AP-DO)` rows a run actually DISPATCHES.

The AP-DO rows were held because a 3 520-frame gate never dispatched them, so the question a longer
run has to answer is exactly "which of these pcs appear in [NativePiece] at all, and how often". The
same log also carries the [NativeCheck] lines that decide whether a dispatched row is CLEAN.

    python build/unproven_report.py logs_ap/apdy_unproven6000.log
"""
import collections
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent.parent
log = pathlib.Path(sys.argv[1])

# The 113 pcs, identified by their own note (the note survives enabling - only the leading `#` moves).
pcs = {}
for line in (ROOT / 'port' / 'native' / 'manifest.tsv').read_text(encoding='utf-8').splitlines():
    if 'UNPROVEN' in line:
        m = re.match(r'^#?(0x[0-9A-Fa-f]{8})\s+(\S+)', line)
        if m:
            pcs[m.group(1).upper()] = m.group(2)

calls = collections.Counter()
for line in log.read_text(encoding='utf-8', errors='replace').splitlines():
    m = re.match(r'\[NativePiece\]   (0x[0-9A-Fa-f]{8})\s+(\d+) call', line)
    if m:
        calls[m.group(1).upper()] = int(m.group(2))

checks = [l for l in log.read_text(encoding='utf-8', errors='replace').splitlines()
          if '[NativeCheck]' in l]

hit = {pc: n for pc, n in calls.items() if pc in pcs}
print('unproven rows in the manifest : %d' % len(pcs))
print('of those DISPATCHED in %-24s %d' % (log.name, len(hit)))
print('of those never dispatched    : %d' % (len(pcs) - len(hit)))
print('[NativeCheck] lines          : %d' % len(checks))
for c in checks[:10]:
    print('   %s' % c[:160])
if hit:
    print('\n  %-12s %-34s %s' % ('pc', 'symbol', 'calls'))
    for pc, n in sorted(hit.items(), key=lambda kv: -kv[1]):
        print('  %-12s %-34s %d' % (pc, pcs[pc], n))
if pcs.keys() - hit.keys():
    print('\n  still never dispatched: %s' % ' '.join(sorted(pcs.keys() - hit.keys())))
