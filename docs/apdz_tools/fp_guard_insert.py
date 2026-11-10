"""THE FP-GUARD HAND-INSERT PASS (5c.46 AP-EP).

`fp_guard_audit.py` (AP-EO) divides the enabled rows into three classes. 94 of the 162 affected
bodies were RE-EMITTED, because `reemit_drift.py` could prove that today's emitter reproduces every
non-guard line. **68 rows are HELD**: `reemit_drift.py` reports DIFF for them, and the diff is
always the same shape - the emitter now prints the region's OTHER PIECES as sibling functions, so a
wholesale rewrite would change the row set (and, for a handful, the body is hand-written and the
emitter's rendering would replace a hand-tuned translation with a mechanically equivalent one, which
is a bigger change than the fix under test).

For those 68 the guard is INSERTED instead: one

    ppc_fp_available_inline(cpu, 0x<pc>);   /* the chunk's FP guard: ... */

line immediately before each FP instruction, which is exactly where the emitter puts it (after the
label and the chunk's `cpu->downcount -= N;`, immediately before the instruction).

HOW THE SITE -> LINE MAPPING IS DERIVED, and why it is not guessed:

  * the sites come from the CHUNK, not from a mnemonic list: `ppc_fp_available_inline(ctx, 0x<pc>u)`
    appears 353 209 times over the 459 chunk files, and the region walk (`port_split_bl.region_of`)
    gives the row's piece as `[(addr, mnem, ops)]` in address order;
  * the LINE is found by the body's OWN trailing comment, normalised (whitespace and commas
    removed), because the comment is the instruction's disassembly text: the chunk renders
    `lfs     f1, 8(r3)` and the emitter `/* lfs f1,8(r3) */`, which are the same key;
  * the walk is IN ORDER and consumes each site once, so a repeated instruction (`lfs f1,0(r3)`
    twice) pairs first-to-first and second-to-second - which is correct because both sides are in
    program order.

Everything is verified before anything is written:
  * the sites' piece is `[row pc, piece end)` - the piece the BODY covers, not the whole region
    (0x800C82FC is the one row in the 68 where those differ: 162 sites inside its piece, 171 in the
    whole region, because 9 of them live in a sibling piece the row's body does not contain);
  * every site must be matched exactly once, and every unconsumed FP-looking line in the body is
    reported (`EXTRA`) - a mismatch refuses the row instead of guessing;
  * `--write` then re-reads every file, strips the inserted lines and asserts the file is
    byte-identical to what it was, and `git diff -U0 -- port/native` must show 0 removed lines.

Idempotent on the AUTO path only: a site whose pc already has a guard in the body is consumed (not
re-inserted), so a second run reports 0 lines to insert. A PLANNED row is NOT idempotent by design: its
line numbers are the ORIGINAL ones and the inserted guards shift them, so a second run FAILS LOUDLY with
BAD-ANCHOR - a checksum mismatch, never a double insertion.

usage:
  python docs/apdz_tools/fp_guard_insert.py --rows logs_ap/fp_guard_remaining.json           # report
  python docs/apdz_tools/fp_guard_insert.py --rows logs_ap/fp_guard_remaining.json --write
  python docs/apdz_tools/fp_guard_insert.py --manual docs/apdz_tools/fp_guard_manual.json    # the 19
  python docs/apdz_tools/fp_guard_insert.py --pcs 80051A88 --show                            # one row, verbose

THE 19 HAND-WRITTEN BODIES need `--manual <plan.json>`, because their bodies do not render the
chunk's FP instructions as FP instructions at all: a `stfs` is folded into `mem_write32`, an `lfs`
into `mem_read32`, six `psq_st` into one `mem_write32` loop, and a `fcmpo` into a C comparison. A
comment-key match therefore finds nothing, and rewriting the body is exactly what this pass must not
do. The plan names, per row, the BODY LINE the guard goes in front of:

    {"0x8008CD1C": [[ "0x8008CD1C", 52, "for (u32 i = 0; i < 12u; i++)" ], ...], ...}

   site pc, ORIGINAL line number, and a substring that line must contain (a checksum, so a drifted
   file refuses instead of inserting into the wrong place). Several sites may share one line: that is
   a FOLD (six `psq_st` rendered as one loop), and one guard line there is the whole write, because
   `ppc_fp_available_inline` only ORs MSR[FP] - the second and later writes at the same program point
   are no-ops. A guard is placed before the STATEMENT, never inside it: for a brace-less
   `for (...) stmt;` the anchor is the `for` line, which is also the only correct position.
"""
import argparse, json, pathlib, re, sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
import port_split_bl as P

# `tools/port_emit_pieces.py` is a SCRIPT, not a module: it reads sys.argv[1:4] at import time, so
# `from port_emit_pieces import ...` raises IndexError. Both facts this tool needs are therefore
# taken from their real source instead of being re-typed:
#
#   * the FP mnemonic set - read out of the FP_GUARD_MNEMS literal in that file, so a mnemonic added
#     there reaches the hand-insert pass with no second edit;
#   * the guard LINE - read out of a body AP-EO already RE-EMITTED, i.e. a line the emitter itself
#     wrote, with its pc field replaced by a placeholder. So an inserted line is byte-identical to an
#     emitted one, comments and spacing included, and this tool cannot drift from the emitter.
def _load_fp_guard_mnems():
    src = (ROOT / 'tools' / 'port_emit_pieces.py').read_text(encoding='utf-8')
    m = re.search(r'FP_GUARD_MNEMS\s*=\s*frozenset\(\s*"""(.*?)"""\s*\.split\(\)\)', src, re.S)
    if not m:
        raise SystemExit('the FP_GUARD_MNEMS literal was not found in tools/port_emit_pieces.py')
    return frozenset(m.group(1).split())


def _load_guard_template():
    for f in sorted((ROOT / 'port' / 'native').glob('*.c')):
        for line in f.read_text(encoding='utf-8', errors='replace').splitlines():
            m = re.match(r'^(\s*)ppc_fp_available_inline\(cpu, 0x[0-9A-F]{8}\)(.*)$', line)
            if m:
                return m.group(1), m.group(2)
    raise SystemExit('no already-emitted guard line to copy - re-emit a body first')


FP_GUARD_MNEMS = _load_fp_guard_mnems()
_GUARD_INDENT, _GUARD_TAIL = _load_guard_template()


def _fp_avail(pc8):
    """The emitter's guard line, with the pc substituted: `<pc8>` is 8 upper-case hex digits."""
    return '%sppc_fp_available_inline(cpu, 0x%s)%s' % (_GUARD_INDENT, pc8, _GUARD_TAIL)

GUARD_SITE = re.compile(r'ppc_fp_available_inline\(ctx, 0x([0-9A-Fa-f]{8})u\)')
GUARD_LINE = re.compile(r'^\s*ppc_fp_available_inline\(')
GUARD_PC = re.compile(r'ppc_fp_available_inline\(cpu, 0x([0-9A-Fa-f]{8})\)')
DEF = re.compile(r'^(\w+) tls_native_fn_([0-9A-Fa-f]{8})\(', re.M)
CMT = re.compile(r'/\*\s*(.*?)\s*\*/\s*$')


def norm(text):
    """The disassembly key: whitespace, commas and NUMBER BASE are formatting, nothing else is.

    `0x14(r3)` and `20(r3)` are the same effective address and hand-written bodies use both, so a
    hex literal is decimalised before comparing. That is the only leniency: a mnemonic or a register
    that differs is a different instruction and must refuse.
    """
    text = re.sub(r'0x([0-9A-Fa-f]+)', lambda m: str(int(m.group(1), 16)), text.strip().lower())
    return re.sub(r'[\s,]+', '', text)


def chunk_guard_sites():
    sites = {}
    for f in (ROOT / 'build' / 'recomp' / 'generated' / 'chunks').glob('*.c'):
        for m in GUARD_SITE.finditer(f.read_text(encoding='utf-8', errors='replace')):
            sites[int(m.group(1), 16)] = f.name
    return sites


def owner_files():
    """pc -> the body file that defines `tls_native_fn_<pc>` (a file may hold several rows)."""
    out = {}
    for f in sorted((ROOT / 'port' / 'native').glob('*.c')):
        text = f.read_text(encoding='utf-8', errors='replace')
        for m in DEF.finditer(text):
            out[int(m.group(2), 16)] = f
    return out


def fn_span(lines, pc):
    """(first, last) line indices of `tls_native_fn_<pc>`'s definition, brace-matched."""
    start = None
    for i, l in enumerate(lines):
        m = DEF.match(l)
        if m and int(m.group(2), 16) == pc:
            start = i
            break
    if start is None:
        return None
    depth, seen = 0, False
    for j in range(start, len(lines)):
        depth += lines[j].count('{') - lines[j].count('}')
        if '{' in lines[j]:
            seen = True
        if seen and depth <= 0:
            return start, j
    return None


def plan_row(pc, chunks, funcs, cg):
    """(sites, note): the FP-guarded sites of the row's PIECE, in address order."""
    f = funcs.get(pc)
    if f is None:
        return [], 'no symbol for this pc'
    pieces, _calls = P.plan(funcs, chunks, f)
    piece = next((p for p in pieces if p['pc'] == pc), None)
    if piece is None:
        return [], 'the planner has no piece starting at this pc'
    members, _e, _c, _y, bad = P.region_of(chunks, pc)
    if bad:
        return [], 'region refused: ' + bad
    sites = []
    for a, m, o in members:
        if a >= piece['end']:
            continue
        if a in cg:
            # Three independent derivations must agree: the chunk guards it, the emitter ranks it
            # FP, and the planner puts it in this row's piece.
            if m not in FP_GUARD_MNEMS:
                return [], 'chunk guards 0x%08X (`%s`) but the emitter does not rank it FP' % (a, m)
            sites.append((a, m, o))
    return sites, None


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--rows', help='a JSON list of rows, e.g. fp_guard_audit.py --json output')
    ap.add_argument('--pcs', help='comma-separated pcs')
    ap.add_argument('--manual', help='a JSON plan for the hand-written bodies (see the docstring)')
    ap.add_argument('--write', action='store_true')
    ap.add_argument('--show', action='store_true', help='print every insertion point')
    a = ap.parse_args()

    manual = {}
    if a.manual:
        raw = json.loads(pathlib.Path(a.manual).read_text(encoding='utf-8'))
        for k, v in raw.items():
            if k.startswith('_'):
                continue
            manual[int(k, 16)] = [(int(pc, 16), int(ln), s) for pc, ln, s in v]

    if a.rows:
        loaded = json.loads(pathlib.Path(a.rows).read_text(encoding='utf-8'))
        # A dict is the audit's --json list ([[pc, sites, have], ...]) OR a plan file (pc -> anchors);
        # both name rows, so either shape works here.
        if isinstance(loaded, dict):
            rows = sorted({int(k, 16) for k in loaded if not k.startswith('_')})
        else:
            rows = sorted({r[0] for r in loaded})
    elif a.pcs:
        rows = sorted({int(x, 16) for x in a.pcs.split(',')})
    else:
        ap.error('one of --rows / --pcs is required')

    chunks = P.Chunks()
    funcs = P.parse_symbols()
    cg = chunk_guard_sites()
    owners = owner_files()

    edits, report = {}, []
    n_insert = 0
    for pc in rows:
        sites, note = plan_row(pc, chunks, funcs, cg)
        if note:
            report.append((pc, 'REFUSED', note, len(sites), 0, 0))
            continue
        path = owners.get(pc)
        if path is None:
            report.append((pc, 'NO-BODY', 'no body function found', len(sites), 0, 0))
            continue
        lines = path.read_text(encoding='utf-8').splitlines()
        span = fn_span(lines, pc)
        if span is None:
            report.append((pc, 'NO-FN', 'function absent from the file that should hold it',
                           len(sites), 0, 0))
            continue
        first, last = span
        # guards already in the body, by pc
        have = set()
        for l in lines[first:last + 1]:
            m = GUARD_PC.search(l)
            if m:
                have.add(int(m.group(1), 16))
        # pair every site with a body line, in order; already-guarded sites consume their line too
        cursor, used, placed, missed = first, set(), [], []
        for addr, mnem, ops in sites:
            key = norm(mnem + ' ' + ops)
            hit = None
            for j in range(cursor, last + 1):
                if j in used or GUARD_LINE.match(lines[j]):
                    continue
                c = CMT.search(lines[j])
                if c and norm(c.group(1)) == key:
                    hit = j
                    break
            if hit is None:
                missed.append(addr)
                continue
            used.add(hit)
            cursor = hit
            if addr not in have:
                placed.append((hit, addr))
        # An FP-looking line no site claimed is a scope disagreement - refuse rather than guess.
        fp_keys = {norm(m + ' ' + o) for _a, m, o in sites}
        extra = [j for j in range(first, last + 1)
                 if CMT.search(lines[j]) and not GUARD_LINE.match(lines[j])
                 and norm(CMT.search(lines[j]).group(1)) in fp_keys and j not in used]

        # The manual plan: (site pc, original line number, checksum) -> insert before that line.
        # It is the ONLY source of edits for a planned row: the comment-key matcher is not consulted,
        # because a hand-written body can put an FP instruction in a BRACE-LESS `if`/`for` body
        # (0x8023329C's `if (r6arg != 0u) f0 = tls_fmuls(...)`) and a guard inserted in front of that
        # statement would silently make it unconditional. The plan must COVER every site: the pcs it
        # names, plus the ones already guarded, must be the site set exactly; a forgotten site refuses
        # the row, and each anchor's line must still contain its checksum.
        anchors = manual.get(pc)
        if anchors is not None:
            bad_note = None
            named = {spc for spc, _l, _s in anchors}
            uncovered = [a2 for a2, _m, _o in sites if a2 not in (set(have) | named)]
            manual_edits, seen_lines = [], set()
            for spc, ln, expect in anchors:
                j = ln - 1
                if j < 0 or j >= len(lines):
                    bad_note = 'anchor %08X line %d out of range' % (spc, ln)
                    break
                if expect not in lines[j]:
                    bad_note = ('anchor %08X line %d does not contain %r (found %r)'
                                % (spc, ln, expect, lines[j].strip()[:80]))
                    break
                if GUARD_LINE.match(lines[j]):
                    bad_note = 'anchor %08X line %d is already a guard line' % (spc, ln)
                    break
                if j not in seen_lines:
                    seen_lines.add(j)
                    manual_edits.append((j, spc))
            if bad_note:
                report.append((pc, 'BAD-ANCHOR', bad_note, len(sites), len(have), 0))
                continue
            if uncovered:
                report.append((pc, 'NOT-COVERED', 'no position for %s'
                               % ','.join('%08X' % x for x in uncovered), len(sites), len(have), 0))
                continue
            all_edits = manual_edits
            edits.setdefault(path, []).extend([(j, _fp_avail('%08X' % a2)) for j, a2 in all_edits])
            n_insert += len(all_edits)
            nlines = len(have) + len(all_edits)
            # `extra` is information here, not a refusal: a hand-written body may render an FP
            # instruction twice (a value and its spill), and the plan already covers the site.
            report.append((pc, 'HAND', '%s:%d  %d site(s) share a position, %d extra FP line(s)'
                           % (path.name, first + 1, len(sites) - nlines, len(extra)), len(sites),
                           nlines, len(all_edits)))
            if a.show:
                for j, a2 in all_edits:
                    print('    +%08X before %s:%d  %s' % (a2, path.name, j + 1,
                                                          lines[j].strip()[:110]))
            continue

        if missed or extra:
            report.append((pc, 'UNMATCHED',
                           'missed=%s extra=%d' % (','.join('%08X' % x for x in missed), len(extra)),
                           len(sites), len(have), 0))
            if a.show:
                for j in extra:
                    print('    EXTRA  %s:%d  %s' % (path.name, j + 1, lines[j].strip()[:120]))
                for x in missed:
                    print('    MISSED %08X' % x)
            continue
        if placed:
            edits.setdefault(path, []).extend(
                [(j, _fp_avail('%08X' % addr)) for j, addr in placed])
        n_insert += len(placed)
        report.append((pc, 'OK', '%s:%d' % (path.name, first + 1), len(sites), len(have) + len(placed),
                       len(placed)))
        if a.show:
            for j, addr in placed:
                print('    +%08X before %s:%d  %s' % (addr, path.name, j + 1,
                                                     lines[j].strip()[:110]))

    ok = [r for r in report if r[1] in ('OK', 'HAND')]
    n_hand = sum(1 for r in report if r[1] == 'HAND')
    print('# %d row(s): %d placed (%d auto, %d hand), %d not OK ; %d guard line(s) %s'
          % (len(report), len(ok), len(ok) - n_hand, n_hand, len(report) - len(ok), n_insert,
             'written' if a.write else 'to write'))
    for pc, kind, note, nsites, nlines, ins in report:
        print('%s %08X sites=%-3d lines=%-3d insert=%-3d fold=%-3d %s'
              % (kind.ljust(9), pc, nsites, nlines, ins, max(0, nsites - nlines), note))

    if not a.write:
        print('# dry run - nothing written (--write to apply)')
        return 0 if len(ok) == len(report) else 1
    if len(ok) != len(report):
        print('# REFUSING to write: not every row could be placed')
        return 1
    for path, edit in edits.items():
        before = path.read_text(encoding='utf-8')
        lines = before.splitlines()
        for j, text in sorted(edit, key=lambda e: -e[0]):
            lines.insert(j, text)
        after = '\n'.join(lines) + '\n'
        path.write_text(after, encoding='utf-8')
        restored = [l for l in after.splitlines() if not GUARD_LINE.match(l)]
        if restored != before.splitlines():
            raise SystemExit('# FATAL: %s does not restore after stripping the guards' % path.name)
        print('# wrote %s (%d guard line(s), restores clean)' % (path.name, len(edit)))
    return 0


if __name__ == '__main__':
    sys.exit(main())
