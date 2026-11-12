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
# AP-GA: `#define <tree name> <mangled symbol>` - the transform's own renaming, which is how the
# tree's call sites and the link's symbol names came apart (see `Usage.__init__`).
DEFINE_ALIAS = re.compile(r'^[ \t]*#[ \t]*define[ \t]+([A-Za-z_]\w*)[ \t]+([A-Za-z_]\w*)[ \t]*\r?$',
                          re.MULTILINE)
# AP-GA: the DECOMP's `<name>_<ADDR>` mangling, in one place. `PlayRecordCallback_805F7050` is the
# link's symbol, `PlayRecordCallback` is the name `src/OSReset.c` and `asm_inventory.tsv` use - so
# every lookup keyed by a NAME has to try both, and the two tools that look bodies up by name
# (`port_platform.py`'s provenance split, `port_defsym.py`) now call this instead of matching the
# mangled form against a table of plain ones.
SUFFIXED_NAME = re.compile(r'^([A-Za-z_]\w*)_([0-9A-Fa-f]{8})$')


def base_name(name):
    """`PlayRecordCallback_805F7050` -> `PlayRecordCallback`; anything else unchanged."""
    m = SUFFIXED_NAME.match(name)
    return m.group(1) if m else name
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
        # AP-GI: the `bl`/`b`/`bla` target set, empty until `set_asm_text` is given the RETAIL text.
        self._bl = frozenset()
        # AP-GA: THE TREE RENAMES ITS SYMBOLS WITH `#define`, ONE LINE ABOVE THE USE. `port_split.py`
        # mangles a guest symbol whose name collides with something the host headers also declare
        # (`PlayRecordCallback` -> `PlayRecordCallback_805F7050`) and injects the alias, so the TEXT
        # says `PlayRecordCallback(0, 0);` while the LINK says `PlayRecordCallback_805F7050`. A
        # classifier that matches only the mangled name reads that CALL as ABSENT and therefore
        # places the symbol as DATA - and that is precisely what stopped the first native link
        # (AP-FZ: `relocation truncated to fit: IMAGE_REL_AMD64_REL32 against
        # PlayRecordCallback_805F7050' defined in *ABS* section`). The transformed tree carries 15
        # such aliases (all of them in OSReset.c). MEASURED: exactly ONE of the 382 placed symbols
        # is a function the tree calls, and placing it makes the linker emit a 64-bit reference to
        # guest POWERPC CODE instead of to a native body or a stub.
        self.spellings = {}
        for m in DEFINE_ALIAS.finditer(blob):
            self.spellings.setdefault(m.group(2), []).append(m.group(1))
        self.called, self.referenced, self.absent = [], [], []

    def _called(self, form):
        pat = re.compile(r'\b' + re.escape(form) + r'\s*\(')
        return any(m.start() not in self._decl for m in pat.finditer(self.blob))

    def _asm_called(self, form):
        """AP-GI: A `bl <name>` IN AN `asm` BLOCK IS A CALL, AND `_called` CANNOT SEE IT.

        The `name(` regex above only finds a call written as C. A body reached ONLY from an `asm`
        block appears in the RETAIL text as `bl fn_800A5554` - no parenthesis - so the classifier
        called it REFERENCE-ONLY and `port_defsym.py` PLACED IT AS DATA at its own address.
        MEASURED on `main`'s 20 callees: 13 were placed as data (`PROVIDE(fn_800A5554 = ...)`),
        which is AP-GA's wall one level down - in the native link a CALL to a `--defsym` absolute
        address is a REL32 that cannot reach 0x8xxxxxxx, so the link truncates instead of failing.

        This is trap (PPPP)'s shape in the CLASSIFIER: **a body can be called by an instruction and
        not by an expression**, and a name-shaped instrument that only knows C sees nothing. `b` and
        `bla` are included because a tail branch is an entry too (AP-GG's (WWWW): the retail's only
        entry to one body in this tree is a `b`).

        THE TARGETS ARE PRECOMPUTED IN ONE PASS (`set_asm_text`), not searched per name: the retail
        text is 48 MB and a per-name regex over it is minutes of work for a set membership test."""
        return form in self._bl

    def set_asm_text(self, text):
        """Build the `bl`/`b`/`bla` target set from the RETAIL text (`src/`), once."""
        self._bl = frozenset(re.findall(r'(?:^|[\s;{}])b(?:la|l)?\s+([A-Za-z_]\w*)',
                                        text, re.MULTILINE))

    def _present(self, form):
        return re.search(r'\b' + re.escape(form) + r'\b', self.blob) is not None

    def classify(self, names):
        for n in names:
            forms = [n] + self.spellings.get(n, [])   # the mangled name FIRST, then every alias
            if any(self._called(f) or self._asm_called(f) for f in forms):
                self.called.append(n)
            elif any(self._present(f) for f in forms):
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
