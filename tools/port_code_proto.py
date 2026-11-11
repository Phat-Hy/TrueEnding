"""AP-FA: decision (c) - the guest prototypes, checked against the tree instead of assumed.

The tree's prototypes for the functions the code layer implements are `extern void f(void);` -
`tools/port_split.py` generated them from the NAME when it removed the PowerPC `asm` body, so
every argument list is gone. That is the `__fabs` shape (AP-EZ lesson (lll)): a signature the
compiler cannot check, which compiles and changes the codegen the moment a body exists.

The canonical signature lives in `port/include/tls_guest_api.h` (ONE place, force-included into
the port's own units). This tool answers the other half of the question - whether the TREE agrees
where it matters - and it does it by CENSUS, because the two halves are very different in size:

  * a `(void)` declaration in a unit that never calls the symbol is INERT: it can be neither
    checked nor broken, and rewriting it would be churn in order to say nothing;
  * a CALL SITE is where a wrong signature changes behaviour, so every call site is classified
    against the declaring unit's own prototype text;
  * a call site that passes NO arguments to a multi-argument function is a DECOMPILATION DEFECT
    (`vec3_dot() { PSVECDotProduct(); }`) and is REFUSED rather than repaired - inventing the
    arguments would be a guess wearing a repair's clothes.

The identity the tool enforces and prints:

    implemented = <N> symbol(s)
    declarations: (void) <v> inert / compatible <c> / INCOMPATIBLE <i>
    call sites:   <n> = compatible <c> + refused <r> + unclassified <u>
    defined in port/code: <N>/<N>

A symbol in the header with no definition is a header that promises something the layer does not
supply, and it fails the run.

Usage:
    python tools/port_code_proto.py            # census + identity, exit 1 on a real problem
    python tools/port_code_proto.py --all      # also list every (void) declaration unit
"""
import argparse
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
HEADER = os.path.join(ROOT, 'port', 'include', 'tls_guest_api.h')
TREE = os.path.join(ROOT, 'port', 'generated', 'c_only_be')
CODE = os.path.join(ROOT, 'port', 'code')

PROTO = re.compile(r'^(f32|f64|void|u32|s32|u8|s8)\s*(\*?)\s*([A-Za-z_]\w*)\s*\(([^;]*)\)\s*;\s*$')


def header_prototypes():
    """The canonical signatures. The header is the table: a second copy would drift.

    5c.46 AP-FG: THE RETURN TYPE MAY BE A POINTER, and this parser did not know it.
    `void *fn_80082970(void *self);` and `void *fn_8022AB18(void *ptr, u32 size, u32 arg3);` did
    not match the old pattern, whose `\\s+([A-Za-z_]\\w*)` wanted the NAME exactly where the `*`
    sits - so those two bodies were DEFINED in `port/code/dungeon.c`, compiled, linked and tested,
    and never entered this census: the identity read `22 implemented` while 24 were. AP-FB's trap
    (a) fixed the DECLARATION scanner for `extern void *f(...)` and left the HEADER parser with the
    same hole one level up. A census is a regex, and every copy of it needs its own second
    derivation; the run now reads `24 implemented`."""
    protos = []
    for line in open(HEADER, encoding='utf-8'):
        m = PROTO.match(line.strip())
        if m:
            ret = m.group(1) + (m.group(2) or '')
            name, args = m.group(3), ' '.join(m.group(4).split())
            protos.append((ret, name, args))
    return protos


def defined_symbols():
    """Which of them port/code actually defines (a definition ends in `{`, at column 0)."""
    text = ''
    for fn in sorted(os.listdir(CODE)):
        if fn.endswith('.c'):
            text += open(os.path.join(CODE, fn), encoding='utf-8', errors='replace').read() + '\n'
    found = set()
    for m in re.finditer(r'^(?:f32|f64|void|u32|s32|u8|s8)\s*\*?\s*([A-Za-z_]\w*)\s*\([^;{]*\)\s*\{',
                         text, re.M):
        found.add(m.group(1))
    return found


def norm_args(text):
    """A prototype's argument list, normalised enough to compare (`const f32* a` == `const f32 *a`)."""
    t = ' '.join(text.split())
    t = re.sub(r'\s*\*\s*', '*', t)
    t = re.sub(r'\s*,\s*', ',', t)
    return t


def arg_slots(text):
    text = text.strip()
    if not text or text == 'void':
        return 0
    depth = 0
    slots = 1
    for ch in text:
        if ch == '(':
            depth += 1
        elif ch == ')':
            depth -= 1
        elif ch == ',' and depth == 0:
            slots += 1
    return slots


def decl_in(line):
    # `extern void PSVECMag(void);` in 230 units AND `void PSVECMag(void);` (the tree's own forward
    # declaration, no `extern`) in vec.c/mtx.c - both are DECLARATIONS, not calls, and the second
    # shape is why the first version of this tool counted a declaration as an unprototyped call.
    #
    # 5c.46 AP-FB: TWO HOLES FOUND BY THE FIRST BATCH WHOSE SYMBOLS ARE NOT `(void)` SHAPED, and
    # both were silent misses (AP-EY lesson (eee): a census is a regex):
    #   * `extern void *atn_LoadHandle_getData(const void *handle);` - a POINTER return. The type
    #     group demanded `\s+` after `void`, so the `*` made the whole declaration invisible and its
    #     two call sites fell into "no visible prototype". The star is now part of the return type.
    #   * `struct atn_LoadHandle; extern void atn_LoadHandle_constructor(void*);` - TWO statements
    #     on ONE line, so the line began with `struct` and the declaration was never seen.
    #     `decl_statements` splits on `;` and each statement is tried.
    return re.match(r'^\s*(?:extern\s+)?((?:f32|f64|void|u32|s32|u8|s8)\s*\*?)\s*([A-Za-z_]\w*)'
                    r'\s*\(([^;]*)\)\s*;\s*$', line)


def decl_statements(line):
    """Every `;`-terminated statement on a line - the tree puts two declarations on one line."""
    if ';' not in line:
        return []
    return [p.strip() + ';' for p in line.split(';') if p.strip()]


def norm_ret(text):
    """A return type normalised the same way the arguments are (`void *` == `void*`)."""
    return re.sub(r'\s*\*\s*', '*', ' '.join(text.split()))


def strip_param_names(text):
    """`const f32 *a, u32 n` -> `const f32*,u32`: a parameter's NAME is not part of the prototype, and
    comparing the names is how `extern void fn_800A08E0(void*);` was called INCOMPATIBLE against
    `void fn_800A08E0(void *obj)` - the same signature, spelled without a name.
    """
    t = norm_args(text)
    if not t or t == 'void':
        return ''
    out = []
    for slot in t.split(','):
        slot = slot.strip()
        m = re.match(r'^(.*?)([A-Za-z_]\w*)$', slot)
        if m and m.group(1) and (m.group(1).rstrip().endswith('*') or
                                 re.search(r'\b(void|f32|f64|u32|s32|u8|s8|int|char|short|long|'
                                           r'BOOL|OSTime|float|double)\s*$', m.group(1))):
            slot = m.group(1).strip()
        out.append(slot)
    return ','.join(out)


def strip_comments_keep_lines(text):
    """Blank every C comment, PRESERVING the line structure, before the call census.

    MEASURED DEFECT (5c.46 AP-FL): `src/PSMTX.c:14` is `/* Function 3: PSMTXConcat
    (PSMTXConcat) */`, and the call-site scan read `PSMTXConcat (` inside that comment as a CALL
    SITE - then refused it for "the unit has no visible prototype", because the file's real
    declaration is `asm void PSMTXConcat(...)` and `asm` is not a type. The census therefore
    reported a verdict about a COMMENT: `call PSMTX.c:14  /* Function 3: PSMTXConcat (PSMTXConcat)
    */  -> REFUSED`.

    This is `tools/port_chain.py`'s AP-FD trap (g) - a census over a RAW file reads prose as code -
    one class further out: there the hole HID a definition, here it INVENTS a call site. The fix is
    the same, with one extra condition: the replacement keeps every newline, so the `file:line`
    every verdict quotes still points at the line the reader will open.

    Why a comment-blind census is the correct one: a commented-out call is not a call (it cannot be
    compiled), and a name in a doc-comment cannot be an argument-list defect.
    """
    def blank(m):
        return re.sub(r'[^\n]', ' ', m.group(0))
    text = re.sub(r'/\*.*?\*/', blank, text, flags=re.S)
    text = re.sub(r'//[^\n]*', blank, text)
    return text


def scan(params):
    rets = {name: (ret, norm_args(args)) for ret, name, args in header_prototypes()}
    names = list(rets)
    decl = {n: {'void': [], 'match': [], 'mismatch': [], 'retype': []} for n in names}
    calls = {n: [] for n in names}
    for fn in sorted(os.listdir(TREE)):
        if not fn.endswith('.c'):
            continue
        lines = strip_comments_keep_lines(
            open(os.path.join(TREE, fn), encoding='utf-8', errors='replace').read()).split('\n')
        unit_decl = {}
        for i, line in enumerate(lines, 1):
            seen = False
            for stmt in decl_statements(line):
                m = decl_in(stmt)
                if not (m and m.group(2) in rets):
                    continue
                name = m.group(2)
                seen = True
                ret = norm_ret(m.group(1))
                got = norm_args(m.group(3))
                slots = arg_slots(got)
                if got == 'void':
                    decl[name]['void'].append(fn)
                    unit_decl[name] = ('void', 0)
                elif strip_param_names(got) == strip_param_names(dict(
                        (n, a) for _, n, a in header_prototypes())[name]):
                    # the ARGUMENTS are the same prototype (`void*` vs `void *obj`). If the RETURN
                    # type is not, that is its own, named bucket: the tree declares
                    # `extern void *atn_LoadHandle_getData(const void *)` for a 4-byte guest pointer,
                    # i.e. AP-EY's pass-3 trap in a DECLARATION, and the port's `u32` is the correct
                    # side of it - so it is reported, not called incompatible.
                    if ret != norm_ret(rets[name][0]):
                        decl[name]['retype'].append((fn, ret))
                    else:
                        decl[name]['match'].append(fn)
                    unit_decl[name] = ('match', slots)
                else:
                    decl[name]['mismatch'].append((fn, got))
                    unit_decl[name] = ('mismatch', slots)
                break
            if seen:
                continue
            for name in names:
                if re.search(r'\b' + name + r'\s*\(', line):
                    inner = line[line.index(name) + len(name):]
                    inner = inner[inner.index('(') + 1:]
                    # the argument text up to the matching close paren (one line: the tree writes
                    # every call on one line)
                    depth, take = 1, []
                    for ch in inner:
                        if ch == '(':
                            depth += 1
                        elif ch == ')':
                            depth -= 1
                            if depth == 0:
                                break
                        take.append(ch)
                    calls[name].append((fn, i, line.strip(), arg_slots(''.join(take)),
                                        unit_decl.get(name)))
    return rets, decl, calls


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--all', action='store_true', help='list every inert declaration unit')
    a = ap.parse_args()

    protos = header_prototypes()
    if not protos:
        print('no prototypes found in %s - the header is the table' % HEADER)
        return 2
    rets, decl, calls = scan(protos)
    defined = defined_symbols()

    print('implemented %d symbol(s), canonical signature in port/include/tls_guest_api.h' % len(protos))
    total_calls = compat = refused = unclassified = 0
    problems = 0
    for ret, name, args in protos:
        d = decl[name]
        cs = calls[name]
        total_calls += len(cs)
        print('\n%-16s %s %s(%s)' % (name, ret, name, args))
        print('  declarations: (void) %d inert / compatible %d / INCOMPATIBLE %d / '
              'RETURN-TYPE %d' % (len(d['void']), len(d['match']), len(d['mismatch']),
                                  len(d['retype'])))
        for fn, got in d['mismatch']:
            print('    INCOMPATIBLE %s declares %s(%s)' % (fn, name, got))
            problems += 1
        for fn, got in d['retype']:
            print('    RETURN-TYPE %s declares %s %s(...) - a host pointer for a 4-byte guest '
                  'value (AP-EY pass 3 in a declaration); the port returns u32' % (fn, got, name))
        for fn, line, text, nargs, unit in cs:
            if arg_slots(args) == 0 and nargs == 0:
                # 5c.46 AP-FI: A ZERO-ARGUMENT PROTOTYPE ACCEPTS A ZERO-ARGUMENT CALL EVEN WHEN
                # THE UNIT DECLARES NOTHING AT ALL. `tools/port_split.py` removed the `asm` bodies
                # from the compiled units, so `src/OSCache.c` CALLS `DCEnable()`/`ICEnable()` and
                # `src/OSReset.c` calls `ICFlashInvalidate()` with no declaration in sight - which
                # was legal in the original TU (the definition was further down the same file) and
                # is CORRECT C for a 0-argument function. The old order tested `unit is None`
                # first and refused all three as "the unit has no visible prototype", i.e. it
                # counted three correct call sites as defects. AP-FB trap (d) said "classify by
                # SLOT COUNT, not by the declaration's spelling"; this is the case where there is
                # no declaration to spell anything at all.
                print('    call %s:%d  %s   -> compatible (0 argument(s), the prototype takes none)'
                      % (fn, line, text))
                compat += 1
            elif unit is None:
                print('    call %s:%d  %s   -> REFUSED: the unit has no visible prototype' % (fn, line, text))
                refused += 1
            elif nargs == arg_slots(args):
                print('    call %s:%d  %s   -> compatible (%d argument(s), declaration %s)'
                      % (fn, line, text, nargs, unit[0]))
                compat += 1
            else:
                print('    call %s:%d  %s   -> REFUSED: %d argument(s) for a %d-parameter signature'
                      % (fn, line, text, nargs, arg_slots(args)))
                refused += 1
        if name not in defined:
            print('    NOT DEFINED in port/code - the header promises what the layer does not supply')
            problems += 1
        if a.all and d['void']:
            print('    inert (void) declarations in: %s' % ', '.join(sorted(d['void'])))

    print('\nidentity: %d implemented = %d defined in port/code + %d not'
          % (len(protos), len(defined & set(rets)), len(protos) - len(defined & set(rets))))
    print('call sites: %d = compatible %d + refused %d + unclassified %d'
          % (total_calls, compat, refused, unclassified))
    print('incompatible declarations: %d ; header symbols without a definition: %d'
          % (problems - (len(protos) - len(defined & set(rets))), len(protos) - len(defined & set(rets))))
    return 0 if problems == 0 else 1


if __name__ == '__main__':
    sys.exit(main())
