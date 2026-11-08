"""AP-CF: price named functions through the REAL emitter - class, pieces, rows, refusals.

    python docs/apdz_tools/price_fns.py 80006594:__fill_mem,806255E0:CXUncompressLZ,...

Same dry run `blocked_price.py` uses, for a hand-picked list. It answers "what would this batch add"
without writing a body or a row, and it prints the refusal reason for every piece the table cannot
render - which is the difference between "not chosen" and "cannot be emitted today".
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

specs = []
for a in sys.argv[1:]:
    pc, _, name = a.partition(':')
    specs.append((pc.lower().replace('0x', ''), name))

print('%-9s %-28s %6s %4s %6s %5s %5s %s' % ('pc', 'name', 'bytes', 'cls', 'pieces', 'emit', 'rf', 'refusals'))
tot_e = tot_p = 0
for pc, name in specs:
    f = P.find_function(funcs, '0x' + pc)
    cls, _ = P.classify(funcs, chunks, f)
    pieces, calls = P.plan(funcs, chunks, f)
    plan = ROOT / 'build' / ('plan_%s.txt' % pc)
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        P.describe(funcs, f, pieces, calls, chunks, True, False)
    plan.write_text(buf.getvalue(), encoding='utf-8', newline='\n')
    out = ROOT / 'build' / ('emit_%s.c' % pc)
    em, rf, reasons = dry_run(plan, out, name or f['name'])
    tot_e += em
    tot_p += len(pieces)
    print('%s %-28.28s %6d %4s %6d %5d %5d %s' % (pc, name or f['name'], f['end'] - f['addr'], cls,
                                                  len(pieces), em, rf,
                                                  ','.join('%s x%d' % (k, v) for k, v in reasons.most_common(3))))
print('\nrows this batch would add: %d of %d pieces' % (tot_e, tot_p))
