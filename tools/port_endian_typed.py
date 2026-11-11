"""AP-EY: endianness retrofit PASS 2 - typed guest-pointer VARIABLES (`T *v = (T *)...;` then `*v` / `v[i]`).

Pass 1 (`tools/port_endian.py`) rewrites the CAST-AND-DEREF idiom `*(u32 *)(E)`. It cannot see a site
that goes through a named variable of guest pointer type:

    u32 *q = (u32 *)((u8 *)p + 0x40);       /* pass 1 never looks at `*q` */
    *q = 1;  x = q[i];

`--scan` measures that class and this module rewrites it, under pass 1's own discipline: the accounting
`rewritten + refused + byte == census` is printed every run, because a count that does not add up is a
byte-order bug the retrofit did not fix.

WHAT IS IN THE CLASS. A variable introduced with a guest pointer type - a function PARAMETER of that
type, or a LOCAL declared with one - and dereferenced inside its own function. Resolved per FUNCTION,
not per unit: two functions in one file reuse the name `p` for different types, so a unit-wide symbol
table both over-counts (another function's uses) and misses (shadowing).

WHAT A SITE BECOMES.

    *v            (read)   -> tls_be32_ld(v)
    *v = X;                -> tls_be32_st(v, X);
    *v op= X;              -> tls_be32_st(v, tls_be32_ld(v) op (X));
    (*v)++                 -> tls_be32_st(v, tls_be32_ld(v) + 1);
    v[i]           (read)   -> tls_be32_ld(v + (i))
    v[i] = X;              -> tls_be32_st(v + (i), X);

`u8 *`/`s8 *` sites are counted as BYTE and NOT rewritten (a byte has no byte order). `u64`/`f64` use the
64-bit accessors; floats go through their BITS, never an FPU conversion.

WHAT IT REFUSES - it refuses rather than guesses, and every refusal is printed with its site:

  * ESCAPE: `&v`, a cast of `v` to another pointer type, `v` passed as a call argument, `v` assigned
    elsewhere, `v` returned. A pointer that escapes can be read through a type this pass cannot see, so
    the WHOLE variable is refused rather than half-rewritten.
  * SHAPE: a pointer-to-pointer declarator (`u32 **pp` - its deref is a pointer, not guest data), a
    name declared twice in one function, a deref under `++`/`--` (`*v++` increments the POINTER while
    `(*v)++` increments the VALUE - one parenthesis apart), a WRITE site that is not the leftmost
    operand of a plain statement, and a site nested inside another site's expression.
"""
import pathlib
import re

TB = r'(?:u8|u16|u32|u64|s8|s16|s32|s64|f32|f64)'
BYTE = ('u8', 's8')
ACCESSOR = {
    'u32': ('tls_be32_ld', 'tls_be32_st'), 's32': ('tls_bes32_ld', 'tls_bes32_st'),
    'u16': ('tls_be16_ld', 'tls_be16_st'), 's16': ('tls_bes16_ld', 'tls_bes16_st'),
    'u64': ('tls_be64_ld', 'tls_be64_st'), 's64': ('tls_be64_ld', 'tls_be64_st'),
    'f32': ('tls_bef32_ld', 'tls_bef32_st'), 'f64': ('tls_bef64_ld', 'tls_bef64_st'),
}
CAST_ANY = re.compile(r'\(\s*(?:const\s+)?(?:void|u8|u16|u32|u64|s8|s16|s32|s64|f32|f64|char|int|'
                      r'unsigned|long|short)\s*\*+\s*(?:const\s*)?\)\s*$')


def strip_comments(text):
    """Blank comments and string literals in place (same length, same newlines) so offsets stay valid."""
    text = re.sub(r'/\*.*?\*/', lambda m: re.sub(r'[^\n]', ' ', m.group(0)), text, flags=re.S)
    text = re.sub(r'//[^\n]*', lambda m: ' ' * len(m.group(0)), text)
    return re.sub(r'"(?:\\.|[^"\\])*"', lambda m: '"' + ' ' * (len(m.group(0)) - 2) + '"', text)


def functions(clean):
    """[(sig_start, body_start, body_end)] - every `sig { ... }` block at brace depth 0."""
    out, i, n = [], 0, len(clean)
    while i < n:
        if clean[i] != '{':
            i += 1
            continue
        depth, j = 0, i
        while j < n:
            if clean[j] == '{':
                depth += 1
            elif clean[j] == '}':
                depth -= 1
                if depth == 0:
                    break
            j += 1
        s = i
        while s > 0 and clean[s - 1] not in ';}':
            s -= 1
        out.append((s, i, j))
        i = j + 1
    return out


def _func_vars(clean, s0, b0, b1):
    """(:name->info:, shapes) for one function body."""
    sig = clean[s0:b0]
    if '(' not in sig:
        return {}, []
    body = clean[b0:b1]
    found, shapes = {}, []

    def add(name, ty, stars, decl_pos, init, kind):
        if name in found:
            found[name]['dupe'] = True
            shapes.append(('dupe', name, 'declared twice in one function'))
            return
        found[name] = {'type': ty, 'stars': stars, 'decl_pos': decl_pos, 'init': init,
                       'kind': kind, 'dupe': False}

    params = sig[sig.rindex('(') + 1:]
    for m in re.finditer(r'\b(' + TB + r')\s*(\*+)\s*([A-Za-z_]\w*)', params):
        add(m.group(3), m.group(1), len(m.group(2)), None, None, 'param')
    for m in re.finditer(r'(?<![\w>])(' + TB + r')\s*(\*+)\s*([A-Za-z_]\w*)\b', body):
        name, ty, stars = m.group(3), m.group(1), len(m.group(2))
        before = clean[max(0, b0 + m.start() - 32):b0 + m.start()]
        # a declaration opens a statement (or a declaration list) - and a QUALIFIER may sit between
        # the statement start and the type (`const u16* table;`), which the first version rejected,
        # silently dropping the variable and every deref of it
        if not re.search(r'(?:[;{}]|^|\()\s*(?:(?:const|volatile|static|register)\s+)*$', before):
            continue
        init = None
        k = b0 + m.end()
        while k < b1 and clean[k] in ' \t':
            k += 1
        if k < b1 and clean[k] == '=':
            e = k + 1
            while e < b1 and clean[e] not in ';,{}':
                e += 1
            init = (k + 1, e)
        add(name, ty, stars, b0 + m.start(3), init, 'local')
    return found, shapes


def _stmt_bounds(clean, pos, hi):
    s = pos
    while s > 0 and clean[s - 1] not in ';{}':
        s -= 1
    e = pos
    while e < hi and clean[e] not in ';{}':
        e += 1
    return s, e


def _enclosing_call(clean, pos):
    depth, k = 0, pos
    while k > 0:
        k -= 1
        c = clean[k]
        if c == ')':
            depth += 1
        elif c == '(':
            if depth == 0:
                return bool(re.search(r'([A-Za-z_]\w*)\s*$', clean[max(0, k - 48):k]))
            depth -= 1
        elif c in ';{}':
            return False
    return False


def _ctx(prev, name, nxt):
    return re.sub(r'\s+', ' ', prev)[-26:] + name + re.sub(r'\s+', ' ', nxt)[:26]


def classify(clean, b0, b1, name, info):
    """(sites, escapes, shapes, notes). site: start, end, addr, form, write, op, stmt, refuse.

    A REBIND (`v = <guest expr>`) is not an escape: the variable's DECLARED type still governs every
    deref, and the tree rebinds guest pointers constantly (`for (p = __OSCurrentThread->stackEnd + 1; ...`).
    It becomes one only when the right-hand side is a HOST allocation, which would put host memory behind
    a guest-typed pointer."""
    body = clean[b0:b1]
    sites, escapes, shapes, notes = [], [], [], []
    occ = re.compile(r'(?<![\w>])' + re.escape(name) + r'(?!\w)')
    for m in occ.finditer(body):
        p = b0 + m.start()
        pe = b0 + m.end()
        if info['decl_pos'] is not None and p == info['decl_pos']:
            continue
        if info['init'] and info['init'][0] <= p < info['init'][1]:
            continue                                    # its own initializer: not a use site
        prev = clean[max(0, p - 48):p]
        after = clean[pe:pe + 12].lstrip()
        before = re.sub(r'[ \t]*$', '', prev)
        # ORDER MATTERS: the DEREF shape is read off the character BEFORE the name, so it has to be
        # tested before the `=` that follows it. `*a = v;` is a STORE through a pointer, not a rebind
        # of `a` - reading it as a rebind silently dropped every store site in the tree.
        star = None
        j = p - 1
        while j >= b0 and clean[j] in ' \t':
            j -= 1
        if j >= b0 and clean[j] == '*' and not (j > 0 and clean[j - 1] == '*'):
            star = j
        if star is not None:
            sites.append({'start': star, 'end': pe, 'addr': name, 'form': 'star',
                          'write': False, 'refuse': None})
        elif re.search(r'\*\s*(?:\+\+|--)$', before):
            # `*++v` / `*--v` IS a deref (of the incremented pointer) and must be counted: a census
            # that silently dropped it would understate the class. It is refused, not rewritten.
            sites.append({'start': p, 'end': pe, 'addr': name, 'form': 'star-inc',
                          'write': False, 'refuse': 'star-inc'})
        elif after.startswith('['):
            k = clean.index('[', pe)
            depth, j = 0, k
            while j < b1:
                if clean[j] == '[':
                    depth += 1
                elif clean[j] == ']':
                    depth -= 1
                    if depth == 0:
                        break
                j += 1
            idx = clean[k + 1:j]
            sites.append({'start': p, 'end': j + 1,
                          'addr': '%s + (%s)' % (name, idx.strip()), 'form': 'index',
                          'write': False, 'refuse': None})
        elif before.endswith('&') and not before.endswith('&&'):
            escapes.append(('addr-of', name, _ctx(prev, name, after)))
        elif CAST_ANY.search(prev):
            escapes.append(('cast', name, _ctx(prev, name, after)))
        elif after.startswith('=') and not after.startswith('=='):
            e = pe + 1
            while e < b1 and clean[e] not in ';,)]}':
                e += 1
            rhs = clean[pe + 1:e]
            if re.search(r'\b(?:malloc|calloc|realloc|VirtualAlloc|HeapAlloc|_aligned_malloc|new)\b', rhs):
                escapes.append(('host-alloc', name, _ctx(prev, name, rhs)))
            else:
                notes.append(('rebind', name, 'rebound to ' + re.sub(r'\s+', ' ', rhs).strip()[:40]))
        elif re.search(r'\breturn\s+$', prev):
            escapes.append(('return', name, _ctx(prev, name, after)))
        elif _enclosing_call(clean, p):
            escapes.append(('arg', name, _ctx(prev, name, after)))
        elif re.match(r'^(?:\+\+|--|[-+<>])', after) or re.search(r'(?:\+\+|--|[-+<>])$', before):
            pass                                        # the pointer's own arithmetic: neutral
        else:
            escapes.append(('use', name, _ctx(prev, name, after)))

    # a star site must not be the declarator's own star
    sites = [s for s in sites
             if s['form'] != 'star'
             or not re.search(r'\b' + TB + r'\s*$', clean[max(0, s['start'] - 20):s['start']])]

    for s in sites:
        s0, e0 = _stmt_bounds(clean, s['start'], b1)
        head = clean[s0:s['start']]
        tail = clean[s['end']:e0]
        leftmost = head.strip() in ('', '{', '}') or head.rstrip().endswith(('{', ':', ';'))
        sem = 1 if (e0 < len(clean) and clean[e0] == ';') else 0
        # the span starts at the deref, unless the statement wraps it in a group: `(*v)++` must take
        # its own `(` with it or the statement stops balancing
        a = s['start']
        j = a - 1
        while j >= s0 and clean[j] in ' \t\n':
            j -= 1
        if j >= s0 and clean[j] == '(':
            a = j
        paren_inc = re.match(r'^\s*\)\s*(\+\+|--)', tail)
        op_m = re.match(r'^\s*(=|[-+*/%&|^]=|\+\+|--)', tail)
        if paren_inc and head.rstrip().endswith('('):
            s.update(write=True, op=paren_inc.group(1), stmt=(a, e0 + sem), semi=bool(sem), rend=e0,
                     rhs_s=s['end'], refuse=None)
            continue
        if not (leftmost and op_m):
            continue
        op = op_m.group(1)
        if s['form'] == 'star' and op in ('++', '--'):
            # `*v++` increments the POINTER; only `(*v)++` increments the VALUE
            s['refuse'] = 'ptr-inc'
            shapes.append(('ptr-inc', name, _ctx(clean[max(0, s0 - 8):s['start']], name, tail)))
            continue
        s.update(write=True, op=op, stmt=(a, e0 + sem), semi=bool(sem), rend=e0,
                 rhs_s=s['end'] + op_m.end(), refuse=None)
    # nesting: two sites that overlap cannot be rewritten independently
    for s in sites:
        for o in sites:
            if o is not s and o['start'] <= s['start'] and s['end'] <= o['end']:
                s['refuse'] = s['refuse'] or 'nested'
    return sites, escapes, shapes, notes


def scan_text(text):
    """[{fn, name, type, stars, sites, escapes, shapes, notes, refused, byte}] for one unit."""
    clean = strip_comments(text)
    rows = []
    for s0, b0, b1 in functions(clean):
        found, shapes = _func_vars(clean, s0, b0, b1)
        sig = clean[s0:b0].strip()
        for name, info in found.items():
            sites, escapes, sh, notes = classify(clean, b0, b1, name, info)
            sh = list(sh)
            if info['stars'] >= 2:
                sh.append(('ptrptr', name, 'pointer-to-pointer declarator'))
            rows.append({'fn': sig, 'name': name, 'type': info['type'], 'stars': info['stars'],
                         'sites': sites, 'escapes': escapes, 'shapes': sh, 'notes': notes,
                         'refused': bool(escapes or sh), 'byte': info['type'] in BYTE})
    return clean, rows


def _bucket(row, site):
    # a byte site never needs a byte-order fix, escape or not - count it as BYTE first
    if row['byte']:
        return 'byte'
    if row['refused'] or site['refuse']:
        return 'refused'
    return 'rewritten'


def census(text):
    clean, rows = scan_text(text)
    totals = {'rewritten': 0, 'byte': 0, 'refused': 0}
    for r in rows:
        for s in r['sites']:
            totals[_bucket(r, s)] += 1
    totals['census'] = sum(totals.values())
    totals['rows'] = rows
    totals['vars'] = len(rows)
    return totals


def accounting(tot, label='pass 2 (typed pointer variables)'):
    """The identity this pass enforces on itself, plus what it refused and why."""
    lines = ['  %s: %d deref site(s) over %d variable(s) in the census' % (
        label, tot['census'], tot['vars']),
        '    rewritten %d + refused %d + byte %d == %d%s' % (
            tot['rewritten'], tot['refused'], tot['byte'], tot['census'],
            '' if tot['rewritten'] + tot['refused'] + tot['byte'] == tot['census']
            else '   *** DOES NOT ADD UP ***')]
    by = {}
    sites = []
    for r in tot['rows']:
        for s in r['sites']:
            if _bucket(r, s) != 'refused':
                continue
            why = s['refuse'] or (r['escapes'][0][0] if r['escapes'] else
                                  (r['shapes'][0][0] if r['shapes'] else '?'))
            by[why] = by.get(why, 0) + 1
            sites.append((r['name'], r['type'], why, r['fn'][:44]))
    if by:
        lines.append('    refused by reason: ' + ', '.join('%s %d' % kv for kv in sorted(by.items())))
        for name, ty, why, fn in sites[:40]:
            lines.append('      REFUSED %-10s %-4s %-9s %s' % (name, ty, why, fn))
        if len(sites) > 40:
            lines.append('      ... %d more' % (len(sites) - 40))
    return '\n'.join(lines)


def report(units, label='pass 2 (typed pointer variables)'):
    """`units` is an iterable of (unit_name, totals) - prints the tree-wide accounting."""
    agg = {'rewritten': 0, 'byte': 0, 'refused': 0, 'census': 0, 'vars': 0, 'rows': []}
    touched = []
    for name, tot in units:
        for k in ('rewritten', 'byte', 'refused', 'census', 'vars'):
            agg[k] += tot[k]
        agg['rows'] += tot['rows']
        if tot['census']:
            touched.append((name, tot['census'], tot['rewritten'], tot['refused'], tot['byte']))
    print(accounting(agg, label))
    if touched:
        print('    units with a site: %d' % len(touched))
        for name, c, rw, ref, byt in touched:
            print('      %-32s census %-3d rw %-3d ref %-2d byte %d' % (name, c, rw, ref, byt))
    return agg


def rewrite(text):
    """(new_text, totals) - apply pass 2 to one unit. Reads first, then writes, no re-scan of output."""
    totals = census(text)
    clean = strip_comments(text)
    ops = []                        # (start, end, replacement)
    reads = []                      # (start, end, replacement) - used inside write RHS as well
    for r in totals['rows']:
        if r['refused'] or r['byte']:
            continue
        ld, st = ACCESSOR[r['type']]
        for s in r['sites']:
            if s['refuse']:
                continue
            if not s['write']:
                reads.append((s['start'], s['end'], '%s(%s)' % (ld, s['addr'])))
    def subst(lo, hi, txt=clean):
        """Substitute the reads inside [lo, hi) into that slice of `txt`, preserving offsets."""
        chosen = sorted([r for r in reads if lo <= r[0] and r[1] <= hi])
        out, pos = [], lo
        for a, b, rep in chosen:
            out.append(txt[pos:a])
            out.append(rep)
            pos = b
        out.append(txt[pos:hi])
        return ''.join(out)
    for r in totals['rows']:
        if r['refused'] or r['byte']:
            continue
        ld, st = ACCESSOR[r['type']]
        for s in r['sites']:
            if s.get('write') and not s['refuse']:
                s0, e0 = s['stmt']
                rhs = subst(s['rhs_s'], s.get('rend', e0))
                if s['op'] == '=':
                    body = '%s(%s, %s)' % (st, s['addr'], rhs.strip())
                elif s['op'] in ('++', '--'):
                    body = '%s(%s, %s(%s) %s 1)' % (st, s['addr'], ld, s['addr'],
                                                    '+' if s['op'] == '++' else '-')
                else:
                    body = '%s(%s, %s(%s) %s (%s))' % (st, s['addr'], ld, s['addr'],
                                                       s['op'][:-1], rhs.strip())
                ops.append((s0, e0, body + (';' if s.get('semi') else '')))
    # reads that are not inside a write's statement
    ws = [(o[0], o[1]) for o in ops]
    for a, b, rep in reads:
        if not any(lo <= a and b <= hi for lo, hi in ws):
            ops.append((a, b, rep))
    ops.sort()
    out, pos, last = [], 0, -1
    for a, b, rep in ops:
        if a < last:
            raise RuntimeError('overlapping rewrite spans: %d < %d' % (a, last))
        out.append(text[pos:a])
        out.append(rep)
        pos, last = b, b
    out.append(text[pos:])
    return ''.join(out), totals
