"""For each untouched function, dry-run the real emitter and count emitted / refused rows, grouped by
refusal reason. Answers two questions at once: which functions give rows today, and which translator
entry unlocks the most refused rows. Run from the workspace root: python tools/port_survey_queue.py [N]
"""
import sys, io, re, importlib.util, contextlib, pathlib, collections

ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
import port_split_bl as P

LIMIT = int(sys.argv[1]) if len(sys.argv) > 1 else 20
EMIT = ROOT / 'tools' / 'port_emit_pieces.py'
spec = importlib.util.spec_from_file_location('emitter', EMIT)
emitter = importlib.util.module_from_spec(spec)


def run_emitter(plan, out, name):
    sys.argv = ['port_emit_pieces.py', str(plan), str(out), name]
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        spec.loader.exec_module(emitter)
    return buf.getvalue()


chunks, funcs = P.Chunks(), P.parse_symbols()
rows_done = P.manifest_pcs() | P.replacements()
cands = []
for r, f, ch, d in P._queue_rows():
    if any(f['addr'] <= pc < f['end'] for pc in rows_done):
        continue
    cls, calls = P.classify(funcs, chunks, f)
    if cls not in ('split', 'inline', 'mixed'):
        continue
    pieces, _ = P.plan(funcs, chunks, f)
    cuts = [p['pc'] for p in pieces]
    clean = [p for p in pieces if not P.piece_hazards(funcs, chunks, f, p, cuts)]
    cands.append((len(clean), r['rank'], f, pieces, clean, r['name']))
cands.sort(key=lambda x: (-x[0], x[1]))

reasons = collections.Counter()
total_emit = 0
print('rank  pc        name                          pieces clean emit refuse  top refusal')
for clean, rank, f, pieces, cl, name in cands[:LIMIT]:
    plan = ROOT / 'build' / ('plan_%08X.txt' % f['addr'])
    if not plan.exists():
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            P.describe(funcs, f, pieces, P.plan(funcs, chunks, f)[1], chunks, True, False)
        plan.write_text(buf.getvalue(), encoding='utf-8', newline='\n')
    out = ROOT / 'build' / ('emit_%08X.c' % f['addr'])
    res = run_emitter(plan, out, name)
    m = re.search(r'emitted (\d+) piece\(s\), refused (\d+)', res)
    em, rf = (int(m.group(1)), int(m.group(2))) if m else (0, 0)
    total_emit += em
    top = []
    for line in res.splitlines():
        mm = re.match(r'\s+refused piece\s+\d+ [0-9A-F]+: (.*)$', line)
        if mm:
            why = mm.group(1)
            reasons[why.split()[0] if why.split() else why] += 1
            top.append(why)
    print('%-4d  %08X  %-28.28s %-6d %-5d %-4d %-6d %s'
          % (rank, f['addr'], name, len(pieces), clean, em, rf, top[0] if top else ''))
print('\ntotal emitted rows across survey:', total_emit)
print('refusals by first token:')
for k, v in reasons.most_common():
    print('  %-12s %d' % (k, v))
