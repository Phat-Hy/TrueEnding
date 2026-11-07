"""Install or hold every `UNPROVEN (AP-DO)` row in BOTH manifest copies, together.

`toggle_row.py` does one pc (AP-DP); the 113 unproven rows are a *batch* whose question is
"does any content reach them", and answering it needs them all installed for one run. The notes
stay intact (only the leading `#` moves), and the script refuses to run if the two manifest copies
disagree before or after, so it cannot desynchronise the tracked copy from the build artifact.

    python build/toggle_unproven_rows.py on
    python build/toggle_unproven_rows.py off
"""
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent.parent
COPIES = ('port/native/manifest.tsv', 'build/manifest_full.tsv')
on = sys.argv[1] == 'on'

before = [p.read_text(encoding='utf-8') for p in (ROOT / c for c in COPIES)]
assert before[0] == before[1], 'the two manifest copies disagree before toggling - stop and reconcile'

out_all, hits = [], 0
for line in before[0].splitlines():
    if 'UNPROVEN' in line and re.match(r'^#?0x[0-9A-Fa-f]{8}\t', line):
        if on:
            assert line.startswith('#'), 'already installed: %s' % line[:16]
            line = line[1:]
        else:
            assert not line.startswith('#'), 'already held: %s' % line[:16]
            line = '#' + line
        hits += 1
    out_all.append(line)

assert hits, 'no UNPROVEN row matched'

text = '\n'.join(out_all) + '\n'
for c in COPIES:
    (ROOT / c).write_text(text, encoding='utf-8', newline='\n')

en = sum(1 for l in out_all if re.match(r'^0x[0-9A-Fa-f]{8}\t', l))
print('%s %d unproven row(s); enabled rows now %d' % ('INSTALLED' if on else 'HELD', hits, en))
