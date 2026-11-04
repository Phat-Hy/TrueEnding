"""5c.46 AP-DB: the static half of the INDIRECT-CLASS measurement.

The recompiler emits an indirect transfer as a block that sets `ctx->pc` from a register and RETURNS
to the chassis:

    ctx->lr = 0x8000D36Cu;      <- bctrl/blrl: the continuation, STATIC and unique per site
    ctx->pc = target;           <- the part the data decides
    return;

so a bctrl site is identified, at run time, by the value it writes into `ctx->lr` - which is exact
and does not need the block to have been entered at its head. This tool writes that table:
`build/indirect_sites.tsv` (cont site kind chunk) and `build/indirect_heads.txt` (the sorted cont list
the runner loads under TLS_NATIVE_INDIRECT=...).

    python tools/indirect_scan.py
"""
import re, pathlib, collections

ROOT = pathlib.Path(__file__).resolve().parent.parent
CHUNKS = ROOT / 'build' / 'recomp' / 'generated' / 'chunks'

LABEL = re.compile(r'^label_([0-9A-F]{8}):')
SITE = re.compile(r'^\s*//\s*([0-9A-F]{8}):\s*(bctrl|bctr|blrl|bcctr\S*)\s*$', re.M)
SETLR = re.compile(r'ctx->lr = 0x([0-9A-F]{8})u;')
SETPC = re.compile(r'ctx->pc = target;')


def scan_block(block, lines, rows, nocont, per_func, fname):
    text = '\n'.join(lines)
    m = SITE.search(text)
    if not m or not SETPC.search(text):
        return
    site, kind = m.group(1), m.group(2)
    mlr = SETLR.search(text) if kind != 'bctr' else None
    if not mlr:
        # bctr (no lr write) or a bcctr whose lr write the emitter moved: not keyable by lr.
        nocont.append((site, kind, block, fname))
    else:
        rows.append((mlr.group(1), site, kind, fname, block))
    per_func[fname] += 1


def main():
    rows, nocont, per_func = [], [], collections.Counter()
    for path in sorted(CHUNKS.glob('*.c')):
        block, buf = None, None
        for line in path.read_text(encoding='utf-8', errors='replace').splitlines():
            m = LABEL.match(line)
            if m:
                if buf is not None:
                    scan_block(block, buf, rows, nocont, per_func, path.name)
                block, buf = m.group(1), []
                continue
            if buf is not None:
                buf.append(line)
        if buf is not None:
            scan_block(block, buf, rows, nocont, per_func, path.name)

    rows.sort()
    out = ROOT / 'build' / 'indirect_sites.tsv'
    with out.open('w', encoding='utf-8', newline='\n') as fh:
        fh.write('# cont\t site\t kind\t chunk\t block_head\n')
        for r in rows:
            fh.write('%s\t%s\t%s\t%s\t%s\n' % r)
    heads = sorted(set(r[0] for r in rows))
    (ROOT / 'build' / 'indirect_heads.txt').write_text('\n'.join(heads) + '\n', encoding='utf-8',
                                                       newline='\n')
    tail = ROOT / 'build' / 'indirect_nocont.txt'
    with tail.open('w', encoding='utf-8', newline='\n') as fh:
        for r in nocont:
            fh.write('%s\t%s\t%s\t%s\n' % r)

    print('indirect call sites with a STATIC continuation (bctrl/blrl): %d' % len(rows))
    print('  distinct continuation pcs: %d' % len(heads))
    print('indirect transfers with NO static continuation (bctr): %d' % len(nocont))
    print('wrote build/indirect_sites.tsv, build/indirect_heads.txt, build/indirect_nocont.txt')
    kinds = collections.Counter(r[2] for r in rows)
    print('by kind:', dict(kinds))


if __name__ == '__main__':
    main()
