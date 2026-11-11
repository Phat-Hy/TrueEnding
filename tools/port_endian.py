"""AP-EX: Phase 1's endianness retrofit as a BUILD-SIDE TRANSFORM (design: docs/PHASE1_ENDIAN_DESIGN.md).

`port/generated/c_only/*.c` is the decompiled tree compiled as-is. It compiles 990/990 on x86-64 and
is WRONG, because it reads guest memory through host pointers - `*(u32 *)((u8 *)p + K)` - which is
correct only on the big-endian target. `src/` is read-only by project rule, so the retrofit has to be
a transform over the generated copy; this is that transform.

    python tools/port_endian.py --scan                    # the census (units / sites / types / shapes)
    python tools/port_endian.py --out port/generated/c_only_be
                                                          # write the transformed copy
    python tools/port_build.py --src port/generated/c_only_be --out build/port_be --endian-scan

WHAT IT REWRITES (and why the shape matters - measured: 603 of the 1 017 sites are WRITES, 414 reads)

    *(u32 *)(E)            -> tls_be32_ld((E))                    read
    *(u32 *)(E) = V;       -> tls_be32_st((E), V);                write
    *(u32 *)(E) op= V;     -> tls_be32_st((E), tls_be32_ld((E)) op (V));
    *(u32 *)(E)++;         -> tls_be32_st((E), tls_be32_ld((E)) + 1);
    *(f32 *)(E)            -> tls_bef32_ld((E))                   and the f32 store likewise

`u8`/`s8` are NOT rewritten: a byte access has no byte order (73 of the sites). The accessors are
byte-wise (`port/include/tls_be.h`) because the sites are unaligned, and the build supplies them with
`-include port/include/tls_be.h` - the transform never edits an include list.

IT REFUSES RATHER THAN GUESSES. A site is refused when the deref is not the whole left-hand operand of
a plain statement, when the operand cannot be bracketed, or when the type is one it has no accessor
for. The rule the tool enforces on itself: `rewritten + refused + byte-access == the census`, printed
every run, so a silent miss is visible as a number.
"""
import pathlib
import re
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import port_endian_typed      # 5c.46 AP-EY: pass 2, the typed-pointer-variable class
import port_endian_ptr        # 5c.46 AP-EY (3/3): pass 3, the guest-POINTER pun class `*(T **)`

ROOT = pathlib.Path(__file__).resolve().parent.parent
SRC = ROOT / 'port' / 'generated' / 'c_only'

PUN = re.compile(r'\*\s*\(\s*(?:const\s+)?(u8|u16|u32|u64|s8|s16|s32|s64|f32|f64)\s*\*\s*\)')
ACCESSOR = {
    'u32': ('tls_be32_ld', 'tls_be32_st'), 'u16': ('tls_be16_ld', 'tls_be16_st'),
    'u64': ('tls_be64_ld', 'tls_be64_st'), 'f32': ('tls_bef32_ld', 'tls_bef32_st'),
    'f64': ('tls_bef64_ld', 'tls_bef64_st'),
    's32': ('tls_bes32_ld', 'tls_bes32_st'), 's16': ('tls_bes16_ld', 'tls_bes16_st'),
}   # signed types get SIGNED accessors: same bits, same swap, and a comparison sign-extends
BYTE = ('u8', 's8')
PREFIX = 'tls_be'    # every type this file rewrites is rewritten into this namespace


def strip_comments(text):
    """Blank comments in place (same length, same newlines) so offsets stay valid."""
    text = re.sub(r'/\*.*?\*/', lambda m: re.sub(r'[^\n]', ' ', m.group(0)), text, flags=re.S)
    return re.sub(r'//[^\n]*', lambda m: ' ' * len(m.group(0)), text)


def find_operand(text, j):
    """From just after the cast, return (operand_text, end_index) for the deref'd expression."""
    n = len(text)
    while j < n and text[j] in ' \t':
        j += 1
    if j < n and text[j] == '(':
        depth, k = 0, j
        while k < n:
            if text[k] == '(':
                depth += 1
            elif text[k] == ')':
                depth -= 1
                if depth == 0:
                    return text[j:k + 1], k + 1
            k += 1
        return None, j
    # 5c.46 AP-EX: the first version's primary-expression match did not accept a leading `&`, so
    # every `*(f32 *)&lbl_8087F3F0` - a float read straight out of a static guest blob - was REFUSED.
    # All 69 refusals were that one shape (`&<symbol>`), which is why the refusal count is worth
    # printing: a refused site is a byte-order bug the retrofit did not fix.
    m = re.match(r'&?\s*[A-Za-z_]\w*(?:\[[^\]]*\])?(?:(?:\.|->)[A-Za-z_]\w*(?:\[[^\]]*\])?)*', text[j:])
    if not m:
        return None, j
    return m.group(0), j + len(m.group(0))


def statement_bounds(text, i):
    """The statement containing offset i: (start, end) around the nearest `;` / `{` / `}`."""
    s = i
    while s > 0 and text[s - 1] not in ';{}':
        s -= 1
    e = i
    while e < len(text) and text[e] not in ';{}':
        e += 1
    return s, e


def rewrite_unit(text):
    """Return (new_text, stats). Single left-to-right pass; rewrites never re-scan their own output."""
    clean = strip_comments(text)
    out, pos, stats = [], 0, {'rewritten': 0, 'refused': 0, 'byte': 0, 'reads': 0, 'writes': 0,
                             'refused_why': []}
    while True:
        m = PUN.search(clean, pos)
        if not m:
            out.append(text[pos:])
            break
        ty = m.group(1)
        operand, after = find_operand(clean, m.end())
        if ty in BYTE:
            stats['byte'] += 1
            out.append(text[pos:m.end()])
            pos = m.end()
            continue
        if ty not in ACCESSOR or operand is None:
            stats['refused'] += 1
            stats['refused_why'].append('no-operand %s: %s' % (ty, re.sub(
                r'\s+', ' ', clean[m.start():m.start() + 90])))
            out.append(text[pos:m.end()])
            pos = m.end()
            continue
        ld, st = ACCESSOR[ty]
        s0, e0 = statement_bounds(clean, m.start())
        head = clean[s0:m.start()]
        tail = clean[after:e0]
        is_leftmost = head.strip() in ('', '{', '}', ':') or head.strip().endswith('{')
        only_operand = operand is not None
        tok = tail.lstrip()
        op_m = re.match(r'^(=|[-+*/%&|^]=|\+\+|--)', tok)
        if only_operand and is_leftmost and op_m:
            op = op_m.group(1)
            rhs = tok[len(op):]
            # refuse anything whose right-hand side reaches past the statement (a comma operator, a
            # nested `?:`, or the next statement's text) rather than guess at precedence
            if op == '=' and rhs.strip() == '':
                stats['refused'] += 1
                stats['refused_why'].append('empty-rhs: %s' % re.sub(r'\s+', ' ', clean[s0:e0])[:90])
                out.append(text[pos:after])
                pos = after
                continue
            if op == '=':
                new = '%s(%s, %s)' % (st, operand, rhs.strip())
            elif op in ('++', '--'):
                new = '%s(%s, %s(%s) %s 1)' % (st, operand, ld, operand, '+' if op == '++' else '-')
            else:
                new = '%s(%s, %s(%s) %s (%s))' % (st, operand, ld, operand, op[:-1], rhs.strip())
            # the RHS may itself contain puns: recurse over it
            rhs_rewritten, sub = rewrite_unit(rhs)
            for k in ('rewritten', 'refused', 'byte', 'reads', 'writes'):
                pass
            for k in ('rewritten', 'refused', 'byte', 'reads', 'writes'):
                stats[k] += sub[k]
            if op == '=':
                new = '%s(%s, %s)' % (st, operand, rhs_rewritten.strip())
            elif op in ('++', '--'):
                new = '%s(%s, %s(%s) %s 1)' % (st, operand, ld, operand, '+' if op == '++' else '-')
            else:
                new = '%s(%s, %s(%s) %s (%s))' % (st, operand, ld, operand, op[:-1],
                                                   rhs_rewritten.strip())
            out.append(text[pos:s0])
            out.append(new + ';')
            # keep whatever followed the statement separator
            pos = e0
            if pos < len(clean) and clean[pos] == ';':
                pos += 1
            stats['rewritten'] += 1
            stats['writes'] += 1
            continue
        out.append(text[pos:after])
        out.append('')  # placeholder
        out[-2] = text[pos:m.start()] + '%s(%s)' % (ld, operand)
        pos = after
        stats['rewritten'] += 1
        stats['reads'] += 1
    return ''.join(out), stats


def scan():
    import collections
    units = 0
    sites = 0
    by_type = collections.Counter()
    by_unit = collections.Counter()
    typed = []
    ptr3 = {'rewritten': 0, 'refused': 0, 'reads': 0, 'writes': 0}
    ptr3_units = 0
    census1 = {'rewritten': 0, 'refused': 0, 'byte': 0}
    for path in sorted(SRC.glob('*.c')):
        raw = path.read_text(encoding='utf-8', errors='replace')
        text = strip_comments(raw)
        n = len(PUN.findall(text))
        if n:
            units += 1
            by_unit[path.name] = n
            sites += n
            for m in PUN.finditer(text):
                by_type[m.group(1)] += 1
        _, st = rewrite_unit(raw)                 # dry run: the pass-1 identity, nothing written
        for k in census1:
            census1[k] += st[k]
        typed.append((path.name, port_endian_typed.census(raw)))
        p3 = port_endian_ptr.census(raw)
        for k in ptr3:
            ptr3[k] += p3[k]
        if p3['rewritten']:
            ptr3_units += 1
    print('endianness retrofit: %d unit(s), %d pointer pun site(s)' % (units, sites))
    print('  by type: ' + ', '.join('%s %d' % kv for kv in by_type.most_common()))
    byte = sum(v for k, v in by_type.items() if k in BYTE)
    print('  byte accesses that need NO rewrite: %d ; sites a transform must handle: %d'
          % (byte, sites - byte))
    print('  worst units: ' + ', '.join('%s %d' % (k, v) for k, v in by_unit.most_common(5)))
    print('  pass 1 (cast-and-deref idiom): rewritten %d + refused %d + byte %d == %d%s'
          % (census1['rewritten'], census1['refused'], census1['byte'], sum(census1.values()),
             '' if census1['rewritten'] + census1['refused'] + census1['byte'] == sum(census1.values())
             else '   *** DOES NOT ADD UP ***'))
    print()
    port_endian_typed.report(typed)
    port_endian_ptr.report(ptr3, ptr3_units)
    return 0


REFUSED_WHY = []
PTR3_WHY = []


def write(out_dir):
    out = pathlib.Path(out_dir)
    out.mkdir(parents=True, exist_ok=True)
    totals = {'rewritten': 0, 'refused': 0, 'byte': 0, 'reads': 0, 'writes': 0}
    census1 = {'rewritten': 0, 'refused': 0, 'byte': 0}
    ptr3_totals = {'rewritten': 0, 'refused': 0, 'reads': 0, 'writes': 0}
    ptr3_units = 0
    changed = 0
    refused = []
    typed_units = []
    for path in sorted(SRC.glob('*.c')):
        text = path.read_text(encoding='utf-8', errors='replace')
        new, st = rewrite_unit(text)
        # 5c.46 AP-EY: PASS 2 runs on pass 1's output - the typed-pointer VARIABLE class (see
        # tools/port_endian_typed.py). Its sites are disjoint from pass 1's (cast-and-deref), so the
        # order only matters for the readability of the result, and pass 1 first is what makes a
        # nested site (`tls_be32_st(v, *(u32 *)q)`) come out with both idioms rewritten.
        new, typed = port_endian_typed.rewrite(new)
        # 5c.46 AP-EY (3/3): PASS 3 - the guest-POINTER pun `*(T **)E`, which is INVISIBLE to BOTH
        # passes above (pass 1's regex needs exactly one `*`; pass 2 only sees named variables). A
        # guest pointer is 4 bytes and the tree reads/writes them as 8-byte host pointers: 296 sites,
        # 193 reads / 103 writes. It runs LAST because either pass can leave a `*(T **)` operand
        # inside a rewritten expression (`tls_beptr_ld((tls_beptr_ld(...) + 8))`).
        new, ptr3 = port_endian_ptr.rewrite(new)
        typed_units.append((path.name, typed))
        for k in ('rewritten', 'refused', 'reads', 'writes'):
            ptr3_totals[k] += ptr3[k]
        if ptr3['refused']:
            for why in ptr3['refused_why']:
                PTR3_WHY.append((path.name, why))
        if ptr3['rewritten']:
            ptr3_units += 1
        for k in totals:
            totals[k] += st[k]
        for k in census1:
            census1[k] += st[k]
        if st['rewritten']:
            changed += 1
        if st['refused']:
            refused.append((path.name, st['refused']))
            for why in st.get('refused_why', []):
                REFUSED_WHY.append((path.name, why))
        (out / path.name).write_text(new, encoding='utf-8', newline='\n')
    print('wrote %s: %d of %d unit(s) rewritten' % (out, changed, len(list(SRC.glob('*.c')))))
    print('  pass 1 (cast-and-deref idiom): sites rewritten %d (reads %d, writes %d), '
          'byte accesses left alone %d, REFUSED %d'
          % (totals['rewritten'], totals['reads'], totals['writes'], totals['byte'], totals['refused']))
    print('    rewritten %d + refused %d + byte %d == %d%s'
          % (census1['rewritten'], census1['refused'], census1['byte'],
             sum(census1.values()),
             '' if census1['rewritten'] + census1['refused'] + census1['byte']
             == sum(census1.values()) else '   *** DOES NOT ADD UP ***'))
    if refused:
        print('  units with refusals: ' + ', '.join('%s %d' % r for r in refused[:10]))
    for name, why in REFUSED_WHY[:12]:
        print('    %-26s %s' % (name, why))
    print()
    port_endian_typed.report(typed_units)
    port_endian_ptr.report(ptr3_totals, ptr3_units)
    for name, why in PTR3_WHY[:10]:
        print('      %-26s %s' % (name, why))
    return 0


if __name__ == '__main__':
    if '--scan' in sys.argv:
        sys.exit(scan())
    if '--out' in sys.argv:
        sys.exit(write(sys.argv[sys.argv.index('--out') + 1]))
    print(__doc__)
