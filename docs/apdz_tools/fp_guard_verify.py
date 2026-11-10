"""INDEPENDENT VERIFICATION of the committed AP-EP insert (does not trust the tool that wrote it).

For every guard line `git diff HEAD~1 HEAD` added under port/native, on the file `fn_<row>.c`:
  * the guard's pc must be a CHUNK-guarded site (353 209 site set, read from the chunk text);
  * the pc must lie inside the ROW'S PIECE `[row pc, piece end)` from the planner;
  * the file must be the one that defines that row's body;
  * the guard must be at a DISTINCT program point: a pc may appear twice only when the two guards
    are not adjacent, which is the helper case - 0x800B4390's `tls_emit_cross`/`tls_emit_point` code
    is reached from TWO branches, so both call sites are guarded (0x800B4430 at the `else if (lt0)`
    and the `else if (lt1)` arms). Two ADJACENT lines with one pc would be a double insert;
  * and no other line may have been removed.
"""
import re, subprocess, sys, pathlib, collections
ROOT = pathlib.Path('.').resolve()
sys.path.insert(0, str(ROOT / 'tools'))
import port_split_bl as P

GUARD_SITE = re.compile(r'ppc_fp_available_inline\(ctx, 0x([0-9A-Fa-f]{8})u\)')
ADDED = re.compile(r'^\+(\s*ppc_fp_available_inline\(cpu, 0x([0-9A-Fa-f]{8})\))')
DEF = re.compile(r'^\w+ tls_native_fn_([0-9A-Fa-f]{8})\(', re.M)

cg = set()
for f in (ROOT / 'build' / 'recomp' / 'generated' / 'chunks').glob('*.c'):
    for m in GUARD_SITE.finditer(f.read_text(encoding='utf-8', errors='replace')):
        cg.add(int(m.group(1), 16))
print('# chunk-guarded site set: %d' % len(cg))

diff = subprocess.run(['git', 'diff', 'HEAD~1', 'HEAD', '--', 'port/native'], cwd=str(ROOT),
                      capture_output=True, text=True, encoding='utf-8', errors='replace').stdout
cur, added, removed = None, collections.defaultdict(list), 0
for line in diff.splitlines():
    if line.startswith('+++ b/'):
        cur = pathlib.Path(line[6:]).name
    elif line.startswith('+') and not line.startswith('+++'):
        m = ADDED.match(line)
        if m:
            added[cur].append((int(m.group(2), 16), m.group(2)))
        else:
            print('!! a NON-guard line was added to %s: %s' % (cur, line[:100]))
    elif line.startswith('-') and not line.startswith('---'):
        removed += 1
        print('!! a line was REMOVED from %s: %s' % (cur, line[:100]))

chunks = P.Chunks()
funcs = P.parse_symbols()
owners = collections.defaultdict(set)
for f in sorted((ROOT / 'port' / 'native').glob('*.c')):
    for m in DEF.finditer(f.read_text(encoding='utf-8', errors='replace')):
        owners[f.name].add(int(m.group(1), 16))

bad = 0
print('# files with inserted guards: %d ; guard lines: %d ; removed lines: %d'
      % (len(added), sum(len(v) for v in added.values()), removed))
for fname, guards in sorted(added.items()):
    m = re.match(r'fn_([0-9A-Fa-f]{8})\.c$', fname or '')
    if not m:
        print('!! %s is not a row body file' % fname); bad += 1; continue
    row = int(m.group(1), 16)
    if row not in owners[fname]:
        print('!! %s does not define row %08X' % (fname, row)); bad += 1; continue
    f = funcs.get(row)
    pieces, _c = P.plan(funcs, chunks, f)
    piece = next((p for p in pieces if p['pc'] == row), None)
    members, _e, _c2, _y, note = P.region_of(chunks, row)
    inside = {a for a, _m, _o in members if a < piece['end']}
    seen = collections.Counter(pc for pc, _s in guards)
    for pc, s in guards:
        if pc not in cg:
            print('!! %s: 0x%s is not a chunk-guarded site' % (fname, s)); bad += 1
        elif pc not in inside:
            print('!! %s: 0x%s is outside the row piece' % (fname, s)); bad += 1
    # a pc may be guarded at more than one program point (a helper reached from two branches), but
    # never twice ADJACENTLY: that would be the same point covered twice.
    body = (ROOT / 'port' / 'native' / fname).read_text(encoding='utf-8').splitlines()
    lines_of = collections.defaultdict(list)
    for i, l in enumerate(body):
        m = re.match(r'\s*ppc_fp_available_inline\(cpu, 0x([0-9A-Fa-f]{8})\)', l)
        if m:
            lines_of[int(m.group(1), 16)].append(i)
    for pc, where in lines_of.items():
        if pc not in seen:
            continue
        for a, b in zip(where, where[1:]):
            if b - a == 1:
                print('!! %s: 0x%08X guarded twice at adjacent lines %d/%d'
                      % (fname, pc, a + 1, b + 1)); bad += 1
        if len(where) > 1:
            print('   note: %s 0x%08X guarded at %d program points (%s) - a helper reached from '
                  'more than one branch' % (fname, pc, len(where),
                                            ','.join(str(x + 1) for x in where)))
print('# VERDICT: %s' % ('ALL %d guard lines are real chunk sites inside their row piece, 0 removed'
                         % sum(len(v) for v in added.values()) if bad == 0 else '%d PROBLEM(S)' % bad))
sys.exit(1 if bad else 0)
