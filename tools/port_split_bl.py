"""port_split_bl - plan (and emit) the CONTINUATION SPLIT of a `bl` caller.

WHY. The native-replacement vehicle (`port/native/manifest.tsv`, tools/port_native.py) accepts a
function that runs as one native body. A `bl` caller cannot: its callee is another guest function
that must run, and the only way to run it is to hand the guest pc back to the chassis, exactly as
the original chunk's cross-chunk `bl` does (`ctx->lr = <cont>; ctx->pc = <target>; return;`). So the
caller is CUT at every `bl` into PIECES keyed by the pc the chassis dispatches - the function entry,
then each continuation address - and every piece is its own row:

    entry piece      0x800A0A1C -> call 0x800D1234, return to 0x800A0A24
    continuation     0x800A0A24 -> (no call) returns cpu->lr / the next call target

This script derives that decomposition from GROUND TRUTH, not from a body text: the generated chunk
(`build/recomp/generated/chunks/*.c`) carries every instruction address and the exact compiled form
of each branch, so the piece table cannot disagree with what the recompiler does. `--plan` prints it
for one function; `--list` finds the functions in the queue whose calls are ALREADY expressible.

WHAT THE PIECE TABLE SAYS, and the three refusals that matter:

  * a `bl` whose target is in ANOTHER chunk compiles to `ctx->lr = <cont>; ctx->pc = <t>; return;`
    -> the chassis dispatches the callee and, on its return, dispatches <cont>. Both dispatches
    happened in the original too, so the split is block-exact and the pieces charge only their own
    loop suspensions. SPLITTABLE.
  * a `bl` whose target is in the SAME chunk compiles to `ctx->lr = <cont>; goto label_<t>;` - the
    callee ran INSIDE the same block (like the same-chunk tail call of 5c.46 AP-CP), so the split
    would add two dispatches and the oracle cannot stop mid-block. NOT SPLITTABLE here.
  * `bctrl`/`bctr`/`blrl`/`bcctr` (an indirect call) has a data-dependent target: the piece's exit is
    not a pc the tool can name, and the oracle's stop would be a guess. NOT SPLITTABLE (yet).
  * `b <symbol>` (a tail call) is NOT a cut point: the piece ends at it and the callee returns to
    OUR caller. The `pc` row already carries that (5th column, 5c.46 AP-CP).

THE MANIFEST SHAPE a split produces (6 columns, written up in port/native/manifest.tsv's header):

    0x800A0A1C  tls_native_fn_800A0A1C  pc  u32,u32  0x800D1234  0x800A0A24
    ^ the piece's dispatch pc      ^ the call target (the oracle's stop)  ^ the continuation
    (the pc the chassis dispatches after the callee returns; the generator checks ctx->lr against it)

The LAST piece has no call, so it carries 4 columns and returns `cpu->lr` - or the value the
original restores from its own frame, which the piece reads exactly as the assembly does.

Usage:
  python tools/port_split_bl.py --plan atn_Anim_evalNode
  python tools/port_split_bl.py --plan 0x800A05FC
  python tools/port_split_bl.py --list 20            # candidates from the queue, best ranked first
  python tools/port_split_bl.py --list 20 --max-bytes 400 --min-rank 1
"""
import argparse
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
CHUNKS = ROOT / 'build' / 'recomp' / 'generated' / 'chunks'
SYMBOLS = ROOT / 'config' / 'symbols.txt'
MANIFEST = ROOT / 'port' / 'native' / 'manifest.tsv'
QUEUE = ROOT / 'docs' / 'PORT_DECOMPILE_QUEUE.md'

TEXT_CHUNK_BASE = 0x800081C0
CHUNK_SIZE = 0x4000

SYM = re.compile(r'^(\S+)\s*=\s*(\.[a-z0-9_]+):(0x[0-9A-Fa-f]{8});'
                 r'(?:\s*//\s*type:(\S+))?(?:\s*size:(0x[0-9A-Fa-f]+))?')
INSTR = re.compile(r'^\s*//\s*([0-9A-Fa-f]{8}):\s*(\S+)\s*(.*)$')
CHUNK_FILE = re.compile(r'chunk_(\d+)_text(\d+)_([0-9A-Fa-f]{8})\.c$')
QUEUE_ROW = re.compile(r'^\|\s*(\d+)\s*\|\s*`([^`]+)`\s*\|\s*`([^`]+)`\s*\|\s*(\d+)\s*\|')


def chunk_base(pc):
    """The base of the recompiled chunk that contains `pc` - the same map host_runner.c uses."""
    if pc < TEXT_CHUNK_BASE:
        return 0x80004000
    return TEXT_CHUNK_BASE + ((pc - TEXT_CHUNK_BASE) // CHUNK_SIZE) * CHUNK_SIZE


class Chunks:
    """Address -> (chunk base, file) and the instruction stream of any chunk, parsed once."""

    def __init__(self):
        self.by_base = {}
        for path in sorted(CHUNKS.glob('chunk_*.c')):
            m = CHUNK_FILE.search(path.name)
            if m:
                self.by_base[int(m.group(3), 16)] = path
        self._cache = {}

    def file_of(self, pc):
        return self.by_base.get(chunk_base(pc))

    def instrs(self, base):
        """[(addr, mnemonic, operands)] for every instruction emitted for chunk `base`."""
        if base in self._cache:
            return self._cache[base]
        path = self.by_base.get(base)
        out = []
        if path is not None:
            for line in path.read_text(encoding='utf-8', errors='replace').splitlines():
                m = INSTR.match(line)
                if m:
                    out.append((int(m.group(1), 16), m.group(2), m.group(3).strip()))
        self._cache[base] = out
        return out

    def calls_between(self, lo, hi):
        """Every branch that leaves a code range the chassis would have to dispatch.

        Returns a list of dicts: kind (bl|b|bctrl|none), site, target (0 when indirect),
        cont (the pc the original returns to, or 0), same_chunk (the callee ran in this block).
        """
        out = []
        for addr, mnem, ops in self.instrs(chunk_base(lo)):
            if addr < lo or addr >= hi:
                continue
            if mnem not in ('bl', 'b', 'bctrl', 'bctr', 'blrl', 'bcctr', 'bcctrl'):
                continue
            if mnem in ('bctrl', 'bctr', 'blrl', 'bcctr', 'bcctrl'):
                out.append({'kind': 'bctrl', 'site': addr, 'target': 0, 'cont': 0,
                            'same_chunk': True})
                continue
            tgt = ops.split()[0] if ops else ''
            if not tgt.startswith('0x'):
                continue                       # a local label: an ordinary branch, not a call
            target = int(tgt, 16)
            kind = 'bl' if mnem == 'bl' else 'b'
            out.append({'kind': kind, 'site': addr, 'target': target, 'cont': 0,
                        'same_chunk': chunk_base(target) == chunk_base(addr)})
        return out


def parse_symbols():
    funcs = {}
    for line in SYMBOLS.read_text(encoding='utf-8', errors='replace').splitlines():
        m = SYM.match(line.strip())
        if not m:
            continue
        sect, addr = m.group(2), int(m.group(3), 16)
        size = int(m.group(5), 16) if m.group(5) else 0
        funcs.setdefault(addr, {'name': m.group(1), 'section': sect, 'size': size})
    ordered = sorted(funcs)
    for i, addr in enumerate(ordered):
        f = funcs[addr]
        nxt = ordered[i + 1] if i + 1 < len(ordered) else addr + (f['size'] or 4)
        f['addr'] = addr
        f['end'] = min(addr + f['size'], nxt) if f['size'] else nxt
    return funcs


def find_function(funcs, what):
    if what.lower().startswith('0x'):
        addr = int(what, 16)
        if addr in funcs:
            return funcs[addr]
        raise SystemExit('no .text function at %s' % what)
    for f in funcs.values():
        if f['name'] == what:
            return f
    # fn_XXXXXXXX
    m = re.match(r'^fn_([0-9A-Fa-f]{8})$', what)
    if m:
        addr = int(m.group(1), 16)
        if addr in funcs:
            return funcs[addr]
    raise SystemExit('no function named %r in config/symbols.txt' % what)


def plan(funcs, chunks, f):
    """The piece table for one function. `pieces` are the pc the chassis would dispatch."""
    lo, hi = f['addr'], f['end']
    calls = chunks.calls_between(lo, hi)
    # A call's continuation is the next instruction address after the site. The generated chunk
    # states it explicitly (`ctx->lr = 0x...u`), and that value is what the split must reproduce.
    base = chunk_base(lo)
    instr = chunks.instrs(base)
    index = {addr: i for i, (addr, _, _) in enumerate(instr)}
    for c in calls:
        if c['kind'] in ('bl', 'b'):
            i = index.get(c['site'])
            nxt = instr[i + 1][0] if i is not None and i + 1 < len(instr) else 0
            c['cont'] = nxt if c['kind'] == 'bl' else 0   # a tail call has no continuation
    pieces = []
    cuts = [lo] + sorted({c['cont'] for c in calls if c['kind'] == 'bl' and c['cont']})
    for k, start in enumerate(cuts):
        end = cuts[k + 1] if k + 1 < len(cuts) else hi
        inside = [c for c in calls if start <= c['site'] < end]
        pieces.append({'pc': start, 'end': end, 'calls': inside})
    return pieces, calls


def describe(funcs, f, pieces, calls, chunks, show_asm=False, show_rows=False):
    print('function %s (0x%08X, %u B, %s)' % (f['name'], f['addr'], f['end'] - f['addr'],
                                              f['section']))
    print('chunk 0x%08X   pieces: %d   calls: %d' % (chunk_base(f['addr']), len(pieces),
                                                     len(calls)))
    ok = True
    for c in calls:
        if c['kind'] == 'bctrl':
            ok = False
            print('  REFUSE  %08X  indirect call (bctrl/bctr/blrl): target is data-dependent'
                  % c['site'])
            continue
        tag = 'tail  ' if c['kind'] == 'b' else 'call  '
        if c['kind'] == 'b':
            verdict = 'tail row (pc, 5th column 0x%08X)' % c['target']
            if c['same_chunk']:
                ok = False
                verdict = 'REFUSE same-chunk tail (oracle cannot stop mid-block)'
        elif c['same_chunk']:
            ok = False
            verdict = 'REFUSE same-chunk call (callee ran inside the same block)'
        else:
            verdict = 'split: %08X -> %08X, lr = %08X' % (c['site'], c['target'], c['cont'])
        print('  %s %08X  -> 0x%08X  (cont 0x%08X)  %s'
              % (tag, c['site'], c['target'], c['cont'], verdict))
    print('pieces:')
    rows = []
    for k, p in enumerate(pieces):
        calls_here = [c for c in p['calls']]
        first = calls_here[0] if calls_here else None
        if first is None:
            shape = 'returns (no call): 4 columns, body returns cpu->lr or the restored lr'
            rows.append('0x%08X  tls_native_fn_%08X  pc  <args>' % (p['pc'], p['pc']))
        elif first['kind'] == 'b':
            shape = 'tail to 0x%08X (5 columns)' % first['target']
            rows.append('0x%08X  tls_native_fn_%08X  pc  <args>  0x%08X'
                        % (p['pc'], p['pc'], first['target']))
        else:
            shape = 'call 0x%08X, continuation 0x%08X (6 columns)' % (first['target'],
                                                                      first['cont'])
            rows.append('0x%08X  tls_native_fn_%08X  pc  <args>  0x%08X  0x%08X'
                        % (p['pc'], p['pc'], first['target'], first['cont']))
        print('  piece %d: pc 0x%08X .. 0x%08X  %s' % (k, p['pc'], p['end'], shape))
        if show_asm:
            for addr, mnem, ops in chunks.instrs(chunk_base(p['pc'])):
                if p['pc'] <= addr < p['end']:
                    print('      %08X  %-8s %s' % (addr, mnem, ops))
    if show_rows:
        print('manifest rows (fill in <args>: every GPR/FPR the body reads before writing it, '
              'integers first, the k-th through gpr[3+k] and the m-th float through fpr[1+m]):')
        for r in rows:
            print('  ' + r)
    print('verdict: %s' % ('SPLITTABLE' if ok else 'NOT SPLITTABLE (see REFUSE above)'))
    return ok


def manifest_pcs():
    out = set()
    if MANIFEST.exists():
        for line in MANIFEST.read_text(encoding='utf-8', errors='replace').splitlines():
            m = re.match(r'^(0x[0-9A-Fa-f]{8})\s', line)
            if m:
                out.add(int(m.group(1), 16))
    return out


def replacements():
    out = set()
    path = ROOT / 'recomp' / 'replacements.c'
    if path.exists():
        for line in path.read_text(encoding='utf-8', errors='replace').splitlines():
            m = re.match(r'\s*case (0x[0-9A-Fa-f]+):', line)
            if m:
                out.add(int(m.group(1), 16))
    return out


def list_candidates(n, max_bytes, min_rank):
    """Functions from the 99 % slice that the split can express TODAY, best-ranked first."""
    import port_pilot
    chunks = Chunks()
    funcs = parse_symbols()
    syms = port_pilot.parse_symbols()
    done = manifest_pcs() | replacements()
    rows = []
    for r in port_pilot.parse_queue():
        if r['rank'] < min_rank:
            continue
        if not r['file'].startswith('game_') or r['bytes'] > max_bytes:
            continue
        pc = syms.get(r['name'])
        if pc is None and re.match(r'^fn_[0-9A-Fa-f]{8}$', r['name']):
            pc = int(r['name'][3:], 16)
        if pc is None or pc in done:
            continue
        f = funcs.get(pc)
        if f is None:
            continue
        pieces, calls = plan(funcs, chunks, f)
        kinds = [c['kind'] for c in calls]
        if not kinds or 'bctrl' in kinds:
            continue
        if any(c['same_chunk'] for c in calls if c['kind'] in ('bl', 'b')):
            continue
        if not any(c['kind'] == 'bl' for c in calls):
            continue                      # a tail-only function is not a continuation split
        rows.append((r, f, pieces, calls))
    rows.sort(key=lambda t: t[0]['rank'])
    rows = rows[:n]
    print('# %d candidate(s): every branch is a cross-chunk bl or b (no bctrl, no same-chunk call)'
          % len(rows))
    print('rank\tpc\tname\tfile\tbytes\tpieces\tcalls\ttails')
    for r, f, pieces, calls in rows:
        print('%d\t%08X\t%s\t%s\t%d\t%d\t%d\t%d'
              % (r['rank'], f['addr'], r['name'], r['file'], r['bytes'], len(pieces),
                 sum(1 for c in calls if c['kind'] == 'bl'),
                 sum(1 for c in calls if c['kind'] == 'b')))
    return 0


def classify_all():
    """The whole queue, by what the split can express TODAY. The planning number for the call wall.

    Four classes, and they need different work:
      leaf        no bl/b/tctrl at all - the old leaf batch (drained)
      tail        a tail call only - the `pc` + 5th column row (AP-CP)
      split       every call is a cross-chunk `bl`: N pieces, N rows (AP-CQ)
      same-chunk  a call or tail whose target is in the same chunk: the callee ran inside the same
                  block, so the oracle cannot stop mid-block and the charge would need two credits
      indirect    a bctrl/bctr/blrl somewhere: the exit is data-dependent
    """
    import port_pilot
    chunks = Chunks()
    funcs = parse_symbols()
    syms = port_pilot.parse_symbols()
    done = manifest_pcs() | replacements()
    counts = {'leaf': 0, 'tail': 0, 'split': 0, 'same-chunk': 0, 'indirect': 0, 'migrated': 0,
              'no-chunk': 0}
    pieces_total = 0
    rows = []
    for r in port_pilot.parse_queue():
        if not r['file'].startswith('game_'):
            continue
        pc = syms.get(r['name'])
        if pc is None and re.match(r'^fn_[0-9A-Fa-f]{8}$', r['name']):
            pc = int(r['name'][3:], 16)
        if pc is None:
            continue
        f = funcs.get(pc)
        if f is None or chunks.file_of(pc) is None:
            counts['no-chunk'] += 1
            continue
        calls = chunks.calls_between(f['addr'], f['end'])
        # The continuation of each `bl` is the next instruction address; plan() derives it, so use it
        # rather than reading 'cont' here (it is 0 until plan() fills it, which made this count 2
        # pieces for every function).
        pieces, calls = plan(funcs, chunks, f)
        kind_calls = [c for c in calls if c['kind'] in ('bl', 'b')]
        has_indirect = any(c['kind'] == 'bctrl' for c in calls)
        same = any(c['same_chunk'] for c in kind_calls)
        if has_indirect:
            cls = 'indirect'
        elif same:
            cls = 'same-chunk'
        elif any(c['kind'] == 'bl' for c in kind_calls):
            cls = 'split'
            pieces_total += len(pieces)
            rows.append((r['rank'], pc, r['name'], r['file'], r['bytes'], len(pieces),
                         len([c for c in kind_calls if c['kind'] == 'bl'])))
        elif kind_calls:
            cls = 'tail'
        else:
            cls = 'leaf'
        counts[cls] += 1
        if pc in done:
            counts['migrated'] += 1
    total = sum(counts[k] for k in ('leaf', 'tail', 'split', 'same-chunk', 'indirect'))
    print('# the 99 %% slice, classified by what a migration can express (%d game functions)'
          % total)
    for k in ('leaf', 'tail', 'split', 'same-chunk', 'indirect'):
        print('%-12s %4d' % (k, counts[k]))
    print('%-12s %4d  (any of the above that already has a row)' % ('migrated', counts['migrated']))
    print('%-12s %4d  (queue rows with no generated chunk - check the symbol mapping)'
          % ('no-chunk', counts['no-chunk']))
    print('# SPLITTABLE TODAY: %d function(s), %d pieces = %d manifest rows'
          % (counts['split'], pieces_total, pieces_total))
    print('rank\tpc\tname\tfile\tbytes\tpieces\tcalls')
    for row in sorted(rows)[:40]:
        print('%d\t%08X\t%s\t%s\t%d\t%d\t%d' % row)
    return 0


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--plan', metavar='NAME_OR_PC')
    ap.add_argument('--list', type=int, metavar='N')
    ap.add_argument('--classify', action='store_true', help='classify the whole queue (no runner)')
    ap.add_argument('--asm', action='store_true', help='with --plan: list each piece\'s instructions')
    ap.add_argument('--rows', action='store_true', help='with --plan: print manifest row templates')
    ap.add_argument('--max-bytes', type=int, default=1000)
    ap.add_argument('--min-rank', type=int, default=1)
    a = ap.parse_args()
    if a.classify:
        return classify_all()
    if a.list:
        return list_candidates(a.list, a.max_bytes, a.min_rank)
    if a.plan:
        chunks = Chunks()
        funcs = parse_symbols()
        f = find_function(funcs, a.plan)
        pieces, calls = plan(funcs, chunks, f)
        describe(funcs, f, pieces, calls, chunks, a.asm, a.rows)
        return 0
    ap.print_help()
    return 2


if __name__ == '__main__':
    sys.exit(main())
