"""How much of the measured game path is migrated, in the plan's own units.

A function is COMPLETE when every piece its plan cuts is a manifest row; a function with some rows is
PARTIAL. Bytes come from config/symbols.txt, so the percentages can be read against NATIVE_PORT_PLAN §1
(3 024 game functions / 1 921 252 B on the measured path; 449 functions / 449 776 B in the 99 % slice).

    python tools/port_progress.py              # functions and bytes
    python tools/port_progress.py --coverage    # the same, weighted by DISPATCH SHARE (coverage.tsv)

The two views answer different questions and disagree on purpose. Functions/bytes is how much CODE is
native; the coverage view is how much WORK is. `SelectThread` (the guest OS idle spin) is 49.1 % of all
dispatches and needs no migration at all, which is why the coverage line is quoted with and without it.
"""
import pathlib
import re
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import port_split_bl as P

ROOT = pathlib.Path(__file__).resolve().parent.parent
TARGET_FUNCS, TARGET_BYTES = 3024, 1921252      # plan §1: the whole measured path, game code only
SLICE_FUNCS, SLICE_BYTES = 449, 449776          # plan §4: the first playable slice (99 % of dispatches)

ch, funcs = P.Chunks(), P.parse_symbols()
rows = P.manifest_pcs()
manifest = 0
for line in (ROOT / 'port' / 'native' / 'manifest.tsv').read_text(encoding='utf-8').splitlines():
    if re.match(r'^0x[0-9A-Fa-f]{8}\s', line):
        manifest += 1

# every function that has at least one row
host = {}
for pc in rows:
    f = funcs.get(pc) if pc in funcs else None
    if f is None:
        # a continuation piece: attribute it to the containing function
        best = None
        for g in funcs.values():
            if g['addr'] <= pc < g['end'] and (best is None or g['addr'] > best['addr']):
                best = g
        f = best
    if f is None:
        continue
    host.setdefault(f['addr'], f)

complete, partial, blocks = [], [], 0
for addr, f in sorted(host.items()):
    pieces, _calls = P.plan(funcs, ch, f)
    pcs = [p['pc'] for p in pieces]
    have = [p for p in pcs if p in rows]
    size = f['end'] - f['addr']
    blocks += size
    if have and len(have) == len(pcs):
        complete.append((addr, f['name'], size))
    else:
        partial.append((addr, f['name'], size, len(have), len(pcs)))

print('manifest rows            : %d' % manifest)
print('functions with >=1 row   : %d  (%d complete, %d partial)'
      % (len(host), len(complete), len(partial)))
print('bytes of those functions : %d' % blocks)
print()
print('vs the FIRST PLAYABLE SLICE (plan §4: %d functions / %d B)' % (SLICE_FUNCS, SLICE_BYTES))
print('  complete functions     : %d  = %.1f %%' % (len(complete), 100.0 * len(complete) / SLICE_FUNCS))
print('  any-row functions      : %d  = %.1f %%' % (len(host), 100.0 * len(host) / SLICE_FUNCS))
print('  complete bytes         : %d  = %.1f %%'
      % (sum(s for _a, _n, s in complete), 100.0 * sum(s for _a, _n, s in complete) / SLICE_BYTES))
print('  any-row bytes          : %d  = %.1f %%' % (blocks, 100.0 * blocks / SLICE_BYTES))
print()
print('vs the WHOLE MEASURED PATH (plan §1: %d functions / %d B)' % (TARGET_FUNCS, TARGET_BYTES))
print('  complete functions     : %.1f %%' % (100.0 * len(complete) / TARGET_FUNCS))
print('  any-row functions      : %.1f %%' % (100.0 * len(host) / TARGET_FUNCS))
print('  complete bytes         : %.1f %%'
      % (100.0 * sum(s for _a, _n, s in complete) / TARGET_BYTES))
print('  any-row bytes          : %.1f %%' % (100.0 * blocks / TARGET_BYTES))
print()
print('the largest COMPLETE functions:')
for addr, name, size in sorted(complete, key=lambda t: -t[2])[:8]:
    print('  0x%08X  %6d B  %s' % (addr, size, name))
print('the largest PARTIAL functions (rows/pieces):')
for addr, name, size, have, n in sorted(partial, key=lambda t: -t[2])[:8]:
    print('  0x%08X  %6d B  %-28s %d/%d' % (addr, size, name[:28], have, n))

if '--coverage' in sys.argv:
    # dispatch weighting: the plan orders work by measured share, so the percentage to quote is this one
    caddr = {a for a, _n, _s in complete}
    paddr = {a for a, _n, _s, _h, _c in partial}
    total = s_idle = s_complete = s_partial = 0
    for line in (ROOT / 'logs_ap' / 'coverage.tsv').read_text(encoding='utf-8').splitlines():
        if line.startswith('#') or line.startswith('rank') or not line.strip():
            continue
        f = line.split('\t')
        start, samples, name = int(f[1], 16), int(f[2]), f[5]
        total += samples
        if name == 'SelectThread':
            s_idle += samples
        if start in caddr:
            s_complete += samples
        elif start in paddr:
            s_partial += samples
    denom = total - s_idle
    print()
    print('DISPATCH-WEIGHTED (logs_ap/coverage.tsv)')
    print('  samples %d, of which SelectThread (idle, needs no migration) %d = %.1f %%'
          % (total, s_idle, 100.0 * s_idle / total))
    print('  every piece migrated : %.2f %% of all dispatches, %.2f %% without idle'
          % (100.0 * s_complete / total, 100.0 * s_complete / denom))
    print('  some piece migrated  : %.2f %% of all dispatches, %.2f %% without idle  (upper bound)'
          % (100.0 * (s_complete + s_partial) / total,
             100.0 * (s_complete + s_partial) / denom))
