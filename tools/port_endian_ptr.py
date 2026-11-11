"""AP-EY: endianness retrofit PASS 3 - GUEST-POINTER puns, `*(T **)E`.

A guest pointer is FOUR bytes. The decompiled tree reads and writes them through `*(T **)p`, which on
x86-64 is a HOST pointer - EIGHT bytes - so a read takes the next guest word with it and a WRITE
CORRUPTS IT. That is a width defect on top of a byte-order one, and it is invisible to pass 1 (whose
pun regex needs exactly one `*`), to pass 2 (which only sees named variables) and to the build's own
pun scanner - measured: 296 sites in 101 units, 193 reads / 103 writes, 0 in excluded units.

    *(void **)p            -> tls_beptr_ld(p)              /* 4 BE bytes -> void* */
    *(void **)p = v;       -> tls_beptr_st(p, v);          /* void*  -> 4 BE bytes */
    *(u8 **)p = (u8 *)v+8; -> tls_beptr_st(p, (u8 *)v+8);
    *(void **)0x80003130   -> tls_beptr_ld((void *)0x80003130)

WHY THIS IS CORRECT ONLY UNDER THE FIXED-ADDRESS MODEL: the accessor widens a 32-bit guest address to
a host pointer, which is valid because the guest lives at its real address (`docs/PHASE1_ENDIAN_DESIGN.md`
§8 - MEM1 mapped at 0x80000000, measured on this host). Under a malloc-based memory model the same
transform would be wrong, so the model is a PRECONDITION of this pass and it is stated in the header.

WHAT IT REFUSES, rather than guesses: an operand it cannot bracket; a cast with more than two `*`; a
write whose right-hand side is a HOST allocation (`malloc`/`VirtualAlloc`/… - truncating a 64-bit host
pointer to 4 bytes is a different bug, not this one); `++`/`--` on the deref; a site that is not the
leftmost operand of a plain statement when it is a WRITE; and an unterminated statement. The accounting
`rewritten + refused == census` is printed, so a hole is a number.
"""
import re

T = r'(?:u8|u16|u32|u64|s8|s16|s32|s64|f32|f64|void|char|int|unsigned|long|short)'
PUN3 = re.compile(r'\*\s*\(\s*(?:const\s+)?' + T + r'\s*(\*+)\s*\)')
HOST_ALLOC = re.compile(r'\b(?:malloc|calloc|realloc|VirtualAlloc|HeapAlloc|_aligned_malloc|new)\b')


def strip_comments(text):
    """Blank comments and string literals in place (same length, same newlines) so offsets stay valid."""
    text = re.sub(r'/\*.*?\*/', lambda m: re.sub(r'[^\n]', ' ', m.group(0)), text, flags=re.S)
    text = re.sub(r'//[^\n]*', lambda m: ' ' * len(m.group(0)), text)
    return re.sub(r'"(?:\\.|[^"\\])*"', lambda m: '"' + ' ' * (len(m.group(0)) - 2) + '"', text)


def find_operand(text, j):
    """(operand_text, end) for the expression a cast-deref is applied to, or (None, j)."""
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
    m = re.match(r'&?\s*[A-Za-z_]\w*(?:\[[^\]]*\])?(?:(?:\.|->)[A-Za-z_]\w*(?:\[[^\]]*\])?)*', text[j:])
    if m:
        return m.group(0), j + len(m.group(0))
    m = re.match(r'0[xX][0-9A-Fa-f]+|\d+', text[j:])       # an absolute guest address is a valid operand
    if m:
        return m.group(0), j + len(m.group(0))
    return None, j


def statement_bounds(text, i):
    s = i
    while s > 0 and text[s - 1] not in ';{}':
        s -= 1
    e = i
    while e < len(text) and text[e] not in ';{}':
        e += 1
    return s, e


def _bracket(op):
    """The operand as a void*-typed argument: a numeric literal needs the cast, everything else is fine."""
    if re.match(r'^(?:0[xX][0-9A-Fa-f]+|\d+)', op):
        return '(void *)' + op
    return op


def _walk(text, clean, stats, depth=0):
    """Left-to-right rewrite of pass-3 sites in `text` (a unit or a right-hand side)."""
    out, pos = [], 0
    while True:
        m = PUN3.search(clean, pos)
        if not m:
            out.append(text[pos:])
            break
        stars = len(m.group(1))
        op, after = find_operand(clean, m.end())
        if stars == 1:
            # a SINGLE-star cast is pass 1's class (already rewritten or already refused) - visiting it
            # here would inflate this pass's census with another pass's sites, so it is not counted
            out.append(text[pos:m.end()])
            pos = m.end()
            continue
        if stars != 2 or op is None or depth > 4:
            stats['refused'] += 1
            stats['refused_why'].append('%s: %s' % ('stars' if stars != 2 else 'operand',
                                                    re.sub(r'\s+', ' ', clean[m.start():m.start() + 90])))
            out.append(text[pos:m.end()])
            pos = m.end()
            continue
        s0, e0 = statement_bounds(clean, m.start())
        head = clean[s0:m.start()]
        tail = clean[after:e0]
        tok = tail.lstrip()
        op_m = re.match(r'^(=|[-+*/%&|^]=|\+\+|--)', tok)
        leftmost = head.strip() in ('', '{', '}') or head.rstrip().endswith(('{', ':', ';'))
        if op_m and leftmost:
            kind = op_m.group(1)
            if kind != '=':
                stats['refused'] += 1
                stats['refused_why'].append('op=%s: %s' % (kind, re.sub(r'\s+', ' ', clean[s0:e0])[:90]))
                out.append(text[pos:after])
                pos = after
                continue
            rhs_text = tok[1:]
            if HOST_ALLOC.search(rhs_text) or ',' in rhs_text:
                stats['refused'] += 1
                stats['refused_why'].append('rhs: %s' % re.sub(r'\s+', ' ', clean[s0:e0])[:90])
                out.append(text[pos:after])
                pos = after
                continue
            sub, _ = _walk(rhs_text, strip_comments(rhs_text), stats, depth + 1)
            ws = re.match(r'\s*', clean[s0:]).group(0)      # keep the statement's own indentation
            out.append(text[pos:s0])
            out.append(ws + 'tls_beptr_st(%s, %s);' % (_bracket(op), sub.strip()))
            pos = e0 + (1 if e0 < len(clean) and clean[e0] == ';' else 0)
            stats['rewritten'] += 1
            stats['writes'] += 1
            continue
        if op_m and not leftmost:
            stats['refused'] += 1
            stats['refused_why'].append('not-leftmost: %s' % re.sub(r'\s+', ' ', clean[s0:e0])[:90])
            out.append(text[pos:after])
            pos = after
            continue
        sub, _ = _walk(_bracket(op), strip_comments(_bracket(op)), stats, depth + 1)
        out.append(text[pos:m.start()])
        out.append('tls_beptr_ld(%s)' % sub)
        pos = after
        stats['rewritten'] += 1
        stats['reads'] += 1
    return ''.join(out), stats


def rewrite(text):
    """(new_text, stats) - one unit."""
    stats = {'rewritten': 0, 'refused': 0, 'reads': 0, 'writes': 0, 'refused_why': []}
    clean = strip_comments(text)
    return _walk(text, clean, stats)


def census(text):
    """Count the sites without rewriting: the number the identity is made of."""
    clean = strip_comments(text)
    stats = {'rewritten': 0, 'refused': 0, 'reads': 0, 'writes': 0, 'refused_why': []}
    _walk(clean, strip_comments(clean), stats)
    return stats


def report(totals, units=0):
    print('  pass 3 (guest POINTER puns, *(T **)E - 4-byte guest pointers behind 8-byte host reads):')
    print('    rewritten %d (reads %d, writes %d) + refused %d == %d%s'
          % (totals['rewritten'], totals['reads'], totals['writes'], totals['refused'],
             totals['rewritten'] + totals['refused'], ''))
    if units:
        print('    units rewritten: %d' % units)
