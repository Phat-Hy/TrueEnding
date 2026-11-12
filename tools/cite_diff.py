"""The (SSS) instrument: diff a transcription's own @0x citations against the retail listing.

  python build/cite_diff.py port/code/compass.c 0x800910D4 0x80091170 0x800915F0

Reads the instruction addresses of the retail in [lo, hi] from tools/port_retail.py's own renderer
(via the same module the project uses) and every `@0x8009XXXX` in the file, then prints the retail
addresses with no citation - which NAMES an omitted instruction. The function's PROLOGUE and
EPILOGUE are outside the range on purpose (they are the ABI, not the body).
"""
import re
import subprocess
import sys

path = sys.argv[1]
func = int(sys.argv[2], 16)
lo = int(sys.argv[3], 16)
hi = int(sys.argv[4], 16)

text = open(path, encoding='utf-8').read()
cited = set(int(m, 16) for m in re.findall(r'@0x([0-9A-Fa-f]{8})', text))

out = subprocess.run([sys.executable, 'tools/port_retail.py', hex(func), str(hi - func + 4)],
                     capture_output=True, text=True).stdout
retail = []
for line in out.splitlines():
    f = line.split()
    if f and re.fullmatch(r'[0-9A-Fa-f]{8}', f[0]):
        a = int(f[0], 16)
        if lo <= a <= hi:
            retail.append((a, f[1] if len(f) > 1 else '?'))

print('retail instructions in [%08X, %08X]: %d' % (lo, hi, len(retail)))
missing = [x for x in retail if x[0] not in cited]
print('cited: %d distinct' % len(cited))
print('UNCITED: %d' % len(missing))
for a, mn in missing:
    print('  %08X  %s' % (a, mn))
extra = sorted(c for c in cited if lo <= c <= hi and c not in {a for a, _ in retail})
print('cited but not in the retail range: %d' % len(extra))
for a in extra:
    print('  %08X' % a)
