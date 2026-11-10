"""Split each partial function's missing pieces into APPENDABLE (no row at all) and HELD (a commented
row exists). Only the first kind can be taken by a re-emit/append batch; the second needs content
that reaches the piece, or an un-hold test."""
import re, sys, pathlib
ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import port_split_bl as P

ch, funcs = P.Chunks(), P.parse_symbols()
enabled, held = set(), set()
for line in (ROOT / 'port' / 'native' / 'manifest.tsv').read_text(encoding='utf-8').splitlines():
    m = re.match(r'^(#?)(0x[0-9A-Fa-f]{8})\s', line)
    if m:
        (held if m.group(1) == '#' else enabled).add(int(m.group(2), 16))

cov = {}
for line in (ROOT / 'logs_ap' / 'coverage.tsv').read_text(encoding='utf-8').splitlines():
    if line.startswith('#') or line.startswith('rank') or not line.strip():
        continue
    f = line.split('\t')
    cov[int(f[1], 16)] = (float(f[3]), f[5])

out = []
for addr, f in funcs.items():
    pieces, _c = P.plan(funcs, ch, f)
    if not pieces:
        continue
    pcs = [p['pc'] for p in pieces]
    have = [p for p in pcs if p in enabled]
    if not have or len(have) == len(pcs):
        continue
    app = [p for p in pcs if p not in enabled and p not in held]
    hld = [p for p in pcs if p in held]
    share, name = cov.get(addr, (0.0, f.get('name', '')))
    if not share:
        continue
    out.append((share, addr, name, len(pcs), len(have), app, hld))
out.sort(reverse=True)
print('# %d partial functions with samples' % len(out))
for share, addr, name, n, have, app, hld in out[:20]:
    print('%-28s 0x%08X %6.3f %% %3d/%3d appendable=%-2d held=%-2d %s'
          % (name[:28], addr, share, have, n, len(app), len(hld),
             ' '.join('%08X' % p for p in app[:6]) + (' ...' if len(app) > 6 else '')))
tot_app = sum(len(a) for _s, _p, _n, _x, _y, a, _h in out)
print('# appendable rows across the whole partial set: %d (held: %d)'
      % (tot_app, sum(len(h) for _s, _p, _n, _x, _y, _a, h in out)))
