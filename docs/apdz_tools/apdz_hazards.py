"""AP-DZ: print the piece HAZARDS for a function, so a batch is chosen on evidence.

    python build/apdz_hazards.py 8008E304 8009F444
"""
import pathlib
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
import port_split_bl as P

chunks, funcs = P.Chunks(), P.parse_symbols()
for a in sys.argv[1:]:
    f = P.find_function(funcs, '0x' + a)
    if f is None:
        print('%s: no function' % a)
        continue
    pieces, _ = P.plan(funcs, chunks, f)
    cuts = [p['pc'] for p in pieces]
    print('== %s %s (%d pieces)' % (a, f.get('name', '?'), len(pieces)))
    for p in pieces:
        hz = P.piece_hazards(funcs, chunks, f, p, cuts)
        print('   piece %-2s %08X..%08X  hazards: %s'
              % (p.get('idx', '?'), p['pc'], p.get('end', 0),
                 '; '.join(str(h) for h in hz) if hz else 'none'))
