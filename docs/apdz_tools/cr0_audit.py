"""THE CR0 AUDIT (5c.46 AP-ES; closure-aware as of AP-ET) - a compare writes CR0, and a body that
renders one without writing it is measured-clean only by coincidence.

The mechanism was found on the gate: `fn_80490EA0` (0x80490EA0) is a 24-byte HAND-WRITTEN body -

    lwz r0,0x88(r3) ; rlwinm r0,r0,1,31,31 ; cmplwi r0,1 ; bclr 12,2 ; b hud_updateTargetReticle

- and its body returned on the bit test without ever writing `cr0`. It read **0 register
disagreements** in the accepted gate (b84) and then **10 966 / 18 841 disagreements, first=cr** on the
two runs whose timeline shifted (gate_b89 a2, gate_b88) - because `cmplwi` writes CR0 and the ambient
CR0 only HAPPENED to match on the accepted timeline's calls.

THE ZERO WAS A COINCIDENCE, NOT A MEASUREMENT. This audit measures the class without running anything:
for every ENABLED row it reads the row's own PIECE from the planner and counts the instructions in it
that write CR0 (compares, and the record forms whose trailing `.` sets CR0), then counts the
`cpu->cr` writes reachable from that row's body function.

    MISSING   the piece has CR0-writing instruction(s) and NOTHING in the body's call closure writes
              cpu->cr
    PARTIAL   the closure writes cpu->cr fewer times than the piece has such instructions
    MEDIATED  the body itself writes nothing and the write is in a STATIC HELPER it calls (AP-DT/
              AP-DU/AP-DV's `tls_cr0_set` shape). The first version of this tool counted only the
              body's own text and priced 11 already-fixed rows as MISSING; a helper IS the write.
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
# Any definition, for the call closure: a static helper is a write too (AP-ET).
FUNC = re.compile(r'^[A-Za-z_][\w \t\*]*?\b([A-Za-z_]\w*)\s*\([^;{}]*\)\s*\{', re.M)
CALL = re.compile(r'\b([A-Za-z_]\w*)\s*\(')
WRITE = re.compile(r'cpu->cr\s*=[^=]|= cpu->cr\s*[|&]')
COMMENT = re.compile(r'/\*.*?\*/|//[^\n]*', re.S)


def braced(text, start):
    """`start` is the index of the body's first character (just after `{`); return (body, end)."""
    depth, i = 0, start - 1
    while i < len(text):
        c = text[i]
        if c == '{':
            depth += 1
        elif c == '}':
            depth -= 1
            if depth == 0:
                break
        i += 1
    return text[start:i], i


def definitions(text):
    """{name: body text} for every definition found at the start of a line in `text`."""
    out = {}
    for m in FUNC.finditer(text):
        body, _end = braced(text, m.end())
        out.setdefault(m.group(1), body)
    return out


def body_cr_writes():
    """{row pc: (direct writes in the body, closure writes through static helpers)}"""
    g = {}
    rows = {}
    for f in sorted((ROOT / 'port' / 'native').glob('*.c')):
        text = f.read_text(encoding='utf-8', errors='replace')
        for name, body in definitions(text).items():
            g.setdefault(name, body)
        for m in BODY.finditer(text):
            body, _end = braced(text, m.end())
            rows[int(m.group(2), 16)] = body
    # The helpers a body may call live in the core too (ppc_* / mem_* / tls_*), and the shared CR
    # helper (recomp/tls_native_cr.h) is a HEADER - a helper is a write wherever it is defined.
    extra = sorted((ROOT / 'recomp').glob('*.c')) + sorted((ROOT / 'recomp').glob('*.h')) + \
        sorted((ROOT / 'tools' / 'DolRecomp' / 'src' / 'cpu').glob('*.c')) + \
        sorted((ROOT / 'tools' / 'DolRecomp' / 'src' / 'cpu').glob('*.h'))
    for f in extra:
        for name, body in definitions(f.read_text(encoding='utf-8', errors='replace')).items():
            g.setdefault(name, body)

    def closure(name, depth):
        # 5c.46 AP-ET: SUM OVER CALL OCCURRENCES, not over a set of callee names. A body calling the
        # helper once per compare site writes CR once per call; a set-based walk counted the helper
        # ONCE and priced a three-site body as one write (a PARTIAL that is not one).
        if name not in g or depth > 6:
            return 0
        body = COMMENT.sub(' ', g[name])
        n = len(WRITE.findall(body))
        for callee in CALL.findall(body):
            if callee != name:
                n += closure(callee, depth + 1)
        return n

    return {pc: (len(WRITE.findall(body)), closure('tls_native_fn_%08X' % pc, 0))
            for pc, body in rows.items()}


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

    n_ok = n_missing = n_partial = n_none = n_nosite = n_mediated = n_medi_only = 0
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
        direct, have = bodies.get(pc, (0, 0))
        if not expect:
            n_nosite += 1
            continue
        if have == 0:
            hits.append((pc, len(expect), direct, have, expect))
            n_missing += 1
        elif have < len(expect):
            hits.append((pc, len(expect), direct, have, expect))
            n_partial += 1
            if direct == 0:
                n_medi_only += 1
        else:
            n_ok += 1

    print('# %d enabled row(s); %d have no CR0-writing instruction in their piece, %d OK, '
          '%d MISSING, %d PARTIAL (%d of the PARTIAL write only through a helper), %d unusable'
          % (len(rows), n_nosite, n_ok, n_missing, n_partial, n_medi_only, n_none))
    print('#   (`in-body` counts cpu->cr writes in the row\'s own function; `closure` adds the static '
          'helpers it calls)')
    for pc, expect, direct, have, sites in hits:
        if a.only_missing and have != 0:
            continue
        st = ', '.join('%s %s' % (m, o) for _a, m, o in sites[:3])
        tag = 'MISSING' if have == 0 else ('MEDIATED' if direct == 0 else 'PARTIAL')
        print('0x%08X  %-8s CR0 site(s) %2d  in-body %d  closure %d   [%s]'
              % (pc, tag, expect, direct, have, st))
    if a.json:
        Path(a.json).write_text(json.dumps([[pc, e, d, h] for pc, e, d, h, _s in hits]),
                                encoding='utf-8')
        print('# wrote %s (%d row(s))' % (a.json, len(hits)))
    return 0


if __name__ == '__main__':
    sys.exit(main())
