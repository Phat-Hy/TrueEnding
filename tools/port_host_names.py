#!/usr/bin/env python3
"""THE HOST-NAME CHECK - which names the NATIVE LINK resolves against the 990 TREE instead of the CRT.

5c.46 AP-GD (BATCH 28), item 0b, trap (GGGG) - and a correction to (GGGG)'s own attribution.

THE PROBLEM, MEASURED IN AP-GA. The first native program booted, returned from `main`, and the CRT's
own `__tmainCRTStartup` called `exit` - which ran a GUEST body, walked the guest `_dtors` chain at
0x8072D440 and SIGSEGV'd. **The boot sequence had succeeded and the crash was the exit path.** AP-GA
fixed the CALL (the platform's default halt and the generated `main` end through `ExitProcess`) and
recorded the hazard as "the tree defines the host runtime's own names: `exit`, `abort`, `malloc`,
`free`, `memcpy`, `memset`, `puts`, `strlen` - the remaining seven are UNPAID".

**THIS TOOL CORRECTS THAT ATTRIBUTION, AND THE CORRECTION IS THE RULE.** Only `exit` is defined by the
990 tree: it lives in `src/init_user.c`, whose object is in `build/port_be`. The other seven live in
`memcpy.c`, `memset.c` and `msl_c.c`, which are **EXCLUDED units** (`port/exclude.txt`) - they are not
compiled, so the tree CANNOT define them and those calls bind to the MinGW CRT. **The mechanism that
keeps seven of the eight safe is one text file**, and it is one line away from being false: remove
`msl_c.c` from `port/exclude.txt` and six host names become guest bodies at once.

WHY `exit` IS STILL THE ONE THAT BITES, STRUCTURALLY. `libmingw32.a` is an ARCHIVE, so ld extracts a
member only for a symbol nothing else defines. `build/port_be/init_user.o` is linked EXPLICITLY, so it
defines `exit` first and the CRT's member is never pulled - the link succeeds and `build/native.exe`
has ONE `exit`, and it is the guest's. Every CRT-internal call to `exit` (the tail of
`__tmainCRTStartup`, and `abort`'s path) therefore runs guest code. AP-GA's fix removed OUR call; it
cannot remove the CRT's, so **the only safe position is that the host never RETURNS from `main` and
never calls `exit`/`abort`.**

THE RULE THIS TOOL ENFORCES (three checks, all mechanical):

  R1  NO HOST-INFRASTRUCTURE OBJECT may reference a name the TREE defines and the PORT does not.
      Host infrastructure = `port/platform/tls_platform_*.o`, the only host code in the native link.
      A reference from `port/code/*` is the GUEST's own call and must stay: `dungeon.c`'s `memset` is
      the guest calling the guest's memset, so binding it to the tree (or to a halt-on-reach stub) is
      FAITHFUL, not a defect.
  R2  THE SEVEN ARE PROTECTED BY `port/exclude.txt` ALONE, so the check reports, per name, whether the
      tree defines it and whether a host object references it. A name that becomes tree-defined while
      the host references it is a FAIL even if the link still succeeds.
  R3  `exit` IS THE GUEST'S BODY IN THE NATIVE BINARY, so the host's exit path must be `ExitProcess`:
      the platform's default halt and the generated `main` are checked for it.

USAGE
    python tools/port_host_names.py            # the report
    python tools/port_host_names.py --check    # exit 1 if any of R1/R2/R3 is violated
"""
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NM = os.path.join(ROOT, 'tools', 'w64devkit', 'bin', 'nm.exe')
TREE_OBJ = os.path.join(ROOT, 'build', 'port_be')
PLATFORM_OBJ = os.path.join(ROOT, 'build', 'platform')
CODE_OBJ = os.path.join(ROOT, 'build', 'code')
NATIVE = os.path.join(ROOT, 'build', 'native.exe')
GENERATOR = os.path.join(ROOT, 'tools', 'port_native_link.py')

# THE EIGHT AP-GA NAMED. The rule is about these names AND about the intersection, so both are printed.
THE_EIGHT = ['exit', 'abort', 'malloc', 'free', 'memcpy', 'memset', 'puts', 'strlen']

EXTERNAL = set('TDBRWVIGSC')   # nm type letters that have external linkage (lower case = local)


def nm(*args):
    p = subprocess.run([NM] + list(args), capture_output=True, text=True, errors='replace')
    return (p.stdout or '').splitlines()


def nm_batched(paths, mode):
    """`nm` in batches - 990 objects is past the Windows command line."""
    out = []
    for i in range(0, len(paths), 32):
        out += nm(mode, *paths[i:i + 32])
    return out


def defined(lines):
    names = set()
    for ln in lines:
        m = re.match(r'^([0-9A-Fa-f]+)?\s*([A-Za-z])\s+(\S+)$', ln.strip())
        if m and m.group(2) in EXTERNAL:
            names.add(m.group(3))
    return names


def undefined(lines):
    names = set()
    for ln in lines:
        m = re.match(r'^\s*U\s+(\S+)$', ln.strip())
        if m:
            names.add(m.group(1))
    return names


def objs(d, pred):
    if not os.path.isdir(d):
        return []
    return sorted(os.path.join(d, f) for f in os.listdir(d) if f.endswith('.o') and pred(f))


def main():
    check = '--check' in sys.argv
    tree_objs = objs(TREE_OBJ, lambda f: True)
    # HOST INFRASTRUCTURE: the platform's own units, and nothing else. `test_guest_stubs.o` is a
    # TEST stand-in (never in the native link) but it is a PORT definition, so it belongs on the
    # DEFINED side below - that is the difference between "the linker is satisfied" and "the
    # linker takes a tree body".
    host_objs = objs(PLATFORM_OBJ, lambda f: f.startswith('tls_platform'))
    port_def_objs = objs(PLATFORM_OBJ, lambda f: True) + objs(CODE_OBJ, lambda f: True)
    if not tree_objs or not host_objs:
        print('host-names: run tools/port_build.py --be and tools/port_platform.py first')
        return 2

    tree = defined(nm_batched(tree_objs, '--defined-only'))
    port_defs = defined(nm_batched(port_def_objs, '--defined-only'))
    host_refs = undefined(nm_batched(host_objs, '--undefined-only'))
    exposed = (host_refs & tree) - port_defs

    print('TREE            : %d external name(s) from %d object(s)' % (len(tree), len(tree_objs)))
    print('HOST            : %d object(s) -> %d undefined name(s)'
          % (len(host_objs), len(host_refs)))
    print('PORT DEFINITIONS: %d external name(s) from %d object(s)'
          % (len(port_defs), len(port_def_objs)))
    print('')
    print('--- R1: host references that the TREE would satisfy -------------------------------')
    if exposed:
        print('  FAIL: %d name(s)' % len(exposed))
        for n in sorted(exposed):
            print('    %s' % n)
    else:
        print('  PASS: none - every host reference is satisfied by the port or the CRT')

    print('')
    print('--- R2: the EIGHT, name by name --------------------------------------------------')
    bad = []
    for n in THE_EIGHT:
        in_tree = n in tree
        in_host = n in host_refs
        in_port = n in port_defs
        if in_tree and in_host and not in_port:
            verdict = 'FAIL - a TREE body would serve a HOST call'
            bad.append(n)
        elif in_tree:
            verdict = 'tree-defined by %s; no host call' % ('the 990 objects',)
        elif in_host:
            verdict = 'not tree-defined (EXCLUDED unit) - the CRT serves it'
        else:
            verdict = 'not tree-defined, not host-referenced'
        print('  %-8s tree=%-3s host=%-3s port=%-3s  %s'
              % (n, 'yes' if in_tree else 'no', 'yes' if in_host else 'no',
                 'yes' if in_port else 'no', verdict))
    print('')
    print('  THE MECHANISM: the seven that are NOT tree-defined are not protected by any code')
    print('  discipline - they are protected by three lines of port/exclude.txt (memcpy.c,')
    print('  memset.c, msl_c.c). Remove one and its names become guest bodies.')
    # R2b: the mechanism itself is checked, so it cannot be undone by a silent edit.
    ex_path = os.path.join(ROOT, 'port', 'exclude.txt')
    excluded = set()
    if os.path.exists(ex_path):
        for line in open(ex_path, encoding='utf-8'):
            line = line.split('#', 1)[0].strip()
            if line:
                excluded.add(line)
    protecting = ['memcpy.c', 'memset.c', 'msl_c.c', 'init_user.c']
    missing = [u for u in protecting if u not in excluded]
    if missing:
        print('  FAIL: port/exclude.txt no longer excludes %s - those names become guest bodies'
              % ', '.join(missing))
        bad.extend(missing)
    else:
        print('  PASS: port/exclude.txt still excludes %s' % ', '.join(protecting))

    print('')
    print('--- R3: the exit path ------------------------------------------------------------')
    r3 = []
    native_syms = defined(nm('--defined-only', NATIVE)) if os.path.exists(NATIVE) else set()
    if not os.path.exists(NATIVE):
        print('  SKIP: build/native.exe does not exist - run tools/port_native_link.py')
    else:
        guest_exit = 'exit' in tree
        print('  build/native.exe defines `exit`: %s' % ('yes' if 'exit' in native_syms else 'no'))
        print('  the TREE defines `exit`: %s' % ('yes' if guest_exit else 'no'))
        if guest_exit and 'exit' in native_syms:
            print('  => the ONE `exit` in the binary is the GUEST body: init_user.o is linked')
            print('     explicitly and libmingw32.a is an ARCHIVE, so the CRT member is never')
            print('     pulled. Every CRT-internal call to `exit` runs guest code.')
        elif 'exit' in native_syms:
            print('  => the ONE `exit` in the binary is the CRT\'s. No guest body shadows it, so a')
            print('     return from `main` is safe - which is the AP-GD fix, and the reason the')
            print('     ExitProcess discipline below is now a BELT rather than the only brace.')
        gen = open(GENERATOR, encoding='utf-8', errors='replace').read() if os.path.exists(GENERATOR) else ''
        halt = os.path.join(ROOT, 'port', 'platform', 'tls_platform_os.c')
        halt_src = open(halt, encoding='utf-8', errors='replace').read() if os.path.exists(halt) else ''
        if 'ExitProcess' in halt_src:
            print('  PASS: the platform\'s default halt ends through ExitProcess')
        else:
            print('  FAIL: the platform\'s default halt does not end through ExitProcess')
            r3.append('halt')
        if 'ExitProcess' in gen:
            print('  PASS: the generated `main` ends through ExitProcess')
        else:
            print('  FAIL: the generated `main` does not end through ExitProcess')
            r3.append('main')

    print('')
    failed = bool(exposed) or bool(bad) or bool(r3)
    if check:
        print('CHECK: %s' % ('FAIL' if failed else 'PASS - the host infrastructure binds to no tree body'))
        return 1 if failed else 0
    return 0


if __name__ == '__main__':
    sys.exit(main())
