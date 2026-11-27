import re
lines = open('config/symbols.txt', encoding='utf-8', errors='replace').read().splitlines()
syms = []
for L in lines:
    m = re.match(r'(\w+) = \.(\w+):0x([0-9A-Fa-f]+); // type:(\w+) size:0x([0-9A-Fa-f]+)', L)
    if m:
        syms.append((int(m.group(3), 16), m.group(1), m.group(4), int(m.group(5), 16)))
syms.sort()
targets = [int(a, 16) for a in __import__('sys').argv[1:]]
for t in targets:
    prev = [s for s in syms if s[0] <= t][-1]
    print('%08X -> %s (%s size %X) at %08X, +%X' % (t, prev[1], prev[2], prev[3], prev[0], t - prev[0]))
