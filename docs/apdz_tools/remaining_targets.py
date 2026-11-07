"""AP-DZ2: of the indirect targets still WITHOUT a row, which are cheap (no new capability) and which
need one? A ranked answer for the next session, computed from the guest's own pairs.

    python docs/apdz_tools/remaining_targets.py [top]
"""
import collections
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
import port_split_bl as P

TOPN = int(sys.argv[1]) if len(sys.argv) > 1 else 25
LOG = ROOT / 'logs_ap' / 'gate_batch18.log.a1'

PAIR = re.compile(r'^\[NativeIndirect\]\s+site ([0-9A-F]{8}) -> ([0-9A-F]{8})\s+(\d+) call\(s\)')
pairs = []
for line in LOG.read_text(encoding='utf-8', errors='replace').splitlines():
    m = PAIR.match(line)
    if m:
        pairs.append((int(m.group(1), 16), int(m.group(2), 16), int(m.group(3))))

chunks, funcs = P.Chunks(), P.parse_symbols()
rows = P.manifest_pcs() | P.replacements()


def fn_of(pc):
    for f in funcs.values():
        if f['addr'] <= pc < f['end']:
            return f
    return None


covered = collections.Counter()
todo = collections.Counter()
for site, target, n in pairs:
    f = fn_of(target)
    if f is None:
        continue
    if any(f['addr'] <= p < f['end'] for p in rows):
        covered[f['addr']] += n
    else:
        todo[f['addr']] += n

print('targets still without a row, by indirect calls:')
print('  %-10s %-30s %8s  %-9s %s' % ('pc', 'function', 'calls', 'class', 'pieces/clean/emit/refused'))
for addr, n in todo.most_common(TOPN):
    f = fn_of(addr)
    cls, _ = P.classify(funcs, chunks, f)
    pieces, _ = P.plan(funcs, chunks, f)
    cuts = [p['pc'] for p in pieces]
    clean = [p for p in pieces if not P.piece_hazards(funcs, chunks, f, p, cuts)]
    print('  %08X %-30s %8d  %-9s %d/%d/%d/%s'
          % (addr, f.get('name', '?'), n, cls, len(pieces), len(clean), len(clean),
             len(pieces) - len(clean)))
