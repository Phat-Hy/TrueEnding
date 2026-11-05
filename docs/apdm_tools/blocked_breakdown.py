"""Why are the `blocked` functions blocked? Break the class down by the KIND of in-block callee
that leaves the chunk: a same-chunk `b`/`bc` TAIL (which region_of inlines, so the region form may
already express it) versus a real in-chunk `bl` (which the body must CALL, so it cannot).

    python build/blocked_breakdown.py
"""
import sys, pathlib, collections

ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
import port_split_bl as P

chunks, funcs = P.Chunks(), P.parse_symbols()
rows = list(P._queue_rows())
kinds = collections.Counter()
detail = []
for r, f, chunks, done in rows:
    cls, calls = P.classify(funcs, chunks, f)
    if cls != 'blocked':
        continue
    ib = P.inline_blocked(funcs, chunks, f)
    site_kinds = []
    for site, callee, bad in ib:
        t = [x for x in calls if x.site == site]
        k = t[0].kind if t else '?'
        m = t[0].mnem if t else '?'
        site_kinds.append((m, k, site, callee, len(bad)))
    has_bl = any(m == 'bl' and k == 'call-in' for m, k, _s, _c, _n in site_kinds)
    has_tail = any(m != 'bl' or k != 'call-in' for m, k, _s, _c, _n in site_kinds)
    tag = ('bl+tail' if has_bl and has_tail else 'bl only' if has_bl else 'tail only')
    kinds[tag] += 1
    detail.append((f['addr'], r['name'], r['file'], tag, [(m, k, '%08X' % s, '%08X' % c)
                                                          for m, k, s, c, _n in site_kinds]))

print('blocked functions: %d' % sum(kinds.values()))
for k, n in sorted(kinds.items(), key=lambda kv: -kv[1]):
    print('  %-10s %3d' % (k, n))
print('\nthe "tail only" ones - the class a region may already express:')
for addr, name, fname, tag, sk in detail:
    if tag == 'tail only':
        print('  %08X %-28s %-28s %s' % (addr, name, fname, sk))
