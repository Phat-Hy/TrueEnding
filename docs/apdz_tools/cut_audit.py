"""THE LOOP-ACROSS-A-PIECE-CUT AUDIT (5c.46 AP-EN).

`0x8004CEBC` (the tail piece of `fn_8004CD5C`) is a row that AP-EL bisected: alone it moves the
gate's content reference at sampled frame 2790 while every per-row instrument - pc, lr, the
decrementer drain, the whole register file, the stores and the GX stream - agrees. The shape is a
piece cut at a call CONTINUATION whose own region is entered in the MIDDLE of a loop that the
PREVIOUS piece already covers as a region:

    piece 0  0x8004CD5C .. 0x8004CEBC   REGION, 99 insns - the whole function: the prologue, the
            loop body, the `bl` at 0x8004CEB8 (its EXIT) and the epilogue, with the back edge
            0x8004CF18 -> 0x8004CDC4 as a YIELD
    piece 1  0x8004CEBC .. 0x8004CF34   REGION, 85 insns - a SECOND ENTRY into the same loop, cut
            at the call's continuation, whose back edge yields to 0x8004CDC4 - a head that lies
            OUTSIDE piece 1's linear range and INSIDE piece 0's

So the two pieces own the SAME loop from opposite ends: piece 0 runs the loop and exits at the
`bl`, piece 1 is entered after the `bl` and yields back to a label piece 0 owns. That is the
`-19` at f2790: not a value, a dispatch-boundary attribution.

The rule this measures:

    RULE a piece is refused when it is NOT the function's entry, it YIELDS, and a yield head lies
         in ANOTHER piece of the same function's LINEAR range - the row's own suspension hands the
         chassis a pc another row's range owns, so the two rows interleave around one loop and the
         hand-over moves WHERE the dispatch boundary falls.

`--dump PATH` writes the per-function piece/yield table (the expensive half: one region walk per
piece) so rule variants can be evaluated without re-walking the chunks. The default reads that
dump when it exists.
"""
import sys, json, argparse
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'tools'))
import port_split_bl as P

DUMP = Path(__file__).resolve().parents[2] / 'logs_ap' / 'cut_audit_cache.json'


def build():
    chunks = P.Chunks()
    funcs = P.parse_symbols()
    rows = P.manifest_pcs()
    out = {}
    for pc, f in sorted(funcs.items()):
        if f.get('end') is None or f['end'] <= f['addr']:
            continue
        try:
            pieces, _calls = P.plan(funcs, chunks, f)
        except Exception:
            continue
        if len(pieces) < 2:
            continue
        ps = []
        for p in pieces:
            members, exits, calls, yields, bad = P.region_of(chunks, p['pc'])
            ps.append({'pc': p['pc'], 'end': p['end'],
                       'yields': [[s, m, h, bool(c)] for s, m, h, c in yields],
                       'bad': bad,
                       'nmembers': len(members)})
        out['0x%08X' % f['addr']] = {'end': f['end'], 'name': f.get('name', ''),
                                     'pieces': ps,
                                     'row_pcs': [p['pc'] for p in pieces if p['pc'] in rows]}
    return out


def evaluate(data):
    """RULE: a non-entry piece that YIELDS to a head inside ANOTHER piece's linear range."""
    enabled, queue = [], []
    for fn, rec in data.items():
        ps = rec['pieces']
        for i, p in enumerate(ps):
            if i == 0 or p['bad']:
                continue
            for site, mnem, head, cond in p['yields']:
                owner = None
                for j, q in enumerate(ps):
                    if j == i:
                        continue
                    if q['pc'] <= head < q['end']:
                        owner = (j, q['pc'])
                        break
                if owner is None:
                    continue
                item = {'fn': fn, 'name': rec['name'], 'pc': p['pc'], 'end': p['end'],
                        'index': i, 'pieces': len(ps), 'site': site, 'head': head,
                        'cond': cond, 'owner': owner,
                        'row': p['pc'] in rec['row_pcs'],
                        'fn_row': bool(rec['row_pcs'])}
                (enabled if item['row'] else queue).append(item)
                break                               # one hit per piece is enough
    return enabled, queue


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--dump', action='store_true')
    ap.add_argument('--show-queue', action='store_true')
    a = ap.parse_args()
    if a.dump or not DUMP.exists():
        data = build()
        DUMP.write_text(json.dumps(data), encoding='utf-8')
        print('# walked %d multi-piece function(s) -> %s' % (len(data), DUMP.name))
    else:
        data = json.loads(DUMP.read_text(encoding='utf-8'))
        print('# read %d multi-piece function(s) from %s' % (len(data), DUMP.name))
    en, q = evaluate(data)
    print('# RULE: a non-entry piece that yields to a head inside ANOTHER piece\'s linear range')
    print('#   fires on %d ENABLED row(s), %d queue piece(s), over %d function(s)'
          % (len(en), len(q), len({x['fn'] for x in en + q})))
    for x in en:
        print('ROW  0x%08X  fn %s 0x%08X %s  piece %d/%d end 0x%08X  yield 0x%08X -> 0x%08X%s  '
              'head owned by piece %d (0x%08X)'
              % (x['pc'], x['fn'], int(x['fn'], 16), x['name'], x['index'], x['pieces'],
                 x['end'], x['site'], x['head'], ' cond' if x['cond'] else '',
                 x['owner'][0], x['owner'][1]))
    if a.show_queue:
        for x in q:
            print('queue 0x%08X  fn %s %s  piece %d/%d  yield 0x%08X -> 0x%08X  head in piece %d'
                  % (x['pc'], x['fn'], x['name'], x['index'], x['pieces'], x['site'],
                     x['head'], x['owner'][0]))
    return 0


if __name__ == '__main__':
    sys.exit(main())
