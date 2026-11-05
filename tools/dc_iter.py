#!/usr/bin/env python3
"""dc_iter.py - the per-iteration cost set of a REGION's walk loop, and the subset sums.

The walk loop of a table-driven region is:  test -> (case body) -> advance -> test.
One ITERATION is the simple path from the loop body entry (the head) to the advance block,
paid with the chunk's own per-block decrements. This enumerates every distinct iteration cost
once, then solves  <dcyc> - <head cost> = sum of iteration costs  over small multiplicities.
"""
import sys, re, collections

def parse(path):
    dc, insn = {}, collections.OrderedDict()
    for line in open(path, encoding='utf-8', errors='replace'):
        m = re.match(r'\s+DC\s+([0-9A-Fa-f]{8})\s+(\d+)\s*$', line)
        if m: dc[m.group(1).upper()] = int(m.group(2)); continue
        m = re.match(r'\s+([0-9A-Fa-f]{8})\s+(\S+)\s*(.*?)\s*$', line)
        if m: insn[m.group(1).upper()] = (m.group(2), m.group(3))
    return dc, insn

BR = ('b', 'bl', 'bc', 'bcl', 'blr')

def blocks_of(dc, insn):
    order = sorted(insn); starts = [a for a in order if a in dc]
    blocks = {}
    for s in starts:
        seq = []; a = s
        while True:
            seq.append(a)
            mn, ops = insn[a]
            if mn in BR: break
            j = order.index(a)
            if j + 1 >= len(order): break
            a = order[j+1]
            if a in dc: break
        mn, ops = insn[seq[-1]]
        tgt = None
        m = re.search(r'(0x[0-9A-Fa-f]{8})', ops)
        if m: tgt = m.group(1)[2:].upper()
        nxt = None
        for b in starts:
            if b > seq[-1]: nxt = b; break
        blocks[s] = dict(cost=dc[s], last=seq[-1], mn=mn, ops=ops, tgt=tgt, nxt=nxt,
                         insns=[insn[x][0] for x in seq])
    return blocks

def main():
    plan, head, adv = sys.argv[1], sys.argv[2].upper(), sys.argv[3].upper()
    targets = [int(x, 0) for x in sys.argv[4:]]
    dc, insn = parse(plan)
    B = blocks_of(dc, insn)
    # enumerate simple paths from head to adv (adv excluded)
    found = []
    def walk(a, cost, seen, mnems, depth):
        if a == adv:
            found.append((cost, tuple(mnems))); return
        if a in seen or depth > 40 or a not in B: return
        b = B[a]
        seen2 = seen | {a}
        mnem = [x for x in b['insns'] if x not in BR]
        if b['tgt'] in B and b['tgt'] != adv:
            walk(b['tgt'], cost + b['cost'], seen2, mnems + mnem, depth+1)
        elif b['tgt'] == adv:
            found.append((cost + b['cost'], tuple(mnems + mnem)))
        if b['nxt'] and b['mn'] == 'bc':
            walk(b['nxt'], cost + b['cost'], seen2, mnems + mnem, depth+1)
    walk(head, 0, frozenset(), [], 0)
    agg = collections.Counter()
    for c, m in found: agg[c] += 1
    print(f'iteration costs reachable from {head} to {adv}:')
    for c in sorted(agg): print(f'   {c:5d}   ({c} cycles)')

    # the tail: adv itself, then the test block, then the branch to the head
    tc = B[adv]['cost'] if adv in B else 0
    tail = None
    if adv in B and B[adv]['tgt']:
        t = B[adv]['tgt']
        if t in B: tail = B[t]['cost']
    print(f'advance block {adv} cost {tc}; test block {B[adv]["tgt"]} cost {tail if tail is not None else "?"}')
    headc = None
    print(f'\nsolving  base + sum(c_i * n_i) = dcyc   with base = entry + advance + test')
    costs = sorted(agg)
    for target in targets:
        hits = []
        # base from the entry chain is supplied by the caller as --base later; brute force here
        # over up to 40 iterations using DP
        reach = {0: ()}
        for _ in range(40):
            nxt = {}
            for s, pat in reach.items():
                for c in costs:
                    v = s + c
                    if v <= target + 200 and v not in nxt:
                        nxt[v] = pat + (c,)
            reach = nxt
        hits = [(s, p) for s, p in reach.items() if p]
        print(f'  dcyc={target}: sums of iteration costs alone -> ' +
              (', '.join(sorted({str(s) for s, p in hits if s <= target}))[:400]))

if __name__ == '__main__':
    main()
