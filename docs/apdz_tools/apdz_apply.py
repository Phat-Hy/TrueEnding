"""AP-DZ: run the emit batch and mirror its appended rows into the gitignored canonical copy.

`port_emit_batch.py --write` appends to the TRACKED `port/native/manifest.tsv` only; the project keeps
`build/manifest_full.tsv` byte-identical to it (various tools read either). This wrapper takes the
snapshot, runs the batch, and copies exactly the appended block into the other copy, asserting the two
agree at the end.

    python build/apdz_apply.py "<pc>:<name>:<src>,..."
"""
import pathlib
import re
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent.parent
PN = ROOT / 'port' / 'native' / 'manifest.tsv'
MF = ROOT / 'build' / 'manifest_full.tsv'
fns = sys.argv[1]

before = PN.read_text(encoding='utf-8').splitlines()
assert MF.read_text(encoding='utf-8').splitlines() == before, 'copies disagree before the batch - stop'

r = subprocess.run([sys.executable, str(ROOT / 'tools' / 'port_emit_batch.py'), '--write', '--fns', fns],
                   capture_output=True, text=True, encoding='utf-8', errors='replace')
print(r.stdout.strip().splitlines()[-1] if r.stdout.strip() else r.stderr[-400:])

after = PN.read_text(encoding='utf-8').splitlines()
assert after[:len(before)] == before, 'the batch rewrote existing manifest lines - stop and inspect'

block = after[len(before):]
assert block, 'nothing appended'
with MF.open('a', encoding='utf-8', newline='\n') as fh:
    fh.write('\n'.join(block) + '\n')

# The two copies must now agree byte for byte, and every new row must be a real row line.
assert PN.read_text(encoding='utf-8') == MF.read_text(encoding='utf-8'), 'copies disagree after the batch'
new_rows = [l for l in block if re.match(r'^0x[0-9A-Fa-f]{8}\s', l)]
en = sum(1 for l in after if re.match(r'^0x[0-9A-Fa-f]{8}\s', l))
print('appended %d line(s), %d new row(s); enabled rows now %d' % (len(block), len(new_rows), en))
for l in new_rows:
    print('  + %s' % l.split('\t')[0])
