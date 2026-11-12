"""port_build - compile the asm-free C subset of the decompilation for x86-64.

This is the native port's first real measurement: of the ~2 500 real C functions in `src/`, how many
build as x86-64 objects with the host toolchain, and what the failures actually are. It is
deliberately conservative - no platform headers are invented yet, only `include/` (the project's own
typedefs and SDK declarations) is on the include path - so the error list IS the platform surface
that still has to be written.

Usage:  python tools/port_build.py [--cc path] [--src port/generated/c_only] [--out build/port]
"""
import argparse
import collections
import os
import re
import subprocess
import sys

DEFAULT_CC = os.path.join('tools', 'w64devkit', 'bin', 'gcc.exe')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--cc', default=DEFAULT_CC)
    ap.add_argument('--src', default=os.path.join('port', 'generated', 'c_only'))
    ap.add_argument('--out', default=os.path.join('build', 'port'))
    ap.add_argument('--inc', default='include')
    ap.add_argument('--be', action='store_true',
                    help='5c.46 AP-EX: compile a TRANSFORMED tree (tools/port_endian.py --out) by '
                         'force-including the guest-memory access contract. The retrofit is a build '
                         'flag, not an edit: src/ stays read-only and the generated copy keeps no '
                         'include of its own.')
    ap.add_argument('--endian-scan', action='store_true',
                    help='count units that COMPILE but are not endianness-portable (bitfields over '
                         'guest words, pointer punning) - the retrofit list, not a gate')
    args = ap.parse_args()

    os.makedirs(args.out, exist_ok=True)
    files = sorted(f for f in os.listdir(args.src) if f.endswith('.c'))
    if not files:
        print('no sources - run tools/port_split.py first')
        return 2
    if not os.path.exists(args.cc):
        print('compiler not found: %s' % args.cc)
        return 2

    # 5c.46 AP-GD (BATCH 28): PRUNE STALE OBJECTS. The out directory is never cleaned and every
    # consumer globs it (`port_native_link.py` links `build/port_be/*.o`), so a unit that LEAVES the
    # compilation set - by joining `port/exclude.txt`, most obviously - keeps its object and keeps
    # DEFINING its symbols in every link. MEASURED: adding `init_user.c` to the exclusion list changed
    # the census (990 -> 989, 8 -> 9) while the native link still had the guest's `exit`, because
    # `build/port_be/init_user.o` was still on disk. A census that moves and a link that does not is
    # the worst kind of green. The prune is by NAME (the object an INCLUDED unit would produce), so an
    # unrelated artifact in the directory survives.
    excluded = set()
    ex_path = os.path.join('port', 'exclude.txt')
    if os.path.exists(ex_path):
        for line in open(ex_path, encoding='utf-8'):
            line = line.split('#', 1)[0].strip()
            if line:
                excluded.add(line)
    pruned = []
    expected = set(f[:-2] + '.o' for f in files if f not in excluded)
    for f in sorted(os.listdir(args.out)):
        if not f.endswith('.o') or f in expected:
            continue
        try:
            os.remove(os.path.join(args.out, f))
            pruned.append(f)
        except OSError:
            pass
    if pruned:
        print('pruned %d stale object(s) no longer produced by %s: %s'
              % (len(pruned), args.src, ', '.join(pruned[:8]) + (' ...' if len(pruned) > 8 else '')))

    ok = 0
    fail = 0
    skipped = 0
    errs = collections.Counter()
    err_files = collections.defaultdict(list)
    rows = []
    excluded = set()
    ex_path = os.path.join('port', 'exclude.txt')
    if os.path.exists(ex_path):
        for line in open(ex_path, encoding='utf-8'):
            line = line.split('#', 1)[0].strip()
            if line:
                excluded.add(line)
    for fn in files:
        if fn in excluded:
            skipped += 1
            rows.append((fn, 'excluded', 'replaced by the host C runtime / platform layer'))
            continue
        src = os.path.join(args.src, fn)
        obj = os.path.join(args.out, fn[:-2] + '.o')
        cmd = [args.cc, '-std=gnu11', '-O1', '-fno-strict-aliasing', '-c', src, '-o', obj,
               '-I', args.inc,
               '-include', os.path.join('port', 'include', 'tls_port_types.h')]
        if args.be:
            cmd += ['-include', os.path.join('port', 'include', 'tls_be.h')]
        cmd += [
               '-Wno-unknown-pragmas', '-Wno-implicit-function-declaration',
               '-Wno-int-conversion', '-Wno-incompatible-pointer-types', '-w']
        p = subprocess.run(cmd, capture_output=True, text=True, errors='replace')
        if p.returncode == 0:
            ok += 1
            rows.append((fn, 'ok', ''))
            continue
        fail += 1
        msg = (p.stderr or '').strip().split('\n')
        first = ''
        for line in msg:
            if re.search(r'(error|Error)', line):
                first = line.strip()
                break
        first = first or (msg[0] if msg else 'unknown')
        # normalise: drop the file:line:col prefix so identical causes group together
        norm = re.sub(r'^.*?:\d+:\d*:?\s*', '', first)
        errs[norm] += 1
        err_files[norm].append(fn)
        rows.append((fn, 'FAIL', first))

    with open(os.path.join(args.out, 'compile_report.tsv'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('file\tresult\tfirst_error\n')
        for r in rows:
            f.write('%s\t%s\t%s\n' % r)

    total = ok + fail
    print('x86-64 compile probe: %d/%d translation units compile (%.1f %%), %d excluded (port/exclude.txt)'
          % (ok, total, 100.0 * ok / total if total else 0.0, skipped))
    print('objects in %s, report in %s' % (args.out, os.path.join(args.out, 'compile_report.tsv')))
    if args.endian_scan:
        # 5c.46 AP-CM: "compiles" is not "portable". A unit that reads a guest word and then picks it
        # apart with an MSB-first bitfield is correct for big-endian MWCC and WRONG on little-endian
        # x86-64 (the field lands in the other half), and it compiles either way. Same for a u32*
        # pun over guest memory. This scan is the retrofit list: explicit be16/be32/read_be*/write_be*
        # is the standard (AP-CG §6), and the count here is how much of the existing C does not meet
        # it yet.
        bitfield = re.compile(r'\b(?:u8|u16|u32|s8|s16|s32|u64|s64)\s+\w+\s*:\s*\d+\s*;')
        pun = re.compile(r'\*\s*\(\s*(?:u8|u16|u32|u64|s8|s16|s32|s64|f32|f64)\s*\*\s*\)')
        be = re.compile(r'\b(?:be16|be32|be64|read_be16|read_be32|write_be16|write_be32)\s*\(')
        rows = []
        for fn in files:
            if fn in excluded:
                continue
            text = open(os.path.join(args.src, fn), encoding='utf-8', errors='replace').read()
            nb, npn, nbe = len(bitfield.findall(text)), len(pun.findall(text)), len(be.findall(text))
            if nb or npn:
                rows.append((nb + npn, fn, nb, npn, nbe))
        rows.sort(reverse=True)
        print('\nendianness retrofit list (%d unit(s) with bitfields or pointer puns; %d bitfield '
              'decl(s), %d pun(s); explicit be*/read_be* calls in the tree: %d)'
              % (len(rows), sum(r[2] for r in rows), sum(r[3] for r in rows),
                 sum(len(be.findall(open(os.path.join(args.src, f), encoding="utf-8", errors="replace").read()))
                     for f in files if f not in excluded)))
        for n, fn, nb, npn, nbe in rows[:15]:
            print('  %4d  %-44s bitfields=%3d puns=%3d be_calls=%3d' % (n, fn, nb, npn, nbe))
    if errs:
        print('\ndistinct causes (%d):' % len(errs))
        for msg, n in errs.most_common(12):
            print('  %4d x %s' % (n, msg[:150]))
            print('         e.g. %s' % ', '.join(err_files[msg][:4]))
    return 0 if fail == 0 else 0


if __name__ == '__main__':
    sys.exit(main())
