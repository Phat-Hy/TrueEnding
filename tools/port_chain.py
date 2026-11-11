"""AP-FD: price a DEPENDENCY CHAIN before writing it.

`port_boot_order.py` measures the queue as a graph, but its universe is the LINK's undefined
list - so a callee that only an `asm` body calls is INVISIBLE to it (AP-FB's `fn_80082970` is the
measured case: nothing in the 990 transformed units calls it, so the link never names it, and the
destructor that does call it reads as READY). This tool walks the `asm` bodies in `src/` directly
and reports the transitive closure of a symbol's callees, so a chain is priced from the SOURCE
rather than from whatever the link happened to report.

Usage:
    python tools/port_chain.py dtor_80084684
    python tools/port_chain.py --depth 3 town_updateInteractionPoints
"""
import argparse
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, 'src')


def load_bodies():
    """name -> (unit, body text, byte count from asm_inventory). The body is found by matching a
    definition `asm <type> <name>(` and balancing braces."""
    bodies = {}
    for fn in sorted(os.listdir(SRC)):
        if not fn.endswith('.c'):
            continue
        text = open(os.path.join(SRC, fn), encoding='utf-8', errors='replace').read()
        for m in re.finditer(r'^\s*asm\s+[\w \*]+\b(\w+)\s*\(', text, re.M):
            name = m.group(1)
            i = text.find('{', m.end())
            if i < 0:
                continue
            depth, j = 0, i
            while j < len(text):
                if text[j] == '{':
                    depth += 1
                elif text[j] == '}':
                    depth -= 1
                    if depth == 0:
                        break
                j += 1
            bodies[name] = (fn, text[i:j + 1])
    return bodies


def inventory():
    """name -> (bytes, share %) from the measured inventory."""
    out = {}
    p = os.path.join(ROOT, 'port', 'generated', 'asm_inventory.tsv')
    if os.path.exists(p):
        for line in open(p, encoding='utf-8'):
            f = line.rstrip('\n').split('\t')
            if len(f) >= 6 and f[1] != 'name':
                out.setdefault(f[1], (f[3], f[5]))
    return out


def strip_comments(t):
    """Remove `/* ... */` and `// ...` before looking for definitions.

    MEASURED DEFECT, FIRST RUN: without this, the definition regex matched a COMMENT line and
    swallowed the definition that followed it - ` * void field_initContext(void* self)   -- src/...`
    matched from inside the header comment, and the match consumed text all the way to the real
    body's `{` 103 characters later, so `town_updateInteractionPoints` (whose own doc-comment
    contains `(` too) was reported as NOT IMPLEMENTED while it sat in the same file. A tool that
    silently misses a landed symbol is the "a census is a regex" trap (AP-EY lesson (eee)), so the
    comments come off before the census runs."""
    t = re.sub(r'/\*.*?\*/', ' ', t, flags=re.S)
    t = re.sub(r'//[^\n]*', ' ', t)
    return t


# THE HOST SUBSTITUTIONS ARE COUNTED AS NATIVE, because they are: `port/exclude.txt` replaces
# `memcpy.c`/`memset.c`/`msl_c.c`/`msl_cpp.c` with the host C runtime, and `port/code/strings.c`
# prices which of those are BYTE-EXACT (`strlen`: the guest's is a 4-instruction byte loop at retail
# 0x8069533C; `memset`/`memcpy`: byte fills and copies). `abort` is deliberately NOT here - it is
# not byte-exact (the host's kills the process silently) and its decision, a named fatal through
# `tls_platform_halt()`, is still owed, so a closure that reaches it must still SAY so.
HOST_SUBSTITUTED = frozenset(('strlen', 'memset', 'memcpy', 'memmove', 'strcmp', 'strcpy'))


def implemented():
    """The CODE symbols the port already defines (port/code/*.c + port/platform/*.c).

    THE DEFINITION REGEX IS LINE-CONFINED, and that was the SECOND defect in it. It began as
    `^[\\w \\*]*?\\b(\\w+)\\s*\\([^;{]*\\)\\s*\\{`; `[^;{]*` matches NEWLINES, so a match starting
    inside a multi-line `#define` (this batch's `CRC_BYTE`) ran across the blank lines and swallowed
    the next function's signature, and the census then reported `str_findChar` as TO WRITE while it
    sat in the same file. The parameter list may not cross a line and the brace must be on the same
    line - which is the port's own style, so nothing real is excluded."""
    have = set()
    for d in ('code', 'platform'):
        for fn in sorted(os.listdir(os.path.join(ROOT, 'port', d))):
            if not fn.endswith('.c'):
                continue
            t = strip_comments(open(os.path.join(ROOT, 'port', d, fn), encoding='utf-8',
                                    errors='replace').read())
            for m in re.finditer(r'^[\w \*]*?\b(\w+)[ \t]*\([^;{}\n]*\)[ \t]*\{', t, re.M):
                have.add(m.group(1))
    return have | HOST_SUBSTITUTED


def callees(body):
    """`bl <sym>`, a TAIL `b <sym>`, and - AP-FG - an ADDRESS-TAKEN `<sym>@ha` / `<sym>@l` pair.

    THE ADDRESS-TAKEN EDGE IS A NEW RULE AND IT WAS A MEASURED HOLE. `dtor_80084684` builds
    `dungeon_destroyContext`'s address with a `lis`/`addi` pair and hands it to
    `__register_global_object`; there is no `bl` to it anywhere, so this tool's closure read
    "5 bodies / 2 744 B" while the real closure has SIX bodies. That is AP-FD's trap (a) - "a callee
    that only an `asm` body calls is invisible to a link-based graph" - one level further out:
    **a callee whose ADDRESS IS TAKEN is invisible to a CALL-based graph too.** The `@ha`/`@l`
    pair is the assembler's own spelling of "this symbol's address is a value here", and it is the
    only place the edge exists.

    `lbl_<ADDR>` references are DATA (the data layer places them by name) and are skipped, exactly
    as the `bl` rule skips them."""
    out, seen_addr = [], set()
    for m in re.finditer(r'^\s*(bl|b)\s+(\w+)', body, re.M):
        op, tgt = m.group(1), m.group(2)
        if tgt.startswith('lbl_'):
            continue                      # a local label, not a function
        out.append((op, tgt))
    for m in re.finditer(r'\b(\w+)@(?:ha|h|l)\b', body):
        tgt = m.group(1)
        if tgt.startswith('lbl_') or tgt in seen_addr:
            continue
        seen_addr.add(tgt)
        out.append(('@addr', tgt))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('root', nargs='+')
    ap.add_argument('--depth', type=int, default=99)
    ap.add_argument('--all', action='store_true', help='show every level, not just unlanded')
    a = ap.parse_args()
    bodies = load_bodies()
    inv = inventory()
    have = implemented()
    seen, order, depth_of = set(), [], {}
    frontier = [(r, 0) for r in a.root]
    missing_root = [r for r in a.root if r not in bodies]
    for r in missing_root:
        print('  NOT AN ASM BODY in src/: %s' % r)
    while frontier:
        name, d = frontier.pop(0)
        if name in seen:
            continue
        seen.add(name)
        depth_of[name] = d
        if name in bodies and name not in have:
            order.append(name)
        if d >= a.depth:
            continue
        if name not in bodies:
            continue
        for op, tgt in callees(bodies[name][1]):
            if tgt not in seen:
                frontier.append((tgt, d + 1))
    total = 0
    print('=== closure of %s (%d body/bodies to write) ===' % (', '.join(a.root), len(order)))
    for name in sorted(order, key=lambda n: (depth_of[n], n)):
        unit = bodies[name][0]
        nbytes, share = inv.get(name, ('?', '?'))
        try:
            total += int(nbytes)
        except ValueError:
            pass
        print('  d%d  %-34s %-6s %-7s %s  %s'
              % (depth_of[name], name, nbytes, share + '%' if share != '?' else '?',
                 'LANDED' if name in have else 'TO WRITE', unit))
    # A reached symbol with NO `asm` body in `src/` is not a transliteration, and it must not be
    # silently dropped from the price: it is either a HOST SUBSTITUTION (`strlen`, counted native
    # above), a PLATFORM interface that still needs a decision (`abort`), or an SDK body in an
    # EXCLUDED unit (`OSGetMEM1ArenaHi`). The destructor's closure has six of these, and the first
    # version of this printer counted only the five `asm` bodies - which is how a 5-body price and a
    # 7-body + 6-transcription price can both look right.
    external = sorted(n for n in seen if n not in bodies and n not in have)
    print('  total PPC bytes in the closure: %d' % total)
    # A DEFECT FIXED THE FIRST TIME IT WAS READ: `landed` used to be built from `order`, which by
    # construction holds ONLY the bodies still to write, so the line always printed
    # "already landed: 0" - a number that was not a measurement. It is built from `seen` now.
    landed = [n for n in order if n in have]
    already = sorted(n for n in seen if n in have and n not in order)
    print('  already landed: %d of the closure (%d body/bodies to write)%s'
          % (len(landed), len(order),
             (' ; reached but already native: ' + ', '.join(already)) if already else ''))
    print('  the root(s): %s'
          % ', '.join('%s=%s' % (r, 'LANDED' if r in have else 'TO WRITE') for r in a.root))
    if external:
        print('  OUTSIDE src/\'s asm bodies (%d) - each is a platform transcription, a host'
              ' substitution, or a DECISION:' % len(external))
        print('    ' + ', '.join(external))
        print('    (some are already DEFINED by the 990 transformed tree - `__register_global_object`'
              ' is - so check the link\'s undefined list before pricing them as work)')
    if a.all:
        print('  every symbol reached (including already-landed):')
        for name in sorted(seen, key=lambda n: (depth_of[n], n)):
            print('    d%d %-34s %s' % (depth_of[name], name,
                                        'asm-in-src' if name in bodies else 'no body'))
    return 0


if __name__ == '__main__':
    sys.exit(main())
