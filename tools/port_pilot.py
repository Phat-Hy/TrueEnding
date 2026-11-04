"""port_pilot - select a file-disjoint pilot batch from the decompile queue, then absorb what comes back.

WHY. The queue (`docs/PORT_DECOMPILE_QUEUE.md`) is 449 game functions across 165 files. To measure the
*marginal* cost of one migration (the number no session has measured yet - both accepted functions so
far came bundled with a protocol session), a batch is handed to several Track A agents at once. Two
things make that safe and cheap:

  * SELECT gives each agent a FILE-DISJOINT set. Two agents never edit the same `src/*.c`, so the
    pilot needs no worktrees and no merge: the deliverable is one new file per function.
  * The deliverable is a native-replacement body in the vehicle's own shape (CPUState* + u32 args,
    mem_read*/mem_write*), not `src/` C, so absorption is a manifest row rather than a porting pass.
    `src/` C takes guest POINTERS; the vehicle's guest RAM is a big-endian image addressed by u32, and
    that mismatch is exactly the per-function porting cost this pilot exists to remove.

ABSORB scans `port/decompiled/*.c`, reads the `// PORT-ROW:` header each body must carry, compiles
each unit for x86-64 with the same flags the runner uses, and prints manifest rows for the ones that
compile. A row that does not compile is reported, not absorbed.

Usage:
  python tools/port_pilot.py --select 40            # TSV + three balanced partitions on stdout
  python tools/port_pilot.py --absorb               # compile port/decompiled/*.c, print manifest rows
"""
import argparse
import os
import pathlib
import re
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
QUEUE = ROOT / 'docs' / 'PORT_DECOMPILE_QUEUE.md'
SYMBOLS = ROOT / 'config' / 'symbols.txt'
SRC = ROOT / 'src'
OUT = ROOT / 'port' / 'decompiled'
GCC = ROOT / 'tools' / 'w64devkit' / 'bin' / 'gcc.exe'

QUEUE_ROW = re.compile(r'^\|\s*(\d+)\s*\|\s*`([^`]+)`\s*\|\s*`([^`]+)`\s*\|\s*(\d+)\s*\|')
SYM = re.compile(r'^(\S+)\s*=\s*\.text:(0x[0-9A-Fa-f]{8});')
# `// PORT-ROW: 0x<pc>  <fn>  <ret>  <args>` and - since 5c.46 AP-CP/AP-CQ - the optional 5th column
# (the boundary pc) and 6th column (the continuon pc) of a `pc` row. The whole tail of the line is
# carried through verbatim, because a 4-column regex silently truncated a piece row to its first
# four columns and would have wired the tail target / continuation away.
PORT_ROW = re.compile(r'//\s*PORT-ROW:\s*(0x[0-9A-Fa-f]{8})[ \t]+([^\r\n]+)')


def port_row(text):
    """(pc, [fn, ret, args, (boundary), (continuation)]) from a body's PORT-ROW line, or None."""
    m = PORT_ROW.search(text)
    if not m:
        return None
    return m.group(1), m.group(2).split()


def parse_queue():
    rows = []
    for line in QUEUE.read_text(encoding='utf-8').splitlines():
        m = QUEUE_ROW.match(line)
        if m:
            rows.append({'rank': int(m.group(1)), 'name': m.group(2), 'file': m.group(3),
                         'bytes': int(m.group(4))})
    return rows


def parse_symbols():
    syms = {}
    for line in SYMBOLS.read_text(encoding='utf-8', errors='replace').splitlines():
        m = SYM.match(line.strip())
        if m:
            syms[m.group(1)] = int(m.group(2), 16)
    return syms


def asm_block(name, filename):
    """The `asm void <name>(...) { ... }` body in src/<file>, with its first line number."""
    path = SRC / filename
    if not path.exists():
        return None
    lines = path.read_text(encoding='utf-8', errors='replace').splitlines()
    for i, line in enumerate(lines):
        if re.match(r'\s*asm\s+void\s+%s\s*\(' % re.escape(name), line):
            body = []
            depth = 0
            for j in range(i, len(lines)):
                body.append(lines[j])
                depth += lines[j].count('{') - lines[j].count('}')
                if depth <= 0 and j > i:
                    break
            return i + 1, body
    return None


def existing_replacements():
    """pcs that `recomp/replacements.c` already answers by hand.

    5c.46 AP-CL: three of the first 40 pilot functions were ALREADY replaced by a hand-written host
    function, so a manifest row would silently override a workaround instead of a missing function -
    and the gate wired the address twice (`gen_repl_gate.py` asserts "missing or duplicated case
    labels"), which is how it was found. A row over an existing replacement is a deliberate decision
    (is the host body faithful, or a workaround?), never a queue item.
    """
    out = set()
    src = ROOT / 'recomp' / 'replacements.c'
    if src.exists():
        for line in src.read_text(encoding='utf-8', errors='replace').splitlines():
            m = re.match(r'\s*case (0x[0-9A-Fa-f]+):', line)
            if m:
                out.add(int(m.group(1), 16))
    return out


def manifest_pcs():
    """Every pc that already has a manifest row - --select only offers what is left."""
    out = set()
    path = ROOT / 'port' / 'native' / 'manifest.tsv'
    if path.exists():
        for line in path.read_text(encoding='utf-8', errors='replace').splitlines():
            m = re.match(r'^(0x[0-9A-Fa-f]{8})\s', line)
            if m:
                out.add(int(m.group(1), 16))
    return out


def select(n, max_calls=0):
    syms = parse_symbols()
    replaced = existing_replacements()
    done = manifest_pcs()
    # A persistent hold list: a body whose row must not exist yet (wrong, PARTIAL, or refused by the
    # protocol) stays in port/decompiled/ with its reason here. Without this, an --integrate run that
    # forgot --exclude resurrected five known-bad rows in one go (measured).
    held = set()
    hold = OUT / 'HOLD.txt'
    if hold.exists():
        for line in hold.read_text(encoding='utf-8', errors='replace').splitlines():
            m = re.match(r'\s*(0x[0-9A-Fa-f]{8})', line)
            if m:
                held.add(int(m.group(1), 16))
    rows = []
    for r in parse_queue():
        if not r['file'].startswith('game_'):
            continue                      # SDK/libc are implemented natively, not decompiled
        if not (60 <= r['bytes'] <= 1000):
            continue                      # the pilot measures the middle of the distribution
        if r['name'] in ('atn_Matrix_copy', 'fn_800A05AC'):
            continue                      # already accepted
        pc = syms.get(r['name'])
        if pc is None and re.match(r'^fn_[0-9A-Fa-f]{8}$', r['name']):
            pc = int(r['name'][3:], 16)
        if pc is None:
            continue
        if pc in done:
            continue                      # already migrated and accepted
        if pc in held or pc in replaced:
            continue                      # already answered by a hand-written replacement
        blk = asm_block(r['name'], r['file'])
        if blk is None:
            continue
        line_no, body = blk
        text = '\n'.join(body)
        instr = [l.strip() for l in body if re.match(r'^(\s{4}[a-z]|lbl_\w+:)', l)]
        labels = {}
        for k, l in enumerate(instr):
            m = re.match(r'^(lbl_\w+):', l)
            if m:
                labels[m.group(1)] = k
        def is_call(l):
            m = re.match(r'^(bl|b|bctrl|bctr|blrl)\b\s*(\S*)', l)
            if not m:
                return False
            target = m.group(2)
            return not target.startswith('lbl_') and l != 'blr'
        def is_backward(l, k):
            m = re.match(r'^b\w*\s+(lbl_\w+)', l)
            return bool(m) and labels.get(m.group(1), 10 ** 9) < k
        r['pc'] = pc
        r['line'] = line_no
        r['instr'] = len(instr)
        r['calls'] = sum(1 for l in instr if is_call(l))
        r['fp'] = bool(re.search(r'\b(psq_|lfs|stfs|lfd|stfd|fadd|fmul|fsub|fdiv|fmr|fcmpo|fcmpu)\b', text))
        r['loop'] = any(is_backward(l, k) for k, l in enumerate(instr))
        if r['calls'] > max_calls:
            continue
        rows.append(r)
    rows.sort(key=lambda r: r['rank'])
    rows = rows[:n]

    # File-disjoint, balanced partitions: assign the highest-ranked function whose file is free to the
    # agent with the fewest functions (ties: fewest bytes).
    agents = [{'files': set(), 'rows': [], 'bytes': 0} for _ in range(3)]
    for r in rows:
        order = sorted(range(len(agents)), key=lambda a: (len(agents[a]['rows']), agents[a]['bytes']))
        for a in order:
            if r['file'] not in agents[a]['files']:
                agents[a]['files'].add(r['file'])
                agents[a]['rows'].append(r)
                agents[a]['bytes'] += r['bytes']
                break
    header = 'rank\tpc\tname\tfile\tbytes\tinstr\tcalls\tfp\tloop\tasm_line'
    lines = [header]
    for a in agents:
        for r in a['rows']:
            lines.append('%d\t%08X\t%s\t%s\t%d\t%d\t%d\t%d\t%d\t%d' % (
                r['rank'], r['pc'], r['name'], r['file'], r['bytes'], r['instr'], r['calls'],
                int(r['fp']), int(r['loop']), r['line']))
    for i, a in enumerate(agents):
        print('## agent %d: %d function(s), %d B, %d file(s)' % (i + 1, len(a['rows']), a['bytes'],
                                                               len(a['files'])))
        print(lines[0])
        for r in a['rows']:
            print('%d\t%08X\t%s\t%s\t%d\t%d\t%d\t%d\t%d\t%d' % (
                r['rank'], r['pc'], r['name'], r['file'], r['bytes'], r['instr'], r['calls'],
                int(r['fp']), int(r['loop']), r['line']))
        print()
    return 0


def absorb():
    units = sorted(OUT.glob('*.c')) if OUT.exists() else []
    if not units:
        print('no units in %s' % OUT)
        return 2
    os.makedirs(ROOT / 'build' / 'port_pilot', exist_ok=True)
    rows, bad = [], []
    for unit in units:
        text = unit.read_text(encoding='utf-8', errors='replace')
        row = port_row(text)
        if not row:
            bad.append((unit.name, 'no // PORT-ROW: header'))
            continue
        pc, fields = row
        if len(fields) not in (3, 4, 5):
            bad.append((unit.name, 'PORT-ROW needs fn, return, args (+ optional boundary/continuation)'))
            continue
        obj = ROOT / 'build' / 'port_pilot' / (unit.stem + '.o')
        # The runner's own flags for port/native/*.c (tools/recomp_harness.py): no
        # -include tls_port_types.h - that header belongs to the src/ tree and its read_be16 clashes
        # with common/types.h, which cpu/cpu.h pulls in.
        cmd = [str(GCC), '-std=gnu11', '-O2', '-fno-strict-aliasing', '-c', str(unit), '-o', str(obj),
               '-I', str(ROOT / 'recomp'), '-I', str(ROOT / 'tools' / 'DolRecomp' / 'src'),
               '-I', str(ROOT / 'port' / 'include'), '-I', str(ROOT / 'build' / 'recomp' / 'generated'),
               '-w']
        p = subprocess.run(cmd, capture_output=True, text=True, errors='replace')
        if p.returncode != 0:
            first = next((l for l in (p.stderr or '').splitlines() if 'error' in l.lower()), 'unknown')
            bad.append((unit.name, first.strip()))
            continue
        rows.append('\t'.join([pc] + fields))
    print('# manifest rows from %d unit(s); %d did not compile' % (len(rows), len(bad)))
    for r in rows:
        print(r)
    for name, why in bad:
        print('# REJECTED %s: %s' % (name, why))
    return 0


def integrate(exclude):
    """Append manifest rows for every absorbed unit whose pc is not already there.

    The gate is the arbiter, not this script: a row that behaves differently shows up as a
    [NativeCheck] MISMATCH (r3/fpr1) or MISMATCH-MEM naming its pc, and a batch that moves the
    gate's references is bisected by commenting rows out. `exclude` is for rows a reviewer wants
    held back (a PARTIAL body, or one the gate already found wrong).
    """
    manifest = ROOT / 'port' / 'native' / 'manifest.tsv'
    text = manifest.read_text(encoding='utf-8')
    have = set(int(m.group(1), 16) for m in
               re.finditer(r'^(0x[0-9A-Fa-f]{8})\s', text, re.M))
    # 5c.46 AP-CN: a pc that `recomp/replacements.c` already answers must never get a row - the same
    # address would be wired twice (gen_repl_gate asserts "missing or duplicated case labels") and the
    # row would silently override a hand-written workaround. Found three times by hand before this
    # check existed, twice more in Track A's second batch (0x800928B0, 0x800DEEDC).
    replaced = existing_replacements()
    # A persistent hold list: a body whose row must not exist yet (wrong, PARTIAL, or refused by the
    # protocol) stays in port/decompiled/ with its reason here. Without this, an --integrate run that
    # forgot --exclude resurrected five known-bad rows in one go (measured).
    held = set()
    hold = OUT / 'HOLD.txt'
    if hold.exists():
        for line in hold.read_text(encoding='utf-8', errors='replace').splitlines():
            m = re.match(r'\s*(0x[0-9A-Fa-f]{8})', line)
            if m:
                held.add(int(m.group(1), 16))
    rows = []
    for unit in sorted(OUT.glob('*.c')):
        src = unit.read_text(encoding='utf-8', errors='replace')
        row = port_row(src)
        if not row:
            continue
        pc = int(row[0], 16)
        if pc in have or pc in exclude:
            continue
        if pc in held:
            print('  HOLD 0x%08X: listed in port/decompiled/HOLD.txt' % pc)
            continue
        if pc in replaced:
            print('  SKIP 0x%08X: recomp/replacements.c already answers it' % pc)
            continue
        name = re.search(r'Port of (\S+) \(', src)
        label = name.group(1) if name else unit.stem
        rows.append('%s\t# %s, absorbed from %s' % ('\t'.join([row[0]] + row[1]), label, unit.name))
        have.add(pc)
    if rows:
        text = text.rstrip('\n') + '\n' + '\n'.join(rows) + '\n'
        manifest.write_text(text, encoding='utf-8', newline='\n')
    # The runner compiles port/native/*.c, NOT port/decompiled/ - a row whose unit was not copied
    # links as `undefined reference to tls_native_fn_...` (measured). Copy every unit whose pc now
    # has a row; leave the rest in port/decompiled/ as the review surface.
    import shutil
    for unit in sorted(OUT.glob('*.c')):
        src = unit.read_text(encoding='utf-8', errors='replace')
        m = re.search(r'//\s*PORT-ROW:\s*(0x[0-9A-Fa-f]{8})', src)
        if m and int(m.group(1), 16) in have:
            shutil.copyfile(unit, ROOT / 'port' / 'native' / unit.name)
    # port/native mirrors the manifest exactly: a unit whose pc has no row is dead code (it would be
    # compiled and linked but never dispatched), and after a row is removed for a collision or a
    # mismatch its object would linger. Prune it here so the tree never drifts.
    for unit in sorted((ROOT / 'port' / 'native').glob('*.c')):
        m = re.match(r'fn_([0-9A-Fa-f]{8})\.c$', unit.name)
        if m and int(m.group(1), 16) not in have:
            unit.unlink()
            obj = ROOT / 'build' / 'recomp' / (unit.stem + '_native.o')
            if obj.exists():
                obj.unlink()
            print('  PRUNE %s: no manifest row' % unit.name)
    print('integrated %d row(s)' % len(rows))
    for r in rows:
        print('  ' + r)
    return 0


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--select', type=int, metavar='N')
    ap.add_argument('--max-calls', type=int, default=0,
                    help='only functions with at most this many calls (0 = leaves only)')
    ap.add_argument('--absorb', action='store_true')
    ap.add_argument('--integrate', action='store_true',
                    help='append manifest rows for every absorbed unit (excluding --exclude)')
    ap.add_argument('--exclude', default='', help='comma-separated pcs to hold back')
    a = ap.parse_args()
    if a.select:
        return select(a.select, a.max_calls)
    if a.integrate:
        return integrate(set(int(x, 16) for x in a.exclude.split(',') if x.strip()))
    if a.absorb:
        return absorb()
    ap.print_help()
    return 0


if __name__ == '__main__':
    sys.exit(main())
