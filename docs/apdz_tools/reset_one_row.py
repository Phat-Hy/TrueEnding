"""AP-EB: remove ONE row from both manifest copies so a re-emit can re-append it with the CURRENT shape.

    python docs/apdz_tools/reset_one_row.py 0x8067FD9C

The AP-DD rule: a re-emit rewrites a body but never a row the manifest already has - so a row whose
SHAPE changed keeps its old columns (AP-EB shipped a `selfdc` row that had to become `dyn`). Removing it
first makes `port_emit_batch.py --write` append the current shape.

Unlike build/reset_batch_rows.py (pinned to one batch's fns file), this takes the pc. It refuses to touch
anything but an enabled row line and keeps the two manifest copies byte-identical.
"""
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent.parent
pc = sys.argv[1] if len(sys.argv) > 1 else None
if pc is None or not re.match(r'^0x[0-9A-Fa-f]{8}$', pc):
    print('usage: python docs/apdz_tools/reset_one_row.py 0x<8 hex digits>')
    sys.exit(2)

for m in ('port/native/manifest.tsv', 'build/manifest_full.tsv'):
    p = ROOT / m
    lines = p.read_text(encoding='utf-8').splitlines()
    out, hits = [], 0
    for line in lines:
        if line.startswith(pc + '\t'):
            hits += 1
            continue
        out.append(line)
    assert hits == 1, (m, pc, hits)
    p.write_text('\n'.join(out) + '\n', encoding='utf-8')
    print('%s: removed %s' % (m, pc))
assert (ROOT / 'port/native/manifest.tsv').read_text(encoding='utf-8') == \
       (ROOT / 'build/manifest_full.tsv').read_text(encoding='utf-8'), 'copies disagree'
print('copies agree')
