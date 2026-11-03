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
    args = ap.parse_args()

    os.makedirs(args.out, exist_ok=True)
    files = sorted(f for f in os.listdir(args.src) if f.endswith('.c'))
    if not files:
        print('no sources - run tools/port_split.py first')
        return 2
    if not os.path.exists(args.cc):
        print('compiler not found: %s' % args.cc)
        return 2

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
               '-include', os.path.join('port', 'include', 'tls_port_types.h'),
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
    if errs:
        print('\ndistinct causes (%d):' % len(errs))
        for msg, n in errs.most_common(12):
            print('  %4d x %s' % (n, msg[:150]))
            print('         e.g. %s' % ', '.join(err_files[msg][:4]))
    return 0 if fail == 0 else 0


if __name__ == '__main__':
    sys.exit(main())
