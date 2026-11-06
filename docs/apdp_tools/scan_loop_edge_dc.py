"""AP-DP: HOW MANY ROWS PAY A COUNTED-LOOP HELPER'S INNER LEADER TWICE?

The chunk's counted-loop helper (`static void loop_XXXX(CPUState* ctx) { ... }`) emits the loop
body as ONE block: `ctx->downcount -= N;` at the head label, then the body with NO further
decrements. The function's own inline copy of the same instructions keeps a `ctx->downcount -= N`
at every leader, because a DISPATCH can enter there.

A flat native body has ONE copy of every address, so a label that is an inner leader of a helper
span pays its inline cost on every iteration too - which is what put row 0x80074FA4 six cycles
below the original at 0x80075308 and made it hand the loop head over where the oracle continues.

This scan finds every address that is (a) inside a helper span, (b) charged in the inline copy,
and reports which manifest rows reach it. Those are the rows whose bodies need the edge-charged
form (the cost paid on the edge that enters the span from outside, not at the label).
"""
import re
import sys
import pathlib
from collections import defaultdict

ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / 'tools'))
import port_split_bl as P

CHUNK_DIR = ROOT / 'build/recomp/generated/chunks'
RE_HELPER = re.compile(r'^static void loop_([0-9A-F]{8})\(CPUState\* ctx\) \{')
RE_LABEL = re.compile(r'^label_([0-9A-F]{8}):')
RE_INSN = re.compile(r'^\s*// ([0-9A-F]{8}):')
RE_DC = re.compile(r'ctx->downcount -= (\d+);')


def parse_chunk(path):
    """(helper_spans, dc_helper, dc_inline) for one chunk file.

    helper_spans: {head: (lo, hi)} for every `loop_XXXX` helper function.
    dc_helper:    {addr: cycles} charged inside a helper's own copy.
    dc_inline:    {addr: cycles} charged in the function's inline copy.
    """
    lines = path.read_text(encoding='utf-8', errors='replace').splitlines()
    sections = []          # (kind, head, [lines])  kind in ('helper', 'func')
    cur = None
    for line in lines:
        m = RE_HELPER.match(line)
        if m:
            cur = ['helper', int(m.group(1), 16), []]
            sections.append(cur)
            continue
        if re.match(r'^(static )?void func_[0-9A-F]{8}\(CPUState\* ctx\) \{', line):
            cur = ['func', None, []]
            sections.append(cur)
            continue
        if cur is not None:
            cur[2].append(line)
    spans, dc_helper, dc_inline = {}, {}, {}
    for kind, head, body in sections:
        addrs = []
        pending_dc = 0
        for line in body:
            if RE_LABEL.match(line):
                continue
            md = RE_DC.search(line)
            if md:
                pending_dc += int(md.group(1))
                continue
            mi = RE_INSN.match(line)
            if mi:
                addr = int(mi.group(1), 16)
                addrs.append(addr)
                if pending_dc:
                    if kind == 'helper':
                        dc_helper.setdefault(addr, pending_dc)
                    else:
                        dc_inline.setdefault(addr, pending_dc)
                pending_dc = 0
        if kind == 'helper' and addrs:
            spans[head] = (min(addrs), max(addrs))
    return spans, dc_helper, dc_inline


def main():
    chunks = P.Chunks()
    span_cache = {}
    manifest = (ROOT / 'port/native/manifest.tsv').read_text(encoding='utf-8').splitlines()
    rows = []
    for line in manifest:
        s = line.split('#', 1)[0].strip()
        if not s:
            continue
        f = s.split()
        rows.append((int(f[0], 16), f[1]))
    print('manifest rows: %d' % len(rows))
    offenders = defaultdict(list)     # addr -> [(pc, name)]
    scanned = 0
    for pc, name in rows:
        base = P.chunk_base(pc)
        if base not in span_cache:
            path = chunks.by_base.get(base)
            span_cache[base] = parse_chunk(path) if path else ({}, {}, {})
        spans, dc_h, dc_i = span_cache[base]
        if not spans:
            continue
        try:
            members, exits, calls, yields, bad = P.region_of(chunks, pc)
        except Exception as e:            # noqa: BLE001 - a row the planner refuses is not this scan's
            continue
        scanned += 1
        for addr, _mn, _op in members:
            for head, (lo, hi) in spans.items():
                if lo <= addr <= hi and addr != head and dc_i.get(addr) and not dc_h.get(addr):
                    offenders[addr].append((pc, name))
                    break
    print('rows whose region was walked: %d' % scanned)
    print('inner leaders charged inline but not by the helper: %d' % len(offenders))
    for addr in sorted(offenders):
        who = offenders[addr]
        print('  %08X  %d row(s): %s' % (addr, len(who),
                                         ', '.join('%08X' % p for p, _ in who[:6])
                                         + (' ...' if len(who) > 6 else '')))
    return 0


if __name__ == '__main__':
    sys.exit(main())
