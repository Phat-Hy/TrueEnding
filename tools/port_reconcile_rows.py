"""Reconcile the manifest with the bodies on disk (5c.46 AP-DG).

    python tools/port_reconcile_rows.py [--dry-run]

A re-emit can produce FEWER rows than the manifest already has: the emitter refuses a piece the
moment it learns something (AP-DG: an in-block callee that leaves the chunk), and `port_emit_batch.py`
only ever APPENDS, so the stale row survives with no body behind it. That is a link error at best and a
silent dispatch to a function that does not exist at worst.

The criterion is mechanical and does not need to guess which rows were "new": a manifest row is DROPPED
when its `c_function` is not DEFINED in any port/native/*.c. A row whose body exists is left alone (it
may be hand-written and never emitted, e.g. the revived paired-single functions).
"""
import re, sys, pathlib

ROOT = pathlib.Path(__file__).resolve().parent.parent
MANIFEST = ROOT / 'port' / 'native' / 'manifest.tsv'
dry = '--dry-run' in sys.argv

defined = set()
for p in (ROOT / 'port' / 'native').glob('*.c'):
    t = p.read_text(encoding='utf-8', errors='replace')
    for m in re.finditer(r'^[A-Za-z_][\w \t\*]*?\b(\w+)\s*\(CPUState\s*\*', t, re.M):
        defined.add(m.group(1))

lines = MANIFEST.read_text(encoding='utf-8').splitlines()
out, dropped = [], []
for line in lines:
    body = line.split('#', 1)[0].strip()
    if not body:
        out.append(line)
        continue
    f = body.split()
    if f[1] in defined:
        out.append(line)
    else:
        dropped.append(f[0] + ' ' + f[1])
if dropped:
    print('DROP %d row(s) with no body:' % len(dropped))
    for d in dropped:
        print('  ' + d)
    if not dry:
        MANIFEST.write_text('\n'.join(out) + '\n', encoding='utf-8', newline='\n')
        print('rewrote port/native/manifest.tsv')
else:
    print('every manifest row has a body (%d row(s) defined)' % len(defined))
