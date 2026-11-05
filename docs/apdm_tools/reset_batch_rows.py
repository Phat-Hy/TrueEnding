"""Remove every manifest row this batch emitted, so `port_emit_batch.py --write` re-appends them with
the CURRENT shape. A re-emit rewrites a body but never a row the manifest already has (the AP-DD rule),
so a row whose SHAPE changed - and AP-DM changes pieces into regions - keeps its old columns.

    python build/reset_batch_rows.py [--write]
"""
import re, sys, pathlib

ROOT = pathlib.Path(__file__).resolve().parent.parent
spec = (ROOT / 'build' / 'fns_apdm.txt').read_text(encoding='utf-8').strip().split(',')
pcs = [int(s.split(':')[0], 16) for s in spec]
will = set()
for pc in pcs:
    f = ROOT / 'build' / ('emit_%08X.c.rows' % pc)
    if not f.exists():
        print('no rows file for %08X' % pc)
        continue
    for line in f.read_text(encoding='utf-8').splitlines():
        s = line.split('#', 1)[0].strip()
        if s and re.match(r'^0x[0-9A-Fa-f]{8}\s', s):
            will.add(int(s.split()[0], 16))
man = ROOT / 'port' / 'native' / 'manifest.tsv'
lines = man.read_text(encoding='utf-8', errors='replace').splitlines()
out, dropped = [], 0
for line in lines:
    s = line.split('#', 1)[0].strip()
    if s and re.match(r'^0x[0-9A-Fa-f]{8}\s', s) and int(s.split()[0], 16) in will:
        dropped += 1
        continue
    out.append(line)
print('batch rows to remove: %d (of %d in this batch\'s .rows files)' % (dropped, len(will)))
print('manifest rows after: %d' % sum(1 for l in out
                                      if re.match(r'^0x[0-9A-Fa-f]{8}\s', l.split('#', 1)[0].strip())))
if '--write' in sys.argv:
    man.write_text('\n'.join(out) + '\n', encoding='utf-8', newline='\n')
    print('written')
