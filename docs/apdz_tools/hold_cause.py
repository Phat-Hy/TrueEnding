"""AP-EW: price a HELD row's CAUSE, statically - three diagnoses, three different prices.

Every hold in the manifest is a measurement ("0 call(s) in a 3 520-frame gate"), and AP-EW
re-measured all of them on the current tree: the answer is still 0 for every one. So the question
stops being "does it dispatch" and becomes "WHY NOT", because the three answers have different
prices:

  SUBSUMED    The pc's instructions are executed by ANOTHER ROW'S REGION BODY - the region form
              walks the whole reachable graph, so a piece that begins at a branch-continuation can
              sit entirely inside the body of the row that precedes it. The pc therefore never
              becomes a dispatch point, and **no row can ever land there**: the code is already
              native, the "missing piece" is a metric artefact. Measured on the best row on the
              board: `gx_beginQuadBatch`'s piece 23 (`0x80075D64`) is `b 0x80075D74`, and
              `0x80074EC8.c`'s body for `0x80075BEC` contains labels `80075D68` .. `80075DC8` - the
              function's whole remaining code, executed natively, inside that one body.

  PREDECESSOR That pc is reached only from an instruction that is NOT in any port body, i.e. the
              recompiled chunk chains into it in-block (AP-EV (ww)). It becomes dispatchable when
              the PREDECESSOR is migrated - not by touching this row.

  CONTENT     Nothing in the chunk transfers to that pc at all: this content never takes that
              path. Needs targeted input or a save-state (the AP-DO verdict).

    python docs/apdz_tools/hold_cause.py [--fns <pc>,...] [--all]
"""
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent.parent
BODIES = ROOT / 'port' / 'native'


def load_manifest():
    rows = []
    for line in (BODIES / 'manifest.tsv').read_text(encoding='utf-8').splitlines():
        m = re.match(r'^(#?)\s*(0x[0-9A-Fa-f]{8})\s', line)
        if m:
            rows.append((m.group(1) == '', int(m.group(2), 16), line))
    return rows


def load_bodies():
    """pc -> set of body texts that define it (one function may span two files)."""
    label_owner = {}          # label pc -> body-defining pc
    body_of = {}              # pc -> text
    for path in sorted(BODIES.glob('fn_*.c')):
        text = path.read_text(encoding='utf-8', errors='replace')
        for m in re.finditer(r'^[A-Za-z_][A-Za-z0-9_]*\s+tls_native_fn_([0-9A-Fa-f]{8})\(', text, re.M):
            start = m.start()
            i = text.index('{', start)
            depth = 0
            for j in range(i, len(text)):
                if text[j] == '{':
                    depth += 1
                elif text[j] == '}':
                    depth -= 1
                    if depth == 0:
                        body_of[int(m.group(1), 16)] = text[start:j + 1]
                        break
    for pc, body in body_of.items():
        for m in re.finditer(r'^label_([0-9A-Fa-f]{8}):;', body, re.M):
            label_owner.setdefault(int(m.group(1), 16), pc)
    return label_owner, body_of


def load_chunk_edges():
    """label pc -> set of source pcs that transfer to it, from the generated chunks.

    The first version bounded the search with a 4000-character window after a label, which silently
    missed every edge whose `goto` sits further down the block and invented sources for labels
    followed by unrelated code - a false CONTENT verdict for the row. This walks each chunk once,
    remembers the CURRENT label, and attributes every `goto label_X;` to it. A `case 0x..: goto
    label_X` line is the dispatch entry, not an edge, and is skipped."""
    edges = {}
    lr_owner = {}
    for path in (ROOT / 'build' / 'recomp' / 'generated' / 'chunks').glob('*.c'):
        cur = None
        for line in path.read_text(encoding='utf-8', errors='replace').splitlines():
            m = re.match(r'^label_([0-9A-Fa-f]{8}):', line)
            if m:
                cur = int(m.group(1), 16)
                continue
            for m3 in re.finditer(r'ctx->lr = 0x([0-9A-Fa-f]{8})u;', line):
                if cur is not None:
                    lr_owner.setdefault(int(m3.group(1), 16), cur)
            if 'case 0x' in line:
                continue
            for m2 in re.finditer(r'goto label_([0-9A-Fa-f]{8});', line):
                if cur is not None:
                    edges.setdefault(int(m2.group(1), 16), set()).add(cur)
    return edges, lr_owner


def main():
    only = None
    for i, a in enumerate(sys.argv):
        if a == '--fns':
            only = set(int(x, 16) for x in sys.argv[i + 1].split(','))
    rows = load_manifest()
    label_owner, body_of = load_bodies()
    edges, lr_owner = load_chunk_edges()
    # AP-EW: --set enabled is the DETECTOR'S OWN CONTROL. Every enabled row dispatches, so a
    # classifier that calls any of them SUBSUMED/CONTINUATION is wrong; run it on the accepted set
    # before believing its verdicts on the held one (trap (gg): a counter that cannot distinguish
    # row sets is not an instrument).
    want = 'enabled' if '--set' in sys.argv and sys.argv[sys.argv.index('--set') + 1] == 'enabled' else 'held'
    held = [(pc, line) for en, pc, line in rows if en == (want == 'enabled')]
    enabled = set(pc for en, pc, line in rows if en)

    counts = {}
    detail = []
    for pc, line in held:
        # the held row's OWN body still defines its own label (the body is written, only the row is
        # commented) - that is not subsumption. Only an ENABLED row's body can execute this pc.
        owner = label_owner.get(pc)
        if owner == pc or owner not in enabled:
            owner = None
        if owner is not None:
            cause, extra = 'SUBSUMED', 'by the body of 0x%08X' % owner
        elif pc in lr_owner:
            site = lr_owner[pc]
            call_owner = label_owner.get(site)
            body = body_of.get(call_owner or -1, '')
            hands_over = ('return 0x%08Xu' % pc) in body or ('label_%08X:;' % pc) in body
            if call_owner is not None and call_owner in enabled and not hands_over:
                cause, extra = 'CONTINUATION', ('the call at 0x%08X is absorbed by 0x%08X, whose region '
                                                'runs past this pc and exits elsewhere' % (site, call_owner))
            else:
                cause, extra = 'CONTENT', 'call continuation of an unmigrated call at 0x%08X' % site
        else:
            srcs = sorted(edges.get(pc, ()))
            unmigrated = [s for s in srcs if s not in label_owner]
            if not srcs:
                cause, extra = 'CONTENT', 'no in-chunk transfer to this pc at all'
            elif unmigrated:
                cause, extra = 'PREDECESSOR', 'reached only from unmigrated %s' % ' '.join(
                    '0x%08X' % s for s in unmigrated[:3])
            else:
                cause, extra = 'CONTENT', 'every in-chunk source is migrated yet nothing dispatches'
        counts[cause] = counts.get(cause, 0) + 1
        detail.append((cause, pc, extra, line))

    print('# %d %s row(s): %s' % (len(held), 'enabled' if want == 'enabled' else 'commented', ', '.join('%s %d' % kv for kv in sorted(counts.items()))))
    for cause in ('SUBSUMED', 'CONTINUATION', 'PREDECESSOR', 'CONTENT'):
        group = [d for d in detail if d[0] == cause]
        if not group:
            continue
        print('\n== %s (%d)' % (cause, len(group)))
        for _, pc, extra, line in group:
            if only and pc not in only:
                continue
            print('  0x%08X  %s' % (pc, extra))
    return 0


if __name__ == '__main__':
    sys.exit(main())
