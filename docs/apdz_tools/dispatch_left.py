"""AP-CG: what is LEFT by measured weight, and can it be emitted TODAY?

    python docs/apdz_tools/dispatch_left.py [top] [--min-share X]

The ranking instrument for the whole board, not one class: every function in `logs_ap/coverage.tsv`
with NO ENABLED row (a held/commented row is reported as `parked`, because that work is already
decided and must not be re-proposed), ranked by dispatch share, with the REAL emitter dry-run over its
plan. Columns:

    share%   the function's share of ALL sampled dispatches
    cum%     running total - a batch's combined weight
    cls      classify(): leaf / split / mixed / blocked / inline / none
    pieces   planned pieces      emit  rows the emitter produces today       rf  refusals
    parked   `UNPROVEN` when the manifest already has this pc commented, else blank
    first refusal, so the next table entry (or mechanism) is named rather than guessed

Shares rank functions; ENTRY REACHABILITY decides whether a row can take them (AP-CF: CXUncompressLZ is
2.839 % and took 0 dispatches). This tool cannot answer that - only a run's [NativePiece] can - so it is
a PRICE, not a promise.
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
samples, total = {}, 0
for line in COVERAGE.read_text(encoding='utf-8', errors='replace').splitlines():
    if line.startswith('#'):
        m = re.search(r'samples=(\d+)', line)
        if m:
            total = int(m.group(1))
        continue
    if line.startswith('rank'):
        continue
    f = line.split('\t')
    if len(f) >= 6:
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
enabled = P.manifest_pcs()
held = {}          # pc -> 'UNPROVEN' | 'held', read off the manifest's OWN comment text
for line in (ROOT / 'port' / 'native' / 'manifest.tsv').read_text(encoding='utf-8').splitlines():
    if line.startswith('#0x') and '\t' in line:
        try:
            # 5c.46 AP-EH: `line[1:9]` read EIGHT characters after the '#', i.e. `0x8046E5` out of
            # `#0x8046E55C` - a pc that is one hex digit SHORT, so the `held` set never matched a
            # real address and the `parked` column was permanently blank. Measured after AP-EF:
            # nine held leaves worth 0.129 % were still being proposed as free rows, i.e. the next
            # session would have re-taken rows the gate had already proved dispatch ZERO times.
            # And the LABEL comes from the comment: a row held by measurement carries the AP-EB/AP-EX
            # note, an AP-DO row says `UNPROVEN` - the old test guessed `UNPROVEN` for any comment
            # whose pc fell inside the function, which mislabelled every held one-piece leaf.
            held[int(line[1:11], 16)] = 'UNPROVEN' if 'UNPROVEN' in line else 'held'
        except ValueError:
            pass
repl = P.replacements()

cands = []
for addr in sorted(funcs):
    f = funcs[addr]
    if f['section'] != '.text':
        continue
    n, share, size, name = samples.get(addr, (0, 0.0, f['end'] - f['addr'], f['name']))
    if n == 0 or share < MIN_SHARE:
        continue
    if any(f['addr'] <= p < f['end'] for p in enabled) or addr in repl:
        continue
    park = ''
    for p, lab in held.items():
        if f['addr'] <= p < f['end']:
            park = lab
            break
    cls, _ = P.classify(funcs, chunks, f)
    cands.append((n, share, addr, name, size, cls, park))

print('coverage total samples: %d   rowless functions with samples: %d   combined share: %.3f %%'
      % (total, len(cands), sum(c[1] for c in cands)))
cands.sort(reverse=True)
cands = cands[:TOPN]

print('%-27s %9s %7s %7s %-8s %6s %5s %4s %-10s %s'
      % ('name', 'pc', 'share%', 'cum%', 'cls', 'bytes', 'piece', 'emit', 'parked', 'first refusal'))
cum = 0.0
tot = 0
for n, share, addr, name, size, cls, park in cands:
    cum += share
    f = funcs[addr]
    pieces, calls = P.plan(funcs, chunks, f)
    plan = ROOT / 'build' / ('left_%08X.txt' % addr)
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        P.describe(funcs, f, pieces, calls, chunks, True, False)
    plan.write_text(buf.getvalue(), encoding='utf-8', newline='\n')
    out = ROOT / 'build' / ('left_%08X.c' % addr)
    em, rf, reasons = dry_run(plan, out, name)
    tot += em
    print('%-27.27s %08X %7.3f %7.3f %-8s %6d %5d %4d %-10s %s'
          % (name, addr, share, cum, cls, size, len(pieces), em, park,
             ','.join('%s x%d' % (k, v) for k, v in reasons.most_common(2))))
print('\nrows these %d functions would add today: %d   for %.3f %% of sampled dispatches'
      % (len(cands), tot, cum))
