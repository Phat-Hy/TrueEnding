"""AP-DZ: price the indirect worklist's top unmigrated targets as a batch.

For each target pc from tools/indirect_report.py: which function contains it, its source file, how
many of its pieces are clean, how many rows the REAL emitter would write, and what it refuses.

    python build/apdz_targets.py 8068204C 8009F444 80076FD4 8008E304 80680638 80084E44
"""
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
emitter = importlib.util.module_from_spec(spec)

chunks, funcs = P.Chunks(), P.parse_symbols()
rows_done = P.manifest_pcs() | P.replacements()

# The source file of each function, from the manifest's own block headers where it has one.
src_of = {}
for line in (ROOT / 'port' / 'native' / 'manifest.tsv').read_text(encoding='utf-8').splitlines():
    m = re.match(r'^#+ -+ (\S+) \(0x([0-9A-Fa-f]{8}), ([^)]+)\)', line)
    if m:
        src_of.setdefault(int(m.group(2), 16), (m.group(1), m.group(3)))

for a in sys.argv[1:]:
    pc = int(a, 16)
    f = P.find_function(funcs, '0x%08X' % pc)
    if f is None:
        print('%s  NO FUNCTION (not a symbol entry)' % a)
        continue
    # A target may be INSIDE a function (a label), not its entry - report both.
    inner = None
    if f['addr'] != pc:
        inner = pc
    cls, calls = P.classify(funcs, chunks, f)
    pieces, _ = P.plan(funcs, chunks, f)
    cuts = [p['pc'] for p in pieces]
    clean = [p for p in pieces if not P.piece_hazards(funcs, chunks, f, p, cuts)]
    plan = ROOT / 'build' / ('plan_%08X.txt' % f['addr'])
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        P.describe(funcs, f, pieces, [], chunks, True, False)
    plan.write_text(buf.getvalue(), encoding='utf-8', newline='\n')
    out = ROOT / 'build' / ('emit_%08X.c' % f['addr'])
    sys.argv = ['port_emit_pieces.py', str(plan), str(out), f['name']]
    ebuf = io.StringIO()
    with contextlib.redirect_stdout(ebuf):
        spec.loader.exec_module(emitter)
    m = re.search(r'emitted (\d+) piece\(s\), refused (\d+)', ebuf.getvalue())
    n_em, n_rf = (int(m.group(1)), int(m.group(2))) if m else (-1, -1)
    has_row = any(f['addr'] <= p < f['end'] for p in rows_done)
    name, src = src_of.get(f['addr'], (f.get('name', '?'), '?'))
    print('%s  %-30s %-28s %s  pieces %d clean %d emit %d refused %d  row=%s%s'
          % (a, name, src, cls, len(pieces), len(clean), n_em, n_rf,
             'YES' if has_row else 'no', '' if inner is None else '  (target is a LABEL inside it)'))
