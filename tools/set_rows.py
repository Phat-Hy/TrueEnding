"""Manifest row-set helper for the AP-EK bisect (5c.46 AP-EL).

    python build/set_rows.py exact <pcs>   enable exactly these rows, HOLD every other row (bisect mode)
    python build/set_rows.py off   <pcs>   HOLD these rows, leave every other row as it is (landing mode)
    python build/set_rows.py on    <pcs>   enable these rows, leave every other row as it is

Rows in this manifest are space-aligned (the historical ones) or tab-separated (batch-appended), so the
pc is the first whitespace-separated token, not `split('\t')[0]`. The earlier version of this helper made
that mistake and commented out 2 095 rows; it is kept as the reason this file reads the token.

Every named pc must match exactly one row in each copy (enabled or commented) - zero or two is an error,
never a silent no-op. Both copies are kept byte-identical (the project's rule).
"""
import pathlib
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
mode = sys.argv[1]
assert mode in ('exact', 'off', 'on'), 'mode must be exact | off | on'
want = [p.strip() for p in sys.argv[2].split(',') if p.strip()]
want = [p if p.startswith('0x') else '0x' + p for p in want]
assert want, 'no pcs given'
wantset = set(want)
assert len(wantset) == len(want), 'duplicate pc in the list'

for m in ('port/native/manifest.tsv', 'build/manifest_full.tsv'):
    p = ROOT / m
    out, seen = [], {}
    for line in p.read_text(encoding='utf-8').splitlines():
        body = line.lstrip('#')
        tok = body.split()[0] if body.split() else ''
        isrow = tok.startswith('0x') and len(tok) == 10
        if isrow:
            seen[tok] = seen.get(tok, 0) + 1
            if mode == 'exact':
                out.append(body if tok in wantset else '#' + body)
            elif mode == 'off':
                out.append('#' + body if tok in wantset else line)
            else:
                out.append(body if tok in wantset else line)
        else:
            out.append(line)
    for pc in want:
        assert seen.get(pc) == 1, (m, pc, seen.get(pc))
    p.write_text('\n'.join(out) + '\n', encoding='utf-8')
    en = sum(1 for l in out if l.startswith('0x'))
    print('%s: enabled rows now %d' % (m, en))
