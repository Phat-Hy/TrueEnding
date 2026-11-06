"""Normalise the manifest: every row enabled except the ones that must stay disabled, and record the
canonical copy in build/manifest_full.tsv.

MUST STAY OFF:
  0x800BF100  held (AP-DM: 9-cycle drain on one path)
  0x80091684, 0x8008D6C0, 0x800A0A68   hand-written hooks in recomp/replacements.c (duplicate case)
  0x8046E55C, 0x804716B8               pruned by AP-DK (never dispatched)
  0x80074FA4  held (AP-DO: 18 stores where the oracle makes 37; 19 missed bytes at 0x80898F30 and a
              -3..-15 cycle drain - a region that reaches __GXSetVtxDesc without the store block)
  0x800A1340  held (AP-DO: MISMATCH-LR-ORACLE - the body leaves the oracle sentinel in lr)

UNPROVEN ROWS (113 of them, marked `UNPROVEN (AP-DO)` in the manifest) are NOT in OFF on purpose: they
are not wrong, they were simply never dispatched in a 3 520-frame Chapter-1 gate, and the intended
workflow is to uncomment them for a longer run and collect the evidence.
"""
import re, sys, pathlib

ROOT = pathlib.Path(__file__).resolve().parent.parent
OFF = {0x800BF100, 0x80091684, 0x8008D6C0, 0x800A0A68, 0x8046E55C, 0x804716B8,
       0x80074FA4, 0x800A1340}
man = ROOT / 'port' / 'native' / 'manifest.tsv'
lines = man.read_text(encoding='utf-8', errors='replace').splitlines()

# DEDUPE BY PC, KEEPING THE LAST OCCURRENCE: a re-emit appends a row the manifest "did not have" when
# the old one was commented out (the toggle), and the AP-DK/pruned history rows are copies with stale
# atoms. The last occurrence is always the one the current emitter wrote.
last = {}
for i, line in enumerate(lines):
    m = re.match(r'^#?(0x[0-9A-Fa-f]{8})\s', line.strip())
    if m:
        last[int(m.group(1), 16)] = i
out, on, off, dropped = [], 0, 0, 0
for i, line in enumerate(lines):
    m = re.match(r'^#?(0x[0-9A-Fa-f]{8})\s', line.strip())
    if m:
        pc = int(m.group(1), 16)
        if last[pc] != i:
            dropped += 1
            continue
        body = line.strip()[1:] if line.strip().startswith('#') else line.strip()
        if pc in OFF:
            out.append('#' + body)
            off += 1
            continue
        out.append(body)
        on += 1
        continue
    out.append(line)
man.write_text('\n'.join(out) + '\n', encoding='utf-8', newline='\n')
(ROOT / 'build' / 'manifest_full.tsv').write_text('\n'.join(out) + '\n', encoding='utf-8',
                                                  newline='\n')
print('rows ENABLED: %d   disabled: %d   duplicate lines dropped: %d' % (on, off, dropped))
