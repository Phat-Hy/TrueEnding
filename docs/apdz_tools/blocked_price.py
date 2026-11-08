"""AP-CF: PRICE the remaining `blocked` class - rows per share, before a batch is chosen.

    python docs/apdz_tools/blocked_price.py [top] [--min-share X]

`blocked_hot.py` ranks the class by measured dispatch samples and flags what already has a row. This
one takes the functions that are still ROWLESS and, for each, DRY-RUNS THE REAL EMITTER over its plan -
so the number printed is the number of rows the batch would actually add, not an estimate from the
instruction stream. The point is the trade the AP-EC batch made explicit: `fn_80209960` is 146 rows for
0.026 % of sampled dispatches while `std_cos` was 1 row for 0.249 %, and only the measurement shows it.

Columns:
    samples   dispatch samples for the function in logs_ap/coverage.tsv (every 8th block)
    share%    its share of ALL sampled dispatches
    cum%      running total of the column above, so a batch's combined weight is visible
    bytes     function size from config/symbols.txt
    pieces    planned pieces (the pcs the chassis would dispatch)
    emit      rows the emitter produces today (dry run)
    refuse    pieces it refuses rather than approximates
    rows/%    emit / share% - rows bought per point of measured weight; LOWER IS BETTER

A function whose emitter refuses everything contributes 0 rows and must not be counted as coverage;
it is left in the table (with emit 0) because "refused" is a different fact from "not chosen".
"""
import collections
import contextlib
import importlib.util
import io
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
import port_split_bl as P

args = [a for a in sys.argv[1:] if not a.startswith('--')]
TOPN = int(args[0]) if args else 40
MIN_SHARE = 0.0
for i, a in enumerate(sys.argv):
    if a == '--min-share':
        MIN_SHARE = float(sys.argv[i + 1])

COVERAGE = ROOT / 'logs_ap' / 'coverage.tsv'
if not COVERAGE.exists():
    print('no %s - run the runner once with TLS_COVERAGE=1' % COVERAGE)
    sys.exit(2)

samples = {}
total_samples = 0
for line in COVERAGE.read_text(encoding='utf-8', errors='replace').splitlines():
    if line.startswith('#'):
        m = re.search(r'samples=(\d+)', line)
        if m:
            total_samples = int(m.group(1))
        continue
    if line.startswith('rank'):
        continue
    f = line.split('\t')
    if len(f) < 6:
        continue
    samples[int(f[1], 16)] = (int(f[2]), float(f[3]), int(f[4]), f[5])

EMIT = ROOT / 'tools' / 'port_emit_pieces.py'
spec = importlib.util.spec_from_file_location('emitter', EMIT)


def dry_run(plan_path, out_path, name):
    emitter = importlib.util.module_from_spec(spec)
    sys.argv = ['port_emit_pieces.py', str(plan_path), str(out_path), name]
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        spec.loader.exec_module(emitter)
    text = buf.getvalue()
    m = re.search(r'emitted (\d+) piece\(s\), refused (\d+)', text)
    em, rf = (int(m.group(1)), int(m.group(2))) if m else (0, 0)
    reasons = collections.Counter()
    for line in text.splitlines():
        mm = re.match(r'\s+refused piece\s+\d+ [0-9A-F]+: (.*)$', line)
        if mm:
            why = mm.group(1)
            reasons[why.split()[0] if why.split() else why] += 1
    return em, rf, reasons


chunks, funcs = P.Chunks(), P.parse_symbols()
rows = P.manifest_pcs() | P.replacements()

cands = []
for addr in sorted(funcs):
    f = funcs[addr]
    if f['section'] != '.text':
        continue
    cls, _ = P.classify(funcs, chunks, f)
    if cls != 'blocked':
        continue
    n, share, size, name = samples.get(addr, (0, 0.0, f['end'] - f['addr'], f['name']))
    if n == 0 or share < MIN_SHARE:
        continue
    if any(f['addr'] <= p < f['end'] for p in rows):
        continue
    pieces, calls = P.plan(funcs, chunks, f)
    cands.append((n, share, addr, name, size, pieces, calls))

print('coverage total samples: %d   rowless blocked functions with samples: %d   combined share: %.3f %%'
      % (total_samples, len(cands), sum(c[1] for c in cands)))
cands.sort(reverse=True)
cands = cands[:TOPN]

print('% -9s %-28s %10s %7s %7s %6s %5s %5s %7s %s'
      % ('pc', 'name', 'samples', 'share%', 'cum%', 'bytes', 'piece', 'emit', 'rf', 'rows/%'))
cum = 0.0
tot_rows = 0
for n, share, addr, name, size, pieces, calls in cands:
    cum += share
    plan = ROOT / 'build' / ('plan_%08X.txt' % addr)
    if not plan.exists():
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            P.describe(funcs, funcs[addr], pieces, calls, chunks, True, False)
        plan.write_text(buf.getvalue(), encoding='utf-8', newline='\n')
    out = ROOT / 'build' / ('emit_%08X.c' % addr)
    em, rf, reasons = dry_run(plan, out, name)
    tot_rows += em
    ratio = ('%.1f' % (em / share)) if share > 0 and em else '-'
    print('%08X  %-28.28s %10d %7.3f %7.3f %6d %5d %5d %5d %7s %s'
          % (addr, name, n, share, cum, size, len(pieces), em, rf, ratio,
             (','.join('%s x%d' % (k, v) for k, v in reasons.most_common(2))) if rf else ''))
print('\nrows this batch would add: %d   for %.3f %% of sampled dispatches' % (tot_rows, cum))
