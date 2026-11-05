"""How much of the 62 `blocked` functions would a REGION THAT INLINES THE LEAVING CALLEE express?

The rule under test: at an in-chunk `bl` whose callee's execution LEAVES the chunk, the caller's
dispatch ends at the callee's own leave point, so the region could just follow the callee's code (the
same way region_of already follows a same-chunk `b`) - PROVIDED the callee cannot also RETURN, because
a return would resume the caller's continuation, which is a different mechanism.

    python build/blocked_inline_measure.py
"""
import sys, pathlib, collections

ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
import port_split_bl as P

chunks, funcs = P.Chunks(), P.parse_symbols()


def callee_shape(entry, depth=0, seen=None):
    """(safe, why, n_return, n_call, n_other): can this callee be inlined into a caller's region?"""
    if seen is None:
        seen = set()
    if entry in seen or depth > 4:
        return False, 'recursion/depth', 0, 0, 0
    seen.add(entry)
    members, exits, calls, yields, bad = P.region_of(chunks, entry)
    if bad:
        return False, 'region: ' + bad[:60], 0, 0, 0
    nret = sum(1 for e in exits if e[1] == 'return')
    ncall = sum(1 for e in exits if e[1] in ('call', 'tail', 'indirect'))
    nbound = sum(1 for e in exits if e[1] == 'boundary')
    if nret:
        return False, 'callee can RETURN (%d exit(s))' % nret, nret, ncall, nbound
    if nbound:
        return False, 'callee runs off the chunk', nret, ncall, nbound
    if not ncall:
        return False, 'no leaving exit found', nret, ncall, nbound
    # every in-chunk `bl` the inlined callee makes must itself be callable
    for site, tgt in calls:
        ok, why, _r, _c, _b = callee_shape(tgt, depth + 1, set(seen))
        if not ok:
            return False, 'nested in-chunk call 0x%08X -> %s' % (site, why), nret, ncall, nbound
    return True, 'ok', nret, ncall, nbound


rows = list(P._queue_rows())
tallies = collections.Counter()
ok_list = []
for r, f, chunks, done in rows:
    cls, calls = P.classify(funcs, chunks, f)
    if cls != 'blocked':
        continue
    ib = P.inline_blocked(funcs, chunks, f)
    bl_sites = [x for x in ib if any(t.site == x[0] and t.kind == 'call-in' for t in calls)]
    if not bl_sites:
        tallies['tail-only (region already inlines it)'] += 1
        continue
    if f['addr'] in done:
        tallies['already has a row (partial)'] += 1
        continue
    verdicts = []
    for site, callee, bad in bl_sites:
        ok, why, nret, ncall, nbound = callee_shape(callee)
        verdicts.append((site, callee, ok, why, nret, ncall))
    if all(v[2] for v in verdicts):
        tallies['INLINABLE (callee never returns)'] += 1
        ok_list.append((f['addr'], r['name'], r['file'], r['bytes'],
                        [('%08X' % s, '%08X' % c) for s, c, _o, _w, _r, _n in verdicts]))
    else:
        tallies['callee can also return'] += 1

print('blocked functions by inline verdict:')
for k, n in sorted(tallies.items(), key=lambda kv: -kv[1]):
    print('  %-40s %3d' % (k, n))
print('\nthe INLINABLE subset:')
for addr, name, fname, nbytes, sites in ok_list:
    print('  %08X %-30s %-28s %4d B  calls %s' % (addr, name, fname, nbytes, sites))

if '--fns' in sys.argv:
    # the --fns spec for tools/port_emit_batch.py, including the one tail-only function
    spec = ['%08X:%s:%s' % (addr, name, fname) for addr, name, fname, _b, _s in ok_list]
    spec.append('800A05FC:atn_Anim_evalNode:game_gauge.c')
    print('\n--fns "%s"' % ','.join(spec))
