#!/usr/bin/env python3
"""dc_path_solver.py - enumerate the block paths a REGION can take, with the chunk's own
per-block decrementer costs, and report the ones whose total equals a measured dcyc.

Why: a yielding row pays the chunk's block costs inline, so "the body paid 59 more than the
original" is a statement about BLOCK PATHS. The measured dcyc of the original's dispatch
(and its truncation point) is the constraint; this turns that number into the block sequence.

Usage: python build/dc_path_solver.py <plan file> <dcyc> [--end PC] [--maxloop N] [--max N]
"""
import sys, re, collections

def parse(path):
    dc, insn = {}, collections.OrderedDict()
    for line in open(path, encoding='utf-8', errors='replace'):
        m = re.match(r'\s+DC\s+([0-9A-Fa-f]{8})\s+(\d+)\s*$', line)
        if m:
            dc[m.group(1).upper()] = int(m.group(2)); continue
        m = re.match(r'\s+([0-9A-Fa-f]{8})\s+(\S+)\s*(.*?)\s*$', line)
        if m:
            insn[m.group(1).upper()] = (m.group(2), m.group(3))
    return dc, insn

def block_ends(insn, addr):
    """Is the instruction at addr a terminator? returns ('br', kind, target) or None."""
    mn, ops = insn[addr]
    if mn in ('b', 'bl', 'bc', 'bcl', 'blr'):
        tgt = None
        m = re.search(r'(0x[0-9A-Fa-f]{8})', ops)
        if m: tgt = m.group(1)[2:].upper()
        return (mn, ops, tgt)
    return None

def build_blocks(dc, insn):
    """A block starts at every dc'd address and runs to the first terminator."""
    addrs = sorted(insn)
    starts = [a for a in addrs if a in dc]
    blocks = {}
    order = addrs
    for i, s in enumerate(starts):
        # walk instruction by instruction until a terminator or the next block start
        seq = []
        a = s
        limit = 4000
        while limit:
            limit -= 1
            seq.append(a)
            term = block_ends(insn, a)
            if term: break
            try:
                j = order.index(a)
            except ValueError:
                break
            if j + 1 >= len(order): break
            a = order[j + 1]
            if a in dc: break   # next block start: fall through into it
        term = block_ends(insn, seq[-1])
        # fallthrough target
        nxt = None
        for b in starts:
            if b > seq[-1]: nxt = b; break
        blocks[s] = (dc[s], seq[-1], term, nxt)
    return blocks

def main():
    path = sys.argv[1]
    want = int(sys.argv[2], 0)
    end = None; maxloop = 4; maxpaths = 400000
    a = sys.argv[3:]
    for i, x in enumerate(a):
        if x == '--end': end = a[i+1].upper()
        if x == '--maxloop': maxloop = int(a[i+1])
    dc, insn = parse(path)
    blocks = build_blocks(dc, insn)
    entry = sorted(blocks)[0]
    if '--start' in a: entry = a[a.index('--start')+1].upper()

    results = []
    def dfs(addr, cost, path, visits, loops_left):
        if len(results) > maxpaths: return
        if cost > want: return
        if addr not in blocks:
            return
        c, last, term, nxt = blocks[addr]
        cost2 = cost + c
        path2 = path + [addr]
        if cost2 == want and (end is None or (term and term[2] == end)):
            results.append((path2, term))
            return
        if cost2 > want: return
        if term is None:
            if nxt: dfs(nxt, cost2, path2, visits, loops_left)
            return
        mn, ops, tgt = term
        if mn == 'blr' or mn == 'bl':
            return
        # conditional branch: taken and fallthrough
        if tgt and tgt in blocks:
            key = (addr, tgt)
            if visits.get(key, 0) < loops_left:
                v = dict(visits); v[key] = v.get(key, 0) + 1
                dfs(tgt, cost2, path2, v, loops_left)
        if mn == 'b' or (mn == 'bc' and tgt):
            # 'b' unconditional: no fallthrough
            if mn == 'b': return
        if end is not None and tgt == end:
            if cost2 == want: results.append((path2, term))
        if nxt: dfs(nxt, cost2, path2, visits, loops_left)

    dfs(entry, 0, [], {}, maxloop)
    print(f'cost target {want}: {len(results)} path(s)')
    for p, term in results[:12]:
        print('  ' + ' -> '.join(p) + f'   [term {term[0]} {term[1]}]')
    costs = collections.Counter()
    for p, term in results:
        costs[tuple(p)] += 1
    print(f'  distinct sequences: {len(costs)}')

if __name__ == '__main__':
    main()
