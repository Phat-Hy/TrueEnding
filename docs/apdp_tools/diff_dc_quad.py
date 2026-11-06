"""AP-DP: DIFF THE BODY'S PER-LABEL DECREMENTER TABLE AGAINST THE CHUNK'S.

The frame-2022 defect is a row that YIELDS at 0x80075308 where the original continues: the body's
downcount at the test is lower than the chunk's, so it takes the budget branch. The body pays the
chunk's own per-block costs (AP-DI), so if the two tables differ the body charges a block the chunk
does not - exactly the class of defect the mask was.

Reads the chunk's `label_XXXX:` / `ctx->downcount -= N` pairs and the body's `label_XXXX:;` /
`cpu->downcount -= Nu` pairs for the same pc range and prints every disagreement, in chunk order.
"""
import re
import sys
import pathlib

ROOT = pathlib.Path(__file__).resolve().parent.parent
CHUNK = ROOT / 'build/recomp/generated/chunks/chunk_0028_text1_800741C0.c'
BODY = ROOT / 'port/native/fn_80074EC8.c'

lo, hi = 0x80074FA4, 0x80075320
if len(sys.argv) > 2:
    lo, hi = int(sys.argv[1], 16), int(sys.argv[2], 16)


def chunk_table(path, lo, hi):
    tab = {}
    order = []
    cur = None
    for line in path.read_text(encoding='utf-8', errors='replace').splitlines():
        m = re.match(r'label_([0-9A-F]{8}):', line)
        if m:
            pc = int(m.group(1), 16)
            if lo <= pc < hi:
                cur = pc
                if pc not in tab:
                    tab[pc] = None
                    order.append(pc)
            else:
                cur = None
            continue
        if cur is not None:
            m = re.search(r'ctx->downcount -= (\d+);', line)
            if m and tab.get(cur) is None:
                tab[cur] = int(m.group(1))
    return tab, order


def body_table(path, lo, hi):
    tab = {}
    order = []
    cur = None
    started = False
    for line in path.read_text(encoding='utf-8').splitlines():
        m = re.match(r'u32 tls_native_fn_([0-9A-F]{8})\(CPUState\* cpu\)', line)
        if m:
            started = int(m.group(1), 16) == lo
            cur = None
            continue
        if not started:
            continue
        m = re.match(r'label_([0-9A-F]{8}):;', line)
        if m:
            cur = int(m.group(1), 16)
            if lo <= cur < hi:
                if cur not in tab:
                    tab[cur] = None
                    order.append(cur)
            continue
        if cur is not None:
            m = re.search(r'cpu->downcount -= (\d+)u;', line)
            if m and tab.get(cur) is None:
                tab[cur] = int(m.group(1))
    return tab, order


ct, corder = chunk_table(CHUNK, lo, hi)
bt, border = body_table(BODY, lo, hi)
print('chunk labels %d, body labels %d' % (len(ct), len(bt)))
bad = 0
for pc in corder:
    c = ct[pc]
    b = bt.get(pc, 'MISSING')
    if c != b:
        bad += 1
        print('  %08X  chunk=%s body=%s' % (pc, c, b))
for pc in border:
    if pc not in ct:
        bad += 1
        print('  %08X  chunk=(absent) body=%s' % (pc, bt[pc]))
print('differing labels:', bad)
