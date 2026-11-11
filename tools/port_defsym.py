"""AP-EX / AP-EY: generate the guest DATA layer for Phase 1's link - one `--defsym` per guest data symbol.

The link of the 990 transformed objects is dominated by guest static data: `lbl_*` symbols AND named
ones (`__GXData`, `IpcBufferHi_8087FC68`, `Scb_807CB600`, ...). They are not rewrites and not a pointer
table: the decompiled tree writes `lbl_8087FEB8[0]`, `*(u32 *)&lbl_8087FEB8`, `(u8 *)&lbl_8087FEB8 + 4`
- every one of which keeps its shape if the SYMBOL IS AT THE GUEST ADDRESS. So the data layer is a
linker script of absolute symbols, and the boot harness has to map MEM1/MEM2 at those addresses.

Measured on this host before writing this (build/guest_map_test.c): `VirtualAlloc((void*)0x80000000,
64 MiB, MEM_RESERVE|MEM_COMMIT)` succeeds and `-Wl,--defsym,lbl_test=0x8087FEB8` lands a symbol inside
that region, read/writable. This tool turns that into the whole list.

    python tools/port_defsym.py --from build/link_undefined.txt --out build/guest_data.ld \
                               [--rsp build/defsym_args.rsp] [--map build/symbols.map]

AN ADDRESS COMES FROM ONE OF THREE PLACES, in this order, and the tool prints which:

  1. the SYMBOL NAME - `lbl_8087FEB8` and the decomp's `<name>_<ADDR>` form (`Scb_807CB600`,
     `PlayRecordCallback_805F7050`, `s_libState_80880120`) carry the guest address;
  2. the SYMBOL MAP (`--map`) - for a name that does not carry its address (`__GXData`, `gTRKState`,
     `_dtors`). The map is the image's own symbol table, not a guess;
  3. NOWHERE - and the tool says so instead of inventing an address. `_stack_addr` / `_stack_end` are
     LINKER-SCRIPT symbols of the original CW build (the stack region), i.e. BOOT PARAMETERS of our
     harness: they are reported as such, not placed at a made-up address.

The identity it prints is `placed + unresolved == the data symbols the link reports`, so a symbol that
silently vanished from the accounting is visible as a number.
"""
import pathlib
import re
import sys

NAME = re.compile(r'^lbl_([0-9A-Fa-f]{8})$')
SUFFIXED = re.compile(r'^([A-Za-z_]\w*)_([0-9A-Fa-f]{8})$')
# names that are LINKER-SCRIPT symbols of the original build, not image symbols: the boot harness owns them
BOOT = {'_stack_addr': 'the guest stack base: chosen by the boot harness, not present in the image',
        '_stack_end': 'the guest stack limit: chosen by the boot harness, not present in the image'}


def read_map(path):
    sym = {}
    for line in path.read_text(encoding='utf-8', errors='replace').splitlines():
        p = line.split()
        if len(p) >= 3:
            try:
                sym[p[2]] = int(p[0], 16)
            except ValueError:
                pass
    return sym


def read_tree(src_dir):
    """The tree's text, because a symbol's USAGE says whether it is data (place it) or code (needs a
    definition). The symbol map answers 'where is it' for BOTH, and placing a CALLED symbol would make
    the link succeed with a reference to the guest's uncompiled code - a silently wrong binary."""
    return '\n'.join(p.read_text(encoding='utf-8', errors='replace')
                     for p in sorted(src_dir.glob('*.c')))


def main():
    here = pathlib.Path(__file__).resolve().parent.parent
    src = None
    out = here / 'build' / 'guest_data.ld'
    rsp = None
    mapfile = None
    for i, a in enumerate(sys.argv):
        if a == '--from':
            src = pathlib.Path(sys.argv[i + 1])
        if a == '--out':
            out = pathlib.Path(sys.argv[i + 1])
        if a == '--rsp':
            rsp = pathlib.Path(sys.argv[i + 1])
        if a == '--map':
            mapfile = pathlib.Path(sys.argv[i + 1])
    if src is None or not src.exists():
        print('usage: python tools/port_defsym.py --from <undefined-symbols.txt> [--out <script>] '
              '[--rsp <response-file>] [--map <symbols.map>]')
        return 2

    names = [l.strip() for l in src.read_text(encoding='utf-8').splitlines() if l.strip()]
    sym = read_map(mapfile) if (mapfile and mapfile.exists()) else {}
    tree = read_tree(here / 'port' / 'generated' / 'c_only_be')
    placed, unresolved, code = [], [], []
    checked, conflicts = [], []
    by_how = {'name': 0, 'suffix': 0, 'map': 0}
    for n in names:
        if re.search(r'\b' + re.escape(n) + r'\s*\(', tree):
            code.append(n)                     # CALLED: needs a definition, never an address
            continue
        m = NAME.match(n)
        if m:
            placed.append((n, int(m.group(1), 16)))
            by_how['name'] += 1
            continue
        m = SUFFIXED.match(n)
        if m and n not in sym:
            placed.append((n, int(m.group(2), 16)))
            by_how['suffix'] += 1
            # CROSS-CHECK: the map's own entry for the base name must agree with the suffix, or one
            # of the two is wrong and the symbol would be placed at a plausible-looking wrong address
            base = sym.get(m.group(1))
            if base is not None:
                if base == int(m.group(2), 16):
                    checked.append(n)
                else:
                    conflicts.append((n, int(m.group(2), 16), base))
            continue
        if n in sym:
            placed.append((n, sym[n]))
            by_how['map'] += 1
            continue
        unresolved.append(n)

    # a guest data symbol must land in a mapped region; say so rather than emit a script with a hole
    regions = [('MEM1', 0x80000000, 0x80000000 + 64 * 1024 * 1024),
               ('MEM2', 0x90000000, 0x90000000 + 64 * 1024 * 1024)]
    outside = [(n, a) for n, a in placed if not any(lo <= a < hi for _, lo, hi in regions)]
    lines = ['/* GENERATED by tools/port_defsym.py from %s - do not edit.' % src.as_posix(),
             ' * The guest\'s static data, placed at its GUEST address. The boot harness must map',
             ' * MEM1 at 0x80000000 and MEM2 at 0x90000000 before any of these is dereferenced',
             ' * (measured: VirtualAlloc of MEM1 at 0x80000000 succeeds on Win64).',
             ' * %d symbol(s): %d carry the address in the name (%d lbl_*, %d <name>_<ADDR>), '
             '%d come from the symbol map.' % (len(placed), by_how['name'] + by_how['suffix'],
                                               by_how['name'], by_how['suffix'], by_how['map']),
             ' * NOT placed here (boot parameters, not image symbols): %s */'
             % (', '.join(unresolved) if unresolved else 'none')]
    for n, a in sorted(placed, key=lambda x: (x[1], x[0])):
        lines.append('PROVIDE(%s = 0x%08X);' % (n, a))
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text('\n'.join(lines) + '\n', encoding='utf-8', newline='\n')

    print('guest data layer: %d symbol(s) -> %s' % (len(placed), out))
    print('  census %d = placed %d + CODE (called: needs a definition, NOT an address) %d '
          '+ unresolved %d%s' % (len(names), len(placed), len(code), len(unresolved),
                                 '' if len(placed) + len(code) + len(unresolved) == len(names)
                                 else '   *** DOES NOT ADD UP ***'))
    print('  placed from the NAME %d (lbl_* %d, <name>_<ADDR> %d) + from the MAP %d'
          % (by_how['name'] + by_how['suffix'], by_how['name'], by_how['suffix'], by_how['map']))
    if checked or conflicts:
        print('  suffix cross-check against the map: %d agree, %d CONFLICT' % (len(checked), len(conflicts)))
        for n, a, b in conflicts:
            print('    CONFLICT %-30s name 0x%08X map 0x%08X' % (n, a, b))
    print('  in MEM1: %d ; in MEM2: %d ; outside any mapped region: %d'
          % (sum(1 for _, a in placed if regions[0][1] <= a < regions[0][2]),
             sum(1 for _, a in placed if regions[1][1] <= a < regions[1][2]), len(outside)))
    for n, a in outside[:8]:
        print('   OUTSIDE  %s = 0x%08X' % (n, a))
    if unresolved:
        print('  UNRESOLVED (%d) - a linker script symbol, i.e. a boot parameter, not a guess:'
              % len(unresolved))
        for n in unresolved:
            print('    %-30s %s' % (n, BOOT.get(n, 'not in the symbol map and the name carries no address')))
    if code:
        print('  LEFT FOR THE CODE LAYER (%d): %s%s'
              % (len(code), ', '.join(code[:8]), ' ...' if len(code) > 8 else ''))
    if rsp is not None:
        rsp.parent.mkdir(parents=True, exist_ok=True)
        rsp.write_text('\n'.join('-Wl,--defsym,%s=0x%08X' % (n, a) for n, a in placed) + '\n',
                       encoding='utf-8', newline='\n')
        print('  linker response file -> %s (%d line(s))' % (rsp, len(placed)))
    return 0


if __name__ == '__main__':
    sys.exit(main())
