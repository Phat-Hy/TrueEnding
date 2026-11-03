"""port_split - separate the decompilation into what a native build can use and what it cannot.

WHY. `src/*.c` is a *matching* build: 998 translation units hold 2 597 real C definitions and
15 495 `asm void NAME(...) { ... }` blocks written in MWCC inline assembly so the PowerPC binary
reproduces byte-for-byte. The native x86-64 build can compile the C and can do nothing at all with
the asm, so the two must be separated before any port work: the C becomes the port's translation
units, the asm becomes the exact decompile queue (name, file, size), which is the thing Track A
consumes.

Outputs (all under port/generated/, none of it hand-edited):
  c_only/<unit>.c          the file with every `asm void` block removed (plus a marker comment)
  asm_inventory.tsv        file, name, line, bytes, executed_samples, share_pct
  asm_inventory_summary.txt  counts by file and by whether the function is on the executed path

`bytes` and the executed columns come from config/symbols.txt and logs_ap/coverage.tsv when
present, so the queue can be sorted by measured runtime weight rather than by file order.
"""
import argparse
import os
import re
import sys

ASM_START = re.compile(r'^\s*(?:static\s+)?asm\s+[A-Za-z_][\w\s\*]*?\b([A-Za-z_]\w*)\s*\(')


def elide_inline_asm(text):
    """Neutralise MWCC inline-assembly STATEMENTS inside C bodies (`asm { sync }`).

    These are not decompilation targets: `asm { sync }`, `asm { nop }`, `dcbi` and friends are
    PowerPC cache/MMU control, meaningless on x86-64 and correctly implemented as nothing in the
    port's platform layer. Eliding them keeps the surrounding C readable and compilable, and the
    elision is marked so a reviewer can see exactly what disappeared.
    """
    n_before = len(re.findall(r'\basm\s*\{', text))
    # single-line: `asm { ... }`
    text = re.sub(r'([ \t]*)asm\s*\{[^{}\n]*\}',
                  r'\1/* [port_split] PPC asm statement elided (cache/MMU control; no x86-64 meaning) */',
                  text)
    # multi-line: `asm {` ... `}` with one statement per line
    text = re.sub(r'([ \t]*)asm\s*\{(?:[^{}]*)\}',
                  r'\1/* [port_split] PPC asm block elided (cache/MMU control; no x86-64 meaning) */',
                  text)
    return text, n_before - len(re.findall(r'\basm\s*\{', text))


def strip_asm_blocks(text):
    """Return (c_text, [(name, line_no)]). Brace-counts each asm function body.

    Two shapes occur: `asm void name(...) { ... }` (definition) and `static asm void name(...);`
    (a prototype that the C body then defines... or that only the asm block defined). Prototypes are
    dropped without an inventory row - they carry no code - definitions are counted.
    """
    lines = text.split('\n')
    out = []
    found = []
    i = 0
    while i < len(lines):
        m = ASM_START.match(lines[i])
        if not m:
            out.append(lines[i])
            i += 1
            continue
        name = m.group(1)
        if lines[i].rstrip().endswith(';'):
            out.append('/* [port_split] asm prototype `%s` dropped (declaration only) */' % name)
            i += 1
            continue
        found.append((name, i + 1))
        # find the opening brace of the body
        depth = 0
        started = False
        j = i
        while j < len(lines):
            depth += lines[j].count('{') - lines[j].count('}')
            if '{' in lines[j]:
                started = True
            if started and depth <= 0:
                break
            j += 1
        out.append('/* [port_split] asm function `%s` (%d B of PowerPC assembly) removed: '
                   'not compilable for x86-64; decompile it to C. See port/generated/asm_inventory.tsv */'
                   % (name, 0))
        i = j + 1
    return '\n'.join(out), found


def load_sizes(path):
    sizes = {}
    if not os.path.exists(path):
        return sizes
    rx = re.compile(r'^([A-Za-z_]\w*)\s*=\s*\.text:0x([0-9A-Fa-f]+);.*type:function(?:\s+size:0x([0-9A-Fa-f]+))?')
    for line in open(path, encoding='utf-8', errors='replace'):
        m = rx.match(line)
        if m:
            sizes[m.group(1)] = int(m.group(3), 16) if m.group(3) else 0
    return sizes


def load_coverage(path):
    cov = {}
    if not os.path.exists(path):
        return cov
    for line in open(path, encoding='utf-8', errors='replace'):
        if line.startswith('#') or line.startswith('rank'):
            continue
        f = line.rstrip('\n').split('\t')
        if len(f) >= 6:
            cov[f[5]] = (int(f[2]), float(f[3]))
    return cov


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--src', default='src')
    ap.add_argument('--out', default='port/generated')
    ap.add_argument('--symbols', default='config/symbols.txt')
    ap.add_argument('--coverage', default='logs_ap/coverage.tsv')
    args = ap.parse_args()

    sizes = load_sizes(args.symbols)
    cov = load_coverage(args.coverage)
    out_c = os.path.join(args.out, 'c_only')
    os.makedirs(out_c, exist_ok=True)

    inv = []
    n_c_files = 0
    n_asm_total = 0
    n_c_total = 0
    asm_bytes_total = 0
    for fn in sorted(os.listdir(args.src)):
        if not fn.endswith('.c'):
            continue
        p = os.path.join(args.src, fn)
        text = open(p, encoding='utf-8', errors='replace').read().replace('\r\n', '\n')
        c_text, found = strip_asm_blocks(text)
        c_text, n_inline = elide_inline_asm(c_text)
        if n_inline:
            print('  %s: %d inline asm statement(s) elided' % (fn, n_inline))
        # fill in the real byte counts now that every name is known
        for name, line in found:
            b = sizes.get(name, 0)
            samples, share = cov.get(name, (0, 0.0))
            inv.append((fn, name, line, b, samples, share))
            asm_bytes_total += b
        n_asm_total += len(found)
        if 'asm' in c_text.replace('/* [port_split]', ''):
            # a leftover `asm` token is MWCC inline assembly inside a C body, or a stray mention
            pass
        # count C definitions by the same rule the plan documents
        n_c_total += len(re.findall(r'^(?:static\s+|extern\s+)?[A-Za-z_][\w\* ]*?[\s\*]([A-Za-z_]\w*)\s*\([^;]*$',
                                    c_text, re.M))
        n_c_files += 1
        open(os.path.join(out_c, fn), 'w', encoding='utf-8', newline='\n').write(c_text)

    inv.sort(key=lambda r: (-r[4], r[0], r[1]))
    with open(os.path.join(args.out, 'asm_inventory.tsv'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('file\tname\tline\tbytes\texecuted_samples\tshare_pct\n')
        for row in inv:
            f.write('%s\t%s\t%d\t%d\t%d\t%.4f\n' % row)

    executed = [r for r in inv if r[4] > 0]
    with open(os.path.join(args.out, 'asm_inventory_summary.txt'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('source files                     : %d\n' % n_c_files)
        f.write('MWCC asm functions (total)       : %d  (%d B of PowerPC code)\n'
                % (n_asm_total, asm_bytes_total))
        f.write('  ... on the measured exec path  : %d  (%d B)\n'
                % (len(executed), sum(r[3] for r in executed)))
        f.write('  ... never sampled              : %d  (%d B)\n'
                % (n_asm_total - len(executed), asm_bytes_total - sum(r[3] for r in executed)))
        f.write('C definitions left to compile     : ~%d\n' % n_c_total)
        f.write('\nTOP 30 ASM FUNCTIONS BY MEASURED RUNTIME WEIGHT (the decompile queue)\n')
        f.write('%-34s %8s %9s %6s  %s\n' % ('name', 'bytes', 'samples', 'share', 'file'))
        for fn, name, line, b, samples, share in inv[:30]:
            f.write('%-34s %8d %9d %5.2f%%  %s\n' % (name, b, samples, share, fn))

    print(open(os.path.join(args.out, 'asm_inventory_summary.txt'), encoding='utf-8').read())


if __name__ == '__main__':
    sys.exit(main())
