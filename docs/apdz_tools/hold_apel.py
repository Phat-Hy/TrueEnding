"""Hold the 8 rows the AP-EL bisect removed, with their measurements inline in both manifest copies.

Two different measured facts, so two different notes:

  * the 7 rows that took 0 calls in the full-47 gate (logs_ap/gate_b63_apel_full47.log.a1) - the
    AP-EB/AP-DX rule: a row that never dispatches is not coverage;
  * 0x8004CEBC, the bisect's single culprit - measured by subtraction, and recorded with the numbers
    that make it a culprit rather than a hunch.

Idempotent: a row that already carries the note is left alone.
"""
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent.parent
ZERO = ['0x8049AA5C', '0x8049AA74', '0x80083B28', '0x80083DF0', '0x8067E718', '0x8067E80C', '0x805F32A8']
CULPRIT = ['0x8004CEBC']

NOTE_ZERO = (
    '   # 5c.46 AP-EL: HELD, measured. 0 call(s) in the 3 520-frame gate '
    'logs_ap/gate_b63_apel_full47.log.a1 (the full 47-row AP-EK slice), i.e. the piece is on a path this '
    'content never takes. Held rather than shipped because a row that never dispatches is not coverage; '
    'without it that pc runs the ORIGINAL chunk code, exactly as it did before the batch, so the hold cannot '
    'change the picture.')
NOTE_CULPRIT = (
    '   # 5c.46 AP-EL: HELD, measured - THE AP-EK CULPRIT, found by bisecting the 47-row slice with the gate. '
    'This ONE row moves the content frame 2800: with it, 65517FCF... luma 37.86 and the frame block total '
    '37884577 (-19, all of it at sampled frame 2790); without it, 54CB46BD... luma 38.20 and 37884596. '
    'Measured by subtraction on the same accepted base (2 108 rows): state L = 39 slice rows PASSES '
    '(gate_b72_apel_land39.log), state L + this row FAILS with the identical hash (gate_b71_bisect_tail1.log, '
    'and the same 65517FCF in all nine failing bisect builds: b63 full 47, b64 minus GXInitLightObj, '
    'b66 half B, b67 B-left, b69 atoi+this function, b71 this row). Every per-row instrument is clean on it '
    '- pc, lr, decrementer drain, register file (GPR/FPR/ps1/gpr/msr/sr/cr/xer/ctr/fpscr), stores and the '
    'GX stream all agree - so the defect is the SCHEDULE of suspensions at its back edge (0x8004CF18 -> '
    '0x8004CDC4), not a value. It is 0.032 % and 133 400 dispatches in the gate; a row that moves a reference '
    'frame is not shippable, so it is held with its measurement rather than emitted.')
NOTES = {}
for pc in ZERO:
    NOTES[pc] = NOTE_ZERO
for pc in CULPRIT:
    NOTES[pc] = NOTE_CULPRIT

want = ZERO + CULPRIT
for path in ('port/native/manifest.tsv', 'build/manifest_full.tsv'):
    p = ROOT / path
    lines = p.read_text(encoding='utf-8').splitlines()
    out, hits = [], 0
    for line in lines:
        m = re.match(r'^#?(0x[0-9A-Fa-f]{8})\s', line)
        if m and m.group(1) in NOTES:
            hits += 1
            if '5c.46 AP-EL: HELD' not in line:
                out.append('#' + line.lstrip('#') + NOTES[m.group(1)])
            else:
                out.append(line)
        else:
            out.append(line)
    assert hits == len(want), (path, hits, len(want))
    p.write_text('\n'.join(out) + '\n', encoding='utf-8')
    print('%s: %d row(s) held with their measurement' % (path, hits))
a = (ROOT / 'port/native/manifest.tsv').read_text(encoding='utf-8')
b = (ROOT / 'build/manifest_full.tsv').read_text(encoding='utf-8')
assert a == b, 'the two manifest copies disagree'
print('copies agree byte for byte')
