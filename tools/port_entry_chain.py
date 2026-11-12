"""5c.46 AP-GB: THE ENTRY CHAIN, PRICED - what "start the guest" is, in bytes and provenance.

    python tools/port_entry_chain.py [--start 0x80004050] [--depth 3]

WHY THIS EXISTS. `tools/port_code_price.py` ranks the bodies the LINK leaves undefined, and
`tools/port_chain.py` prices the closure of a body chosen from that list. **BOTH START FROM A CALL, and
the guest's entry is not reached by a call**: the retail boot vector at 0x80004050 is entered by the
hardware. Everything below it is reached through `bl`s in `asm` bodies that `port_split.py` REMOVED from
the transformed tree, so a body on the entry chain can be invisible to every link-based tool and still
be the whole of "the game starts".

This tool walks the RETAIL instruction stream from the entry, follows every `bl`, and prices each body
by PROVENANCE - `C in the tree` (compiled and callable), `ASM in src/` (a transliteration the port has
not done), `EXCLUDED unit` (the platform layer owns it), or `NO BODY ON DISK` (retail only) - and then
by LINK STATE: `gap` (in the 165, i.e. stubbed and HALTS), `native` (defined in build/native.exe),
`INVISIBLE` (neither: no gap list, price list or closure can ever name it).

TWO NAME TRAPS IT HAD TO FIX, BOTH MEASURED ON ITS FIRST TWO RUNS (trap (IIII) again):

  * **THE PROBE'S OWN `main` IS NOT THE GUEST'S.** `build/native.exe` defines a symbol called `main` -
    the generated one - so a name test reported the guest's `main` at 0x80479A18 as "native". A name is
    not an identity; the names the probe generates are listed in PROBE_OWN and excluded.
  * **A C BODY IN AN EXCLUDED UNIT IS NOT COMPILED.** `src/OSAlarm.c`, `src/OSContext.c` and
    `src/OSError.c` have C bodies and are in `port/exclude.txt`: their text exists in the transformed
    tree and never reaches an object. Exclusion is checked BEFORE the C/asm distinction.

WHAT IT MEASURED (AP-GB, the run this file must not drift from):

    the chain is 5 bodies deep to the game's entry, and the LARGEST BODY IN IT IS `main` ITSELF
    (0x80479A18, 1 160 B, 318 lines of `asm` at src/game_event_cutscene_actor.c:463) - which is in
    NEITHER the 164 nor the price list, because nothing compiled calls it and nothing defines it.

So "start the guest" is a BOUNDED transliteration of the bodies this prints, not an unknown: the asm
above `main` is what has to exist first, and 318 lines of its specification are already on disk.
"""
import argparse
import collections
import os
import re
import glob
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import port_retail            # AP-FE: the symbol map and the chunks' per-instruction rendering

# THE CHUNKS ARE READ ONCE. `port_retail.instruction_stream` re-reads every chunk file per call, which
# is right for ONE body and 283 s for a 40-body walk (measured: the first version of this tool). The
# renderer's C is ~400 files; caching their text turns the walk into a single pass.
_CHUNKS = None


def stream_for(lo, size):
    global _CHUNKS
    if _CHUNKS is None:
        _CHUNKS = {}
        for path in sorted(glob.glob(os.path.join(ROOT, 'build', 'recomp', 'generated', 'chunks',
                                                  '*.c'))):
            _CHUNKS[path] = open(path, encoding='utf-8', errors='replace').read()
    hi = lo + size
    for path, text in _CHUNKS.items():
        if ('%08X:' % lo) not in text:
            continue
        found = []
        for line in text.split('\n'):
            m = re.match(r'\s*//\s*([0-9A-Fa-f]{8}):\s*(.*)$', line)
            if not m:
                continue
            a = int(m.group(1), 16)
            if lo <= a < hi:
                found.append((a, m.group(2).strip()))
        if found:
            return path, found
    return None, []

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MAP = os.path.join(ROOT, 'build', 'symbols.map')
INV = os.path.join(ROOT, 'port', 'generated', 'asm_inventory.tsv')
EXCLUDE = os.path.join(ROOT, 'port', 'exclude.txt')
TREE = os.path.join(ROOT, 'port', 'generated', 'c_only_be')
GAP = os.path.join(ROOT, 'build', 'link_undefined_platform.txt')
IMAGE = os.path.join(ROOT, 'build', 'native.exe')
NM = os.path.join(ROOT, 'tools', 'w64devkit', 'bin', 'nm.exe')
SUFFIX = re.compile(r'^([A-Za-z_]\w*)_([0-9A-Fa-f]{8})$')
# names tools/port_native_link.py GENERATES: a match against one of these is the probe, not the guest.
PROBE_OWN = {'main', 'native_guest_entry', 'g_native_stub_hits', 'g_native_stub_total'}


def symbol_sizes():
    """addr -> (name, size). `build/symbols.map` is `addr size name` - THREE fields (AP-FC trap (c))."""
    out = {}
    for line in open(MAP, encoding='utf-8', errors='replace'):
        f = line.split()
        if len(f) != 3:
            continue
        try:
            out[int(f[0], 16)] = (f[2], int(f[1], 16))
        except ValueError:
            continue
    return out


# AP-GE (BATCH 29): THE DOL's `.ctors` SECTION - data2, 0x8072D2A0..0x8072D440 (416 bytes), and its
# own file offset in `orig/main.dol` (the DOL's section table is the authority: text1 ENDS at
# 0x8072D2A0 and data2 begins there, so the table is immediately above 7.2 MB of code).
CTORS = 0x8072D2A0
CTORS_FILE_OFF = 0x7293A0
CTORS_WORDS = 104


def ctor_census():
    """The `.ctors` pointer list, big-endian, out of the RETAIL image; stops at the first NULL.

    A table walk is not a call graph: these 101 addresses are function pointers STORED IN DATA, so
    no `bl` in the image names them (`grep` over the 7.2 MB of text finds zero references to any of
    them) and every call-based instrument in this project is blind to them by construction.
    """
    dol = os.path.join(ROOT, 'orig', 'main.dol')
    if not os.path.exists(dol):
        return []
    raw = open(dol, 'rb').read()
    out = []
    for i in range(CTORS_WORDS):
        off = CTORS_FILE_OFF + 4 * i
        if off + 4 > len(raw):
            break
        v = (raw[off] << 24) | (raw[off + 1] << 16) | (raw[off + 2] << 8) | raw[off + 3]
        if v == 0:
            break
        out.append(v)
    return out


def read_inventory():
    """name -> unit, from `port/generated/asm_inventory.tsv` (`unit name offset size ...`)."""
    inv = {}
    if os.path.exists(INV):
        for line in open(INV, encoding='utf-8'):
            f = line.split('\t')
            if len(f) >= 2 and f[1] != 'name':
                inv.setdefault(f[1], f[0])
    return inv


def read_excluded():
    ex = set()
    if os.path.exists(EXCLUDE):
        for line in open(EXCLUDE, encoding='utf-8'):
            line = line.split('#', 1)[0].strip()
            if line:
                ex.add(line)
    return ex


def image_symbols():
    """The symbols build/native.exe DEFINES - the platform layer, the tree, and the stubs."""
    out = set()
    if not (os.path.exists(IMAGE) and os.path.exists(NM)):
        return out
    r = subprocess.run([NM, '--defined-only', IMAGE], capture_output=True, text=True)
    for line in (r.stdout or '').splitlines():
        f = line.split()
        if len(f) == 3 and f[1] in 'TtWw':
            out.add(f[2])
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--start', default='0x80004050')
    # depth 1 = the entry and its direct callees (the actionable chain). Deeper depths reach
    # the WHOLE GAME: the entry calls main, and main calls the engine - measured, depth 3 is 300+
    # bodies. That fan-out IS the finding; it is not a list to print.
    ap.add_argument('--depth', type=int, default=1)
    ap.add_argument('--limit', type=int, default=60)
    a = ap.parse_args()
    syms = symbol_sizes()
    inv = read_inventory()
    excluded = read_excluded()
    units = sorted(f for f in os.listdir(TREE) if f.endswith('.c'))
    texts = {u: open(os.path.join(TREE, u), encoding='utf-8', errors='replace').read() for u in units}
    gap = set()
    if os.path.exists(GAP):
        gap = {l.strip() for l in open(GAP, encoding='utf-8') if l.strip()}
    image = image_symbols()
    print('entry chain from %s - symbols.map %d entries, inventory %d bodies, %d transformed units'
          % (a.start, len(syms), len(inv), len(units)))
    print('the link\'s gap list: %d name(s); build/native.exe defines %d symbol(s)'
          % (len(gap), len(image)))

    def forms_of(name):
        m = SUFFIX.match(name)
        return [name] + ([m.group(1)] if m else [])

    # ONE INDEX OVER THE 998 TRANSFORMED UNITS, not a scan per body. The first version searched every
    # unit's text for every body and took minutes (998 file reads x 40 bodies); the definitions are
    # indexed once instead, which is the difference between a tool used and a tool avoided.
    DEF = re.compile(r'(?m)^[ \t]*(asm[ \t]+)?[A-Za-z_][\w \t\*]*?\b([A-Za-z_]\w*)[ \t]*'
                     r'\([^;{]*\)[ \t]*\{')
    defs = {}
    for u in units:
        for m in DEF.finditer(texts[u]):
            defs.setdefault(m.group(2), (u, bool(m.group(1))))

    def unit_and_state(name):
        forms = forms_of(name)
        unit = next((inv[f] for f in forms if f in inv), None)
        at = next((defs[f] for f in forms if f in defs), None)
        if unit is None and at is not None:
            unit = at[0]
        if unit is None:
            return '-', 'NO BODY ON DISK'
        if unit in excluded:
            # A C BODY IN AN EXCLUDED UNIT IS NOT COMPILED (src/OSAlarm.c, src/OSContext.c,
            # src/OSError.c): the text exists in the transformed tree and never reaches an object.
            return unit, 'EXCLUDED unit (platform)'
        if any(f in inv for f in forms) or (at is not None and at[1]):
            return unit, 'ASM in src/'
        return unit, 'C in the tree'

    start = int(a.start, 16)
    rows, seen = [], set()
    queue = collections.deque([(start, 0)])
    while queue:
        addr, depth = queue.popleft()
        if addr in seen or depth > a.depth or not (0x80000000 <= addr < 0x81800000):
            continue
        seen.add(addr)
        name, size = syms.get(addr, ('fn_%08X' % addr, 0))
        path, stream = stream_for(addr, max(size, 4))
        if not stream:
            rows.append((addr, 0, 'NOT RENDERED', name, '-', '-'))
            continue
        unit, state = unit_and_state(name)
        forms = forms_of(name)
        # THE GAP AND THE IMAGE USE THE LINK'S NAMES (`<name>_<ADDR>`); symbols.map uses the decomp's.
        # Measured: `PlayRecordCallback` at 0x805F7050 is `PlayRecordCallback_805F7050` to the linker,
        # so a check that tests only the map's spelling reports a body that IS in the gap as invisible.
        forms += ['%s_%08X' % (f, addr) for f in list(forms)]
        if any(f in gap for f in forms):
            link = 'gap (stub HALTS)'
        elif name in PROBE_OWN:
            link = 'INVISIBLE (probe\'s name)'
        elif any(f in image for f in forms):
            link = 'native'
        else:
            link = 'INVISIBLE'
        rows.append((addr, size, state, name, unit, link))
        for iaddr, text in stream:
            m = re.match(r'bl\s+0x([0-9A-Fa-f]{8})', text)
            if m:
                queue.append((int(m.group(1), 16), depth + 1))

    print('')
    print('%-10s %6s  %-24s %-32s %-27s %s'
          % ('address', 'bytes', 'provenance', 'body', 'unit', 'link'))
    for i, (addr, size, state, name, unit, link) in enumerate(rows):
        if i >= a.limit:
            print('  ... and %d more body/ies (--limit)' % (len(rows) - a.limit))
            break
        print('0x%08X %6d  %-24s %-32s %-27s %s' % (addr, size, state, name, unit, link))
    by = collections.Counter(r[2] for r in rows)
    bytes_by = collections.Counter()
    for r in rows:
        bytes_by[r[2]] += r[1]
    print('')
    print('bodies: %d' % len(rows))
    for state in sorted(by):
        print('  %-24s %2d body/ies %6d byte(s)' % (state, by[state], bytes_by[state]))
    for want in ('ASM in src/', 'NO BODY ON DISK', 'EXCLUDED unit (platform)'):
        sel = [r for r in rows if r[2] == want]
        if not sel:
            continue
        print('  %s - the transliteration this chain still owes:' % want)
        for r in sel:
            print('    %-32s 0x%08X %6d B  %-27s %s' % (r[3], r[0], r[1], r[4], r[5]))
    c_tree = [r for r in rows if r[2] == 'C in the tree']
    print('  C bodies already in the tree: %d (%s)'
          % (len(c_tree), ', '.join(r[3] for r in c_tree[:8]) + (' ...' if len(c_tree) > 8 else '')))

    # =========================================================================================
    # AP-GE (BATCH 29): THE CHAIN'S SECOND HALF - THE `.ctors` TABLE, WHICH IS NOT A CHAIN.
    #
    # The walk above follows `bl`, which is the right instrument for a call graph. The guest's
    # C-runtime start-up is NOT one: `__init_cpp` (retail 0x805F88E0, 72 B) computes `_ctors` from a
    # `lis`/`addi` pair and calls every non-zero word in the table. **101 function POINTERS live in
    # DOL data2, and not one of them is named by any `bl` in the image** - so they are invisible to
    # this walk, to the link's gap, to the closure pricer and to the price list, while being the
    # first 101 bodies the guest executes after its own start-up. `python tools/port_native_link.py
    # --entry` is the instrument that reaches the first of them: it HALTS and names it.
    # =========================================================================================
    ctors = ctor_census()
    if ctors:
        print('')
        print('=== the .ctors table (DOL data2 0x%08X): %d non-zero word(s) ===' % (CTORS, len(ctors)))
        print('  the walk stops at the first NULL: 0x%08X (word %d)'
              % (CTORS + 4 * len(ctors), len(ctors)))
        counts = collections.Counter()
        for addr in ctors:
            name = syms.get(addr, ('fn_%08X' % addr, 0))[0]
            forms = forms_of(name) + ['%s_%08X' % (f, addr) for f in forms_of(name)]
            if name in PROBE_OWN:
                link = 'INVISIBLE (probe)'
            elif any(f in gap for f in forms):
                link = 'gap (stub HALTS)'
            elif any(f in image for f in forms):
                link = 'native'
            else:
                link = 'INVISIBLE'
            counts[link] += 1
        for addr in ctors[:3]:
            name = syms.get(addr, ('fn_%08X' % addr, 0))[0]
            print('  0x%08X  %s' % (addr, name))
        print('  ... of the %d: %s' % (len(ctors), dict(counts)))
        print('  THE FIRST BODY THE GUEST RUNS AFTER `__init_user`: %s (0x%08X)'
              % (syms.get(ctors[0], ('fn_%08X' % ctors[0], 0))[0], ctors[0]))
    return 0


if __name__ == '__main__':
    sys.exit(main())
