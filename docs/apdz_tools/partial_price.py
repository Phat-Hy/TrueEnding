"""PRICE THE CHEAP COMPLETIONS (5c.46 AP-EQ).

`port_progress.py` reports two numbers that differ by a lot: **every piece migrated 24.39 %** and
**some piece migrated 40.34 %** of sampled dispatches. The 15.95-point gap is not work that is
missing a MECHANISM - it is hot functions that already have most of their pieces as rows and are
short a few. Those are the cheapest rows on the board, and nothing ranked them.

This tool joins three derivations:

  * the PLANNER's piece list per function (`port_split_bl.plan`), which is what the emitter would cut;
  * the MANIFEST's enabled rows (`manifest_pcs`), which is what is actually installed;
  * `logs_ap/coverage.tsv`, the gate's dispatch census, for the share.

and prints the functions where `0 < have < pieces`, ranked by the share you would GAIN by finishing
them (share, then share-per-missing-row). `--dry-run` asks the real emitter what those missing rows
would cost today (a refusal is named, never guessed) - because a missing piece that the emitter
cannot render is not a cheap completion, it is a table gap.

usage:
  python docs/apdz_tools/partial_price.py            # rank the partial functions by share
  python docs/apdz_tools/partial_price.py 25 --dry-run
"""
import re, sys, pathlib, collections
ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import port_split_bl as P

ch, funcs = P.Chunks(), P.parse_symbols()
rows = P.manifest_pcs()

# coverage.tsv: start -> (samples, share, name)
cov = {}
for line in (ROOT / 'logs_ap' / 'coverage.tsv').read_text(encoding='utf-8').splitlines():
    if line.startswith('#') or line.startswith('rank') or not line.strip():
        continue
    f = line.split('\t')
    cov[int(f[1], 16)] = (int(f[2]), float(f[3]), f[5])

part = []
for addr, f in sorted(funcs.items()):
    pieces, _calls = P.plan(funcs, ch, f)
    if not pieces:
        continue
    pcs = [p['pc'] for p in pieces]
    have = [p for p in pcs if p in rows]
    if not have or len(have) == len(pcs):
        continue
    samples, share, name = cov.get(addr, (0, 0.0, f.get('name', '')))
    part.append({'pc': addr, 'name': name, 'pieces': len(pcs), 'have': len(have),
                 'missing': len(pcs) - len(have), 'samples': samples, 'share': share,
                 'missing_pcs': [p for p in pcs if p not in rows]})

n = int(sys.argv[1]) if len(sys.argv) > 1 and sys.argv[1].isdigit() else 25
dry = '--dry-run' in sys.argv
part.sort(key=lambda r: (-r['share'], r['missing']))
print('# partial functions (0 < rows < pieces): %d ; they hold %.3f %% of sampled dispatches'
      % (len(part), sum(r['share'] for r in part)))
print('# %d functions with samples: %d' % (sum(1 for r in part if r['samples']), len(part)))
print('%-28s %-10s %5s %7s %4s %4s %9s' % ('name', 'pc', 'share%', 'samples', 'have', 'miss', 'share/row'))
for r in part[:n]:
    if not r['samples']:
        continue
    print('%-28s 0x%08X %6.3f %9d %4d %4d %9.4f'
          % (r['name'][:28], r['pc'], r['share'], r['samples'], r['have'], r['missing'],
             r['share'] / r['missing']))
if dry:
    print()
    print('# emitter dry-run over the missing pieces of the first %d (the real answer, not a guess):' % n)
    for r in part[:n]:
        if not r['samples']:
            continue
        specs = '%08X' % r['pc']
        import subprocess
        out = subprocess.run([sys.executable, str(ROOT / 'docs' / 'apdz_tools' / 'price_fns.py'), specs],
                             capture_output=True, text=True, encoding='utf-8', errors='replace',
                             cwd=str(ROOT))
        tail = [l for l in (out.stdout or '').splitlines() if l.strip()][-2:]
        print('  0x%08X %-26s %s' % (r['pc'], r['name'][:26], ' | '.join(tail)))
