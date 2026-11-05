"""An address the chunk emits MORE THAN ONCE, and whether the copies agree.

`port_split_bl.Chunks._parse` keeps the FIRST emission of an address (the counted-loop helper is emitted
before the function body, so a loop's cost is the helper's one-per-iteration decrement). That is right as
long as every copy of the address is the SAME instruction with the SAME decrementer cost. When it is not,
the plan's model of that address is wrong for whichever copy actually runs - and the resulting row is
wrong in a way only the store and decrementer comparisons can see.

    python tools/port_chunk_audit.py                 # every chunk, every duplicated address
    python tools/port_chunk_audit.py --region 0x802371BC  # only the addresses a region walks
    python tools/port_chunk_audit.py --quiet         # exit code only (1 = a disagreement)
"""
import pathlib
import re
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent / 'tools'))
import port_split_bl as P


def emissions(path):
    """{addr: [(index, mnem, ops, cycles)]} in file order, one entry per emission."""
    out = {}
    label = None
    pre = 0
    cur = None
    idx = 0
    for line in path.read_text(encoding='utf-8', errors='replace').splitlines():
        m = P.LABEL.match(line)
        if m:
            label = int(m.group(1), 16)
            pre = 0
            cur = None
            continue
        mi = P.INSTR.match(line)
        if mi:
            addr = int(mi.group(1), 16)
            idx += 1
            out.setdefault(addr, []).append((idx, mi.group(2), mi.group(3).strip(), pre))
            pre = 0
            cur = addr
            continue
        md = P.RE_DOWNCOUNT.search(line)
        if md and label is not None and cur is None:
            pre += int(md.group(1))
    return out


def main():
    only = None
    for i, a in enumerate(sys.argv):
        if a == '--region':
            only = int(sys.argv[i + 1], 16)
    quiet = '--quiet' in sys.argv
    ch = P.Chunks()
    if only is not None:
        mem, _ex, _calls, _ys, _bad = P.region_of(ch, only)
        watch = {a for a, _m, _o in mem}
        bases = {P.chunk_base(only)}
    else:
        watch = None
        bases = sorted(ch.by_base)

    bad = 0
    dup = 0
    for base in bases:
        path = ch.by_base.get(base)
        if path is None:
            continue
        em = emissions(path)
        for addr, copies in sorted(em.items()):
            if len(copies) < 2:
                continue
            if watch is not None and addr not in watch:
                continue
            dup += 1
            text = {(m, o) for _i, m, o, _c in copies}
            cyc = {c for _i, _m, _o, c in copies}
            if len(text) > 1 or len(cyc) > 1:
                bad += 1
                if not quiet:
                    print('0x%08X in chunk 0x%08X: %d emission(s), %d text(s), %d cost(s)'
                          % (addr, base, len(copies), len(text), len(cyc)))
                    for i, m, o, c in copies:
                        print('    #%d  %-8s %-30s dc=%d' % (i, m, o, c))
    if not quiet:
        print('\nduplicated address(es) inspected: %d; disagreeing: %d' % (dup, bad))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
