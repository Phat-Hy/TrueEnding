"""Diff the two states' WGPIPE write traces for frame 2022 (5c.46 AP-DM round 9).

`TLS_FIFO_WR=<frame>,<path>` (recomp/replacements.c) writes one line per guest store to the GX
FIFO — `pc lr=... sz=N v=XXXXXXXX` — so the first differing line names the exact guest instruction
where the two states' output parts company, which the pipeline's per-command `s_debug_pc` cannot
(it is overwritten by every following byte of the same command).

    python docs/apdm_tools/fifo_wr_diff.py logs_ap/wrA_2022.txt logs_ap/wrB_2022.txt

Prints the first differing write with 8 lines of context from each side, and the pcs that occur in
the 32 lines around it, resolved through config/symbols.txt when that file exists.
"""
import sys
import pathlib

ROOT = pathlib.Path(__file__).resolve().parent.parent.parent


def symbols():
    """address -> name from config/symbols.txt (same source tls_sym.c uses)."""
    out = []
    p = ROOT / 'config' / 'symbols.txt'
    if not p.exists():
        return out
    for line in p.read_text(encoding='utf-8', errors='replace').splitlines():
        line = line.strip()
        if not line or line.startswith('#'):
            continue
        parts = line.split()
        if len(parts) < 2:
            continue
        try:
            addr = int(parts[0], 16)
        except ValueError:
            continue
        out.append((addr, parts[1]))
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
    a, n = syms[best]
    return '%s+0x%X' % (n, addr - a) if addr != a else n


def main():
    if len(sys.argv) < 3:
        print(__doc__)
        return 2
    a = pathlib.Path(sys.argv[1]).read_text(encoding='utf-8', errors='replace').splitlines()
    b = pathlib.Path(sys.argv[2]).read_text(encoding='utf-8', errors='replace').splitlines()
    print('A %s: %d write(s)' % (sys.argv[1], len(a)))
    print('B %s: %d write(s)' % (sys.argv[2], len(b)))
    syms = symbols()
    m = min(len(a), len(b))
    first = -1
    for i in range(m):
        if a[i] != b[i]:
            first = i
            break
    if first < 0:
        print('the two write traces are IDENTICAL on the first %d line(s)' % m)
        if len(a) == len(b):
            return 0
        first = m
    else:
        print('first differing write: line %d' % first)
    for j in range(max(0, first - 8), first):
        print('   A[%d] %s' % (j, a[j]))
    for j in range(max(0, first - 8), first):
        print('   B[%d] %s' % (j, b[j]))
    print('>> A[%d] %s' % (first, a[first] if first < len(a) else '<end>'))
    print('>> B[%d] %s' % (first, b[first] if first < len(b) else '<end>'))
    print()
    print('next 8 writes, A then B:')
    for j in range(first, min(first + 8, len(a))):
        print('   A[%d] %s' % (j, a[j]))
    for j in range(first, min(first + 8, len(b))):
        print('   B[%d] %s' % (j, b[j]))
    print()
    print('pcs in the 64 writes around the divergence (A / B):')
    seen = []
    for j in range(max(0, first - 32), min(len(a), first + 32)):
        pc = a[j].split()[0]
        if pc not in seen:
            seen.append(pc)
    for pc in seen:
        try:
            addr = int(pc, 16)
        except ValueError:
            continue
        nb = sum(1 for j in range(max(0, first - 32), min(len(b), first + 32))
                 if b[j].startswith(pc))
        na = sum(1 for j in range(max(0, first - 32), min(len(a), first + 32))
                 if a[j].startswith(pc))
        print('  %s  A=%-4d B=%-4d  %s' % (pc, na, nb, resolve(syms, addr)))
    return 0


if __name__ == '__main__':
    sys.exit(main())
