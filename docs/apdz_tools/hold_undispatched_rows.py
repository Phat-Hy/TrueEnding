"""AP-EB: hold every enabled row the GATE never dispatched, with its measurement, in both manifests.

The project's rule (AP-DX, AP-EA): a row that never dispatches is not coverage. The instrument is the
gate log itself - `[NativeLedger]` prints one line per pc the run actually probed - so the difference
between the manifest's enabled rows and that set is exactly the undispatched list.

    python docs/apdz_tools/hold_undispatched_rows.py logs_ap/gate_b45_apeb.log.a1 [--write]

Without --write it reports. With --write it comments each such row out (keeping its columns and note
intact, appending the measurement), mirrors the change into build/manifest_full.tsv and asserts the two
copies agree byte for byte - the same contract as build/toggle_row.py, applied to a measured set.
"""
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent.parent
LOG = pathlib.Path(sys.argv[1]) if len(sys.argv) > 1 else None
WRITE = '--write' in sys.argv
if LOG is None or not LOG.exists():
    print('usage: python docs/apdz_tools/hold_undispatched_rows.py <gate log> [--write]')
    sys.exit(2)

LEDGER = re.compile(r'^\[NativeLedger\]\s+0x([0-9A-F]{8})\s+probe=(\d+)')
probed = {}
for line in LOG.read_text(encoding='utf-8', errors='replace').splitlines():
    m = LEDGER.match(line)
    if m:
        probed[int(m.group(1), 16)] = int(m.group(2))

rows = []
for line in (ROOT / 'port/native/manifest.tsv').read_text(encoding='utf-8').splitlines():
    m = re.match(r'^(0x[0-9A-Fa-f]{8})\s', line)
    if m:
        rows.append(int(m.group(1), 16))

dead = [pc for pc in rows if pc not in probed]
print('manifest: %d enabled row(s); the gate probed %d pc(s); %d row(s) never dispatched'
      % (len(rows), len(probed), len(dead)))
for pc in dead:
    print('  0x%08X' % pc)
if not dead:
    sys.exit(0)
if not WRITE:
    print('(report only - pass --write to hold them)')
    sys.exit(0)

note = ('   # 5c.46 AP-EB: HELD, measured. 0 call(s) in a 3 520-frame gate (%s), i.e. the piece is on a '
        'path this content never takes. Held rather than shipped because a row that never dispatches '
        'is not coverage; without it that pc runs the ORIGINAL chunk code, exactly as it did before '
        'the batch, so the hold cannot change the picture.' % LOG.name)
for path in ('port/native/manifest.tsv', 'build/manifest_full.tsv'):
    p = ROOT / path
    lines = p.read_text(encoding='utf-8').splitlines()
    out, hits = [], 0
    for line in lines:
        m = re.match(r'^(0x[0-9A-Fa-f]{8})\s', line)
        if m and int(m.group(1), 16) in dead:
            hits += 1
            out.append('#' + line + note)
        else:
            out.append(line)
    assert hits == len(dead), (path, hits, len(dead))
    p.write_text('\n'.join(out) + '\n', encoding='utf-8')
    print('%s: %d row(s) HELD' % (path, hits))
a = (ROOT / 'port/native/manifest.tsv').read_text(encoding='utf-8')
b = (ROOT / 'build/manifest_full.tsv').read_text(encoding='utf-8')
assert a == b, 'the two manifest copies disagree'
print('copies agree byte for byte')
