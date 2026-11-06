"""AP-DP: install or hold ONE row in both manifest copies.

usage: python build/toggle_row.py <pc like 0x80074FA4> on|off
Keeps the note after the row's columns intact in both directions.
"""
import pathlib
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
pc = sys.argv[1]
on = sys.argv[2] == 'on'

for m in ('port/native/manifest.tsv', 'build/manifest_full.tsv'):
    p = ROOT / m
    out, hits = [], 0
    for line in p.read_text(encoding='utf-8').splitlines():
        if line.lstrip('#').startswith(pc + '\t'):
            hits += 1
            out.append(line.lstrip('#') if on else '#' + line.lstrip('#'))
        else:
            out.append(line)
    assert hits == 1, (m, pc, hits)
    p.write_text('\n'.join(out) + '\n', encoding='utf-8')
    print('%s: %s %s' % (m, pc, 'INSTALLED' if on else 'HELD'))
