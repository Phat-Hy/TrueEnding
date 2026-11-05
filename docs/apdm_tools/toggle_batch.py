"""Bisect the AP-DM batch: enable only the batch rows whose function pc is in --keep, comment out the
rest. The canonical full manifest is kept in build/manifest_full.tsv, and every run rewrites
port/native/manifest.tsv from it (so runs are repeatable in either direction).

    python build/toggle_batch.py --all                      (every batch row enabled)
    python build/toggle_batch.py --keep 800A05FC,800B64DC    (only those functions' rows)
"""
import re, sys, pathlib, shutil

ROOT = pathlib.Path(__file__).resolve().parent.parent
BATCH = ['80074EC8', '80091684', '800BF558', '800B64DC', '8009D58C', '800BF0EC', '8009E448',
         '800B5994', '8005AADC', '800A0548', '80091A90', '8022D478', '800B47AC', '80053254',
         '800A130C', '8022D078', '800A5F18', '8005AD7C', '800A05FC', '8008D6C0', '800A9E64',
         '803CB044', '800A0A68', '8006B174', '8022DA70', '80440360', '800ABD94', '80717B80',
         '8071CC40', '804914BC', '804766B0', '800AC6DC', '800D5F68', '8009FE24', '800BFB70',
         '800DD3FC', '80442FF4', '800AF544']

args = sys.argv[1:]
keep = None
for i, a in enumerate(args):
    if a == '--keep':
        keep = {x.strip().upper().replace('0X', '') for x in args[i + 1].split(',') if x.strip()}
if keep is None and '--all' not in args:
    raise SystemExit(__doc__)

sys.path.insert(0, str(ROOT / 'tools'))
import port_split_bl as P

full = ROOT / 'build' / 'manifest_full.tsv'
man = ROOT / 'port' / 'native' / 'manifest.tsv'
if not full.exists():
    shutil.copyfile(man, full)
    print('canonical copy saved: build/manifest_full.tsv')

chunks, funcs = P.Chunks(), P.parse_symbols()
lines = full.read_text(encoding='utf-8', errors='replace').splitlines()
out, on, off = [], 0, 0
for line in lines:
    s = line.split('#', 1)[0].strip()
    m = re.match(r'^(0x[0-9A-Fa-f]{8})\s', s)
    inbatch = None
    if m:
        pc = int(m.group(1), 16)
        for b in BATCH:
            f = funcs.get(int(b, 16))
            if f is not None and f['addr'] <= pc < f['end']:
                inbatch = b
                break
    if inbatch is not None:
        if keep is None or inbatch in keep:
            out.append(line); on += 1
        else:
            out.append('#' + line); off += 1
        continue
    out.append(line)
man.write_text('\n'.join(out) + '\n', encoding='utf-8', newline='\n')
print('batch rows ENABLED: %d   DISABLED: %d' % (on, off))
