"""AP-EC: rank the `blocked` class by MEASURED dispatch samples, not by indirect calls.

    python docs/apdz_tools/blocked_hot.py [top]

Reads logs_ap/coverage.tsv (`TLS_COVERAGE=1`, one line per function: rank, start, samples, share, size,
name) and the class table from tools/port_split_bl.py, and prints the blocked functions that are actually
hot. A function already holding a row is flagged, because those are the ones a batch can extend rather
than introduce.

WHY THIS EXISTS: AP-EB chose its four functions by indirect-call rank, which puts UI formatters first and
hot gameplay/SDK code nowhere; AP-EC re-chose by measured weight and found `std_cos`/`std_sin` at 0.24 % of
ALL sampled dispatches each - two ~200-byte functions with no row. Also prints the piece count so the
piece/weight trade is visible before a batch is emitted (`fn_80209960`: 146 pieces for 0.026 % is a bad
trade).
"""
import collections
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
import port_split_bl as P

TOPN = int(sys.argv[1]) if len(sys.argv) > 1 else 30
COVERAGE = ROOT / 'logs_ap' / 'coverage.tsv'
if not COVERAGE.exists():
    print('no %s - run the runner once with TLS_COVERAGE=1' % COVERAGE)
    sys.exit(2)

samples = {}
for line in COVERAGE.read_text(encoding='utf-8', errors='replace').splitlines():
    if line.startswith('#') or line.startswith('rank'):
        continue
    f = line.split('\t')
    if len(f) < 6:
        continue
    samples[int(f[1], 16)] = (int(f[2]), float(f[3]), int(f[4]), f[5])

chunks, funcs = P.Chunks(), P.parse_symbols()
rows = P.manifest_pcs() | P.replacements()

by_class = collections.Counter()
hot = []
for addr in sorted(funcs):
    f = funcs[addr]
    if f['section'] != '.text':
        continue
    cls, _ = P.classify(funcs, chunks, f)
    by_class[cls] += 1
    if cls != 'blocked':
        continue
    n, share, size, name = samples.get(addr, (0, 0.0, f['end'] - f['addr'], f['name']))
    if n == 0:
        continue
    has_row = any(f['addr'] <= p < f['end'] for p in rows)
    hot.append((n, share, addr, name, size, has_row))
hot.sort(reverse=True)
print('classes: %s' % dict(by_class))
print('blocked functions with samples > 0: %d' % len(hot))
print('%-10s %-30s %10s %7s %7s %s' % ('pc', 'name', 'samples', 'share%', 'bytes', 'row?'))
for n, share, addr, name, size, has_row in hot[:TOPN]:
    print('%-10X %-30s %10d %7.3f %7d %s' % (addr, name[:29], n, share, size,
                                              'yes' if has_row else 'no'))
