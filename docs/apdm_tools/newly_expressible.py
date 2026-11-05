"""The functions the 5c.46 AP-DM rule changes: they have an in-chunk `bl` whose callee never returns
inside the chunk (so the region now FOLLOWS it) or a same-chunk TAIL (always an edge) - and they have
no manifest row for their entry pc yet.

    python build/newly_expressible.py [--fns]
"""
import sys, pathlib

ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
import port_split_bl as P

chunks, funcs = P.Chunks(), P.parse_symbols()
rows = list(P._queue_rows())
done = set()
for line in (ROOT / 'port' / 'native' / 'manifest.tsv').read_text(encoding='utf-8',
                                                                  errors='replace').splitlines():
    s = line.split('#', 1)[0].strip()
    if s:
        done.add(int(s.split()[0], 16))

spec, n_ok, n_bad = [], 0, 0
for r, f, chunks, _d in rows:
    cls, calls = P.classify(funcs, chunks, f)
    inl = [t for t in calls if t.kind == 'call-in'
           and P.never_returns(chunks, P.chunk_base(t.target), t.target)]
    tails = [t for t in calls if t.kind == 'tail'
             and P.chunk_base(t.target) == P.chunk_base(t.site)]
    if not inl and not tails:
        continue
    if f['addr'] in done:
        continue
    if cls not in ('split', 'inline', 'mixed'):
        n_bad += 1
        print('  still %-8s %08X %-28s %s' % (cls, f['addr'], r['name'], r['file']))
        continue
    n_ok += 1
    print('  %-8s %08X %-28s %-28s %4d B  inlined %d, tail %d'
          % (cls, f['addr'], r['name'], r['file'], r['bytes'], len(inl), len(tails)))
    spec.append('%08X:%s:%s' % (f['addr'], r['name'], r['file']))

print('\nnewly expressible: %d; still refused: %d' % (n_ok, n_bad))
if '--fns' in sys.argv:
    print('--fns "%s"' % ','.join(spec))
    (ROOT / 'build' / 'fns_apdm.txt').write_text(','.join(spec) + '\n', encoding='utf-8')
    print('wrote build/fns_apdm.txt (%d function(s))' % len(spec))
