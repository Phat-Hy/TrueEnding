"""Per-row report for the lazy-CR0 class (5c.46 AP-ET): the body's numbered lines and the CR-writing
instructions of the row's own PIECE, in program order.

    python docs/apdz_tools/cr0_sites.py 0x800B3F40 [0x...]

The audit (`cr0_audit.py`) says WHICH rows are MISSING; this says what the body looks like and where the
compares are, which is what a placement plan needs. The sites are the same derivation the audit uses
(the planner's piece and the region's members), so the two cannot disagree about the instruction list.
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import port_split_bl as P

BODY = re.compile(r'^(\w+) (tls_native_fn_([0-9A-Fa-f]{8}))\(CPUState\* cpu[^)]*\)\s*\{', re.M)
CMP = {'cmpwi', 'cmpw', 'cmplwi', 'cmplw', 'cmpi', 'cmp', 'cmpli', 'cmpl'}


def cr0_sites(mnem):
    m = mnem.lower()
    return m in CMP or m.endswith('.')


def main():
    want = [int(x, 0) for x in sys.argv[1:]]
    if not want:
        print(__doc__)
        return 2
    chunks = P.Chunks()
    funcs = P.parse_symbols()

    def owning(pc):
        f = funcs.get(pc)
        if f and f.get('end'):
            return f
        for c in funcs.values():
            if c.get('end') and c['addr'] <= pc < c['end']:
                return c

    bodies = {}
    for f in sorted((ROOT / 'port' / 'native').glob('*.c')):
        t = f.read_text(encoding='utf-8', errors='replace')
        for m in BODY.finditer(t):
            d, i = 0, m.end() - 1
            while i < len(t):
                c = t[i]
                if c == '{':
                    d += 1
                elif c == '}':
                    d -= 1
                    if d == 0:
                        break
                i += 1
            bodies[int(m.group(3), 16)] = (f.name, t[:m.start()].count('\n') + 1, t[m.start():i])

    for pc in want:
        fn = owning(pc)
        pieces, _ = P.plan(funcs, chunks, fn)
        piece = next((p for p in pieces if p['pc'] == pc), None)
        members, _e, _c, _y, bad = P.region_of(chunks, pc)
        sites = [(a, m, o) for a, m, o in members if pc <= a < piece['end'] and cr0_sites(m)]
        fname, line0, body = bodies[pc]
        print('=' * 100)
        print('0x%08X  %s:%d  piece ends 0x%08X  sites=%d  body-lines=%d%s'
              % (pc, fname, line0, piece['end'], len(sites), body.count('\n'),
                 '  [REGION UNUSABLE]' if bad else ''))
        for a, m, o in sites:
            print('   [site] 0x%08X  %-8s %s' % (a, m, o))
        for n, line in enumerate(body.split('\n')):
            print('%5d| %s' % (line0 + n, line))
    return 0


if __name__ == '__main__':
    sys.exit(main())
