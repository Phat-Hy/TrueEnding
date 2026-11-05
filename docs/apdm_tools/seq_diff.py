"""First-difference diff for the two states' line-oriented guest traces (5c.46 AP-DM round 9).

Used for the dispatch trace (`TLS_BLOCK_TRACE=<frame>,<path>`: one `pc lr=...` line per dispatched
block) — the instrument that names WHICH BRANCH sent the two states down different paths.

    python docs/apdm_tools/seq_diff.py logs_ap/btA_2022.txt logs_ap/btB_2022.txt [--ctx 12]

Prints the two counts, the index of the first differing line, that many lines of context from each
side, and the pc resolved through config/symbols.txt.
"""
import re
import sys
import pathlib

ROOT = pathlib.Path(__file__).resolve().parent.parent.parent


def load_symbols():
    out = []
    p = ROOT / 'config' / 'symbols.txt'
    if not p.exists():
        return out
    rx = re.compile(r'^(\w+)\s*=\s*\.\w+:0x([0-9A-Fa-f]+);.*size:(0x[0-9A-Fa-f]+)')
    for line in p.read_text(encoding='utf-8', errors='replace').splitlines():
        m = rx.match(line)
        if m:
            out.append((int(m.group(2), 16), int(m.group(3), 16), m.group(1)))
    out.sort()
    return out


def resolve(syms, addr):
    lo, hi, best = 0, len(syms) - 1, None
    while lo <= hi:
        mid = (lo + hi) // 2
        if syms[mid][0] <= addr:
            best = mid
            lo = mid + 1
        else:
            hi = mid - 1
    if best is None:
        return ''
    a, size, n = syms[best]
    if addr >= a + size:
        return '%s+0x%X (past size 0x%X)' % (n, addr - a, size)
    return '%s+0x%X' % (n, addr - a) if addr != a else n


def main():
    if len(sys.argv) < 3:
        print(__doc__)
        return 2
    ctx = 12
    if '--ctx' in sys.argv:
        ctx = int(sys.argv[sys.argv.index('--ctx') + 1])
    a = pathlib.Path(sys.argv[1]).read_text(encoding='utf-8', errors='replace').splitlines()
    b = pathlib.Path(sys.argv[2]).read_text(encoding='utf-8', errors='replace').splitlines()
    print('A %s: %d line(s)' % (sys.argv[1], len(a)))
    print('B %s: %d line(s)' % (sys.argv[2], len(b)))
    syms = load_symbols()
    m = min(len(a), len(b))
    first = -1
    for i in range(m):
        if a[i] != b[i]:
            first = i
            break
    if first < 0:
        print('identical on the first %d line(s)' % m)
        return 0
    print('first differing line: %d' % first)
    for j in range(max(0, first - ctx), first):
        print('   A[%d] %s' % (j, a[j]))
    for j in range(max(0, first - ctx), first):
        print('   B[%d] %s' % (j, b[j]))
    print('>> A[%d] %s' % (first, a[first]))
    print('>> B[%d] %s' % (first, b[first]))
    print()
    for label, seq in (('A', a), ('B', b)):
        for j in range(first, min(first + ctx, len(seq))):
            pc = seq[j].split()[0]
            try:
                addr = int(pc, 16)
            except ValueError:
                continue
            print('   %s[%d] %s   %s' % (label, j, seq[j], resolve(syms, addr)))
    return 0


if __name__ == '__main__':
    sys.exit(main())
