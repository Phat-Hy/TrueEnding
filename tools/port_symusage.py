"""AP-EZ: ONE definition of "is this symbol CALLED, or only referenced?" - because two tools needed it
and the answer decides whether a symbol gets a DEFINITION or an ADDRESS.

The question is not cosmetic. `tools/port_defsym.py` must never place a CALLED symbol at an address
(a symbol map answers "where is it" for CODE too, so placing a called symbol makes the link succeed
and jump into uncompiled guest code - AP-EY's trap (ggg); its first `--map` run placed 198 of the
225 CALLED symbols and would have "fixed" the link at 38 undefined). And `tools/port_link_split.py`
prints the CODE/DATA split that prices Phase 1's remaining work.

THE BUG THIS MODULE FIXES (AP-EZ, measured): the test was `re.search(name + r'\\s*\\(', blob)` - and
a PROTOTYPE contains the same characters as a CALL. `src/OSMemory.c` carries

    extern void __OSErrorTable(void);

a wrong declaration of a DATA symbol (the real one is `OSErrorHandler __OSErrorTable[17];` in
`src/OSError.c`, 0x44 bytes at 0x807CB2B0, cross-checked against `build/symbols.map`). Both tools read
that line and classified `__OSErrorTable` as CALLED, i.e. as CODE that needs a definition - so the
identity printed `census 578 = placed 350 + CODE 225 + unresolved 3` when the truth is
`578 = placed 351 + CODE 224 + unresolved 3`, and the platform layer would have been asked to write a
function that is really 17 pointers in MEM1.

A declaration is distinguishable from a call by its STATEMENT: in a declaration the token before the
name is a type, there is no `=`/`->`/`(` before the `(`, and the statement ends at the matching `)`.
Every other shape is a call. This module implements that ONCE and both tools import it, so the next
hole cannot be fixed in one place and left in the other (AP-EY's lesson (fff): the same hole appears in
every tool that shares the regex).
"""
import re

TYPE_WORDS = {'void', 'int', 'char', 'short', 'long', 'float', 'double', 'unsigned', 'signed',
              'const', 'volatile', 'static', 'extern', 'inline', 'register', 'restrict',
              'struct', 'union', 'enum', 'typedef'}
NOT_TYPE_WORDS = {'return', 'if', 'while', 'for', 'switch', 'case', 'sizeof', 'else', 'do',
                  'goto', 'break', 'continue', 'default'}
BOUNDARY = ';{}'
# a declaration prefix contains nothing but identifiers, digits, whitespace and stars
PREFIX_OK = re.compile(r'[A-Za-z0-9_\s\*]+$')


def _matching_paren(text, open_idx):
    depth = 0
    for i in range(open_idx, len(text)):
        c = text[i]
        if c == '(':
            depth += 1
        elif c == ')':
            depth -= 1
            if depth == 0:
                return i
    return -1


def _statement_prefix(text, pos):
    """The text between `pos` and the previous statement boundary (; { }) or preprocessor line."""
    i = pos - 1
    while i >= 0:
        if text[i] in BOUNDARY:
            return text[i + 1:pos]
        if text[i] == '\n':
            j = text.rfind('\n', 0, i)
            if text[j + 1:i + 1].lstrip().startswith('#'):
                return text[j + 1:pos]
        i -= 1
    return text[:pos]


def declaration_spans(text):
    """The (start, end) offsets of every name token whose `name(` form is a DECLARATION."""
    spans = []
    for m in re.finditer(r'([A-Za-z_]\w*)\s*\(', text):
        name = m.group(1)
        pre = _statement_prefix(text, m.start()).strip()
        if not pre:
            continue                                 # the statement starts at the name -> a call
        if not PREFIX_OK.match(pre):
            continue                                 # '=', '->', '(', ',' ... -> a call
        tokens = re.findall(r'[A-Za-z_]\w*', pre)
        if not tokens:
            continue
        if any(t in NOT_TYPE_WORDS for t in tokens):
            continue
        if not any(t in TYPE_WORDS for t in tokens) and len(tokens) != 1:
            continue                                 # `a b(` with no type word is not C
        open_idx = text.index('(', m.end() - 1)
        close = _matching_paren(text, open_idx)
        if close < 0:
            continue
        j = close + 1
        while j < len(text) and text[j] in ' \t':
            j += 1
        if j < len(text) and text[j] in ';,:)':
            spans.append(m.start(1))
    return spans


class Usage:
    def __init__(self, blob):
        self.blob = blob
        self._decl = set(declaration_spans(blob))
        self.called, self.referenced, self.absent = [], [], []

    def classify(self, names):
        for n in names:
            pat = re.compile(r'\b' + re.escape(n) + r'\s*\(')
            called = any(m.start() not in self._decl for m in pat.finditer(self.blob))
            if called:
                self.called.append(n)
            elif re.search(r'\b' + re.escape(n) + r'\b', self.blob):
                self.referenced.append(n)
            else:
                self.absent.append(n)
        return self.called, self.referenced, self.absent


def classify(names, blob):
    return Usage(blob).classify(names)


def load_tree(src_dir):
    import pathlib
    return '\n'.join(p.read_text(encoding='utf-8', errors='replace')
                     for p in sorted(pathlib.Path(src_dir).glob('*.c')))
