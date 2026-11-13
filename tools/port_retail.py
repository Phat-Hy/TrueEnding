"""AP-FE: print a function's RETAIL instruction stream, with its `bl`/`b` targets named.

This is the SECOND READING the transliteration method requires (docs/PHASE1_CODE_LAYER.md §5), as
one command instead of an ad-hoc scan. Every body landed so far was checked against the chunks'
per-instruction rendering, and every time the ad-hoc scan was re-written by hand - which is where
two of this project's traps live (a `lis`/`addi` pair read as one immediate; a `<name>_<ADDR>` name
whose address is not the retail one).

    python tools/port_retail.py 0x80092814 156            # a symbol whose retail address is known
    python tools/port_retail.py 0x80092814 --follow       # ... and walk its callees by name

`--follow` resolves each `bl` target through build/symbols.map (addr -> name, THREE fields, AP-FC
trap (c)) so a callee can be looked up in src/ directly.
"""
import argparse
import glob
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CHUNKS = os.path.join(ROOT, 'build', 'recomp', 'generated', 'chunks')
MAP = os.path.join(ROOT, 'build', 'symbols.map')


def symbol_map():
    """addr -> name. `build/symbols.map` is `addr size name` - three fields, and a four-field reader
    silently returns nothing (AP-FC trap (c)); the count is returned so a caller can print it."""
    out = {}
    if not os.path.exists(MAP):
        return out
    for line in open(MAP, encoding='utf-8', errors='replace'):
        f = line.split()
        if len(f) != 3:
            continue
        try:
            out[int(f[0], 16)] = f[2]
        except ValueError:
            continue
    return out


def instruction_stream(lo, size):
    """Every `// <addr>: <mnemonic>` comment in [lo, lo+size), from whichever chunk holds it.

    **AP-HC: THE RESULT IS ORDERED BY ADDRESS AND DE-DUPLICATED, AND BOTH ARE LOAD-BEARING.** The
    first version collected the comments in FILE ORDER and returned whatever it found, which is the
    same thing only as long as the chunk renders each instruction once and in increasing address
    order. MEASURED on `mem_realloc` (0x800846FC, 440 B): the chunk renders the two `bdnz` loop
    bodies TWICE, so the stream held **120 lines for 110 distinct addresses**, and the addresses ran
    `...800847AC -> 8008480C -> ... -> 80084820 -> 800846FC` - a WRAP. `asm_diff` would then have
    compared a 120-instruction stream against a 110-instruction body and reported a difference that
    is the instrument's. `len(stream) != size // 4` already FIRED on it (that guard is the reason the
    defect was found), but a guard is not a fix: a duplicate that happens to keep the count right, or
    that reorders only PART of the stream, would have passed the guard and misled the diff.

    The de-duplication is on the (address, text) PAIR, so two genuinely different renderings of one
    address survive and are still visible; and the sort is by address, which is the order the ISA
    executes. `dupes` is returned so a caller can SAY how many lines were dropped rather than
    silently shrinking a body.
    """
    hi = lo + size
    found = []
    for path in sorted(glob.glob(os.path.join(CHUNKS, '*.c'))):
        text = open(path, encoding='utf-8', errors='replace').read()
        if ('label_%08X' % lo) not in text.replace('label_%08x', 'label_%08X') and \
           ('%08X:' % lo) not in text:
            continue
        for line in text.split('\n'):
            m = re.match(r'\s*//\s*([0-9A-Fa-f]{8}):\s*(.*)$', line)
            if not m:
                continue
            a = int(m.group(1), 16)
            if lo <= a < hi:
                found.append((a, m.group(2).strip()))
        if found:
            break
    seen = set()
    ordered = []
    for pair in sorted(found):
        if pair in seen:
            continue
        seen.add(pair)
        ordered.append(pair)
    return (path if found else None), ordered, len(found) - len(ordered)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('addr')
    ap.add_argument('size', nargs='?', default='0x40')
    ap.add_argument('--follow', action='store_true')
    a = ap.parse_args()
    lo = int(a.addr, 16) if a.addr.lower().startswith('0x') else int(a.addr)
    size = int(a.size, 16) if a.size.lower().startswith('0x') else int(a.size)
    syms = symbol_map()
    path, stream, dupes = instruction_stream(lo, size)
    if not stream:
        print('no chunk renders an instruction in [0x%08X, 0x%08X)' % (lo, lo + size))
        print('(the chunk files are the runner\'s own disassembly; a gap means the address is not')
        print(' in a rendered text section - check the address itself first)')
        return 2
    print('%s : %d instruction(s) in [0x%08X, 0x%08X)' % (os.path.basename(path), len(stream),
                                                          lo, lo + size))
    if dupes:
        # AP-HC: SAY IT RATHER THAN SILENTLY SHRINKING THE BODY. A chunk that renders an instruction
        # twice (a peeled loop) used to produce an out-of-order stream with repeats, which no diff
        # can read; the lines were removed, and the count of them is the evidence that it happened.
        print('  NOTE: %d DUPLICATE line(s) removed (the chunk renders them twice); %d distinct'
              ' instruction(s), ordered by address' % (dupes, len(stream)))
    if len(stream) != size // 4:
        print('  NOTE: %d instruction(s) for %d byte(s) - a range that is not %d whole words'
              % (len(stream), size, size // 4))
    print('  symbols.map: %d entries' % len(syms))
    calls = []
    for addr, text in stream:
        tag = ''
        m = re.match(r'(bl|b|bla)\s+0x([0-9A-Fa-f]{8})', text)
        if m:
            tgt = int(m.group(2), 16)
            name = syms.get(tgt)
            tag = '   -> %s' % (name if name else '<no symbol>')
            if m.group(1).startswith('bl'):
                calls.append((tgt, name))
        print('%08X  %-34s%s' % (addr, text, tag))
    if a.follow and calls:
        print('\ncallees, resolved:')
        for tgt, name in calls:
            print('  0x%08X  %s' % (tgt, name if name else '<no symbol>'))
    return 0


if __name__ == '__main__':
    sys.exit(main())
