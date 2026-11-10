"""THE CR0 AUDIT (5c.46 AP-ES): a compare writes CR0, and a body that renders one without writing it
is measured-clean only by coincidence.

The mechanism was found on the gate: `fn_80490EA0` (0x80490EA0) is a 24-byte HAND-WRITTEN body -

    lwz r0,0x88(r3) ; rlwinm r0,r0,1,31,31 ; cmplwi r0,1 ; bclr 12,2 ; b hud_updateTargetReticle

- and its body returned on the bit test without ever writing `cr0`. It read **0 register
disagreements** in the accepted gate (b84) and then **10 966 / 18 841 disagreements, first=cr** on the
two runs whose timeline shifted (gate_b89 a2, gate_b88) - because `cmplwi` writes CR0 and the ambient
CR0 only HAPPENED to match on the accepted timeline's calls.

THE ZERO WAS A COINCIDENCE, NOT A MEASUREMENT. This audit measures the class without running anything:
for every ENABLED row it reads the row's own PIECE from the planner and counts the instructions in it
that write CR0 (compares, and the record forms whose trailing `.` sets CR0), then counts the
`cpu->cr` writes in that row's body function.

    MISSING   the piece has CR0-writing instruction(s) and the body writes cpu->cr nowhere
    PARTIAL   the body writes cpu->cr fewer times than the piece has such instructions
    OK        the counts agree (or the piece has no CR0-writing instruction)

A PARTIAL is not automatically a defect (one C statement can serve two instructions, as a folded FP
guard does), but a MISSING body cannot be right unless the ambient CR0 is provably dead there - which
is exactly the claim fn_80490EA0 made and lost.

    python docs/apdz_tools/cr0_audit.py [--only-missing] [--json out.json]
"""
import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import port_split_bl as P

# The emitter's own compare list (tools/port_emit_pieces.py, CMP_MNEMS).
CMP_MNEMS = {'cmpwi', 'cmpw', 'cmplwi', 'cmplw', 'cmpi', 'cmp', 'cmpli', 'cmpl'}
# A body function for a row: the return type is not always u32 (AP-EP's instrument defect).
BODY = re.compile(r'^(\w+) tls_native_fn_([0-9A-Fa-f]{8})\(CPUState\* cpu[^)]*\)\s*\{', re.M)


def body_cr_writes():
    """{row pc: number of `cpu->cr` WRITES (not reads) inside that row's body function}"""
    out = {}
    for f in sorted((ROOT / 'port' / 'native').glob('*.c')):
        text = f.read_text(encoding='utf-8', errors='replace')
        for m in BODY.finditer(text):
            pc = int(m.group(2), 16)
            depth, i = 0, m.end() - 1
            while i < len(text):
                c = text[i]
                if c == '{':
                    depth += 1
                elif c == '}':
                    depth -= 1
                    if depth == 0:
                        break
                i += 1
            body = text[m.end():i]
            out[pc] = len(re.findall(r'cpu->cr\s*=[^=]', body))
    return out


def writes_cr0(mnem, ops):
    m = mnem.lower()
    if m in CMP_MNEMS:
        return True
    if m.endswith('.'):
        return True
    return False


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--json')
    ap.add_argument('--only-missing', action='store_true')
    a = ap.parse_args()

    chunks = P.Chunks()
    funcs = P.parse_symbols()
    rows = sorted(P.manifest_pcs())
    bodies = body_cr_writes()

    n_ok = n_missing = n_partial = n_none = n_nosite = 0
    hits = []
    # 5c.46 AP-ES FOLLOW-UP: a row is not always a FUNCTION ENTRY. 1 762 of the 2 218 enabled rows are
    # CONTINUATION pieces (the first version of this tool read `funcs.get(pc)` and counted every one of
    # them as "unusable", which would have priced the class off the entry rows only). The owning
    # function is the one whose [addr, end) contains the pc; the row's piece is then the planned piece
    # whose pc matches, and the CR0 sites are the instructions in [pc, piece_end) of the region that
    # contains it.
    def owning_function(pc):
        f = funcs.get(pc)
        if f is not None and f.get('end'):
            return f
        for cand in funcs.values():
            if cand.get('end') and cand['addr'] <= pc < cand['end']:
                return cand
        return None

    for pc in rows:
        f = owning_function(pc)
        if f is None:
            n_none += 1
            continue
        pieces, _calls = P.plan(funcs, chunks, f)
        piece = next((p for p in pieces if p['pc'] == pc), None)
        if piece is None:
            n_none += 1
            continue
        members, _e, _c, _y, bad = P.region_of(chunks, pc)
        if bad:
            n_none += 1
            continue
        expect = [(addr, mnem, ops) for addr, mnem, ops in members
                  if pc <= addr < piece['end'] and writes_cr0(mnem, ops)]
        have = bodies.get(pc)
        if not expect:
            n_nosite += 1
            continue
        if have is None or have == 0:
            hits.append((pc, len(expect), 0, expect))
            n_missing += 1
        elif have < len(expect):
            hits.append((pc, len(expect), have, expect))
            n_partial += 1
        else:
            n_ok += 1

    print('# %d enabled row(s); %d have no CR0-writing instruction in their piece, %d OK, '
          '%d MISSING, %d PARTIAL, %d unusable'
          % (len(rows), n_nosite, n_ok, n_missing, n_partial, n_none))
    print('#   (a body of 0 means no cpu->cr write was found at all)')
    for pc, expect, have, sites in hits:
        st = ', '.join('%s %s' % (m, o) for _a, m, o in sites[:3])
        print('0x%08X  CR0 site(s) in its piece %d, cpu->cr writes in the body %d   [%s]'
              % (pc, expect, have, st))
    if a.json:
        Path(a.json).write_text(json.dumps([[pc, e, h] for pc, e, h, _s in hits]), encoding='utf-8')
        print('# wrote %s (%d row(s))' % (a.json, len(hits)))
    return 0


if __name__ == '__main__':
    sys.exit(main())
