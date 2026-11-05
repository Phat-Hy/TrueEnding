"""Enable exactly the given pcs from the AP-DM batch (all other batch rows commented out), rewriting
the manifest from build/manifest_full.tsv so every run is repeatable.

    python build/toggle_pcs.py 8009D5A8,8009D62C,8009D8C0
    python build/toggle_pcs.py --all
"""
import re, sys, pathlib

ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
import port_split_bl as P

BATCH = ['80074EC8', '80091684', '800BF558', '800B64DC', '8009D58C', '800BF0EC', '8009E448',
         '800B5994', '8005AADC', '800A0548', '80091A90', '8022D478', '800B47AC', '80053254',
         '800A130C', '8022D078', '800A5F18', '8005AD7C', '800A05FC', '8008D6C0', '800A9E64',
         '803CB044', '800A0A68', '8006B174', '8022DA70', '80440360', '800ABD94', '80717B80',
         '8071CC40', '804914BC', '804766B0', '800AC6DC', '800D5F68', '8009FE24', '800BFB70',
         '800DD3FC', '80442FF4', '800AF544']

args = sys.argv[1:]
keep = None if '--all' in args else {int(x, 16) for x in (args[0].split(',') if args else [])}

chunks, funcs = P.Chunks(), P.parse_symbols()
full = ROOT / 'build' / 'manifest_full.tsv'
lines = full.read_text(encoding='utf-8', errors='replace').splitlines()
out, on, off = [], 0, 0
for line in lines:
    s = line.split('#', 1)[0].strip()
    m = re.match(r'^(0x[0-9A-Fa-f]{8})\s', s)
    inbatch = False
    if m:
        pc = int(m.group(1), 16)
        for b in BATCH:
            f = funcs.get(int(b, 16))
            if f is not None and f['addr'] <= pc < f['end']:
                inbatch = True
                break
    if inbatch:
        if keep is None or int(m.group(1), 16) in keep:
            out.append(line); on += 1
        else:
            out.append('#' + line); off += 1
        continue
    out.append(line)
(ROOT / 'port' / 'native' / 'manifest.tsv').write_text('\n'.join(out) + '\n', encoding='utf-8',
                                                       newline='\n')
print('rows ENABLED: %d   DISABLED: %d' % (on, off))
